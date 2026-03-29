"""
package_module_bin.py  --  Module Packager v3 (bin + map only)
==============================================================
Reads IAR EWARM .map + .bin  -->  module_image.bin

Does NOT require pyelftools or the .out ELF file.

Key fix from v2:
  - total_code_size now spans from TEXT_REGION_START (0x3C000)
    to end of .module_func_table, not just from .module_code.
    This captures ALL code: Flash_app.o, Flash.o, drivers, etc.
  - BSS globals extracted from ENTRY LIST in map file
  - GOT slots built from BSS symbol offsets

Usage:
  python package_module_bin.py --id 3 ^
      --map  EWARM\\Debug\\List\\V94XX_template.map ^
      --bin  EWARM\\Debug\\Exe\\V94XX_template.bin  ^
      --out  bootloader_image.bin

  # If .got section is not yet in map (ropi not enabled):
  python package_module_bin.py --id 3 ^
      --map  EWARM\\Debug\\List\\V94XX_template.map ^
      --bin  EWARM\\Debug\\Exe\\V94XX_template.bin  ^
      --out  bootloader_image.bin ^
      --text-start 0x3C000

  # Once ropi is working, .got appears in map automatically
  --text-start is still recommended to be explicit
"""

import struct
import os
import re
import sys
import argparse

MODULE_MAGIC       = 0x4D4D
TEXT_REGION_START  = 0x0003C000   # must match MODULE_EXEC_BUFFER in loader.h

# =====================================================================
# CRC16-CCITT — must match crc16_update() in loader.c exactly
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
# IAR map parser
#
# Extracts:
#   secs     : dict  name -> (address, size)
#   bss_syms : list of (name, address, size) from ENTRY LIST
#              only symbols whose address falls in .bss region
# =====================================================================

HEX_RE = re.compile(r'0x[0-9A-Fa-f]+')

TARGET_SECTIONS = {
    "module_code", "module_header", "module_func_table",
    "got", "data", "bss", "rodata",
}

# ENTRY LIST line pattern:
#   SymbolName    0xADDRESS   0xSIZE   Type   Obj
ENTRY_RE = re.compile(
    r'^(\S+)\s+(0x[0-9A-Fa-f]+)\s+(0x[0-9A-Fa-f]+)\s+\w')


def parse_map(path: str, debug: bool = False):
    secs     = {}
    raw_hits = {}
    bss_syms = []
    in_entry = False

    with open(path, "r", encoding="utf-8", errors="replace") as f:
        lines = f.readlines()

    for lineno, raw in enumerate(lines, 1):
        line = raw.rstrip()

        # ------ detect ENTRY LIST block ------
        if "ENTRY LIST" in line:
            in_entry = True
            continue

        # ------ parse ENTRY LIST for global symbols ------
        if in_entry:
            stripped = line.strip()
            m = ENTRY_RE.match(stripped)
            if m:
                sym_name = m.group(1)
                sym_addr = int(m.group(2), 16)
                sym_size = int(m.group(3), 16)
                bss_syms.append((sym_name, sym_addr, sym_size))
            continue

        # ------ parse section placement lines ------
        hexes = [int(h, 16) for h in HEX_RE.findall(line)]
        if len(hexes) < 2:
            continue

        for sec in TARGET_SECTIONS:
            dot_sec = "." + sec
            matched = False

            if dot_sec in line:
                idx   = line.find(dot_sec)
                after = line[idx + len(dot_sec):]
                if not after or after[0] in (' ', '\t', '\r', '\n'):
                    matched = True

            if not matched and sec in line and dot_sec not in line:
                idx    = line.find(sec)
                before = line[idx - 1] if idx > 0 else ' '
                after  = line[idx + len(sec):]
                if before in (' ', '\t', '.') and \
                   (not after or after[0] in (' ', '\t', '\r', '\n')):
                    matched = True

            if matched:
                addr = hexes[0]
                size = hexes[1]
                if addr < 0x1000:
                    continue
                if debug:
                    print(f"  [map L{lineno:4d}] .{sec:<24} "
                          f"addr={hex(addr)}  size={size}")
                if sec not in raw_hits:
                    raw_hits[sec] = []
                raw_hits[sec].append((addr, size))

    # Pick best hit per section (smallest address, prefer non-zero size)
    for sec, hits in raw_hits.items():
        nonzero = [(a, s) for a, s in hits if s > 0]
        pool = nonzero if nonzero else hits
        secs[sec] = min(pool, key=lambda x: x[0])

    # Filter bss_syms to symbols inside the .bss address range
    if "bss" in secs:
        bss_base = secs["bss"][0]
        bss_end  = bss_base + secs["bss"][1]
        bss_syms = [
            (name, addr, sz)
            for name, addr, sz in bss_syms
            if bss_base <= addr < bss_end and sz > 0
        ]
        bss_syms.sort(key=lambda x: x[1])  # sort by address

    return secs, bss_syms


# =====================================================================
# Build GOT slots from BSS symbols
#
# Each global variable in .bss needs one GOT slot.
# Slot value = variable's byte offset within .bss region.
# Loader computes: got[i] = g_module_ram + offset
# =====================================================================
def build_got_from_bss(bss_syms, bss_base):
    slots = []
    for name, addr, size in bss_syms:
        offset = addr - bss_base
        slots.append((name, offset))
    return slots


# =====================================================================
# Patch GOT in binary
# Write section-relative offsets into the GOT area of the binary.
# Loader replaces these offsets with real runtime addresses.
# =====================================================================
def patch_got(code: bytes, got_offset_in_code: int, got_slots: list) -> bytes:
    buf = bytearray(code)
    for i, (name, offset) in enumerate(got_slots):
        pos = got_offset_in_code + i * 4
        if pos + 4 > len(buf):
            print(f"  WARNING: GOT[{i}] pos={hex(pos)} out of range — skipped")
            continue
        struct.pack_into("<I", buf, pos, offset)
        print(f"    GOT[{i:2d}]  bss+{hex(offset):<10}  {name}")
    return bytes(buf)


# =====================================================================
# 28-byte module header — must match module_header_t in loader.h
#
# struct layout (packed):
#   uint16  magic           2
#   uint8   module_id       1
#   uint8   func_count      1
#   uint32  code_size       4
#   uint16  crc16           2
#   uint16  reserved        2  (must be 0)
#   uint32  got_offset      4  (byte offset of .got inside code region)
#   uint16  got_count       2
#   uint16  data_var_count  2
#   uint32  data_size       4
#   uint32  bss_size        4
#                         = 28 bytes
# =====================================================================
def build_header(module_id, code_size, crc, func_count,
                 got_offset, got_count, data_var_count,
                 data_size, bss_size) -> bytes:
    part1 = struct.pack("<HBBIHHHH",
        MODULE_MAGIC,
        module_id,
        func_count,
        code_size,
        crc,
        0,                       # reserved — must be 0
        got_offset & 0xFFFF,     # fits: max module size 64KB
        got_count,
    )   # 16 bytes
    part2 = struct.pack("<III",
        data_var_count,
        data_size,
        bss_size,
    )   # 12 bytes
    hdr = part1 + part2          # 28 bytes total
    assert len(hdr) == 28, f"Header size wrong: {len(hdr)}"
    return hdr


# =====================================================================
# MAIN
# =====================================================================
def main():
    ap = argparse.ArgumentParser(
        description="Module Packager v3 — bin+map only, no ELF required")
    ap.add_argument("--id",    type=int, required=True,
                    help="Module ID (must match module_id_t enum in loader.h)")
    ap.add_argument("--map",   required=True,
                    help="Path to IAR .map file")
    ap.add_argument("--bin",   required=True,
                    help="Path to IAR raw binary .bin file")
    ap.add_argument("--out",   required=True,
                    help="Output module image path")
    ap.add_argument("--text-start", type=lambda x: int(x, 0),
                    default=TEXT_REGION_START,
                    help=f"Start address of TEXT region in internal flash "
                         f"(default: {hex(TEXT_REGION_START)}). "
                         f"Must match MODULE_EXEC_BUFFER in loader.h "
                         f"and TEXT_region in .icf linker script.")
    ap.add_argument("--got-offset", type=lambda x: int(x, 0), default=None,
                    help="Manual byte offset of .got inside code region. "
                         "Only needed if .got does not appear in the map "
                         "(i.e. --ropi not yet enabled). "
                         "Example: --got-offset 0x800")
    ap.add_argument("--debug", action="store_true",
                    help="Print every matched map line for debugging")
    args = ap.parse_args()

    W = 58
    print(f"\n{'='*W}")
    print(f"  Module Packager v3 (bin+map)   module_id={args.id}")
    print(f"{'='*W}")

    text_start = args.text_start
    print(f"\n  TEXT region start = {hex(text_start)}")

    # ------------------------------------------------------------------
    # [1] Parse map file
    # ------------------------------------------------------------------
    print(f"\n[1] Parsing MAP: {args.map}")
    secs, bss_syms = parse_map(args.map, debug=args.debug)

    print(f"  Sections found ({len(secs)}):")
    for name, (addr, size) in sorted(secs.items()):
        print(f"    .{name:<25}  addr={hex(addr):<12}  size={size} B")

    # Validate required sections
    for req in ("module_code", "module_func_table"):
        if req not in secs:
            print(f"\nERROR: .{req} not found in map file.")
            print("  Ensure your linker script uses exactly these section names.")
            print("  Run with --debug to see what the parser matched.")
            sys.exit(1)

    t_addr    = secs["module_func_table"][0]
    t_size    = secs["module_func_table"][1]
    bss_base  = secs.get("bss",  (0, 0))[0]
    bss_size  = secs.get("bss",  (0, 0))[1]
    data_size = secs.get("data", (0, 0))[1]

    # .got section
    g_addr = secs.get("got", (0, 0))[0]
    g_size = secs.get("got", (0, 0))[1]

    # GOT offset = distance from TEXT region start to .got
    if args.got_offset is not None:
        got_offset_in_code = args.got_offset
        print(f"  GOT offset (manual override): {hex(got_offset_in_code)}")
    elif g_addr >= text_start:
        got_offset_in_code = g_addr - text_start
    else:
        got_offset_in_code = 0

    got_count_from_map = g_size // 4

    # KEY FIX: code region spans from TEXT region start to end of func table
    total_code_size = (t_addr + t_size) - text_start
    func_count      = t_size // 4

    print(f"\n  Computed values:")
    print(f"    text_start         = {hex(text_start)}")
    print(f"    code region end    = {hex(t_addr + t_size)}")
    print(f"    total_code_size    = {total_code_size} B  "
          f"(= {total_code_size/1024:.1f} KB)")
    print(f"    func_count         = {func_count}")
    print(f"    got_offset_in_code = {hex(got_offset_in_code)}")
    print(f"    got_count (map)    = {got_count_from_map}")
    print(f"    bss_base           = {hex(bss_base)}")
    print(f"    bss_size           = {bss_size} B")
    print(f"    data_size          = {data_size} B")

    if total_code_size <= 0:
        print(f"\nERROR: total_code_size={total_code_size}.")
        print(f"  Check --text-start ({hex(text_start)}) is correct.")
        sys.exit(1)
    if func_count == 0:
        print(f"\nERROR: func_count=0. .module_func_table has no entries.")
        sys.exit(1)

    # ------------------------------------------------------------------
    # [2] Build GOT slots from BSS symbols
    # ------------------------------------------------------------------
    print(f"\n[2] BSS globals from ENTRY LIST ({len(bss_syms)}):")
    if bss_syms:
        for name, addr, size in bss_syms:
            print(f"    {name:<35}  addr={hex(addr)}  "
                  f"offset={hex(addr - bss_base)}  size={size} B")
        got_slots = build_got_from_bss(bss_syms, bss_base)
    else:
        got_slots = []
        print("  (none — module has no global variables in .bss)")

    got_count      = len(got_slots) if got_slots else got_count_from_map
    data_var_count = 0   # all slots are .bss variables

    # ------------------------------------------------------------------
    # [3] Read binary file
    # ------------------------------------------------------------------
    print(f"\n[3] Reading BIN: {args.bin}")
    with open(args.bin, "rb") as f:
        raw_bin = f.read()
    print(f"  Binary file size = {len(raw_bin)} B")

    if len(raw_bin) < total_code_size:
        print(f"\nERROR: .bin file is {len(raw_bin)} B but "
              f"total_code_size is {total_code_size} B.")
        print("  Make sure IAR outputs a raw binary (.bin), not Intel HEX.")
        print("  Check: Project → Options → Output Converter → Output format = binary")
        sys.exit(1)

    # Extract the full code region from TEXT_START to end of func_table
    # The .bin file starts at the TEXT region start address (0x3C000)
    code_bytes = raw_bin[:total_code_size]
    print(f"  Using first {total_code_size} B of binary as code region")
    print(f"  ({hex(text_start)} to {hex(text_start + total_code_size)})")

    # ------------------------------------------------------------------
    # [4] Patch GOT slots in code region
    # ------------------------------------------------------------------
    print(f"\n[4] Patching GOT ({got_count} slots):")
    if got_count > 0 and got_slots:
        if got_offset_in_code == 0:
            print("  WARNING: got_offset_in_code=0.")
            print("  This means .got section not found in map (--ropi not enabled).")
            print("  Use --got-offset 0xXXXX to specify manually.")
            print("  GOT patch skipped — loader will not find variable addresses.")
        else:
            print(f"  Patching at code+{hex(got_offset_in_code)}:")
            code_bytes = patch_got(code_bytes, got_offset_in_code, got_slots)
    else:
        print("  (nothing to patch)")

    # ------------------------------------------------------------------
    # [5] CRC16 over patched code bytes
    # ------------------------------------------------------------------
    computed_crc = crc16(code_bytes)
    print(f"\n[5] CRC16 = {hex(computed_crc)}")

    # ------------------------------------------------------------------
    # [6] Build 28-byte header
    # ------------------------------------------------------------------
    print(f"\n[6] Building 28-byte header:")
    hdr = build_header(
        module_id      = args.id,
        code_size      = total_code_size,
        crc            = computed_crc,
        func_count     = func_count,
        got_offset     = got_offset_in_code,
        got_count      = got_count,
        data_var_count = data_var_count,
        data_size      = data_size,
        bss_size       = bss_size,
    )

    # Verify header fields
    (magic, mid, fc, cs, crc_f, rsv, go, gc) = struct.unpack_from(
        "<HBBIHHHH", hdr, 0)
    (dvc, ds, bs) = struct.unpack_from("<III", hdr, 16)
    print(f"    magic          = 0x{magic:04X}")
    print(f"    module_id      = {mid}")
    print(f"    func_count     = {fc}")
    print(f"    code_size      = {cs} B  ({cs/1024:.1f} KB)")
    print(f"    crc16          = 0x{crc_f:04X}")
    print(f"    reserved       = {rsv}  (must be 0)")
    print(f"    got_offset     = {hex(go)}")
    print(f"    got_count      = {gc}")
    print(f"    data_var_count = {dvc}")
    print(f"    data_size      = {ds} B")
    print(f"    bss_size       = {bs} B")

    # ------------------------------------------------------------------
    # [7] Write output binary
    #
    # Layout written to external flash:
    #   [0   .. 27]              header (28 bytes)
    #   [28  .. 28+code_size-1]  .text + all drivers + .got + func_table
    #   [28+code_size .. end]    .data_init (empty if no initialized globals)
    # ------------------------------------------------------------------
    data_init = b""   # no initialized .data globals in this module

    out_dir = os.path.dirname(args.out)
    if out_dir:
        os.makedirs(out_dir, exist_ok=True)

    with open(args.out, "wb") as f:
        f.write(hdr)
        f.write(code_bytes)
        f.write(data_init)

    total_bytes = len(hdr) + len(code_bytes) + len(data_init)

    print(f"\n{'='*W}")
    print(f"  SUCCESS")
    print(f"  Output file  : {args.out}")
    print(f"  Header       : {len(hdr)} B")
    print(f"  Code region  : {len(code_bytes)} B  ({len(code_bytes)/1024:.1f} KB)")
    print(f"  .data_init   : {len(data_init)} B")
    print(f"  Total        : {total_bytes} B  ({total_bytes/1024:.1f} KB)")
    print(f"{'='*W}")
    print()
    print(f"  Next steps:")
    print(f"  1. Write {args.out} to external flash")
    print(f"     at address ADDR_MODULE_BOOTLOADER (module_id={args.id})")
    print(f"  2. Call loader_load_module(MODULE_BOOTLOADER) from firmware")
    print(f"  3. Call bootloader_run_stub() to execute OTA logic")
    print()

    if got_count > 0 and got_offset_in_code == 0:
        print("  NOTE: GOT was not patched (--ropi not yet enabled).")
        print("  Module will crash on first global variable access.")
        print("  Fix: add __ramfunc= to preprocessor, enable --ropi,")
        print("       rebuild, then run packager again.")
        print()


if __name__ == "__main__":
    main()