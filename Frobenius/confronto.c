#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif
/* Interfaccia per i soli vettori prodotti da verifica.py. */
#define FROBENIUS_NO_MAIN
#include "Frobenius.c"
#include <inttypes.h>

int main(void) {
    FrobUint32_t n, a[16];
    int rc;
    while ((rc = scanf("%" SCNu32, &n)) == 1) {
        if (n < 2U || n > 16U) return EXIT_FAILURE;
        for (FrobUint32_t i = 0; i < n; ++i) {
            if (scanf("%" SCNu32, &a[i]) != 1) return EXIT_FAILURE;
        }
        FrobInt32_t g = frobenius_round_robin(a, n);
        if (n == 2U && frobenius_n2(a[0], a[1]) != g) return EXIT_FAILURE;
        printf("%" PRId32 "\n", g);
    }
    return rc == EOF && !ferror(stdin) ? EXIT_SUCCESS : EXIT_FAILURE;
}
