/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PC_SYS.H
 */

#ifndef PC_SYS_H
#define PC_SYS_H

#include <LIBGPU.H>
#include "DEF\TYPES.H"

struct tagSP_WORK
{
    USHORT Pos_x;    // sprite x position
    USHORT Pos_y;    // sprite y position
    USHORT W;        // sprite width
    USHORT H;        // sprite height
    UCHAR U;         // texture u coordinate
    UCHAR V;         // texture v coordinate
    USHORT Clut;     // texture CLUT id
    UCHAR Pri;       // ordering-table priority slot
    UCHAR Semi;      // added to the SPRT code byte 0x64 (the table uses 0 or 2, 2 = semi-transparent)
    UCHAR Col;       // brightness, used for all of r, g and b
    UCHAR Be_flg;    // nonzero: Sprite_Trans draws the entry
};

struct tagCOM_WORK
{
    UCHAR Cx;                     // console cursor column
    UCHAR Cy;                     // console cursor row
    SCHAR Kx;                     // keyboard grid column, wraps 0-9
    SCHAR Ky;                     // keyboard grid row, wraps 0-2
    UCHAR Con_buf[12][30];        // console character buffer
    UCHAR Con_col_buf[12][30];    // console character color buffer
    UCHAR Disp_wait;              // no use found
    UCHAR Cursor_disp;            // console cursor blink counter 0-31, the cursor shows while bit 4 is set
    UCHAR Wait;                   // calls left until Cprint next advances
    UCHAR Ccol;                   // current console text color
    UCHAR nMoji;                  // number of characters buffered in In_buf
    UCHAR Moji_code;              // Keyboard's key code: 0 none, 1 cancel, 2-0x1B letters, 0x1C confirm, 0x1D backspace
    UCHAR Kcursor_disp;           // keyboard cursor sprite's blink value, 0x40-0x60
    SCHAR Kcursor_add;            // signed step added to Kcursor_disp each frame
    UCHAR Key_timer;              // Wframe_move's animation step, 0-13
    UCHAR Cut_no_old;             // G.Next_cut_no saved by Computer_init, restored by Computer_exit
    UCHAR Key_input_flg;          // set by Keyboard_Input on a key; the next Keyboard call draws the cursor 1 line shorter
    UCHAR Keta;                   // no use found
    ULONG Num;                    // no use found
    UCHAR In_buf[17];             // key codes while typing, ASCII and null-terminated once the entry is confirmed
    UCHAR* pMess_start;           // start of the message Cprint is printing
    UCHAR* pMess;                 // Cprint's current read position in the message
    SP_WORK Sp_work[364];         // sprite work table for the window, console and cursor
    DR_MODE Dr_mode[2][8];        // draw-mode primitives, double-buffered
    SPRT Packet[2][364];          // sprite primitives, double-buffered
    LINE_F2 Line_work[2][4];      // window-frame line primitives, double-buffered
};

// sprite templates: 0 keyboard, 1 keyboard cursor, 2 console cursor, 3 enabled with the console text, 4-363 text cells
extern SP_WORK Init_work_tbl[];
extern const UCHAR s_Pc_sys_msg_80010ba4[8];    // "]" (console new line), printed by Keyboard_Input

/*
    PC window task: suspends task 0 and stops fade 0, then once a
    frame runs Computer200 (G.Window_no & 3 == 0) or Computer613
    (== 1). any other value signals task 0 and exits the task
 */
VOID Windows(VOID);

/*
    run Keyboard once and apply its key to In_buf and the console.
    Length != 0: type up to Length characters (echoed as typed when
    Flg is 0, else as '*'), with backspace and confirm.
    Length == 0: a single key ends the entry: Y or N (Flg 0), A-D
    (Flg 1) or any key (Flg 2; the key is not stored, so In_buf[0]
    is whatever was there before, converted like a key code).
    the cancel code also ends the entry, with an empty string.
    returns 1 when the entry ends (new line printed, In_buf turned
    into ASCII), else 0
 */
ULONG Keyboard_Input(ULONG Length, ULONG Flg);

/*
    set the keyboard sprite (entry 0: Be_flg, Col, W, H, position at
    the template's plus (0x30, 0x8E)), set the cursor sprite's
    Be_flg, move the keyboard cursor to column 1, row 0 and clear
    Key_input_flg
 */
VOID Keyboard_set(ULONG Be_flg, ULONG W, ULONG H, ULONG Col);

/*
    one frame of the on-screen keyboard (10 x 3 grid): set the pad
    repeat, move the cursor with the d-pad (only while SYS_PAD_REPEAT
    is set), update the cursor sprite and return the key code (also
    left in Moji_code): 0 none, 1 cancel (KEY_CANCEL or KEY_CONFIRM
    on grid cell 0), 2-0x1B letters, 0x1C confirm, 0x1D backspace.
    in column 9, row 0 is backspace; rows 1 and 2 form one tall key
    that returns confirm.  plays a sound on a cursor move and on
    KEY_CONFIRM
 */
ULONG Keyboard(VOID);

/*
    run the window frame request in G.Up_key_rtn, one frame per call:
    1 open and 2 close the frame at (0x30, 0x8E), size 0xF7 x 0x57,
    showing the keyboard once open and hiding it before closing;
    3 open and 4 close the frame at (0x10, 0x15), size 0xF0 x 0x78.
    requests 1-4 play a sound and become states 5-8. returns 1 while
    animating; otherwise clears Up_key_rtn and returns 0
 */
ULONG Wframe_in_out(VOID);

/*
    build four white lines outlining the rectangle (X, Y)-(X2, Y2)
    and add them to slot 0 of the current buffer's Ot1
 */
VOID Wframe_set(ULONG X, ULONG Y, ULONG X2, ULONG Y2);

/*
    one step of the frame animation: G.Up_wnd_rtn 0 grows the outline
    from the corner (X, Y) towards size W x H (ends at 12 * (W / 12)
    by 12 * (H / 12)), 1 shrinks it from W x H to nothing. returns 1
    for 13 calls; the next call draws nothing, resets Key_timer and
    Up_wnd_rtn and returns 0. no return value for other Up_wnd_rtn
 */
ULONG Wframe_move(ULONG X, ULONG Y, ULONG W, ULONG H);

/*
    convert a keyboard key code to its character by adding 0x3F
    (codes 2-0x1B give 'A'-'Z')
 */
ULONG Get_moji_code(UCHAR Moji);

/*
    typewriter-print pMess into the console, resuming across calls
    (position kept in pCom_work; a different pMess restarts).
    with nonzero Speed, a call returns after one printed character
    and the next step comes Speed calls later; 0 prints without
    pausing. codes: ']' new line, "[nnn" wait nnn calls (kept in a
    byte), "^nn" move the cursor left nn, "|n" text color n.
    the cursor wraps after column 29 and the console scrolls past
    row 11; every character or code except "[" plays a sound.
    at the end of the string sets *Mend and returns 1, else 0; does
    nothing while *Mend is nonzero
 */
ULONG Cprint(ULONG Speed, UCHAR* pMess, ULONG* Mend);

/*
    write one character at the console cursor's cell; the cursor does
    not move and the cell's color is unchanged
 */
VOID Console_put(UCHAR Moji);

/*
    scroll the console text and color buffers up one line, filling the
    bottom line with spaces in color 0
 */
VOID Console_roll_up(VOID);

/*
    fill the text and color buffers with spaces and color 0, set the
    text color to 0 and move the cursor to the top-left cell
 */
VOID Console_clr(VOID);

/*
    update the glyph, color and Be_flg of the 360 text cell sprites
    (entries 4-363) from the console buffers, place and blink the
    console cursor sprite (entry 2, hidden when Be_flg is 0) and set
    entry 3's Be_flg
 */
VOID Console_trans(ULONG Be_flg);

/*
    build a SPRT for each enabled one of the first nPacket sprite work
    entries (at least one entry is examined), add it to Ot1 at the
    entry's Pri, then call Dr_mode_set
 */
VOID Sprite_Trans(ULONG nPacket);

/*
    copy the template pSw into pSp as four words. pSw->Clut + 0x7B40
    is added to the U/V/Clut word, which already holds Clut, so the
    result is 2 * Clut + 0x7B40 (every Init_work_tbl Clut is 0). the
    Pri/Semi/Col/Be_flg word is built from the four bytes and stored
    as one word
 */
VOID Set_sp_work(SP_WORK* pSp, SP_WORK* pSw);

/*
    add a draw-mode primitive (texture page 0x85) to each of slots 0-7
    of the current buffer's Ot1
 */
VOID Dr_mode_set(VOID);

extern COM_WORK* pCom_work;    // console and keyboard work buffer

#endif // PC_SYS_H
