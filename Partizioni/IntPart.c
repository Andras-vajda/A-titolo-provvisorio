/*
** IntPart.c -- Algoritmo 3.6 di Kreher & Stinson (ricorrenza di Euler).
** Versione C99 auditata con controllo di capienza MAX_N.
*/
#include <stdio.h>
#include <stdlib.h>

#define MAX_N 24

static int P[MAX_N + 1];

static void EnumPartitions2(int m)
{
    int i;

    if (m < 0 || m > MAX_N) {
        return;
    }

    P[0] = 1;
    P[1] = 1;

    for (i = 2; i <= m; ++i) {
        int j = 1;
        int sum = 0;
        int omega = 1;
        int sign = 1;

        while (omega <= i) {
            int omega2 = omega + j;

            sum += sign * P[i - omega];
            if (omega2 <= i) {
                sum += sign * P[i - omega2];
            }

            omega += 3 * j + 1;
            ++j;
            sign = -sign;
        }
        P[i] = sum;
    }
}

int main(void)
{
    int i;
    const int n = 22;

    printf("\nTest of Algorithm 3.6 with n = %d\n\n", n);
    EnumPartitions2(n);

    printf(" n   |");
    for (i = 1; i <= n; ++i) {
        printf("%5d", i);
    }
    printf("\n-----|");
    for (i = 1; i <= n; ++i) {
        printf("-----");
    }
    printf("\nP[n] |");
    for (i = 1; i <= n; ++i) {
        printf("%5d", P[i]);
    }
    printf("\n\nEnd of all tests.\n\n");
    return EXIT_SUCCESS;
}
/* EOF: IntPart.c */
