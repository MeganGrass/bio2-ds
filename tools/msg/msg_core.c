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
 *  tools\msg\msg_core.c
 */

/*
    Message files: loading, segmenting and rebuilding tables, the room splice and its check, and the
    guarded file writer. msg_core.h describes the model.

    Room layout: header words 0x08..0x60 are file offsets. Word 0x3C is the first message block
    (Japanese) and word 0x40 the second, which follows it directly (English, or the local text of the
    Italian, German, French, Spanish and UK English builds); both are zero in a room without messages.
    Word 0x40 is also zero in some rooms of the Japanese discs and in all rooms of the original releases,
    whose one block is in the local language. Further file offsets: the object model table (word 0x30,
    2 words for each of byte 2 models) and the last word of each of the byte 1 camera cut records of 32
    bytes at word 0x24 (the sprite data pointer).
 */

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "msg_core.h"

#define RDT_HEAD    0x64
#define RDT_MESS    0x3C
#define RDT_MESS_EN 0x40
#define RDT_OMODEL  0x30
#define RDT_RCUT    0x24
#define RDT_CUT     32
#define RDT_CUT_SP  28
#define RDT_PTRS    ((RDT_HEAD - 8) / 4 + 2 * 255 + 255)    /* header words, two for each of 255 object models, one for each of 255 cuts */

static unsigned rd32(const unsigned char* p)
{
    return p[0] | (unsigned)p[1] << 8 | (unsigned)p[2] << 16 | (unsigned)p[3] << 24;
}

static unsigned rd16(const unsigned char* p)
{
    return p[0] | (unsigned)p[1] << 8;
}

static void wr32(unsigned char* p, unsigned v)
{
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
    p[2] = (unsigned char)(v >> 16);
    p[3] = (unsigned char)(v >> 24);
}

static void wr16(unsigned char* p, unsigned v)
{
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
}

static int fail(char* err, const char* msg)
{
    if (err)
    {
        snprintf(err, MSG_ERR, "%s", msg);
    }
    return 0;
}

/* ------------------------------------------------------------------ buffers and files */

void msg_buf_put(MsgBuf* b, const void* p, int n)
{
    if (n <= 0)
    {
        return;
    }
    if (b->n + n + 1 > b->cap)
    {
        int cap = (b->n + n + 1) * 2 + 64;
        unsigned char* np = (unsigned char*)realloc(b->p, (size_t)cap);
        if (!np)
        {
            abort();
        }
        b->p = np;
        b->cap = cap;
    }
    memcpy(b->p + b->n, p, (size_t)n);
    b->n += n;
    b->p[b->n] = 0;
}

void msg_buf_byte(MsgBuf* b, int c)
{
    unsigned char u = (unsigned char)c;
    msg_buf_put(b, &u, 1);
}

void msg_buf_str(MsgBuf* b, const char* s)
{
    msg_buf_put(b, s, (int)strlen(s));
}

void msg_buf_free(MsgBuf* b)
{
    free(b->p);
    memset(b, 0, sizeof(*b));
}

int msg_read_file(const char* path, unsigned char** data, long* n, char* err)
{
    FILE* f = fopen(path, "rb");
    long sz;
    unsigned char* p;
    *data = NULL;
    *n = 0;
    if (!f)
    {
        snprintf(err, MSG_ERR, "cannot open %s", path);
        return 0;
    }
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0 || sz > MSG_MAX_FILE)
    {
        fclose(f);
        snprintf(err, MSG_ERR, "%s is too large", path);
        return 0;
    }
    p = (unsigned char*)malloc((size_t)sz + 1);
    if (!p || (sz && fread(p, 1, (size_t)sz, f) != (size_t)sz))
    {
        free(p);
        fclose(f);
        snprintf(err, MSG_ERR, "cannot read %s", path);
        return 0;
    }
    p[sz] = 0;
    fclose(f);
    *data = p;
    *n = sz;
    return 1;
}

/* ------------------------------------------------------------------ the write guard */

static int file_identity(const char* path, BY_HANDLE_FILE_INFORMATION* bi)
{
    HANDLE h = CreateFileA(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                           FILE_FLAG_BACKUP_SEMANTICS, NULL);
    BOOL ok;
    if (h == INVALID_HANDLE_VALUE)
    {
        return 0;
    }
    ok = GetFileInformationByHandle(h, bi);
    CloseHandle(h);
    return ok ? 1 : 0;
}

/* path with links resolved into out; 0 when it cannot be opened */
static int final_path(const char* path, char* out)
{
    HANDLE h = CreateFileA(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                           FILE_FLAG_BACKUP_SEMANTICS, NULL);
    DWORD n;
    if (h == INVALID_HANDLE_VALUE)
    {
        return 0;
    }
    n = GetFinalPathNameByHandleA(h, out, MSG_PATH, FILE_NAME_NORMALIZED);
    CloseHandle(h);
    return n > 0 && n < MSG_PATH;
}

/* cuts the last component of p; 0 when only the volume is left */
static int parent_of(char* p)
{
    char* s = strrchr(p, '\\');
    if (!s || s == p || s[1] == 0)
    {
        return 0;
    }
    if (s[-1] == ':')
    {
        s[1] = 0;
    }
    else
    {
        *s = 0;
    }
    return 1;
}

static int exists_in(const char* dir, const char* name)
{
    char p[MSG_PATH + 32];
    snprintf(p, sizeof(p), "%s\\%s", dir, name);
    return GetFileAttributesA(p) != INVALID_FILE_ATTRIBUTES;
}

static int looks_like_disc(const char* dir)
{
    return exists_in(dir, "SYSTEM.CNF") && (msg_version_of_root(dir) >= 0 || exists_in(dir, "PL0") || exists_in(dir, "PL1"));
}

const char* const msg_exe_names[MSG_VERSIONS] = {"SLUS_007.48", "SLUS_007.56", "SLPS_015.10", "SLPS_015.11",
                                                 "SLES_009.75", "SLES_109.75", "SLES_009.75", "SLES_109.75",
                                                 "SLES_009.74", "SLES_109.74", "SLES_009.74", "SLES_109.74",
                                                 "SLES_009.73", "SLES_109.73", "SLES_009.73", "SLES_109.73",
                                                 "SLES_009.76", "SLES_109.76", "SLES_009.76", "SLES_109.76",
                                                 "SLES_009.72", "SLES_109.72", "SLES_009.72", "SLES_109.72"};

/*
    tells whether the executable holds the offset tables of a version where the catalogue puts them: each
    starts with 0 and has no offset beyond its table; trailing zero offsets (unused entries) are allowed

    d         executable
    n         bytes of d
    v         version
    returns   number of tables found, 0 when one does not fit
 */
static int exe_has_tables(const unsigned char* d, long n, int v)
{
    int found = 0;
    int i;
    int k;
    for (i = 0; i < msg_nsources; i++)
    {
        const MsgSource* s = &msg_sources[i];
        long ofs = s->ofs[v & 1];
        if (s->region != v >> 1 || s->file)
        {
            continue;
        }
        found++;
        if (ofs + 2L * s->count > n || rd16(d + ofs) != 0)
        {
            return 0;
        }
        for (k = 1; k < s->count; k++)
        {
            if (rd16(d + ofs + 2L * k) >= (unsigned)s->size[v & 1])
            {
                return 0;
            }
        }
    }
    return found;
}

/* tells whether another version has the executable name of version v */
static int name_shared(int v)
{
    int w;
    for (w = 0; w < MSG_VERSIONS; w++)
    {
        if (w != v && !_stricmp(msg_exe_names[w], msg_exe_names[v]))
        {
            return 1;
        }
    }
    return 0;
}

/* the version that has the executable name of version v and whose tables the executable d holds; v when none does */
static int exe_pick(const unsigned char* d, long n, int v)
{
    int w;
    for (w = 0; name_shared(v) && w < MSG_VERSIONS; w++)
    {
        if (!_stricmp(msg_exe_names[w], msg_exe_names[v]) && exe_has_tables(d, n, w))
        {
            return w;
        }
    }
    return v;
}

int msg_version_of_root(const char* dir)
{
    int v;
    for (v = 0; v < MSG_VERSIONS; v++)
    {
        if (exists_in(dir, msg_exe_names[v]))
        {
            char p[MSG_PATH + 32];
            char err[MSG_ERR];
            unsigned char* d;
            long n;
            int r = v;
            snprintf(p, sizeof(p), "%s\\%s", dir, msg_exe_names[v]);
            if (name_shared(v) && msg_read_file(p, &d, &n, err))
            {
                r = exe_pick(d, n, v);
                free(d);
            }
            return r;
        }
    }
    return -1;
}

int msg_root_has_overlays(const char* dir)
{
    int v = msg_version_of_root(dir);
    return v < 0 || (v >> 1 != MSG_REGION_IT_PAL && v >> 1 != MSG_REGION_DE_PAL && v >> 1 != MSG_REGION_FR_PAL
                      && v >> 1 != MSG_REGION_ES_PAL && v >> 1 != MSG_REGION_GB_PAL);
}

int msg_version_of_path(const char* path)
{
    char dir[MSG_PATH];
    int level;
    snprintf(dir, sizeof(dir), "%s", path);
    for (level = 0; level < 4; level++)
    {
        int v;
        char* cut = strrchr(dir, '\\');
        char* slash = strrchr(dir, '/');
        if (!cut || (slash && slash > cut))
        {
            cut = slash;
        }
        if (!cut)
        {
            return -1;
        }
        *cut = 0;
        v = msg_version_of_root(dir);
        if (v >= 0)
        {
            return v;
        }
    }
    return -1;
}

int msg_path_writable(const char* path, const char* root, char* err)
{
    char full[MSG_PATH];
    char cur[MSG_PATH];
    char real[MSG_PATH];
    BY_HANDLE_FILE_INFORMATION ri = {0};
    BY_HANDLE_FILE_INFORMATION ci;
    int have_root = 0;
    DWORD n = GetFullPathNameA(path, MSG_PATH, full, NULL);
    if (!n || n >= MSG_PATH)
    {
        return fail(err, "the output path is not usable");
    }
    if (strchr(full + 2, ':'))
    {
        return fail(err, "the output path names an alternate data stream");
    }
    if (root && root[0])
    {
        have_root = file_identity(root, &ri);
        if (!have_root)
        {
            return fail(err, "the root folder cannot be opened, so the output path cannot be checked against it");
        }
    }
    /* the nearest existing ancestor (or the file itself), with links resolved */
    strcpy(cur, full);
    while (!final_path(cur, real))
    {
        if (GetFileAttributesA(cur) != INVALID_FILE_ATTRIBUTES || !parent_of(cur))
        {
            return fail(err, "the folder of the output path cannot be checked");
        }
    }
    strcpy(cur, real);
    do
    {
        if (have_root && file_identity(cur, &ci) && ci.dwVolumeSerialNumber == ri.dwVolumeSerialNumber
            && ci.nFileIndexHigh == ri.nFileIndexHigh && ci.nFileIndexLow == ri.nFileIndexLow)
        {
            return fail(err, "refused: the output is inside the root folder, which is read-only to this tool");
        }
        if (looks_like_disc(cur))
        {
            return fail(err, "refused: the output is inside a game disc folder");
        }
    } while (parent_of(cur));
    return 1;
}

int msg_write_file(const char* path, const void* data, long n, const char* root, char* err)
{
    char tmp[MSG_PATH + 32];
    HANDLE h;
    DWORD got = 0;
    BOOL ok;
    if (!msg_path_writable(path, root, err))
    {
        return 0;
    }
    snprintf(tmp, sizeof(tmp), "%s.%lu.tmp", path, GetCurrentProcessId());
    h = CreateFileA(tmp, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
    {
        snprintf(err, MSG_ERR, "cannot create %s (Windows error %lu)", tmp, GetLastError());
        return 0;
    }
    ok = n == 0 || (WriteFile(h, data, (DWORD)n, &got, NULL) && got == (DWORD)n);
    ok = ok && FlushFileBuffers(h);
    CloseHandle(h);
    if (!ok || !MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        snprintf(err, MSG_ERR, "cannot write %s (Windows error %lu)", path, GetLastError());
        DeleteFileA(tmp);
        return 0;
    }
    return 1;
}

/* ------------------------------------------------------------------ codes */

int msg_code_len(const unsigned char* p, int n)
{
    int len = 1;
    switch (p[0])
    {
    case 0xEE:
    case 0xEF:
    case 0xF0:
    case 0xF8:
    case 0xF9:
    case 0xFA:
    case 0xFB:
    case 0xFD:
    case 0xFE:
        len = 2;
        break;
    }
    return len <= n ? len : n;
}

int msg_body_len(const unsigned char* p, int n, int term, int* found)
{
    int i = 0;
    int f = 0;
    while (i < n)
    {
        int c = p[i];
        int len = msg_code_len(p + i, n - i);
        i += len;
        if (term == MSG_TERM_NAME ? c == 0xF7 : c == 0xFE && len == 2)
        {
            f = 1;
            break;
        }
        if (term == MSG_TERM_MESSAGE && c == 0xFB && len == 2 && (i >= n || p[i] != 0xFE))
        {
            f = 1;
            break;
        }
    }
    if (found)
    {
        *found = f;
    }
    return f ? i : n;
}

/* ------------------------------------------------------------------ tables */

static int cmp_int(const void* a, const void* b)
{
    return *(const int*)a - *(const int*)b;
}

/*
    splits the data area into segments at the distinct values of starts

    t         table that receives the segments and the entry map
    d         data area
    n         bytes of d
    starts    string offsets, one for each entry
    ns        number of starts
    strip_all 1 drops the zero padding after every terminator, 0 only after the last string
    err       receives the reason on failure
    returns   1 on success
 */
static int table_split(MsgTable* t, const unsigned char* d, int n, const int* starts, int ns, int strip_all, char* err)
{
    int* u;
    int i;
    int k;
    int nu = 0;
    if (ns <= 0)
    {
        return fail(err, "empty message table");
    }
    u = (int*)malloc((size_t)ns * sizeof(int));
    t->ent = (int*)calloc((size_t)ns, sizeof(int));
    if (!u || !t->ent)
    {
        free(u);
        return fail(err, "out of memory");
    }
    memcpy(u, starts, (size_t)ns * sizeof(int));
    qsort(u, (size_t)ns, sizeof(int), cmp_int);
    for (i = 0; i < ns; i++)
    {
        if (u[i] < 0 || u[i] >= n)
        {
            free(u);
            return fail(err, "a message offset is outside its table");
        }
        if (!nu || u[nu - 1] != u[i])
        {
            u[nu++] = u[i];
        }
    }
    t->nent = ns;
    t->nseg = nu;
    t->seg = (MsgSeg*)calloc((size_t)nu, sizeof(MsgSeg));
    t->lead = u[0];
    t->leadp = (unsigned char*)malloc((size_t)u[0] + 1);
    if (!t->seg || !t->leadp)
    {
        free(u);
        return fail(err, "out of memory");
    }
    memcpy(t->leadp, d, (size_t)u[0]);
    for (k = 0; k < nu; k++)
    {
        MsgSeg* s = &t->seg[k];
        int end = k + 1 < nu ? u[k + 1] : n;
        int found;
        s->start = u[k];
        s->slot = end - u[k];
        s->n = s->slot;
        s->p = (unsigned char*)malloc((size_t)s->n + 1);
        if (!s->p)
        {
            free(u);
            return fail(err, "out of memory");
        }
        memcpy(s->p, d + u[k], (size_t)s->n);
        s->body = msg_body_len(s->p, s->n, t->term, &found);
        if (found && (strip_all || k == nu - 1))
        {
            for (i = s->body; i < s->n && !s->p[i]; i++)
            {
            }
            if (i == s->n)
            {
                s->n = s->body;
            }
        }
    }
    for (i = 0; i < ns; i++)
    {
        for (k = 0; u[k] != starts[i]; k++)
        {
        }
        t->ent[i] = k;
    }
    free(u);
    return 1;
}

/* loads a block that carries its own offset table: u16 offsets from the block start, count = first / 2 */
static int table_from_block(MsgTable* t, const unsigned char* d, int n, char* err)
{
    int count;
    int i;
    int* st;
    int ok;
    if (n < 2 || rd16(d) < 2 || (rd16(d) & 1) || (int)rd16(d) > n)
    {
        return fail(err, "not a message table");
    }
    count = (int)rd16(d) / 2;
    st = (int*)malloc((size_t)count * sizeof(int));
    if (!st)
    {
        return fail(err, "out of memory");
    }
    for (i = 0; i < count; i++)
    {
        st[i] = (int)rd16(d + 2 * i) - 2 * count;
    }
    ok = table_split(t, d + 2 * count, n - 2 * count, st, count, 0, err);
    free(st);
    t->nofs = count;
    return ok;
}

/* loads a fixed table of an executable or overlay */
static int table_from_source(MsgTable* t, const MsgFile* f, const MsgSource* s, int disc, char* err)
{
    long data = s->data[disc];
    long ofs = s->ofs[disc];
    long size = s->size[disc];
    int* st;
    int ns = 0;
    int i;
    int ok;
    long k;
    if (data + size > f->n || ofs + 2L * s->count > f->n)
    {
        return fail(err, "the file is too short for its message tables");
    }
    snprintf(t->name, sizeof(t->name), "%s", s->name);
    t->lang = s->lang;
    t->term = s->term;
    t->src = s;
    t->data_off = data;
    t->data_cap = size;
    t->ofs_off = ofs;
    st = (int*)malloc((size_t)(s->count + size) * sizeof(int));
    if (!st)
    {
        return fail(err, "out of memory");
    }
    for (i = 0; i < s->count; i++)
    {
        st[ns++] = (int)rd16(f->data + ofs + 2 * i);
    }
    /* strings that only absolute pointers reach become entries after the offset table ones */
    for (k = 0; s->ptr_base && k + 4 <= f->n; k += 4)
    {
        long to = (long)(rd32(f->data + k) - s->ptr_base) - data;
        if (to >= 0 && to < size && (k + 4 <= data || k >= data + size))
        {
            for (i = 0; i < ns && st[i] != (int)to; i++)
            {
            }
            if (i == ns && ns < s->count + size)
            {
                st[ns++] = (int)to;
            }
        }
    }
    ok = table_split(t, f->data + data, (int)size, st, ns, s->fixed_slots, err);
    free(st);
    t->nofs = s->count;
    return ok;
}

/*
    finds a table of records whose offset is a header word; no sum can overflow

    d         room
    n         bytes of d
    o         header offset of the word
    count     number of records
    size      bytes of a record
    returns   the table offset, 0 when there is none or it does not lie inside the file
 */
static long room_array(const unsigned char* d, long n, int o, int count, int size)
{
    long at = (long)rd32(d + o);
    return count && at > 0 && at <= n - (long)count * size ? at : 0;
}

/* lists the offsets of the words of a room that hold file offsets (at: RDT_PTRS values); returns their number */
static int room_pointers(const unsigned char* d, long n, long* at)
{
    long po = room_array(d, n, RDT_OMODEL, d[2], 8);
    long pc = room_array(d, n, RDT_RCUT, d[1], RDT_CUT);
    int k = 0;
    int i;
    for (i = 8; i < RDT_HEAD; i += 4)
    {
        at[k++] = i;
    }
    for (i = 0; po && i < d[2] * 2; i++)
    {
        at[k++] = po + 4L * i;
    }
    for (i = 0; pc && i < d[1]; i++)
    {
        at[k++] = pc + (long)RDT_CUT * i + RDT_CUT_SP;
    }
    return k;
}

/* finds the lowest file offset above start that a pointer word holds, else the file size */
static long next_pointer(const unsigned char* d, long n, long start)
{
    long at[RDT_PTRS];
    long best = n;
    int count = room_pointers(d, n, at);
    int i;
    for (i = 0; i < count; i++)
    {
        long v = (long)rd32(d + at[i]);
        if (v > start && v < best)
        {
            best = v;
        }
    }
    return best;
}

/* gives the language of block i of a room on the disc of version v (-1: not on a known disc) */
static int block_lang(int v, int i)
{
    if (v >= 0 && (v >> 1 == MSG_REGION_IT_PAL || v >> 1 == MSG_REGION_DE_PAL || v >> 1 == MSG_REGION_FR_PAL
                  || v >> 1 == MSG_REGION_ES_PAL))
    {
        return MSG_LANG_ITALIAN;
    }
    if (v >= 0 && v >> 1 == MSG_REGION_GB_PAL)
    {
        return MSG_LANG_ENGLISH;
    }
    if (v >= 0 && (v >> 1 == MSG_REGION_IT || v >> 1 == MSG_REGION_DE || v >> 1 == MSG_REGION_FR || v >> 1 == MSG_REGION_ES) && i)
    {
        return MSG_LANG_ITALIAN;
    }
    return i ? MSG_LANG_ENGLISH : MSG_LANG_JAPANESE;
}

static int load_rdt(MsgFile* f, char* err)
{
    long a;
    long b;
    long end;
    int i;
    int version = msg_version_of_path(f->path);
    if (f->n < RDT_HEAD)
    {
        return fail(err, "too small to be a room file");
    }
    a = (long)rd32(f->data + RDT_MESS);
    b = (long)rd32(f->data + RDT_MESS_EN);
    if (!a && !b)
    {
        return 1;
    }
    if (a < RDT_HEAD || a >= f->n || (b && (b <= a || b >= f->n || next_pointer(f->data, f->n, a) != b)))
    {
        return fail(err, "the room's message pointers are not one block or two adjacent blocks");
    }
    end = next_pointer(f->data, f->n, b ? b : a);
    f->ntab = b ? 2 : 1;
    for (i = 0; i < f->ntab; i++)
    {
        MsgTable* t = &f->tab[i];
        t->data_off = i ? b : a;
        t->data_cap = i ? end - b : (b ? b : end) - a;
        t->lang = block_lang(version, i);
        t->term = MSG_TERM_MESSAGE;
        strcpy(t->name, i ? "sub" : "main");
        if (!table_from_block(t, f->data + t->data_off, (int)t->data_cap, err))
        {
            return 0;
        }
    }
    return 1;
}

static const char* base_name(const char* path)
{
    const char* p = path + strlen(path);
    while (p > path && p[-1] != '\\' && p[-1] != '/' && p[-1] != ':')
    {
        p--;
    }
    return p;
}

/* tells whether the count offsets of a table start at zero, do not decrease and stay inside its size bytes */
static int offsets_fit(const MsgFile* f, const MsgSource* s, int disc)
{
    long ofs = s->ofs[disc];
    unsigned last = 0;
    int i;
    if (ofs + 2L * s->count > f->n || rd16(f->data + ofs) != 0 || rd16(f->data + ofs + 2) == 0)
    {
        return 0;
    }
    for (i = 1; i < s->count; i++)
    {
        unsigned v = rd16(f->data + ofs + 2 * i);
        if (v < last || v >= (unsigned)s->size[disc])
        {
            return 0;
        }
        last = v;
    }
    return 1;
}

/* loads the tables of an executable (exe: its version) or of the overlay bin from f */
static int load_fixed(MsgFile* f, int exe, const char* bin, char* err)
{
    /* an overlay does not name its disc, the offset tables that fit do; in a disc folder that region is tried first and alone */
    int hint = bin ? msg_version_of_path(f->path) : -1;
    int pass;
    int i;
    int v;
    for (pass = 0; pass < (hint >= 0 ? 2 : 1) && !f->ntab; pass++)
    {
        for (v = exe >= 0 ? exe : 0; v < MSG_VERSIONS; v++)
        {
            int disc = v & 1;
            if (!pass && hint >= 0 && v >> 1 != hint >> 1)
            {
                continue;
            }
            for (i = 0; i < msg_nsources && f->ntab < MSG_MAX_TABLES; i++)
            {
                const MsgSource* s = &msg_sources[i];
                if (s->region != v >> 1 || (s->file ? !bin || _stricmp(bin, s->file) : exe < 0))
                {
                    continue;
                }
                if (bin && !offsets_fit(f, s, disc))
                {
                    continue;
                }
                if (!table_from_source(&f->tab[f->ntab], f, s, disc, err))
                {
                    f->ntab++;
                    msg_file_free(f);
                    return 0;
                }
                f->ntab++;
            }
            if (f->ntab || exe >= 0)
            {
                f->disc = bin && f->ntab && f->tab[0].src->data[0] == f->tab[0].src->data[1] ? -1 : disc;
                break;
            }
        }
    }
    if (!f->ntab)
    {
        msg_file_free(f);
        return fail(err, "no message table found where this file should have one");
    }
    return 1;
}

int msg_file_load(MsgFile* f, const char* path, char* err)
{
    const char* name = base_name(path);
    const char* ext = strrchr(name, '.');
    const char* bin = NULL;
    int exe = -1;
    int i;
    int v;
    memset(f, 0, sizeof(*f));
    snprintf(f->path, sizeof(f->path), "%s", path);
    f->disc = -1;
    if (!msg_read_file(path, &f->data, &f->n, err))
    {
        return 0;
    }
    for (v = 0; v < MSG_VERSIONS; v++)
    {
        if (!_strnicmp(name, msg_exe_names[v], 11))
        {
            exe = exe < 0 ? exe_pick(f->data, f->n, v) : exe;
        }
    }
    for (i = 0; i < msg_nsources; i++)
    {
        if (msg_sources[i].file && !_stricmp(name, msg_sources[i].file))
        {
            bin = msg_sources[i].file;
        }
    }
    if (ext && !_stricmp(ext, ".rdt"))
    {
        f->kind = MSG_KIND_RDT;
        if (!_strnicmp(name, "ROOM", 4))
        {
            int c = toupper((unsigned char)name[4]);
            f->stage = c >= '1' && c <= '7' ? c - '0' : c >= 'A' && c <= 'G' ? c - 'A' + 1 : 0;
        }
        if (!load_rdt(f, err))
        {
            msg_file_free(f);
            return 0;
        }
        return 1;
    }
    if (exe >= 0 || bin)
    {
        f->kind = MSG_KIND_FIXED;
        return load_fixed(f, exe, bin, err);
    }
    f->kind = MSG_KIND_RAW;
    f->ntab = 1;
    f->tab[0].data_cap = f->n;
    f->tab[0].lang = MSG_LANG_ENGLISH;
    strcpy(f->tab[0].name, "msg");
    if (f->n > 0x10000 + 0x1000 || !table_from_block(&f->tab[0], f->data, (int)f->n, err))
    {
        msg_file_free(f);
        return fail(err, "not a message table, a room file or a known disc file");
    }
    return 1;
}

void msg_file_free(MsgFile* f)
{
    int i;
    int k;
    for (i = 0; i < f->ntab; i++)
    {
        MsgTable* t = &f->tab[i];
        for (k = 0; t->seg && k < t->nseg; k++)
        {
            free(t->seg[k].p);
        }
        free(t->seg);
        free(t->ent);
        free(t->leadp);
    }
    free(f->data);
    memset(f, 0, sizeof(*f));
}

MsgTable* msg_file_table(MsgFile* f, const char* name)
{
    int i;
    for (i = 0; i < f->ntab; i++)
    {
        if (!_stricmp(f->tab[i].name, name))
        {
            return &f->tab[i];
        }
    }
    return NULL;
}

int msg_entry_lang(const MsgTable* t, int entry)
{
    return t->lang == MSG_LANG_PAIRS ? entry & 1 : t->lang;
}

int msg_entry_set(MsgTable* t, int entry, const unsigned char* body, int nbody,
                  const unsigned char* tail, int ntail, char* err)
{
    MsgSeg* s;
    unsigned char* p;
    if (entry < 0 || entry >= t->nent || nbody < 0 || ntail < 0 || nbody > 0xFFFF || ntail > 0xFFFF)
    {
        return fail(err, "no such message, or the message is too long");
    }
    s = &t->seg[t->ent[entry]];
    if (nbody == s->body && nbody + ntail == s->n && !memcmp(s->p, body, (size_t)nbody)
        && (!ntail || !memcmp(s->p + nbody, tail, (size_t)ntail)))
    {
        return 1;
    }
    p = (unsigned char*)malloc((size_t)(nbody + ntail) + 1);
    if (!p)
    {
        return fail(err, "out of memory");
    }
    memcpy(p, body, (size_t)nbody);
    if (ntail)
    {
        memcpy(p + nbody, tail, (size_t)ntail);
    }
    free(s->p);
    s->p = p;
    s->body = nbody;
    s->n = nbody + ntail;
    t->changed = 1;
    return 1;
}

int msg_table_build(const MsgTable* t, MsgBuf* data, unsigned short* ofs, char* err)
{
    int* at;
    int i;
    int k;
    int fixed = t->src && t->src->fixed_slots;
    memset(data, 0, sizeof(*data));
    at = (int*)malloc((size_t)t->nseg * sizeof(int));
    if (!at)
    {
        return fail(err, "out of memory");
    }
    msg_buf_put(data, t->leadp, t->lead);
    for (k = 0; k < t->nseg; k++)
    {
        const MsgSeg* s = &t->seg[k];
        at[k] = data->n;
        msg_buf_put(data, s->p, s->n);
        if (fixed)
        {
            if (s->n > s->slot)
            {
                snprintf(err, MSG_ERR, "%s: the string at +0x%X is %d bytes and its slot holds %d", t->name, s->start,
                         s->n, s->slot);
                free(at);
                msg_buf_free(data);
                return 0;
            }
            for (i = s->n; i < s->slot; i++)
            {
                msg_buf_byte(data, 0);
            }
        }
    }
    for (i = 0; i < t->nofs; i++)
    {
        int v = at[t->ent[i]] + (t->src ? 0 : 2 * t->nofs);
        if (v > 0xFFFF)
        {
            free(at);
            msg_buf_free(data);
            return fail(err, "a message offset no longer fits in 16 bits");
        }
        ofs[i] = (unsigned short)v;
    }
    free(at);
    if (t->src)
    {
        if (data->n > t->data_cap)
        {
            snprintf(err, MSG_ERR, "%s is %d bytes and the space for it is %ld: it cannot grow", t->name, data->n, t->data_cap);
            msg_buf_free(data);
            return 0;
        }
        while (data->n < t->data_cap)
        {
            msg_buf_byte(data, 0);
        }
    }
    return 1;
}

/* builds the offset table and strings as one block, padded to a multiple of four when the original was one */
static int block_build(const MsgTable* t, MsgBuf* out, char* err)
{
    MsgBuf data;
    unsigned short* ofs = (unsigned short*)malloc((size_t)t->nofs * sizeof(*ofs));
    int i;
    memset(out, 0, sizeof(*out));
    if (!ofs || !msg_table_build(t, &data, ofs, err))
    {
        free(ofs);
        return 0;
    }
    for (i = 0; i < t->nofs; i++)
    {
        msg_buf_byte(out, ofs[i] & 0xFF);
        msg_buf_byte(out, ofs[i] >> 8);
    }
    msg_buf_put(out, data.p, data.n);
    while (!(t->data_cap & 3) && (out->n & 3))
    {
        msg_buf_byte(out, 0);
    }
    msg_buf_free(&data);
    free(ofs);
    return 1;
}

/*
    gives the largest size of a room: Set_room (ROOM.C) loads it at FREE_WORK_BASE (0x8011A000) plus the
    stage overlay rounded to 4, and the background chunk buffer at 0x80190000 fills while the sound data
    at the end of the room is still needed

    The overlay sizes are those of STAGE1-7.BIN on the USA discs. The Japanese discs differ only in
    STAGE6.BIN, 24 bytes smaller; a room does not name its region, so the larger size (tighter limit)
    serves both.

    f         loaded room
    returns   bytes
 */
static long room_limit(const MsgFile* f)
{
    static const long overlay[2][7] = {{1704, 1626, 1188, 1152, 690, 9984, 420}, {1830, 1698, 1068, 1218, 696, 9944, 420}};
    const char* name = f->path + strlen(f->path);
    int disc = -1;
    long ov = 0;
    int d;
    int s;
    while (name > f->path && name[-1] != '\\' && name[-1] != '/')
    {
        name--;
    }
    if (strlen(name) >= 8 && (name[7] == '0' || name[7] == '1'))
    {
        disc = name[7] - '0';
    }
    /* a file that does not name its disc or stage gets the smallest room */
    for (d = 0; d < 2; d++)
    {
        for (s = 0; s < 7; s++)
        {
            if ((disc < 0 || d == disc) && (!f->stage || s == f->stage - 1) && overlay[d][s] > ov)
            {
                ov = overlay[d][s];
            }
        }
    }
    return 0x80190000L - 0x8011A000L - ((ov + 3) & ~3L);
}

static int build_rdt(const MsgFile* f, int force, MsgBuf* out, char* err)
{
    MsgBuf blk[2];
    long a;
    long end;
    long delta;
    long at[RDT_PTRS];
    int count;
    int i;
    memset(blk, 0, sizeof(blk));
    if (!f->ntab || (!force && !f->tab[0].changed && (f->ntab < 2 || !f->tab[1].changed)))
    {
        msg_buf_put(out, f->data, (int)f->n);
        return 1;
    }
    a = f->tab[0].data_off;
    end = f->tab[f->ntab - 1].data_off + f->tab[f->ntab - 1].data_cap;
    for (i = 0; i < f->ntab; i++)
    {
        if (!force && !f->tab[i].changed)
        {
            msg_buf_put(&blk[i], f->data + f->tab[i].data_off, (int)f->tab[i].data_cap);
        }
        else if (!block_build(&f->tab[i], &blk[i], err))
        {
            msg_buf_free(&blk[0]);
            return 0;
        }
    }
    delta = a + blk[0].n + blk[1].n - end;
    msg_buf_put(out, f->data, (int)a);
    msg_buf_put(out, blk[0].p, blk[0].n);
    msg_buf_put(out, blk[1].p, blk[1].n);
    msg_buf_put(out, f->data + end, (int)(f->n - end));
    /* the two pointer tables outside the header must stay where they are, before the messages */
    if ((f->data[2] && (long)rd32(f->data + RDT_OMODEL) > 0 && (long)rd32(f->data + RDT_OMODEL) > a - 8L * f->data[2])
        || (f->data[1] && (long)rd32(f->data + RDT_RCUT) > 0
            && (long)rd32(f->data + RDT_RCUT) > a - (long)RDT_CUT * f->data[1]))
    {
        msg_buf_free(&blk[0]);
        msg_buf_free(&blk[1]);
        msg_buf_free(out);
        return fail(err, "the object model or camera cut table is not before the messages");
    }
    count = room_pointers(f->data, f->n, at);
    for (i = 0; i < count; i++)
    {
        long v = (long)rd32(f->data + at[i]);
        if (at[i] == RDT_MESS_EN && f->ntab > 1)
        {
            wr32(out->p + at[i], (unsigned)(a + blk[0].n));
        }
        else if (at[i] != RDT_MESS && v >= end)
        {
            wr32(out->p + at[i], (unsigned)(v + delta));
        }
    }
    msg_buf_free(&blk[0]);
    msg_buf_free(&blk[1]);
    if (out->n > f->n && out->n > room_limit(f))
    {
        snprintf(err, MSG_ERR, "the room would be %d bytes; the game's load area for it holds %ld before the background"
                 " buffer", out->n, room_limit(f));
        msg_buf_free(out);
        return 0;
    }
    if (!msg_check_rdt(f->data, f->n, out->p, out->n, err))
    {
        msg_buf_free(out);
        return 0;
    }
    return 1;
}

static int build_fixed(const MsgFile* f, int force, MsgBuf* out, char* err)
{
    int i;
    msg_buf_put(out, f->data, (int)f->n);
    for (i = 0; i < f->ntab; i++)
    {
        const MsgTable* t = &f->tab[i];
        MsgBuf data;
        unsigned short* ofs;
        int e;
        int k;
        long w;
        if (!force && !t->changed)
        {
            continue;
        }
        ofs = (unsigned short*)malloc((size_t)t->nofs * sizeof(*ofs));
        if (!ofs || !msg_table_build(t, &data, ofs, err))
        {
            free(ofs);
            msg_buf_free(out);
            return 0;
        }
        memcpy(out->p + t->data_off, data.p, (size_t)data.n);
        for (e = 0; e < t->nofs; e++)
        {
            wr16(out->p + t->ofs_off + 2 * e, ofs[e]);
        }
        /* absolute pointers follow their strings */
        for (w = 0; t->src->ptr_base && w + 4 <= f->n; w += 4)
        {
            long to = (long)(rd32(f->data + w) - t->src->ptr_base) - t->data_off;
            long at = t->lead;
            if (to < 0 || to >= t->data_cap || (w + 4 > t->data_off && w < t->data_off + t->data_cap))
            {
                continue;
            }
            for (k = 0; k < t->nseg; k++)
            {
                if (t->seg[k].start == (int)to)
                {
                    wr32(out->p + w, t->src->ptr_base + (unsigned)(t->data_off + at));
                    break;
                }
                at += t->seg[k].n;
            }
        }
        msg_buf_free(&data);
        free(ofs);
    }
    return 1;
}

int msg_file_build(const MsgFile* f, int force, MsgBuf* out, char* err)
{
    memset(out, 0, sizeof(*out));
    if (f->kind == MSG_KIND_RDT)
    {
        return build_rdt(f, force, out, err);
    }
    if (f->kind == MSG_KIND_FIXED)
    {
        return build_fixed(f, force, out, err);
    }
    if (!force && !f->tab[0].changed)
    {
        msg_buf_put(out, f->data, (int)f->n);
        return 1;
    }
    return block_build(&f->tab[0], out, err);
}

int msg_check_rdt(const unsigned char* old_rdt, long on, const unsigned char* new_rdt, long nn, char* err)
{
    long a;
    long b;
    long end;
    long nend;
    long delta = nn - on;
    long at[RDT_PTRS];
    unsigned char* x;
    unsigned char* y;
    long k;
    int count;
    int i;
    if (on < RDT_HEAD || nn < RDT_HEAD)
    {
        return fail(err, "check: too small");
    }
    a = (long)rd32(old_rdt + RDT_MESS);
    b = (long)rd32(old_rdt + RDT_MESS_EN);
    end = next_pointer(old_rdt, on, b ? b : a);
    nend = end + delta;
    if (a < RDT_HEAD || a > on || nend < a || nend > nn || (long)rd32(new_rdt + RDT_MESS) != a)
    {
        return fail(err, "check: the message blocks are out of place");
    }
    count = room_pointers(old_rdt, on, at);
    for (i = 0; i < count; i++)
    {
        if (at[i] > a - 4)
        {
            return fail(err, "check: a pointer word is not before the messages");
        }
    }
    /* everything before the messages, the pointer words blanked */
    x = (unsigned char*)malloc((size_t)a);
    y = (unsigned char*)malloc((size_t)a);
    if (!x || !y)
    {
        free(x);
        free(y);
        return fail(err, "out of memory");
    }
    memcpy(x, old_rdt, (size_t)a);
    memcpy(y, new_rdt, (size_t)a);
    for (i = 0; i < count; i++)
    {
        memset(x + at[i], 0, 4);
        memset(y + at[i], 0, 4);
    }
    for (k = 0; k < a && x[k] == y[k]; k++)
    {
    }
    free(x);
    free(y);
    if (k < a)
    {
        snprintf(err, MSG_ERR, "check: byte 0x%lX before the messages changed", k);
        return 0;
    }
    if (on > end && memcmp(old_rdt + end, new_rdt + nend, (size_t)(on - end)))
    {
        return fail(err, "check: the data after the messages changed");
    }
    for (i = 0; i < count; i++)
    {
        long v = (long)rd32(old_rdt + at[i]);
        long w = (long)rd32(new_rdt + at[i]);
        long want = v >= end ? v + delta : v;
        if (at[i] == RDT_MESS_EN && b)
        {
            if (w <= a || w >= nend)
            {
                return fail(err, "check: the English block pointer is outside the messages");
            }
        }
        else if (w != want)
        {
            snprintf(err, MSG_ERR, "check: the pointer at 0x%lX is 0x%lX, expected 0x%lX", at[i], w, want);
            return 0;
        }
    }
    return 1;
}

int msg_checksum8(const unsigned char* d, long n)
{
    int x = 0;
    long k;
    for (k = 0; k < n; k += 0x200)
    {
        x ^= d[k];
    }
    return x;
}
