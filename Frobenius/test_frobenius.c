/**
 * test_frobenius.c
 * ==============================================================
 * Test suite per l'implementazione del problema di Frobenius in C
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

/* Implementazione delle funzioni da testare */
#define FROBENIUS_NO_MAIN
#include "Frobenius.c"

/**
 * Struttura per un caso di test
 */
typedef struct {
    FrobUint32_t coins[10];   /* Array delle monete per il test */
    FrobUint32_t num_coins;   /* Numero di monete */
    FrobInt32_t  expected;    /* Risultato atteso */
    const char*  description; /* Descrizione del test */
} TestCase;

/* Esegue tutti i test e restituisce il numero di fallimenti */
int run_tests(void) {
    int failures = 0;

    /* Casi di test (copre test_cases.txt + casi limite e avversariali) */
    const TestCase test_cases[] = {
        {{2U, 2147483649U}, 2U, INT32_MAX, "Limite incluso int32_t"},
        {{2U, 2147483651U}, 2U, -1, "Overflow formula"},
        {{2U, UINT32_MAX, 4U}, 3U, -1, "Overflow rilassamento"},
        {{UINT32_MAX, UINT32_MAX-1U, UINT32_MAX-2U}, 3U, -1, "Fuori scala"},
        {{9U, 6U, 4U, 6U}, 4U, 11, "Duplicati e MCD globale"},
        {{1U, 0U, 5U}, 3U, -1, "Zero dopo unita'"},
        /* Casi con due monete - formula chiusa */
        {{2U, 3U}, 2U, 1, "Caso minimo n=2: [2,3]"},
        {{3U, 5U}, 2U, 7, "Caso base n=2: [3,5]"},
        {{7U, 11U}, 2U, 59, "Caso n=2 valori medi: [7,11]"},
        {{17U, 19U}, 2U, 287, "Caso n=2 valori grandi: [17,19]"},

        /* Casi con tre o piu' monete - Round-Robin */
        {{3U, 5U, 7U}, 3U, 4, "Caso base n=3: [3,5,7]"},
        {{6U, 9U, 20U}, 3U, 43, "Problema McNugget: [6,9,20]"},
        {{11U, 13U, 15U}, 3U, 64, "Progressione aritmetica n=3: [11,13,15]"},
        {{3U, 5U, 6U}, 3U, 7, "Insieme non minimale: [3,5,6]"},
        {{3U, 11U, 14U}, 3U, 19, "Trappola Vitek errato: [3,11,14]"},
        {{11U, 13U, 15U, 17U, 19U}, 5U, 42, "Cinque monete: [11,13,15,17,19]"},
        {{31U, 41U, 59U, 26U, 53U}, 5U, 148, "Cinque monete non ordinate: [31,41,59,26,53]"},
        {{101U, 103U, 107U, 109U}, 4U, 2624, "Quattro primi grandi: [101,103,107,109]"},

        /* Casi limite ed errori controllati (ritorno atteso: -1) */
        {{1U, 5U}, 2U, -1, "Caso banale con unita' n=2: [1,5]"},
        {{1U, 5U, 7U}, 3U, -1, "Caso banale con unita' n=3: [1,5,7]"},
        {{4U, 6U}, 2U, -1, "Errore MCD>1 n=2: [4,6]"},
        {{4U, 6U, 8U}, 3U, -1, "Errore MCD>1 n=3: [4,6,8]"},
        {{0U, 1U, 3U}, 3U, -1, "Errore moneta nulla in posizione 0: [0,1,3]"}
    };

    const size_t num_tests = sizeof(test_cases) / sizeof(test_cases[0]);
    printf("Esecuzione di %zu test...\n", num_tests);

    for (size_t i = 0U; i < num_tests; i++) {
        const TestCase* test = &test_cases[i];
        FrobInt32_t result;

        if (test->num_coins == 2U) {
            result = frobenius_n2(test->coins[0], test->coins[1]);
        } else {
            result = frobenius_round_robin(test->coins, test->num_coins);
        }

        if (result == test->expected) {
            printf("Test %2zu: %s - OK (risultato: %d)\n", i + 1U, test->description, result);
        } else {
            printf("Test %2zu: %s - FALLITO (atteso: %d, ottenuto: %d)\n",
                   i + 1U, test->description, test->expected, result);
            failures++;
        }
    }

    printf("\nRiepilogo: %zu test, %zu successi, %d fallimenti.\n",
           num_tests, num_tests - (size_t)failures, failures);

    return failures;
}

/**
 * Funzione principale
 */
int main(void) {
    printf("================================\n");
    printf("Test suite per Frobenius.c\n");
    printf("================================\n\n");

    int failures = run_tests();

    return (failures == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
