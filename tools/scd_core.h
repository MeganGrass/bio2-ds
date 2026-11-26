/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  tools\scd_core.h
 */

/*
    The room-script (SCD) compiler and decompiler as a library: plain C, no Windows headers, no
    console output, no exit(). scd_core.c implements it, scd_docs.c adds the documentation tables,
    scd_cli.c is the command line front end and any other front end (the editor) links the same
    files.

    Conventions

        - Every function takes memory buffers, never file names, except the header search that
          reads SCENARIO.H, SCD_DEF.H, FLAG.H and SCD_OP.H from disk.
        - A function returns 0 on success, SCD_E_FAIL (-1) when the input is at fault (the reason
          is in the diagnostics), or SCD_E_FATAL (-2) when the library ran out of memory or hit an
          internal error (the reason is in scd_last_fatal()). After SCD_E_FATAL the library is
          still usable (the headers are read again by the next call); the outputs of the failed call
          are only good for the matching *_free function, and blocks the call held internally are lost.
        - Diagnostics go to a ScdDiagList the caller owns (NULL discards them): file, line and column
          are 1-based, 0 means unknown, and text is UTF-8 / ASCII. Nothing is printed.
        - Text passed in is UTF-8 with LF or CRLF line ends; the library counts lines on LF and
          treats CR as blank, columns count bytes.
        - Output buffers (ScdBuf and every Scd*Free pair) belong to the caller and are released with
          the matching *_free function. A failed call leaves its outputs empty and safe to free.
        - The library keeps one set of header symbols and one opcode table for the whole process.
          Every exported function takes the library lock (recursive), so calls from several threads
          are serialised; scd_lock()/scd_unlock() let a caller hold it across several calls, for
          example while it reads the tables returned by scd_symbols(). Repeated calls are
          independent: a compile never sees the symbols of the previous source, and scd_reset_headers()
          makes the next call read the headers again.
        - Strings returned by pointer (opcode, symbol and documentation tables) stay valid until
          scd_reset_headers() or scd_configure() is called.
*/

#ifndef SCD_CORE_H
#define SCD_CORE_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SCD_OK          0
#define SCD_E_FAIL      (-1)
#define SCD_E_FATAL     (-2)

#define SCD_MAX_INC     16          /* include directories */
#define SCD_MAX_DIAG    100         /* diagnostics kept per list; further ones only count in .dropped */
#define SCD_MAX_SRC     0x1000000   /* source text limit (16 MiB) */
#define SCD_MAX_FILE    0x4000000   /* binary input limit (64 MiB) */
#define SCD_MAX_PARAM   40

/* ------------------------------------------------------------------ buffers and diagnostics */

typedef struct ScdBuf
{
    unsigned char* p;
    int n;
    int cap;
} ScdBuf;

void scd_buf_free(ScdBuf* b);

typedef enum
{
    SCD_SEV_ERROR = 0,
    SCD_SEV_WARNING = 1,
    SCD_SEV_NOTE = 2
} ScdSeverity;

/*
    line and col locate the token the message is about. len is its length in bytes (0 for "the whole
    line", or when col is 0). hint_line and hint_col, when not 0, are the end of the token before it:
    where a missing ';' or ')' belongs. file is the source label passed to the call, or the path of
    the header the message is about.
*/
typedef struct
{
    ScdSeverity sev;
    int line;
    int col;
    int len;
    int hint_line;
    int hint_col;
    char file[260];
    char msg[400];
} ScdDiag;

typedef struct
{
    ScdDiag* v;
    int n;
    int cap;
    int dropped;
} ScdDiagList;

void scd_diag_free(ScdDiagList* d);
void scd_diag_clear(ScdDiagList* d);
int scd_diag_count(const ScdDiagList* d, ScdSeverity sev);

/* One diagnostic as "file:line:col: severity: text" (parts that are unknown are left out). */
int scd_diag_format(const ScdDiag* d, char* out, size_t cap);

/* ------------------------------------------------------------- configuration and headers */

typedef struct
{
    const char* def_dir;                    /* default header directory; NULL or "" for none */
    const char* inc_dir[SCD_MAX_INC];       /* extra header directories, searched before def_dir */
    int n_inc;
} ScdConfig;

/* Builds the opcode table. Idempotent; every other entry point calls it when needed. */
int scd_init(void);

/*
    The game whose bytecode the library reads and writes: "re2ds" (Resident Evil 2 Dual Shock, the
    default), "re1" (Resident Evil, PlayStation retail family; init and main scripts), "re1pc"
    (Resident Evil PC: the PC opcode table; its RDTs are not told apart from PlayStation ones), "re1sat"
    (Saturn: LZ-packed rooms) or "re1nds" (Deadly Silence, Nintendo DS: its own opcode table and
    header). With a name, the game stays fixed until scd_set_game(NULL); without one, scd_decompile and scd_roundtrip pick
    the game from the RDT header and a compile picks the game the source's line
    "#pragma scd game <name>" names (RE2 without one). Returns SCD_E_FAIL for an unknown name. scd_game names the current one.
*/
int scd_set_game(const char* name);
const char* scd_game(void);

/* Sets the header search path and forgets the headers read so far. */
int scd_configure(const ScdConfig* cfg);

/* Forgets every header symbol, group and documentation entry; the next call reads the headers again. */
void scd_reset_headers(void);

/*
    A header is searched in the directory of the file being compiled or decompiled, then in each
    include directory, then in the default directory.
*/

/* Loads SCENARIO.H, SCD_DEF.H (with FLAG.H, CONTROLLER.H) and SCD_OP.H. Returns how many were not found. */
int scd_load_headers(const char* dir);
int scd_load_headers_ex(const char* dir, ScdDiagList* dg);

/* The three headers a decompiled script includes, in order. */
int scd_emit_header_count(void);
const char* scd_emit_header_name(int i);

typedef struct
{
    char path[520];
    long long mtime;
} ScdHeaderFile;

/* The header files read so far with their modification times; returns the count (at most max stored). */
int scd_header_files(ScdHeaderFile* out, int max);

/* 1 when the modification time of a header file read so far has changed (or the file is gone). */
int scd_headers_stale(void);

/* The path of the SCD_OP.H that was read, or "". */
const char* scd_op_header_path(void);

/* Full path of a header found along the search path; 1 when found. */
int scd_find_header(const char* name, const char* fromdir, char* out, size_t cap);

/* Checks a SCD_OP.H against the opcode table (see scd_core.c); returns the number of problems, -1 if unreadable. */
int scd_check_op_header(const char* path, int exact, int* ndecl, ScdDiagList* dg);

/* The text "scd -g" writes: the declarations the opcode header must contain, one per line. */
int scd_protos(ScdBuf* text);

/* --------------------------------------------------------- container probing, extract, splice */

typedef struct
{
    int valid;                  /* the buffer is an RDT with a script area, or a bare SCD */
    int is_rdt;
    long size;
    int pscdx;                  /* RDT: header slots +0x48 and +0x4C, and the end of the event block */
    int pscd;
    int bend;
    int init_start, init_end;   /* offsets of the two blocks in the buffer; event_end == event_start when absent */
    int event_start, event_end;
    int n_init, n_event;        /* scripts in each block (0 when the block is absent or damaged) */
    int scd_len;                /* event_end - init_start */
} ScdContainer;

int scd_probe(const unsigned char* d, long n, ScdContainer* out, ScdDiagList* dg);

typedef struct
{
    int index;                  /* header slot number (offset / 4) */
    char name[16];
    unsigned old_v, new_v;
} ScdSlotChange;

typedef struct
{
    long old_size, new_size, delta;     /* RDT sizes in bytes; delta = new_size - old_size */
    long old_scd, new_scd;              /* bytes of the SCD: both blocks, pad included */
    long new_init, new_event;           /* bytes of each new block */
    int pscdx, old_pscd, new_pscd;
    int old_bend, new_bend;
    int old_sum, new_sum;               /* the sector checksum Cd_read verifies: XOR of the bytes at k * 0x200 */
    long old_sectors, new_sectors;      /* (size + 2047) / 2048 */
    ScdSlotChange slot[24];             /* header slots that changed */
    int n_slot;
    int n_omodel;                       /* Omodel table pointers that changed */
    long nonscd_diff;                   /* bytes outside the SCD that differ without being a declared pointer fix-up */
    int ptr_bad;                        /* pointers whose target bytes differ from the old target's */
    int preserved;                      /* 1 when nonscd_diff == 0 and ptr_bad == 0 */
    char note[200];                     /* the first failure of the check, in words */
} ScdSpliceInfo;

/*
    Replaces the SCD of the RDT base with the two compiled blocks. Every byte outside the SCD is kept
    except the pointers that must move with it. info (may be NULL) gets the sizes, the checksum and the
    result of an independent check that compares the output with base.
*/
int scd_splice(const unsigned char* base, long bn, const ScdBuf* init_blk, const ScdBuf* event_blk,
               ScdBuf* out, ScdSpliceInfo* info, ScdDiagList* dg);

/* scd_splice, and with events (non-empty: ScdCompiled.evt) the RE1 event script section is replaced too. */
int scd_splice_ev(const unsigned char* base, long bn, const ScdBuf* init_blk, const ScdBuf* event_blk, const ScdBuf* events,
                  ScdBuf* out, ScdSpliceInfo* info, ScdDiagList* dg);

/*
    The check scd_splice runs, on a file somebody else built: new_rdt should be old_rdt with the two blocks
    in place of its SCD. info->preserved says whether it is.
*/
int scd_preserve_check(const unsigned char* old_rdt, long on, const unsigned char* new_rdt, long nn,
                       const ScdBuf* init_blk, const ScdBuf* event_blk, ScdSpliceInfo* info);

/* The bare SCD of an RDT: init block followed by event block, as scd -x writes it. */
int scd_extract(const unsigned char* rdt, long n, ScdBuf* bare, ScdDiagList* dg);

/* scd_splice with the blocks taken from a bare SCD (init block, then the event block). */
int scd_insert(const unsigned char* bare, long n, const unsigned char* base, long bn,
               ScdBuf* out, ScdSpliceInfo* info, ScdDiagList* dg);

/* The Cd_read checksum and sector count of a file image. */
int scd_checksum8(const unsigned char* d, long n);
long scd_sectors(long n);

/* "name: size N (0xN), sum 0xNN, sectors N (+N)", the line scd -c prints after a splice. */
int scd_format_floc(const char* name, const ScdSpliceInfo* info, char* out, size_t cap);

/* ----------------------------------------------------------------------------- decompile */

typedef struct
{
    int scripts;                /* scripts written */
    int raw;                    /* scripts written as raw(...) bytes */
    int n_init, n_event;
    int n_raw_names;
    char raw_names[64][32];
    int events, raw_events, raw_items;  /* RE1 event scripts, written raw, raw statements in the others */
} ScdDecompInfo;

/*
    Decompiles an RDT or a bare SCD to C text (UTF-8, LF). srcname is only written into the comment of
    the first line; hdr_dir is searched first for the headers (NULL: search path only). A script
    that cannot be written as structured code becomes raw(...) and a NOTE diagnostic says why.
*/
int scd_decompile(const unsigned char* d, long n, const char* srcname, const char* hdr_dir,
                  ScdBuf* text, ScdDecompInfo* info, ScdDiagList* dg);

/* ------------------------------------------------------------------------------ compile */

typedef struct
{
    int blk;                    /* 0 init block, 1 event block (RE1: main), 2 RE1 event script */
    int idx;                    /* table index */
    char name[24];              /* sce_init, sce_init_NN, sce_event_NN */
    int line_first;             /* line of the function name and of the closing brace */
    int line_last;
    int off;                    /* offset of the script from the start of its block (table included) */
    int len;                    /* bytes of the script */
} ScdScriptInfo;

typedef struct
{
    int line, col;              /* start of the statement or condition term */
    int blk, idx;               /* its script */
    int off;                    /* byte offset in that script */
} ScdMapEntry;

typedef struct
{
    ScdBuf blk[2];              /* init and event block, as they go into the RDT; empty on error */
    ScdScriptInfo* scripts;
    int n_scripts;
    ScdMapEntry* map;           /* in source order */
    int n_map;
    ScdDiagList diags;
    int ok;                     /* 1 when there is no error diagnostic */
    ScdBuf evt;                 /* RE1: the event script section; empty when the source has no event scripts */
} ScdCompiled;

/*
    Compiles C source text. file is the label used in diagnostics: a real path (its directory is searched
    first for the headers) or a name in angle brackets such as "<untitled>". The result is filled even
    when there are errors (diags, and the scripts that compiled), and out must be released with
    scd_compiled_free. Returns 0 when ok.
*/
int scd_compile(const char* src, int len, const char* file, ScdCompiled* out);
void scd_compiled_free(ScdCompiled* c);

/*
    The bare SCD of a compiled source: RE2, the init block followed by the event block; RE1, the SCD1 file
    (32-byte header "SCD1", u32 sizes of the init, main and event sections, the game name, the sections).
*/
int scd_bare(const ScdCompiled* c, ScdBuf* out);

/*
    The name of script block blk in the current game, as in the function names sce_<label>_NN: RE2 "init" /
    "event"; RE1 "init" / "main" / "event" (2: the event scripts). NULL when the game has no such block.
*/
const char* scd_block_label(int blk);

/* ---------------------------------------------------------------------- round trip check */

typedef struct
{
    int ok;
    int scripts;
    int raw;
    char err[256];
    int events;                 /* RE1 event scripts */
    int raw_events;             /* events written as one raw(...) function */
    int raw_items;              /* raw(...) statements inside the other events */
    int event_data;             /* event sections written as sce_event_data bytes */
    int packed;                 /* 1: a packed (Saturn) room; it was packed again and the stream verified */
    int repack_same;            /* 1: the packed room is byte-identical to the original file */
} ScdRoundtrip;

/*
    decompile -> compile -> splice back into the same RDT -> compare, and the bare SCD split check. ok is 1
    when the result is byte-identical. The return value is 0 when the check ran (look at out->ok).
*/
int scd_roundtrip(const unsigned char* d, long n, const char* hdr_dir, ScdRoundtrip* out, ScdDiagList* dg);

/* ------------------------------------------------------------------------- disassembly */

typedef struct
{
    int off;                    /* offset in the script */
    int len;
    int op;
    int target;                 /* branch target offset in the script, -1 for none */
    char text[400];             /* Name(args) in script form; control opcodes with their target offset */
} ScdInsn;

/*
    Disassembles one script (the bytes between two table entries). blk is 0 for the init block, 1 for the
    event block; nscr_init and nscr_event are the script counts of the blocks, used to print event
    numbers as function names. Release *out with scd_free_mem.
*/
int scd_disasm(const unsigned char* script, int len, int blk, int nscr_init, int nscr_event, ScdInsn** out, int* n);
void scd_free_mem(void* p);

/* ------------------------------------------------------- opcode table and browser tables */

typedef struct
{
    const char* name;
    int off;                    /* record offset */
    int size;                   /* 1 or 2 bytes */
    char kind;                  /* 'u' unsigned, 's' signed, 'e' event number */
    const char* group;          /* constant group that names the values, or NULL */
    int group_is_flags;
    const char* rule;           /* naming rule that has no single group: "BIT", "PARTS", "SUPER", ...; or NULL */
} ScdParam;

typedef struct
{
    const char* name;
    int op;
    int len;                    /* record bytes; the fixed part for While and Edwhile */
    int nparam;                 /* parameters of the call form (constant filler bytes are not parameters) */
    ScdParam param[SCD_MAX_PARAM];
    int is_pred;                /* returns int: a term of a condition */
    int is_ctl;                 /* written as control flow */
    int has_call;               /* can be written as a call */
    const char* ret;            /* "int" or "void" */
} ScdOpDesc;

int scd_op_count(void);
const ScdOpDesc* scd_op_at(int i);
const ScdOpDesc* scd_op_find(const char* name);
const ScdOpDesc* scd_op_by_code(int op);

/* Script function names: sce_init, sce_init_NN -> 0 and the index, sce_event_NN -> 1 and the index; -1 otherwise. */
int scd_script_kind(const char* name, int* idx);

typedef struct
{
    char name[48];
    long val;
    int group;                  /* index for scd_group_at, -1 for none */
    const char* group_name;
    int group_is_flags;
    const char* doc;            /* the // comment after the #define, or NULL */
} ScdSymbol;

/* The symbols of the headers read so far (never those of a source). The array is valid until the headers reset. */
int scd_symbols(const ScdSymbol** out);

typedef struct
{
    char name[28];
    int is_flags;
    int count;
    const char* doc;            /* comment lines above the // @scd tag, or NULL */
} ScdGroupInfo;

int scd_group_count(void);
int scd_group_at(int i, ScdGroupInfo* out);
int scd_group_find(const char* name);

/* Evaluates a constant expression over the header symbols (BIT() and script names included). */
int scd_eval(const char* expr, long* v, ScdDiag* err);

/*
    Flag bit names (SYS_*, STAT_*, STOP_*, ROOM_EF_*, ROOM_PF_*, ZAPPING_EVENT_*). A bank is a FLAG_* number
    of SCENARIO.H, a bit is the index Ck and Set take (0-31 counted from the most significant bit of a
    word; 0-63 for FLAG_ZAPPING). These need the headers loaded; compiling or decompiling loads them.
*/
typedef struct
{
    char name[48];
    int bank;
    int bit;
    int shift;                  /* 0, 16 for ROOM_PF_*, -1 for an index name written without BIT */
    unsigned long mask;
} ScdFlagName;

/* "BIT(STAT_CINESCO)", "BIT(ROOM_PF_LANDED << 16)" or "ZAPPING_EVENT_5"; 1, or 0 when the bit has no name. */
int scd_flag_bit_name(int bank, int bit, char* out, size_t cap);

/* Bank and bit of a FLAG.H name; shift as in ScdFlagName. 1 when the name is a flag bit name. */
int scd_flag_name_bit(const char* name, int* bank, int* bit, int* shift);

/* Lists the names of one bank (-1: all banks); returns how many exist, at most max are stored. */
int scd_flag_names(int bank, ScdFlagName* out, int max);

/* The bit index of a mask with exactly one of its 32 bits set (-1 otherwise), and the inverse. */
int scd_bit_of_mask(unsigned long mask);
unsigned long scd_mask_of_bit(int bit);

typedef struct
{
    char text[64];              /* shown in the list */
    char insert[96];            /* what replaces the word */
    long val;
    char group[28];
} ScdCand;

/*
    Candidates for argument number arg (0-based, over the parameters of the call form) of the call of
    op. prev_args holds the text of the arguments before it, so that the Bit operand can offer the names of
    the bank the Flag operand selected. Returns how many exist, at most max are stored.
*/
int scd_field_candidates(const char* op, int arg, const char* const* prev_args, int nprev, ScdCand* out, int max);

/* ---------------------------------------------------------------- documentation (scd_docs.c) */

typedef struct
{
    const char* name;
    const char* where;          /* "+2, u16" */
    const char* text;
} ScdParamDoc;

typedef struct
{
    int op;                     /* opcode byte, -1 for the declarations that are no opcode (raw, sce_i, goto_ex) */
    const char* name;
    const char* summary;        /* first sentence of the description */
    const char* length_line;    /* "Length: 4 bytes. Layout: ..." or NULL */
    const char* handler;        /* "Handler: Ck (SCE1.C:671); retail call sites: 4560" or NULL */
    const char* description;    /* the paragraphs before Parameters, without the length and handler lines */
    const char* notes;          /* text after "Notes:" or NULL */
    const char* full;           /* the whole comment block without comment marks */
    int nparam;
    const ScdParamDoc* param;
} ScdOpDoc;

/* Reads the comments of a header (called for every header file the core reads). */
int scd_docs_scan(const char* path);
void scd_docs_reset(void);

/* The documentation entry of an opcode name or code; NULL when the header has none. */
const ScdOpDoc* scd_op_doc(const char* name);
const ScdOpDoc* scd_op_doc_by_code(int op);
int scd_op_doc_count(void);
const ScdOpDoc* scd_op_doc_at(int i);

/* The // comment of a #define, the comment lines above a "@scd" group tag, and the comment at the top of SCD_OP.H. */
const char* scd_const_doc(const char* name);
const char* scd_group_doc(const char* name);
const char* scd_overview_doc(void);

/* ------------------------------------------------------------------------ process support */

void scd_lock(void);
void scd_unlock(void);

/* The reason of the last SCD_E_FATAL. */
const char* scd_last_fatal(void);

/* Heap blocks and bytes the library holds right now; two equal readings around a call mean it leaked nothing. */
long scd_mem_live(void);
long long scd_mem_bytes(void);

/*
    Test hook: the allocation number `after` (counted from 0 from this call) fails as if the heap were
    exhausted, so that a test can walk the recovery path of every call. A negative value turns it off.
*/
void scd_test_fail_alloc(long after);

/* Allocation used by scd_docs.c (counted in scd_mem_live; a failed allocation is a fatal error). */
void* scd_xrealloc(void* p, size_t n);
void scd_xfree(void* p);

#ifdef __cplusplus
}
#endif

#endif      /* SCD_CORE_H */
