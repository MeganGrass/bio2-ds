/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\gen_linkscript.c
 */

/*
    Resolves/reverts the placeholders in Makefile.link, in place: the two PSY-Q install roots
    (@PSYQ_4_0@, @PSYQ_4_2@), the per-disc output directory (@OUT@ with single backslashes, @OUTX@ with doubled
    ones for the quoted file("...") strings) and the disc's LIBPAD archive (@LIBPAD@). That single file is the only thing
    on disk: at rest it holds the placeholders (no hardcoded path, same as the Makefile), and only
    while PSYLINK is actually running does it briefly hold the real paths from tools\sdkroot.ini
    and the output directory. PSYLINK reads Makefile.link directly and has no variable
    substitution of its own, so something has to write real paths into it before PSYLINK runs;
    this is that something, and it puts the placeholders straight back right after.

    OUTDIR is the Makefile's OUT (default build\PlayStation\disc-1-en-us). Both modes first turn any directory
    left in the file by an interrupted run (any of the six builds', or OUTDIR) back into placeholders, so
    a failed link never leaves the next build, of any of them, with a stale path.

    LIBPAD is the archive file name inside tools\custom-sdk: LIBPAD.LIB (disc 1, default) or LIBPAD_D2.LIB (disc 2,
    the same archive with the stock PADPORTD member).

    usage: gen_linkscript resolve [OUTDIR [LIBPAD]]   (before PSYLINK runs)
           gen_linkscript revert [OUTDIR [LIBPAD]]    (right after, regardless of whether the link succeeded)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sdkroot.h"

static char* read_all(const char* path, size_t* outlen)
{
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        fprintf(stderr, "gen_linkscript: cannot open %s\n", path);
        exit(1);
    }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* b = malloc((size_t)n + 1);
    if (n && fread(b, 1, (size_t)n, f) != (size_t)n)
    {
        fprintf(stderr, "gen_linkscript: short read %s\n", path);
        exit(1);
    }
    b[n] = 0;
    fclose(f);
    if (outlen)
    {
        *outlen = (size_t)n;
    }
    return b;
}

/* replaces every occurrence of token in s (length slen) with value; returns a fresh buffer */
static char* replace_all(const char* s, size_t slen, const char* token, const char* value, size_t* outlen)
{
    size_t tlen = strlen(token), vlen = strlen(value);
    size_t cap = slen + 64, len = 0;
    char* out = malloc(cap);
    size_t i = 0;
    while (i < slen)
    {
        if (i + tlen <= slen && memcmp(s + i, token, tlen) == 0)
        {
            if (len + vlen + 1 > cap)
            {
                cap = (len + vlen + 1) * 2;
                out = realloc(out, cap);
            }
            memcpy(out + len, value, vlen);
            len += vlen;
            i += tlen;
        }
        else
        {
            if (len + 1 + 1 > cap)
            {
                cap *= 2;
                out = realloc(out, cap);
            }
            out[len++] = s[i++];
        }
    }
    out[len] = 0;
    *outlen = len;
    return out;
}

/*
    Swaps the quoted output-directory prefix between its real form and its placeholder. Every use in
    Makefile.link has the shape "<dir><sep>file" (sep is one backslash, or two in the doubled form), so
    matching the quote and the separator keeps a short or odd OUT value from rewriting anything else.
    to_token: dir -> placeholder; otherwise placeholder -> dir.
*/
static char* swap_outdir(char* s, size_t* len, const char* dir, const char* token, const char* sep, int to_token)
{
    char from[600], to[600];
    snprintf(from, sizeof from, "\"%s%s", to_token ? dir : token, sep);
    snprintf(to, sizeof to, "\"%s%s", to_token ? token : dir, sep);
    size_t outlen;
    char* r = replace_all(s, *len, from, to, &outlen);
    free(s);
    *len = outlen;
    return r;
}

/* every spelling of the output directory this file may hold: the single-backslash form (@OUT@) and the doubled form (@OUTX@) */
static char* put_outdir(char* s, size_t* len, const char* dir, int to_token)
{
    char dbl[600];
    size_t j = 0;
    for (const char* p = dir; *p && j + 2 < sizeof dbl; p++)
    {
        dbl[j++] = *p;
        if (*p == '\\')
        {
            dbl[j++] = '\\';
        }
    }
    dbl[j] = 0;
    s = swap_outdir(s, len, dbl, "@OUTX@", "\\\\", to_token);
    return swap_outdir(s, len, dir, "@OUT@", "\\", to_token);
}

/* swaps the LIBPAD archive name between its real form and @LIBPAD@; the one use is the quoted "tools\custom-sdk\<name>" path */
static char* put_libpad(char* s, size_t* len, const char* name, int to_token)
{
    char from[200], to[200];
    snprintf(from, sizeof from, "custom-sdk\\%s\"", to_token ? name : "@LIBPAD@");
    snprintf(to, sizeof to, "custom-sdk\\%s\"", to_token ? "@LIBPAD@" : name);
    size_t outlen;
    char* r = replace_all(s, *len, from, to, &outlen);
    free(s);
    *len = outlen;
    return r;
}

int main(int argc, char** argv)
{
    int revert = (argc > 1 && strcmp(argv[1], "revert") == 0);
    const char* outdir = (argc > 2 && argv[2][0]) ? argv[2] : "build\\PlayStation\\disc-1-en-us";
    const char* libpad = (argc > 3 && argv[3][0]) ? argv[3] : "LIBPAD.LIB";
    static const char* const KNOWN_OUT[] =
    {
        "build\\PlayStation\\disc-1-en-us", "build\\PlayStation\\disc-2-en-us",
        "build\\PlayStation\\disc-1-ja-jp", "build\\PlayStation\\disc-2-ja-jp",
        "build\\PlayStation\\disc-1-it-it", "build\\PlayStation\\disc-2-it-it",
        "build\\PlayStation\\disc-1-de-de", "build\\PlayStation\\disc-2-de-de",
        "build\\PlayStation\\disc-1-fr-fr", "build\\PlayStation\\disc-2-fr-fr",
        "build\\PlayStation\\disc-1-es-es", "build\\PlayStation\\disc-2-es-es",
        "build\\PlayStation\\disc-1-en-gb", "build\\PlayStation\\disc-2-en-gb"
    };

    SDKROOTS roots;
    sdkroot_load(&roots);
    char* psyq40_fwd = sdkroot_to_fwd(roots.psyq_4_0);
    char* psyq42_fwd = sdkroot_to_fwd(roots.psyq_4_2);

    size_t slen;
    char* s = read_all("Makefile.link", &slen);
    size_t len1, len2;
    char* s1;
    char* s2;

    /* a failed link leaves the file resolved, possibly for another build: always start from the placeholders */
    for (size_t i = 0; i < sizeof KNOWN_OUT / sizeof KNOWN_OUT[0]; i++)
    {
        s = put_outdir(s, &slen, KNOWN_OUT[i], 1);
    }
    s = put_outdir(s, &slen, outdir, 1);
    s = put_libpad(s, &slen, "LIBPAD.LIB", 1);
    s = put_libpad(s, &slen, "LIBPAD_D2.LIB", 1);

    if (!revert)
    {
        s1 = replace_all(s, slen, "@PSYQ_4_0@", psyq40_fwd, &len1);
        free(s);
        s2 = replace_all(s1, len1, "@PSYQ_4_2@", psyq42_fwd, &len2);
        free(s1);
        s2 = put_outdir(s2, &len2, outdir, 0);
        s2 = put_libpad(s2, &len2, libpad, 0);
    }
    else
    {
        s1 = replace_all(s, slen, psyq40_fwd, "@PSYQ_4_0@", &len1);
        free(s);
        s2 = replace_all(s1, len1, psyq42_fwd, "@PSYQ_4_2@", &len2);
        free(s1);
    }

    FILE* out = fopen("Makefile.link", "wb");
    if (!out)
    {
        fprintf(stderr, "gen_linkscript: cannot write Makefile.link\n");
        return 1;
    }
    fwrite(s2, 1, len2, out);
    fclose(out);
    free(s2);
    free(psyq40_fwd);
    free(psyq42_fwd);

    printf("gen_linkscript: %s Makefile.link (PSYQ_4_0=%s, PSYQ_4_2=%s, OUT=%s, LIBPAD=%s)\n",
           revert ? "reverted" : "resolved", roots.psyq_4_0, roots.psyq_4_2, outdir, libpad);
    return 0;
}
