/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  tools\gen_linkscript.c
 */

/*
    Resolves/reverts the two PSY-Q install-root placeholders (@PSYQ_4_0@, @PSYQ_4_2@) in
    Makefile.link, in place, so that single file is the only thing on disk: at rest it holds the
    placeholders (no hardcoded path, same as the Makefile), and only while PSYLINK is actually
    running does it briefly hold the real paths from tools\sdkroot.ini. PSYLINK reads Makefile.link
    directly and has no variable substitution of its own, so something has to write real paths into
    it before PSYLINK runs; this is that something, and it puts the placeholders straight back right
    after.

    usage: gen_linkscript resolve   (before PSYLINK runs)
           gen_linkscript revert    (right after, regardless of whether the link succeeded)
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

int main(int argc, char** argv)
{
    int revert = (argc > 1 && strcmp(argv[1], "revert") == 0);

    SDKROOTS roots;
    sdkroot_load(&roots);
    char* psyq40_fwd = sdkroot_to_fwd(roots.psyq_4_0);
    char* psyq42_fwd = sdkroot_to_fwd(roots.psyq_4_2);

    size_t slen;
    char* s = read_all("Makefile.link", &slen);
    size_t len1, len2;
    char* s1;
    char* s2;
    if (!revert)
    {
        s1 = replace_all(s, slen, "@PSYQ_4_0@", psyq40_fwd, &len1);
        free(s);
        s2 = replace_all(s1, len1, "@PSYQ_4_2@", psyq42_fwd, &len2);
        free(s1);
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

    printf("gen_linkscript: %s Makefile.link (PSYQ_4_0=%s, PSYQ_4_2=%s)\n",
           revert ? "reverted" : "resolved", roots.psyq_4_0, roots.psyq_4_2);
    return 0;
}
