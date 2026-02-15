import struct
import os

MAP_FILE    = "Compiler/Debug/List/V94XX.map"
BIN_FILE    = "Compiler/Debug/Exe/module.bin"
OUTPUT_FILE = "Compiler/Debug/Exe/module_image.bin"

MAGIC     = 0x4D4D
MODULE_ID = 0


# ============================================================
# CRC16
# ============================================================

def crc16(data):

    crc = 0xFFFF

    for b in data:

        crc ^= (b << 8)

        for _ in range(8):

            if crc & 0x8000:
                crc = ((crc << 1) ^ 0x1021) & 0xFFFF
            else:
                crc = (crc << 1) & 0xFFFF

    return crc


# ============================================================
# Parse IAR map file correctly
# ============================================================

def parse_map_file(path):

    code_addr  = None
    code_size  = None
    table_addr = None
    table_size = None

    with open(path, "r") as f:

        for line in f:

            line = line.strip()

            # Only match real section lines
            if line.startswith(".module_code"):

                parts = line.split()

                # Expected format:
                # .module_code ro code 0x0003c000 0x2e keypad.o

                code_addr = int(parts[3], 16)
                code_size = int(parts[4], 16)


            elif line.startswith(".module_func_table"):

                parts = line.split()

                table_addr = int(parts[2], 16)
                table_size = int(parts[3], 16)


    if code_addr is None:
        raise Exception("ERROR: .module_code not found")

    if table_addr is None:
        raise Exception("ERROR: .module_func_table not found")


    return code_addr, code_size, table_addr, table_size


# ============================================================
# Build module image
# ============================================================

def main():

    print("Reading MAP file...")

    code_addr, code_size, table_addr, table_size = parse_map_file(MAP_FILE)

    print("Code address :", hex(code_addr))
    print("Code size    :", code_size)

    print("Table address:", hex(table_addr))
    print("Table size   :", table_size)


    print("\nReading BIN file...")

    with open(BIN_FILE, "rb") as f:
        full = f.read()


    expected = code_size + table_size

    if len(full) < expected:
        raise Exception("ERROR: BIN file too small")


    code  = full[0:code_size]
    table = full[code_size:code_size + table_size]


    crc = crc16(code)

    func_count = table_size // 4


    print("\nBuilding header...")
    print("CRC         :", hex(crc))
    print("Functions   :", func_count)


    header = struct.pack(
        "<HHHBBI",
        MAGIC,
        code_size,
        crc,
        func_count,
        MODULE_ID,
        0
    )


    print("\nWriting output file...")

    with open(OUTPUT_FILE, "wb") as f:

        f.write(header)
        f.write(code)
        f.write(table)


    print("\nSUCCESS")
    print("Output:", OUTPUT_FILE)


# ============================================================

if __name__ == "__main__":
    main()
