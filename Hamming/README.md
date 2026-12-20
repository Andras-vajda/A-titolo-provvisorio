# ATP VIII | Distanza di Hamming

## Visual Studio

Nel Developer Command Prompt x64, dalla cartella Hamming, eseguire
`build_msvc.cmd`. Servono il compilatore C con /std:c11, il relativo SDK
e Python 3.9 o successivo nel PATH. Il comando produce i tre eseguibili
e avvia verify.py. Il test si puo' ripetere con `python verify.py`.

## Clang, Embarcadero e GCC

Con make eseguire `make clean && make CC=clang check` oppure
`make clean && make CC=gcc check`. Per un frontend Embarcadero basato
su Clang, configurare un progetto console C per ciascun file, con
supporto C11, inttypes.h, strtoumax e %zu. Riunire gli eseguibili nella
stessa directory e indicarla a verify.py come unico argomento.
Il vecchio compilatore Borland C++ non e' stato collaudato.

## Esempi Windows

| Comando | Risultato |
|---|---|
| ksubset_DL.exe 3 6 | Centro e nove vicini, elementi da 1 |
| Hamming_DL.exe 6 3 | Classe casuale e visita completa per classi |
| Knuth.exe 3 6 | T, R e Gosper, indici da 0 |
| python Python/Hamming.py | Due esempi e sessione interattiva |
| python Python/Gray.py | Visita radiale con uno scambio per passo |

Attenzione all'ordine dei parametri. Hamming_DL riceve n k, gli altri
due ricevono k n. La fase casuale sceglie una distanza positiva a scopo
dimostrativo. Per il confronto esaustivo verify.py legge la seconda fase.
Le dimensioni massime ammesse dagli eseguibili possono generare volumi di
stampa enormi. Iniziare dagli esempi della tabella.

Gray.py usa ricorsione e insiemi espliciti a scopo didattico. La funzione
radial(universe, base) emette coppie (distanza di Johnson, frozenset).
Il costo dello scambio combinatorio va distinto da quello delle copie.

## Collaudo

Linux x86-64, GCC e Clang tramite Zig cc. Prove GCC con ASan e UBSan,
rilevamento delle perdite disattivato. Oggetti Windows x64 ottenuti con
target GNU, senza esecuzione nativa su Windows. MSVC e Borland restano
da verificare. Test esaustivi sugli ordini fino a 14 nei domini ammessi,
casi aggiuntivi (n,k) = (64,3), (17,16), (32,2), (64,32) secondo programma.
Per la licenza del codice vedere LICENSE.txt.
