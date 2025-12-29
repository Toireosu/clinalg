import math
from collections.abc import Callable

PRECISION = 1024
ROW_FOR_NEWLINE = 10
PATH = "../src/la_trig_internal.h"

def print_table(name: str, values: dict):
    str = "\n// " + name + " table\n"
    str += "static float " + name + "_table[" + PRECISION.__str__() + "] = {"
    for index in range(0, len(values)):    
        if index % ROW_FOR_NEWLINE == 0:
            str += '\n\t'
        str += values[index].__str__() + ", "

    str += "\n};\n"

    return str

def calculate_table(length: range, function: Callable, r: float):
    values = []
    for i in length:
        values.append(function(r * i / length.stop))

    return values

def generate_header(precision: int): 
    return f"""#ifndef LA_TRIG_INTERNAL_H
#define LA_TRIG_INTERNAL_H\n
// -------------------- Precalculated Trigonometri Tables -------------------
// PRECISION: {precision}                                                  
// generated with Python                                                  
// --------------------------------------------------------------------------\n

#define LA_TRIG_PRECISION {precision}

"""

def generate_end():
    return f"""\n#endif"""

def main():
    str = generate_header(PRECISION)

    str += print_table("sin", calculate_table(range(0, PRECISION), math.sin, 2 * math.pi))
    str += print_table("cos", calculate_table(range(0, PRECISION), math.cos, 2 * math.pi))
    
    str += generate_end()

    with open(PATH, mode = "w", encoding = "ASCII") as file:
        file.write(str)

    print("Wrote: \n")
    print(str)
    print(f"\nto {PATH}.")


if __name__ == '__main__':
    main()