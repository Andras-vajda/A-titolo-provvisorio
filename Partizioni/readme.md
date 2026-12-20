# A Titolo Provvisorio · C05 · Partizioni

Sette eseguibili C99 indipendenti. Dalla directory di questo file, con
Visual Studio 2022 e CMake, aprire il prompt per sviluppatori ed eseguire

    cmake -S . -B build -G "Visual Studio 17 2022" -A x64
    cmake --build build --config Release
    ctest --test-dir build -C Release --output-on-failure

Per Clang o GCC, in una directory di build distinta

    cmake -S . -B build-clang -DCMAKE_C_COMPILER=clang
    cmake --build build-clang
    ctest --test-dir build-clang --output-on-failure

Con Embarcadero Clang usare un progetto console C per sorgente, definendo
TEST per Hpart.c. Occorre un runtime con stdbool.h, snprintf, %zu e %llu.
Con i binari in una cartella comune si puo' eseguire direttamente

    python verifica.py percorso_della_cartella
    python riscontro.py

Python 3.9+ senza -O e senza dipendenze esterne per i controlli.
Il primo confronta le uscite effettive con enumerazioni e tabelle autonome.
Il secondo verifica le identita' con Bareiss, somme multinomiali e ricorrenze.
Il solo esempio numerico GPN.py richiede NumPy e SciPy.

- AccAsc stampa entrambe le enumerazioni per 5, 12, 32. Conviene redirigere
  l'uscita su file. Il vettore e' indicizzato da 1 e ammette n da 1 a 127.
- Susy77 risolve il quesito 964. Hpart e' il generatore H generico
  con 2 <= m <= 14, n >= m e limite superiore u.
- IntPart stampa P(1)..P(22). Malenfant produce la tabella Dq fino a 50.
- gen_GPN scrive sullo standard output un header con 204 valori positivi.
  gpn_part usa gpn_table.h e confronta GP, P e Dq fino a 56.
- partitions.py contiene il generatore ricorsivo. In J caricare parts.ijs
  e valutare parts 6. EnumParts.lst e' un listato testuale COMAL 80.

I limiti delle tabelle fanno parte degli esempi. Non basta aumentare
le dimensioni degli array per estenderne in sicurezza il dominio.
Collaudo Linux GCC e Clang. Per Windows x64 verificata la sola generazione
di oggetti con Clang. Da eseguire MSVC nativo, Embarcadero, J e COMAL 80.
