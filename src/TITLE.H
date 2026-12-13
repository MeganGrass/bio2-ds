/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\TITLE.H
 */

#ifndef TITLE_H
#define TITLE_H

#include "TYPES.H"

#define OT_TITLE_FADE               2       // title screen Ot0 layer: first pair of background fade sprites
#define OT_TITLE_BG                 3       // background and second pair of fade sprites
#define OT_TITLE_TILE               4       // tiles behind the message text

#define TI_RTN_LOGO                 0   // Ti.Main_rtn, index into Title_rtn_tbl: Capcom_logo, intro movie and background load
#define TI_RTN_INIT                 1   // Title_init; the _INIT states advance Ti.Main_rtn by 1
#define TI_RTN_MAIN                 2   // Title_main: title screen and main menu
#define TI_RTN_SPY_INIT             3   // Title_spy_init
#define TI_RTN_SPY                  4   // Title_spy_main: 4th Survivor / Tofu screen
#define TI_RTN_EX_INIT              5   // Title_ex_init
#define TI_RTN_EX                   6   // Title_ex_main: Extreme Battle screen
#define TI_RTN_RESULT               7   // Ex_battle_result

#define TI_MAIN_WAIT                0   // Ti.Sub_rtn0 in TI_RTN_MAIN, index into Title_main_tbl; never run
#define TI_MAIN_SELECT              1   // main menu and its sub-menus
#define TI_MAIN_LOAD                2   // Title_main_load; Title_main_select computes TI_MAIN_LOAD + Sel_mode
#define TI_MAIN_GAME                3   // Title_main_game
#define TI_MAIN_GAME_MODE           4   // never selected: Title_main_select calls the routine itself
#define TI_MAIN_OPTION              5   // Title_main_option
#define TI_MAIN_BG_INIT             6   // background slide-in after the intro

#define TI_EX_FADE_IN               0   // Ti.Sub_rtn0 in TI_RTN_EX, index into Title_ex_tbl: Ex_fade
#define TI_EX_RUN                   1   // Ex_rtn1

#define TI_SPY_FADE_IN              0   // Ti.Sub_rtn0 in TI_RTN_SPY, index into Title_spy_tbl: Spy_sub0
#define TI_SPY_SEL                  1   // Spy_sel

#define TI_EX_FADE_NORMAL           0   // Ti.Sub_rtn1 in Ex_fade, also the pass mask given to Title_moji_disp: normal fade speed
#define TI_EX_FADE_SKIP             1   // a button was pressed: fade faster

#define TI_BG_SETUP                 0   // Ti.Sub_rtn1 in Title_bg_init: restart the slide, then fall into TI_BG_DONE
#define TI_BG_DONE                  1   // go to TI_MAIN_SELECT
#define TI_BG_DONE_2                2   // same as TI_BG_DONE; never set

#define TI_SEL_MENU                 0   // Ti.Sub_rtn1 in Title_main_select, the menu that runs: four-row main menu
#define TI_SEL_DIFFICULTY           1   // difficulty sub-menu
#define TI_SEL_SOUND                2   // sound sub-menu; never set
#define TI_SEL_DECIDE               3   // fade out, then go to the chosen TI_MAIN_* state
#define TI_SEL_GAME_MODE            4   // game-mode sub-menu

#define TI_STEP_INIT                0   // Ti.Sub_rtn2 in the main menu and its sub-menus: all four menus
#define TI_STEP_MENU_INPUT          1   // Title_sel_menu only
#define TI_STEP_OPEN                1   // sub-menus: rows slide open
#define TI_STEP_INPUT               2   // sub-menus
#define TI_STEP_CLOSE               3   // sub-menus: rows slide shut

#define TI_EX_RUN_MENU              0   // Ti.Sub_rtn1 in TI_EX_RUN, index into Title_ex_tbl counted from entry 2: Ex_pl_sel
#define TI_EX_RUN_DECIDE            1   // Ex_mode_wait

#define TI_EX_SEL_SLIDE             0   // Ti.Sub_rtn2 in Ex_pl_sel: wait for the sliding image
#define TI_EX_SEL_INPUT             1   // menu input
#define TI_EX_SEL_MODE              2   // run Ex_mode_sel

#define TI_EX_WAIT_INIT             0   // Ti.Sub_rtn2 in Ex_mode_wait: clear Ti.Ex_rtn
#define TI_EX_WAIT_FADE             1   // Title_fade_wait until it finishes
#define TI_EX_WAIT_JUMP             2   // act on the chosen row

#define TI_EX_MODE_INIT             0   // Ti.Sub_rtn3 in Ex_mode_sel: set up, then fall into TI_EX_MODE_OPEN
#define TI_EX_MODE_OPEN             1   // sub-menu slides in
#define TI_EX_MODE_INPUT            2   // choose and confirm
#define TI_EX_MODE_CLOSE            3   // sub-menu slides out
#define TI_EX_MODE_FADE             4   // Title_fade_wait until it finishes
#define TI_EX_MODE_START            5   // start the game

#define TI_SPY_STEP_LOGO_CELL       0   // Ti.Sub_rtn1 in Spy_sub0: cell CELL_LOGO + 4 fades in
#define TI_SPY_STEP_LOGO            1   // the four cells from CELL_LOGO fade in
#define TI_SPY_STEP_SCREEN          2   // fade slot 3 fades in the screen

#define TI_ACT_LOAD                 0   // Ti.Sel_mode, what TI_SEL_DECIDE starts as an offset from TI_MAIN_LOAD: load game
#define TI_ACT_GAME                 1   // start a game
#define TI_ACT_GAME_MODE            2   // replaced by TI_ACT_GAME before the sub-menu decides
#define TI_ACT_OPTION               3   // option screen

#define TI_ROW_LOAD                 0   // Ti.Cur, main menu: load game
#define TI_ROW_GAME                 1   // opens the difficulty sub-menu
#define TI_ROW_GAME_MODE            2   // opens the game-mode sub-menu
#define TI_ROW_OPTION               3   // option screen

#define TI_EX_ROW_LOAD              0   // Ti.Cur, Extreme Battle menu: load game
#define TI_EX_ROW_GAME              1   // start game
#define TI_EX_ROW_RESULT            2   // result screen
#define TI_EX_ROW_EXIT              3   // back to the title

#define TI_SUB_ROW_START            0   // Ti.Cur, difficulty sub-menu, Ex_mode_sel and spy screen: start
#define TI_SUB_ROW_BACK             1   // back

#define TI_SOUND_ROW_MODE           0   // Ti.Cur, sound sub-menu: stereo / mono
#define TI_SOUND_ROW_BACK           1   // back

#define TI_GM_ROW_FIRST             0   // Ti.Cur, game-mode sub-menu: first row
#ifdef LOCALE_JA_JP
#define TI_GM_ROW_ALT               0   // Japanese build only: starts with SYS_WESTERN_VER
#define TI_GM_ROW_ARRANGE           1   // starts with SYS_ARRANGE and SYS_EASY_MODE
#define TI_GM_ROW_BACK              2   // back
#else
#define TI_GM_ROW_ARRANGE           0   // starts with SYS_ARRANGE and SYS_EASY_MODE
#define TI_GM_ROW_BACK              1   // back
#endif

typedef struct TITLE_WORK
{
    UCHAR Main_rtn;             // TI_RTN_*, index into Title_rtn_tbl
    UCHAR Sub_rtn0;             // state of the screen (TI_MAIN_*, TI_EX_*, TI_SPY_*)
    UCHAR Sub_rtn1;             // handler state: TI_SEL_*, TI_BG_*, TI_EX_FADE_*, TI_EX_RUN_*, TI_SPY_STEP_*
    UCHAR Sub_rtn2;             // menu or extra-mode step: TI_STEP_*, TI_EX_SEL_*, TI_EX_WAIT_*
    UCHAR Sub_rtn3;             // TI_EX_MODE_*; only Ex_mode_sel steps it, others reset it
    UCHAR Stereo_bak;           // written to G.Sound_mode when Title_sel_sound is cancelled; only ever 0
    UCHAR Sel_mode;             // TI_ACT_*: TI_SEL_DECIDE starts TI_MAIN_LOAD + Sel_mode
    UCHAR Cur;                  // highlighted row of the running menu: TI_*ROW_*
    UCHAR Disp_cnt;             // flicker counter of the highlighted row
    SCHAR Disp_add;             // per-frame step of Disp_cnt
    UCHAR Moji_move_cnt;        // slide step of the menu rows, 0 to 8
    UCHAR Moji_kido;            // brightness of the rows not sliding; spy screen: of cell CELL_LOGO + 4
    UCHAR Moji_kido2;           // brightness of the sub-menu entries; spy screen: of the cells from CELL_LOGO
    UCHAR Rookie_cnt;           // set to 0, never read
    UCHAR Rookie_flg;           // 1 while rookie (easy) mode is selected
    UCHAR Pad_0F;               // padding, never written
    USHORT Timer;               // frame timer, meaning varies by state
    SHORT Kido;                 // fade level passed to FadeAdjust
    SHORT Add;                  // per-frame step of Kido
    SHORT Tile_kido;            // brightness of the Moji_tile_tbl tiles
    SHORT Bg_y;                 // y offset of the background cells
    SHORT Pad_1A;               // padding, never written
    LONG Bg_cnt;                // countdown of the background slide-in
    DR_MODE Moji0;              // draw mode of the moji tiles, buffer 0
    DR_MODE Moji1;              // draw mode of the moji tiles, buffer 1
    SPRT2* Prim;                // TitlePrim cell buffer
    SHORT Fade_val;             // background overlay brightness
    SHORT Fade_add;             // per-frame step of Fade_val and Fade_val2
    SHORT Fade_val2;            // second background overlay brightness
    UCHAR Ex_rtn;               // step of Title_fade_wait
    UCHAR Ex_cur;               // Extreme Battle choice, 0 to G.Ex_battle.Open_level; stored as Ex_cur + 1 in SaveData.Sce_timer
} TITLE_WORK;

typedef struct T_MOJI_TBL
{
    SHORT x;                    // sprite x
    SHORT y;                    // sprite y
    SHORT w;                    // sprite width
    SHORT h;                    // sprite height
    UCHAR u;                    // texture u
    UCHAR v;                    // texture v
    UCHAR clut_x;               // texture page x, used as byte << 6
    UCHAR clut_y;               // clut y, added to 0x1E0
    UCHAR flg;                  // semi-transparency flag
    UCHAR rate;                 // semi-transparency rate passed to GetTPage
} T_MOJI_TBL;

/*
    sets up the Extreme Battle screen: sets SYS_EX_BATTLE, loads its images, resets
    the Ti fields, copies G.Ex_battle.Open_level to SaveData.Ex_open_level, starts
    the fade-in on fade slot 3 and advances Ti.Main_rtn
 */
VOID Title_ex_init(VOID);

/*
    runs the Extreme Battle routine selected by Ti.Sub_rtn0
 */
VOID Title_ex_main(VOID);

#ifdef _TITLE_C_

/*
    fades the screen in on fade slot 3, then advances Ti.Sub_rtn0; a button press
    speeds up the fade and draws the sliding image of Title_moji_disp (pass bit 0)
 */
static VOID Ex_fade(VOID);

/*
    runs Ex_pl_sel (TI_EX_RUN_MENU) or Ex_mode_wait (TI_EX_RUN_DECIDE) through Title_ex_tbl
 */
static VOID Ex_rtn1(VOID);

/*
    runs and draws the four-row menu; the confirmed row goes to Ex_mode_wait: 0 load,
    1 start game, 2 result screen, 3 back to the title. When G.Ex_battle.Open_level
    is non-zero, row 1 runs Ex_mode_sel instead, which starts the game itself
 */
static VOID Ex_pl_sel(VOID);

/*
    runs the sub-menu of row 1: slides it in, lets row 0 choose Ti.Ex_cur with
    left/right and start the game after a fade, and slides it out on row 1 or cancel
 */
static VOID Ex_mode_sel(VOID);

/*
    runs Title_fade_wait (Mirror 0 for rows 0 and 1, else 1), then acts on Ti.Cur:
    0 memory-card load, 1 start the game, 2 Ex_battle_result, 3 leave Extreme Battle
    (clears the work area, SYS_EX_BATTLE and, in the Japanese build, SYS_WESTERN_VER,
    then returns to Title_init)
 */
static VOID Ex_mode_wait(VOID);

/*
    draws the moji passes selected by Pass_mask

    Cur        highlighted menu row
    Pass_mask  bit 0: the four cells from CELL_EX_SLIDE; while Ti.Timer counts down two
                      images slide in from opposite sides, afterwards the last two fade out
               bit 1: the four menu rows from CELL_EX_MENU, once Ti.Timer is 0; the other
                      rows take brightness Ti.Moji_kido
    Disp_dist  pixels row Cur is raised while Ti.Moji_move_cnt is non-zero
    Disp_dir   slide direction: 0 opening, non-zero closing
 */
static VOID Title_moji_disp(ULONG Cur, ULONG Pass_mask, LONG Disp_dist, LONG Disp_dir);

/*
    draws the Ex_mode_sel sub-menu: the eight cells from CELL_EX_MODE (three choices
    side by side and a fourth below) at brightness Ti.Moji_kido2, then highlights one

    Mode     TI_SUB_ROW_START highlights choice Sel_no, else the cell CELL_EX_START
    Sel_no   choice 0 to 2
 */
static VOID Title_mode_disp(LONG Mode, LONG Sel_no);

#endif      // _TITLE_C_

/*
    starts the RESULT overlay in task slot TASK_AUX, sleeps one frame, then sets
    Ti.Main_rtn to TI_RTN_EX_INIT and clears Tile_kido and Bg_cnt
 */
VOID Ex_battle_result(VOID);

#ifdef _TITLE_C_

/*
    steps a fade-out on fade slot 0 using Ti.Ex_rtn

    Mirror   0: decide sound effect, flash, then fade; non-zero: fade only
    returns  1 once finished (slot back at full level), else 0
 */
static LONG Title_fade_wait(LONG Mirror);

#endif      // _TITLE_C_

/*
    the Title overlay's task entry point; when G.Ex_battle.Result_on is set it loads
    the ROOM800.SND sound block and the title background and starts in
    Ex_battle_result; then runs Title_rtn_tbl[Ti.Main_rtn] once per frame forever
 */
VOID Title(VOID);

/*
    initialises sound and lets the boot logo task continue; with SYS_INTRO_PENDING
    set it also waits for that task, plays MOVIE_TITLE and clears the flag if the
    movie was skipped. Loads the title background and selects the next state: title,
    spy screen (SYS_4TH_SURVIVOR) or Extreme Battle (SYS_EX_BATTLE)
 */
VOID Capcom_logo(VOID);

/*
    loads TIT_BG.TIM into TITLE_BG_WORK_BUF, and TMOJI.TIM into VRAM
 */
VOID Title_bg_load(VOID);

/*
    copies the title background from TITLE_BG_WORK_BUF to SCRL_BUF
 */
VOID Title_bg_reload(VOID);

/*
    sets up the main title screen: resets Ti, the overlay tiles, draw modes and
    sprite cells, updates SaveData.Weapon_mugen from SOUND_MODE_CHEAT (and, in the
    Japanese build, MUGEN_MANUAL_AIM from SOUND_MODE_MANUAL_AIM) and advances Ti.Main_rtn.
    With SYS_INTRO_PENDING (cleared here) it starts a held additive fade and enters
    Title_bg_init, otherwise a subtractive fade and Title_main_select
 */
VOID Title_init(VOID);

/*
    runs the Title_main_tbl routine of Ti.Sub_rtn0, then draws the scrolling background
 */
VOID Title_main(VOID);

/*
    chains the title task into Game_loop
 */
VOID Title_main_game(VOID);

/*
    state TI_MAIN_WAIT, never entered: steps the fade and draws Moji_License; on a
    shoulder, face, Select or Start trigger, or when the fade has finished, goes to
    Title_main_select
 */
VOID Title_main_wait(VOID);

#ifdef _TITLE_C_

/*
    with Sub_rtn1 TI_BG_SETUP restarts the background slide and tile fade (Bg_y,
    Bg_cnt, Tile_kido), then goes to Title_main_select; calls Title_moji_tile, its
    only call site, so the overlay tiles are queued only on the frames this runs
 */
static VOID Title_bg_init(VOID);

#endif      // _TITLE_C_

/*
    runs the main menu: the sub-menu of Ti.Sub_rtn1, and with TI_SEL_DECIDE a fade-out
    and Title_main_tbl[TI_MAIN_LOAD + Sel_mode]. After 1800 frames without a pad
    trigger (a shoulder, face, Select or Start button cancels this) it fades out,
    loads the next of three player-demo files and starts the game in demo mode
 */
VOID Title_main_select(VOID);

/*
    draws the menu text during the fade-out: Moji_License, then the main-menu rows,
    with the game-mode rows opened (SYS_ARRANGE set, or both SYS_WESTERN_VER and
    SYS_JAPAN_VER), else the difficulty entries opened (TI_ACT_GAME)
 */
VOID Moji_Sel(VOID);

/*
    runs and draws the four-row main menu; confirm acts by Cur: 0 load game,
    1 difficulty sub-menu, 2 game-mode sub-menu, 3 option screen
 */
VOID Title_sel_menu(VOID);

/*
    runs the new-game difficulty sub-menu: row 0 chooses normal or rookie with
    left/right and starts a new game; row 1 or cancel closes it
 */
VOID Title_sel_mode(VOID);

#ifdef _TITLE_C_

/*
    runs the game-mode sub-menu. LOCALE_JA_JP: row 0 starts a new game with
    SYS_WESTERN_VER, row 1 with SYS_ARRANGE and SYS_EASY_MODE, row 2 or cancel
    closes it. Otherwise: row 0 starts with SYS_ARRANGE and SYS_EASY_MODE, row 1
    or cancel closes it. Closing returns to main-menu row 2
 */
static VOID Title_game_mode_sel(VOID);

#endif      // _TITLE_C_

/*
    runs the sound sub-menu: left/right on row 0 selects stereo or mono
    (SOUND_MODE_MONO), confirm applies it, cancel writes Stereo_bak (always 0) to
    G.Sound_mode. Both close it, back to main-menu row 2. Never run: nothing sets
    TI_SEL_SOUND
 */
VOID Title_sel_sound(VOID);

/*
    runs the memory-card overlay in load mode; if SYS_MEM_CARD is set again
    afterwards (menu cancelled, or an Extreme Battle or Hunk/Tofu save loaded) it
    clears it and goes to the spy screen (SYS_4TH_SURVIVOR), Extreme Battle
    (SYS_EX_BATTLE) or the title; otherwise it clears SYS_NEW_GAME and starts the game
 */
VOID Title_main_load(VOID);

/*
    runs the config overlay, then restores the background and returns to Title_init
 */
VOID Title_main_option(VOID);

/*
    empty; no caller
 */
VOID Title_main_information(VOID);

/*
    sets up the 4th Survivor ("spy" or Tofu) screen: loads its sound bank, logo and
    background images, resets the Ti fields and advances Ti.Main_rtn
 */
VOID Title_spy_init(VOID);

/*
    runs the spy-screen routine selected by Ti.Sub_rtn0
 */
VOID Title_spy_main(VOID);

#ifdef _TITLE_C_

/*
    fades the logo in and runs a fade on slot 3, then goes to Spy_sel; a button
    press skips ahead, and one on the frame the fade finishes advances Sub_rtn0
    past the two-entry Title_spy_tbl
 */
static VOID Spy_sub0(VOID);

/*
    runs the two-row menu; confirm, once fade slot 3 has finished, fades out and
    starts the game (row 0) or clears SYS_4TH_SURVIVOR and SYS_TOFU_SURVIVOR and
    returns to the title (row 1); confirm earlier speeds up the fade
 */
static VOID Spy_sel(VOID);

/*
    information screen of two panels whose shared edge slides when a side is chosen
    with left/right; suspends task slot TASK_MAIN. Confirm on the left plays
    MOVIE_R200_3 and restarts it, on the right sets SYS_4TH_SURVIVOR; cancel sets
    Ti.Main_rtn to TI_RTN_INIT. The last two resume TASK_MAIN and exit this task.
    No caller
 */
static VOID Title_information(VOID);

#endif      // _TITLE_C_

/*
    resets G.pFree_work, loads INIT_TBL.DAT and copies its record G.Save_dat over G.SaveData
 */
VOID Init_tbl_load(VOID);

/*
    builds both buffers' sprite and draw-mode packets of all CELL_NUM TitlePrim cells
    from Moji_work_tbl; with SYS_TOFU_SURVIVOR set, moves cell CELL_LOGO + 4 by +16
    in x and -4 in y
 */
VOID Moji_set_work(VOID);

/*
    draws the four main-menu rows (cells 0-7), highlighting row Mode; while
    Ti.Moji_move_cnt is non-zero, row No is raised along a fourth-power curve and
    the other rows take brightness Ti.Moji_kido

    Mode  highlighted row
    No    row that slides
    Dis   pixels row No is raised at most
    Flg   slide direction: 0 opening, non-zero closing
 */
VOID Moji_SelectMode(ULONG Mode, ULONG No, ULONG Dis, ULONG Flg);

#ifdef _TITLE_C_

/*
    draws the three entries of the difficulty sub-menu (cells 8-13, two cells each):
    normal and rookie side by side and a third below

    Mode  0 highlights normal or rookie by Ti.Rookie_flg; 1 highlights the third
          entry, where cell 13 gets the plain CLUT; other values are not handled
 */
static VOID Moji_mode_disp(LONG Mode);

#endif      // _TITLE_C_

/*
    draws the MOJI_GAME_MODE_NUM rows of the game-mode sub-menu (two cells each, from
    CELL_GAME_MODE)

    Mode  highlighted row: 0 to 2 in the Japanese build, else 0 or 1 (for 1 cell
          CELL_GAME_MODE + 1 gets the highlight CLUT and cell + 3 is left unchanged)
 */
VOID Moji_Game_mode(register ULONG Mode);

/*
    draws the three entries of the sound sub-menu (the six cells from CELL_SOUND):
    stereo and mono side by side and a third below

    Mode  0 highlights stereo or mono by SOUND_MODE_MONO; other values highlight
          the third entry, where its second cell gets the plain CLUT
 */
VOID Moji_Sound(register ULONG Mode);

#ifdef _TITLE_C_

/*
    draws the spy screen's two menu rows (the four cells from CELL_SPY_SEL),
    highlighting row Ti.Cur
 */
static VOID Moji_spy_disp(VOID);

/*
    queues the four spy-screen logo cells from CELL_LOGO and cell CELL_LOGO + 4

    Kido_a      brightness of the four cells
    Kido_b      brightness of cell CELL_LOGO + 4
    Semi_trans  semi-transparency of the four cells
 */
static VOID Title_logo_disp(ULONG Kido_a, ULONG Kido_b, LONG Semi_trans);

#endif      // _TITLE_C_

/*
    queues the license sprite (cell CELL_LICENSE), then calls Moji_Sample
 */
VOID Moji_License(VOID);

/*
    queues the "sample" sprite (cell CELL_SAMPLE); its table x of 320 is just past
    the right edge of the screen
 */
VOID Moji_Sample(VOID);

#ifdef _TITLE_C_

/*
    updates and draws the title background: lowers Ti.Tile_kido by 2 while non-zero;
    while Ti.Bg_cnt counts down, moves the three cells from CELL_BG (y0 = Ti.Bg_y +
    0x4C, Bg_y 0 to -0x2E); once Bg_cnt < 0 and Main.Fade[0].Kido < 1, steps
    Ti.Fade_val and Fade_val2. The first two cells from CELL_BG_FADE take brightness
    Fade_val and the other two Fade_val2, each pair queued while its value is positive
 */
static VOID Title_bg_disp(VOID);

/*
    sets the brightness of the current buffer's two Moji_tile_tbl tiles to
    Ti.Tile_kido and, while it is positive, queues them and the buffer's draw
    mode (Ti.Moji0 or Ti.Moji1)
 */
static VOID Title_moji_tile(VOID);

#endif      // _TITLE_C_

/*
    prepares a run by G.System_flg (new game, 4th Survivor, Extreme Battle, demo or
    loaded save): starts the SELECT overlay for a new Extreme Battle and the OPENING
    overlay unless Extreme Battle, demo or 4th Survivor is set, queues the opening
    message, sets the player and save state, loads sound, stage, player and room,
    waits for the message and sets SYS_IN_GAME. Updates SaveData.Weapon_mugen from
    SOUND_MODE_CHEAT (and, in the Japanese build, MUGEN_MANUAL_AIM from SOUND_MODE_MANUAL_AIM)
 */
VOID Title_game_init(VOID);

#ifdef _TITLE_C_

/*
    adds Ti.Disp_add to Ti.Disp_cnt, reversing its sign when the count reaches 0 or
    exceeds 0x30
 */
static VOID Title_disp_flicker(VOID);

#endif      // _TITLE_C_

#endif      // TITLE_H
