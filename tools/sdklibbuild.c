/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\sdklibbuild.c
 */

/*
    Builds the custom PSY-Q SDK library revisions DS needs, without python or perl. Only
    ASPSX.EXE (member assembly) and tools\ccps.exe (member C compiles) are shelled out to; all
    archive member lookup, splice-patch, byte patches and LNK object record rewriting are done
    directly against the formats below.

    PSY-Q LIB\x01 archive format:
      4 bytes  : "LIB\x01"
      per member, repeated to EOF:
        8 bytes  : name, space-padded ASCII
        4 bytes  : date (LE u32, DOS date|time<<16; copied through unchanged, never recomputed)
        4 bytes  : objoff (LE u32) - offset from the start of this member's name field to its LNK
                   object
        4 bytes  : rec (LE u32) - this member's total length (name field to end of OBJ), i.e. the
                   next member starts at (this member's start) + rec. rec - objoff == the OBJ's
                   byte length.
        objoff-20 bytes : length-prefixed export names (unchanged by every patch here: no export
                   gains or losses, so objoff itself never needs to change, only rec)
        (rec-objoff) bytes : the LNK\x02 object

    PSY-Q LNK\x02 object format: "LNK\x02" then records, each starting with a one-byte tag:
      0x00 end (no payload - always the final record) | 0x02 code/data (u16 len, bytes)
      0x06 switch section (u16 id) | 0x08 uninitialised (u32)
      0x0A patch (u8 type, u16 offset, expression) | 0x0C XDEF (u16 sym, u16 sect, u32 off, pstr
      name)
      0x0E XREF (u16 sym, pstr name) | 0x10 section def (u16 id, u16 group, u8 align, pstr name)
      0x12 local (u16 sect, u32 value, pstr name) | 0x14/0x30 XBSS (u16 sym, u16 sect, u32 size,
      pstr name)
      0x1C file (u16 number, pstr name) | 0x2E processor (u8)
      expression: 0x00 u32 const | 0x02/0x04/0x0C/0x16 u16 operand | 0x2C/0x2E/0x30/0x32/0x36 two
      sub-expressions
      pstr = one length byte then that many bytes, no terminator.

    usage: sdklibbuild [SDK_MEMBERS_TXT]   (default tools\sdk_members.txt)
    Writes into OBJ\PSX\SDKLIB by default, or SDKLIB_DIR if that environment variable is set (the
    Makefile's "sdklib" target, run once by setup.bat, sets it to tools\custom-sdk -- a persistent
    location so the custom library survives a clean and is built once, not on every compile; the
    "build" target used by Ctrl+B/`make` just reads whatever is already there, it never rebuilds
    it). Run from the project root, after the Makefile's own PSYLIB/copy steps have built
    <dir>\LIBSPU.LIB, LIBPAD.LIB, SSCLOSE.OBJ, VOL.OBJ, UT_AKO.OBJ and the five LIBCARD
    member extracts (C171, C172, CARD, A78, A80), and before PSYLINK.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <direct.h>
#include <process.h>
#include "sdkroot.h"

/*
    system() routes the whole string through cmd.exe, which mis-parses a command line that starts
    with a quoted path and has further quoted arguments (see tools\ccps.c's comment on the same
    bug) -- a real risk here since a PSY-Q install root (tools\sdkroot.ini) may contain spaces.
    _spawnv hands argv straight to CreateProcess, no shell re-parsing.
*/
static int run_argv(const char* prog, char** argv)
{
    int r = (int)_spawnv(_P_WAIT, prog, (const char* const*)argv);
    if (r == -1)
    {
        fprintf(stderr, "sdklibbuild: cannot launch %s\n", prog);
        exit(1);
    }
    return r;
}

static SDKROOTS g_sdk;   /* each PSY-Q revision's install root -- from tools\sdkroot.ini, see sdkroot.h */

/*
    Where this tool writes the finished custom library -- OBJ\PSX\SDKLIB by default, or SDKLIB_DIR
    (set by setup.bat to tools\custom-sdk, a persistent location outside the build\PlayStation tree that make clean
    removes, so the custom library is built once and reused by every later compile instead of every time).
*/
static char g_sdklib_dir[MAX_PATH] = "OBJ\\PSX\\SDKLIB";

/* e.g. joinpath(g_sdk.psyq_4_0, "\\PSX\\LIB\\LIBSND.LIB") -> "<psyq_4_0 root>\PSX\LIB\LIBSND.LIB" in a fresh buffer */
static char* joinpath(const char* root, const char* suffix)
{
    size_t n = strlen(root) + strlen(suffix) + 1;
    char* out = malloc(n);
    snprintf(out, n, "%s%s", root, suffix);
    return out;
}

/* e.g. sdklib_path("\\UT_AKO.OBJ") -> "<g_sdklib_dir>\UT_AKO.OBJ" in a fresh buffer */
static char* sdklib_path(const char* suffix)
{
    return joinpath(g_sdklib_dir, suffix);
}

typedef unsigned char u8;
typedef uint16_t u16;
typedef uint32_t u32;

/* ---------------- small file/byte-buffer helpers ---------------- */

typedef struct
{
    u8* data;
    size_t len;
} BUF;

static BUF read_file(const char* path)
{
    BUF b = {0, 0};
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        fprintf(stderr, "sdklibbuild: cannot open %s\n", path);
        exit(1);
    }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    b.data = malloc((size_t)n);
    b.len = (size_t)n;
    if (n && fread(b.data, 1, (size_t)n, f) != (size_t)n)
    {
        fprintf(stderr, "sdklibbuild: short read %s\n", path);
        exit(1);
    }
    fclose(f);
    return b;
}

static void write_file(const char* path, const u8* data, size_t len)
{
    FILE* f = fopen(path, "wb");
    if (!f)
    {
        fprintf(stderr, "sdklibbuild: cannot write %s\n", path);
        exit(1);
    }
    if (len && fwrite(data, 1, len, f) != len)
    {
        fprintf(stderr, "sdklibbuild: short write %s\n", path);
        exit(1);
    }
    fclose(f);
}

static void pad_name(char dst[8], const char* name)
{
    size_t n = strlen(name);
    if (n > 8)
    {
        n = 8;
    }
    memset(dst, ' ', 8);
    memcpy(dst, name, n);
}

/*
    ASPSX 2.56 rejects a bare LF line; project .S sources are LF. Writes a CRLF build-only copy for
    ASPSX to read, same fix as tools\lf2crlf.exe/Makefile's ASM.S step.
*/
static void write_crlf_copy(const char* src_path, const char* out_path)
{
    BUF b = read_file(src_path);
    BUF o;
    o.data = malloc(b.len * 2);
    o.len = 0;
    for (size_t i = 0; i < b.len; i++)
    {
        if (b.data[i] == '\n' && (i == 0 || b.data[i - 1] != '\r'))
        {
            o.data[o.len++] = '\r';
        }
        o.data[o.len++] = b.data[i];
    }
    write_file(out_path, o.data, o.len);
    free(b.data);
    free(o.data);
}

/* ---------------- LIB\x01 archive: find and splice one member ---------------- */

/*
    Locates name (<=8 chars) in a LIB\x01 buffer. On success returns the member's start offset and
    fills *objoff_out (the header's own objoff field) and *rec_out (the header's own rec field);
    the object itself is data[start+*objoff_out .. start+*rec_out). Returns -1 if not found.
*/
static long lib_find(const BUF* lib, const char* name, u32* objoff_out, u32* rec_out)
{
    char padded[8];
    pad_name(padded, name);
    size_t pos = 4;
    while (pos + 20 <= lib->len)
    {
        u32 objoff, rec;
        memcpy(&objoff, lib->data + pos + 12, 4);
        memcpy(&rec, lib->data + pos + 16, 4);
        if (rec < 20 || pos + rec > lib->len)
        {
            break;
        }
        if (memcmp(lib->data + pos, padded, 8) == 0)
        {
            *objoff_out = objoff;
            *rec_out = rec;
            return (long)pos;
        }
        pos += rec;
    }
    return -1;
}

static BUF lib_find_obj(const BUF* lib, const char* name)
{
    u32 objoff, rec;
    long pos = lib_find(lib, name, &objoff, &rec);
    if (pos < 0)
    {
        fprintf(stderr, "sdklibbuild: member %s not found\n", name);
        exit(1);
    }
    BUF o;
    o.data = lib->data + pos + objoff;
    o.len = rec - objoff;
    return o;
}

/*
    Replaces member name's OBJ bytes with new_obj (same export list, so objoff is unchanged),
    growing or shrinking the buffer as needed and shifting every later member down. Verifies the
    member's current OBJ bytes equal old_obj first; a missing member or a mismatch ends the build
    with an error.
*/
static void lib_patch(BUF* lib, const char* name, const BUF* old_obj, const BUF* new_obj, const char* label)
{
    u32 objoff, rec;
    long pos = lib_find(lib, name, &objoff, &rec);
    if (pos < 0)
    {
        fprintf(stderr, "sdklibbuild: %s: PARSE FAILED - member not found\n", label);
        exit(1);
    }
    size_t obj_off_abs = (size_t)pos + objoff;
    size_t obj_len = rec - objoff;
    if (obj_len != old_obj->len || memcmp(lib->data + obj_off_abs, old_obj->data, obj_len) != 0)
    {
        fprintf(stderr, "sdklibbuild: %s: content mismatch - not patched\n", label);
        exit(1);
    }
    long delta = (long)new_obj->len - (long)old_obj->len;
    size_t new_len = lib->len + delta;
    u8* out = malloc(new_len);
    memcpy(out, lib->data, obj_off_abs);
    memcpy(out + obj_off_abs, new_obj->data, new_obj->len);
    memcpy(out + obj_off_abs + new_obj->len, lib->data + obj_off_abs + old_obj->len, lib->len - (obj_off_abs + old_obj->len));
    u32 new_rec = rec + (u32)delta;
    memcpy(out + pos + 16, &new_rec, 4);
    free(lib->data);
    lib->data = out;
    lib->len = new_len;
    printf("  %s: patched  sizes=%zu/%zu  size_delta=%+ld\n", label, old_obj->len, new_obj->len, delta);
}

/*
    Finds one 8-byte needle that must occur exactly once, and replaces it in place (same size, so
    no rec update needed). Used for the two private build-stamp patches (SSINIT, S_INI).
*/
static void patch_stamp8(BUF* buf, const u8 old8[8], const u8 new8[8], const char* label)
{
    size_t hit = (size_t)-1, count = 0;
    for (size_t i = 0; i + 8 <= buf->len; i++)
    {
        if (memcmp(buf->data + i, old8, 8) == 0)
        {
            count++;
            hit = i;
        }
    }
    if (count != 1)
    {
        fprintf(stderr, "sdklibbuild: %s stamp: expected exactly 1 occurrence, found %zu - NOT patched\n", label, count);
        exit(1);
    }
    memcpy(buf->data + hit, new8, 8);
    printf("  %s stamp: patched\n", label);
}

/* ---------------- tools\sdk_members.txt ---------------- */

typedef struct
{
    char member[32];
    char lib[16];
    char src[260];
} ROW;

static int load_rows(const char* path, ROW** out)
{
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        fprintf(stderr, "sdklibbuild: cannot open %s\n", path);
        exit(1);
    }
    ROW* rows = malloc(sizeof(ROW) * 256);
    int n = 0;
    char line[512];
    while (fgets(line, sizeof line, f))
    {
        char* hash = strchr(line, '#');
        if (hash)
        {
            *hash = 0;
        }
        char member[32], lib[16], src[260];
        if (sscanf(line, "%31s %15s %259s", member, lib, src) == 3)
        {
            /* a row naming any other library would be built and then spliced into nothing */
            if (strcmp(lib, "LIBSND") != 0 && strcmp(lib, "LIBSPU") != 0 && strcmp(lib, "LIBPAD") != 0)
            {
                fprintf(stderr, "sdklibbuild: unknown library %s for member %s in %s\n", lib, member, path);
                exit(1);
            }
            strcpy(rows[n].member, member);
            strcpy(rows[n].lib, lib);
            strcpy(rows[n].src, src);
            n++;
        }
        else
        {
            /* a stray non-blank, non-comment token count means a malformed row */
            char tmp[32];
            if (sscanf(line, "%31s", tmp) == 1)
            {
                fprintf(stderr, "sdklibbuild: bad row in %s: %s\n", path, line);
                exit(1);
            }
        }
    }
    fclose(f);
    if (n == 0)
    {
        fprintf(stderr, "sdklibbuild: no member rows in %s\n", path);
        exit(1);
    }
    *out = rows;
    return n;
}

static int rows_contains(ROW* rows, int n, const char* member)
{
    for (int i = 0; i < n; i++)
    {
        if (strcmp(rows[i].member, member) == 0)
        {
            return 1;
        }
    }
    return 0;
}

static int ends_with_ci(const char* s, const char* suffix)
{
    size_t ls = strlen(s), lx = strlen(suffix);
    if (lx > ls)
    {
        return 0;
    }
    const char* a = s + (ls - lx);
    for (size_t i = 0; i < lx; i++)
    {
        char ca = a[i], cb = suffix[i];
        if (ca >= 'a' && ca <= 'z')
        {
            ca -= 32;
        }
        if (cb >= 'a' && cb <= 'z')
        {
            cb -= 32;
        }
        if (ca != cb)
        {
            return 0;
        }
    }
    return 1;
}

/* builds <SDKLIB_DIR>\<MEMBER>.OBJ for every row */
static void build_members(ROW* rows, int n)
{
    _mkdir(g_sdklib_dir);
    for (int i = 0; i < n; i++)
    {
        char out[300];
        snprintf(out, sizeof out, "%s\\%s.OBJ", g_sdklib_dir, rows[i].member);
        remove(out);
        if (ends_with_ci(rows[i].src, ".OBJ"))
        {
            BUF b = read_file(rows[i].src);
            write_file(out, b.data, b.len);
            printf("copied %s (%s) from %s: %zu bytes\n", rows[i].member, rows[i].lib, rows[i].src, b.len);
            free(b.data);
        }
        else if (ends_with_ci(rows[i].src, ".S"))
        {
            char crlf_tmp[300];
            snprintf(crlf_tmp, sizeof crlf_tmp, "%s\\%s_crlf.s", g_sdklib_dir, rows[i].member);
            write_crlf_copy(rows[i].src, crlf_tmp);
            char* aspsx_exe = joinpath(g_sdk.psyq_4_0, "\\PSYQ\\ASPSX.EXE");
            char* argv[] = { aspsx_exe, "-q", "-G0", crlf_tmp, "-o", out, NULL };
            int r = run_argv(aspsx_exe, argv);
            free(aspsx_exe);
            FILE* check = fopen(out, "rb");
            if ((r != 0 && r != 2) || !check)
            {
                fprintf(stderr, "sdklibbuild: assemble failed: %s (%s)\n", rows[i].member, rows[i].src);
                exit(1);
            }
            fclose(check);
            remove(crlf_tmp);   /* build-only CRLF copy for ASPSX -- never part of the finished library */
            printf("assembled %s (%s) from %s\n", rows[i].member, rows[i].lib, rows[i].src);
        }
        else
        {
            _putenv_s("CCPS_FLAGS", "-O2 -G 0 -membedded-data -funsigned-char");
            char out_arg[320];
            snprintf(out_arg, sizeof out_arg, "-o%s", out);
            char* argv[] = { "tools\\ccps.exe", (char*)rows[i].src, out_arg, NULL };
            int r = run_argv("tools\\ccps.exe", argv);
            if (r != 0)
            {
                fprintf(stderr, "sdklibbuild: compile failed: %s (%s)\n", rows[i].member, rows[i].src);
                exit(1);
            }
            printf("built %s (%s) from %s\n", rows[i].member, rows[i].lib, rows[i].src);
        }
    }
}

/* ---------------- VM_F / VM_NO1 single-XREF append ---------------- */

static BUF append_xref(const BUF* old, u16 idx, const char* sym)
{
    if (old->len == 0 || old->data[old->len - 1] != 0)
    {
        fprintf(stderr, "sdklibbuild: XREF target does not end with 0x00\n");
        exit(1);
    }
    size_t symlen = strlen(sym);
    BUF n;
    n.len = old->len - 1 + 1 + 2 + 1 + symlen + 1;
    n.data = malloc(n.len);
    u8* p = n.data;
    memcpy(p, old->data, old->len - 1);
    p += old->len - 1;
    *p++ = 0x0E;
    memcpy(p, &idx, 2);
    p += 2;
    *p++ = (u8)symlen;
    memcpy(p, sym, symlen);
    p += symlen;
    *p++ = 0x00;
    return n;
}

/* ---------------- GTE reference stub ---------------- */

static void write_gte_refs(const char* out, const char** names, int nnames)
{
    static const struct { u16 sid; const char* name; } SECS[] =
    {
        {0x0759, ".rdata"}, {0x075a, ".text"}, {0x2d2f, ".data"},
        {0x2d30, ".sdata"}, {0x2d31, ".sbss"}, {0x2d32, ".bss"},
    };
    const int NSEC = sizeof(SECS) / sizeof(SECS[0]);
    BUF b;
    b.data = malloc(4096);
    b.len = 0;
    u8* p = b.data;
    memcpy(p, "LNK\x02\x2e\x07", 6);
    p += 6;
    for (int i = 0; i < NSEC; i++)
    {
        *p++ = 0x10;
        memcpy(p, &SECS[i].sid, 2);
        p += 2;
        *p++ = 0x00;
        *p++ = 0x00;
        *p++ = 0x08;
        size_t l = strlen(SECS[i].name);
        *p++ = (u8)l;
        memcpy(p, SECS[i].name, l);
        p += l;
    }
    for (int i = 0; i < NSEC; i++)
    {
        *p++ = 0x06;
        memcpy(p, &SECS[i].sid, 2);
        p += 2;
    }
    for (int i = 0; i < nnames; i++)
    {
        u16 sid = (u16)(0x2d40 + i);
        *p++ = 0x0e;
        memcpy(p, &sid, 2);
        p += 2;
        size_t l = strlen(names[i]);
        *p++ = (u8)l;
        memcpy(p, names[i], l);
        p += l;
    }
    *p++ = 0x00;
    b.len = (size_t)(p - b.data);
    write_file(out, b.data, b.len);
    free(b.data);
}

/* ---------------- LIBCARD member reorder ---------------- */

static void reorder_libcard(const char* in_path, const char* out_path)
{
    BUF d = read_file(in_path);
    size_t pos = 4;
    typedef struct { char name[9]; size_t off, len; } REC;
    REC recs[64];
    int n = 0;
    while (pos + 20 <= d.len)
    {
        u32 rec;
        memcpy(&rec, d.data + pos + 16, 4);
        if (rec < 20 || pos + rec > d.len)
        {
            break;
        }
        memcpy(recs[n].name, d.data + pos, 8);
        recs[n].name[8] = 0;
        char* sp = strchr(recs[n].name, ' ');
        if (sp)
        {
            *sp = 0;
        }
        recs[n].off = pos;
        recs[n].len = rec;
        n++;
        pos += rec;
    }
    size_t tail_off = pos;
    int end_idx = -1, patch_idx = -1;
    for (int i = 0; i < n; i++)
    {
        if (!strcmp(recs[i].name, "END"))
        {
            end_idx = i;
        }
        if (!strcmp(recs[i].name, "PATCH"))
        {
            patch_idx = i;
        }
    }
    if (end_idx < 0 || patch_idx < 0 || end_idx <= patch_idx)
    {
        fprintf(stderr, "sdklibbuild: reorder_libcard: unexpected member order\n");
        exit(1);
    }
    BUF out;
    out.data = malloc(d.len);
    out.len = 0;
    u8* p = out.data;
    memcpy(p, d.data, 4);
    p += 4;
    for (int i = 0; i < n; i++)
    {
        if (i == end_idx)
        {
            continue;
        }
        if (i == patch_idx)
        {
            memcpy(p, d.data + recs[end_idx].off, recs[end_idx].len);
            p += recs[end_idx].len;
        }
        memcpy(p, d.data + recs[i].off, recs[i].len);
        p += recs[i].len;
    }
    memcpy(p, d.data + tail_off, d.len - tail_off);
    p += (d.len - tail_off);
    out.len = (size_t)(p - out.data);
    write_file(out_path, out.data, out.len);
    free(d.data);
    free(out.data);
}

/* ---------------- generic LNK\x02 record walk, used by the section rename and the PADPORTD .data patch ---------------- */

typedef struct
{
    u8 tag;
    size_t off, len;   /* raw span, tag byte included */
} LNKREC;

static size_t expr_size(const u8* d, size_t p, size_t lim)
{
    if (p >= lim)
    {
        fprintf(stderr, "sdklibbuild: truncated expression\n");
        exit(1);
    }
    u8 op = d[p];
    if (op == 0x00)
    {
        return 5;
    }
    if (op == 0x02 || op == 0x04 || op == 0x0C || op == 0x16)
    {
        return 3;
    }
    if (op == 0x2C || op == 0x2E || op == 0x30 || op == 0x32 || op == 0x36)
    {
        size_t a = expr_size(d, p + 1, lim);
        size_t b = expr_size(d, p + 1 + a, lim);
        return 1 + a + b;
    }
    fprintf(stderr, "sdklibbuild: unknown expression tag 0x%02x\n", op);
    exit(1);
}

/*
    Splits a LNK\x02 object (buf starts at the object's first byte, i.e. "LNK\x02...") into
    records, the 4-byte "LNK\x02" signature NOT included as a record. Stops after (and includes)
    the 0x00 end record.
*/
static int lnk_split(const u8* d, size_t len, LNKREC* out, int max)
{
    size_t p = 4;
    int n = 0;
    while (p < len)
    {
        if (n >= max)
        {
            fprintf(stderr, "sdklibbuild: too many LNK records\n");
            exit(1);
        }
        size_t start = p;
        u8 tag = d[p];
        size_t rlen;
        switch (tag)
        {
        case 0x00:
            rlen = 1;
            break;
        case 0x02:
        {
            u16 l;
            memcpy(&l, d + p + 1, 2);
            rlen = 3 + l;
            break;
        }
        case 0x06:
            rlen = 3;
            break;
        case 0x08:
            rlen = 5;
            break;
        case 0x0A:
            rlen = 1 + 1 + 2 + expr_size(d, p + 4, len);
            break;
        case 0x0C:
            rlen = 1 + 8 + 1 + d[p + 9];
            break;
        case 0x0E:
            rlen = 1 + 2 + 1 + d[p + 3];
            break;
        case 0x10:
            rlen = 1 + 5 + 1 + d[p + 6];
            break;
        case 0x12:
            rlen = 1 + 6 + 1 + d[p + 7];
            break;
        case 0x14:
        case 0x30:
            rlen = 1 + 8 + 1 + d[p + 9];
            break;
        case 0x1C:
            rlen = 1 + 2 + 1 + d[p + 3];
            break;
        case 0x2E:
            rlen = 2;
            break;
        default:
            fprintf(stderr, "sdklibbuild: unknown LNK record tag 0x%02x at %zu\n", tag, p);
            exit(1);
        }
        out[n].tag = tag;
        out[n].off = start;
        out[n].len = rlen;
        n++;
        p += rlen;
        if (tag == 0x00)
        {
            break;
        }
    }
    return n;
}

/* renames every section-def's name (.text/.data/...) to GROUP.text/GROUP.data/... */
static BUF lnkovl_rename(const BUF* in, const char* group)
{
    LNKREC recs[1024];
    int n = lnk_split(in->data, in->len, recs, 1024);
    int renamed = 0;
    BUF out;
    out.data = malloc(in->len + (size_t)n * 16);
    u8* p = out.data;
    memcpy(p, in->data, 4);
    p += 4;
    for (int i = 0; i < n; i++)
    {
        if (recs[i].tag == 0x10)
        {
            u16 id, g;
            u8 al, namelen;
            memcpy(&id, in->data + recs[i].off + 1, 2);
            memcpy(&g, in->data + recs[i].off + 3, 2);
            al = in->data[recs[i].off + 5];
            namelen = in->data[recs[i].off + 6];
            const char* name = (const char*)in->data + recs[i].off + 7;
            static const char* KNOWN[] = {".rdata", ".text", ".data", ".sdata", ".sbss", ".bss", ".ctors", ".dtors"};
            int match = 0;
            for (int k = 0; k < 8; k++)
            {
                if ((size_t)namelen == strlen(KNOWN[k]) && memcmp(name, KNOWN[k], namelen) == 0)
                {
                    match = 1;
                    break;
                }
            }
            if (match)
            {
                char newname[64];
                int gl = (int)strlen(group);
                memcpy(newname, group, gl);
                memcpy(newname + gl, name, namelen);
                u8 newlen = (u8)(gl + namelen);
                *p++ = 0x10;
                memcpy(p, &id, 2);
                p += 2;
                memcpy(p, &g, 2);
                p += 2;
                *p++ = al;
                *p++ = newlen;
                memcpy(p, newname, newlen);
                p += newlen;
                renamed++;
                continue;
            }
        }
        memcpy(p, in->data + recs[i].off, recs[i].len);
        p += recs[i].len;
    }
    if (!renamed)
    {
        fprintf(stderr, "sdklibbuild: lnkovl_rename: no section renamed\n");
        exit(1);
    }
    out.len = (size_t)(p - out.data);
    return out;
}

/*
    PADPORTD fix (disc 1, Leon): appends 4 zero bytes to the .data SWITCH's code/data record (0x1F801040 + 12
    zeros -> + 16 zeros), pushing every later record's .sbss start by +4, as the Leon exe has it. The Claire exe
    keeps the stock 16-byte member, so disc 2 links LIBPAD_D2.LIB (the same archive without this patch).
*/
static BUF padportd_extend_data(const BUF* in)
{
    LNKREC recs[1024];
    int n = lnk_split(in->data, in->len, recs, 1024);
    int data_id = -1;
    for (int i = 0; i < n; i++)
    {
        if (recs[i].tag == 0x10)
        {
            u8 namelen = in->data[recs[i].off + 6];
            const char* name = (const char*)in->data + recs[i].off + 7;
            if (namelen == 5 && memcmp(name, ".data", 5) == 0)
            {
                u16 id;
                memcpy(&id, in->data + recs[i].off + 1, 2);
                data_id = id;
                break;
            }
        }
    }
    if (data_id < 0)
    {
        fprintf(stderr, "sdklibbuild: PADPORTD: .data section not found\n");
        exit(1);
    }
    int target = -1;
    for (int i = 0; i + 1 < n; i++)
    {
        if (recs[i].tag == 0x06)
        {
            u16 id;
            memcpy(&id, in->data + recs[i].off + 1, 2);
            if (id == (u16)data_id && recs[i + 1].tag == 0x02)
            {
                target = i + 1;
                break;
            }
        }
    }
    if (target < 0)
    {
        fprintf(stderr, "sdklibbuild: PADPORTD: SWITCH .data not found\n");
        exit(1);
    }
    u16 oldlen;
    memcpy(&oldlen, in->data + recs[target].off + 1, 2);
    if (oldlen != 16)
    {
        fprintf(stderr, "sdklibbuild: PADPORTD: expected 16-byte .data, got %u\n", oldlen);
        exit(1);
    }
    BUF out;
    out.data = malloc(in->len + 4);
    u8* p = out.data;
    memcpy(p, in->data, recs[target].off);
    p += recs[target].off;
    u16 newlen = oldlen + 4;
    *p++ = 0x02;
    memcpy(p, &newlen, 2);
    p += 2;
    memcpy(p, in->data + recs[target].off + 3, oldlen);
    p += oldlen;
    memset(p, 0, 4);
    p += 4;
    size_t rest_off = recs[target].off + recs[target].len;
    memcpy(p, in->data + rest_off, in->len - rest_off);
    p += (in->len - rest_off);
    out.len = (size_t)(p - out.data);
    return out;
}

/* ---------------- main ---------------- */

static int g_complete;

/*
    Every error ends the program through exit(1). A failed build leaves partly patched libraries behind, so this
    removes LIBSND.LIB, the file the Makefile checks for: the next "make" then stops and asks for setup.bat
    instead of linking against them.
*/
static void discard_failed_build(void)
{
    if (!g_complete)
    {
        char* p = sdklib_path("\\LIBSND.LIB");
        remove(p);
        free(p);
        fprintf(stderr, "sdklibbuild: FAILED - the custom SDK in %s is incomplete\n", g_sdklib_dir);
    }
}

int main(int argc, char** argv)
{
    setvbuf(stdout, NULL, _IONBF, 0);   /* keeps progress lines and error messages in order when redirected */
    {
        const char* dir = getenv("SDKLIB_DIR");
        if (dir && *dir)
        {
            strncpy(g_sdklib_dir, dir, sizeof g_sdklib_dir - 1);
            g_sdklib_dir[sizeof g_sdklib_dir - 1] = 0;
        }
    }
    printf("SDKLIB_DIR = %s\n", g_sdklib_dir);
    atexit(discard_failed_build);

    sdkroot_load(&g_sdk);
    printf("PSYQ_4_0 = %s\n", g_sdk.psyq_4_0);
    printf("PSYQ_3_7 = %s\n", g_sdk.psyq_3_7);
    printf("PSYQ_4_2 = %s\n", g_sdk.psyq_4_2);
    printf("PSYQ_4_3 = %s\n", g_sdk.psyq_4_3);
    printf("PSYQ_4_0_VER_2 = %s\n", g_sdk.psyq_4_0_ver2);

    const char* members_txt = argc > 1 ? argv[1] : "tools\\sdk_members.txt";
    ROW* rows;
    int nrows = load_rows(members_txt, &rows);

    printf("== building %d SDK members ==\n", nrows);
    build_members(rows, nrows);

    printf("== LIBSND ==\n");
    char* p_libsnd40v2 = joinpath(g_sdk.psyq_4_0_ver2, "\\PSX\\LIB\\LIBSND.LIB");
    BUF libsnd = read_file(p_libsnd40v2);
    free(p_libsnd40v2);

    {
        BUF old = lib_find_obj(&libsnd, "SSINIT");
        char* p_libsnd40 = joinpath(g_sdk.psyq_4_0, "\\PSX\\LIB\\LIBSND.LIB");
        BUF lib40 = read_file(p_libsnd40);
        free(p_libsnd40);
        BUF new = lib_find_obj(&lib40, "SSINIT");
        lib_patch(&libsnd, "SSINIT", &old, &new, "SSINIT");
        free(lib40.data);
    }
    {
        static const u8 old_stamp[8] = {0x50, 0x73, 0x10, 0x15, 0x9c, 0xb1, 0x40, 0x00};
        static const u8 new_stamp[8] = {0x50, 0x73, 0x10, 0x17, 0xe4, 0x97, 0x40, 0x40};
        patch_stamp8(&libsnd, old_stamp, new_stamp, "SSINIT");
    }
    {
        BUF old = lib_find_obj(&libsnd, "UT_AKO");
        char* p_utako = sdklib_path("\\UT_AKO.OBJ");
        BUF new = read_file(p_utako);
        lib_patch(&libsnd, "UT_AKO", &old, &new, "UT_AKO");
        remove(p_utako);   /* now folded into LIBSND.LIB; Makefile.link doesn't need it standalone */
        free(p_utako);
        free(new.data);
    }
    if (!rows_contains(rows, nrows, "VM_F"))
    {
        BUF old = lib_find_obj(&libsnd, "VM_F");
        BUF new = append_xref(&old, 0x60, "SpuSetReverbVoice");
        BUF new2 = append_xref(&new, 0x61, "SpuGetVoiceEnvelope");
        free(new.data);
        lib_patch(&libsnd, "VM_F", &old, &new2, "VM_F");
        free(new2.data);
    }
    if (!rows_contains(rows, nrows, "VM_NO1"))
    {
        BUF old = lib_find_obj(&libsnd, "VM_NO1");
        BUF new = append_xref(&old, 0x19, "SpuSetNoiseClock");
        lib_patch(&libsnd, "VM_NO1", &old, &new, "VM_NO1");
        free(new.data);
    }
    for (int i = 0; i < nrows; i++)
    {
        if (!strcmp(rows[i].lib, "LIBSND"))
        {
            BUF old = lib_find_obj(&libsnd, rows[i].member);
            char p[300];
            snprintf(p, sizeof p, "%s\\%s.OBJ", g_sdklib_dir, rows[i].member);
            BUF new = read_file(p);
            lib_patch(&libsnd, rows[i].member, &old, &new, rows[i].member);
            /* SSDECRES is the one row Makefile.link also includes standalone; every other row's
               built .OBJ is now folded into LIBSND.LIB and isn't needed on its own. */
            if (strcmp(rows[i].member, "SSDECRES") != 0)
            {
                remove(p);
            }
            free(new.data);
        }
    }
    if (!rows_contains(rows, nrows, "VM_VOL"))
    {
        BUF old = lib_find_obj(&libsnd, "VM_VOL");
        static const struct { size_t off; u8 oldb[4], newb[4]; } PATCHES[] =
        {
            {0x0184, {0x40, 0x10, 0x03, 0x00}, {0xc0, 0x10, 0x03, 0x00}},
            {0x0188, {0x21, 0x10, 0x43, 0x00}, {0x23, 0x10, 0x43, 0x00}},
            {0x0190, {0x21, 0x10, 0x43, 0x00}, {0x23, 0x10, 0x43, 0x00}},
            {0x0194, {0x80, 0x20, 0x02, 0x00}, {0x40, 0x20, 0x02, 0x00}},
            {0x0220, {0x40, 0x38, 0x02, 0x00}, {0xc0, 0x38, 0x02, 0x00}},
            {0x0224, {0x21, 0x38, 0xe2, 0x00}, {0x23, 0x38, 0xe2, 0x00}},
            {0x022C, {0x21, 0x38, 0xe2, 0x00}, {0x23, 0x38, 0xe2, 0x00}},
            {0x0230, {0x80, 0x38, 0x07, 0x00}, {0x40, 0x38, 0x07, 0x00}},
            {0x0400, {0x40, 0x10, 0x03, 0x00}, {0xc0, 0x10, 0x03, 0x00}},
            {0x0404, {0x21, 0x10, 0x43, 0x00}, {0x23, 0x10, 0x43, 0x00}},
            {0x040C, {0x21, 0x10, 0x43, 0x00}, {0x23, 0x10, 0x43, 0x00}},
            {0x0410, {0x80, 0x10, 0x02, 0x00}, {0x40, 0x10, 0x02, 0x00}},
            {0x066A, {0x0E, 0x00, 0x00, 0x00}, {0x10, 0x00, 0x00, 0x00}},
            {0x0684, {0x12, 0x00, 0x00, 0x00}, {0x14, 0x00, 0x00, 0x00}},
            {0x069E, {0x16, 0x00, 0x00, 0x00}, {0x18, 0x00, 0x00, 0x00}},
            {0x06EE, {0x10, 0x00, 0x00, 0x00}, {0x12, 0x00, 0x00, 0x00}},
            {0x0708, {0x14, 0x00, 0x00, 0x00}, {0x16, 0x00, 0x00, 0x00}},
            {0x073D, {0x12, 0x00, 0x00, 0x00}, {0x14, 0x00, 0x00, 0x00}},
        };
        const int NP = sizeof(PATCHES) / sizeof(PATCHES[0]);
        BUF new;
        new.len = old.len;
        new.data = malloc(old.len);
        memcpy(new.data, old.data, old.len);
        for (int i = 0; i < NP; i++)
        {
            if (PATCHES[i].off + 4 > new.len || memcmp(new.data + PATCHES[i].off, PATCHES[i].oldb, 4) != 0)
            {
                fprintf(stderr, "sdklibbuild: VM_VOL patch MISMATCH at 0x%04zx - not patched\n", PATCHES[i].off);
                exit(1);
            }
            memcpy(new.data + PATCHES[i].off, PATCHES[i].newb, 4);
        }
        lib_patch(&libsnd, "VM_VOL", &old, &new, "VM_VOL");
        free(new.data);
    }
    _mkdir(g_sdklib_dir);
    {
        char* p_libsnd_out = sdklib_path("\\LIBSND.LIB");
        write_file(p_libsnd_out, libsnd.data, libsnd.len);
        printf("wrote %s  %zu bytes\n", p_libsnd_out, libsnd.len);
        free(p_libsnd_out);
    }
    free(libsnd.data);

    printf("== LIBSPU / LIBPAD member patches ==\n");
    for (int li = 0; li < 2; li++)
    {
        const char* libname = li == 0 ? "LIBSPU" : "LIBPAD";
        int any = 0;
        for (int i = 0; i < nrows; i++)
        {
            if (!strcmp(rows[i].lib, libname))
            {
                any = 1;
            }
        }
        if (!any)
        {
            continue;
        }
        char path[300];
        snprintf(path, sizeof path, "%s\\%s.LIB", g_sdklib_dir, libname);
        BUF lib = read_file(path);
        for (int i = 0; i < nrows; i++)
        {
            if (!strcmp(rows[i].lib, libname))
            {
                BUF old = lib_find_obj(&lib, rows[i].member);
                char p[300];
                snprintf(p, sizeof p, "%s\\%s.OBJ", g_sdklib_dir, rows[i].member);
                BUF new = read_file(p);
                lib_patch(&lib, rows[i].member, &old, &new, rows[i].member);
                remove(p);   /* now folded into this archive; not one of Makefile.link's standalone members */
                free(new.data);
            }
        }
        write_file(path, lib.data, lib.len);
        printf("wrote %s  %zu bytes\n", path, lib.len);
        free(lib.data);
    }

    printf("== S_INI stamp ==\n");
    {
        char* p_sini = sdklib_path("\\S_INI.OBJ");
        BUF sini = read_file(p_sini);
        static const u8 old_stamp[8] = {0x50, 0x73, 0x11, 0x15, 0x9c, 0xb4, 0x40, 0x00};
        static const u8 new_stamp[8] = {0x50, 0x73, 0x11, 0x17, 0x7c, 0x4d, 0x40, 0x30};
        patch_stamp8(&sini, old_stamp, new_stamp, "S_INI");
        write_file(p_sini, sini.data, sini.len);
        free(p_sini);
        free(sini.data);
    }

    printf("== PADPORTD .data +4 ==\n");
    {
        char* p_libpad42 = joinpath(g_sdk.psyq_4_2, "\\LIB\\LIBPAD.LIB");
        BUF libpad42 = read_file(p_libpad42);
        free(p_libpad42);
        BUF vanilla = lib_find_obj(&libpad42, "PADPORTD");
        BUF newobj = padportd_extend_data(&vanilla);
        char* p_libpad = sdklib_path("\\LIBPAD.LIB");
        BUF libpad = read_file(p_libpad);
        BUF current = lib_find_obj(&libpad, "PADPORTD");
        /* LIBPAD_D2.LIB is the disc-2 (Claire) library: the same archive with the stock 16-byte PADPORTD .data. */
        {
            BUF libpad2;
            libpad2.len = libpad.len;
            libpad2.data = malloc(libpad.len);
            memcpy(libpad2.data, libpad.data, libpad.len);
            if (current.len == newobj.len && memcmp(current.data, newobj.data, newobj.len) == 0)
            {
                lib_patch(&libpad2, "PADPORTD", &newobj, &vanilla, "PADPORTD (disc 2)");
            }
            char* p_libpad2 = sdklib_path("\\LIBPAD_D2.LIB");
            write_file(p_libpad2, libpad2.data, libpad2.len);
            printf("  wrote %s  %zu bytes\n", p_libpad2, libpad2.len);
            free(p_libpad2);
            free(libpad2.data);
        }
        if (current.len == newobj.len && memcmp(current.data, newobj.data, newobj.len) == 0)
        {
            printf("  PADPORTD: already patched - skipped\n");
        }
        else
        {
            lib_patch(&libpad, "PADPORTD", &vanilla, &newobj, "PADPORTD");
            write_file(p_libpad, libpad.data, libpad.len);
            printf("  wrote %s  %zu bytes\n", p_libpad, libpad.len);
        }
        free(p_libpad);
        free(libpad42.data);
        free(newobj.data);
        free(libpad.data);
    }

    printf("== LIBGTE reference stub ==\n");
    {
        const char* names[] = {"RotTransPers", "RotTransPers3"};
        char* p_gterefs = sdklib_path("\\GTEREFS.OBJ");
        write_gte_refs(p_gterefs, names, 2);
        printf("  wrote %s\n", p_gterefs);
        free(p_gterefs);
    }

    printf("== LIBCARD reorder ==\n");
    char* p_libcard37 = joinpath(g_sdk.psyq_3_7, "\\LIB\\LIBCARD.LIB");
    char* p_libcard_out = sdklib_path("\\LIBCARD.LIB");
    reorder_libcard(p_libcard37, p_libcard_out);
    printf("  wrote %s\n", p_libcard_out);
    free(p_libcard37);
    free(p_libcard_out);

    printf("== MEM_CARD overlay section renames ==\n");
    {
        static const struct { const char* in, *out; } MC[] =
        {
            {"C171", "MC_C171"}, {"C172", "MC_C172"}, {"CARD", "MC_CARD"}, {"A78", "MC_A78"}, {"A80", "MC_A80"},
        };
        for (int i = 0; i < 5; i++)
        {
            char inpath[300], outpath[300];
            snprintf(inpath, sizeof inpath, "%s\\%s.OBJ", g_sdklib_dir, MC[i].in);
            snprintf(outpath, sizeof outpath, "%s\\%s.OBJ", g_sdklib_dir, MC[i].out);
            BUF in = read_file(inpath);
            BUF out = lnkovl_rename(&in, "MEM_CARD");
            write_file(outpath, out.data, out.len);
            remove(inpath);   /* superseded by the renamed MC_* copy; Makefile.link only needs that one */
            printf("  %s -> %s\n", inpath, outpath);
            free(in.data);
            free(out.data);
        }
    }

    g_complete = 1;
    printf("sdklibbuild: done\n");
    return 0;
}
