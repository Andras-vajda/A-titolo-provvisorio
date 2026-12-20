"""Eseguire con Python 3.9+ dopo la compilazione dei tre programmi C."""
from itertools import combinations
from math import comb
from pathlib import Path
import os
import re
import subprocess
import sys
from Python.Hamming import generate_subsets_by_hamming
from Python.Gray import radial

root = Path(__file__).resolve().parent
directory = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else root


def run(name, *args, bad=False):
    exe = directory / (name + (".exe" if os.name == "nt" else ""))
    r = subprocess.run([exe, *map(str, args)], capture_output=True, timeout=60)
    if (r.returncode != 0) != bad or (bad and r.returncode != 1):
        raise RuntimeError((name, args, r.returncode, r.stderr[:200]))
    return r.stdout.decode("ascii")


def check(ok, *info):
    if not ok:
        raise AssertionError(info)


def rank(s):
    v = 0
    for j, a in enumerate(s, 1):
        v = comb(a+1, j) - 1 - v
    return v


def knuth(n, k):
    out = run("Knuth", k, n)
    m = comb(n, k)
    check(out.count(f"{m} subset generati") == 3, n, k)
    seq = [tuple(map(int, x.split(", "))) for x in re.findall(r"\{(.*?)\}", out)]
    t, r, g = seq[:m], seq[m:2*m], seq[2*m:]
    ref = sorted(combinations(range(n), k), key=lambda x: x[::-1])
    check(t == ref == g and set(r) == set(t), n, k, "visita")
    check(all(rank(s) == i for i, s in enumerate(r)), n, k, "rango")
    depths = [k]  # Ricerca terminale senza successore.
    for a, b in zip(r, r[1:]):
        check(len(set(a) ^ set(b)) == 2, n, k, "scambio")
        depths.append(max(j for j in range(1, k+1) if a[j-1] != b[j-1]))
    check(sum(depths) == comb(n+1, k)-1, n, k, "costo R")
    for j in range(1, k+1):
        check(sum(d >= j for d in depths) == comb(n-j+1, k-j+1), n, k, j)


def shells(n, k):
    s = run("Hamming_DL", n, k).split("** FASE 2:")[1]
    matches = re.findall(r"([01]{%d}) \{" % n, s)
    masks = [int(x, 2) for x in matches]
    target = {sum(1 << i for i in a) for a in combinations(range(n), k)}
    check(len(masks) == len(target) and set(masks) == target, n, k)
    ds = [bin(x >> k).count("1") for x in masks]
    labels = [int(d) for d in re.findall(r"\[(\d+)\]:", s)]
    check([0]+labels == ds == sorted(ds), n, k)
    check(f"Subset generati: {len(target)}\n" in s, n, k)


def local(n, k):
    s = run("ksubset_DL", k, n)
    groups = [frozenset(map(int, x.split())) for x in re.findall(r"\{(.*?)\}", s)]
    base = frozenset(range(1, k+1))
    target = {(base-{i}) | {j} for i in base for j in range(k+1, n+1)}
    check(groups[0] == base and len(groups) == 1+len(target)
          and set(groups[1:]) == target, n, k)


def python_checks(n, k):
    u = list(range(n))
    b = frozenset((u[1::2] + u[::2])[:k])
    ref = {frozenset(x) for x in combinations(u, k)}
    seq = list(radial(u, b))
    ordinary = [(d, frozenset(x)) for d, x in
                generate_subsets_by_hamming(list(b), u, min(k, n-k))]
    for pairs in (ordinary, seq):
        check(len(pairs) == len(ref) and {x for d, x in pairs} == ref, n, k)
        check([d for d, x in pairs] == sorted(len(x-b) for x in ref), n, k)
        check(all(d == len(x-b) for d, x in pairs), n, k)
    check(all(len(a ^ z) == 2 for (_, a), (_, z) in zip(seq, seq[1:])), n, k)


for n in range(15):
    for k in range(n+1):
        python_checks(n, k)
        if 3 <= k < n:
            knuth(n, k)
        if 2 <= k <= n//2:
            shells(n, k)
        if 3 <= k <= n//2:
            local(n, k)
knuth(64, 3)
knuth(17, 16)
shells(32, 2)
local(64, 32)
for name in ("ksubset_DL", "Hamming_DL", "Knuth"):
    for bad in ("", "-1", "3z", "18446744073709551616"):
        run(name, bad, 6, bad=True)
    run(name, bad=True)
for name, a, b in (("Knuth", 3, 65), ("ksubset_DL", 3, 65),
                   ("Hamming_DL", 33, 2), ("Knuth", 17, 18)):
    run(name, a, b, bad=True)
print("OK: classi, scambi, T/R/Gosper, ranghi, profondita', confini e input.")
