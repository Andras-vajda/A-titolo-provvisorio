"""Verifica dei sette eseguibili. Python 3.9 o successivo."""
import re
import sys
import subprocess
from pathlib import Path
from itertools import product, combinations_with_replacement
from math import prod
from partitions import partitions


def tabella(n, parti, distinte=False):
    p = [1] + [0] * n
    for j in parti:
        for i in (range(n, j-1, -1) if distinte else range(j, n+1)):
            p[i] += p[i-j]
    return p


def numeri(r):
    return list(map(int, re.findall(r'\d+', r)))


def verifica(cartella):
    def esegui(nome):
        exe = cartella / (nome + ('.exe' if sys.platform == 'win32' else ''))
        return subprocess.check_output([exe], text=True)

    g = [j*(3*j-1)//2 for a in range(1, 103) for j in (a, -a)]
    p = tabella(56, range(1, 57))
    gp = tabella(56, g)
    for t in (esegui('gen_GPN'), Path(__file__).with_name('gpn_table.h')
              .read_text()):
        assert list(map(int, re.findall(r'(\d+)UL', t))) == g
    for name in ['gpn_part', 'Malenfant']:
        rows = esegui(name).splitlines()[2:]
        assert len(rows) == (56 if name == 'gpn_part' else 50)
        for n, line in enumerate(rows, 1):
            v = [1+n//j for j in g if j <= n]
            m = len(v)
            a = [n, m, g[m-1], gp[n], p[n]] if name == 'gpn_part' else [
                n, p[n], m, g[m-1]]
            assert numeri(line) == a + [prod(v)] + v, (name, n)
    assert numeri(esegui('IntPart').split('P[n] |')[1].splitlines()[0]) == p[1:23]
    groups = esegui('AccAsc').strip().split('** ')[1:]
    assert len(groups) == 6
    for n, down, up in zip((5, 12, 32), groups[::2], groups[1::2]):
        ref = set(map(tuple, partitions(n)))
        assert len(ref) == p[n]
        for desc, group in [(True, down), (False, up)]:
            seq = [numeri(x) for x in group.strip().splitlines()[1:]]
            expected = sorted((a[::-1] if desc else a for a in ref),
                              reverse=desc)
            assert seq == [[i, *a] for i, a in enumerate(expected, 1)]
    h = [tuple(numeri(x)) for x in esegui('Hpart').splitlines()]
    assert len(h) == len(set(h))
    assert set(h) == {a[::-1] for a in combinations_with_replacement(
        range(1, 9), 4) if sum(a) == 11}
    s = esegui('Susy77')
    ass = re.findall(r'a=(\d) b=(\d) c=(\d)', s)
    ref = {a for a in product('123456789', repeat=3)
           if len(str(111*sum(map(int, a)))) == 4
           and len(set(str(111*sum(map(int, a))))) == 4}
    assert len(ass) == 45 and set(ass) == ref
    assert {111*sum(map(int, a)) for a in ref} == {2109}
    assert len({tuple(sorted(a)) for a in ref}) == 10
    assert sum(len(set(a)) == 3 for a in ref) == 30
    print('OK: 7 programmi C, generatori, 45 assegnazioni, LUT e tabelle.')


if __name__ == '__main__':
    if not __debug__:
        sys.exit('Disattivare -O')
    verifica(Path(sys.argv[1]).resolve())
