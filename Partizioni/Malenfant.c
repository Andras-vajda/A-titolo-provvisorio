/*
** Malenfant.c -- Tabella comparativa di P(n) e dello spazio Dq(n, M)
** per la formula finita di Malenfant (1 <= n <= 50).
** Profilo: ISO C99 (MSVC, Clang/Borland, GCC), zero warning.
*/
#include <stdio.h>
#include <stdlib.h>

#define MAX_PENTA 11U
#define MAX_PART  51U

static const unsigned int GP[MAX_PENTA] = {
    0U, 1U, 2U, 5U, 7U, 12U, 15U, 22U, 26U, 35U, 40U
};

static unsigned long int P[MAX_PART];
static unsigned int Coef[MAX_PENTA];

static void EnumPartitions2(unsigned int m)
{
    unsigned int i;

    if (m >= MAX_PART) {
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
    unsigned int i;
    size_t M;

    EnumPartitions2(50U);

    printf("n |p(n)   |M |gp(M)|Dq(n,M)     |");
    for (i = 1U; i < MAX_PENTA; ++i) {
        printf("%3u", GP[i]);
    }
    puts("\n-------------------------------------"
         "------------------------------------");

    for (i = 1U, M = 1U; i < MAX_PART; ++i) {
        size_t j;
        unsigned long long int Dq = 1ULL;

        if ((M + 1U) < MAX_PENTA && GP[M + 1U] == i) {
            ++M;
        }

        for (j = 1U; j <= M; ++j) {
            Coef[j] = 1U + i / GP[j];
            Dq *= (unsigned long long int)Coef[j];
        }

        printf("%2u|%7lu|%2zu|%5u|%12llu|", i, P[i], M, GP[M], Dq);
        for (j = 1U; j <= M; ++j) {
            printf("%3u", Coef[j]);
        }
        puts("");
    }

    return EXIT_SUCCESS;
}
/* EOF: Malenfant.c */
