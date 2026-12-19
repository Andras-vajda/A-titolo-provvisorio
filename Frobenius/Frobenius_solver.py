"""
Frobenius_solver.py
===========================================================
Implementazione del solutore per il problema di Frobenius
in Python con NumPy (algoritmo Round-Robin di Boecker-Liptak,
crivello booleano e invarianti algebrici via insieme di Apery).
===========================================================

@author: M.A.W. 1968
@version: 2.0.0
@date: 2026-12-16
"""

import argparse
import math
import time
from typing import Any, Dict, List, Optional, Tuple

import numpy as np

# Costanti di sicurezza per istanze interattive
MAX_COINS = 100
MAX_COIN_VALUE = 10_000_000
MAX_BOUND = 50_000_000


class FrobeniusSolver:
    """
    Risolutore didattico ed esatto per il problema delle monete di Frobenius.

    Implementa:
    - Formula chiusa di Sylvester per n = 2.
    - Algoritmo Round-Robin per cicli di Boecker-Liptak (2007) in O(n * a_1)
      con aritmetica intera esatta (calcolo dell'insieme di Apery nel
      semianello tropicale min-plus).
    - Crivello booleano (variante del crivello di Eratostene) su array NumPy
      con limiti superiori sempre validi di Schur-Brauer ed Erdos-Graham.
    - Calcolo simbolico/algebrico degli invarianti del semigruppo numerico
      associato (insieme di Apery, conduttore, genere di Selmer, simmetria).
    """

    def __init__(self, verbose: bool = False):
        self.verbose = verbose
        self.cache: Dict[Tuple[int, ...], int] = {}
        self.stats: Dict[str, int] = {
            "cache_hits": 0,
            "round_robin_calls": 0,
            "sieve_calls": 0,
            "apery_calls": 0,
            "total_calls": 0,
        }

    def log(self, msg: str) -> None:
        """Stampa condizionale di diagnostica."""
        if self.verbose:
            print(f"[FrobeniusSolver] {msg}")

    @staticmethod
    def gcd_of_list(numbers: List[int]) -> int:
        """Calcola il MCD globale di una lista di interi positivi."""
        if not numbers:
            return 0
        g = numbers[0]
        for num in numbers[1:]:
            g = math.gcd(g, num)
            if g == 1:
                return 1
        return g

    def _normalize_coins(self, coins: List[int]) -> List[int]:
        """Valida, ordina e deduplica l'insieme di generatori."""
        if not coins:
            raise ValueError("L'insieme di monete non puo' essere vuoto")
        cleaned: List[int] = []
        for c in coins:
            if isinstance(c, bool) or not isinstance(c, (int, np.integer)):
                raise ValueError(f"Valore non intero: {c!r}")
            ci = int(c)
            if ci <= 0:
                raise ValueError(f"Tutte le monete devono essere positive (trovato {ci})")
            cleaned.append(ci)
        unique_sorted = sorted(set(cleaned))
        if len(unique_sorted) > MAX_COINS:
            raise ValueError(f"Troppe monete distinte: {len(unique_sorted)} > {MAX_COINS}")
        return unique_sorted

    def case_n2(self, a: int, b: int) -> int:
        """Formula chiusa di Sylvester per n = 2: g(a, b) = a*b - a - b."""
        norm = self._normalize_coins([a, b])
        a, b = norm[0], norm[-1]
        # Operandi Python int anche per ingressi NumPy.

        if math.gcd(a, b) != 1:
            raise ValueError(f"Le monete {a} e {b} non sono coprime (MCD={math.gcd(a, b)})")
        if a == 1:
            return -1
        return a * b - a - b

    def _compute_apery_set(self, coins: List[int]) -> List[int]:
        """
        Calcola l'insieme di Apery Ap(S, a_1) = {m_0, m_1, ..., m_{a_1-1}}
        mediante l'algoritmo Round-Robin per cicli di Boecker-Liptak (2007)
        in tempo O(n * a_1) e spazio O(a_1), con aritmetica intera esatta.
        """
        a = coins[0]
        if a > MAX_COIN_VALUE:
            raise ValueError(f"La moneta piu' piccola ({a}) eccede MAX_COIN_VALUE")

        states: List[Optional[int]] = [None] * a
        states[0] = 0

        for coin in coins[1:]:
            d = math.gcd(a, coin)
            cycle_len = a // d
            step = coin % a
            if step == 0:
                continue

            # Scansione dei d cicli disgiunti in Z / aZ generati da step
            for start in range(d):
                # Individua il vertice del ciclo con valore minimo corrente
                min_pos = -1
                min_val: Optional[int] = None
                cur = start
                for _ in range(cycle_len):
                    val = states[cur]
                    if val is not None and (min_val is None or val < min_val):
                        min_val = val
                        min_pos = cur
                    cur = (cur + step) % a

                if min_pos == -1:
                    continue

                # Un singolo giro dal minimo rilassa esattamente l'intero ciclo
                cur = min_pos
                for _ in range(cycle_len - 1):
                    nxt = (cur + step) % a
                    cur_val = states[cur]
                    assert cur_val is not None
                    cand = cur_val + coin
                    nxt_val = states[nxt]
                    if nxt_val is None or cand < nxt_val:
                        states[nxt] = cand
                    cur = nxt

        if any(v is None for v in states):
            raise ValueError("Tabella delle classi di resto incompleta (verificare MCD=1)")
        return [int(v) for v in states if v is not None]

    def _round_robin(self, coins: List[int]) -> int:
        """
        Algoritmo Round-Robin di Boecker-Liptak (2007) sulle classi di resto
        modulo a_1, con teorema di Brauer-Shockley g = max(Ap(S, a_1)) - a_1.
        """
        norm = self._normalize_coins(coins)
        if norm[0] == 1:
            return -1
        if len(norm) < 2:
            raise ValueError("Servono almeno due monete distinte (o la moneta 1)")
        if self.gcd_of_list(norm) != 1:
            raise ValueError(f"Le monete {norm} devono avere MCD=1")

        apery = self._compute_apery_set(norm)
        return max(apery) - norm[0]

    def case_n3_with_residue_classes(self, coins: List[int]) -> int:
        """Risoluzione per n = 3 tramite classi di resto modulo a_1."""
        norm = self._normalize_coins(coins)
        if len(norm) != 3:
            raise ValueError("case_n3_with_residue_classes richiede 3 monete distinte")
        return self._round_robin(norm)

    def _frobenius_sieve(self, coins: List[int]) -> int:
        """
        Algoritmo del crivello booleano su array NumPy.
        Dimensiona il crivello con il minimo fra il limite di Schur-Brauer
        e il limite di Erdos-Graham (entrambi sempre validi senza ipotesi di
        minimalita' dell'insieme di generatori).
        """
        norm = self._normalize_coins(coins)
        if norm[0] == 1:
            return -1
        if len(norm) < 2:
            raise ValueError("Servono almeno due monete distinte")
        if self.gcd_of_list(norm) != 1:
            raise ValueError(f"Le monete {norm} devono avere MCD=1")
        if len(norm) == 2:
            return self.case_n2(norm[0], norm[1])

        a1 = norm[0]
        an = norm[-1]
        a_prev = norm[-2]
        n = len(norm)

        # Limiti garantiti per qualsiasi insieme coprimo 1 < a_1 < ... < a_n
        schur_bound = a1 * an - a1 - an
        erdos_graham_bound = 2 * a_prev * (an // n) - an
        bound = min(schur_bound, erdos_graham_bound)

        if bound > MAX_BOUND:
            raise ValueError(f"Limite del crivello eccessivo: {bound} > {MAX_BOUND}")

        self.log(f"Crivello booleano con limite superiore garantito B = {bound}")
        reachable = np.zeros(bound + 1, dtype=bool)
        reachable[0] = True

        for coin in norm:
            for j in range(coin, bound + 1):
                if reachable[j - coin]:
                    reachable[j] = True

        # Scansione dall'alto verso il basso per il massimo buco
        for j in range(bound, 0, -1):
            if not reachable[j]:
                return j
        return -1

    def semigroup_invariants(self, coins: List[int]) -> Dict[str, Any]:
        """
        Calcola gli invarianti fondamentali del semigruppo numerico S = <coins>
        a partire dall'insieme di Apery Ap(S, a_1):
        - frobenius: g(S) = max Ap(S, a_1) - a_1 (Brauer-Shockley)
        - conductor: c(S) = g(S) + 1
        - genus:     |N \\ S| = (1/a_1) * sum(Ap(S, a_1)) - (a_1 - 1)/2 (Selmer)
        - symmetric: |N \\ S| == (g(S) + 1) / 2 (criterio di Kunz)
        """
        norm = self._normalize_coins(coins)
        if norm[0] == 1:
            return {
                "frobenius": -1,
                "conductor": 0,
                "genus": 0,
                "symmetric": True,
                "apery_set": [0],
            }
        if len(norm) < 2 or self.gcd_of_list(norm) != 1:
            raise ValueError(f"Le monete {norm} non generano un semigruppo numerico (MCD!=1)")

        apery = self._compute_apery_set(norm)
        a1 = norm[0]
        g = max(apery) - a1
        genus = (sum(apery) // a1) - ((a1 - 1) // 2)
        symmetric = (g % 2 != 0) and (2 * genus == g + 1)
        return {
            "frobenius": g,
            "conductor": g + 1,
            "genus": genus,
            "symmetric": symmetric,
            "apery_set": apery,
        }

    def frobenius_symbolic(self, coins: List[int]) -> int:
        """Restituisce g(S) tramite calcolo dell'insieme di Apery."""
        self.stats["apery_calls"] += 1
        return int(self.semigroup_invariants(coins)["frobenius"])

    def solve(self, coins: List[int]) -> int:
        """
        Interfaccia principale: normalizza l'input, verifica la coprimalita'
        e seleziona la strategia risolutiva ottimale.
        """
        start_time = time.perf_counter()
        self.stats["total_calls"] += 1

        norm = self._normalize_coins(coins)
        key = tuple(norm)
        if key in self.cache:
            self.stats["cache_hits"] += 1
            return self.cache[key]

        if norm[0] == 1:
            result = -1
        elif len(norm) == 1:
            raise ValueError(f"Una singola moneta {norm[0]} > 1 ha MCD != 1")
        elif self.gcd_of_list(norm) != 1:
            raise ValueError(f"Le monete {norm} devono avere MCD=1")
        elif len(norm) == 2:
            result = self.case_n2(norm[0], norm[1])
        else:
            # Round-Robin di Boecker-Liptak: O(n * a_1) in tempo e O(a_1) in spazio
            self.stats["round_robin_calls"] += 1
            result = self._round_robin(norm)

        elapsed = time.perf_counter() - start_time
        self.log(f"solve({norm}) = {result} in {elapsed:.6f}s")
        self.cache[key] = result
        return result

    def benchmark(self, coins: List[int]) -> Dict[str, Any]:
        """Confronta Round-Robin, crivello booleano e calcolo invarianti di Apery."""
        norm = self._normalize_coins(coins)
        results: Dict[str, Any] = {}

        for label, fn in [
            ("round_robin", self._round_robin),
            ("sieve", self._frobenius_sieve),
            ("apery", self.frobenius_symbolic),
        ]:
            try:
                t0 = time.perf_counter()
                val = fn(norm)
                dt = time.perf_counter() - t0
                results[label] = {"result": val, "time": dt}
            except Exception as exc:
                results[label] = {"result": None, "time": None, "error": str(exc)}

        valid = {r["result"] for r in results.values() if r.get("result") is not None}
        if len(valid) > 1:
            raise RuntimeError(f"Inconsistenza tra algoritmi su {norm}: {results}")
        return results

    def get_stats(self) -> Dict[str, int]:
        """Restituisce i contatori operativi del solver."""
        return dict(self.stats)


def run_tests(solver: FrobeniusSolver) -> bool:
    """Verifica il solver sui casi canonici e su casi limite/avversariali."""
    test_cases = [
        ([2, 3], 1),
        ([3, 5], 7),
        ([7, 11], 59),
        ([3, 5, 7], 4),
        ([6, 9, 20], 43),
        ([11, 13, 15], 64),
        ([3, 5, 6], 7),
        ([3, 11, 14], 19),
        ([11, 13, 15, 17, 19], 42),
        ([31, 41, 59, 26, 53], 148),
        ([101, 103, 107, 109], 2624),
        ([1, 5, 7], -1),
    ]
    ok = True
    for coins, expected in test_cases:
        rr = solver._round_robin(coins)
        sv = solver._frobenius_sieve(coins)
        ap = solver.frobenius_symbolic(coins)
        if rr == sv == ap == expected:
            print(f"Test {coins} -> {rr} [OK]")
        else:
            print(f"Test {coins} FALLITO: atteso {expected}, ottenuti rr={rr}, sv={sv}, ap={ap}")
            ok = False
    return ok


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Risolutore del problema di Frobenius")
    parser.add_argument("-v", "--verbose", action="store_true", help="Output dettagliato")
    parser.add_argument("-b", "--benchmark", action="store_true", help="Esegui benchmark")
    parser.add_argument("-t", "--test", action="store_true", help="Esegui suite di test")
    parser.add_argument("coins", nargs="*", type=int)
    args = parser.parse_args()

    solver = FrobeniusSolver(verbose=args.verbose)
    print("=== FrobeniusSolver - Risolutore del problema di Frobenius ===")

    if args.test:
        if not run_tests(solver):
            raise SystemExit(1)

    if args.coins:
        try:
            print(f"g({args.coins}) = {solver.solve(args.coins)}")
            if args.benchmark:
                print(solver.benchmark(args.coins))
        except ValueError as exc:
            parser.error(str(exc))
        raise SystemExit(0)

    for sample in ([3, 5, 7], [6, 9, 20], [31, 41, 59, 26, 53], [101, 103, 107, 109]):
        inv = solver.semigroup_invariants(sample)
        print(
            f"Monete {sample}: g = {inv['frobenius']}, c = {inv['conductor']}, "
            f"genere = {inv['genus']}, simmetrico = {inv['symmetric']}"
        )

    if args.benchmark:
        for sample in ([6, 9, 20], [31, 41, 59, 26, 53], [101, 103, 107, 109]):
            print(f"\nBenchmark {sample}:")
            for algo, data in solver.benchmark(sample).items():
                if data["time"] is not None:
                    print(f"  {algo:12s}: g = {data['result']} ({data['time']:.6f}s)")
                else:
                    print(f"  {algo:12s}: errore ({data.get('error')})")
