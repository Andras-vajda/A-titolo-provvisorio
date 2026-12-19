# Esempi e collaudo

## Esempio del capitolo

```text
Caso n=2: g(3,5) = 7
Caso n=3: g(3,5,7) = 4
McNugget number: g(6,9,20) = 43
```

In Python, dalla cartella dei sorgenti

```python
from Frobenius_solver import FrobeniusSolver

s = FrobeniusSolver()
assert s.solve([6, 9, 20]) == 43
d = s.semigroup_invariants([6, 9, 20])
assert d["apery_set"] == [0, 49, 20, 9, 40, 29]
assert d["conductor"] == 44 and d["genus"] == 22
assert d["symmetric"]
```

La posizione r nella lista contiene il minimo rappresentabile
con resto r modulo 6. Il piu' grande di questi minimi e' 49.
Sottraendo 6 si trova l'ultimo buco, 43.

## C e Python

Compilare ciascun programma C separatamente. Test, benchmark e confronto
includono Frobenius.c con FROBENIUS_NO_MAIN. Aggiungere anche il file
principale alla stessa unita' di link duplicherebbe le definizioni.

I tagli C sono uint32_t. Il risultato deve entrare in int32_t.
Per conservare la firma del listato, -1 indica sia il caso con
unita' sia un errore. In caso di errore si scrive anche su stderr.
Il rilassamento richiede almeno due voci e 8 byte per classe di
resto. La verifica della dimensione precede malloc. Su sistemi con
memoria virtuale conviene scegliere a priori istanze compatibili
con la RAM disponibile.

```bat
py -3 Frobenius_solver.py 6 9 20
py -3 Frobenius_solver.py --test
py -3 verifica.py --c bin\confronto.exe
call run_benchmarks.bat
```

Il controllo indipendente scandisce gli interi finche' trova tanti
valori consecutivi raggiungibili quanti sono i resti modulo il taglio
minimo. A quel punto si puo' sempre sommare quest'ultimo.
I 8970 casi comprendono le righe di test_cases.txt, sei casi mirati
e tutti i sottoinsiemi coprimi di cardinalita' da 2 a 5 di {2,...,18}.
Alcuni esempi ricorrono anche nella scansione esaustiva.
Il controllo confronta g, conduttore, genere, simmetria e tabella di
Apery in Python. Con --c controlla anche g in C. Su un caso con
UINT32_MAX e' atteso il rifiuto del crivello per il limite di memoria.

Il modulo Python ammette 100 tagli distinti, al massimo 10 milioni
di residui per la tabella e una soglia di 50 milioni per il crivello.
Queste soglie non garantiscono la disponibilita' di memoria.
La tabella di NumPy usa un booleano per posizione. Il benchmark C
misura medie con clock() e non consente confronti diretti fra macchine.

## Rust e Haskell

```bat
cargo run --release -- --test
cargo run --release -- 6 9 20
cargo run --release -- --benchmark 6 9 20
ghc -O2 -main-is Frobenius.main Frobenius.hs -o frobenius_hs.exe
.\frobenius_hs.exe
```

Cargo usa il sorgente nella radice indicato nel manifest. Il primo
avvio puo' richiedere il download delle dipendenze. BigInt riguarda
l'aritmetica dei valori. Gli indici del crivello restano di macchina.
Per GHC occorrono base, array e containers. Il modulo si chiama
Frobenius e il suo main esegue test e benchmark. Durante la build
diretta Windows con bin gia' popolata, `call run_tests.bat all`
aggiunge Rust e Haskell ai controlli C e Python, quindi
`call run_benchmarks.bat all` esegue anche i relativi esempi.
