# Lotto - A Titolo Provvisorio, C03

Il catalogo costruisce sette cinquine su dieci punti. Il validatore
esamina le 210 quaterne. Il capitolo dimostra il limite inferiore.
La descrizione originale del contratto e' in README_C.md.

## Visual Studio

Nel Developer Command Prompt, dalla cartella Lotto, eseguire

    cl /nologo /TC /W4 /O2 lotto.c lotto_10_5_4_3.c lotto_test.c /Fe:lotto_test.exe
    lotto_test.exe
    cl /nologo /TC /W4 /O2 lotto.c lotto_10_5_4_3.c lotto_demo.c /Fe:lotto_demo.exe
    lotto_demo.exe

## Clang e Borland

    clang -std=c90 -pedantic-errors -Wall -Wextra -O2 lotto.c lotto_10_5_4_3.c lotto_test.c -o lotto_test
    clang -std=c90 -pedantic-errors -Wall -Wextra -O2 lotto.c lotto_10_5_4_3.c lotto_demo.c -o lotto_demo

Con il compilatore classico da prompt configurato

    bcc32 -elotto_test.exe lotto.c lotto_10_5_4_3.c lotto_test.c
    bcc32 -elotto_demo.exe lotto.c lotto_10_5_4_3.c lotto_demo.c

Con GCC sostituire clang con gcc. Su Linux eseguire ./lotto_test e
./lotto_demo. Tenere separati i due file con main.

## Riscontro

Il test deve scrivere "All lotto tests passed." Il demo numera i blocchi
da B0 a B6. Nel capitolo gli stessi blocchi vanno da B1 a B7.

    python Verifica_C03.py

Il controllo indipendente richiede Python 3.9 o successivo e la sola
libreria standard. Controlla il caso del capitolo, i complementi, i
testimoni, le simmetrie e le classi di tracce su sei etichette.
Non legge l'output del demo. I dati sono trascritti dalla matrice.

Provati GCC e Clang (Zig cc) su Linux. Verificata anche la sola
compilazione per Windows x64 GNU con Zig cc. I comandi per Visual Studio
e Borland sono forniti per il riscontro nativo sulla workstation.
