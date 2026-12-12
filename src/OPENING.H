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

#define OPENING_BG_FADE_IN          (1UL << 0)  // Opening_bg_flg: fade-in running
#define OPENING_BG_FADE_OUT         (1UL << 1)  // fade-out running
#define OPENING_BG_HIDE_SPRITES     (1UL << 2)  // fade-out end hides the sprites and selects draw mode 3; never set
#define OPENING_BG_KEEP_IDLE_DRAW   (1UL << 3)  // fade-out end selects draw mode 1 instead of 0

typedef struct OP_WORK
{
    UCHAR flg;          // bit 0 shown, 2 fade in, 3 fade out, 4 scroll up, 5 grow, 6 shrink
    UCHAR type;         // bits 4-7: 0 moji, 1 picture, 2 zoom moji; bit 4 set clears flg (always in Opening_trans_wait, in the draw outside the JA and TEX_PAL builds)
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
    OPENING task entry: runs Opening_init, then every frame calls the draw and
    scene handlers and draws the sprites. a held START (once Opening_skip_ok is
    set, and after 400 frames except in the JA build) starts the skip: at phase
    0 it fades out the BGM and screen and switches to scene 4, at phase 2 it
    selects the exit draw mode. never returns
 */
VOID Opening(VOID);

/*
    scene 4 handler: clears flg of the sprites with type bit 4. in skip phase
    1 it holds Opening_frame_cnt at 0 and, once the BGM fade is idle and the
    screen fade is done, hides all sprites, sets phase 2 with Opening_timer
    0x5A and restores the scene saved before the skip
 */
VOID Opening_trans_wait(VOID);

/*
    suspends task 0, resets the opening state, selects the scene from
    System_flg / Status_flg / Save_area (any other Save_area calls
    Opening_exit), loads the TIMs and, for scenes 0-3, starts the scene's BGM,
    sets its sprite list and loads its images
 */
VOID Opening_init(VOID);

/*
    waits for fade Opening_fade_no to finish, closes the main BGM, turns all
    voices off, sets a black background, turns fades 0 and 3 off, resumes
    task 0 and ends this task
 */
VOID Opening_exit(VOID);

/*
    background fade-in, called every frame: the first call starts the fade,
    sets BG_MODE_ROOM and selects draw mode 0; once the fade is done it
    selects draw mode 1 and clears OPENING_BG_FADE_IN
 */
VOID Opening_bg_fade_in(VOID);

/*
    background fade-out, called every frame: the first call starts the fade
    and selects draw mode 2; once the fade is done it clears
    OPENING_BG_FADE_OUT, selects draw mode 3, 1 or 0 per Opening_bg_flg and
    sets a black background. a caller that assigns Opening_bg_flg right after
    the first call clears OPENING_BG_FADE_OUT, so the next call starts the
    fade again
 */
VOID Opening_bg_fade_out(VOID);

/*
    idle draw handler; does nothing
 */
VOID Opening_draw_idle(VOID);

/*
    scene 0/1 timeline: steps Opening_seq_no through its cues (sprite
    visibility, XA voice, background and fades), driven by Opening_timer;
    then plays movies 3 and 15 and switches to scene 4 with the exit draw
    mode
 */
VOID Opening_timeline_a(VOID);

/*
    scene 2 timeline: like Opening_timeline_a with its own cues; plays movies
    3 and 16
 */
VOID Opening_timeline_b(VOID);

/*
    scene 3 timeline: like Opening_timeline_a with its own cues; plays movies
    3 and 16
 */
VOID Opening_timeline_c(VOID);

/*
    builds and queues this frame's POLY_FT4 packets for the shown sprites of
    Opening_sprite_cur: advances the per-type fade/scroll/zoom animation, then
    fills position, UV and colour from the Opening_moji_tbl / Opening_pict_tbl
    entry
 */
VOID Opening_sprite_draw(VOID);

/*
    sets flg of the sprites of the current scene from Opening_vis_mask: bits
    set get Flg, bits clear get 0 only when Clr_sw is nonzero. sprites with
    type bit 4 are then cleared outside the JA and TEX_PAL builds

    Flg     value for the sprites in the mask
    Clr_sw  nonzero clears the sprites outside the mask
 */
VOID Opening_vis_set(UCHAR Flg, UCHAR Clr_sw);

/*
    sets one Main.Fade[] entry: Kido = Ctrl, the colour of both tiles = Col
    (RGB) and their position and size from pPos, or the full 320x240 screen

    Fade_no  index into Main.Fade
    Ctrl     value for Kido
    Col      RGB colour
    pPos     pPos[0] packed x/y, pPos[1] packed w/h; NULL for the full screen
 */
VOID Opening_fade_set(INT Fade_no, USHORT Ctrl, ULONG Col, ULONG* pPos);

#endif      // OPENING_H
