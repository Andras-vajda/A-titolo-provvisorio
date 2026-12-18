/*************************************************************************
**************************************************************************
**                                                                      **
**  PROGRAMMA......:  RndData.c                                         **
**  AUTORE.........:  M.A.W. 1968                                       **
**  LICENZA........:  Public Domain                                     **
**  DATA...........:  22/ago/2015 (rev. 18/dic/2026)                    **
**  VERSIONE.......:  1.1                                               **
**                                                                      **
**  Descrizione....:  Generatore di istanze casuali (file header        **
**                    GI_data*.h) per Stable_GI.c, basato sullo shuffle **
**                    in-place di Knuth; include come bonus gli         **
**                    algoritmi di unranking di Myrvold & Ruskey.       **
**                                                                      **
**************************************************************************
*************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/************************************************************************/
/* Dimensione massima delle permutazioni (0xFF riservato a BLANK)       */
#define PERM_SIZE 254U
/************************************************************************/

typedef unsigned int perm_t;

/************************************************************************/
static const char hdr[] =
    "#ifndef GI_DATA_RND_H\n"
    "#define GI_DATA_RND_H\n\n"
    "#define PROBLEM_SIZE %lu\n\n"
    "/************************************************************************/\n"
    "/************************************************************************/\n\n"
    "/* Preferenze maschili */\n"
    "unsigned int M_choice[PROBLEM_SIZE][PROBLEM_SIZE] = {\n";

static const char f_pref[] =
    "/* Preferenze femminili */\n"
    "unsigned int F_choice[PROBLEM_SIZE][PROBLEM_SIZE] = {\n";

static const char tail_str[] =
    "/************************************************************************/\n"
    "/************************************************************************/\n\n"
    "#endif /* GI_DATA_RND_H */\n";

static const char eol[] = "},\n";
static const char eoa[] = "}};\n\n";

/************************************************************************/
static void Usage(const char *prog)
{
    fprintf(stderr,
            "USO: %s <size>\n"
            "Dove <size> e' la dimensione della tabella (4 <= size <= %u).\n\n",
            prog, (unsigned int)PERM_SIZE);
}
/************************************************************************/
/* Shuffle di Knuth, modificato per operare in-place.                   */
/************************************************************************/
static void Knuth_perm(size_t size, perm_t *pi)
{
    size_t i;

    for (i = size; i > 1U; --i) {
        perm_t t;
        size_t p = (size_t)rand() % i;

        /* SWAP(pi[i - 1], pi[p]) */
        t = pi[p];
        pi[p] = pi[i - 1U];
        pi[i - 1U] = t;
    }
}
/************************************************************************/
/* Unranking Myrvold-Ruskey (bonus didattico)                           */
/************************************************************************/
void unrank(size_t size, size_t rank, perm_t *pi)
{
    size_t i;

    for (i = size; i > 0U; --i) {
        perm_t t;
        size_t mod = rank % i;

        t = pi[i - 1U];
        pi[i - 1U] = pi[mod];
        pi[mod] = t;

        rank /= i;
    }
}
/************************************************************************/
/* Inizializza la permutazione identica {0, 1, ..., size - 1}.          */
/************************************************************************/
static void init_perm(size_t size, perm_t *pi)
{
    size_t i;
    for (i = 0U; i < size; ++i) {
        pi[i] = (perm_t)i;
    }
}
/************************************************************************/
/* Stampa una singola riga della matrice di preferenze.                 */
/************************************************************************/
static void print_perm(const size_t size, const perm_t *pi, const char *end_str)
{
    size_t i;
    printf("        {%2u", pi[0]);
    for (i = 1U; i < size; ++i) {
        printf(",%2u", pi[i]);
    }
    fputs(end_str, stdout);
}
/************************************************************************/
int main(int argc, char *argv[])
{
    perm_t pi[PERM_SIZE];
    size_t i, s;
    long parsed;
    char *endptr;

    srand((unsigned int)time(NULL));

    if (argc < 2) {
        Usage(argv[0]);
        return EXIT_FAILURE;
    }

    parsed = strtol(argv[1], &endptr, 10);
    if ((*endptr != '\0') || (parsed < 4L) || (parsed > (long)PERM_SIZE)) {
        Usage(argv[0]);
        return EXIT_FAILURE;
    }
    s = (size_t)parsed;

    printf(hdr, (unsigned long)s);
    init_perm(s, pi);
    for (i = 0U; i < s - 1U; ++i) {
        Knuth_perm(s, pi);
        print_perm(s, pi, eol);
    }
    Knuth_perm(s, pi);
    print_perm(s, pi, eoa);

    fputs(f_pref, stdout);
    for (i = 0U; i < s - 1U; ++i) {
        Knuth_perm(s, pi);
        print_perm(s, pi, eol);
    }
    Knuth_perm(s, pi);
    print_perm(s, pi, eoa);
    fputs(tail_str, stdout);

    return EXIT_SUCCESS;
}
/* EOF: RndData.c */
