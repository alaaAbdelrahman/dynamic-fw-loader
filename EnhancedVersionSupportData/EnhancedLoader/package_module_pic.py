"""
package_module_pic.py — production packager
Reads IAR .map + .bin + .out → writes module_image.bin to ext flash layout.

Usage:
  python package_module_pic.py --id 3
  python package_module_pic.py --id 3 --map path/to/map --bin path/to/bin --elf path/to/out

Requires: pip install pyelftools
"""

import struct, os, sys, argparse
from elftools.elf.elffile import ELFFile

MAP_FILE    = "Compiler/Debug/List/V94XX.map"
BIN_FILE    = "Compiler/Debug/Exe/module.bin"
ELF_FILE    = "Compiler/Debug/Exe/module.out"
OUTPUT_FILE = "Compiler/Debug/Exe/module_image.bin"
MODULE_MAGIC = 0x4D4D


def crc16(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if (crc & 0x8000) \
                  else (crc << 1) & 0xFFFF
    return crc


def parse_map(path):
    secs = {}
    with open(path, "r", errors="replace") as f:
        for line in f:
            s = line.strip()
            for name in (".module_code", ".module_func_table",
                         ".got", ".data", ".bss", ".rodata"):
                if s.startswith(name):
                    parts = s.split()
                    if len(parts) >= 5:
                        try:
                            secs.setdefault(name.lstrip("."),
                                            (int(parts[3], 16),
                                             int(parts[4], 16)))
                        except ValueError:
                            pass
                    break
    for req in ("module_code", "module_func_table"):
        if req not in secs:
            raise RuntimeError(f".{req} not found in map")
    return secs


def parse_elf(path):
    got_slots, data_init, data_var_count = [], b"", 0
    with open(path, "rb") as f:
        elf = ELFFile(f)
        data_sec = elf.get_section_by_name(".data")
        bss_sec  = elf.get_section_by_name(".bss")
        data_base = data_sec["sh_addr"] if data_sec else 0
        data_size = data_sec["sh_size"] if data_sec else 0
        bss_base  = bss_sec["sh_addr"]  if bss_sec  else 0
        bss_size  = bss_sec["sh_size"]  if bss_sec  else 0
        if data_sec and data_size > 0:
            data_init = data_sec.data()
        got_sec = elf.get_section_by_name(".got")
        if not got_sec or got_sec["sh_size"] == 0:
            print("INFO: no .got — module has no global variables")
            return [], data_init, 0
        raw = got_sec.data()
        d_slots, b_slots = [], []
        for i in range(len(raw) // 4):
            (va,) = struct.unpack_from("<I", raw, i * 4)
            if data_size and data_base <= va < data_base + data_size:
                d_slots.append(("data", va - data_base))
            elif bss_size and bss_base <= va < bss_base + bss_size:
                b_slots.append(("bss", va - bss_base))
            else:
                print(f"WARNING: GOT slot[{i}] {hex(va)} not in .data/.bss")
        got_slots = d_slots + b_slots
        data_var_count = len(d_slots)
    return got_slots, data_init, data_var_count


def patch_got(code: bytes, got_offset_in_code: int, got_slots) -> bytes:
    buf = bytearray(code)
    for i, (sec, offset) in enumerate(got_slots):
        struct.pack_into("<I", buf, got_offset_in_code + i * 4, offset)
        print(f"  GOT[{i}] {sec}+{hex(offset)}")
    return bytes(buf)


def build_header(module_id, code_size, crc, func_count,
                 got_offset, got_count, data_var_count,
                 data_size, bss_size) -> bytes:
    # 28 bytes total — must match module_header_t __attribute__((packed))
    p1 = struct.pack("<HBBIHHHH",
        MODULE_MAGIC, module_id, func_count, code_size,
        crc, 0, got_offset & 0xFFFF, got_count)          # 16 bytes
    p2 = struct.pack("<III",
        data_var_count, data_size, bss_size)               # 12 bytes
    hdr = p1 + p2
    assert len(hdr) == 28
    return hdr


def main():
    ap = argparse.ArgumentParser(description="PIC Module Packager v1")
    ap.add_argument("--id",  type=int, required=True)
    ap.add_argument("--map", default=MAP_FILE)
    ap.add_argument("--bin", default=BIN_FILE)
    ap.add_argument("--elf", default=ELF_FILE)
    ap.add_argument("--out", default=OUTPUT_FILE)
    args = ap.parse_args()

    print(f"\n{'='*52}\n  PIC Module Packager  module_id={args.id}\n{'='*52}")

    print("\n[1] MAP ...")
    secs   = parse_map(args.map)
    c_addr = secs["module_code"][0]
    c_size = secs["module_code"][1]
    t_addr = secs["module_func_table"][0]
    t_size = secs["module_func_table"][1]
    g_addr = secs.get("got", (0, 0))[0]
    g_size = secs.get("got", (0, 0))[1]
    bss_sz = secs.get("bss",  (0, 0))[1]

    got_off = (g_addr - c_addr) if g_addr >= c_addr else 0
    got_cnt = g_size // 4
    total_code = t_addr + t_size - c_addr   # .text+.rodata+.got+func_table

    print(f"  .module_code       @ {hex(c_addr)}  size={c_size}")
    print(f"  .module_func_table @ {hex(t_addr)}  size={t_size}")
    print(f"  .got               @ {hex(g_addr)}  offset_in_code={hex(got_off)}")
    print(f"  .bss               size={bss_sz}")
    print(f"  total code_size    = {total_code}")

    print("\n[2] ELF ...")
    got_slots, data_init, data_var_cnt = parse_elf(args.elf)
    print(f"  GOT slots={len(got_slots)}  data_vars={data_var_cnt}  data_init={len(data_init)}B")

    print("\n[3] BIN ...")
    raw = open(args.bin, "rb").read()
    if len(raw) < total_code:
        raise RuntimeError(f"BIN too small: {len(raw)} < {total_code}")
    code_bytes = raw[:total_code]

    print("\n[4] patch GOT ...")
    if got_cnt > 0 and got_slots:
        code_bytes = patch_got(code_bytes, got_off, got_slots)
    else:
        print("  (no GOT)")

    crc        = crc16(code_bytes)
    func_count = t_size // 4
    print(f"\n[5] CRC16={hex(crc)}  func_count={func_count}")

    hdr = build_header(args.id, total_code, crc, func_count,
                       got_off, got_cnt, data_var_cnt,
                       len(data_init), bss_sz)

    os.makedirs(os.path.dirname(args.out) or ".", exist_ok=True)
    with open(args.out, "wb") as f:
        f.write(hdr)
        f.write(code_bytes)
        f.write(data_init)

    total = len(hdr) + len(code_bytes) + len(data_init)
    print(f"\n{'='*52}")
    print(f"  SUCCESS  →  {args.out}")
    print(f"  header={len(hdr)}B  code={len(code_bytes)}B  data_init={len(data_init)}B")
    print(f"  total={total}B  CRC={hex(crc)}  bss_size={bss_sz}")
    print(f"{'='*52}")


if __name__ == "__main__":
    main()