/*!
 * # Frobenius_num.rs
 * ===============================================================
 * Implementazione del solutore per il problema di Frobenius in Rust
 * con aritmetica BigInt, algoritmo Round-Robin di Boecker-Liptak
 * (O(n * a_1) su cicli di Z / a_1 Z) e crivello booleano bitvec.
 * ===============================================================
 *
 * @author: M.A.W. 1968
 * @version: 2.0.0
 * @date: 2026-12-16
 */

use bitvec::prelude::*;
use num_bigint::BigInt;
use num_integer::Integer;
use num_traits::{One, ToPrimitive, Zero};
use std::cmp::min;
use std::collections::HashMap;
use std::env;
use std::time::{Duration, Instant};

const MAX_ROUND_ROBIN_A1: usize = 10_000_000;
const MAX_SIEVE_BOUND: u64 = 50_000_000;

/// Risolutore per il problema delle monete di Frobenius in Rust.
pub struct FrobeniusSolver {
    verbose: bool,
    cache: HashMap<Vec<BigInt>, BigInt>,
}

impl FrobeniusSolver {
    /// Crea un nuovo solver.
    pub fn new(verbose: bool) -> Self {
        FrobeniusSolver {
            verbose,
            cache: HashMap::new(),
        }
    }

    fn log(&self, msg: &str) {
        if self.verbose {
            println!("[FrobeniusNum] {}", msg);
        }
    }

    /// Calcola il MCD globale di un vettore di generatori positivi.
    fn gcd_of_vec(&self, coins: &[BigInt]) -> BigInt {
        if coins.is_empty() {
            return BigInt::zero();
        }
        let mut result = coins[0].clone();
        for coin in &coins[1..] {
            result = result.gcd(coin);
            if result == BigInt::one() {
                return result;
            }
        }
        result
    }

    /// Normalizza l'insieme delle monete (positivita', ordinamento, deduplicazione).
    fn normalize_coins(&self, coins: &[BigInt]) -> Result<Vec<BigInt>, String> {
        if coins.is_empty() {
            return Err("L'insieme delle monete non puo' essere vuoto".to_string());
        }
        for c in coins {
            if *c <= BigInt::zero() {
                return Err(format!("Tutte le monete devono essere positive (trovato {})", c));
            }
        }
        let mut norm = coins.to_vec();
        norm.sort();
        norm.dedup();
        Ok(norm)
    }

    /// Formula chiusa di Sylvester per n = 2: g(a, b) = a*b - a - b.
    fn case_n2(&self, a: &BigInt, b: &BigInt) -> Result<BigInt, String> {
        let (a, b) = if a > b { (b, a) } else { (a, b) };
        if *a <= BigInt::zero() {
            return Err("Le monete devono essere positive".to_string());
        }
        let g = a.gcd(b);
        if g != BigInt::one() {
            return Err(format!("Le monete {} e {} non sono coprime (MCD={})", a, b, g));
        }
        if *a == BigInt::one() {
            return Ok(BigInt::from(-1));
        }
        Ok(a * b - a - b)
    }

    /// Algoritmo Round-Robin di Boecker-Liptak (2007) in O(n * a_1) e spazio O(a_1).
    /// Calcola l'insieme di Apery Ap(S, a_1) nel semianello tropicale min-plus
    /// senza limite artificiale di iterazioni e con precisione arbitraria BigInt.
    pub fn round_robin(&self, coins: &[BigInt]) -> Result<BigInt, String> {
        let norm = self.normalize_coins(coins)?;
        if norm[0] == BigInt::one() {
            return Ok(BigInt::from(-1));
        }
        if norm.len() < 2 {
            return Err("Servono almeno due monete distinte (o la moneta 1)".to_string());
        }
        let g = self.gcd_of_vec(&norm);
        if g != BigInt::one() {
            return Err(format!("Le monete devono avere MCD=1, trovato {}", g));
        }

        let a_big = &norm[0];
        let a_usize: usize = a_big
            .to_usize()
            .ok_or_else(|| "La moneta piu' piccola eccede usize".to_string())?;
        if a_usize > MAX_ROUND_ROBIN_A1 {
            return Err("La moneta piu' piccola eccede MAX_ROUND_ROBIN_A1".to_string());
        }

        let mut states: Vec<Option<BigInt>> = vec![None; a_usize];
        states[0] = Some(BigInt::zero());

        for coin in &norm[1..] {
            let step: usize = (coin % a_big)
                .to_usize()
                .ok_or_else(|| "Errore nella riduzione modulo a_1".to_string())?;
            if step == 0 {
                continue;
            }
            let d: usize = a_usize.gcd(&step);
            let cycle_len: usize = a_usize / d;

            // Scansione dei d cicli disgiunti in Z / a_1 Z generati da step
            for start in 0..d {
                let mut min_pos: Option<usize> = None;
                let mut cur = start;
                for _ in 0..cycle_len {
                    if let Some(ref val) = states[cur] {
                        let is_better = match min_pos {
                            None => true,
                            Some(mp) => val < states[mp].as_ref().unwrap(),
                        };
                        if is_better {
                            min_pos = Some(cur);
                        }
                    }
                    cur = (cur + step) % a_usize;
                }

                let start_node = match min_pos {
                    Some(mp) => mp,
                    None => continue,
                };

                // Un singolo passaggio dal minimo rilassa l'intero ciclo
                cur = start_node;
                for _ in 0..(cycle_len - 1) {
                    let nxt = (cur + step) % a_usize;
                    let cand = states[cur].as_ref().unwrap() + coin;
                    let should_update = match states[nxt] {
                        None => true,
                        Some(ref existing) => cand < *existing,
                    };
                    if should_update {
                        states[nxt] = Some(cand);
                    }
                    cur = nxt;
                }
            }
        }

        // Teorema di Brauer-Shockley: g = max_r(states[r]) - a_1
        let mut max_val: Option<&BigInt> = None;
        for entry in &states {
            match entry {
                None => return Err("Tabella classi di resto incompleta".to_string()),
                Some(v) => {
                    if max_val.map_or(true, |mv| v > mv) {
                        max_val = Some(v);
                    }
                }
            }
        }

        Ok(max_val.unwrap() - a_big)
    }

    /// Algoritmo del crivello booleano compatto su BitVec.
    /// Dimensionato con min(limite di Schur-Brauer, limite di Erdos-Graham).
    pub fn sieve_algorithm(&self, coins: &[BigInt]) -> Result<BigInt, String> {
        let norm = self.normalize_coins(coins)?;
        if norm[0] == BigInt::one() {
            return Ok(BigInt::from(-1));
        }
        if norm.len() < 2 {
            return Err("Servono almeno due monete distinte".to_string());
        }
        let g = self.gcd_of_vec(&norm);
        if g != BigInt::one() {
            return Err(format!("Le monete devono avere MCD=1, trovato {}", g));
        }
        if norm.len() == 2 {
            return self.case_n2(&norm[0], &norm[1]);
        }

        let first = &norm[0];
        let prev = &norm[norm.len() - 2];
        let last = &norm[norm.len() - 1];
        let n_big = BigInt::from(norm.len());

        let schur_bound = first * last - first - last;
        let eg_bound = BigInt::from(2u8) * prev * (last / &n_big) - last;
        let bound = min(schur_bound, eg_bound);

        let bound_val: u64 = bound
            .to_u64()
            .ok_or_else(|| "Limite superiore troppo grande per il crivello".to_string())?;
        if bound_val > MAX_SIEVE_BOUND {
            return Err(format!(
                "Limite superiore {} eccede MAX_SIEVE_BOUND ({})",
                bound_val, MAX_SIEVE_BOUND
            ));
        }

        let coin_vals: Vec<usize> = norm
            .iter()
            .filter_map(|c| c.to_usize())
            .collect();
        if coin_vals.len() != norm.len() {
            return Err("Alcune monete eccedono usize per il crivello".to_string());
        }

        self.log(&format!("Crivello bitvec con limite B = {}", bound_val));
        let limit = bound_val as usize;
        let mut reachable = bitvec![u64, Lsb0; 0; limit + 1];
        reachable.set(0, true);

        for &coin in &coin_vals {
            for j in coin..=limit {
                if reachable[j - coin] {
                    reachable.set(j, true);
                }
            }
        }

        for j in (0..=limit).rev() {
            if !reachable[j] {
                return Ok(BigInt::from(j));
            }
        }
        Ok(BigInt::from(-1))
    }

    /// Interfaccia principale con caching e selezione della strategia.
    pub fn solve(&mut self, coins: &[BigInt]) -> Result<BigInt, String> {
        let norm = self.normalize_coins(coins)?;
        if let Some(cached) = self.cache.get(&norm) {
            self.log("Cache hit");
            return Ok(cached.clone());
        }

        let result = if norm[0] == BigInt::one() {
            BigInt::from(-1)
        } else if norm.len() == 2 {
            self.case_n2(&norm[0], &norm[1])?
        } else {
            self.round_robin(&norm)?
        };

        self.cache.insert(norm, result.clone());
        Ok(result)
    }

    /// Confronta i tempi di Round-Robin e crivello booleano sullo stesso input.
    pub fn benchmark(&self, coins: &[BigInt]) -> Result<(BigInt, Duration, Duration), String> {
        let t0 = Instant::now();
        let rr = self.round_robin(coins)?;
        let dt_rr = t0.elapsed();

        let t1 = Instant::now();
        let sv = self.sieve_algorithm(coins)?;
        let dt_sv = t1.elapsed();

        if rr != sv {
            return Err(format!("Discrepanza: round_robin={} vs sieve={}", rr, sv));
        }
        Ok((rr, dt_rr, dt_sv))
    }

    /// Esegue la suite di verifica sui casi noti e avversariali.
    pub fn test_known_cases(&mut self) -> Result<(), String> {
        let cases: Vec<(Vec<u64>, i64)> = vec![
            (vec![2, 3], 1),
            (vec![3, 5], 7),
            (vec![7, 11], 59),
            (vec![3, 5, 7], 4),
            (vec![6, 9, 20], 43),
            (vec![11, 13, 15], 64),
            (vec![3, 5, 6], 7),
            (vec![3, 11, 14], 19),
            (vec![11, 13, 15, 17, 19], 42),
            (vec![31, 41, 59, 26, 53], 148),
            (vec![101, 103, 107, 109], 2624),
            (vec![1, 5, 7], -1),
        ];

        for (raw, expected) in cases {
            let coins: Vec<BigInt> = raw.iter().map(|&x| BigInt::from(x)).collect();
            let exp = BigInt::from(expected);
            let got_rr = self.round_robin(&coins)?;
            let got_sv = self.sieve_algorithm(&coins)?;
            if got_rr != exp || got_sv != exp {
                return Err(format!(
                    "FALLITO su {:?}: atteso {}, rr={}, sieve={}",
                    raw, exp, got_rr, got_sv
                ));
            }
            println!("Test {:?} -> {} [OK]", raw, got_rr);
        }
        Ok(())
    }
}

fn main() {
    let args: Vec<String> = env::args().skip(1).collect();
    let verbose = args.iter().any(|a| a == "-v" || a == "--verbose");
    let run_bench = args.iter().any(|a| a == "-b" || a == "--benchmark");
    let run_tests = args.iter().any(|a| a == "-t" || a == "--test");

    let mut solver = FrobeniusSolver::new(verbose);

    if run_tests {
        if let Err(e) = solver.test_known_cases() {
            eprintln!("Errore nei test: {}", e);
            std::process::exit(1);
        }
    }

    let numeric_args: Vec<BigInt> = args
        .iter()
        .filter(|a| !matches!(a.as_str(), "-t" | "--test" | "-v" |
                              "--verbose" | "-b" | "--benchmark"))
        .map(|a| a.parse::<BigInt>().unwrap_or_else(|_| {
            eprintln!("Argomento non valido: {}", a);
            std::process::exit(2)
        }))
        .collect();

    let samples: Vec<Vec<BigInt>> = if !numeric_args.is_empty() {
        vec![numeric_args]
    } else {
        vec![
            vec![BigInt::from(3), BigInt::from(5)],
            vec![BigInt::from(6), BigInt::from(9), BigInt::from(20)],
            vec![
                BigInt::from(101),
                BigInt::from(103),
                BigInt::from(107),
                BigInt::from(109),
            ],
        ]
    };

    for coins in samples {
        if run_bench {
            match solver.benchmark(&coins) {
                Ok((g, dt_rr, dt_sv)) => println!(
                    "g({:?}) = {} | Round-Robin: {:?} | Crivello: {:?}",
                    coins, g, dt_rr, dt_sv
                ),
                Err(e) => { eprintln!("Errore: {}", e); std::process::exit(1) },
            }
        } else {
            match solver.solve(&coins) {
                Ok(g) => println!("g({:?}) = {}", coins, g),
                Err(e) => { eprintln!("Errore: {}", e); std::process::exit(1) },
            }
        }
    }
}
