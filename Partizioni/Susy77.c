/*
** Susy77.c -- Risolve il 964o "Quesito con la Susi" ("La Settimana
** Enigmistica" n. 4577 del 12 dicembre 2019, 4513o concorso settimanale)
** ed enumera tutte le attribuzioni ammissibili ai simboli a, b, c.
** Profilo: ISO C99.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_PARTS 16U
#define FMT_PERMS "\n    %02u: "

/* Totalizzatori: partizioni, partizioni semplici, assegnazioni su a-b-c */
static unsigned int Cnt_parts, Cnt_unique, Cnt_perms;

/* Permutazioni di 3 elementi distinti */
static const unsigned int perms[6][3] = {
    {0U, 1U, 2U}, {0U, 2U, 1U}, {1U, 0U, 2U},
    {1U, 2U, 0U}, {2U, 0U, 1U}, {2U, 1U, 0U}
};

/* Permutazioni di un multinsieme con occorrenze {1, 2} */
static const unsigned int mperms[3][3] = {
    {0U, 1U, 2U}, {1U, 0U, 2U}, {1U, 2U, 0U}
};

static void Visit(const unsigned int a[], unsigned int m)
{
    size_t i, j;

    ++Cnt_parts;
    printf("%02u: %u ", Cnt_parts, a[0]);
    for (i = 1U; i < m; ++i) {
        printf("+ %u ", a[i]);
    }

    /* Per s = 19 (non multiplo di 3) non esistono partizioni j+j+j */
    if (a[0] == a[2]) {
        ++Cnt_perms;
        printf(FMT_PERMS, Cnt_perms);
        printf("a=%u b=%u c=%u ", a[0], a[1], a[2]);
    } else if (a[0] == a[1]) {
        /* Partizione di tipo j+j+k, j > k */
        for (i = 0U; i < 3U; ++i) {
            ++Cnt_perms;
            printf(FMT_PERMS, Cnt_perms);
            for (j = 0U; j < 3U; ++j) {
                printf("%c=%u ", (int)('a' + j), a[2U - mperms[i][j]]);
            }
        }
    } else if (a[1] == a[2]) {
        /* Partizione di tipo j+k+k, j > k */
        for (i = 0U; i < 3U; ++i) {
            ++Cnt_perms;
            printf(FMT_PERMS, Cnt_perms);
            for (j = 0U; j < 3U; ++j) {
                printf("%c=%u ", (int)('a' + j), a[mperms[i][j]]);
            }
        }
    } else {
        /* Partizione semplice (tre parti distinte) */
        ++Cnt_unique;
        for (i = 0U; i < 6U; ++i) {
            ++Cnt_perms;
            printf(FMT_PERMS, Cnt_perms);
            for (j = 0U; j < 3U; ++j) {
                printf("%c=%u ", (int)('a' + j), a[perms[i][j]]);
            }
        }
    }
    puts("");
}

/*
** Genera tutte le partizioni di n in m parti con parte massima <= u.
** Basato sull'algoritmo H di Knuth (TAOCP Vol. 4A, sez. 7.2.1.4).
*/
/* Visit e le sue permutazioni sono specifiche del quesito. */
static void GenParts(unsigned int n, unsigned int m, unsigned int u)
{
    size_t j;
    unsigned int s, x;
    unsigned int a[MAX_PARTS];

    if (m != 3U || n < m) {
        return;
    }

    /* H1: [Initialize.] */
    a[0] = n - m + 1U;
    a[m] = 0U; /* Sentinella */
    for (j = 1U; j < m; ++j) {
        a[j] = 1U;
    }

H2: /* [Visit.] */
    if (a[0] <= u) {
        Visit(a, m);
    }

    if (a[1] + 2U > a[0]) {
        goto H4;
    }

    /* H3: [Tweak a[0] and a[1].] */
    a[0] -= 1U;
    a[1] += 1U;
    goto H2;

H4: /* [Find j.] */
    j = 2U;
    s = a[0] + a[1] - 1U;
    while (j < m && a[j] + 2U > a[0]) {
        s += a[j];
        ++j;
    }

    /* H5: [Increase a[j].] */
    if (j >= m) {
        return;
    }
    x = a[j] + 1U;
    a[j] = x;
    --j;

    /* H6: [Tweak a[0]..a[j].] */
    while (j > 0U) {
        a[j] = x;
        s -= x;
        --j;
    }
    a[0] = s;
    goto H2;
}

int main(void)
{
    const unsigned int mul = 111U;
    unsigned int s, p;
    bool unique[10];
    char val[16];

    Cnt_parts = 0U;
    Cnt_perms = 0U;
    Cnt_unique = 0U;

    for (s = 11U; s < 28U; ++s) {
        size_t i;
        bool valid = true;

        p = mul * s;
        snprintf(val, sizeof(val), "%u", p);

        for (i = 0U; i < 10U; ++i) {
            unique[i] = false;
        }
        for (i = 0U; i < 4U; ++i) {
            unsigned int d = (unsigned int)(val[i] - '0');
            if (unique[d]) {
                valid = false;
                break;
            }
            unique[d] = true;
        }

        if (valid) {
            printf(">> Totale: %u = %u x %u\n\n"
                   "> Elenco delle partizioni di %u in 3 parti:\n",
                   p, mul, s, s);
            GenParts(s, 3U, 9U);
            printf("****************************************\n"
                   ">> Esistono %u diverse partizioni di %u che "
                   "risolvono il problema,\n"
                   ">> a cui corrispondono %u distinte attribuzioni "
                   "ai simboli a, b, c.\n"
                   ">> Di queste, %u sono semplici (parti tutte "
                   "distinte).\n",
                   Cnt_parts, s, Cnt_perms, Cnt_unique);
            break;
        }
    }
    return EXIT_SUCCESS;
}
/* EOF: Susy77.c */
