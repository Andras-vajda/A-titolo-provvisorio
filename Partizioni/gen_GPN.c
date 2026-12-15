/*
** gen_GPN.c -- Generatore della tabella statica gpn_table.h dei primi
** 204 numeri pentagonali generalizzati positivi (OEIS A001318).
** Profilo: ISO C99 (MSVC, Clang/Borland, GCC), zero warning.
*/
#include <stdio.h>
#include <stdlib.h>

#define MAX_GPN_PAIRS 102U

int main(void)
{
    unsigned long int j;

    printf("#ifndef GPN_TABLE_H\n"
           "#define GPN_TABLE_H\n\n"
           "#define MAX_GPN %luU\n\n"
           "static const unsigned long int GPN[MAX_GPN] = {\n",
           2UL * MAX_GPN_PAIRS);

    for (j = 1UL; j <= MAX_GPN_PAIRS; ++j) {
        unsigned long int gpn1 = j * (3UL * j - 1UL) / 2UL;
        unsigned long int gpn2 = j * (3UL * j + 1UL) / 2UL;

        printf("%5luUL, %5luUL%s",
               gpn1, gpn2,
               (j == MAX_GPN_PAIRS) ? "\n};\n\n#endif /* GPN_TABLE_H */\n"
                                    : ", ");
        if ((j % 4UL) == 0UL && j != MAX_GPN_PAIRS) {
            puts("");
        }
    }

    return EXIT_SUCCESS;
}
/* EOF: gen_GPN.c */
