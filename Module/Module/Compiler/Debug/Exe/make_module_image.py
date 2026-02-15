import struct
import sys
import os

# ==========================================================
# CONFIGURATION
# ==========================================================

INPUT_FILE  = "module.bin"
OUTPUT_FILE = "module_image.bin"

MAGIC      = 0x4D4D
MODULE_ID  = 0

# Change per module
FUNC_COUNT = 4

HEADER_SIZE = 12
FUNC_ENTRY_SIZE = 4
FUNC_TABLE_SIZE = FUNC_COUNT * FUNC_ENTRY_SIZE


# ==========================================================
# CRC16-CCITT
# ==========================================================

def crc16(data: bytes) -> int:
    crc = 0xFFFF

    for b in data:
        crc ^= (b << 8)

        for _ in range(8):
            if crc & 0x8000:
                crc = ((crc << 1) ^ 0x1021) & 0xFFFF
            else:
                crc = (crc << 1) & 0xFFFF

    return crc


# ==========================================================
# MAIN
# ==========================================================

def main():

    if not os.path.exists(INPUT_FILE):
        print("ERROR: module.bin not found")
        return


    # Read full module
    with open(INPUT_FILE, "rb") as f:
        full = f.read()


    full_size = len(full)

    if full_size <= FUNC_TABLE_SIZE:
        print("ERROR: module.bin too small")
        return


    # Split code and function table
    code_size = full_size - FUNC_TABLE_SIZE

    code = full[:code_size]
    func_table = full[code_size:]


    # Compute CRC of code ONLY
    crc = crc16(code)


    # Build header
    header = struct.pack(
        "<HHHBBI",
        MAGIC,
        code_size,
        crc,
        FUNC_COUNT,
        MODULE_ID,
        0
    )


    # Write final image
    with open(OUTPUT_FILE, "wb") as f:
        f.write(header)
        f.write(code)
        f.write(func_table)


    # Debug info
    print("========================================")
    print("Module image created successfully")
    print("========================================")
    print("Input file      :", INPUT_FILE)
    print("Output file     :", OUTPUT_FILE)
    print("")
    print("Header size     :", HEADER_SIZE)
    print("Code size       :", code_size)
    print("Func table size :", FUNC_TABLE_SIZE)
    print("Total size      :", HEADER_SIZE + full_size)
    print("")
    print("Func table offset:", HEADER_SIZE + code_size)
    print("")
    print("CRC16           :", hex(crc))
    print("Magic           :", hex(MAGIC))
    print("Module ID       :", MODULE_ID)
    print("Func count      :", FUNC_COUNT)
    print("========================================")


# ==========================================================

if __name__ == "__main__":
    main()
