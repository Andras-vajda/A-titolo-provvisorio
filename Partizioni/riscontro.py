"""Malenfant, Euler e Toeplitz. Solo aritmetica intera."""
from math import comb
from verifica import tabella, partitions


def pesi(n):
    return [(g, 1 if k % 2 else -1)
            for k in range(1, n+1)
            for g in (k*(3*k-1)//2, k*(3*k+1)//2) if g <= n]


def contributi(n):
    """Una foglia per vettore ammissibile, con k_1 imposto dal residuo."""
    g = pesi(n)
    totale = [0, 0, 0]

    def visita(i, r, k, coeff):
        if i <= 0:
            totale[0] += 1
            totale[1 if coeff > 0 else 2] += abs(coeff)*comb(k+r, r)
            return
        valore, segno = g[i]
        for j in range(1+r//valore):
            visita(i-1, r-j*valore, k+j, coeff*comb(k+j, j)*segno**j)

    visita(len(g)-1, n, 0, 1)
    return tuple(totale)


def determinante(n):
    # Eliminazione di Bareiss. I minori principali sono positivi.
    a = dict(pesi(n))
    a[0] = -1
    t = [[a.get(i-j+1, 0) for j in range(n)] for i in range(n)]
    div = 1
    for k in range(n-1):
        for i in range(k+1, n):
            for j in range(k+1, n):
                x = t[k][k]*t[i][j] - t[i][k]*t[k][j]
                t[i][j], r = divmod(x, div)
                assert not r
        div = t[k][k]
    return t[-1][-1] if n else 1


def verifica_formule():
    p = tabella(50, range(1, 51))
    g = pesi(50)
    gp = tabella(50, [x for x, _ in g])
    for n in range(51):
        f, pos, neg = contributi(n)
        assert f == gp[n] and pos-neg == determinante(n) == p[n]
        if n:
            assert p[n] == sum(s*p[n-j] for j, s in g if j <= n)
        if n in (5, 50):
            print(n, f, pos, neg, pos-neg)
    for n in range(1, 26):
        v = [[0]+x for x in partitions(n)]
        assert 1+sum((x[-2]+x[-1])//(x[-2]+1) for x in v) == 2*p[n]
    assert tabella(50, range(1, 51), True) == tabella(50, range(1, 51, 2))


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Disattivare -O')
    verifica_formule()
