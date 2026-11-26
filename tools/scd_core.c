/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  tools\scd_core.c
 *
 *  The room-script compiler and decompiler behind tools\scd.exe: the interface is scd_core.h, the
 *  command line is scd_cli.c, the comments of the headers are read by scd_docs.c. Build with
 *  tools\build_scd.bat.
 */

/*
    Headers. A decompiled script starts with #include "SCENARIO.H", "SCD_DEF.H" and "SCD_OP.H"
    (Bio2\prog\def): SCENARIO.H and SCD_DEF.H hold the named constants, SCD_OP.H the prototype
    of every opcode. The tool reads them: every object-like #define becomes a name the compiler
    accepts and the decompiler prints, and a "// @scd <group> <enum|flags>" line above a block of
    defines makes the block a group the decompiler uses for the operands that take it (Cmp
    operators, flag banks, members ...). Editing a header changes the names in the next decompile.
    A value without a name stays a number; every number is valid in place of a name.

    Flag bits. Ck, Set and the bit operand of a SCE_FLAG_CHG area take a bit index counted from the
    most significant bit of the flag word, while FLAG.H names masks. The decompiler prints a named
    bit as BIT(mask name), for example Ck(FLAG_SYSTEM, BIT(SYS_ALT_DATA_SET), SCE_OFF); the
    compiler evaluates BIT() as the constant expression 31 - log2(mask), so a number, BIT(0x40) and
    BIT(SYS_ALT_DATA_SET) are interchangeable, and SCD_DEF.H defines BIT the same way for a C
    compiler. The names of FLAG_ZAPPING (ZAPPING_EVENT_n) are indexes already. The compiler refuses
    a mask name outside BIT() and a name that belongs to another bank than the operand's. The
    scd_flag_* functions are the interface for a front end.

    A header is searched in the directory of the file being compiled or decompiled, then in each
    -I directory, then in ..\Bio2\prog\def next to the directory of scd.exe. Nested #include lines
    of a header are followed the same way.

    -c checks the SCD_OP.H it finds against the opcode table and warns about an opcode whose
    declared return type or number of parameters differs from what the compiler takes, and about
    an opcode without a declaration. -g writes the exact declaration list of the opcode table and
    -v (and -t) require the declarations of SCD_OP.H, comments aside, to be exactly that list.
*/

/*
    SCD is the room-script bytecode inside an RDT room file: two blocks, the init block (pScdx,
    header +0x48) and the event block (pScd, +0x4C). A block is a u16 offset table (no count
    field; count = first entry / 2) followed by the scripts back to back and, when the end is not
    4-aligned, two pad bytes. A bare SCD file is the init block followed by the event block.

    Source layout. One C function per script: sce_init, sce_init_01, ... for the init block and
    sce_event_00, sce_event_01, ... for the event block (the number is the table index; indices
    must be contiguous from 0). Every opcode is a call with the field names of the bytecode
    structs as arguments, in field order; always-zero padding bytes and chained opcode bytes
    are implicit. Control flow is real C:

        if (Ck(...) && Cmp(...)) { } else if (...) { } else { }    Ifel_ck / Else_ck / Endif
        for (sce_i = 0; sce_i < N; sce_i++) { }                    For / Next
        while (term && term || term) { }  do { } while (term);     While / Ewhile, Do / Edwhile
        switch (W) { case V: ... default: ... }                    Switch / Case / Default / Eswitch
        goto L_xxxx;  L_xxxx:  return;  break;                     Goto, Return, Break

    The compiler computes every relative offset, condition length and table offset. While and Do
    conditions are chained left to right (&& is logic word 0, || is 1), ignoring C precedence.
    Event numbers (Evt_exec, Evt_chain, Gosub) are written as the function name of the callee.
    Numbers are always valid in place of names.

    Exactness. Anything that is not canonical retail form is kept verbatim: raw(b, ...) emits
    bytes, goto_ex(L, Ifel_ctr, Loop_ctr, Nop) keeps non-standard Goto bytes, and
    const unsigned char sce_init_pad[] / sce_event_pad[] hold the bytes after a block's last
    script. A script whose structure cannot be reproduced is written as a single raw(...)
    function. Every script is verified by compiling it again before it is written.

    RDT splice. The old tail after the event block is copied unchanged; every header offset and
    Omodel pointer at or beyond the old block end is shifted by the size change and pScd is
    recomputed. The new size, 8-bit sector checksum and sector count are printed, because
    Cd_read verifies them against FILE_LOC.H.
*/

/*
    Games. The text above describes RE2 Dual Shock, the default. A game profile (GameProfile, the
    profiles are at the end of this file) holds everything that differs between games and versions:
    the opcode table, the control opcodes and the Ifel_ck / Else_ck encoding, the predicates, the
    block framing, the operand bindings, the headers a decompiled script includes and the room
    container (detection, block regions, splice). scd_set_game / scd -G pick one by name; without
    that an RDT is recognised by its header and a source by its "#pragma scd game <name>" line
    (scd -d writes it; a source without one is RE2).

        re2ds     Resident Evil 2 Dual Shock (default)
        re1       Resident Evil, PlayStation: original, Director's Cut, Dual Shock, Trial, the 1996 beta
                  and sample (all regions); the Dual Shock opcode table is a superset of the others
        re1pc     Resident Evil PC: 0x4F / 0x50 are the costume opcodes; PC rooms look like PlayStation
                  ones, so this profile is only chosen by name
        re1sat    Resident Evil Saturn: the PlayStation RDT packed with the GAME1 LZ (sat_unpack /
                  sat_pack); scripts are read from and written to the unpacked room
        re1nds    Resident Evil: Deadly Silence (Nintendo DS): its own opcode table and RDT header
        re1oct    1995-10-04 sample, first character's scripts (+0x60 / +0x64); re1oct2 the second's
        re1aug    1995-08-04 sample, first script pair (+0x90 / +0x94); re1aug2 the second

    RE1 scripts. A room has three script areas: the init script, the main script and the event
    scripts. Init and main are chains: each block is a u16 length (counting itself) and the
    instructions, a zero length ends the chain; one block is one function (sce_init, sce_init_NN,
    sce_main_NN). RE1 has only Ifel_ck (01 len8), Else_ck (02 len8) and Endif (03 00): if / else is
    written as C when it nests, otherwise the script is written flat with Ifel_ck(label) /
    Else_ck(label) / Endif() statements and labels. Three opcodes change length with an operand and
    have one table entry per form (Se_on / Se_on6, Enemy_prop_set / 4 / 8, Player_prop_set /
    Player_prop_set2); the compiler refuses a form the operands do not select. In the 1995-08-04
    sample Door_aot_set, Aot_set and Mirror_set end their block, so the rest of the block is kept as
    raw bytes. The event scripts are a byte state machine with their own statements (see "RE1 event
    scripts" below) and a table, const void* sce_event_table[]. Operand names come from SCD_RE1.H
    (Bio2\prog\def; scd.exe carries a copy, the block between "BEGIN generated from" and its END
    marker below, which must be regenerated from the file when the file changes). An RE1 bare SCD
    is the SCD1 file the tool writes (a 32-byte header, then the three sections). The RE1 splice
    moves every file offset behind the scripts: the header sections, the camera masks and their
    TIMs, and the object and item model TMD / TIM offsets.

    Verified exact (scd -t: decompile, compile, splice, compare): every room with scripts of every
    RE1 disc listed in tools\SCD.MD, with no script or event script written as raw bytes as a whole
    (single event statements kept as raw(...) are counted there); RE2 Dual Shock (both discs) is
    unchanged by the RE1 work.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include <setjmp.h>
#include <sys/types.h>
#include <sys/stat.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <malloc.h>
#endif

#include "scd_core.h"

typedef unsigned char UCHAR;
typedef unsigned int UINT;

#define MAX_SCR     256
#define MAX_TERM    8
#define MAX_LBL     4096
#define MAX_DEPTH   200

#if defined(_MSC_VER)
#define SCD_NORETURN __declspec(noreturn)
#else
#define SCD_NORETURN
#endif

/* ------------------------------------------------------------------ utilities */

/*
    The last error of the failing call. g_e holds the parts (message, file, position of the token the
    message is about), g_err the same as one line, "file:line: message". fail() records an error that
    has no position; err_at() and perr() record one that has.
*/
typedef struct
{
    char msg[400];
    char file[260];
    int line;
    int col;
    int len;
    int hint_line;
    int hint_col;
} ErrRec;

static ErrRec g_e;
static char g_err[640];
static unsigned g_serial;       /* counts the errors recorded, to tell a new one from one already reported */

static void err_clear(void)
{
    memset(&g_e, 0, sizeof(g_e));
    g_err[0] = 0;
}

static int fail(const char* fmt, ...)
{
    va_list ap;
    g_serial++;
    memset(&g_e, 0, sizeof(g_e));
    va_start(ap, fmt);
    vsnprintf(g_e.msg, sizeof(g_e.msg), fmt, ap);
    va_end(ap);
    snprintf(g_err, sizeof(g_err), "%s", g_e.msg);
    return -1;
}

static int err_at(const char* file, int line, int col, int len, const char* fmt, ...)
{
    va_list ap;
    g_serial++;
    memset(&g_e, 0, sizeof(g_e));
    va_start(ap, fmt);
    vsnprintf(g_e.msg, sizeof(g_e.msg), fmt, ap);
    va_end(ap);
    snprintf(g_e.file, sizeof(g_e.file), "%s", file ? file : "");
    g_e.line = line;
    g_e.col = col;
    g_e.len = len;
    snprintf(g_err, sizeof(g_err), "%s:%d: %s", g_e.file, line, g_e.msg);
    return -1;
}

/* Allocation: every heap block of the library is counted, so that a test can prove that a call leaks nothing. */

static jmp_buf g_jmp;
static int g_depth;
static int g_lockcount;
static char g_fatal[200];
static long g_live;

SCD_NORETURN static void scd_die(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(g_fatal, sizeof(g_fatal), fmt, ap);
    va_end(ap);
    if (g_depth > 0)
    {
        longjmp(g_jmp, 1);
    }
    abort();
}

static long long g_live_bytes;

static size_t block_size(void* p)
{
#ifdef _WIN32
    return _msize(p);
#else
    (void)p;
    return 0;
#endif
}

static long g_fail_after = -1;

void scd_test_fail_alloc(long after)
{
    g_fail_after = after;
}

void* scd_xrealloc(void* p, size_t n)
{
    size_t before = p ? block_size(p) : 0;
    void* q;
    if (g_fail_after >= 0 && g_fail_after-- == 0)
    {
        scd_die("out of memory (injected)");
    }
    q = realloc(p, n ? n : 1);
    if (!q)
    {
        scd_die("out of memory");
    }
    if (!p)
    {
        g_live++;
    }
    g_live_bytes += (long long)block_size(q) - (long long)before;
    return q;
}

void scd_xfree(void* p)
{
    if (p)
    {
        g_live--;
        g_live_bytes -= (long long)block_size(p);
        free(p);
    }
}

#define free(p)     scd_xfree(p)

const char* scd_last_fatal(void)
{
    return g_fatal;
}

long scd_mem_live(void)
{
    return g_live;
}

long long scd_mem_bytes(void)
{
    return g_live_bytes;
}

static void* xrealloc(void* p, size_t n)
{
    return scd_xrealloc(p, n);
}

/* The library lock: recursive, so an exported function may call another one. */

#ifdef _WIN32
static CRITICAL_SECTION g_cs;
static volatile LONG g_cs_state;

static void cs_ready(void)
{
    if (g_cs_state == 2)
    {
        return;
    }
    if (InterlockedCompareExchange(&g_cs_state, 1, 0) == 0)
    {
        InitializeCriticalSection(&g_cs);
        g_cs_state = 2;
        return;
    }
    while (g_cs_state != 2)
    {
        Sleep(0);
    }
}
#endif

void scd_lock(void)
{
#ifdef _WIN32
    cs_ready();
    EnterCriticalSection(&g_cs);
#endif
    g_lockcount++;
}

void scd_unlock(void)
{
    if (g_lockcount > 0)
    {
        g_lockcount--;
#ifdef _WIN32
        LeaveCriticalSection(&g_cs);
#endif
    }
}

static int rd16(const UCHAR* p)
{
    return p[0] | (p[1] << 8);
}

static int rds16(const UCHAR* p)
{
    return (int)(short)(p[0] | (p[1] << 8));
}

static UINT rd32(const UCHAR* p)
{
    return (UINT)p[0] | ((UINT)p[1] << 8) | ((UINT)p[2] << 16) | ((UINT)p[3] << 24);
}

static void wr16(UCHAR* p, int v)
{
    p[0] = (UCHAR)(v & 255);
    p[1] = (UCHAR)((v >> 8) & 255);
}

static void wr32(UCHAR* p, UINT v)
{
    wr16(p, (int)(v & 0xFFFF));
    wr16(p + 2, (int)(v >> 16));
}

typedef ScdBuf Buf;

static void buf_need(Buf* b, int add)
{
    if (add < 0 || b->n > 0x7FFFFFFF - add - 1)
    {
        scd_die("buffer larger than 2 GiB");
    }
    if (b->n + add + 1 > b->cap)
    {
        int c = b->cap ? b->cap : 256;
        while (c < b->n + add + 1)
        {
            if (c > 0x3FFFFFFF)
            {
                c = b->n + add + 1;
                break;
            }
            c *= 2;
        }
        b->p = (UCHAR*)xrealloc(b->p, (size_t)c);
        b->cap = c;
    }
}

static void buf_put(Buf* b, const void* s, int n)
{
    buf_need(b, n);
    if (n > 0)
    {
        memcpy(b->p + b->n, s, (size_t)n);
    }
    b->n += n;
}

static void buf_u8(Buf* b, int v)
{
    UCHAR c = (UCHAR)v;
    buf_put(b, &c, 1);
}

static void buf_u16(Buf* b, int v)
{
    buf_u8(b, v & 255);
    buf_u8(b, (v >> 8) & 255);
}

static void buf_str(Buf* b, const char* s)
{
    buf_put(b, s, (int)strlen(s));
}

static void buf_fmt(Buf* b, const char* fmt, ...)
{
    char tmp[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(tmp, sizeof(tmp), fmt, ap);
    va_end(ap);
    buf_str(b, tmp);
}

static void buf_indent(Buf* b, int level)
{
    int i;
    for (i = 0; i < level; i++)
    {
        buf_str(b, "    ");
    }
}

static void buf_free(Buf* b)
{
    free(b->p);
    b->p = NULL;
    b->n = 0;
    b->cap = 0;
}

void scd_buf_free(ScdBuf* b)
{
    if (b)
    {
        buf_free(b);
    }
}

static const char* builtin_header(const char* name);

/* Reads a whole file; NULL when it cannot be opened or is too large. The result has a terminating zero. */
static UCHAR* read_file_all(const char* path, long* out_size)
{
    if (!strncmp(path, "<builtin>\\", 10) && builtin_header(path + 10))
    {
        const char* t = builtin_header(path + 10);
        size_t k = strlen(t);
        UCHAR* c = (UCHAR*)xrealloc(NULL, k + 1);
        memcpy(c, t, k + 1);
        *out_size = (long)k;
        return c;
    }
    FILE* f = fopen(path, "rb");
    long size;
    UCHAR* buf;
    if (!f)
    {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size < 0 || size > SCD_MAX_FILE)
    {
        fclose(f);
        return NULL;
    }
    buf = (UCHAR*)xrealloc(NULL, (size_t)(size > 0 ? size : 1) + 1);
    if (size > 0 && fread(buf, 1, (size_t)size, f) != (size_t)size)
    {
        free(buf);
        fclose(f);
        return NULL;
    }
    fclose(f);
    buf[size] = 0;
    *out_size = size;
    return buf;
}

/* Diagnostics. The sink is the list of the call in progress; messages with no sink are dropped. */

static ScdDiagList* g_sink;

void scd_diag_free(ScdDiagList* d)
{
    if (d)
    {
        free(d->v);
        memset(d, 0, sizeof(*d));
    }
}

void scd_diag_clear(ScdDiagList* d)
{
    if (d)
    {
        d->n = 0;
        d->dropped = 0;
    }
}

int scd_diag_count(const ScdDiagList* d, ScdSeverity sev)
{
    int i;
    int n = 0;
    for (i = 0; d && i < d->n; i++)
    {
        n += d->v[i].sev == sev;
    }
    return n;
}

int scd_diag_format(const ScdDiag* d, char* out, size_t cap)
{
    static const char* const sevname[] = {"error", "warning", "note"};
    char pos[64];
    pos[0] = 0;
    if (d->line > 0 && d->col > 0)
    {
        snprintf(pos, sizeof(pos), ":%d:%d", d->line, d->col);
    }
    else if (d->line > 0)
    {
        snprintf(pos, sizeof(pos), ":%d", d->line);
    }
    return snprintf(out, cap, "%s%s%s%s: %s", d->file, pos, d->file[0] || pos[0] ? ": " : "", sevname[d->sev >= 0 && d->sev <= 2 ? d->sev : 0], d->msg);
}

static ScdDiag* diag_new(ScdDiagList* dg, ScdSeverity sev)
{
    ScdDiag* d;
    if (!dg)
    {
        return NULL;
    }
    if (dg->n >= SCD_MAX_DIAG)
    {
        dg->dropped++;
        return NULL;
    }
    if (dg->n >= dg->cap)
    {
        dg->cap = dg->cap ? dg->cap * 2 : 16;
        dg->v = (ScdDiag*)xrealloc(dg->v, (size_t)dg->cap * sizeof(ScdDiag));
    }
    d = &dg->v[dg->n++];
    memset(d, 0, sizeof(*d));
    d->sev = sev;
    return d;
}

static void diag_add(ScdDiagList* dg, ScdSeverity sev, const char* file, int line, int col, int len, const char* fmt, ...)
{
    ScdDiag* d = diag_new(dg, sev);
    va_list ap;
    if (!d)
    {
        return;
    }
    snprintf(d->file, sizeof(d->file), "%s", file ? file : "");
    d->line = line;
    d->col = col;
    d->len = len;
    va_start(ap, fmt);
    vsnprintf(d->msg, sizeof(d->msg), fmt, ap);
    va_end(ap);
}

/* The error the last failing function recorded, as a diagnostic of the given list. */
static void diag_from_err(ScdDiagList* dg, const char* deffile)
{
    ScdDiag* d = diag_new(dg, SCD_SEV_ERROR);
    if (!d)
    {
        return;
    }
    snprintf(d->file, sizeof(d->file), "%s", g_e.file[0] ? g_e.file : deffile ? deffile : "");
    d->line = g_e.line;
    d->col = g_e.col;
    d->len = g_e.len;
    d->hint_line = g_e.hint_line;
    d->hint_col = g_e.hint_col;
    snprintf(d->msg, sizeof(d->msg), "%s", g_e.msg[0] ? g_e.msg : g_err[0] ? g_err : "failed");
}

static void sink_warn(const char* file, int line, const char* fmt, ...)
{
    ScdDiag* d = diag_new(g_sink, SCD_SEV_WARNING);
    va_list ap;
    if (!d)
    {
        return;
    }
    snprintf(d->file, sizeof(d->file), "%s", file ? file : "");
    d->line = line;
    va_start(ap, fmt);
    vsnprintf(d->msg, sizeof(d->msg), fmt, ap);
    va_end(ap);
}

/* Bump allocator for the decompiler's tree; released as a whole per script. */

typedef struct ArBlk
{
    struct ArBlk* next;
    size_t used;
    size_t cap;
} ArBlk;

static ArBlk* g_arena;

static void* ar_alloc(size_t n)
{
    n = (n + 15) & ~(size_t)15;
    if (!g_arena || g_arena->used + n > g_arena->cap)
    {
        size_t cap = n > 0x100000 ? n : 0x100000;
        ArBlk* b = (ArBlk*)xrealloc(NULL, sizeof(ArBlk) + cap);
        b->next = g_arena;
        b->used = 0;
        b->cap = cap;
        g_arena = b;
    }
    {
        void* p = (UCHAR*)(g_arena + 1) + g_arena->used;
        g_arena->used += n;
        memset(p, 0, n);
        return p;
    }
}

static void ar_reset(void)
{
    while (g_arena)
    {
        ArBlk* n = g_arena->next;
        free(g_arena);
        g_arena = n;
    }
}

/*
    Entry guard of every exported function. The first (outermost) call takes the library lock and
    sets the point an internal failure (out of memory, a broken built-in table) jumps back to; the
    function then returns its failure value and the library is reset to a usable state. Calls nested
    inside an exported function only count the depth.
*/

static void reset_headers(void);

static void api_recover(void)
{
    g_sink = NULL;
    ar_reset();
    g_depth = 0;
    reset_headers();
    while (g_lockcount > 0)
    {
        scd_unlock();
    }
}

#define API_BEGIN(failret)                  \
    scd_lock();                             \
    if (g_depth == 0 && setjmp(g_jmp))      \
    {                                       \
        api_recover();                      \
        return failret;                     \
    }                                       \
    g_depth++

#define API_BEGIN_VOID()                    \
    scd_lock();                             \
    if (g_depth == 0 && setjmp(g_jmp))      \
    {                                       \
        api_recover();                      \
        return;                             \
    }                                       \
    g_depth++

#define API_END()                           \
    g_depth--;                              \
    scd_unlock()

/* -------------------------------------------------------------- opcode table */

/*
    One row per opcode: "<hex op> <name> <length> <fields...>". A field is
    <offset>.<size>.<kind>.<name>: kind u/s = unsigned/signed argument, x = implicit constant
    byte (name is the hex value), e = event number (printed as the callee function). Opcode
    byte 0 is implicit. While and Edwhile are variable length and are handled by the control
    flow code; the length in the table is the fixed header part.
*/

typedef struct
{
    int off;
    int size;
    char kind;
    int cv;
    int use;
    char name[24];
} Field;

#define MAX_FIELD   40

typedef struct
{
    int valid;
    int op;                 /* table index: the opcode byte, or a length variant's own index (RE1) */
    int code;               /* the opcode byte the instruction is written with */
    int len;
    int nf;
    char name[28];
    Field f[MAX_FIELD];
} OpInfo;

static OpInfo g_ops[256];

static const char* const op_spec[] = {
    "00 Nop 1",
    "01 Evt_end 2 1.1.x.00",
    "02 Evt_next 1",
    "03 Evt_chain 4 1.1.x.00 2.1.x.18 3.1.e.Evt_no",
    "04 Evt_exec 4 1.1.u.Task_level 2.1.x.18 3.1.e.Evt_no",
    "05 Evt_kill 2 1.1.u.Evt_no",
    "06 Ifel_ck 4 1.1.x.00 2.2.u.Ofs",
    "07 Else_ck 4 1.1.x.00 2.2.u.Ofs",
    "08 Endif 2 1.1.x.00",
    "09 Sleep 4 1.1.x.0A 2.2.u.Lcnt",
    "0A Sleeping 3 1.2.u.Lcnt",
    "0B Wsleep 1",
    "0C Wsleeping 1",
    "0D For 6 1.1.x.00 2.2.s.Ofs 4.2.s.Lcnt",
    "0E Next 2 1.1.x.00",
    "0F While 4 1.1.u.ConditionLen 2.2.s.Ofs",
    "10 Ewhile 2 1.1.x.00",
    "11 Do 4 1.1.x.00 2.2.s.Ofs",
    "12 Edwhile 2 1.1.u.ConditionLen",
    "13 Switch 4 1.1.u.Work_no 2.2.u.Ofs",
    "14 Case 6 1.1.x.00 2.2.u.Ofs 4.2.s.Expression",
    "15 Default 2 1.1.x.00",
    "16 Eswitch 2 1.1.x.00",
    "17 Goto 6 1.1.u.Ifel_ctr 2.1.u.Loop_ctr 3.1.x.00 4.2.s.Ofs",
    "18 Gosub 2 1.1.e.Evt_no",
    "19 Return 2 1.1.x.00",
    "1A Break 2 1.1.x.00",
    "1B For2 6 1.1.x.00 2.2.s.Ofs 4.1.x.00 5.1.u.Flag",
    "1C Break_point 1",
    "1D Work_copy 4 1.1.u.Work_no 2.1.u.Work_dest 3.1.u.DataType",
    "1E Nop_1E 1",
    "1F Nop_1F 1",
    "20 Nop_20 1",
    "21 Ck 4 1.1.u.Flag 2.1.u.Bit 3.1.u.OnOff",
    "22 Set 4 1.1.u.Flag 2.1.u.Bit 3.1.u.Operator",
    "23 Cmp 6 1.1.x.00 2.1.u.Flag 3.1.u.Operator 4.2.s.Num",
    "24 Save 4 1.1.u.Flag 2.2.s.Num",
    "25 Copy 3 1.1.u.Flag0 2.1.u.Flag1",
    "26 Calc 6 1.1.x.00 2.1.u.Operator 3.1.u.Flag 4.2.s.Num",
    "27 Calc2 4 1.1.u.Operator 2.1.u.Flag0 3.1.u.Flag1",
    "28 Sce_rnd 1",
    "29 Cut_chg 2 1.1.u.Cut_no",
    "2A Cut_old 1",
    "2B Message_on 6 1.1.x.00 2.1.u.Mess_no 3.1.u.Attr 4.2.u.Stop_data",
    "2C Aot_set 20 1.1.u.Aot 2.1.u.Id 3.1.u.Type 4.1.u.nFloor 5.1.u.Super 6.2.s.X 8.2.s.Z 10.2.u.W 12.2.u.D 14.2.u.Data0 16.2.u.Data1 18.2.u.Data2",
    "2D Obj_model_set 38 1.1.u.Om_no 2.1.u.Id 3.1.u.Cc_ctr 4.1.u.Cc_wait 5.1.u.Cc_num 6.1.u.nFloor 7.1.u.Super 8.2.u.Type 10.2.u.Be_flg 12.2.s.Attribute 14.2.s.Pos_x 16.2.s.Pos_y 18.2.s.Pos_z 20.2.s.Cdir_x 22.2.s.Cdir_y 24.2.s.Cdir_z 26.2.s.Ofs_x 28.2.s.Ofs_y 30.2.s.Ofs_z 32.2.s.At_w 34.2.s.At_h 36.2.s.At_d",
    "2E Work_set 3 1.1.u.Work_type 2.1.s.Work_no",
    "2F Speed_set 4 1.1.u.Spd_type 2.2.u.Num",
    "30 Add_speed 1",
    "31 Add_aspeed 1",
    "32 Pos_set 8 1.1.x.00 2.2.s.Pos_x 4.2.s.Pos_y 6.2.s.Pos_z",
    "33 Dir_set 8 1.1.x.00 2.2.s.Cdir_x 4.2.s.Cdir_y 6.2.s.Cdir_z",
    "34 Member_set 4 1.1.u.Member 2.2.s.Num",
    "35 Member_set2 3 1.1.u.Member 2.1.u.Flag",
    "36 Se_on 12 1.1.u.VAB 2.2.s.EDT 4.2.s.Work_type 6.2.s.Pos_x 8.2.s.Pos_y 10.2.s.Pos_z",
    "37 Sca_id_set 4 1.1.u.Col_no 2.2.u.Id",
    "38 Flr_set 3 1.1.u.Flr_no 2.1.u.OnOff",
    "39 Dir_ck 8 1.1.x.00 2.2.s.Vec_x 4.2.s.Vec_z 6.2.s.Add_dir",
    "3A Sce_espr_on 16 1.1.x.00 2.1.u.Esp_id 3.1.u.Esp_dt 4.1.u.Work_kind 5.1.u.Work_no 6.2.u.Espmv 8.2.s.Svec_x 10.2.s.Svec_y 12.2.s.Svec_z 14.2.u.Dir_y",
    "3B Door_aot_set 32 1.1.u.Aot 2.1.u.Id 3.1.u.Type 4.1.u.nFloor 5.1.u.Super 6.2.s.X 8.2.s.Z 10.2.u.W 12.2.u.D 14.2.s.Next_pos_x 16.2.s.Next_pos_y 18.2.s.Next_pos_z 20.2.s.Next_cdir_y 22.1.u.Next_stage 23.1.u.Next_room 24.1.u.Next_cut 25.1.u.Next_nfloor 26.1.u.Dtex_type 27.1.u.Door_type 28.1.u.Knock_type 29.1.u.Key_id 30.1.u.Key_type 31.1.u.Free",
    "3C Cut_auto 2 1.1.u.OnOff",
    "3D Member_copy 3 1.1.s.Flag 2.1.s.Member",
    "3E Member_cmp 6 1.1.x.00 2.1.u.Member 3.1.u.Operator 4.2.s.Num",
    "3F Plc_motion 4 1.1.u.Routine_0 2.1.u.Move_no 3.1.u.Sce_flg",
    "40 Plc_dest 8 1.1.x.00 2.1.u.Routine_0 3.1.u.Set_flg_no 4.2.s.Dest_x 6.2.s.Dest_z",
    "41 Plc_neck 10 1.1.u.Neck_flg 2.2.s.Neck_point_x 4.2.s.Neck_point_y 6.2.s.Neck_point_z 8.2.s.Free",
    "42 Plc_ret 1",
    "43 Plc_flg 4 1.1.u.Operator 2.2.u.Num",
    "44 Sce_em_set 22 1.1.x.00 2.1.s.Em_no 3.1.u.Id 4.2.u.Type 6.1.u.nFloor 7.1.u.Sound_flg 8.1.u.Model_type 9.1.u.Em_set_flg 10.2.s.Pos_x 12.2.s.Pos_y 14.2.s.Pos_z 16.2.s.Cdir_y 18.2.s.Motion 20.2.s.Ctr_flg",
    "45 Col_chg_set 5 1.1.u.Cc_ctr 2.1.u.Cc_cnt 3.1.u.Cc_wait 4.1.u.Cc_num",
    "46 Aot_reset 10 1.1.u.Aot 2.1.u.Id 3.1.u.Type 4.2.u.Data0 6.2.u.Data1 8.2.u.Data2",
    "47 Aot_on 2 1.1.u.Aot",
    "48 Super_set 16 1.1.x.00 2.1.u.Work_type 3.1.u.Work_no 4.2.s.Pos_x 6.2.s.Pos_y 8.2.s.Pos_z 10.2.s.Cdir_x 12.2.s.Cdir_y 14.2.s.Cdir_z",
    "49 Super_reset 8 1.1.x.00 2.2.s.Cdir_x 4.2.s.Cdir_y 6.2.s.Cdir_z",
    "4A Plc_gun 2 1.1.u.Routine_1",
    "4B Cut_replace 3 1.1.u.Fcut 2.1.u.Tcut",
    "4C Sce_espr_kill 5 1.1.u.Esp_id 2.1.u.Esp_type 3.1.s.Work_kind 4.1.s.Work_no",
    "4D Door_model_set 22 1.1.u.Work_no 2.1.u.Id 3.1.u.Type 4.1.u.Be_flg 5.1.u.Model_no 6.2.u.Attribute2 8.2.s.Attribute 10.2.s.Pos_x 12.2.s.Pos_y 14.2.s.Pos_z 16.2.s.Cdir_x 18.2.u.Cdir_y 20.2.u.Cdir_z",
    "4E Item_aot_set 22 1.1.u.Aot 2.1.u.Id 3.1.u.Type 4.1.u.nFloor 5.1.u.Super 6.2.s.X 8.2.s.Z 10.2.u.W 12.2.u.D 14.2.u.iItem 16.2.u.nItem 18.2.u.Item_flg 20.1.u.Om_no 21.1.u.Action",
    "4F Sce_key_ck 4 1.1.u.Flag 2.2.u.Mask",
    "50 Sce_trg_ck 4 1.1.u.Flag 2.2.u.Mask",
    "51 Sce_bgm_control 6 1.1.u.Work_no 2.1.u.Op 3.1.u.Data0 4.1.u.Data1 5.1.u.Data2",
    "52 Sce_espr_control 6 1.1.u.Esp_id 2.1.u.Esp_type 3.1.u.Esp_rtn 4.1.s.Work_kind 5.1.s.Work_no",
    "53 Sce_fade_set 6 1.1.u.Work_no 2.1.u.Hrate 3.1.u.Mask_rgb 4.2.s.Add",
    "54 Sce_espr3d_on 22 1.1.x.00 2.1.u.Esp_id 3.1.u.Esp_dt 4.1.s.Work_kind 5.1.s.Work_no 6.2.u.Espmv 8.2.s.Svec_x 10.2.s.Svec_y 12.2.s.Svec_z 14.2.s.Dsv_x 16.2.s.Dsv_y 18.2.s.Dsv_z 20.2.s.Dir_y",
    "55 Member_calc 6 1.1.x.00 2.1.u.Operator 3.1.u.Member 4.2.s.Num",
    "56 Member_calc2 4 1.1.u.Operator 2.1.u.Member 3.1.u.Work_no",
    "57 Sce_bgmtbl_set 8 1.1.x.00 2.1.u.Stage 3.1.u.Room 4.1.u.Main 5.1.u.Sub 6.2.u.PANVT",
    "58 Plc_rot 4 1.1.u.Free_no 2.2.s.Sce_free",
    "59 Xa_on 4 1.1.u.Mode 2.2.u.Num",
    "5A Weapon_chg 2 1.1.u.Plw_no",
    "5B Plc_cnt 2 1.1.u.Move_cnt",
    "5C Sce_shake_on 3 1.1.s.Slide_ofs 2.1.s.Copy_ofs",
    "5D Mizu_div_set 2 1.1.u.Div_max",
    "5E Keep_Item_ck 2 1.1.u.Item_no",
    "5F Xa_vol 2 1.1.u.Cd_vol",
    "60 Kage_set 14 1.1.u.Work_type 2.1.s.Work_no 3.1.u.R 4.1.u.G 5.1.u.B 6.2.u.Half_x 8.2.u.Half_z 10.2.u.Off_x 12.2.u.Off_z",
    "61 Cut_be_set 4 1.1.u.Fcut 2.1.u.Vcut_num 3.1.u.Be_flg",
    "62 Sce_Item_lost 2 1.1.u.Item_no",
    "63 Plc_gun_eff 1",
    "64 Sce_espr_on2 16 1.1.u.Dir_y_id0 2.1.u.Esp_id 3.1.u.Esp_dt 4.1.s.Work_kind 5.1.s.Work_no 6.2.u.Espmv 8.2.s.Svec_x 10.2.s.Svec_y 12.2.s.Svec_z 14.2.u.Dir_y_id1",
    "65 Sce_espr_kill2 2 1.1.u.Esp_id",
    "66 Plc_stop 1",
    "67 Aot_set_4p 28 1.1.u.Aot 2.1.u.Id 3.1.u.Type 4.1.u.nFloor 5.1.u.Super 6.2.s.X0 8.2.s.Z0 10.2.s.X1 12.2.s.Z1 14.2.s.X2 16.2.s.Z2 18.2.s.X3 20.2.s.Z3 22.2.u.Data0 24.2.u.Data1 26.2.u.Data2",
    "68 Door_aot_set_4p 40 1.1.u.Aot 2.1.u.Id 3.1.u.Type 4.1.u.nFloor 5.1.u.Super 6.2.s.X0 8.2.s.Z0 10.2.s.X1 12.2.s.Z1 14.2.s.X2 16.2.s.Z2 18.2.s.X3 20.2.s.Z3 22.2.s.Next_pos_x 24.2.s.Next_pos_y 26.2.s.Next_pos_z 28.2.s.Next_cdir_y 30.1.u.Next_stage 31.1.u.Next_room 32.1.u.Next_cut 33.1.u.Next_nfloor 34.1.u.Dtex_type 35.1.u.Door_type 36.1.u.Knock_type 37.1.u.Key_id 38.1.u.Key_type 39.1.u.Free",
    "69 Item_aot_set_4p 30 1.1.u.Aot 2.1.u.Id 3.1.u.Type 4.1.u.nFloor 5.1.u.Super 6.2.s.X0 8.2.s.Z0 10.2.s.X1 12.2.s.Z1 14.2.s.X2 16.2.s.Z2 18.2.s.X3 20.2.s.Z3 22.2.u.iItem 24.2.u.nItem 26.2.u.Item_flg 28.1.u.Om_no 29.1.u.Action",
    "6A Light_pos_set 6 1.1.x.00 2.1.u.Pos_no 3.1.u.XYZ 4.2.s.Position",
    "6B Light_kido_set 4 1.1.u.Brit_no 2.2.u.Brightness",
    "6C Rbj_reset 1",
    "6D Sce_scr_move 4 1.1.x.00 2.2.s.Scrl_y",
    "6E Parts_set 6 1.1.x.00 2.1.s.Ptr 3.1.u.Work_type 4.2.s.Num",
    "6F Movie_on 2 1.1.u.Str_num",
    "70 Splc_ret 1",
    "71 Splc_sce 1",
    "72 Super_on 16 1.1.x.00 2.1.u.Work_type 3.1.u.Work_no 4.2.s.Mat_x 6.2.s.Mat_y 8.2.s.Mat_z 10.2.s.Rot_x 12.2.s.Rot_y 14.2.s.Rot_z",
    "73 Mirror_set 8 1.1.u.Flag 2.2.s.Position 4.2.s.Min 6.2.s.Max",
    "74 Sce_fade_adjust 4 1.1.u.No 2.2.s.Brightness",
    "75 Sce_espr3d_on2 22 1.1.u.Dir_y_id0 2.1.u.Esp_id 3.1.u.Esp_dt 4.1.s.Work_kind 5.1.s.Work_no 6.2.u.Espmv 8.2.s.Svec_x 10.2.s.Svec_y 12.2.s.Svec_z 14.2.s.Dsv_x 16.2.s.Dsv_y 18.2.s.Dsv_z 20.2.u.Dir_y_id1",
    "76 Sce_Item_get 3 1.1.u.Item_no 2.1.u.Num",
    "77 Sce_line_start 4 1.1.u.Ot_no 2.2.u.Prio",
    "78 Sce_line_main 6 1.1.u.Line_no 2.2.s.Slide_ofs 4.2.s.Copy_ofs",
    "79 Sce_line_end 1",
    "7A Sce_parts_bomb 16 1.1.x.00 2.1.u.Ptr 3.1.u.Poly_R 4.1.u.Poly_G 5.1.u.Poly_B 6.2.s.Free0 8.2.s.Free2 10.2.s.Free6 12.2.s.Free1 14.2.s.Free3",
    "7B Sce_parts_down 16 1.1.u.Ptr 2.2.s.Old_x 4.2.s.Old_z 6.2.s.Old_y 8.2.s.Timer1 10.2.s.Old_x2 12.2.s.Old_y2 14.2.s.Old_z2",
    "7C Light_color_set 6 1.1.u.Col_no 2.1.u.R 3.1.u.G 4.1.u.B 5.1.x.00",
    "7D Light_pos_set2 6 1.1.u.Lit_no 2.1.u.Pos_no 3.1.u.XYZ 4.2.s.Position",
    "7E Light_kido_set2 6 1.1.x.00 2.1.u.Lit_no 3.1.u.Brit_no 4.2.u.Brightness",
    "7F Light_color_set2 6 1.1.u.Lit_no 2.1.u.Col_no 3.1.u.R 4.1.u.G 5.1.u.B",
    "80 Se_vol 2 1.1.u.Volume_Se",
    "81 Sce_Item_cmp 3 1.1.u.Operator 2.1.u.Num",
    "82 Sce_espr_task 3 1.1.u.Work_kind 2.1.u.Work_no",
    "83 Plc_heal 1",
    "84 St_map_hint 2 1.1.u.Tag",
    "85 Sce_em_pos_ck 6 1.1.u.Em_no0 2.1.u.Em_no1 3.1.u.Flg 4.2.u.Att",
    "86 Poison_ck 1",
    "87 Poison_clr 1",
    "88 Sce_Item_lost2 3 1.1.u.Item_no 2.1.u.Num",
    "89 Evt_next2 1",
    "8A Vib_set0 6 1.1.x.00 2.2.u.data0 4.2.u.data1",
    "8B Vib_set1 6 1.1.u.Id 2.2.u.data0 4.2.u.data1",
    "8C Vib_fade_set 8 1.1.x.00 2.1.u.data0 3.1.u.data1 4.2.u.data2 6.2.u.data3",
    "8D Item_aot_set2 24 1.1.u.Aot 2.1.u.Id 3.1.u.Type 4.1.u.nFloor 5.1.u.Super 6.2.s.X 8.2.s.Z 10.2.u.W 12.2.u.D 14.2.u.iItem 16.2.u.nItem 18.2.u.Flag 20.1.u.Om_no 21.1.u.Action 22.1.u.Rnd_flg 23.1.x.00",
    "8E Sce_em_set2 24 1.1.x.00 2.1.s.Em_no 3.1.u.Id 4.2.u.Type 6.1.u.nFloor 7.1.u.Sound_flg 8.1.u.Model_type 9.1.u.Em_set_flg 10.2.s.Pos_x 12.2.s.Pos_y 14.2.s.Pos_z 16.2.s.Cdir_y 18.2.s.Motion 20.2.s.Ctr_flg 22.1.u.Rnd_flg 23.1.x.00",
};

/*
    The game profile: everything the compiler and decompiler need to know about one game's
    bytecode besides the opcode table. Control opcodes are -1 when the game has no such opcode
    (they then never match a decoded opcode, which is always 0..255).

    ifel_hdr / len_off / len_size describe Ifel_ck and Else_ck: the instruction size and where
    the unsigned branch length sits. Ifel_ck branches to its end + length, Else_ck to its own
    position + length (the bases of the RE2 Dual Shock and RE1 handlers alike). else_trailer is the
    number of zero bytes (Nop, Nop in RE2) between an else body and the Else_ck target.
*/
struct ParamUse;

/*
    blk names the two script blocks ("init" / "event" in RE2, "init" / "main" in RE1): the script
    functions are sce_<blk>_NN (block 0 index 0 is sce_init) and the pad arrays sce_<blk>_pad.
    chain: 0 = a block is a u16 offset table followed by the scripts (RE2); 1 = a block is a chain
    of scripts, each prefixed by its u16 length (prefix included), ended by a zero length (RE1).
    variant: the table index of the instruction at pos (a length variant of a variable-length
    opcode), -1 for the opcode byte itself, -2 for an instruction the game cannot execute.
    is_rdt / regions / splice: the room file container (header slots, block regions, splice).
*/
typedef struct
{
    const char* name;
    const char* const* spec;
    int nspec;
    int op_nop, op_evt_end, op_ifel, op_else, op_endif, op_for, op_next, op_while, op_ewhile;
    int op_do, op_edwhile, op_switch, op_case, op_default, op_eswitch, op_goto, op_work_copy;
    int op_return, op_break;
    int ifel_hdr, len_off, len_size, else_trailer;
    const unsigned char* pred;      /* predicate opcodes (condition terms), 0xFF terminated */
    const struct ParamUse* use;     /* parameter -> symbol group bindings */
    int nuse;
    const char* const* inc;         /* headers a decompiled script includes */
    int ninc;
    const char* blk[2];
    int chain;
    int packed;                     /* 1: the room file is the RDT packed with the Saturn GAME1 LZ */
    int slot_init, slot_main;       /* RE1: header offsets of the init and main script pointers */
    int nslots;                     /* RE1: section offsets at slot_base (cameras follow them) */
    int slot_base;                  /* RE1: first section offset (+0x48; the 1995-08-04 sample +0x78) */
    const unsigned char* tail;      /* opcodes that end their block (return 0 without advancing): the
                                       instruction is the rest of the script, kept as raw bytes; 0xFF ends */
    int (*variant)(const UCHAR* d, int pos, int end);
    int (*is_rdt)(const UCHAR* d, long n);
    int (*regions)(const UCHAR* d, long n, int reg[2][2]);
    int (*splice)(const UCHAR* base, long bn, const ScdBuf* b1, const ScdBuf* b2, ScdBuf* out);
    int slot_ev;                    /* RE1: header offset of the event script table pointer (0: no event scripts) */
    int evd;                        /* RE1 event dialect: 1 retail (F6 F7 wait, animation 80..8B), 2 the 1995-10-04
                                       sample (no F6 F7, animation F0..F6), 3 DS (retail + F4 / F5 waits) */
} GameProfile;

static int ev_region(const UCHAR* d, long n, const int reg[2][2], int r[2]);

static const unsigned char re2_pred[] = { 0x21, 0x23, 0x39, 0x3E, 0x4F, 0x50, 0x5E, 0x81, 0x85, 0x86, 0xFF };

/* The profiles are defined at the end of this file; g_game is set by ensure_init / select_game. */
static const GameProfile* g_game;
static const GameProfile* profile_re2ds(void);
static const GameProfile* profile_re1(void);

#define OP_NOP       (g_game->op_nop)
#define OP_EVT_END   (g_game->op_evt_end)
#define OP_IFEL      (g_game->op_ifel)
#define OP_ELSE      (g_game->op_else)
#define OP_ENDIF     (g_game->op_endif)
#define OP_FOR       (g_game->op_for)
#define OP_NEXT      (g_game->op_next)
#define OP_WHILE     (g_game->op_while)
#define OP_EWHILE    (g_game->op_ewhile)
#define OP_DO        (g_game->op_do)
#define OP_EDWHILE   (g_game->op_edwhile)
#define OP_SWITCH    (g_game->op_switch)
#define OP_CASE      (g_game->op_case)
#define OP_DEFAULT   (g_game->op_default)
#define OP_ESWITCH   (g_game->op_eswitch)
#define OP_GOTO      (g_game->op_goto)
#define OP_WORK_COPY (g_game->op_work_copy)
#define OP_RETURN    (g_game->op_return)
#define OP_BREAK     (g_game->op_break)

static int is_ctl_op(int op)
{
    return op >= 0 && (op == OP_IFEL || op == OP_ELSE || op == OP_ENDIF || op == OP_FOR || op == OP_NEXT
                       || op == OP_WHILE || op == OP_EWHILE || op == OP_DO || op == OP_EDWHILE || op == OP_SWITCH
                       || op == OP_CASE || op == OP_DEFAULT || op == OP_ESWITCH || op == OP_GOTO
                       || op == OP_RETURN || op == OP_BREAK);
}

static int is_pred_op(int op)
{
    const unsigned char* q;
    for (q = g_game->pred; *q != 0xFF; q++)
    {
        if (*q == op)
        {
            return 1;
        }
    }
    return 0;
}

static int is_rdt(const UCHAR* d, long n);
static void auto_game(const UCHAR* d, long n);
static int is_rdt_re1sat(const UCHAR* d, long n);
static int is_rdt_re1nds(const UCHAR* d, long n);
static const UCHAR* room_bytes(const UCHAR* d, long n, Buf* tmp, long* outn);
static long sat_pack(const UCHAR* u, long n, Buf* out);
static void source_game(const char* src);
static const GameProfile* profile_named(const char* name);
static int rdt_regions(const UCHAR* d, long n, int reg[2][2]);
static int splice_rdt(const UCHAR* base, long bn, const Buf* b1, const Buf* b2, const Buf* b3, Buf* out);

/* The branch length field of Ifel_ck / Else_ck at instruction position p. */
static int ctl_len(const UCHAR* d, int p)
{
    return g_game->len_size == 1 ? d[p + g_game->len_off] : (d[p + g_game->len_off] | d[p + g_game->len_off + 1] << 8);
}

static void init_ops(void)
{
    size_t i;
    memset(g_ops, 0, sizeof(g_ops));
    if (!g_game)
    {
        g_game = profile_re2ds();
    }
    for (i = 0; i < (size_t)g_game->nspec; i++)
    {
        const char* s = g_game->spec[i];
        int op;
        int len;
        int used = 0;
        char name[40];
        OpInfo* o;
        int code;
        int head = 0;
        if (sscanf(s, "%x%n", &op, &head) < 1)
        {
            scd_die("bad op spec %s", s);
        }
        code = op;
        if (s[head] == '=')
        {
            /* "F0=17 ...": table index F0, written as opcode 0x17 (a length variant) */
            if (sscanf(s + head + 1, "%x%n", &code, &used) < 1)
            {
                scd_die("bad op spec %s", s);
            }
            s += head + 1 + used;
        }
        else
        {
            s += head;
        }
        used = 0;
        if (sscanf(s, "%39s %d%n", name, &len, &used) < 2)
        {
            scd_die("bad op spec %s", s);
        }
        o = &g_ops[op & 255];
        o->valid = 1;
        o->op = op;
        o->code = code;
        o->len = len;
        strncpy(o->name, name, sizeof(o->name) - 1);
        s += used;
        for (;;)
        {
            int off;
            int size;
            char kind;
            char fname[32];
            int n2 = 0;
            Field* f;
            while (*s == ' ')
            {
                s++;
            }
            if (!*s)
            {
                break;
            }
            if (sscanf(s, "%d.%d.%c.%31s%n", &off, &size, &kind, fname, &n2) < 4 || o->nf >= MAX_FIELD)
            {
                scd_die("bad field spec %s", s);
            }
            f = &o->f[o->nf++];
            f->off = off;
            f->size = size;
            f->kind = kind;
            if (kind == 'x')
            {
                f->cv = (int)strtol(fname, NULL, 16);
            }
            else
            {
                strncpy(f->name, fname, sizeof(f->name) - 1);
            }
            s += n2;
        }
    }
}

static const OpInfo* find_op(const char* name)
{
    int i;
    for (i = 0; i < 256; i++)
    {
        if (g_ops[i].valid && !strcmp(g_ops[i].name, name))
        {
            return &g_ops[i];
        }
    }
    return NULL;
}

/* ------------------------------------------------------------- named constants */

/*
    Symbols for the expression evaluator. Every object-like #define of the headers a script
    includes (SCENARIO.H, SCD_DEF.H and what they include) is a symbol, and so is every #define and
    enum of the source being compiled. A symbol defined later shadows an earlier one of the same
    name. Symbols from headers stay for the whole run; the ones from a source are dropped before
    the next source is compiled. A header symbol that was declared under a "// @scd <group>" tag
    also belongs to that group, which is how the decompiler finds the name of a value.
*/

typedef struct
{
    char name[48];
    long val;
    int grp;
} Sym;

#define SYM_HASH    65536

static Sym* g_sym;
static int g_nsym;
static int g_capsym;
static int g_nsym_builtin;
static int g_symhash[SYM_HASH];

static unsigned sym_hash(const char* s)
{
    unsigned h = 5381;
    while (*s)
    {
        h = h * 33 + (UCHAR)*s++;
    }
    return h & (SYM_HASH - 1);
}

/* The table is an open-addressing set of symbol indexes; the latest definition of a name wins. */
static void sym_index(int i)
{
    unsigned h = sym_hash(g_sym[i].name);
    while (g_symhash[h] && strcmp(g_sym[g_symhash[h] - 1].name, g_sym[i].name))
    {
        h = (h + 1) & (SYM_HASH - 1);
    }
    g_symhash[h] = i + 1;
}

static void sym_rehash(void)
{
    int i;
    memset(g_symhash, 0, sizeof(g_symhash));
    for (i = 0; i < g_nsym; i++)
    {
        sym_index(i);
    }
}

static int sym_add(const char* name, long val, int grp)
{
    if (strlen(name) >= sizeof(g_sym[0].name))
    {
        return -1;
    }
    if (g_nsym >= SYM_HASH / 2)
    {
        sink_warn("", 0, "too many symbols, '%s' skipped", name);
        return -1;
    }
    if (g_nsym >= g_capsym)
    {
        g_capsym = g_capsym ? g_capsym * 2 : 256;
        g_sym = (Sym*)xrealloc(g_sym, (size_t)g_capsym * sizeof(Sym));
    }
    strcpy(g_sym[g_nsym].name, name);
    g_sym[g_nsym].val = val;
    g_sym[g_nsym].grp = grp;
    sym_index(g_nsym);
    g_nsym++;
    return g_nsym - 1;
}

/* Drops the symbols of the previous source; the symbols of the headers stay. */
static void sym_reset(void)
{
    if (g_nsym != g_nsym_builtin)
    {
        g_nsym = g_nsym_builtin;
        sym_rehash();
    }
}

static int sym_lookup(const char* name)
{
    unsigned h = sym_hash(name);
    while (g_symhash[h])
    {
        if (!strcmp(g_sym[g_symhash[h] - 1].name, name))
        {
            return g_symhash[h] - 1;
        }
        h = (h + 1) & (SYM_HASH - 1);
    }
    return -1;
}

static int sym_find(const char* name, long* val)
{
    int i = sym_lookup(name);
    if (i < 0)
    {
        return 0;
    }
    *val = g_sym[i].val;
    return 1;
}


/*
    Script function names. sce_init -> init block 0, sce_init_NN -> init block NN,
    sce_event_NN -> event block NN. Returns the block (0 init, 1 event) or -1; in RE1 games
    (blocks init / main) sce_event_NN is event script NN (2).
*/
static int script_name(const char* s, int* idx)
{
    char* end;
    int b;
    if (strncmp(s, "sce_", 4))
    {
        return -1;
    }
    for (b = 0; b < 2; b++)
    {
        size_t k = strlen(g_game->blk[b]);
        if (!strncmp(s + 4, g_game->blk[b], k))
        {
            if (b == 0 && s[4 + k] == 0)
            {
                *idx = 0;
                return 0;
            }
            if (s[4 + k] == '_' && isdigit((UCHAR)s[5 + k]))
            {
                *idx = (int)strtol(s + 5 + k, &end, 10);
                return *end ? -1 : b;
            }
        }
    }
    if (g_game->slot_ev && !strncmp(s + 4, "event_", 6) && isdigit((UCHAR)s[10]))
    {
        *idx = (int)strtol(s + 10, &end, 10);
        return *end ? -1 : 2;
    }
    return -1;
}

/* --------------------------------------------------------------------- lexer */

enum
{
    T_EOF,
    T_ID,
    T_NUM,
    T_P,
    T_DEFINE,
    T_EOL,
    T_PRAGMA
};

/* A token. line and col (1-based) are where it starts in the source text, len its length there. */
typedef struct
{
    int kind;
    long val;
    int line;
    int col;
    int len;
    char s[72];
} Tok;

typedef struct Cc Cc;

typedef struct
{
    Tok* t;
    int n;
    int cap;
    int pos;
    int depth;
    const char* file;
    Cc* cc;
} Ps;

static void tok_add(Ps* p, int kind, long val, int line, int col, const char* s, int slen)
{
    Tok* t;
    if (p->n >= p->cap)
    {
        p->cap = p->cap ? p->cap * 2 : 1024;
        p->t = (Tok*)xrealloc(p->t, (size_t)p->cap * sizeof(Tok));
    }
    t = &p->t[p->n++];
    t->kind = kind;
    t->val = val;
    t->line = line;
    t->col = col;
    t->len = slen;
    if (slen > (int)sizeof(t->s) - 1)
    {
        slen = (int)sizeof(t->s) - 1;
    }
    memcpy(t->s, s, (size_t)slen);
    t->s[slen] = 0;
}

/* An error at the current token; the end of the token before it is kept as the hint of a missing token. */
static int perr(Ps* p, const char* fmt, ...)
{
    char msg[400];
    va_list ap;
    int at = p->pos < p->n ? p->pos : p->n - 1;
    const Tok* t = &p->t[at];
    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);
    err_at(p->file, t->line, t->col, t->len, "%s", msg);
    if (at > 0 && p->t[at - 1].kind != T_EOL && p->t[at - 1].kind != T_PRAGMA)
    {
        g_e.hint_line = p->t[at - 1].line;
        g_e.hint_col = p->t[at - 1].col + p->t[at - 1].len;
    }
    return -1;
}

/* An error at a given token of the stream, not the current one. */
static int perr_tok(Ps* p, const Tok* t, const char* fmt, ...)
{
    char msg[400];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);
    return err_at(p->file, t->line, t->col, t->len, "%s", msg);
}

static void lex_abort(Ps* p)
{
    free(p->t);
    p->t = NULL;
    p->n = 0;
    p->cap = 0;
}

/*
    Splits source text into tokens. Comments and preprocessor lines other than #define and #pragma are
    dropped. line and col0 are the position of the first character of src; the body of a #define is
    lexed by a nested call that starts at the column of the body.
*/
static int lex_text(const char* src, Ps* p, int line, int col0, const char* file)
{
    const char* c = src;
    const char* ls = src;
    int bol = 1;
    memset(p, 0, sizeof(*p));
    p->file = file;
    while (*c)
    {
        if (*c == '\n')
        {
            line++;
            bol = 1;
            c++;
            ls = c;
            col0 = 1;
            continue;
        }
        if (*c == ' ' || *c == '\t' || *c == '\r')
        {
            c++;
            continue;
        }
        if (c[0] == '/' && c[1] == '/')
        {
            while (*c && *c != '\n')
            {
                c++;
            }
            continue;
        }
        if (c[0] == '/' && c[1] == '*')
        {
            int cl = line;
            int cc = col0 + (int)(c - ls);
            c += 2;
            while (*c && !(c[0] == '*' && c[1] == '/'))
            {
                if (*c == '\n')
                {
                    line++;
                    ls = c + 1;
                    col0 = 1;
                }
                c++;
            }
            if (!*c)
            {
                err_at(file, cl, cc, 2, "unterminated comment");
                lex_abort(p);
                return -1;
            }
            c += 2;
            continue;
        }
        if (*c == '#' && bol)
        {
            const char* e = c + 1;
            int hcol = col0 + (int)(c - ls);
            while (*e == ' ' || *e == '\t')
            {
                e++;
            }
            if (!strncmp(e, "define", 6) && (e[6] == ' ' || e[6] == '\t'))
            {
                tok_add(p, T_DEFINE, 0, line, hcol, "#define", 7);
                c = e + 6;
                bol = 0;
                /* the rest of the line is lexed normally and closed by T_EOL below */
                {
                    const char* le = c;
                    while (*le && *le != '\n')
                    {
                        le++;
                    }
                    /* lex the define body in a nested call into the same stream */
                    {
                        char* body = (char*)xrealloc(NULL, (size_t)(le - c) + 1);
                        Ps sub;
                        int i;
                        memcpy(body, c, (size_t)(le - c));
                        body[le - c] = 0;
                        if (lex_text(body, &sub, line, col0 + (int)(c - ls), file) < 0)
                        {
                            free(body);
                            lex_abort(p);
                            return -1;
                        }
                        for (i = 0; i < sub.n - 1; i++)
                        {
                            tok_add(p, sub.t[i].kind, sub.t[i].val, line, sub.t[i].col, sub.t[i].s, sub.t[i].len);
                        }
                        free(sub.t);
                        free(body);
                    }
                    tok_add(p, T_EOL, 0, line, col0 + (int)(le - ls), "", 0);
                    c = le;
                }
                continue;
            }
            if (!strncmp(e, "pragma", 6))
            {
                const char* le = e;
                while (*le && *le != '\n')
                {
                    le++;
                }
                tok_add(p, T_PRAGMA, 0, line, hcol, e + 6, (int)(le - e - 6));
                c = le;
                continue;
            }
            while (*c && *c != '\n')
            {
                c++;
            }
            continue;
        }
        bol = 0;
        if (isalpha((UCHAR)*c) || *c == '_')
        {
            const char* s = c;
            int scol = col0 + (int)(c - ls);
            while (isalnum((UCHAR)*c) || *c == '_')
            {
                c++;
            }
            if ((int)(c - s) > (int)sizeof(((Tok*)0)->s) - 1)
            {
                err_at(file, line, scol, (int)(c - s), "identifier '%.*s...' is too long", 16, s);
                lex_abort(p);
                return -1;
            }
            tok_add(p, T_ID, 0, line, scol, s, (int)(c - s));
            continue;
        }
        if (isdigit((UCHAR)*c))
        {
            char* end;
            unsigned long long v64 = strtoull(c, &end, 0);
            long v = (long)(unsigned long)v64;
            const char* s = c;
            int scol = col0 + (int)(c - ls);
            if (c[0] == '0' && (c[1] == 'x' || c[1] == 'X') && !isxdigit((UCHAR)c[2]))
            {
                /* strtoull stops before the x (or, in some libraries, makes no progress at all) */
                err_at(file, line, scol, 2, "'%.2s' must be followed by hexadecimal digits", c);
                lex_abort(p);
                return -1;
            }
            if (end <= c)
            {
                err_at(file, line, scol, 1, "invalid number");
                lex_abort(p);
                return -1;
            }
            if (c[0] == '0' && isdigit((UCHAR)c[1]) && isdigit((UCHAR)*end))
            {
                const char* e = end;
                while (isdigit((UCHAR)*e))
                {
                    e++;
                }
                err_at(file, line, scol, (int)(e - c), "'%.*s' is not a valid octal number: a number with a leading 0 is octal, so 8 and 9 are not digits", (int)(e - c), c);
                lex_abort(p);
                return -1;
            }
            if (v64 > 0xFFFFFFFFULL)
            {
                err_at(file, line, scol, (int)(end - c), "number '%.*s' does not fit in 32 bits", (int)(end - c), c);
                lex_abort(p);
                return -1;
            }
            c = end;
            while (*c == 'u' || *c == 'U' || *c == 'l' || *c == 'L')
            {
                c++;
            }
            tok_add(p, T_NUM, v, line, scol, s, (int)(c - s));
            continue;
        }
        if (*c == '\'' && c[1] && c[2] == '\'')
        {
            tok_add(p, T_NUM, (UCHAR)c[1], line, col0 + (int)(c - ls), c, 3);
            c += 3;
            continue;
        }
        {
            static const char* const two[] = {"<<", ">>", "&&", "||", "==", "!=", "<=", ">=", "++", "--"};
            size_t k;
            int done = 0;
            for (k = 0; k < sizeof(two) / sizeof(two[0]); k++)
            {
                if (c[0] == two[k][0] && c[1] == two[k][1])
                {
                    tok_add(p, T_P, 0, line, col0 + (int)(c - ls), c, 2);
                    c += 2;
                    done = 1;
                    break;
                }
            }
            if (done)
            {
                continue;
            }
        }
        if (strchr("(){}[];,:+-*/%&|^~!<>=.", *c))
        {
            tok_add(p, T_P, 0, line, col0 + (int)(c - ls), c, 1);
            c++;
            continue;
        }
        if (isprint((UCHAR)*c))
        {
            err_at(file, line, col0 + (int)(c - ls), 1, "unexpected character '%c'", *c);
        }
        else
        {
            err_at(file, line, col0 + (int)(c - ls), 1, "unexpected character 0x%02X", (UCHAR)*c);
        }
        lex_abort(p);
        return -1;
    }
    tok_add(p, T_EOF, 0, line, col0 + (int)(c - ls), "", 0);
    return 0;
}

static int lex(const char* src, Ps* p, const char* file)
{
    return lex_text(src, p, 1, 1, file);
}

#define CUR(p)      ((p)->t[(p)->pos])

static int is_p(const Ps* p, const char* s)
{
    return CUR(p).kind == T_P && !strcmp(CUR(p).s, s);
}

static int is_id(const Ps* p, const char* s)
{
    return CUR(p).kind == T_ID && !strcmp(CUR(p).s, s);
}

static int expect_p(Ps* p, const char* s)
{
    if (!is_p(p, s))
    {
        return perr(p, "expected '%s' but found '%s'", s, CUR(p).kind == T_EOF ? "end of file" : CUR(p).s);
    }
    p->pos++;
    return 0;
}

/* ------------------------------------------------------- flag bit conversion */

/*
    Ck, Set and the SCE_FLAG_CHG area count the bits of a flag word from the most significant
    end: index n selects the mask 0x80000000 >> n. The names of FLAG.H are masks, so a script
    writes BIT(mask) to get the index, and BIT is the same conversion as these two functions.
*/

/* The index of a mask that has exactly one of its 32 bits set; -1 for any other value. */
int scd_bit_of_mask(unsigned long mask)
{
    UINT u = (UINT)(mask & 0xFFFFFFFFUL);
    int n;
    if (u == 0 || (u & (u - 1)))
    {
        return -1;
    }
    for (n = 0; !(u & 0x80000000U); n++)
    {
        u <<= 1;
    }
    return n;
}

/* The mask of bit index 0..31; 0 for an index of another word. */
unsigned long scd_mask_of_bit(int bit)
{
    return bit >= 0 && bit < 32 ? (unsigned long)(0x80000000U >> bit) : 0UL;
}

/* ------------------------------------------------------- constant expressions */

static int ex_bin(Ps* p, int minprec, long* out);
static int ex_unary_(Ps* p, long* out);

static int ex_unary(Ps* p, long* out)
{
    int rc;
    if (p->depth >= MAX_DEPTH)
    {
        return perr(p, "expression nested too deeply");
    }
    p->depth++;
    rc = ex_unary_(p, out);
    p->depth--;
    return rc;
}

static int ex_unary_(Ps* p, long* out)
{
    Tok* t = &CUR(p);
    if (t->kind == T_NUM)
    {
        *out = t->val;
        p->pos++;
        return 0;
    }
    if (t->kind == T_ID && !strcmp(t->s, "BIT") && p->pos + 1 < p->n && p->t[p->pos + 1].kind == T_P && !strcmp(p->t[p->pos + 1].s, "("))
    {
        long mask;
        int bit;
        p->pos += 2;
        if (ex_bin(p, 1, &mask) < 0 || expect_p(p, ")") < 0)
        {
            return -1;
        }
        bit = scd_bit_of_mask((unsigned long)mask);
        if (bit < 0)
        {
            return perr(p, "BIT() needs a mask with exactly one bit set, not 0x%lX", (unsigned long)mask & 0xFFFFFFFFUL);
        }
        *out = bit;
        return 0;
    }
    if (t->kind == T_ID)
    {
        int idx;
        if (sym_find(t->s, out))
        {
            p->pos++;
            return 0;
        }
        if (script_name(t->s, &idx) >= 0)
        {
            *out = idx;
            p->pos++;
            return 0;
        }
        return perr(p, "unknown name '%s'", t->s);
    }
    if (t->kind == T_P)
    {
        if (!strcmp(t->s, "("))
        {
            p->pos++;
            if (ex_bin(p, 1, out) < 0)
            {
                return -1;
            }
            return expect_p(p, ")");
        }
        if (!strcmp(t->s, "-") || !strcmp(t->s, "+") || !strcmp(t->s, "~") || !strcmp(t->s, "!"))
        {
            char c = t->s[0];
            p->pos++;
            if (ex_unary(p, out) < 0)
            {
                return -1;
            }
            *out = c == '-' ? (long)(0UL - (unsigned long)*out) : c == '~' ? ~*out : c == '!' ? !*out : *out;
            return 0;
        }
    }
    return perr(p, "expected a value but found '%s'", t->kind == T_EOF ? "end of file" : t->s);
}

static int bin_prec(const Tok* t)
{
    if (t->kind != T_P)
    {
        return 0;
    }
    if (!strcmp(t->s, "|"))
    {
        return 1;
    }
    if (!strcmp(t->s, "^"))
    {
        return 2;
    }
    if (!strcmp(t->s, "&"))
    {
        return 3;
    }
    if (!strcmp(t->s, "<<") || !strcmp(t->s, ">>"))
    {
        return 4;
    }
    if (!strcmp(t->s, "+") || !strcmp(t->s, "-"))
    {
        return 5;
    }
    if (!strcmp(t->s, "*") || !strcmp(t->s, "/") || !strcmp(t->s, "%"))
    {
        return 6;
    }
    return 0;
}

static int ex_bin(Ps* p, int minprec, long* out)
{
    long lhs;
    if (ex_unary(p, &lhs) < 0)
    {
        return -1;
    }
    for (;;)
    {
        int prec = bin_prec(&CUR(p));
        char op0;
        char op1;
        long rhs;
        if (prec == 0 || prec < minprec)
        {
            break;
        }
        op0 = CUR(p).s[0];
        op1 = CUR(p).s[1];
        p->pos++;
        if (ex_bin(p, prec + 1, &rhs) < 0)
        {
            return -1;
        }
        switch (op0)
        {
        case '|': lhs |= rhs; break;
        case '^': lhs ^= rhs; break;
        case '&': lhs &= rhs; break;
        case '<':
        case '>':
            if (rhs < 0 || rhs > 31)
            {
                return perr(p, "shift count %ld is out of range", rhs);
            }
            lhs = op0 == '<' ? (long)((unsigned long)lhs << rhs) : lhs >> rhs;
            break;
        case '+': lhs = (long)((unsigned long)lhs + (unsigned long)rhs); break;
        case '-': lhs = (long)((unsigned long)lhs - (unsigned long)rhs); break;
        case '*': lhs = (long)((unsigned long)lhs * (unsigned long)rhs); break;
        case '/':
        case '%':
            if (rhs == 0)
            {
                return perr(p, "division by zero");
            }
            if (rhs == -1)
            {
                lhs = op0 == '/' ? (long)(0UL - (unsigned long)lhs) : 0;
            }
            else
            {
                lhs = op0 == '/' ? lhs / rhs : lhs % rhs;
            }
            break;
        default:
            (void)op1;
            break;
        }
    }
    *out = lhs;
    return 0;
}

static int ex_const(Ps* p, long* out)
{
    return ex_bin(p, 1, out);
}

/* ------------------------------------------------------------ constant headers */

/*
    The named constants come from the headers a script includes. Reading a header means: follow
    "#include" lines, take every object-like "#define NAME <constant expression>" as a symbol
    (anything else, such as a function-like macro or a cast, is skipped), and honour the
    "// @scd <group> <enum|flags>" tag lines that put the defines below them in a group. Include
    guards and #if lines are ignored, so every define of a header is seen once (when a name is
    defined in both branches of a conditional, the later define wins). A header is identified by
    its base name, so two headers of the same name in different directories count as one. "//" and
    "/*" inside string or character literals are not recognised; the headers contain none.

    A header is found in the directory of the including file (for the source being compiled or
    decompiled, the directory of that file), then in each -I directory, then in the default
    directory ..\Bio2\prog\def next to the directory of scd.exe.
*/

typedef struct
{
    char name[28];
    int flags;
    int* mem;
    int n;
    int cap;
} Group;

#define MAX_GROUP   64
#define MAX_INC     SCD_MAX_INC
#define MAX_LOADED  64
#define MAX_PATH_S  600

typedef struct
{
    char path[MAX_PATH_S];
    long long mtime;
} HFile;

static Group g_grp[MAX_GROUP];
static int g_ngrp;
static char g_incdir[MAX_INC][MAX_PATH_S];
static int g_ninc;
static char g_defdir[MAX_PATH_S];
static char g_loaded[MAX_LOADED][64];
static HFile g_hfile[MAX_LOADED];
static int g_nloaded;
static char g_oppath[MAX_PATH_S];
static int g_opchecked;
static int g_finished = -1; /* g_nloaded at the last finish_headers, -1 before the first */
static int g_hdr_gen;       /* changes whenever the header symbols change */

static int group_find(const char* name)
{
    int i;
    for (i = 0; i < g_ngrp; i++)
    {
        if (!strcmp(g_grp[i].name, name))
        {
            return i;
        }
    }
    return -1;
}

static int group_get(const char* name, int flags)
{
    int g = group_find(name);
    if (g >= 0)
    {
        return g;
    }
    if (g_ngrp >= MAX_GROUP)
    {
        sink_warn("", 0, "too many constant groups, '%s' ignored", name);
        return -1;
    }
    memset(&g_grp[g_ngrp], 0, sizeof(Group));
    strncpy(g_grp[g_ngrp].name, name, sizeof(g_grp[0].name) - 1);
    g_grp[g_ngrp].flags = flags;
    return g_ngrp++;
}

static void group_add(int g, int sym)
{
    Group* gp = &g_grp[g];
    if (gp->n >= gp->cap)
    {
        gp->cap = gp->cap ? gp->cap * 2 : 16;
        gp->mem = (int*)xrealloc(gp->mem, (size_t)gp->cap * sizeof(int));
    }
    gp->mem[gp->n++] = sym;
}

/* A logical line of a header with its comments removed, and the text of a "@scd" tag line. */
typedef struct
{
    char* text;
    char* tag;
    int line;
} HLine;

static char* dup_str(const char* s, size_t n)
{
    char* p = (char*)xrealloc(NULL, n + 1);
    memcpy(p, s, n);
    p[n] = 0;
    return p;
}

static HLine* read_hlines(const char* path, int* count)
{
    long len;
    UCHAR* txt = read_file_all(path, &len);
    HLine* out = NULL;
    int n = 0;
    int cap = 0;
    int in_block = 0;
    Buf cur;
    long pos = 0;
    int cont = 0;
    char* tag = NULL;
    int lineno = 0;
    int startline = 1;
    if (!txt)
    {
        return NULL;
    }
    memset(&cur, 0, sizeof(cur));
    while (pos < len)
    {
        long e = pos;
        long i;
        const char* ln;
        int lnlen;
        lineno++;
        if (!cont)
        {
            startline = lineno;
        }
        while (e < len && txt[e] != '\n')
        {
            e++;
        }
        ln = (const char*)txt + pos;
        lnlen = (int)(e - pos);
        while (lnlen > 0 && ln[lnlen - 1] == '\r')
        {
            lnlen--;
        }
        pos = e + 1;
        if (!in_block && !cont)
        {
            const char* t = ln;
            while (t < ln + lnlen && (*t == ' ' || *t == '\t'))
            {
                t++;
            }
            if (t + 1 < ln + lnlen && t[0] == '/' && t[1] == '/')
            {
                t += 2;
                while (t < ln + lnlen && (*t == ' ' || *t == '\t'))
                {
                    t++;
                }
                if (ln + lnlen - t >= 5 && !strncmp(t, "@scd ", 5))
                {
                    tag = dup_str(t + 5, (size_t)(ln + lnlen - t - 5));
                }
            }
        }
        for (i = 0; i < lnlen; i++)
        {
            if (in_block)
            {
                if (ln[i] == '*' && i + 1 < lnlen && ln[i + 1] == '/')
                {
                    in_block = 0;
                    i++;
                }
                continue;
            }
            if (ln[i] == '/' && i + 1 < lnlen && ln[i + 1] == '*')
            {
                in_block = 1;
                i++;
                continue;
            }
            if (ln[i] == '/' && i + 1 < lnlen && ln[i + 1] == '/')
            {
                break;
            }
            buf_u8(&cur, (UCHAR)ln[i]);
        }
        if (in_block && cur.n == 0 && !cont)
        {
            continue;
        }
        /* a trailing backslash joins the next line */
        while (cur.n > 0 && (cur.p[cur.n - 1] == ' ' || cur.p[cur.n - 1] == '\t'))
        {
            cur.n--;
        }
        if (!in_block && cur.n > 0 && cur.p[cur.n - 1] == '\\')
        {
            cur.n--;
            cont = 1;
            continue;
        }
        if (in_block)
        {
            continue;
        }
        cont = 0;
        {
            long a = 0;
            while (a < cur.n && (cur.p[a] == ' ' || cur.p[a] == '\t'))
            {
                a++;
            }
            if (n >= cap)
            {
                cap = cap ? cap * 2 : 256;
                out = (HLine*)xrealloc(out, (size_t)cap * sizeof(HLine));
            }
            out[n].text = dup_str((const char*)cur.p + a, (size_t)(cur.n - a));
            out[n].tag = tag;
            out[n].line = startline;
            n++;
            tag = NULL;
            cur.n = 0;
        }
    }
    buf_free(&cur);
    free(txt);
    *count = n;
    return out;
}

static void free_hlines(HLine* h, int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        free(h[i].text);
        free(h[i].tag);
    }
    free(h);
}

static const char* base_name(const char* path);

static void dir_of(const char* path, char* out, size_t cap)
{
    const char* b = base_name(path);
    size_t n = (size_t)(b - path);
    if (n >= cap)
    {
        n = cap - 1;
    }
    memcpy(out, path, n);
    out[n] = 0;
    if (n > 0 && (out[n - 1] == '\\' || out[n - 1] == '/'))
    {
        out[n - 1] = 0;
    }
}

static int file_exists(const char* path)
{
    FILE* f = fopen(path, "rb");
    if (f)
    {
        fclose(f);
        return 1;
    }
    return 0;
}

static long long file_mtime(const char* path)
{
    struct stat st;
    return stat(path, &st) == 0 ? (long long)st.st_mtime : 0;
}

/*
    Headers scd.exe carries itself, used when no file of that name is found: the RE1 scripts include SCD_RE1.H,
    which then works without a header folder. The path of a built-in header is "<builtin>\\NAME".
*/
/* BEGIN generated from Bio2/prog/def/SCD_RE1.H */
static const char kBuiltinScdRe1[] =
    "/*\n"
    " *  Resident Evil (1996) room scripts: named operand values for tools\\scd.exe\n"
    " *\n"
    " *  Included by every decompiled RE1 script (\"#pragma scd game re1\", re1pc, re1sat, re1nds, re1oct ...).\n"
    " *  The decompiler writes these names for the operands bound to their group (scd_core.c, re1_use); a number\n"
    " *  is always valid in their place. scd.exe has a copy of this file built in for when it is not found.\n"
    " *  The values follow the handlers of the RE1 interpreter (re1-clean: scd.c, sce_at.c, re1_flags.h).\n"
    " */\n"
    "\n"
    "#ifndef SCD_RE1_H\n"
    "#define SCD_RE1_H\n"
    "\n"
    "/* Ck / Set: the flag bank (high byte of the first halfword). */\n"
    "// @scd FLG_BANK enum\n"
    "#define FLG_SCENARIO        0   /* scenario flags */\n"
    "#define FLG_SCENARIO2       1   /* scenario flags, second set */\n"
    "#define FLG_LOCK            2   /* door locks */\n"
    "#define FLG_ENEMY           3   /* enemies killed */\n"
    "#define FLG_SYSTEM          4   /* g_SysFlags */\n"
    "#define FLG_GAME            5   /* g_GameStateFlags */\n"
    "#define FLG_UPDATE          6   /* g_UpdateFlags */\n"
    "#define FLG_ROOM_ITEM       7   /* items still in their room */\n"
    "#define FLG_ROOM            8   /* room flags */\n"
    "#define FLG_ITEM_USE        9   /* item use */\n"
    "#define FLG_PLAYER_BUSY     10  /* Ck only: the player is busy (hit state bit 7); no bank */\n"
    "\n"
    "/* Set: what is done to the bit; Sce_espr_control: what is done to the effects' draw flags. */\n"
    "// @scd SET_OP enum\n"
    "#define SET_ON              0\n"
    "#define SET_OFF             1\n"
    "#define SET_TOGGLE          2\n"
    "\n"
    "/* Byte_ck, Cmp, Item_count_ck, Obj_field_ck (and the DS Sce_work_ck): current value <op> operand. */\n"
    "// @scd CMP enum\n"
    "#define CMP_EQ              0\n"
    "#define CMP_GT              1\n"
    "#define CMP_GE              2\n"
    "#define CMP_LT              3\n"
    "#define CMP_LE              4\n"
    "#define CMP_NE              5\n"
    "#define CMP_AND             6   /* DS Sce_work_ck only: (current & operand) != 0 */\n"
    "\n"
    "/* Sce_key_ck: game action bits of g_PadHeld (re1_flags.h). */\n"
    "// @scd PAD flags\n"
    "#define PAD_FORWARD         0x1\n"
    "#define PAD_RIGHT           0x2\n"
    "#define PAD_BACK            0x4\n"
    "#define PAD_LEFT            0x8\n"
    "#define PAD_AIM_UP          0x10\n"
    "#define PAD_AIM_DOWN        0x20\n"
    "#define PAD_FIRE            0x40\n"
    "#define PAD_ACTION          0x80\n"
    "#define PAD_AIM             0x100\n"
    "#define PAD_RUN             0x200\n"
    "#define PAD_CONFIRM         0x4000\n"
    "#define PAD_CANCEL          0x8000\n"
    "\n"
    "/* Aot_set, Aot_reset, Aot_arm, Aot_on, Sce_Item_get: the area handler (Sce_at_jump_tbl index). */\n"
    "// @scd AOT_TYPE enum\n"
    "#define AOT_NONE            0\n"
    "#define AOT_DOOR            1   /* Sce_Door */\n"
    "#define AOT_MESSAGE         2   /* Sce_Message */\n"
    "#define AOT_KEY             3   /* include_key: needs the equipped item */\n"
    "#define AOT_ITEM            4   /* Sce_Item */\n"
    "#define AOT_STAIRS_X        5   /* staircase along x */\n"
    "#define AOT_STAIRS_Z        6   /* staircase along z */\n"
    "#define AOT_FLAG_CHG        7   /* Sce_Flg_chg */\n"
    "#define AOT_ITEMBOX         8   /* Sce_Itembox */\n"
    "#define AOT_EVENT           9   /* Sce_Event: starts an event script */\n"
    "#define AOT_NORMAL          10  /* Sce_Normal */\n"
    "#define AOT_WATER           11  /* Sce_Water */\n"
    "#define AOT_LADDER          12  /* set_ladder_zone */\n"
    "#define AOT_ROOM_FLAG       13  /* set_room_event_flag */\n"
    "#define AOT_DRAWER          14  /* Sce_Hikidashi */\n"
    "#define AOT_KEY_PICKUP      15  /* pickup_key_event */\n"
    "#define AOT_SAVE            16  /* Sce_Save: typewriter */\n"
    "#define AOT_SLOPE           17  /* slope_height_update */\n"
    "\n"
    "/* Sce_fade_set: the colour channels the fade keeps. */\n"
    "// @scd FADE_MASK flags\n"
    "#define FADE_B              0x1\n"
    "#define FADE_G              0x2\n"
    "#define FADE_R              0x4\n"
    "\n"
    "/* Mirror_set: g_GameStateFlags bits 0-1. */\n"
    "// @scd MIRROR flags\n"
    "#define MIRROR_ON           0x1\n"
    "#define MIRROR_AXIS         0x2\n"
    "\n"
    "/* Se_on: where the sound plays. */\n"
    "// @scd SE_WHERE enum\n"
    "#define SE_AT_XZ            0   /* at the x / z operands */\n"
    "#define SE_AT_PLAYER        1\n"
    "#define SE_AT_ENEMY         2   /* at the enemy of the slot operand */\n"
    "#define SE_NO_POSITION      3\n"
    "\n"
    "/* Player_dist_ck: what the distance is measured to. */\n"
    "// @scd DIST_TARGET enum\n"
    "#define DIST_ENEMY          0\n"
    "#define DIST_OBJECT         1\n"
    "#define DIST_ITEM_MODEL     2\n"
    "\n"
    "/* Obj_flag_set: which model table. */\n"
    "// @scd MODEL_TABLE enum\n"
    "#define MODEL_OBJECT        0\n"
    "#define MODEL_ITEM          1\n"
    "\n"
    "/* Item_record_transfer: the direction. */\n"
    "// @scd ITEM_XFER enum\n"
    "#define XFER_TO_BYTE        0   /* record count -> state byte */\n"
    "#define XFER_TO_RECORD      1   /* state byte -> record */\n"
    "#define XFER_FROM_INVENTORY 2   /* inventory -> both */\n"
    "\n"
    "/* Cut_auto: the camera lock. */\n"
    "// @scd ONOFF enum\n"
    "#define OFF                 0\n"
    "#define ON                  1\n"
    "\n"
    "/* Item ids (Used_item_ck, Picked_item_ck, Keep_Item_ck, Equipped_item_ck, Item_count_ck, Sce_Item_lost,\n"
    "   Item_aot_set, the key of Door_aot_set). 0x01..0x31 and 0x3E..0x4B are the canonical names of re1-clean\n"
    "   src-pc/include/re1_flags.h; the keys 0x32..0x3D and the files are named after the item name table of the\n"
    "   PlayStation releases (the game shows g_ItemNames[id - 1]). */\n"
    "// @scd ITEM enum\n"
    "#define ITEM_NONE                  0x00\n"
    "#define ITEM_COMBAT_KNIFE          0x01\n"
    "#define ITEM_BERETTA               0x02\n"
    "#define ITEM_SHOTGUN               0x03\n"
    "#define ITEM_DUMDUM_COLT           0x04\n"
    "#define ITEM_COLT_PYTHON           0x05\n"
    "#define ITEM_FLAMETHROWER          0x06\n"
    "#define ITEM_BAZOOKA_ACID          0x07\n"
    "#define ITEM_BAZOOKA_EXPLOSIVE     0x08\n"
    "#define ITEM_BAZOOKA_FLAME         0x09\n"
    "#define ITEM_ROCKET_LAUNCHER       0x0A\n"
    "#define ITEM_CLIP                  0x0B\n"
    "#define ITEM_SHELLS                0x0C\n"
    "#define ITEM_DUMDUM_ROUNDS         0x0D\n"
    "#define ITEM_MAGNUM_ROUNDS         0x0E\n"
    "#define ITEM_FLAMETHROWER_FUEL     0x0F\n"
    "#define ITEM_EXPLOSIVE_ROUNDS      0x10\n"
    "#define ITEM_ACID_ROUNDS           0x11\n"
    "#define ITEM_FLAME_ROUNDS          0x12\n"
    "#define ITEM_EMPTY_BOTTLE          0x13\n"
    "#define ITEM_WATER                 0x14\n"
    "#define ITEM_UMB_NO_2              0x15\n"
    "#define ITEM_UMB_NO_4              0x16\n"
    "#define ITEM_UMB_NO_7              0x17\n"
    "#define ITEM_UMB_NO_13             0x18\n"
    "#define ITEM_YELLOW_6              0x19\n"
    "#define ITEM_NP_003                0x1A\n"
    "#define ITEM_VJOLT                 0x1B\n"
    "#define ITEM_BROKEN_SHOTGUN        0x1C\n"
    "#define ITEM_SQUARE_CRANK          0x1D\n"
    "#define ITEM_HEX_CRANK             0x1E\n"
    "#define ITEM_WOOD_EMBLEM           0x1F\n"
    "#define ITEM_GOLD_EMBLEM           0x20\n"
    "#define ITEM_BLUE_JEWEL            0x21\n"
    "#define ITEM_RED_JEWEL             0x22\n"
    "#define ITEM_MUSIC_NOTES           0x23\n"
    "#define ITEM_WOLF_MEDAL            0x24\n"
    "#define ITEM_EAGLE_MEDAL           0x25\n"
    "#define ITEM_CHEMICAL              0x26\n"
    "#define ITEM_BATTERY               0x27\n"
    "#define ITEM_MO_DISK               0x28\n"
    "#define ITEM_WIND_CREST            0x29\n"
    "#define ITEM_FLARE                 0x2A\n"
    "#define ITEM_SLIDES                0x2B\n"
    "#define ITEM_MOON_CREST            0x2C\n"
    "#define ITEM_STAR_CREST            0x2D\n"
    "#define ITEM_SUN_CREST             0x2E\n"
    "#define ITEM_INK_RIBBON            0x2F\n"
    "#define ITEM_LIGHTER               0x30\n"
    "#define ITEM_LOCKPICK              0x31\n"
    "#define ITEM_SWORD_KEY             0x33    /* SWORD KEY */\n"
    "#define ITEM_ARMOR_KEY             0x34    /* ARMOR KEY */\n"
    "#define ITEM_SHIELD_KEY            0x35    /* SHIELD KEY */\n"
    "#define ITEM_HELMET_KEY            0x36    /* HELMET KEY */\n"
    "#define ITEM_MASTER_KEY            0x37    /* MASTER KEY */\n"
    "#define ITEM_CLOSET_KEY            0x38    /* CLOSET KEY */\n"
    "#define ITEM_002_KEY               0x39    /* 002 KEY */\n"
    "#define ITEM_003_KEY               0x3A    /* 003 KEY */\n"
    "#define ITEM_C_ROOM_KEY            0x3B    /* C. ROOM KEY */\n"
    "#define ITEM_P_ROOM_KEY            0x3C    /* P. ROOM KEY */\n"
    "#define ITEM_DESK_KEY              0x3D    /* DESK KEY */\n"
    "#define ITEM_RED_BOOK              0x3E\n"
    "#define ITEM_DOOM_BOOK_A           0x3F\n"
    "#define ITEM_DOOM_BOOK_B           0x40\n"
    "#define ITEM_FIRST_AID_SPRAY       0x41\n"
    "#define ITEM_SERUM                 0x42\n"
    "#define ITEM_RED_HERB              0x43\n"
    "#define ITEM_GREEN_HERB            0x44\n"
    "#define ITEM_BLUE_HERB             0x45\n"
    "#define ITEM_MIXED_HERB_RG         0x46\n"
    "#define ITEM_MIXED_HERB_GG         0x47\n"
    "#define ITEM_MIXED_HERB_GB         0x48\n"
    "#define ITEM_MIXED_HERB_RGB        0x49\n"
    "#define ITEM_MIXED_HERB_GGG        0x4A\n"
    "#define ITEM_MIXED_HERB_GGB        0x4B\n"
    "#define ITEM_COM_RADIO             0x4D    /* COM. RADIO */\n"
    "#define ITEM_RESEARCHERS_WILL      0x5F    /* RESEARCHER'S WILL */\n"
    "#define ITEM_RESEARCHERS_WILL_2    0x60    /* RESEARCHER'S WILL */\n"
    "#define ITEM_KEEPERS_DIARY         0x61    /* KEEPER'S DIARY */\n"
    "#define ITEM_ORDERS                0x62    /* ORDERS */\n"
    "#define ITEM_PASS_NUMBER           0x63    /* PASS NUMBER */\n"
    "#define ITEM_PLANT42_REPORT        0x64    /* PLANT42 REPORT */\n"
    "#define ITEM_FAX                   0x65    /* FAX */\n"
    "#define ITEM_SCRAPBOOK             0x66    /* SCRAPBOOK */\n"
    "#define ITEM_SECURITY_SYSTEM       0x67    /* SECURITY SYSTEM */\n"
    "#define ITEM_RESEARCHERS_LETTER    0x68    /* RESEARCHER'S LETTER */\n"
    "#define ITEM_V_JOLT_REPORT         0x69    /* \"V-JOLT\" REPORT */\n"
    "#define ITEM_BARRYS_PICTURE        0x6A    /* BARRY'S PICTURE */\n"
    "#define ITEM_PASS_CODE01           0x6B    /* PASS CODE01 */\n"
    "#define ITEM_PASS_CODE02           0x6C    /* PASS CODE02 */\n"
    "#define ITEM_PASS_CODE03           0x6D    /* PASS CODE03 */\n"
    "#define ITEM_BOTANY_BOOK           0x6E    /* BOTANY BOOK */\n"
    "\n"
    "/* Sce_em_set: the enemy / NPC table index (Em_tbl, re1_flags.h). */\n"
    "// @scd EM_ID enum\n"
    "#define EM_ID_ZOMBIE_0             0x00\n"
    "#define EM_ID_ZOMBIE_1             0x01\n"
    "#define EM_ID_CERBERUS             0x02\n"
    "#define EM_ID_WEB_SPINNER          0x03\n"
    "#define EM_ID_BLACK_TIGER          0x04\n"
    "#define EM_ID_CROW                 0x05\n"
    "#define EM_ID_HUNTER               0x06\n"
    "#define EM_ID_WASP                 0x07\n"
    "#define EM_ID_PLANT42              0x08\n"
    "#define EM_ID_CHIMERA              0x09\n"
    "#define EM_ID_ADDER                0x0A\n"
    "#define EM_ID_NEPTUNE              0x0B\n"
    "#define EM_ID_TYRANT_1             0x0C\n"
    "#define EM_ID_YAWN_1               0x0D\n"
    "#define EM_ID_PLANT42_ROOTS        0x0E\n"
    "#define EM_ID_MONSTER_PLANT        0x0F\n"
    "#define EM_ID_TYRANT_2             0x10\n"
    "#define EM_ID_ZOMBIE_LAB           0x11\n"
    "#define EM_ID_YAWN_2               0x12\n"
    "#define EM_ID_SPIDERWEB            0x13\n"
    "#define EM_ID_COMP_ARM_R           0x14\n"
    "#define EM_ID_COMP_ARM_L           0x15\n"
    "#define EM_ID_SPL_BASE             0x16\n"
    "\n"
    "/* Sce_em_set: the behaviour flags (Be_flg low byte). */\n"
    "// @scd BE flags\n"
    "#define BE_ALIVE                   0x01\n"
    "#define BE_TRANS                   0x02\n"
    "#define BE_INVISIBLE               0x04\n"
    "#define BE_DEAD                    0x08\n"
    "#define BE_DISABLED                0x10\n"
    "#define BE_SHADOW                  0x20\n"
    "#define BE_NO_HIT                  0x40\n"
    "#define BE_ACTIVE                  0x80\n"
    "\n"
    "#endif\n";
/* END generated */

static const char* builtin_header(const char* name)
{
    if (!_stricmp(name, "SCD_RE1.H"))
    {
        return kBuiltinScdRe1;
    }
    return NULL;
}

static int find_header(const char* name, const char* fromdir, char* out, size_t cap)
{
    int i;
    if (fromdir)
    {
        if (fromdir[0])
        {
            snprintf(out, cap, "%s\\%s", fromdir, name);
        }
        else
        {
            snprintf(out, cap, "%s", name);
        }
        if (file_exists(out))
        {
            return 1;
        }
    }
    for (i = 0; i <= g_ninc; i++)
    {
        const char* dir = i < g_ninc ? g_incdir[i] : g_defdir;
        if (dir[0])
        {
            snprintf(out, cap, "%s\\%s", dir, name);
            if (file_exists(out))
            {
                return 1;
            }
        }
    }
    if (builtin_header(name))
    {
        snprintf(out, cap, "<builtin>\\%s", name);
        return 1;
    }
    return 0;
}

static int load_header_file(const char* name, const char* fromdir, int depth);
static int op_header_check(const char* path, int exact, int* nwarn);

static int eval_body(const char* body, long* out)
{
    Ps p;
    int rc = -1;
    if (lex(body, &p, "<header>") < 0)
    {
        err_clear();
        return -1;
    }
    if (ex_const(&p, out) == 0 && CUR(&p).kind == T_EOF)
    {
        rc = 0;
    }
    free(p.t);
    err_clear();
    return rc;
}

static int is_idch(int c)
{
    return isalnum(c) || c == '_';
}

static int scan_header(const char* path, int depth)
{
    int n = 0;
    int i;
    int grp = -1;
    char dir[MAX_PATH_S];
    HLine* hl = read_hlines(path, &n);
    if (!hl)
    {
        return -1;
    }
    dir_of(path, dir, sizeof(dir));
    scd_docs_scan(path);
    for (i = 0; i < n; i++)
    {
        const char* t = hl[i].text;
        if (hl[i].tag)
        {
            char gname[28];
            char kind[16];
            int k = sscanf(hl[i].tag, "%27s %15s", gname, kind);
            if (k >= 1 && strcmp(gname, "-"))
            {
                grp = group_get(gname, k >= 2 && !strcmp(kind, "flags"));
            }
            else
            {
                grp = -1;
            }
        }
        if (*t != '#')
        {
            continue;
        }
        t++;
        while (*t == ' ' || *t == '\t')
        {
            t++;
        }
        if (!strncmp(t, "include", 7) && depth < 16)
        {
            char name[200];
            char close;
            const char* s = t + 7;
            size_t k = 0;
            while (*s == ' ' || *s == '\t')
            {
                s++;
            }
            if (*s != '"' && *s != '<')
            {
                continue;
            }
            close = *s == '"' ? '"' : '>';
            s++;
            while (*s && *s != close && k < sizeof(name) - 1)
            {
                name[k++] = *s++;
            }
            name[k] = 0;
            if (load_header_file(name, dir, depth + 1) < 0 && close == '"')
            {
                sink_warn(path, hl[i].line, "include file '%s' not found", name);
            }
        }
        else if (!strncmp(t, "define", 6) && (t[6] == ' ' || t[6] == '\t'))
        {
            char name[64];
            size_t k = 0;
            long v;
            const char* s = t + 6;
            while (*s == ' ' || *s == '\t')
            {
                s++;
            }
            while (is_idch((UCHAR)*s) && k < sizeof(name) - 1)
            {
                name[k++] = *s++;
            }
            name[k] = 0;
            if (k == 0 || *s == '(' || !*s)
            {
                continue;
            }
            if (eval_body(s, &v) == 0)
            {
                int si = sym_add(name, v, grp);
                if (si >= 0 && grp >= 0)
                {
                    group_add(grp, si);
                }
            }
        }
    }
    free_hlines(hl, n);
    return 0;
}

static int load_header_file(const char* name, const char* fromdir, int depth)
{
    char path[MAX_PATH_S];
    char key[64];
    const char* b;
    size_t i;
    int k;
    if (!find_header(name, fromdir, path, sizeof(path)))
    {
        return -1;
    }
    b = base_name(name);
    for (i = 0; b[i] && i < sizeof(key) - 1; i++)
    {
        key[i] = (char)tolower((UCHAR)b[i]);
    }
    key[i] = 0;
    for (k = 0; k < g_nloaded; k++)
    {
        if (!strcmp(g_loaded[k], key))
        {
            return 0;
        }
    }
    if (g_nloaded >= MAX_LOADED)
    {
        sink_warn("", 0, "too many header files, '%s' skipped", name);
        return 0;
    }
    snprintf(g_hfile[g_nloaded].path, sizeof(g_hfile[0].path), "%s", path);
    g_hfile[g_nloaded].mtime = file_mtime(path);
    strcpy(g_loaded[g_nloaded++], key);
    if (!strcmp(key, "scd_op.h"))
    {
        snprintf(g_oppath, sizeof(g_oppath), "%s", path);
    }
    if (scan_header(path, depth) < 0)
    {
        sink_warn(path, 0, "cannot read the header");
        return -1;
    }
    return 0;
}

/* ------------------------------------------------- opcode prototype list and check */

#define PROTO_SCE_I     "extern int sce_i;"
#define PROTO_RAW       "void raw(int byte, ...);"
#define PROTO_GOTO_EX   "#define goto_ex(Label, Ifel_ctr, Loop_ctr, Nop) goto Label"

static int is_proto_op(int op)
{
    return g_ops[op].valid && !is_ctl_op(op) && op != OP_WHILE && op != OP_EDWHILE;
}

static int is_int_op(int op)
{
    return is_pred_op(op) || op == OP_WORK_COPY;
}

static void proto_of(int op, Buf* b)
{
    const OpInfo* o = &g_ops[op];
    int k;
    int first = 1;
    buf_fmt(b, "%s %s(", is_int_op(op) ? "int" : "void", o->name);
    for (k = 0; k < o->nf; k++)
    {
        if (o->f[k].kind == 'x')
        {
            continue;
        }
        if (o->f[k].kind == 'e')
        {
            buf_fmt(b, "%svoid (*%s)(void)", first ? "" : ", ", o->f[k].name);
        }
        else
        {
            buf_fmt(b, "%sint %s", first ? "" : ", ", o->f[k].name);
        }
        first = 0;
    }
    buf_str(b, first ? "void);" : ");");
}

/* The declarations of SCD_OP.H as the tool expects them, one string per line, in opcode order. */
static char** build_protos(int* count)
{
    char** l = (char**)xrealloc(NULL, 260 * sizeof(char*));
    int n = 0;
    int op;
    l[n++] = dup_str(PROTO_SCE_I, strlen(PROTO_SCE_I));
    l[n++] = dup_str(PROTO_RAW, strlen(PROTO_RAW));
    l[n++] = dup_str(PROTO_GOTO_EX, strlen(PROTO_GOTO_EX));
    for (op = 0; op < 256; op++)
    {
        Buf b;
        if (!is_proto_op(op))
        {
            continue;
        }
        memset(&b, 0, sizeof(b));
        proto_of(op, &b);
        buf_u8(&b, 0);
        l[n++] = (char*)b.p;
    }
    *count = n;
    return l;
}

static void norm_ws(const char* s, Buf* out)
{
    int sp = 0;
    for (; *s; s++)
    {
        if (*s == ' ' || *s == '\t')
        {
            sp = out->n > 0;
            continue;
        }
        if (sp)
        {
            buf_u8(out, ' ');
            sp = 0;
        }
        buf_u8(out, (UCHAR)*s);
    }
}

/* The statements of a header without comments: declarations up to ';' and #define lines. */
static char** read_decls(const char* path, int* count, int** lines_out)
{
    int n = 0;
    int i;
    int ns = 0;
    int cap = 0;
    int accline = 0;
    char** out = NULL;
    int* lines = NULL;
    Buf acc;
    HLine* hl = read_hlines(path, &n);
    *count = 0;
    *lines_out = NULL;
    if (!hl)
    {
        return NULL;
    }
    memset(&acc, 0, sizeof(acc));
    for (i = 0; i < n; i++)
    {
        const char* t = hl[i].text;
        int push = 0;
        Buf nb;
        if (!*t)
        {
            continue;
        }
        memset(&nb, 0, sizeof(nb));
        if (*t == '#')
        {
            if (!strncmp(t, "#define", 7) && strncmp(t + 7, " SCD_OP_H", 9))
            {
                norm_ws(t, &nb);
                push = 1;
            }
        }
        else
        {
            if (acc.n > 0)
            {
                buf_u8(&acc, ' ');
            }
            else
            {
                accline = hl[i].line;
            }
            buf_str(&acc, t);
            if (t[strlen(t) - 1] == ';')
            {
                buf_u8(&acc, 0);
                norm_ws((const char*)acc.p, &nb);
                acc.n = 0;
                push = 1;
            }
        }
        if (push)
        {
            buf_u8(&nb, 0);
            if (ns >= cap)
            {
                cap = cap ? cap * 2 : 256;
                out = (char**)xrealloc(out, (size_t)cap * sizeof(char*));
                lines = (int*)xrealloc(lines, (size_t)cap * sizeof(int));
            }
            lines[ns] = *t == '#' ? hl[i].line : accline;
            out[ns++] = (char*)nb.p;
        }
        else
        {
            buf_free(&nb);
        }
    }
    buf_free(&acc);
    free_hlines(hl, n);
    *count = ns;
    *lines_out = lines;
    return out;
}

static void free_strlist(char** l, int n)
{
    int i;
    for (i = 0; l && i < n; i++)
    {
        free(l[i]);
    }
    free(l);
}

/* Name, return type and number of parameters of a "ret name(...);" declaration; -1 if it is not one. */
static int decl_params(const char* d, char* name, size_t cap, char* ret, size_t rcap)
{
    const char* p = strchr(d, '(');
    const char* e;
    const char* s;
    size_t rl;
    int depth = 0;
    int np = 0;
    int any = 0;
    if (!p)
    {
        return -1;
    }
    e = p;
    while (e > d && e[-1] == ' ')
    {
        e--;
    }
    s = e;
    while (s > d && is_idch((UCHAR)s[-1]))
    {
        s--;
    }
    if (s == e || (size_t)(e - s) >= cap)
    {
        return -1;
    }
    memcpy(name, s, (size_t)(e - s));
    name[e - s] = 0;
    rl = (size_t)(s - d);
    while (rl > 0 && d[rl - 1] == ' ')
    {
        rl--;
    }
    if (rl >= rcap)
    {
        rl = rcap - 1;
    }
    memcpy(ret, d, rl);
    ret[rl] = 0;
    for (; *p; p++)
    {
        if (*p == '(')
        {
            depth++;
        }
        else if (*p == ')')
        {
            depth--;
            if (depth == 0)
            {
                break;
            }
        }
        else if (*p == ',' && depth == 1)
        {
            np++;
        }
        else if (depth == 1 && *p != ' ')
        {
            any = 1;
        }
    }
    if (any)
    {
        np++;
        if (!strncmp(strchr(d, '(') + 1, "void)", 5))
        {
            np = 0;
        }
    }
    return np;
}

/*
    Checks SCD_OP.H against the opcode table. exact = 1 compares the declarations line by line
    with the list the tool generates (scd -g); exact = 0 only compares what a call needs: the
    return type and the number of parameters of every opcode, and that no opcode is missing.
    Reports one diagnostic per problem (at most 8 in exact mode) to the current sink and returns the
    number of problems, -1 if the file is unreadable.
*/
static int op_header_check(const char* path, int exact, int* ndecl)
{
    int nd = 0;
    int ne = 0;
    int bad = 0;
    int i;
    int* lines = NULL;
    char** have = read_decls(path, &nd, &lines);
    char** want;
    if (!have)
    {
        return -1;
    }
    want = build_protos(&ne);
    *ndecl = nd;
    if (exact)
    {
        for (i = 0; i < nd || i < ne; i++)
        {
            const char* a = i < nd ? have[i] : "(nothing)";
            const char* b = i < ne ? want[i] : "(nothing)";
            if (strcmp(a, b))
            {
                if (bad < 8)
                {
                    diag_add(g_sink, SCD_SEV_ERROR, path, i < nd ? lines[i] : 0, 0, 0,
                             "declaration %d differs\n    header:   %s\n    expected: %s", i + 1, a, b);
                }
                bad++;
            }
        }
    }
    else
    {
        int op;
        int seen[256];
        memset(seen, 0, sizeof(seen));
        for (i = 0; i < nd; i++)
        {
            char name[64];
            char ret[64];
            int np;
            const OpInfo* o;
            int nf = 0;
            int k;
            if (have[i][0] == '#' || !strncmp(have[i], "extern ", 7) || !strncmp(have[i], "void raw(", 9))
            {
                continue;
            }
            np = decl_params(have[i], name, sizeof(name), ret, sizeof(ret));
            if (np < 0)
            {
                continue;
            }
            o = find_op(name);
            if (!o)
            {
                sink_warn(path, lines[i], "declares %s, which is not an opcode", name);
                bad++;
                continue;
            }
            seen[o->op] = 1;
            for (k = 0; k < o->nf; k++)
            {
                nf += o->f[k].kind != 'x';
            }
            if (np != nf)
            {
                sink_warn(path, lines[i], "declares %s with %d parameter(s), the compiler takes %d", name, np, nf);
                bad++;
            }
            if (strcmp(ret, is_int_op(o->op) ? "int" : "void"))
            {
                sink_warn(path, lines[i], "declares %s returning %s", name, ret);
                bad++;
            }
        }
        for (op = 0; op < 256; op++)
        {
            if (is_proto_op(op) && !seen[op])
            {
                sink_warn(path, 0, "has no prototype for %s", g_ops[op].name);
                bad++;
            }
        }
    }
    free_strlist(have, nd);
    free_strlist(want, ne);
    free(lines);
    return bad;
}

/*
    Loads the headers named by the "#include" lines of a source text. A header that cannot be found is
    an error at its include line; every include line is tried, the first failure is left in g_e.
*/
static int load_includes_from_source(const char* src, const char* srcdir, const char* file, ScdDiagList* dg)
{
    const char* c = src;
    int line = 1;
    int rc = 0;
    while (*c)
    {
        const char* e = c;
        const char* t = c;
        while (*e && *e != '\n')
        {
            e++;
        }
        while (t < e && (*t == ' ' || *t == '\t'))
        {
            t++;
        }
        if (t < e && *t == '#')
        {
            t++;
            while (t < e && (*t == ' ' || *t == '\t'))
            {
                t++;
            }
            if (e - t > 7 && !strncmp(t, "include", 7))
            {
                char name[200];
                size_t k = 0;
                char close;
                t += 7;
                while (t < e && (*t == ' ' || *t == '\t'))
                {
                    t++;
                }
                if (t < e && (*t == '"' || *t == '<'))
                {
                    int ncol = (int)(t - c) + 2;
                    close = *t == '"' ? '"' : '>';
                    t++;
                    while (t < e && *t != close && k < sizeof(name) - 1)
                    {
                        name[k++] = *t++;
                    }
                    name[k] = 0;
                    if (load_header_file(name, srcdir, 0) < 0)
                    {
                        if (rc == 0)
                        {
                            err_at(file, line, ncol, (int)k, "cannot find include file '%s'", name);
                        }
                        if (dg)
                        {
                            ScdDiag* d = diag_new(dg, SCD_SEV_ERROR);
                            if (d)
                            {
                                snprintf(d->file, sizeof(d->file), "%s", file);
                                d->line = line;
                                d->col = ncol;
                                d->len = (int)k;
                                snprintf(d->msg, sizeof(d->msg), "cannot find include file '%s'", name);
                            }
                        }
                        rc = -1;
                    }
                }
            }
        }
        c = *e ? e + 1 : e;
        line++;
    }
    return rc;
}

/* ------------------------------------------------------------------ compiler */

typedef struct
{
    UCHAR* d;
    int len;
    int present;
    int boff;           /* offset in the assembled block, set by assemble_block */
    int line;           /* line and column of the function name, line of its closing brace */
    int col;
    int line_last;
} Scr;

typedef struct
{
    Scr s[MAX_SCR];
    int count;
    UCHAR* pad;
    int padlen;
    int has_pad;
} Blk;

/* RE1 event scripts: the functions (by table index, laid out in source order), the table, or raw section bytes. */
typedef struct
{
    Scr s[MAX_SCR];
    int order[MAX_SCR];         /* script indices in source order */
    int fall[MAX_SCR];          /* index + 1 of the script an event falls through into, 0 for none */
    int norder;
    int table[MAX_SCR];         /* table entries: script index, -1 for an empty entry */
    int ntable;
    int has_table;
    UCHAR* data;
    int ndata;
    int has_data;
} EvBlk;

typedef struct
{
    Blk b[2];
    EvBlk ev;
} Prog;

static void prog_free(Prog* pr)
{
    int b;
    int i;
    for (b = 0; b < 2; b++)
    {
        for (i = 0; i < MAX_SCR; i++)
        {
            free(pr->b[b].s[i].d);
        }
        free(pr->b[b].pad);
    }
    for (i = 0; i < MAX_SCR; i++)
    {
        free(pr->ev.s[i].d);
    }
    free(pr->ev.data);
    memset(pr, 0, sizeof(*pr));
}

typedef struct
{
    char name[48];
    int pos;
} Lbl;

typedef struct
{
    char name[48];
    int at;
    int base;
    int size;           /* 2: signed 16-bit offset (goto); 1: unsigned byte (RE1 Ifel_ck / Else_ck) */
    int line;
    int col;
    int len;
} Fix;

typedef struct
{
    Buf out;
    int nlbl;
    int nfix;
    int map0;           /* first statement map entry of this function */
} Fn;

/*
    What one compile collects besides the bytes. With dg set, an error in a function is recorded and
    the compile goes on with the next function; without it the first error ends the compile.
*/
struct Cc
{
    ScdDiagList* dg;
    int nerr;
    unsigned last_serial;
    int want_map;
    ScdMapEntry* map;
    int nmap;
    int capmap;
};

static Lbl g_lbl[MAX_LBL];
static Fix g_fix[MAX_LBL];

/* Records the start of a statement or condition term: source position and script byte offset. */
static void map_add(Ps* p, const Fn* f)
{
    Cc* cc = p->cc;
    ScdMapEntry* m;
    if (!cc || !cc->want_map)
    {
        return;
    }
    if (cc->nmap >= cc->capmap)
    {
        cc->capmap = cc->capmap ? cc->capmap * 2 : 256;
        cc->map = (ScdMapEntry*)xrealloc(cc->map, (size_t)cc->capmap * sizeof(ScdMapEntry));
    }
    m = &cc->map[cc->nmap++];
    m->line = CUR(p).line;
    m->col = CUR(p).col;
    m->blk = 0;
    m->idx = 0;
    m->off = f->out.n;
}

static int stmt(Ps* p, Fn* f);
static int check_flag_arg(Ps* p, const OpInfo* o, const UCHAR* rec, const Field* f);

static int check_range(Ps* p, long v, int size, const char* what)
{
    long lo = size == 1 ? -128 : -32768;
    long hi = size == 1 ? 255 : 65535;
    if (v < lo || v > hi)
    {
        return perr(p, "value %ld out of range for %s", v, what);
    }
    return 0;
}

static int patch_rel(Ps* p, Fn* f, int at, int target, int base, int is_signed)
{
    long ofs = (long)target - base;
    if (is_signed ? (ofs < -32768 || ofs > 32767) : (ofs < 0 || ofs > 65535))
    {
        return perr(p, "relative offset %ld does not fit in 16 bits", ofs);
    }
    wr16(f->out.p + at, (int)ofs);
    return 0;
}

/* Emit the record for plain opcode o; the current token is the '(' after its name. */
static int call_op(Ps* p, Fn* f, const OpInfo* o)
{
    UCHAR rec[64];
    int i;
    int first = 1;
    memset(rec, 0, sizeof(rec));
    rec[0] = (UCHAR)o->code;
    if (expect_p(p, "(") < 0)
    {
        return -1;
    }
    for (i = 0; i < o->nf; i++)
    {
        const Field* fl = &o->f[i];
        long v;
        if (fl->kind == 'x')
        {
            v = fl->cv;
        }
        else
        {
            char what[64];
            if (!first && expect_p(p, ",") < 0)
            {
                return -1;
            }
            if (is_p(p, ")"))
            {
                return perr(p, "%s expects more arguments (missing %s)", o->name, fl->name);
            }
            first = 0;
            if (fl->use && check_flag_arg(p, o, rec, fl) < 0)
            {
                return -1;
            }
            if (ex_const(p, &v) < 0)
            {
                return -1;
            }
            snprintf(what, sizeof(what), "%s.%s", o->name, fl->name);
            if (check_range(p, v, fl->size, what) < 0)
            {
                return -1;
            }
        }
        if (fl->size == 1)
        {
            rec[fl->off] = (UCHAR)(v & 255);
        }
        else
        {
            wr16(rec + fl->off, (int)(v & 0xFFFF));
        }
    }
    if (!is_p(p, ")"))
    {
        return perr(p, "%s takes fewer arguments", o->name);
    }
    p->pos++;
    if (g_game->variant)
    {
        /* a variable-length opcode: the values must select this form */
        int idx = g_game->variant(rec, 0, o->len);
        if (idx == -2 || (idx >= 0 ? idx : rec[0]) != o->op)
        {
            return perr(p, "%s: these values select %s; write that form instead", o->name,
                        idx >= 0 ? g_ops[idx].name : idx == -1 ? g_ops[rec[0]].name : "an unknown form");
        }
    }
    buf_put(&f->out, rec, o->len);
    return 0;
}

static const OpInfo* plain_op_named(Ps* p)
{
    const OpInfo* o;
    if (CUR(p).kind != T_ID)
    {
        return NULL;
    }
    o = find_op(CUR(p).s);
    if (!o || is_ctl_op(o->op) || o->op == OP_WHILE || o->op == OP_EDWHILE)
    {
        return NULL;
    }
    return o;
}

static int term(Ps* p, Fn* f)
{
    const OpInfo* o = plain_op_named(p);
    if (!o)
    {
        return perr(p, "expected an opcode call in the condition but found '%s'", CUR(p).kind == T_EOF ? "end of file" : CUR(p).s);
    }
    map_add(p, f);
    p->pos++;
    return call_op(p, f, o);
}

static int emit_head(Fn* f, int op, int b1, int w)
{
    int at = f->out.n;
    buf_u8(&f->out, op);
    buf_u8(&f->out, b1);
    buf_u16(&f->out, w);
    return at;
}

/* Ifel_ck / Else_ck head in the profile's encoding, branch length 0 until patched. */
static int ctl_head(Fn* f, int op)
{
    int at = f->out.n;
    int i;
    buf_u8(&f->out, op);
    for (i = 1; i < g_game->ifel_hdr; i++)
    {
        buf_u8(&f->out, 0);
    }
    return at;
}

/* Patches the branch length of the Ifel_ck / Else_ck at at: target - base, unsigned. */
static int patch_ctl(Ps* p, Fn* f, int at, int target, int base)
{
    long ofs = (long)target - base;
    if (g_game->len_size == 2)
    {
        return patch_rel(p, f, at + g_game->len_off, target, base, 0);
    }
    if (ofs < 0 || ofs > 255)
    {
        return perr(p, "branch length %ld does not fit in 8 bits", ofs);
    }
    f->out.p[at + g_game->len_off] = (UCHAR)ofs;
    return 0;
}

static int st_if(Ps* p, Fn* f)
{
    int at;
    p->pos++;
    if (expect_p(p, "(") < 0)
    {
        return -1;
    }
    at = ctl_head(f, OP_IFEL);
    if (CUR(p).kind == T_NUM && CUR(p).val == 1 && p->t[p->pos + 1].kind == T_P && !strcmp(p->t[p->pos + 1].s, ")"))
    {
        p->pos++;
    }
    else
    {
        for (;;)
        {
            if (term(p, f) < 0)
            {
                return -1;
            }
            if (is_p(p, "&&"))
            {
                p->pos++;
                continue;
            }
            if (is_p(p, "||"))
            {
                return perr(p, "'||' is only supported in while/do conditions");
            }
            break;
        }
    }
    if (expect_p(p, ")") < 0 || stmt(p, f) < 0)
    {
        return -1;
    }
    if (is_id(p, "else"))
    {
        int pe;
        int k;
        p->pos++;
        pe = ctl_head(f, OP_ELSE);
        if (patch_ctl(p, f, at, pe + g_game->ifel_hdr, at + g_game->ifel_hdr) < 0 || stmt(p, f) < 0)
        {
            return -1;
        }
        for (k = 0; k < g_game->else_trailer; k++)
        {
            buf_u8(&f->out, 0);
        }
        return patch_ctl(p, f, pe, f->out.n, pe);
    }
    buf_u8(&f->out, OP_ENDIF);
    buf_u8(&f->out, 0);
    return patch_ctl(p, f, at, f->out.n, at + g_game->ifel_hdr);
}

/* Condition area of While/Edwhile: terms joined by u16 logic words. */
static int cond_area(Ps* p, Fn* f)
{
    int n = 0;
    for (;;)
    {
        if (n > 0)
        {
            int logic;
            if (is_p(p, "&&"))
            {
                logic = 0;
            }
            else if (is_p(p, "||"))
            {
                logic = 1;
            }
            else
            {
                break;
            }
            p->pos++;
            buf_u16(&f->out, logic);
        }
        if (term(p, f) < 0)
        {
            return -1;
        }
        n++;
    }
    return 0;
}

static int st_while(Ps* p, Fn* f)
{
    if (OP_WHILE < 0)
    {
        return perr(p, "'while' is not available in %s scripts", g_game->name);
    }
    int at;
    int area;
    int len;
    p->pos++;
    if (expect_p(p, "(") < 0)
    {
        return -1;
    }
    at = emit_head(f, OP_WHILE, 0, 0);
    area = f->out.n;
    if (cond_area(p, f) < 0)
    {
        return -1;
    }
    len = f->out.n - area;
    if (len > 255)
    {
        return perr(p, "while condition is longer than 255 bytes");
    }
    f->out.p[at + 1] = (UCHAR)len;
    if (expect_p(p, ")") < 0 || stmt(p, f) < 0)
    {
        return -1;
    }
    buf_u8(&f->out, OP_EWHILE);
    buf_u8(&f->out, 0);
    return patch_rel(p, f, at + 2, f->out.n, at + 4, 1);
}

static int st_do(Ps* p, Fn* f)
{
    if (OP_DO < 0)
    {
        return perr(p, "'do' is not available in %s scripts", g_game->name);
    }
    int at;
    int e;
    int area;
    int len;
    p->pos++;
    at = emit_head(f, OP_DO, 0, 0);
    if (stmt(p, f) < 0)
    {
        return -1;
    }
    if (!is_id(p, "while"))
    {
        return perr(p, "expected 'while' after do body");
    }
    p->pos++;
    if (expect_p(p, "(") < 0)
    {
        return -1;
    }
    e = f->out.n;
    buf_u8(&f->out, OP_EDWHILE);
    buf_u8(&f->out, 0);
    area = f->out.n;
    if (cond_area(p, f) < 0)
    {
        return -1;
    }
    len = f->out.n - area;
    if (len > 255)
    {
        return perr(p, "do-while condition is longer than 255 bytes");
    }
    f->out.p[e + 1] = (UCHAR)len;
    if (expect_p(p, ")") < 0 || expect_p(p, ";") < 0)
    {
        return -1;
    }
    return patch_rel(p, f, at + 2, f->out.n, at + 4, 1);
}

static int st_for(Ps* p, Fn* f)
{
    if (OP_FOR < 0)
    {
        return perr(p, "'for' is not available in %s scripts", g_game->name);
    }
    int at;
    long cnt;
    p->pos++;
    if (expect_p(p, "(") < 0)
    {
        return -1;
    }
    /* for (v = 0; v < COUNT; v++) */
    if (CUR(p).kind != T_ID)
    {
        return perr(p, "expected loop variable");
    }
    p->pos++;
    if (expect_p(p, "=") < 0)
    {
        return -1;
    }
    if (CUR(p).kind != T_NUM || CUR(p).val != 0)
    {
        return perr(p, "for loops must start at 0");
    }
    p->pos++;
    if (expect_p(p, ";") < 0 || CUR(p).kind != T_ID)
    {
        return perr(p, "expected 'v < COUNT'");
    }
    p->pos++;
    if (expect_p(p, "<") < 0 || ex_const(p, &cnt) < 0 || expect_p(p, ";") < 0)
    {
        return -1;
    }
    if (CUR(p).kind != T_ID)
    {
        return perr(p, "expected 'v++'");
    }
    p->pos++;
    if (expect_p(p, "++") < 0 || expect_p(p, ")") < 0)
    {
        return -1;
    }
    if (check_range(p, cnt, 2, "for count") < 0)
    {
        return -1;
    }
    at = emit_head(f, OP_FOR, 0, 0);
    buf_u16(&f->out, (int)(cnt & 0xFFFF));
    if (stmt(p, f) < 0)
    {
        return -1;
    }
    buf_u8(&f->out, OP_NEXT);
    buf_u8(&f->out, 0);
    return patch_rel(p, f, at + 2, f->out.n, at + 6, 1);
}

static int st_switch(Ps* p, Fn* f)
{
    if (OP_SWITCH < 0)
    {
        return perr(p, "'switch' is not available in %s scripts", g_game->name);
    }
    int at;
    long w;
    int casepos = -1;
    p->pos++;
    if (expect_p(p, "(") < 0 || ex_const(p, &w) < 0 || expect_p(p, ")") < 0 || expect_p(p, "{") < 0)
    {
        return -1;
    }
    if (check_range(p, w, 1, "switch value") < 0)
    {
        return -1;
    }
    at = emit_head(f, OP_SWITCH, (int)(w & 255), 0);
    while (!is_p(p, "}"))
    {
        if (CUR(p).kind == T_EOF)
        {
            return perr(p, "unterminated switch");
        }
        if (is_id(p, "case") || is_id(p, "default"))
        {
            int is_case = is_id(p, "case");
            long v = 0;
            p->pos++;
            if (is_case && ex_const(p, &v) < 0)
            {
                return -1;
            }
            if (expect_p(p, ":") < 0)
            {
                return -1;
            }
            if (casepos >= 0 && patch_rel(p, f, casepos + 2, f->out.n, casepos + 6, 0) < 0)
            {
                return -1;
            }
            if (is_case)
            {
                if (check_range(p, v, 2, "case value") < 0)
                {
                    return -1;
                }
                casepos = emit_head(f, OP_CASE, 0, 0);
                buf_u16(&f->out, (int)(v & 0xFFFF));
            }
            else
            {
                casepos = -1;
                buf_u8(&f->out, OP_DEFAULT);
                buf_u8(&f->out, 0);
            }
            continue;
        }
        if (stmt(p, f) < 0)
        {
            return -1;
        }
    }
    p->pos++;
    if (casepos >= 0 && patch_rel(p, f, casepos + 2, f->out.n, casepos + 6, 0) < 0)
    {
        return -1;
    }
    buf_u8(&f->out, OP_ESWITCH);
    buf_u8(&f->out, 0);
    return patch_rel(p, f, at + 2, f->out.n, at + 4, 0);
}

static int add_fix_n(Ps* p, Fn* f, const Tok* label, int at, int base, int size)
{
    Fix* x;
    if (f->nfix >= MAX_LBL)
    {
        return perr(p, "too many gotos");
    }
    x = &g_fix[f->nfix++];
    strncpy(x->name, label->s, sizeof(x->name) - 1);
    x->name[sizeof(x->name) - 1] = 0;
    x->at = at;
    x->base = base;
    x->size = size;
    x->line = label->line;
    x->col = label->col;
    x->len = label->len;
    return 0;
}

static int add_fix(Ps* p, Fn* f, const Tok* label, int at, int base)
{
    return add_fix_n(p, f, label, at, base, 2);
}

static int st_goto(Ps* p, Fn* f, int ex)
{
    if (OP_GOTO < 0)
    {
        return perr(p, "'goto' is not available in %s scripts", g_game->name);
    }
    int at = f->out.n;
    long b[3] = {255, 255, 0};
    Tok label;
    p->pos++;
    if (ex && expect_p(p, "(") < 0)
    {
        return -1;
    }
    if (CUR(p).kind != T_ID)
    {
        return perr(p, "expected a label name");
    }
    label = CUR(p);
    p->pos++;
    if (ex)
    {
        int i;
        for (i = 0; i < 3; i++)
        {
            if (expect_p(p, ",") < 0 || ex_const(p, &b[i]) < 0 || check_range(p, b[i], 1, "goto_ex") < 0)
            {
                return -1;
            }
        }
        if (expect_p(p, ")") < 0)
        {
            return -1;
        }
    }
    if (expect_p(p, ";") < 0)
    {
        return -1;
    }
    buf_u8(&f->out, OP_GOTO);
    buf_u8(&f->out, (int)(b[0] & 255));
    buf_u8(&f->out, (int)(b[1] & 255));
    buf_u8(&f->out, (int)(b[2] & 255));
    buf_u16(&f->out, 0);
    return add_fix(p, f, &label, at + 4, at);
}

static int st_raw(Ps* p, Fn* f)
{
    p->pos++;
    if (expect_p(p, "(") < 0)
    {
        return -1;
    }
    if (!is_p(p, ")"))
    {
        for (;;)
        {
            long v;
            if (ex_const(p, &v) < 0 || check_range(p, v, 1, "raw byte") < 0)
            {
                return -1;
            }
            buf_u8(&f->out, (int)(v & 255));
            if (is_p(p, ","))
            {
                p->pos++;
                continue;
            }
            break;
        }
    }
    return expect_p(p, ")") < 0 || expect_p(p, ";") < 0 ? -1 : 0;
}

/*
    RE1 games (byte offsets, no goto): the control opcodes as single instructions, for scripts whose
    if / else does not nest (the decompiler writes them only then). Ifel_ck(L) and Else_ck(L) jump to
    label L as the game computes it (Ifel_ck from its end, Else_ck from its start); Endif() is 03 00.
*/
static int is_ctl_stmt(Ps* p)
{
    const OpInfo* o;
    if (OP_GOTO >= 0 || g_game->len_size != 1 || CUR(p).kind != T_ID)
    {
        return 0;
    }
    o = find_op(CUR(p).s);
    return o && (o->op == OP_IFEL || o->op == OP_ELSE || o->op == OP_ENDIF);
}

static int st_ctl(Ps* p, Fn* f)
{
    const OpInfo* o = find_op(CUR(p).s);
    int at = f->out.n;
    Tok label;
    p->pos++;
    if (expect_p(p, "(") < 0)
    {
        return -1;
    }
    buf_u8(&f->out, o->op);
    buf_u8(&f->out, 0);
    if (o->op == OP_ENDIF)
    {
        return expect_p(p, ")") < 0 || expect_p(p, ";") < 0 ? -1 : 0;
    }
    if (CUR(p).kind != T_ID)
    {
        return perr(p, "expected a label name");
    }
    label = CUR(p);
    p->pos++;
    if (expect_p(p, ")") < 0 || expect_p(p, ";") < 0)
    {
        return -1;
    }
    return add_fix_n(p, f, &label, at + g_game->len_off, o->op == OP_IFEL ? at + g_game->ifel_hdr : at, 1);
}

static int stmt_(Ps* p, Fn* f);

static int stmt(Ps* p, Fn* f)
{
    int rc;
    if (p->depth >= MAX_DEPTH)
    {
        return perr(p, "statements nested too deeply");
    }
    p->depth++;
    rc = stmt_(p, f);
    p->depth--;
    return rc;
}

static int stmt_(Ps* p, Fn* f)
{
    Tok* t = &CUR(p);
    const OpInfo* o;
    if (t->kind == T_P)
    {
        if (!strcmp(t->s, "{"))
        {
            p->pos++;
            while (!is_p(p, "}"))
            {
                if (CUR(p).kind == T_EOF)
                {
                    return perr(p, "unterminated block");
                }
                if (stmt(p, f) < 0)
                {
                    return -1;
                }
            }
            p->pos++;
            return 0;
        }
        if (!strcmp(t->s, ";"))
        {
            p->pos++;
            return 0;
        }
        return perr(p, "unexpected '%s'", t->s);
    }
    if (t->kind != T_ID)
    {
        return perr(p, "unexpected %s", t->kind == T_EOF ? "end of file" : t->s);
    }
    if (p->t[p->pos + 1].kind == T_P && !strcmp(p->t[p->pos + 1].s, ":") && strcmp(t->s, "case") && strcmp(t->s, "default"))
    {
        int i;
        for (i = 0; i < f->nlbl; i++)
        {
            if (!strcmp(g_lbl[i].name, t->s))
            {
                return perr(p, "label '%s' defined twice", t->s);
            }
        }
        if (f->nlbl >= MAX_LBL)
        {
            return perr(p, "too many labels");
        }
        strncpy(g_lbl[f->nlbl].name, t->s, sizeof(g_lbl[0].name) - 1);
        g_lbl[f->nlbl].name[sizeof(g_lbl[0].name) - 1] = 0;
        g_lbl[f->nlbl].pos = f->out.n;
        f->nlbl++;
        p->pos += 2;
        return 0;
    }
    map_add(p, f);
    if (!strcmp(t->s, "if"))
    {
        return st_if(p, f);
    }
    if (!strcmp(t->s, "while"))
    {
        return st_while(p, f);
    }
    if (!strcmp(t->s, "do"))
    {
        return st_do(p, f);
    }
    if (!strcmp(t->s, "for"))
    {
        return st_for(p, f);
    }
    if (!strcmp(t->s, "switch"))
    {
        return st_switch(p, f);
    }
    if (!strcmp(t->s, "goto"))
    {
        return st_goto(p, f, 0);
    }
    if (!strcmp(t->s, "goto_ex"))
    {
        return st_goto(p, f, 1);
    }
    if (!strcmp(t->s, "raw"))
    {
        return st_raw(p, f);
    }
    if (!strcmp(t->s, "return") || !strcmp(t->s, "break"))
    {
        if ((t->s[0] == 'r' ? OP_RETURN : OP_BREAK) < 0)
        {
            return perr(p, "'%s' is not available in %s scripts", t->s, g_game->name);
        }
        buf_u8(&f->out, t->s[0] == 'r' ? OP_RETURN : OP_BREAK);
        buf_u8(&f->out, 0);
        p->pos++;
        return expect_p(p, ";");
    }
    if (!strcmp(t->s, "case") || !strcmp(t->s, "default"))
    {
        return perr(p, "'%s' outside a switch", t->s);
    }
    if (is_ctl_stmt(p))
    {
        return st_ctl(p, f);
    }
    o = plain_op_named(p);
    if (!o)
    {
        return perr(p, "unknown statement or opcode '%s'", t->s);
    }
    p->pos++;
    if (call_op(p, f, o) < 0)
    {
        return -1;
    }
    return expect_p(p, ";");
}

/* Resolves the label fix-ups of a compiled function body; -1 (error recorded) when a label is missing or too far. */
static int fn_fixes(Ps* p, Fn* f)
{
    int i;
    for (i = 0; i < f->nfix; i++)
    {
        int j;
        long ofs;
        for (j = 0; j < f->nlbl && strcmp(g_lbl[j].name, g_fix[i].name); j++)
        {
        }
        if (j == f->nlbl)
        {
            return err_at(p->file, g_fix[i].line, g_fix[i].col, g_fix[i].len, "undefined label '%s' (not at a statement boundary)", g_fix[i].name);
        }
        ofs = (long)g_lbl[j].pos - g_fix[i].base;
        if (g_fix[i].size == 1 ? ofs < 0 || ofs > 255 : ofs < -32768 || ofs > 32767)
        {
            return err_at(p->file, g_fix[i].line, g_fix[i].col, g_fix[i].len, "%s '%s' is too far", g_fix[i].size == 1 ? "jump to" : "goto", g_fix[i].name);
        }
        if (g_fix[i].size == 1)
        {
            f->out.p[g_fix[i].at] = (UCHAR)ofs;
        }
        else
        {
            wr16(f->out.p + g_fix[i].at, (int)ofs);
        }
    }
    return 0;
}

/* ------------------------------------------------------------ RE1 event scripts */

/*
    RE1 event scripts (Sce_scheduler_main, scd_event.c). The header slot g_game->slot_ev points to a
    table of u32 offsets relative to the table (0: empty entry; the first entry gives the count),
    followed by the events. An event is a byte stream read by a small state machine:
        control (any state)  F6 F7 wait for the message window | F8 F9 n16: sleep n frames |
                             FA 00 n16 ... FB: repeat n times | FC len <instruction> ... FD: do ...
                             while (instruction) | FE: next frame | FF: end
        state 0              00 nop | 01: animation commands follow (state 1) | 02 / 03: movement
                             commands follow (state 2; 02 also resets the entity's action) |
                             04 kind index: the work entity (player, enemy, object, item model) |
                             05 task event 00: start an event on a task | 06 len <chain>: run a script
                             chain | 07 len <instruction>: run one instruction | 08 event: chain to an
                             event | 09 task: stop a task; any other byte deactivates the event
        state 1              80 / 8B: back to state 0; 81..8A animation commands
        state 2              01: back to state 0; 02..0B movement commands
    The 1995-10-04 sample has no F6 / F7 and its animation commands are F0..F6 (the retail 80..86).
    The DS adds two one-byte waits (Sce_scheduler 0x0205963C): F4 goes on when the byte at
    data +1 and the flag +0xF are zero, F5 when that byte is not 1 (Evt_wait_f4 / Evt_wait_f5).

    Source form. const void* sce_event_table[] = { sce_event_00, 0, ... }; lists the table: an entry
    names the function at its offset, 0 is an empty entry. void sce_event_NN(void) holds the event of
    entry NN (the first entry with that offset); the functions are laid out in source order and every
    table offset is computed. Statements:
        Evt_wait_message();  Evt_sleep(n);  Evt_yield();  return;         F6 F7, F8 F9 n, FE, FF
        for (sce_i = 0; sce_i < n; sce_i++) { }                           FA 00 n ... FB
        do { } while (Op(...));                                           FC len Op ... FD
        Evt_scd { block { ... } block { ... } }                           06 len chain 00 00, where len
                                                                          stops one byte short of the
                                                                          chain end (the last 00 then
                                                                          runs as a state-0 nop)
        Evt_op(Op(...));                                                  07 len Op
        Evt_op(Op(...), len);            07 with a length byte short of the instruction: the game
                                         goes on inside it, where its zero tail runs as nops
        Evt_fallthrough(sce_event_NN);   no bytes: the event runs on into the next function, which
                                         must be sce_event_NN
        the commands of ev_cmds, and raw(bytes).
    A block holds the statements of an init / main script block. Bytes that are not in canonical form
    are written as raw(...); a section whose table cannot be read is const unsigned char
    sce_event_data[] = { ... };.
*/
typedef struct
{
    int state;
    int op;
    const char* name;
    const char* fmt;            /* operands after the opcode: b u8, c s8, w u16, s s16, e event (u8), x a zero byte */
} EvCmd;

static const EvCmd ev_cmds[] = {
    {0, 0x00, "Evt_nop", ""},
    {0, 0x01, "Evt_anim_begin", ""},
    {0, 0x02, "Evt_move_begin", ""},
    {0, 0x03, "Evt_move_resume", ""},
    {0, 0x04, "Evt_work_set", "bb"},
    {0, 0x05, "Evt_start", "bex"},
    {0, 0x08, "Evt_chain", "e"},
    {0, 0x09, "Evt_task_stop", "b"},
    {1, 0x80, "Anim_end", ""},
    {1, 0x81, "Anim_look_at", "b"},         /* flags; when (flags & 0xF) != 0 also x, y, z (s16) and the step (u16) */
    {1, 0x82, "Anim_look_off", ""},
    {1, 0x83, "Anim_walk", "bwwb"},
    {1, 0x84, "Anim_set", "bw"},
    {1, 0x85, "Anim_action", "bbb"},
    {1, 0x86, "Anim_stop", ""},
    {1, 0x87, "Anim_flags", "bw"},
    {1, 0x88, "Anim_timer", "xw"},
    {1, 0x89, "Anim_frame", "b"},
    {1, 0x8A, "Anim_frame_keep", "b"},
    {1, 0x8B, "Anim_end_keep", ""},
    {2, 0x01, "Move_end", ""},
    {2, 0x02, "Move_step", ""},
    {2, 0x03, "Move_turn", ""},
    {2, 0x04, "Move_step_turn", ""},
    {2, 0x05, "Move_speed", "ccc"},
    {2, 0x06, "Move_turn_speed", "ccc"},
    {2, 0x07, "Move_pos", "xsss"},
    {2, 0x08, "Move_byte_set", "bb"},
    {2, 0x09, "Move_hit_state", "b"},
    {2, 0x0A, "Move_field_set", "bs"},
    {2, 0x0B, "Move_dir", "xsss"},
};

#define N_EV_CMDS ((int)(sizeof(ev_cmds) / sizeof(ev_cmds[0])))

/* The byte of a command in the current game's dialect, -1 when the game has no such command. */
static int ev_byte(const EvCmd* c)
{
    if (g_game->evd == 2 && c->state == 1)
    {
        return c->op <= 0x86 ? c->op + 0x70 : -1;
    }
    if (g_game->evd == 2 && c->state == 2 && c->op == 0x0B)
    {
        return -1;
    }
    return c->op;
}

static const EvCmd* ev_cmd_at(int state, int b)
{
    int i;
    for (i = 0; i < N_EV_CMDS; i++)
    {
        if (ev_cmds[i].state == state && ev_byte(&ev_cmds[i]) == b)
        {
            return &ev_cmds[i];
        }
    }
    return NULL;
}

static const EvCmd* ev_cmd_named(const char* s)
{
    int i;
    for (i = 0; i < N_EV_CMDS; i++)
    {
        if (!strcmp(ev_cmds[i].name, s))
        {
            return &ev_cmds[i];
        }
    }
    return NULL;
}

static int ev_fmt_len(const char* f)
{
    int n = 1;
    for (; *f; f++)
    {
        n += (*f == 'w' || *f == 's') ? 2 : 1;
    }
    return n;
}

/* Control bytes, read before the state: F6..FF (F8..FF in the 1995-10-04 sample, F4..FF on the DS). */
static int ev_is_ctl(int b)
{
    return b >= (g_game->evd == 2 ? 0xF8 : g_game->evd == 3 ? 0xF4 : 0xF6);
}

/* Operands of an event command, in byte order; the current token follows the name. */
static int ev_args(Ps* p, Fn* f, const char* fmt, int first_done)
{
    int first = !first_done;
    for (; *fmt; fmt++)
    {
        long v;
        int ch = *fmt;
        if (ch == 'x')
        {
            buf_u8(&f->out, 0);
            continue;
        }
        if (!first && expect_p(p, ",") < 0)
        {
            return -1;
        }
        first = 0;
        if (ex_const(p, &v) < 0)
        {
            return -1;
        }
        if (ch == 'w' || ch == 's')
        {
            if (check_range(p, v, 2, "a 16-bit operand") < 0)
            {
                return -1;
            }
            buf_u16(&f->out, (int)(v & 0xFFFF));
        }
        else
        {
            if (ch == 'c' ? v < -128 || v > 127 : v < 0 || v > 255)
            {
                return perr(p, "value %ld out of range for a %s byte", v, ch == 'c' ? "signed" : "unsigned");
            }
            buf_u8(&f->out, (int)(v & 255));
        }
    }
    return 0;
}

static int ev_stmt(Ps* p, Fn* f, int* fall);

/* An opcode call compiled on its own (Evt_op, the condition of do / while). */
static int ev_one_op(Ps* p, Fn* t)
{
    memset(t, 0, sizeof(*t));
    if (term(p, t) < 0)
    {
        buf_free(&t->out);
        return -1;
    }
    if (t->out.n > 253)
    {
        buf_free(&t->out);
        return perr(p, "the instruction is too long for an event");
    }
    return 0;
}

/* The statement map entries m0..end of a nested compile move by delta (their bytes went into the parent at delta). */
static void map_shift_to(Ps* p, int m0, int m1, int delta)
{
    int i;
    if (!p->cc || !p->cc->want_map)
    {
        return;
    }
    for (i = m0; i < m1 && i < p->cc->nmap; i++)
    {
        p->cc->map[i].off += delta;
    }
}

static int map_mark(Ps* p)
{
    return p->cc ? p->cc->nmap : 0;
}

static void map_shift(Ps* p, int m0, int delta)
{
    map_shift_to(p, m0, map_mark(p), delta);
}

/* Evt_scd { block { statements } ... } -> 06 len chain 00 00 */
static int ev_scd(Ps* p, Fn* f)
{
    Buf ch;
    int total;
    int m_all = map_mark(p);
    memset(&ch, 0, sizeof(ch));
    p->pos++;
    if (expect_p(p, "{") < 0)
    {
        return -1;
    }
    while (!is_p(p, "}"))
    {
        Fn in;
        if (CUR(p).kind != T_ID || strcmp(CUR(p).s, "block"))
        {
            buf_free(&ch);
            return perr(p, "expected 'block { ... }' in Evt_scd");
        }
        p->pos++;
        if (expect_p(p, "{") < 0)
        {
            buf_free(&ch);
            return -1;
        }
        memset(&in, 0, sizeof(in));
        in.map0 = map_mark(p);
        while (!is_p(p, "}"))
        {
            if (CUR(p).kind == T_EOF)
            {
                buf_free(&ch);
                buf_free(&in.out);
                return perr(p, "unterminated block");
            }
            if (stmt(p, &in) < 0)
            {
                buf_free(&ch);
                buf_free(&in.out);
                return -1;
            }
        }
        p->pos++;
        if (fn_fixes(p, &in) < 0)
        {
            buf_free(&ch);
            buf_free(&in.out);
            return -1;
        }
        map_shift(p, in.map0, 2 + ch.n + 2);     /* relative to the 06: header, chain so far, block length */
        buf_u16(&ch, in.out.n + 2);
        buf_put(&ch, in.out.p, in.out.n);
        buf_free(&in.out);
    }
    p->pos++;
    buf_u16(&ch, 0);
    total = 2 + ch.n;
    if (total - 1 > 255)
    {
        buf_free(&ch);
        return perr(p, "the Evt_scd chain is %d bytes long; at most 252 fit", ch.n);
    }
    map_shift(p, m_all, f->out.n);
    buf_u8(&f->out, 0x06);
    buf_u8(&f->out, total - 1);
    buf_put(&f->out, ch.p, ch.n);
    buf_free(&ch);
    return 0;
}

static int ev_stmt_(Ps* p, Fn* f, int* fall);

static int ev_stmt(Ps* p, Fn* f, int* fall)
{
    int rc;
    if (p->depth >= MAX_DEPTH)
    {
        return perr(p, "statements nested too deeply");
    }
    p->depth++;
    rc = ev_stmt_(p, f, fall);
    p->depth--;
    return rc;
}

static int ev_stmt_(Ps* p, Fn* f, int* fall)
{
    Tok* t = &CUR(p);
    const EvCmd* c;
    const char* s = t->s;
    if (t->kind == T_P && !strcmp(s, ";"))
    {
        p->pos++;
        return 0;
    }
    if (*fall)
    {
        return perr(p, "Evt_fallthrough must be the last statement of the event");
    }
    if (t->kind == T_P && !strcmp(s, "{"))
    {
        p->pos++;
        while (!is_p(p, "}"))
        {
            if (CUR(p).kind == T_EOF)
            {
                return perr(p, "unterminated block");
            }
            if (ev_stmt(p, f, fall) < 0)
            {
                return -1;
            }
        }
        p->pos++;
        return 0;
    }
    if (t->kind != T_ID)
    {
        return perr(p, "unexpected %s", t->kind == T_EOF ? "end of file" : s);
    }
    map_add(p, f);
    if (!strcmp(s, "for"))
    {
        long cnt;
        /* for (v = 0; v < COUNT; v++) */
        p->pos++;
        if (expect_p(p, "(") < 0)
        {
            return -1;
        }
        if (CUR(p).kind != T_ID)
        {
            return perr(p, "expected loop variable");
        }
        p->pos++;
        if (expect_p(p, "=") < 0)
        {
            return -1;
        }
        if (CUR(p).kind != T_NUM || CUR(p).val != 0)
        {
            return perr(p, "for loops must start at 0");
        }
        p->pos++;
        if (expect_p(p, ";") < 0 || CUR(p).kind != T_ID)
        {
            return perr(p, "expected 'v < COUNT'");
        }
        p->pos++;
        if (expect_p(p, "<") < 0 || ex_const(p, &cnt) < 0 || expect_p(p, ";") < 0)
        {
            return -1;
        }
        if (CUR(p).kind != T_ID)
        {
            return perr(p, "expected 'v++'");
        }
        p->pos++;
        if (expect_p(p, "++") < 0 || expect_p(p, ")") < 0 || check_range(p, cnt, 2, "for count") < 0)
        {
            return -1;
        }
        buf_u8(&f->out, 0xFA);
        buf_u8(&f->out, 0);
        buf_u16(&f->out, (int)(cnt & 0xFFFF));
        if (ev_stmt(p, f, fall) < 0)
        {
            return -1;
        }
        buf_u8(&f->out, 0xFB);
        return 0;
    }
    if (!strcmp(s, "do"))
    {
        Fn body;
        Fn cond;
        int mb = map_mark(p);
        int mc;
        memset(&body, 0, sizeof(body));
        p->pos++;
        if (ev_stmt(p, &body, fall) < 0)
        {
            buf_free(&body.out);
            return -1;
        }
        if (CUR(p).kind != T_ID || strcmp(CUR(p).s, "while"))
        {
            buf_free(&body.out);
            return perr(p, "expected 'while' after the do body");
        }
        p->pos++;
        mc = map_mark(p);
        if (expect_p(p, "(") < 0 || ev_one_op(p, &cond) < 0)
        {
            buf_free(&body.out);
            return -1;
        }
        if (expect_p(p, ")") < 0 || expect_p(p, ";") < 0)
        {
            buf_free(&body.out);
            buf_free(&cond.out);
            return -1;
        }
        map_shift_to(p, mb, mc, f->out.n + 2 + cond.out.n);
        map_shift(p, mc, f->out.n + 2);
        buf_u8(&f->out, 0xFC);
        buf_u8(&f->out, 2 + cond.out.n);
        buf_put(&f->out, cond.out.p, cond.out.n);
        buf_put(&f->out, body.out.p, body.out.n);
        buf_u8(&f->out, 0xFD);
        buf_free(&body.out);
        buf_free(&cond.out);
        return 0;
    }
    if (!strcmp(s, "return"))
    {
        p->pos++;
        buf_u8(&f->out, 0xFF);
        return expect_p(p, ";");
    }
    if (!strcmp(s, "raw"))
    {
        return st_raw(p, f);
    }
    if (!strcmp(s, "Evt_scd"))
    {
        return ev_scd(p, f);
    }
    if (!strcmp(s, "Evt_op"))
    {
        Fn o;
        long len;
        int mo = map_mark(p);
        p->pos++;
        if (expect_p(p, "(") < 0 || ev_one_op(p, &o) < 0)
        {
            return -1;
        }
        if (is_p(p, ","))
        {
            /* Evt_op(Op(...), len): the length byte as written (the bytes after it are read as event commands) */
            p->pos++;
            if (ex_const(p, &len) < 0)
            {
                buf_free(&o.out);
                return -1;
            }
            if (len < 0 || len > 255)
            {
                buf_free(&o.out);
                return perr(p, "value %ld out of range for the length byte", len);
            }
        }
        else
        {
            len = 2 + o.out.n;
        }
        if (expect_p(p, ")") < 0 || expect_p(p, ";") < 0)
        {
            buf_free(&o.out);
            return -1;
        }
        map_shift(p, mo, f->out.n + 2);
        buf_u8(&f->out, 0x07);
        buf_u8(&f->out, (int)len);
        buf_put(&f->out, o.out.p, o.out.n);
        while (len > 2 + o.out.n)
        {
            buf_u8(&f->out, 0);     /* a length byte beyond the instruction: zero bytes the game skips */
            len--;
        }
        buf_free(&o.out);
        return 0;
    }
    if (!strcmp(s, "Evt_wait_f4") || !strcmp(s, "Evt_wait_f5"))
    {
        if (g_game->evd != 3)
        {
            return perr(p, "'%s' is not available in %s event scripts", s, g_game->name);
        }
        buf_u8(&f->out, s[10] == '4' ? 0xF4 : 0xF5);
        p->pos++;
        return expect_p(p, "(") < 0 || expect_p(p, ")") < 0 || expect_p(p, ";") < 0 ? -1 : 0;
    }
    if (!strcmp(s, "Evt_wait_message") || !strcmp(s, "Evt_yield") || !strcmp(s, "Evt_sleep"))
    {
        long v = 0;
        int k = s[4];
        if (k == 'w' && g_game->evd == 2)
        {
            return perr(p, "'%s' is not available in %s event scripts", s, g_game->name);
        }
        p->pos++;
        if (expect_p(p, "(") < 0)
        {
            return -1;
        }
        if (k == 's' && (ex_const(p, &v) < 0 || check_range(p, v, 2, "sleep frames") < 0))
        {
            return -1;
        }
        if (expect_p(p, ")") < 0 || expect_p(p, ";") < 0)
        {
            return -1;
        }
        if (k == 'w')
        {
            buf_u8(&f->out, 0xF6);
            buf_u8(&f->out, 0xF7);
        }
        else if (k == 'y')
        {
            buf_u8(&f->out, 0xFE);
        }
        else
        {
            buf_u8(&f->out, 0xF8);
            buf_u8(&f->out, 0xF9);
            buf_u16(&f->out, (int)(v & 0xFFFF));
        }
        return 0;
    }
    if (!strcmp(s, "Evt_fallthrough"))
    {
        int idx;
        p->pos++;
        if (expect_p(p, "(") < 0)
        {
            return -1;
        }
        if (CUR(p).kind != T_ID || script_name(CUR(p).s, &idx) != 2)
        {
            return perr(p, "expected the event function the event runs into");
        }
        p->pos++;
        if (expect_p(p, ")") < 0 || expect_p(p, ";") < 0)
        {
            return -1;
        }
        *fall = idx + 1;
        return 0;
    }
    c = ev_cmd_named(s);
    if (!c)
    {
        return perr(p, "unknown event statement '%s'", s);
    }
    if (ev_byte(c) < 0)
    {
        return perr(p, "'%s' is not available in %s event scripts", s, g_game->name);
    }
    p->pos++;
    if (expect_p(p, "(") < 0)
    {
        return -1;
    }
    buf_u8(&f->out, ev_byte(c));
    if (c->state == 1 && c->op == 0x81)
    {
        long flags;
        if (ex_const(p, &flags) < 0 || check_range(p, flags, 1, "flags") < 0)
        {
            return -1;
        }
        buf_u8(&f->out, (int)(flags & 255));
        if (is_p(p, ","))
        {
            if (!(flags & 0xF))
            {
                return perr(p, "Anim_look_at takes a position only when (flags & 0xF) != 0");
            }
            if (ev_args(p, f, "sssw", 1) < 0)
            {
                return -1;
            }
        }
        else if (flags & 0xF)
        {
            return perr(p, "Anim_look_at with (flags & 0xF) != 0 takes x, y, z and the step");
        }
    }
    else if (ev_args(p, f, c->fmt, 0) < 0)
    {
        return -1;
    }
    return expect_p(p, ")") < 0 || expect_p(p, ";") < 0 ? -1 : 0;
}

/* Compiles the event function sce_event_idx; the current token is its '{'. */
static int ev_function(Ps* p, const Tok* nt, int idx, Prog* pr)
{
    EvBlk* eb = &pr->ev;
    Scr* s = &eb->s[idx];
    Fn f;
    int fall = 0;
    int m0 = map_mark(p);
    int i;
    if (s->present)
    {
        return err_at(p->file, nt->line, nt->col, nt->len, "script '%s' defined twice", nt->s);
    }
    if (expect_p(p, "{") < 0)
    {
        return -1;
    }
    memset(&f, 0, sizeof(f));
    while (!is_p(p, "}"))
    {
        if (CUR(p).kind == T_EOF)
        {
            buf_free(&f.out);
            return perr(p, "unterminated function '%s'", nt->s);
        }
        if (ev_stmt(p, &f, &fall) < 0)
        {
            buf_free(&f.out);
            return -1;
        }
    }
    s->line_last = CUR(p).line;
    p->pos++;
    s->d = f.out.p;
    s->len = f.out.n;
    s->present = 1;
    s->line = nt->line;
    s->col = nt->col;
    eb->fall[idx] = fall;
    eb->order[eb->norder++] = idx;
    for (i = m0; p->cc && i < p->cc->nmap; i++)
    {
        p->cc->map[i].blk = 2;
        p->cc->map[i].idx = idx;
    }
    return 0;
}

/* const void* sce_event_table[] = { sce_event_NN | 0, ... };  (the current token is '{') */
static int parse_ev_table(Ps* p, Prog* pr)
{
    EvBlk* eb = &pr->ev;
    if (eb->has_table)
    {
        return perr(p, "sce_event_table defined twice");
    }
    p->pos++;
    eb->ntable = 0;
    while (!is_p(p, "}"))
    {
        int idx;
        if (eb->ntable >= MAX_SCR)
        {
            return perr(p, "too many event table entries");
        }
        if (CUR(p).kind == T_NUM && CUR(p).val == 0)
        {
            idx = -1;
        }
        else if (CUR(p).kind != T_ID || script_name(CUR(p).s, &idx) != 2 || idx >= MAX_SCR)
        {
            return perr(p, "expected an event function name or 0 in sce_event_table");
        }
        p->pos++;
        eb->table[eb->ntable++] = idx;
        if (is_p(p, ","))
        {
            p->pos++;
        }
        else if (!is_p(p, "}"))
        {
            return perr(p, "expected ',' or '}' in sce_event_table");
        }
    }
    p->pos++;
    eb->has_table = 1;
    return expect_p(p, ";");
}

/* const unsigned char sce_event_data[] = { bytes };  (the current token is '{') */
static int parse_ev_data(Ps* p, Prog* pr)
{
    Buf b;
    memset(&b, 0, sizeof(b));
    p->pos++;
    while (!is_p(p, "}"))
    {
        long v;
        if (ex_const(p, &v) < 0 || check_range(p, v, 1, "event data byte") < 0)
        {
            buf_free(&b);
            return -1;
        }
        buf_u8(&b, (int)(v & 255));
        if (is_p(p, ","))
        {
            p->pos++;
        }
        else if (!is_p(p, "}"))
        {
            buf_free(&b);
            return perr(p, "expected ',' or '}' in sce_event_data");
        }
    }
    p->pos++;
    free(pr->ev.data);
    pr->ev.data = b.p;
    pr->ev.ndata = b.n;
    pr->ev.has_data = 1;
    return expect_p(p, ";");
}

/* The event section (table + events in source order) from the compiled event functions; empty when the source has none. */
static int assemble_events(EvBlk* e, Buf* out)
{
    int off[MAX_SCR];
    int start = out->n;
    int k;
    if (e->has_data)
    {
        if (e->has_table || e->norder)
        {
            return fail("sce_event_data replaces sce_event_table and the event functions");
        }
        buf_put(out, e->data, e->ndata);
        return 0;
    }
    if (!e->has_table)
    {
        return e->norder ? fail("the event functions need a sce_event_table") : 0;
    }
    for (k = 0; k < MAX_SCR; k++)
    {
        off[k] = -1;
    }
    for (k = 0; k < e->ntable; k++)
    {
        buf_put(out, "\0\0\0\0", 4);
    }
    for (k = 0; k < e->norder; k++)
    {
        int idx = e->order[k];
        off[idx] = out->n - start;
        e->s[idx].boff = off[idx];
        buf_put(out, e->s[idx].d, e->s[idx].len);
        if (e->fall[idx] && (k + 1 >= e->norder || e->order[k + 1] != e->fall[idx] - 1))
        {
            return fail("sce_event_%02d falls through into sce_event_%02d, which must follow it", idx, e->fall[idx] - 1);
        }
    }
    for (k = 0; k < e->ntable; k++)
    {
        int idx = e->table[k];
        if (idx >= 0)
        {
            if (off[idx] < 0)
            {
                return fail("sce_event_table entry %d: sce_event_%02d is not defined", k, idx);
            }
            wr32(out->p + start + 4 * k, (UINT)off[idx]);
        }
    }
    return 0;
}

/* Compiles the function whose name is the token at name_at; the current token is its '{'. */
static int compile_function(Ps* p, int name_at, Prog* pr)
{
    Fn f;
    int idx;
    const Tok* nt = name_at >= 0 ? &p->t[name_at] : &CUR(p);
    const char* name = name_at >= 0 ? nt->s : "";
    int blk = script_name(name, &idx);
    int i;
    Blk* b;
    Scr* s;
    memset(&f, 0, sizeof(f));
    f.map0 = p->cc ? p->cc->nmap : 0;
    if (blk < 0 || idx >= MAX_SCR)
    {
        return err_at(p->file, nt->line, nt->col, nt->len, "'%s' is not a script name (expected sce_init[_N] or sce_event_N)", name);
    }
    if (blk == 2)
    {
        return ev_function(p, nt, idx, pr);
    }
    b = &pr->b[blk];
    s = &b->s[idx];
    if (s->present)
    {
        return err_at(p->file, nt->line, nt->col, nt->len, "script '%s' defined twice", name);
    }
    if (expect_p(p, "{") < 0)
    {
        return -1;
    }
    while (!is_p(p, "}"))
    {
        if (CUR(p).kind == T_EOF)
        {
            buf_free(&f.out);
            return perr(p, "unterminated function '%s'", name);
        }
        if (stmt(p, &f) < 0)
        {
            buf_free(&f.out);
            return -1;
        }
    }
    s->line_last = CUR(p).line;
    p->pos++;
    if (fn_fixes(p, &f) < 0)
    {
        buf_free(&f.out);
        return -1;
    }
    s->d = f.out.p;
    s->len = f.out.n;
    s->present = 1;
    s->line = nt->line;
    s->col = nt->col;
    if (idx + 1 > b->count)
    {
        b->count = idx + 1;
    }
    if (p->cc)
    {
        for (i = f.map0; i < p->cc->nmap; i++)
        {
            p->cc->map[i].blk = blk;
            p->cc->map[i].idx = idx;
        }
    }
    return 0;
}

static int skip_balanced(Ps* p, const char* open, const char* close)
{
    int depth = 0;
    for (;;)
    {
        if (CUR(p).kind == T_EOF)
        {
            return perr(p, "unbalanced '%s'", open);
        }
        if (is_p(p, open))
        {
            depth++;
        }
        else if (is_p(p, close))
        {
            depth--;
            if (depth == 0)
            {
                p->pos++;
                return 0;
            }
        }
        p->pos++;
    }
}

static int parse_pad(Ps* p, Prog* pr, int blk)
{
    Buf b;
    memset(&b, 0, sizeof(b));
    /* current token is '{' */
    p->pos++;
    while (!is_p(p, "}"))
    {
        long v;
        if (ex_const(p, &v) < 0 || check_range(p, v, 1, "pad byte") < 0)
        {
            buf_free(&b);
            return -1;
        }
        buf_u8(&b, (int)(v & 255));
        if (is_p(p, ","))
        {
            p->pos++;
        }
        else if (!is_p(p, "}"))
        {
            buf_free(&b);
            return perr(p, "expected ',' or '}' in pad bytes");
        }
    }
    p->pos++;
    free(pr->b[blk].pad);
    pr->b[blk].pad = b.p;
    pr->b[blk].padlen = b.n;
    pr->b[blk].has_pad = 1;
    return expect_p(p, ";");
}

/*
    With a diagnostic list the error of the last failing function is kept as a diagnostic and the compile
    goes on after the damaged function or #define; returns 1 when it may go on, 0 when it must stop.
*/
static int cc_recover(Ps* p)
{
    Cc* cc = p->cc;
    if (!cc || !cc->dg)
    {
        return 0;
    }
    diag_from_err(cc->dg, p->file);
    cc->nerr++;
    cc->last_serial = g_serial;
    if (cc->nerr >= SCD_MAX_DIAG - 1)
    {
        diag_add(cc->dg, SCD_SEV_NOTE, p->file, 0, 0, 0, "too many errors, the rest of the source was not checked");
        return 0;
    }
    return 1;
}

/*
    Compiles source text into the scripts of a Prog. Returns 0, or -1 when an error was found (the first
    one is in g_e; with cc->dg set every error is also in that list).
*/
static int compile_source(const char* src, const char* file, Prog* pr, Cc* cc)
{
    Ps p;
    int rc = 0;
    memset(pr, 0, sizeof(*pr));
    sym_reset();
    if (lex(src, &p, file) < 0)
    {
        if (cc && cc->dg)
        {
            diag_from_err(cc->dg, file);
            cc->nerr++;
        }
        return -1;
    }
    p.cc = cc;
    while (CUR(&p).kind != T_EOF)
    {
        Tok* t = &CUR(&p);
        if (t->kind == T_DEFINE)
        {
            char name[48];
            long v;
            p.pos++;
            if (CUR(&p).kind != T_ID)
            {
                rc = perr(&p, "expected a macro name");
            }
            else
            {
                strncpy(name, CUR(&p).s, sizeof(name) - 1);
                name[sizeof(name) - 1] = 0;
                p.pos++;
                if (ex_const(&p, &v) < 0)
                {
                    rc = -1;
                }
                else if (CUR(&p).kind != T_EOL)
                {
                    rc = perr(&p, "macro '%s' is not a constant expression", name);
                }
                else
                {
                    p.pos++;
                    sym_add(name, v, -1);
                    continue;
                }
            }
            if (!cc_recover(&p))
            {
                break;
            }
            rc = -1;
            while (CUR(&p).kind != T_EOF && CUR(&p).kind != T_EOL)
            {
                p.pos++;
            }
            if (CUR(&p).kind == T_EOL)
            {
                p.pos++;
            }
            continue;
        }
        if (t->kind == T_PRAGMA)
        {
            char want[40];
            snprintf(want, sizeof(want), "scd nopad %s", g_game->blk[1]);
            if (strstr(t->s, "scd nopad init"))
            {
                pr->b[0].has_pad = 1;
            }
            else if (strstr(t->s, want))
            {
                pr->b[1].has_pad = 1;
            }
            p.pos++;
            continue;
        }
        if (t->kind == T_ID && !strcmp(t->s, "enum"))
        {
            long next = 0;
            p.pos++;
            if (CUR(&p).kind == T_ID)
            {
                p.pos++;
            }
            if (expect_p(&p, "{") < 0)
            {
                rc = -1;
                break;
            }
            while (!is_p(&p, "}"))
            {
                char name[48];
                if (CUR(&p).kind != T_ID)
                {
                    rc = perr(&p, "expected an enumerator name");
                    break;
                }
                strncpy(name, CUR(&p).s, sizeof(name) - 1);
                name[sizeof(name) - 1] = 0;
                p.pos++;
                if (is_p(&p, "="))
                {
                    p.pos++;
                    if (ex_const(&p, &next) < 0)
                    {
                        rc = -1;
                        break;
                    }
                }
                sym_add(name, next++, -1);
                if (is_p(&p, ","))
                {
                    p.pos++;
                }
                else if (!is_p(&p, "}"))
                {
                    rc = perr(&p, "expected ',' or '}' in enum");
                    break;
                }
            }
            if (rc < 0)
            {
                break;
            }
            p.pos++;
            if (is_p(&p, ";"))
            {
                p.pos++;
            }
            continue;
        }
        /* declaration or definition: scan to the first '(' '[' or ';' */
        {
            char last[72] = "";
            int lastat = -1;
            while (CUR(&p).kind != T_EOF && !is_p(&p, "(") && !is_p(&p, "[") && !is_p(&p, ";") && !is_p(&p, "{"))
            {
                if (CUR(&p).kind == T_ID)
                {
                    strncpy(last, CUR(&p).s, sizeof(last) - 1);
                    lastat = p.pos;
                }
                p.pos++;
            }
            if (CUR(&p).kind == T_EOF)
            {
                rc = perr(&p, "unexpected end of file");
                break;
            }
            if (is_p(&p, ";"))
            {
                p.pos++;
            }
            else if (is_p(&p, "{"))
            {
                rc = perr(&p, "unexpected '{'");
                break;
            }
            else if (is_p(&p, "["))
            {
                int idx;
                int blk = -1;
                char padname[40];
                snprintf(padname, sizeof(padname), "sce_%s_pad", g_game->blk[1]);
                if (!strcmp(last, "sce_init_pad"))
                {
                    blk = 0;
                }
                else if (!strcmp(last, padname))
                {
                    blk = 1;
                }
                (void)idx;
                if (g_game->slot_ev && (!strcmp(last, "sce_event_table") || !strcmp(last, "sce_event_data")))
                {
                    if (skip_balanced(&p, "[", "]") < 0 || expect_p(&p, "=") < 0)
                    {
                        rc = -1;
                        break;
                    }
                    if (!is_p(&p, "{"))
                    {
                        rc = perr(&p, "expected '= { ... };'");
                        break;
                    }
                    if ((last[10] == 't' ? parse_ev_table(&p, pr) : parse_ev_data(&p, pr)) < 0)
                    {
                        rc = -1;
                        break;
                    }
                    continue;
                }
                if (skip_balanced(&p, "[", "]") < 0)
                {
                    rc = -1;
                    break;
                }
                if (blk >= 0)
                {
                    if (expect_p(&p, "=") < 0)
                    {
                        rc = -1;
                    }
                    else if (!is_p(&p, "{"))
                    {
                        rc = perr(&p, "expected '= { bytes };'");
                    }
                    else if (parse_pad(&p, pr, blk) < 0)
                    {
                        rc = -1;
                    }
                    if (rc < 0)
                    {
                        break;
                    }
                }
                else
                {
                    while (CUR(&p).kind != T_EOF && !is_p(&p, ";"))
                    {
                        p.pos++;
                    }
                    if (CUR(&p).kind != T_EOF)
                    {
                        p.pos++;
                    }
                }
            }
            else
            {
                if (skip_balanced(&p, "(", ")") < 0)
                {
                    rc = -1;
                    break;
                }
                if (is_p(&p, ";"))
                {
                    p.pos++;
                }
                else if (is_p(&p, "{"))
                {
                    int open = p.pos;
                    int map0 = cc ? cc->nmap : 0;
                    if (compile_function(&p, lastat, pr) < 0)
                    {
                        rc = -1;
                        if (cc)
                        {
                            cc->nmap = map0;
                        }
                        if (!cc_recover(&p) || CUR(&p).kind == T_EOF)
                        {
                            break;
                        }
                        p.pos = open;
                        if (skip_balanced(&p, "{", "}") < 0)
                        {
                            cc->last_serial = g_serial;
                            break;
                        }
                    }
                }
                else
                {
                    rc = perr(&p, "expected ';' or a function body");
                    break;
                }
            }
        }
    }
    free(p.t);
    sym_reset();
    if (rc < 0 && cc && cc->dg && g_serial != cc->last_serial)
    {
        diag_from_err(cc->dg, file);
        cc->nerr++;
        cc->last_serial = g_serial;
    }
    if (rc == 0 && cc && cc->nerr)
    {
        rc = -1;
    }
    return rc;
}

/* Build the bytes of one block (table + scripts + pad) from compiled scripts. */
static int assemble_block(Blk* b, Buf* out)
{
    int i;
    int start = out->n;
    int pos;
    if (g_game->chain)
    {
        /* chain: u16 length (prefix included) + script, ..., u16 0 */
        for (i = 0; i < b->count; i++)
        {
            if (!b->s[i].present)
            {
                return fail("script %d is missing (indices must be contiguous from 0)", i);
            }
            if (b->s[i].len + 2 > 0xFFFF)
            {
                return fail("script %d is larger than 64 KiB", i);
            }
            b->s[i].boff = out->n - start + 2;      /* the script itself, after its length */
            buf_u16(out, b->s[i].len + 2);
            buf_put(out, b->s[i].d, b->s[i].len);
        }
        buf_u16(out, 0);
        goto pad;
    }
    if (b->count == 0)
    {
        return 0;
    }
    pos = 2 * b->count;
    for (i = 0; i < b->count; i++)
    {
        if (!b->s[i].present)
        {
            return fail("script %d is missing (indices must be contiguous from 0)", i);
        }
        if (pos > 0xFFFF)
        {
            return fail("block is larger than 64 KiB");
        }
        b->s[i].boff = pos;
        buf_u16(out, pos);
        pos += b->s[i].len;
    }
    for (i = 0; i < b->count; i++)
    {
        buf_put(out, b->s[i].d, b->s[i].len);
    }
pad:
    /*
        The pad bytes are kept verbatim while the block stays 4-aligned (or when an explicit
        empty pad was requested); after an edit that breaks the alignment they become the
        first bytes of a fresh filler, zero-extended.
    */
    if (b->has_pad && (((out->n - start) + b->padlen) & 3) == 0)
    {
        buf_put(out, b->pad, b->padlen);
    }
    else if (b->has_pad && b->padlen == 0)
    {
        return 0;
    }
    else
    {
        int k = (-(out->n - start)) & 3;
        int j;
        for (j = 0; j < k; j++)
        {
            buf_u8(out, j < b->padlen ? b->pad[j] : 0);
        }
    }
    if (out->n - start > 0xFFFF)
    {
        return fail("block is larger than 64 KiB");
    }
    return 0;
}

/* ---------------------------------------------------------------- decoding */

typedef struct
{
    int pos;
    int op;
    int len;
    int logic;
} Term;

typedef struct
{
    int pos;
    int op;
    int len;
    int canon;
    int nterm;
    int condlen;
    Term term[MAX_TERM];
} Insn;

static int field_val(const UCHAR* d, const Field* f, int pos)
{
    if (f->size == 1)
    {
        return f->kind == 's' ? (int)(signed char)d[pos + f->off] : d[pos + f->off];
    }
    return f->kind == 's' ? rds16(d + pos + f->off) : rd16(d + pos + f->off);
}

static int decode_one(const UCHAR* d, int pos, int end, Insn* in, int allow_ctl);

/* While/Edwhile condition area: first term bare, further terms preceded by a u16 logic word. */
static int parse_area(const UCHAR* d, Insn* in, int area, int end)
{
    int q = area;
    int limit = area + in->condlen;
    in->nterm = 0;
    while (q < limit)
    {
        int logic = 0;
        Insn t;
        if (in->nterm >= MAX_TERM)
        {
            return -1;
        }
        if (in->nterm > 0)
        {
            if (q + 2 > limit)
            {
                return -1;
            }
            logic = rd16(d + q);
            q += 2;
        }
        if (decode_one(d, q, limit < end ? limit : end, &t, 0) < 0 || !t.canon)
        {
            return -1;
        }
        in->term[in->nterm].pos = q;
        in->term[in->nterm].op = t.op;
        in->term[in->nterm].len = t.len;
        in->term[in->nterm].logic = logic;
        in->nterm++;
        q += t.len;
    }
    return (q == limit && in->nterm >= 1) ? 0 : -1;
}

static int decode_one(const UCHAR* d, int pos, int end, Insn* in, int allow_ctl)
{
    const OpInfo* o;
    int i;
    memset(in, 0, sizeof(*in));
    if (pos >= end)
    {
        return -1;
    }
    {
        int idx = g_game->variant ? g_game->variant(d, pos, end) : -1;
        if (idx == -2)
        {
            return -1;
        }
        o = &g_ops[idx >= 0 ? idx : d[pos]];
    }
    if (!o->valid)
    {
        return -1;
    }
    in->pos = pos;
    in->op = o->op;
    in->canon = 1;
    if (o->op == OP_WHILE || o->op == OP_EDWHILE)
    {
        int hdr = o->op == OP_WHILE ? 4 : 2;
        if (!allow_ctl || pos + hdr > end)
        {
            return -1;
        }
        in->condlen = d[pos + 1];
        in->len = hdr + in->condlen;
        if (pos + in->len > end)
        {
            return -1;
        }
        return parse_area(d, in, pos + hdr, end);
    }
    if (is_ctl_op(o->op) && !allow_ctl)
    {
        return -1;
    }
    in->len = o->len;
    if (g_game->tail)
    {
        const unsigned char* q;
        for (q = g_game->tail; *q != 0xFF; q++)
        {
            if (*q == o->op)
            {
                in->len = end - pos;
                in->canon = 0;
                return in->len >= o->len ? 0 : -1;
            }
        }
    }
    if (pos + in->len > end)
    {
        return -1;
    }
    for (i = 0; i < o->nf; i++)
    {
        const Field* f = &o->f[i];
        if (f->kind == 'x')
        {
            int v = f->size == 1 ? d[pos + f->off] : rd16(d + pos + f->off);
            if (v != f->cv)
            {
                in->canon = 0;
            }
        }
    }
    return 0;
}

/* Branch target of a control opcode, or -1. Bases follow the DS handlers. */
static int insn_target(const UCHAR* d, const Insn* in)
{
    int p = in->pos;
    int op = in->op;
    if (op == OP_IFEL) return p + g_game->ifel_hdr + ctl_len(d, p);
    if (op == OP_ELSE) return p + ctl_len(d, p);
    if (op == OP_FOR) return p + 6 + rds16(d + p + 2);
    if (op == OP_WHILE) return p + 4 + rds16(d + p + 2);
    if (op == OP_DO) return p + 4 + rds16(d + p + 2);
    if (op == OP_SWITCH) return p + 4 + rd16(d + p + 2);
    if (op == OP_CASE) return p + 6 + rd16(d + p + 2);
    if (op == OP_GOTO) return p + rds16(d + p + 4);
    return -1;
}

/*
    Decode [s, e) into instructions. With until_term, e is only a limit: the script ends at the
    first Evt_end that lies at or beyond every branch target seen so far.
*/
static int decode_script(const UCHAR* d, int s, int e, int until_term, Insn** out, int* nout, int* endpos)
{
    int cap = 64;
    int n = 0;
    int pos = s;
    int maxt = 0;
    Insn* a = (Insn*)xrealloc(NULL, (size_t)cap * sizeof(Insn));
    while (pos < e)
    {
        Insn* in;
        int t;
        if (n >= cap)
        {
            cap *= 2;
            a = (Insn*)xrealloc(a, (size_t)cap * sizeof(Insn));
        }
        in = &a[n];
        if (decode_one(d, pos, e, in, 1) < 0)
        {
            free(a);
            return fail("undecodable opcode 0x%02X at 0x%X", d[pos], pos);
        }
        n++;
        t = insn_target(d, in);
        if (t > maxt)
        {
            maxt = t;
        }
        pos += in->len;
        if (until_term && in->op == OP_EVT_END && pos >= maxt)
        {
            *out = a;
            *nout = n;
            *endpos = pos;
            return 0;
        }
    }
    if (until_term)
    {
        free(a);
        return fail("script has no terminating Evt_end");
    }
    *out = a;
    *nout = n;
    *endpos = pos;
    return 0;
}

/* ---------------------------------------------------------- structure builder */

enum
{
    N_OP,
    N_RAW,
    N_IF,
    N_WHILE,
    N_DO,
    N_FOR,
    N_SWITCH,
    N_CASE,
    N_DEFAULT,
    N_GOTO,
    N_GOTOX,
    N_JUMP              /* RE1 Ifel_ck / Else_ck written as a single instruction (flat script) */
};

typedef struct Node Node;

typedef struct
{
    Node** a;
    int n;
    int cap;
    int endpos;
} NList;

struct Node
{
    int kind;
    int pos;
    int ins;
    long val;
    int target;
    int nterm;
    int has_else;
    Term term[MAX_TERM];
    NList body;
    NList els;
};

typedef struct
{
    const UCHAR* d;
    Insn* ins;
    int n;
    int i;
    int ntgt;
    int depth;
    int tgt[1024];
} PS;

static Node* node_new(int kind, int pos)
{
    Node* nd = (Node*)ar_alloc(sizeof(Node));
    nd->kind = kind;
    nd->pos = pos;
    return nd;
}

static void nl_push(NList* l, Node* nd)
{
    if (l->n >= l->cap)
    {
        int c = l->cap ? l->cap * 2 : 8;
        Node** a = (Node**)ar_alloc((size_t)c * sizeof(Node*));
        if (l->n)
        {
            memcpy(a, l->a, (size_t)l->n * sizeof(Node*));
        }
        l->a = a;
        l->cap = c;
    }
    l->a[l->n++] = nd;
}

static int parse_seq(PS* s, NList* out, int limit);

static int need_canon(const Insn* in)
{
    return in->canon ? 0 : fail("non-canonical control opcode 0x%02X at 0x%X", in->op, in->pos);
}

static int terms_ok(const Node* nd)
{
    int i;
    for (i = 1; i < nd->nterm; i++)
    {
        if (nd->term[i].logic > 1)
        {
            return fail("condition logic word %d is not && or ||", nd->term[i].logic);
        }
    }
    return 0;
}

static int parse_if(PS* s, NList* out)
{
    Insn* in = &s->ins[s->i];
    int target;
    Node* nd;
    Insn* c;
    if (need_canon(in) < 0)
    {
        return -1;
    }
    target = insn_target(s->d, in);
    nd = node_new(N_IF, in->pos);
    s->i++;
    while (s->i < s->n && (is_pred_op(s->ins[s->i].op) || s->ins[s->i].op == OP_WORK_COPY) && s->ins[s->i].canon
           && nd->nterm < MAX_TERM)
    {
        Insn* t = &s->ins[s->i++];
        nd->term[nd->nterm].pos = t->pos;
        nd->term[nd->nterm].op = t->op;
        nd->term[nd->nterm].len = t->len;
        nd->term[nd->nterm].logic = 0;
        nd->nterm++;
    }
    /* Work_copy only joins the condition when a predicate follows it (it patches that operand). */
    while (nd->nterm > 0 && nd->term[nd->nterm - 1].op == OP_WORK_COPY)
    {
        nd->nterm--;
        s->i--;
    }
    if (parse_seq(s, &nd->body, -1) < 0)
    {
        return -1;
    }
    if (s->i >= s->n)
    {
        return fail("if at 0x%X is not closed", nd->pos);
    }
    c = &s->ins[s->i];
    if (c->op == OP_ENDIF)
    {
        if (need_canon(c) < 0 || c->pos + 2 != target)
        {
            return fail("Endif at 0x%X does not match if at 0x%X", c->pos, nd->pos);
        }
        nd->body.endpos = c->pos;
        s->i++;
    }
    else if (c->op == OP_ELSE)
    {
        int e;
        if (need_canon(c) < 0 || c->pos + g_game->ifel_hdr != target)
        {
            return fail("Else_ck at 0x%X does not match if at 0x%X", c->pos, nd->pos);
        }
        e = insn_target(s->d, c);
        nd->body.endpos = c->pos;
        nd->has_else = 1;
        s->i++;
        if (parse_seq(s, &nd->els, e - g_game->else_trailer) < 0)
        {
            return -1;
        }
        if (g_game->else_trailer)
        {
            if (s->i + 1 >= s->n || s->ins[s->i].pos != e - 2 || s->ins[s->i].op != OP_NOP || s->ins[s->i + 1].op != OP_NOP
                || s->ins[s->i + 1].pos != e - 1)
            {
                return fail("else of 0x%X does not end with Nop, Nop", nd->pos);
            }
            s->i += 2;
        }
        nd->els.endpos = e - g_game->else_trailer;
    }
    else
    {
        return fail("if at 0x%X closed by opcode 0x%02X", nd->pos, c->op);
    }
    nl_push(out, nd);
    return 0;
}

static int parse_loop(PS* s, NList* out, int kind)
{
    Insn* in = &s->ins[s->i];
    Node* nd = node_new(kind, in->pos);
    Insn* c;
    int want = kind == N_WHILE ? OP_EWHILE : kind == N_DO ? 0 : OP_NEXT;
    int i;
    if (need_canon(in) < 0)
    {
        return -1;
    }
    nd->target = insn_target(s->d, in);
    if (kind == N_FOR)
    {
        nd->val = rds16(s->d + in->pos + 4);
    }
    if (kind == N_WHILE)
    {
        nd->nterm = in->nterm;
        for (i = 0; i < in->nterm; i++)
        {
            nd->term[i] = in->term[i];
        }
        if (terms_ok(nd) < 0)
        {
            return -1;
        }
    }
    s->i++;
    if (parse_seq(s, &nd->body, -1) < 0)
    {
        return -1;
    }
    if (s->i >= s->n)
    {
        return fail("loop at 0x%X is not closed", nd->pos);
    }
    c = &s->ins[s->i];
    if (kind == N_DO)
    {
        if (c->op != OP_EDWHILE || c->pos + c->len != nd->target)
        {
            return fail("do at 0x%X has no matching Edwhile", nd->pos);
        }
        nd->nterm = c->nterm;
        for (i = 0; i < c->nterm; i++)
        {
            nd->term[i] = c->term[i];
        }
        if (terms_ok(nd) < 0)
        {
            return -1;
        }
    }
    else if (c->op != want || need_canon(c) < 0 || c->pos + 2 != nd->target)
    {
        return fail("loop at 0x%X has no matching end", nd->pos);
    }
    nd->body.endpos = c->pos;
    s->i++;
    nl_push(out, nd);
    return 0;
}

static int parse_switch(PS* s, NList* out)
{
    Insn* in = &s->ins[s->i];
    Node* nd = node_new(N_SWITCH, in->pos);
    NList* cur = &nd->body;
    int pending = -1;
    if (need_canon(in) < 0)
    {
        return -1;
    }
    nd->target = insn_target(s->d, in);
    nd->val = s->d[in->pos + 1];
    s->i++;
    for (;;)
    {
        Insn* c;
        if (parse_seq(s, cur, -1) < 0)
        {
            return -1;
        }
        if (s->i >= s->n)
        {
            return fail("switch at 0x%X is not closed", nd->pos);
        }
        c = &s->ins[s->i];
        if (c->op != OP_CASE && c->op != OP_DEFAULT && c->op != OP_ESWITCH)
        {
            return fail("switch at 0x%X closed by opcode 0x%02X", nd->pos, c->op);
        }
        if (need_canon(c) < 0)
        {
            return -1;
        }
        if (pending >= 0 && c->pos != pending)
        {
            return fail("case target mismatch at 0x%X", c->pos);
        }
        if (cur != &nd->body)
        {
            cur->endpos = c->pos;
        }
        if (c->op == OP_ESWITCH)
        {
            if (c->pos + 2 != nd->target)
            {
                return fail("Eswitch at 0x%X does not match switch at 0x%X", c->pos, nd->pos);
            }
            nd->body.endpos = c->pos;
            s->i++;
            break;
        }
        {
            Node* cn = node_new(c->op == OP_CASE ? N_CASE : N_DEFAULT, c->pos);
            if (c->op == OP_CASE)
            {
                cn->val = rds16(s->d + c->pos + 4);
                pending = insn_target(s->d, c);
            }
            else
            {
                pending = -1;
            }
            nl_push(&nd->body, cn);
            cur = &cn->body;
            s->i++;
        }
    }
    nl_push(out, nd);
    return 0;
}

static int parse_seq_(PS* s, NList* out, int limit);

static int parse_seq(PS* s, NList* out, int limit)
{
    int rc;
    if (s->depth >= MAX_DEPTH)
    {
        return fail("control flow nested more than %d levels", MAX_DEPTH);
    }
    s->depth++;
    rc = parse_seq_(s, out, limit);
    s->depth--;
    return rc;
}

static int parse_seq_(PS* s, NList* out, int limit)
{
    while (s->i < s->n)
    {
        Insn* in = &s->ins[s->i];
        Node* nd;
        if (limit >= 0)
        {
            if (in->pos == limit)
            {
                return 0;
            }
            if (in->pos > limit)
            {
                return fail("else block overruns its end at 0x%X", in->pos);
            }
        }
        if (in->op == OP_ENDIF || in->op == OP_ELSE || in->op == OP_NEXT || in->op == OP_EWHILE
            || in->op == OP_EDWHILE || in->op == OP_CASE || in->op == OP_DEFAULT || in->op == OP_ESWITCH)
        {
            return 0;
        }
        else if (in->op == OP_IFEL)
        {
            if (parse_if(s, out) < 0)
            {
                return -1;
            }
        }
        else if (in->op == OP_FOR)
        {
            if (parse_loop(s, out, N_FOR) < 0)
            {
                return -1;
            }
        }
        else if (in->op == OP_WHILE)
        {
            if (parse_loop(s, out, N_WHILE) < 0)
            {
                return -1;
            }
        }
        else if (in->op == OP_DO)
        {
            if (parse_loop(s, out, N_DO) < 0)
            {
                return -1;
            }
        }
        else if (in->op == OP_SWITCH)
        {
            if (parse_switch(s, out) < 0)
            {
                return -1;
            }
        }
        else if (in->op == OP_GOTO)
        {
            nd = node_new(N_GOTO, in->pos);
            nd->ins = s->i;
            if (!in->canon)
            {
                nd->kind = N_RAW;
            }
            else
            {
                nd->target = insn_target(s->d, in);
                if (s->d[in->pos + 1] != 0xFF || s->d[in->pos + 2] != 0xFF)
                {
                    nd->kind = N_GOTOX;
                }
                if (s->ntgt >= 1024)
                {
                    return fail("too many goto targets");
                }
                s->tgt[s->ntgt++] = nd->target;
            }
            nl_push(out, nd);
            s->i++;
        }
        else
        {
            if (in->op == OP_WHILE || in->op == OP_EDWHILE)
            {
                return fail("stray condition opcode");
            }
            nd = node_new(in->canon ? N_OP : N_RAW, in->pos);
            nd->ins = s->i;
            nl_push(out, nd);
            s->i++;
        }
    }
    return 0;
}

/*
    RE1 games only (byte offsets, no goto): a script whose if / else does not nest, one node per
    instruction. Ifel_ck and Else_ck become jumps to labels; Endif and the condition terms are written
    like any other instruction. A target that is not an instruction start of the script gets no label,
    so the compile check fails and the script stays raw.
*/
static int flat_allowed(void)
{
    return OP_GOTO < 0 && g_game->len_size == 1;
}

static int parse_flat(PS* s, NList* out)
{
    for (s->i = 0; s->i < s->n; s->i++)
    {
        Insn* in = &s->ins[s->i];
        Node* nd;
        if (in->op == OP_IFEL || in->op == OP_ELSE)
        {
            nd = node_new(N_JUMP, in->pos);
            nd->target = insn_target(s->d, in);
            if (s->ntgt >= 1024)
            {
                return fail("too many jump targets");
            }
            s->tgt[s->ntgt++] = nd->target;
        }
        else if (in->op != OP_ENDIF && is_ctl_op(in->op))
        {
            return fail("control opcode 0x%02X at 0x%X", in->op, in->pos);
        }
        else
        {
            nd = node_new(in->canon ? N_OP : N_RAW, in->pos);
        }
        nd->ins = s->i;
        nl_push(out, nd);
    }
    return 0;
}

/* ------------------------------------------------------------------ printing */

typedef struct
{
    Buf* out;
    const UCHAR* d;
    int base;
    int blk;
    int nscr[2];
    PS* ps;
    char done[1024];
} PR;

static int is_target(const PR* pr, int pos)
{
    int i;
    for (i = 0; i < pr->ps->ntgt; i++)
    {
        if (pr->ps->tgt[i] == pos)
        {
            return 1;
        }
    }
    return 0;
}

/* The buffers that take a script function name hold at least this many characters. */
#define SCRIPT_NAME_CAP 24

static void script_fn_name(char* buf, int blk, int idx)
{
    if (blk == 0 && idx == 0)
    {
        snprintf(buf, SCRIPT_NAME_CAP, "sce_%s", g_game->blk[0]);
    }
    else
    {
        snprintf(buf, SCRIPT_NAME_CAP, "sce_%s_%02d", g_game->blk[blk], idx);
    }
}

static void label_before(PR* pr, int pos, int indent, int at_end)
{
    int i;
    for (i = 0; i < pr->ps->ntgt; i++)
    {
        if (pr->ps->tgt[i] == pos && !pr->done[i])
        {
            int j;
            for (j = 0; j < pr->ps->ntgt; j++)
            {
                if (pr->ps->tgt[j] == pos)
                {
                    pr->done[j] = 1;
                }
            }
            buf_indent(pr->out, indent > 0 ? indent - 1 : 0);
            buf_fmt(pr->out, "L_%04X:%s\n", pos - pr->base, at_end ? " ;" : "");
            return;
        }
    }
}

/* ------------------------------------------------------------ naming of values */

/*
    Which operands get names. Each row binds an operand of one or more opcodes to a constant
    group of the headers (the "// @scd" tag) and a rule:

        E   the value equals one member of an enum group
        M   a flags group: one member, or members OR'ed together that cover every bit of the value
        PARTS   Work_kind of the sprite opcodes: a work kind, or a body-part base | part index
        SUPER   a matrix owner (SUPER_KIND base) | number
        SUBPART SUPER_SUB_PART | part number, in Work_no of Super_set and Super_on
        SEWORK  Se_on Work_type: a work kind | (number << 8)
        DOOR    Door_type: a door model, | DOOR_NOBU2
        BIT     the bit index of Ck and Set: BIT(name) of the FLAG.H mask, or a ZAPPING_EVENT_n
                name for FLAG_ZAPPING
        AOT     the payload of a SCE_FLAG_CHG trigger area (bank, bit, Set operator)

    A value that no name covers stays a number, and so does every negative value of a signed
    operand. Names are only printed; the compiler resolves them like any other symbol, and every
    decompiled script is compiled again before it is written, so a name that did not give the
    same bytes would turn into a raw script instead of a wrong name.
*/

enum
{
    R_ENUM = 1,
    R_MASK,
    R_PARTS,
    R_SUPER,
    R_SUBPART,
    R_SEWORK,
    R_DOOR,
    R_BIT,
    R_AOTBANK,
    R_AOTBIT,
    R_AOTSET
};

typedef struct ParamUse
{
    const char* ops;
    const char* field;
    const char* group;
    int rule;
} ParamUse;

#define AOT_ALL     "Aot_set,Aot_set_4p,Door_aot_set,Door_aot_set_4p,Item_aot_set,Item_aot_set_4p,Item_aot_set2,Aot_reset"
#define AOT_DATA    "Aot_set,Aot_set_4p,Aot_reset"
#define ITEM_AOT    "Item_aot_set,Item_aot_set_4p,Item_aot_set2"
#define DOOR_AOT    "Door_aot_set,Door_aot_set_4p"
#define ESPR_ON     "Sce_espr_on,Sce_espr_on2,Sce_espr3d_on,Sce_espr3d_on2,Sce_espr_kill,Sce_espr_control"

static const ParamUse g_use[] = {
    {"Ck", "Flag", "FLAG_BANK", R_ENUM},
    {"Ck", "Bit", NULL, R_BIT},
    {"Ck", "OnOff", "ONOFF", R_ENUM},
    {"Set", "Flag", "FLAG_BANK", R_ENUM},
    {"Set", "Bit", NULL, R_BIT},
    {"Set", "Operator", "SET_OP", R_ENUM},
    {"Cmp", "Flag", "SCE_VAR", R_ENUM},
    {"Cmp", "Operator", "CMP", R_ENUM},
    {"Save", "Flag", "SCE_VAR", R_ENUM},
    {"Copy", "Flag0", "SCE_VAR", R_ENUM},
    {"Copy", "Flag1", "SCE_VAR", R_ENUM},
    {"Calc", "Flag", "SCE_VAR", R_ENUM},
    {"Calc", "Operator", "CALC", R_ENUM},
    {"Calc2", "Flag0", "SCE_VAR", R_ENUM},
    {"Calc2", "Flag1", "SCE_VAR", R_ENUM},
    {"Calc2", "Operator", "CALC", R_ENUM},
    {"Work_copy", "Work_no", "SCE_VAR", R_ENUM},
    {"Member_set,Member_set2,Member_copy,Member_cmp,Member_calc,Member_calc2", "Member", "MEMBER", R_ENUM},
    {"Member_set2,Member_copy", "Flag", "SCE_VAR", R_ENUM},
    {"Member_calc2", "Work_no", "SCE_VAR", R_ENUM},
    {"Member_cmp,Sce_Item_cmp", "Operator", "CMP", R_ENUM},
    {"Member_calc,Member_calc2", "Operator", "CALC", R_ENUM},
    {AOT_ALL, "Id", "SCE_ID", R_ENUM},
    {AOT_ALL, "Type", "SCE_TYPE", R_MASK},
    {AOT_DATA, "Data0", NULL, R_AOTBANK},
    {AOT_DATA, "Data1", NULL, R_AOTBIT},
    {AOT_DATA, "Data2", NULL, R_AOTSET},
    {ITEM_AOT, "Action", "ITEM_ACTION", R_MASK},
    {DOOR_AOT, "Door_type", NULL, R_DOOR},
    {DOOR_AOT, "Key_type", "DOOR_KEY", R_ENUM},
    {"Obj_model_set", "Id", "OM_ID", R_ENUM},
    {"Obj_model_set", "Be_flg", "OM_BE", R_MASK},
    {"Obj_model_set", "Attribute", "OM_ATTR", R_MASK},
    {"Obj_model_set", "Super", NULL, R_SUPER},
    {"Work_set,Kage_set", "Work_type", "WORK_KIND", R_ENUM},
    {"Sce_espr_task", "Work_kind", "WORK_KIND", R_ENUM},
    {"Speed_set", "Spd_type", "SPEED", R_ENUM},
    {"Se_on", "VAB", "SE_VAB", R_ENUM},
    {"Se_on", "Work_type", NULL, R_SEWORK},
    {ESPR_ON, "Work_kind", NULL, R_PARTS},
    {"Parts_set", "Work_type", "PARTS_FIELD", R_ENUM},
    {"Super_set,Super_on", "Work_type", NULL, R_SUPER},
    {"Super_set,Super_on", "Work_no", NULL, R_SUBPART},
    {"Plc_motion,Plc_dest", "Routine_0", "PLC_ROUTINE", R_ENUM},
    {"Plc_gun", "Routine_1", "PLC_ROUTINE", R_ENUM},
    {"Plc_motion", "Sce_flg", "SCE_FLG", R_MASK},
    {"Plc_flg", "Operator", "PLC_FLG", R_ENUM},
    {"Plc_flg", "Num", "SCE_FLG", R_MASK},
    {"Plc_neck", "Neck_flg", "PLC_NECK", R_ENUM},
    {"Plc_rot", "Free_no", "PLC_ROT", R_ENUM},
    {"Sce_bgm_control", "Work_no", "BGM_CH", R_ENUM},
    {"Sce_bgm_control", "Op", "BGM_OP", R_ENUM},
    {"Sce_bgm_control", "Data0", "BGM_PROG", R_ENUM},
    {"Sce_bgmtbl_set", "PANVT", "BGM_PAN", R_MASK},
    {"Sce_fade_set", "Mask_rgb", "FADE_MASK", R_MASK},
    {"Sce_fade_set", "Hrate", "FADE_BLEND", R_ENUM},
    {"Xa_on", "Mode", "XA_MODE", R_ENUM},
    {"Sce_key_ck,Sce_trg_ck", "Mask", "KEY", R_MASK},
    {"Cut_auto,Flr_set", "OnOff", "ONOFF", R_ENUM},
    {"Evt_exec", "Task_level", "TASK_LEVEL", R_ENUM}
};

#define NUSE_RE2 ((int)(sizeof(g_use) / sizeof(g_use[0])))

/* RE1: operands named from the groups of SCD_RE1.H; rows whose opcode or field a version lacks are skipped. */
static const ParamUse re1_use[] = {
    {"Ck,Set", "bank", "FLG_BANK", R_ENUM},
    {"Set,Sce_espr_control", "op", "SET_OP", R_ENUM},
    {"Byte_ck,Cmp,Item_count_ck,Obj_field_ck,Sce_work_ck", "compare", "CMP", R_ENUM},
    {"Sce_key_ck", "keys", "PAD", R_MASK},
    {"Aot_set,Aot_reset,Aot_arm,Aot_on,Sce_Item_get,Aot_type_set,Aot_masked_type_set", "type", "AOT_TYPE", R_ENUM},
    {"Sce_fade_set", "mask", "FADE_MASK", R_MASK},
    {"Mirror_set", "mode", "MIRROR", R_MASK},
    {"Se_on,Se_on6", "where", "SE_WHERE", R_ENUM},
    {"Player_dist_ck", "kind", "DIST_TARGET", R_ENUM},
    {"Obj_flag_set", "kind", "MODEL_TABLE", R_ENUM},
    {"Item_record_transfer", "mode", "ITEM_XFER", R_ENUM},
    {"Cut_auto", "lock", "ONOFF", R_ENUM},
    {"Used_item_ck,Picked_item_ck,Keep_Item_ck,Equipped_item_ck,Item_count_ck,Sce_Item_lost,Item_have_ck", "item", "ITEM", R_ENUM},
    {"Item_aot_set,Item_aot_set2", "item", "ITEM", R_ENUM},
    {"Door_aot_set", "key_item", "ITEM", R_ENUM},
    {"Sce_em_set,Sce_em_set2", "id", "EM_ID", R_ENUM},
    {"Sce_em_set,Sce_em_set2", "behavior", "BE", R_MASK}
};

#define NUSE_RE1 ((int)(sizeof(re1_use) / sizeof(re1_use[0])))

/* The 1995 samples: as re1_use, but their area handler tables differ from retail, so the types stay numbers. */
static const ParamUse re1s_use[] = {
    {"Ck,Set", "bank", "FLG_BANK", R_ENUM},
    {"Set", "op", "SET_OP", R_ENUM},
    {"Byte_ck,Cmp,Item_count_ck", "compare", "CMP", R_ENUM},
    {"Mirror_set", "mode", "MIRROR", R_MASK},
    {"Cut_auto", "lock", "ONOFF", R_ENUM}
};

#define NUSE_RE1S ((int)(sizeof(re1s_use) / sizeof(re1s_use[0])))
static const char* const re1_inc[] = {"SCD_RE1.H"};
#define NUSE     (g_game->nuse)

static int g_use_grp[128];

/* Attaches the rows of g_use to the fields of the opcode table. */
static void bind_uses(void)
{
    int u;
    for (u = 0; u < NUSE; u++)
    {
        const char* s = g_game->use[u].ops;
        while (*s)
        {
            char name[40];
            size_t k = 0;
            const OpInfo* o;
            int fi;
            int found = 0;
            while (*s && *s != ',' && k < sizeof(name) - 1)
            {
                name[k++] = *s++;
            }
            name[k] = 0;
            if (*s == ',')
            {
                s++;
            }
            o = find_op(name);
            if (!o && g_game->use != g_use)
            {
                continue;       /* RE1: this version has no such opcode */
            }
            if (!o)
            {
                scd_die("opcode %s of the naming table does not exist", name);
            }
            for (fi = 0; fi < o->nf; fi++)
            {
                if (o->f[fi].kind != 'x' && !strcmp(o->f[fi].name, g_game->use[u].field))
                {
                    g_ops[o->op].f[fi].use = u + 1;
                    found = 1;
                }
            }
            if (!found && g_game->use == g_use)
            {
                scd_die("%s has no field %s", name, g_game->use[u].field);
            }
        }
    }
}

/*
    Flag bit names. FLAG.H names the bits of the flag banks as masks, and the headers carry no group
    tags for them, so they are found by prefix. A row of g_flagrows says which bank the names of one
    prefix belong to and where the mask sits in the bank word:

        FLAG_SYSTEM      SYS_*          (1UL << n) of G.System_flg, bit index 31 - n
        FLAG_STATUS      STAT_*         (1UL << n) of G.Status_flg, bit index 31 - n
        FLAG_STOP        STOP_*         (1UL << n) of G.Stop_flg, bit index 31 - n
        FLAG_ROOM_ENEMY  ROOM_EF_*      (1U << n) of the low USHORT Room_enemy_flg, bit index 31 - n
        FLAG_ROOM_ENEMY  ROOM_PF_*      (1U << n) of the high USHORT Room_player_flg, bit index 15 - n
        FLAG_ZAPPING     ZAPPING_EVENT_*  the value is the bit index itself (Flg_ck on the 64-bit
                                          Zapping_flg uses the same index as Ck)

    A script writes a mask name as BIT(name), or BIT(name << 16) for the high half of a word, so that
    the argument of BIT is always the mask of the 32-bit word. The bank numbers come from FLAG_BANK
    in SCENARIO.H. The other banks have no names in the headers and stay numeric.
*/
#define SHIFT_INDEX (-1)

typedef struct
{
    const char* bank;
    const char* prefix;
    int shift;
} FlagRow;

static const FlagRow g_flagrows[] = {
    {"FLAG_SYSTEM", "SYS_", 0},
    {"FLAG_STATUS", "STAT_", 0},
    {"FLAG_STOP", "STOP_", 0},
    {"FLAG_ROOM_ENEMY", "ROOM_EF_", 0},
    {"FLAG_ROOM_ENEMY", "ROOM_PF_", 16},
    {"FLAG_ZAPPING", "ZAPPING_EVENT_", SHIFT_INDEX}
};

#define NFLAGROW    ((int)(sizeof(g_flagrows) / sizeof(g_flagrows[0])))
#define MAX_BANK    40
#define MAX_BITS    64

static int g_bitsym[MAX_BANK][MAX_BITS];
static unsigned char g_bitrow[MAX_BANK][MAX_BITS];

/* The bank and bit index of a FLAG.H name, from the row of its prefix. */
static int flag_sym_bit(int si, int row, int* bank, int* bit)
{
    const FlagRow* r = &g_flagrows[row];
    long b;
    unsigned long v = (unsigned long)g_sym[si].val & 0xFFFFFFFFUL;
    int idx;
    if (strncmp(g_sym[si].name, r->prefix, strlen(r->prefix)) || !sym_find(r->bank, &b) || b < 0 || b >= MAX_BANK)
    {
        return 0;
    }
    if (r->shift == SHIFT_INDEX)
    {
        idx = g_sym[si].val >= 0 && g_sym[si].val < MAX_BITS ? (int)g_sym[si].val : -1;
    }
    else if (r->shift && (v >> (32 - r->shift)))
    {
        idx = -1;
    }
    else
    {
        idx = scd_bit_of_mask((v << r->shift) & 0xFFFFFFFFUL);
    }
    if (idx < 0)
    {
        return 0;
    }
    *bank = (int)b;
    *bit = idx;
    return 1;
}

static int pow2_bit(long v)
{
    UINT u = (UINT)v;
    int n;
    if (u == 0 || (u & (u - 1)))
    {
        return -1;
    }
    for (n = 0; !(u & 1); n++)
    {
        u >>= 1;
    }
    return n;
}

/* Which row a name belongs to, or -1 when it is no flag bit name. */
static int flag_name_row(const char* name, int* bank, int* bit)
{
    int si = sym_lookup(name);
    int row;
    if (si < 0)
    {
        return -1;
    }
    for (row = 0; row < NFLAGROW; row++)
    {
        if (flag_sym_bit(si, row, bank, bit))
        {
            return row;
        }
    }
    return -1;
}

static void finish_headers(void)
{
    int i;
    int key;
    int u;
    g_nsym_builtin = g_nsym;
    memset(g_bitsym, 0, sizeof(g_bitsym));
    memset(g_bitrow, 0, sizeof(g_bitrow));
    key = group_get("KEY", 1);
    if (key >= 0)
    {
        g_grp[key].n = 0;
    }
    for (i = 0; i < g_nsym; i++)
    {
        const char* nm = g_sym[i].name;
        int row;
        int bank = 0;
        int bit = 0;
        for (row = 0; row < NFLAGROW; row++)
        {
            if (flag_sym_bit(i, row, &bank, &bit))
            {
                if (!g_bitsym[bank][bit])
                {
                    g_bitsym[bank][bit] = i + 1;
                    g_bitrow[bank][bit] = (unsigned char)row;
                }
                break;
            }
        }
        if (key >= 0 && row == NFLAGROW && !strncmp(nm, "KEY_", 4) && strcmp(nm, "KEY_NULL") && pow2_bit(g_sym[i].val) >= 0 && g_sym[i].grp < 0)
        {
            group_add(key, i);
        }
    }
    for (u = 0; u < NUSE; u++)
    {
        g_use_grp[u] = g_game->use[u].group ? group_find(g_game->use[u].group) : -1;
    }
    g_finished = g_nloaded;
    g_hdr_gen++;
}

/*
    Public interface for the flag bit names (also used by the front end). The names are those of the
    headers the last scd_load_headers or compile read. A bank is a FLAG_* number, a bit is the index
    that Ck and Set take (0-31 counted from the most significant bit of a word; 0-63 for FLAG_ZAPPING).
*/

static int load_emit_headers(const char* dir);

/* Loads SCENARIO.H, SCD_DEF.H (with FLAG.H) and SCD_OP.H; returns how many could not be found. */
int scd_load_headers_ex(const char* dir, ScdDiagList* dg)
{
    int missing;
    ScdDiagList* save;
    API_BEGIN(-1);
    save = g_sink;
    g_sink = dg;
    missing = load_emit_headers(dir);
    g_sink = save;
    API_END();
    return missing;
}

int scd_load_headers(const char* dir)
{
    return scd_load_headers_ex(dir, NULL);
}

/*
    The text that names a bit of a bank in a script: "BIT(STAT_CINESCO)", "BIT(ROOM_PF_LANDED << 16)",
    or "ZAPPING_EVENT_5" for a bank whose names are indexes. Returns 1, or 0 (out untouched) when the
    bit has no name.
*/
int scd_flag_bit_name(int bank, int bit, char* out, size_t cap)
{
    int si;
    int shift;
    int found = 0;
    API_BEGIN(0);
    if (bank >= 0 && bank < MAX_BANK && bit >= 0 && bit < MAX_BITS && (si = g_bitsym[bank][bit]) != 0)
    {
        found = 1;
        shift = g_flagrows[g_bitrow[bank][bit]].shift;
        if (shift == SHIFT_INDEX)
        {
            snprintf(out, cap, "%s", g_sym[si - 1].name);
        }
        else if (shift)
        {
            snprintf(out, cap, "BIT(%s << %d)", g_sym[si - 1].name, shift);
        }
        else
        {
            snprintf(out, cap, "BIT(%s)", g_sym[si - 1].name);
        }
    }
    API_END();
    return found;
}

/*
    Resolves a FLAG.H name (SYS_*, STAT_*, STOP_*, ROOM_EF_*, ROOM_PF_*, ZAPPING_EVENT_*) to its bank
    and bit index. *shift is the left shift a script applies to the name inside BIT() (0, or 16 for
    ROOM_PF_*), or -1 for a name that is already an index (ZAPPING_EVENT_*) and is written without
    BIT. Returns 1, or 0 for any other name.
*/
int scd_flag_name_bit(const char* name, int* bank, int* bit, int* shift)
{
    int row;
    API_BEGIN(0);
    row = name ? flag_name_row(name, bank, bit) : -1;
    if (row >= 0)
    {
        *shift = g_flagrows[row].shift;
    }
    API_END();
    return row >= 0;
}

/*
    Lists the names of a bank (bank -1: all banks) into out; returns how many exist (at most max are
    stored). mask is the mask of the 32-bit word (0x80000000 >> bit), 0 for the index names.
*/
int scd_flag_names(int bank, ScdFlagName* out, int max)
{
    int i;
    int n = 0;
    API_BEGIN(0);
    for (i = 0; i < g_nsym; i++)
    {
        int b;
        int bit;
        int row;
        for (row = 0; row < NFLAGROW; row++)
        {
            if (flag_sym_bit(i, row, &b, &bit))
            {
                if (bank < 0 || bank == b)
                {
                    if (out && n < max)
                    {
                        snprintf(out[n].name, sizeof(out[n].name), "%s", g_sym[i].name);
                        out[n].bank = b;
                        out[n].bit = bit;
                        out[n].shift = g_flagrows[row].shift;
                        out[n].mask = g_flagrows[row].shift == SHIFT_INDEX ? 0UL : scd_mask_of_bit(bit);
                    }
                    n++;
                }
                break;
            }
        }
    }
    API_END();
    return n;
}

static int name_enum(int g, long v, Buf* out)
{
    int i;
    if (g < 0)
    {
        return 0;
    }
    for (i = 0; i < g_grp[g].n; i++)
    {
        const Sym* s = &g_sym[g_grp[g].mem[i]];
        if (s->val == v)
        {
            buf_str(out, s->name);
            return 1;
        }
    }
    return 0;
}

static int popcount32(UINT v)
{
    int n = 0;
    while (v)
    {
        n += (int)(v & 1);
        v >>= 1;
    }
    return n;
}

/* One member, or members with disjoint bits, that together are exactly v. */
static int name_mask(int g, UINT v, Buf* out)
{
    int i;
    int used[64];
    UINT rem = v;
    Buf t;
    int first = 1;
    if (g < 0)
    {
        return 0;
    }
    if (name_enum(g, (long)v, out))
    {
        return 1;
    }
    if (!v)
    {
        return 0;
    }
    memset(&t, 0, sizeof(t));
    memset(used, 0, sizeof(used));
    while (rem)
    {
        int best = -1;
        int bestn = 0;
        for (i = 0; i < g_grp[g].n && i < 64; i++)
        {
            UINT m = (UINT)g_sym[g_grp[g].mem[i]].val;
            if (!used[i] && m && (m & ~rem) == 0 && popcount32(m) > bestn)
            {
                best = i;
                bestn = popcount32(m);
            }
        }
        if (best < 0)
        {
            buf_free(&t);
            return 0;
        }
        used[best] = 1;
        rem &= ~(UINT)g_sym[g_grp[g].mem[best]].val;
        buf_fmt(&t, "%s%s", first ? "" : " | ", g_sym[g_grp[g].mem[best]].name);
        first = 0;
    }
    buf_put(out, t.p, t.n);
    buf_free(&t);
    return 1;
}

static void put_num(Buf* b, long v)
{
    if (v < 10)
    {
        buf_fmt(b, "%ld", v);
    }
    else
    {
        buf_fmt(b, "0x%lX", v);
    }
}

typedef struct
{
    const UCHAR* d;
    int pos;
    const OpInfo* o;
} FCtx;

static int field_val(const UCHAR* d, const Field* f, int pos);

static int ctx_val(const FCtx* c, const char* field, int* v)
{
    int i;
    for (i = 0; i < c->o->nf; i++)
    {
        if (c->o->f[i].kind != 'x' && !strcmp(c->o->f[i].name, field))
        {
            *v = field_val(c->d, &c->o->f[i], c->pos);
            return 1;
        }
    }
    return 0;
}

static int flag_chg_area(const FCtx* c)
{
    int id;
    long chg;
    return ctx_val(c, "Id", &id) && sym_find("SCE_FLAG_CHG", &chg) && id == chg;
}

static int flag_chg_area_id(long id)
{
    long chg;
    return sym_find("SCE_FLAG_CHG", &chg) && id == chg;
}

/* True when the token at p->pos + ahead is of the given kind (and text, for a punctuator). */
static int tok_is(const Ps* p, int ahead, int kind, const char* s)
{
    const Tok* t;
    if (p->pos + ahead >= p->n)
    {
        return 0;
    }
    t = &p->t[p->pos + ahead];
    return t->kind == kind && (!s || !strcmp(t->s, s));
}

/*
    The bank an operand that carries a bit index belongs to: the Flag operand of Ck and Set, or the
    Data0 operand of a SCE_FLAG_CHG area. Returns 0 when the operand is no flag bit or the bank is
    not known.
*/
static int bit_bank(const FCtx* c, int rule, int* bank)
{
    if (rule == R_BIT)
    {
        return ctx_val(c, "Flag", bank);
    }
    return rule == R_AOTBIT && flag_chg_area(c) && ctx_val(c, "Data0", bank);
}

/*
    The compiler side of the flag bit names, called before the constant expression of such an operand
    is read. A FLAG.H mask name outside BIT() would silently become a wrong index, so it is refused,
    and so is a name of another bank than the operand's.
*/
static int check_flag_arg(Ps* p, const OpInfo* o, const UCHAR* rec, const Field* f)
{
    const ParamUse* u = &g_game->use[f->use - 1];
    FCtx c;
    int bank = 0;
    int nbank = 0;
    int nbit = 0;
    int shift = 0;
    int wrapped = 0;
    int wshift = 0;
    const Tok* t = &CUR(p);
    if (u->rule != R_BIT && u->rule != R_AOTBIT)
    {
        return 0;
    }
    if (t->kind == T_ID && !strcmp(t->s, "BIT") && tok_is(p, 1, T_P, "(") && p->pos + 2 < p->n && p->t[p->pos + 2].kind == T_ID)
    {
        int k = 3;
        t = &p->t[p->pos + 2];
        if (tok_is(p, k, T_P, "<<") && p->pos + k + 1 < p->n && p->t[p->pos + k + 1].kind == T_NUM)
        {
            wshift = (int)p->t[p->pos + k + 1].val;
            k += 2;
        }
        if (!tok_is(p, k, T_P, ")"))
        {
            return 0;
        }
        wrapped = 1;
    }
    else if (t->kind != T_ID || !(tok_is(p, 1, T_P, ",") || tok_is(p, 1, T_P, ")")))
    {
        return 0;
    }
    if (!scd_flag_name_bit(t->s, &nbank, &nbit, &shift))
    {
        return 0;
    }
    if (wrapped && shift == SHIFT_INDEX)
    {
        return perr_tok(p, t, "%s is already a bit index, write it without BIT()", t->s);
    }
    if (!wrapped && shift != SHIFT_INDEX)
    {
        return perr_tok(p, t, shift ? "%s is a mask, write BIT(%s << %d)" : "%s is a mask, write BIT(%s)", t->s, t->s, shift);
    }
    if (wrapped && wshift != shift)
    {
        return perr_tok(p, t, shift ? "%s sits in the high half of its word, write BIT(%s << %d)" : "%s needs no shift, write BIT(%s)", t->s, t->s, shift);
    }
    c.d = rec;
    c.pos = 0;
    c.o = o;
    if (bit_bank(&c, u->rule, &bank) && bank != nbank)
    {
        Buf have;
        Buf want;
        int rc;
        memset(&have, 0, sizeof(have));
        memset(&want, 0, sizeof(want));
        if (!name_enum(group_find("FLAG_BANK"), nbank, &have))
        {
            buf_fmt(&have, "bank %d", nbank);
        }
        if (!name_enum(group_find("FLAG_BANK"), bank, &want))
        {
            buf_fmt(&want, "bank %d", bank);
        }
        buf_u8(&have, 0);
        buf_u8(&want, 0);
        rc = perr_tok(p, t, "%s is a bit of %s, but this operand uses %s", t->s, (const char*)have.p, (const char*)want.p);
        buf_free(&have);
        buf_free(&want);
        return rc;
    }
    return 0;
}

/* Appends the name for value v of field f to out; returns 0 (and appends nothing) when there is none. */
static int name_value(const FCtx* c, const Field* f, int v, Buf* out)
{
    const ParamUse* u = &g_game->use[f->use - 1];
    int g = g_use_grp[f->use - 1];
    Buf t;
    int ok = 0;
    if (v < 0)
    {
        return 0;
    }
    memset(&t, 0, sizeof(t));
    switch (u->rule)
    {
    case R_ENUM:
        ok = name_enum(g, v, &t);
        break;
    case R_MASK:
        ok = name_mask(g, (UINT)v, &t);
        break;
    case R_PARTS:
        if (v < 0x80)
        {
            ok = name_enum(group_find("WORK_KIND"), v, &t);
        }
        else if (name_enum(group_find("WORK_PARTS"), v & 0xE0, &t))
        {
            ok = 1;
            if (v & 0x1F)
            {
                buf_str(&t, " | ");
                put_num(&t, v & 0x1F);
            }
        }
        break;
    case R_SUPER:
        if (name_enum(group_find("SUPER_KIND"), v & 0xC0, &t))
        {
            ok = 1;
            if (v & 0x3F)
            {
                buf_str(&t, " | ");
                put_num(&t, v & 0x3F);
            }
        }
        break;
    case R_SUBPART:
        {
            int kind = 0;
            if (v & 0x80 && ctx_val(c, "Work_type", &kind) && ((kind & 0xC0) == 0x40 || (kind & 0xC0) == 0x80) && name_enum(group_find("SUPER_SUB_PART"), 0x80, &t))
            {
                ok = 1;
                if (v & 0x7F)
                {
                    buf_str(&t, " | ");
                    put_num(&t, v & 0x7F);
                }
            }
        }
        break;
    case R_SEWORK:
        if (v <= 0x7FFF && (v & 0xFF) <= 4 && name_enum(group_find("WORK_KIND"), v & 0xFF, &t))
        {
            ok = 1;
            if (v >> 8)
            {
                buf_fmt(&t, " | (%d << 8)", v >> 8);
            }
        }
        break;
    case R_DOOR:
        if (name_enum(group_find("DOOR_TYPE"), v & 0x7F, &t))
        {
            ok = 1;
            if (v & 0x80)
            {
                buf_str(&t, " | ");
                ok = name_enum(group_find("DOOR_FLAG"), 0x80, &t);
            }
        }
        break;
    case R_AOTBANK:
        ok = flag_chg_area(c) && name_enum(group_find("FLAG_BANK"), v, &t);
        break;
    case R_AOTSET:
        ok = flag_chg_area(c) && name_enum(group_find("SET_OP"), v, &t);
        break;
    case R_BIT:
    case R_AOTBIT:
        {
            int bank = 0;
            char nm[80];
            if (bit_bank(c, u->rule, &bank) && scd_flag_bit_name(bank, v, nm, sizeof(nm)))
            {
                buf_str(&t, nm);
                ok = 1;
            }
        }
        break;
    default:
        break;
    }
    if (ok)
    {
        buf_put(out, t.p, t.n);
    }
    buf_free(&t);
    return ok;
}

/* RE1: the event scripts of the room being decompiled that are functions (the first table entry of each offset). */
static char g_ev_owner[256];

static void print_field(PR* pr, const OpInfo* o, const Field* f, int pos)
{
    int v = field_val(pr->d, f, pos);
    FCtx c;
    c.d = pr->d;
    c.pos = pos;
    c.o = o;
    if (f->kind == 'e' && g_game->slot_ev)
    {
        /* RE1: an event script number, written as its function when the room's event table has one */
        if (v >= 0 && v < 256 && g_ev_owner[v])
        {
            buf_fmt(pr->out, "sce_event_%02d", v);
        }
        else
        {
            buf_fmt(pr->out, "%d", v);
        }
        return;
    }
    if (f->kind == 'e')
    {
        if (v >= 0 && v < pr->nscr[pr->blk])
        {
            char nb[32];
            script_fn_name(nb, pr->blk, v);
            buf_str(pr->out, nb);
        }
        else
        {
            buf_fmt(pr->out, "%d", v);
        }
        return;
    }
    if (f->use && name_value(&c, f, v, pr->out))
    {
        return;
    }
    if (f->kind == 's' || v < 10)
    {
        buf_fmt(pr->out, "%d", v);
    }
    else
    {
        buf_fmt(pr->out, "0x%X", v);
    }
}

static void print_call(PR* pr, int pos, int op)
{
    const OpInfo* o = &g_ops[op];
    int i;
    int first = 1;
    buf_str(pr->out, o->name);
    buf_str(pr->out, "(");
    for (i = 0; i < o->nf; i++)
    {
        if (o->f[i].kind == 'x')
        {
            continue;
        }
        if (!first)
        {
            buf_str(pr->out, ", ");
        }
        first = 0;
        print_field(pr, o, &o->f[i], pos);
    }
    buf_str(pr->out, ")");
}

static void print_raw_bytes(PR* pr, int pos, int len, int indent)
{
    int i;
    buf_indent(pr->out, indent);
    buf_str(pr->out, "raw(");
    for (i = 0; i < len; i++)
    {
        buf_fmt(pr->out, "%s0x%02X", i ? ", " : "", pr->d[pos + i]);
    }
    buf_str(pr->out, ");\n");
}

static void print_terms(PR* pr, const Term* t, int n)
{
    int i;
    if (n == 0)
    {
        buf_str(pr->out, "1");
        return;
    }
    for (i = 0; i < n; i++)
    {
        if (i)
        {
            buf_str(pr->out, t[i].logic ? " || " : " && ");
        }
        print_call(pr, t[i].pos, t[i].op);
    }
}

static void print_list(PR* pr, NList* l, int indent);

static void print_if(PR* pr, Node* nd, int indent, int elseif)
{
    Buf* o = pr->out;
    if (!elseif)
    {
        buf_indent(o, indent);
    }
    buf_str(o, "if (");
    print_terms(pr, nd->term, nd->nterm);
    buf_str(o, ")\n");
    buf_indent(o, indent);
    buf_str(o, "{\n");
    print_list(pr, &nd->body, indent + 1);
    buf_indent(o, indent);
    buf_str(o, "}\n");
    if (nd->has_else)
    {
        buf_indent(o, indent);
        buf_str(o, "else");
        if (nd->els.n == 1 && nd->els.a[0]->kind == N_IF && !is_target(pr, nd->els.a[0]->pos) && !is_target(pr, nd->els.endpos))
        {
            buf_str(o, " ");
            print_if(pr, nd->els.a[0], indent, 1);
        }
        else
        {
            buf_str(o, "\n");
            buf_indent(o, indent);
            buf_str(o, "{\n");
            print_list(pr, &nd->els, indent + 1);
            buf_indent(o, indent);
            buf_str(o, "}\n");
        }
    }
}

static void print_node(PR* pr, Node* nd, int indent)
{
    Buf* o = pr->out;
    int i;
    switch (nd->kind)
    {
    case N_OP:
        buf_indent(o, indent);
        if (pr->d[nd->pos] == OP_RETURN)
        {
            buf_str(o, "return");
        }
        else if (pr->d[nd->pos] == OP_BREAK)
        {
            buf_str(o, "break");
        }
        else
        {
            print_call(pr, nd->pos, pr->ps->ins[nd->ins].op);   /* the decoded form (a length variant) */
        }
        buf_str(o, ";\n");
        break;
    case N_RAW:
        print_raw_bytes(pr, nd->pos, pr->ps->ins[nd->ins].len, indent);
        break;
    case N_GOTO:
        buf_indent(o, indent);
        buf_fmt(o, "goto L_%04X;\n", nd->target - pr->base);
        break;
    case N_GOTOX:
        buf_indent(o, indent);
        buf_fmt(o, "goto_ex(L_%04X, %d, %d, %d);\n", nd->target - pr->base, pr->d[nd->pos + 1], pr->d[nd->pos + 2], pr->d[nd->pos + 3]);
        break;
    case N_JUMP:
        buf_indent(o, indent);
        buf_fmt(o, "%s(L_%04X);\n", g_ops[pr->d[nd->pos]].name, nd->target - pr->base);
        break;
    case N_IF:
        print_if(pr, nd, indent, 0);
        break;
    case N_WHILE:
        buf_indent(o, indent);
        buf_str(o, "while (");
        print_terms(pr, nd->term, nd->nterm);
        buf_str(o, ")\n");
        buf_indent(o, indent);
        buf_str(o, "{\n");
        print_list(pr, &nd->body, indent + 1);
        buf_indent(o, indent);
        buf_str(o, "}\n");
        break;
    case N_DO:
        buf_indent(o, indent);
        buf_str(o, "do\n");
        buf_indent(o, indent);
        buf_str(o, "{\n");
        print_list(pr, &nd->body, indent + 1);
        buf_indent(o, indent);
        buf_str(o, "} while (");
        print_terms(pr, nd->term, nd->nterm);
        buf_str(o, ");\n");
        break;
    case N_FOR:
        buf_indent(o, indent);
        buf_fmt(o, "for (sce_i = 0; sce_i < %ld; sce_i++)\n", nd->val);
        buf_indent(o, indent);
        buf_str(o, "{\n");
        print_list(pr, &nd->body, indent + 1);
        buf_indent(o, indent);
        buf_str(o, "}\n");
        break;
    case N_SWITCH:
        buf_indent(o, indent);
        buf_fmt(o, "switch (%ld)\n", nd->val);
        buf_indent(o, indent);
        buf_str(o, "{\n");
        for (i = 0; i < nd->body.n; i++)
        {
            Node* c = nd->body.a[i];
            if (c->kind == N_CASE || c->kind == N_DEFAULT)
            {
                if (c->kind == N_CASE)
                {
                    int k, dup = 0;
                    for (k = 0; k < i; k++)
                    {
                        if (nd->body.a[k]->kind == N_CASE && nd->body.a[k]->val == c->val)
                        {
                            dup = 1;
                        }
                    }
                    if (dup)
                    {
                        /* The game's Switch scan stops at the first matching Case, so a repeated value is
                           never reached; a C compiler would still reject it (C2196), hence this note. */
                        buf_indent(o, indent + 1);
                        buf_str(o, "// retail data repeats this case value: the Switch scan never reaches this label\n");
                    }
                    buf_indent(o, indent + 1);
                    buf_fmt(o, "case %ld:\n", c->val);
                }
                else
                {
                    buf_indent(o, indent + 1);
                    buf_str(o, "default:\n");
                }
                print_list(pr, &c->body, indent + 2);
            }
            else
            {
                label_before(pr, c->pos, indent + 1, 0);
                print_node(pr, c, indent + 1);
            }
        }
        buf_indent(o, indent);
        buf_str(o, "}\n");
        break;
    default:
        break;
    }
}

static void print_list(PR* pr, NList* l, int indent)
{
    int i;
    for (i = 0; i < l->n; i++)
    {
        label_before(pr, l->a[i]->pos, indent, 0);
        print_node(pr, l->a[i], indent);
    }
    label_before(pr, l->endpos, indent, 1);
}

/* -------------------------------------------------------------- blocks and RDT */

typedef struct
{
    int valid;
    int start;
    int end;
    int n;
    int off[MAX_SCR + 1];   /* script i starts at off[i] + hdr and ends at off[i + 1] */
    int hdr;                /* 2 in a chain block (the length prefix), else 0 */
    int pad_from;           /* the bytes from here to end are the block's pad */
    int last_bad;
} BMap;

/* A chain block (RE1): scripts prefixed by their u16 length, ended by a zero length. */
static int scan_chain(const UCHAR* d, int start, int end, BMap* m)
{
    int q = start;
    memset(m, 0, sizeof(*m));
    m->start = start;
    m->end = end;
    m->hdr = 2;
    for (;;)
    {
        int len;
        if (q + 2 > end)
        {
            return fail("script chain at 0x%X runs past its end", start);
        }
        len = rd16(d + q);
        if (len == 0)
        {
            break;
        }
        if (len < 2 || q + len > end || m->n >= MAX_SCR)
        {
            return fail("bad script length 0x%X at 0x%X", len, q);
        }
        m->off[m->n++] = q;
        q += len;
    }
    m->off[m->n] = q;
    m->pad_from = q + 2;
    m->valid = 1;
    return 0;
}

static int scan_block(const UCHAR* d, int start, int end, BMap* m)
{
    int o0;
    int i;
    int prev;
    Insn* ins = NULL;
    int nins;
    int e;
    if (g_game->chain)
    {
        return scan_chain(d, start, end, m);
    }
    memset(m, 0, sizeof(*m));
    m->start = start;
    m->end = end;
    if (end - start < 4)
    {
        return fail("block too small");
    }
    o0 = rd16(d + start);
    if ((o0 & 1) || o0 < 2 || o0 > 2 * MAX_SCR || start + o0 >= end)
    {
        return fail("bad script table at 0x%X", start);
    }
    m->n = o0 / 2;
    prev = -1;
    for (i = 0; i < m->n; i++)
    {
        int o = rd16(d + start + 2 * i);
        if ((o & 1) || o <= prev || o < o0 || start + o >= end)
        {
            return fail("bad script table entry %d at 0x%X", i, start);
        }
        prev = o;
        m->off[i] = start + o;
    }
    if (decode_script(d, m->off[m->n - 1], end, 1, &ins, &nins, &e) < 0)
    {
        m->last_bad = 1;
        e = end;
    }
    else
    {
        free(ins);
    }
    m->off[m->n] = e;
    m->pad_from = e;
    m->valid = 1;
    return 0;
}

static int plausible_table(const UCHAR* d, int start, int end)
{
    int o0;
    int i;
    int prev = -1;
    if (end - start < 6)
    {
        return 0;
    }
    o0 = rd16(d + start);
    if ((o0 & 1) || o0 < 2 || o0 > 2 * MAX_SCR || start + o0 >= end)
    {
        return 0;
    }
    for (i = 0; i < o0 / 2; i++)
    {
        int o = rd16(d + start + 2 * i);
        if ((o & 1) || o <= prev || o < o0 || start + o >= end)
        {
            return 0;
        }
        prev = o;
    }
    return 1;
}

typedef struct
{
    int pscdx;
    int pscd;
    int bend;
} RdtInfo;

static int is_rdt_re2(const UCHAR* d, long n)
{
    UINT a;
    UINT b;
    if (n < 0x64 || rd32(d + 0x24) != 0x64)
    {
        return 0;
    }
    a = rd32(d + 0x48);
    b = rd32(d + 0x4C);
    return a >= 0x64 && a < b && b < (UINT)n;
}

static int rdt_info(const UCHAR* d, long n, RdtInfo* r)
{
    int o;
    int i;
    UINT bend = (UINT)n;
    UINT po;
    if (g_game != profile_re2ds())
    {
        return fail("this operation is not available for %s rooms yet", g_game->name);
    }
    if (!is_rdt_re2(d, n))
    {
        return fail("not an RDT file");
    }
    r->pscdx = (int)rd32(d + 0x48);
    r->pscd = (int)rd32(d + 0x4C);
    for (o = 8; o < 0x64; o += 4)
    {
        UINT v = rd32(d + o);
        if (v > (UINT)r->pscd && v < bend)
        {
            bend = v;
        }
    }
    po = rd32(d + 0x30);
    if (po && po <= (UINT)n && po + 8u * d[2] <= (UINT)n)
    {
        for (i = 0; i < d[2] * 2; i++)
        {
            UINT v = rd32(d + po + 4u * (UINT)i);
            if (v > (UINT)r->pscd && v < bend)
            {
                bend = v;
            }
        }
    }
    r->bend = (int)bend;
    return 0;
}

/*
    RE1 bare SCD. RE1 has no script file of its own, so the tool writes one: a 32-byte header, "SCD1", the
    u32 sizes of the init, main and event sections (0: no event section), the game profile name (16 bytes,
    zero padded), then the three sections as they are in the room (with their pad bytes). The sizes make
    the split exact (two Trial Edition rooms keep data after their main chain) and the name picks the
    opcode table.
*/
#define BARE1_HDR   32

static int is_bare_re1(const UCHAR* d, long n, int sz[3])
{
    int k;
    long sum = BARE1_HDR;
    if (n < BARE1_HDR || memcmp(d, "SCD1", 4) || d[31] != 0)
    {
        return 0;
    }
    for (k = 0; k < 3; k++)
    {
        UINT v = rd32(d + 4 + 4 * k);
        if (v > (UINT)n)
        {
            return 0;
        }
        sz[k] = (int)v;
        sum += (long)v;
    }
    return sum == n && sz[0] >= 2 && sz[1] >= 2;
}

static void bare_re1_build(Buf* out, const char* game, const UCHAR* a, int an, const UCHAR* b, int bn, const UCHAR* c, int cn)
{
    UCHAR h[BARE1_HDR];
    memset(h, 0, sizeof(h));
    memcpy(h, "SCD1", 4);
    wr32(h + 4, (UINT)an);
    wr32(h + 8, (UINT)bn);
    wr32(h + 12, (UINT)cn);
    strncpy((char*)h + 16, game, 15);
    memset(out, 0, sizeof(*out));
    buf_put(out, h, BARE1_HDR);
    buf_put(out, a, an);
    buf_put(out, b, bn);
    if (cn)
    {
        buf_put(out, c, cn);
    }
}

/* The event section of a room or of an RE1 bare SCD (after its main section); 0 when there is none. */
static int events_of(const UCHAR* d, long n, const int reg[2][2], int r[2])
{
    int sz[3];
    if (is_bare_re1(d, n, sz))
    {
        r[0] = BARE1_HDR + sz[0] + sz[1];
        r[1] = (int)n;
        return sz[2] > 0;
    }
    return ev_region(d, n, reg, r);
}

/* Marks the event scripts of a room (or RE1 bare SCD) that the decompiler writes as functions. */
static void ev_owners_set(const UCHAR* d, long n, const int reg[2][2])
{
    int r[2];
    int size;
    int nent;
    int i;
    int j;
    UINT first;
    memset(g_ev_owner, 0, sizeof(g_ev_owner));
    if (!events_of(d, n, reg, r) || r[1] - r[0] < 4)
    {
        return;
    }
    size = r[1] - r[0];
    first = rd32(d + r[0]);
    nent = (int)(first / 4);
    if (!first || (first & 3) || nent > 256 || 4 * nent > size)
    {
        return;
    }
    for (i = 0; i < nent; i++)
    {
        UINT v = rd32(d + r[0] + 4 * i);
        if (v < (UINT)(4 * nent) || v >= (UINT)size)
        {
            continue;
        }
        for (j = 0; j < i && rd32(d + r[0] + 4 * j) != v; j++)
        {
        }
        g_ev_owner[i] = j == i;
    }
}

/* Split a bare SCD (init block, then the optional event block) into block regions. */
static int bare_regions(const UCHAR* d, long n, int reg[2][2])
{
    BMap m;
    int s2;
    int sz[3];
    if (is_bare_re1(d, n, sz))
    {
        reg[0][0] = BARE1_HDR;
        reg[0][1] = reg[1][0] = BARE1_HDR + sz[0];
        reg[1][1] = BARE1_HDR + sz[0] + sz[1];
        return 0;
    }
    if (g_game->chain)
    {
        return fail("a bare %s SCD starts with the SCD1 header the tool writes (scd -x, scd -c to .scd)", g_game->name);
    }
    reg[0][0] = 0;
    reg[0][1] = (int)n;
    reg[1][0] = reg[1][1] = 0;
    if (scan_block(d, 0, (int)n, &m) < 0)
    {
        return -1;
    }
    s2 = (m.off[m.n] + 3) & ~3;
    if (!m.last_bad && s2 < n && plausible_table(d, s2, (int)n))
    {
        reg[0][1] = s2;
        reg[1][0] = s2;
        reg[1][1] = (int)n;
    }
    return 0;
}

static int rdt_regions_re2(const UCHAR* d, long n, int reg[2][2])
{
    RdtInfo r;
    if (rdt_info(d, n, &r) < 0)
    {
        return -1;
    }
    reg[0][0] = r.pscdx;
    reg[0][1] = r.pscd;
    reg[1][0] = r.pscd;
    reg[1][1] = r.bend;
    return 0;
}

/* ---------------------------------------------------------------- decompile */

typedef struct
{
    int scripts;
    int raw;
    int n_raw_names;
    char raw_names[64][32];
    int ev;             /* RE1 event scripts */
    int ev_raw;         /* written as one raw(...) function */
    int ev_rawitems;    /* raw(...) statements inside the other events */
    int ev_data;        /* sections written as sce_event_data */
} Stats;

static void print_raw_function(Buf* out, const char* name, const UCHAR* d, int s, int e)
{
    int i;
    buf_fmt(out, "void %s(void)\n{\n", name);
    for (i = s; i < e; i += 12)
    {
        int j;
        buf_str(out, i == s ? "    raw(" : "        ");
        for (j = i; j < e && j < i + 12; j++)
        {
            buf_fmt(out, "0x%02X%s", d[j], j + 1 < e ? "," : "");
            if (j + 1 < e && j + 1 < i + 12)
            {
                buf_str(out, " ");
            }
        }
        buf_str(out, j >= e ? ");\n" : "\n");
    }
    buf_str(out, "}\n");
}

static int verify_function(const Buf* text, int blk, int idx, const UCHAR* d, int s, int e)
{
    Prog pr;
    char* src = (char*)xrealloc(NULL, (size_t)text->n + 1);
    int rc;
    memcpy(src, text->p, (size_t)text->n);
    src[text->n] = 0;
    memset(&pr, 0, sizeof(pr));
    rc = compile_source(src, "<verify>", &pr, NULL);
    free(src);
    if (rc == 0)
    {
        Scr* sc = &pr.b[blk].s[idx];
        if (!sc->present || sc->len != e - s || memcmp(sc->d, d + s, (size_t)(e - s)))
        {
            rc = fail("recompiled bytes differ");
        }
    }
    prog_free(&pr);
    return rc;
}

static void decompile_script(const UCHAR* d, int blk, int idx, int s, int e, const int* nscr, Buf* out, Stats* st)
{
    char name[32];
    Insn* ins = NULL;
    int nins = 0;
    int endpos = 0;
    int ok;
    Buf fx;
    PS ps;
    NList top;
    PR pr;
    script_fn_name(name, blk, idx);
    memset(&fx, 0, sizeof(fx));
    memset(&top, 0, sizeof(top));
    memset(&pr, 0, sizeof(pr));
    st->scripts++;
    err_clear();
    ok = decode_script(d, s, e, 0, &ins, &nins, &endpos) == 0;
    if (ok)
    {
        PS* p2 = (PS*)xrealloc(NULL, sizeof(PS));
        memset(p2, 0, sizeof(PS));
        p2->d = d;
        p2->ins = ins;
        p2->n = nins;
        ok = parse_seq(p2, &top, -1) == 0 && p2->i == p2->n;
        if (!ok && g_err[0] == 0)
        {
            fail("unbalanced control flow");
        }
        if (!ok && flat_allowed())
        {
            /* RE1: write the script flat (Ifel_ck / Else_ck jumps to labels) instead of raw bytes. */
            char why[sizeof(g_err)];
            snprintf(why, sizeof(why), "%s", g_err);
            memset(&top, 0, sizeof(top));
            p2->i = 0;
            p2->ntgt = 0;
            p2->depth = 0;
            err_clear();
            ok = parse_flat(p2, &top) == 0;
            if (ok)
            {
                diag_add(g_sink, SCD_SEV_NOTE, "", 0, 0, 0, "%s written flat: %s", name, why);
            }
        }
        if (ok)
        {
            ps = *p2;
            top.endpos = e;
            pr.out = &fx;
            pr.d = d;
            pr.base = s;
            pr.blk = blk;
            pr.nscr[0] = nscr[0];
            pr.nscr[1] = nscr[1];
            pr.ps = &ps;
            buf_fmt(&fx, "void %s(void)\n{\n", name);
            print_list(&pr, &top, 1);
            buf_str(&fx, "}\n");
            ok = verify_function(&fx, blk, idx, d, s, e) == 0;
        }
        free(p2);
    }
    if (ok)
    {
        buf_put(out, fx.p, fx.n);
    }
    else
    {
        diag_add(g_sink, SCD_SEV_NOTE, "", 0, 0, 0, "%s raw: %s", name, g_err);
        if (st->n_raw_names < 64)
        {
            snprintf(st->raw_names[st->n_raw_names++], sizeof(st->raw_names[0]), "%s", name);
        }
        st->raw++;
        print_raw_function(out, name, d, s, e);
    }
    free(ins);
    buf_free(&fx);
    err_clear();
}

/* The headers every decompiled script includes, in the order they are written and loaded. */
/* The headers a decompiled script includes are the profile's (g_game->inc). */

static void print_includes(Buf* out)
{
    size_t i;
    if (g_game != profile_re2ds())
    {
        buf_fmt(out, "#pragma scd game %s\n\n", g_game->name);
    }
    for (i = 0; i < (size_t)g_game->ninc; i++)
    {
        buf_fmt(out, "#include \"%s\"\n", g_game->inc[i]);
    }
    if (g_game->ninc)
    {
        buf_str(out, "\n");
    }
}

static void print_pad(Buf* out, int blk, const UCHAR* d, int from, int to, int start)
{
    int i;
    if (to > from)
    {
        buf_fmt(out, "\nconst unsigned char sce_%s_pad[] = {", g_game->blk[blk]);
        for (i = from; i < to; i++)
        {
            buf_fmt(out, "%s0x%02X", i == from ? " " : ", ", d[i]);
        }
        buf_str(out, " };\n");
    }
    else if ((from - start) & 3)
    {
        buf_fmt(out, "\n#pragma scd nopad %s\n", g_game->blk[blk]);
    }
}

static int decompile_regions(const UCHAR* d, const int reg[2][2], const char* srcname, Buf* text, Stats* st, int nscr[2])
{
    BMap m[2];
    int b;
    int i;
    memset(m, 0, sizeof(m));
    nscr[0] = nscr[1] = 0;
    for (b = 0; b < 2; b++)
    {
        if (reg[b][1] > reg[b][0] && scan_block(d, reg[b][0], reg[b][1], &m[b]) < 0)
        {
            if (b == 0)
            {
                return -1;
            }
            memset(&m[b], 0, sizeof(m[b]));
            err_clear();
        }
        nscr[b] = m[b].valid ? m[b].n : 0;
    }
    buf_fmt(text, "/*\n * SCD room script decompiled by scd from %s\n * %s block: %d script(s), %s block: %d script(s)\n */\n\n", srcname,
            g_game->blk[0], nscr[0], g_game->blk[1], nscr[1]);
    print_includes(text);
    for (b = 0; b < 2; b++)
    {
        for (i = 0; i < nscr[b]; i++)
        {
            char nm[32];
            script_fn_name(nm, b, i);
            buf_fmt(text, "void %s(void);\n", nm);
        }
    }
    buf_str(text, "\n");
    for (b = 0; b < 2; b++)
    {
        if (!m[b].valid)
        {
            continue;
        }
        for (i = 0; i < m[b].n; i++)
        {
            ar_reset();
            decompile_script(d, b, i, m[b].off[i] + m[b].hdr, m[b].off[i + 1], nscr, text, st);
            buf_str(text, "\n");
        }
        print_pad(text, b, d, m[b].pad_from, m[b].end, m[b].start);
        buf_str(text, "\n");
    }
    ar_reset();
    return 0;
}


/* ------------------------------------------------------- RE1 event scripts: decompile */

enum
{
    EK_CTL,     /* F6..FF */
    EK_CMD,     /* a command of ev_cmds */
    EK_NOP,     /* 00 in any state */
    EK_SCD,     /* 06 len chain */
    EK_OP,      /* 07 len instruction */
    EK_STOP,    /* not a state-0 command: deactivates the event */
    EK_PART     /* an item cut by the end of the function's bytes */
};

typedef struct
{
    int pos;
    int len;
    int kind;
    const EvCmd* c;
} EvItem;

/*
    Splits the bytes [s, seg) of an event into the items the interpreter reads, from state 0. *term is
    1 when the event ends inside them (FF, Evt_chain or a stop byte). A byte that the current state 1 /
    2 has no command for would hang the game; it is read again in state 0 (the author's intent).
*/
static int ev_walk(const UCHAR* d, int s, int seg, EvItem** out, int* term)
{
    int cap = 64;
    int n = 0;
    int p = s;
    int state = 0;
    EvItem* a = (EvItem*)xrealloc(NULL, (size_t)cap * sizeof(EvItem));
    *term = 0;
    while (p < seg)
    {
        int b = d[p];
        int len = 1;
        int kind = EK_CTL;
        int fin = 0;
        const EvCmd* c = NULL;
        if (ev_is_ctl(b))
        {
            if (b == 0xF8 || b == 0xFA)
            {
                len = 4;
            }
            else if (b == 0xFC)
            {
                len = p + 1 < seg ? d[p + 1] : 0;
            }
            fin = b == 0xFF;
        }
        else if (b == 0)
        {
            kind = EK_NOP;
        }
        else if (state == 0)
        {
            if (b == 6 || b == 7)
            {
                kind = b == 6 ? EK_SCD : EK_OP;
                len = p + 1 < seg ? d[p + 1] : 0;
            }
            else if ((c = ev_cmd_at(0, b)) != NULL)
            {
                kind = EK_CMD;
                len = ev_fmt_len(c->fmt);
                state = b == 1 ? 1 : (b == 2 || b == 3) ? 2 : 0;
                fin = b == 8;
            }
            else
            {
                kind = EK_STOP;
                fin = 1;
            }
        }
        else
        {
            c = ev_cmd_at(state, b);
            if (!c)
            {
                state = 0;
                continue;
            }
            kind = EK_CMD;
            len = ev_fmt_len(c->fmt);
            if (state == 1 && c->op == 0x81 && p + 1 < seg && (d[p + 1] & 0xF))
            {
                len = 10;
            }
            if ((state == 1 && (c->op == 0x80 || c->op == 0x8B)) || (state == 2 && c->op == 0x01))
            {
                state = 0;
            }
        }
        if (len < 1 || p + len > seg)
        {
            kind = EK_PART;
            len = seg - p;
            fin = 0;
        }
        if (n >= cap)
        {
            cap *= 2;
            a = (EvItem*)xrealloc(a, (size_t)cap * sizeof(EvItem));
        }
        a[n].pos = p;
        a[n].len = len;
        a[n].kind = kind;
        a[n].c = c;
        n++;
        p += len;
        if (fin)
        {
            *term = 1;
            break;
        }
        if (kind == EK_PART)
        {
            break;
        }
    }
    *out = a;
    return n;
}

typedef struct
{
    Buf* out;
    const UCHAR* d;
    EvItem* it;
    int n;
    int* match;             /* FA <-> FB and FC <-> FD item pairs, -1 when unmatched */
    const char* owner;      /* owner[i]: sce_event_i is a function */
    int nent;
    int raw_items;
} EP;

/* One canonical instruction filling [pos, end) exactly, printed as a call; -1 otherwise. */
static int ev_op_text(const UCHAR* d, int pos, int end, Buf* out)
{
    static PS ps0;
    Insn in;
    PR pr;
    if (end <= pos || decode_one(d, pos, end, &in, 0) < 0 || !in.canon || in.len != end - pos || is_ctl_op(in.op))
    {
        return -1;
    }
    memset(&pr, 0, sizeof(pr));
    pr.out = out;
    pr.d = d;
    pr.base = pos;
    pr.blk = 1;
    pr.ps = &ps0;
    print_call(&pr, pos, in.op);
    return 0;
}

/* The statements of an init / main script block [s, e), as decompile_script writes them. */
static int ev_print_block(const UCHAR* d, int s, int e, int indent, Buf* out)
{
    Insn* ins = NULL;
    int nins = 0;
    int endpos = 0;
    int ok;
    NList top;
    PR pr;
    PS* p2;
    err_clear();
    if (decode_script(d, s, e, 0, &ins, &nins, &endpos) < 0)
    {
        return -1;
    }
    p2 = (PS*)xrealloc(NULL, sizeof(PS));
    memset(p2, 0, sizeof(PS));
    memset(&top, 0, sizeof(top));
    p2->d = d;
    p2->ins = ins;
    p2->n = nins;
    ok = parse_seq(p2, &top, -1) == 0 && p2->i == p2->n;
    if (!ok && flat_allowed())
    {
        memset(&top, 0, sizeof(top));
        p2->i = 0;
        p2->ntgt = 0;
        p2->depth = 0;
        err_clear();
        ok = parse_flat(p2, &top) == 0;
    }
    if (ok)
    {
        memset(&pr, 0, sizeof(pr));
        top.endpos = e;
        pr.out = out;
        pr.d = d;
        pr.base = s;
        pr.blk = 1;
        pr.ps = p2;
        print_list(&pr, &top, indent);
    }
    free(p2);
    free(ins);
    err_clear();
    return ok ? 0 : -1;
}

static void ev_raw(EP* e, int pos, int len, int indent, const char* why)
{
    int i;
    buf_indent(e->out, indent);
    buf_str(e->out, "raw(");
    for (i = 0; i < len; i++)
    {
        buf_fmt(e->out, "%s0x%02X", i ? ", " : "", e->d[pos + i]);
    }
    buf_str(e->out, ");");
    if (why)
    {
        buf_fmt(e->out, " /* %s */", why);
    }
    buf_str(e->out, "\n");
    e->raw_items++;
}

static void ev_event_name(EP* e, int v, Buf* out)
{
    if (v < e->nent && e->owner[v])
    {
        buf_fmt(out, "sce_event_%02d", v);
    }
    else
    {
        buf_fmt(out, "%d", v);
    }
}

static void ev_num(Buf* out, int v, int ch)
{
    if (ch == 's' || ch == 'c' || v < 10)
    {
        buf_fmt(out, "%d", v);
    }
    else
    {
        buf_fmt(out, "0x%X", v);
    }
}

/* A command of ev_cmds with its operands; -1 when a zero byte is not zero. */
static int ev_cmd_text(EP* e, const EvItem* t, Buf* out)
{
    const UCHAR* d = e->d;
    const char* f = t->c->fmt;
    int q = t->pos + 1;
    int first = 1;
    if (t->c->state == 1 && t->c->op == 0x81 && t->len == 10)
    {
        f = "bsssw";
    }
    buf_fmt(out, "%s(", t->c->name);
    for (; *f; f++)
    {
        int v;
        int ch = *f;
        if (ch == 'w' || ch == 's')
        {
            v = ch == 's' ? rds16(d + q) : rd16(d + q);
            q += 2;
        }
        else
        {
            v = ch == 'c' ? (int)(signed char)d[q] : d[q];
            q++;
        }
        if (ch == 'x')
        {
            if (v)
            {
                return -1;
            }
            continue;
        }
        if (!first)
        {
            buf_str(out, ", ");
        }
        first = 0;
        if (ch == 'e')
        {
            ev_event_name(e, v, out);
        }
        else
        {
            ev_num(out, v, ch);
        }
    }
    buf_str(out, ");");
    return 0;
}

static void ev_print_range(EP* e, int lo, int hi, int indent);
static int verify_event(const Buf* text, int idx, const UCHAR* d, int s, int e);

/* Evt_scd { block { ... } }: canonical when the chain ends one byte past len and that byte is the next item, a nop. */
static int ev_scd_text(EP* e, int i, int indent, Buf* out)
{
    const UCHAR* d = e->d;
    const EvItem* t = &e->it[i];
    int p = t->pos;
    int last = p + t->len - 1;      /* the chain's 00 00 terminator */
    int q = p + 2;
    if (i + 1 >= e->n || e->it[i + 1].kind != EK_NOP || e->it[i + 1].pos != p + t->len || t->len < 3)
    {
        return -1;
    }
    buf_indent(out, indent);
    buf_str(out, "Evt_scd\n");
    buf_indent(out, indent);
    buf_str(out, "{\n");
    for (;;)
    {
        int L;
        if (q + 2 > last + 2)
        {
            return -1;
        }
        L = rd16(d + q);
        if (L == 0)
        {
            break;
        }
        if (L < 2 || q + L > last)
        {
            return -1;
        }
        buf_indent(out, indent + 1);
        buf_str(out, "block\n");
        buf_indent(out, indent + 1);
        buf_str(out, "{\n");
        if (ev_print_block(d, q + 2, q + L, indent + 2, out) < 0)
        {
            return -1;
        }
        buf_indent(out, indent + 1);
        buf_str(out, "}\n");
        q += L;
    }
    if (q != last)
    {
        return -1;
    }
    buf_indent(out, indent);
    buf_str(out, "}\n");
    /* a block can hold what its statements cannot express (a jump into an instruction): check it alone */
    {
        Buf v;
        int rc;
        memset(&v, 0, sizeof(v));
        buf_str(&v, "void sce_event_00(void)\n{\n");
        buf_put(&v, out->p, out->n);
        buf_str(&v, "}\n");
        rc = verify_event(&v, 0, d, p, p + t->len + 1);
        buf_free(&v);
        err_clear();
        return rc;
    }
}

/* Prints item i; returns the index of the next item. */
static int ev_print_item(EP* e, int i, int indent)
{
    const UCHAR* d = e->d;
    const EvItem* t = &e->it[i];
    int p = t->pos;
    int b = d[p];
    Buf tx;
    memset(&tx, 0, sizeof(tx));
    switch (t->kind)
    {
    case EK_CTL:
        if (b == 0xF6 && i + 1 < e->n && e->it[i + 1].kind == EK_CTL && d[e->it[i + 1].pos] == 0xF7)
        {
            buf_indent(e->out, indent);
            buf_str(e->out, "Evt_wait_message();\n");
            return i + 2;
        }
        if (b == 0xF8 && d[p + 1] == 0xF9)
        {
            buf_indent(e->out, indent);
            buf_fmt(e->out, "Evt_sleep(%d);\n", rd16(d + p + 2));
            return i + 1;
        }
        if (b == 0xF4 || b == 0xF5)
        {
            buf_indent(e->out, indent);
            buf_str(e->out, b == 0xF4 ? "Evt_wait_f4();\n" : "Evt_wait_f5();\n");
            return i + 1;
        }
        if (b == 0xFE || b == 0xFF)
        {
            buf_indent(e->out, indent);
            buf_str(e->out, b == 0xFE ? "Evt_yield();\n" : "return;\n");
            return i + 1;
        }
        if ((b == 0xFA || b == 0xFC) && e->match[i] > i)
        {
            int j = e->match[i];
            buf_indent(e->out, indent);
            if (b == 0xFA)
            {
                buf_fmt(e->out, "for (sce_i = 0; sce_i < %d; sce_i++)\n", rd16(d + p + 2));
            }
            else
            {
                buf_str(e->out, "do\n");
            }
            buf_indent(e->out, indent);
            buf_str(e->out, "{\n");
            ev_print_range(e, i + 1, j, indent + 1);
            buf_indent(e->out, indent);
            if (b == 0xFA)
            {
                buf_str(e->out, "}\n");
            }
            else
            {
                buf_str(e->out, "} while (");
                ev_op_text(d, p + 2, p + t->len, e->out);
                buf_str(e->out, ");\n");
            }
            return j + 1;
        }
        ev_raw(e, p, t->len, indent, NULL);
        return i + 1;
    case EK_NOP:
        buf_indent(e->out, indent);
        buf_str(e->out, "Evt_nop();\n");
        return i + 1;
    case EK_CMD:
        if (ev_cmd_text(e, t, &tx) == 0)
        {
            buf_indent(e->out, indent);
            buf_put(e->out, tx.p, tx.n);
            buf_str(e->out, "\n");
        }
        else
        {
            ev_raw(e, p, t->len, indent, NULL);
        }
        buf_free(&tx);
        return i + 1;
    case EK_SCD:
        if (ev_scd_text(e, i, indent, &tx) == 0)
        {
            buf_put(e->out, tx.p, tx.n);
            buf_free(&tx);
            return i + 2;
        }
        buf_free(&tx);
        ev_raw(e, p, t->len, indent, "script chain not in canonical form");
        return i + 1;
    case EK_OP:
        if (ev_op_text(d, p + 2, p + t->len, &tx) == 0)
        {
            buf_indent(e->out, indent);
            buf_str(e->out, "Evt_op(");
            buf_put(e->out, tx.p, tx.n);
            buf_str(e->out, ");\n");
            buf_free(&tx);
            return i + 1;
        }
        buf_free(&tx);
        {
            /*
                A length byte short of the instruction: the game continues at p + len, inside it, where its
                zero tail runs as state-0 nops. Evt_op(Op(...), len) keeps the length and takes those nops.
            */
            const EvItem* last = &e->it[e->n - 1];
            Insn in;
            Insn in2;
            int k;
            int ok = decode_one(d, p + 2, last->pos + last->len, &in, 0) == 0 && t->len >= 2 && t->len < in.len + 2;
            if (decode_one(d, p + 2, p + t->len, &in2, 0) == 0 && t->len > in2.len + 2)
            {
                /* a length byte beyond the instruction: the game skips the rest, zero bytes here */
                for (k = p + 2 + in2.len; k < p + t->len && d[k] == 0; k++)
                {
                }
                if (k == p + t->len && ev_op_text(d, p + 2, p + 2 + in2.len, &tx) == 0)
                {
                    buf_indent(e->out, indent);
                    buf_str(e->out, "Evt_op(");
                    buf_put(e->out, tx.p, tx.n);
                    buf_fmt(e->out, ", %d);\n", t->len);
                    buf_free(&tx);
                    return i + 1;
                }
                buf_free(&tx);
                ok = 0;
            }
            for (k = t->len; ok && k < in.len + 2; k++)
            {
                const EvItem* z = i + 1 + k - t->len < e->n ? &e->it[i + 1 + k - t->len] : NULL;
                ok = d[p + k] == 0 && z && z->kind == EK_NOP && z->pos == p + k;
            }
            if (ok && ev_op_text(d, p + 2, p + 2 + in.len, &tx) == 0)
            {
                buf_indent(e->out, indent);
                buf_str(e->out, "Evt_op(");
                buf_put(e->out, tx.p, tx.n);
                buf_fmt(e->out, ", %d);\n", t->len);
                buf_free(&tx);
                return i + 1 + in.len + 2 - t->len;
            }
            buf_free(&tx);
        }
        ev_raw(e, p, t->len, indent, "length differs from the instruction");
        return i + 1;
    case EK_STOP:
        ev_raw(e, p, t->len, indent, "not a command: the event stops here");
        return i + 1;
    default:
        ev_raw(e, p, t->len, indent, "cut by the next event");
        return i + 1;
    }
}

static void ev_print_range(EP* e, int lo, int hi, int indent)
{
    int i = lo;
    while (i < hi)
    {
        i = ev_print_item(e, i, indent);
    }
}

/* Pairs FA..FB and FC..FD by nesting; only canonical loop heads take part. */
static void ev_match(EP* e)
{
    int* stk = (int*)xrealloc(NULL, (size_t)(e->n + 1) * sizeof(int));
    int sp = 0;
    int i;
    for (i = 0; i < e->n; i++)
    {
        e->match[i] = -1;
    }
    for (i = 0; i < e->n; i++)
    {
        const EvItem* t = &e->it[i];
        int b = e->d[t->pos];
        Buf tx;
        if (t->kind != EK_CTL)
        {
            continue;
        }
        memset(&tx, 0, sizeof(tx));
        if (b == 0xFA && t->len == 4 && e->d[t->pos + 1] == 0)
        {
            stk[sp++] = i;
        }
        else if (b == 0xFC && ev_op_text(e->d, t->pos + 2, t->pos + t->len, &tx) == 0)
        {
            stk[sp++] = i;
        }
        else if ((b == 0xFB || b == 0xFD) && sp > 0 && e->d[e->it[stk[sp - 1]].pos] == (b == 0xFB ? 0xFA : 0xFC))
        {
            sp--;
            e->match[stk[sp]] = i;
            e->match[i] = stk[sp];
        }
        buf_free(&tx);
    }
    free(stk);
}

/* Compiles the text of one event function and compares it with the bytes [s, e). */
static int verify_event(const Buf* text, int idx, const UCHAR* d, int s, int e)
{
    Prog* pr = (Prog*)xrealloc(NULL, sizeof(Prog));
    char* src = (char*)xrealloc(NULL, (size_t)text->n + 1);
    int rc;
    memcpy(src, text->p, (size_t)text->n);
    src[text->n] = 0;
    memset(pr, 0, sizeof(*pr));
    rc = compile_source(src, "<verify>", pr, NULL);
    free(src);
    if (rc == 0)
    {
        Scr* sc = &pr->ev.s[idx];
        if (!sc->present || sc->len != e - s || memcmp(sc->d, d + s, (size_t)(e - s)))
        {
            rc = fail("recompiled bytes differ");
        }
    }
    prog_free(pr);
    free(pr);
    return rc;
}

/* One event function for the bytes [s, seg) of the section that ends at sec_end. */
static void decompile_event(const UCHAR* d, int s, int seg, int sec_end, int idx, int next_idx, const char* owner, int nent,
                            Buf* text, Stats* st)
{
    EvItem* it = NULL;
    int term = 0;
    int n = ev_walk(d, s, seg, &it, &term);
    int end = n ? it[n - 1].pos + it[n - 1].len : s;
    Buf fx;
    EP e;
    char name[32];
    memset(&fx, 0, sizeof(fx));
    memset(&e, 0, sizeof(e));
    snprintf(name, sizeof(name), "sce_event_%02d", idx);
    e.out = &fx;
    e.d = d;
    e.it = it;
    e.n = n;
    e.match = (int*)xrealloc(NULL, (size_t)(n + 1) * sizeof(int));
    e.owner = owner;
    e.nent = nent;
    ev_match(&e);
    buf_fmt(&fx, "void %s(void)\n{\n", name);
    ev_print_range(&e, 0, n, 1);
    if (term && end < seg)
    {
        ev_raw(&e, end, seg - end, 1, "after the end of the event");
        e.raw_items--;
    }
    else if (!term && seg < sec_end)
    {
        buf_fmt(&fx, "    Evt_fallthrough(sce_event_%02d);\n", next_idx);
    }
    else if (!term)
    {
        buf_str(&fx, "    /* no end: the event runs on into the next section */\n");
    }
    buf_str(&fx, "}\n");
    st->ev++;
    err_clear();
    if (verify_event(&fx, idx, d, s, seg) == 0)
    {
        buf_put(text, fx.p, fx.n);
        st->ev_rawitems += e.raw_items;
    }
    else
    {
        diag_add(g_sink, SCD_SEV_NOTE, "", 0, 0, 0, "%s raw: %s", name, g_err);
        st->ev_raw++;
        print_raw_function(text, name, d, s, seg);
    }
    err_clear();
    free(e.match);
    free(it);
    buf_free(&fx);
}

static void print_ev_data(Buf* text, const UCHAR* d, int s, int e)
{
    int i;
    buf_str(text, "const unsigned char sce_event_data[] = {");
    for (i = s; i < e; i++)
    {
        buf_fmt(text, "%s0x%02X", i == s ? "\n    " : (i - s) % 12 ? ", " : ",\n    ", d[i]);
    }
    buf_str(text, "\n};\n\n");
}

/* The event section of an RE1 room after the script functions: its table and one function per distinct offset. */
static void decompile_events(const UCHAR* d, long n, const int reg[2][2], Buf* text, Stats* st)
{
    int r[2];
    int base;
    int size;
    UINT first;
    int nent;
    int ok;
    int i;
    int k;
    int* rel;
    int* starts;
    int nst = 0;
    char* owner;
    if (!events_of(d, n, reg, r))
    {
        return;
    }
    base = r[0];
    size = r[1] - r[0];
    buf_fmt(text, "/* event scripts: the section at 0x%X (header +0x%X), %d bytes */\n\n", base, g_game->slot_ev, size);
    first = size >= 4 ? rd32(d + base) : 1;
    nent = first ? (int)(first / 4) : 1;
    ok = size >= 4 && (first & 3) == 0 && nent <= MAX_SCR && 4 * nent <= size;
    if (!ok)
    {
        print_ev_data(text, d, base, r[1]);
        st->ev_data++;
        return;
    }
    rel = (int*)xrealloc(NULL, (size_t)nent * sizeof(int));
    starts = (int*)xrealloc(NULL, (size_t)(nent + 1) * sizeof(int));
    owner = (char*)xrealloc(NULL, (size_t)nent);
    memset(owner, 0, (size_t)nent);
    for (i = 0; i < nent && ok; i++)
    {
        UINT v = rd32(d + base + 4 * i);
        rel[i] = (int)v;
        if (v != 0 && (v < (UINT)(4 * nent) || v >= (UINT)size))
        {
            ok = 0;
        }
    }
    for (i = 0; i < nent && ok; i++)
    {
        int j;
        if (rel[i] == 0)
        {
            continue;
        }
        for (j = 0; j < i && rel[j] != rel[i]; j++)
        {
        }
        if (j == i)
        {
            owner[i] = 1;
            for (k = nst; k > 0 && starts[k - 1] > rel[i]; k--)
            {
                starts[k] = starts[k - 1];
            }
            starts[k] = rel[i];
            nst++;
        }
    }
    if (ok && (nst ? starts[0] != 4 * nent : size != 4 * nent))
    {
        ok = 0;
    }
    if (!ok)
    {
        print_ev_data(text, d, base, r[1]);
        st->ev_data++;
    }
    else
    {
        for (i = 0; i < nent; i++)
        {
            if (owner[i])
            {
                buf_fmt(text, "void sce_event_%02d(void);\n", i);
            }
        }
        buf_str(text, "\nconst void* sce_event_table[] = {");
        for (i = 0; i < nent; i++)
        {
            int j;
            for (j = 0; j < nent && (rel[i] == 0 || rel[j] != rel[i]); j++)
            {
            }
            buf_str(text, i ? ", " : " ");
            if (i && i % 8 == 0)
            {
                buf_str(text, "\n    ");
            }
            if (rel[i] == 0)
            {
                buf_str(text, "0");
            }
            else
            {
                buf_fmt(text, "sce_event_%02d", j);
            }
        }
        buf_str(text, " };\n\n");
        for (k = 0; k < nst; k++)
        {
            int seg = k + 1 < nst ? starts[k + 1] : size;
            int idx;
            int nxt = -1;
            for (idx = 0; rel[idx] != starts[k]; idx++)
            {
            }
            if (k + 1 < nst)
            {
                for (nxt = 0; rel[nxt] != starts[k + 1]; nxt++)
                {
                }
            }
            ar_reset();
            decompile_event(d, base + starts[k], base + seg, r[1], idx, nxt, owner, nent, text, st);
            buf_str(text, "\n");
        }
    }
    free(rel);
    free(starts);
    free(owner);
}

/* ------------------------------------------------------------------- splice */

int scd_checksum8(const unsigned char* d, long n)
{
    int x = 0;
    long k;
    for (k = 0; k < n; k += 0x200)
    {
        x ^= d[k];
    }
    return x;
}

long scd_sectors(long n)
{
    return (n + 2047) / 2048;
}

int scd_format_floc(const char* name, const ScdSpliceInfo* info, char* out, size_t cap)
{
    return snprintf(out, cap, "%s: size %ld (0x%lX), sum 0x%02X, sectors %ld (%+ld)", name, info->new_size, info->new_size,
                    info->new_sum, info->new_sectors, info->new_sectors - info->old_sectors);
}

/*
    Builds the new RDT: the head up to the SCD, the two blocks, the old tail. Every header offset and
    Omodel pointer at or beyond the old block end moves by the size change and pScd is recomputed.
*/
static int splice_rdt_re2(const UCHAR* base, long bn, const Buf* b1, const Buf* b2, Buf* out)
{
    RdtInfo r;
    int o;
    int i;
    long delta;
    UINT po;
    if (rdt_info(base, bn, &r) < 0)
    {
        return -1;
    }
    delta = (long)b1->n + b2->n - (r.bend - r.pscdx);
    if (delta & 3)
    {
        sink_warn("", 0, "block size changes by %ld bytes (not a multiple of 4)", delta);
    }
    buf_put(out, base, r.pscdx);
    buf_put(out, b1->p, b1->n);
    buf_put(out, b2->p, b2->n);
    buf_put(out, base + r.bend, (int)(bn - r.bend));
    for (o = 8; o < 0x64; o += 4)
    {
        UINT v = rd32(base + o);
        if (o == 0x4C)
        {
            wr32(out->p + o, (UINT)(r.pscdx + b1->n));
        }
        else if (o != 0x48 && v && v >= (UINT)r.bend)
        {
            wr32(out->p + o, (UINT)((long)v + delta));
        }
    }
    po = rd32(base + 0x30);
    if (po && po <= (UINT)r.pscdx && po + 8u * base[2] <= (UINT)r.pscdx)
    {
        for (i = 0; i < base[2] * 2; i++)
        {
            UINT v = rd32(base + po + 4u * (UINT)i);
            if (v && v >= (UINT)r.bend)
            {
                wr32(out->p + po + 4u * (UINT)i, (UINT)((long)v + delta));
            }
        }
    }
    return 0;
}

/* The names of the header words at 0x08, 0x0C ... 0x60 of an RDT. */
static const char* const g_slotname[23] = {
    "pEdt0", "pVh0", "pVb0", "padd0", "padd1", "pRbj_end", "pSca", "pRcut", "pVcut", "pLight", "pOmodel", "pFloor",
    "pBlock", "pMessage", "pMessage_sub", "pScrl", "pScdx", "pScd", "pEsp_hed", "pEsp_end", "pEsp_tim",
    "pEsp_tim_end", "pRbj"
};

static void note_first(ScdSpliceInfo* si, const char* fmt, ...)
{
    va_list ap;
    if (si->note[0])
    {
        return;
    }
    va_start(ap, fmt);
    vsnprintf(si->note, sizeof(si->note), fmt, ap);
    va_end(ap);
}

/* True when the 16 bytes at the new target equal the 16 bytes at the old target (clamped at the file ends). */
static int target_same(const UCHAR* old, long on, UINT v, const UCHAR* nw, long nn, UINT w)
{
    long len = 16;
    if (v >= (UINT)on || w >= (UINT)nn)
    {
        return v >= (UINT)on && w >= (UINT)nn;
    }
    if (on - (long)v < len)
    {
        len = on - (long)v;
    }
    if (nn - (long)w < len)
    {
        len = nn - (long)w;
    }
    return memcmp(old + v, nw + w, (size_t)len) == 0;
}

/*
    Checks a spliced RDT against the original without using the splice code: the head differs only in
    pointer words that moved by the size change, the SCD is the compiled blocks, the tail is byte for
    byte the old tail, and every pointer still reaches the same bytes it reached before.
*/
static void preserve_check(const UCHAR* old, long on, const UCHAR* nw, long nn, const RdtInfo* r,
                           const Buf* b1, const Buf* b2, ScdSpliceInfo* si)
{
    long delta = nn - on;
    long nbend = (long)r->pscdx + b1->n + b2->n;
    UCHAR* cov;
    long k;
    int o;
    int i;
    UINT po = rd32(old + 0x30);
    int nom = old[2] * 2;
    UINT npo;
    int om_ok;
    si->nonscd_diff = 0;
    si->ptr_bad = 0;
    si->n_slot = 0;
    si->n_omodel = 0;
    si->note[0] = 0;
    if (nn != on + (long)b1->n + b2->n - (r->bend - r->pscdx) || nbend > nn)
    {
        si->nonscd_diff++;
        note_first(si, "the new file size does not match the new blocks");
        si->preserved = 0;
        return;
    }
    cov = (UCHAR*)xrealloc(NULL, (size_t)r->pscdx + 1);
    memset(cov, 0, (size_t)r->pscdx + 1);
    for (o = 8; o < 0x64; o += 4)
    {
        memset(cov + o, 1, 4);
    }
    om_ok = po && (long)po + 8L * old[2] <= on;
    npo = po >= (UINT)r->bend ? (UINT)((long)po + delta) : po;
    if (om_ok && (long)po + 8L * old[2] <= r->pscdx)
    {
        memset(cov + po, 1, (size_t)nom * 4);
    }
    /* head: everything outside the pointer words is unchanged */
    for (k = 0; k < r->pscdx; k++)
    {
        if (!cov[k] && old[k] != nw[k])
        {
            if (!si->nonscd_diff)
            {
                note_first(si, "byte 0x%lX of the head changed outside the pointer words", k);
            }
            si->nonscd_diff++;
        }
    }
    free(cov);
    /* the SCD is exactly the compiled blocks */
    if ((b1->n && memcmp(nw + r->pscdx, b1->p, (size_t)b1->n)) || (b2->n && memcmp(nw + r->pscdx + b1->n, b2->p, (size_t)b2->n)))
    {
        si->nonscd_diff++;
        note_first(si, "the SCD in the new file differs from the compiled blocks");
    }
    /* the tail is the old tail */
    for (k = 0; k < on - r->bend; k++)
    {
        if (old[r->bend + k] != nw[nbend + k])
        {
            if (!si->nonscd_diff)
            {
                note_first(si, "byte 0x%lX of the tail changed", (long)r->bend + k);
            }
            si->nonscd_diff++;
        }
    }
    /* header slots */
    for (o = 8; o < 0x64; o += 4)
    {
        UINT v = rd32(old + o);
        UINT w = rd32(nw + o);
        UINT want;
        if (o == 0x4C)
        {
            want = (UINT)(r->pscdx + b1->n);
        }
        else if (o == 0x48)
        {
            want = v;
        }
        else
        {
            want = v && v >= (UINT)r->bend ? (UINT)((long)v + delta) : v;
        }
        if (w != want)
        {
            si->ptr_bad++;
            note_first(si, "header slot %s is 0x%X, expected 0x%X", g_slotname[(o - 8) / 4], w, want);
        }
        else if (o != 0x48 && o != 0x4C && o != 0x30 && w && !target_same(old, on, v, nw, nn, w))
        {
            si->ptr_bad++;
            note_first(si, "header slot %s does not reach the bytes it reached before", g_slotname[(o - 8) / 4]);
        }
        if (w != v && si->n_slot < 24)
        {
            ScdSlotChange* sc = &si->slot[si->n_slot++];
            sc->index = o / 4;
            snprintf(sc->name, sizeof(sc->name), "%s", g_slotname[(o - 8) / 4]);
            sc->old_v = v;
            sc->new_v = w;
        }
        if (w & 3)
        {
            note_first(si, "header slot %s is not 4-aligned", g_slotname[(o - 8) / 4]);
        }
    }
    /* the Omodel pointer table, wherever it is */
    if (om_ok && (long)npo + 8L * old[2] <= nn)
    {
        for (i = 0; i < nom; i++)
        {
            UINT v = rd32(old + po + 4u * (UINT)i);
            UINT w = rd32(nw + npo + 4u * (UINT)i);
            UINT want = v && v >= (UINT)r->bend ? (UINT)((long)v + delta) : v;
            if (w != want)
            {
                si->ptr_bad++;
                note_first(si, "Omodel pointer %d is 0x%X, expected 0x%X", i, w, want);
            }
            else if (w && !target_same(old, on, v, nw, nn, w))
            {
                si->ptr_bad++;
                note_first(si, "Omodel pointer %d does not reach the bytes it reached before", i);
            }
            if (w != v)
            {
                si->n_omodel++;
            }
        }
    }
    si->preserved = si->nonscd_diff == 0 && si->ptr_bad == 0;
}

static void preserve_check_re1(const UCHAR* old, long on, const UCHAR* nw, long nn, const Buf* b1, const Buf* b2, const Buf* b3,
                               ScdSpliceInfo* si);
static int re1_new_main(const UCHAR* rp, long rn);

static int splice_info(const UCHAR* base, long bn, const Buf* b1, const Buf* b2, const Buf* b3, const UCHAR* rp, long rn, ScdSpliceInfo* si)
{
    RdtInfo r;
    memset(si, 0, sizeof(*si));
    if (g_game != profile_re2ds())
    {
        /* RE1 rooms: the scripts are the init and main chains (and the event section when b3 is given) */
        int reg[2][2];
        si->old_size = bn;
        si->new_size = rn;
        si->delta = rn - bn;
        si->new_init = b1->n;
        si->new_event = b2->n;
        si->new_scd = (long)b1->n + b2->n;
        si->old_sum = scd_checksum8(base, bn);
        si->new_sum = scd_checksum8(rp, rn);
        si->old_sectors = scd_sectors(bn);
        si->new_sectors = scd_sectors(rn);
        if (g_game->regions(base, bn, reg) < 0)
        {
            return -1;
        }
        si->pscdx = reg[0][0];
        si->old_pscd = reg[1][0];
        si->old_bend = reg[1][1];
        si->old_scd = reg[1][1] - reg[0][0];
        si->new_bend = reg[0][0] + b1->n + b2->n;
        si->new_pscd = re1_new_main(rp, rn);
        preserve_check_re1(base, bn, rp, rn, b1, b2, b3, si);
        return 0;
    }
    if (rdt_info(base, bn, &r) < 0)
    {
        return -1;
    }
    si->old_size = bn;
    si->new_size = rn;
    si->delta = rn - bn;
    si->old_scd = r.bend - r.pscdx;
    si->new_scd = (long)b1->n + b2->n;
    si->new_init = b1->n;
    si->new_event = b2->n;
    si->pscdx = r.pscdx;
    si->old_pscd = r.pscd;
    si->new_pscd = rn >= 0x64 ? (int)rd32(rp + 0x4C) : 0;
    si->old_bend = r.bend;
    si->new_bend = r.pscdx + b1->n + b2->n;
    si->old_sum = scd_checksum8(base, bn);
    si->new_sum = scd_checksum8(rp, rn);
    si->old_sectors = scd_sectors(bn);
    si->new_sectors = scd_sectors(rn);
    if (rn < 0x64)
    {
        si->nonscd_diff = 1;
        snprintf(si->note, sizeof(si->note), "the new file is too small to be an RDT");
        return 0;
    }
    preserve_check(base, bn, rp, rn, &r, b1, b2, si);
    return 0;
}

static void ensure_init(void);
static int check_input(const unsigned char* d, long n, const char* what);

int scd_preserve_check(const unsigned char* old_rdt, long on, const unsigned char* new_rdt, long nn,
                       const ScdBuf* init_blk, const ScdBuf* event_blk, ScdSpliceInfo* info)
{
    int rc;
    API_BEGIN(SCD_E_FATAL);
    ensure_init();
    err_clear();
    rc = check_input(old_rdt, on, "check");
    if (rc == 0)
    {
        rc = check_input(new_rdt, nn, "check");
    }
    if (rc == 0 && (!init_blk || !event_blk || !info))
    {
        rc = fail("missing argument");
    }
    if (rc == 0)
    {
        rc = splice_info(old_rdt, on, init_blk, event_blk, NULL, new_rdt, nn, info);
    }
    API_END();
    return rc < 0 ? SCD_E_FAIL : SCD_OK;
}

/* ------------------------------------------------------------ headers and sources */

/* The headers every decompiled script includes are named in g_emit_inc, above. */

/* Loads what the source includes and makes the header symbols permanent. */
static int prepare_source(const char* src, const char* file, ScdDiagList* dg)
{
    char dir[MAX_PATH_S];
    const char* dp = NULL;
    int rc;
    source_game(src);
    if (file && file[0] != '<')
    {
        dir_of(file, dir, sizeof(dir));
        dp = dir;
    }
    rc = load_includes_from_source(src, dp, file ? file : "", dg);
    if (g_nloaded != g_finished)
    {
        finish_headers();
        if (g_oppath[0] && !g_opchecked)
        {
            int nd = 0;
            g_opchecked = 1;
            op_header_check(g_oppath, 0, &nd);
        }
    }
    return rc;
}

/* Loads the headers a decompiled script includes, so the decompiler can name values. */
static int load_emit_headers(const char* dir)
{
    size_t i;
    int missing = 0;
    for (i = 0; i < (size_t)g_game->ninc; i++)
    {
        if (load_header_file(g_game->inc[i], dir, 0) < 0)
        {
            sink_warn("", 0, "cannot find %s (use -I <dir>); values stay numeric", g_game->inc[i]);
            missing++;
        }
    }
    if (g_nloaded != g_finished)
    {
        finish_headers();
    }
    return missing;
}

/* Compile source text to the two assembled blocks (first error only). */
static int compile_blocks(const char* src, const char* file, Buf* b1, Buf* b2, Buf* b3)
{
    static Prog pr;
    int rc;
    memset(&pr, 0, sizeof(pr));
    rc = prepare_source(src, file, NULL);
    if (rc == 0)
    {
        rc = compile_source(src, file, &pr, NULL);
    }
    if (rc == 0)
    {
        rc = assemble_block(&pr.b[0], b1);
    }
    if (rc == 0)
    {
        rc = assemble_block(&pr.b[1], b2);
    }
    if (rc == 0 && b3)
    {
        rc = assemble_events(&pr.ev, b3);
    }
    prog_free(&pr);
    return rc;
}

static const char* base_name(const char* path)
{
    const char* s = strrchr(path, '\\');
    const char* t = strrchr(path, '/');
    if (t > s)
    {
        s = t;
    }
    return s ? s + 1 : path;
}

/* ------------------------------------------------------------------ the exported interface */

static int g_ready;

static void pub_ops_build(void);
static void pub_syms_free(void);

static void ensure_init(void)
{
    if (!g_game)
    {
        g_game = profile_re2ds();
    }
    if (!g_ready)
    {
        init_ops();
        bind_uses();
        pub_ops_build();
        g_finished = -1;
        g_ready = 1;
    }
}

static int g_game_forced;
static void reset_headers(void);

/* Switches the opcode table, bindings and header symbols to another game. */
static void select_game(const GameProfile* g)
{
    ensure_init();
    if (g_game != g)
    {
        reset_headers();
        g_game = g;
        g_ready = 0;
        ensure_init();
    }
}

/* An RDT: the game it belongs to, unless one was chosen with scd_set_game. */
static void auto_game(const UCHAR* d, long n)
{
    int sz[3];
    if (g_game_forced)
    {
        return;
    }
    if (is_bare_re1(d, n, sz))
    {
        const GameProfile* g = profile_named((const char*)d + 16);
        if (g)
        {
            select_game(g);
        }
    }
    else if (is_rdt_re2(d, n))
    {
        select_game(profile_re2ds());
    }
    else if (profile_re1()->is_rdt(d, n))
    {
        if (!g_game->chain || g_game->packed)
        {
            select_game(profile_re1());
        }
    }
    else if (is_rdt_re1sat(d, n))
    {
        select_game(profile_named("re1sat"));
    }
    else if (is_rdt_re1nds(d, n))
    {
        select_game(profile_named("re1nds"));
    }
}

/* A source: the game its "#pragma scd game <name>" line names, else RE2, unless a game was chosen. */
static void source_game(const char* src)
{
    const GameProfile* g = NULL;
    const char* t;
    if (g_game_forced || !src)
    {
        return;
    }
    t = strstr(src, "#pragma scd game ");
    if (t)
    {
        char name[16];
        size_t k = 0;
        t += 17;
        while ((isalnum((UCHAR)*t) || *t == '_') && k < sizeof(name) - 1)
        {
            name[k++] = *t++;
        }
        name[k] = 0;
        g = profile_named(name);
    }
    select_game(g ? g : profile_re2ds());
}


int scd_set_game(const char* name)
{
    int rc = SCD_OK;
    API_BEGIN(SCD_E_FATAL);
    if (!name || !*name)
    {
        g_game_forced = 0;
    }
    else if (profile_named(name))
    {
        select_game(profile_named(name));
        g_game_forced = 1;
    }
    else
    {
        rc = SCD_E_FAIL;
    }
    API_END();
    return rc;
}

const char* scd_game(void)
{
    ensure_init();
    return g_game->name;
}

int scd_init(void)
{
    API_BEGIN(SCD_E_FATAL);
    ensure_init();
    API_END();
    return SCD_OK;
}

static void reset_headers(void)
{
    int i;
    for (i = 0; i < g_ngrp; i++)
    {
        free(g_grp[i].mem);
    }
    memset(g_grp, 0, sizeof(g_grp));
    g_ngrp = 0;
    g_nsym = 0;
    g_nsym_builtin = 0;
    memset(g_symhash, 0, sizeof(g_symhash));
    g_nloaded = 0;
    memset(g_hfile, 0, sizeof(g_hfile));
    g_oppath[0] = 0;
    g_opchecked = 0;
    memset(g_bitsym, 0, sizeof(g_bitsym));
    memset(g_bitrow, 0, sizeof(g_bitrow));
    g_finished = -1;
    g_hdr_gen++;
    pub_syms_free();
    scd_docs_reset();
}

void scd_reset_headers(void)
{
    API_BEGIN_VOID();
    reset_headers();
    API_END();
}

int scd_configure(const ScdConfig* cfg)
{
    int i;
    API_BEGIN(SCD_E_FATAL);
    if (!cfg || cfg->n_inc < 0 || cfg->n_inc > SCD_MAX_INC)
    {
        API_END();
        return SCD_E_FAIL;
    }
    g_ninc = 0;
    for (i = 0; i < cfg->n_inc; i++)
    {
        if (cfg->inc_dir[i] && cfg->inc_dir[i][0])
        {
            snprintf(g_incdir[g_ninc++], MAX_PATH_S, "%s", cfg->inc_dir[i]);
        }
    }
    snprintf(g_defdir, sizeof(g_defdir), "%s", cfg->def_dir ? cfg->def_dir : "");
    reset_headers();
    API_END();
    return SCD_OK;
}

int scd_emit_header_count(void)
{
    ensure_init();
    return g_game->ninc;
}

const char* scd_emit_header_name(int i)
{
    return i >= 0 && i < scd_emit_header_count() ? g_game->inc[i] : NULL;
}

int scd_header_files(ScdHeaderFile* out, int max)
{
    int i;
    API_BEGIN(0);
    for (i = 0; out && i < g_nloaded && i < max; i++)
    {
        snprintf(out[i].path, sizeof(out[i].path), "%s", g_hfile[i].path);
        out[i].mtime = g_hfile[i].mtime;
    }
    i = g_nloaded;
    API_END();
    return i;
}

int scd_headers_stale(void)
{
    int i;
    int stale = 0;
    API_BEGIN(0);
    for (i = 0; i < g_nloaded; i++)
    {
        if (file_mtime(g_hfile[i].path) != g_hfile[i].mtime)
        {
            stale = 1;
        }
    }
    API_END();
    return stale;
}

const char* scd_op_header_path(void)
{
    return g_oppath;
}

int scd_find_header(const char* name, const char* fromdir, char* out, size_t cap)
{
    int rc;
    API_BEGIN(0);
    rc = find_header(name, fromdir, out, cap);
    API_END();
    return rc;
}

int scd_check_op_header(const char* path, int exact, int* ndecl, ScdDiagList* dg)
{
    int rc;
    ScdDiagList* save;
    API_BEGIN(SCD_E_FATAL);
    save = g_sink;
    g_sink = dg;
    ensure_init();
    rc = op_header_check(path, exact, ndecl);
    g_sink = save;
    API_END();
    return rc;
}

int scd_protos(ScdBuf* text)
{
    char** l;
    int n;
    int i;
    API_BEGIN(SCD_E_FATAL);
    memset(text, 0, sizeof(*text));
    ensure_init();
    l = build_protos(&n);
    for (i = 0; i < n; i++)
    {
        buf_fmt(text, "%s\n", l[i]);
    }
    free_strlist(l, n);
    buf_need(text, 0);
    text->p[text->n] = 0;
    API_END();
    return n;
}

/* Reports the failure the last call recorded and turns the result into a return code. */
static int api_result(int rc, ScdDiagList* dg, const char* file)
{
    if (rc < 0)
    {
        diag_from_err(dg, file);
        return SCD_E_FAIL;
    }
    return rc;
}

static int check_input(const unsigned char* d, long n, const char* what)
{
    if (!d || n < 0 || n > SCD_MAX_FILE)
    {
        return fail("%s: unusable input size", what);
    }
    return 0;
}

/* Zero terminates a text buffer without counting the terminator. */
static void buf_term(Buf* b)
{
    buf_need(b, 0);
    b->p[b->n] = 0;
}

int scd_probe(const unsigned char* d, long n, ScdContainer* out, ScdDiagList* dg)
{
    int rc = 0;
    int reg[2][2];
    int b;
    Buf probe_unp;
    ScdDiagList* save;
    memset(&probe_unp, 0, sizeof(probe_unp));
    API_BEGIN(SCD_E_FATAL);
    save = g_sink;
    g_sink = dg;
    ensure_init();
    memset(out, 0, sizeof(*out));
    err_clear();
    out->size = n;
    rc = check_input(d, n, "probe");
    if (rc == 0)
    {
        /* a packed (Saturn) room is probed unpacked; the offsets are those of the unpacked RDT */
        auto_game(d, n);
        d = g_game->packed ? room_bytes(d, n, &probe_unp, &n) : d;
        rc = d ? 0 : -1;
    }
    if (rc == 0)
    {
        out->is_rdt = is_rdt(d, n);
        rc = out->is_rdt ? rdt_regions(d, n, reg) : bare_regions(d, n, reg);
    }
    if (rc == 0)
    {
        BMap m;
        RdtInfo r;
        if (out->is_rdt && rdt_info(d, n, &r) == 0)
        {
            out->pscdx = r.pscdx;
            out->pscd = r.pscd;
            out->bend = r.bend;
        }
        out->init_start = reg[0][0];
        out->init_end = reg[0][1];
        out->event_start = reg[1][0];
        out->event_end = reg[1][1];
        out->scd_len = (reg[1][1] > reg[1][0] ? reg[1][1] : reg[0][1]) - reg[0][0];
        for (b = 0; b < 2; b++)
        {
            int cnt = 0;
            if (reg[b][1] > reg[b][0] && scan_block(d, reg[b][0], reg[b][1], &m) == 0 && m.valid)
            {
                cnt = m.n;
            }
            if (b == 0)
            {
                out->n_init = cnt;
            }
            else
            {
                out->n_event = cnt;
            }
        }
        err_clear();
        if (out->n_init == 0)
        {
            rc = fail("no readable init block");
        }
        else
        {
            out->valid = 1;
        }
    }
    buf_free(&probe_unp);
    rc = api_result(rc, dg, "");
    g_sink = save;
    API_END();
    return rc;
}

const char* scd_block_label(int blk)
{
    ensure_init();
    if (blk == 0 || blk == 1)
    {
        return g_game->blk[blk];
    }
    return blk == 2 && g_game->slot_ev ? "event" : NULL;
}

int scd_bare(const ScdCompiled* c, ScdBuf* out)
{
    int rc = 0;
    API_BEGIN(SCD_E_FATAL);
    ensure_init();
    memset(out, 0, sizeof(*out));
    if (g_game->chain)
    {
        bare_re1_build(out, g_game->name, c->blk[0].p, c->blk[0].n, c->blk[1].p, c->blk[1].n, c->evt.p, c->evt.n);
    }
    else
    {
        buf_put(out, c->blk[0].p, c->blk[0].n);
        buf_put(out, c->blk[1].p, c->blk[1].n);
    }
    API_END();
    return rc;
}

int scd_extract(const unsigned char* rdt, long n, ScdBuf* bare, ScdDiagList* dg)
{
    int rc;
    RdtInfo r;
    ScdDiagList* save;
    API_BEGIN(SCD_E_FATAL);
    save = g_sink;
    g_sink = dg;
    memset(bare, 0, sizeof(*bare));
    memset(&r, 0, sizeof(r));
    ensure_init();
    err_clear();
    rc = check_input(rdt, n, "extract");
    if (rc == 0)
    {
        auto_game(rdt, n);
    }
    if (rc == 0 && g_game->chain)
    {
        /* RE1: the SCD1 bare file (init, main and event sections) of the room, unpacked first on the Saturn */
        Buf unp;
        long rn = n;
        const UCHAR* rb = room_bytes(rdt, n, &unp, &rn);
        int reg[2][2];
        int er[2];
        rc = !rb ? -1 : !is_rdt(rb, rn) ? fail("not an RDT file") : rdt_regions(rb, rn, reg);
        if (rc == 0)
        {
            int ev = ev_region(rb, rn, reg, er);
            bare_re1_build(bare, g_game->name, rb + reg[0][0], reg[0][1] - reg[0][0], rb + reg[1][0], reg[1][1] - reg[1][0],
                           ev ? rb + er[0] : NULL, ev ? er[1] - er[0] : 0);
        }
        buf_free(&unp);
    }
    else if (rc == 0)
    {
        rc = rdt_info(rdt, n, &r);
        if (rc == 0)
        {
            buf_put(bare, rdt + r.pscdx, r.bend - r.pscdx);
        }
    }
    rc = api_result(rc, dg, "");
    g_sink = save;
    API_END();
    return rc;
}

/*
    The splice and its report: a packed (Saturn) room is spliced unpacked and packed again (the original file
    when nothing changed); b3 (non-empty) replaces the RE1 event section too.
*/
static int splice_full(const UCHAR* base, long bn, const Buf* b1, const Buf* b2, const Buf* b3, Buf* out, ScdSpliceInfo* info,
                       ScdDiagList* dg)
{
    Buf unp;
    long rn = bn;
    int rc;
    const UCHAR* rb = room_bytes(base, bn, &unp, &rn);
    rc = rb ? splice_rdt(rb, rn, b1, b2, b3, out) : -1;
    if (rc == 0)
    {
        ScdSpliceInfo local;
        ScdSpliceInfo* si = info ? info : &local;
        splice_info(rb, rn, b1, b2, b3, out->p, out->n, si);
        if (!si->preserved)
        {
            diag_add(dg, SCD_SEV_WARNING, "", 0, 0, 0, "the new RDT does not preserve the original: %s", si->note);
        }
        if (rb != base)
        {
            Buf packed;
            memset(&packed, 0, sizeof(packed));
            if (out->n == rn && !memcmp(out->p, rb, (size_t)rn))
            {
                buf_put(&packed, base, (int)bn);    /* unchanged: the original packed file */
            }
            else if (sat_pack(out->p, out->n, &packed) < 0)
            {
                rc = -1;
            }
            buf_free(out);
            *out = packed;
            si->old_size = bn;
            si->new_size = out->n;
            si->delta = out->n - bn;
            si->old_sum = scd_checksum8(base, bn);
            si->new_sum = scd_checksum8(out->p, out->n);
            si->old_sectors = scd_sectors(bn);
            si->new_sectors = scd_sectors(out->n);
        }
    }
    buf_free(&unp);
    return rc;
}

int scd_splice(const unsigned char* base, long bn, const ScdBuf* init_blk, const ScdBuf* event_blk,
               ScdBuf* out, ScdSpliceInfo* info, ScdDiagList* dg)
{
    return scd_splice_ev(base, bn, init_blk, event_blk, NULL, out, info, dg);
}

int scd_splice_ev(const unsigned char* base, long bn, const ScdBuf* init_blk, const ScdBuf* event_blk, const ScdBuf* events,
                  ScdBuf* out, ScdSpliceInfo* info, ScdDiagList* dg)
{
    int rc;
    ScdDiagList* save;
    API_BEGIN(SCD_E_FATAL);
    save = g_sink;
    g_sink = dg;
    memset(out, 0, sizeof(*out));
    ensure_init();
    err_clear();
    rc = check_input(base, bn, "splice");
    if (rc == 0 && (!init_blk || !event_blk || init_blk->n == 0 || event_blk->n == 0))
    {
        rc = fail("the init block and the event block must both be present to splice into an RDT");
    }
    if (rc == 0)
    {
        rc = splice_full(base, bn, init_blk, event_blk, events, out, info, dg);
    }
    if (rc < 0)
    {
        buf_free(out);
    }
    rc = api_result(rc, dg, "");
    g_sink = save;
    API_END();
    return rc;
}

int scd_insert(const unsigned char* bare, long n, const unsigned char* base, long bn,
               ScdBuf* out, ScdSpliceInfo* info, ScdDiagList* dg)
{
    int rc;
    int reg[2][2];
    Buf b1;
    Buf b2;
    ScdDiagList* save;
    API_BEGIN(SCD_E_FATAL);
    save = g_sink;
    g_sink = dg;
    memset(out, 0, sizeof(*out));
    memset(&b1, 0, sizeof(b1));
    memset(&b2, 0, sizeof(b2));
    ensure_init();
    err_clear();
    rc = check_input(bare, n, "insert");
    if (rc == 0)
    {
        rc = check_input(base, bn, "insert");
    }
    if (rc == 0)
    {
        int sz[3];
        if (is_bare_re1(bare, n, sz))
        {
            /* RE1: the three sections of the SCD1 file, the event section only when the file has one */
            Buf b3;
            memset(&b3, 0, sizeof(b3));
            auto_game(bare, n);
            buf_put(&b1, bare + BARE1_HDR, sz[0]);
            buf_put(&b2, bare + BARE1_HDR + sz[0], sz[1]);
            buf_put(&b3, bare + BARE1_HDR + sz[0] + sz[1], sz[2]);
            rc = splice_full(base, bn, &b1, &b2, &b3, out, info, dg);
            if (rc < 0)
            {
                buf_free(out);
            }
            buf_free(&b1);
            buf_free(&b2);
            buf_free(&b3);
            rc = api_result(rc, dg, "");
            g_sink = save;
            API_END();
            return rc;
        }
        rc = bare_regions(bare, n, reg);
        if (rc == 0 && reg[1][1] == 0)
        {
            rc = fail("no event block found");
        }
    }
    if (rc == 0)
    {
        buf_put(&b1, bare + reg[0][0], reg[0][1] - reg[0][0]);
        buf_put(&b2, bare + reg[1][0], reg[1][1] - reg[1][0]);
        rc = splice_rdt(base, bn, &b1, &b2, NULL, out);
    }
    if (rc == 0)
    {
        ScdSpliceInfo local;
        ScdSpliceInfo* si = info ? info : &local;
        splice_info(base, bn, &b1, &b2, NULL, out->p, out->n, si);
        if (!si->preserved)
        {
            diag_add(dg, SCD_SEV_WARNING, "", 0, 0, 0, "the new RDT does not preserve the original: %s", si->note);
        }
    }
    else
    {
        buf_free(out);
    }
    buf_free(&b1);
    buf_free(&b2);
    rc = api_result(rc, dg, "");
    g_sink = save;
    API_END();
    return rc;
}

int scd_decompile(const unsigned char* d, long n, const char* srcname, const char* hdr_dir,
                  ScdBuf* text, ScdDecompInfo* info, ScdDiagList* dg)
{
    Buf unpacked;
    int rc;
    int reg[2][2];
    int nscr[2];
    Stats* st;
    ScdDiagList* save;
    API_BEGIN(SCD_E_FATAL);
    save = g_sink;
    g_sink = dg;
    memset(&unpacked, 0, sizeof(unpacked));
    memset(text, 0, sizeof(*text));
    if (info)
    {
        memset(info, 0, sizeof(*info));
    }
    ensure_init();
    err_clear();
    st = (Stats*)xrealloc(NULL, sizeof(Stats));
    memset(st, 0, sizeof(*st));
    nscr[0] = nscr[1] = 0;
    rc = check_input(d, n, "decompile");
    if (rc == 0)
    {
        auto_game(d, n);
        load_emit_headers(hdr_dir);
        d = room_bytes(d, n, &unpacked, &n);
        rc = !d ? -1 : is_rdt(d, n) ? rdt_regions(d, n, reg) : bare_regions(d, n, reg);
    }
    if (rc == 0)
    {
        ev_owners_set(d, n, reg);
        rc = decompile_regions(d, reg, srcname ? srcname : "", text, st, nscr);
        if (rc == 0)
        {
            decompile_events(d, n, reg, text, st);
        }
    }
    if (rc == 0)
    {
        buf_term(text);
        if (info)
        {
            info->scripts = st->scripts;
            info->raw = st->raw;
            info->n_init = nscr[0];
            info->n_event = nscr[1];
            info->n_raw_names = st->n_raw_names;
            memcpy(info->raw_names, st->raw_names, sizeof(info->raw_names));
            info->events = st->ev;
            info->raw_events = st->ev_raw;
            info->raw_items = st->ev_rawitems;
        }
    }
    else
    {
        buf_free(text);
    }
    free(st);
    buf_free(&unpacked);
    ar_reset();
    rc = api_result(rc, dg, "");
    g_sink = save;
    API_END();
    return rc;
}

/* Fills a missing-script diagnostic for the first gap of every block; returns how many gaps there are. */
static int report_gaps(const Prog* pr, const char* file, ScdDiagList* dg)
{
    int b;
    int i;
    int gaps = 0;
    for (b = 0; b < 2; b++)
    {
        for (i = 0; i < pr->b[b].count; i++)
        {
            if (!pr->b[b].s[i].present)
            {
                int j;
                int line = 0;
                int col = 0;
                for (j = i + 1; j < pr->b[b].count; j++)
                {
                    if (pr->b[b].s[j].present)
                    {
                        line = pr->b[b].s[j].line;
                        col = pr->b[b].s[j].col;
                        break;
                    }
                }
                diag_add(dg, SCD_SEV_ERROR, file, line, col, 0, "script %d is missing (indices must be contiguous from 0)", i);
                gaps++;
                break;
            }
        }
    }
    return gaps;
}

int scd_compile(const char* src, int len, const char* file, ScdCompiled* out)
{
    int rc = 0;
    char* text = NULL;
    Prog pr;
    Cc cc;
    int b;
    int i;
    ScdDiagList* save;
    API_BEGIN(SCD_E_FATAL);
    save = g_sink;
    memset(out, 0, sizeof(*out));
    memset(&pr, 0, sizeof(pr));
    memset(&cc, 0, sizeof(cc));
    g_sink = &out->diags;
    ensure_init();
    err_clear();
    if (!file)
    {
        file = "<untitled>";
    }
    if (!src)
    {
        src = "";
    }
    if (len < 0)
    {
        len = (int)strlen(src);
    }
    if (len > SCD_MAX_SRC)
    {
        diag_add(&out->diags, SCD_SEV_ERROR, file, 0, 0, 0, "source text is larger than %d bytes", SCD_MAX_SRC);
        rc = -1;
    }
    else
    {
        const char* z = (const char*)memchr(src, 0, (size_t)len);
        if (z)
        {
            len = (int)(z - src);
        }
        text = (char*)xrealloc(NULL, (size_t)len + 1);
        memcpy(text, src, (size_t)len);
        text[len] = 0;
    }
    if (rc == 0 && prepare_source(text, file, &out->diags) < 0)
    {
        rc = -1;
    }
    if (rc == 0)
    {
        cc.dg = &out->diags;
        cc.want_map = 1;
        rc = compile_source(text, file, &pr, &cc);
        if (rc == 0 && report_gaps(&pr, file, &out->diags))
        {
            rc = -1;
        }
        if (rc == 0)
        {
            for (b = 0; b < 2 && rc == 0; b++)
            {
                if (assemble_block(&pr.b[b], &out->blk[b]) < 0)
                {
                    diag_from_err(&out->diags, file);
                    rc = -1;
                }
            }
        }
        if (rc == 0 && assemble_events(&pr.ev, &out->evt) < 0)
        {
            diag_from_err(&out->diags, file);
            rc = -1;
        }
        if (rc < 0)
        {
            buf_free(&out->blk[0]);
            buf_free(&out->blk[1]);
            buf_free(&out->evt);
        }
        else
        {
            /*
                The offset table holds even offsets only: a script of odd length puts the next one on an odd address,
                and the game reads the USHORT operands of Ifel_ck, Else_ck and the other jump records through
                that address (an address error on the R3000), so the room must not be written.
            */
            for (b = 0; b < 2; b++)
            {
                for (i = 0; i + 1 < pr.b[b].count; i++)
                {
                    const Scr* s = &pr.b[b].s[i];
                    if (s->len & 1)
                    {
                        char nm[32];
                        script_fn_name(nm, b, i);
                        diag_add(&out->diags, SCD_SEV_ERROR, file, s->line, s->col, 0,
                                 "%s is %d bytes long; the next script would start at an odd offset (end it with a Nop)", nm, s->len);
                        rc = -1;
                    }
                }
            }
            if (rc < 0)
            {
                buf_free(&out->blk[0]);
                buf_free(&out->blk[1]);
            }
        }
        /* the scripts that compiled, with their place in the blocks when the blocks were built */
        for (b = 0; b < 3; b++)
        {
            for (i = 0; i < (b < 2 ? pr.b[b].count : MAX_SCR); i++)
            {
                if ((b < 2 ? &pr.b[b].s[i] : &pr.ev.s[i])->present)
                {
                    out->n_scripts++;
                }
            }
        }
        if (out->n_scripts)
        {
            int k = 0;
            out->scripts = (ScdScriptInfo*)xrealloc(NULL, (size_t)out->n_scripts * sizeof(ScdScriptInfo));
            for (b = 0; b < 3; b++)
            {
                for (i = 0; i < (b < 2 ? pr.b[b].count : MAX_SCR); i++)
                {
                    const Scr* s = b < 2 ? &pr.b[b].s[i] : &pr.ev.s[i];
                    ScdScriptInfo* si;
                    if (!s->present)
                    {
                        continue;
                    }
                    si = &out->scripts[k++];
                    memset(si, 0, sizeof(*si));
                    si->blk = b;      /* 2: an RE1 event script; off is its offset in the event section */
                    si->idx = i;
                    if (b < 2)
                    {
                        script_fn_name(si->name, b, i);
                    }
                    else
                    {
                        snprintf(si->name, sizeof(si->name), "sce_event_%02d", i);
                    }
                    si->line_first = s->line;
                    si->line_last = s->line_last;
                    si->off = rc == 0 ? s->boff : -1;
                    si->len = s->len;
                }
            }
        }
        out->map = cc.map;
        out->n_map = cc.nmap;
        cc.map = NULL;
    }
    free(cc.map);
    prog_free(&pr);
    free(text);
    out->ok = scd_diag_count(&out->diags, SCD_SEV_ERROR) == 0 && rc == 0;
    if (!out->ok && scd_diag_count(&out->diags, SCD_SEV_ERROR) == 0)
    {
        diag_from_err(&out->diags, file);
    }
    g_sink = save;
    API_END();
    return out->ok ? SCD_OK : SCD_E_FAIL;
}

void scd_compiled_free(ScdCompiled* c)
{
    if (!c)
    {
        return;
    }
    buf_free(&c->blk[0]);
    buf_free(&c->blk[1]);
    buf_free(&c->evt);
    free(c->scripts);
    free(c->map);
    scd_diag_free(&c->diags);
    memset(c, 0, sizeof(*c));
}

/* decompile -> compile -> splice -> compare, on a buffer */
static int roundtrip_buf(const UCHAR* d, long n, int* raw_scripts, int* total_scripts, ScdRoundtrip* rt)
{
    int reg[2][2];
    int nscr[2];
    int er[2];
    Buf text;
    Buf b1;
    Buf b2;
    Buf b3;
    Buf res;
    Stats* st = (Stats*)xrealloc(NULL, sizeof(Stats));
    int rc = 0;
    long i;
    memset(&text, 0, sizeof(text));
    memset(&b1, 0, sizeof(b1));
    memset(&b2, 0, sizeof(b2));
    memset(&b3, 0, sizeof(b3));
    memset(&res, 0, sizeof(res));
    memset(st, 0, sizeof(*st));
    err_clear();
    if (!is_rdt(d, n))
    {
        fail("not an RDT file");
        rc = -1;
    }
    if (rc == 0 && rdt_regions(d, n, reg) < 0)
    {
        rc = -1;
    }
    if (rc == 0)
    {
        ev_owners_set(d, n, reg);
    }
    if (rc == 0 && decompile_regions(d, reg, "", &text, st, nscr) < 0)
    {
        rc = -1;
    }
    if (rc == 0)
    {
        decompile_events(d, n, reg, &text, st);
    }
    *raw_scripts = st->raw;
    *total_scripts = st->scripts;
    rt->events = st->ev;
    rt->raw_events = st->ev_raw;
    rt->raw_items = st->ev_rawitems;
    rt->event_data = st->ev_data;
    if (rc == 0)
    {
        buf_term(&text);
        rc = compile_blocks((const char*)text.p, "<decompiled>", &b1, &b2, &b3);
    }
    if (rc == 0 && ev_region(d, n, reg, er) && (b3.n != er[1] - er[0] || memcmp(b3.p, d + er[0], (size_t)b3.n)))
    {
        fail("the compiled event section differs from the original");
        rc = -1;
    }
    if (rc == 0 && splice_rdt(d, n, &b1, &b2, &b3, &res) < 0)
    {
        rc = -1;
    }
    if (rc == 0)
    {
        if (res.n != n)
        {
            fail("size differs: %d vs %ld", res.n, n);
            rc = -1;
        }
        else
        {
            for (i = 0; i < n; i++)
            {
                if (res.p[i] != d[i])
                {
                    fail("first difference at 0x%lX (%02X vs %02X)", i, res.p[i], d[i]);
                    rc = -1;
                    break;
                }
            }
        }
    }
    if (rc == 0)
    {
        /* bare SCD round trip: the extracted bytes must equal the assembled blocks */
        Buf bare;
        memset(&bare, 0, sizeof(bare));
        buf_put(&bare, b1.p, b1.n);
        buf_put(&bare, b2.p, b2.n);
        if (bare.n != reg[1][1] - reg[0][0] || memcmp(bare.p, d + reg[0][0], (size_t)bare.n))
        {
            fail("bare SCD differs from the extracted block bytes");
            rc = -1;
        }
        else if (!g_game->chain)
        {
            int r2[2][2];
            if (bare_regions(bare.p, bare.n, r2) < 0 || r2[1][0] != reg[1][0] - reg[0][0] || r2[1][1] != bare.n)
            {
                fail("bare SCD block split does not match");
                rc = -1;
            }
        }
        else
        {
            /*
                RE1: the SCD1 file of the room equals the one of the compiled sections, and it decompiles and
                compiles again to the same sections on its own.
            */
            Buf x, y, t2, c1, c2, c3;
            int ev = ev_region(d, n, reg, er);
            int r2[2][2];
            int nscr2[2];
            Stats* st2 = (Stats*)xrealloc(NULL, sizeof(Stats));
            memset(st2, 0, sizeof(*st2));
            memset(&t2, 0, sizeof(t2));
            memset(&c1, 0, sizeof(c1));
            memset(&c2, 0, sizeof(c2));
            memset(&c3, 0, sizeof(c3));
            bare_re1_build(&x, g_game->name, d + reg[0][0], reg[0][1] - reg[0][0], d + reg[1][0], reg[1][1] - reg[1][0],
                           ev ? d + er[0] : NULL, ev ? er[1] - er[0] : 0);
            bare_re1_build(&y, g_game->name, b1.p, b1.n, b2.p, b2.n, b3.p, b3.n);
            if (x.n != y.n || memcmp(x.p, y.p, (size_t)x.n))
            {
                rc = fail("the SCD1 file of the compiled sections differs from the extracted one");
            }
            if (rc == 0 && (bare_regions(x.p, x.n, r2) < 0 || decompile_regions(x.p, r2, "", &t2, st2, nscr2) < 0))
            {
                rc = -1;
            }
            if (rc == 0)
            {
                decompile_events(x.p, x.n, r2, &t2, st2);
                buf_term(&t2);
                rc = compile_blocks((const char*)t2.p, "<bare>", &c1, &c2, &c3);
            }
            if (rc == 0 && (c1.n != b1.n || c2.n != b2.n || c3.n != b3.n || memcmp(c1.p, b1.p, (size_t)b1.n) ||
                            memcmp(c2.p, b2.p, (size_t)b2.n) || (c3.n && memcmp(c3.p, b3.p, (size_t)c3.n))))
            {
                rc = fail("the SCD1 file decompiles to other sections");
            }
            buf_free(&x);
            buf_free(&y);
            buf_free(&t2);
            buf_free(&c1);
            buf_free(&c2);
            buf_free(&c3);
            free(st2);
        }
        buf_free(&bare);
    }
    buf_free(&text);
    buf_free(&b1);
    buf_free(&b2);
    buf_free(&b3);
    buf_free(&res);
    free(st);
    ar_reset();
    return rc;
}

int scd_roundtrip(const unsigned char* d, long n, const char* hdr_dir, ScdRoundtrip* out, ScdDiagList* dg)
{
    int rc;
    ScdDiagList* save;
    API_BEGIN(SCD_E_FATAL);
    save = g_sink;
    g_sink = dg;
    memset(out, 0, sizeof(*out));
    ensure_init();
    err_clear();
    rc = check_input(d, n, "round trip");
    if (rc == 0)
    {
        Buf unpacked;
        const UCHAR* orig = d;
        long on = n;
        auto_game(d, n);
        load_emit_headers(hdr_dir);
        d = room_bytes(d, n, &unpacked, &n);
        rc = d ? roundtrip_buf(d, n, &out->raw, &out->scripts, out) : -1;
        if (rc == 0 && d != orig)
        {
            /* Saturn: the room packs again (sat_pack verifies the stream); count the files equal to the original */
            Buf packed;
            rc = sat_pack(d, n, &packed) < 0 ? -1 : 0;
            out->packed = 1;
            out->repack_same = rc == 0 && packed.n == on && !memcmp(packed.p, orig, (size_t)on);
            buf_free(&packed);
        }
        buf_free(&unpacked);
    }
    out->ok = rc == 0;
    if (rc < 0)
    {
        snprintf(out->err, sizeof(out->err), "%s", g_err);
    }
    g_sink = save;
    API_END();
    return SCD_OK;
}

/* --------------------------------------------------------- opcode table and browser tables */

static ScdOpDesc g_pubop[256];
static int g_pubop_idx[256];
static int g_pubop_n;

static const char* use_hint(int rule)
{
    switch (rule)
    {
    case R_BIT: return "BIT";
    case R_AOTBANK: return "AOT_BANK";
    case R_AOTBIT: return "AOT_BIT";
    case R_AOTSET: return "AOT_SET";
    case R_PARTS: return "PARTS";
    case R_SUPER: return "SUPER";
    case R_SUBPART: return "SUBPART";
    case R_SEWORK: return "SEWORK";
    case R_DOOR: return "DOOR";
    default: return NULL;
    }
}

static void pub_ops_build(void)
{
    int op;
    g_pubop_n = 0;
    memset(g_pubop, 0, sizeof(g_pubop));
    for (op = 0; op < 256; op++)
    {
        const OpInfo* o = &g_ops[op];
        ScdOpDesc* d;
        int k;
        g_pubop_idx[op] = -1;
        if (!o->valid)
        {
            continue;
        }
        d = &g_pubop[g_pubop_n];
        g_pubop_idx[op] = g_pubop_n++;
        d->name = o->name;
        d->op = op;
        d->len = o->len;
        d->is_pred = is_pred_op(op);
        d->is_ctl = is_ctl_op(op) || op == OP_WHILE || op == OP_EDWHILE;
        d->has_call = is_proto_op(op);
        d->ret = is_int_op(op) ? "int" : "void";
        for (k = 0; k < o->nf; k++)
        {
            const Field* f = &o->f[k];
            ScdParam* p;
            if (f->kind == 'x')
            {
                continue;
            }
            p = &d->param[d->nparam++];
            p->name = f->name;
            p->off = f->off;
            p->size = f->size;
            p->kind = f->kind;
            p->group = f->use ? g_game->use[f->use - 1].group : NULL;
            p->group_is_flags = f->use && g_game->use[f->use - 1].rule == R_MASK;
            p->rule = f->use ? use_hint(g_use[f->use - 1].rule) : NULL;
        }
    }
}

int scd_op_count(void)
{
    int n;
    API_BEGIN(0);
    ensure_init();
    n = g_pubop_n;
    API_END();
    return n;
}

const ScdOpDesc* scd_op_at(int i)
{
    const ScdOpDesc* d = NULL;
    API_BEGIN(NULL);
    ensure_init();
    if (i >= 0 && i < g_pubop_n)
    {
        d = &g_pubop[i];
    }
    API_END();
    return d;
}

const ScdOpDesc* scd_op_by_code(int op)
{
    const ScdOpDesc* d = NULL;
    API_BEGIN(NULL);
    ensure_init();
    if (op >= 0 && op < 256 && g_pubop_idx[op] >= 0)
    {
        d = &g_pubop[g_pubop_idx[op]];
    }
    API_END();
    return d;
}

const ScdOpDesc* scd_op_find(const char* name)
{
    const OpInfo* o;
    const ScdOpDesc* d = NULL;
    API_BEGIN(NULL);
    ensure_init();
    o = name ? find_op(name) : NULL;
    if (o)
    {
        d = &g_pubop[g_pubop_idx[o->op]];
    }
    API_END();
    return d;
}

int scd_script_kind(const char* name, int* idx)
{
    int dummy;
    return script_name(name ? name : "", idx ? idx : &dummy);
}

/* The symbols of the headers, copied so that they survive the table growing. */

static ScdSymbol* g_pubsym;
static int g_npubsym;
static int g_pubsym_gen = -1;

static void pub_syms_free(void)
{
    free(g_pubsym);
    g_pubsym = NULL;
    g_npubsym = 0;
    g_pubsym_gen = -1;
}

int scd_symbols(const ScdSymbol** out)
{
    int n;
    API_BEGIN(0);
    ensure_init();
    if (g_pubsym_gen != g_hdr_gen)
    {
        int i;
        free(g_pubsym);
        g_npubsym = g_nsym_builtin;
        g_pubsym = (ScdSymbol*)xrealloc(NULL, (size_t)(g_npubsym ? g_npubsym : 1) * sizeof(ScdSymbol));
        for (i = 0; i < g_npubsym; i++)
        {
            ScdSymbol* s = &g_pubsym[i];
            memset(s, 0, sizeof(*s));
            snprintf(s->name, sizeof(s->name), "%s", g_sym[i].name);
            s->val = g_sym[i].val;
            s->group = g_sym[i].grp >= 0 && g_sym[i].grp < g_ngrp ? g_sym[i].grp : -1;
            s->group_name = s->group >= 0 ? g_grp[s->group].name : NULL;
            s->group_is_flags = s->group >= 0 && g_grp[s->group].flags;
            s->doc = scd_const_doc(s->name);
        }
        g_pubsym_gen = g_hdr_gen;
    }
    if (out)
    {
        *out = g_pubsym;
    }
    n = g_npubsym;
    API_END();
    return n;
}

int scd_group_count(void)
{
    int n;
    API_BEGIN(0);
    n = g_ngrp;
    API_END();
    return n;
}

int scd_group_at(int i, ScdGroupInfo* out)
{
    int ok = 0;
    API_BEGIN(0);
    if (i >= 0 && i < g_ngrp && out)
    {
        memset(out, 0, sizeof(*out));
        snprintf(out->name, sizeof(out->name), "%s", g_grp[i].name);
        out->is_flags = g_grp[i].flags;
        out->count = g_grp[i].n;
        out->doc = scd_group_doc(g_grp[i].name);
        ok = 1;
    }
    API_END();
    return ok;
}

int scd_group_find(const char* name)
{
    int g;
    API_BEGIN(-1);
    g = name ? group_find(name) : -1;
    API_END();
    return g;
}

int scd_eval(const char* expr, long* v, ScdDiag* err)
{
    Ps p;
    int rc = SCD_E_FAIL;
    long val = 0;
    API_BEGIN(SCD_E_FATAL);
    ensure_init();
    err_clear();
    if (g_nloaded == 0)
    {
        load_emit_headers(NULL);
    }
    if (lex(expr ? expr : "", &p, "<expression>") == 0)
    {
        if (ex_const(&p, &val) == 0 && CUR(&p).kind == T_EOF)
        {
            rc = SCD_OK;
        }
        else if (g_err[0] == 0)
        {
            perr(&p, "unexpected '%s'", CUR(&p).s);
        }
        free(p.t);
    }
    if (rc == SCD_OK)
    {
        if (v)
        {
            *v = val;
        }
    }
    else if (err)
    {
        memset(err, 0, sizeof(*err));
        err->sev = SCD_SEV_ERROR;
        snprintf(err->file, sizeof(err->file), "%s", g_e.file);
        err->line = g_e.line;
        err->col = g_e.col;
        err->len = g_e.len;
        snprintf(err->msg, sizeof(err->msg), "%s", g_e.msg);
    }
    API_END();
    return rc;
}

/* Candidate lists for the argument of an opcode call. */

static int cand_add(ScdCand* out, int max, int n, const char* text, const char* insert, long val, const char* group)
{
    if (out && n < max)
    {
        snprintf(out[n].text, sizeof(out[n].text), "%s", text);
        snprintf(out[n].insert, sizeof(out[n].insert), "%s", insert);
        out[n].val = val;
        snprintf(out[n].group, sizeof(out[n].group), "%s", group ? group : "");
    }
    return n + 1;
}

static int cand_group(const char* gname, ScdCand* out, int max, int n)
{
    int g = group_find(gname);
    int i;
    for (i = 0; g >= 0 && i < g_grp[g].n; i++)
    {
        const Sym* s = &g_sym[g_grp[g].mem[i]];
        n = cand_add(out, max, n, s->name, s->name, s->val, gname);
    }
    return n;
}

/* The index among the call parameters of the field called name, or -1. */
static int param_index(const OpInfo* o, const char* name)
{
    int k;
    int n = 0;
    for (k = 0; k < o->nf; k++)
    {
        if (o->f[k].kind == 'x')
        {
            continue;
        }
        if (!strcmp(o->f[k].name, name))
        {
            return n;
        }
        n++;
    }
    return -1;
}

static int prev_value(const char* const* prev, int nprev, int i, long* v)
{
    ScdDiag e;
    return i >= 0 && i < nprev && prev[i] && scd_eval(prev[i], v, &e) == SCD_OK;
}

int scd_field_candidates(const char* opname, int arg, const char* const* prev_args, int nprev, ScdCand* out, int max)
{
    const OpInfo* o;
    const Field* f = NULL;
    const ParamUse* u;
    int k;
    int cnt = 0;
    int n = 0;
    API_BEGIN(0);
    ensure_init();
    o = opname ? find_op(opname) : NULL;
    for (k = 0; o && k < o->nf; k++)
    {
        if (o->f[k].kind == 'x')
        {
            continue;
        }
        if (cnt++ == arg)
        {
            f = &o->f[k];
            break;
        }
    }
    if (f && f->use)
    {
        u = &g_use[f->use - 1];
        switch (u->rule)
        {
        case R_ENUM:
        case R_MASK:
            n = cand_group(u->group, out, max, n);
            break;
        case R_PARTS:
            n = cand_group("WORK_KIND", out, max, n);
            n = cand_group("WORK_PARTS", out, max, n);
            break;
        case R_SUPER:
            n = cand_group("SUPER_KIND", out, max, n);
            break;
        case R_SUBPART:
            n = cand_group("SUPER_SUB_PART", out, max, n);
            break;
        case R_SEWORK:
            n = cand_group("WORK_KIND", out, max, n);
            break;
        case R_DOOR:
            n = cand_group("DOOR_TYPE", out, max, n);
            n = cand_group("DOOR_FLAG", out, max, n);
            break;
        case R_AOTBANK:
            n = cand_group("FLAG_BANK", out, max, n);
            break;
        case R_AOTSET:
            n = cand_group("SET_OP", out, max, n);
            break;
        case R_BIT:
        case R_AOTBIT:
            {
                long bank = -1;
                long id = -1;
                int have_bank;
                int bi = u->rule == R_BIT ? param_index(o, "Flag") : param_index(o, "Data0");
                have_bank = prev_value(prev_args, nprev, bi, &bank);
                if (u->rule == R_AOTBIT && !(prev_value(prev_args, nprev, param_index(o, "Id"), &id) && flag_chg_area_id(id)))
                {
                    have_bank = 0;
                    break;
                }
                for (k = 0; k < g_nsym_builtin; k++)
                {
                    int b;
                    int bit;
                    int row;
                    for (row = 0; row < NFLAGROW; row++)
                    {
                        if (flag_sym_bit(k, row, &b, &bit))
                        {
                            if (!have_bank || b == bank)
                            {
                                char nm[96];
                                if (scd_flag_bit_name(b, bit, nm, sizeof(nm)))
                                {
                                    const char* gn = g_flagrows[row].bank;
                                    char shown[64];
                                    snprintf(shown, sizeof(shown), "%s", g_sym[k].name);
                                    n = cand_add(out, max, n, shown, nm, bit, gn);
                                }
                            }
                            break;
                        }
                    }
                }
            }
            break;
        default:
            break;
        }
    }
    API_END();
    return n;
}

/* ------------------------------------------------------------------------- disassembly */

int scd_disasm(const unsigned char* script, int len, int blk, int nscr_init, int nscr_event, ScdInsn** out, int* n)
{
    ScdInsn* a = NULL;
    int cnt = 0;
    int cap = 0;
    int pos = 0;
    Buf t;
    PR pr;
    API_BEGIN(SCD_E_FATAL);
    ensure_init();
    *out = NULL;
    *n = 0;
    if (!script || len < 0)
    {
        API_END();
        return SCD_E_FAIL;
    }
    memset(&pr, 0, sizeof(pr));
    pr.out = &t;
    pr.d = script;
    pr.blk = blk ? 1 : 0;
    pr.nscr[0] = nscr_init;
    pr.nscr[1] = nscr_event;
    memset(&t, 0, sizeof(t));
    while (pos < len)
    {
        Insn in;
        ScdInsn* r;
        if (cnt >= cap)
        {
            cap = cap ? cap * 2 : 64;
            a = (ScdInsn*)xrealloc(a, (size_t)cap * sizeof(ScdInsn));
        }
        r = &a[cnt++];
        memset(r, 0, sizeof(*r));
        r->off = pos;
        r->target = -1;
        t.n = 0;
        if (decode_one(script, pos, len, &in, 1) < 0)
        {
            r->op = script[pos];
            r->len = 1;
            buf_fmt(&t, "raw(0x%02X)", script[pos]);
        }
        else
        {
            r->op = in.op;
            r->len = in.len;
            if (!in.canon)
            {
                int j;
                buf_str(&t, "raw(");
                for (j = 0; j < in.len; j++)
                {
                    buf_fmt(&t, "%s0x%02X", j ? ", " : "", script[pos + j]);
                }
                buf_str(&t, ")");
            }
            else if (in.op == OP_WHILE || in.op == OP_EDWHILE)
            {
                buf_fmt(&t, "%s(", g_ops[in.op].name);
                print_terms(&pr, in.term, in.nterm);
                buf_str(&t, ")");
                r->target = insn_target(script, &in);
            }
            else if (is_ctl_op(in.op))
            {
                buf_str(&t, g_ops[in.op].name);
                r->target = insn_target(script, &in);
            }
            else
            {
                print_call(&pr, pos, in.op);
            }
        }
        if (r->target >= 0)
        {
            buf_fmt(&t, " -> 0x%04X", r->target);
        }
        buf_u8(&t, 0);
        snprintf(r->text, sizeof(r->text), "%s", (const char*)t.p);
        pos += r->len;
    }
    buf_free(&t);
    *out = a;
    *n = cnt;
    API_END();
    return SCD_OK;
}

void scd_free_mem(void* p)
{
    scd_xfree(p);
}


/* -------------------------------------------------------------------- game profiles */

/*
    RE1 (Resident Evil / Biohazard, PlayStation retail family, Director's Cut and Dual Shock):
    room scripts are two chains, the init script (RDT header slot +0x60) and the main script
    (+0x64), each a sequence of length-prefixed blocks ended by a zero length; one block is one
    script function. Instruction lengths follow the handlers of Sce_jmp_tbl (0x53 opcodes in the
    Dual Shock version); operands without a known structure are written as P1 (byte 1) and
    W2, W4, ... (the halfwords that follow).

    Three opcodes change length with an operand: Se_on (10 bytes when byte 4 is 0..3, else 6),
    Enemy_prop_set (by byte 3) and Player_prop_set (by byte 1). Their other forms are the table
    entries Se_on6, Enemy_prop_set4 / Enemy_prop_set8 and Player_prop_set2.
*/
static const char* const re1_spec[] = {
    "00 Evt_end 2 1.1.x.00",
    "01 Ifel_ck 2 1.1.u.Ofs",
    "02 Else_ck 2 1.1.u.Ofs",
    "03 Endif 2 1.1.x.00",
    "04 Ck 4 1.1.u.bank 2.1.u.flag 3.1.u.value",
    "05 Set 4 1.1.u.bank 2.1.u.flag 3.1.u.op",
    "06 Byte_ck 4 1.1.u.index 2.1.u.compare 3.1.u.value",
    "07 Cmp 6 1.1.x.00 2.1.u.index 3.1.u.compare 4.2.u.value",
    "08 Byte_set 4 1.1.u.index 2.2.u.value",
    "09 Cut_chg 2 1.1.u.cut",
    "0A Cut_old 2 1.1.x.00",
    "0B Message_on 4 1.1.u.type 2.2.u.message",
    "0C Door_aot_set 26 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.anim_id 11.1.u.snd_bank 12.1.u.tex_index 13.1.u.anim_type 14.1.u.lock 15.1.u.next_stage_room 16.2.s.next_x 18.2.s.next_y 20.2.s.next_z 22.2.s.next_dir 24.1.u.key_item 25.1.u.flags",
    "0D Aot_set 18 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.type 11.1.u.flags 12.2.u.data0 14.2.u.data1 16.2.u.data2",
    "0E Nop 2 1.1.u.arg",
    "0F Mirror_set 8 1.1.u.mode 2.2.u.range_min 4.2.u.range_max 6.2.u.plane",
    "10 Used_item_ck 2 1.1.u.item",
    "11 Picked_item_ck 2 1.1.u.item",
    "12 Aot_reset 10 1.1.u.slot 2.1.u.type 3.1.u.flags 4.2.u.data0 6.2.u.data1 8.2.u.data2",
    "13 Aot_arm 4 1.1.u.slot 2.1.u.type 3.1.u.flags",
    "14 Evt_exec 4 1.1.x.00 2.1.u.task 3.1.e.event",
    "15 Bgm_play 2 1.1.u.seq",
    "16 Bgm_stop 2 1.1.u.seq",
    "17 Se_on 10 1.1.u.bank 2.1.u.sound 3.1.s.arg 4.1.u.where 5.1.u.slot 6.2.s.x 8.2.s.z",
    "18 Item_aot_set 26 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.item 11.1.u.count 12.1.u.model 13.1.u.parent 14.2.s.pos_x 16.2.s.pos_y 18.2.s.pos_z 20.2.u.angle 22.1.u.flag 23.1.u.flags 24.2.u.sparkle",
    "19 Model_flag_set 4 1.1.u.index 2.1.u.value 3.1.x.00",
    "1A Keep_Item_ck 2 1.1.u.item",
    "1B Sce_em_set 22 1.1.u.id 2.1.u.behavior 3.1.u.killed 4.1.u.no_restore 5.1.u.sca_count 6.2.u.rot_x 8.2.u.angle 10.2.u.angle_z 12.2.s.x 14.2.s.y 16.2.s.z 18.1.u.slot 19.1.u.anim_id 20.1.u.anim_frame 21.1.u.sound_set",
    "1C Sce_fade_set 6 1.1.u.mode 2.2.s.level 4.2.u.mask",
    "1D Equipped_item_ck 2 1.1.u.item",
    "1E Xa_on 4 1.1.u.cmd 2.2.u.clip",
    "1F Obj_model_set 28 1.1.u.id 2.1.u.flags 3.1.u.parent 4.2.s.x 6.2.s.y 8.2.s.z 10.2.u.angle 12.2.s.probe1_x 14.2.s.probe1_z 16.2.s.probe2_x 18.2.s.probe2_z 20.2.u.radius 22.2.u.half_height 24.2.u.half_x 26.2.u.half_z",
    "20 Player_pos_set 14 1.1.x.00 2.2.u.rot_x 4.2.u.angle 6.2.u.angle_z 8.2.s.x 10.2.s.y 12.2.s.z",
    "21 Enemy_pos_set 14 1.1.u.slot 2.2.u.rot_x 4.2.u.angle 6.2.u.angle_z 8.2.s.x 10.2.s.y 12.2.s.z",
    "22 Item_count_ck 4 1.1.u.item 2.1.u.compare 3.1.u.value",
    "23 Cut_auto 2 1.1.u.lock",
    "24 Aot_on 4 1.1.u.slot 2.1.u.type 3.1.u.flags",
    "25 Room_sprite_set 4 1.1.x.00 2.1.u.sprite 3.1.u.hide",
    "26 Sep_pause 2 1.1.u.seq",
    "27 Bgm_fade_set 2 1.1.u.seq",
    "28 Enemy_prop_set 6 1.1.x.00 2.1.u.slot 3.1.u.mode 4.2.u.value",
    "29 Movie_on 2 1.1.u.movie",
    "2A Sce_espr_on 12 1.1.u.effect 2.1.u.type 3.1.u.parent 4.2.s.x 6.2.s.y 8.2.s.z 10.2.u.arg",
    "2B Attack_anim_set 4 1.1.u.behavior 2.1.u.anim 3.1.u.frame",
    "2C Sce_Item_lost 2 1.1.u.item",
    "2D Sce_Item_get 4 1.1.u.slot 2.1.u.type 3.1.u.flags",
    "2E Nop_2e 2 1.1.u.seq",
    "2F Snd_pan_vol_set 4 1.1.u.seq 2.1.u.left 3.1.u.right",
    "30 Sca_id_set 12 1.1.u.table 2.1.u.index 3.1.u.floor 4.2.u.x_min 6.2.u.z_min 8.2.u.x_max 10.2.u.z_max",
    "31 Save 4 1.1.u.index 2.2.u.value",
    "32 Obj_clut_set 4 1.1.u.obj 2.1.u.tpage 3.1.u.clut",
    "33 Player_prop_set 4 1.1.u.mode 2.2.u.value",
    "34 Col_chg_set 8 1.1.u.op 2.1.u.bias 3.1.u.c 4.1.u.d 5.1.u.e 6.1.u.f 7.1.u.g",
    "35 Obj_flag_set 4 1.1.u.kind 2.1.u.index 3.1.u.value",
    "36 Obj_field_ck 4 1.1.u.obj 2.1.u.compare 3.1.u.value",
    "37 Sce_bgmtbl_set 4 1.1.u.table 2.1.u.index 3.1.u.value",
    "38 Sce_key_ck 4 1.1.u.negate 2.2.u.keys",
    "39 Enemy_flags_get 2 1.1.u.slot",
    "3A Cut_replace 4 1.1.u.zone 2.1.u.cam_from 3.1.u.cam_to",
    "3B Obj_rotation_set 6 1.1.u.obj 2.2.u.rot_x 4.2.u.angle_z",
    "3C Player_dist_ck 6 1.1.x.00 2.1.u.kind 3.1.u.index 4.2.u.distance",
    "3D Sce_espr_on2 12 1.1.u.effect 2.1.u.type 3.1.u.parent 4.2.s.x 6.2.s.y 8.2.s.z 10.2.u.arg",
    "3E Sce_espr_kill 2 1.1.x.00",
    "3F Dir_ck 6 1.1.x.00 2.2.u.angle_from 4.2.u.angle_to",
    "40 Light_param_set 16 1.1.u.index 2.2.s.vpx 4.2.s.vpy 6.2.s.vpz 8.2.s.vrx 10.2.s.vry 12.2.s.vrz 14.2.u.fov",
    "41 Entity_posy_set 4 1.1.u.target 2.2.s.y",
    "42 Sce_espr_kill2 4 1.1.u.effect 2.1.u.parent 3.1.x.00",
    "43 Bgm_volume_ramp 4 1.1.u.seq 2.1.s.volume 3.1.u.time",
    "44 Evt_kill 2 1.1.u.task",
    "45 Player_posy_add 2 1.1.s.dy",
    "46 Room_lights_set 44 1.1.x.00 2.2.s.l0_x 4.2.s.l0_y 6.2.s.l0_z 8.1.u.l0_r 9.1.u.l0_g 10.1.u.l0_b 11.1.u.l0_type 12.2.u.l0_radius 14.2.s.l1_x 16.2.s.l1_y 18.2.s.l1_z 20.1.u.l1_r 21.1.u.l1_g 22.1.u.l1_b 23.1.u.l1_type 24.2.u.l1_radius 26.2.s.l2_x 28.2.s.l2_y 30.2.s.l2_z 32.1.u.l2_r 33.1.u.l2_g 34.1.u.l2_b 35.1.u.l2_type 36.2.u.l2_radius 38.2.u.ambient_r 40.2.u.ambient_g 42.2.u.ambient_b",
    "47 Obj_transform_set 14 1.1.u.obj 2.2.s.rot_x 4.2.s.angle 6.2.s.angle_z 8.2.s.x 10.2.s.y 12.2.s.z",
    "48 Effect_pool_clear 2 1.1.x.00",
    "49 Room_sprite_hide 2 1.1.u.sprite",
    "4A Bgm_restore 2 1.1.x.00",
    "4B Bgm_stop_all 2 1.1.x.00",
    "4C Item_record_transfer 4 1.1.u.mode 2.1.u.slot 3.1.u.byte",
    "4D Player_joint_tint 2 1.1.x.00",
    "4E Sce_espr_control 4 1.1.u.op 2.2.u.value",
    "4F Vib_set0 6 1.1.u.strength 2.2.u.duration 4.2.u.delay",
    "50 Vib_set1 6 1.1.u.strength 2.2.u.duration 4.2.u.delay",
    "51 Vib_fade_set 8 1.1.u.init 2.1.u.from 3.1.u.to 4.2.u.duration 6.2.u.delay",
    "52 Vibrate_stop 2 1.1.x.00",
    "F0=17 Se_on6 6 1.1.u.bank 2.1.u.sound 3.1.s.arg 4.1.u.where 5.1.u.slot",
    "F1=28 Enemy_prop_set4 4 1.1.x.00 2.1.u.slot 3.1.u.mode",
    "F2=28 Enemy_prop_set8 8 1.1.x.00 2.1.u.slot 3.1.u.mode 4.2.u.value 6.2.u.value2",
    "F3=33 Player_prop_set2 2 1.1.u.mode",
};

/* RE1 PC: 0x4F Sce_costume_set and 0x50 Sce_costume_ck replace the Dual Shock vibration opcodes. */
static const char* const re1pc_spec[] = {
    "00 Evt_end 2 1.1.x.00",
    "01 Ifel_ck 2 1.1.u.Ofs",
    "02 Else_ck 2 1.1.u.Ofs",
    "03 Endif 2 1.1.x.00",
    "04 Ck 4 1.1.u.bank 2.1.u.flag 3.1.u.value",
    "05 Set 4 1.1.u.bank 2.1.u.flag 3.1.u.op",
    "06 Byte_ck 4 1.1.u.index 2.1.u.compare 3.1.u.value",
    "07 Cmp 6 1.1.x.00 2.1.u.index 3.1.u.compare 4.2.u.value",
    "08 Byte_set 4 1.1.u.index 2.2.u.value",
    "09 Cut_chg 2 1.1.u.cut",
    "0A Cut_old 2 1.1.x.00",
    "0B Message_on 4 1.1.u.type 2.2.u.message",
    "0C Door_aot_set 26 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.anim_id 11.1.u.snd_bank 12.1.u.tex_index 13.1.u.anim_type 14.1.u.lock 15.1.u.next_stage_room 16.2.s.next_x 18.2.s.next_y 20.2.s.next_z 22.2.s.next_dir 24.1.u.key_item 25.1.u.flags",
    "0D Aot_set 18 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.type 11.1.u.flags 12.2.u.data0 14.2.u.data1 16.2.u.data2",
    "0E Nop 2 1.1.u.arg",
    "0F Mirror_set 8 1.1.u.mode 2.2.u.range_min 4.2.u.range_max 6.2.u.plane",
    "10 Used_item_ck 2 1.1.u.item",
    "11 Picked_item_ck 2 1.1.u.item",
    "12 Aot_reset 10 1.1.u.slot 2.1.u.type 3.1.u.flags 4.2.u.data0 6.2.u.data1 8.2.u.data2",
    "13 Aot_arm 4 1.1.u.slot 2.1.u.type 3.1.u.flags",
    "14 Evt_exec 4 1.1.x.00 2.1.u.task 3.1.e.event",
    "15 Bgm_play 2 1.1.u.seq",
    "16 Bgm_stop 2 1.1.u.seq",
    "17 Se_on 10 1.1.u.bank 2.1.u.sound 3.1.s.arg 4.1.u.where 5.1.u.slot 6.2.s.x 8.2.s.z",
    "18 Item_aot_set 26 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.item 11.1.u.count 12.1.u.model 13.1.u.parent 14.2.s.pos_x 16.2.s.pos_y 18.2.s.pos_z 20.2.u.angle 22.1.u.flag 23.1.u.flags 24.2.u.sparkle",
    "19 Model_flag_set 4 1.1.u.index 2.1.u.value 3.1.x.00",
    "1A Keep_Item_ck 2 1.1.u.item",
    "1B Sce_em_set 22 1.1.u.id 2.1.u.behavior 3.1.u.killed 4.1.u.no_restore 5.1.u.sca_count 6.2.u.rot_x 8.2.u.angle 10.2.u.angle_z 12.2.s.x 14.2.s.y 16.2.s.z 18.1.u.slot 19.1.u.anim_id 20.1.u.anim_frame 21.1.u.sound_set",
    "1C Sce_fade_set 6 1.1.u.mode 2.2.s.level 4.2.u.mask",
    "1D Equipped_item_ck 2 1.1.u.item",
    "1E Xa_on 4 1.1.u.cmd 2.2.u.clip",
    "1F Obj_model_set 28 1.1.u.id 2.1.u.flags 3.1.u.parent 4.2.s.x 6.2.s.y 8.2.s.z 10.2.u.angle 12.2.s.probe1_x 14.2.s.probe1_z 16.2.s.probe2_x 18.2.s.probe2_z 20.2.u.radius 22.2.u.half_height 24.2.u.half_x 26.2.u.half_z",
    "20 Player_pos_set 14 1.1.x.00 2.2.u.rot_x 4.2.u.angle 6.2.u.angle_z 8.2.s.x 10.2.s.y 12.2.s.z",
    "21 Enemy_pos_set 14 1.1.u.slot 2.2.u.rot_x 4.2.u.angle 6.2.u.angle_z 8.2.s.x 10.2.s.y 12.2.s.z",
    "22 Item_count_ck 4 1.1.u.item 2.1.u.compare 3.1.u.value",
    "23 Cut_auto 2 1.1.u.lock",
    "24 Aot_on 4 1.1.u.slot 2.1.u.type 3.1.u.flags",
    "25 Room_sprite_set 4 1.1.x.00 2.1.u.sprite 3.1.u.hide",
    "26 Sep_pause 2 1.1.u.seq",
    "27 Bgm_fade_set 2 1.1.u.seq",
    "28 Enemy_prop_set 6 1.1.x.00 2.1.u.slot 3.1.u.mode 4.2.u.value",
    "29 Movie_on 2 1.1.u.movie",
    "2A Sce_espr_on 12 1.1.u.effect 2.1.u.type 3.1.u.parent 4.2.s.x 6.2.s.y 8.2.s.z 10.2.u.arg",
    "2B Attack_anim_set 4 1.1.u.behavior 2.1.u.anim 3.1.u.frame",
    "2C Sce_Item_lost 2 1.1.u.item",
    "2D Sce_Item_get 4 1.1.u.slot 2.1.u.type 3.1.u.flags",
    "2E Nop_2e 2 1.1.u.seq",
    "2F Snd_pan_vol_set 4 1.1.u.seq 2.1.u.left 3.1.u.right",
    "30 Sca_id_set 12 1.1.u.table 2.1.u.index 3.1.u.floor 4.2.u.x_min 6.2.u.z_min 8.2.u.x_max 10.2.u.z_max",
    "31 Save 4 1.1.u.index 2.2.u.value",
    "32 Obj_clut_set 4 1.1.u.obj 2.1.u.tpage 3.1.u.clut",
    "33 Player_prop_set 4 1.1.u.mode 2.2.u.value",
    "34 Col_chg_set 8 1.1.u.op 2.1.u.bias 3.1.u.c 4.1.u.d 5.1.u.e 6.1.u.f 7.1.u.g",
    "35 Obj_flag_set 4 1.1.u.kind 2.1.u.index 3.1.u.value",
    "36 Obj_field_ck 4 1.1.u.obj 2.1.u.compare 3.1.u.value",
    "37 Sce_bgmtbl_set 4 1.1.u.table 2.1.u.index 3.1.u.value",
    "38 Sce_key_ck 4 1.1.u.negate 2.2.u.keys",
    "39 Enemy_flags_get 2 1.1.u.slot",
    "3A Cut_replace 4 1.1.u.zone 2.1.u.cam_from 3.1.u.cam_to",
    "3B Obj_rotation_set 6 1.1.u.obj 2.2.u.rot_x 4.2.u.angle_z",
    "3C Player_dist_ck 6 1.1.x.00 2.1.u.kind 3.1.u.index 4.2.u.distance",
    "3D Sce_espr_on2 12 1.1.u.effect 2.1.u.type 3.1.u.parent 4.2.s.x 6.2.s.y 8.2.s.z 10.2.u.arg",
    "3E Sce_espr_kill 2 1.1.x.00",
    "3F Dir_ck 6 1.1.x.00 2.2.u.angle_from 4.2.u.angle_to",
    "40 Light_param_set 16 1.1.u.index 2.2.s.vpx 4.2.s.vpy 6.2.s.vpz 8.2.s.vrx 10.2.s.vry 12.2.s.vrz 14.2.u.fov",
    "41 Entity_posy_set 4 1.1.u.target 2.2.s.y",
    "42 Sce_espr_kill2 4 1.1.u.effect 2.1.u.parent 3.1.x.00",
    "43 Bgm_volume_ramp 4 1.1.u.seq 2.1.s.volume 3.1.u.time",
    "44 Evt_kill 2 1.1.u.task",
    "45 Player_posy_add 2 1.1.s.dy",
    "46 Room_lights_set 44 1.1.x.00 2.2.s.l0_x 4.2.s.l0_y 6.2.s.l0_z 8.1.u.l0_r 9.1.u.l0_g 10.1.u.l0_b 11.1.u.l0_type 12.2.u.l0_radius 14.2.s.l1_x 16.2.s.l1_y 18.2.s.l1_z 20.1.u.l1_r 21.1.u.l1_g 22.1.u.l1_b 23.1.u.l1_type 24.2.u.l1_radius 26.2.s.l2_x 28.2.s.l2_y 30.2.s.l2_z 32.1.u.l2_r 33.1.u.l2_g 34.1.u.l2_b 35.1.u.l2_type 36.2.u.l2_radius 38.2.u.ambient_r 40.2.u.ambient_g 42.2.u.ambient_b",
    "47 Obj_transform_set 14 1.1.u.obj 2.2.s.rot_x 4.2.s.angle 6.2.s.angle_z 8.2.s.x 10.2.s.y 12.2.s.z",
    "48 Effect_pool_clear 2 1.1.x.00",
    "49 Room_sprite_hide 2 1.1.u.sprite",
    "4A Bgm_restore 2 1.1.x.00",
    "4B Bgm_stop_all 2 1.1.x.00",
    "4C Item_record_transfer 4 1.1.u.mode 2.1.u.slot 3.1.u.byte",
    "4D Player_joint_tint 2 1.1.x.00",
    "4E Sce_espr_control 4 1.1.u.op 2.2.u.value",
    "4F Sce_costume_set 2 1.1.u.costume",
    "50 Sce_costume_ck 2 1.1.u.costume",
    "F0=17 Se_on6 6 1.1.u.bank 2.1.u.sound 3.1.s.arg 4.1.u.where 5.1.u.slot",
    "F1=28 Enemy_prop_set4 4 1.1.x.00 2.1.u.slot 3.1.u.mode",
    "F2=28 Enemy_prop_set8 8 1.1.x.00 2.1.u.slot 3.1.u.mode 4.2.u.value 6.2.u.value2",
    "F3=33 Player_prop_set2 2 1.1.u.mode",
};

static int re1_variant_n(const UCHAR* d, int pos, int end, int nop)
{
    static const signed char enemy_prop[11] = { 6, 8, 6, 6, -1, 6, 4, -1, 4, 6, 6 };
    static const signed char player_prop[11] = { 2, 4, -1, 4, 2, 4, 2, 2, 4, 4, 4 };
    int n;
    switch (d[pos])
    {
    case 0x17:
        return pos + 5 <= end && d[pos + 4] <= 3 ? -1 : 0xF0;
    case 0x28:
        n = pos + 4 <= end && d[pos + 3] < 11 ? enemy_prop[d[pos + 3]] : -1;
        return n == 6 ? -1 : n == 4 ? 0xF1 : n == 8 ? 0xF2 : -2;
    case 0x33:
        n = pos + 2 <= end && d[pos + 1] < 11 ? player_prop[d[pos + 1]] : -1;
        return n == 4 ? -1 : n == 2 ? 0xF3 : -2;
    default:
        return d[pos] < nop ? -1 : -2;
    }
}

static int re1_variant(const UCHAR* d, int pos, int end)
{
    return re1_variant_n(d, pos, end, 0x53);
}

static int re1pc_variant(const UCHAR* d, int pos, int end)
{
    return re1_variant_n(d, pos, end, 0x51);
}

/* RE1 RDT: u8 sprites, cameras, objects, items; 19 section offsets at +0x48; cameras at +0x94. */
#define RE1_BASE    (g_game->slot_base ? g_game->slot_base : 0x48)

static UINT re1_slot(const UCHAR* d, int k)
{
    return rd32(d + RE1_BASE + 4 * k);
}

/* The header slot index of an offset (0x60 -> 6) and the start of the camera records. */
#define RE1_NSLOTS  (g_game->nslots ? g_game->nslots : 19)
#define RE1_SINIT   ((g_game->slot_init ? g_game->slot_init : 0x60) - RE1_BASE) / 4
#define RE1_SMAIN   ((g_game->slot_main ? g_game->slot_main : 0x64) - RE1_BASE) / 4
#define RE1_CAMS    (RE1_BASE + 4 * RE1_NSLOTS)

static int is_rdt_re1(const UCHAR* d, long n)
{
    int k;
    UINT ncam;
    if (n < RE1_CAMS || is_rdt_re2(d, n) || is_rdt_re1nds(d, n))
    {
        return 0;
    }
    ncam = d[1];
    if (ncam == 0 || ncam > 16 || (UINT)RE1_CAMS + 0x2Cu * ncam > (UINT)n)
    {
        return 0;
    }
    for (k = 0; k < RE1_NSLOTS; k++)
    {
        if (re1_slot(d, k) > (UINT)n)
        {
            return 0;
        }
    }
    return re1_slot(d, RE1_SINIT) >= (UINT)RE1_CAMS + 0x2Cu * ncam && re1_slot(d, RE1_SINIT) + 2 <= (UINT)n && re1_slot(d, RE1_SMAIN) + 2 <= (UINT)n;
}

/* The end of the section that starts at start: the next section offset of the header, or the file end. */
static int re1_section_end(const UCHAR* d, long n, UINT start)
{
    UINT e = (UINT)n;
    int k;
    for (k = 0; k < RE1_NSLOTS; k++)
    {
        UINT v = re1_slot(d, k);
        if (v > start && v < e)
        {
            e = v;
        }
    }
    return (int)e;
}

static int rdt_regions_re1(const UCHAR* d, long n, int reg[2][2])
{
    if (!is_rdt_re1(d, n))
    {
        return fail("not an RE1 RDT file");
    }
    reg[0][0] = (int)re1_slot(d, RE1_SINIT);
    reg[0][1] = re1_section_end(d, n, re1_slot(d, RE1_SINIT));
    reg[1][0] = (int)re1_slot(d, RE1_SMAIN);
    reg[1][1] = re1_section_end(d, n, re1_slot(d, RE1_SMAIN));
    if (reg[0][1] != reg[1][0])
    {
        return fail("the main script (0x%X) does not follow the init script (0x%X..0x%X)", reg[1][0], reg[0][0], reg[0][1]);
    }
    return 0;
}

/* Adds delta to the file offset at out[at] when it points at or beyond from. */
static void re1_shift(Buf* out, long at, int from, long delta)
{
    UINT v;
    if (at < 0 || at + 4 > out->n)
    {
        return;
    }
    v = rd32(out->p + at);
    if (v >= (UINT)from)
    {
        wr32(out->p + at, (UINT)((long)v + delta));
    }
}

static int rdt_regions_re1nds(const UCHAR* d, long n, int reg[2][2]);

/*
    RE1 rooms: the old file with up to two regions replaced (init + main scripts, and the event section
    when b3 is given). The check maps every old offset through the regions and does not use the splice
    code: the regions hold the compiled bytes, every header slot is its old value moved by the map (the
    main script slot: the new init block's end), and every other byte is the old byte at its mapped place
    unless it is part of a 4-aligned word holding an old file offset moved by the map that still reaches
    the same bytes (camera masks, model TMD / TIM offsets). Slots 2 and 3 point at the object and item
    model tables, whose entries are such moved offsets: they are checked word by word, not by bytes.
*/
typedef struct
{
    long s[2];
    long e[2];
    long d[2];
    int n;
} Re1Map;

static long re1_map(const Re1Map* m, long v)
{
    long w = v;
    int i;
    for (i = 0; i < m->n; i++)
    {
        if (v >= m->e[i])
        {
            w += m->d[i];
        }
    }
    return w;
}

static int re1_in_region(const Re1Map* m, long v)
{
    int i;
    for (i = 0; i < m->n; i++)
    {
        if (v >= m->s[i] && v < m->e[i])
        {
            return 1;
        }
    }
    return 0;
}

static void preserve_check_re1(const UCHAR* old, long on, const UCHAR* nw, long nn, const Buf* b1, const Buf* b2, const Buf* b3,
                               ScdSpliceInfo* si)
{
    int reg[2][2];
    int er[2];
    Re1Map m;
    long want_n;
    long k;
    int i;
    int slot_main = RE1_BASE + 4 * RE1_SMAIN;
    memset(&m, 0, sizeof(m));
    si->nonscd_diff = 0;
    si->ptr_bad = 0;
    si->n_slot = 0;
    si->n_omodel = 0;
    si->note[0] = 0;
    if (g_game->regions(old, on, reg) < 0)
    {
        si->nonscd_diff = 1;
        note_first(si, "the old file is not an RDT of %s", g_game->name);
        si->preserved = 0;
        return;
    }
    m.s[0] = reg[0][0];
    m.e[0] = reg[1][1];
    m.d[0] = (long)b1->n + b2->n - (m.e[0] - m.s[0]);
    m.n = 1;
    if (b3 && b3->n)
    {
        if (!ev_region(old, on, reg, er))
        {
            si->nonscd_diff = 1;
            note_first(si, "the old file has no event section");
            si->preserved = 0;
            return;
        }
        m.s[1] = er[0];
        m.e[1] = er[1];
        m.d[1] = (long)b3->n - (er[1] - er[0]);
        m.n = 2;
        if (m.s[1] < m.s[0])
        {
            long t;
            t = m.s[0]; m.s[0] = m.s[1]; m.s[1] = t;
            t = m.e[0]; m.e[0] = m.e[1]; m.e[1] = t;
            t = m.d[0]; m.d[0] = m.d[1]; m.d[1] = t;
        }
    }
    want_n = on + m.d[0] + (m.n > 1 ? m.d[1] : 0);
    if (nn != want_n)
    {
        si->nonscd_diff++;
        note_first(si, "the new file size does not match the new blocks");
        si->preserved = 0;
        return;
    }
    /* the regions hold the compiled bytes */
    {
        long ps = re1_map(&m, reg[0][0]);
        if ((b1->n && memcmp(nw + ps, b1->p, (size_t)b1->n)) || (b2->n && memcmp(nw + ps + b1->n, b2->p, (size_t)b2->n)))
        {
            si->nonscd_diff++;
            note_first(si, "the scripts in the new file differ from the compiled blocks");
        }
        if (b3 && b3->n && memcmp(nw + re1_map(&m, er[0]), b3->p, (size_t)b3->n))
        {
            si->nonscd_diff++;
            note_first(si, "the event section in the new file differs from the compiled one");
        }
    }
    /* header slots */
    for (i = 0; i < RE1_NSLOTS; i++)
    {
        int o = RE1_BASE + 4 * i;
        UINT v = rd32(old + o);
        UINT w = rd32(nw + o);
        UINT want = o == slot_main ? (UINT)(re1_map(&m, reg[0][0]) + b1->n) : v ? (UINT)re1_map(&m, (long)v) : 0;
        if (w != want)
        {
            si->ptr_bad++;
            note_first(si, "header slot +0x%X is 0x%X, expected 0x%X", o, w, want);
        }
        else if (w && o != slot_main && i != 2 && i != 3 && !re1_in_region(&m, (long)v) && v != (UINT)m.s[0] && (m.n < 2 || v != (UINT)m.s[1])
                 && !target_same(old, on, v, nw, nn, w))
        {
            si->ptr_bad++;
            note_first(si, "header slot +0x%X does not reach the bytes it reached before", o);
        }
        if (w != v && si->n_slot < 24)
        {
            ScdSlotChange* sc = &si->slot[si->n_slot++];
            sc->index = o / 4;
            snprintf(sc->name, sizeof(sc->name), "+0x%02X", o);
            sc->old_v = v;
            sc->new_v = w;
        }
    }
    /* every other byte: unchanged at its mapped place, or part of a moved file offset */
    for (k = 0; k < on; k++)
    {
        long nk;
        if (re1_in_region(&m, k) || (k >= RE1_BASE && k < RE1_BASE + 4 * RE1_NSLOTS))
        {
            continue;
        }
        nk = re1_map(&m, k);
        if (old[k] != nw[nk])
        {
            long w0 = k & ~3L;
            UINT v = w0 + 4 <= on && !re1_in_region(&m, w0) && !re1_in_region(&m, w0 + 3) ? rd32(old + w0) : 0;
            UINT w = v ? rd32(nw + re1_map(&m, w0)) : 0;
            if (v && v < (UINT)on && (long)w == re1_map(&m, (long)v) && target_same(old, on, v, nw, nn, w))
            {
                si->n_omodel++;
                k = w0 + 3;
                continue;
            }
            if (!si->nonscd_diff)
            {
                note_first(si, "byte 0x%lX outside the scripts changed", k);
            }
            si->nonscd_diff++;
        }
    }
    si->preserved = si->nonscd_diff == 0 && si->ptr_bad == 0;
}

/* The main script slot of a spliced RE1 file, 0 when the file is too short. */
static int re1_new_main(const UCHAR* rp, long rn)
{
    return rn >= RE1_BASE + 4 * RE1_NSLOTS ? (int)rd32(rp + RE1_BASE + 4 * RE1_SMAIN) : 0;
}

/*
    The RE1 event section: [r[0], r[1]) from the profile's event slot to the next section, when the slot
    is set and the section lies outside the init / main script regions reg.
*/
static int ev_region(const UCHAR* d, long n, const int reg[2][2], int r[2])
{
    UINT ev;
    if (!g_game->slot_ev || n < g_game->slot_ev + 4)
    {
        return 0;
    }
    ev = rd32(d + g_game->slot_ev);
    if (ev == 0 || ev + 4 > (UINT)n)
    {
        return 0;
    }
    r[0] = (int)ev;
    r[1] = re1_section_end(d, n, ev);
    if (r[0] < reg[1][1] && r[1] > reg[0][0])
    {
        return 0;
    }
    return 1;
}

/* Adds delta to every RE1 file offset of out at or beyond from: header sections, camera masks and textures, model TMD / TIM. */
static void re1_shift_ptrs(Buf* out, int from, long delta)
{
    int k;
    UINT i;
    for (k = 0; k < RE1_NSLOTS; k++)
    {
        re1_shift(out, RE1_BASE + 4 * k, from, delta);
    }
    if (g_game->regions == rdt_regions_re1nds)
    {
        return;
    }
    for (i = 0; i < out->p[1]; i++)
    {
        re1_shift(out, RE1_CAMS + 0x2C * (long)i, from, delta);
        re1_shift(out, RE1_CAMS + 4 + 0x2C * (long)i, from, delta);
    }
    for (k = 0; k < 2; k++)
    {
        UINT tab = rd32(out->p + RE1_BASE + (k ? 12 : 8));
        UINT cnt = out->p[k ? 3 : 2];
        for (i = 0; i < 2 * cnt && tab + 4 * i + 4 <= (UINT)out->n; i++)
        {
            re1_shift(out, (long)(tab + 4 * i), from, delta);
        }
    }
}

/* Replaces the event section of out (base after the script splice) with b3; the offsets behind it move. */
static int splice_events(const UCHAR* base, long bn, const Buf* b3, Buf* out)
{
    int reg[2][2];
    int r[2];
    int oldlen;
    UINT ev;
    long delta;
    Buf nb;
    if (g_game->regions(base, bn, reg) < 0)
    {
        return -1;
    }
    if (!ev_region(base, bn, reg, r))
    {
        return fail("the room has no event script section to replace");
    }
    oldlen = r[1] - r[0];
    ev = rd32(out->p + g_game->slot_ev);
    if ((long)ev + oldlen > (long)out->n)
    {
        return fail("the event section moved out of the file");
    }
    delta = (long)b3->n - oldlen;
    memset(&nb, 0, sizeof(nb));
    buf_put(&nb, out->p, (int)ev);
    buf_put(&nb, b3->p, b3->n);
    buf_put(&nb, out->p + ev + oldlen, out->n - (int)ev - oldlen);
    re1_shift_ptrs(&nb, (int)ev + oldlen, delta);
    buf_free(out);
    *out = nb;
    return 0;
}

/*
    The new RE1 RDT: the head, the two chains, the old tail. Every file offset at or beyond the old
    end of the main script moves with the size change: the header sections, the camera masks and
    their textures, and the TMD / TIM offsets of the object and item models.
*/
static int splice_rdt_re1(const UCHAR* base, long bn, const Buf* b1, const Buf* b2, Buf* out)
{
    int reg[2][2];
    long delta;
    int k;
    UINT i;
    if (rdt_regions_re1(base, bn, reg) < 0)
    {
        return -1;
    }
    delta = (long)(b1->n + b2->n) - (reg[1][1] - reg[0][0]);
    memset(out, 0, sizeof(*out));
    buf_put(out, base, reg[0][0]);
    buf_put(out, b1->p, b1->n);
    buf_put(out, b2->p, b2->n);
    buf_put(out, base + reg[1][1], (int)(bn - reg[1][1]));
    for (k = 0; k < RE1_NSLOTS; k++)
    {
        if (k != RE1_SMAIN)
        {
            re1_shift(out, RE1_BASE + 4 * k, reg[1][1], delta);
        }
    }
    wr32(out->p + RE1_BASE + 4 * RE1_SMAIN, (UINT)(reg[0][0] + b1->n));
    for (i = 0; i < base[1]; i++)
    {
        re1_shift(out, RE1_CAMS + 0x2C * (long)i, reg[1][1], delta);
        re1_shift(out, RE1_CAMS + 4 + 0x2C * (long)i, reg[1][1], delta);
    }
    for (k = 0; k < 2; k++)
    {
        UINT tab = rd32(out->p + RE1_BASE + (k ? 12 : 8));
        UINT cnt = base[k ? 3 : 2];
        for (i = 0; i < 2 * cnt && tab + 4 * i + 4 <= (UINT)out->n; i++)
        {
            re1_shift(out, (long)(tab + 4 * i), reg[1][1], delta);
        }
    }
    return 0;
}

static const char* const re2_inc[] = {"SCENARIO.H", "SCD_DEF.H", "SCD_OP.H"};

static const GameProfile g_prof_re2ds =
{
    "re2ds", op_spec, (int)(sizeof(op_spec) / sizeof(op_spec[0])),
    0x00, 0x01, 0x06, 0x07, 0x08, 0x0D, 0x0E, 0x0F, 0x10,
    0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x1D,
    0x19, 0x1A,
    4, 2, 2, 2,
    re2_pred,
    g_use, NUSE_RE2,
    re2_inc, (int)(sizeof(re2_inc) / sizeof(re2_inc[0])),
    {"init", "event"},
    0, 0, 0, 0, 0, 0, NULL,
    NULL,
    is_rdt_re2, rdt_regions_re2, splice_rdt_re2
};

/* RE1 condition terms: Ck, Byte_ck, Cmp and the item / position / key / direction checks. */
static const unsigned char re1_pred[] = { 0x04, 0x06, 0x07, 0x10, 0x11, 0x1A, 0x1D, 0x22, 0x36, 0x38, 0x3C, 0x3F, 0xFF };

static const GameProfile g_prof_re1 =
{
    "re1", re1_spec, (int)(sizeof(re1_spec) / sizeof(re1_spec[0])),
    0x0E, 0x00, 0x01, 0x02, 0x03, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1,
    2, 1, 1, 0,
    re1_pred,
    re1_use, NUSE_RE1,
    re1_inc, 1,
    {"init", "main"},
    1, 0, 0x60, 0x64, 19, 0, NULL,
    re1_variant,
    is_rdt_re1, rdt_regions_re1, splice_rdt_re1,
    0x68, 1
};

static const unsigned char re1pc_pred[] = { 0x04, 0x06, 0x07, 0x10, 0x11, 0x1A, 0x1D, 0x22, 0x36, 0x38, 0x3C, 0x3F, 0x50, 0xFF };

/* RE1 PC: the same room scripts with the PC opcode table (PC and PlayStation RDT headers do not tell
   the versions apart, so the PC profile is chosen by name). */
static const GameProfile g_prof_re1pc =
{
    "re1pc", re1pc_spec, (int)(sizeof(re1pc_spec) / sizeof(re1pc_spec[0])),
    0x0E, 0x00, 0x01, 0x02, 0x03, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1,
    2, 1, 1, 0,
    re1pc_pred,
    re1_use, NUSE_RE1,
    re1_inc, 1,
    {"init", "main"},
    1, 0, 0x60, 0x64, 19, 0, NULL,
    re1pc_variant,
    is_rdt_re1, rdt_regions_re1, splice_rdt_re1,
    0x68, 1
};

/*
    Saturn RE1 rooms are the PlayStation RDT (little-endian, same layout) packed with the LZ of GAME1
    0x0602B03C: flag bits LSB first, a new flag byte every 8 bits. 1 = literal byte. 0,0 + 2 bits
    (length - 2) + byte b = copy 2..5 bytes from distance 256 - b. 0,1 + little-endian word w = copy from
    distance 0x2000 - (w >> 3), length (w & 7) + 2, or (next byte) + 1 when w & 7 == 0; w == 0 ends.
    sat_unpack returns the end of the stream, or -1 when the data is not such a stream.
*/
static long sat_unpack(const UCHAR* src, long n, Buf* out)
{
    long p = 0;
    int flags = 0;
    int left = 0;
    memset(out, 0, sizeof(*out));
#define SAT_BIT(v) do { if (left == 0) { if (p >= n) { goto bad; } flags = src[p++]; left = 8; } (v) = flags & 1; flags >>= 1; left--; } while (0)
    for (;;)
    {
        int b;
        long length;
        long dist;
        long k;
        SAT_BIT(b);
        if (b)
        {
            if (p >= n)
            {
                goto bad;
            }
            buf_u8(out, src[p++]);
            continue;
        }
        SAT_BIT(b);
        if (!b)
        {
            int h;
            int l;
            SAT_BIT(h);
            SAT_BIT(l);
            if (p >= n)
            {
                goto bad;
            }
            length = ((h << 1) | l) + 2;
            dist = 256 - src[p++];
        }
        else
        {
            UINT word;
            if (p + 2 > n)
            {
                goto bad;
            }
            word = src[p] | (UINT)src[p + 1] << 8;
            p += 2;
            if (word == 0)
            {
                break;
            }
            dist = 0x2000 - (long)(word >> 3);
            if (word & 7)
            {
                length = (word & 7) + 2;
            }
            else
            {
                if (p >= n)
                {
                    goto bad;
                }
                length = src[p++] + 1;
            }
        }
        if (dist <= 0 || dist > out->n || out->n + length > SCD_MAX_FILE)
        {
            goto bad;
        }
        for (k = 0; k < length; k++)
        {
            buf_u8(out, out->p[out->n - dist]);
        }
    }
#undef SAT_BIT
    return p;
bad:
    buf_free(out);
    return -1;
}

/*
    Packs an RDT for the Saturn: longest match at the nearest distance (2-byte hash chains, window 0x1FFF,
    length up to 256; length 2 only within 256 bytes), short form whenever it fits, and lazy matching: a
    literal is written instead when the match at the next byte is at least 2 longer, and the match after such
    a literal is taken as it is. Measured on the 363 retail rooms this makes the same choice as the original
    packer for over 99.9% of the decisions and the identical file for 30 rooms; the splice writes the original
    file when the room did not change. The result is verified by unpacking it. Returns the packed size or -1.
*/
static long sat_pack(const UCHAR* u, long n, Buf* out)
{
    int* head = (int*)xrealloc(NULL, 65536 * sizeof(int));
    int* prv = (int*)xrealloc(NULL, (size_t)(n + 1) * sizeof(int));
    long done = 0;
    long i = 0;
    long fpos = -1;
    int nbits = 8;
    int lazy = 0;
    Buf chk;
    memset(out, 0, sizeof(*out));
    memset(head, 0xFF, 65536 * sizeof(int));
#define SAT_PUT(b) do { if (nbits == 8) { fpos = out->n; buf_u8(out, 0); nbits = 0; } if (b) { out->p[fpos] |= (UCHAR)(1 << nbits); } nbits++; } while (0)
    while (i < n)
    {
        long len[2];
        long dist[2];
        int t;
        for (t = 0; t < 2; t++)
        {
            long at = i + t;
            int j;
            len[t] = 0;
            dist[t] = 0;
            for (; done < at && done + 1 < n; done++)
            {
                int key = u[done] | u[done + 1] << 8;
                prv[done] = head[key];
                head[key] = (int)done;
            }
            if (at + 1 >= n)
            {
                continue;
            }
            for (j = head[u[at] | u[at + 1] << 8]; j >= 0 && at - j <= 0x1FFF; j = prv[j])
            {
                long L = 2;
                while (L < 256 && at + L < n && u[j + L] == u[at + L])
                {
                    L++;
                }
                if (L > len[t])
                {
                    len[t] = L;
                    dist[t] = at - j;
                    if (L == 256)
                    {
                        break;
                    }
                }
            }
            if (len[t] == 2 && dist[t] > 256)
            {
                len[t] = 0;
            }
            if (t == 0 && (len[0] == 0 || lazy))
            {
                break;
            }
        }
        if (len[0] && !lazy && len[1] >= len[0] + 2)
        {
            len[0] = 0;
            lazy = 1;
        }
        else
        {
            lazy = 0;
        }
        if (len[0] == 0)
        {
            SAT_PUT(1);
            buf_u8(out, u[i++]);
            continue;
        }
        if (len[0] <= 5 && dist[0] <= 256)
        {
            SAT_PUT(0);
            SAT_PUT(0);
            SAT_PUT((len[0] - 2) >> 1);
            SAT_PUT((len[0] - 2) & 1);
            buf_u8(out, (int)(256 - dist[0]));
        }
        else
        {
            UINT w = (UINT)(0x2000 - dist[0]) << 3;
            SAT_PUT(0);
            SAT_PUT(1);
            if (len[0] <= 9)
            {
                w |= (UINT)(len[0] - 2);
                buf_u16(out, (int)w);
            }
            else
            {
                buf_u16(out, (int)w);
                buf_u8(out, (int)(len[0] - 1));
            }
        }
        i += len[0];
    }
    SAT_PUT(0);
    SAT_PUT(1);
    buf_u16(out, 0);
#undef SAT_PUT
    free(head);
    free(prv);
    if (sat_unpack(out->p, out->n, &chk) != out->n || chk.n != n || memcmp(chk.p, u, (size_t)n))
    {
        buf_free(&chk);
        buf_free(out);
        return fail("the packed room does not unpack to the room");
    }
    buf_free(&chk);
    return out->n;
}

/* A Saturn room: the packed stream unpacks to an RE1 RDT. */
static int is_rdt_re1sat(const UCHAR* d, long n)
{
    Buf u;
    int ok;
    if (n < 8 || is_rdt_re2(d, n) || is_rdt_re1(d, n))
    {
        return 0;
    }
    if (sat_unpack(d, n, &u) < 0)
    {
        return 0;
    }
    ok = is_rdt_re1(u.p, u.n);
    buf_free(&u);
    return ok;
}

/* Saturn: the scripts are read from the unpacked RDT (scd_decompile / scd_roundtrip unpack first). */
static const GameProfile g_prof_re1sat =
{
    "re1sat", re1_spec, (int)(sizeof(re1_spec) / sizeof(re1_spec[0])),
    0x0E, 0x00, 0x01, 0x02, 0x03, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1,
    2, 1, 1, 0,
    re1_pred,
    re1_use, NUSE_RE1,
    re1_inc, 1,
    {"init", "main"},
    1, 1, 0x60, 0x64, 19, 0, NULL,
    re1_variant,
    is_rdt_re1, rdt_regions_re1, splice_rdt_re1,
    0x68, 1
};

/*
    RE1 Nintendo DS (Deadly Silence, USA ABHE ARM9). The script pointer is the word at 0x0213DAA8;
    the block runner 0x020B5698 walks the same u16-length chains as the PlayStation version and calls
    0x020B3A44 per instruction. That function first looks the opcode up in the 8-byte records at
    0x02122648 {u8 op, u8 length, u8 kind, u8 0, handler}, ended by op 0x5A: a listed instruction
    advances by its length byte, or by the handler's return when the byte is 0 (Enemy_prop_set from
    the byte table 0x02122550 by byte 3, Player_prop_set from 0x0212255C by byte 1, Col_chg_set 6,
    Obj_flag_set 4, Enemy_pos_set and Obj_transform_set 14, Player_joint_tint 2). Every other opcode
    calls Sce_jmp_tbl at 0x02122834 (0x5A entries, no range check), whose handlers advance the pointer
    themselves. Entries 0x0E, 0x1D, 0x26, 0x2E and 0x4F..0x52 are null: the game cannot execute them.
    Ifel_ck / Else_ck / Endif keep the PlayStation encoding (0x020B3728, 0x020B36F0, 0x020B36BC).
    Changes from the PlayStation table: Se_on is always 10 bytes, Col_chg_set is 6, Player_prop_set
    has sub-ops 11 and 12 (4 bytes), and 0x53..0x59 are new (0x55 / 0x56 share the Sce_em_set /
    Item_aot_set handlers; the other new names are provisional). The handler addresses are in the
    comment after each entry.
*/
static const char* const re1nds_spec[] = {
    "00 Evt_end 2 1.1.x.00",                                                 /* 020B3778 */
    "01 Ifel_ck 2 1.1.u.Ofs",                                                /* 020B3728 */
    "02 Else_ck 2 1.1.u.Ofs",                                                /* 020B36F0 */
    "03 Endif 2 1.1.x.00",                                                   /* 020B36BC */
    "04 Ck 4 1.1.u.bank 2.1.u.flag 3.1.u.value",                                             /* 020B364C */
    "05 Set 4 1.1.u.bank 2.1.u.flag 3.1.u.op",                                            /* 020B34D8 */
    "06 Byte_ck 4 1.1.u.index 2.1.u.compare 3.1.u.value",                                        /* 020B3368 */
    "07 Cmp 6 1.1.x.00 2.1.u.index 3.1.u.compare 4.2.u.value",                                   /* 020B329C */
    "08 Byte_set 4 1.1.u.index 2.2.u.value",                                       /* 020B325C */
    "09 Cut_chg 2 1.1.u.cut",                                                 /* 020B3200 */
    "0A Cut_old 2 1.1.x.00",                                                 /* 020B31AC */
    "0B Message_on 4 1.1.u.type 2.2.u.message",                                     /* 020B3084 */
    "0C Door_aot_set 26 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.anim_id 11.1.u.snd_bank 12.1.u.tex_index 13.1.u.anim_type 14.1.u.lock 15.1.u.next_stage_room 16.2.s.next_x 18.2.s.next_y 20.2.s.next_z 22.2.s.next_dir 24.1.u.key_item 25.1.u.flags", /* 020B3140 */
    "0D Aot_set 18 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.type 11.1.u.flags 12.2.u.data0 14.2.u.data1 16.2.u.data2", /* 020B30BC */
    "0F Mirror_set 8 1.1.u.mode 2.2.u.range_min 4.2.u.range_max 6.2.u.plane",                   /* 020B3018 */
    "10 Used_item_ck 2 1.1.u.item",                                            /* 020B2FE4 */
    "11 Picked_item_ck 2 1.1.u.item",                                          /* 020B2FB0 */
    "12 Aot_reset 10 1.1.u.slot 2.1.u.type 3.1.u.flags 4.2.u.data0 6.2.u.data1 8.2.u.data2",          /* 020B2F4C */
    "13 Aot_arm 4 1.1.u.slot 2.1.u.type 3.1.u.flags",                                        /* 020B2F00 */
    "14 Evt_exec 4 1.1.x.00 2.1.u.task 3.1.e.event",                                       /* 020B2EC8 */
    "15 Bgm_play 2 1.1.u.seq",                                                /* record: length 2 */
    "16 Bgm_stop 2 1.1.u.seq",                                                /* 020B2E60 */
    "17 Se_on 10 1.1.u.bank 2.1.u.sound 3.1.s.arg 4.1.u.where 5.1.u.slot 6.2.s.x 8.2.s.z",              /* 020B2D20 */
    "18 Item_aot_set 26 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.item 11.1.u.count 12.1.u.model 13.1.u.parent 14.2.s.pos_x 16.2.s.pos_y 18.2.s.pos_z 20.2.u.angle 22.1.u.flag 23.1.u.flags 24.2.u.sparkle", /* 020B2CF0 */
    "19 Model_flag_set 4 1.1.u.index 2.1.u.value 3.1.x.00",                                 /* 020B2CAC */
    "1A Keep_Item_ck 2 1.1.u.item",                                            /* 020B2C6C */
    "1B Sce_em_set 22 1.1.u.id 2.1.u.behavior 3.1.u.killed 4.1.u.no_restore 5.1.u.sca_count 6.2.u.rot_x 8.2.u.angle 10.2.u.angle_z 12.2.s.x 14.2.s.y 16.2.s.z 18.1.u.slot 19.1.u.anim_id 20.1.u.anim_frame 21.1.u.sound_set", /* 020B2C04 */
    "1C Sce_fade_set 6 1.1.u.mode 2.2.s.level 4.2.u.mask",                          /* 020B2A80 */
    "1E Xa_on 4 1.1.u.cmd 2.2.u.clip",                                          /* 020B2A2C */
    "1F Obj_model_set 28 1.1.u.id 2.1.u.flags 3.1.u.parent 4.2.s.x 6.2.s.y 8.2.s.z 10.2.u.angle 12.2.s.probe1_x 14.2.s.probe1_z 16.2.s.probe2_x 18.2.s.probe2_z 20.2.u.radius 22.2.u.half_height 24.2.u.half_x 26.2.u.half_z", /* 020B27E8 */
    "20 Player_pos_set 14 1.1.x.00 2.2.u.rot_x 4.2.u.angle 6.2.u.angle_z 8.2.s.x 10.2.s.y 12.2.s.z", /* record: length 14 */
    "21 Enemy_pos_set 14 1.1.u.slot 2.2.u.rot_x 4.2.u.angle 6.2.u.angle_z 8.2.s.x 10.2.s.y 12.2.s.z", /* record: 020B1F88 returns 14 */
    "22 Item_count_ck 4 1.1.u.item 2.1.u.compare 3.1.u.value",                                  /* 020B4CB0 */
    "23 Cut_auto 2 1.1.u.lock",                                                /* 020B4C68 */
    "24 Aot_on 4 1.1.u.slot 2.1.u.type 3.1.u.flags",                                         /* 020B4C1C */
    "25 Room_sprite_set 4 1.1.x.00 2.1.u.sprite 3.1.u.hide",                                /* record: length 4 */
    "27 Bgm_fade_set 2 1.1.u.seq",                                            /* 020B2784 */
    "28 Enemy_prop_set 6 1.1.x.00 2.1.u.slot 3.1.u.mode 4.2.u.value",                        /* record: 020B1F50, table 02122550 */
    "29 Movie_on 2 1.1.u.movie",                                                /* 020B2720 */
    "2A Sce_espr_on 12 1.1.u.effect 2.1.u.type 3.1.u.parent 4.2.s.x 6.2.s.y 8.2.s.z 10.2.u.arg", /* 020B472C */
    "2B Attack_anim_set 4 1.1.u.behavior 2.1.u.anim 3.1.u.frame",                                /* record: length 4 */
    "2C Sce_Item_lost 2 1.1.u.item",                                           /* 020B43CC */
    "2D Sce_Item_get 4 1.1.u.slot 2.1.u.type 3.1.u.flags",                                   /* 020B4394 -> 020B4C1C */
    "2F Snd_pan_vol_set 4 1.1.u.seq 2.1.u.left 3.1.u.right",                                /* 020B2704 */
    "30 Sca_id_set 12 1.1.u.table 2.1.u.index 3.1.u.floor 4.2.u.x_min 6.2.u.z_min 8.2.u.x_max 10.2.u.z_max", /* 020B42EC */
    "31 Save 4 1.1.u.index 2.2.u.value",                                           /* 020B26AC */
    "32 Obj_clut_set 4 1.1.u.obj 2.1.u.tpage 3.1.u.clut",                                   /* 020B42D0 */
    "33 Player_prop_set 4 1.1.u.mode 2.2.u.value",                                /* record: 020B1F30, table 0212255C */
    "34 Col_chg_set 6 1.1.u.op 2.1.u.obj 3.1.s.r 4.1.s.g 5.1.s.b",                           /* record: 020B1F10 returns 6 */
    "35 Obj_flag_set 4 1.1.u.kind 2.1.u.index 3.1.u.value",                                   /* record: 020B1ED8 returns 4 */
    "36 Obj_field_ck 4 1.1.u.obj 2.1.u.compare 3.1.u.value",                                   /* 020B40CC */
    "37 Sce_bgmtbl_set 4 1.1.u.table 2.1.u.index 3.1.u.value",                                 /* 020B2664 */
    "38 Sce_key_ck 4 1.1.u.negate 2.2.u.keys",                                     /* 020B407C */
    "39 Enemy_flags_get 2 1.1.u.slot",                                         /* 020B4038 */
    "3A Cut_replace 4 1.1.u.zone 2.1.u.cam_from 3.1.u.cam_to",                                    /* 020B3FD4 */
    "3B Obj_rotation_set 6 1.1.u.obj 2.2.u.rot_x 4.2.u.angle_z",                      /* 020B3F7C */
    "3C Player_dist_ck 6 1.1.x.00 2.1.u.kind 3.1.u.index 4.2.u.distance",                        /* 020B3ED4 */
    "3D Sce_espr_on2 12 1.1.u.effect 2.1.u.type 3.1.u.parent 4.2.s.x 6.2.s.y 8.2.s.z 10.2.u.arg", /* 020B464C */
    "3E Sce_espr_kill 2 1.1.x.00",                                           /* 020B45E8 */
    "3F Dir_ck 6 1.1.x.00 2.2.u.angle_from 4.2.u.angle_to",                                /* 020B3E8C */
    "40 Light_param_set 16 1.1.u.index 2.2.s.vpx 4.2.s.vpy 6.2.s.vpz 8.2.s.vrx 10.2.s.vry 12.2.s.vrz 14.2.u.fov", /* 020B3E18 */
    "41 Entity_posy_set 4 1.1.u.target 2.2.s.y",                                /* 020B3DC8 */
    "42 Sce_espr_kill2 4 1.1.u.effect 2.1.u.parent 3.1.x.00",                                 /* 020B45A4 */
    "43 Bgm_volume_ramp 4 1.1.u.seq 2.1.s.volume 3.1.u.time",                                /* 020B2648 */
    "44 Evt_kill 2 1.1.u.task",                                                /* 020B2600 */
    "45 Player_posy_add 2 1.1.s.dy",                                         /* 020B3D84 */
    "46 Room_lights_set 44 1.1.x.00 2.2.s.l0_x 4.2.s.l0_y 6.2.s.l0_z 8.1.u.l0_r 9.1.u.l0_g 10.1.u.l0_b 11.1.u.l0_type 12.2.u.l0_radius 14.2.s.l1_x 16.2.s.l1_y 18.2.s.l1_z 20.1.u.l1_r 21.1.u.l1_g 22.1.u.l1_b 23.1.u.l1_type 24.2.u.l1_radius 26.2.s.l2_x 28.2.s.l2_y 30.2.s.l2_z 32.1.u.l2_r 33.1.u.l2_g 34.1.u.l2_b 35.1.u.l2_type 36.2.u.l2_radius 38.2.u.ambient_r 40.2.u.ambient_g 42.2.u.ambient_b", /* record: length 44 */
    "47 Obj_transform_set 14 1.1.u.obj 2.2.s.rot_x 4.2.s.angle 6.2.s.angle_z 8.2.s.x 10.2.s.y 12.2.s.z", /* record: 020B1EBC returns 14 */
    "48 Effect_pool_clear 2 1.1.x.00",                                       /* 020B4550 */
    "49 Room_sprite_hide 2 1.1.u.sprite",                                        /* 020B3BA8 */
    "4A Bgm_restore 2 1.1.x.00",                                             /* 020B25D0 */
    "4B Bgm_stop_all 2 1.1.x.00",                                            /* 020B25A0 */
    "4C Item_record_transfer 4 1.1.u.mode 2.1.u.slot 3.1.u.byte",                           /* 020B3AE0 */
    "4D Player_joint_tint 2 1.1.x.00",                                       /* record: 020B1EA8 returns 2 */
    "4E Sce_espr_control 4 1.1.u.op 2.2.u.value",                               /* record: length 4 */
    "53 Sce_work_set 4 1.1.u.work 2.2.u.value",                                   /* 020B24F4 */
    "54 Sce_work_ck 4 1.1.u.compare 2.1.u.value 3.1.x.00",                                    /* 020B2434 */
    "55 Sce_em_set2 22 1.1.u.id 2.1.u.behavior 3.1.u.killed 4.1.u.no_restore 5.1.u.sca_count 6.2.u.rot_x 8.2.u.angle 10.2.u.angle_z 12.2.s.x 14.2.s.y 16.2.s.z 18.1.u.slot 19.1.u.anim_id 20.1.u.anim_frame 21.1.u.sound_set", /* 020B2C04 */
    "56 Item_aot_set2 26 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.item 11.1.u.count 12.1.u.model 13.1.u.parent 14.2.s.pos_x 16.2.s.pos_y 18.2.s.pos_z 20.2.u.angle 22.1.u.flag 23.1.u.flags 24.2.u.sparkle", /* 020B2CF0 */
    "57 Sce_op57 16 1.1.u.kind 2.2.u.d02 4.2.u.d04 6.2.u.count 8.2.u.d08 10.2.u.d0A 12.2.u.d0C 14.2.u.d0E", /* 020B23FC */
    "58 Se_off 4 1.1.u.bank 2.1.u.key 3.1.x.00",                                         /* 020B23B0 */
    "59 Item_have_ck 2 1.1.u.item",                                            /* 020B2360 */
    "F1=28 Enemy_prop_set4 4 1.1.x.00 2.1.u.slot 3.1.u.mode",
    "F2=28 Enemy_prop_set8 8 1.1.x.00 2.1.u.slot 3.1.u.mode 4.2.u.value 6.2.u.value2",
    "F3=33 Player_prop_set2 2 1.1.u.mode",
};

static int re1nds_variant(const UCHAR* d, int pos, int end)
{
    /* 0x02122550 (Enemy_prop_set by byte 3) and 0x0212255C (Player_prop_set by byte 1); 0 never advances. */
    static const signed char enemy_prop[12] = { 6, 8, 6, 6, 0, 6, 4, 0, 4, 6, 6, 0 };
    static const signed char player_prop[16] = { 2, 4, 0, 4, 2, 4, 2, 2, 4, 4, 4, 4, 4, 0, 0, 0 };
    int op = d[pos];
    int n;
    switch (op)
    {
    case 0x28:
        n = pos + 4 <= end && d[pos + 3] < 12 ? enemy_prop[d[pos + 3]] : 0;
        return n == 6 ? -1 : n == 4 ? 0xF1 : n == 8 ? 0xF2 : -2;
    case 0x33:
        n = pos + 2 <= end && d[pos + 1] < 16 ? player_prop[d[pos + 1]] : 0;
        return n == 4 ? -1 : n == 2 ? 0xF3 : -2;
    case 0x0E:
    case 0x1D:
    case 0x26:
    case 0x2E:
        return -2;
    default:
        return op < 0x4F || (op > 0x52 && op < 0x5A) ? -1 : -2;
    }
}

/*
    NDS RDT: u8 cameras at +1; eight section offsets at +0x48 (zones, collision, objects, items, init
    script, main script, event table, message table), 0x2C-byte cameras from +0x68, then the sections
    in header order. The event and message tables hold offsets relative to their own start.
*/
static int is_rdt_re1nds(const UCHAR* d, long n)
{
    UINT ncam;
    UINT prev;
    int k;
    if (n < 0x68 || is_rdt_re2(d, n))
    {
        return 0;
    }
    ncam = d[1];
    if (ncam == 0 || ncam > 16 || re1_slot(d, 0) != 0x68u + 0x2Cu * ncam)
    {
        return 0;
    }
    prev = 0;
    for (k = 0; k < 8; k++)
    {
        UINT v = re1_slot(d, k);
        if (v < prev || v > (UINT)n)
        {
            return 0;
        }
        prev = v;
    }
    return re1_slot(d, 4) + 2 <= re1_slot(d, 5) && re1_slot(d, 5) + 2 <= re1_slot(d, 6);
}

static int rdt_regions_re1nds(const UCHAR* d, long n, int reg[2][2])
{
    if (!is_rdt_re1nds(d, n))
    {
        return fail("not an RE1 NDS RDT file");
    }
    reg[0][0] = (int)re1_slot(d, 4);
    reg[0][1] = (int)re1_slot(d, 5);
    reg[1][0] = (int)re1_slot(d, 5);
    reg[1][1] = (int)re1_slot(d, 6);
    return 0;
}

/* The new NDS RDT: the head, the two chains, the old tail; the event and message table offsets move. */
static int splice_rdt_re1nds(const UCHAR* base, long bn, const Buf* b1, const Buf* b2, Buf* out)
{
    int reg[2][2];
    long delta;
    int k;
    if (rdt_regions_re1nds(base, bn, reg) < 0)
    {
        return -1;
    }
    delta = (long)(b1->n + b2->n) - (reg[1][1] - reg[0][0]);
    memset(out, 0, sizeof(*out));
    buf_put(out, base, reg[0][0]);
    buf_put(out, b1->p, b1->n);
    buf_put(out, b2->p, b2->n);
    buf_put(out, base + reg[1][1], (int)(bn - reg[1][1]));
    wr32(out->p + 0x5C, (UINT)(reg[0][0] + b1->n));
    for (k = 6; k < 8; k++)
    {
        re1_shift(out, 0x48 + 4 * k, reg[1][1], delta);
    }
    return 0;
}

/* RE1 NDS condition terms: the PlayStation set without the null 0x1D, plus Sce_work_ck and Item_have_ck. */
static const unsigned char re1nds_pred[] = { 0x04, 0x06, 0x07, 0x10, 0x11, 0x1A, 0x22, 0x36, 0x38, 0x3C, 0x3F, 0x54, 0x59, 0xFF };

static const GameProfile g_prof_re1nds =
{
    "re1nds", re1nds_spec, (int)(sizeof(re1nds_spec) / sizeof(re1nds_spec[0])),
    -1, 0x00, 0x01, 0x02, 0x03, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1,
    2, 1, 1, 0,
    re1nds_pred,
    re1_use, NUSE_RE1,
    re1_inc, 1,
    {"init", "main"},
    1, 0, 0x58, 0x5C, 8, 0, NULL,
    re1nds_variant,
    is_rdt_re1nds, rdt_regions_re1nds, splice_rdt_re1nds,
    0x60, 3
};

/*
    The 1995-10-04 sample (Japan): Sce_jmp_tbl has 40 opcodes in the retail order, several with other
    lengths (each handler's script-pointer advance in matching/psx-sample-951004-j), none of variable
    length. Its RDT header holds 21 section offsets (cameras at +0x98) and one init / main pair per
    character, picked by game flag 0x80000 (set by the character select for character 1): re1oct
    reads +0x60 / +0x64, re1oct2 reads +0x68 / +0x6C.
*/
static const char* const re1oct_spec[] = {
    "00 Evt_end 2 1.1.x.00",
    "01 Ifel_ck 2 1.1.u.Ofs",
    "02 Else_ck 2 1.1.u.Ofs",
    "03 Endif 2 1.1.x.00",
    "04 Ck 4 1.1.u.bank 2.1.u.flag 3.1.u.value",
    "05 Set 4 1.1.u.bank 2.1.u.flag 3.1.u.op",
    "06 Byte_ck 4 1.1.u.index 2.1.u.compare 3.1.u.value",
    "07 Cmp 6 1.1.x.00 2.1.u.index 3.1.u.compare 4.2.u.value",
    "08 Byte_set 4 1.1.u.index 2.2.u.value",
    "09 Cut_chg 2 1.1.u.cut",
    "0A Cut_old 2 1.1.x.00",
    "0B Message_on 4 1.1.u.type 2.2.u.message",
    "0C Door_aot_set 24 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.key_item 11.1.u.next_stage_room 12.2.u.flags 14.2.s.next_x 16.2.s.next_y 18.2.s.next_z 20.2.u.next_dir 22.1.u.lock 23.1.u.unused",
    "0D Aot_set 14 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.type 11.1.u.flags 12.2.u.value",
    "0E Player_walk 2 1.1.u.mode",
    "0F Mirror_set 8 1.1.u.mode 2.2.u.range_min 4.2.u.range_max 6.2.u.plane",
    "10 Used_item_ck 2 1.1.u.item",
    "11 Picked_item_ck 2 1.1.u.item",
    "12 Aot_type_set 4 1.1.u.slot 2.1.u.type 3.1.x.00",
    "13 Aot_masked_type_set 4 1.1.u.slot 2.1.u.type 3.1.x.00",
    "14 Evt_exec 4 1.1.x.00 2.1.u.task 3.1.e.event",
    "15 Bgm_play 2 1.1.u.seq",
    "16 Bgm_stop 2 1.1.u.seq",
    "17 Se_on 4 1.1.x.00 2.1.u.edt 3.1.u.se",
    "18 Item_aot_set 24 1.1.u.slot 2.2.s.x 4.2.s.z 6.2.s.w 8.2.s.d 10.1.u.item 11.1.u.count 12.1.u.model 13.1.u.parent 14.2.s.pos_x 16.2.s.pos_y 18.2.s.pos_z 20.2.u.angle 22.1.u.flag 23.1.x.00",
    "19 Model_flag_set 4 1.1.u.index 2.1.u.value 3.1.x.00",
    "1A Keep_Item_ck 2 1.1.u.item",
    "1B Sce_em_set 22 1.1.u.id 2.1.u.behavior 3.1.u.killed 4.1.u.no_restore 5.1.u.sca_count 6.2.u.rot_x 8.2.u.angle 10.2.u.angle_z 12.2.s.x 14.2.s.y 16.2.s.z 18.1.u.slot 19.1.u.anim_id 20.1.u.anim_frame 21.1.u.sound_set",
    "1C Aot_value_set 4 1.1.u.slot 2.1.u.value 3.1.x.00",
    "1D Equipped_item_ck 2 1.1.u.item",
    "1E Xa_on 6 1.1.u.cmd 2.2.u.clip 4.2.u.unused",
    "1F Obj_model_set 28 1.1.u.id 2.1.u.flags 3.1.u.parent 4.2.s.x 6.2.s.y 8.2.s.z 10.2.u.angle 12.2.s.probe1_x 14.2.s.probe1_z 16.2.s.probe2_x 18.2.s.probe2_z 20.2.u.radius 22.2.u.half_height 24.2.u.half_x 26.2.u.half_z",
    "20 Player_pos_set 14 1.1.x.00 2.2.u.rot_x 4.2.u.angle 6.2.u.angle_z 8.2.s.x 10.2.s.y 12.2.s.z",
    "21 Enemy_pos_set 14 1.1.u.slot 2.2.u.rot_x 4.2.u.angle 6.2.u.angle_z 8.2.s.x 10.2.s.y 12.2.s.z",
    "22 Item_count_ck 4 1.1.u.item 2.1.u.compare 3.1.u.value",
    "23 Cut_auto 2 1.1.u.lock",
    "24 Aot_on 4 1.1.u.slot 2.1.u.type 3.1.u.flags",
    "25 Room_sprite_set 4 1.1.x.00 2.1.u.sprite 3.1.u.hide",
    "26 Sep_pause 2 1.1.u.seq",
    "27 Bgm_fade_set 2 1.1.u.seq",
};

static const unsigned char re1oct_pred[] = { 0x04, 0x06, 0x07, 0x10, 0x11, 0x1A, 0x1D, 0x22, 0xFF };

static int re1oct_variant(const UCHAR* d, int pos, int end)
{
    (void)end;
    return d[pos] < 0x28 ? -1 : -2;
}

static const GameProfile g_prof_re1oct =
{
    "re1oct", re1oct_spec, (int)(sizeof(re1oct_spec) / sizeof(re1oct_spec[0])),
    -1, 0x00, 0x01, 0x02, 0x03, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1,
    2, 1, 1, 0,
    re1oct_pred,
    re1s_use, NUSE_RE1S,
    re1_inc, 1,
    {"init", "main"},
    1, 0, 0x60, 0x64, 21, 0, NULL,
    re1oct_variant,
    is_rdt_re1, rdt_regions_re1, splice_rdt_re1,
    0x70, 2
};

static const GameProfile g_prof_re1oct2 =
{
    "re1oct2", re1oct_spec, (int)(sizeof(re1oct_spec) / sizeof(re1oct_spec[0])),
    -1, 0x00, 0x01, 0x02, 0x03, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1,
    2, 1, 1, 0,
    re1oct_pred,
    re1s_use, NUSE_RE1S,
    re1_inc, 1,
    {"init", "main"},
    1, 0, 0x68, 0x6C, 21, 0, NULL,
    re1oct_variant,
    is_rdt_re1, rdt_regions_re1, splice_rdt_re1,
    0x74, 2
};

/*
    The 1995-08-04 sample (Japan): scd_call_table has 24 entries (0x0B empty), lengths from each handler of
    matching/psx-sample-950804-j. Door_aot_set, Aot_set and Mirror_set return 0 without advancing the
    script pointer, so they end their block: each is decompiled with the rest of its script as raw bytes.
    The RDT header holds 17 section offsets from +0x78 (cameras at +0xBC) and two script pairs (load,
    enter), picked by the sign of the game state word: re1aug reads +0x90 / +0x94, re1aug2 +0x98 / +0x9C.
*/
static const char* const re1aug_spec[] = {
    "00 Evt_end 2 1.1.x.00",
    "01 Ifel_ck 2 1.1.u.Ofs",
    "02 Else_ck 2 1.1.u.Ofs",
    "03 Endif 2 1.1.x.00",
    "04 Ck 4 1.1.u.bank 2.1.u.flag 3.1.u.value",
    "05 Set 4 1.1.u.bank 2.1.u.flag 3.1.u.op",
    "06 Byte_ck 4 1.1.u.index 2.1.u.compare 3.1.u.value",
    "07 Cmp 6 1.1.x.00 2.1.u.index 3.1.u.compare 4.2.u.value",
    "08 Byte_set 4 1.1.u.index 2.2.u.value",
    "09 Cut_chg 2 1.1.u.cut",
    "0A Cut_old 2 1.1.x.00",
    "0C Door_aot_set 2 1.1.u.slot",
    "0D Aot_set 2 1.1.u.slot",
    "0E Player_walk 2 1.1.u.mode",
    "0F Mirror_set 2 1.1.u.P1",
    "10 Used_item_ck 2 1.1.u.item",
    "11 Picked_item_ck 2 1.1.u.item",
    "12 Aot_type_set 4 1.1.u.slot 2.1.u.type 3.1.x.00",
    "13 Aot_masked_type_set 4 1.1.u.slot 2.1.u.type 3.1.x.00",
    "14 Evt_exec 2 1.1.u.event",
    "15 Bgm_play 2 1.1.u.seq",
    "16 Bgm_stop 2 1.1.u.seq",
    "17 Se_on 4 1.1.x.00 2.1.u.edt 3.1.u.se",
};

static const unsigned char re1aug_pred[] = { 0x04, 0x06, 0x07, 0x10, 0x11, 0xFF };
static const unsigned char re1aug_tail[] = { 0x0C, 0x0D, 0x0F, 0xFF };

static int re1aug_variant(const UCHAR* d, int pos, int end)
{
    (void)end;
    return d[pos] < 0x18 && d[pos] != 0x0B ? -1 : -2;
}

static const GameProfile g_prof_re1aug =
{
    "re1aug", re1aug_spec, (int)(sizeof(re1aug_spec) / sizeof(re1aug_spec[0])),
    -1, 0x00, 0x01, 0x02, 0x03, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1,
    2, 1, 1, 0,
    re1aug_pred,
    re1s_use, NUSE_RE1S,
    re1_inc, 1,
    {"init", "main"},
    1, 0, 0x90, 0x94, 17, 0x78, re1aug_tail,
    re1aug_variant,
    is_rdt_re1, rdt_regions_re1, splice_rdt_re1
};

static const GameProfile g_prof_re1aug2 =
{
    "re1aug2", re1aug_spec, (int)(sizeof(re1aug_spec) / sizeof(re1aug_spec[0])),
    -1, 0x00, 0x01, 0x02, 0x03, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1,
    2, 1, 1, 0,
    re1aug_pred,
    re1s_use, NUSE_RE1S,
    re1_inc, 1,
    {"init", "main"},
    1, 0, 0x98, 0x9C, 17, 0x78, re1aug_tail,
    re1aug_variant,
    is_rdt_re1, rdt_regions_re1, splice_rdt_re1
};

/* The profiles by name (scd_set_game, #pragma scd game). */
static const GameProfile* const g_profiles[] = { &g_prof_re2ds, &g_prof_re1, &g_prof_re1pc, &g_prof_re1sat, &g_prof_re1nds,
                                                   &g_prof_re1oct, &g_prof_re1oct2, &g_prof_re1aug, &g_prof_re1aug2 };

/* The bytes the scripts are read from: the file itself, or the unpacked RDT of a packed (Saturn) room. */
static const UCHAR* room_bytes(const UCHAR* d, long n, Buf* tmp, long* outn)
{
    memset(tmp, 0, sizeof(*tmp));
    *outn = n;
    if (g_game->packed && !is_rdt_re1(d, n))
    {
        if (sat_unpack(d, n, tmp) < 0)
        {
            fail("not a packed Saturn RDT");
            return NULL;
        }
        *outn = tmp->n;
        return tmp->p;
    }
    return d;
}

static const GameProfile* profile_named(const char* name)
{
    size_t i;
    for (i = 0; i < sizeof(g_profiles) / sizeof(g_profiles[0]); i++)
    {
        if (!strcmp(g_profiles[i]->name, name))
        {
            return g_profiles[i];
        }
    }
    return !strcmp(name, "re2") ? &g_prof_re2ds : NULL;
}

static const GameProfile* profile_re2ds(void)
{
    return &g_prof_re2ds;
}

static const GameProfile* profile_re1(void)
{
    return &g_prof_re1;
}

static int is_rdt(const UCHAR* d, long n)
{
    return g_game->is_rdt(d, n);
}

static int rdt_regions(const UCHAR* d, long n, int reg[2][2])
{
    return g_game->regions(d, n, reg);
}

/* The scripts and, with b3 (non-empty), the RE1 event section too. */
static int splice_rdt(const UCHAR* base, long bn, const Buf* b1, const Buf* b2, const Buf* b3, Buf* out)
{
    if (g_game->splice(base, bn, b1, b2, out) < 0)
    {
        return -1;
    }
    if (b3 && b3->n && splice_events(base, bn, b3, out) < 0)
    {
        buf_free(out);
        return -1;
    }
    return 0;
}
