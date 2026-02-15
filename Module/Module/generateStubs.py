import re
import sys
import os


# ============================================================
# Convert module function name to API name
# ============================================================

def api_name(name):

    parts = name.split("_")

    return "_".join(p.capitalize() for p in parts)


# ============================================================
# Extract parameter names only
# "uint32_t timeout, bool enable"
# → "timeout, enable"
# ============================================================

def extract_param_names(param_string):

    param_string = param_string.strip()

    if param_string == "" or param_string == "void":
        return ""

    params = param_string.split(",")

    names = []

    for p in params:

        p = p.strip()

        name = p.split()[-1]

        name = name.replace("*", "")

        names.append(name)

    return ", ".join(names)


# ============================================================
# Parse module.h
# ============================================================

def parse_header(header_file):

    with open(header_file, "r") as f:

        text = f.read()

    # matches:
    # uint8_t keypad_get_key(void);
    # bool keypad_init(void);
    # void keypad_set_beep(bool enable);

    pattern = r'([a-zA-Z0-9_\*\s]+?)\s+(keypad_[a-zA-Z0-9_]+)\s*\((.*?)\);'

    matches = re.findall(pattern, text)

    functions = []

    for ret, name, params in matches:

        functions.append({

            "return": ret.strip(),
            "name": name.strip(),
            "params": params.strip()

        })

    return functions


# ============================================================
# Generate stub files
# ============================================================

def generate(header_file, module_symbol):

    functions = parse_header(header_file)

    base = os.path.splitext(os.path.basename(header_file))[0]

    output_h = base + "_stub.h"
    output_c = base + "_stub.c"


    # ========================================================
    # Generate header
    # ========================================================

    guard = base.upper() + "_STUB_H"

    with open(output_h, "w") as h:

        h.write(f"#ifndef {guard}\n")
        h.write(f"#define {guard}\n\n")

        h.write("#include <stdint.h>\n")
        h.write("#include <stdbool.h>\n\n")

        for f in functions:

            api = api_name(f["name"])

            h.write(f'{f["return"]} {api}({f["params"]});\n')

        h.write("\n#endif\n")


    # ========================================================
    # Generate source
    # ========================================================

    with open(output_c, "w") as c:

        c.write('#include "loader.h"\n')
        c.write(f'#include "{output_h}"\n\n')

        c.write(f"#define MODULE_ID {module_symbol}\n\n")

        for index, f in enumerate(functions):

            api = api_name(f["name"])

            param_names = extract_param_names(f["params"])

            c.write(f'{f["return"]} {api}({f["params"]})\n')
            c.write("{\n")

            c.write("    if (!loader_is_loaded(MODULE_ID))\n")
            c.write("        loader_load_module(MODULE_ID);\n\n")

            c.write(f'    typedef {f["return"]} (*func_t)({f["params"]});\n')

            c.write(f'    func_t f = (func_t)loader_get_function(MODULE_ID, {index});\n\n')

            if f["return"] != "void":

                c.write(f"    if (f) return f({param_names});\n")
                c.write("    return 0;\n")

            else:

                c.write(f"    if (f) f({param_names});\n")

            c.write("}\n\n")


    print("Generated successfully:")
    print(" ", output_h)
    print(" ", output_c)


# ============================================================
# Main
# ============================================================

def main():

    if len(sys.argv) != 3:

        print("Usage:")
        print("python generate_stubs.py module.h MODULE_KEYPAD")
        return

    header_file = sys.argv[1]
    module_symbol = sys.argv[2]

    generate(header_file, module_symbol)


main()
