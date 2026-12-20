# Visual Studio Solution for Steiner Triple Systems

This directory contains a Visual Studio solution for building and running the Steiner Triple Systems (STS) generator on Windows.

## Solution Structure

The solution (`VS_Solution.sln`) contains the following projects:

- **STSC** (STSC_lib folder): Static library project implementing the core STS generation functionality
- **STSC_gen**: Console application for generating STS with various options
- **STSC_LUT**: Python project with the Python implementation of the STS generator

## STSC_lib Project

This project builds a static library (`STSC.lib`) that implements the core functionality for generating Steiner Triple Systems.

### Files

- STSC.c: Implementation of the STS generation functions
- STSC.h: Header file defining the library interface
- Peltesohn.h: Header file containing lookup tables of difference triples

### Build Output

When built, this project produces `STSC.lib` under the `LIB` directory of the repository.

## STSC_gen Project

This project builds a console application (`STSC_gen.exe`) that provides a user-friendly interface for generating STS.

### Files

- STSC_gen.c: Core implementation of the application
- STSC_mode.c: Implementation of different operation modes (interactive, batch, test)
- STSC_UI.c: User interface functions
- STSC_gen.h: Header file defining application structures and functions

### Features

- Interactive mode for generating single STS instances
- Batch mode for generating multiple STS over a range of v values
- Test mode for generating 13 CSV files for comparison
- CSV export functionality

### Usage

The application supports the following command-line arguments:

```
STSC_gen                  # Interactive mode
STSC_gen /help               # Help mode
STSC_gen /test            # Test mode
STSC_gen /batch min max   # Batch mode for v in [min, max]
```

Run in a new directory to avoid overwriting existing CSV files.

## STSC_LUT Project

This is a Python project containing the Python implementation of the STS generator.

### Files

- STSC_LUT.py: Main Python implementation of the STS generator

### Purpose

This project is included in the solution to provide access to the Python implementation from within Visual Studio, enabling easy comparison between the C and Python implementations.

## Building the solution

Use Visual Studio 2022 with the v143 toolset, Desktop development with
C++ and a Windows SDK with C17 support. The Python workload is only
needed for the Python project. Select STSC_gen as the startup project.
The STSC project produces LIB/Platform/Configuration/STSC.lib for
Debug and Release, on Win32 and x64. STSC_gen references STSC directly.

From the Steiner directory in an x64 Native Tools Command Prompt, the
following builds the C projects independently of the Python project.

```bat
msbuild VS_Solution\STSC_gen\STSC_gen.vcxproj /t:Build /p:Configuration=Release /p:Platform=x64
```

For the batch build and regression suite see the [root guide](../readme.md).
