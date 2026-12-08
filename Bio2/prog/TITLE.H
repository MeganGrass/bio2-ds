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

#include "DEF\TYPES.H"

// the Title overlay's per-frame work state
struct TITLE_WORK
{
    UCHAR Main_rtn;             // top-level state index into Title_rtn_tbl
    UCHAR Sub_rtn0;             // sub-state index into Title_main_tbl / Title_spy_tbl / Title_ex_tbl
    UCHAR Sub_rtn1;             // secondary sub-state: main-menu sub-menu, extra-mode and spy-screen steps
    UCHAR Sub_rtn2;             // secondary sub-state (menu/extra-mode sequencing)
    UCHAR Sub_rtn3;             // step of Ex_mode_sel; cleared by the other screens
    UCHAR Stereo_bak;           // replaces G.Sound_mode when Title_sel_sound is cancelled; only ever set to 0
    UCHAR Sel_mode;             // main-menu action: Title_main_select starts Title_main_tbl[Sel_mode + 2]
                                // (0 load, 1 game, 3 option; 2 goes to the game-mode sub-menu).  Moji_Sel
                                // draws the difficulty rows while it is 1
    UCHAR Cur;                  // cursor position within the current menu
    UCHAR Disp_cnt;             // flicker/brightness counter for the selected-row highlight
    SCHAR Disp_add;             // per-frame delta applied to Disp_cnt
    UCHAR Moji_move_cnt;        // frame counter for a menu row's slide in/out animation
    UCHAR Moji_kido;            // brightness of the rows that are not sliding (fades out as a sub-menu
                                // opens); on the spy screen, of logo sprite 34
    UCHAR Moji_kido2;           // base brightness of sub-menu entries (fades in as the sub-menu opens);
                                // on the spy screen, of logo sprites 30-33
    UCHAR Rookie_cnt;           // write-only: set to 0 by Title_init and Title_sel_menu, never read
    UCHAR Rookie_flg;           // 1 while easy ("rookie") mode is selected
    UCHAR Pad_0F;               // padding, never written
    USHORT Timer;               // general countdown/elapsed-frame timer, meaning varies by state
    SHORT Kido;                 // fade brightness level passed to Fade_adjust
    SHORT Add;                  // per-frame delta applied to Kido
    SHORT Tile_kido;            // brightness of the Moji_tile_tbl background tiles
    SHORT Bg_y;                 // y offset of the scrolling background tiles
    SHORT Pad_1A;               // never written; keeps Bg_cnt aligned
    LONG Bg_cnt;                // countdown driving the background slide-in animation
    DR_MODE Moji0;              // draw-mode packet for frame buffer 0's moji tile
    DR_MODE Moji1;              // draw-mode packet for frame buffer 1's moji tile
    SPRT2* Prim;                // pointer to the Title overlay's prim-cell buffer (Title_prim)
    SHORT Fade_val;             // background fade brightness level
    SHORT Fade_add;             // per-frame delta applied to Fade_val/Fade_val2
    SHORT Fade_val2;            // secondary background fade brightness level
    UCHAR Ex_rtn;               // sub-state for Title_fade_wait's fade sequence
    UCHAR Ex_cur;               // left/right choice (0 to G.ExData[1]) on the first row of Ex_mode_sel;
                                // Title_game_init stores Ex_cur + 1 in SaveData.Sce_timer for extra battle
};

// one Moji_work_tbl entry: layout and texture setup for one Title_prim sprite cell
struct T_MOJI_TBL
{
    SHORT x;                    // sprite x
    SHORT y;                    // sprite y
    SHORT w;                    // sprite width
    SHORT h;                    // sprite height
    UCHAR u;                    // texture u
    UCHAR v;                    // texture v
    UCHAR clut_x;               // tpage x, used as byte << 6
    UCHAR clut_y;               // clut y, added to 0x1E0
    UCHAR flg;                  // semi-trans flag
    UCHAR rate;                 // semi-transparency rate passed to GetTPage
};

/*
    sets up the extra-mode title screen: sets SYS_EX_BATTLE, loads its images,
    resets Ti, copies G.ExData[1] to SaveData.Dummy[1], sets fade slot 3 for the
    fade in and advances Ti.Main_rtn
*/
VOID Title_ex_init(VOID);

/*
    dispatches to the extra-mode sub-routine selected by Ti.Sub_rtn0
*/
VOID Title_ex_main(VOID);

#ifdef _TITLE_C_

/*
    fades the extra-mode screen in on fade slot 3, then advances Ti.Sub_rtn0.  A
    button press speeds up the fade and draws Title_moji_disp's sliding image
    (pass bit 0) while it finishes
*/
static VOID Ex_fade(VOID);

/*
    calls Ex_pl_sel (Ti.Sub_rtn1 0) or Ex_mode_wait (1) through Title_ex_tbl
*/
static VOID Ex_rtn1(VOID);

/*
    runs and draws the four-row extra-mode menu.  The confirmed row goes to
    Ex_mode_wait: 0 load, 1 start game (through Ex_mode_sel first when
    G.ExData[1] is non-zero), 2 result screen, 3 back to the title
*/
static VOID Ex_pl_sel(VOID);

/*
    runs the sub-menu of extra-mode row 1: slides it in, lets row 0 choose
    Ti.Ex_cur with left/right and start the game after a fade, or slides it out
    again on row 1 or cancel
*/
static VOID Ex_mode_sel(VOID);

/*
    runs Title_fade_wait (Mirror 0 for rows 0 and 1, else 1), then acts on Ti.Cur:
    0 memory-card load, 1 start the game, 2 Ex_battle_result, 3 leave extra mode
    (clears the work area and SYS_EX_BATTLE, also SYS_ALT_DATA_SET in the Japanese build,
    and returns to Title_init)
*/
static VOID Ex_mode_wait(VOID);

/*
    draws the moji passes selected by Pass_mask.
    bit 0: the four cells from CELL_EX_SLIDE.  While Ti.Timer counts down, two copies of the two-sprite
    image slide in from opposite sides; afterwards the last two of them fade out.
    bit 1, only once Ti.Timer is 0: the four extra-mode menu rows (cells from CELL_EX_MENU),
    highlighting row Cur.  While Ti.Moji_move_cnt is non-zero, row Cur is raised
    by up to Disp_dist pixels (Disp_dir selects the direction) and the other rows
    take brightness Ti.Moji_kido
*/
static VOID Title_moji_disp(ULONG Cur, ULONG Pass_mask, LONG Disp_dist, LONG Disp_dir);

/*
    draws the Ex_mode_sel sub-menu, the eight Title_prim cells from CELL_EX_MODE
    (four two-cell entries: three choices side by side and a fourth below), with
    the base brightness Ti.Moji_kido2 and then highlights one cell: cell
    CELL_EX_MODE + Sel_no * 2 for Mode 0, cell CELL_EX_START otherwise (clut
    0x7F80, brightness Moji_kido2 + Disp_cnt)
*/
static VOID Title_mode_disp(LONG Mode, LONG Sel_no);

#endif      // _TITLE_C_

/*
    starts the RESULT overlay in task slot 2, sleeps one frame, then sets
    Ti.Main_rtn to 5 (Title_ex_init) and clears Tile_kido and Bg_cnt
*/
VOID Ex_battle_result(VOID);

#ifdef _TITLE_C_

/*
    steps a fade-out on fade slot 0 using Ti.Ex_rtn; returns 1 when it has
    finished, leaving the slot at full level, else 0.  Mirror 0: plays a sound
    effect and runs a rate-1 flash before the rate-2 fade; otherwise runs only a
    rate-2 fade
*/
static LONG Title_fade_wait(LONG Mirror);

#endif      // _TITLE_C_

/*
    the Title overlay's task entry point.  When G.ExData[0] is set it first loads
    the ROOM800.SND sound block and the title background and starts in
    Ex_battle_result; then loops forever, calling Title_rtn_tbl[Ti.Main_rtn] once
    per frame
*/
VOID Title(VOID);

/*
    initialises sound and lets the boot logo task continue.  When
    SYS_INTRO_PENDING is set, also waits for that task, plays movie 0, and clears
    the flag if Padoff_stop_flg[1][1] ends as 2.  Loads the title background and
    selects the next state: title, spy screen (SYS_TIMER) or extra mode
    (SYS_EX_BATTLE)
*/
VOID Capcom_logo(VOID);

/*
    loads TIT_BG.TIM into TITLE_BG_WORK_BUF, and loads TMOJI.TIM and uploads it
    to VRAM
*/
VOID Title_bg_load(VOID);

/*
    copies the saved title background TIM from TITLE_BG_WORK_BUF to SCRL_BUF
*/
VOID Title_bg_reload(VOID);

/*
    resets Ti for the main title screen, sets up the overlay tiles, draw modes and
    sprite cells, and advances Ti.Main_rtn.  With SYS_INTRO_PENDING set (cleared
    here) it sets a held additive fade (level 0x7F80) and enters Title_bg_init,
    otherwise it sets a subtractive fade at 0x7C00, stepped by -0x400, and enters
    Title_main_select.  With SOUND_MODE_CHEAT set it also sets the cheat bits of
    SaveData.Weapon_mugen, else it clears every bit but the Gatling Gun's and
    MUGEN_MANUAL_AIM.  The Japanese build first sets or clears MUGEN_MANUAL_AIM
    by SOUND_MODE_MANUAL_AIM
*/
VOID Title_init(VOID);

/*
    dispatches through Title_main_tbl on Ti.Sub_rtn0, then draws the scrolling background
*/
VOID Title_main(VOID);

/*
    chains the title task into Game_loop
*/
VOID Title_main_game(VOID);

/*
    Title_main_tbl entry 0 (nothing in TITLE.C leaves Sub_rtn0 at 0 when
    Title_main runs): steps the screen fade and draws Moji_License; when a
    shoulder, face, Select or Start button is triggered or the fade has
    finished, switches to Title_main_select
*/
VOID Title_main_wait(VOID);

#ifdef _TITLE_C_

/*
    with Sub_rtn1 0, restarts the background slide and tile fade (Bg_y, Bg_cnt,
    Tile_kido), then switches to Title_main_select and calls Title_moji_tile.
    This is that function's only call site, so the overlay tiles are queued only
    on the frames this routine runs
*/
static VOID Title_bg_init(VOID);

#endif      // _TITLE_C_

/*
    runs the main menu.  After 1800 frames without a pad trigger it fades out
    (a shoulder, face, Select or Start button cancels this), loads the next of
    three player-demo files and starts the game in demo mode.  Before that it
    runs the sub-menu selected by Ti.Sub_rtn1; value 3 starts
    Title_main_tbl[Sel_mode + 2] after a fade-out
*/
VOID Title_main_select(VOID);

/*
    draws the menu text during the fade-out: Moji_License, then the main-menu rows,
    with the game-mode rows opened (SYS_ARRANGE set, or both SYS_ALT_DATA_SET
    and SYS_ALT_DEATH_FX), else the difficulty entries opened (Sel_mode 1)
*/
VOID Moji_Sel(VOID);

/*
    runs and draws the four-row main menu.  Confirm acts by Cur: 0 load game,
    1 difficulty sub-menu, 2 game-mode sub-menu, 3 option screen
*/
VOID Title_sel_menu(VOID);

/*
    runs the new-game difficulty sub-menu: row 0 chooses normal or rookie with
    left/right and starts a new game; row 1 or cancel closes the sub-menu
*/
VOID Title_sel_mode(VOID);

#ifdef _TITLE_C_

/*
    runs the game-mode sub-menu.  With LOCALE_JA_JP: row 0 starts a new game with
    SYS_ALT_DATA_SET, row 1 starts one with SYS_ARRANGE and SYS_EASY_MODE, and
    row 2 or cancel closes it.  Otherwise: row 0 starts a new game with
    SYS_ARRANGE and SYS_EASY_MODE, and row 1 or cancel closes it.  Closing goes
    back to main-menu row 2
*/
static VOID Title_game_mode_sel(VOID);

#endif      // _TITLE_C_

/*
    runs the sound sub-menu: left/right on row 0 selects stereo or mono
    (SOUND_MODE_MONO); confirm applies it; cancel writes Stereo_bak (always 0) to
    G.Sound_mode, clearing every option bit.  Confirm or cancel closes it, back
    to main-menu row 2.
    The main menu never sets Sub_rtn1 to 2, the value that selects this routine,
    so it is never run
*/
VOID Title_sel_sound(VOID);

/*
    runs the memory-card overlay in load mode.  If SYS_CARD_LOAD is set again
    afterwards (menu cancelled, or an Extreme Battle or Hunk/Tofu save loaded),
    clears it and goes to the spy screen (SYS_TIMER), the extra-mode screen
    (SYS_EX_BATTLE) or the title; otherwise clears SYS_NEW_GAME and goes on to
    start the game
*/
VOID Title_main_load(VOID);

/*
    runs the config overlay, then restores the background and returns to Title_init
*/
VOID Title_main_option(VOID);

/*
    empty function; no caller or table entry found
*/
VOID Title_main_information(VOID);

/*
    sets up the SYS_TIMER ("spy" or tofu) screen: loads its sound bank, logo and
    background images, resets Ti's fields and advances Ti.Main_rtn
*/
VOID Title_spy_init(VOID);

/*
    dispatches to the spy-screen sub-routine selected by Ti.Sub_rtn0
*/
VOID Title_spy_main(VOID);

#ifdef _TITLE_C_

/*
    fades the spy-screen logo in and runs a fade on slot 3, then moves to Spy_sel;
    a button press skips ahead.  The press increments Sub_rtn0 even if the fade
    finished and set it to 1 in the same frame, which would index past the
    two-entry Title_spy_tbl
*/
static VOID Spy_sub0(VOID);

/*
    runs the spy screen's two-row menu.  Confirm, once fade slot 3 has finished,
    fades out and starts the game (row 0) or clears SYS_TIMER and
    SYS_TOFU_SURVIVOR and returns to the title (row 1); confirm before that
    speeds up the fade
*/
static VOID Spy_sel(VOID);

/*
    suspends task slot 0 and runs an information screen of two panels whose
    shared edge slides when a side is chosen with left/right.  Confirm on the left
    plays movie 5 and restarts the screen; confirm on the right sets SYS_TIMER;
    cancel sets Ti.Main_rtn to 1.  The last two resume task 0 and exit the
    current task.  No caller or table entry found
*/
static VOID Title_information(VOID);

#endif      // _TITLE_C_

/*
    resets G.pFree_work, loads INIT_TBL.DAT and copies its record G.Dummy8[1]
    (0x798 bytes) over G.SaveData
*/
VOID Init_tbl_load(VOID);

/*
    builds both buffers' sprite and draw-mode packets of all CELL_NUM Title_prim cells
    from Moji_work_tbl; with SYS_TOFU_SURVIVOR set, moves cell CELL_LOGO + 4 by +16 in x and
    -4 in y
*/
VOID Moji_set_work(VOID);

/*
    draws the four main-menu rows (cells 0-7), highlighting row Mode.  While
    Ti.Moji_move_cnt is non-zero, row No is raised by up to Dis pixels along a
    fourth-power curve (Flg selects the direction) and the other rows take
    brightness Ti.Moji_kido
*/
VOID Moji_SelectMode(ULONG Mode, ULONG No, ULONG Dis, ULONG Flg);

#ifdef _TITLE_C_

/*
    draws the three entries of the difficulty sub-menu (cells 8-13, two cells
    each): normal and rookie side by side and a third below.  Mode 0 highlights
    normal or rookie by Ti.Rookie_flg (0 or 1); Mode 1 highlights the third entry,
    where cell 13 gets the plain CLUT.  Other Mode values are not handled
*/
static VOID Moji_mode_disp(LONG Mode);

#endif      // _TITLE_C_

/*
    draws the MOJI_GAME_MODE_NUM rows of the game-mode sub-menu (two cells each,
    from CELL_GAME_MODE), highlighting row Mode.  With LOCALE_JA_JP there are three rows
    (Mode 0 to 2); otherwise there are two (Mode 0 or 1) and for Mode 1 cell CELL_GAME_MODE + 1
    gets the highlight CLUT while cell CELL_GAME_MODE + 3's CLUT is left unchanged
*/
VOID Moji_Game_mode(register ULONG Mode);

/*
    draws the three entries of the sound sub-menu (the six cells from CELL_SOUND,
    two cells each):
    stereo and mono side by side and a third below.  Mode 0 highlights stereo or
    mono by SOUND_MODE_MONO (clear or set); any other Mode highlights the third
    entry, where its second cell gets the plain CLUT
*/
VOID Moji_Sound(register ULONG Mode);

#ifdef _TITLE_C_

/*
    draws the spy screen's two menu rows (the four cells from CELL_SPY_SEL), highlighting row
    Ti.Cur
*/
static VOID Moji_spy_disp(VOID);

/*
    queues the four spy-screen logo cells from CELL_LOGO at brightness Kido_a with
    their semi-transparency set to Semi_trans, and cell CELL_LOGO + 4 at
    brightness Kido_b
*/
static VOID Title_logo_disp(ULONG Kido_a, ULONG Kido_b, LONG Semi_trans);

#endif      // _TITLE_C_

/*
    queues the license sprite (cell CELL_LICENSE), then calls Moji_Sample
*/
VOID Moji_License(VOID);

/*
    queues the "sample" sprite (cell CELL_SAMPLE); its table x of 320 is just past the
    right edge of the 320-pixel screen
*/
VOID Moji_Sample(VOID);

#ifdef _TITLE_C_

/*
    updates and draws the title background each frame: lowers Ti.Tile_kido by 2
    while non-zero; while Ti.Bg_cnt counts down, moves the three cells from CELL_BG (y0 =
    Ti.Bg_y + 0x4C, Bg_y 0 to -0x2E).  Once Bg_cnt < 0 and Main.Fade[0].Kido < 1
    it steps Ti.Fade_val / Ti.Fade_val2.  The first two cells from CELL_BG_FADE
    are queued at brightness Fade_val and the other two at Fade_val2, each pair while its value is positive
*/
static VOID Title_bg_disp(VOID);

/*
    sets the brightness of the current frame buffer's two Moji_tile_tbl tiles to
    Ti.Tile_kido and, while it is positive, queues them and the current buffer's
    draw-mode packet (Ti.Moji0 or Ti.Moji1)
*/
static VOID Title_moji_tile(VOID);

#endif      // _TITLE_C_

/*
    prepares a run according to G.System_flg (new game, SYS_TIMER, extra battle,
    demo or loaded save).  Starts the SELECT overlay for a new extra battle, and
    the OPENING overlay when none of extra battle, demo and SYS_TIMER is set.
    Queues the opening message (none for a new extra battle without SYS_TIMER),
    sets the player and save state, loads sound, stage, player and room, waits
    for the message and sets SYS_IN_GAME.  The Italian, German, French and Spanish
    builds print the message without attribute 0x4000 (proportional spacing).
    With SOUND_MODE_CHEAT set it also
    sets the cheat bits of SaveData.Weapon_mugen, else it clears every bit but
    the Gatling Gun's and MUGEN_MANUAL_AIM.  The Japanese build first sets or
    clears MUGEN_MANUAL_AIM by SOUND_MODE_MANUAL_AIM
*/
VOID Title_game_init(VOID);

#ifdef _TITLE_C_

/*
    adds Ti.Disp_add to Ti.Disp_cnt, reversing its sign when the count reaches 0
    or exceeds 0x30; the count flickers the selected-row highlight
*/
static VOID Title_disp_flicker(VOID);

#endif      // _TITLE_C_

#endif      // TITLE_H
