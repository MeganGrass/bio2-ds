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
    UCHAR Semi;      // semi-transparency rate
    UCHAR Col;       // sprite color/brightness
    UCHAR Be_flg;    // sprite enabled/display flag
};

struct tagCOM_WORK
{
    UCHAR Cx;                     // console cursor column
    UCHAR Cy;                     // console cursor row
    SCHAR Kx;                     // keyboard grid column, wraps 0-9
    SCHAR Ky;                     // keyboard grid row, wraps 0-2
    UCHAR Con_buf[12][30];        // console character buffer
    UCHAR Con_col_buf[12][30];    // console character color buffer
    UCHAR Disp_wait;              // display wait counter
    UCHAR Cursor_disp;            // console cursor blink phase
    UCHAR Wait;                   // Cprint per-character wait counter
    UCHAR Ccol;                   // current console text color
    UCHAR nMoji;                  // number of characters buffered in In_buf
    UCHAR Moji_code;              // current key's glyph code
    UCHAR Kcursor_disp;           // keyboard cursor sprite's blink value, 0x40-0x60
    SCHAR Kcursor_add;            // signed step added to Kcursor_disp each frame
    UCHAR Key_timer;              // Wframe_move's animation step, 0-12
    UCHAR Cut_no_old;             // previous cut number
    UCHAR Key_input_flg;          // set when a key was read this frame
    UCHAR Keta;                   // digit count
    ULONG Num;                    // numeric value
    UCHAR In_buf[17];             // buffered input glyph codes, null-terminated
    UCHAR* pMess_start;           // start of the message Cprint is printing
    UCHAR* pMess;                 // Cprint's current read position in the message
    SP_WORK Sp_work[364];         // sprite work table for the window, console and cursor
    DR_MODE Dr_mode[2][8];        // draw-mode primitives, double-buffered
    SPRT Packet[2][364];          // sprite primitives, double-buffered
    LINE_F2 Line_work[2][4];      // window-frame line primitives, double-buffered
};

extern SP_WORK Init_work_tbl[];                 // SP_WORK template table
extern const UCHAR s_Pc_sys_msg_80010ba4[8];    // message string passed to Cprint from Keyboard_Input

/*
    PC window task. Task slot 0 is suspended while it runs and the
    screen fades in. Each frame it runs the computer screen for
    Window_no: 0 shows the Computer200 screen, 1 shows Computer613,
    and any other value ends the task and signals slot 0 back on.
 */
VOID Windows(VOID);

/*
    Reads one keyboard event into the console input buffer. Flg
    selects how the key is mapped (free text, or a fixed Y/N or
    A-D choice list); Length limits the number of characters.
    Returns 1 once Enter confirms the entry, 0 otherwise.
 */
ULONG Keyboard_Input(ULONG Length, ULONG Flg);

/*
    Initializes the console input-line sprite (position, size and
    color) and resets the keyboard cursor to its home grid cell.
 */
VOID Keyboard_set(ULONG Be_flg, ULONG W, ULONG H, ULONG Col);

/*
    PC keyboard screen: one frame of cursor movement and key entry.
    Keyboard_Input turns the pad key code into a character for the
    message being typed (Get_moji_code maps the key index to the
    glyph code).
 */
ULONG Keyboard(VOID);

/*
    Drives the console/keyboard window open and close animation
    state machine (G.Up_key_rtn), opening either the Computer200
    input window or the Computer613 window and the matching
    keyboard, or closing them in reverse. Returns 1 while the
    animation is still running, 0 once it is idle.
 */
ULONG Wframe_in_out(VOID);

/*
    Builds the four lines that outline the console window at
    (X, Y)-(X2, Y2) and queues them for drawing in the current buffer.
 */
VOID Wframe_set(ULONG X, ULONG Y, ULONG X2, ULONG Y2);

/*
    Steps the console window border through its 13-frame open or
    close animation (G.Up_wnd_rtn selects direction), shrinking or
    growing the outline drawn by Wframe_set each call. Returns 1
    while still animating, 0 once finished.
 */
ULONG Wframe_move(ULONG X, ULONG Y, ULONG W, ULONG H);

/*
    Converts a keyboard grid index into its console glyph code.
 */
ULONG Get_moji_code(UCHAR Moji);

/*
    Typewriter-style print of pMess into the console. Speed is the
    frame wait between steps, and a "[nnn]" control code in the
    text sets a longer wait. The read position is kept in pCom so
    a message continues over several calls.
 */
ULONG Cprint(ULONG Speed, UCHAR* pMess, ULONG* Mend);

/*
    Writes one character at the console cursor's current cell.
 */
VOID Console_put(UCHAR Moji);

/*
    Scrolls the console text buffer up one line, clearing the new
    bottom line.
 */
VOID Console_roll_up(VOID);

/*
    Clears the console text and color buffers and resets the
    cursor to the top-left cell.
 */
VOID Console_clr(VOID);

/*
    Builds the sprite work entries for the console's 360 character
    cells from the text and color buffers, and updates the
    blinking cursor sprite's position and color.
 */
VOID Console_trans(ULONG Be_flg);

/*
    Converts the first nPacket active entries of the sprite work
    table into sprite primitives and queues them for drawing.
 */
VOID Sprite_Trans(ULONG nPacket);

/*
    Copies a sprite work template into pSp's slot, adding the
    template's CLUT offset.
 */
VOID Set_sp_work(SP_WORK* pSp, SP_WORK* pSw);

/*
    Queues the draw-mode primitives used by the PC window sprites
    for the current buffer.
 */
VOID Dr_mode_set(VOID);

extern COM_WORK* pCom_work;    // console and keyboard work buffer

#endif // PC_SYS_H
