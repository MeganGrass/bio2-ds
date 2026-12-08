/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\CONFIG.H
 */

#ifndef CONFIG_H
#define CONFIG_H

#include "DEF\TYPES.H"

struct tagMODE
{
    UCHAR Moji_tbl_top; // first sprite index of the row (index into Cnf_work)
    UCHAR Moji_Nobj;    // number of sprites in the row
};

// one glyph of Cnf_char[]
struct tagP_XY
{
    UCHAR Hot_x; // texture u
    UCHAR Hot_y; // texture v
    UCHAR W;     // glyph width
    UCHAR H;     // glyph height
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

#define CNF_GET_SPR(r, off) (Cnf_work[Cnf_st[(r)].Moji_tbl_top + (off)])
#define Cnf_cdd Cnf_cursorx2

// Cnf_status bits. Config_init clears the byte, then seeds some of the settings in the last three.
// Those three sit where SOUND_MODE_CHEAT, SOUND_MODE_MANUAL_AIM and SOUND_MODE_PAD_VIB do (def\FLAG.H),
// but the two bytes are never copied into each other

// the background tiles and scrolling rows are not drawn. Config_fade_out_wait sets it on entering the
// key-config or colour row, which show a picture of their own, and clears it on leaving them
#define CNF_STAT_HIDE_BG        (1 << 0)

// would hide the current row's sprites (Config_main_trans tests it); nothing sets it
#define CNF_STAT_HIDE_ROW       (1 << 1)

// the option list is closing the screen (cancel, or confirm on exit). Config_padd_main ignores input
// while it is set. closing with Select does not set it
#define CNF_STAT_LEAVING        (1 << 2)

// moving to the row in Cnf_mode_next: the fade states switch rows instead of leaving the screen, and
// Config_padd_main ignores input. set by the row handlers, cleared by Config_fade_in_wait
#define CNF_STAT_ROW_CHANGE     (1 << 3)

// "yes" was confirmed on the reset row: Config_exit sets SYS_RESET
#define CNF_STAT_SOFT_RESET     (1 << 4)

// the infinite-ammo cheat is on. Config_init takes it from Weapon_mugen in the Japanese build and from
// SOUND_MODE_CHEAT in the others; the button code on the key-config row toggles it together with the
// MUGEN_CHEAT bits. while set, the AUTO and MANUAL sprites are drawn red
#define CNF_STAT_CHEAT          (1 << 5)

// Japanese build: the AUTO/MANUAL aim choice, taken from MUGEN_MANUAL_AIM, toggled with Start and
// written back on confirm. the other builds set and clear it but never test it
#define CNF_STAT_MANUAL_AIM     (1 << 6)

// vibration "off" is selected on the vibration row: taken from SOUND_MODE_PAD_VIB when the row is
// opened (the Japanese build also in Config_init), written back there on confirm
#define CNF_STAT_PAD_VIB        (1 << 7)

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
    zero rate, clear CNF_STAT_ROW_CHANGE and go to state 1
 */
VOID Config_fade_in_wait(VOID);

/*
    state 2: start the fade-out on two successive frames, then go to state 3;
    with CNF_STAT_ROW_CHANGE set the fade rate is 0xC00 instead of 0x1800, and
    only the area from y 48, 143 lines high, is faded unless the current or
    next row is 1 or 4
 */
VOID Config_fade_out_set(VOID);

/*
    state 3: when the fade-out is done, set the current row's cursor sprite
    flags to 5, then either (CNF_STAT_ROW_CHANGE) switch to row Cnf_mode_next,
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
    scroll type, request a soft reset if CNF_STAT_SOFT_RESET is set, set or
    clear SOUND_MODE_MANUAL_AIM from MUGEN_MANUAL_AIM and SOUND_MODE_CHEAT from
    any MUGEN_CHEAT bit of Weapon_mugen, restore the room view unless SYS_CONFIG is
    set, then signal task 0 and end this task
 */
VOID Config_exit(VOID);

/*
    input dispatch, ignored while CNF_STAT_LEAVING or CNF_STAT_ROW_CHANGE is set: Select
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
    presses with R1 held toggle the cheat state. in the Japanese build Start
    also toggles the aim choice (unless SYS_ALT_DATA_SET) and confirm stores
    it instead of deriving it from the key type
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
    settings, row 1 shows the sprites of the selected key type (and, in the
    Japanese build, the AUTO or MANUAL sprite), row 2 marks the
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
    state 5: load PADDU.TIM, COLOR.TIM or PADDDSU.TIM (by Cnf_lit) to SCRL_BUF,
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
