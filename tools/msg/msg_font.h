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
    The message fonts of a disc and a 320x240 rendering of a message as MOJIDISP.C draws it. The glyphs
    are read from the user's disc at run time: page 0 is the first 256x256 of COMMON\DATA\TEX.TIM, page 1
    is COMMON\DATA\ST<stage>_FONT.TIM. The item names and branch options a message refers to come from
    the executable.

    The Italian, German, French and Spanish builds draw the strings of MSG_LANG_ITALIAN from COMMON\DATA\TEX_PAL.TIM instead of
    TEX.TIM: cells 8 pixels wide and 14 high, 18 to a row, always at a fixed advance of 8 pixels.
*/

#ifndef MSG_FONT_H
#define MSG_FONT_H

#include "msg_core.h"

#define MSG_SCREEN_W    320
#define MSG_SCREEN_H    240
#define MSG_ROOM_X      34
#define MSG_ROOM_Y      185
#define MSG_PLACES      3       /* most screen positions kept for one entry */

/* one position the game prints an entry at */
typedef struct
{
    int x;
    int y;
    int color;                  /* palette number the string starts in */
} MsgPlace;

/* how the game prints one entry, taken from the callers of the MOJIDISP.C printers */
typedef struct
{
    int n;                      /* places used; 0 when no code prints the entry */
    MsgPlace at[MSG_PLACES];
    int prop;                   /* attribute bit 0x4000: widths from Prop_tbl */
    int mark_x;                 /* wait marker of a {page}: x, and y below the message */
    int mark_dy;
    const char* note;           /* the caller, and what else it does with the entry */
} MsgShow;

typedef struct
{
    unsigned char page[2][256 * 256];   /* palette indices */
    unsigned short clut[19][16];        /* rows of TEX.TIM's palette block; colour n is row 2n */
    unsigned char pal[256 * 256];       /* page 0 of TEX_PAL.TIM, when the disc has one */
    unsigned short pal_clut[19][16];
    int have_pal;
    int stage;
} MsgFont;

typedef struct
{
    int lang;                   /* picks the branch option strings */
    int prop;                   /* proportional widths */
    int kind;                   /* MSG_DRAW_ of msg_text.h */
    int color;
    int mark_x;
    int mark_dy;
    int x;
    int y;
    int page;                   /* which page of the message to draw */
    const MsgTable* names;      /* item names for {item}, or NULL */
    int item;                   /* the current item, drawn for {item} */
    const MsgTable* branch;     /* branch option strings, or NULL */
} MsgDrawOpt;

typedef struct
{
    int pages;
    int lines;                  /* lines of the page drawn */
    int max_lines;              /* over all pages */
    int max_right;              /* rightmost pixel column used on any page, exclusive */
    int branch;                 /* the branch byte of the page drawn, or -1 */
    int wait;                   /* the page drawn ends in {page}: the game blinks its wait marker */
} MsgLayout;

/* where and how entry of t is printed */
void msg_show(const MsgTable* t, int entry, MsgShow* s);

/* fills the position, width and renderer fields of opt from place number at of s (the room position when s has none) */
void msg_show_opt(const MsgTable* t, int entry, const MsgShow* s, int at, MsgDrawOpt* opt);

/*
    Lays body out at every position of the entry. Returns the number of warnings written to msg (at most
    two): a line past the right edge, a line below the bottom, a Memory Card name wider than its column.
*/
int msg_layout_check(const MsgTable* t, int entry, const unsigned char* body, int n, char msg[2][160]);

/* stage 1..7; TEX_PAL.TIM is read when the disc has it */
int msg_font_load(MsgFont* f, const char* root, int stage, char* err);

/*
    Lays out body[0..n) and, when f and rgb are given, draws page opt->page over what rgb
    (MSG_SCREEN_W * MSG_SCREEN_H * 3 bytes) holds.
*/
void msg_draw(const MsgFont* f, const unsigned char* body, int n, const MsgDrawOpt* opt,
              unsigned char* rgb, MsgLayout* info);

/* the PNG file of an RGB image, each pixel repeated scale times each way */
void msg_png(const unsigned char* rgb, int w, int h, int scale, MsgBuf* out);

#endif      /* MSG_FONT_H */
