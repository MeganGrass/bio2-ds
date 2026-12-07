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
 *  tools\msg\msg_doc.c
 */

/*
    The document of the editor: one message file, the edited text of its strings, undo, the problem list,
    saving, export, import and search. A string whose text does not make bytes keeps its original bytes
    in the file and stops every save and export until it is corrected.
*/

#include "msg_gui.h"
#include "msg_cli.h"

static char g_next_path[MAXP];
static char g_next_table[24];
static int g_next_entry;
static char g_import_path[MAXP];

static char* dup(const char* s)
{
    return s ? _strdup(s) : NULL;
}

static int same(const char* a, const char* b)
{
    return a && b ? !strcmp(a, b) : a == b;
}

static int first_entry(const MsgTable* t, int s)
{
    int i;
    for (i = 0; i < t->nent && t->ent[i] != s; i++)
    {
    }
    return i;
}

void doc_close(void)
{
    Doc* d = &A.doc;
    int t;
    int s;
    int i;
    if (!d->loaded)
    {
        return;
    }
    for (t = 0; t < d->orig.ntab; t++)
    {
        for (s = 0; d->seg[t] && s < d->orig.tab[t].nseg; s++)
        {
            free(d->seg[t][s].draft);
            free(d->seg[t][s].saved);
        }
        free(d->seg[t]);
    }
    for (i = 0; i < d->nundo; i++)
    {
        free(d->undo[i].before);
        free(d->undo[i].after);
    }
    free(d->undo);
    msg_file_free(&d->file);
    msg_file_free(&d->orig);
    memset(d, 0, sizeof(*d));
    A.cur_table = 0;
    A.cur_entry = 0;
    A.nprob = 0;
}

int doc_load(const char* path, const char* table)
{
    Doc d;
    char err[MSG_ERR];
    const char* shown;
    int version;
    int t;
    memset(&d, 0, sizeof(d));
    if (!msg_file_load(&d.file, path, err))
    {
        out_printf("%s: %s", path, err);
        status_msg("%s: %s", path_name(path), err);
        view_show_tab(TAB_OUTPUT);
        view_sync_tree();
        return 0;
    }
    if (!msg_file_load(&d.orig, path, err))
    {
        out_printf("%s: %s", path, err);
        msg_file_free(&d.file);
        return 0;
    }
    for (t = 0; t < d.orig.ntab; t++)
    {
        d.seg[t] = (DocSeg*)calloc((size_t)d.orig.tab[t].nseg + 1, sizeof(DocSeg));
        if (!d.seg[t])
        {
            abort();
        }
    }
    d.loaded = 1;
    /* a room opens at the table the discs of the root show: Japanese or, on an original Italian, German, French or
       Spanish release, Italian, German, French or Spanish ("main"), or English or, on the Italian, German, French and
       Spanish builds, Italian, German, French or Spanish ("sub") */
    version = A.S.root[0] ? msg_version_of_root(A.S.root) : -1;
    shown = version >= 0 && (version >> 1 == MSG_REGION_JP || version >> 1 == MSG_REGION_IT_PAL || version >> 1 == MSG_REGION_DE_PAL
                             || version >> 1 == MSG_REGION_FR_PAL || version >> 1 == MSG_REGION_ES_PAL
                             || version >> 1 == MSG_REGION_GB_PAL) ? "main" : "sub";
    doc_close();
    A.doc = d;
    A.cur_table = 0;
    A.cur_entry = 0;
    for (t = 0; t < d.orig.ntab; t++)
    {
        if (table[0] ? !_stricmp(d.orig.tab[t].name, table) : !strcmp(d.orig.tab[t].name, shown))
        {
            A.cur_table = t;
        }
    }
    view_doc_loaded();
    status_msg("Opened %s", path);
    if (!d.orig.ntab)
    {
        status_msg("%s has no messages", path_name(path));
    }
    return 1;
}

static void load_next(void)
{
    if (doc_load(g_next_path, g_next_table))
    {
        if (g_next_entry >= 0)
        {
            view_select(A.cur_table, g_next_entry);
        }
        view_sync_tree();
    }
    ui_refresh();
}

void doc_open(const char* path, const char* table)
{
    doc_open_at(path, table, -1);
}

void doc_open_at(const char* path, const char* table, int entry)
{
    snprintf(g_next_path, sizeof(g_next_path), "%s", path);
    snprintf(g_next_table, sizeof(g_next_table), "%s", table);
    g_next_entry = entry;
    if (doc_dirty())
    {
        dlg_unsaved(load_next);
    }
    else
    {
        load_next();
    }
}

static char* original_text(int table, int seg)
{
    const MsgTable* t = &A.doc.orig.tab[table];
    const MsgSeg* s = &t->seg[seg];
    MsgBuf b = {0};
    msg_decode(s->p, s->body, A.doc.orig.stage, msg_entry_lang(t, first_entry(t, seg)), 1, &b);
    return b.p ? (char*)b.p : dup("");
}

char* doc_text(int table, int seg)
{
    const char* d = A.doc.seg[table][seg].draft;
    return d ? dup(d) : original_text(table, seg);
}

/* puts the bytes of the draft (or the original) into the file */
static void apply_draft(int table, int seg)
{
    DocSeg* ds = &A.doc.seg[table][seg];
    MsgTable* t = &A.doc.file.tab[table];
    const MsgTable* o = &A.doc.orig.tab[table];
    const MsgSeg* os = &o->seg[seg];
    int entry = first_entry(t, seg);
    const unsigned char* tail = os->p + os->body;
    const unsigned char* body = os->p;
    int ntail = os->n - os->body;
    int nbody = os->body;
    MsgBuf b = {0};
    char err[MSG_ERR];
    int pos = 0;
    int i;
    int changed = 0;
    int found;
    msg_body_len(os->p, os->body, o->term, &found);
    ds->err[0] = 0;
    if (ds->draft)
    {
        if (!msg_encode(ds->draft, (int)strlen(ds->draft), A.doc.orig.stage, msg_entry_lang(o, entry), &b, &pos, err))
        {
            int line = 1;
            for (i = 0; i < pos; i++)
            {
                line += ds->draft[i] == '\n';
            }
            snprintf(ds->err, sizeof(ds->err), "line %d: %.180s", line, err);
        }
        else if (b.n != os->body || (b.n && memcmp(b.p, os->p, (size_t)b.n)))
        {
            if (!msg_validate(b.p ? b.p : (const unsigned char*)"", b.n, msg_draw_kind(o), !found, err)
                || !msg_check_entry(o, entry, b.p ? b.p : (const unsigned char*)"", b.n, err))
            {
                snprintf(ds->err, sizeof(ds->err), "%.199s", err);
            }
            else
            {
                body = b.p ? b.p : (const unsigned char*)"";
                nbody = b.n;
            }
        }
    }
    if (!msg_entry_set(t, entry, body, nbody, tail, ntail, err))
    {
        snprintf(ds->err, sizeof(ds->err), "%.199s", err);
    }
    for (i = 0; i < t->nseg; i++)
    {
        changed |= t->seg[i].n != o->seg[i].n || t->seg[i].body != o->seg[i].body
                   || memcmp(t->seg[i].p, o->seg[i].p, (size_t)t->seg[i].n);
    }
    t->changed = changed;
    msg_buf_free(&b);
}

void doc_set_text(int table, int seg, const char* text, int record)
{
    DocSeg* ds = &A.doc.seg[table][seg];
    char* before = doc_text(table, seg);
    char* orig;
    if (!strcmp(before, text))
    {
        free(before);
        return;
    }
    if (record)
    {
        Doc* d = &A.doc;
        ULONGLONG now = GetTickCount64();
        Undo* u = d->undo_pos ? &d->undo[d->undo_pos - 1] : NULL;
        if (record == 1 && u && d->undo_pos == d->nundo && u->table == table && u->seg == seg && now - u->tick < 1000)
        {
            free(u->after);
            u->after = dup(text);
            u->tick = now;
            free(before);
        }
        else
        {
            int i;
            for (i = d->undo_pos; i < d->nundo; i++)
            {
                free(d->undo[i].before);
                free(d->undo[i].after);
            }
            d->nundo = d->undo_pos;
            if (d->nundo == d->undo_cap)
            {
                d->undo_cap = d->undo_cap * 2 + 32;
                d->undo = (Undo*)realloc(d->undo, (size_t)d->undo_cap * sizeof(Undo));
                if (!d->undo)
                {
                    abort();
                }
            }
            u = &d->undo[d->nundo++];
            u->table = table;
            u->seg = seg;
            u->before = before;
            u->after = dup(text);
            u->tick = record == 1 ? now : 0;
            d->undo_pos = d->nundo;
        }
    }
    else
    {
        free(before);
    }
    orig = original_text(table, seg);
    free(ds->draft);
    ds->draft = strcmp(orig, text) ? dup(text) : NULL;
    free(orig);
    apply_draft(table, seg);
}

int doc_seg_changed(int table, int seg)
{
    return A.doc.seg[table][seg].draft != NULL;
}

int doc_dirty(void)
{
    int t;
    int s;
    if (!A.doc.loaded)
    {
        return 0;
    }
    for (t = 0; t < A.doc.orig.ntab; t++)
    {
        for (s = 0; s < A.doc.orig.tab[t].nseg; s++)
        {
            if (!same(A.doc.seg[t][s].draft, A.doc.seg[t][s].saved))
            {
                return 1;
            }
        }
    }
    return 0;
}

void doc_undo_break(void)
{
    if (A.doc.loaded && A.doc.undo_pos)
    {
        A.doc.undo[A.doc.undo_pos - 1].tick = 0;
    }
}

int doc_errors(void)
{
    int i;
    int n = 0;
    for (i = 0; i < A.nprob; i++)
    {
        n += A.prob[i].error;
    }
    return n;
}

void doc_undo(int redo)
{
    Doc* d = &A.doc;
    Undo* u;
    if (!d->loaded || (redo ? d->undo_pos >= d->nundo : d->undo_pos <= 0))
    {
        return;
    }
    u = redo ? &d->undo[d->undo_pos++] : &d->undo[--d->undo_pos];
    u->tick = 0;
    doc_set_text(u->table, u->seg, redo ? u->after : u->before, 0);
    view_select(u->table, first_entry(&d->file.tab[u->table], u->seg));
    view_changed();
}

void doc_revert_all(void)
{
    int t;
    int s;
    for (t = 0; A.doc.loaded && t < A.doc.orig.ntab; t++)
    {
        for (s = 0; s < A.doc.orig.tab[t].nseg; s++)
        {
            if (A.doc.seg[t][s].draft)
            {
                char* o = original_text(t, s);
                doc_set_text(t, s, o, 2);
                free(o);
            }
        }
    }
    view_reload();
}

static void add_problem(int error, int table, int entry, const char* text)
{
    Problem* p;
    if (A.nprob == A.prob_cap)
    {
        A.prob_cap = A.prob_cap * 2 + 32;
        A.prob = (Problem*)realloc(A.prob, (size_t)A.prob_cap * sizeof(Problem));
        if (!A.prob)
        {
            abort();
        }
    }
    p = &A.prob[A.nprob++];
    p->error = error;
    p->table = table;
    p->entry = entry;
    snprintf(p->text, sizeof(p->text), "%s", text);
}

/* the entry to name when a table as a whole cannot be written: the edited string that grew most */
static int most_grown(int table)
{
    const MsgTable* t = &A.doc.file.tab[table];
    const MsgTable* o = &A.doc.orig.tab[table];
    int best = -1;
    int grown = 0;
    int s;
    for (s = 0; s < t->nseg; s++)
    {
        int g = t->seg[s].n - o->seg[s].n;
        if (A.doc.seg[table][s].draft && (best < 0 || g > grown))
        {
            best = s;
            grown = g;
        }
    }
    return best < 0 ? 0 : first_entry(t, best);
}

void doc_check(void)
{
    int t;
    int e;
    A.nprob = 0;
    for (t = 0; A.doc.loaded && t < A.doc.file.ntab; t++)
    {
        const MsgTable* tb = &A.doc.file.tab[t];
        MsgBuf data;
        unsigned short* ofs;
        char err[MSG_ERR];
        for (e = 0; e < tb->nent; e++)
        {
            int s = tb->ent[e];
            if (first_entry(tb, s) != e)
            {
                continue;
            }
            if (A.doc.seg[t][s].err[0])
            {
                add_problem(1, t, e, A.doc.seg[t][s].err);
                continue;
            }
            {
                char warn[2][160];
                int k = msg_layout_check(tb, e, tb->seg[s].p, tb->seg[s].body, warn);
                int i;
                for (i = 0; i < k; i++)
                {
                    add_problem(0, t, e, warn[i]);
                }
            }
        }
        /* capacity of a fixed table, 16 bit offsets */
        if (tb->changed)
        {
            ofs = (unsigned short*)malloc((size_t)tb->nofs * sizeof(*ofs));
            if (ofs && !msg_table_build(tb, &data, ofs, err))
            {
                add_problem(1, t, most_grown(t), err);
            }
            else if (ofs)
            {
                msg_buf_free(&data);
            }
            free(ofs);
        }
    }
}

/* 1 when the document can be written out */
static int ready(void)
{
    if (!A.doc.loaded)
    {
        return 0;
    }
    doc_check();
    view_fill_problems();
    if (doc_errors())
    {
        status_msg("Not written: correct the errors in the Problems list first.");
        out_printf("Not written: the Problems list has %d error(s).", doc_errors());
        view_show_tab(TAB_PROBLEMS);
        return 0;
    }
    return 1;
}

static int write_out(const char* path, const void* data, long n)
{
    char err[MSG_ERR];
    char* slash;
    if (!msg_write_file(path, data, n, ui_guard_root(), err))
    {
        status_msg("Not written: %s", err);
        out_printf("%s: %s", path, err);
        view_show_tab(TAB_OUTPUT);
        return 0;
    }
    snprintf(A.S.last_dir, MAXP, "%s", path);
    slash = strrchr(A.S.last_dir, '\\');
    if (slash)
    {
        *slash = 0;
    }
    status_msg("Written %s", path);
    return 1;
}

int doc_save(const char* path)
{
    MsgBuf out = {0};
    char err[MSG_ERR];
    char full[MAXP];
    const MsgFile* f = &A.doc.orig;
    int t;
    int s;
    int ok;
    if (!path)
    {
        if (!A.doc.save_path[0])
        {
            return doc_save_as();
        }
        path = A.doc.save_path;
    }
    if (!ready())
    {
        return 0;
    }
    if (!GetFullPathNameA(path, MAXP, full, NULL))
    {
        return 0;
    }
    if (!msg_file_build(&A.doc.file, 0, &out, err))
    {
        status_msg("Not written: %s", err);
        out_printf("%s", err);
        view_show_tab(TAB_OUTPUT);
        return 0;
    }
    ok = write_out(full, out.p, out.n);
    if (ok)
    {
        snprintf(A.doc.save_path, MAXP, "%s", full);
        for (t = 0; t < f->ntab; t++)
        {
            for (s = 0; s < f->tab[t].nseg; s++)
            {
                free(A.doc.seg[t][s].saved);
                A.doc.seg[t][s].saved = dup(A.doc.seg[t][s].draft);
            }
        }
        out_printf("Saved %s: size %ld -> %d, sum 0x%02X -> 0x%02X, sectors %ld -> %d. FILE_LOC.H is not changed.", full,
                   f->n, out.n, msg_checksum8(f->data, f->n), msg_checksum8(out.p, out.n), (f->n + 2047) / 2048,
                   (out.n + 2047) / 2048);
    }
    msg_buf_free(&out);
    ui_refresh();
    return ok;
}

int doc_save_as(void)
{
    char path[MAXP];
    if (!ready() || !dlg_pick(1, L"All files\0*.*\0", path_name(A.doc.file.path), path))
    {
        return 0;
    }
    return doc_save(path);
}

int doc_export(int id, const char* path)
{
    char chosen[MAXP];
    char name[MAXP];
    char err[MSG_ERR];
    MsgBuf out = {0};
    int ok = 0;
    const char* ext = id == ID_EXPORT_TEXT ? "txt" : id == ID_EXPORT_RAW ? "msg" : "png";
    if (!ready())
    {
        return 0;
    }
    if (!path)
    {
        snprintf(name, MAXP, "%s.%s", path_name(A.doc.file.path), ext);
        if (!dlg_pick(1, L"All files\0*.*\0", name, chosen))
        {
            return 0;
        }
        path = chosen;
    }
    if (id == ID_EXPORT_TEXT)
    {
        msg_dump(&A.doc.file, 0, &out);
    }
    else if (id == ID_EXPORT_RAW)
    {
        MsgFile raw;
        if (A.doc.file.kind == MSG_KIND_FIXED || !A.doc.file.ntab)
        {
            status_msg("Only a room table or a raw table can be exported as .msg.");
            return 0;
        }
        memset(&raw, 0, sizeof(raw));
        raw.kind = MSG_KIND_RAW;
        raw.ntab = 1;
        raw.tab[0] = A.doc.file.tab[A.cur_table];
        raw.tab[0].changed = 1;
        if (!msg_file_build(&raw, 1, &out, err))
        {
            status_msg("%s", err);
            return 0;
        }
    }
    else
    {
        view_preview_update();
        msg_png(A.rgb, MSG_SCREEN_W, MSG_SCREEN_H, 3, &out);
    }
    ok = write_out(path, out.p, out.n);
    if (ok)
    {
        out_printf("Exported %s (%d bytes)", path, out.n);
    }
    msg_buf_free(&out);
    return ok;
}

/* applies the text file at path to the document */
static int import_file(const char* path)
{
    MsgFile f;
    MsgBuf warn = {0};
    unsigned char* text;
    long n;
    char err[MSG_ERR];
    int changed = 0;
    int count = 0;
    int t;
    int s;
    if (!A.doc.loaded)
    {
        return 0;
    }
    if (!msg_read_file(path, &text, &n, err))
    {
        out_printf("%s", err);
        return 0;
    }
    if (!msg_file_load(&f, A.doc.file.path, err))
    {
        out_printf("%s", err);
        free(text);
        return 0;
    }
    if (!msg_apply(&f, (const char*)text, 0, &warn, &changed, err))
    {
        out_printf("Import failed: %s", err);
        status_msg("Import failed: %s", err);
        view_show_tab(TAB_OUTPUT);
        free(text);
        msg_buf_free(&warn);
        msg_file_free(&f);
        return 0;
    }
    for (t = 0; t < f.ntab && t < A.doc.orig.ntab; t++)
    {
        for (s = 0; s < f.tab[t].nseg && s < A.doc.orig.tab[t].nseg; s++)
        {
            const MsgSeg* a = &f.tab[t].seg[s];
            const MsgSeg* o = &A.doc.orig.tab[t].seg[s];
            const MsgSeg* now = &A.doc.file.tab[t].seg[s];
            /* compared with the current edits; a draft with an error has no bytes of its own */
            if (a->named && (A.doc.seg[t][s].err[0] || a->body != now->body || memcmp(a->p, now->p, (size_t)a->body)))
            {
                MsgBuf b = {0};
                msg_decode(a->p, a->body, f.stage, msg_entry_lang(&f.tab[t], first_entry(&f.tab[t], s)), 1, &b);
                doc_set_text(t, s, b.p ? (const char*)b.p : "", 2);
                msg_buf_free(&b);
                count++;
            }
            if (a->n - a->body != o->n - o->body || memcmp(a->p + a->body, o->p + o->body, (size_t)(o->n - o->body)))
            {
                out_printf("[%s %d tail]: the editor keeps the bytes after a terminator; the change was not imported.",
                           f.tab[t].name, first_entry(&f.tab[t], s));
            }
        }
    }
    out_printf("Imported %s: %d message(s) changed.", path, count);
    status_msg("Imported %s: %d message(s) changed.", path_name(path), count);
    view_reload();
    free(text);
    msg_buf_free(&warn);
    msg_file_free(&f);
    return 1;
}

static void import_confirmed(void)
{
    import_file(g_import_path);
}

int doc_import(const char* path)
{
    unsigned char* text;
    long n;
    char err[MSG_ERR];
    char from[MAXP];
    char ask[MAXP * 2 + 100];
    int other;
    if (!A.doc.loaded)
    {
        return 0;
    }
    if (!msg_read_file(path, &text, &n, err))
    {
        out_printf("%s", err);
        return 0;
    }
    other = msg_text_source((const char*)text, from, sizeof(from)) && _stricmp(from, path_name(A.doc.file.path));
    free(text);
    if (!other)
    {
        return import_file(path);
    }
    snprintf(g_import_path, MAXP, "%s", path);
    snprintf(ask, sizeof(ask), "This text was exported from %s, but the open file is %s. Import it anyway?", from,
             path_name(A.doc.file.path));
    out_printf("%s was exported from %s, not %s.", path, from, path_name(A.doc.file.path));
    dlg_confirm(ask, import_confirmed);
    return 1;
}

/* the decoded text of a string without line breaks, as UTF-16 */
static int wide_text(const MsgTable* t, int entry, int stage, wchar_t* w, int cap)
{
    const MsgSeg* s = &t->seg[t->ent[entry]];
    MsgBuf b = {0};
    int n;
    msg_decode(s->p, s->body, stage, msg_entry_lang(t, entry), 0, &b);
    n = MultiByteToWideChar(CP_UTF8, 0, b.p ? (const char*)b.p : "", b.n, w, cap - 1);
    w[n] = 0;
    msg_buf_free(&b);
    return n;
}

static int holds(const wchar_t* text, const wchar_t* what, int match_case)
{
    return FindNLSStringEx(LOCALE_NAME_INVARIANT, FIND_FROMSTART | (match_case ? 0 : LINGUISTIC_IGNORECASE), text, -1,
                           what, -1, NULL, NULL, NULL, 0) >= 0;
}

int doc_find(int dir)
{
    wchar_t what[256];
    wchar_t text[8192];
    int total = 0;
    int at = 0;
    int t;
    int i;
    if (!A.doc.loaded || !A.find_text[0])
    {
        return 0;
    }
    u8w(A.find_text, what, 256);
    for (t = 0; t < A.doc.file.ntab; t++)
    {
        if (t < A.cur_table)
        {
            at += A.doc.file.tab[t].nent;
        }
        total += A.doc.file.tab[t].nent;
    }
    at += A.cur_entry;
    for (i = 1; i <= total; i++)
    {
        int k = ((at + dir * i) % total + total) % total;
        for (t = 0; k >= A.doc.file.tab[t].nent; t++)
        {
            k -= A.doc.file.tab[t].nent;
        }
        wide_text(&A.doc.file.tab[t], k, A.doc.file.stage, text, 8192);
        if (holds(text, what, A.find_case))
        {
            view_select(t, k);
            status_msg("Found \"%s\" in [%s %d]", A.find_text, A.doc.file.tab[t].name, k);
            return 1;
        }
    }
    status_msg("\"%s\" is not in this file", A.find_text);
    return 0;
}

static void find_in_file(const char* path, const wchar_t* what, int match_case)
{
    MsgFile f;
    char err[MSG_ERR];
    wchar_t text[8192];
    int t;
    int e;
    if (!msg_file_load(&f, path, err))
    {
        out_printf("%s: %s", path, err);
        return;
    }
    for (t = 0; t < f.ntab; t++)
    {
        for (e = 0; e < f.tab[t].nent; e++)
        {
            wide_text(&f.tab[t], e, f.stage, text, 8192);
            if (first_entry(&f.tab[t], f.tab[t].ent[e]) == e && holds(text, what, match_case))
            {
                Result* r;
                if (A.nres == A.res_cap)
                {
                    A.res_cap = A.res_cap * 2 + 64;
                    A.res = (Result*)realloc(A.res, (size_t)A.res_cap * sizeof(Result));
                    if (!A.res)
                    {
                        abort();
                    }
                }
                r = &A.res[A.nres++];
                snprintf(r->path, MAXP, "%s", path);
                snprintf(r->table, sizeof(r->table), "%s", f.tab[t].name);
                r->entry = e;
            }
        }
    }
    msg_file_free(&f);
}

int doc_find_all(const char* text, int match_case)
{
    wchar_t what[256];
    HCURSOR old;
    int i;
    A.nres = 0;
    if (!text[0] || !A.S.root[0])
    {
        view_fill_results();
        return 0;
    }
    u8w(text, what, 256);
    old = SetCursor(LoadCursorW(NULL, MAKEINTRESOURCEW(32514)));
    for (i = 0; i < A.nnode; i++)
    {
        /* every file of the tree once: the table nodes of a file follow each other */
        if (!i || strcmp(A.node[i].path, A.node[i - 1].path))
        {
            find_in_file(A.node[i].path, what, match_case);
        }
    }
    SetCursor(old);
    view_fill_results();
    view_show_tab(TAB_RESULTS);
    status_msg("\"%s\": %d message(s) in the root folder", text, A.nres);
    return A.nres;
}
