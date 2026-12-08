/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\lf2crlf.c
 */

/*
    Copies a text file, converting every bare LF to CRLF, to a build-only temp path.

    ASPSX 2.56 rejects a bare LF line ("Illegal character '\n' (10) in input", looping instead of
    erroring cleanly) when assembling a .S file directly, as the Makefile and tools\sdklibbuild.c
    both do for a handful of hand-written assembly sources. Project source files are LF, UTF-8, no
    BOM -- this tool bridges the two without storing CRLF in any source file: it writes the CRLF
    copy under the build's output directory (build\PlayStation\...), and ASPSX reads that copy, never the checked-in .S.

    usage: lf2crlf IN.S OUT.S
*/
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "usage: lf2crlf IN.S OUT.S\n");
        return 1;
    }
    FILE* in = fopen(argv[1], "rb");
    if (!in)
    {
        fprintf(stderr, "lf2crlf: cannot open %s\n", argv[1]);
        return 1;
    }
    FILE* out = fopen(argv[2], "wb");
    if (!out)
    {
        fprintf(stderr, "lf2crlf: cannot write %s\n", argv[2]);
        fclose(in);
        return 1;
    }
    int c, prev = 0;
    while ((c = fgetc(in)) != EOF)
    {
        if (c == '\n' && prev != '\r')
        {
            fputc('\r', out);
        }
        fputc(c, out);
        prev = c;
    }
    fclose(in);
    fclose(out);
    return 0;
}
