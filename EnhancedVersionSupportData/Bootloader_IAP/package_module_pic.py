"""
package_module_pic.py  --  PIC Module Packager  v2
===================================================
Reads IAR EWARM .map + .bin + .out  -->  module_image.bin

Changes from v1:
  - Completely rewritten IAR map parser — handles all IAR EWARM
    map formats (PLACEMENT SUMMARY, SECTION SUMMARY, with/without
    ro/rw/CODE qualifier columns, leading whitespace, merged lines)
  - Added --debug flag to print every matched map line so you can
    see exactly what the parser found
  - Graceful error messages that show what was / was not found

Requires:  pip install pyelftools
Usage:
  python package_module_pic.py --id 3 ^
      --map  EWARM\\Debug\\List\\V94XX_template.map ^
      --bin  EWARM\\Debug\\Exe\\V94XX_template.bin  ^
      --elf  EWARM\\Debug\\Exe\\V94XX_template.out  ^
      --out  bootloader_image.bin
"""

import struct
import os
import re
import sys
import argparse
from elftools.elf.elffile import ELFFile

MODULE_MAGIC = 0x4D4D

# =====================================================================
# CRC16-CCITT  (must match crc16_update() in loader.c)
# =====================================================================
def crc16(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if (crc & 0x8000) \
                  else (crc << 1) & 0xFFFF
    return crc


# =====================================================================
# IAR EWARM map parser — robust against all known formats
#
# IAR map files have two useful blocks:
#
#   "PLACEMENT SUMMARY" block  — one entry per section, format varies:
#     <spaces>.section_name   <spaces>  0xADDRESS   0xSIZE   file.o
#     <spaces>.section_name   ro code   0xADDRESS   0xSIZE   file.o
#     <spaces>.section_name   ro data   0xADDRESS   0xSIZE   file.o
#     <spaces>.section_name             0xADDRESS   0xSIZE
#     <spaces>section_name   (no leading dot in some versions)
#
#   "MODULE SUMMARY" / "SECTIONS" block — similar format
#
# Strategy:
#   For each target section name, scan EVERY line in the file.
#   A line matches if it contains the section name as a word
#   AND contains at least two 0x.... hex tokens.
#   Take the first two hex tokens as (address, size).
#   Keep the first (lowest address) occurrence — that is the
#   section start, not a symbol inside it.
# =====================================================================

# Sections we want from the map file
TARGET_SECTIONS = {
    "module_code",
    "module_header",
    "module_func_table",
    "got",
    "data",
    "bss",
    "rodata",
}

HEX_TOKEN = re.compile(r'0x[0-9A-Fa-f]+')


def parse_map(path: str, debug: bool = False) -> dict:
    """
    Returns dict: canonical_name -> (address: int, size: int)
    canonical_name is the name WITHOUT leading dot.
    """
    results = {}           # name -> (addr, size)
    candidates = {}        # name -> list of (addr, size) — keep all, pick best

    with open(path, "r", encoding="utf-8", errors="replace") as f:
        lines = f.readlines()

    for lineno, raw_line in enumerate(lines, 1):
        line = raw_line.rstrip()

        # Find all hex tokens on this line
        hexes = [int(h, 16) for h in HEX_TOKEN.findall(line)]
        if len(hexes) < 2:
            continue   # need at least address + size

        # Check if any target section name appears in this line
        for sec in TARGET_SECTIONS:
            # Match with or without leading dot, as a word boundary
            # Patterns:  ".module_func_table"  or  "module_func_table"
            pattern_with_dot    = "." + sec
            pattern_without_dot = sec

            matched = False
            if pattern_with_dot in line:
                # Verify it is actually the section name, not a symbol
                # containing the name as substring (e.g. .module_func_table_ptr)
                idx = line.find(pattern_with_dot)
                after = line[idx + len(pattern_with_dot):]
                # Next char must be whitespace, end, or a digit (size qualifier)
                if not after or after[0] in (' ', '\t', '\r', '\n', '0'):
                    matched = True

            if not matched and pattern_without_dot in line:
                idx = line.find(pattern_without_dot)
                # Must be preceded by whitespace or dot
                before = line[idx-1] if idx > 0 else ' '
                after  = line[idx + len(pattern_without_dot):]
                if before in (' ', '\t', '.') and \
                   (not after or after[0] in (' ', '\t', '\r', '\n')):
                    matched = True

            if matched:
                addr = hexes[0]
                size = hexes[1]

                # Sanity: address must be plausible flash/RAM address
                # (above 0x1000 to skip tiny constants)
                if addr < 0x1000:
                    continue

                if debug:
                    print(f"  [map L{lineno:4d}] sec={sec:25s}  "
                          f"addr={hex(addr)}  size={hex(size)}")
                    print(f"            raw: {line}")

                if sec not in candidates:
                    candidates[sec] = []
                candidates[sec].append((addr, size))

    # From candidates pick the entry with the smallest address
    # (the section start, not a sub-symbol inside it)
    # Also prefer entries where size > 0.
    for sec, hits in candidates.items():
        # prefer non-zero size
        nonzero = [(a, s) for a, s in hits if s > 0]
        pool = nonzero if nonzero else hits
        best = min(pool, key=lambda x: x[0])
        results[sec] = best

    return results


def check_required(secs: dict, required: list):
    missing = [r for r in required if r not in secs]
    if missing:
        print("\nERROR: these sections were not found in the map file:")
        for m in missing:
            print(f"  .{m}")
        print("\nTip: run with --debug to see every matched line.")
        print("Tip: check that your module_pic.icf uses the exact")
        print("     section names: .module_code  .module_func_table  .got")
        sys.exit(1)


# =====================================================================
# ELF parser  (unchanged from v1 — pyelftools)
# =====================================================================
def parse_elf(path: str, debug: bool = False):
    """
    Returns:
        got_slots       : list of ('data'|'bss', offset)
        data_init_bytes : bytes  (.data initial values)
        data_var_count  : int
    """
    got_slots, data_init_bytes, data_var_count = [], b"", 0

    with open(path, "rb") as f:
        elf = ELFFile(f)

        data_sec = elf.get_section_by_name(".data")
        bss_sec  = elf.get_section_by_name(".bss")

        data_base = data_sec["sh_addr"] if data_sec else 0
        data_size = data_sec["sh_size"] if data_sec else 0
        bss_base  = bss_sec["sh_addr"]  if bss_sec  else 0
        bss_size  = bss_sec["sh_size"]  if bss_sec  else 0

        if data_sec and data_size > 0:
            data_init_bytes = data_sec.data()

        if debug:
            print(f"  [elf] .data  base={hex(data_base)}  size={data_size}")
            print(f"  [elf] .bss   base={hex(bss_base)}   size={bss_size}")

        got_sec = elf.get_section_by_name(".got")
        if got_sec is None or got_sec["sh_size"] == 0:
            print("  INFO: no .got section — module has no global variables")
            return [], data_init_bytes, 0

        got_raw   = got_sec.data()
        num_slots = len(got_raw) // 4

        d_slots, b_slots = [], []
        for i in range(num_slots):
            (va,) = struct.unpack_from("<I", got_raw, i * 4)
            if debug:
                print(f"  [elf] GOT slot[{i}] = {hex(va)}")
            if data_size and data_base <= va < data_base + data_size:
                off = va - data_base
                d_slots.append(("data", off))
                if debug:
                    print(f"          -> .data offset {hex(off)}")
            elif bss_size and bss_base <= va < bss_base + bss_size:
                off = va - bss_base
                b_slots.append(("bss", off))
                if debug:
                    print(f"          -> .bss offset {hex(off)}")
            else:
                print(f"  WARNING: GOT slot[{i}] addr={hex(va)} "
                      f"not in .data or .bss — skipped")

        got_slots      = d_slots + b_slots
        data_var_count = len(d_slots)

    return got_slots, data_init_bytes, data_var_count


# =====================================================================
# Patch GOT inside binary buffer
# Replace absolute link-time addresses with section-relative offsets
# =====================================================================
def patch_got(code: bytes, got_offset_in_code: int,
              got_slots: list) -> bytes:
    buf = bytearray(code)
    for i, (sec, offset) in enumerate(got_slots):
        pos = got_offset_in_code + i * 4
        struct.pack_into("<I", buf, pos, offset)
        print(f"    GOT[{i:2d}]  {sec}+{hex(offset):<10}  "
              f"@ code_offset={hex(pos)}")
    return bytes(buf)


# =====================================================================
# Build 28-byte packed header
# MUST match module_header_t __attribute__((packed)) in loader.h
#
# typedef struct __attribute__((packed)) {
#     uint16_t magic;           // 2
#     uint8_t  module_id;       // 1
#     uint8_t  func_count;      // 1
#     uint32_t code_size;       // 4   total .text region bytes
#     uint16_t crc16;           // 2
#     uint16_t reserved;        // 2   must be 0
#     uint32_t got_offset;      // 4   byte offset of .got in .text region
#     uint16_t got_count;       // 2
#     uint16_t data_var_count;  // 2
#     uint32_t data_size;       // 4
#     uint32_t bss_size;        // 4
# } module_header_t;            // = 28 bytes
# =====================================================================
def build_header(module_id, code_size, crc, func_count,
                 got_offset, got_count, data_var_count,
                 data_size, bss_size) -> bytes:
    # pack in two parts to keep field order explicit
    part1 = struct.pack("<HBBIHHHH",
        MODULE_MAGIC,       # uint16  magic
        module_id,          # uint8   module_id
        func_count,         # uint8   func_count
        code_size,          # uint32  code_size
        crc,                # uint16  crc16
        0,                  # uint16  reserved
        got_offset & 0xFFFF,# uint16  got_offset  (fits: max 64KB)
        got_count,          # uint16  got_count
    )   # = 16 bytes

    part2 = struct.pack("<III",
        data_var_count,     # uint32  data_var_count
        data_size,          # uint32  data_size
        bss_size,           # uint32  bss_size
    )   # = 12 bytes

    hdr = part1 + part2     # = 28 bytes
    assert len(hdr) == 28, f"Header size wrong: {len(hdr)}"
    return hdr


# =====================================================================
# MAIN
# =====================================================================
def main():
    ap = argparse.ArgumentParser(
        description="PIC Module Packager v2 — IAR EWARM")
    ap.add_argument("--id",    type=int, required=True,
                    help="Module ID (must match module_id_t in loader.h)")
    ap.add_argument("--map",   required=True,
                    help="Path to IAR .map file")
    ap.add_argument("--bin",   required=True,
                    help="Path to IAR raw binary .bin file")
    ap.add_argument("--elf",   required=True,
                    help="Path to IAR ELF .out file")
    ap.add_argument("--out",   required=True,
                    help="Output image path")
    ap.add_argument("--debug", action="store_true",
                    help="Print every matched line from map and ELF")
    args = ap.parse_args()

    W = 54
    print(f"\n{'='*W}")
    print(f"  PIC Module Packager v2   module_id={args.id}")
    print(f"{'='*W}")

    # ------------------------------------------------------------------
    # [1] Parse map file
    # ------------------------------------------------------------------
    print(f"\n[1] Parsing MAP: {args.map}")
    secs = parse_map(args.map, debug=args.debug)

    # Print everything found — helps debug missing sections
    print(f"  Sections found in map ({len(secs)}):")
    for name, (addr, size) in sorted(secs.items()):
        print(f"    .{name:<25}  addr={hex(addr):<12}  size={size} B")

    check_required(secs, ["module_code", "module_func_table"])

    c_addr  = secs["module_code"][0]          # .module_code start
    t_addr  = secs["module_func_table"][0]    # .module_func_table start
    t_size  = secs["module_func_table"][1]    # .module_func_table size

    g_addr  = secs.get("got",    (0, 0))[0]
    g_size  = secs.get("got",    (0, 0))[1]
    bss_sz  = secs.get("bss",    (0, 0))[1]
    data_sz = secs.get("data",   (0, 0))[1]

    # got_offset = distance from .module_code start to .got start
    got_offset_in_code = (g_addr - c_addr) if g_addr >= c_addr else 0
    got_count          = g_size // 4

    # total bytes of the code region (everything placed in TEXT_region)
    # = end of func_table minus start of module_code
    total_code_size = (t_addr + t_size) - c_addr

    func_count = t_size // 4    # each entry is 4 bytes (uint32_t addr)

    print(f"\n  Computed values:")
    print(f"    got_offset_in_code = {hex(got_offset_in_code)}")
    print(f"    got_count          = {got_count}")
    print(f"    total_code_size    = {total_code_size} B")
    print(f"    func_count         = {func_count}")

    # Sanity checks
    if total_code_size <= 0:
        print(f"\nERROR: total_code_size={total_code_size} — "
              f"module_func_table may be before module_code in memory.")
        sys.exit(1)

    if func_count == 0:
        print("\nERROR: func_count=0 — .module_func_table has no entries.")
        sys.exit(1)

    # ------------------------------------------------------------------
    # [2] Parse ELF
    # ------------------------------------------------------------------
    print(f"\n[2] Parsing ELF: {args.elf}")
    got_slots, data_init_bytes, data_var_count = \
        parse_elf(args.elf, debug=args.debug)

    print(f"  got_slots={len(got_slots)}  "
          f"data_vars={data_var_count}  "
          f"data_init={len(data_init_bytes)} B")

    # ------------------------------------------------------------------
    # [3] Read binary
    # ------------------------------------------------------------------
    print(f"\n[3] Reading BIN: {args.bin}")
    with open(args.bin, "rb") as f:
        raw_bin = f.read()

    print(f"  Binary size = {len(raw_bin)} B")

    if len(raw_bin) < total_code_size:
        print(f"\nERROR: .bin file ({len(raw_bin)} B) is smaller than "
              f"total_code_size ({total_code_size} B).")
        print("  Make sure IAR outputs a flat binary (.bin) not an Intel HEX.")
        sys.exit(1)

    # Extract the code region (everything in TEXT_region)
    code_bytes = raw_bin[:total_code_size]
    print(f"  Using first {total_code_size} B of binary as code region")

    # ------------------------------------------------------------------
    # [4] Patch GOT slots
    # ------------------------------------------------------------------
    print(f"\n[4] Patching GOT ({got_count} slots):")
    if got_count > 0 and got_slots:
        if got_count != len(got_slots):
            print(f"  NOTE: map says {got_count} slots, "
                  f"ELF found {len(got_slots)} — using ELF count")
        code_bytes = patch_got(code_bytes, got_offset_in_code, got_slots)
    else:
        print("  (no GOT — module has no global variables)")

    # ------------------------------------------------------------------
    # [5] Compute CRC16 over patched code bytes
    # ------------------------------------------------------------------
    computed_crc = crc16(code_bytes)
    print(f"\n[5] CRC16 = {hex(computed_crc)}")

    # ------------------------------------------------------------------
    # [6] Build 28-byte header
    # ------------------------------------------------------------------
    print(f"\n[6] Building header (28 B):")
    hdr = build_header(
        module_id      = args.id,
        code_size      = total_code_size,
        crc            = computed_crc,
        func_count     = func_count,
        got_offset     = got_offset_in_code,
        got_count      = got_count,
        data_var_count = data_var_count,
        data_size      = len(data_init_bytes),
        bss_size       = bss_sz,
    )

    # Verify by re-parsing the header we just built
    (magic, mid, fc, cs, crc_f, rsv, go, gc) = struct.unpack_from("<HBBIHHHH", hdr, 0)
    (dvc, ds, bs) = struct.unpack_from("<III", hdr, 16)
    print(f"    magic=0x{magic:04X}  id={mid}  func_count={fc}")
    print(f"    code_size={cs}  crc=0x{crc_f:04X}  reserved={rsv}")
    print(f"    got_offset={hex(go)}  got_count={gc}")
    print(f"    data_var_count={dvc}  data_size={ds}  bss_size={bs}")

    # ------------------------------------------------------------------
    # [7] Write output
    # ------------------------------------------------------------------
    out_dir = os.path.dirname(args.out)
    if out_dir:
        os.makedirs(out_dir, exist_ok=True)

    with open(args.out, "wb") as f:
        f.write(hdr)
        f.write(code_bytes)
        f.write(data_init_bytes)

    total_bytes = len(hdr) + len(code_bytes) + len(data_init_bytes)

    print(f"\n{'='*W}")
    print(f"  SUCCESS")
    print(f"  Output file : {args.out}")
    print(f"  Header      : {len(hdr)} B")
    print(f"  Code        : {len(code_bytes)} B")
    print(f"  .data_init  : {len(data_init_bytes)} B")
    print(f"  Total       : {total_bytes} B")
    print(f"{'='*W}")
    print(f"\n  Flash this binary to external flash")
    print(f"  at address ADDR_MODULE_BOOTLOADER (module_id=3)")
    print(f"  starting at byte offset 0 of the module region.\n")


if __name__ == "__main__":
    main()