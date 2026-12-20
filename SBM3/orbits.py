"""Orbite e orbite semplici di matrici binarie a margini tre."""
from functools import lru_cache
from math import comb, factorial as fac


@lru_cache(None)
def completions(i, j, k):
    """Colonne di grado 0, 1, 2. Le sature non servono piu'."""
    if i == j == k == 0:
        return 1
    total = 0
    for u in range(min(i, 3) + 1):
        for v in range(min(j, 3 - u) + 1):
            w = 3 - u - v
            if w <= k:
                ways = comb(i, u) * comb(j, v) * comb(k, w)
                total += ways * completions(i-u, j+u-v, k+v-w)
    return total


def bases(n):
    """Somma ordinaria e somma con segno sui tipi ciclici."""
    if n < 0:
        raise ValueError("ordine negativo")
    all_sum = signed_sum = 0
    for c in range(n // 3 + 1):
        for b in range(n // 3 - c + 1):
            a = n - 2*b - 3*c
            free = n - 3*(b+c)
            cycles = fac(n) // (fac(a) * 2**b * fac(b) * 3**c * fac(c))
            triples = fac(n) // (fac(free) * 6**(b+c))
            term = cycles * triples * completions(free, 0, 3*b)
            all_sum += term
            signed_sum += (-1)**b * term
    if all_sum % fac(n) or signed_sum % fac(n):
        raise ArithmeticError("media non intera")
    return all_sum // fac(n), signed_sum // fac(n)


if __name__ == "__main__":
    print("n,bases,simple_bases,matrices")
    for order in range(17):
        print(order, *bases(order), completions(order, 0, 0), sep=",")
