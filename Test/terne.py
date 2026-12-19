"""Verifica indipendente delle LUT e dell'uscita del test C."""
from itertools import combinations
from pathlib import Path
import re
import sys

radice = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(radice / "Python"))
from STSC_LUT import genera_STS_ciclico, TERNE_PELTESOHN
from STSC_test import genera_e_verifica_CIM, genera_e_verifica_IM


def verifica():
    ordini = [v for v in range(7, 100) if v % 6 in (1, 3) and v != 9]
    assert sorted(TERNE_PELTESOHN) == ordini
    attese = []
    for v in ordini:
        td = TERNE_PELTESOHN[v]
        assert sorted(x for t in td for x in t) == [
            x for x in range(1, v // 2 + 1) if 3 * x != v]
        assert all(min(a + b, v - a - b) == c for a, b, c in td)
        t = genera_STS_ciclico(v, False)
        assert genera_e_verifica_CIM(t, v)[1]
        assert genera_e_verifica_IM(t, v)[1]
        coppie = [p for r in t for p in combinations(sorted(r), 2)]
        assert sorted(coppie) == list(combinations(range(v), 2))
        attese.extend(map(tuple, t))
    for errata in ([-1, 1, 2], [0, 0, 1], [0, 1, 2, 2], [0, 1, 7]):
        t = [errata] + genera_STS_ciclico(7, False)[1:]
        assert not genera_e_verifica_CIM(t, 7)[1]
        assert not genera_e_verifica_IM(t, 7)[1]
    t = genera_STS_ciclico(7, False)
    # Margini corretti, coppie ripetute e mancanti.
    u = [(i, (i + 1) % 7, (i + 2) % 7) for i in range(7)]
    assert genera_e_verifica_IM(u, 7)[1]
    assert not genera_e_verifica_CIM(u, 7)[1]
    t[0] = t[1]
    assert not genera_e_verifica_CIM(t, 7)[1]
    print("Ordini Python:", len(ordini), "Terne:", len(attese))
    if len(sys.argv) == 2:
        testo = Path(sys.argv[1]).read_text()
        mod = r"^\s*\d+: \( *(\d+), *(\d+), *(\d+)\)"
        lette = re.findall(mod, testo, re.M)
        assert [tuple(map(int, t)) for t in lette] == attese
        print("Confronto con C superato.")


if __name__ == "__main__":
    if not __debug__:
        sys.exit("Eseguire senza -O")
    verifica()
