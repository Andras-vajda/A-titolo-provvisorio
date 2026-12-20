"""Visita di Johnson per classi, con uno scambio a ogni passo."""
def revolving(items, k, reverse=False):
    """Ordine riflesso, anche a ritroso, senza salvare le liste."""
    if k == 0:
        yield frozenset()
    elif k == len(items):
        yield frozenset(items)
    else:
        rest, last = items[:-1], items[-1]
        if not reverse:
            yield from revolving(rest, k)
        for group in revolving(rest, k-1, not reverse):
            yield group | {last}
        if reverse:
            yield from revolving(rest, k, True)


def radial(universe, base):
    """Insiemi di interi. Risultato in coppie (distanza, insieme)."""
    universe, base = frozenset(universe), frozenset(base)
    if not base <= universe:
        raise ValueError("Centro esterno all'universo")
    outside = universe - base
    last = base
    yield 0, last
    for m in range(1, min(len(base), len(outside)) + 1):
        # Un passo verso l'esterno. Le prime m etichette fissano l'ingresso.
        remove = (base - last) | {min(base & last)}
        add = (last - base) | {min(outside - last)}
        rows = sorted(remove) + sorted(base - remove)
        cols = sorted(add) + sorted(outside - add)
        for i, r in enumerate(revolving(rows, m)):
            for t in revolving(cols, m, bool(i % 2)):
                last = (base - r) | t
                yield m, last


if __name__ == "__main__":
    for d, group in radial(range(1, 7), {1, 2, 3}):
        print(d, sorted(group))
