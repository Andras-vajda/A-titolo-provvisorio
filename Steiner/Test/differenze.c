/* Controllo indipendente della partizione delle differenze non orientate. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "STSC.h"

static unsigned char usata[30000];

static bool verifica(size_t v) {
    size_t n = 0;
    Terna_t *t = Genera_terne_differenza(v, &n);
    if (!t || n != v / 6) return false;

    memset(usata, 0, v / 2 + 1);
    if (v % 6 == 3) usata[v / 3] = 1;   /* Orbita corta */
    for (size_t j = 0; j < n; ++j) {
        size_t a = t[j].a, b = t[j].b, c = t[j].c;
        if (!a || !b || !c || a > v / 2 || b > v / 2 || c > v / 2)
            return false;
        if (a + b != c && a + b + c != v) return false;
        if (usata[a]++ || usata[b]++ || usata[c]++) return false;
    }
    for (size_t j = 1; j <= v / 2; ++j)
        if (usata[j] != 1) return false;
    return true;
}

int main(void) {
    size_t casi = 0;
    for (size_t v = 0; v <= 60000; ++v) {
        bool ok = v >= 7 && v <= 59991 && v != 9 &&
                  (v % 6 == 1 || v % 6 == 3);
        if (Convalida_v(v) != ok ||
            Totale_terne_STS(v) != (ok ? v * (v - 1) / 6 : 0) ||
            (ok && !verifica(v))) {
            fprintf(stderr, "Errore per v = %zu\n", v);
            return EXIT_FAILURE;
        }
        if (ok) ++casi;
    }
    printf("Ordini verificati: %zu\n", casi);
    return EXIT_SUCCESS;
}
