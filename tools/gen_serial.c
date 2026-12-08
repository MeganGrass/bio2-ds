/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\gen_serial.c
 */

/*
    Writes Bio2\def\SERIAL.H, defining Serial_no with the current build's date/time in place
    of the frozen retail value ("CAPCOM-Jul 21 1998-12:41:47-CAPCOM", the literal bytes in
    SLUS_007.48 -- the real build pipeline substituted its own timestamp here before the final
    gold-master link, the same way this tool does now). Runs once at the start of every `make`
    build, before any file is compiled.

    Known, deliberate exception to byte-identical matching: this field intentionally differs
    from the frozen baseline on every build, since it is meant to carry the actual build time.

    usage: gen_serial   (run from the project root, like the Makefile does)
*/
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <direct.h>

int main(void)
{
    static const char* const MONTH[12] =
    {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec",
    };

    time_t now = time(NULL);
    struct tm* t = localtime(&now);

    char stamp[32];
    snprintf(stamp, sizeof stamp, "%s %2d %04d-%02d:%02d:%02d",
        MONTH[t->tm_mon], t->tm_mday, t->tm_year + 1900, t->tm_hour, t->tm_min, t->tm_sec);

    _mkdir("Bio2");
    _mkdir("Bio2\\def");

    FILE* o = fopen("Bio2\\def\\SERIAL.H", "wb");
    if (!o)
    {
        fprintf(stderr, "gen_serial: cannot write Bio2\\def\\SERIAL.H\n");
        return 1;
    }
    fprintf(o,
        "/*\n"
        " *  Resident Evil 2 DUAL SHOCK Version (1998)\n"
        " *  Complete Decompilation (MIPS R3000A ASM -> C)\n"
        " *\n"
        " *  Sony PlayStation (1994)\n"
        " *  SLUS-00748 (Leon), SLUS-00756 (Claire)\n"
        " *  SLPS-01510 (Leon), SLPS-01511 (Claire)\n"
        " *\n"
        " *  D:\\Bio2\\def\\SERIAL.H\n"
        " *\n"
        " *  note: this file is auto-generated before executable build process\n"
        " */\n"
        "\n"
        "#ifndef SERIAL_H\n"
        "#define SERIAL_H\n"
        "\n"
        "// UCHAR Serial_no[35] = \"CAPCOM-Jul 21 1998-12:41:47-CAPCOM\";\n"
        "\n"
        "UCHAR Serial_no[35] = \"CAPCOM-%s-CAPCOM\";\n"
        "\n"
        "#endif // SERIAL_H\n",
        stamp);
    fclose(o);
    return 0;
}
