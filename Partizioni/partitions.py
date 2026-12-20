def partitions(n):
    # Caso base: lo zero e' somma della lista vuota
    if n == 0:
        yield []
        return

    # Estende ciascuna partizione di n-1 in una o due partizioni di n
    for p in partitions(n - 1):
        yield [1] + p
        if p and (len(p) < 2 or p[1] > p[0]):
            yield [p[0] + 1] + p[1:]
