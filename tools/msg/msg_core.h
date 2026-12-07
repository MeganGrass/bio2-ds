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
    The message files of a disc: rooms (RDT), the tables built into the executable and the overlays, and
    loose .msg files. Plain C, no console output, no exit(). msg_core.c implements this header and
    msg_tables.c the catalogue of the fixed tables.

    A table is a list of u16 offsets and the strings they point at. It is held as segments, one for each
    distinct string start, in file order: segment k is the bytes from its start to the next one. A
    segment is a body (up to and including its terminator) and a tail (anything after it, kept as it
    is). The text of a message is its body; nothing that was not edited is generated again.

    Twenty-four discs are known, as versions 0..23: bit 0 is the disc (Leon, Claire), the other bits the region
    (USA, Japan, the Italian build of this project, the original Italian release, the German build, the
    original German release, the French build, the original French release, the Spanish build, the original
    Spanish release, the UK English build, the original UK English release). The USA and Japanese discs hold
    the Japanese and the English message sets; the Italian, German, French and Spanish builds hold both too,
    with the Italian, German, French or Spanish text in the place of the English; the UK English build holds
    both as the USA discs do, with the UK wording in the place of the American; the original Italian, German,
    French and Spanish releases hold the Italian, German, French or Spanish set only and the original UK English
    release the English set only in the room files (its executable holds the Japanese tables too). The fixed tables differ in place,
    and some in size, count or language, so the catalogue has one row per table and region. The two
    regions of a language share their executable names; the offset tables of the executable tell them apart.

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

/* the regions whose builds and releases draw their foreign text with the TEX_PAL font (not the UK English ones) */
#define MSG_REGION_FOREIGN(r)   ((r) >= MSG_REGION_IT && (r) <= MSG_REGION_ES_PAL)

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
    unsigned char* p;
    int n;
    int cap;
} MsgBuf;

typedef struct
{
    unsigned char* p;
    int n;          /* bytes of body and tail */
    int body;       /* bytes of the body */
    int slot;       /* bytes the segment had when it was loaded */
    int start;      /* offset in the data area when it was loaded */
    int named;      /* a section of an applied text file named it */
} MsgSeg;

/* one fixed table of a disc file of one region; the two-element offsets are Leon, Claire */
typedef struct
{
    const char* name;
    const char* file;       /* NULL for the executable, else the name in COMMON\BIN */
    int region;             /* MSG_REGION_ */
    long data[2];
    long size[2];           /* bytes of the data area, up to the offset table or the end of the last string */
    long ofs[2];
    int count;
    int lang;
    int term;
    int fixed_slots;        /* code addresses the strings directly: no string may move */
    unsigned ptr_base;      /* overlay load address when code holds absolute pointers to the strings, else 0 */
} MsgSource;

typedef struct
{
    char name[24];
    int lang;
    int term;
    int nseg;
    MsgSeg* seg;
    int nofs;               /* entries of the offset table */
    int nent;               /* nofs, plus strings reached only through absolute pointers */
    int* ent;               /* entry -> segment */
    int lead;               /* bytes of the data area before the first segment */
    unsigned char* leadp;
    long data_off;          /* data area in the file (RDT and raw: the offset table itself) */
    long data_cap;          /* its size in the file */
    long ofs_off;           /* offset table of a fixed table */
    const MsgSource* src;   /* fixed tables only */
    int changed;
} MsgTable;

typedef struct
{
    char path[MSG_PATH];
    unsigned char* data;
    long n;
    int kind;
    int disc;               /* 0 Leon, 1 Claire, -1 unknown */
    int stage;              /* 1..7 for a room, 0 when the file does not name one */
    int ntab;
    MsgTable tab[MSG_MAX_TABLES];
} MsgFile;

/* ---- msg_tables.c ---- */

extern const MsgSource msg_sources[];
extern const int msg_nsources;

/* ---- msg_core.c ---- */

void msg_buf_put(MsgBuf* b, const void* p, int n);
void msg_buf_byte(MsgBuf* b, int c);
void msg_buf_str(MsgBuf* b, const char* s);
void msg_buf_free(MsgBuf* b);

int msg_read_file(const char* path, unsigned char** data, long* n, char* err);

/* the executable names, by version */
extern const char* const msg_exe_names[MSG_VERSIONS];

/* the version (0..7) of the executable in dir, -1 when it has none of them */
int msg_version_of_root(const char* dir);

/* 0 when the disc folder dir is an original release (Italian, German, French, Spanish or UK English), whose overlays (those of the original game) are not catalogued */
int msg_root_has_overlays(const char* dir);

/* the version of the disc folder that holds the file at path (up to three folders above it), -1 when none */
int msg_version_of_path(const char* path);

/* 1 when path may be written under the rules of msg_write_file */
int msg_path_writable(const char* path, const char* root, char* err);

/*
    The only way the tool writes a file. Refuses a target inside root (may be NULL) or inside any folder
    that holds SYSTEM.CNF beside a game executable or a PL folder, comparing folder identities so that
    junctions, "..", short names and other spellings of a path do not get past. The file is written beside the target and renamed over it.
*/
int msg_write_file(const char* path, const void* data, long n, const char* root, char* err);

/* bytes of the code that starts at p, including its argument; at most n */
int msg_code_len(const unsigned char* p, int n);

/* bytes of p up to and including the terminator; n when there is none (then *found is 0) */
int msg_body_len(const unsigned char* p, int n, int term, int* found);

/* loads an RDT, an executable, an overlay or a raw table, told apart by the file name */
int msg_file_load(MsgFile* f, const char* path, char* err);

void msg_file_free(MsgFile* f);

/* the table called name, or NULL */
MsgTable* msg_file_table(MsgFile* f, const char* name);

/* the language of one entry (resolves MSG_LANG_PAIRS) */
int msg_entry_lang(const MsgTable* t, int entry);

/* replaces body and tail of an entry; entries that share a string change together */
int msg_entry_set(MsgTable* t, int entry, const unsigned char* body, int nbody,
                  const unsigned char* tail, int ntail, char* err);

/* the data area and offsets of a table as they would be written (ofs: nofs values) */
int msg_table_build(const MsgTable* t, MsgBuf* data, unsigned short* ofs, char* err);

/*
    The whole file with its changed tables rebuilt. force rebuilds every table, which must reproduce an
    unedited file byte for byte. A room moves every pointer at or beyond the old end of its messages and
    is checked with msg_check_rdt before it is returned.
*/
int msg_file_build(const MsgFile* f, int force, MsgBuf* out, char* err);

/*
    Compares a rebuilt room with the original without using the splice code: only the two message blocks
    and the pointer words (header, object models, camera cut sprites) may differ, and every pointer still
    reaches the bytes it reached.
*/
int msg_check_rdt(const unsigned char* old_rdt, long on, const unsigned char* new_rdt, long nn, char* err);

/* XOR of every 0x200th byte, the check Cd_read makes against FILE_LOC.H */
int msg_checksum8(const unsigned char* d, long n);

#endif      /* MSG_CORE_H */
