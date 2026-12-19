# Frobenius — A Titolo Provvisorio, C02

Quattro implementazioni del problema delle monete di Frobenius.
Dati interi positivi con MCD globale 1 si cerca il massimo intero
che non si ottiene sommando, con ripetizioni, i tagli assegnati.
Se fra i tagli compare 1 si adotta la convenzione g = -1.

## Visual Studio

Dal prompt x64 Native Tools per Visual Studio 2022, con strumenti C++
e Windows SDK compatibile con C17, nella directory di questo file

```bat
call build_vs.bat
bin\Frobenius.exe
py -3 -m pip install numpy
call run_tests.bat
```

La build diretta usa cl e produce quattro eseguibili in bin.
Il test C include casi di errore deliberati. Fa fede il riepilogo
finale, con 23 successi, e il codice di uscita. Per generare la
soluzione Visual Studio tramite CMake 3.21 o successivo usare
`call cr8_vs_prj.bat`. Gli eseguibili di questa seconda build sono in
`build\vs\Release`. Per confrontarli con Python usare
`py -3 verifica.py --c build\vs\Release\confronto.exe`.

## Clang ed Embarcadero

Nel prompt configurato per il compilatore scelto, eseguire una delle
righe seguenti. Ogni build diretta sostituisce i programmi in bin.

```bat
call build_borland.bat clang-cl
call build_borland.bat clang
call build_borland.bat bcc64x
call build_borland.bat bcc32x
```

Senza argomento lo script seleziona bcc64x. I profili Embarcadero
sono destinati ai driver X basati su Clang e richiedono collaudo
nativo. Il BCC32 storico usa una diversa interfaccia. In PowerShell
si puo' usare ad esempio `.\build.ps1 -Compiler cl`.
Nessuno script cambia la toolchain Rust predefinita.

## Clang o GCC su Linux

```sh
cmake -S . -B build -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
python3 -m pip install numpy
python3 verifica.py --c build/confronto
```

Per GCC sostituire clang con gcc e usare una directory di build distinta.

## Mappa dei sorgenti

| File | Metodo |
| --- | --- |
| [Frobenius.c](Frobenius.c) | C99 autonomo, formula per due tagli e rilassamento a punto fisso |
| [Frobenius_solver.py](Frobenius_solver.py) | Python 3.9 o successivo, cicli sui residui, crivello NumPy, invarianti |
| [Frobenius_num.rs](Frobenius_num.rs) | Rust 2021, cicli con BigInt e crivello bitvec |
| [Frobenius.hs](Frobenius.hs) | Haskell, punto fisso con Map, crivello ST e invarianti |
| [test_frobenius.c](test_frobenius.c) | Casi noti, errori e limiti di rappresentazione |
| [bench_frobenius.c](bench_frobenius.c) | Otto esempi di misurazione |
| [verifica.py](verifica.py) e [confronto.c](confronto.c) | Riscontro indipendente per somme crescenti |

Per i limiti numerici, le prove incrociate e le istruzioni Rust e
Haskell si veda [usage.md](usage.md).

M.A.W. 1968 · [Licenza MIT](LICENSE)
