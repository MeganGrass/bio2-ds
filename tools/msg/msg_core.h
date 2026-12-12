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
 *  SLES-00972 (Leon), SLES-10972 (Claire)
 *
 *  tools\msg\msg_core.h
 */

/*
    The message files of a disc: rooms (RDT), the tables of the executable and overlays, and loose .msg
    files. msg_core.c implements this header, msg_tables.c holds the catalogue of the fixed tables.

    A table is a list of u16 offsets and the strings they point at, held as segments: one per distinct
    string start, in file order. A segment is a body (up to and including its terminator) and a tail
    (anything after it, kept as it is). The text of a message is its body; unedited segments are never
    generated again.

    Versions 0..23 are region * 2 + disc (0 Leon, 1 Claire); the regions are the MSG_REGION_ values. The
    USA and Japanese discs hold the Japanese and English sets. The Italian, German, French and Spanish
    builds hold both too, with their own text in place of the English; the UK English build holds both with
    the UK wording. The original Italian, German, French and Spanish releases hold their own set only in
    the room files, the original UK English release the English set only (its executable keeps the Japanese
    tables too). The fixed tables differ in place, and some in size, count or language, so the catalogue
    has one row per table and region. The two regions of a language share their executable names; the
    offset tables of the executable tell them apart.

    Functions that can fail return 0 and write the reason to err (MSG_ERR bytes). Success is 1.
    Paths are UTF-8 (msg.manifest sets the process code page).
 */

#ifndef MSG_CORE_H
#define MSG_CORE_H

#include <stddef.h>

#define MSG_ERR         512
#define MSG_PATH        1024
#define MSG_MAX_FILE    0x1000000
#define MSG_MAX_TABLES  12

#define MSG_TERM_MESSAGE    0       /* 0xFE nn ends a string (or 0xFB nn when no 0xFE follows) */
#define MSG_TERM_NAME       1       /* 0xF7 ends an item name */

#define MSG_LANG_JAPANESE   0       /* fixed 14 pixel advance */
#define MSG_LANG_ENGLISH    1       /* proportional advance */
#define MSG_LANG_PAIRS      2       /* even entries Japanese, odd entries English (branch options) */
#define MSG_LANG_ITALIAN    3       /* fixed 8 pixel advance, the TEX_PAL font: the Italian, German, French and Spanish text */

#define MSG_REGION_FOREIGN(r)   ((r) >= MSG_REGION_IT && (r) <= MSG_REGION_ES_PAL)   /* regions that draw their text with the TEX_PAL font (not the UK English ones) */

#define MSG_REGION_US       0       /* SLUS-00748, SLUS-00756 */
#define MSG_REGION_JP       1       /* SLPS-01510, SLPS-01511 */
#define MSG_REGION_IT       2       /* the Italian Dual Shock build (LOCALE_IT_IT): SLES_009.75, SLES_109.75 */
#define MSG_REGION_IT_PAL   3       /* the original Italian release: SLES-00975, SLES-10975 */
#define MSG_REGION_DE       4       /* the German Dual Shock build (LOCALE_DE_DE): SLES_009.74, SLES_109.74 */
#define MSG_REGION_DE_PAL   5       /* the original German release: SLES-00974, SLES-10974 */
#define MSG_REGION_FR       6       /* the French Dual Shock build (LOCALE_FR_FR): SLES_009.73, SLES_109.73 */
#define MSG_REGION_FR_PAL   7       /* the original French release: SLES-00973, SLES-10973 */
#define MSG_REGION_ES       8       /* the Spanish Dual Shock build (LOCALE_ES_ES): SLES_009.76, SLES_109.76 */
#define MSG_REGION_ES_PAL   9       /* the original Spanish release: SLES-00976, SLES-10976 */
#define MSG_REGION_GB       10      /* the UK English Dual Shock build (LOCALE_EN_GB): SLES_009.72, SLES_109.72 */
#define MSG_REGION_GB_PAL   11      /* the original UK and Australian release: SLES-00972, SLES-10972 */
#define MSG_VERSIONS        24      /* region * 2 + disc */

#define MSG_KIND_RDT        0
#define MSG_KIND_FIXED      1       /* executable or overlay with fixed-capacity tables */
#define MSG_KIND_RAW        2       /* a file that is one table */

typedef struct
{
    unsigned char* p;       /* bytes; a zero follows the last one */
    int n;                  /* bytes used */
    int cap;                /* bytes allocated */
} MsgBuf;

typedef struct
{
    unsigned char* p;       /* body, then tail */
    int n;                  /* bytes of body and tail */
    int body;               /* bytes of the body */
    int slot;               /* bytes the segment had when it was loaded */
    int start;              /* offset in the data area when it was loaded */
    int named;              /* a section of an applied text file named it */
} MsgSeg;

typedef struct
{
    const char* name;       /* table name */
    const char* file;       /* NULL for the executable, else the name in COMMON\BIN */
    int region;             /* MSG_REGION_ */
    long data[2];           /* data area in the file, Leon and Claire */
    long size[2];           /* bytes of the data area, up to the offset table or the end of the last string */
    long ofs[2];            /* offset table in the file */
    int count;              /* entries of the offset table */
    int lang;               /* MSG_LANG_ */
    int term;               /* MSG_TERM_ */
    int fixed_slots;        /* code addresses the strings directly: no string may move */
    unsigned ptr_base;      /* overlay load address when code holds absolute pointers to the strings, else 0 */
} MsgSource;

typedef struct
{
    char name[24];          /* table name */
    int lang;               /* MSG_LANG_ */
    int term;               /* MSG_TERM_ */
    int nseg;               /* segments */
    MsgSeg* seg;            /* segments in file order */
    int nofs;               /* entries of the offset table */
    int nent;               /* nofs, plus strings reached only through absolute pointers */
    int* ent;               /* entry -> segment */
    int lead;               /* bytes of the data area before the first segment */
    unsigned char* leadp;   /* those bytes */
    long data_off;          /* data area in the file (RDT and raw: the offset table itself) */
    long data_cap;          /* its size in the file */
    long ofs_off;           /* offset table of a fixed table */
    const MsgSource* src;   /* fixed tables only */
    int changed;            /* an entry was edited */
} MsgTable;

typedef struct
{
    char path[MSG_PATH];    /* path it was loaded from */
    unsigned char* data;    /* file contents */
    long n;                 /* bytes of data */
    int kind;               /* MSG_KIND_ */
    int disc;               /* 0 Leon, 1 Claire, -1 unknown */
    int stage;              /* 1..7 for a room, 0 when the file does not name one */
    int ntab;               /* tables */
    MsgTable tab[MSG_MAX_TABLES];
} MsgFile;

/* ---- msg_tables.c ---- */

extern const MsgSource msg_sources[];
extern const int msg_nsources;

/* ---- msg_core.c ---- */

/*
    appends n bytes to a buffer, growing it

    b         buffer
    p         bytes to append
    n         number of bytes
 */
void msg_buf_put(MsgBuf* b, const void* p, int n);

/*
    appends one byte to a buffer

    b         buffer
    c         byte value
 */
void msg_buf_byte(MsgBuf* b, int c);

/*
    appends a zero-terminated string, without the terminator

    b         buffer
    s         string
 */
void msg_buf_str(MsgBuf* b, const char* s);

/*
    frees a buffer and clears it

    b         buffer
 */
void msg_buf_free(MsgBuf* b);

/*
    reads a whole file into memory; free(*data) when done

    path      file to read
    data      receives the bytes, with a zero after the last
    n         receives the number of bytes
    err       receives the reason on failure
    returns   1 on success
 */
int msg_read_file(const char* path, unsigned char** data, long* n, char* err);

extern const char* const msg_exe_names[MSG_VERSIONS];

/*
    finds the version of the executable in a disc folder, -1 when it has none of them

    dir       disc folder
    returns   version 0..23
 */
int msg_version_of_root(const char* dir);

/*
    tells whether the overlays of a disc folder are catalogued; the original releases (Italian, German,
    French, Spanish, UK English) use the overlays of the original game, which are not

    dir       disc folder
    returns   0 for an original release, else 1
 */
int msg_root_has_overlays(const char* dir);

/*
    finds the version of the disc folder that holds a file, up to three folders above it

    path      file inside a disc folder
    returns   version, -1 when none
 */
int msg_version_of_path(const char* path);

/*
    checks a target against the rules of msg_write_file

    path      target file
    root      folder that must not contain the target (may be NULL)
    err       receives the reason when refused
    returns   1 when path may be written
 */
int msg_path_writable(const char* path, const char* root, char* err);

/*
    writes a file; the only way the tool writes. Refuses a target inside root or inside any folder that
    holds SYSTEM.CNF beside a game executable or a PL folder, comparing folder identities so that
    junctions, "..", short names and other spellings of a path do not get past. The file is written
    beside the target and renamed over it.

    path      target file
    data      bytes to write
    n         number of bytes
    root      folder the target must not be inside (may be NULL)
    err       receives the reason on failure
    returns   1 on success
 */
int msg_write_file(const char* path, const void* data, long n, const char* root, char* err);

/*
    measures the code at p, including its argument

    p         start of the code
    n         bytes available
    returns   bytes of the code, at most n
 */
int msg_code_len(const unsigned char* p, int n);

/*
    measures a string up to and including its terminator

    p         start of the string
    n         bytes available
    term      MSG_TERM_ type
    found     receives 1 when a terminator was found, else 0
    returns   bytes of the string; n when there is no terminator
 */
int msg_body_len(const unsigned char* p, int n, int term, int* found);

/*
    loads an RDT, an executable, an overlay or a raw table, told apart by the file name

    f         receives the file
    path      file to load
    err       receives the reason on failure
    returns   1 on success
 */
int msg_file_load(MsgFile* f, const char* path, char* err);

/*
    frees a loaded file and clears it

    f         loaded file
 */
void msg_file_free(MsgFile* f);

/*
    finds a table by name

    f         loaded file
    name      table name
    returns   the table, or NULL
 */
MsgTable* msg_file_table(MsgFile* f, const char* name);

/*
    gives the language of one entry (resolves MSG_LANG_PAIRS)

    t         table
    entry     entry index
    returns   MSG_LANG_ value
 */
int msg_entry_lang(const MsgTable* t, int entry);

/*
    replaces body and tail of an entry; entries that share a string change together

    t         table
    entry     entry index
    body      new body, with its terminator
    nbody     bytes of body
    tail      new tail
    ntail     bytes of tail
    err       receives the reason on failure
    returns   1 on success
 */
int msg_entry_set(MsgTable* t, int entry, const unsigned char* body, int nbody,
                  const unsigned char* tail, int ntail, char* err);

/*
    builds the data area and offsets of a table as they would be written

    t         table
    data      receives the data area
    ofs       receives nofs offsets
    err       receives the reason on failure
    returns   1 on success
 */
int msg_table_build(const MsgTable* t, MsgBuf* data, unsigned short* ofs, char* err);

/*
    builds the whole file with its changed tables rebuilt; a room moves every pointer at or beyond the
    old end of its messages and is checked with msg_check_rdt before it is returned

    f         loaded file
    force     1 rebuilds every table, which must reproduce an unedited file byte for byte
    out       receives the file
    err       receives the reason on failure
    returns   1 on success
 */
int msg_file_build(const MsgFile* f, int force, MsgBuf* out, char* err);

/*
    compares a rebuilt room with the original without using the splice code: only the two message blocks
    and the pointer words (header, object models, camera cut sprites) may differ, and every pointer still
    reaches the bytes it reached

    old_rdt   original room
    on        bytes of old_rdt
    new_rdt   rebuilt room
    nn        bytes of new_rdt
    err       receives the reason on failure
    returns   1 when the room is consistent
 */
int msg_check_rdt(const unsigned char* old_rdt, long on, const unsigned char* new_rdt, long nn, char* err);

/*
    computes the XOR of every 0x200th byte, the check Cd_read makes against FILE_LOC.H

    d         data
    n         bytes of d
    returns   checksum
 */
int msg_checksum8(const unsigned char* d, long n);

#endif      /* MSG_CORE_H */
