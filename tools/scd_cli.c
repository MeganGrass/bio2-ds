/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  tools\scd_cli.c
 *
 *  scd [-I <dir>]... <command>
 *
 *  scd -d <in.rdt|in.scd> <out.c>              decompile the room script to plain C
 *  scd -c <in.c> <out.scd>                     compile the C source to a bare SCD
 *  scd -c <in.c> <base.rdt> <out.rdt>          compile and splice into a copy of base.rdt
 *  scd -x <in.rdt> <out.scd>                   extract the bare SCD from an RDT
 *  scd -i <in.scd> <base.rdt> <out.rdt>        insert a bare SCD into a copy of base.rdt
 *  scd -t <in.rdt|dir>...                      self-test: decompile, compile, compare bytes
 *  scd -g <out.h>                              write the opcode declarations from the opcode table
 *  scd -v [SCD_OP.H]                           check the opcode header against the opcode table
 *
 *  The command line front end of scd_core: it reads and writes the files, calls the library and prints
 *  what the library reports. Build with tools\build_scd.bat.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "scd_core.h"

typedef unsigned char UCHAR;

#define MAX_PATH_S  600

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

static UCHAR* read_whole_file(const char* path, long* out_size)
{
    FILE* f = fopen(path, "rb");
    long size;
    UCHAR* buf;
    if (!f)
    {
        fprintf(stderr, "scd: cannot open %s\n", path);
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size < 0 || size > 0x3FFFFFFF)
    {
        fprintf(stderr, "scd: %s: unusable file size\n", path);
        fclose(f);
        return NULL;
    }
    buf = (UCHAR*)malloc((size_t)(size > 0 ? size : 1) + 1);
    if (!buf)
    {
        fprintf(stderr, "scd: out of memory\n");
        fclose(f);
        return NULL;
    }
    if (size > 0 && fread(buf, 1, (size_t)size, f) != (size_t)size)
    {
        fprintf(stderr, "scd: short read on %s\n", path);
        free(buf);
        fclose(f);
        return NULL;
    }
    fclose(f);
    buf[size] = 0;
    *out_size = size;
    return buf;
}

static int write_whole_file(const char* path, const void* data, long size)
{
    FILE* f = fopen(path, "wb");
    if (!f)
    {
        fprintf(stderr, "scd: cannot create %s\n", path);
        return -1;
    }
    if (size > 0 && fwrite(data, 1, (size_t)size, f) != (size_t)size)
    {
        fprintf(stderr, "scd: short write on %s\n", path);
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

static int verbose(void)
{
    return getenv("SCD_VERBOSE") != NULL;
}

/*
    Prints the diagnostics of a call. Warnings are all printed; of the errors only the first (the one the
    command reports), and notes only with SCD_VERBOSE set. label stands in for the file of an error that
    names none.
*/
static void print_diags(const ScdDiagList* dg, const char* label, int all_errors)
{
    int i;
    int errors = 0;
    for (i = 0; i < dg->n; i++)
    {
        const ScdDiag* d = &dg->v[i];
        if (d->sev == SCD_SEV_ERROR)
        {
            const char* file = d->file[0] ? d->file : label;
            if (errors++ && !all_errors)
            {
                continue;
            }
            if (d->line > 0 && file)
            {
                fprintf(stderr, "scd: %s:%d: %s\n", file, d->line, d->msg);
            }
            else if (file)
            {
                fprintf(stderr, "scd: %s: %s\n", file, d->msg);
            }
            else
            {
                fprintf(stderr, "scd: %s\n", d->msg);
            }
        }
        else if (d->sev == SCD_SEV_WARNING)
        {
            if (d->file[0])
            {
                fprintf(stderr, "scd: warning: %s: %s\n", d->file, d->msg);
            }
            else
            {
                fprintf(stderr, "scd: warning: %s\n", d->msg);
            }
        }
        else if (verbose())
        {
            fprintf(stderr, "scd: %s\n", d->msg);
        }
    }
}

/* A fatal library error (out of memory) ends the command with the exit code the tool always used. */
static int die_fatal(void)
{
    fprintf(stderr, "scd: %s\n", scd_last_fatal());
    return 2;
}

static int cmd_decompile(const char* in, const char* out)
{
    long n;
    UCHAR* d = read_whole_file(in, &n);
    ScdBuf text;
    ScdDecompInfo info;
    ScdDiagList dg;
    char dir[MAX_PATH_S];
    int rc;
    if (!d)
    {
        return 1;
    }
    memset(&dg, 0, sizeof(dg));
    dir_of(in, dir, sizeof(dir));
    rc = scd_decompile(d, n, base_name(in), dir, &text, &info, &dg);
    print_diags(&dg, in, 0);
    scd_diag_free(&dg);
    free(d);
    if (rc == SCD_E_FATAL)
    {
        return die_fatal();
    }
    if (rc < 0)
    {
        return 1;
    }
    if (write_whole_file(out, text.p, text.n) < 0)
    {
        rc = 1;
    }
    else
    {
        printf("%s: %d script(s), %d written as raw bytes\n", in, info.scripts, info.raw);
        rc = 0;
    }
    scd_buf_free(&text);
    return rc;
}

static int cmd_compile(const char* in, const char* base, const char* out)
{
    long n;
    UCHAR* src = read_whole_file(in, &n);
    ScdCompiled c;
    int rc = 1;
    int r;
    if (!src)
    {
        return 1;
    }
    r = scd_compile((const char*)src, (int)n, in, &c);
    print_diags(&c.diags, in, 0);
    if (r == SCD_E_FATAL)
    {
        free(src);
        scd_compiled_free(&c);
        return die_fatal();
    }
    if (r == 0 && c.blk[0].n == 0 && c.blk[1].n == 0)
    {
        fprintf(stderr, "scd: %s: no scripts defined\n", in);
    }
    else if (r == 0 && !base)
    {
        ScdBuf all;
        memset(&all, 0, sizeof(all));
        all.p = (UCHAR*)malloc((size_t)(c.blk[0].n + c.blk[1].n) + 1);
        if (all.p)
        {
            memcpy(all.p, c.blk[0].p, (size_t)c.blk[0].n);
            memcpy(all.p + c.blk[0].n, c.blk[1].p, (size_t)c.blk[1].n);
            all.n = c.blk[0].n + c.blk[1].n;
            rc = write_whole_file(out, all.p, all.n) < 0;
            free(all.p);
        }
    }
    else if (r == 0)
    {
        long bn;
        UCHAR* bd = read_whole_file(base, &bn);
        if (bd)
        {
            ScdBuf res;
            ScdSpliceInfo info;
            ScdDiagList dg;
            int sr;
            memset(&dg, 0, sizeof(dg));
            if (c.blk[0].n == 0 || c.blk[1].n == 0)
            {
                fprintf(stderr, "scd: the source must define both init and event scripts to splice into an RDT\n");
            }
            else
            {
                sr = scd_splice_ev(bd, bn, &c.blk[0], &c.blk[1], &c.evt, &res, &info, &dg);
                print_diags(&dg, base, 0);
                if (sr == SCD_E_FATAL)
                {
                    rc = die_fatal();
                }
                else if (sr == 0 && write_whole_file(out, res.p, res.n) == 0)
                {
                    char line[400];
                    scd_format_floc(base_name(out), &info, line, sizeof(line));
                    printf("%s\n", line);
                    rc = 0;
                }
                scd_buf_free(&res);
            }
            scd_diag_free(&dg);
            free(bd);
        }
    }
    scd_compiled_free(&c);
    free(src);
    return rc;
}

static int cmd_extract(const char* in, const char* out)
{
    long n;
    UCHAR* d = read_whole_file(in, &n);
    ScdBuf bare;
    ScdDiagList dg;
    int rc;
    if (!d)
    {
        return 1;
    }
    memset(&dg, 0, sizeof(dg));
    rc = scd_extract(d, n, &bare, &dg);
    print_diags(&dg, in, 0);
    scd_diag_free(&dg);
    free(d);
    if (rc == SCD_E_FATAL)
    {
        return die_fatal();
    }
    if (rc < 0)
    {
        return 1;
    }
    rc = write_whole_file(out, bare.p, bare.n) < 0;
    scd_buf_free(&bare);
    return rc;
}

static int cmd_insert(const char* in, const char* base, const char* out)
{
    long n;
    long bn;
    UCHAR* d = read_whole_file(in, &n);
    UCHAR* bd;
    ScdBuf res;
    ScdSpliceInfo info;
    ScdContainer cont;
    ScdDiagList dg;
    int rc = 1;
    int r;
    if (!d)
    {
        return 1;
    }
    bd = read_whole_file(base, &bn);
    if (!bd)
    {
        free(d);
        return 1;
    }
    memset(&dg, 0, sizeof(dg));
    r = scd_probe(bd, bn, &cont, NULL);
    if (r == SCD_E_FATAL)
    {
        rc = die_fatal();
    }
    else if (!cont.is_rdt)
    {
        fprintf(stderr, "scd: %s: not an RDT file\n", base);
    }
    else
    {
        r = scd_insert(d, n, bd, bn, &res, &info, &dg);
        print_diags(&dg, in, 0);
        if (r == SCD_E_FATAL)
        {
            rc = die_fatal();
        }
        else if (r == 0 && write_whole_file(out, res.p, res.n) == 0)
        {
            char line[400];
            scd_format_floc(base_name(out), &info, line, sizeof(line));
            printf("%s\n", line);
            rc = 0;
        }
        scd_buf_free(&res);
    }
    scd_diag_free(&dg);
    free(d);
    free(bd);
    return rc;
}

typedef struct
{
    int pass;
    int fail;
    int raw;
    int scripts;
    int events;
    int raw_events;
    int raw_items;
    int event_data;
    int packed;
    int repack_same;
} Totals;

static void selftest_one(const char* path, Totals* t)
{
    long n;
    UCHAR* d = read_whole_file(path, &n);
    ScdRoundtrip rt;
    ScdDiagList dg;
    int r;
    memset(&dg, 0, sizeof(dg));
    memset(&rt, 0, sizeof(rt));
    if (!d)
    {
        t->fail++;
        printf("FAIL %s: cannot read the file\n", base_name(path));
        return;
    }
    r = scd_roundtrip(d, n, NULL, &rt, &dg);
    if (verbose())
    {
        print_diags(&dg, NULL, 0);
    }
    scd_diag_free(&dg);
    free(d);
    if (r == SCD_E_FATAL)
    {
        t->fail++;
        printf("FAIL %s: %s\n", base_name(path), scd_last_fatal());
        return;
    }
    if (rt.ok)
    {
        t->pass++;
        printf("PASS %s%s\n", base_name(path), rt.raw ? " (raw scripts present)" : "");
    }
    else
    {
        t->fail++;
        printf("FAIL %s: %s\n", base_name(path), rt.err);
    }
    t->raw += rt.raw;
    t->scripts += rt.scripts;
    t->events += rt.events;
    t->raw_events += rt.raw_events;
    t->raw_items += rt.raw_items;
    t->event_data += rt.event_data;
    t->packed += rt.packed;
    t->repack_same += rt.repack_same;
}

static int has_rdt_ext(const char* name)
{
    size_t n = strlen(name);
    return n > 4 && name[n - 4] == '.' && tolower((UCHAR)name[n - 3]) == 'r' && tolower((UCHAR)name[n - 2]) == 'd' && tolower((UCHAR)name[n - 1]) == 't';
}

static int cmd_selftest(int argc, char** argv)
{
    Totals t;
    int a;
    int hdr_bad = 0;
    ScdDiagList dg;
    memset(&t, 0, sizeof(t));
    memset(&dg, 0, sizeof(dg));
    scd_load_headers_ex(NULL, &dg);
    if (scd_op_header_path()[0])
    {
        int nd = 0;
        char path[MAX_PATH_S];
        snprintf(path, sizeof(path), "%s", scd_op_header_path());
        hdr_bad = scd_check_op_header(path, 1, &nd, &dg);
        print_diags(&dg, NULL, 1);
        if (hdr_bad == 0)
        {
            printf("%s: %d declarations match the opcode table\n", path, nd);
        }
        else
        {
            printf("%s: %d declaration(s) differ from the opcode table\n", path, hdr_bad);
        }
    }
    else
    {
        print_diags(&dg, NULL, 1);
        printf("scd: SCD_OP.H not found, prototypes not checked\n");
    }
    scd_diag_free(&dg);
    printf("headers: %d symbols in %d groups\n", scd_symbols(NULL), scd_group_count());
    for (a = 0; a < argc; a++)
    {
#ifdef _WIN32
        DWORD attr = GetFileAttributesA(argv[a]);
        if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY))
        {
            char pat[1024];
            WIN32_FIND_DATAA fd;
            HANDLE h;
            snprintf(pat, sizeof(pat), "%s\\*", argv[a]);
            h = FindFirstFileA(pat, &fd);
            if (h != INVALID_HANDLE_VALUE)
            {
                do
                {
                    if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && has_rdt_ext(fd.cFileName))
                    {
                        char full[1100];
                        snprintf(full, sizeof(full), "%s\\%s", argv[a], fd.cFileName);
                        selftest_one(full, &t);
                    }
                } while (FindNextFileA(h, &fd));
                FindClose(h);
            }
            continue;
        }
#endif
        selftest_one(argv[a], &t);
    }
    printf("TOTAL: %d PASS, %d FAIL; %d of %d scripts needed raw bytes", t.pass, t.fail, t.raw, t.scripts);
    if (t.events || t.event_data)
    {
        printf("; %d of %d events raw, %d raw event statements, %d event sections as data", t.raw_events, t.events, t.raw_items, t.event_data);
    }
    if (t.packed)
    {
        printf("; %d of %d packed rooms repacked byte-identical", t.repack_same, t.packed);
    }
    printf("\n");
    return t.fail || !t.pass || hdr_bad ? 1 : 0;
}

/* scd -g: writes the declarations the opcode header must contain. */
static int cmd_gen(const char* out)
{
    ScdBuf b;
    ScdBuf all;
    int n;
    int rc;
    const char* head1 = "// Opcode declarations generated by \"scd -g\" from the opcode table of the tool.\n";
    const char* head2 = "// The declarations of SCD_OP.H, without its comments, must be exactly these lines.\n";
    n = scd_protos(&b);
    if (n < 0)
    {
        return die_fatal();
    }
    memset(&all, 0, sizeof(all));
    all.p = (UCHAR*)malloc(strlen(head1) + strlen(head2) + (size_t)b.n + 1);
    if (!all.p)
    {
        scd_buf_free(&b);
        return 1;
    }
    memcpy(all.p, head1, strlen(head1));
    memcpy(all.p + strlen(head1), head2, strlen(head2));
    memcpy(all.p + strlen(head1) + strlen(head2), b.p, (size_t)b.n);
    all.n = (int)(strlen(head1) + strlen(head2)) + b.n;
    rc = write_whole_file(out, all.p, all.n) < 0;
    if (!rc)
    {
        printf("%s: %d declarations\n", out, n);
    }
    free(all.p);
    scd_buf_free(&b);
    return rc;
}

/* scd -v [SCD_OP.H]: checks the declarations of the opcode header against the opcode table. */
static int cmd_verify(const char* path)
{
    char found[MAX_PATH_S];
    int nd = 0;
    int bad;
    ScdDiagList dg;
    if (!path)
    {
        if (!scd_find_header("SCD_OP.H", NULL, found, sizeof(found)))
        {
            fprintf(stderr, "scd: cannot find SCD_OP.H (use -I <dir>)\n");
            return 1;
        }
        path = found;
    }
    memset(&dg, 0, sizeof(dg));
    bad = scd_check_op_header(path, 1, &nd, &dg);
    print_diags(&dg, NULL, 1);
    scd_diag_free(&dg);
    if (bad == SCD_E_FATAL)
    {
        return die_fatal();
    }
    if (bad < 0)
    {
        fprintf(stderr, "scd: cannot open %s\n", path);
        return 1;
    }
    if (bad)
    {
        printf("%s: %d of %d declarations differ from the opcode table\n", path, bad, nd);
        return 1;
    }
    printf("%s: %d declarations match the opcode table\n", path, nd);
    return 0;
}

static void usage(void)
{
    fprintf(stderr,
            "usage: scd [-I <dir>]... [-G re2ds|re1|re1pc|re1sat|re1nds|re1oct|re1oct2|re1aug|re1aug2] <command>\n"
            "       scd -d <in.rdt|in.scd> <out.c>        decompile to C\n"
            "       scd -c <in.c> <out.scd>               compile to a bare SCD\n"
            "       scd -c <in.c> <base.rdt> <out.rdt>    compile and splice into a copy of base.rdt\n"
            "       scd -x <in.rdt> <out.scd>             extract the bare SCD\n"
            "       scd -i <in.scd> <base.rdt> <out.rdt>  insert a bare SCD into a copy of base.rdt\n"
            "       scd -t <in.rdt|dir>...                self-test (decompile, compile, compare)\n"
            "       scd -g <out.h>                        write the opcode declarations from the opcode table\n"
            "       scd -v [SCD_OP.H]                     check the opcode header against the opcode table\n"
            "       scd [file.rdt|file.scd|file.c]...     open the editor (no arguments: empty editor)\n"
            "       scd --gui-test <script> [--gui-log <file>]\n"
            "                                             run a script of editor commands against a window kept off screen\n"
            "                                             (messages go to its own window only; the process ends within 30 s)\n"
            "\n"
            "headers (SCENARIO.H, SCD_DEF.H, SCD_OP.H) are searched in the directory of the input file,\n"
            "then in each -I directory (at most %d), then in ..\\Bio2\\prog\\def relative to the directory\n"
            "of scd.exe; a scd.exe kept outside tools\\ needs -I <path to Bio2\\prog\\def>.\n"
            "\n"
            "-G picks the game; without it an RDT is recognised by its header (RE2 Dual Shock, RE1 PlayStation,\n"
            "RE1 Saturn or RE1 Nintendo DS) and a source belongs to the game its line #pragma scd game <name> names (scd -d writes it), else RE2.\n"
            "RE1 PC rooms look like PlayStation ones: decompile them with -G re1pc.\n",
            SCD_MAX_INC);
}

/* The default header directory is ..\Bio2\prog\def relative to the directory of scd.exe. */
static void default_dir(const char* argv0, char* out, size_t cap)
{
    char exe[MAX_PATH_S];
    char dir[MAX_PATH_S];
    snprintf(exe, sizeof(exe), "%s", argv0);
#ifdef _WIN32
    {
        DWORD n = GetModuleFileNameA(NULL, exe, (DWORD)sizeof(exe));
        if (n == 0 || n >= sizeof(exe))
        {
            snprintf(exe, sizeof(exe), "%s", argv0);
        }
    }
#endif
    dir_of(exe, dir, sizeof(dir));
    snprintf(out, cap, "%s%s..\\Bio2\\prog\\def", dir, dir[0] ? "\\" : "");
}

int scd_cli_main(int argc, char** argv)
{
    int a;
    int n = 1;
    ScdConfig cfg;
    const char* game = NULL;
    char defdir[MAX_PATH_S];
    memset(&cfg, 0, sizeof(cfg));
    default_dir(argv[0], defdir, sizeof(defdir));
    cfg.def_dir = defdir;
    /* -I <dir> and -I<dir> may appear anywhere; the remaining arguments are the command */
    for (a = 1; a < argc; a++)
    {
        if (!strncmp(argv[a], "-I", 2))
        {
            const char* d = argv[a][2] ? argv[a] + 2 : a + 1 < argc ? argv[++a] : NULL;
            if (!d || !d[0])
            {
                fprintf(stderr, "scd: -I needs a directory\n");
                return 2;
            }
            if (cfg.n_inc >= SCD_MAX_INC)
            {
                fprintf(stderr, "scd: too many -I directories (at most %d)\n", SCD_MAX_INC);
                return 2;
            }
            cfg.inc_dir[cfg.n_inc++] = d;
        }
        else if (!strncmp(argv[a], "-G", 2))
        {
            game = argv[a][2] ? argv[a] + 2 : a + 1 < argc ? argv[++a] : NULL;
            if (!game || !game[0])
            {
                fprintf(stderr, "scd: -G needs a game (re2ds, re1, re1pc, re1sat, re1nds, re1oct, re1oct2, re1aug or re1aug2)\n");
                return 2;
            }
        }
        else
        {
            argv[n++] = argv[a];
        }
    }
    argc = n;
    if (scd_init() < 0 || scd_configure(&cfg) < 0)
    {
        return die_fatal();
    }
    if (game && scd_set_game(game) != SCD_OK)
    {
        fprintf(stderr, "scd: unknown game %s (re2ds, re1, re1pc, re1sat, re1nds, re1oct, re1oct2, re1aug or re1aug2)\n", game);
        return 2;
    }
    if (argc >= 3 && !strcmp(argv[1], "-t"))
    {
        return cmd_selftest(argc - 2, argv + 2);
    }
    if (argc == 4 && !strcmp(argv[1], "-d"))
    {
        return cmd_decompile(argv[2], argv[3]);
    }
    if (argc == 4 && !strcmp(argv[1], "-c"))
    {
        return cmd_compile(argv[2], NULL, argv[3]);
    }
    if (argc == 5 && !strcmp(argv[1], "-c"))
    {
        return cmd_compile(argv[2], argv[3], argv[4]);
    }
    if (argc == 4 && !strcmp(argv[1], "-x"))
    {
        return cmd_extract(argv[2], argv[3]);
    }
    if (argc == 5 && !strcmp(argv[1], "-i"))
    {
        return cmd_insert(argv[2], argv[3], argv[4]);
    }
    if (argc == 3 && !strcmp(argv[1], "-g"))
    {
        return cmd_gen(argv[2]);
    }
    if ((argc == 2 || argc == 3) && !strcmp(argv[1], "-v"))
    {
        return cmd_verify(argc == 3 ? argv[2] : NULL);
    }
    usage();
    return 2;
}
