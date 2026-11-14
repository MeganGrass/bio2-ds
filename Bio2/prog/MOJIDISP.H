/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\MOJIDISP.H
 */

#ifndef MOJIDISP_H
#define MOJIDISP_H

#include "DEF\TYPES.H"
#include "DOOR.H"

struct tagBRANCH_TBL
{
    UCHAR Select_num;  // number of selectable entries
    UCHAR Mess_ofs;    // x position of the first entry (non-centered layout)
    UCHAR Skip_size;   // x spacing between entries
    UCHAR Home_pos;    // home position; unused
    USHORT Str_no;     // index into branch_ofs/branch_data for the first entry's strings
};

/*
    print a string with the 8-dot font
 */
LONG Print8(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr);

/*
    print a string with the 14-dot font
 */
LONG Print14(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr);

typedef LONG (*PRINT14_VA)(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr, ...);   // Print14 called with extra printf-style args

/*
    shared printf-style formatter behind Print8/Print14; writes a packet header plus the
    expanded string into the Moji text buffer and returns the printed length
 */
LONG Print_main(ULONG x, ULONG y, ULONG attr, UCHAR** pSave);

/*
    queue a message for display; fails if a message is already on screen
 */
LONG Mess_set(ULONG Pos_xy, USHORT Attr, ULONG Mess_no, ULONG Stop_data);

/*
    per-frame message driver; advances the active message and flushes the glyph buffer
 */
VOID Moji_trans_main(VOID);

/*
    state machine that steps the queued message through its text, waits and branch prompts
 */
VOID Mess_disp(MOJIDISP* pMoji);

/*
    draw a branch selection prompt and track the cursor/input for it
 */
VOID Branch_disp(MOJIDISP* pMoji, BRANCH_TBL* pBtbl, ULONG Flg, ULONG Mode);

/*
    look up the display name string for an item, accounting for its combined form
 */
UCHAR* name_ptr_set(UCHAR Item_id);

/*
    convert the queued message text into 14-dot glyph sprites for the current frame
 */
VOID mess_trans(MOJIDISP* pMoji);

/*
    draw an item name string with the 14-dot font
 */
VOID Name_disp(LONG Pos_x, LONG Pos_y, ULONG Attr, ULONG Item_id);

/*
    draw a plain message string with the 14-dot font
 */
VOID Mess_print(ULONG Pos_x, ULONG Pos_y, UCHAR* pMess, ULONG Attr);

/*
    walk the queued Moji_buff packets and dispatch each to moji_trans_8 or moji_trans_14
 */
VOID moji_trans_main(MOJIDISP* pMoji);

/*
    convert one queued text packet into 8-dot glyph sprites
 */
UCHAR* moji_trans_8(UCHAR* pBuff0, ULONG Pos, MOJIDISP* pMoji);

/*
    convert one queued text packet into 14-dot glyph sprites
 */
UCHAR* moji_trans_14(UCHAR* pBuff0, ULONG Pos, MOJIDISP* pMoji);

/*
    reset the Moji text buffer write pointer
 */
VOID Moji_buff_init(VOID);

/*
    one-time setup of the Moji text display state
 */
VOID Moji_init(VOID);

/*
    reset the per-frame drawing-mode table used by the message sprites
 */
VOID Moji_mode_init(VOID);

extern const UCHAR s_Moji_next_mark_80010a1c[8]; // blinking next-page mark string (Print14)
extern const UCHAR s_Moji_sel_cursor_80010a40[4]; // selection cursor string (Print14)

extern SCHAR msg_space[264];          // per-glyph {width, advance} pairs for the 14-dot font, then a branch-table block
extern UCHAR namelist_tbl_data[1276]; // item name glyph strings (normal text source)
extern USHORT namelist_tbl_ofs[140];  // byte offsets into namelist_tbl_data, one per item id
extern UCHAR namelist_u_data[1628];   // item name glyph strings (alternate text source)
extern USHORT namelist_u_ofs[140];    // byte offsets into namelist_u_data, one per item id
extern UCHAR mess_tbl_data[728];      // message box glyph strings (upper box, normal text source)
extern USHORT mess_tbl_ofs[24];       // byte offsets into mess_tbl_data
extern UCHAR mess_u_data[924];        // message box glyph strings (upper box, alternate text source)
extern USHORT mess_u_ofs[24];         // byte offsets into mess_u_data
extern UCHAR mess_sub_data[4828];     // message box glyph strings (lower box, normal text source)
extern USHORT mess_sub_ofs[116];      // byte offsets into mess_sub_data
extern UCHAR mess_etc_data[5920];     // message box glyph strings (lower box, alternate text source)
extern USHORT mess_etc_ofs[116];      // byte offsets into mess_etc_data
extern UCHAR branch_data[220];        // branch-prompt option glyph strings
extern USHORT branch_ofs[42];         // byte offsets into branch_data
extern CHAR ascii_tbl[2][17];         // ASCII digit glyph codes for Print_main's decimal formatting
extern MOJIDISP Moji;                 // message/glyph display state

#endif // MOJIDISP_H
