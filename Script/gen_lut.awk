# MAWK - un CSV di terne differenza per ordine
BEGIN { FS = "," }
{ sub(/\r$/, "") }
FNR == 1 {
    v = $4 + 0
    if (NF != 5 || v < 7 || v > 99 || v == 9 || v in td ||
        (v%6 != 1 && v%6 != 3) || $5 != int(v/6)) { bad=1; exit }
    td[v] = $5
    n++
    next
}
{
    if ($0 !~ /^[0-9]+,[0-9]+,[0-9]+$/) { bad=1; exit }
    ++count[v]
    t[v,count[v]] = $0
}
END {
    if (bad || !n) exit 1
    for (v in td) if (count[v] != td[v]) exit 1
    print "#ifndef _STS_Cyclic_h_\n #define _STS_Cyclic_h_\n\n#include <stdio.h>\n#include <stdlib.h>\n#include <limits.h>\n#include <stdbool.h>\n#include <string.h>\n\n#define MOD(a, b) (((a) % (b) + (b)) % (b))\n#define INFTY UINT_MAX\n\n#define MAX_V 100\n#define MAX_TERNE 2000\n#define MAX_DIFF 16\n"
    print "#define MAX_LUT " n
    print "const unsigned int LUT[MAX_LUT][2] = {"
    for (v=7;v<=99;v++) if (v in td) print "   {" v "," td[v] "},"
    print "};"
    print "typedef struct { unsigned int a, b, c; } Terna_t;"
    print "const Terna_t TERNE_PELTESOHN[MAX_LUT][MAX_DIFF] = {"
    for (v=7;v<=99;v++) if (v in td) {
        print "   {"
        for (j=1;j<=td[v];j++) print "      {" t[v,j] "},"
        print "   },"
    }
    print "};"
    print "#endif"
}
