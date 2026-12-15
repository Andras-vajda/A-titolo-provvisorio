/*
** Hpart.c -- Algoritmo H di Knuth (TAOCP Vol. 4A, sez. 7.2.1.4):
** genera tutte le partizioni di n in esattamente m parti con parte <= u.
** Profilo: ISO C99 (MSVC, Clang/Borland, GCC), zero warning.
*/
#include <stdio.h>
#include <stdlib.h>

#define MAX_PARTS 16U

void GenParts(unsigned int n, unsigned int m, unsigned int u)
{
    size_t j;
    unsigned int s, x;
    unsigned int a[MAX_PARTS];

    if (m < 2U || (m + 1U) >= MAX_PARTS || n < m) {
        return;
    }

    /* H1: [Initialize.] */
    a[1] = n - m + 1U;
    a[m + 1U] = 0U; /* Sentinella */
    for (j = 2U; j <= m; ++j) {
        a[j] = 1U;
    }

H2: /* [Visit.] */
    if (a[1] <= u) {
        printf("%u ", a[1]);
        for (j = 2U; j <= m; ++j) {
            printf("+ %u ", a[j]);
        }
        puts("");
    }

    if (a[2] + 2U > a[1]) {
        goto H4;
    }

    /* H3: [Tweak a[1] and a[2].] */
    a[1] -= 1U;
    a[2] += 1U;
    goto H2;

H4: /* [Find j.] */
    j = 3U;
    s = a[1] + a[2] - 1U;
    while (j <= m && a[j] + 2U > a[1]) {
        s += a[j];
        ++j;
    }

    /* H5: [Increase a[j].] */
    if (j > m) {
        return;
    }
    x = a[j] + 1U;
    a[j] = x;
    --j;

    /* H6: [Tweak a[1]..a[j].] */
    while (j > 1U) {
        a[j] = x;
        s -= x;
        --j;
    }
    a[1] = s;
    goto H2;
}

#ifdef TEST
int main(void)
{
    GenParts(11U, 4U, 8U);
    return EXIT_SUCCESS;
}
#endif
/* EOF: Hpart.c */
