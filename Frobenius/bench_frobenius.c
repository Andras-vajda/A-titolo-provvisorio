/**
 * bench_frobenius.c
 * ==============================================================
 * Suite di benchmark per l'implementazione del problema di Frobenius in C
 * ==============================================================
 *
 * @author: M.A.W. 1968
 * @version: 1.2.0
 * @date: 2026-12-16
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

/* Implementazione delle funzioni da sottoporre a benchmark */
#define FROBENIUS_NO_MAIN
#include "Frobenius.c"

/**
 * Struttura per un caso di benchmark
 */
typedef struct {
    FrobUint32_t coins[10];   /* Array delle monete per il benchmark */
    FrobUint32_t num_coins;   /* Numero di monete */
    const char*  description; /* Descrizione del benchmark */
    int          iterations;  /* Numero di iterazioni per un timing stabile */
} BenchmarkCase;

/**
 * Esegue il benchmark specificato e restituisce il tempo medio in millisecondi
 */
double benchmark_case(const BenchmarkCase* bench) {
    clock_t start, end;
    double cpu_time_ms;
    volatile FrobInt32_t sink = 0;

    printf("Benchmark: %s - ", bench->description);
    fflush(stdout);

    start = clock();

    /* Esegue il benchmark piu' volte per ottenere un timing attendibile */
    for (int i = 0; i < bench->iterations; i++) {
        if (bench->num_coins == 2U) {
            sink = frobenius_n2(bench->coins[0], bench->coins[1]);
        } else {
            sink = frobenius_round_robin(bench->coins, bench->num_coins);
        }
    }

    end = clock();
    cpu_time_ms = ((double)(end - start)) / (double)CLOCKS_PER_SEC * 1000.0
                  / (double)bench->iterations;

    printf("Risultato: %d, Tempo: %.6f ms\n", (int)sink, cpu_time_ms);

    return cpu_time_ms;
}

/**
 * Funzione principale
 */
int main(void) {
    printf("================================\n");
    printf("Benchmark suite per Frobenius.c\n");
    printf("================================\n\n");

    const BenchmarkCase benchmark_cases[] = {
        /* Casi con due monete - formula chiusa */
        {{3U, 5U}, 2U, "Caso base n=2: [3,5]", 100000},
        {{7U, 11U}, 2U, "Caso n=2 valori medi: [7,11]", 100000},
        {{17U, 19U}, 2U, "Caso n=2 valori grandi: [17,19]", 100000},

        /* Casi con tre o piu' monete - Round-Robin */
        {{3U, 5U, 7U}, 3U, "Caso base n=3: [3,5,7]", 5000},
        {{6U, 9U, 20U}, 3U, "Problema McNugget: [6,9,20]", 5000},
        {{11U, 13U, 15U}, 3U, "Caso tre monete medie: [11,13,15]", 2000},
        {{31U, 41U, 59U, 26U, 53U}, 5U, "Cinque monete: [31,41,59,26,53]", 500},
        {{101U, 103U, 107U, 109U}, 4U, "Quattro primi grandi: [101,103,107,109]", 100}
    };

    const size_t num_benchmarks = sizeof(benchmark_cases) / sizeof(benchmark_cases[0]);
    printf("Esecuzione di %zu benchmark...\n\n", num_benchmarks);

    double total_time = 0.0;
    for (size_t i = 0U; i < num_benchmarks; i++) {
        total_time += benchmark_case(&benchmark_cases[i]);
    }

    printf("\nRiepilogo: %zu benchmark completati, tempo medio per caso: %.6f ms\n",
           num_benchmarks, total_time / (double)num_benchmarks);

    return EXIT_SUCCESS;
}
