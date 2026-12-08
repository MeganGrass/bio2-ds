/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\ccps.c
 */

/*
    Compiles one game source with the PSY-Q 4.0 compiler.

    Pipeline: preprocess -> PSY-Q_4_0\COMPILER\CC1PSX.EXE (GNU C 2.7.2.SN32.3.7) -> .s rewrites for
    ASPSX 2.56 -> ASPSX. The CCPSX 3.02 driver is not used for the compile: it reads PSYQ.INI from
    the directory in PSYQ_PATH (machine-wide C:\Framework\SDK\PSX\BIN) and runs the compiler named
    there, GCC 2.95.2, not the 4.0 compiler. The 4.0 cpppsx (GNU CPP 2.7.2, a Windows NT 3.5 build)
    finds no header through any -I directory on this machine, so preprocessing uses
    PSY-Q_4_0\COMPILER\CPPPSX.EXE (GNU CPP 2.7.2, 4.0) with the macro set the 4.0 driver passes and
    the 4.0 headers (INCLUDE and INCLUDE\SYS, where 4.0 keeps TYPES.H); LIBPAD.H is not in 4.0 and
    comes from the 4.2 include. LIBAPI.H, MCGUI.H and INLINE_S.H are no longer included.
    Preprocessing does not change code generation.

    Bio2\def holds headers/sources shared project-wide (TYPES.H, FLAG.H, etc.) separately from
    the overlay-specific files that sit directly in Bio2\prog. Bio2\def, Bio2\prog and Bio2 are
    always added as -I paths, in that order, ahead of the compiled file's own directory and the
    PSY-Q include dirs, regardless of which directory the compiled file itself lives in. Some files
    in Bio2\prog and Bio2\def quote-include files from the other directory (e.g. a Bio2\prog file
    #includes DEF\X.H and LIB\X.H headers), and the Bio2 root is what resolves the #include
    "DEF\X.H" and "LIB\X.H" forms. This also keeps the PSY-Q SDK's own INCLUDE\SYS\TYPES.H
    (same filename as the project's own TYPES.H) from shadowing the project's copy. The project's own
    TYPES.H reaches that SDK header explicitly as <SYS/TYPES.H>, not the ambiguous <TYPES.H>, since an
    unqualified <TYPES.H> there would now resolve back to itself (already mid-expansion, guarded by
    its own #ifndef) instead of the SDK's copy.

    DS has no .sdata and no $gp-based loads or stores: the compiler's .sdata is renamed .data and
    ASPSX runs at -G0, so every global is addressed by the lui/lo pair the assembler expands. The
    compiler's -G value still steers whether an address is kept in a register and where cc1psx
    writes data: at -G 0 an object's data, string literals, local-initialiser templates and jump
    tables come out in source order in one .rdata stream, as DS has them (at -G 16 cc1psx writes
    all data before the code and the jump tables after it).

    usage: ccps [-Wa,sNAME | -sNAME] [-D...] SRC.C -oOUT.OBJ   (other CCPSX-style flags are ignored)
      CCPS_FLAGS: compiler flags (default -O2 -G 0 -membedded-data -Wall -comments-c++, the
      Makefile's CCFLAGS). CCPS_KEEP=1 keeps OUT.OBJ.tmp.i and .tmp.s. CCPS_DRIVER=1 compiles
      through CCPSX.EXE instead, with PSYQ_PATH pointing at tools\PSYQ40. CCPS_GLOBAL_STATIC=1
      (test harness only) exports every static function the object defines, for the overlay link
      map. CCPS_NODMPSX=1 keeps the raw GTE placeholder words unrewritten.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include <stdint.h>
#include <process.h>
#include <errno.h>
#include <direct.h>
#include "sdkroot.h"

/*
    system() on Windows runs the whole command string through cmd.exe, which has its own
    quote-stripping rules for a command line that starts with a quoted path and contains further
    quoted arguments later; that produced "The filename, directory name, or volume label syntax is
    incorrect." for a perfectly valid command here. _spawnv hands the argv array straight to
    CreateProcess with no shell re-parsing.
*/
typedef struct
{
    char** v;
    int n, cap;
} ARGV;

static void av_init(ARGV* a)
{
    a->cap = 32;
    a->n = 0;
    a->v = malloc(sizeof(char*) * a->cap);
    a->v[0] = NULL;
}

static void av_push(ARGV* a, const char* s)
{
    if (a->n + 2 > a->cap)
    {
        a->cap *= 2;
        a->v = realloc(a->v, sizeof(char*) * a->cap);
    }
    a->v[a->n++] = strdup(s);
    a->v[a->n] = NULL;
}

static void av_push_split(ARGV* a, const char* s)
{
    const char* p = s;
    while (*p)
    {
        while (*p == ' ' || *p == '\t')
        {
            p++;
        }
        if (!*p)
        {
            break;
        }
        const char* start = p;
        while (*p && *p != ' ' && *p != '\t')
        {
            p++;
        }
        char* tok = malloc((size_t)(p - start) + 1);
        memcpy(tok, start, (size_t)(p - start));
        tok[p - start] = 0;
        av_push(a, tok);
        free(tok);
    }
}

static int run_argv(const char* prog, ARGV* a)
{
    int r = (int)_spawnv(_P_WAIT, prog, (const char* const*)a->v);
    if (r == -1)
    {
        fprintf(stderr, "ccps: cannot launch %s: %s\n", prog, strerror(errno));
        exit(1);
    }
    return r;
}

typedef struct
{
    char* data;
    size_t len, cap;
} SBUF;

static void sb_init(SBUF* b)
{
    b->cap = 4096;
    b->len = 0;
    b->data = malloc(b->cap);
    b->data[0] = 0;
}

static void sb_ensure(SBUF* b, size_t extra)
{
    if (b->len + extra + 1 > b->cap)
    {
        while (b->len + extra + 1 > b->cap)
        {
            b->cap *= 2;
        }
        b->data = realloc(b->data, b->cap);
    }
}

static void sb_add(SBUF* b, const char* s, size_t n)
{
    sb_ensure(b, n);
    memcpy(b->data + b->len, s, n);
    b->len += n;
    b->data[b->len] = 0;
}

static void sb_cstr(SBUF* b, const char* s)
{
    sb_add(b, s, strlen(s));
}

static void sb_fmt(SBUF* b, const char* fmt, ...)
{
    char tmp[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(tmp, sizeof tmp, fmt, ap);
    va_end(ap);
    sb_cstr(b, tmp);
}

static char* read_all(const char* path, size_t* outlen)
{
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        fprintf(stderr, "ccps: cannot open %s\n", path);
        exit(1);
    }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* b = malloc((size_t)n + 1);
    if (n && fread(b, 1, (size_t)n, f) != (size_t)n)
    {
        fprintf(stderr, "ccps: short read %s\n", path);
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

static void write_all(const char* path, const char* data, size_t len)
{
    FILE* f = fopen(path, "wb");
    if (!f)
    {
        fprintf(stderr, "ccps: cannot write %s\n", path);
        exit(1);
    }
    if (len && fwrite(data, 1, len, f) != len)
    {
        fprintf(stderr, "ccps: short write %s\n", path);
        exit(1);
    }
    fclose(f);
}

static int is_word_char(char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

static int truthy(const char* v)
{
    return v && *v && strcmp(v, "0") != 0;
}

/* ---------------- %hi(EXPR) / %lo(EXPR) global expansion ---------------- */

static char* expand_percent(const char* s, size_t slen, const char* tag, const char* pre, const char* post, size_t* outlen)
{
    SBUF out;
    sb_init(&out);
    size_t taglen = strlen(tag);
    size_t i = 0, copied = 0;
    while (1)
    {
        size_t j = i;
        int found = 0;
        for (; j + taglen <= slen; j++)
        {
            if (memcmp(s + j, tag, taglen) == 0)
            {
                found = 1;
                break;
            }
        }
        if (!found)
        {
            sb_add(&out, s + copied, slen - copied);
            break;
        }
        size_t argstart = j + taglen, k = argstart;
        while (k < slen && s[k] != ')' && s[k] != '(')
        {
            k++;
        }
        if (k >= slen || s[k] != ')' || k == argstart)
        {
            /* not a real match: keep scanning */
            i = j + 1;
            continue;
        }
        sb_add(&out, s + copied, j - copied);
        sb_cstr(&out, pre);
        sb_add(&out, s + argstart, k - argstart);
        sb_cstr(&out, post);
        copied = k + 1;
        i = copied;
    }
    *outlen = out.len;
    return out.data;
}

/* ---------------- GTE placeholder map (tools\gte_map.txt) ---------------- */

typedef struct
{
    uint32_t key, val;
} GTEMAP;

static GTEMAP* load_gte_map(const char* path, int* n)
{
    size_t len;
    char* buf = read_all(path, &len);
    GTEMAP* arr = malloc(sizeof(GTEMAP) * 256);
    int cnt = 0;
    char* line = buf;
    while (*line && cnt < 256)
    {
        char* nl = strchr(line, '\n');
        unsigned int a, b;
        if (sscanf(line, "%8x %8x", &a, &b) == 2)
        {
            arr[cnt].key = a;
            arr[cnt].val = b;
            cnt++;
        }
        if (!nl)
        {
            break;
        }
        line = nl + 1;
    }
    free(buf);
    *n = cnt;
    return arr;
}

static int gte_lookup(GTEMAP* m, int n, uint32_t key, uint32_t* val)
{
    for (int i = 0; i < n; i++)
    {
        if (m[i].key == key)
        {
            *val = m[i].val;
            return 1;
        }
    }
    return 0;
}

int main(int argc, char** argv)
{
    char ovl[64] = "";
    char* src = NULL;
    char* out = NULL;
    SBUF cmddefs;
    sb_init(&cmddefs);

    for (int i = 1; i < argc; i++)
    {
        char* a = argv[i];
        if (a[0] == '-' && a[1] == 'D')
        {
            char* p = a + 2;
            char* start = p;
            while (is_word_char(*p))
            {
                p++;
            }
            if (p > start && (*p == 0 || *p == '='))
            {
                sb_cstr(&cmddefs, " ");
                sb_cstr(&cmddefs, a);
                continue;
            }
        }
        if (strncmp(a, "-Wa,s", 5) == 0 && is_word_char(a[5]))
        {
            char* p = a + 5;
            int ok = 1;
            for (char* q = p; *q; q++)
            {
                if (!is_word_char(*q))
                {
                    ok = 0;
                    break;
                }
            }
            if (ok)
            {
                strncpy(ovl, p, sizeof ovl - 1);
                continue;
            }
        }
        if (a[0] == '-' && a[1] == 's' && is_word_char(a[2]))
        {
            char* p = a + 2;
            int ok = 1;
            for (char* q = p; *q; q++)
            {
                if (!is_word_char(*q))
                {
                    ok = 0;
                    break;
                }
            }
            if (ok)
            {
                strncpy(ovl, p, sizeof ovl - 1);
                continue;
            }
        }
        if (a[0] == '-' && a[1] == 'o' && a[2] != 0)
        {
            out = a + 2;
            continue;
        }
        if (strcmp(a, "-o") == 0 && i + 1 < argc)
        {
            out = argv[++i];
            continue;
        }
        size_t al = strlen(a);
        if (al >= 2 && a[al - 2] == '.' && (a[al - 1] == 'c' || a[al - 1] == 'C'))
        {
            src = a;
            continue;
        }
        /* other CCPSX-style flags are ignored */
    }
    if (!src || !out)
    {
        fprintf(stderr, "usage: ccps [-Wa,sNAME] SRC.C -oOUT.OBJ\n");
        return 1;
    }

    char flags_buf[256];
    {
        const char* f = getenv("CCPS_FLAGS");
        strcpy(flags_buf, (f && *f) ? f : "-O2 -G 0 -membedded-data -Wall -comments-c++");
    }

    char tmp[512];
    snprintf(tmp, sizeof tmp, "%s.tmp.s", out);

    char exe_dir[MAX_PATH];
    sdkroot_exe_dir(exe_dir, sizeof exe_dir);
    SDKROOTS roots;
    sdkroot_load(&roots);
    char* psyq40 = roots.psyq_4_0;
    char* psyq40_fwd = sdkroot_to_fwd(psyq40);
    char* psyq42_fwd = sdkroot_to_fwd(roots.psyq_4_2);
    char sdk_buf[600];
    snprintf(sdk_buf, sizeof sdk_buf, "%s/PSYQ", psyq40_fwd);
    const char* sdk = sdk_buf;

    char inc[512];
    {
        const char* v = getenv("PSX_INCLUDE");
        if (v && *v)
        {
            strcpy(inc, v);
        }
        else
        {
            snprintf(inc, sizeof inc, "%s/PSX/INCLUDE", psyq40_fwd);
        }
    }
    _putenv_s("INCLUDE", inc);
    {
        char psyq_path[600];
        snprintf(psyq_path, sizeof psyq_path, "%s\\PSYQ40", exe_dir);
        _putenv_s("PSYQ_PATH", psyq_path);
    }
    {
        const char* oldpath = getenv("PATH");
        if (!oldpath)
        {
            oldpath = "";
        }
        char* newpath = malloc(strlen(oldpath) + strlen(psyq40) * 2 + 64);
        sprintf(newpath, "%s\\COMPILER;%s\\PSYQ;%s", psyq40, psyq40, oldpath);
        _putenv_s("PATH", newpath);
        free(newpath);
    }

    int r;
    if (!truthy(getenv("CCPS_DRIVER")))
    {
        char cpp_buf[600];
        snprintf(cpp_buf, sizeof cpp_buf, "%s/COMPILER/CPPPSX.EXE", psyq40_fwd);
        char cc1_buf[600];
        snprintf(cc1_buf, sizeof cc1_buf, "%s/COMPILER/CC1PSX.EXE", psyq40_fwd);
        const char* cpp = cpp_buf;
        const char* cc1 = cc1_buf;
        char srcdir[512];
        strcpy(srcdir, src);
        {
            char* slash = strrchr(srcdir, '\\');
            char* slash2 = strrchr(srcdir, '/');
            if (slash2 && (!slash || slash2 > slash))
            {
                slash = slash2;
            }
            if (slash)
            {
                *slash = 0;
            }
            else
            {
                strcpy(srcdir, ".");
            }
        }
        char pre[512];
        snprintf(pre, sizeof pre, "%s.tmp.i", out);

        SBUF defs;
        sb_init(&defs);
        sb_cstr(&defs, "-undef -D__GNUC__=2 -D__OPTIMIZE__ -lang-c-c++-comments -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx "
            "-D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D__CHAR_UNSIGNED__ -D_LANGUAGE_C -DLANGUAGE_C");
        sb_cstr(&defs, cmddefs.data);

        char inc47[512];
        {
            const char* v = getenv("PSX_INCLUDE_FALLBACK");
            if (v && *v)
            {
                strcpy(inc47, v);
            }
            else
            {
                snprintf(inc47, sizeof inc47, "%s/INCLUDE", psyq42_fwd);
            }
        }

        ARGV av;
        av_init(&av);
        av_push(&av, cpp);
        av_push_split(&av, defs.data);
        {
            char tok[600];
            av_push(&av, "-IBio2\\def");
            av_push(&av, "-IBio2\\prog");
            av_push(&av, "-IBio2");
            snprintf(tok, sizeof tok, "-I%s", inc);
            av_push(&av, tok);
            snprintf(tok, sizeof tok, "-I%s/SYS", inc);
            av_push(&av, tok);
            snprintf(tok, sizeof tok, "-I%s", inc47);
            av_push(&av, tok);
            snprintf(tok, sizeof tok, "-I%s", srcdir);
            av_push(&av, tok);
        }
        av_push(&av, src);
        av_push(&av, pre);
        r = run_argv(cpp, &av);
        if (r)
        {
            fprintf(stderr, "cpppsx failed (%d)\n", r);
            return 1;
        }

        /* cc1flags = CCPS_FLAGS with "-comments-c++" stripped (driver-only option) and "-G N" joined to "-GN" */
        char cc1flags[256];
        strcpy(cc1flags, flags_buf);
        {
            char* p = strstr(cc1flags, "-comments-c++");
            if (p)
            {
                char* start = p;
                while (start > cc1flags && (start[-1] == ' ' || start[-1] == '\t'))
                {
                    start--;
                }
                memmove(start, p + strlen("-comments-c++"), strlen(p + strlen("-comments-c++")) + 1);
            }
            p = strstr(cc1flags, "-G");
            if (p)
            {
                char* q = p + 2;
                while (*q == ' ' || *q == '\t')
                {
                    q++;
                }
                if (isdigit((unsigned char)*q))
                {
                    memmove(p + 2, q, strlen(q) + 1);
                }
            }
        }
        {
            const char* td = getenv("TMPDIR");
            if (!td || !*td)
            {
                const char* t = getenv("TEMP");
                _putenv_s("TMPDIR", (t && *t) ? t : ".");
            }
        }

        ARGV av2;
        av_init(&av2);
        av_push(&av2, cc1);
        av_push(&av2, "-quiet");
        av_push_split(&av2, cc1flags);
        av_push(&av2, pre);
        av_push(&av2, "-o");
        av_push(&av2, tmp);
        r = run_argv(cc1, &av2);
        if (r)
        {
            fprintf(stderr, "cc1psx failed (%d)\n", r);
            return 1;
        }
        if (!truthy(getenv("CCPS_KEEP")))
        {
            remove(pre);
        }
    }
    else
    {
        /*
            CCPSX.EXE reads PSYQ.INI from the directory in PSYQ_PATH and has no variable
            substitution of its own, so this writes that ini fresh from sdkroot.ini every run
            instead of keeping a static copy with PSYQ_4_0's path baked into five separate lines --
            sdkroot.ini is the only place that path is allowed to live.
        */
        {
            char psyq_dir[600];
            snprintf(psyq_dir, sizeof psyq_dir, "%s\\PSYQ40", exe_dir);
            _mkdir(psyq_dir);
        }
        {
            char ini_path[600];
            snprintf(ini_path, sizeof ini_path, "%s\\PSYQ40\\PSYQ.INI", exe_dir);
            FILE* inif = fopen(ini_path, "wb");
            if (!inif)
            {
                fprintf(stderr, "ccps: cannot write %s\n", ini_path);
                return 1;
            }
            fprintf(inif,
                "[ccpsx]\r\n"
                "compiler_path=%s\\COMPILER\r\n"
                "assembler_path=%s\\PSYQ\r\n"
                "linker_path=%s\\PSYQ\r\n"
                "library_path=%s\\PSX\\LIB\r\n"
                "c_include_path=%s\\PSX\\INCLUDE\r\n"
                "cplus_include_path=%s\\PSX\\INCLUDE\r\n"
                "stdlib=libapi.lib libc2.lib libcard.lib libpress.lib libgpu.lib libgs.lib libgte.lib libcd.lib "
                "libetc.lib libsn.lib libsnd.lib libspu.lib libmath.lib libcomb.lib libtap.lib libmcrd.lib "
                "libds.lib libsio.lib libgun.lib\r\n",
                psyq40, psyq40, psyq40, psyq40, psyq40, psyq40);
            fclose(inif);
        }
        char ccpsx[512];
        snprintf(ccpsx, sizeof ccpsx, "%s/CCPSX.EXE", sdk);
        ARGV av;
        av_init(&av);
        av_push(&av, ccpsx);
        av_push(&av, "-S");
        av_push_split(&av, flags_buf);
        av_push(&av, "-nostdlib");
        {
            char tok[600];
            av_push(&av, "-IBio2\\def");
            av_push(&av, "-IBio2\\prog");
            av_push(&av, "-IBio2");
            snprintf(tok, sizeof tok, "-I%s", inc);
            av_push(&av, tok);
        }
        av_push(&av, src);
        av_push(&av, "-o");
        av_push(&av, tmp);
        r = run_argv(ccpsx, &av);
        if (r)
        {
            fprintf(stderr, "CCPSX failed (%d)\n", r);
            return 1;
        }
    }

    size_t slen;
    char* s = read_all(tmp, &slen);

    /* ---- line-anchored: ^\s*\.sdata\b -> \.data , ^\s*\.set\s+nomacro\b -> .set macro ---- */
    {
        SBUF o;
        sb_init(&o);
        size_t i = 0;
        while (i < slen)
        {
            size_t linestart = i;
            while (i < slen && s[i] != '\n')
            {
                i++;
            }
            size_t lineend = i;
            int term_nl = (i < slen);
            size_t p = linestart;
            while (p < lineend && (s[p] == ' ' || s[p] == '\t'))
            {
                p++;
            }
            int matched = 0;
            if (lineend - p >= 6 && memcmp(s + p, ".sdata", 6) == 0 && (lineend - p == 6 || !is_word_char(s[p + 6])))
            {
                sb_add(&o, s + linestart, p - linestart);
                sb_cstr(&o, ".data");
                sb_add(&o, s + p + 6, lineend - (p + 6));
                matched = 1;
            }
            else if (lineend - p >= 4 && memcmp(s + p, ".set", 4) == 0)
            {
                size_t q = p + 4, ws0 = q;
                while (q < lineend && (s[q] == ' ' || s[q] == '\t'))
                {
                    q++;
                }
                if (q > ws0 && lineend - q >= 7 && memcmp(s + q, "nomacro", 7) == 0 && (lineend - q == 7 || !is_word_char(s[q + 7])))
                {
                    sb_add(&o, s + linestart, p - linestart);
                    sb_cstr(&o, ".set macro");
                    sb_add(&o, s + q + 7, lineend - (q + 7));
                    matched = 1;
                }
            }
            if (!matched)
            {
                sb_add(&o, s + linestart, lineend - linestart);
            }
            if (term_nl)
            {
                sb_add(&o, "\n", 1);
                i++;
            }
        }
        free(s);
        s = o.data;
        slen = o.len;
    }

    /* ---- %hi() / %lo() ---- */
    {
        size_t n2;
        char* s2 = expand_percent(s, slen, "%hi(", "(((", ")+0x8000)>>16)", &n2);
        free(s);
        s = s2;
        slen = n2;
    }
    {
        size_t n2;
        char* s2 = expand_percent(s, slen, "%lo(", "((((", ")&0xffff)^0x8000)-0x8000)", &n2);
        free(s);
        s = s2;
        slen = n2;
    }

    /* ---- CCPS_GLOBAL_STATIC: export every static function this object defines (test harness only) ---- */
    if (truthy(getenv("CCPS_GLOBAL_STATIC")))
    {
        size_t srclen;
        char* srctext = read_all(src, &srclen);
        char** names = malloc(sizeof(char*) * 4096);
        int nn = 0;
        size_t i = 0;
        while (i < srclen)
        {
            size_t linestart = i;
            while (i < srclen && srctext[i] != '\n')
            {
                i++;
            }
            size_t lineend = i;
            size_t p = linestart;
            while (p < lineend && (srctext[p] == ' ' || srctext[p] == '\t' || srctext[p] == '\r'))
            {
                p++;
            }
            if (lineend - p >= 7 && memcmp(srctext + p, "static", 6) == 0 && (srctext[p + 6] == ' ' || srctext[p + 6] == '\t'))
            {
                size_t q = p + 6;
                size_t paren = (size_t)-1, bad = (size_t)-1;
                for (size_t k = q; k < lineend; k++)
                {
                    if (srctext[k] == '(')
                    {
                        paren = k;
                        break;
                    }
                    if (srctext[k] == ';' || srctext[k] == '=')
                    {
                        bad = k;
                        break;
                    }
                }
                if (paren != (size_t)-1 && (bad == (size_t)-1 || bad > paren))
                {
                    size_t e = paren;
                    while (e > q && (srctext[e - 1] == ' ' || srctext[e - 1] == '\t'))
                    {
                        e--;
                    }
                    size_t b = e;
                    while (b > q && is_word_char(srctext[b - 1]))
                    {
                        b--;
                    }
                    if (b < e)
                    {
                        char* name = malloc(e - b + 1);
                        memcpy(name, srctext + b, e - b);
                        name[e - b] = 0;
                        names[nn++] = name;
                    }
                }
            }
            if (i < srclen)
            {
                i++;
            }
        }
        free(srctext);
        /* keep only names that appear as an emitted label "NAME:" at the start of a line in s, dedupe, sort */
        char** kept = malloc(sizeof(char*) * nn);
        int nk = 0;
        for (int a = 0; a < nn; a++)
        {
            int dup = 0;
            for (int b = 0; b < nk; b++)
            {
                if (!strcmp(kept[b], names[a]))
                {
                    dup = 1;
                    break;
                }
            }
            if (dup)
            {
                continue;
            }
            size_t nl = strlen(names[a]);
            size_t j = 0;
            int found = 0;
            while (j < slen)
            {
                size_t le = j;
                while (le < slen && s[le] != '\n')
                {
                    le++;
                }
                if (le - j >= nl + 1 && memcmp(s + j, names[a], nl) == 0 && s[j + nl] == ':')
                {
                    found = 1;
                    break;
                }
                j = (le < slen) ? le + 1 : le;
            }
            if (found)
            {
                kept[nk++] = names[a];
            }
        }
        for (int a = 0; a < nk - 1; a++)
        {
            for (int b = a + 1; b < nk; b++)
            {
                if (strcmp(kept[a], kept[b]) > 0)
                {
                    char* t = kept[a];
                    kept[a] = kept[b];
                    kept[b] = t;
                }
            }
        }
        if (nk)
        {
            SBUF exp;
            sb_init(&exp);
            for (int a = 0; a < nk; a++)
            {
                sb_fmt(&exp, "\t.globl\t%s\r\n", kept[a]);
            }
            const char* marker = "gcc2_compiled.:";
            size_t mlen = strlen(marker);
            size_t j = 0;
            int found = 0, after = 0;
            while (j < slen)
            {
                size_t le = j;
                while (le < slen && s[le] != '\n')
                {
                    le++;
                }
                if (le - j >= mlen && memcmp(s + j, marker, mlen) == 0)
                {
                    after = (le < slen) ? (le + 1) : le;
                    found = 1;
                    break;
                }
                j = (le < slen) ? le + 1 : le;
            }
            if (found)
            {
                SBUF o;
                sb_init(&o);
                sb_add(&o, s, after);
                sb_add(&o, exp.data, exp.len);
                sb_add(&o, s + after, slen - after);
                free(s);
                s = o.data;
                slen = o.len;
            }
        }
    }

    /* ---- GTE placeholder rewrite: trailing ".word<ws>0x0000XXXX<ws>" at end of line -> real cop2 word ---- */
    if (!truthy(getenv("CCPS_NODMPSX")))
    {
        char gte_map_path[600];
        snprintf(gte_map_path, sizeof gte_map_path, "%s\\gte_map.txt", exe_dir);
        int nmap;
        GTEMAP* map = load_gte_map(gte_map_path, &nmap);
        SBUF o;
        sb_init(&o);
        size_t i = 0;
        while (i < slen)
        {
            size_t linestart = i;
            while (i < slen && s[i] != '\n')
            {
                i++;
            }
            size_t lineend = i;
            int term_nl = (i < slen);
            int done = 0;
            for (size_t w = linestart; w + 5 <= lineend && !done; w++)
            {
                if (memcmp(s + w, ".word", 5) != 0)
                {
                    continue;
                }
                size_t q = w + 5, ws1 = q;
                while (q < lineend && (s[q] == ' ' || s[q] == '\t'))
                {
                    q++;
                }
                if (q == ws1 || q + 6 > lineend || memcmp(s + q, "0x0000", 6) != 0)
                {
                    continue;
                }
                size_t hx = q + 6;
                if (hx + 4 > lineend)
                {
                    continue;
                }
                int allhex = 1;
                for (size_t h = hx; h < hx + 4; h++)
                {
                    if (!isxdigit((unsigned char)s[h]))
                    {
                        allhex = 0;
                        break;
                    }
                }
                if (!allhex)
                {
                    continue;
                }
                size_t tailstart = hx + 4, t = tailstart;
                while (t < lineend && (s[t] == ' ' || s[t] == '\t' || s[t] == '\r'))
                {
                    t++;
                }
                if (t != lineend)
                {
                    continue;
                }
                char hexstr[5];
                memcpy(hexstr, s + hx, 4);
                hexstr[4] = 0;
                uint32_t key = (uint32_t)strtoul(hexstr, NULL, 16), val;
                sb_add(&o, s + linestart, w - linestart);
                sb_cstr(&o, ".word");
                sb_add(&o, s + ws1, q - ws1);
                if (gte_lookup(map, nmap, key, &val))
                {
                    sb_fmt(&o, "0x%08x", val);
                }
                else
                {
                    sb_cstr(&o, "0x0000");
                    sb_add(&o, hexstr, 4);
                }
                sb_add(&o, s + tailstart, lineend - tailstart);
                done = 1;
            }
            if (!done)
            {
                sb_add(&o, s + linestart, lineend - linestart);
            }
            if (term_nl)
            {
                sb_add(&o, "\n", 1);
                i++;
            }
        }
        free(s);
        s = o.data;
        slen = o.len;
    }

    write_all(tmp, s, slen);
    free(s);

    char aspsx[512];
    snprintf(aspsx, sizeof aspsx, "%s/ASPSX.EXE", sdk);
    ARGV av3;
    av_init(&av3);
    av_push(&av3, aspsx);
    av_push(&av3, "-q");
    av_push(&av3, "-G0");
    if (ovl[0])
    {
        char tok[80];
        snprintf(tok, sizeof tok, "-s%s", ovl);
        av_push(&av3, tok);
    }
    av_push(&av3, tmp);
    av_push(&av3, "-o");
    av_push(&av3, out);
    r = run_argv(aspsx, &av3);
    if (!truthy(getenv("CCPS_KEEP")))
    {
        remove(tmp);
    }
    if (r != 0 && r != 2)
    {
        fprintf(stderr, "aspsx failed (%d)\n", r);
        return 1;
    }
    return 0;
}
