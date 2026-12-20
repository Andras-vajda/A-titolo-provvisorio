from fractions import Fraction
from math import factorial

def stanley_sbm3(n: int) -> int:
    if n < 0:
        raise ValueError("n deve essere un intero non negativo")

    total = Fraction(0, 1)

    for alpha in range(n + 1):
        for beta in range(n - alpha + 1):
            gamma = n - alpha - beta
            total += Fraction(
                (-1)**beta
                * factorial(beta + 3*gamma)
                * 2**alpha * 3**beta,
                factorial(alpha)
                * factorial(beta)
                * factorial(gamma)**2
                * 6**gamma,
            )

    result = Fraction(factorial(n)**2, 6**n) * total
    # assert result.denominator == 1
    # Il controllo esplicito resta attivo anche eseguendo Python con -O.
    if result.denominator != 1:
        raise ArithmeticError("la formula non ha prodotto un intero")
    return result.numerator


def main() -> None:
    rows = [(n, f"{stanley_sbm3(n):,}".replace(",", " "))
            for n in range(17)]
    width = max(len(value) for _, value in rows)
    print(f"{'n':>2}  {'f(n)':>{width}}")
    print("-" * (width + 4))
    for n, value in rows:
        print(f"{n:2d}  {value:>{width}}")


if __name__ == "__main__":
    main()
