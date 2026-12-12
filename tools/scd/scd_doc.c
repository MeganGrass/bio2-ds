/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_doc.c
 */

/*
    document of the editor: opening an RDT, a bare SCD or a C file, the live check, and saving.
    an RDT is saved only through scd_splice, which keeps every byte outside the SCD and moves only the
    pointers that have to move; a save is refused while the script has errors, or when the preservation
    check of scd_splice finds a byte it cannot account for
 */

#include <ctype.h>

#include "scd_gui.h"

/* ------------------------------------------------------------------------------- files */

unsigned long long file_mtime(const char* path)
{
    WIN32_FILE_ATTRIBUTE_DATA fa;
    wchar_t w[MAXP];
    u8w(path, w, MAXP);
    if (!GetFileAttributesExW(w, GetFileExInfoStandard, &fa))
    {
        return 0;
    }
    return ((unsigned long long)fa.ftLastWriteTime.dwHighDateTime << 32) | fa.ftLastWriteTime.dwLowDateTime;
}

int file_read(const char* path, unsigned char** data, long* n)
{
    wchar_t w[MAXP];
    FILE* f;
    long sz;
    unsigned char* p;
    *data = NULL;
    *n = 0;
    if (!u8w_fits(path, MAXP))
    {
        return 0;
    }
    u8w(path, w, MAXP);
    f = _wfopen(w, L"rb");
    if (!f)
    {
        return 0;
    }
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0 || sz > SCD_MAX_FILE)
    {
        fclose(f);
        return 0;
    }
    p = (unsigned char*)malloc((size_t)sz + 1);
    if (!p || (sz && fread(p, 1, (size_t)sz, f) != (size_t)sz))
    {
        free(p);
        fclose(f);
        return 0;
    }
    p[sz] = 0;
    fclose(f);
    *data = p;
    *n = sz;
    return 1;
}

/* the Windows error of the last file_write_atomic that failed, for the message of the caller */
static DWORD g_write_err;

int file_write_atomic(const char* path, const void* data, long n)
{
    wchar_t w[MAXP];
    wchar_t tmp[MAXP + 8];
    HANDLE h;
    DWORD got = 0;
    BOOL ok;
    if (!u8w_fits(path, MAXP))
    {
        g_write_err = ERROR_FILENAME_EXCED_RANGE;
        return 0;
    }
    u8w(path, w, MAXP);
    swprintf(tmp, MAXP + 8, L"%ls.tmp", w);
    h = CreateFileW(tmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
    {
        g_write_err = GetLastError();
        return 0;
    }
    ok = n == 0 || WriteFile(h, data, (DWORD)n, &got, NULL);
    if (ok && n && got != (DWORD)n)
    {
        ok = FALSE;
        SetLastError(ERROR_DISK_FULL);
    }
    if (ok)
    {
        ok = FlushFileBuffers(h);
    }
    if (!ok)
    {
        g_write_err = GetLastError();
    }
    CloseHandle(h);
    if (!ok)
    {
        DeleteFileW(tmp);
        return 0;
    }
    if (!MoveFileExW(tmp, w, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        g_write_err = GetLastError();
        DeleteFileW(tmp);
        return 0;
    }
    return 1;
}

static void write_failed(const char* path)
{
    wchar_t sys[300] = L"";
    char sys8[600] = "";
    char msg[MAXP + 700];
    DWORD n = FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, g_write_err, 0, sys, 300, NULL);
    while (n && (sys[n - 1] == L'\r' || sys[n - 1] == L'\n' || sys[n - 1] == L' '))
    {
        sys[--n] = 0;
    }
    if (n)
    {
        WideCharToMultiByte(CP_UTF8, 0, sys, -1, sys8, (int)sizeof(sys8), NULL, NULL);
    }
    snprintf(msg, sizeof(msg), "Cannot write %s%s%s", path, sys8[0] ? ": " : ".", sys8);
    ui_msg(msg, "scd", MB_OK | MB_ICONERROR);
}

const char* ui_ext(const char* path)
{
    const char* p = strrchr(path, '.');
    const char* s = path_name(path);
    return p && p > s ? p : "";
}

int ui_stricmp_ext(const char* path, const char* ext)
{
    return _stricmp(ui_ext(path), ext);
}

/* ------------------------------------------------------------------------------ document */

static void free_compiled(ScdCompiled* c);

void doc_clear(void)
{
    if (A.cur && A.cur != A.good)
    {
        free_compiled(A.cur);
    }
    free_compiled(A.good);
    A.cur = NULL;
    A.good = NULL;
    A.cur_ok = 0;
    free(A.doc.orig);
    memset(&A.doc, 0, sizeof(A.doc));
    memset(&A.live, 0, sizeof(A.live));
}

static void set_doc_text(const char* text, int len)
{
    ed_set_utf8(text, len);
    A.gen_edit++;
}

static int strip_cr(char* p, int n)
{
    int i;
    int o = 0;
    for (i = 0; i < n; i++)
    {
        if (p[i] == '\r' && i + 1 < n && p[i + 1] == '\n')
        {
            continue;
        }
        p[o++] = p[i];
    }
    return o;
}

/*
    finds floc_match_region of a room, searching the header directory and then the include directories

    path     the room file
    d        bytes of the room
    n        size of the room
    returns  the region, 0 when none
 */
static int match_region(const char* path, const unsigned char* d, long n)
{
    unsigned sum = (unsigned)scd_checksum8(d, n);
    int region = floc_match_region(A.S.defdir[0] ? A.S.defdir : A.default_def, path, (unsigned)n, sum);
    int i;
    for (i = 0; !region && i < A.S.n_inc; i++)
    {
        region = floc_match_region(A.S.inc[i], path, (unsigned)n, sum);
    }
    return region;
}

static const char kTemplate[] =
    "/*\n"
    " * New room script\n"
    " */\n"
    "\n"
    "#include \"SCD_DEF.H\"\n"
    "#include \"SCD_OP.H\"\n"
    "\n"
    "void sce_init(void);\n"
    "void sce_event_00(void);\n"
    "void sce_event_01(void);\n"
    "\n"
    "void sce_init(void)\n"
    "{\n"
    "    Evt_end();\n"
    "}\n"
    "\n"
    "void sce_event_00(void)\n"
    "{\n"
    "    Evt_end();\n"
    "}\n"
    "\n"
    "void sce_event_01(void)\n"
    "{\n"
    "    Evt_end();\n"
    "}\n";

int doc_new(void)
{
    if (!doc_confirm_discard())
    {
        return 0;
    }
    doc_clear();
    A.doc.kind = DOC_NEW;
    A.doc.rt_ok = 1;
    set_doc_text(kTemplate, (int)sizeof(kTemplate) - 1);
    check_now();
    doc_update_title();
    out_printf("New document");
    return 1;
}

static int load_rdt(const char* path, int as_scd)
{
    unsigned char* d;
    long n;
    ScdContainer cont;
    ScdDiagList dg;
    ScdBuf text;
    ScdDecompInfo di;
    char dir[MAXP];
    int r;
    int i;
    memset(&dg, 0, sizeof(dg));
    if (!file_read(path, &d, &n))
    {
        char m[MAXP + 64];
        snprintf(m, sizeof(m), "Cannot read %s", path);
        ui_msg(m, "scd", MB_OK | MB_ICONERROR);
        return 0;
    }
    r = scd_probe(d, n, &cont, &dg);
    if (r != 0 || !cont.valid || (cont.is_rdt != !as_scd))
    {
        char m[MAXP + 96];
        snprintf(m, sizeof(m), "%s is not %s", path, as_scd ? "a bare SCD file" : "an RDT file");
        ui_msg(m, "scd", MB_OK | MB_ICONERROR);
        scd_diag_free(&dg);
        free(d);
        return 0;
    }
    scd_diag_free(&dg);
    path_dir(path, dir, sizeof(dir));
    memset(&dg, 0, sizeof(dg));
    r = scd_decompile(d, n, path_name(path), dir, &text, &di, &dg);
    if (r != 0)
    {
        char m[MAXP + 96];
        snprintf(m, sizeof(m), "Cannot decompile %s", path);
        ui_msg(m, "scd", MB_OK | MB_ICONERROR);
        scd_diag_free(&dg);
        scd_buf_free(&text);
        free(d);
        return 0;
    }
    scd_diag_free(&dg);
    doc_clear();
    A.doc.kind = as_scd ? DOC_SCD : DOC_RDT;
    snprintf(A.doc.path, sizeof(A.doc.path), "%s", path);
    A.doc.orig = d;
    A.doc.orig_n = n;
    A.doc.orig_mtime = file_mtime(path);
    A.doc.cont = cont;
    if (!as_scd)
    {
        snprintf(A.doc.origin, sizeof(A.doc.origin), "%s", path);
        A.doc.floc_match = match_region(path, d, n);
    }
    set_doc_text((const char*)text.p, text.n);
    scd_buf_free(&text);
    check_now();
    A.doc.rt_ok = A.live.identical;
    out_printf("Opened %s: %ld bytes, init %d + event %d scripts, %d raw", path_name(path), n, di.n_init, di.n_event, di.raw);
    out_printf("  from a shell: scd -d \"%s\" <out.c>", path);
    for (i = 0; i < di.n_raw_names && i < 64; i++)
    {
        out_printf("  raw script: %s", di.raw_names[i]);
    }
    if (!A.doc.rt_ok)
    {
        out_printf("warning: the decompiled text does not reproduce the original; saving will change bytes outside your edits");
    }
    else
    {
        out_printf("round trip: the decompiled text recompiles to the original %s", as_scd ? "SCD" : "RDT");
    }
    return 1;
}

static int load_text(const char* path)
{
    unsigned char* d;
    long n;
    char* u;
    int len = 0;
    if (!file_read(path, &d, &n))
    {
        char m[MAXP + 64];
        snprintf(m, sizeof(m), "Cannot read %s", path);
        ui_msg(m, "scd", MB_OK | MB_ICONERROR);
        return 0;
    }
    if (n >= 3 && d[0] == 0xEF && d[1] == 0xBB && d[2] == 0xBF)
    {
        memmove(d, d + 3, (size_t)n - 3 + 1);
        n -= 3;
    }
    if (n > 0 && memchr(d, 0, (size_t)n))
    {
        char m[MAXP + 96];
        snprintf(m, sizeof(m), "%s contains NUL bytes and is not a text file", path);
        ui_msg(m, "scd", MB_OK | MB_ICONERROR);
        free(d);
        return 0;
    }
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char*)d, (int)n, NULL, 0) > 0 || n == 0)
    {
        u = (char*)d;
        len = (int)n;
    }
    else
    {
        int wn = MultiByteToWideChar(CP_ACP, 0, (const char*)d, (int)n, NULL, 0);
        wchar_t* w = (wchar_t*)malloc((size_t)(wn + 1) * sizeof(wchar_t));
        u = NULL;
        if (w)
        {
            MultiByteToWideChar(CP_ACP, 0, (const char*)d, (int)n, w, wn);
            u = w_to_u8(w, wn, &len);
        }
        free(w);
        free(d);
        d = (unsigned char*)u;
        if (!u)
        {
            ui_msg("Out of memory.", "scd", MB_OK | MB_ICONERROR);
            return 0;
        }
    }
    doc_clear();
    A.doc.kind = DOC_C;
    A.doc.plain = ui_stricmp_ext(path, ".c") != 0;
    snprintf(A.doc.path, sizeof(A.doc.path), "%s", path);
    A.doc.rt_ok = 1;
    {
        int i;
        for (i = 0; i < len; i++)
        {
            if (u[i] == '\n')
            {
                A.doc.eol_crlf = i > 0 && u[i - 1] == '\r';
                break;
            }
        }
    }
    len = strip_cr(u, len);
    set_doc_text(u, len);
    free(d);
    check_now();
    out_printf("Opened %s", path_name(path));
    return 1;
}

int doc_open(const char* path)
{
    int ok = 0;
    if (strlen(path) >= MAXP || !u8w_fits(path, MAXP))
    {
        ui_msg("The path is too long: scd handles paths of up to 1039 characters.", "scd", MB_OK | MB_ICONERROR);
        return 0;
    }
    if (!doc_confirm_discard())
    {
        return 0;
    }
    if (!ui_stricmp_ext(path, ".rdt"))
    {
        ok = load_rdt(path, 0);
    }
    else if (!ui_stricmp_ext(path, ".scd"))
    {
        ok = load_rdt(path, 1);
    }
    else if (!ui_stricmp_ext(path, ".c") || !ui_stricmp_ext(path, ".h") || !ui_stricmp_ext(path, ".txt"))
    {
        ok = load_text(path);
    }
    else
    {
        char m[MAXP + 96];
        snprintf(m, sizeof(m), "%s: only .rdt, .scd and .c files can be opened", path);
        ui_msg(m, "scd", MB_OK | MB_ICONERROR);
    }
    if (ok)
    {
        recent_add(path);
        path_dir(path, A.S.last_open_dir, sizeof(A.S.last_open_dir));
    }
    doc_update_title();
    status_refresh();
    return ok;
}

void doc_revert(void)
{
    char path[MAXP];
    if (!A.doc.path[0])
    {
        return;
    }
    if (get_dirty())
    {
        if (ui_msg("Discard the changes and reload the file?", "Revert", MB_YESNO | MB_ICONQUESTION) != IDYES)
        {
            return;
        }
    }
    snprintf(path, sizeof(path), "%s", A.doc.path);
    ed_set_modify(0);
    doc_open(path);
}

int doc_confirm_discard(void)
{
    char m[MAXP + 96];
    int r;
    if (!get_dirty())
    {
        return 1;
    }
    snprintf(m, sizeof(m), "Save changes to %s?", A.doc.path[0] ? path_name(A.doc.path) : "Untitled");
    r = ui_msg(m, "scd", MB_YESNOCANCEL | MB_ICONQUESTION);
    if (r == IDCANCEL)
    {
        return 0;
    }
    if (r == IDYES)
    {
        return doc_save();
    }
    return 1;
}

/* ---------------------------------------------------------------------------------- check */

static int bytes_equal(const unsigned char* a, long an, const unsigned char* b, long bn)
{
    return an == bn && (an == 0 || !memcmp(a, b, (size_t)an));
}

static void free_compiled(ScdCompiled* c)
{
    if (c)
    {
        scd_compiled_free(c);
        free(c);
    }
}

/* ------------------------------------------------------------------------------- lints */

/*
    the editor shows the diagnostics of the core plus two lints written here:
    L1  a script does not end with Evt_end, Evt_chain, Goto or Return, so execution would run on into
        the next script's bytes
    L2  an event operand names a script (sce_event_NN, sce_init_NN) that is not defined
 */

static void diag_push(const ScdDiag* d)
{
    if (A.diags.n >= A.diags.cap)
    {
        int nc = A.diags.cap ? A.diags.cap * 2 : 16;
        ScdDiag* nv = (ScdDiag*)realloc(A.diags.v, (size_t)nc * sizeof(ScdDiag));
        if (!nv)
        {
            return;
        }
        A.diags.v = nv;
        A.diags.cap = nc;
    }
    A.diags.v[A.diags.n++] = *d;
}

static void diags_from_core(const ScdCompiled* c)
{
    int i;
    free(A.diags.v);
    memset(&A.diags, 0, sizeof(A.diags));
    if (!c)
    {
        return;
    }
    for (i = 0; i < c->diags.n; i++)
    {
        diag_push(&c->diags.v[i]);
    }
}

static void lint_events(const char* label)
{
    int n;
    const wchar_t* t = ed_text(&n);
    int i = 0;
    while (i < n)
    {
        if (ed_cls_at(i) == C_SCRIPT)
        {
            int j = i;
            int line;
            int ls;
            while (j < n && ed_cls_at(j) == C_SCRIPT)
            {
                j++;
            }
            line = ed_line_of(i);
            ls = ed_line_start(line);
            if (wcsncmp(t + ls, L"void ", 5) != 0 && j - i < 48)
            {
                char nm[64];
                int k;
                for (k = i; k < j; k++)
                {
                    nm[k - i] = (char)t[k];
                }
                nm[j - i] = 0;
                if (!pn_outline_find(nm, NULL))
                {
                    ScdDiag d;
                    memset(&d, 0, sizeof(d));
                    d.sev = SCD_SEV_WARNING;
                    d.line = line + 1;
                    d.col = i - ls + 1;
                    d.len = j - i;
                    snprintf(d.file, sizeof(d.file), "%s", label);
                    snprintf(d.msg, sizeof(d.msg), "script '%s' is not defined in this file", nm);
                    diag_push(&d);
                }
            }
            i = j;
        }
        else
        {
            i++;
        }
    }
}

static int is_terminator(const char* text)
{
    static const char* const ok[] = {"Evt_end", "Evt_chain", "Goto", "Return", "return", "goto"};
    size_t k;
    for (k = 0; k < sizeof(ok) / sizeof(ok[0]); k++)
    {
        size_t l = strlen(ok[k]);
        if (!strncmp(text, ok[k], l) && !isalnum((unsigned char)text[l]) && text[l] != '_')
        {
            return 1;
        }
    }
    return 0;
}

static void lint_script_ends(const ScdCompiled* c, const char* label)
{
    int ni = 0;
    int ne = 0;
    int i;
    for (i = 0; i < c->n_scripts; i++)
    {
        if (c->scripts[i].blk == 0)
        {
            ni++;
        }
        else
        {
            ne++;
        }
    }
    for (i = 0; i < c->n_scripts; i++)
    {
        const ScdScriptInfo* s = &c->scripts[i];
        ScdInsn* ins = NULL;
        int cnt = 0;
        if (s->len <= 0)
        {
            continue;
        }
        if (scd_disasm(c->blk[s->blk].p + s->off, s->len, s->blk, ni, ne, &ins, &cnt) == 0 && ins && cnt > 0)
        {
            const char* last = ins[cnt - 1].text;
            if (!is_terminator(last))
            {
                ScdDiag d;
                memset(&d, 0, sizeof(d));
                d.sev = SCD_SEV_WARNING;
                d.line = s->line_last;
                snprintf(d.file, sizeof(d.file), "%s", label);
                snprintf(d.msg, sizeof(d.msg), "script '%s' does not end with Evt_end, Evt_chain, Goto or Return (it ends with %.60s)", s->name, last);
                diag_push(&d);
            }
        }
        scd_free_mem(ins);
    }
}

void check_now(void)
{
    char* text;
    int len;
    ScdCompiled* c;
    unsigned gen = A.gen_edit;
    char label[MAXP];
    if (!A.edit)
    {
        return;
    }
    KillTimer(A.hwnd, TM_CHECK);
    text = ed_get_utf8(&len);
    if (!text)
    {
        return;
    }
    c = (ScdCompiled*)calloc(1, sizeof(ScdCompiled));
    if (!c)
    {
        free(text);
        return;
    }
    snprintf(label, sizeof(label), "%s", A.doc.path[0] ? A.doc.path : "<untitled>");
    A.checking = 1;
    if (A.doc.plain)
    {
        memset(c, 0, sizeof(*c));
        c->ok = 1;
    }
    else
    {
        int r = scd_compile(text, len, label, c);
        if (r == SCD_E_FATAL)
        {
            ScdDiag* d;
            if (!c->diags.v)
            {
                c->diags.v = (ScdDiag*)calloc(1, sizeof(ScdDiag));
                c->diags.cap = 1;
            }
            if (c->diags.v)
            {
                d = &c->diags.v[c->diags.n++];
                d->sev = SCD_SEV_ERROR;
                snprintf(d->file, sizeof(d->file), "%s", label);
                snprintf(d->msg, sizeof(d->msg), "internal error: %s", scd_last_fatal());
            }
            c->ok = 0;
        }
    }
    free(text);
    A.checking = 0;
    if (A.cur && A.cur != A.good)
    {
        free_compiled(A.cur);
    }
    A.cur = c;
    A.cur_ok = c->ok;
    if (c->ok && !A.doc.plain)
    {
        if (A.good)
        {
            free_compiled(A.good);
        }
        A.good = c;
    }
    A.gen_checked = gen;
    /* the product of the script: a splice dry run for a room, the blocks for a bare SCD */
    memset(&A.live, 0, sizeof(A.live));
    if (c->ok && !A.doc.plain)
    {
        if (A.doc.kind == DOC_RDT && c->blk[0].n > 0 && c->blk[1].n > 0)
        {
            ScdBuf out;
            ScdDiagList dg;
            memset(&dg, 0, sizeof(dg));
            memset(&out, 0, sizeof(out));
            if (scd_splice(A.doc.orig, A.doc.orig_n, &c->blk[0], &c->blk[1], &out, &A.live.info, &dg) == 0)
            {
                A.live.valid = 1;
                A.live.identical = bytes_equal(out.p, out.n, A.doc.orig, A.doc.orig_n);
                if (A.live.info.preserved)
                {
                    FlocEnt fe;
                    char dn[16];
                    int assumed = 0;
                    FlocWhere wh;
                    int found;
                    wh.path = A.doc.path;
                    wh.origin = A.doc.origin;
                    wh.region = A.S.region;
                    wh.disc = A.S.disc;
                    wh.match = A.doc.floc_match;
                    found = floc_lookup(A.S.defdir[0] ? A.S.defdir : A.default_def, &wh, &fe, dn, sizeof(dn), &assumed);
                    int ik;
                    for (ik = 0; !found && ik < A.S.n_inc; ik++)
                    {
                        found = floc_lookup(A.S.inc[ik], &wh, &fe, dn, sizeof(dn), &assumed);
                    }
                    if (found)
                    {
                        A.live.floc_found = 1;
                        A.live.floc_assumed = assumed;
                        A.live.floc_size = fe.size;
                        A.live.floc_sector = fe.sector;
                        A.live.floc_high = fe.high;
                        A.live.floc_sum = fe.sum;
                        snprintf(A.live.floc_name, sizeof(A.live.floc_name), "%s", fe.name);
                        snprintf(A.live.floc_disc, sizeof(A.live.floc_disc), "%s", dn);
                    }
                }
            }
            scd_buf_free(&out);
            scd_diag_free(&dg);
        }
        else if (A.doc.kind == DOC_SCD)
        {
            long total = (long)c->blk[0].n + c->blk[1].n;
            unsigned char* both = (unsigned char*)malloc((size_t)total + 1);
            if (both)
            {
                memcpy(both, c->blk[0].p, (size_t)c->blk[0].n);
                memcpy(both + c->blk[0].n, c->blk[1].p, (size_t)c->blk[1].n);
                A.live.valid = 1;
                A.live.identical = bytes_equal(both, total, A.doc.orig, A.doc.orig_n);
                free(both);
            }
        }
    }
    diags_from_core(c);
    pn_outline_scan();
    if (c->ok && !A.doc.plain)
    {
        lint_events(label);
        lint_script_ends(c, label);
    }
    pn_check_done();
    ed_set_marks();
    status_refresh();
    InvalidateRect(A.caption, NULL, FALSE);
    if (A.gutter)
    {
        InvalidateRect(A.gutter, NULL, FALSE);
    }
}

void check_schedule(void)
{
    if (A.closing)
    {
        return;
    }
    if (A.S.livecheck)
    {
        SetTimer(A.hwnd, TM_CHECK, (UINT)(A.S.debounce > 20 ? A.S.debounce : 20), NULL);
        status_set(2, "Checking...");
    }
}

/* ----------------------------------------------------------------------------------- save */

static void select_first_error(void)
{
    pn_show_bottom(0);
    pn_next_problem(1);
}

/*
    compiles the text now; when it does not compile, selects the first error

    returns  1 when the script may be saved, 0 otherwise
 */
static int compile_for_save(void)
{
    check_now();
    if (!A.cur || !A.cur->ok)
    {
        int ne = A.cur ? scd_diag_count(&A.diags, SCD_SEV_ERROR) : 0;
        char m[96];
        snprintf(m, sizeof(m), "Cannot save: the script has %d error%s.", ne, ne == 1 ? "" : "s");
        select_first_error();
        ui_msg(m, "scd", MB_OK | MB_ICONWARNING);
        return 0;
    }
    {
        int nw = scd_diag_count(&A.diags, SCD_SEV_WARNING);
        if (nw > 0)
        {
            char m[700];
            int i;
            const char* first = "";
            for (i = 0; i < A.diags.n; i++)
            {
                if (A.diags.v[i].sev == SCD_SEV_WARNING)
                {
                    first = A.diags.v[i].msg;
                    break;
                }
            }
            snprintf(m, sizeof(m), "The script compiles with %d warning%s (%s). Save anyway?", nw, nw == 1 ? "" : "s", first);
            if (ui_msg(m, "scd", MB_YESNO | MB_ICONWARNING) != IDYES)
            {
                return 0;
            }
        }
    }
    return 1;
}

/*
    copies a file to <path>.bak unless that exists

    path     file to copy
    returns  1 when this call made the copy
 */
static int make_backup(const char* path)
{
    wchar_t w[MAXP];
    wchar_t b[MAXP + 8];
    u8w(path, w, MAXP);
    swprintf(b, MAXP + 8, L"%ls.bak", w);
    if (GetFileAttributesW(w) != INVALID_FILE_ATTRIBUTES && GetFileAttributesW(b) == INVALID_FILE_ATTRIBUTES)
    {
        return CopyFileW(w, b, TRUE) != 0;
    }
    return 0;
}

/*
    removes the .bak made for a save that failed and left the file as it was

    path  the file that was to be saved
 */
static void drop_backup(const char* path)
{
    wchar_t w[MAXP];
    wchar_t b[MAXP + 8];
    u8w(path, w, MAXP);
    swprintf(b, MAXP + 8, L"%ls.bak", w);
    SetFileAttributesW(b, FILE_ATTRIBUTE_NORMAL);
    DeleteFileW(b);
}

static void splice_report(const ScdSpliceInfo* si, const char* name)
{
    char line[400];
    int i;
    scd_format_floc(name, si, line, sizeof(line));
    out_printf("%s", line);
    out_printf("  SCD %ld -> %ld bytes (init %ld + event %ld), RDT delta %+ld, sum %02X -> %02X, sectors %ld -> %ld",
               si->old_scd, si->new_scd, si->new_init, si->new_event, si->delta, si->old_sum, si->new_sum, si->old_sectors,
               si->new_sectors);
    for (i = 0; i < si->n_slot; i++)
    {
        out_printf("  header slot %d (%s): 0x%X -> 0x%X", si->slot[i].index, si->slot[i].name, si->slot[i].old_v, si->slot[i].new_v);
    }
    if (si->n_omodel)
    {
        out_printf("  %d Omodel table pointer%s moved", si->n_omodel, si->n_omodel == 1 ? "" : "s");
    }
    out_printf("  non-SCD bytes changed outside pointer fix-ups: %ld, pointer failures: %d", si->nonscd_diff, si->ptr_bad);
}

static int write_text_file(const char* path, int crlf)
{
    int len;
    char* t = ed_get_utf8(&len);
    int ok;
    if (!t)
    {
        return 0;
    }
    if (crlf)
    {
        int i;
        int o = 0;
        char* b = (char*)malloc((size_t)len * 2 + 1);
        if (!b)
        {
            free(t);
            return 0;
        }
        for (i = 0; i < len; i++)
        {
            if (t[i] == '\n')
            {
                b[o++] = '\r';
            }
            b[o++] = t[i];
        }
        ok = file_write_atomic(path, b, o);
        free(b);
    }
    else
    {
        ok = file_write_atomic(path, t, len);
    }
    free(t);
    return ok;
}

/*
    splices the compiled blocks into a base RDT, showing a message on failure

    base     bytes of the base RDT
    bn       size of base
    out      receives the new RDT
    info     receives the splice report
    returns  1 on success, 0 on any failure
 */
static int build_rdt(const unsigned char* base, long bn, ScdBuf* out, ScdSpliceInfo* info)
{
    ScdDiagList dg;
    int r;
    memset(&dg, 0, sizeof(dg));
    memset(out, 0, sizeof(*out));
    if (A.cur->blk[0].n == 0 || A.cur->blk[1].n == 0)
    {
        ui_msg("An RDT needs both an init script and event scripts.", "scd", MB_OK | MB_ICONWARNING);
        return 0;
    }
    r = scd_splice(base, bn, &A.cur->blk[0], &A.cur->blk[1], out, info, &dg);
    if (r != 0)
    {
        char m[512];
        snprintf(m, sizeof(m), "Cannot build the RDT: %s", dg.n ? dg.v[0].msg : "splice failed");
        ui_msg(m, "scd", MB_OK | MB_ICONERROR);
        scd_diag_free(&dg);
        scd_buf_free(out);
        return 0;
    }
    scd_diag_free(&dg);
    if (!info->preserved)
    {
        char m[512];
        snprintf(m, sizeof(m), "Nothing was written: the output would change bytes outside the script (%s).", info->note);
        ui_msg(m, "scd", MB_OK | MB_ICONERROR);
        scd_buf_free(out);
        return 0;
    }
    return 1;
}

static int base_for_save(unsigned char** base, long* bn, char* base_path, size_t cap, const char* want)
{
    unsigned char* d;
    long n;
    ScdContainer c;
    ScdDiagList dg;
    char p[MAXP];
    memset(&dg, 0, sizeof(dg));
    if (want && want[0])
    {
        snprintf(p, sizeof(p), "%s", want);
    }
    else if (A.doc.base_path[0])
    {
        snprintf(p, sizeof(p), "%s", A.doc.base_path);
    }
    else if (A.test_mode)
    {
        ui_msg("Save As RDT needs a base RDT (base=<file>).", "scd", MB_OK | MB_ICONWARNING);
        return 0;
    }
    else
    {
        OPENFILENAMEW ofn;
        wchar_t w[MAXP] = L"";
        u8w(A.S.last_base, w, MAXP);
        memset(&ofn, 0, sizeof(ofn));
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = A.hwnd;
        ofn.lpstrFilter = L"RDT files (*.rdt)\0*.rdt\0All files\0*.*\0";
        ofn.lpstrFile = w;
        ofn.nMaxFile = MAXP;
        ofn.lpstrTitle = L"Choose the base RDT (the room to graft the script into)";
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
        if (!GetOpenFileNameW(&ofn))
        {
            return 0;
        }
        wu8(w, p, sizeof(p));
    }
    if (!file_read(p, &d, &n))
    {
        ui_msg("Cannot read the base RDT.", "scd", MB_OK | MB_ICONERROR);
        return 0;
    }
    if (scd_probe(d, n, &c, &dg) != 0 || !c.valid || !c.is_rdt)
    {
        ui_msg("The base file is not an RDT.", "scd", MB_OK | MB_ICONERROR);
        scd_diag_free(&dg);
        free(d);
        return 0;
    }
    scd_diag_free(&dg);
    *base = d;
    *bn = n;
    snprintf(base_path, cap, "%s", p);
    snprintf(A.S.last_base, sizeof(A.S.last_base), "%s", p);
    return 1;
}

static void finish_save(const char* path)
{
    snprintf(A.doc.path, sizeof(A.doc.path), "%s", path);
    ed_set_modify(0);
    recent_add(path);
    doc_update_title();
    status_refresh();
}

static int save_rdt_to(const char* path, const unsigned char* base, long bn, int is_current)
{
    ScdBuf out;
    ScdSpliceInfo si;
    unsigned char* keep;
    int exists;
    int made_bak = 0;
    if (!compile_for_save())
    {
        return 0;
    }
    if (is_current && A.doc.orig_mtime && file_mtime(path) != A.doc.orig_mtime && file_mtime(path) != 0)
    {
        if (ui_msg("The file changed on disk since it was opened. Overwrite it?", "scd", MB_YESNO | MB_ICONWARNING) != IDYES)
        {
            return 0;
        }
    }
    if (!build_rdt(base, bn, &out, &si))
    {
        return 0;
    }
    if (is_current && !A.doc.rt_ok && !A.doc.rt_confirmed)
    {
        if (ui_msg("The decompiled text did not reproduce the original file, so saving can change bytes outside your edits. Save anyway?",
                   "scd", MB_YESNO | MB_ICONWARNING) != IDYES)
        {
            scd_buf_free(&out);
            return 0;
        }
        A.doc.rt_confirmed = 1;
    }
    exists = file_mtime(path) != 0;
    if (exists && A.S.backup)
    {
        made_bak = make_backup(path);
    }
    if (!file_write_atomic(path, out.p, out.n))
    {
        if (made_bak)
        {
            drop_backup(path);
        }
        write_failed(path);
        scd_buf_free(&out);
        return 0;
    }
    keep = (unsigned char*)malloc((size_t)out.n + 1);
    if (!keep)
    {
        scd_buf_free(&out);
        return 0;
    }
    memcpy(keep, out.p, (size_t)out.n);
    free(A.doc.orig);
    A.doc.orig = keep;
    A.doc.orig_n = out.n;
    A.doc.orig_mtime = file_mtime(path);
    A.doc.kind = DOC_RDT;
    scd_probe(keep, out.n, &A.doc.cont, NULL);
    A.doc.rt_ok = 1;
    scd_buf_free(&out);
    if (A.S.sidecar)
    {
        char cp[MAXP + 4];
        snprintf(cp, sizeof(cp), "%s.c", path);
        write_text_file(cp, 0);
    }
    finish_save(path);
    check_now();
    out_printf("Saved %s", path);
    splice_report(&si, path_name(path));
    out_printf("  from a shell: scd -c <script.c> <base.rdt> \"%s\"   (File > Export > C source writes the script)", path);
    show_floc_report(0);
    return 1;
}

static int save_scd_to(const char* path)
{
    unsigned char* both;
    long total;
    int made_bak = 0;
    if (!compile_for_save())
    {
        return 0;
    }
    total = (long)A.cur->blk[0].n + A.cur->blk[1].n;
    both = (unsigned char*)malloc((size_t)total + 1);
    if (!both)
    {
        return 0;
    }
    memcpy(both, A.cur->blk[0].p, (size_t)A.cur->blk[0].n);
    memcpy(both + A.cur->blk[0].n, A.cur->blk[1].p, (size_t)A.cur->blk[1].n);
    if (A.doc.kind != DOC_SCD && A.doc.kind != DOC_RDT && A.cur->blk[1].n == 0)
    {
        free(both);
        ui_msg("The script has no event scripts.", "scd", MB_OK | MB_ICONWARNING);
        return 0;
    }
    if (A.S.backup && file_mtime(path) != 0)
    {
        made_bak = make_backup(path);
    }
    if (!file_write_atomic(path, both, total))
    {
        free(both);
        if (made_bak)
        {
            drop_backup(path);
        }
        write_failed(path);
        return 0;
    }
    free(A.doc.orig);
    A.doc.orig = both;
    A.doc.orig_n = total;
    A.doc.orig_mtime = file_mtime(path);
    A.doc.kind = DOC_SCD;
    scd_probe(both, total, &A.doc.cont, NULL);
    A.doc.rt_ok = 1;
    finish_save(path);
    check_now();
    out_printf("Saved bare SCD %s: %ld bytes (init %d + event %d)", path, total, A.cur->blk[0].n, A.cur->blk[1].n);
    return 1;
}

static int save_c_to(const char* path)
{
    int made_bak = 0;
    if (A.S.backup && file_mtime(path) != 0 && A.doc.kind == DOC_C)
    {
        made_bak = make_backup(path);
    }
    if (!write_text_file(path, A.doc.eol_crlf))
    {
        if (made_bak)
        {
            drop_backup(path);
        }
        write_failed(path);
        return 0;
    }
    if (A.doc.kind != DOC_C)
    {
        free(A.doc.orig);
        A.doc.orig = NULL;
        A.doc.orig_n = 0;
        A.doc.kind = DOC_C;
    }
    finish_save(path);
    out_printf("Saved %s", path);
    return 1;
}

static int choose_save_path(char* path, size_t cap, const char* filter_kind)
{
    OPENFILENAMEW ofn;
    wchar_t w[MAXP] = L"";
    static const wchar_t kAll[] = L"Room script (*.rdt)\0*.rdt\0Bare SCD (*.scd)\0*.scd\0C source (*.c)\0*.c\0All files\0*.*\0";
    if (A.test_mode)
    {
        return 0;
    }
    if (A.doc.path[0])
    {
        u8w(path_name(A.doc.path), w, MAXP);
    }
    memset(&ofn, 0, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = A.hwnd;
    ofn.lpstrFilter = kAll;
    ofn.nFilterIndex = !filter_kind ? (A.doc.kind == DOC_RDT ? 1 : A.doc.kind == DOC_SCD ? 2 : 3)
                       : !strcmp(filter_kind, "rdt") ? 1 : !strcmp(filter_kind, "scd") ? 2 : 3;
    ofn.lpstrFile = w;
    ofn.nMaxFile = MAXP;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    {
        wchar_t dir[MAXP];
        u8w(A.S.last_save_dir[0] ? A.S.last_save_dir : A.S.last_open_dir, dir, MAXP);
        ofn.lpstrInitialDir = dir;
        if (!GetSaveFileNameW(&ofn))
        {
            return 0;
        }
    }
    if (!wcsrchr(w, L'.') || wcsrchr(w, L'.') < wcsrchr(w, L'\\'))
    {
        const wchar_t* ext = ofn.nFilterIndex == 1 ? L".rdt" : ofn.nFilterIndex == 2 ? L".scd" : L".c";
        if (wcslen(w) + wcslen(ext) + 1 > MAXP)
        {
            ui_msg("The path is too long.", "scd", MB_OK | MB_ICONERROR);
            return 0;
        }
        wcscat(w, ext);
    }
    wu8(w, path, (int)cap);
    path_dir(path, A.S.last_save_dir, sizeof(A.S.last_save_dir));
    return 1;
}

int doc_save_as(const char* path, const char* kind, const char* base)
{
    char p[MAXP];
    const char* k = kind;
    int ok = 0;
    if (!path || !path[0])
    {
        if (!choose_save_path(p, sizeof(p), kind))
        {
            return 0;
        }
        path = p;
    }
    if (!k || !k[0])
    {
        k = !ui_stricmp_ext(path, ".rdt") ? "rdt" : !ui_stricmp_ext(path, ".scd") ? "scd" : "c";
    }
    if (!strcmp(k, "rdt"))
    {
        unsigned char* b;
        long bn;
        char bp[MAXP];
        if (A.doc.kind == DOC_RDT && (!base || !base[0]))
        {
            ok = save_rdt_to(path, A.doc.orig, A.doc.orig_n, !_stricmp(path, A.doc.path));
        }
        else if (base_for_save(&b, &bn, bp, sizeof(bp), base))
        {
            if (!_stricmp(bp, path) && ui_msg("This overwrites the base RDT. Continue?", "scd", MB_YESNO | MB_ICONWARNING) != IDYES)
            {
                free(b);
                return 0;
            }
            /* the base room decides the disc of the result; it is set first because saving reports the floc entry */
            char old_origin[MAXP];
            int old_match = A.doc.floc_match;
            snprintf(old_origin, sizeof(old_origin), "%s", A.doc.origin);
            snprintf(A.doc.origin, sizeof(A.doc.origin), "%s", bp);
            A.doc.floc_match = match_region(bp, b, bn);
            ok = save_rdt_to(path, b, bn, 0);
            free(b);
            if (!ok)
            {
                snprintf(A.doc.origin, sizeof(A.doc.origin), "%s", old_origin);
                A.doc.floc_match = old_match;
            }
            if (ok)
            {
                snprintf(A.doc.base_path, sizeof(A.doc.base_path), "%s", bp);
            }
        }
    }
    else if (!strcmp(k, "scd"))
    {
        ok = save_scd_to(path);
    }
    else if (!strcmp(k, "c"))
    {
        ok = save_c_to(path);
    }
    else
    {
        char m[200];
        snprintf(m, sizeof(m), "Unknown file format \"%s\": use rdt, scd or c.", k);
        ui_msg(m, "scd", MB_OK | MB_ICONERROR);
    }
    return ok;
}

int doc_save(void)
{
    if (!A.doc.path[0])
    {
        return doc_save_as(NULL, NULL, NULL);
    }
    switch (A.doc.kind)
    {
    case DOC_RDT:
        return save_rdt_to(A.doc.path, A.doc.orig, A.doc.orig_n, 1);
    case DOC_SCD:
        return save_scd_to(A.doc.path);
    default:
        return save_c_to(A.doc.path);
    }
}

int doc_export(const char* kind, const char* path)
{
    char p[MAXP];
    if (!kind)
    {
        return 0;
    }
    if (!path || !path[0])
    {
        if (A.test_mode || !choose_save_path(p, sizeof(p), !strcmp(kind, "scd") ? "scd" : "c"))
        {
            return 0;
        }
        path = p;
    }
    if (!strcmp(kind, "c") || !strcmp(kind, "hex") || !strcmp(kind, "log"))
    {
        if (!ui_stricmp_ext(path, ".rdt") || !ui_stricmp_ext(path, ".scd"))
        {
            ui_msg("A text export must not be written over an .rdt or .scd file.", "scd", MB_OK | MB_ICONWARNING);
            return 0;
        }
    }
    if (!strcmp(kind, "c"))
    {
        int ok = write_text_file(path, 0);
        out_printf(ok ? "Exported C source to %s" : "Cannot write %s", path);
        return ok;
    }
    if (!strcmp(kind, "scd"))
    {
        long total;
        unsigned char* both;
        int ok;
        if (!compile_for_save())
        {
            return 0;
        }
        total = (long)A.cur->blk[0].n + A.cur->blk[1].n;
        both = (unsigned char*)malloc((size_t)total + 1);
        if (!both)
        {
            return 0;
        }
        memcpy(both, A.cur->blk[0].p, (size_t)A.cur->blk[0].n);
        memcpy(both + A.cur->blk[0].n, A.cur->blk[1].p, (size_t)A.cur->blk[1].n);
        ok = file_write_atomic(path, both, total);
        free(both);
        out_printf(ok ? "Exported bare SCD to %s (%ld bytes)" : "Cannot write %s", path, total);
        return ok;
    }
    if (!strcmp(kind, "hex") || !strcmp(kind, "log"))
    {
        char* t = kind[0] == 'h' ? pn_hex_dump_text() : pn_output_text();
        int ok = t && file_write_atomic(path, t, (long)strlen(t));
        free(t);
        if (ok)
        {
            out_printf("Exported %s to %s", kind[0] == 'h' ? "hex dump" : "log", path);
        }
        else
        {
            out_printf("Cannot write %s", path);
        }
        return ok;
    }
    return 0;
}

/* ------------------------------------------------------------------------------- compare */

int doc_compare(void)
{
    ScdBuf out;
    ScdSpliceInfo si;
    long i;
    long first = -1;
    long ndiff = 0;
    long head_words = 0;
    if (A.doc.kind != DOC_RDT)
    {
        ui_msg("Compare needs an RDT document.", "scd", MB_OK | MB_ICONINFORMATION);
        return 0;
    }
    check_now();
    if (!A.cur || !A.cur->ok)
    {
        ui_msg("Compare needs a script without errors.", "scd", MB_OK | MB_ICONWARNING);
        return 0;
    }
    if (!build_rdt(A.doc.orig, A.doc.orig_n, &out, &si))
    {
        return 0;
    }
    out_printf("Compare: %s against the room as opened", path_name(A.doc.path));
    for (i = 0; i < A.doc.cont.pscdx && i < out.n; i += 4)
    {
        if (i + 4 <= out.n && memcmp(out.p + i, A.doc.orig + i, 4))
        {
            head_words++;
        }
    }
    out_printf("  head [0x0 .. 0x%X): %ld pointer word%s differ (header slots and Omodel table)", A.doc.cont.pscdx, head_words,
               head_words == 1 ? "" : "s");
    for (i = 0; i < si.n_slot; i++)
    {
        out_printf("    slot %d %s: 0x%X -> 0x%X", si.slot[i].index, si.slot[i].name, si.slot[i].old_v, si.slot[i].new_v);
    }
    {
        long lo = A.doc.cont.pscdx;
        long hi_old = A.doc.cont.pscdx + si.old_scd;
        long hi_new = A.doc.cont.pscdx + si.new_scd;
        long common = hi_old < hi_new ? hi_old : hi_new;
        for (i = lo; i < common; i++)
        {
            if (out.p[i] != A.doc.orig[i])
            {
                if (first < 0)
                {
                    first = i;
                }
                ndiff++;
            }
        }
        out_printf("  SCD [0x%lX .. 0x%lX) -> [0x%lX .. 0x%lX): %ld of %ld common bytes differ%s, %+ld bytes of length", lo, hi_old, lo,
                   hi_new, ndiff, common - lo, first >= 0 ? "" : " (none)", si.new_scd - si.old_scd);
        if (first >= 0)
        {
            out_printf("    first difference at file offset 0x%lX", first);
        }
    }
    out_printf("  tail: %ld bytes, %s (moved by %+ld)", A.doc.orig_n - si.old_bend,
               si.nonscd_diff == 0 ? "identical" : "DIFFERS", si.delta);
    out_printf("  RDT %ld -> %ld bytes, sum %02X -> %02X, sectors %ld -> %ld", si.old_size, si.new_size, si.old_sum, si.new_sum,
               si.old_sectors, si.new_sectors);
    scd_buf_free(&out);
    pn_show_bottom(1);
    return 1;
}

/* ----------------------------------------------------------------------------- floc report */

void format_floc_report(char* out, size_t cap)
{
    const LiveRdt* l = &A.live;
    char line[600];
    out[0] = 0;
    if (!l->valid || A.doc.kind != DOC_RDT)
    {
        snprintf(out, cap, "No room to report on: open an RDT whose script has no errors.");
        return;
    }
    if (!l->floc_found)
    {
        snprintf(out, cap,
                 "No floc entry was found for this file name (FILE_LOC.H of LEON and CLAIRE in en-us, ja-jp, it-it, de-de, fr-fr, es-es and en-gb under the header directory lists ROOMxxxx.RDT).\n"
                 "This file: size 0x%08lX, sum 0x%02X, sectors %ld.\n",
                 l->info.new_size, l->info.new_sum, l->info.new_sectors);
        return;
    }
    snprintf(line, sizeof(line),
             "floc (%s %s):  size 0x%08X  sum 0x%02X   sector 0x%02X:%04X\n"
             "this file:                  size 0x%08lX  sum 0x%02X   sectors %ld (%s)\n",
             l->floc_disc, l->floc_name, l->floc_size, l->floc_sum, l->floc_high, l->floc_sector, l->info.new_size, l->info.new_sum,
             l->info.new_sectors, l->info.new_sectors == (long)((l->floc_size + 2047) / 2048) ? "=" : "differs");
    snprintf(out, cap, "%s", line);
    if (l->floc_assumed)
    {
        strncat(out, "note: no disc executable tells the region of this room; the USA table is used (Tools > Options sets the region).\n",
                cap - strlen(out) - 1);
    }
    if ((unsigned long)l->info.new_size == l->floc_size && (unsigned)l->info.new_sum == l->floc_sum)
    {
        strncat(out, "status: SAME. The file matches its FILE_LOC.H entry.\n", cap - strlen(out) - 1);
    }
    else
    {
        snprintf(line, sizeof(line),
                 "status: DIFFERS. Cd_read uses the floc size to decide how many bytes to read and the floc sum to accept the file.\n"
                 "        Regenerate FILE_LOC.H before building the disc.\n"
                 "        { 0x%08lX, 0x%04X, 0x%02X, 0x%02X },     // %s\n",
                 l->info.new_size, l->floc_sector, l->floc_high, l->info.new_sum, l->floc_name);
        strncat(out, line, cap - strlen(out) - 1);
        if (l->info.new_sectors != (long)((l->floc_size + 2047) / 2048))
        {
            strncat(out, "        The sector count changed: later files move on the disc image.\n", cap - strlen(out) - 1);
        }
    }
}
