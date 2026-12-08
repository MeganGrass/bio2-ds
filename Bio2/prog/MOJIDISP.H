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

#include "DEF\TYPES.H"

struct tagBRANCH_TBL
{
    UCHAR Select_num;  // number of selectable entries
    UCHAR Mess_ofs;    // x of the first entry without BRANCH_AT_TEXT_END
    UCHAR Skip_size;   // x spacing between entries
    UCHAR Home_pos;    // 0 in every table row; no reader found
    USHORT Str_no;     // first entry's string pair: entry i uses branch_ofs[(Str_no + i) * 2 + Mode];
                       // with LOCALE_TEX_PAL, one string per entry: branch_ofs[Str_no + i + Mode]
};

struct tagMOJIDISP
{
    DR_MODE Moji_mode[2][16];   // text draw mode primitives, double buffered
    SPRT Prim_sprt[2][256];     // 14-dot glyph sprite primitives, double buffered
    SPRT_8 Prim_sprt_8[2][384]; // 8x8 glyph sprite primitives, double buffered (0x1800 bytes per buffer)
    SPRT* pSprt_keep;           // current write position in Prim_sprt
    SPRT_8* pSprt_8_keep;       // current write position in Prim_sprt_8
    UCHAR Moji_buff[768];       // queued text packets (x, y, attribute, string) from Print_main
    UCHAR* pBuff_ptr;           // current write position in Moji_buff
    UCHAR Mess_flg;             // message display state, MESS_ON and MESS_FLG_* (def\FLAG.H)
    UCHAR Mess_r_no0;           // Mess_disp state number
    UCHAR Mess_type;            // nonzero: holding confirm or cancel speeds up the text
    UCHAR Mess_item;            // item id used when the text's item name code carries id 0
    UCHAR Mess_wait;            // reload value for Mess_time between text steps
    SCHAR Mess_time;            // countdown to the next text step or timeout; also times the cursor blink
    UCHAR Mcol_init;            // set from Mcol_next when text resumes; no reader found
    UCHAR Mcol_next;            // operand of the last 0xF9 (color) code
    UCHAR* Mess_top;            // start of the displayed message text
    UCHAR* Mess_end;            // end of the text revealed so far
    UCHAR* Mess_svp;            // position of the last 0xF8 item name code, used to resume after the name
    USHORT Mess_pos_x;          // x where mess_trans stopped; read by Branch_disp
    USHORT Mess_pos_y;          // current text line y
    USHORT Pos_x_def;           // message left x
    USHORT Pos_y_def;           // message top y
    USHORT Mess_attr;           // message draw attribute flags
    SCHAR Timer;                // frames before a branch prompt accepts confirm
    UCHAR dummy0;               // no use found
    ULONG Stop_keep;            // G.Stop_flg saved when the message was set
    ULONG Stop_data;            // bits ORed into G.Stop_flg when the message starts
};

// Layout of the header of each Moji_buff packet: SHORT X at +0, SHORT Y at +2, USHORT Attr
// at +4; character codes follow from +6. Print_main writes these fields and moji_trans_main
// and its callees read them through raw pointers; no code uses this type.
typedef struct
{
    SHORT X;    // text X position
    SHORT Y;    // text Y position
    USHORT Attr;    // MOJI_PRI, MOJI_COL, bit 8 semi-transparent, MOJI_FONT14, MOJI_PROPORTIONAL
} MOJI_ENTRY;

typedef LONG (*PRINT14_VA)(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr, ...);   // Print14 called with extra printf-style args

extern SCHAR Prop_tbl[174];           // per-glyph {left trim, width} pairs for the 14-dot font
extern MOJIDISP Moji;                 // message/glyph display state

// text draw attribute: Mess_print, Name_disp, tagMOJIDISP.Mess_attr and the Print_main attribute word
#define MOJI_PRI(n)         (n)             // bits 0-2: draw priority
#define MOJI_PRI_MASK       0x07            // the priority bits
#define MOJI_PRI_FIELD      0x0F            // bits 0-3: when all are clear mess_trans uses priority 3
#define MOJI_COL(c)         ((c) << 4)      // bits 4-7: colour, PRINT_* (mess_trans does not read it)
#define MOJI_COL_MASK       0xF0            // the colour bits
#define MOJI_FONT14         (1 << 9)        // Print_main only: 14-dot font, added by Print14
#define MOJI_PROPORTIONAL   (1 << 14)       // proportional spacing from Prop_tbl

// branch byte, the operand of the 0xFB text code ({brn_0xnn} in data\message), passed to Branch_disp
#define BRANCH_NO_MASK      0x0F            // bits 0-3: entry of Branch_tbl / Branch_u_tbl
#define BRANCH_SE_NOT_FIRST (1 << 5)        // confirm plays a sound, but none when the first entry is chosen
#define BRANCH_SE           (1 << 6)        // confirm plays a sound
#define BRANCH_AT_TEXT_END  (1 << 7)        // draw the entries where the text ended, otherwise on the second text line at the table's Mess_ofs x

// Mess_set Pos_xy: message left x and top y; used only when Attr has no MESS_PRESET_*
#define MESS_POS(x, y)      ((x) | ((y) << 16))

// Mess_set Attr, preset (bits 8-9): the preset gives the position and draw attribute and Pos_xy is ignored;
// of the other bits only MESS_ATTR_ROOM_PROP is read, by MESS_PRESET_ROOM
#define MESS_PRESET_MASK    (3 << 8)
#define MESS_PRESET_TBL     (1 << 8)        // mess_tbl message
#define MESS_PRESET_SUB     (2 << 8)        // mess_sub message (no caller)
#define MESS_PRESET_ROOM    (3 << 8)        // room message
#define MESS_ATTR_ROOM_PROP (1 << 0)        // with MESS_PRESET_ROOM only: proportional spacing

// Mess_set Attr without a preset: where Mess_no points (bits 10-11) and behaviour flags
#define MESS_SRC_MASK       (3 << 10)
#define MESS_SRC_TBL        (0 << 10)       // Mess_no indexes mess_tbl
#define MESS_SRC_SUB        (1 << 10)       // Mess_no indexes mess_sub; the bit also lowers the next-page mark
#define MESS_SRC_ROOM       (2 << 10)       // Mess_no indexes the room's message table
#define MESS_SRC_PTR        (3 << 10)       // Mess_no is the text pointer
#define MESS_ATTR_SEL_SE    (1 << 13)       // confirming a branch choice plays a sound
#define MESS_ATTR_SPEEDUP   (1 << 15)       // holding confirm or cancel speeds up the text

// the status screens' item messages
#define MESS_ATTR_STATUS    (MESS_ATTR_SPEEDUP | MOJI_PROPORTIONAL | MESS_ATTR_SEL_SE | MESS_SRC_SUB)

/*
    queue a string for this frame in the 8-dot font: passes c << 4 | p (colour,
    draw priority) to Print_main as the attribute word, adding no font flag, and
    returns what Print_main returns
 */
#ifdef MOJIDISP_TU_ALT_DECL
INT Print8();
#else
LONG Print8(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr);
#endif

/*
    queue a string for this frame in the 14-dot font: differs from Print8 only in
    adding MOJI_FONT14 to the attribute word, which selects the 14-dot glyph set;
    returns what Print_main returns
 */
LONG Print14(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr);

/*
    shared printf-style formatter behind Print8/Print14. pSave is the address of
    the format pointer argument; the variadic arguments are read from the words
    after it. appends a Moji_buff packet (x, y, attribute halfwords, expanded
    string, NUL) and returns the expanded length without the NUL. handles %%, %s,
    %c and %d with an optional decimal width; every one, %% included, consumes
    an argument. %d pads with spaces on the left; a nonzero width too small for
    the digits (plus the '-' of a negative value) cuts off low digits, and a
    negative value with width 1 prints only the '-'. any other conversion
    character sets the read cursor to a small integer (the earlier argument
    count) instead of a position in the string. there is no return value for an
    empty format string or when the write pointer is already 0x2C0 or more bytes
    into the buffer; the string length is not bounds-checked
 */
LONG Print_main(ULONG x, ULONG y, ULONG attr, UCHAR** pSave);

/*
    start a message: returns -1 and changes nothing if one is active, else sets it
    up, saves G.Stop_flg, sets STAT_PL_BUSY and returns 0. a MESS_PRESET_* in
    Attr picks a preset position (Pos_xy is ignored), draw attribute and text
    table; with MESS_PRESET_ROOM, MESS_ATTR_ROOM_PROP also turns on proportional
    spacing; presets always let confirm/cancel speed up the text. without a
    preset, Pos_xy is the position (MESS_POS), Attr becomes the draw attribute,
    MESS_ATTR_SPEEDUP enables the speed-up and MESS_SRC_* says what Mess_no is.
    with SYS_ALT_DATA_SET set and SYS_ALT_DEATH_FX clear, table and room text
    come from the alternate source (mess_u_data, mess_sub_u_data, pMessage_sub)
    and MOJI_PROPORTIONAL is set; a caller-supplied text pointer is not
    switched. Stop_data is ORed into G.Stop_flg when Mess_disp starts the
    message. with LOCALE_TEX_PAL proportional spacing is never set:
    MOJI_PROPORTIONAL is left out of the preset attributes and cleared from Attr
    for MESS_SRC_TBL and MESS_SRC_SUB (MESS_SRC_ROOM keeps Attr as given), and
    MESS_ATTR_ROOM_PROP has no effect
 */
LONG Mess_set(ULONG Pos_xy, USHORT Attr, ULONG Mess_no, ULONG Stop_data);

/*
    per-frame text driver: runs Mess_disp while a message is active, turns the
    queued Print8/Print14 packets into sprites, then clears Moji_buff
 */
VOID Moji_trans_main(VOID);

/*
    state machine that steps the queued message through its text, waits and branch
    prompts. Mess_r_no0 selects the state: 0 starts a new message (clearing
    STAT_PL_BUSY and ORing Stop_data into G.Stop_flg) and runs on into 1, which
    reveals more text each time Mess_time runs out until a control code asks for
    a key wait, a timed pause, a branch prompt or the end of the message. 2 waits
    for the confirm key (blinking the next-page mark) and 3 holds a timed pause;
    both then make the saved position the new start of the displayed text. 4 runs
    a branch prompt, 5 holds the message on screen until confirm or cancel, 6
    holds it until a timeout. except on the frame where state 5 or 6 closes the
    message, the revealed text is then drawn with mess_trans. when Main.Vloop is
    0 the delays are doubled, and the first delay after a timed pause is doubled
    again because Mess_wait is already scaled. the text scan has no case for
    codes 0xF1-0xF4, 0xF6 and 0xFF and would loop forever on one
 */
VOID Mess_disp(MOJIDISP* pMoji);

/*
    draw a branch selection prompt (blinking cursor and option labels) and handle
    its input: KEY_PREV and KEY_NEXT move the cursor among pBtbl->Select_num
    options, wrapping. once pMoji->Timer has run out, confirm clears
    MESS_ON, restores G.Stop_flg and returns without drawing; the chosen
    option stays in Mess_flg under MESS_FLG_SEL_MASK. Flg is the branch byte
    (BRANCH_*). confirm plays a sound only with MESS_ATTR_SEL_SE in Mess_attr,
    BRANCH_SE or BRANCH_SE_NOT_FIRST: SOUND_CORE_CANCEL for option 1, otherwise
    SOUND_CORE_CONFIRM, except that option 0 is silent with BRANCH_SE_NOT_FIRST.
    BRANCH_AT_TEXT_END places the options at Mess_pos_x/Mess_pos_y. Mode (0 or 1)
    picks the string of each branch_ofs pair, and Mode 1 turns on proportional
    spacing. with LOCALE_TEX_PAL there is one
    string per option, the cursor sits 8 pixels left of it, Mode is 0 and the
    spacing is fixed
 */
VOID Branch_disp(MOJIDISP* pMoji, BRANCH_TBL* pBtbl, ULONG Flg, ULONG Mode);

/*
    return the name glyph string for Item_id, from namelist_u_data when the
    alternate text source is selected, else namelist_data. if the item's
    Item_attribute is nonzero and that bit of SaveData.Item_c_flg is set, returns
    name number ITEM_NAME_ALT_TOP + Item_attribute instead. Item_id indexes Item_data_tbl
    without a range check
 */
UCHAR* name_ptr_set(UCHAR Item_id);

/*
    convert the message text from Mess_top to Mess_end into 14-dot glyph sprites
    for the current frame, applying line break, colour and item name codes, and
    leave the final x and line y in Mess_pos_x/Mess_pos_y. 0xFA, 0xFD and 0xFE
    reset only Mess_pos_y, not the draw position, and 0xF5 advances 14 pixels
    without drawing. a sprite cursor already at the bank end on entry is not
    caught. with LOCALE_TEX_PAL the glyph cells and advances are 8 pixels wide
 */
VOID mess_trans(MOJIDISP* pMoji);

/*
    draw an item name with the 14-dot font; the string comes from name_ptr_set and
    ends at code 0xF7. Attr bits 0-2 are the draw priority (0 is replaced by 3),
    bits 4-5 the colour, MOJI_PROPORTIONAL proportional spacing. a sprite cursor already at
    the bank end on entry is not caught. with LOCALE_TEX_PAL the glyphs are 8 pixels
    wide and MOJI_PROPORTIONAL is ignored
 */
VOID Name_disp(LONG Pos_x, LONG Pos_y, ULONG Attr, ULONG Item_id);

/*
    draw a message string ending at code 0xFE with the 14-dot font (used for
    branch option labels, among others). Attr bits 0-2 are the draw priority,
    bits 4-7 the colour, MOJI_PROPORTIONAL proportional spacing; 0xF5 is skipped and 0xF6
    advances 7 pixels. a 0xF7 code also ends the string, but that return does not
    save Moji.pSprt_keep, so later text reuses the sprites. a sprite cursor
    already at the bank end on entry is not caught. with LOCALE_TEX_PAL the glyphs are
    8 pixels wide, 0xF6 advances 4 and MOJI_PROPORTIONAL is ignored
 */
VOID Mess_print(ULONG Pos_x, ULONG Pos_y, UCHAR* pMess, ULONG Attr);

/*
    turn every queued Moji_buff packet into sprites: a packet with MOJI_FONT14
    goes to moji_trans_14, any other to moji_trans_8. does nothing when the
    buffer is empty and does not clear it
 */
VOID moji_trans_main(MOJIDISP* pMoji);

/*
    convert one queued text packet into 8-dot glyph sprites at Pos (x | y << 16),
    skipping spaces. pBuff0 points at the packet's attribute halfword. returns the
    next packet's address, or pMoji->pBuff_ptr (the end of the queued text) if the
    sprite bank is already full. if the bank fills during the string, the returned
    address is computed from the unfinished position. the first string byte is
    processed even if it is the NUL
 */
UCHAR* moji_trans_8(UCHAR* pBuff0, ULONG Pos, MOJIDISP* pMoji);

/*
    14-dot counterpart of moji_trans_8: a character's code selects its cell in an
    18-column sheet, and MOJI_PROPORTIONAL turns on proportional spacing (codes
    0x24-0x7A, indexed into Prop_tbl from 0x24, and spaces). returns the same
    way, with the same bank-fills-midway and first-byte behaviour. with
    LOCALE_TEX_PAL the cells are 8 pixels wide and MOJI_PROPORTIONAL is ignored
 */
UCHAR* moji_trans_14(UCHAR* pBuff0, ULONG Pos, MOJIDISP* pMoji);

/*
    zero the 0x300-byte Moji_buff and reset its write pointer to the start
 */
VOID Moji_buff_init(VOID);

/*
    set up every draw-mode pair (texture pages at x 0x300 and 0x340, y 0x100) and
    the tag and colour/code words of all glyph sprites, then call Moji_buff_init
    and Moji_mode_init
 */
VOID Moji_init(VOID);

/*
    link the current buffer's first 8 draw-mode pairs, one pair per entry, into the
    8 entries of G.Ot0, and rewind both sprite cursors to the start of that
    buffer's banks
 */
VOID Moji_mode_init(VOID);

#endif // MOJIDISP_H
