/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *  SLES-00975 (Leon), SLES-10975 (Claire)
 *  SLES-00974 (Leon), SLES-10974 (Claire)
 *  SLES-00973 (Leon), SLES-10973 (Claire)
 *
 *  tools\msg\msg_cli.c
 */

/*
    The command line tool: list, decode, encode, extract, render and verify. msg_cli.h describes the
    text file. Exit code 0 on success, 1 when the input or a check fails, 2 on a usage error.
*/

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "msg_cli.h"
#include "msg_memo.h"
#include "msg_text.h"
#include "msg_font.h"

/* the first entry that uses segment s */
static int first_entry(const MsgTable* t, int s)
{
    int i;
    for (i = 0; i < t->nent && t->ent[i] != s; i++)
    {
    }
    return i;
}

void msg_dump(const MsgFile* f, int stage, MsgBuf* out)
{
    int i;
    int e;
    char line[128];
    if (!stage)
    {
        stage = f->stage;
    }
    msg_buf_str(out, "# msg text 1\n");
    {
        const char* name = f->path + strlen(f->path);
        while (name > f->path && name[-1] != '\\' && name[-1] != '/')
        {
            name--;
        }
        msg_buf_str(out, "# file ");
        msg_buf_str(out, name);
        msg_buf_str(out, "\n");
    }
    for (i = 0; i < f->ntab; i++)
    {
        const MsgTable* t = &f->tab[i];
        snprintf(line, sizeof(line), "\n# table %s: %d entries\n", t->name, t->nent);
        msg_buf_str(out, line);
        for (e = 0; e < t->nent; e++)
        {
            const MsgSeg* s = &t->seg[t->ent[e]];
            int first = first_entry(t, t->ent[e]);
            int lang = msg_entry_lang(t, e);
            if (first != e)
            {
                snprintf(line, sizeof(line), "# [%s %d] is the string of [%s %d]\n", t->name, e, t->name, first);
                msg_buf_str(out, line);
                continue;
            }
            snprintf(line, sizeof(line), "[%s %d]\n", t->name, e);
            msg_buf_str(out, line);
            msg_decode(s->p, s->body, stage, lang, 1, out);
            msg_buf_str(out, "\n");
            if (s->n > s->body)
            {
                snprintf(line, sizeof(line), "[%s %d tail]\n", t->name, e);
                msg_buf_str(out, line);
                msg_decode(s->p + s->body, s->n - s->body, stage, lang, 1, out);
                msg_buf_str(out, "\n");
            }
        }
    }
}

static void layout_warnings(const MsgTable* t, int e, const unsigned char* body, int n, MsgBuf* warn)
{
    char msg[2][160];
    char line[220];
    int k = msg_layout_check(t, e, body, n, msg);
    int i;
    for (i = 0; i < k; i++)
    {
        snprintf(line, sizeof(line), "warning: [%s %d] %s\n", t->name, e, msg[i]);
        msg_buf_str(warn, line);
    }
    if (msg_draw_kind(t) == MSG_DRAW_TYPED)
    {
        snprintf(line, sizeof(line), "note: [%s %d] the typing pauses are set by position on the page, not by character;"
                 " they now fall on other letters\n", t->name, e);
        msg_buf_str(warn, line);
    }
}

/* msg_validate and the caller's limits for the new body b of entry e */
static int check_body(const MsgTable* t, int e, const MsgSeg* s, const MsgBuf* b, char* why)
{
    int found;
    const unsigned char* p = b->p ? b->p : (const unsigned char*)"";
    msg_body_len(s->p, s->body, t->term, &found);
    return msg_validate(p, b->n, msg_draw_kind(t), !found, why) && msg_check_entry(t, e, p, b->n, why);
}

/* one section: [name entry] or [name entry tail] with its text */
static int apply_section(MsgFile* f, const char* name, int e, int tail, const MsgBuf* text, int stage,
                         MsgBuf* warn, int* changed, char* err)
{
    MsgTable* t = msg_file_table(f, name);
    MsgBuf b = {0};
    char why[MSG_ERR];
    MsgSeg* s;
    int pos = 0;
    int ok = 0;
    if (!t || e < 0 || e >= t->nent)
    {
        snprintf(err, MSG_ERR, "[%s %d]: the file has no such message", name, e);
        return 0;
    }
    s = &t->seg[t->ent[e]];
    if (!tail)
    {
        s->named = 1;
    }
    if (!msg_encode(text->p ? (const char*)text->p : "", text->n, stage, msg_entry_lang(t, e), &b, &pos, why))
    {
        snprintf(err, MSG_ERR, "[%s %d] at byte %d of its text: %.400s", name, e, pos + 1, why);
    }
    else if (tail ? b.n == s->n - s->body && (!b.n || !memcmp(b.p, s->p + s->body, (size_t)b.n))
                  : b.n == s->body && (!b.n || !memcmp(b.p, s->p, (size_t)b.n)))
    {
        ok = 1;
    }
    else if (!tail && !check_body(t, e, s, &b, why))
    {
        snprintf(err, MSG_ERR, "[%s %d]: %.400s", name, e, why);
    }
    else
    {
        MsgBuf other = {0};
        msg_buf_put(&other, tail ? s->p : s->p + s->body, tail ? s->body : s->n - s->body);
        ok = tail ? msg_entry_set(t, e, other.p ? other.p : (const unsigned char*)"", other.n,
                                  b.p ? b.p : (const unsigned char*)"", b.n, err)
                  : msg_entry_set(t, e, b.p ? b.p : (const unsigned char*)"", b.n, other.p, other.n, err);
        msg_buf_free(&other);
        if (ok)
        {
            (*changed)++;
            if (!tail && warn)
            {
                layout_warnings(t, e, b.p, b.n, warn);
            }
        }
    }
    msg_buf_free(&b);
    return ok;
}

int msg_text_source(const char* text, char* name, int cap)
{
    const char* p = text;
    if (!strncmp(p, "\xEF\xBB\xBF", 3))
    {
        p += 3;
    }
    while (*p && *p != '[')
    {
        const char* end = strchr(p, '\n');
        int len = end ? (int)(end - p) : (int)strlen(p);
        if (len && p[len - 1] == '\r')
        {
            len--;
        }
        if (len > 7 && !strncmp(p, "# file ", 7))
        {
            snprintf(name, (size_t)cap, "%.*s", len - 7, p + 7);
            return 1;
        }
        p = end ? end + 1 : p + strlen(p);
    }
    return 0;
}

int msg_apply(MsgFile* f, const char* text, int stage, MsgBuf* warn, int* changed, char* err)
{
    const char* p = text;
    MsgBuf body = {0};
    char name[24] = "";
    int e = 0;
    int tail = 0;
    int open = 0;
    int ok = 1;
    int lineno = 0;
    *changed = 0;
    if (!stage)
    {
        stage = f->stage;
    }
    if (!strncmp(p, "\xEF\xBB\xBF", 3))
    {
        p += 3;
    }
    while (ok)
    {
        const char* end = strchr(p, '\n');
        int len = end ? (int)(end - p) : (int)strlen(p);
        int last = !*p;
        lineno++;
        if (len && p[len - 1] == '\r')
        {
            len--;
        }
        if (last || *p == '[')
        {
            if (open)
            {
                ok = apply_section(f, name, e, tail, &body, stage, warn, changed, err);
            }
            body.n = 0;
            if (body.p)
            {
                body.p[0] = 0;
            }
            if (last || !ok)
            {
                break;
            }
            {
                char head[64];
                char word[8];
                int used;
                char extra[2];
                int closed = len > 2 && len < (int)sizeof(head) && p[len - 1] == ']';
                snprintf(head, sizeof(head), "%.*s", closed ? len - 2 : 0, p + 1);
                used = sscanf(head, "%23s %d %7s %1s", name, &e, word, extra);
                tail = used == 3 && !strcmp(word, "tail");
                if (used < 2 || (used > 2 && !tail) || used > 3)
                {
                    snprintf(err, MSG_ERR, "line %d: expected [table entry] or [table entry tail]", lineno);
                    ok = 0;
                }
                open = 1;
            }
        }
        else if (*p != '#' && len)
        {
            if (!open)
            {
                snprintf(err, MSG_ERR, "line %d: text before the first [table entry]", lineno);
                ok = 0;
            }
            msg_buf_put(&body, p, len);
        }
        p = end ? end + 1 : p + strlen(p);
    }
    msg_buf_free(&body);
    return ok;
}

/* ------------------------------------------------------------------ the files of a disc */

typedef int (*FileFn)(const char* path, void* ctx);

static int each_match(const char* dir, const char* pattern, FileFn fn, void* ctx)
{
    char spec[MSG_PATH];
    char path[MSG_PATH];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    int n = 0;
    snprintf(spec, sizeof(spec), "%s\\%s", dir, pattern);
    h = FindFirstFileA(spec, &fd);
    if (h == INVALID_HANDLE_VALUE)
    {
        return 0;
    }
    do
    {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        {
            snprintf(path, sizeof(path), "%s\\%s", dir, fd.cFileName);
            fn(path, ctx);
            n++;
        }
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    return n;
}

/* every file of a disc folder that holds messages */
static int each_disc_file(const char* root, FileFn fn, void* ctx)
{
    char dir[MSG_PATH];
    int n = 0;
    int i;
    int k;
    for (i = 0; i < 2; i++)
    {
        snprintf(dir, sizeof(dir), "%s\\PL%d\\RDT", root, i);
        n += each_match(dir, "*.RDT", fn, ctx);
    }
    for (i = 0; i < MSG_VERSIONS; i++)
    {
        n += each_match(root, msg_exe_names[i], fn, ctx);
    }
    for (i = 0; i < msg_nsources && msg_root_has_overlays(root); i++)
    {
        for (k = 0; k < i && (!msg_sources[k].file || !msg_sources[i].file || strcmp(msg_sources[k].file, msg_sources[i].file)); k++)
        {
        }
        if (msg_sources[i].file && k == i)
        {
            snprintf(dir, sizeof(dir), "%s\\COMMON\\BIN", root);
            n += each_match(dir, msg_sources[i].file, fn, ctx);
        }
    }
    return n;
}

static int list_file(const char* path, void* ctx)
{
    MsgFile f;
    char err[MSG_ERR];
    int i;
    (void)ctx;
    if (!msg_file_load(&f, path, err))
    {
        printf("%s: %s\n", path, err);
        return 0;
    }
    printf("%s:", path);
    if (!f.ntab)
    {
        printf(" no messages");
    }
    for (i = 0; i < f.ntab; i++)
    {
        printf(" %s %d (+0x%lX, %ld bytes)", f.tab[i].name, f.tab[i].nent, f.tab[i].data_off, f.tab[i].data_cap);
    }
    printf("\n");
    msg_file_free(&f);
    return 1;
}

/* ------------------------------------------------------------------ verify */

typedef struct
{
    int files;
    int tables;
    int entries;
    int strings;
    int unnamed;        /* {g:XXXX} in the decoded text */
    int failures;
} Totals;

static int verify_file(const char* path, void* ctx)
{
    Totals* tot = (Totals*)ctx;
    MsgFile f;
    MsgBuf out = {0};
    MsgBuf text = {0};
    char err[MSG_ERR];
    int changed = 0;
    int i;
    int k;
    int bad = 0;
    if (!msg_file_load(&f, path, err))
    {
        printf("FAIL %s: %s\n", path, err);
        tot->failures++;
        return 0;
    }
    tot->files++;
    for (i = 0; i < f.ntab; i++)
    {
        const MsgTable* t = &f.tab[i];
        tot->tables++;
        tot->entries += t->nent;
        for (k = 0; k < t->nseg; k++)
        {
            const MsgSeg* s = &t->seg[k];
            MsgBuf d = {0};
            MsgBuf b = {0};
            const char* q;
            int pos;
            int lang = msg_entry_lang(t, first_entry(t, k));
            msg_decode(s->p, s->n, f.stage, lang, 1, &d);
            tot->strings++;
            for (q = d.p ? (const char*)d.p : ""; (q = strstr(q, "{g:")) != NULL; q++)
            {
                tot->unnamed++;
            }
            if (!msg_encode(d.p ? (const char*)d.p : "", d.n, f.stage, lang, &b, &pos, err) || b.n != s->n
                || (b.n && memcmp(b.p, s->p, (size_t)b.n)))
            {
                printf("FAIL %s: %s string %d does not encode back\n", path, t->name, k);
                bad = 1;
            }
            msg_buf_free(&d);
            msg_buf_free(&b);
        }
    }
    /* every table rebuilt from its segments */
    if (!msg_file_build(&f, 1, &out, err))
    {
        printf("FAIL %s: %s\n", path, err);
        bad = 1;
    }
    else if (out.n != f.n || memcmp(out.p, f.data, (size_t)f.n))
    {
        printf("FAIL %s: the rebuilt file differs\n", path);
        bad = 1;
    }
    msg_buf_free(&out);
    /* through the text file */
    msg_dump(&f, 0, &text);
    if (f.ntab && (!msg_apply(&f, (const char*)text.p, 0, NULL, &changed, err) || changed))
    {
        printf("FAIL %s: the text file does not read back unchanged (%s)\n", path, changed ? "changed" : err);
        bad = 1;
    }
    msg_buf_free(&text);
    tot->failures += bad;
    msg_file_free(&f);
    return !bad;
}

/* ------------------------------------------------------------------ commands */

typedef struct
{
    const char* out;
    const char* root;
    int stage;
    int page;
    int item;
    int scale;
} Opts;

static int usage(void)
{
    fprintf(stderr,
            "msg - Resident Evil 2 message tool\n"
            "usage: msg -l <disc folder|file>                         list the message tables\n"
            "       msg -d <file> [--stage n] [-o out.txt]            decode to tagged text\n"
            "       msg -c <text> <file> -o <out> [--stage n]         encode into a copy of the file\n"
            "       msg -x <file> <table> -o <out.msg>                extract one table as a raw file\n"
            "       msg -r <file> <table> <entry> --root <disc> -o <out.png>\n"
            "              [--stage n] [--page n] [--item n] [--scale n]    render a message\n"
            "       msg -t <disc folder>...                           verify that every message round trips\n"
            "       msg -m <memo.txt> --root <disc> -o <folder>       make a file menu memo: FILES.TIM and table lines\n"
            "files: a room (.RDT), SLUS_007.48 or .56, SLPS_015.10 or .11, SLES_009.75, SLES_109.75, SLES_009.74, SLES_109.74, SLES_009.73,\n"
            "SLES_109.73, SLES_009.76, SLES_109.76, SLES_009.72 or SLES_109.72, MEM_CARD.BIN,\n"
            "ENDING.BIN, STAGE6.BIN, TITLE.BIN, or a raw table (.msg). Disc folders: USA (SLUS-00748, SLUS-00756),\n"
            "Japanese (SLPS-01510, SLPS-01511), Italian, German, French, Spanish and UK English: the build of this project or the original\n"
            "release (SLES-00975, SLES-10975, SLES-00974, SLES-10974, SLES-00973, SLES-10973, SLES-00976, SLES-10976, SLES-00972, SLES-10972; its overlays are those of the original game\n"
            "and are not read). Nothing is\n"
            "written inside --root or any game disc folder.\n");
    return 2;
}

static int emit(const Opts* o, const MsgBuf* b)
{
    char err[MSG_ERR];
    if (!msg_write_file(o->out, b->p, b->n, o->root, err))
    {
        fprintf(stderr, "msg: %s\n", err);
        return 1;
    }
    return 0;
}

static int cmd_decode(const char* path, const Opts* o)
{
    MsgFile f;
    MsgBuf text = {0};
    char err[MSG_ERR];
    int rc = 0;
    if (!msg_file_load(&f, path, err))
    {
        fprintf(stderr, "msg: %s: %s\n", path, err);
        return 1;
    }
    msg_dump(&f, o->stage, &text);
    if (o->out)
    {
        rc = emit(o, &text);
    }
    else
    {
        SetConsoleOutputCP(CP_UTF8);
        fwrite(text.p, 1, (size_t)text.n, stdout);
    }
    msg_buf_free(&text);
    msg_file_free(&f);
    return rc;
}

static int cmd_encode(const char* textpath, const char* path, const Opts* o)
{
    MsgFile f;
    unsigned char* text;
    long n;
    MsgBuf out = {0};
    MsgBuf warn = {0};
    char err[MSG_ERR];
    int changed;
    int rc = 1;
    if (!o->out)
    {
        return usage();
    }
    if (!msg_read_file(textpath, &text, &n, err))
    {
        fprintf(stderr, "msg: %s\n", err);
        return 1;
    }
    if (!msg_file_load(&f, path, err))
    {
        fprintf(stderr, "msg: %s: %s\n", path, err);
        free(text);
        return 1;
    }
    {
        char from[MSG_PATH];
        const char* name = path + strlen(path);
        while (name > path && name[-1] != '\\' && name[-1] != '/' && name[-1] != ':')
        {
            name--;
        }
        if (msg_text_source((const char*)text, from, sizeof(from)) && _stricmp(from, name))
        {
            fprintf(stderr, "warning: the text was written from %s, not %s\n", from, name);
        }
    }
    if (!msg_apply(&f, (const char*)text, o->stage, &warn, &changed, err) || !msg_file_build(&f, 0, &out, err))
    {
        fprintf(stderr, "msg: %s\n", err);
    }
    else
    {
        if (warn.n)
        {
            fputs((const char*)warn.p, stderr);
        }
        rc = emit(o, &out);
        if (!rc)
        {
            printf("%s: %d string(s) changed; size %ld -> %d, sum 0x%02X -> 0x%02X, sectors %ld -> %d\n", o->out, changed,
                   f.n, out.n, msg_checksum8(f.data, f.n), msg_checksum8(out.p, out.n), (f.n + 2047) / 2048,
                   (out.n + 2047) / 2048);
        }
    }
    msg_buf_free(&out);
    msg_buf_free(&warn);
    free(text);
    msg_file_free(&f);
    return rc;
}

static int cmd_extract(const char* path, const char* table, const Opts* o)
{
    MsgFile f;
    MsgFile raw;
    MsgTable* t;
    MsgBuf out = {0};
    char err[MSG_ERR];
    int rc = 1;
    if (!o->out)
    {
        return usage();
    }
    if (!msg_file_load(&f, path, err))
    {
        fprintf(stderr, "msg: %s: %s\n", path, err);
        return 1;
    }
    t = msg_file_table(&f, table);
    if (!t || f.kind == MSG_KIND_FIXED)
    {
        fprintf(stderr, "msg: a room's main or sub table, or a raw file, can be extracted\n");
    }
    else
    {
        memset(&raw, 0, sizeof(raw));
        raw.kind = MSG_KIND_RAW;
        raw.ntab = 1;
        raw.tab[0] = *t;
        raw.tab[0].changed = 1;
        if (!msg_file_build(&raw, 1, &out, err))
        {
            fprintf(stderr, "msg: %s\n", err);
        }
        else
        {
            rc = emit(o, &out);
        }
    }
    msg_buf_free(&out);
    msg_file_free(&f);
    return rc;
}

static int cmd_render(const char* path, const char* table, int entry, const Opts* o)
{
    static MsgFont font;
    static unsigned char rgb[MSG_SCREEN_W * MSG_SCREEN_H * 3];
    MsgFile f;
    MsgFile exe;
    MsgTable* t;
    const MsgSeg* s;
    MsgDrawOpt opt;
    MsgLayout info;
    MsgBuf png = {0};
    char err[MSG_ERR];
    char exepath[MSG_PATH];
    int stage;
    int version;
    int rc = 1;
    if (!o->out || !o->root)
    {
        return usage();
    }
    if (!msg_file_load(&f, path, err))
    {
        fprintf(stderr, "msg: %s: %s\n", path, err);
        return 1;
    }
    memset(&exe, 0, sizeof(exe));
    t = msg_file_table(&f, table);
    stage = o->stage ? o->stage : f.stage ? f.stage : 1;
    version = msg_version_of_root(o->root);
    if (!t || entry < 0 || entry >= t->nent)
    {
        fprintf(stderr, "msg: %s has no message [%s %d]\n", path, table, entry);
    }
    else if (version < 0)
    {
        fprintf(stderr, "msg: %s is not a disc folder\n", o->root);
    }
    else if (!msg_font_load(&font, o->root, stage, err))
    {
        fprintf(stderr, "msg: %s\n", err);
    }
    else
    {
        snprintf(exepath, sizeof(exepath), "%s\\%s", o->root, msg_exe_names[version]);
        s = &t->seg[t->ent[entry]];
        MsgShow show;
        memset(&opt, 0, sizeof(opt));
        msg_show(t, entry, &show);
        msg_show_opt(t, entry, &show, 0, &opt);
        opt.page = o->page;
        opt.item = o->item;
        if (msg_file_load(&exe, exepath, err))
        {
            opt.names = msg_file_table(&exe, opt.lang == MSG_LANG_ENGLISH || opt.lang == MSG_LANG_ITALIAN ? "namelist_u" : "namelist");
            opt.branch = msg_file_table(&exe, "branch");
        }
        msg_draw(&font, s->p, s->body, &opt, rgb, &info);
        msg_png(rgb, MSG_SCREEN_W, MSG_SCREEN_H, o->scale, &png);
        rc = emit(o, &png);
        if (!rc)
        {
            printf("%s: stage %d font, page %d of %d, %d line(s), rightmost pixel %d\n", o->out, stage, o->page + 1,
                   info.pages, info.lines, info.max_right);
            if (show.n)
            {
                printf("at x=%d y=%d colour %d, %s. %s\n", opt.x, opt.y, opt.color,
                       opt.prop ? "proportional" : "fixed width", show.note);
            }
            else
            {
                printf("%s The room position is drawn.\n", show.note);
            }
        }
        msg_file_free(&exe);
    }
    msg_buf_free(&png);
    msg_file_free(&f);
    return rc;
}

int msg_cli_main(int argc, char** argv)
{
    Opts o;
    const char* verb = NULL;
    const char* arg[16];
    int narg = 0;
    int i;
    memset(&o, 0, sizeof(o));
    o.scale = 3;
    o.item = 1;
    for (i = 1; i < argc; i++)
    {
        const char* a = argv[i];
        const char* v = i + 1 < argc ? argv[i + 1] : NULL;
        if (!strcmp(a, "-o") && v)
        {
            o.out = argv[++i];
        }
        else if (!strcmp(a, "--root") && v)
        {
            o.root = argv[++i];
        }
        else if (!strcmp(a, "--stage") && v)
        {
            o.stage = atoi(argv[++i]);
            if (o.stage < 1 || o.stage > 7)
            {
                return usage();
            }
        }
        else if (!strcmp(a, "--page") && v)
        {
            o.page = atoi(argv[++i]) - 1;
        }
        else if (!strcmp(a, "--item") && v)
        {
            o.item = (int)strtol(argv[++i], NULL, 0);
        }
        else if (!strcmp(a, "--scale") && v)
        {
            o.scale = atoi(argv[++i]);
            if (o.scale < 1 || o.scale > 8)
            {
                return usage();
            }
        }
        else if (!verb && a[0] == '-')
        {
            verb = a;
        }
        else if (a[0] != '-' && narg < 16)
        {
            arg[narg++] = a;
        }
        else
        {
            return usage();
        }
    }
    if (o.page < 0)
    {
        o.page = 0;
    }
    if (!verb)
    {
        return usage();
    }
    if (!strcmp(verb, "-l") && narg == 1)
    {
        DWORD at = GetFileAttributesA(arg[0]);
        if (at != INVALID_FILE_ATTRIBUTES && (at & FILE_ATTRIBUTE_DIRECTORY))
        {
            return each_disc_file(arg[0], list_file, NULL) ? 0 : 1;
        }
        return list_file(arg[0], NULL) ? 0 : 1;
    }
    if (!strcmp(verb, "-d") && narg == 1)
    {
        return cmd_decode(arg[0], &o);
    }
    if (!strcmp(verb, "-c") && narg == 2)
    {
        return cmd_encode(arg[0], arg[1], &o);
    }
    if (!strcmp(verb, "-x") && narg == 2)
    {
        return cmd_extract(arg[0], arg[1], &o);
    }
    if (!strcmp(verb, "-r") && narg == 3)
    {
        return cmd_render(arg[0], arg[1], atoi(arg[2]), &o);
    }
    if (!strcmp(verb, "-m") && narg == 1 && o.root && o.out)
    {
        unsigned char* spec;
        long n;
        char err[MSG_ERR];
        char report[MSG_PATH + 600];
        int version = msg_version_of_root(o.root);
        int lang = version < 0 ? MSG_LANG_ENGLISH
                   : version / 2 == MSG_REGION_JP ? MSG_LANG_JAPANESE
                   : MSG_REGION_FOREIGN(version / 2) ? MSG_LANG_ITALIAN
                                                     : MSG_LANG_ENGLISH;
        int ok;
        if (!msg_read_file(arg[0], &spec, &n, err))
        {
            fprintf(stderr, "msg: %s\n", err);
            return 1;
        }
        ok = memo_run((const char*)spec, o.root, o.out, lang, report, (int)sizeof(report), err);
        free(spec);
        fprintf(ok ? stdout : stderr, "msg: %s\n", ok ? report : err);
        return ok ? 0 : 1;
    }
    if (!strcmp(verb, "-t") && narg >= 1)
    {
        Totals tot;
        memset(&tot, 0, sizeof(tot));
        for (i = 0; i < narg; i++)
        {
            if (!each_disc_file(arg[i], verify_file, &tot))
            {
                printf("FAIL %s: no message files found\n", arg[i]);
                tot.failures++;
            }
        }
        printf("%d files, %d tables, %d entries, %d strings, %d glyphs without a character, %d failure(s)\n", tot.files,
               tot.tables, tot.entries, tot.strings, tot.unnamed, tot.failures);
        return tot.failures ? 1 : 0;
    }
    return usage();
}
