/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_apitest.c
 *
 *  scd_apitest [-n <rooms per directory>] [-r <rounds>] [-all] [-t <tool dir>] <header dir> <rdt dir>...
 *
 *  <header dir> is the default header directory (Bio2\locale). <tool dir> holds SCD_DEF.H and SCD_OP.H;
 *  without -t it is ..\..\tools\scd relative to the directory of the test program.
 *
 *  Tests the library interface of scd_core.h without a window or the command line tool, in one process:
 *  repeated decompile / compile / splice of several rooms with identical results and no growth of the
 *  library's heap, diagnostics with positions, symbol isolation between compiles, the opcode and
 *  documentation tables, the splice report on a script that changed size, bounded recursion and buffers.
 *  With -all the size-change test runs over every room of the directories. Build with
 *  "tools\scd\build_scd.bat test"; the exit code is the number of failed checks.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#include <windows.h>
#include <psapi.h>

#include "scd_core.h"

typedef unsigned char UCHAR;

static int g_checks;
static int g_fails;

static void check(int ok, int line, const char* fmt, ...)
{
    g_checks++;
    if (!ok)
    {
        va_list ap;
        g_fails++;
        printf("FAIL (line %d) ", line);
        va_start(ap, fmt);
        vprintf(fmt, ap);
        va_end(ap);
        printf("\n");
    }
}

#define CHECK(c, ...)   check((c) ? 1 : 0, __LINE__, __VA_ARGS__)

typedef struct
{
    char path[300];             /* full path */
    char name[64];              /* file name */
} RdtFile;

static UCHAR* read_file(const char* path, long* n)
{
    FILE* f = fopen(path, "rb");
    UCHAR* b;
    if (!f)
    {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    *n = ftell(f);
    fseek(f, 0, SEEK_SET);
    b = (UCHAR*)malloc((size_t)*n + 1);
    if (b && fread(b, 1, (size_t)*n, f) != (size_t)*n)
    {
        free(b);
        b = NULL;
    }
    fclose(f);
    return b;
}

static unsigned hash_bytes(const void* p, long n)
{
    const UCHAR* s = (const UCHAR*)p;
    unsigned h = 2166136261u;
    long i;
    for (i = 0; i < n; i++)
    {
        h = (h ^ s[i]) * 16777619u;
    }
    return h;
}

static int list_rdts(const char* dir, RdtFile** out)
{
    char pat[400];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    int n = 0;
    int cap = 0;
    RdtFile* v = NULL;
    snprintf(pat, sizeof(pat), "%s\\*.RDT", dir);
    h = FindFirstFileA(pat, &fd);
    if (h == INVALID_HANDLE_VALUE)
    {
        *out = NULL;
        return 0;
    }
    do
    {
        if (n >= cap)
        {
            cap = cap ? cap * 2 : 64;
            v = (RdtFile*)realloc(v, (size_t)cap * sizeof(RdtFile));
        }
        snprintf(v[n].path, sizeof(v[n].path), "%s\\%s", dir, fd.cFileName);
        snprintf(v[n].name, sizeof(v[n].name), "%s", fd.cFileName);
        n++;
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    *out = v;
    return n;
}

static size_t working_set(void)
{
    PROCESS_MEMORY_COUNTERS pmc;
    memset(&pmc, 0, sizeof(pmc));
    GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc));
    return pmc.WorkingSetSize;
}

/* ------------------------------------------------------------------ repeated calls */

typedef struct
{
    unsigned text_hash;         /* hash of the decompiled text */
    unsigned scd_hash;          /* hash of the two compiled blocks */
    int scripts;                /* scripts found */
} Golden;

/* One full cycle on one room: returns 0 and fills g. */
static int cycle(const UCHAR* d, long n, const char* name, const char* hdr, Golden* g)
{
    ScdBuf text;
    ScdDecompInfo di;
    ScdCompiled c;
    ScdBuf out;
    ScdSpliceInfo si;
    ScdRoundtrip rt;
    ScdDiagList dg;
    int ok = 1;
    int r;
    memset(&dg, 0, sizeof(dg));
    r = scd_decompile(d, n, name, hdr, &text, &di, &dg);
    CHECK(r == 0, "%s: decompile returned %d", name, r);
    if (r != 0)
    {
        scd_diag_free(&dg);
        return -1;
    }
    r = scd_compile((const char*)text.p, text.n, "<cycle>", &c);
    CHECK(r == 0 && c.ok, "%s: compile of the decompiled text returned %d with %d errors", name, r, scd_diag_count(&c.diags, SCD_SEV_ERROR));
    if (r == 0)
    {
        r = scd_splice(d, n, &c.blk[0], &c.blk[1], &out, &si, &dg);
        CHECK(r == 0, "%s: splice returned %d", name, r);
        if (r == 0)
        {
            CHECK(out.n == n && !memcmp(out.p, d, (size_t)n), "%s: splice did not reproduce the room", name);
            CHECK(si.preserved && si.delta == 0 && si.new_sum == si.old_sum, "%s: splice report: preserved %d delta %ld sum %02X/%02X (%s)", name,
                  si.preserved, si.delta, si.old_sum, si.new_sum, si.note);
            CHECK(si.new_scd == si.old_scd && si.new_sectors == si.old_sectors, "%s: scd sizes %ld/%ld", name, si.old_scd, si.new_scd);
            g->scd_hash = hash_bytes(c.blk[0].p, c.blk[0].n) ^ hash_bytes(c.blk[1].p, c.blk[1].n);
            scd_buf_free(&out);
        }
        else
        {
            ok = 0;
        }
    }
    g->text_hash = hash_bytes(text.p, text.n);
    g->scripts = di.scripts;
    scd_compiled_free(&c);
    scd_buf_free(&text);
    r = scd_roundtrip(d, n, hdr, &rt, &dg);
    CHECK(r == 0 && rt.ok, "%s: round trip: %s", name, rt.err);
    scd_diag_free(&dg);
    return ok ? 0 : -1;
}

static void test_repeat(RdtFile* files, int nf, const char* hdr, int rounds)
{
    Golden* gold = (Golden*)calloc((size_t)nf, sizeof(Golden));
    UCHAR** data = (UCHAR**)calloc((size_t)nf, sizeof(UCHAR*));
    long* size = (long*)calloc((size_t)nf, sizeof(long));
    long live0 = 0;
    long long bytes0 = 0;
    size_t ws0 = 0;
    size_t ws1;
    int r;
    int i;
    for (i = 0; i < nf; i++)
    {
        data[i] = read_file(files[i].path, &size[i]);
        CHECK(data[i] != NULL, "cannot read %s", files[i].path);
    }
    for (r = 0; r < rounds; r++)
    {
        for (i = 0; i < nf; i++)
        {
            Golden g;
            if (!data[i])
            {
                continue;
            }
            memset(&g, 0, sizeof(g));
            if (cycle(data[i], size[i], files[i].name, hdr, &g) < 0)
            {
                continue;
            }
            if (r == 0)
            {
                gold[i] = g;
            }
            else
            {
                CHECK(g.text_hash == gold[i].text_hash && g.scd_hash == gold[i].scd_hash && g.scripts == gold[i].scripts,
                      "%s: round %d gave a different result than round 0", files[i].name, r);
            }
        }
        if (r == 0)
        {
            live0 = scd_mem_live();
            bytes0 = scd_mem_bytes();
            ws0 = working_set();
        }
        else
        {
            CHECK(scd_mem_live() == live0 && scd_mem_bytes() == bytes0, "round %d: %ld heap blocks / %lld bytes live, %ld / %lld after the first round", r, scd_mem_live(), scd_mem_bytes(), live0, bytes0);
        }
    }
    ws1 = working_set();
    printf("repeat: %d rooms x %d rounds, library heap %ld blocks / %lld bytes (after round 1: %ld / %lld), process working set %lu -> %lu KB\n", nf, rounds,
           scd_mem_live(), scd_mem_bytes(), live0, bytes0, (unsigned long)(ws0 / 1024), (unsigned long)(ws1 / 1024));
    CHECK(ws1 < ws0 + 8u * 1024 * 1024, "the working set grew by %lu KB", (unsigned long)((ws1 - ws0) / 1024));
    for (i = 0; i < nf; i++)
    {
        free(data[i]);
    }
    free(data);
    free(size);
    free(gold);
}

/* ------------------------------------------------------------------ diagnostics */

#define PRE "/* test script */\n#include \"SCD_DEF.H\"\n#include \"SCD_OP.H\"\n"
#define OKFN "void sce_event_00(void)\n{\n    Evt_end();\n}\n"

/* Line and column (1-based) of the first occurrence of word in src, or 0, 0. */
static void where(const char* src, const char* word, int* line, int* col)
{
    const char* p = strstr(src, word);
    const char* s = src;
    int l = 1;
    *line = 0;
    *col = 0;
    if (!p)
    {
        return;
    }
    while (s < p)
    {
        if (*s++ == '\n')
        {
            l++;
            src = s;
        }
    }
    *line = l;
    *col = (int)(p - src) + 1;
}

static const ScdDiag* first_error(const ScdCompiled* c)
{
    int i;
    for (i = 0; i < c->diags.n; i++)
    {
        if (c->diags.v[i].sev == SCD_SEV_ERROR)
        {
            return &c->diags.v[i];
        }
    }
    return NULL;
}

/* Line and column (1-based) of the last occurrence of word in src, or 0, 0. */
static void where_last(const char* src, const char* word, int* line, int* col)
{
    const char* p = NULL;
    const char* q = src;
    const char* s = src;
    int l = 1;
    while ((q = strstr(q, word)) != NULL)
    {
        p = q;
        q++;
    }
    *line = 0;
    *col = 0;
    if (!p)
    {
        return;
    }
    while (s < p)
    {
        if (*s++ == '\n')
        {
            l++;
            src = s;
        }
    }
    *line = l;
    *col = (int)(p - src) + 1;
}

/* word: where the error is expected; a leading '\x01' means the last occurrence instead of the first. */
static void expect_error(const char* what, const char* src, const char* word, const char* msgpart, int nerr)
{
    ScdCompiled c;
    int r = scd_compile(src, -1, "case.c", &c);
    const ScdDiag* e = first_error(&c);
    int line;
    int col;
    if (word[0] == '\x01')
    {
        where_last(src, word + 1, &line, &col);
    }
    else
    {
        where(src, word, &line, &col);
    }
    CHECK(r == SCD_E_FAIL && !c.ok, "%s: compile returned %d", what, r);
    CHECK(e != NULL, "%s: no error diagnostic", what);
    if (e)
    {
        CHECK(e->line == line && e->col == col, "%s: error at %d:%d, expected %d:%d (%s)", what, e->line, e->col, line, col, e->msg);
        CHECK(strstr(e->msg, msgpart) != NULL, "%s: message '%s' lacks '%s'", what, e->msg, msgpart);
        CHECK(!strcmp(e->file, "case.c"), "%s: file '%s'", what, e->file);
    }
    if (nerr > 0)
    {
        CHECK(scd_diag_count(&c.diags, SCD_SEV_ERROR) == nerr, "%s: %d errors, expected %d", what, scd_diag_count(&c.diags, SCD_SEV_ERROR), nerr);
    }
    CHECK(c.blk[0].n == 0 && c.blk[1].n == 0, "%s: blocks were produced for a source with errors", what);
    scd_compiled_free(&c);
}

static void test_diagnostics(void)
{
    ScdCompiled c;
    int r;
    expect_error("unknown name", PRE "void sce_init(void)\n{\n    Ck(FLAG_SYSTEM, BIT(SYS_FOOO), OFF);\n    Evt_end();\n}\n" OKFN,
                 "SYS_FOOO", "unknown name 'SYS_FOOO'", 1);
    expect_error("missing semicolon", PRE "void sce_init(void)\n{\n    Evt_end()\n}\n" OKFN, "}\n" OKFN, "expected ';'", 1);
    expect_error("script defined twice", PRE OKFN "\nvoid sce_event_00(void)\n{\n    Evt_end();\n}\n", "\x01sce_event_00", "defined twice", 1);
    expect_error("undefined label", PRE "void sce_init(void)\n{\n    goto L_nowhere;\n}\n" OKFN, "L_nowhere", "undefined label", 1);
    expect_error("unterminated comment", PRE "/* never closed\nvoid sce_init(void)\n{\n}\n", "/* never", "unterminated comment", 1);
    expect_error("missing include", "#include \"NOPE_NOT_THERE.H\"\n" OKFN, "NOPE_NOT_THERE.H", "cannot find include file", 1);
    expect_error("not a script name", PRE "void helper(void)\n{\n    Evt_end();\n}\n", "helper", "is not a script name", 1);
    expect_error("too few arguments", PRE "void sce_init(void)\n{\n    Ck();\n}\n", ");", "expects more arguments", 1);
    expect_error("mask without BIT", PRE "void sce_init(void)\n{\n    Ck(FLAG_SYSTEM, SYS_WESTERN_VER, OFF);\n}\n", "SYS_WESTERN_VER", "is a mask", 1);
    expect_error("wrong bank", PRE "void sce_init(void)\n{\n    Ck(FLAG_STOP, BIT(STAT_CINESCO), OFF);\n}\n", "STAT_CINESCO", "is a bit of FLAG_STATUS", 1);
    expect_error("bad character", PRE "void sce_init(void)\n{\n    Evt_end(); @\n}\n", "@", "unexpected character", 1);
    expect_error("number too large", PRE "void sce_init(void)\n{\n    Sleep(0x1FFFFFFFF);\n}\n", "0x1FFFFFFFF", "does not fit in 32 bits", 1);
    expect_error("hex prefix without digits", PRE "void sce_init(void)\n{\n    Sleep(0xLC_NECK, 1);\n}\n", "0x", "must be followed by hexadecimal digits", 1);
    expect_error("hex prefix at the end", PRE "void sce_init(void)\n{\n    Sleep(0x);\n}\n", "0x", "must be followed by hexadecimal digits", 1);
    expect_error("octal with digit 9", PRE "void sce_init(void)\n{\n    Sleep(09);\n}\n", "09", "not a valid octal number", 1);
    expect_error("octal with digit 8 later", PRE "void sce_init(void)\n{\n    Sleep(0178);\n}\n", "0178", "not a valid octal number", 1);
    expect_error("value out of range", PRE "void sce_init(void)\n{\n    Sleep(70000);\n}\n", ");", "out of range", 1);
    expect_error("missing script", PRE "void sce_event_01(void)\n{\n    Evt_end();\n}\n", "sce_event_01", "script 0 is missing", 1);

    /* several errors in several functions, and the good function still compiles */
    {
        const char* src = PRE
            "void sce_event_00(void)\n{\n    Nope1();\n}\n"
            "void sce_event_01(void)\n{\n    Evt_end();\n}\n"
            "void sce_event_02(void)\n{\n    Sleep(1\n}\n"
            "void sce_event_03(void)\n{\n    Nope2();\n}\n";
        int l1;
        int c1;
        int l2;
        int c2;
        r = scd_compile(src, -1, "multi.c", &c);
        CHECK(r == SCD_E_FAIL, "multi: result %d", r);
        CHECK(scd_diag_count(&c.diags, SCD_SEV_ERROR) == 3, "multi: %d errors, expected 3", scd_diag_count(&c.diags, SCD_SEV_ERROR));
        where(src, "Nope1", &l1, &c1);
        where(src, "Nope2", &l2, &c2);
        if (c.diags.n >= 3)
        {
            CHECK(c.diags.v[0].line == l1 && c.diags.v[0].col == c1, "multi: first error at %d:%d expected %d:%d", c.diags.v[0].line, c.diags.v[0].col, l1, c1);
            CHECK(c.diags.v[2].line == l2 && c.diags.v[2].col == c2, "multi: third error at %d:%d expected %d:%d", c.diags.v[2].line, c.diags.v[2].col, l2, c2);
        }
        CHECK(c.n_scripts == 1 && c.scripts[0].idx == 1 && c.scripts[0].len == 2, "multi: %d scripts compiled", c.n_scripts);
        scd_compiled_free(&c);
    }

    /* a script of odd length is an error: the next script would start on an odd address */
    {
        const char* src = PRE "void sce_event_00(void)\n{\n    Nop();\n    Evt_end();\n}\n"
            "void sce_event_01(void)\n{\n    Evt_end();\n}\n";
        r = scd_compile(src, -1, "odd.c", &c);
        CHECK(r != 0 && !c.ok && scd_diag_count(&c.diags, SCD_SEV_ERROR) == 1 && c.diags.v[0].line == 4 && strstr(c.diags.v[0].msg, "odd offset"),
              "odd length: result %d, %d errors", r, scd_diag_count(&c.diags, SCD_SEV_ERROR));
        scd_compiled_free(&c);
    }

    /* the hint of a missing token is the end of the token before it */
    {
        const char* src = PRE "void sce_init(void)\n{\n    Evt_end()\n}\n" OKFN;
        r = scd_compile(src, -1, "hint.c", &c);
        CHECK(r == SCD_E_FAIL && c.diags.n >= 1 && c.diags.v[0].hint_line == 6 && c.diags.v[0].hint_col == 14,
              "hint: %d:%d", c.diags.n ? c.diags.v[0].hint_line : -1, c.diags.n ? c.diags.v[0].hint_col : -1);
        scd_compiled_free(&c);
    }

    /* a good source: script table, statement map, no diagnostics */
    {
        const char* src = PRE "void sce_init(void)\n{\n    Evt_end();\n}\n"
            "void sce_event_00(void)\n{\n    Sleep(30);\n    Evt_end();\n}\n"
            "void sce_event_01(void)\n{\n    Evt_end();\n}\n";
        r = scd_compile(src, -1, "good.c", &c);
        CHECK(r == 0 && c.ok && c.diags.n == 0, "good: result %d, %d diagnostics", r, c.diags.n);
        CHECK(c.n_scripts == 3 && c.scripts[0].blk == 0 && c.scripts[1].blk == 1 && c.scripts[1].idx == 0, "good: %d scripts", c.n_scripts);
        CHECK(c.scripts[1].line_first == 8 && c.scripts[1].line_last == 12 && c.scripts[1].len == 6, "good: script 1 lines %d-%d len %d",
              c.scripts[1].line_first, c.scripts[1].line_last, c.scripts[1].len);
        CHECK(c.blk[0].n % 4 == 0 && c.blk[1].n % 4 == 0 && c.blk[0].n >= 4 && c.blk[1].n >= 8, "good: blocks %d + %d", c.blk[0].n, c.blk[1].n);
        CHECK(c.scripts[0].off == 2 && c.scripts[1].off == 4 && c.scripts[2].off == 10, "good: script offsets %d, %d, %d", c.scripts[0].off, c.scripts[1].off, c.scripts[2].off);
        CHECK(c.n_map == 4, "good: %d map entries", c.n_map);
        if (c.n_map == 4)
        {
            CHECK(c.map[1].line == 10 && c.map[1].col == 5 && c.map[1].off == 0 && c.map[1].blk == 1 && c.map[1].idx == 0, "good: map[1] %d:%d off %d",
                  c.map[1].line, c.map[1].col, c.map[1].off);
            CHECK(c.map[2].line == 11 && c.map[2].off == 4, "good: map[2] %d off %d", c.map[2].line, c.map[2].off);
        }
        scd_compiled_free(&c);
    }

    /* the symbols of one source do not exist in the next */
    {
        const char* a = PRE "#define LEAK_ME 77\nvoid sce_init(void)\n{\n    Sleep(LEAK_ME);\n    Evt_end();\n}\n";
        const char* b = PRE "void sce_init(void)\n{\n    Sleep(LEAK_ME);\n    Evt_end();\n}\n";
        ScdCompiled c2;
        long v;
        r = scd_compile(a, -1, "a.c", &c);
        CHECK(r == 0 && c.ok, "isolation: source a failed");
        r = scd_compile(b, -1, "b.c", &c2);
        CHECK(r == SCD_E_FAIL && first_error(&c2) && strstr(first_error(&c2)->msg, "LEAK_ME"), "isolation: source b saw a symbol of source a");
        CHECK(scd_eval("LEAK_ME", &v, NULL) != 0, "isolation: scd_eval sees a symbol of a source");
        scd_compiled_free(&c);
        scd_compiled_free(&c2);
    }

    /* a #define with an error is reported and the compile goes on */
    {
        const char* src = PRE "#define BAD 1 +\n" OKFN;
        r = scd_compile(src, -1, "def.c", &c);
        CHECK(r == SCD_E_FAIL && first_error(&c) && first_error(&c)->line == 4, "define error: %d", r);
        scd_compiled_free(&c);
    }
}

/* ------------------------------------------------------------------ limits */

static void test_limits(void)
{
    ScdCompiled c;
    int i;
    int r;
    char* big;
    size_t n;
    ScdBuf text;
    ScdDecompInfo di;
    ScdDiagList dg;
    UCHAR* scd;
    int len;

    /* nesting: 5000 braces, 5000 parentheses, 3000 nested ifs in bytes */
    n = 4096 + 5000 * 2 + 64;
    big = (char*)malloc(n);
    strcpy(big, PRE "void sce_init(void)\n{\n");
    for (i = 0; i < 5000; i++)
    {
        strcat(big, "{");
    }
    strcat(big, "\n");
    r = scd_compile(big, -1, "deep.c", &c);
    CHECK(r == SCD_E_FAIL && first_error(&c) && strstr(first_error(&c)->msg, "nested too deeply"), "deep braces: %d", r);
    scd_compiled_free(&c);
    strcpy(big, PRE "void sce_init(void)\n{\n    Sleep(");
    for (i = 0; i < 5000; i++)
    {
        strcat(big, "(");
    }
    strcat(big, "1);\n}\n");
    r = scd_compile(big, -1, "deep2.c", &c);
    CHECK(r == SCD_E_FAIL && first_error(&c) && strstr(first_error(&c)->msg, "nested too deeply"), "deep parentheses: %d", r);
    scd_compiled_free(&c);
    free(big);

    /* too many labels */
    n = 5000 * 16 + 4096;
    big = (char*)malloc(n);
    strcpy(big, PRE "void sce_init(void)\n{\n");
    for (i = 0; i < 4200; i++)
    {
        char l[32];
        snprintf(l, sizeof(l), "L_%d:\n", i);
        strcat(big, l);
    }
    strcat(big, "    Evt_end();\n}\n");
    r = scd_compile(big, -1, "labels.c", &c);
    CHECK(r == SCD_E_FAIL && first_error(&c) && strstr(first_error(&c)->msg, "too many labels"), "labels: %d", r);
    scd_compiled_free(&c);
    free(big);

    /* many errors are capped */
    n = 200 * 64 + 4096;
    big = (char*)malloc(n);
    strcpy(big, PRE);
    for (i = 0; i < 300; i++)
    {
        char l[80];
        snprintf(l, sizeof(l), "void sce_event_%d(void)\n{\n    Nope();\n}\n", i % 250);
        strcat(big, l);
    }
    r = scd_compile(big, -1, "many.c", &c);
    CHECK(r == SCD_E_FAIL && c.diags.n <= SCD_MAX_DIAG, "many errors: %d diagnostics", c.diags.n);
    scd_compiled_free(&c);
    free(big);

    /* a source with a NUL in the middle ends there; an empty source compiles to nothing */
    r = scd_compile("void sce_init(void) {}\0garbage ((((", (int)sizeof("void sce_init(void) {}\0garbage ((((") - 1, "nul.c", &c);
    CHECK(c.n_scripts == 1, "NUL: %d scripts", c.n_scripts);
    scd_compiled_free(&c);
    r = scd_compile("", 0, "empty.c", &c);
    CHECK(r == 0 && c.ok && c.blk[0].n == 0, "empty source: %d", r);
    scd_compiled_free(&c);

    /* bytes that nest control flow 3000 deep decompile as raw scripts and do not overflow the stack */
    len = 2 + 4 * 3000 + 2;
    scd = (UCHAR*)calloc((size_t)len + 16, 1);
    scd[0] = 2;
    scd[1] = 0;
    for (i = 0; i < 3000; i++)
    {
        UCHAR* p = scd + 2 + 4 * i;
        p[0] = 0x06;
        p[1] = 0;
        p[2] = 0x00;
        p[3] = 0x10;
    }
    scd[2 + 4 * 3000] = 1;
    scd[2 + 4 * 3000 + 1] = 0;
    memset(&dg, 0, sizeof(dg));
    r = scd_decompile(scd, len, "deep.scd", NULL, &text, &di, &dg);
    CHECK(r == 0 && di.scripts == 1 && di.raw == 1, "deep bytes: result %d, %d raw of %d", r, di.raw, di.scripts);
    CHECK(scd_diag_count(&dg, SCD_SEV_NOTE) == 1, "deep bytes: %d notes", scd_diag_count(&dg, SCD_SEV_NOTE));
    scd_buf_free(&text);
    scd_diag_free(&dg);
    free(scd);

    /* junk is refused with a diagnostic, never a crash */
    {
        UCHAR junk[300];
        for (i = 0; i < 300; i++)
        {
            junk[i] = (UCHAR)(i * 37 + 11);
        }
        memset(&dg, 0, sizeof(dg));
        r = scd_decompile(junk, 300, "junk", NULL, &text, &di, &dg);
        CHECK(r == SCD_E_FAIL && scd_diag_count(&dg, SCD_SEV_ERROR) == 1, "junk: result %d", r);
        scd_diag_free(&dg);
        r = scd_decompile(junk, 0, "empty", NULL, &text, &di, NULL);
        CHECK(r == SCD_E_FAIL, "empty input: result %d", r);
        r = scd_decompile(NULL, 5, "null", NULL, &text, &di, NULL);
        CHECK(r == SCD_E_FAIL, "null input: result %d", r);
    }
}

/* ------------------------------------------------------------------ tables */

static void test_tables(const char* def_dir)
{
    const ScdOpDesc* ck;
    const ScdOpDoc* doc;
    const ScdSymbol* sym;
    ScdFlagName fn[400];
    ScdCand cand[400];
    const char* prev[2];
    ScdDiag err;
    ScdHeaderFile hf[16];
    ScdGroupInfo gi;
    long v;
    int n;
    int i;
    int found;
    int on_found = 0;

    CHECK(scd_op_count() == 143, "%d opcodes", scd_op_count());
    ck = scd_op_find("Ck");
    CHECK(ck && ck->op == 0x21 && ck->nparam == 3 && ck->is_pred && ck->has_call && !strcmp(ck->ret, "int"), "Ck descriptor");
    if (ck)
    {
        CHECK(!strcmp(ck->param[0].name, "Flag") && !strcmp(ck->param[0].group, "FLAG_BANK") && !strcmp(ck->param[1].rule, "BIT") &&
                  ck->param[1].off == 2 && ck->param[2].size == 1, "Ck parameters");
    }
    CHECK(scd_op_find("Ifel_ck") && scd_op_find("Ifel_ck")->is_ctl && !scd_op_find("Ifel_ck")->has_call, "Ifel_ck descriptor");
    CHECK(scd_op_by_code(0x2C) && !strcmp(scd_op_by_code(0x2C)->name, "Aot_set"), "op by code");
    CHECK(scd_op_find("NoSuchOp") == NULL, "unknown op");

    doc = scd_op_doc("Ck");
    CHECK(doc && doc->op == 0x21 && doc->summary && strstr(doc->summary, "Tests one flag bit") && doc->nparam == 3, "Ck documentation");
    if (doc)
    {
        CHECK(doc->length_line && strstr(doc->length_line, "Length: 4 bytes") && doc->handler && strstr(doc->handler, "SCE1.C"), "Ck length and handler");
        CHECK(doc->nparam == 3 && !strcmp(doc->param[0].name, "Flag") && !strcmp(doc->param[0].where, "+1, u8") && strstr(doc->param[1].text, "BIT(name)"),
              "Ck parameter docs");
        CHECK(doc->notes && strstr(doc->notes, "condition term"), "Ck notes");
    }
    CHECK(scd_op_doc("Aot_set") && scd_op_doc("Aot_set")->nparam == 12, "Aot_set has %d parameter docs", scd_op_doc("Aot_set") ? scd_op_doc("Aot_set")->nparam : -1);
    CHECK(scd_op_doc("Ifel_ck") && strstr(scd_op_doc("Ifel_ck")->summary, "Opens an if block"), "Ifel_ck documentation: %s", scd_op_doc("Ifel_ck") ? scd_op_doc("Ifel_ck")->summary : "(none)");
    CHECK(scd_op_doc_by_code(0x8E) && !strcmp(scd_op_doc_by_code(0x8E)->name, "Sce_em_set2"), "doc by code");
    CHECK(scd_op_doc("raw") && scd_op_doc("sce_i") && scd_op_doc("goto_ex") && scd_op_doc("BIT"), "declaration docs");
    CHECK(scd_overview_doc() && strstr(scd_overview_doc(), "Prototypes of the opcodes"), "overview");
    n = 0;
    for (i = 0; i < scd_op_doc_count(); i++)
    {
        n += scd_op_doc_at(i)->op >= 0;
    }
    CHECK(n == 143, "%d opcode doc entries", n);
    CHECK(scd_const_doc("ON") && strstr(scd_const_doc("ON"), "test for set"), "ON comment: %s", scd_const_doc("ON") ? scd_const_doc("ON") : "(none)");
    CHECK(scd_group_doc("FLAG_BANK") && strstr(scd_group_doc("FLAG_BANK"), "Flag banks"), "FLAG_BANK group comment");

    n = scd_symbols(&sym);
    CHECK(n > 400, "%d symbols", n);
    found = 0;
    for (i = 0; i < n; i++)
    {
        if (!strcmp(sym[i].name, "SYS_WESTERN_VER"))
        {
            found = 1;
        }
        if (!strcmp(sym[i].name, "ON") && sym[i].group_name && !strcmp(sym[i].group_name, "ONOFF"))
        {
            on_found = 1;
            CHECK(sym[i].val == 1 && sym[i].doc, "ON symbol");
        }
    }
    CHECK(found, "SYS_WESTERN_VER is a symbol");
    CHECK(on_found, "ON is a symbol of group ONOFF");
    CHECK(scd_group_count() > 20 && scd_group_find("FLAG_BANK") >= 0 && scd_group_at(scd_group_find("FLAG_BANK"), &gi) && gi.count > 30 && !gi.is_flags, "groups");
    CHECK(scd_group_at(scd_group_find("SCE_TYPE"), &gi) && gi.is_flags, "SCE_TYPE is a flags group");

    CHECK(scd_eval("BIT(SYS_WESTERN_VER)", &v, &err) == 0 && v >= 0 && v < 32, "eval BIT");
    CHECK(scd_eval("(1 << 4) | 3", &v, &err) == 0 && v == 19, "eval shift");
    CHECK(scd_eval("1 +", &v, &err) == SCD_E_FAIL && err.msg[0], "eval error");
    CHECK(scd_eval("sce_event_07", &v, &err) == 0 && v == 7, "eval script name");

    n = scd_flag_names(-1, NULL, 0);
    CHECK(n > 80, "%d flag names", n);
    n = scd_flag_names(1, fn, 400);
    found = 0;
    for (i = 0; i < n && i < 400; i++)
    {
        found += !strncmp(fn[i].name, "STAT_", 5) && fn[i].bank == 1;
    }
    CHECK(n > 20 && found == n, "FLAG_STATUS names: %d, %d of them STAT_", n, found);

    prev[0] = "FLAG_STATUS";
    n = scd_field_candidates("Ck", 1, prev, 1, cand, 400);
    found = 0;
    for (i = 0; i < n && i < 400; i++)
    {
        found += !strncmp(cand[i].text, "STAT_", 5) && !strncmp(cand[i].insert, "BIT(STAT_", 9);
    }
    CHECK(n > 20 && found == n, "Ck bit candidates for FLAG_STATUS: %d, %d fit", n, found);
    n = scd_field_candidates("Ck", 0, NULL, 0, cand, 400);
    CHECK(n > 30 && !strcmp(cand[0].text, "FLAG_SYSTEM"), "Ck bank candidates: %d", n);
    n = scd_field_candidates("Ck", 2, NULL, 0, cand, 400);
    CHECK(n == 2, "Ck OnOff candidates: %d", n);
    CHECK(scd_field_candidates("Sleep", 0, NULL, 0, cand, 400) == 0, "Sleep has no candidates");

    n = scd_header_files(hf, 16);
    CHECK(n >= 4 && hf[0].mtime > 0 && !scd_headers_stale(), "%d header files, stale %d", n, scd_headers_stale());
    CHECK(scd_op_header_path()[0] != 0, "SCD_OP.H path");
    CHECK(scd_emit_header_count() == 2 && !strcmp(scd_emit_header_name(0), "SCD_DEF.H"), "emit header names");
    (void)def_dir;
}

/* ------------------------------------------------------------------ resized scripts */

static int replace_after(ScdBuf* text, const char* marker, const char* ins)
{
    char* p = strstr((char*)text->p, marker);
    ScdBuf nt;
    size_t at;
    if (!p)
    {
        return 0;
    }
    at = (size_t)(p - (char*)text->p) + strlen(marker);
    nt.n = 0;
    nt.cap = 0;
    nt.p = (UCHAR*)scd_xrealloc(NULL, (size_t)text->n + strlen(ins) + 1);
    memcpy(nt.p, text->p, at);
    memcpy(nt.p + at, ins, strlen(ins));
    memcpy(nt.p + at + strlen(ins), text->p + at, (size_t)text->n - at + 1);
    nt.n = text->n + (int)strlen(ins);
    scd_buf_free(text);
    *text = nt;
    return 1;
}

/* Adds statements to the first event script, splices into the room and proves what the splice claims. */
static void resize_one(const UCHAR* d, long n, const char* name, const char* hdr, int nops)
{
    ScdBuf text;
    ScdCompiled c;
    ScdBuf out;
    ScdSpliceInfo si;
    ScdSpliceInfo chk;
    ScdDiagList dg;
    ScdContainer cont;
    ScdContainer cont2;
    ScdBuf text2;
    ScdCompiled c2;
    ScdBuf out2;
    char ins[256];
    char label[128];
    int i;
    int r;
    snprintf(label, sizeof(label), "%s (+%d Nop)", name, nops);
    name = label;
    memset(&dg, 0, sizeof(dg));
    ins[0] = 0;
    for (i = 0; i < nops; i++)
    {
        strcat(ins, "    Nop();\n");
    }
    if (scd_decompile(d, n, name, hdr, &text, NULL, &dg) != 0)
    {
        CHECK(0, "%s: decompile", name);
        scd_diag_free(&dg);
        return;
    }
    CHECK(replace_after(&text, "void sce_event_00(void)\n{\n", ins), "%s: no sce_event_00 to extend", name);
    r = scd_compile((const char*)text.p, text.n, "<resize>", &c);
    CHECK(r == 0, "%s: compile of the extended script: %d", name, r);
    if (r != 0)
    {
        scd_compiled_free(&c);
        scd_buf_free(&text);
        scd_diag_free(&dg);
        return;
    }
    r = scd_splice(d, n, &c.blk[0], &c.blk[1], &out, &si, &dg);
    CHECK(r == 0, "%s: splice: %d", name, r);
    if (r == 0)
    {
        long delta = (long)c.blk[0].n + c.blk[1].n - si.old_scd;
        CHECK(si.delta == delta && si.new_size == n + delta && out.n == n + delta, "%s: size %ld -> %ld, delta %ld expected %ld", name, n, si.new_size, si.delta, delta);
        CHECK(nops % 4 != 0 || si.delta == (long)nops, "%s: %d Nop statements changed the room by %ld bytes", name, nops, si.delta);
        CHECK(si.preserved && si.nonscd_diff == 0 && si.ptr_bad == 0, "%s: preservation: %s", name, si.note);
        CHECK(si.new_sum == scd_checksum8(out.p, out.n) && si.new_sectors == scd_sectors(out.n), "%s: checksum or sector count", name);
        CHECK(si.new_pscd == si.pscdx + c.blk[0].n && si.new_scd == c.blk[0].n + c.blk[1].n, "%s: new pScd %d", name, si.new_pscd);
        r = scd_probe(out.p, out.n, &cont2, &dg);
        scd_probe(d, n, &cont, &dg);
        CHECK(r == 0 && cont2.valid && cont2.n_init == cont.n_init && cont2.n_event == cont.n_event, "%s: probe of the new room: r %d valid %d init %d/%d event %d/%d", name,
              r, cont2.valid, cont2.n_init, cont.n_init, cont2.n_event, cont.n_event);
        /* the new room decompiles and recompiles to the same blocks, and splicing them again changes nothing */
        r = scd_decompile(out.p, out.n, name, hdr, &text2, NULL, &dg);
        CHECK(r == 0, "%s: decompile of the new room", name);
        if (r == 0)
        {
            r = scd_compile((const char*)text2.p, text2.n, "<again>", &c2);
            CHECK(r == 0 && c2.blk[0].n == c.blk[0].n && c2.blk[1].n == c.blk[1].n &&
                      !memcmp(c2.blk[0].p, c.blk[0].p, (size_t)c.blk[0].n) && !memcmp(c2.blk[1].p, c.blk[1].p, (size_t)c.blk[1].n),
                  "%s: the new room does not decompile and recompile to the same blocks (r %d, %d+%d bytes, expected %d+%d)", name, r, c2.blk[0].n, c2.blk[1].n,
                  c.blk[0].n, c.blk[1].n);
            if (r == 0)
            {
                r = scd_splice(out.p, out.n, &c2.blk[0], &c2.blk[1], &out2, NULL, &dg);
                CHECK(r == 0 && out2.n == out.n && !memcmp(out2.p, out.p, (size_t)out.n), "%s: splicing again changed the room", name);
                scd_buf_free(&out2);
            }
            scd_compiled_free(&c2);
            scd_buf_free(&text2);
        }
        /* the independent check finds damage */
        if (out.n > si.new_bend + 4)
        {
            out.p[si.new_bend + 2] ^= 0x5A;
            r = scd_preserve_check(d, n, out.p, out.n, &c.blk[0], &c.blk[1], &chk);
            CHECK(r == 0 && !chk.preserved && chk.nonscd_diff >= 1, "%s: a changed tail byte went unnoticed", name);
            out.p[si.new_bend + 2] ^= 0x5A;
        }
        {
            int moved = -1;
            int o;
            for (o = 0; o < si.n_slot; o++)
            {
                if (si.slot[o].old_v != si.slot[o].new_v && si.slot[o].index * 4 != 0x4C)
                {
                    moved = si.slot[o].index * 4;
                    break;
                }
            }
            if (moved >= 0)
            {
                UCHAR save[4];
                memcpy(save, out.p + moved, 4);
                memcpy(out.p + moved, &(unsigned){si.slot[o].old_v}, 4);
                r = scd_preserve_check(d, n, out.p, out.n, &c.blk[0], &c.blk[1], &chk);
                CHECK(r == 0 && !chk.preserved && chk.ptr_bad >= 1, "%s: a header pointer that did not move went unnoticed", name);
                memcpy(out.p + moved, save, 4);
            }
        }
        r = scd_preserve_check(d, n, out.p, out.n, &c.blk[0], &c.blk[1], &chk);
        CHECK(r == 0 && chk.preserved, "%s: the untouched output fails its own check: %s", name, chk.note);
        scd_buf_free(&out);
    }
    scd_compiled_free(&c);
    scd_buf_free(&text);
    scd_diag_free(&dg);
}

static void test_bare(const UCHAR* d, long n, const char* name, const char* hdr)
{
    ScdBuf bare;
    ScdBuf out;
    ScdSpliceInfo si;
    ScdContainer cont;
    ScdContainer rdt;
    ScdDiagList dg;
    ScdBuf text;
    int r;
    memset(&dg, 0, sizeof(dg));
    r = scd_extract(d, n, &bare, &dg);
    CHECK(r == 0 && bare.n > 8, "%s: extract", name);
    if (r != 0)
    {
        scd_diag_free(&dg);
        return;
    }
    r = scd_probe(bare.p, bare.n, &cont, &dg);
    scd_probe(d, n, &rdt, &dg);
    CHECK(r == 0 && !cont.is_rdt && cont.valid && cont.n_init == rdt.n_init && cont.n_event == rdt.n_event && cont.scd_len == bare.n,
          "%s: probe of the bare SCD: init %d/%d event %d/%d len %d/%d", name, cont.n_init, rdt.n_init, cont.n_event, rdt.n_event, cont.scd_len, bare.n);
    CHECK(rdt.is_rdt && rdt.valid && rdt.init_start == rdt.pscdx && rdt.event_start == rdt.pscd && rdt.event_end == rdt.bend, "%s: probe of the room", name);
    r = scd_insert(bare.p, bare.n, d, n, &out, &si, &dg);
    CHECK(r == 0 && out.n == n && !memcmp(out.p, d, (size_t)n) && si.preserved, "%s: insert of the extracted SCD", name);
    scd_buf_free(&out);
    r = scd_decompile(bare.p, bare.n, name, hdr, &text, NULL, &dg);
    CHECK(r == 0, "%s: decompile of the bare SCD", name);
    scd_buf_free(&text);
    scd_buf_free(&bare);
    r = scd_extract(d, 10, &bare, &dg);
    CHECK(r == SCD_E_FAIL, "%s: extract from a short buffer", name);
    scd_diag_free(&dg);
}

static void test_disasm(const UCHAR* d, long n, const char* name)
{
    ScdContainer c;
    ScdInsn* ins = NULL;
    int ni = 0;
    int s;
    int e;
    int i;
    int total = 0;
    int r;
    scd_probe(d, n, &c, NULL);
    s = c.init_start + (d[c.init_start] | (d[c.init_start + 1] << 8));
    e = c.init_start + (d[c.init_start + 2] | (d[c.init_start + 3] << 8));
    if (c.n_init < 2)
    {
        e = c.init_end;
    }
    r = scd_disasm(d + s, e - s, 0, c.n_init, c.n_event, &ins, &ni);
    CHECK(r == 0 && ni > 0, "%s: disassembly: %d instructions", name, ni);
    for (i = 0; i < ni; i++)
    {
        CHECK(ins[i].off == total && ins[i].len > 0 && ins[i].text[0], "%s: instruction %d at %d, expected %d", name, i, ins[i].off, total);
        total += ins[i].len;
    }
    CHECK(total == e - s, "%s: instructions cover %d of %d bytes", name, total, e - s);
    scd_free_mem(ins);
}

/* ------------------------------------------------------------------ allocation failures */

/*
    Makes the Nth heap allocation of a decompile / compile / splice sequence fail, for every N (all of the
    first 300, then every 97th): the call must return SCD_E_FATAL with the reason, release the library lock
    and leave it usable, so that the next full cycle gives the golden result.
 */
static void test_alloc_failures(const UCHAR* d, long n, const char* name, const char* hdr)
{
    Golden want;
    Golden got;
    long k;
    int fatal = 0;
    int clean = 0;
    memset(&want, 0, sizeof(want));
    if (cycle(d, n, name, hdr, &want) < 0)
    {
        return;
    }
    for (k = 0; k < 1000000 && !clean; k += k < 300 ? 1 : 97)
    {
        ScdBuf text;
        ScdDecompInfo di;
        ScdCompiled c;
        ScdBuf out;
        int r1;
        int r2 = 0;
        int r3 = 0;
        int any;
        memset(&c, 0, sizeof(c));
        memset(&out, 0, sizeof(out));
        scd_test_fail_alloc(k);
        r1 = scd_decompile(d, n, name, hdr, &text, &di, NULL);
        if (r1 == 0)
        {
            r2 = scd_compile((const char*)text.p, text.n, "<fail>", &c);
        }
        if (r1 == 0 && r2 == 0)
        {
            r3 = scd_splice(d, n, &c.blk[0], &c.blk[1], &out, NULL, NULL);
        }
        scd_test_fail_alloc(-1);
        any = r1 == SCD_E_FATAL || r2 == SCD_E_FATAL || r3 == SCD_E_FATAL;
        if (any)
        {
            fatal++;
            CHECK(strstr(scd_last_fatal(), "out of memory") != NULL, "failure %ld: reason '%s'", k, scd_last_fatal());
        }
        else
        {
            CHECK(r1 == 0 && r2 == 0 && r3 == 0, "failure %ld: results %d %d %d", k, r1, r2, r3);
            clean = 1;
        }
        scd_buf_free(&out);
        scd_compiled_free(&c);
        scd_buf_free(&text);
        if (any && (k < 20 || k % 291 == 0))
        {
            memset(&got, 0, sizeof(got));
            CHECK(cycle(d, n, name, hdr, &got) == 0 && got.text_hash == want.text_hash && got.scd_hash == want.scd_hash,
                  "%s: the library gave a different result after the allocation %ld failed", name, k);
        }
    }
    memset(&got, 0, sizeof(got));
    CHECK(cycle(d, n, name, hdr, &got) == 0 && got.text_hash == want.text_hash && got.scd_hash == want.scd_hash,
          "%s: the library gave a different result after the failure run", name);
    CHECK(fatal > 100 && clean, "%s: %d allocation failures were injected, finished clean %d", name, fatal, clean);
    printf("alloc failures: %d injected on %s, recovery verified\n", fatal, name);
}

/* ------------------------------------------------------------------ main */

int main(int argc, char** argv)
{
    ScdConfig cfg;
    int a;
    int per_dir = 6;
    int rounds = 8;
    int all = 0;
    const char* def_dir = NULL;
    const char* tool_dir = NULL;
    char own_tool[1200];
    int ndir = 0;
    char* dirs[8];
    int d;
    long live_start;
    ScdDiagList dg;
    int missing;
    memset(&cfg, 0, sizeof(cfg));
    for (a = 1; a < argc; a++)
    {
        if (!strcmp(argv[a], "-n") && a + 1 < argc)
        {
            per_dir = atoi(argv[++a]);
        }
        else if (!strcmp(argv[a], "-r") && a + 1 < argc)
        {
            rounds = atoi(argv[++a]);
        }
        else if (!strcmp(argv[a], "-all"))
        {
            all = 1;
        }
        else if (!strcmp(argv[a], "-t") && a + 1 < argc)
        {
            tool_dir = argv[++a];
        }
        else if (!def_dir)
        {
            def_dir = argv[a];
        }
        else if (ndir < 8)
        {
            dirs[ndir++] = argv[a];
        }
    }
    if (!def_dir)
    {
        fprintf(stderr, "usage: scd_apitest [-n <rooms per directory>] [-r <rounds>] [-all] [-t <tool dir>] <header dir> <rdt dir>...\n");
        return 2;
    }
    cfg.def_dir = def_dir;
    if (!tool_dir)
    {
        char exe[1024];
        char* slash;
        DWORD len = GetModuleFileNameA(NULL, exe, sizeof(exe));
        if (len == 0 || len >= sizeof(exe))
        {
            exe[0] = 0;
        }
        slash = strrchr(exe, '\\');
        if (slash)
        {
            *slash = 0;
        }
        snprintf(own_tool, sizeof(own_tool), "%s\\..\\..\\tools\\scd", exe);
        tool_dir = own_tool;
    }
    cfg.tool_dir = tool_dir;
    CHECK(scd_init() == 0, "init");
    CHECK(scd_configure(&cfg) == 0, "configure");
    memset(&dg, 0, sizeof(dg));
    missing = scd_load_headers_ex(NULL, &dg);
    CHECK(missing == 0 && dg.n == 0, "headers: %d missing, %d diagnostics", missing, dg.n);
    scd_diag_free(&dg);
    live_start = scd_mem_live();
    printf("headers loaded, %ld heap blocks\n", live_start);

    test_tables(def_dir);
    test_diagnostics();
    test_limits();

    for (d = 0; d < ndir; d++)
    {
        RdtFile* files;
        int nf = list_rdts(dirs[d], &files);
        int use = all || per_dir > nf ? nf : per_dir;
        int i;
        printf("%s: %d rooms\n", dirs[d], nf);
        CHECK(nf > 0, "no rooms in %s", dirs[d]);
        test_repeat(files, per_dir < nf ? per_dir : nf, def_dir, rounds);
        for (i = 0; i < use; i++)
        {
            long n;
            UCHAR* data = read_file(files[i].path, &n);
            int step = all ? 1 : 1;
            if (!data)
            {
                continue;
            }
            (void)step;
            resize_one(data, n, files[i].name, def_dir, 4);
            if (i == 0)
            {
                test_alloc_failures(data, n, files[i].name, def_dir);
            }
            if (i < 3 || (all && i % 25 == 0))
            {
                resize_one(data, n, files[i].name, def_dir, 2);
                resize_one(data, n, files[i].name, def_dir, 6);
                test_bare(data, n, files[i].name, def_dir);
                test_disasm(data, n, files[i].name);
            }
            free(data);
        }
        free(files);
    }

    /* the headers can be dropped and read again with the same results */
    {
        long before;
        long v1;
        long v2;
        ScdCompiled c;
        ScdSymbol const* sym;
        int n1;
        int n2;
        n1 = scd_symbols(&sym);
        scd_eval("BIT(STAT_CINESCO)", &v1, NULL);
        before = scd_mem_live();
        scd_reset_headers();
        CHECK(scd_symbols(&sym) == 0, "symbols after reset");
        CHECK(scd_load_headers(NULL) == 0, "reload");
        n2 = scd_symbols(&sym);
        scd_eval("BIT(STAT_CINESCO)", &v2, NULL);
        CHECK(n1 == n2 && v1 == v2, "reload: %d/%d symbols, %ld/%ld", n1, n2, v1, v2);
        CHECK(scd_compile(PRE OKFN, -1, "r.c", &c) == 0 && c.blk[0].n == 0 && c.blk[1].n == 4, "a lone event script compiles to an event block only (%d)", c.blk[1].n);
        scd_compiled_free(&c);
        CHECK(scd_mem_live() == before, "reset and reload changed the heap block count: %ld -> %ld", before, scd_mem_live());
    }

    printf("%d checks, %d failed\n", g_checks, g_fails);
    return g_fails;
}
