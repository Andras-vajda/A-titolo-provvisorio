# C Implementation for Steiner Triple Systems

This directory contains the C implementation of the Steiner Triple Systems (STS) generator using the Heffter-Peltesohn method.

## Files

- **STSC_LUT.c**: Standalone implementation of the STS generator using precomputed difference triples
- **STSC_gen.c**: Core implementation for the STSC_gen executable, which serves as the main entry point for the STS generator
- **STSC.c**: Core library implementation of the STS generation functions

## STSC_LUT.c

This file provides a complete, standalone implementation of the Steiner Triple System generator using the Heffter-Peltesohn method with precomputed difference triples stored in lookup tables. It's designed to be educational and straightforward to understand.

### Features

- Supports all valid orders v where v is congruent to 1 or 3 (mod 6), v >= 7, excluding v = 9
- Generates Steiner Triple Systems up to v = 99
- Uses the elegant Heffter-Peltesohn cyclic method
- Checks the row and column sums of the incidence matrix

### Compilation

From the C directory in a Visual Studio Native Tools Command Prompt

```bat
cl /nologo /TC /std:c17 /utf-8 /O2 STSC_LUT.c
```

With Clang or GCC

```bash
clang -std=c99 STSC_LUT.c -o stsc_lut
```

### Usage

```bash
./stsc_lut
```

The program will prompt you to input a value for v. It will then generate an STS of order v and display the results.

## STSC_gen.c

This file implements the core logic for the STSC_gen executable, which is a more feature-rich implementation of the STS generator.

### Features

- Supports interactive, batch, and test modes
- Can save generated systems to CSV files
- Supports command-line arguments for automation
- Uses the library approach for modularity

### Usage Modes

The executable supports several modes of operation:

- **Interactive Mode**: Default mode that prompts the user for input
- **Batch Mode**: Generates STS for a range of v values (e.g., `/batch 7 99`)
- **Test Mode**: Writes 13 CSV files for comparison with RefData (`/test`)
- **Help Mode**: Displays usage instructions (`/help`)

## Building the Complete Application

For the complete application with all features, it's recommended to use the Visual Studio solution provided in the `VS_Solution` directory. The solution properly links all dependencies and includes additional features like batch processing and verification.

For the MSVC batch build, run `call batch\bldapp.bat` from the Steiner directory. From this C folder use Clang or replace clang with gcc.

```sh
clang -O2 -std=c99 -I../Include STSC.c STSC_gen.c STSC_mode.c STSC_UI.c -o STSC_gen
```

## Dependencies

- C99 compliant compiler
- Standard C libraries (stdio.h, stdlib.h, string.h)

## Notes on Implementation

The implementation follows the Heffter-Peltesohn method described in the main article. The key steps are:

1. Select precomputed difference triples for the given value of v
2. Generate base triples from these difference triples
3. Generate all v cyclic shifts of each base triple
4. For v is congruent to 3 (mod 6), add a "short orbit" of additional triples
5. To verify pair multiplicities independently, run `Test/terne.py` on the C test output as documented in the root README.

Generating one full orbit takes Theta(v) time. Emitting all v(v-1)/6 triples takes Theta(v^2) time. Checking the dense incidence matrix takes Theta(v^3) time. Correct margins alone do not prove the Steiner property.