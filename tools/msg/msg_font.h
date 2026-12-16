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
 *  tools\msg\msg_font.h
 */

/*
    Message fonts of a disc and a 320x240 rendering of a message as src\MOJIDISP.C draws it. Glyphs
    are read from the disc at run time: page 0 is the first 256x256 of COMMON\DATA\TEX.TIM, page 1 is
    COMMON\DATA\ST<stage>_FONT.TIM. Item names and branch options come from the executable.

    The Italian, German, French and Spanish builds draw MSG_LANG_ITALIAN strings from
    COMMON\DATA\TEX_PAL.TIM instead: cells 8 pixels wide and 14 high, 18 to a row, fixed advance of 8.
*/

#ifndef MSG_FONT_H
#define MSG_FONT_H

#include "msg_core.h"

#define MSG_SCREEN_W    320     /* rendering width */
#define MSG_SCREEN_H    240     /* rendering height */
#define MSG_ROOM_X      34      /* x of room messages */
#define MSG_ROOM_Y      185     /* y of room messages */
#define MSG_PLACES      3       /* most screen positions kept for one entry */

typedef struct
{
    int x;                      /* screen x */
    int y;                      /* screen y */
    int color;                 /* palette number the string starts in */
} MsgPlace;

typedef struct
{
    int n;                      /* places used; 0 when no code prints the entry */
    MsgPlace at[MSG_PLACES];
    int prop;                   /* attribute bit 0x4000: widths from Prop_tbl */
    int mark_x;                 /* x of the wait marker of a {page} */
    int mark_dy;                /* y of the wait marker, relative to the first line */
    const char* note;           /* the caller, and what else it does with the entry */
} MsgShow;

typedef struct
{
    unsigned char page[2][256 * 256];   /* palette indices */
    unsigned short clut[19][16];        /* rows of TEX.TIM's palette block; colour n is row 2n */
    unsigned char pal[256 * 256];       /* page 0 of TEX_PAL.TIM, when the disc has one */
    unsigned short pal_clut[19][16];
    int have_pal;               /* pal and pal_clut are loaded */
    int stage;                  /* stage of page 1 */
} MsgFont;

typedef struct
{
    int lang;                   /* picks the branch option strings */
    int prop;                   /* proportional widths */
    int kind;                   /* MSG_DRAW_ of msg_text.h */
    int color;                  /* palette number the message starts in */
    int mark_x;                 /* wait marker x */
    int mark_dy;                /* wait marker y, relative to y */
    int x;                      /* x of the first line */
    int y;                      /* y of the first line */
    int page;                  /* which page of the message to draw */
    const MsgTable* names;      /* item names for {item}, or NULL */
    int item;                   /* the current item, drawn for {item} */
    const MsgTable* branch;     /* branch option strings, or NULL */
} MsgDrawOpt;

typedef struct
{
    int pages;                  /* pages in the message */
    int lines;                 /* lines of the page drawn */
    int max_lines;              /* over all pages */
    int max_right;              /* rightmost pixel column used on any page, exclusive */
    int branch;                 /* the branch byte of the page drawn, or -1 */
    int wait;                   /* the page drawn ends in {page}: the game blinks its wait marker */
} MsgLayout;

/*
    describes where and how entry of t is printed

    t         message table
    entry     entry number
    s         receives the positions and attributes
 */
void msg_show(const MsgTable* t, int entry, MsgShow* s);

/*
    fills the position, width and renderer fields of opt from place number at of s (the room position
    when s has none)

    t         message table
    entry     entry number
    s         result of msg_show
    at        place number in s
    opt       receives the options
 */
void msg_show_opt(const MsgTable* t, int entry, const MsgShow* s, int at, MsgDrawOpt* opt);

/*
    lays body out at every position of the entry and reports a line past the right edge, a line below the
    bottom and a Memory Card name wider than its column

    t         message table
    entry     entry number
    body      message bytes
    n         length of body
    msg       receives the warnings
    returns   number of warnings written to msg (at most 2)
 */
int msg_layout_check(const MsgTable* t, int entry, const unsigned char* body, int n, char msg[2][160]);

/*
    loads the fonts of a stage; TEX_PAL.TIM is read when the disc has it

    f         receives the fonts
    root      disc root folder
    stage     1..7
    err       receives the error text
    returns   1 on success, 0 on failure
 */
int msg_font_load(MsgFont* f, const char* root, int stage, char* err);

/*
    lays out body[0..n) and, when f and rgb are given, draws page opt->page over the image in rgb

    f         fonts, or NULL to only lay out
    body      message bytes
    n         length of body
    opt       draw options
    rgb       MSG_SCREEN_W * MSG_SCREEN_H * 3 bytes, or NULL
    info      receives the layout
 */
void msg_draw(const MsgFont* f, const unsigned char* body, int n, const MsgDrawOpt* opt,
              unsigned char* rgb, MsgLayout* info);

/*
    lays out body[0..n) as msg_draw does and writes the palette index of every drawn texel

    f         fonts
    body      message bytes
    n         length of body
    opt       draw options; kind is MSG_DRAW_SET, color is not used
    idx       w * h bytes, or NULL to only lay out
    w         width of idx
    h         height of idx
    info      receives the layout
 */
void msg_draw_index(const MsgFont* f, const unsigned char* body, int n, const MsgDrawOpt* opt, unsigned char* idx,
                    int w, int h, MsgLayout* info);

/*
    writes the PNG file of an RGB image, each pixel repeated scale times each way

    rgb       w * h * 3 bytes
    w         width
    h         height
    scale     pixel repeat factor
    out       receives the file bytes
 */
void msg_png(const unsigned char* rgb, int w, int h, int scale, MsgBuf* out);

#endif      // MSG_FONT_H
