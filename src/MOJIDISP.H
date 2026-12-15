/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MOJIDISP.H
 */

#ifndef MOJIDISP_H
#define MOJIDISP_H

#include "TYPES.H"

#define MessageFlag(mask)           (Moji.Mess_flg & (mask))     // bits of mask (MESS_ON, MESS_*) set in Moji.Mess_flg
#define pMessageFlag(mask)          (pMoji->Mess_flg & (mask))   // MessageFlag through the local alias pMoji

#define MOJI_PRI_FRONT      0               // attribute bits 0-2, lower covers higher; in front of all text: choice cursor, memory card marks
#define MOJI_PRI_TEXT       2               // ordinary text of the game and menu code
#define MOJI_PRI_MESSAGE    3               // message window: text, choice labels, next-page mark
#define MOJI_PRI_UNDER      4               // under MOJI_PRI_TEXT: grey copy of a line being typed out
#define MOJI_PRI_BACK       6               // furthest back in use: item names
#define MOJI_PRI_MASK       0x07            // priority bits
#define MOJI_PRI_FIELD      0x0F            // bits 0-3: mess_trans uses priority 3 when all are clear

#define MOJI_COL(c)         ((c) << 4)      // text draw attribute bits 4-7: colour, PRINT_* (mess_trans does not read it)
#define MOJI_COL_MASK       0xF0            // colour bits
#define MOJI_FONT14         (1 << 9)        // Print_main only: 14-dot font, added by Print14
#define MOJI_PROPORTIONAL   (1 << 14)       // proportional spacing from Prop_tbl

#define BRANCH_NO_MASK      0x0F            // branch byte (0xFB text code operand), bits 0-3: entry of Branch_tbl / Branch_u_tbl
#define BRANCH_SE_NOT_FIRST (1 << 5)        // confirm plays a sound, except for the first entry
#define BRANCH_SE           (1 << 6)        // confirm plays a sound
#define BRANCH_AT_TEXT_END  (1 << 7)        // entries drawn where the text ended; else on the second text line from the table's Mess_ofs

#define MSG_OP_GLYPH_EE         0xEE    // text code: the next byte is a glyph of set 0xEE
#define MSG_OP_GLYPH_EF         0xEF    // the next byte is a glyph of set 0xEF
#define MSG_OP_GLYPH_F0         0xF0    // the next byte is a glyph of set 0xF0
#define MSG_OP_FIRST            0xEE    // lowest control code; smaller non-zero bytes are glyphs
#define MSG_OP_NO_GLYPH         0xF5    // nothing drawn
#define MSG_OP_HALF_SPACE       0xF6    // half a cell of space (Mess_print)
#define MSG_OP_NAME_END         0xF7    // end of an item name
#define MSG_OP_ITEM             0xF8    // item name; operand: item id, 0 = Moji.Mess_item
#define MSG_OP_COLOR            0xF9    // operand: text colour
#define MSG_OP_SPEED            0xFA    // operand: character delay * 2; 0: skip to the next SPEED code, whose operand follows
#define MSG_OP_BRANCH           0xFB    // choice; operand: branch byte, BRANCH_*
#define MSG_OP_NEWLINE          0xFC    // next line
#define MSG_OP_PAGE             0xFD    // next page; operand: pause length, 0 = wait for confirm
#define MSG_OP_END              0xFE    // end of message; operand: close delay, 0 = wait for a button

#define MESS_R0_INIT            0       // MOJIDISP Mess_r_no0: set up the message
#define MESS_R0_TEXT            1       // reveal the text
#define MESS_R0_KEY_WAIT        2       // page end, wait for confirm
#define MESS_R0_PAUSE           3       // page end, timed pause
#define MESS_R0_BRANCH          4       // choice
#define MESS_R0_END_KEY         5       // message end, wait for confirm or cancel
#define MESS_R0_END_TIMED       6       // message end, close after a delay

#define MESS_POS(x, y)      ((x) | ((y) << 16))    // Mess_set Pos_xy: left x, top y; used only without a MESS_PRESET_*

#define MESS_PRESET_MASK    (3 << 8)        // Mess_set Attr bits 8-9: preset sets position and draw attribute, Pos_xy ignored
#define MESS_PRESET_TBL     (1 << 8)        // mess_tbl message
#define MESS_PRESET_SUB     (2 << 8)        // mess_sub message (no caller)
#define MESS_PRESET_ROOM    (3 << 8)        // room message
#define MESS_ATTR_ROOM_PROP (1 << 0)        // MESS_PRESET_ROOM only: proportional spacing

#define MESS_SRC_MASK       (3 << 10)       // Mess_set Attr bits 10-11 without a preset: kind of Mess_no
#define MESS_SRC_TBL        (0 << 10)       // index into mess_tbl
#define MESS_SRC_SUB        (1 << 10)       // index into mess_sub; also lowers the next-page mark
#define MESS_SRC_ROOM       (2 << 10)       // index into the room's message table
#define MESS_SRC_PTR        (3 << 10)       // text pointer
#define MESS_ATTR_SEL_SE    (1 << 13)       // confirming a branch choice plays a sound
#define MESS_ATTR_SPEEDUP   (1 << 15)       // holding confirm or cancel speeds up the text

#define MessageSet(x, y, attr, no, stop)    Mess_set(MESS_POS(x, y), attr, no, stop)    // Mess_set with x, y as position

typedef struct BRANCH_TBL
{
    UCHAR Select_num;   // number of selectable entries
    UCHAR Mess_ofs;     // x of the first entry without BRANCH_AT_TEXT_END
    UCHAR Skip_size;    // x spacing between entries
    UCHAR Home_pos;     // 0 in every table row, not read
    USHORT Str_no;      // first entry's string pair: entry i uses branch_ofs[(Str_no + i) * 2 + Mode]; with LOCALE_TEX_PAL
                        // one string per entry: branch_ofs[Str_no + i + Mode]
} BRANCH_TBL;

typedef struct MOJIDISP
{
    DR_MODE Moji_mode[2][16];   // draw mode primitives, two per priority slot, double buffered
    SPRT Prim_sprt[2][256];     // 14-dot glyph sprites, double buffered
    SPRT_8 Prim_sprt_8[2][384]; // 8-dot glyph sprites, double buffered
    SPRT* pSprt_keep;           // next free sprite in the current Prim_sprt buffer
    SPRT_8* pSprt_8_keep;       // next free sprite in the current Prim_sprt_8 buffer
    UCHAR Moji_buff[768];       // queued Print_main packets (x, y, attribute, string)
    UCHAR* pBuff_ptr;           // write position in Moji_buff
    UCHAR Mess_flg;             // MESS_ON and MESS_* (flag\FLAG_MESSAGE.H)
    UCHAR Mess_r_no0;           // Mess_disp state
    UCHAR Mess_type;            // nonzero: holding confirm or cancel speeds up the text
    UCHAR Mess_item;            // item id used when an item name code carries id 0
    UCHAR Mess_wait;            // reload value of Mess_time between text steps
    SCHAR Mess_time;            // countdown to the next text step or timeout; also times the cursor blink
    UCHAR Mcol_init;            // Mcol_next when text resumes, not read
    UCHAR Mcol_next;            // operand of the last 0xF9 (colour) code
    UCHAR* Mess_top;            // start of the displayed text
    UCHAR* Mess_end;            // end of the text revealed so far
    UCHAR* Mess_svp;            // position of the last 0xF8 item name code, to resume after the name
    USHORT Mess_pos_x;          // x where mess_trans stopped, read by Branch_disp
    USHORT Mess_pos_y;          // y of the current text line
    USHORT Pos_x_def;           // message left x
    USHORT Pos_y_def;           // message top y
    USHORT Mess_attr;           // draw attribute
    SCHAR Timer;                // frames before a branch prompt accepts confirm
    UCHAR dummy0;               // not used
    ULONG Stop_keep;            // G.Stop_flg saved when the message was set
    ULONG Stop_data;            // bits ORed into G.Stop_flg when the message starts
} MOJIDISP;

typedef struct
{
    SHORT X;        // text x
    SHORT Y;        // text y
    USHORT Attr;    // MOJI_PRI_*, MOJI_COL, bit 8 semi-transparent, MOJI_FONT14, MOJI_PROPORTIONAL
} MOJI_ENTRY;

typedef LONG (*PRINT14_VA)(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr, ...);   // Print14 called with extra printf-style arguments

extern SCHAR Prop_tbl[174];
extern MOJIDISP Moji;

/*
    queues a string for this frame in the 8-dot font

    x, y      text position
    c         colour, PRINT_*
    p         draw priority, MOJI_PRI_*
    pPtr      string
    returns   what Print_main returns
 */
#ifdef MOJIDISP_TU_ALT_DECL
INT Print8();
#else
LONG Print8(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr);
#endif

/*
    queues a string for this frame in the 14-dot font (Print8 plus MOJI_FONT14)

    x, y      text position
    c         colour, PRINT_*
    p         draw priority, MOJI_PRI_*
    pPtr      string
    returns   what Print_main returns
 */
LONG Print14(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr);

/*
    printf-style formatter behind Print8/Print14: appends a packet (x, y, attr,
    expanded string) to Moji_buff. Handles %%, %s, %c and %d with an optional
    width; every conversion, %% included, consumes an argument. %d pads on the
    left, a width too small cuts off low digits. Any other conversion character
    corrupts the read cursor. Not bounds-checked.

    x, y      text position
    attr      MOJI_PRI_*, MOJI_COL, MOJI_FONT14, MOJI_PROPORTIONAL
    pSave     address of the format pointer; variadic arguments follow it
    returns   expanded length; none for an empty format or at 0x2C0 queued bytes
 */
LONG Print_main(ULONG x, ULONG y, ULONG attr, UCHAR** pSave);

/*
    starts a message and sets STAT_PL_BUSY; Mess_disp then shows it. With
    SYS_WESTERN_VER set and SYS_JAPAN_VER clear, table and room text come from
    the alternate source (mess_u_data, mess_sub_u_data, pMessage_sub) with
    MOJI_PROPORTIONAL set; with LOCALE_TEX_PAL it is never set.

    Pos_xy       MESS_POS(x, y); ignored with a MESS_PRESET_*
    Attr         MESS_PRESET_*, or MESS_SRC_*, MESS_ATTR_* and draw attribute
    Mess_no      message index, or the text pointer with MESS_SRC_PTR
    Stop_data    bits ORed into G.Stop_flg when the message starts
    returns      0, or -1 (nothing changed) if a message is already active
 */
#ifdef SCE_AT_TU_MESS_SET_ALT_DECL
LONG Mess_set(ULONG Pos_xy, ULONG Attr, ULONG Mess_no, ULONG Stop_data);
#else
LONG Mess_set(ULONG Pos_xy, USHORT Attr, ULONG Mess_no, ULONG Stop_data);
#endif

/*
    per-frame text driver: runs Mess_disp while a message is active, turns the
    queued Print8/Print14 packets into sprites, then clears Moji_buff
 */
VOID Moji_trans_main(VOID);

/*
    steps the active message through its text, waits and branch prompts, then
    draws the revealed text with mess_trans. Delays double when Main.Vloop is 0.
    Codes 0xF1-0xF4, 0xF6 and 0xFF have no case in the text scan: endless loop.
    Mess_r_no0: 0 start (clears STAT_PL_BUSY, ORs Stop_data into G.Stop_flg),
    runs on into 1 reveal text; 2 wait for confirm; 3 timed pause; 4 branch
    prompt; 5 hold until confirm or cancel; 6 hold until timeout (5 and 6 close
    the message)

    pMoji     message state, &Moji
 */
VOID Mess_disp(MOJIDISP* pMoji);

/*
    draws a branch prompt; KEY_PREV and KEY_NEXT move the cursor, wrapping.
    Confirm, once Timer has run out, clears MESS_ON, restores G.Stop_flg, leaves
    the choice in Mess_flg under MESS_CHOICE and, with MESS_ATTR_SEL_SE, BRANCH_SE
    or BRANCH_SE_NOT_FIRST, plays SOUND_CORE_CANCEL for option 1, else
    SOUND_CORE_CONFIRM (silent for option 0 with BRANCH_SE_NOT_FIRST).

    pMoji     message state, &Moji
    pBtbl     branch table row: option count, x offset and spacing
    Flg       branch byte, BRANCH_*
    Mode      0 or 1: string of each branch_ofs pair; 1 = proportional spacing
 */
VOID Branch_disp(MOJIDISP* pMoji, BRANCH_TBL* pBtbl, ULONG Flg, ULONG Mode);

/*
    returns the name glyph string of an item: from namelist_u_data with the
    alternate text source, else namelist_data. If the item's Item_attribute is
    nonzero and that bit of SaveData.Item_c_flg is set, name number
    ITEM_NAME_ALT_TOP + Item_attribute is returned instead.

    Item_id   item id, not range-checked
 */
UCHAR* name_ptr_set(UCHAR Item_id);

/*
    converts the text from Mess_top to Mess_end into 14-dot glyph sprites for
    this frame, applying line break, colour and item name codes, and leaves the
    final x and line y in Mess_pos_x/Mess_pos_y. 0xFA, 0xFD and 0xFE reset only
    Mess_pos_y, not the draw position; 0xF5 advances 14 pixels without drawing.
    A sprite cursor already at the buffer end on entry is not caught. With
    LOCALE_TEX_PAL the glyph cells and advances are 8 pixels wide.

    pMoji     message state, &Moji
 */
VOID mess_trans(MOJIDISP* pMoji);

/*
    draws an item name in the 14-dot font; the string comes from name_ptr_set and
    ends at code 0xF7. A sprite cursor already at the buffer end on entry is not
    caught. With LOCALE_TEX_PAL the glyphs are 8 pixels wide and
    MOJI_PROPORTIONAL is ignored.

    Pos_x     x of the first glyph
    Pos_y     y of the glyphs
    Attr      priority in bits 0-2 (0 becomes 3), colour in bits 4-5,
              MOJI_PROPORTIONAL
    Item_id   item id for name_ptr_set
 */
VOID Name_disp(LONG Pos_x, LONG Pos_y, ULONG Attr, ULONG Item_id);

/*
    draws a message string ending at code 0xFE in the 14-dot font (branch option
    labels among others). 0xF5 is skipped, 0xF6 advances 7 pixels. Ending on a
    0xF7 code does not save Moji.pSprt_keep, so later text reuses the sprites. A
    sprite cursor already at the buffer end on entry is not caught. With
    LOCALE_TEX_PAL 0xF6 advances 4 and MOJI_PROPORTIONAL is ignored.

    Pos_x     x of the first glyph
    Pos_y     y of the glyphs
    pMess     string
    Attr      priority bits 0-2 (0 used as is), colour bits 4-7, MOJI_PROPORTIONAL
 */
VOID Mess_print(ULONG Pos_x, ULONG Pos_y, UCHAR* pMess, ULONG Attr);

/*
    turns every queued Moji_buff packet into sprites: MOJI_FONT14 packets go to
    moji_trans_14, the others to moji_trans_8. Does not clear the buffer.

    pMoji     message state, &Moji
 */
VOID moji_trans_main(MOJIDISP* pMoji);

/*
    converts one queued packet into 8-dot glyph sprites, skipping spaces; the
    first string byte is processed even if it is the NUL

    pBuff0    packet attribute halfword
    Pos       x | y << 16
    pMoji     message state, &Moji
    returns   address of the next packet; pMoji->pBuff_ptr if the sprite buffer
              is already full (computed from the unfinished position if it
              fills during the string)
 */
UCHAR* moji_trans_8(UCHAR* pBuff0, ULONG Pos, MOJIDISP* pMoji);

/*
    14-dot counterpart of moji_trans_8: a character code selects its cell in an
    18-column sheet; MOJI_PROPORTIONAL spaces codes 36-122 through Prop_tbl
    (indexed from 36) and spaces. With LOCALE_TEX_PAL the cells are 8 pixels
    wide and MOJI_PROPORTIONAL is ignored.

    pBuff0    packet attribute halfword
    Pos       x | y << 16
    pMoji     message state, &Moji
    returns   as moji_trans_8
 */
UCHAR* moji_trans_14(UCHAR* pBuff0, ULONG Pos, MOJIDISP* pMoji);

/*
    clears the 768-byte Moji_buff and resets its write pointer
 */
VOID Moji_buff_init(VOID);

/*
    sets up every draw mode pair (texture pages at x 768 and 832, y 256)
    and the tag and colour/code words of all glyph sprites, then calls
    Moji_buff_init and Moji_mode_init
 */
VOID Moji_init(VOID);

/*
    links the current buffer's 8 draw mode pairs into the 8 entries of G.Ot0 and
    rewinds both sprite cursors to the start of that buffer
 */
VOID Moji_mode_init(VOID);

#endif      // MOJIDISP_H
