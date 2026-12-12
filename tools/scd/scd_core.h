/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_core.h
 */

/*
    The room-script (SCD) compiler and decompiler as a library: plain C, no Windows headers, no
    console output, no exit(). scd_core.c implements it, scd_docs.c adds the documentation tables,
    scd_cli.c is the command line front end and any other front end (the editor) links the same
    files.

    Conventions

        - Every function takes memory buffers, never file names, except the header search that
          reads SCD_DEF.H (and the game headers it includes) and SCD_OP.H from disk.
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

#define SCD_MAX_INC     16          // include directories
#define SCD_MAX_DIAG    100         // diagnostics kept per list; further ones only count in .dropped
#define SCD_MAX_SRC     0x1000000   // source text limit (16 MiB)
#define SCD_MAX_FILE    0x4000000   // binary input limit (64 MiB)
#define SCD_MAX_PARAM   40

/* ------------------------------------------------------------------ buffers and diagnostics */

typedef struct ScdBuf
{
    unsigned char* p;  // bytes
    int n;             // used
    int cap;           // allocated
} ScdBuf;

/*
    releases the memory of a buffer and empties it

    b         buffer
 */
void scd_buf_free(ScdBuf* b);

typedef enum
{
    SCD_SEV_ERROR = 0,          // the input is wrong
    SCD_SEV_WARNING = 1,        // the result is usable
    SCD_SEV_NOTE = 2            // information, for example why a script became raw(...)
} ScdSeverity;

typedef struct
{
    ScdSeverity sev;            // error, warning or note
    int line;                   // line of the token the message is about
    int col;                    // column of that token
    int len;                    // length of that token in bytes; 0 for the whole line or when col is 0
    int hint_line;              // end of the token before it, where a missing ';' or ')' belongs; 0 when none
    int hint_col;               // column of that end
    char file[260];             // the source label passed to the call, or the path of the header the message is about
    char msg[400];              // message text
} ScdDiag;

typedef struct
{
    ScdDiag* v;   // diagnostics
    int n;        // count
    int cap;      // capacity of v
    int dropped;  // diagnostics over SCD_MAX_DIAG
} ScdDiagList;

/*
    releases a diagnostic list, empties it, or counts the diagnostics of one severity

    d         list
    sev       severity to count
    returns   scd_diag_count: number of diagnostics of that severity
 */
void scd_diag_free(ScdDiagList* d);
void scd_diag_clear(ScdDiagList* d);
int scd_diag_count(const ScdDiagList* d, ScdSeverity sev);

/*
    formats a diagnostic as "file:line:col: severity: text", leaving out the parts that are unknown

    d         diagnostic
    out       receives the text
    cap       size of out in bytes
    returns   length of the text
 */
int scd_diag_format(const ScdDiag* d, char* out, size_t cap);

/* ------------------------------------------------------------- configuration and headers */

typedef struct
{
    const char* def_dir;               // default header directory; NULL or "" for none
    const char* inc_dir[SCD_MAX_INC];  // extra header directories, searched before def_dir
    int n_inc;                         // entries of inc_dir used
    const char* tool_dir;              // directory of SCD_DEF.H and SCD_OP.H, searched after def_dir; NULL or "" for none
} ScdConfig;

/*
    builds the opcode table; idempotent, every other entry point calls it when needed

    returns   0 on success
 */
int scd_init(void);

/*
    sets the header search path and forgets the headers read so far

    cfg       search directories
    returns   0 on success
 */
int scd_configure(const ScdConfig* cfg);

/*
    forgets every header symbol, group and documentation entry; the next call reads the headers again
 */
void scd_reset_headers(void);

/*
    A header is searched in the directory of the file being compiled or decompiled, then in each
    include directory, then in the default directory (Bio2\locale), then in the tool directory
    (SCD_DEF.H and SCD_OP.H, tools\scd).
 */

/*
    loads SCD_DEF.H (with the game headers it includes) and SCD_OP.H

    dir       directory searched first (NULL: search path only)
    dg        receives the diagnostics (scd_load_headers_ex only; NULL discards them)
    returns   how many headers were not found
 */
int scd_load_headers(const char* dir);
int scd_load_headers_ex(const char* dir, ScdDiagList* dg);

/*
    lists the headers a decompiled script includes

    i         header number, 0 to scd_emit_header_count() - 1
    returns   scd_emit_header_count: how many; scd_emit_header_name: the name of header i in order, NULL when i is out of range
 */
int scd_emit_header_count(void);
const char* scd_emit_header_name(int i);

typedef struct
{
    char path[520];   // full path
    long long mtime;  // modification time when it was read
} ScdHeaderFile;

/*
    lists the header files read so far with their modification times

    out       receives the entries
    max       capacity of out
    returns   count of files read (at most max are stored)
 */
int scd_header_files(ScdHeaderFile* out, int max);

/*
    compares the modification times of the header files read so far with the files

    returns   1 when one has changed or its file is gone, else 0
 */
int scd_headers_stale(void);

/*
    gives the SCD_OP.H that was read

    returns   its path, "" when none was read
 */
const char* scd_op_header_path(void);

/*
    finds a header along the search path

    name      header file name
    fromdir   directory searched first (NULL: search path only)
    out       receives the full path
    cap       size of out in bytes
    returns   1 when found
 */
int scd_find_header(const char* name, const char* fromdir, char* out, size_t cap);

/*
    checks a SCD_OP.H against the opcode table (see scd_core.c)

    path      the SCD_OP.H to check
    exact     1: the declarations must be exactly the list of scd_protos; 0: only what a call needs
    ndecl     receives the number of declarations found
    dg        receives one diagnostic per problem
    returns   number of problems, -1 if the file is unreadable
 */
int scd_check_op_header(const char* path, int exact, int* ndecl, ScdDiagList* dg);

/*
    writes the text "scd -g" prints: the declarations the opcode header must contain, one per line

    text      receives the text
    returns   number of declarations written
 */
int scd_protos(ScdBuf* text);

/* --------------------------------------------------------- container probing, extract, splice */

typedef struct
{
    int valid;                   // the buffer is an RDT with a script area, or a bare SCD
    int is_rdt;                  // 1 for an RDT, 0 for a bare SCD
    long size;                   // size of the buffer in bytes
    int pscdx;                   // RDT: init block offset (header slot +0x48)
    int pscd;                    // RDT: event block offset (header slot +0x4C)
    int bend;                    // RDT: end of the event block
    int init_start, init_end;    // offsets of the two blocks in the buffer; event_end == event_start when absent
    int event_start, event_end;
    int n_init, n_event;         // scripts in each block (0 when the block is absent or damaged)
    int scd_len;                 // event_end - init_start
} ScdContainer;

/*
    examines an RDT or bare SCD buffer

    d         buffer
    n         size of d in bytes
    out       receives the layout
    dg        receives the diagnostics
    returns   0 on success
 */
int scd_probe(const unsigned char* d, long n, ScdContainer* out, ScdDiagList* dg);

typedef struct
{
    int index;                  // header slot number (offset / 4)
    char name[16];              // slot name
    unsigned old_v, new_v;      // value in the old and in the new RDT
} ScdSlotChange;

typedef struct
{
    long old_size, new_size, delta;  // RDT sizes in bytes; delta = new_size - old_size
    long old_scd, new_scd;           // bytes of the SCD: both blocks, pad included
    long new_init, new_event;        // bytes of each new block
    int pscdx, old_pscd, new_pscd;   // init block offset; event block offset before and after
    int old_bend, new_bend;          // end of the event block before and after
    int old_sum, new_sum;            // the sector checksum Cd_read verifies: XOR of the bytes at k * 0x200
    long old_sectors, new_sectors;   // (size + 2047) / 2048
    ScdSlotChange slot[24];          // header slots that changed
    int n_slot;                      // entries of slot used
    int n_omodel;                    // Omodel table pointers that changed
    long nonscd_diff;                // bytes outside the SCD that differ without being a declared pointer fix-up
    int ptr_bad;                     // pointers whose target bytes differ from the old target's
    int preserved;                   // 1 when nonscd_diff == 0 and ptr_bad == 0
    char note[200];                  // the first failure of the check, in words
} ScdSpliceInfo;

/*
    replaces the SCD of an RDT with two compiled blocks; every byte outside the SCD is kept except the
    pointers that must move with it

    base      the RDT
    bn        size of base in bytes
    init_blk  new init block
    event_blk new event block
    out       receives the new RDT
    info      receives the sizes, the checksum and the result of an independent check against base (may be NULL)
    dg        receives the diagnostics
    returns   0 on success
 */
int scd_splice(const unsigned char* base, long bn, const ScdBuf* init_blk, const ScdBuf* event_blk,
               ScdBuf* out, ScdSpliceInfo* info, ScdDiagList* dg);

/*
    runs the check of scd_splice on a file built elsewhere: new_rdt should be old_rdt with the two blocks
    in place of its SCD

    old_rdt   original RDT
    on        size of old_rdt in bytes
    new_rdt   RDT to check
    nn        size of new_rdt in bytes
    init_blk  expected init block
    event_blk expected event block
    info      receives the result; info->preserved says whether new_rdt is as expected
    returns   0 on success
 */
int scd_preserve_check(const unsigned char* old_rdt, long on, const unsigned char* new_rdt, long nn,
                       const ScdBuf* init_blk, const ScdBuf* event_blk, ScdSpliceInfo* info);

/*
    extracts the bare SCD of an RDT: init block followed by event block, as scd -x writes it

    rdt       the RDT
    n         size of rdt in bytes
    bare      receives the bare SCD
    dg        receives the diagnostics
    returns   0 on success
 */
int scd_extract(const unsigned char* rdt, long n, ScdBuf* bare, ScdDiagList* dg);

/*
    splices a bare SCD (init block, then event block) into an RDT; as scd_splice

    bare      the bare SCD
    n         size of bare in bytes
    base      the RDT
    bn        size of base in bytes
    out       receives the new RDT
    info      receives the sizes and the check result (may be NULL)
    dg        receives the diagnostics
    returns   0 on success
 */
int scd_insert(const unsigned char* bare, long n, const unsigned char* base, long bn,
               ScdBuf* out, ScdSpliceInfo* info, ScdDiagList* dg);

/*
    computes the Cd_read checksum (XOR of the bytes at k * 0x200) and the sector count of a file image

    d         file image
    n         size of d in bytes
    returns   the checksum (scd_checksum8) or the sector count (scd_sectors)
 */
int scd_checksum8(const unsigned char* d, long n);
long scd_sectors(long n);

/*
    formats the line scd -c prints after a splice: "name: size N (0xN), sum 0xNN, sectors N (+N)"

    name      file name
    info      splice result
    out       receives the text
    cap       size of out in bytes
    returns   length of the text
 */
int scd_format_floc(const char* name, const ScdSpliceInfo* info, char* out, size_t cap);

/* ----------------------------------------------------------------------------- decompile */

typedef struct
{
    int scripts;                // scripts written
    int raw;                    // scripts written as raw(...) bytes
    int n_init, n_event;        // scripts in the init block and in the event block
    int n_raw_names;            // entries of raw_names used
    char raw_names[64][32];     // names of the first 64 raw scripts
} ScdDecompInfo;

/*
    decompiles an RDT or a bare SCD to C text (UTF-8, LF); a script that cannot be written as
    structured code becomes raw(...) and a NOTE diagnostic says why

    d         RDT or bare SCD
    n         size of d in bytes
    srcname   only written into the comment of the first line
    hdr_dir   searched first for the headers (NULL: search path only)
    text      receives the C text
    info      receives the counts (may be NULL)
    dg        receives the diagnostics
    returns   0 on success
 */
int scd_decompile(const unsigned char* d, long n, const char* srcname, const char* hdr_dir,
                  ScdBuf* text, ScdDecompInfo* info, ScdDiagList* dg);

/* ------------------------------------------------------------------------------ compile */

typedef struct
{
    int blk;                    // 0 init block, 1 event block
    int idx;                    // table index
    char name[24];              // sce_init, sce_init_NN, sce_event_NN
    int line_first;             // line of the function name
    int line_last;              // line of the closing brace
    int off;                    // offset of the script from the start of its block (table included)
    int len;                    // bytes of the script
} ScdScriptInfo;

typedef struct
{
    int line, col;              // start of the statement or condition term
    int blk, idx;               // its script
    int off;                    // byte offset in that script
} ScdMapEntry;

typedef struct
{
    ScdBuf blk[2];              // init and event block, as they go into the RDT; empty on error
    ScdScriptInfo* scripts;     // the scripts that compiled
    int n_scripts;              // entries of scripts
    ScdMapEntry* map;           // in source order
    int n_map;                  // entries of map
    ScdDiagList diags;          // diagnostics of the compile
    int ok;                     // 1 when there is no error diagnostic
} ScdCompiled;

/*
    compiles C source text; out is filled even when there are errors (diags, and the scripts that
    compiled) and must be released with scd_compiled_free

    src       source text
    len       length of src in bytes
    file      label used in diagnostics: a real path (its directory is searched first for the headers) or a
              name in angle brackets such as "<untitled>"
    out       receives the result
    returns   0 when ok
 */
int scd_compile(const char* src, int len, const char* file, ScdCompiled* out);

/*
    releases a result of scd_compile

    c         result
 */
void scd_compiled_free(ScdCompiled* c);

/* ---------------------------------------------------------------------- round trip check */

typedef struct
{
    int ok;         // 1 when the result is byte-identical
    int scripts;    // scripts in the RDT
    int raw;        // scripts written as raw(...)
    char err[256];  // the reason when ok is 0
} ScdRoundtrip;

/*
    decompiles, compiles, splices back into the same RDT and compares; also checks the split of the bare SCD

    d         RDT
    n         size of d in bytes
    hdr_dir   searched first for the headers (NULL: search path only)
    out       receives the result; out->ok is 1 when the result is byte-identical
    dg        receives the diagnostics
    returns   0 when the check ran (look at out->ok)
 */
int scd_roundtrip(const unsigned char* d, long n, const char* hdr_dir, ScdRoundtrip* out, ScdDiagList* dg);

/* ------------------------------------------------------------------------- disassembly */

typedef struct
{
    int off;                    // offset in the script
    int len;                    // bytes of the instruction
    int op;                     // opcode byte
    int target;                 // branch target offset in the script, -1 for none
    char text[400];             // Name(args) in script form; control opcodes with their target offset
} ScdInsn;

/*
    disassembles one script (the bytes between two table entries)

    script      the script bytes
    len         length of script in bytes
    blk         0 for the init block, 1 for the event block
    nscr_init   script count of the init block, used to print event numbers as function names
    nscr_event  script count of the event block
    out         receives the instructions; release with scd_free_mem
    n           receives the number of instructions
    returns     0 on success
 */
int scd_disasm(const unsigned char* script, int len, int blk, int nscr_init, int nscr_event, ScdInsn** out, int* n);

/*
    releases the instructions of scd_disasm

    p         the array
 */
void scd_free_mem(void* p);

/* ------------------------------------------------------- opcode table and browser tables */

typedef struct
{
    const char* name;           // parameter name
    int off;                    // record offset
    int size;                   // 1 or 2 bytes
    char kind;                  // 'u' unsigned, 's' signed, 'e' event number
    const char* group;          // constant group that names the values, or NULL
    int group_is_flags;          // 1 when group holds flags
    const char* rule;           // naming rule that has no single group: "BIT", "PARTS", "SUPER", ...; or NULL
} ScdParam;

typedef struct
{
    const char* name;               // opcode name
    int op;                         // opcode byte
    int len;                        // record bytes; the fixed part for While and Edwhile
    int nparam;                     // parameters of the call form (constant filler bytes are not parameters)
    ScdParam param[SCD_MAX_PARAM];  // the parameters
    int is_pred;                    // returns int: a term of a condition
    int is_ctl;                     // written as control flow
    int has_call;                   // can be written as a call
    const char* ret;                // "int" or "void"
} ScdOpDesc;

/*
    reads the opcode table

    i         row index, 0 to scd_op_count() - 1
    name      opcode name
    op        opcode byte
    returns   scd_op_count: number of rows; the others: the row, NULL when there is none
 */
int scd_op_count(void);
const ScdOpDesc* scd_op_at(int i);
const ScdOpDesc* scd_op_find(const char* name);
const ScdOpDesc* scd_op_by_code(int op);

/*
    classifies a script function name

    name      function name
    idx       receives the table index
    returns   0 for sce_init and sce_init_NN, 1 for sce_event_NN, -1 for any other name
 */
int scd_script_kind(const char* name, int* idx);

typedef struct
{
    char name[48];              // symbol name
    long val;                   // value
    int group;                  // index for scd_group_at, -1 for none
    const char* group_name;     // name of that group, NULL for none
    int group_is_flags;         // 1 when the group is a flags group
    const char* doc;            // the // comment after the #define, or NULL
} ScdSymbol;

/*
    lists the symbols of the headers read so far (never those of a source)

    out       receives the array, valid until the headers are reset
    returns   number of symbols
 */
int scd_symbols(const ScdSymbol** out);

typedef struct
{
    char name[28];              // group name
    int is_flags;               // 1 for a flags group
    int count;                  // members
    const char* doc;            // comment lines above the // @scd tag, or NULL
} ScdGroupInfo;

/*
    reads the constant groups

    i         group index, 0 to scd_group_count() - 1
    out       receives the description of group i
    name      group name
    returns   scd_group_count: number of groups; scd_group_at: 1 when i exists; scd_group_find: the index, -1 when there is none
 */
int scd_group_count(void);
int scd_group_at(int i, ScdGroupInfo* out);
int scd_group_find(const char* name);

/*
    evaluates a constant expression over the header symbols (BIT() and script names included)

    expr      expression text
    v         receives the value (may be NULL)
    err       receives the error when the expression is invalid (may be NULL)
    returns   0 when the expression is valid, SCD_E_FAIL otherwise
 */
int scd_eval(const char* expr, long* v, ScdDiag* err);

/*
    Flag bit names (SYS_*, STAT_*, STOP_*, MESS_*, ROOM_EF_*, ROOM_PF_*, ZAPPING_EVENT_*). A bank is a
    FLAG_BANK number of Bio2\sce\SCE_FLAG.H, a bit is the index Ck and Set take (0-31 counted from the
    most significant bit of a word; 0-63 for FLAG_ZAPPING). These need the headers loaded; compiling
    or decompiling loads them.
 */
typedef struct
{
    char name[48];              // flag name
    int bank;                   // FLAG_BANK number
    int bit;                    // bit index as Ck and Set take it
    int shift;                  // 0, 16 for ROOM_PF_*, -1 for an index name written without BIT
    unsigned long mask;         // mask in the 32-bit word (0x80000000 >> bit), 0 for the index names
} ScdFlagName;

/*
    writes the text that names a bit in a script: "BIT(STAT_CINESCO)", "BIT(ROOM_PF_STATE_A << 16)" or "ZAPPING_EVENT_5"

    bank      FLAG_BANK number
    bit       bit index
    out       receives the text
    cap       size of out in bytes
    returns   1, or 0 when the bit has no name
 */
int scd_flag_bit_name(int bank, int bit, char* out, size_t cap);

/*
    resolves a flag bit name of Bio2\flag\FLAG_*.H

    name      the name
    bank      receives the FLAG_BANK number
    bit       receives the bit index
    shift     receives the shift as in ScdFlagName
    returns   1 when the name is a flag bit name
 */
int scd_flag_name_bit(const char* name, int* bank, int* bit, int* shift);

/*
    lists the names of one bank

    bank      FLAG_BANK number, -1 for all banks
    out       receives the names
    max       capacity of out
    returns   how many exist (at most max are stored)
 */
int scd_flag_names(int bank, ScdFlagName* out, int max);

/*
    converts between a one-bit mask and its bit index (index 0 is the most significant bit)

    mask      mask with exactly one of its 32 bits set
    bit       bit index 0-31
    returns   scd_bit_of_mask: the bit index, -1 for any other mask; scd_mask_of_bit: the mask
 */
int scd_bit_of_mask(unsigned long mask);
unsigned long scd_mask_of_bit(int bit);

typedef struct
{
    char text[64];              // shown in the list
    char insert[96];            // what replaces the word
    long val;                   // value
    char group[28];             // group the candidate belongs to
} ScdCand;

/*
    lists the candidate values for one argument of an opcode call

    op          opcode name
    arg         argument number, 0-based over the parameters of the call form
    prev_args   text of the arguments before it, so that the Bit operand can offer the names of the bank the Flag operand selected
    nprev       number of entries in prev_args
    out         receives the candidates
    max         capacity of out
    returns     how many exist (at most max are stored)
 */
int scd_field_candidates(const char* op, int arg, const char* const* prev_args, int nprev, ScdCand* out, int max);

/* ---------------------------------------------------------------- documentation (scd_docs.c) */

typedef struct
{
    const char* name;           // parameter name
    const char* where;          // "+2, u16"
    const char* text;           // meaning
} ScdParamDoc;

typedef struct
{
    int op;                     // opcode byte, -1 for the declarations that are no opcode (raw, sce_i, goto_ex)
    const char* name;           // opcode name
    const char* summary;        // first sentence of the description
    const char* length_line;    // "Length: 4 bytes. Layout: ..." or NULL
    const char* handler;        // "Handler: Ck (SCE1.C:671); retail call sites: 4560" or NULL
    const char* description;    // the paragraphs before Parameters, without the length and handler lines
    const char* notes;          // text after "Notes:" or NULL
    const char* full;           // the whole comment block without comment marks
    int nparam;                 // entries of param
    const ScdParamDoc* param;   // the parameters
} ScdOpDoc;

/*
    reads the comments of a header (called for every header file the core reads)

    path      header file
    returns   0 on success
 */
int scd_docs_scan(const char* path);

/*
    forgets the comments read so far
 */
void scd_docs_reset(void);

/*
    looks up the documentation entries of SCD_OP.H

    name      opcode name
    op        opcode byte
    i         entry index, 0 to scd_op_doc_count() - 1
    returns   scd_op_doc_count: number of entries; the others: the entry, NULL when the header has none
 */
const ScdOpDoc* scd_op_doc(const char* name);
const ScdOpDoc* scd_op_doc_by_code(int op);
int scd_op_doc_count(void);
const ScdOpDoc* scd_op_doc_at(int i);

/*
    looks up the comments of the headers

    name      constant name (scd_const_doc) or group name (scd_group_doc)
    returns   scd_const_doc: the // comment of a #define, or the block comment directly above it; scd_group_doc: the comment
              lines above the "@scd" tag of the group; scd_overview_doc: the comment at the top of SCD_OP.H; NULL when none
 */
const char* scd_const_doc(const char* name);
const char* scd_group_doc(const char* name);
const char* scd_overview_doc(void);

/* ------------------------------------------------------------------------ process support */

/*
    takes and releases the library lock (recursive)
 */
void scd_lock(void);
void scd_unlock(void);

/*
    reports why the last call returned SCD_E_FATAL

    returns   the reason
 */
const char* scd_last_fatal(void);

/*
    counts what the library holds right now; two equal readings around a call mean it leaked nothing

    returns   scd_mem_live: heap blocks; scd_mem_bytes: bytes
 */
long scd_mem_live(void);
long long scd_mem_bytes(void);

/*
    test hook: makes an allocation fail as if the heap were exhausted, so that a test can walk the
    recovery path of every call

    after     number of the allocation that fails, counted from 0 from this call; negative turns it off
 */
void scd_test_fail_alloc(long after);

/*
    allocation used by scd_docs.c, counted in scd_mem_live; a failed allocation is a fatal error

    p         block to resize, NULL for a new one (scd_xfree: block to release, NULL allowed)
    n         new size in bytes
    returns   the block
 */
void* scd_xrealloc(void* p, size_t n);
void scd_xfree(void* p);

#ifdef __cplusplus
}
#endif

#endif      // SCD_CORE_H
