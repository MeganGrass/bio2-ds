/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PC_SYS.H
 */

#ifndef PC_SYS_H
#define PC_SYS_H

#include "TYPES.H"

#include <LIBGPU.H>

#define WFRAME_IDLE             0   // G.Up_key_rtn (Wframe_in_out): nothing to animate
#define WFRAME_KEY_OPEN         1   // request: open the keyboard frame
#define WFRAME_KEY_CLOSE        2   // request: close the keyboard frame
#define WFRAME_CON_OPEN         3   // request: open the console frame; never set
#define WFRAME_CON_CLOSE        4   // request: close the console frame; never set
#define WFRAME_KEY_OPENING      5   // keyboard frame opening
#define WFRAME_KEY_CLOSING      6   // keyboard frame closing
#define WFRAME_CON_OPENING      7   // console frame opening
#define WFRAME_CON_CLOSING      8   // console frame closing

#define WFRAME_GROW             0   // G.Up_wnd_rtn (Wframe_move): outline grows from the corner; also the value left when done
#define WFRAME_SHRINK           1   // outline shrinks back

typedef struct SP_WORK
{
    USHORT Pos_x;    // x position
    USHORT Pos_y;    // y position
    USHORT W;        // width
    USHORT H;        // height
    UCHAR U;         // texture u
    UCHAR V;         // texture v
    USHORT Clut;     // texture CLUT id
    UCHAR Pri;       // ordering-table slot
    UCHAR Semi;      // added to the SPRT code 0x64 (2 = semi-transparent)
    UCHAR Col;       // brightness, used for r, g and b
    UCHAR Be_flg;    // nonzero: Sprite_Trans draws the entry
} SP_WORK;

typedef struct COM_WORK
{
    UCHAR Cx;                     // console cursor column
    UCHAR Cy;                     // console cursor row
    SCHAR Kx;                     // keyboard grid column, wraps 0-9
    SCHAR Ky;                     // keyboard grid row, wraps 0-2
    UCHAR Con_buf[12][30];        // console characters
    UCHAR Con_col_buf[12][30];    // console character colors
    UCHAR Disp_wait;              // not used
    UCHAR Cursor_disp;            // console cursor blink counter 0-31, shown while bit 4 is set
    UCHAR Wait;                   // calls left until Cprint advances
    UCHAR Ccol;                   // current text color
    UCHAR nMoji;                  // characters buffered in In_buf
    UCHAR Moji_code;              // key code: 0 none, 1 cancel, 2-0x1B letters, 0x1C confirm, 0x1D backspace
    UCHAR Kcursor_disp;           // keyboard cursor sprite brightness, bounces 0x40-0x60
    SCHAR Kcursor_add;            // step added to Kcursor_disp each frame
    UCHAR Key_timer;              // Wframe_move animation step, 0-13
    UCHAR Cut_no_old;             // G.Next_cut_no saved by Computer_init, restored by Computer_exit
    UCHAR Key_input_flg;          // set by Keyboard_Input on a key; the next Keyboard call draws the cursor 1 pixel shorter
    UCHAR Keta;                   // not used
    ULONG Num;                    // not used
    UCHAR In_buf[17];             // typed key codes, ASCII and null-terminated once the entry is confirmed
    UCHAR* pMess_start;           // start of the message Cprint is printing
    UCHAR* pMess;                 // Cprint's read position in the message
    SP_WORK Sp_work[364];         // sprites: 0 keyboard, 1 keyboard cursor, 2 console cursor, 3 console window, 4-363 text cells
    DR_MODE Dr_mode[2][8];        // draw modes, per draw buffer
    SPRT Packet[2][364];          // sprite packets, per draw buffer
    LINE_F2 Line_work[2][4];      // window frame lines, per draw buffer
} COM_WORK;

extern SP_WORK Init_work_tbl[];
extern COM_WORK* pCom_work;

/*
    PC terminal task: suspends the main task, then once a frame runs
    Computer200 (G.Window_no & 3 == 0) or Computer613 (== 1); any other
    value resumes the main task and ends the task
 */
VOID Windows(VOID);

/*
    run Keyboard once and apply its key to In_buf and the console

    Length    0: a single key ends the entry; else the most characters typed
    Flg       Length != 0: 0 echo the characters, else echo '*'
              Length == 0: 0 accept Y or N, 1 accept A-D, 2 accept any key
    returns   1 when the entry ends (cancel, confirm, or the single key), else 0.
              ends with a new line printed and In_buf converted to ASCII
              (empty on cancel)
 */
ULONG Keyboard_Input(ULONG Length, ULONG Flg);

/*
    set up the keyboard sprite at (0x30, 0x8E) and move the keyboard cursor
    to column 1, row 0

    Be_flg    nonzero shows the keyboard and its cursor
    W         keyboard sprite width
    H         keyboard sprite height
    Col       keyboard sprite brightness
 */
VOID Keyboard_set(ULONG Be_flg, ULONG W, ULONG H, ULONG Col);

/*
    one frame of the on-screen keyboard (10 x 3 grid): moves the cursor with
    the d-pad while SYS_PAD_REPEAT is set, updates the cursor sprite and
    plays a sound on a move and on KEY_CONFIRM. column 9 row 0 is backspace;
    rows 1 and 2 form one tall confirm key

    returns   key code, also left in Moji_code: 0 none, 1 cancel (KEY_CANCEL,
              or KEY_CONFIRM on grid cell 0), 2-0x1B letters, 0x1C confirm,
              0x1D backspace
 */
ULONG Keyboard(VOID);

/*
    animate the window frame requested in G.Up_key_rtn, one step per call:
    WFRAME_KEY_OPEN / _CLOSE for the keyboard frame (the keyboard is shown once
    open and hidden before closing), WFRAME_CON_OPEN / _CLOSE for the console
    frame. a request plays a sound and continues as its _OPENING / _CLOSING state

    returns   1 while animating, else 0 (Up_key_rtn is cleared)
 */
ULONG Wframe_in_out(VOID);

/*
    draw a white rectangle outline into the current buffer's Ot1

    X         left edge
    Y         top edge
    X2        right edge
    Y2        bottom edge
 */
VOID Wframe_set(ULONG X, ULONG Y, ULONG X2, ULONG Y2);

/*
    one step of the frame animation, drawn with Wframe_set: G.Up_wnd_rtn
    WFRAME_GROW grows the outline from the corner (X, Y) to W x H, WFRAME_SHRINK
    shrinks it back.
    the 14th call draws nothing and resets Key_timer and Up_wnd_rtn

    X         corner x
    Y         corner y
    W         full width, stepped in twelfths
    H         full height, stepped in twelfths
    returns   1 while animating, 0 on the last call. no value is returned for
              any other Up_wnd_rtn
 */
ULONG Wframe_move(ULONG X, ULONG Y, ULONG W, ULONG H);

/*
    convert a keyboard key code to its character (codes 2-0x1B give 'A'-'Z')

    Moji      key code
    returns   Moji + 0x3F
 */
ULONG Get_moji_code(UCHAR Moji);

/*
    typewriter-print a message into the console, resuming across calls (a
    different pMess restarts). codes: ']' new line, "[nnn" wait nnn calls,
    "^nn" move the cursor left nn, "|n" text color n. every character or
    code except '[' plays a sound

    Speed     0 prints everything in one call; else one character per call, the
              next one Speed calls later
    pMess     null-terminated message
    Mend      set to 1 at the end of the message; nonzero disables printing
    returns   1 when the end of the message is reached, else 0
 */
ULONG Cprint(ULONG Speed, UCHAR* pMess, ULONG* Mend);

/*
    write a character at the console cursor's cell; the cursor and the cell's
    color are unchanged

    Moji      character
 */
VOID Console_put(UCHAR Moji);

/*
    scroll the console up one line, filling the bottom line with spaces in
    color 0
 */
VOID Console_roll_up(VOID);

/*
    fill the console with spaces in color 0, set the text color to 0 and move
    the cursor to the top-left cell
 */
VOID Console_clr(VOID);

/*
    update the 360 text cell sprites (entries 4-363) from the console buffers,
    place and blink the console cursor sprite (entry 2) and set entry 3's Be_flg

    Be_flg    nonzero shows the cells, entry 3 and the blinking cursor
 */
VOID Console_trans(ULONG Be_flg);

/*
    build a SPRT for each enabled sprite, add it to Ot1 at the entry's Pri,
    then call Dr_mode_set

    nPacket   number of Sp_work entries to check (at least one is checked)
 */
VOID Sprite_Trans(ULONG nPacket);

/*
    initialise a sprite entry from a template; the CLUT becomes
    2 * pSw->Clut + 0x7B40

    pSp       sprite entry to fill
    pSw       template entry
 */
VOID Set_sp_work(SP_WORK* pSp, SP_WORK* pSw);

/*
    add a draw-mode primitive (texture page 0x85) to each of slots 0-7 of the
    current buffer's Ot1
 */
VOID Dr_mode_set(VOID);

#endif      // PC_SYS_H
