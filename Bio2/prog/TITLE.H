/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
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
    UCHAR Sub_rtn0;             // sub-state index into Title_main_tbl / Title_ex_tbl
    UCHAR Sub_rtn1;             // secondary sub-state (menu/background/extra-mode sequencing)
    UCHAR Sub_rtn2;             // secondary sub-state (menu/extra-mode sequencing)
    UCHAR Sub_rtn3;             // secondary sub-state (extra-mode mode-select sequencing)
    UCHAR Stereo_bak;           // G.Sound_mode backup while adjusting the stereo setting
    UCHAR Sel_mode;             // chosen main-menu entry, passed on to Moji_Sel
    UCHAR Cur;                  // cursor position within the current menu
    UCHAR Disp_cnt;             // flicker/brightness counter for the selected-row highlight
    SCHAR Disp_add;             // per-frame delta applied to Disp_cnt
    UCHAR Moji_move_cnt;        // frame counter for a menu row's slide in/out animation
    UCHAR Moji_kido;            // brightness of the row sliding out
    UCHAR Moji_kido2;           // brightness of the row sliding in
    UCHAR Rookie_cnt;           // write-only; cleared alongside Rookie_flg, never read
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
    struct TITLE_PRIM* Prim;    // pointer to the Title overlay's prim-cell buffer (Title_prim)
    SHORT Fade_val;             // background fade brightness level
    SHORT Fade_add;             // per-frame delta applied to Fade_val/Fade_val2
    SHORT Fade_val2;            // secondary background fade brightness level
    UCHAR Ex_rtn;               // sub-state for Title_fade_wait's fade sequence
    UCHAR Ex_cur;               // selected extra-mode character index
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
    UCHAR flag;                 // semi-trans flag
    UCHAR rate;                 // tpage mode
};

extern TITLE_WORK Ti;                // the Title overlay's per-frame work state

#define Title_prim (Ti.Prim)          // pointer to the Title overlay's prim-cell buffer

extern ULONG Padd2_mode;              // pad2 input mode; unused in this source tree
extern ULONG Card_head[128];          // memory card file header template (icon frames, title, CLUT, icon bitmaps); unread by this overlay
extern T_MOJI_TBL Moji_work_tbl[62];  // per-cell layout for every Title_prim sprite, read by Moji_set_work
extern TILE Frame[2][4];              // draw-mode packets owned elsewhere; unused in this file

// Ex_mode_sel_flg, Ex_room_work, Sel_mode_flg, Rookie_flg_bak, Game_mode_flg and Sound_sel_flg are
// function-local statics inside their owning functions in TITLE.C, not file-scope globals.

extern USHORT Open_msg_ptr[6];   // byte offset into Open_msg_00 of each opening message
extern UCHAR Open_msg_00[];      // packed opening-message text/control-code data
extern UCHAR Ex_battle_life[];   // per-character starting life class for extra-mode battles
extern TILE Moji_tile_tbl[2][2]; // the two moji background tiles, one pair per frame buffer
extern TILE Info_tile[2][4];     // the information screen's two sliding panel tiles, one pair per frame buffer
extern DR_MODE Frame_d[2][4];    // draw-mode packets for Info_tile
extern VOID* Title_info_tbl[7];  // unused in this file; owned elsewhere

/*
    sets up the extra-mode title screen: loads its background/texture images,
    resets Ti's extra-mode fields and starts the fade in
*/
extern VOID Title_ex_init(VOID);

/*
    dispatches to the extra-mode sub-routine selected by Ti.Sub_rtn0
*/
extern VOID Title_ex_main(VOID);

/*
    loads the extra-mode result overlay and moves the title state machine on to it
*/
extern VOID Ex_battle_result(VOID);

/*
    the Title overlay's per-frame entry point; dispatches through Title_rtn_tbl on
    Ti.Main_rtn, loading the extra-mode result sound block first when ExData[0] is set
*/
extern VOID Title(VOID);

/*
    shows the Capcom logo/intro movie once, then moves on to the title, spy screen
    or extra-mode screen as appropriate
*/
extern VOID Capcom_logo(VOID);

/*
    loads the title background and moji textures from disc
*/
extern VOID Title_bg_load(VOID);

/*
    copies the title background image into the display buffer
*/
extern VOID Title_bg_reload(VOID);

/*
    resets Ti for the main title screen and sets up its moji tiles and draw modes
*/
extern VOID Title_init(VOID);

/*
    dispatches through Title_main_tbl on Ti.Sub_rtn0, then draws the scrolling background
*/
extern VOID Title_main(VOID);

/*
    hands off from the title task to the game loop
*/
extern VOID Title_main_game(VOID);

/*
    fades the title logo in, then starts the main menu once a button is pressed or the fade completes
*/
extern VOID Title_main_wait(VOID);

/*
    runs the main menu (fades, demo timeout, sub-menu dispatch) and starts the chosen game mode
*/
extern VOID Title_main_select(VOID);

/*
    draws the main menu's moji text for the current selection/sub-mode
*/
extern VOID Moji_Sel(VOID);

/*
    runs the top-level main-menu cursor and selects new game / load / option / continue by Cur
*/
extern VOID Title_sel_menu(VOID);

/*
    runs the new-game difficulty (normal/rookie) sub-menu
*/
extern VOID Title_sel_mode(VOID);

/*
    runs the sound (mono/stereo) sub-menu
*/
extern VOID Title_sel_sound(VOID);

/*
    runs the memory-card load screen and returns to the appropriate title state
*/
extern VOID Title_main_load(VOID);

/*
    runs the config/option screen and returns to the title
*/
extern VOID Title_main_option(VOID);

/*
    unused information-screen entry; does nothing
*/
extern VOID Title_main_information(VOID);

/*
    sets up the spy ("tofu") screen: loads its logo/background images and resets
    Ti's spy-screen fields
*/
extern VOID Title_spy_init(VOID);

/*
    dispatches to the spy-screen sub-routine selected by Ti.Sub_rtn0
*/
extern VOID Title_spy_main(VOID);

/*
    sets up a new or resumed game's player/save state and starts the first stage
*/
extern VOID Title_game_init(VOID);

/*
    loads the save-data initial-values table from disc into G.SaveData
*/
extern VOID Init_tbl_load(VOID);

/*
    builds every Title_prim sprite/draw-mode cell from Moji_work_tbl, nudging the
    spy-mode sprite for the tofu-survivor variant
*/
extern VOID Moji_set_work(VOID);

/*
    draws the four main-menu rows, sliding row No by Dis scaled by the fourth power
    of the slide position and highlighting row Mode
*/
extern VOID Moji_SelectMode(ULONG Mode, ULONG No, ULONG Dis, ULONG Flg);

/*
    draws the arrange-mode game-mode sub-menu's row, highlighting the selected mode
*/
extern VOID Moji_Game_mode(register ULONG Mode);

/*
    draws the sound sub-menu's rows, highlighting mono or stereo
*/
extern VOID Moji_Sound(register ULONG Mode);

/*
    queues the license-text sprite, then the sample sprite
*/
extern VOID Moji_License(VOID);

/*
    queues the "sample" watermark sprite
*/
extern VOID Moji_Sample(VOID);

// file-local helpers (TITLE.C), in the order they appear there

/*
    fades the extra-mode title in, then advances to the next extra-mode sub-routine
*/
static VOID Ex_fade(VOID);

/*
    dispatches to the extra-mode character/mode sub-routine selected by Ti.Sub_rtn1
*/
static VOID Ex_rtn1(VOID);

/*
    lets the player pick an extra-mode character, then starts its vibration cue and advances the state
*/
static VOID Ex_pl_sel(VOID);

/*
    slides the extra-mode mode list in, lets the player choose a mode, then slides it back out
*/
static VOID Ex_mode_sel(VOID);

/*
    waits for the fade to finish, then starts the chosen extra-mode game, returns to
    the title, or restarts into extra-mode select
*/
static VOID Ex_mode_wait(VOID);

/*
    draws the open-message moji sprites while Ti.Timer counts down, and the
    message-select sprites, highlighting the current one
*/
static VOID Title_moji_disp(ULONG Cur, ULONG Pass_mask, LONG Disp_dist, LONG Disp_dir);

/*
    draws the eight mode-menu moji, highlighting the selected one
*/
static VOID Title_mode_disp(LONG Mode, LONG Sel_no);

/*
    runs the sound-fade-in / fade-out sequence selected by Mirror, returning 1 once it completes
*/
static LONG Title_fade_wait(LONG Mirror);

/*
    resets the background scroll for returning to the main title and hands control back to Title_main_wait
*/
static VOID Title_bg_init(VOID);

/*
    runs the arrange-mode game-mode sub-menu
*/
static VOID Title_game_mode_sel(VOID);

/*
    queues the four spy-screen logo sprites at brightness Kido_a and the fifth sprite at brightness Kido_b
*/
static VOID Title_logo_disp(ULONG Kido_a, ULONG Kido_b, LONG Semi_trans);

/*
    scrolls and fades the title background tiles each frame
*/
static VOID Title_bg_disp(VOID);

/*
    sets the brightness of the two Moji_tile_tbl overlay tiles and queues them while Ti.Tile_kido is positive
*/
static VOID Title_moji_tile(VOID);

/*
    draws the new-game difficulty sub-menu's two rows, highlighting rookie or normal
*/
static VOID Moji_mode_disp(LONG Mode);

/*
    draws the spy-screen's two character-select sprites, highlighting the current one
*/
static VOID Moji_spy_disp(VOID);

/*
    bounces Ti.Disp_cnt between 0 and 0x30 by Ti.Disp_add to flicker the selected-row highlight
*/
static VOID Title_disp_flicker(VOID);

/*
    fades the spy-screen logo in, then advances to the spy-screen select state
*/
static VOID Spy_sub0(VOID);

/*
    lets the player pick the spy character or quit, fades out, and starts the chosen game or returns to the title
*/
static VOID Spy_sel(VOID);

/*
    runs the information screen's two scrolling panels, starting the movie or
    returning to the timer-mode title depending on the chosen panel
*/
static VOID Title_information(VOID);

#endif /* TITLE_H */
