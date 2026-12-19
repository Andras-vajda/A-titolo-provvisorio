/**
 * Frobenius.c
 * ==============================================================
 * Implementazione minimale del problema di Frobenius in C99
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

/* Definizioni di tipi standard */
typedef int32_t  FrobInt32_t;
typedef uint32_t FrobUint32_t;
typedef uint64_t FrobUint64_t;

/**
 * Calcola il MCD di due valori (algoritmo di Euclide).
 */
FrobUint32_t gcd(FrobUint32_t a, FrobUint32_t b) {
    FrobUint32_t temp;
    while (b != 0U) {
        temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

/**
 * Calcola il MCD di un array di valori positivi.
 */
FrobUint32_t gcd_array(const FrobUint32_t coins[], FrobUint32_t num_coins) {
    FrobUint32_t g = coins[0];
    for (FrobUint32_t i = 1U; i < num_coins && g > 1U; i++) {
        g = gcd(g, coins[i]);
    }
    return g;
}

/**
 * Risolve il problema di Frobenius per n=2 con formula chiusa:
 * g(a, b) = a*b - a - b, se gcd(a, b) = 1.
 */
FrobInt32_t frobenius_n2(FrobUint32_t a, FrobUint32_t b) {
    if (a == 0U || b == 0U) {
        fprintf(stderr, "Errore: Le monete devono essere positive\n");
        return -1;
    }
    if (gcd(a, b) != 1U) {
        fprintf(stderr, "Errore: Le monete devono essere coprime (MCD=1)\n");
        return -1;
    }
    if (a == 1U || b == 1U) {
        return -1;
    }
    FrobUint64_t res = ((FrobUint64_t)a * b) - a - b;
    if (res > (FrobUint64_t)INT32_MAX) {
        fprintf(stderr, "Errore: Overflow del risultato (fuori int32_t)\n");
        return -1;
    }
    return (FrobInt32_t)res;
}

/**
 * Implementazione dell'algoritmo di rilassamento sulle classi di resto
 * modulo a_1 (punto fisso nel semianello tropicale min-plus, variante
 * iterativa del metodo di Boecker-Liptak).
 */
FrobInt32_t frobenius_round_robin(const FrobUint32_t coins[], FrobUint32_t num_coins) {
    FrobUint32_t i;
    FrobUint32_t c;
    FrobUint32_t a;
    bool modified = true;
    FrobUint64_t max_val = 0U;

    if (coins == NULL || num_coins < 2U) {
        fprintf(stderr, "Errore: Serve un array di almeno 2 monete\n");
        return -1;
    }

    /* Verifica positivita' di tutte le monete e trova il minimo (a = a_1) */
    a = coins[0];
    for (i = 0U; i < num_coins; i++) {
        if (coins[i] == 0U) {
            fprintf(stderr, "Errore: Tutte le monete devono essere positive\n");
            return -1;
        }
        if (coins[i] < a) {
            a = coins[i];
        }
    }
    if (gcd_array(coins, num_coins) != 1U) {
        fprintf(stderr, "Errore: Le monete devono essere globalmente coprime (MCD=1)\n");
        return -1;
    }
    if (a == 1U) {
        return -1;
    }

    /* g >= a - 1. Verifica anche il prodotto per malloc su Win32. */
    if (a - 1U > (FrobUint32_t)INT32_MAX ||
        SIZE_MAX / a < sizeof(FrobUint64_t)) {
        fprintf(stderr, "Errore: risultato o tabella fuori scala\n");
        return -1;
    }

    /* Alloca e inizializza la tabella dei minimi rappresentabili mod a */
    FrobUint64_t* states = (FrobUint64_t*)malloc((size_t)a * sizeof(FrobUint64_t));
    if (states == NULL) {
        fprintf(stderr, "Errore: Fallita allocazione memoria\n");
        return -1;
    }

    for (i = 0U; i < a; i++) {
        states[i] = UINT64_MAX;
    }
    states[0] = 0U; /* La classe di resto 0 ha minimo rappresentabile 0 */

    /* Rilassamento fino a punto fisso (chiusura di Kleene min-plus) */
    while (modified) {
        modified = false;
        for (c = 0U; c < num_coins; c++) {
            FrobUint32_t coin = coins[c];
            if (coin == a) {
                continue;
            }
            for (i = 0U; i < a; i++) {
                if (states[i] == UINT64_MAX) {
                    continue;
                }
                FrobUint32_t remainder =
                    (FrobUint32_t)(((FrobUint64_t)i + coin) % a);
                FrobUint64_t new_val = states[i] + coin;
                if (new_val < states[remainder]) {
                    states[remainder] = new_val;
                    modified = true;
                }
            }
        }
    }

    /* Teorema di Brauer-Shockley: g = max_r(states[r]) - a */
    for (i = 0U; i < a; i++) {
        if (states[i] > max_val) {
            max_val = states[i];
        }
    }

    free(states);
    if (max_val - a > (FrobUint64_t)INT32_MAX) {
        fprintf(stderr, "Errore: Overflow del risultato (fuori int32_t)\n");
        return -1;
    }
    return (FrobInt32_t)(max_val - a);
}

#ifndef FROBENIUS_NO_MAIN
/**
 * Test dei casi noti
 */
int main(void) {
    FrobUint32_t a = 3U;
    FrobUint32_t b = 5U;
    FrobInt32_t result = frobenius_n2(a, b);
    printf("Caso n=2: g(%u,%u) = %d\n", a, b, result);

    FrobUint32_t coins3[] = {3U, 5U, 7U};
    result = frobenius_round_robin(coins3, 3U);
    printf("Caso n=3: g(3,5,7) = %d\n", result);

    FrobUint32_t mcnugget[] = {6U, 9U, 20U};
    result = frobenius_round_robin(mcnugget, 3U);
    printf("McNugget number: g(6,9,20) = %d\n", result);

    return EXIT_SUCCESS;
}
#endif
