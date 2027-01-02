/* hybout.h -- force-included when hyb.c is built into the Windows program: hyb.c's printf goes to HYBOUT (a file)
   instead of stdout. A GUI program started without a console may have no valid stdout on real Windows, which made
   the hybrid child write nothing (bug seen 2027-01-02: 3n+1 gave 0 cycles). */
#include <stdio.h>
extern FILE* HYBOUT;
#define printf(...) fprintf(HYBOUT ? HYBOUT : stdout, __VA_ARGS__)
