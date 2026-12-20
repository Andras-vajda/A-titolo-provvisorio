# Cyclic Steiner triple systems

Source code for *Design combinatori: un primo assaggio*, Chapter 1 of
*A Titolo Provvisorio*. The examples construct one cyclic Steiner triple
system for each supported order. They do not enumerate isomorphism classes.

An STS(v) consists of triples on v points. Each unordered pair of distinct
points occurs exactly once. There are v(v-1)/6 triples, and each point
occurs in (v-1)/2 triples. Points are numbered from 0 to v-1.

## Choose a generator

All three ranges require v congruent to 1 or 3 modulo 6 and exclude 9.
An STS(9) exists but has no cyclic realization.

| Implementation | Orders | Method |
| --- | --- | --- |
| [Python](Python/STSC_LUT.py) and [C](C/STSC_LUT.c) examples | 7 to 99 | Precomputed difference triples |
| [C application](C/readme.md) | 7 to 999 | Parametric construction, interactive and batch modes |
| [C library](Include/readme.md) | 7 to 59991 | Direct access to difference triples and full systems |

The difference family has floor(v/6) triples. When v is 3 modulo 6,
a short orbit supplies the remaining v/3 blocks. Constructing the
difference family takes linear time. Emitting the full system takes
quadratic time. At the library limit, a full system has 599,810,015
triples. Check available memory before allocating the output array.
The library reuses static storage for differences. Copy the data before
another call and serialize access to shared storage.

## Visual Studio first

Run commands from this directory. Use [Visual Studio 2022](VS_Solution/readme.md)
with v143, Desktop development with C++, a Windows SDK supporting C17
and the x64 Native Tools Command Prompt. The C projects and the batch
build both select C17. For a build without the Python IDE project use

```bat
call batch\bldapp.bat
STSC_gen.exe /help
py -3 -m pip install numpy
py -3 Test\verifica.py --app STSC_gen.exe
```

The runner uses cl on Windows. It also checks the executable passed
with --app against the same CSV and pair tests as its own build.
To test an IDE build, pass the path to its STSC_gen.exe instead.
The Python example runs with `py -3 Python\STSC_LUT.py`. Try 7 for
seven triples and 21 pairs. Enter 0 to exit Python or 1 to exit the C LUT.

## Clang and Embarcadero

Select one driver from its configured command prompt. The clang-cl
path uses the MSVC command syntax. The other drivers use C99 options.

```bat
py -3 Test\verifica.py --cc clang-cl
py -3 Test\verifica.py --cc clang
py -3 Test\verifica.py --cc bcc64x
py -3 Test\verifica.py --cc bcc32x
```

The Embarcadero profiles are candidates for native validation.
They target the Clang-based X drivers. Classic BCC32 and the BCC32C
command syntax require separate treatment. A Clang cross-build alone
does not validate another vendor's runtime or linker.

## Other builds

On Linux install NumPy for Python 3 and use `python3 Test/verifica.py`
for Clang or `python3 Test/verifica.py --cc gcc` for GCC.

Run the following example in a fresh output directory. The application
writes files in the current directory and may overwrite existing CSV files.

```bat
mkdir example-output
cd example-output
..\STSC_gen.exe /batch 13 15
cd ..
```

The example writes STSC_0013.csv and STSC_0015.csv. The first record
contains the column names a,b,c followed by the order and block count.
Each subsequent record contains three point labels.

## Reproduce the checks

The [test runner](Test/verifica.py) builds in a temporary directory.
It requires Python 3, NumPy and a compiler on PATH. It stops on the first
failure and returns a nonzero exit status. No existing CSV is overwritten.

| Check | Scope |
| --- | --- |
| [Difference partitions](Test/differenze.c) | All 19,995 supported library orders, without expanding the systems |
| [C and Python lookup tables](Test/terne.py) | 31 orders, 18,772 blocks, identical sequences and exact pair coverage |
| Application in /test mode | 13 [reference files](RefData), compared after normalizing line endings, then checked for pair coverage |
| Application in /batch mode | All 496,506 pairs at order 997 and all 498,501 pairs at order 999 |

The incidence matrix check (IM) verifies row and column sums. The pair
check (CIM) verifies the Steiner property. For example, take all seven
translates of {0,1,2} modulo 7. Every margin is 3, yet {0,1} occurs twice
and {0,3} never occurs. The regression test includes this example.

## Further examples and documentation

- [Python routines and CSV verification](Python/readme.md)
- [C API and allocation example](Include/readme.md)
- [Table generation with Python, Lua, Tcl and AWK](Script/readme.md)
- [Additional C example on Latin squares](C/QLCI.c)

## License

The source code is distributed under the [MIT License](LICENSE).
