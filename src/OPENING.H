/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\OPENING.H
 */

#ifndef OPENING_H
#define OPENING_H

#include "TYPES.H"

#include "SND.H"

#define OPENING_BG_FADE_IN          (1UL << 0)  // Open_bg_flg: fade-in running
#define OPENING_BG_FADE_OUT         (1UL << 1)  // fade-out running
#define OPENING_BG_HIDE_SPRITES     (1UL << 2)  // fade-out end hides the sprites and selects OP_DRAW_EXIT; never set
#define OPENING_BG_KEEP_IDLE_DRAW   (1UL << 3)  // fade-out end selects OP_DRAW_IDLE instead of OP_DRAW_FADE_IN

#define OP_SCENE_PL0_A              0       // Open_scene_no / Open_scene_saved: timeline a
#define OP_SCENE_PL1_A              1       // timeline a
#define OP_SCENE_PL0_B              2       // timeline b
#define OP_SCENE_PL1_B              3       // timeline c
#define OP_SCENE_WAIT               4       // Open_trans_wait

#define OP_TRANS_NONE               0       // Open_trans_phase: not skipping
#define OP_TRANS_FADE               1       // skip fade running
#define OP_TRANS_READY              2       // skip fade over or timeline end fade; START leaves
#define OP_TRANS_LEAVE              3       // leaving

#define OP_DRAW_FADE_IN             0       // Open_draw_mode: Open_bg_fade_in
#define OP_DRAW_IDLE                1       // Open_draw_idle
#define OP_DRAW_FADE_OUT            2       // Open_bg_fade_out
#define OP_DRAW_EXIT                3       // Open_exit

#define OP_SEQ_INIT                 0       // Open_seq_no: first step of every timeline

#define OP_A_CUE1                   1       // timeline a: background in, XA 1, caption 1
#define OP_A_CUE2                   2       // scrolling moji, XA 2, captions 2-3
#define OP_A_CUE3                   3       // shrinking moji, moji set 2, XA 3, caption 4
#define OP_A_CUE4                   4       // second background, XA 4, caption 5
#define OP_A_CUE5                   5       // growing moji, moji set 3, XA 5, captions 6-7, fade out
#define OP_A_MOVIE1                 6       // starts MOVIE_OPN1ST once the BGM fade is idle
#define OP_A_MOVIE1_WAIT            7       // first movie playing
#define OP_A_MOVIE2                 8       // starts MOVIE_OPN2ND
#define OP_A_MOVIE2_WAIT            9       // second movie playing
#define OP_A_END                    10      // short delay, then exit

#define OP_B_CUE1                   1       // timeline b: XA 6, caption 1
#define OP_B_CUE2                   2       // XA 7 and 8, caption 2, then background in
#define OP_B_CUE3                   3       // XA 9, caption 3, then background out
#define OP_B_CUE4                   4       // XA 10, caption 4
#define OP_B_CUE5                   5       // XA 11, caption 5, then second background in
#define OP_B_CUE6                   6       // XA 12, caption 6, fade out
#define OP_B_MOVIE1                 7       // starts MOVIE_OPN1ST once the BGM fade is idle
#define OP_B_MOVIE1_WAIT            8       // first movie playing
#define OP_B_MOVIE2                 9       // starts MOVIE_OPN2NDR
#define OP_B_MOVIE2_WAIT            10      // second movie playing
#define OP_B_END                    11      // short delay, then exit

#define OP_C_CUE1                   1       // timeline c: XA 6, caption 1
#define OP_C_CUE2                   2       // XA 7, caption 2
#define OP_C_CUE3                   3       // XA 8, caption 3
#define OP_C_CUE4                   4       // XA 9, caption 4, then background in
#define OP_C_CUE5                   5       // XA 14, no caption, then background out
#define OP_C_CUE6                   6       // XA 10, caption 5
#define OP_C_CUE7                   7       // XA 11, caption 6
#define OP_C_CUE8                   8       // XA 12, caption 7, second background in, caption 8
#define OP_C_CUE9                   9       // XA 13, caption 9, fade out
#define OP_C_MOVIE1                 10      // starts MOVIE_OPN1ST once the BGM fade is idle
#define OP_C_MOVIE1_WAIT            11      // first movie playing
#define OP_C_MOVIE2                 12      // starts MOVIE_OPN2NDR
#define OP_C_MOVIE2_WAIT            13      // second movie playing
#define OP_C_END                    14      // short delay, then exit

#define OP_FLG_OFF                  0x00    // OP_WORK flg: not drawn
#define OP_FLG_SHOWN                0x01    // drawn
#define OP_FLG_02                   0x02    // set with every show value, never tested; cleared when a fade-in ends
#define OP_FLG_FADE_IN              0x04    // rgb rises
#define OP_FLG_FADE_OUT             0x08    // rgb falls; a picture is cleared
#define OP_FLG_SCROLL               0x10    // moji scrolls up
#define OP_FLG_GROW                 0x20    // zoom moji grows
#define OP_FLG_SHRINK               0x40    // zoom moji shrinks

#define OP_SHOW_FADE_IN             (OP_FLG_SHOWN | OP_FLG_02 | OP_FLG_FADE_IN)     // Open_vis_set values
#define OP_SHOW_FADE_OUT            (OP_FLG_SHOWN | OP_FLG_02 | OP_FLG_FADE_OUT)

#define OP_KIND_SHIFT               4       // OP_WORK type: bits 4-7 are the kind, the low bits are not read
#define OP_KIND_MOJI                0
#define OP_KIND_PICT                1
#define OP_KIND_ZOOM                2
#define OP_TYPE_MOJI                (OP_KIND_MOJI << OP_KIND_SHIFT)
#define OP_TYPE_PICT                (OP_KIND_PICT << OP_KIND_SHIFT)
#define OP_TYPE_ZOOM                (OP_KIND_ZOOM << OP_KIND_SHIFT)

typedef struct OP_WORK
{
    UCHAR flg;          // OP_FLG_*
    UCHAR type;         // OP_TYPE_*; the OP_TYPE_PICT bit clears flg (always in Open_trans_wait; in the draw and Open_vis_set outside the JA and TEX_PAL builds)
    UCHAR ot;           // offset added to G.pOt1
    UCHAR no;           // index into Opening_moji_tbl / Opening_pict_tbl
    USHORT x;           // screen x
    USHORT y;           // screen y
    LONG rgb;           // fade colour, packed (r, g, b, 0)
} OP_WORK;

typedef struct
{
    UCHAR t[5];    // G.Ctpage per TIM
} OP_CTPAGE_TBL;

typedef union
{
    BGMCTR bgm;    // BGM request
    USHORT idx;    // loop index, in the same stack slot
} OP_BGM_IDX;

/*
    OPENING task entry: runs Open_init, then every frame calls the draw and
    scene handlers and draws the sprites. a held START (once Open_skip_ok is
    set, and after 400 frames except in the JA build) starts the skip: at phase
    OP_TRANS_NONE it fades out the BGM and screen and switches to
    OP_SCENE_WAIT, at OP_TRANS_READY it selects OP_DRAW_EXIT. never returns
 */
VOID Open(VOID);

/*
    OP_SCENE_WAIT handler: clears flg of the OP_TYPE_PICT sprites. in
    OP_TRANS_FADE it holds Open_frame_cnt at 0 and, once the BGM fade is idle and the
    screen fade is done, hides all sprites, sets OP_TRANS_READY with Open_timer
    0x5A and restores the scene saved before the skip
 */
VOID Open_trans_wait(VOID);

/*
    suspends task 0, resets the opening state, selects the scene from
    System_flg / Status_flg / Save_area (any other Save_area calls
    Open_exit), loads the TIMs and, for scenes 0-3, starts the scene's BGM,
    sets its sprite list and loads its images
 */
VOID Open_init(VOID);

/*
    waits for fade Open_fade_no to finish, closes the main BGM, turns all
    voices off, sets a black background, turns fades 0 and 3 off, resumes
    task 0 and ends this task
 */
VOID Open_exit(VOID);

/*
    background fade-in, called every frame: the first call starts the fade,
    sets BG_MODE_ROOM and selects OP_DRAW_FADE_IN; once the fade is done it
    selects OP_DRAW_IDLE and clears OPENING_BG_FADE_IN
 */
VOID Open_bg_fade_in(VOID);

/*
    background fade-out, called every frame: the first call starts the fade
    and selects OP_DRAW_FADE_OUT; once the fade is done it clears
    OPENING_BG_FADE_OUT, selects OP_DRAW_EXIT, _IDLE or _FADE_IN per Open_bg_flg and
    sets a black background. a caller that assigns Open_bg_flg right after
    the first call clears OPENING_BG_FADE_OUT, so the next call starts the
    fade again
 */
VOID Open_bg_fade_out(VOID);

/*
    idle draw handler; does nothing
 */
VOID Open_draw_idle(VOID);

/*
    timeline of OP_SCENE_PL0_A / PL1_A: steps Open_seq_no through its cues (sprite
    visibility, XA voice, background and fades), driven by Open_timer;
    then plays movies 3 and 15 and switches to OP_SCENE_WAIT with
    OP_DRAW_EXIT
 */
VOID Open_timeline_a(VOID);

/*
    OP_SCENE_PL0_B timeline: like Open_timeline_a with its own cues; plays movies
    3 and 16
 */
VOID Open_timeline_b(VOID);

/*
    OP_SCENE_PL1_B timeline: like Open_timeline_a with its own cues; plays movies
    3 and 16
 */
VOID Open_timeline_c(VOID);

/*
    builds and queues this frame's POLY_FT4 packets for the shown sprites of
    Open_sprite_cur: advances the per-type fade/scroll/zoom animation, then
    fills position, UV and colour from the Opening_moji_tbl / Opening_pict_tbl
    entry
 */
VOID Open_sprite_draw(VOID);

/*
    sets flg of the sprites of the current scene from Open_vis_mask: bits
    set get Flg, bits clear get 0 only when Clr_sw is nonzero. sprites with
    the OP_TYPE_PICT bit are then cleared outside the JA and TEX_PAL builds

    Flg     value for the sprites in the mask
    Clr_sw  nonzero clears the sprites outside the mask
 */
VOID Open_vis_set(UCHAR Flg, UCHAR Clr_sw);

/*
    sets one Main.Fade[] entry: Kido = Ctrl, the colour of both tiles = Col
    (RGB) and their position and size from pPos, or the full 320x240 screen

    Fade_no  index into Main.Fade
    Ctrl     value for Kido
    Col      RGB colour
    pPos     pPos[0] packed x/y, pPos[1] packed w/h; NULL for the full screen
 */
VOID Open_fade_set(INT Fade_no, USHORT Ctrl, ULONG Col, ULONG* pPos);

#endif      // OPENING_H
