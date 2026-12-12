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

#include "TYPES.H"

#define ConfigSprite(r, off) (Cnf_work[Cnf_st[(r)].Moji_tbl_top + (off)])   // sprite at offset off of row r
#define Cnf_cdd Cnf_cursorx2                                                // key-config working copy of the key type

#define CNF_STAT_CLEAR          0           // Cnf_status: none set
#define CNF_STAT_HIDE_BG        (1 << 0)    // background tiles and scrolling rows not drawn; set while rows 1 and 4 show their own picture
#define CNF_STAT_HIDE_ROW       (1 << 1)    // current row's sprites not drawn (Config_main_trans); never set
#define CNF_STAT_LEAVING        (1 << 2)    // option list is closing the screen (cancel, confirm on exit); input ignored
#define CNF_STAT_ROW_CHANGE     (1 << 3)    // switching to row Cnf_mode_next; input ignored; cleared by Config_fade_in_wait
#define CNF_STAT_SOFT_RESET     (1 << 4)    // "yes" confirmed on the reset row: Config_exit sets SYS_RESET
#define CNF_STAT_CHEAT          (1 << 5)    // infinite-ammo cheat on, AUTO/MANUAL sprites drawn red; from MUGEN_CHEAT (ja-jp) or SOUND_MODE_CHEAT
#define CNF_STAT_MANUAL_AIM     (1 << 6)    // MANUAL aim chosen on the key-config row (ja-jp: from MUGEN_MANUAL_AIM, stored on confirm)
#define CNF_STAT_PAD_VIB        (1 << 7)    // vibration "off" selected; from SOUND_MODE_PAD_VIB, stored on confirm

#define CNF_STATE_FADE_IN_WAIT   0  // Cnf_r_no (Config_tblj[] index): Config_fade_in_wait
#define CNF_STATE_MAIN           1  // Config_main
#define CNF_STATE_FADE_OUT_SET   2  // Config_fade_out_set
#define CNF_STATE_FADE_OUT_WAIT  3  // Config_fade_out_wait
#define CNF_STATE_EXIT           4  // Config_exit
#define CNF_STATE_LRGB           5  // Config_lrgb
#define CNF_STATE_NUM            6  // Config_tblj[] size

#define CNF_ROW_OPT  0  // Cnf_mode_naw (Config_padd[] index): Config_padd_opt
#define CNF_ROW_CON  1  // Config_padd_con
#define CNF_ROW_VIB  2  // Config_padd_vib
#define CNF_ROW_SND  3  // Config_padd_snd
#define CNF_ROW_CLR  4  // Config_padd_clr
#define CNF_ROW_RES  5  // Config_padd_res

#define CNF_OPT_CON        0   // ConfigSprite offset in row 0 (option list, also the cursor value): "KEY CONFIG"; entry n below CNF_OPT_EXIT opens row n + 1
#define CNF_OPT_VIB        1   // "VIBRATION"
#define CNF_OPT_SND        2   // "SOUND"
#define CNF_OPT_CLR        3   // "MONITOR ADJUST"
#define CNF_OPT_RES        4   // "RESET"
#define CNF_OPT_EXIT       5   // "EXIT"
#define CNF_OPT_NUM        6   // number of entries

#define CNF_CON_EXIT       3   // row 1 (key config) offset; 0-2 are the type names, KEY_TYPE_A..C: "EXIT"
#define CNF_CON_L_LIT      4   // left arrow, lit
#define CNF_CON_L_DIM      5   // left arrow, dim
#define CNF_CON_R_LIT      6   // right arrow, lit
#define CNF_CON_R_DIM      7   // right arrow, dim
#define CNF_CON_LABEL      8   // first Botan_offset[] sprite: bit n is offset CNF_CON_LABEL + n

#define CNF_VIB_ON         0   // row 2 (vibration) offset: "ON"
#define CNF_VIB_OFF        1   // "OFF"
#define CNF_VIB_EXIT       2   // "EXIT"

#define CNF_SND_STEREO     0   // row 3 (sound) offset, 0-4 are cursor values: "STEREO"; as a cursor value, the output line (Config_move moves it to MONO)
#define CNF_SND_BGM        1   // "BGM.VOL"
#define CNF_SND_SE         2   // "SE.VOL"
#define CNF_SND_EXIT       3   // "EXIT"
#define CNF_SND_MONO       4   // "MONAURAL" / "MONO"
#define CNF_SND_BGM_ZERO   5   // "OFF", shown when the BGM volume is 0; 5-14 are sprites only
#define CNF_SND_SE_ZERO    6   // "OFF", shown when the SE volume is 0
#define CNF_SND_BGM_L_LIT  7   // BGM left arrow, lit
#define CNF_SND_BGM_L_DIM  8   // BGM left arrow, dim
#define CNF_SND_BGM_R_LIT  9   // BGM right arrow, lit
#define CNF_SND_BGM_R_DIM  10  // BGM right arrow, dim
#define CNF_SND_SE_L_LIT   11  // SE left arrow, lit
#define CNF_SND_SE_L_DIM   12  // SE left arrow, dim
#define CNF_SND_SE_R_LIT   13  // SE right arrow, lit
#define CNF_SND_SE_R_DIM   14  // SE right arrow, dim

#define CNF_CLR_EXIT       0   // row 4 (monitor screen) offset: "EXIT"

#define CNF_RES_NO         0   // row 5 (reset confirmation) offset: "NO"
#define CNF_RES_YES        1   // "YES"
#define CNF_RES_EXIT       2   // "EXIT"

#define CNF_CUR_FIRST      0     // cursor value common to the rows: first entry
#define CNF_CUR_UNDER      0xFF  // a UCHAR cursor or key type decremented below 0

#define CNF_BE_HIDE        0                             // CNF_SPR.Be_flg: not drawn
#define CNF_BE_ON          (1 << 0)                      // drawn
#define CNF_BE_BIT1        (1 << 1)                      // set with the cursor bits, never tested
#define CNF_BE_DIM         (1 << 2)                      // alternate colour
#define CNF_BE_PULSE       (1 << 5)                      // pulse colour B_rgb
#define CNF_BE_BLUE        (1 << 6)                      // blue tint
#define CNF_BE_IDLE        (CNF_BE_ON | CNF_BE_DIM)      // entry not under the cursor
#define CNF_BE_MARK        (CNF_BE_ON | CNF_BE_BLUE)     // the current setting on row 0
#define CNF_BE_CURSOR      (CNF_BE_PULSE | CNF_BE_BIT1)  // ORed into the cursor sprite

#define CNF_ID_SCRL_TOP    7   // CNF_SPR.Id of a scrolling row (0-5 are the option rows, 6 the background tiles): y 0, moves right
#define CNF_ID_SCRL_BTM    8   // y 191, moves left

#define CNF_TIM_PADDU      0   // Cnf_lit (Config_lrgb file index): digital pad picture
#define CNF_TIM_COLOR      1   // monitor screen picture
#define CNF_TIM_PADDDSU    2   // analog pad picture
#define CNF_TIM_NUM        3   // number of pictures

#define CNF_VOL_STEP_NONE  0   // Cnf_se_chg_x: no volume key held
#define CNF_VOL_STEP       1   // normal step
#define CNF_VOL_STEP_FAST  10  // after a key stays held

#define CNF_SUUJI_BGM      0   // Config_suuji channel (its first Suuji[] slot): BGM volume digits
#define CNF_SUUJI_SE       3   // SE volume digits

#define CNF_DBG_CLEAR      0                // Cnf_debug: no error
#define CNF_DBG_CD_READ    (1 << 0)         // Cd_read failed
#define CNF_DBG_OPEN_TIM   (1 << 1)         // OpenTIM failed
#define CNF_DBG_READ_TIM   (1 << 2)         // ReadTIM failed

typedef struct MODE
{
    UCHAR Moji_tbl_top; // first sprite index of the row (index into Cnf_work)
    UCHAR Moji_Nobj;    // number of sprites in the row
} MODE;

typedef struct P_XY
{
    UCHAR Hot_x;        // texture u
    UCHAR Hot_y;        // texture v
    UCHAR W;            // glyph width
    UCHAR H;            // glyph height
} P_XY;

typedef struct CNF_SPR
{
    UCHAR Be_flg;       // CNF_BE_* bits
    UCHAR Id;           // option row (0-5) that owns the sprite; 6 background tiles, 7 and 8 scrolling rows
    UCHAR Otz;          // ordering table depth
    UCHAR Chars;        // index of the glyph sequence in Mojiretu[] (each sequence ends with 0xFF)
    SHORT Ofs_x;        // screen x (also animated for the scrolling rows)
    SHORT Ofs_y;        // screen y
} CNF_SPR;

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
    state 2: start the fade-out on two successive frames, then go to state 3.
    With CNF_STAT_ROW_CHANGE the rate is 0xC00 instead of 0x1800 and only the
    area from y 48, 143 lines high, is faded unless the current or next row
    is 1 or 4
 */
VOID Config_fade_out_set(VOID);

/*
    state 3: once the fade-out is done, set the current row's cursor sprite
    to CNF_BE_IDLE, then
    - with CNF_STAT_ROW_CHANGE: switch to row Cnf_mode_next and start the fade
      back in (state 0), or state 5 when row 1 or 4 is being entered
    - otherwise: black the screen and go to state 4
 */
VOID Config_fade_out_wait(VOID);

/*
    suspend task 0, black out both draw buffers, save what Config_exit restores
    (scroll type, room light pointer, cut number, VRAM rows 510-511), reset the
    menu state, load CONFIG.TIM into VRAM, wait for a connected pad and start
    the fade-in
 */
VOID Config_init(VOID);

/*
    state 4: reload CORE01.TIM into VRAM, restore the saved VRAM rows and
    scroll type, request a soft reset if CNF_STAT_SOFT_RESET is set, copy
    MUGEN_MANUAL_AIM and MUGEN_CHEAT of Weapon_mugen into SOUND_MODE_MANUAL_AIM
    and SOUND_MODE_CHEAT, restore the room view unless SYS_CONFIG is set,
    then signal task 0 and end this task
 */
VOID Config_exit(VOID);

/*
    input dispatch, ignored while CNF_STAT_LEAVING or CNF_STAT_ROW_CHANGE is
    set: Select starts the fade-out that leaves the screen, otherwise run the
    handler of the current row
 */
VOID Config_padd_main(VOID);

/*
    row 0: option list with entries 0-5, moved with Up/Down; cancel, or
    confirm on entry 5, leaves; confirm on entry 0-4 prepares row entry + 1
    (Cnf_mode_next) and starts the change to it
 */
VOID Config_padd_opt(VOID);

/*
    row 1: key-config selection (types 0-2 with Left/Right, Down moves to
    entry 3, Up back). Cancel returns to row 0, confirm stores the selection
    first. Reopens the row when the connected pad mode changes. In game, ten
    Square presses with R1 held toggle the cheat. In ja-jp Start toggles the
    aim choice (unless SYS_WESTERN_VER) and confirm stores it; elsewhere
    confirm derives it from the key type
 */
VOID Config_padd_con(VOID);

/*
    row 2: vibration, cursor 0 = on, 1 = off, 2 = exit. Confirm on any entry
    applies the on/off state last selected (applying "on" starts a test pulse)
    and returns to row 0; cancel returns without applying
 */
VOID Config_padd_vib(VOID);

/*
    row 3: sound. Cursor 0 = output line with stereo selected, 4 = the same
    line with mono selected, 1 = BGM volume, 2 = SE volume, 3 = exit.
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
    row 5: soft-reset confirmation, cursor 0 = no, 1 = yes, 2 = exit. Confirm
    on 1 requests the reset and leaves, any other confirm or cancel returns to
    row 0
 */
VOID Config_padd_res(VOID);

/*
    per-frame sprite flag update for the current row: row 0 marks the current
    settings, row 1 shows the sprites of the selected key type (in ja-jp also
    the AUTO or MANUAL sprite), row 2 marks the vibration choice, row 3 syncs
    the stereo/mono cursor and draws the volume digits
 */
VOID Config_move(VOID);

/*
    step the pulse colour, then build POLY_FT4 primitives and add them to the
    ordering table for the sprites with CNF_BE_ON set that belong to the
    current row or to ids 6-8. Glyph sequences come from Mojiretu[], UVs from
    Cnf_char[]. ORs CNF_BE_CURSOR into the current row's cursor sprite and
    scrolls rows 7 and 8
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
    set the three Suuji[] glyph ids of one volume and show or hide that
    volume's "OFF" sprite

    channel   CNF_SUUJI_BGM or CNF_SUUJI_SE: first Suuji[] slot (ones digit)
    vol       volume 0-100; 0 clears the digits (0xFF) and shows "OFF",
              100 or more shows "100", otherwise the digits and no "OFF"
    option    row (Cnf_st index) that holds the "OFF" sprite
 */
VOID Config_suuji(INT channel, UINT vol, INT option);

#endif      // CONFIG_H
