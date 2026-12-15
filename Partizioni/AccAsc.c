/*
** AccAsc.c -- Generazione esaustiva delle partizioni di un intero positivo.
** Implementa AccelDesc (Zoghbi & Stojmenovic, 1994/1998) e
** AccelAsc (Kelleher & O'Sullivan, 2009/2014).
** Profilo: ISO C99 (MSVC, Clang/Borland, GCC), zero warning.
*/
#include <stdio.h>
#include <stdlib.h>

#define PART_SIZE 128U

/* Contatore globale delle partizioni generate */
static size_t cnt;

static void DisplayPart(const unsigned int c[], size_t s)
{
    size_t i;

    printf("%5zu: ", ++cnt);
    for (i = 1U; i <= s; ++i) {
        printf("%3u", c[i]);
    }
    puts("");
}

static void AccelDesc(unsigned int n)
{
    size_t i, j, k;
    unsigned int m;
    unsigned int part[PART_SIZE];

    if (n == 0U || n >= PART_SIZE) {
        return;
    }

    cnt = 0U;
    for (i = 2U; i <= n; ++i) {
        part[i] = 1U;
    }

    i = 1U;
    j = (n > 1U) ? 1U : 0U;
    part[1] = n;

    printf("\n** AccelDesc(%u)\n", n);
    DisplayPart(part, 1U);

    while (j != 0U) {
        if (part[j] == 2U) {
            part[j] = 1U;
            --j;
            ++i;
        } else {
            part[j] -= 1U;
            m = part[j];
            k = i - j + 1U;

            while (k >= m) {
                part[++j] = m;
                k -= m;
            }

            if (k == 0U) {
                i = j;
            } else {
                i = j + 1U;
                if (k > 1U) {
                    part[++j] = (unsigned int)k;
                }
            }
        }
        DisplayPart(part, i);
    }
}

static void AccelAsc(unsigned int n)
{
    size_t i, m;
    unsigned int j, k;
    unsigned int part[PART_SIZE];

    if (n == 0U || n >= PART_SIZE) {
        return;
    }

    cnt = 0U;
    i = 2U;
    j = n - 1U;
    part[1] = 0U;

    printf("\n** AccelAsc(%u)\n", n);

    while (i != 1U) {
        --i;
        k = part[i] + 1U;

        while ((k << 1) <= j) {
            part[i] = k;
            j -= k;
            ++i;
        }

        m = i + 1U;
        while (k <= j) {
            part[i] = k;
            part[m] = j;
            DisplayPart(part, m);
            ++k;
            --j;
        }

        j += k - 1U;
        part[i] = j + 1U;
        DisplayPart(part, i);
    }
}

int main(void)
{
    size_t i;
    const unsigned int test_vect[] = {5U, 12U, 32U};
    const size_t n_tests = sizeof(test_vect) / sizeof(test_vect[0]);

    for (i = 0U; i < n_tests; ++i) {
        AccelDesc(test_vect[i]);
        AccelAsc(test_vect[i]);
    }
    return EXIT_SUCCESS;
}
/* EOF: AccAsc.c */
