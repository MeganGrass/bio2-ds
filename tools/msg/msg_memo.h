/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\msg\msg_memo.h
 */

/*
    The documents of the file menu ("files" in the game): COMMON\DATA\FILES.TIM. It is a run of TIMs, each
    entry starting on a sector. A document is a cover entry (an 8 bit 128x256 picture and the 4 bit title
    text, 256 wide) followed by one 4 bit entry per page; the first page repeats the title. The height of
    the text images is 256 less the Back_h of File_data (MEMO_DATA.H).

    A new memo is drawn with the message font of the disc. Its picture is taken from a document of the disc,
    made from an image file, or left out; the game shows the bottom Back_h rows of it behind the text, so the
    picture height also sets the text height. The memo replaces a document or is added after the last one. Nothing on the disc is written: the new FILES.TIM and the table lines the game needs go to
    a folder of the user's.
*/

#ifndef MSG_MEMO_H
#define MSG_MEMO_H

#include "msg_font.h"

#define MEMO_W          256     /* width of a text image */
#define MEMO_PIC_W      128     /* cover picture */
#define MEMO_PIC_H      256
#define MEMO_COLORS     256
#define MEMO_SCREEN_X   25      /* a page on the screen */
#define MEMO_SCREEN_Y   30
#define MEMO_PIC_X      100     /* the picture on the screen */
#define MEMO_PIC_Y      60
#define MEMO_TEXT_X     8       /* left margin of a page */
#define MEMO_TEXT_Y     2       /* top margin of a page */
#define MEMO_LINE_H     16
#define MEMO_DOCS       32      /* documents the tool reads */
#define MEMO_ORIGINAL   25      /* documents of the game; the next number is the one free file */
#define MEMO_ENTRIES    256     /* File_offset is a byte: entries 0..255 */
#define MEMO_PAGES      32      /* title and text pages of a new memo */

typedef struct
{
    int first;                  /* index of the cover entry */
    int count;                  /* entries: cover and pages */
    int h;                      /* height of the text images */
} MemoDoc;

typedef struct
{
    unsigned char* d;           /* FILES.TIM */
    long n;
    int nent;
    long at[MEMO_ENTRIES];      /* offset of each entry */
    long size[MEMO_ENTRIES];    /* bytes of its TIMs, without the sector padding */
    int ndoc;
    MemoDoc doc[MEMO_DOCS];
} MemoSet;

typedef struct
{
    int h;                      /* page height */
    int npage;                  /* pages, the title page included */
    unsigned char* pix;         /* npage * MEMO_W * h palette indices */
    char warn[400];             /* lines that do not fit; empty when all do */
} Memo;

typedef struct
{
    int doc;                    /* document of the disc whose picture and height are used, or -1 */
    const char* image;          /* with doc -1: image file (PNG, BMP, JPG, GIF), or NULL or "" for no picture */
    int back_h;                 /* with doc -1: picture height, 80, 112, 128 or 144 */
} MemoCover;

/*
    reads a FILES.TIM

    s         receives the file
    path      file to read
    err       receives the reason on failure (MSG_ERR bytes)
    returns   1 on success
 */
int memo_open(MemoSet* s, const char* path, char* err);

/*
    frees a file read by memo_open

    s         file
 */
void memo_close(MemoSet* s);

/*
    draws the title page and the text pages

    f         fonts of the disc
    lang      MSG_LANG_ of the text
    title     title, one or more lines, as tagged text (msg_text.h)
    body      pages of tagged text; a line holding only {page} starts the next one
    h         page height
    m         receives the images; memo_free() it
    err       receives the reason on failure
    returns   1 on success
 */
int memo_render(const MsgFont* f, int lang, const char* title, const char* body, int h, Memo* m, char* err);

/*
    frees the images of memo_render

    m         memo
 */
void memo_free(Memo* m);

/*
    builds a FILES.TIM with the memo in place of document slot, or after the last one when slot is ndoc.
    A replaced document keeps at least its number of entries, so that the documents after it keep their
    File_offset.

    s         file the other documents come from
    slot      document number, 0..s->ndoc
    pic       picture TIM of the memo
    m         page images
    clut      16 colours of the text images
    out       receives the file
    err       receives the reason on failure
    returns   1 on success
 */
int memo_build(const MemoSet* s, int slot, const MsgBuf* pic, const Memo* m, const unsigned short* clut, MsgBuf* out,
               char* err);

/*
    makes the picture TIM of a choice

    disc      FILES.TIM of the disc, for a picture taken from it
    cover     picture choice
    pic       receives the picture TIM; msg_buf_free() it
    h         receives the text height that goes with it
    err       receives the reason on failure
    returns   1 on success
 */
int memo_cover(const MemoSet* disc, const MemoCover* cover, MsgBuf* pic, int* h, char* err);

/*
    draws the screen the game shows for a page

    m         pages
    pic       picture TIM
    clut      16 colours of the text images
    page      page number, 0 is the title
    rgb       receives MSG_SCREEN_W * MSG_SCREEN_H * 3 bytes
 */
void memo_preview(const Memo* m, const MsgBuf* pic, const unsigned short* clut, int page, unsigned char* rgb);

/*
    creates a memo and writes FILES.TIM, MEMO_TABLES.TXT and the memo's text file MEMO_nn.TXT (the input
    of memo_run) to outdir. A FILES.TIM that outdir already
    holds is the one added to, so that several memos can be made in turn; the disc is the source
    otherwise.

    root      disc folder
    outdir    existing folder outside any disc folder
    stage     stage font of the second glyph page, 1..7
    lang      MSG_LANG_ of the text
    slot      document number to replace, or the next free one
    cover     picture choice
    title     title text
    body      page text
    report    receives a summary (cap bytes)
    err       receives the reason on failure
    returns   1 on success
 */
int memo_export(const char* root, const char* outdir, int stage, int lang, int slot, const MemoCover* cover,
                const char* title, const char* body, char* report, int cap, char* err);

/*
    memo_export of a memo text file: lines "file n", "picture none|n|<image>", "height n", "stage n",
    "language english|japanese|italian", then "title:" and "text:" with the lines that follow them

    spec      the text of the file, UTF-8
    root      disc folder
    outdir    output folder
    lang      MSG_LANG_ used when the file names none
    report    receives a summary (cap bytes)
    err       receives the reason on failure
    returns   1 on success
 */
int memo_run(const char* spec, const char* root, const char* outdir, int lang, char* report, int cap, char* err);

#endif      // MSG_MEMO_H
