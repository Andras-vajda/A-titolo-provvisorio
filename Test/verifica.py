"""Compila e collauda i generatori in una directory temporanea."""
import argparse
import csv
import os
from itertools import combinations
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]


def controlla(file_csv, v):
    """Conta ogni coppia senza dipendere dall'ordine delle terne."""
    b = v * (v - 1) // 6
    viste = bytearray(v * v)
    with file_csv.open(newline="") as fp:
        righe = csv.reader(fp)
        if next(righe, None) != ["a", "b", "c", str(v), str(b)]:
            raise ValueError(f"{file_csv.name} - intestazione errata")
        n = 0
        for n, riga in enumerate(righe, 1):
            x, y, z = sorted(map(int, riga))
            if not 0 <= x < y < z < v:
                raise ValueError(f"{file_csv.name} - terna {n} non valida")
            for i, j in combinations((x, y, z), 2):
                k = v * i + j
                if viste[k]:
                    raise ValueError(f"STS({v}) - coppia ripetuta {(i, j)}")
                viste[k] = 1
        if n != b or sum(viste) != v * (v - 1) // 2:
            raise ValueError(f"STS({v}) incompleto")
    print(f"STS({v}) - {b} terne, {3*b} coppie verificate")


def verifica(d, cc, app):
    def esegui(*args, **kw):
        subprocess.run(args, cwd=d, check=True, **kw)

    def compila(nome, sorgenti, test=False):
        exe = d / (nome + ".exe")
        if cc in ("cl", "clang-cl"):
            opzioni = ["/nologo", "/TC", "/std:c17", "/utf-8", "/O2", "/I" + str(ROOT / "Include"),
                       "/Fe" + str(exe)]
            if test:
                opzioni.append("/DTEST")
        else:
            opzioni = ["-O2", "-std=c99", "-Wall", "-Wextra",
                       "-I", ROOT / "Include", "-o", exe]
            if test:
                opzioni.append("-DTEST")
        esegui(cc, *opzioni, *(ROOT / f for f in sorgenti))
        return exe

    compila("QLCI", ["C/QLCI.c"])
    compila("STSC_LUT", ["C/STSC_LUT.c"])
    esegui(compila("differenze", ["Test/differenze.c", "C/STSC.c"]))
    lut = compila("lut", ["C/STSC_LUT.c"], test=True)
    dati = d / "lut.txt"
    with dati.open("wb") as fp:
        esegui(lut, stdout=fp)
    esegui(sys.executable, "-B", ROOT / "Test/terne.py", dati)
    gen = compila("STSC_gen", ["C/STSC.c", "C/STSC_gen.c",
                               "C/STSC_mode.c", "C/STSC_UI.c"])
    collauda(d, gen)
    if app is not None:
        prova = d / "esterna"
        prova.mkdir()
        collauda(prova, app.resolve())


def collauda(d, gen):
    def esegui(*args, **kw):
        subprocess.run(args, cwd=d, check=True, **kw)

    print("Generatore:", gen)
    esegui(gen, "/test", stdout=subprocess.DEVNULL)
    ref = {f.name.replace("_ref", ""): f for f in
           (ROOT / "RefData").glob("*_ref.csv")}
    if len(ref) != 13 or set(ref) != {f.name for f in d.glob("*.csv")}:
        raise ValueError("Elenco dei CSV inatteso")
    for nome, f in sorted(ref.items()):
        if f.read_text() != (d / nome).read_text():
            raise ValueError(f"Dati discordanti in {nome}")
        controlla(d / nome, int(nome[5:9]))
    print("13 CSV conformi ai riferimenti")
    esegui(gen, "/batch", "997", "999", stdout=subprocess.DEVNULL)
    for v in (997, 999):
        controlla(d / f"STSC_{v:04d}.csv", v)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default="cl" if os.name == "nt" else "clang",
                        choices=["cl", "clang-cl", "clang", "bcc64x",
                                 "bcc32x", "gcc"])
    parser.add_argument("--app", type=Path,
                        help="Collauda anche il generatore gia compilato")
    args = parser.parse_args()
    with TemporaryDirectory() as tmp:
        verifica(Path(tmp), args.cc, args.app)
    print("Collaudo superato.")
