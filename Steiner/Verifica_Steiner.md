# Steiner | Riscontro dei sorgenti del 14 dicembre 2026

Il pacchetto segue la struttura dello ZIP ricevuto. Sono esclusi cache,
prodotti di compilazione, registri e impostazioni personali di Visual Studio.
Per il capitolo copiare C, Include, Python e i file di esempio in
ATP/Code/Steiner. I tagli dei listati C nel capitolo restano invariati.
Il capitolo e il PDF preesistenti non sono stati modificati.

## Risultati matematici

- Il file Terne_Differenza_verificate.txt e' il riferimento. Per 35 record
  su 21 ordini le due LUT riportavano come terzo elemento x+y oltre v/2.
  La differenza non orientata e' min(x+y,v-x-y). Ad esempio per v=99
  la terna differenza (11,39,49) produce la base (0,11,50). Corretto
  anche STS99.txt. Le prime due componenti e l'ordine restano invariati.
- Sui 19.995 ordini ammessi da 7 a 59.991 la libreria C partiziona
  1,...,(v-1)/2 in differenze distinte, riservando v/3 all'orbita corta
  quando v e' multiplo di tre. Il test esamina anche le cardinalita' e
  le congruenze. Non materializza i sistemi maggiori.
- Per tutti i 31 ordini della LUT si sono confrontati i blocchi C e
  Python in sequenza, 18.772 in tutto. Copertura di ogni coppia una
  volta, margini della matrice di incidenza e 13 CSV di riferimento
  verificati. Controllo diretto delle coppie anche per 997 e 999 in batch.
- Il validatore generico ammette gli STS di ordine 9. Il vincolo di
  ciclicita' esclude tale ordine dal generatore. I soli margini IM non
  provano la proprieta' di Steiner. Con b=v(v-1)/6 e blocchi di tre
  punti distinti, escludere coppie ripetute basta poiche' 3b=v(v-1)/2.
- QLCI.c invariato. Verificate tutte le celle per 5, 7, 13, 19, 21, 29
  contro la semisomma modulare con indici da zero e simboli da uno.

## Interventi operativi

- Ripristinati LIB_TEST e TEST. Corretti formati printf, limiti degli
  indici IM, gestione delle opzioni, azzeramento del flag delle differenze
  fra sessioni e uscita Python a fine input. Ridotto lo stack della IM C.
- Le verifiche Python respingono anche indici negativi, punti ripetuti,
  blocchi di lunghezza errata e indici fuori dominio. La CIM evita due
  insiemi ausiliari di coppie. Restano matrici dense, per uso didattico.
- Ripristinato il fine riga dopo l'intestazione del CSV di ordine 99
  nel progetto Visual Studio. Verificata la coincidenza col CSV rigenerato.
- I quattro generatori di header leggono Script/data, ricavata dalle
  differenze verificate. RefData contiene invece sistemi sviluppati.
  Provati Python, Tcl, Lua tramite texlua e MAWK. Compilando STSC_LUT.c
  con ogni header, TEST produce quattro uscite identiche all'originale
  con la LUT corretta. Rigenerare nella cartella Script.
- La soluzione VS usa un riferimento al progetto della libreria e un
  avviatore dei sorgenti Python comuni. Corretti percorsi e moduli nei
  batch. Usare il prompt sviluppatore MSVC recente e batch\\bldapp.bat.
  Verificati XML e avviatore Python. MSBuild, cl.exe e cmd.exe non sono
  stati eseguiti. Le metriche storiche nei commenti non sono ricalcolate.

## Riproduzione dei controlli principali

Dalla radice Steiner con GCC, Python 3 e NumPy, in una copia di lavoro.
La redirezione indicata vale per la shell POSIX e per cmd.exe.

```sh
gcc -O2 -std=c99 -IInclude Test/differenze.c C/STSC.c -o differenze.exe
./differenze.exe
gcc -O2 -std=c99 -DTEST C/STSC_LUT.c -o lut.exe
./lut.exe > lut.txt
python Test/terne.py lut.txt
gcc -std=c99 -IInclude C/STSC.c C/STSC_gen.c C/STSC_mode.c C/STSC_UI.c -o STSC_gen.exe
```

Per il confronto con RefData, eseguire STSC_gen.exe /test in una cartella
vuota. Il programma scrive 13 CSV. Confrontare ciascun file con il
corrispondente nome con suffisso _ref ignorando solo CRLF rispetto a LF.
