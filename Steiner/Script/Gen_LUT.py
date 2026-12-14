import os
import csv
from collections import defaultdict

def parse_csv_files(folder_path):
    """Legge tutti i file CSV nella cartella, ordinandoli lessicograficamente."""
    csv_files = sorted(f for f in os.listdir(folder_path) if f.endswith('.csv'))
    lut = []  # Lista per la LUT (v, td)
    terne = defaultdict(list)  # Dizionario per le terne
    
    for file_name in csv_files:
        file_path = os.path.join(folder_path, file_name)
        with open(file_path, newline='') as csvfile:
            reader = csv.reader(csvfile)
            header = next(reader)  # f"a,b,c,{v},{td}"
            v, td = int(header[3]), int(header[4])
            lut.append((v, td))
            for row in reader:
                a, b, c = map(int, row)
                terne[v].append((a, b, c))
    
            if (not 7 <= v <= 99 or v == 9 or v % 6 not in (1, 3)
                    or td != v // 6 or len(terne[v]) != td):
                raise ValueError(file_name)
    if not lut:
        raise ValueError("CSV assenti")
    return sorted(lut), terne

def generate_c_header(lut, terne, output_file="STSC_LUT.h"):
    """Genera l'header C contenente la LUT e la matrice di terne."""
    with open(output_file, "w") as f:
        f.write("""#ifndef _STS_Cyclic_h_
 #define _STS_Cyclic_h_

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>

#define MOD(a, b) (((a) % (b) + (b)) % (b))
#define INFTY UINT_MAX

#define MAX_V 100
#define MAX_TERNE 2000
#define MAX_DIFF 16
""")
        # LUT
        f.write(f"#define MAX_LUT {len(lut)}\n")
        f.write("const unsigned int LUT[MAX_LUT][2] = {\n")
        f.write(",\n".join(f"   {{{v}, {td}}}" for v, td in lut))
        f.write("\n};\n\n")
        
        # Struttura Terna_t
        f.write("typedef struct { unsigned int a, b, c; } Terna_t;\n\n")
        
        # Terne differenza
        f.write("const Terna_t TERNE_PELTESOHN[MAX_LUT][MAX_DIFF] = {\n")
        for v, _ in lut:
            f.write(f"   // v = {v}\n   {{")
            f.write(", ".join(f"{{{a}, {b}, {c}}}" for a, b, c in terne[v]))
            f.write("},\n")
        f.write("};\n\n#endif")

if __name__ == "__main__":
    folder_path = os.path.join(os.path.dirname(__file__), "data")
    lut, terne = parse_csv_files(folder_path)
    generate_c_header(lut, terne)
    print("STSC_LUT.h generato con successo!")
