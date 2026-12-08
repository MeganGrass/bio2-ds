/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\sdkroot.h
 */

/*
    Shared helper: loads each PSY-Q SDK revision's install root from tools\sdkroot.ini, read next
    to this executable, so an end user building the project can point at wherever they installed
    those SDK archives without editing any source file or the Makefile. The build genuinely needs
    several different PSY-Q releases side by side (specific older/newer library members, to match
    the retail executable byte for byte), so each one is its own ini key; none of them has to live
    under a shared parent directory or keep its original folder name. tools\sdkroot.ini is the only
    place these paths are allowed to live -- no copy of any of them is hardcoded anywhere else in
    this codebase, not even as a silent fallback, so there is exactly one place for an end user to
    edit. A missing ini, or a missing key in it, is a hard error here, not a silent default: no file
    could print a sensible default path for a machine it has never seen.
*/
#ifndef SDKROOT_H
#define SDKROOT_H
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char psyq_4_0[MAX_PATH];        /* PSYQ_4_0 */
    char psyq_3_7[MAX_PATH];        /* PSYQ_3_7 */
    char psyq_4_2[MAX_PATH];        /* PSYQ_4_2 */
    char psyq_4_3[MAX_PATH];        /* PSYQ_4_3 */
    char psyq_4_0_ver2[MAX_PATH];   /* PSYQ_4_0_VER_2 */
} SDKROOTS;

static void sdkroot_exe_dir(char* out, size_t outsz)
{
    char path[MAX_PATH];
    DWORD n = GetModuleFileNameA(NULL, path, sizeof path);
    if (n == 0 || n >= sizeof path)
    {
        strncpy(out, ".", outsz);
        return;
    }
    char* slash = strrchr(path, '\\');
    if (slash)
    {
        *slash = 0;
    }
    else
    {
        strcpy(path, ".");
    }
    strncpy(out, path, outsz - 1);
    out[outsz - 1] = 0;
}

/* exits with a clear message if ini_path or key is missing -- no hardcoded fallback path */
static void sdkroot_ini_require(const char* ini_path, const char* key, char* out, size_t outsz)
{
    FILE* f = fopen(ini_path, "rb");
    if (!f)
    {
        fprintf(stderr, "sdkroot: %s not found. Create it with one line per PSY-Q revision, e.g.\n"
                         "  %s=C:\\path\\to\\your\\PSY-Q_4_0\n", ini_path, key);
        exit(1);
    }
    size_t keylen = strlen(key);
    char line[512];
    while (fgets(line, sizeof line, f))
    {
        char* h = strchr(line, '#');
        if (h)
        {
            *h = 0;
        }
        char* s = line;
        while (*s == ' ' || *s == '\t')
        {
            s++;
        }
        if (strncmp(s, key, keylen) == 0 && s[keylen] == '=')
        {
            char* val = s + keylen + 1;
            size_t vl = strlen(val);
            while (vl > 0 && (val[vl - 1] == '\n' || val[vl - 1] == '\r' || val[vl - 1] == ' ' || val[vl - 1] == '\t'))
            {
                val[--vl] = 0;
            }
            if (vl > 0)
            {
                strncpy(out, val, outsz - 1);
                out[outsz - 1] = 0;
                fclose(f);
                return;
            }
            break;
        }
    }
    fclose(f);
    fprintf(stderr, "sdkroot: %s has no %s= line. Add one, e.g.\n"
                     "  %s=C:\\path\\to\\your\\%s\n", ini_path, key, key, key);
    exit(1);
}

/*
    Fills every field of r from tools\sdkroot.ini next to this executable. Exits with a clear
    message if the ini or any one of the five keys is missing -- see the file header for why there
    is no hardcoded fallback.
*/
static void sdkroot_load(SDKROOTS* r)
{
    char exe_dir[MAX_PATH];
    sdkroot_exe_dir(exe_dir, sizeof exe_dir);
    char ini_path[MAX_PATH + 32];
    snprintf(ini_path, sizeof ini_path, "%s\\sdkroot.ini", exe_dir);
    sdkroot_ini_require(ini_path, "PSYQ_4_0", r->psyq_4_0, sizeof r->psyq_4_0);
    sdkroot_ini_require(ini_path, "PSYQ_3_7", r->psyq_3_7, sizeof r->psyq_3_7);
    sdkroot_ini_require(ini_path, "PSYQ_4_2", r->psyq_4_2, sizeof r->psyq_4_2);
    sdkroot_ini_require(ini_path, "PSYQ_4_3", r->psyq_4_3, sizeof r->psyq_4_3);
    sdkroot_ini_require(ini_path, "PSYQ_4_0_VER_2", r->psyq_4_0_ver2, sizeof r->psyq_4_0_ver2);
}

/*
    Returns a heap copy of s with every '\' turned into '/' -- CPPPSX/CC1PSX's -I arguments want
    forward slashes; everything else in this pipeline uses backslash. Caller frees the result.
*/
static char* sdkroot_to_fwd(const char* s)
{
    char* r = (char*)malloc(strlen(s) + 1);
    size_t i = 0;
    for (; s[i]; i++)
    {
        r[i] = (s[i] == '\\') ? '/' : s[i];
    }
    r[i] = 0;
    return r;
}

#endif
