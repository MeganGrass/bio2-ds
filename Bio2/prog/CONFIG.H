/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\CONFIG.H
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <LIBGS.H>
#include <LIBSND.H>
#include "DEF\TYPES.H"

struct tagMODE
{
    UCHAR Moji_tbl_top; // first sprite index of the row (index into Cnf_work)
    UCHAR Moji_Nobj;    // number of sprites in the row
};

// no code uses this struct
struct tagP_XY
{
    UCHAR Hot_x;
    UCHAR Hot_y;
    UCHAR W;
    UCHAR H;
};

struct tagCNF_SPR
{
    // bit0 drawn, bit2 alternate colour, bit5 pulse colour (B_rgb), bit6 blue tint;
    // the cursor sprite gets 0x22 ORed in (bit1 is not tested)
    UCHAR Be_flg;
    UCHAR Id;     // option row (0-5) that owns this sprite; 6 background tiles, 7 and 8 scrolling rows
    UCHAR Otz;    // ordering table depth
    UCHAR Chars;  // number of the glyph sequence in Mojiretu[] (sequences are counted by their 0xFF ends)
    SHORT Ofs_x;  // screen position x (also animated for the scroll rows)
    SHORT Ofs_y;  // screen position y
};

#define CNF_SPR_COUNT 92
#define CNF_ROW_COUNT 6

#define CNF_GET_SPR(r, off) (Cnf_work[Cnf_st[(r)].Moji_tbl_top + (off)])
#define Cnf_cdd Cnf_cursorx2

extern UCHAR Cnf_r_no;             // state index (0-5), dispatched by Config_tblj, see CNF_STATE_* below
extern UCHAR Cnf_pad_md_sw;        // copy of Pad_device_now
extern UCHAR Cnf_mode_next;        // option row that Config_fade_out_wait switches to
extern ULONG B_rgb;                // pulse colour (RGBC)
extern VOID* pBak_light;           // saved pRoom->pLight
extern UCHAR Cnf_debug;            // load error bits: 1 Cd_read, 2 OpenTIM, 4 ReadTIM (no reader found)
extern POLY_FT4 Cnf_Oprim[2][120]; // double buffer, one 120-primitive list per display buffer
extern UCHAR Suuji[6];             // volume digit glyph ids
extern VOID* pOprim;               // current prim pointer
extern UCHAR Pad_device_now;       // port-1 pad mode from the pad driver (4 digital, 7 analog)
/*
    screen flags:
    0x01 draw only the current row's sprites       0x02 hide the current row (never set here)
    0x04 leaving from the option list              0x08 changing option row (partial fade out/in)
    0x10 soft reset requested                      0x20 cheat state on
    0x40 copy of Weapon_mugen bit 0 (not read)     0x80 vibration-off selected
 */
extern UCHAR Cnf_status;
extern UCHAR Bak_cut;              // Cut_no saved on entry
extern UCHAR Cnf_fo_frame;         // set on the first Config_fade_out_set frame; the second advances the state
extern UCHAR Cnf_se_chg_x;         // volume step, 1 or 10 once a volume key stays held
extern UCHAR Cnf_se_ctr_c;         // volume repeats while left/right is held; above 9 it is stepped back and the step becomes 10
extern UCHAR Cnf_lit;              // index into the TIM file table of Config_lrgb
extern UCHAR Cnf_cur[3];           // cursor of rows 0-2; Cnf_cur[3..5] reaches the three bytes below
extern UCHAR Cnf_cursorx0;         // row 3 cursor
extern UCHAR Cnf_cursorx1;         // row 4 cursor
extern UCHAR Cnf_cursorx2;         // row 5 cursor; also Cnf_cdd, the key-config working copy
extern UCHAR Cnf_mode_naw;         // current option row (0-5), dispatched by Config_padd, see CNF_ROW_* below
extern UCHAR Cnf_cheat_sw;         // counts Square presses while R1 is held
extern UCHAR Cnf_scrl_old;         // saved Main.Scrl_type
extern UCHAR Cnf_kido;             // frame counter; bit 5 selects the direction of the colour pulse
extern USHORT Cnf_eclt[512];       // saved VRAM rows 510-511 (x 0-255), restored by Config_exit
extern MODE Cnf_st[CNF_ROW_COUNT];     // first sprite index and sprite count of each option row
extern UCHAR Cnf_char[72][4];          // glyph u, v, w, h in the CONFIG TIM page; 72 glyphs
extern CNF_SPR Cnf_work[CNF_SPR_COUNT]; // flags, row, otz, glyph sequence, x, y
extern UCHAR Mojiretu[235];            // glyph sequences (Cnf_char ids), each ended by 0xFF
extern ULONG Botan_offset[3];          // key-config sprite visibility bits, one word per Key_idx
extern VOID (*Config_tblj[6])(VOID);   // state jump table, indexed by Cnf_r_no
extern VOID (*Config_padd[6])(VOID);   // row jump table, indexed by Cnf_mode_naw

// Cnf_r_no state values (Config_tblj[] index)
#define CNF_STATE_FADE_IN_WAIT   0  // Config_fade_in_wait
#define CNF_STATE_MAIN           1  // Config_main
#define CNF_STATE_FADE_OUT_SET   2  // Config_fade_out_set
#define CNF_STATE_FADE_OUT_WAIT  3  // Config_fade_out_wait
#define CNF_STATE_EXIT           4  // Config_exit
#define CNF_STATE_LRGB           5  // Config_lrgb

// Cnf_mode_naw row values (Config_padd[] index)
#define CNF_ROW_OPT  0  // Config_padd_opt
#define CNF_ROW_CON  1  // Config_padd_con
#define CNF_ROW_VIB  2  // Config_padd_vib
#define CNF_ROW_SND  3  // Config_padd_snd
#define CNF_ROW_CLR  4  // Config_padd_clr
#define CNF_ROW_RES  5  // Config_padd_res

/*
    overlay task entry: initialise once, then every frame run the current
    state, update the sprite flags and draw the sprites (Config_exit ends the
    task)
 */
VOID Config(VOID);

/*
    state 1: run Config_padd_main
 */
VOID Config_main(VOID);

/*
    state 0: once Fade_status(0) reports the fade finished, reset fade 0 to a
    zero rate, clear Cnf_status bit 0x08 and go to state 1
 */
VOID Config_fade_in_wait(VOID);

/*
    state 2: start the fade-out on two successive frames, then go to state 3;
    with Cnf_status bit 0x08 set the fade rate is 0xC00 instead of 0x1800, and
    only the area from y 48, 143 lines high, is faded unless the current or
    next row is 1 or 4
 */
VOID Config_fade_out_set(VOID);

/*
    state 3: when the fade-out is done, set the current row's cursor sprite
    flags to 5, then either (Cnf_status bit 0x08) switch to row Cnf_mode_next,
    starting the fade back in and going to state 0, or to state 5 when row 1 or
    4 is being entered, or else black the screen and go to state 4
 */
VOID Config_fade_out_wait(VOID);

/*
    suspend task 0, black out both draw buffers, save the scroll type, room
    light pointer, cut number and VRAM rows 510-511, set up pad repeat and
    geometry, reset the menu state, load CONFIG.TIM and upload it to VRAM, wait
    for a connected pad and start the fade-in
 */
VOID Config_init(VOID);

/*
    state 4: reload CORE01.TIM into VRAM, restore the saved VRAM rows and
    scroll type, request a soft reset if Cnf_status bit 0x10 is set, set or
    clear Sound_mode bit 0x40 from Weapon_mugen bit 0 and bit 0x20 from any
    Weapon_mugen bit in 0xFFFFDF00, restore the room view unless SYS_CONFIG is
    set, then signal task 0 and end this task
 */
VOID Config_exit(VOID);

/*
    input dispatch, ignored while Cnf_status bit 0x04 or 0x08 is set: Select
    starts the fade-out that leaves the screen, otherwise run the handler of
    the current row
 */
VOID Config_padd_main(VOID);

/*
    row 0: top-level option list with entries 0-5, moved with Up/Down; cancel,
    or confirm on entry 5, leaves; confirm on entry 0-4 prepares row entry+1
    (Cnf_mode_next) and starts the change to it
 */
VOID Config_padd_opt(VOID);

/*
    row 1: key-config selection (types 0-2, Left/Right; Down moves to entry 3,
    Up back). cancel returns to row 0; confirm also stores the selection.
    reopens the row when the connected pad mode changes. in game, ten Square
    presses with R1 held toggle the cheat state
 */
VOID Config_padd_con(VOID);

/*
    row 2: vibration setting, cursor 0 = on, 1 = off, 2 = exit; confirm on any
    entry, exit included, applies the on/off state last selected (applying "on"
    always starts a test pulse) and returns to row 0; cancel returns without
    applying
 */
VOID Config_padd_vib(VOID);

/*
    row 3: sound setting. cursor 0 = output row with stereo selected, 4 = the
    same row with mono selected, 1 = BGM volume, 2 = SE volume, 3 = exit.
    Left/Right switch stereo/mono or change a volume (0-100; a BGM change is
    applied to the three sequences); cancel, or confirm on exit, returns to
    row 0
 */
VOID Config_padd_snd(VOID);

/*
    row 4: confirm or cancel returns to row 0
 */
VOID Config_padd_clr(VOID);

/*
    row 5: soft-reset confirmation, cursor 0 = no, 1 = yes, 2 = exit; confirm
    on 1 requests the reset and leaves, any other confirm or cancel returns to
    row 0
 */
VOID Config_padd_res(VOID);

/*
    per-frame sprite flag update for the current row: row 0 marks the current
    settings, row 1 shows the sprites of the selected key type, row 2 marks the
    vibration choice, row 3 syncs the stereo/mono cursor and draws the volume
    digits
 */
VOID Config_move(VOID);

/*
    step the pulse colour, then build POLY_FT4 primitives and add them to the
    ordering table for the sprites with Be_flg bit0 set that belong to the
    current row or to ids 6-8; rows 0-5 other than the current one are not
    drawn. glyph sequences come from Mojiretu[], UVs from Cnf_char[]. ORs 0x22
    into the current row's cursor sprite and scrolls rows 7 and 8
 */
VOID Config_main_trans(VOID);

/*
    draw the volume digits in Suuji[] (BGM 0-2, SE 3-5, ones digit first and
    rightmost); an 0xFF entry skips its whole group
 */
VOID Config_suuji_trans(VOID);

/*
    state 5: load PADDU.TIM, COLOR.TIM or PADDDSU.TIM (by Cnf_lit) to TIMFile,
    then return to state 0
 */
VOID Config_lrgb(VOID);

/*
    set the three Suuji[] glyph ids for one volume (channel 0 = BGM, 3 = SE;
    vol >= 100 shows "100", all 0xFF for 0) and the flag of that volume's
    sprite in row option: shown when vol is 0, hidden otherwise
 */
VOID Config_suuji(INT channel, UINT vol, INT option);

#endif // CONFIG_H
