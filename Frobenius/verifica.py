"""Riscontro per somme crescenti, senza stime superiori teoriche."""
from itertools import combinations
from math import gcd
from pathlib import Path
import argparse
import subprocess

import numpy as np
from Frobenius_solver import FrobeniusSolver


def riferimento(coins):
    a = min(coins)
    if a < 1 or gcd(*coins) != 1:
        raise ValueError(coins)
    raggiunti = [True]
    consecutivi = 1
    while consecutivi < a:
        j = len(raggiunti)
        ok = any(c <= j and raggiunti[j - c] for c in coins)
        raggiunti.append(ok)
        consecutivi = consecutivi + 1 if ok else 0
    buchi = [i for i, ok in enumerate(raggiunti) if not ok]
    g = buchi[-1] if buchi else -1
    apery = [next(i for i in range(r, len(raggiunti), a) if raggiunti[i])
             for r in range(a)]
    return dict(frobenius=g, conductor=g + 1, genus=len(buchi),
                symmetric=all(raggiunti[g - i] for i in buchi),
                apery_set=apery)


def esigi(ok, caso):
    if not ok:
        raise AssertionError(caso)


def verifica(app):
    solver = FrobeniusSolver()
    righe = Path(__file__).with_name("test_cases.txt").read_text().splitlines()
    casi = []
    for riga in righe:
        if not riga.strip() or riga.startswith("#"):
            continue
        valori, atteso, _ = riga.split(";", 2)
        monete = tuple(map(int, valori.split(",")))
        esigi(riferimento(monete)["frobenius"] == int(atteso), riga)
        casi.append(monete)
    casi += [(1, 5), (9, 6, 4, 6), (101, 102, 103), (3, 5, 6),
             (3, 11, 14), (3, 2**32 - 1, 5)]
    casi += [s for n in range(2, 6)
             for s in combinations(range(2, 19), n) if gcd(*s) == 1]
    righe_c = []
    risultati = []
    for s in casi:
        r = riferimento(s)
        g = r["frobenius"]
        esigi(solver.solve(s) == g, s)
        if max(s) == 2**32 - 1:
            try:
                solver._frobenius_sieve(s)
            except ValueError as exc:
                esigi("Limite del crivello" in str(exc), exc)
            else:
                raise AssertionError(s)
        else:
            esigi(solver._frobenius_sieve(s) == g, s)
        esigi(solver.semigroup_invariants(s) == r, s)
        righe_c.append(" ".join(map(str, (len(s), *s))))
        risultati.append(g)
    for s in ([], [0, 1], [1, -2], [4, 6], [True, 5], [2.5, 3]):
        try:
            solver.solve(s)
        except ValueError:
            continue
        raise AssertionError(s)
    a, b = 2**32 + 1, 2**32 + 2
    esigi(solver.case_n2(np.uint64(a), np.uint64(b)) == a*b-a-b, (a, b))
    print(len(casi), "casi verificati in Python")
    if app:
        out = subprocess.run([str(app.resolve())], check=True, text=True,
                             input="\n".join(righe_c) + "\n",
                             stdout=subprocess.PIPE)
        letti = list(map(int, out.stdout.split()))
        esigi(len(letti) == len(casi), len(letti))
        for s, x, y in zip(casi, letti, risultati):
            esigi(x == y, (s, x, y))
        print(len(casi), "casi verificati anche in C")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--c", type=Path, help="Percorso di confronto")
    verifica(parser.parse_args().c)
