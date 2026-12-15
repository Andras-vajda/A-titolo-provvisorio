/*
** gpn_part.c -- Confronto fra partizioni P(n), partizioni pentagonali
** GP(n) (OEIS A095699) e spazio di ricerca Dq(n, M) del metodo Malenfant.
** Profilo: ISO C99 (MSVC, Clang/Borland, GCC), zero warning.
*/
#include <stdio.h>
#include <stdlib.h>
#include "gpn_table.h"

#define MAX_INTEGER 56U

/* OEIS A095699: partizioni di n in numeri pentagonali generalizzati (0..56) */
static const unsigned int GP[MAX_INTEGER + 1U] = {
       1U,    1U,    2U,    2U,    3U,    4U,    5U,    7U,    8U,   10U,
      12U,   14U,   18U,   20U,   25U,   29U,   34U,   40U,   45U,   53U,
      60U,   69U,   80U,   89U,  103U,  114U,  131U,  147U,  165U,  186U,
     207U,  232U,  258U,  286U,  319U,  352U,  392U,  432U,  477U,  525U,
     578U,  636U,  699U,  765U,  839U,  916U, 1002U, 1093U, 1192U, 1298U,
    1413U, 1536U, 1671U, 1810U, 1965U, 2126U, 2304U
};

static unsigned long int P[MAX_INTEGER + 1U];

static void EnumPartitions2(unsigned int m)
{
    unsigned int i;

    if (m > MAX_INTEGER) {
        return;
    }

    P[0] = 1UL;
    P[1] = 1UL;

    for (i = 2U; i <= m; ++i) {
        unsigned int j = 1U;
        unsigned int omega = 1U;
        int sign = 1;
        unsigned long int sum = 0UL;

        while (omega <= i) {
            unsigned int omega2 = omega + j;

            if (sign > 0) {
                sum += P[i - omega];
                if (omega2 <= i) {
                    sum += P[i - omega2];
                }
            } else {
                sum -= P[i - omega];
                if (omega2 <= i) {
                    sum -= P[i - omega2];
                }
            }

            omega += 3U * j + 1U;
            ++j;
            sign = -sign;
        }
        P[i] = sum;
    }
}

int main(void)
{
    size_t i;
    unsigned int j;
    size_t M = 0U;

    EnumPartitions2(MAX_INTEGER);

    printf(" n  M q(M) GP(n)    P(n)     D(n,M)  ");
    for (i = 0U; i < 12U; ++i) {
        printf("%2lu ", GPN[i]);
    }
    puts("\n-------------------------------------"
         "-----------------------------------");

    for (j = 1U; j <= MAX_INTEGER; ++j) {
        unsigned long long int res = 1ULL;
        unsigned long int prod[16];
        size_t k = 0U;

        if ((M + 1U) < MAX_GPN && (unsigned long int)j == GPN[M + 1U]) {
            ++M;
        }

        printf("%2u %2zu  %2lu %5u %7lu ", j, M + 1U, GPN[M], GP[j], P[j]);
        for (i = 0U; i <= M; ++i) {
            unsigned long int r = ((unsigned long int)j / GPN[i]) + 1UL;
            prod[k++] = r;
            res *= (unsigned long long int)r;
        }

        printf("%10llu ", res);
        for (i = 0U; i < k; ++i) {
            printf("%2lu ", prod[i]);
        }
        puts("");
    }

    return EXIT_SUCCESS;
}
/* EOF: gpn_part.c */
