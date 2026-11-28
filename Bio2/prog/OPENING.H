/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\OPENING.H
 */

#ifndef OPENING_H
#define OPENING_H

#include "DEF\TYPES.H"

#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

// sprite definition (10 bytes): text / picture tile of the opening TIMs
struct OP_MOJI_TBL
{
    USHORT tpage;       // texture page
    USHORT clut;        // CLUT id
    UCHAR u;            // source U origin
    UCHAR v;            // source V origin
    UCHAR uw;           // source U span (u1 = u + uw)
    UCHAR vh;           // source V span (v1 = v + vh)
    UCHAR w;            // destination width
    UCHAR h;            // destination height
};

// sprite work entry (12 bytes): one per displayed sprite of a scene
struct OP_WORK
{
    UCHAR flg;          // bit0 disp, bit2 fade in, bit3 fade out, bit4 scroll up, bit5 grow, bit6 shrink
    UCHAR type;         // hi nibble 0 moji, 1 picture, 2 zoom moji; bit4 set (so every picture) = always cleared
    UCHAR ot;           // offset added to G.pOt1
    UCHAR no;           // index into Opening_moji_tbl / Opening_pict_tbl
    USHORT x;           // screen x position
    USHORT y;           // screen y position
    LONG rgb;           // packed fade colour (r,g,b,0)
};

// local view of one Main.Fade[] entry (76 bytes), laid out to match its real field offsets
struct OP_FADE
{
    SHORT Kido;             // current fade level, -1 when idle
    SHORT Add;              // per-frame fade delta
    UCHAR Mask;             // semi-transparency rate
    UCHAR Rgb_mask[3];      // red/green/blue channel masks
    UCHAR Pri;              // ordering-table priority
    UCHAR Dummy[3];         // padding
    TILE T[2];              // fade overlay tile, one per display buffer
    DR_MODE Dr_mode[2];     // fade draw mode, one per display buffer
    RECT Rect;              // screen rect written by Fade_set and Fade_adjust
};

extern USHORT Opening_cd_no[10];       // Cd_read file codes for Opening_init
extern VOID* Opening_draw_tbl[4];      // draw-mode dispatch table
extern VOID* Opening_scene_tbl[5];     // scene dispatch table

extern UCHAR Opening_fade_no;          // Main.Fade[] slot used by the background fades and waited on by Opening_exit
extern USHORT Opening_seq_no;          // current step of the active timeline
extern ULONG Opening_frame_cnt;        // frame counter for the skip gate; zeroed during skip phase 1, wraps to 0x191
extern USHORT Opening_scene_saved;     // scene to resume after the skip transition
extern UCHAR Opening_skip_ok;          // nonzero while the pad skip is allowed
extern SHORT Opening_sprite_num;       // number of entries in Opening_sprite_cur
extern UCHAR Opening_draw_mode;        // index into Opening_draw_tbl
extern USHORT Opening_timer;           // per-timeline frame counter
extern USHORT Opening_scene_no;        // index into Opening_scene_tbl
// skip-transition phase: 0 none, 1 skip fade running, 2 fade over or end-of-timeline fade started
// (a held START can now leave, once Opening()'s frame-count and skip_ok gate passes), 3 leaving
extern UCHAR Opening_trans_phase;

extern POLY_FT4 Opening_prim[2][32];   // double-buffered sprite primitive list

extern OP_MOJI_TBL Opening_moji_tbl[14]; // moji (text) sprite tiles, indexed by OP_WORK.no
extern OP_MOJI_TBL Opening_pict_tbl[22]; // picture sprite tiles, indexed by OP_WORK.no

extern OP_WORK Opening_sprite_s1[28];  // scene 0/1 sprite list
extern OP_WORK Opening_sprite_s2[12];  // scene 2 sprite list
extern OP_WORK Opening_sprite_s3[18];  // scene 3 sprite list

extern OP_WORK* Opening_sprite_cur;    // active scene's sprite list
extern SHORT Opening_scroll_dy;        // per-frame scroll delta for scrolling moji sprites
extern SHORT Opening_blink_dy;         // per-frame size delta for zoom moji sprites
extern USHORT Opening_scroll_cnt;      // scroll phase counter
extern USHORT Opening_blink_cnt;       // blink/zoom phase counter
// bits of Opening_bg_flg, the background crossfade state
#define OPENING_BG_FADE_IN          (1UL << 0)  // fade-in active
#define OPENING_BG_FADE_OUT         (1UL << 1)  // fade-out active
#define OPENING_BG_HIDE_SPRITES     (1UL << 2)  // on fade-out end hide sprites and take draw mode 3 (exit); never set
#define OPENING_BG_KEEP_IDLE_DRAW   (1UL << 3)  // end the fade-out in idle draw mode 1 instead of mode 0

extern UCHAR Opening_bg_flg;           // OPENING_BG_* bits
extern ULONG Opening_vis_mask;         // bitmask of sprite indices affected by the next Opening_vis_set call

/*
    OPENING task entry: runs Opening_init, then every frame calls the current
    draw handler and scene handler and draws the sprites. once
    Opening_frame_cnt is over 400 and skipping is allowed, a held START
    starts the BGM and screen fade-outs and switches to scene 4 (phase 0), or
    at phase 2 switches to the exit draw handler. never returns
 */
VOID Opening(VOID);

/*
    scene 4 handler: clears the type bit 4 sprites every call. during skip
    phase 1 it zeroes Opening_frame_cnt and, once the BGM fade is idle and
    the screen fade is done, hides all sprites, sets phase 2 with the timer
    at 0x5A and restores the scene saved before the skip
 */
VOID Opening_trans_wait(VOID);

/*
    suspends task 0, resets the opening state, selects the scene from
    System_flg / Status_flg / Save_area (calling Opening_exit for any other
    Save_area), loads the TIMs and, for scenes 0-3, starts the scene's BGM,
    sets its sprite list and loads its images
 */
VOID Opening_init(VOID);

/*
    waits for fade Opening_fade_no to finish, closes the main BGM channel,
    turns all voices off, sets a black background, turns fades 0 and 3 off,
    resumes task 0 and ends this task
 */
VOID Opening_exit(VOID);

/*
    background fade-in, called repeatedly: the first call starts the fade,
    sets background mode 0 and selects draw mode 0 (this function); once the
    fade is done, selects idle draw mode 1 and clears OPENING_BG_FADE_IN
 */
VOID Opening_bg_fade_in(VOID);

/*
    background fade-out, called repeatedly: the first call starts the fade
    and selects draw mode 2 (this function); once the fade is done, clears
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
    scene 0/1 timeline: steps Opening_seq_no through its cue list of sprite
    visibility changes, XA voice cues, background changes and fades, driven
    by Opening_timer; then plays movies 3 and 15 and switches to scene 4 and
    the exit draw handler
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
    builds and queues this frame's POLY_FT4 primitives for every active
    sprite in Opening_sprite_cur: advances the per-type fade/scroll/zoom
    animation, then fills position, UV and colour fields from the
    matching Opening_moji_tbl / Opening_pict_tbl entry
 */
VOID Opening_sprite_draw(VOID);

/*
    sets or clears the flg field of every sprite in the current scene
    according to Opening_vis_mask: bits set in the mask get Flg, bits
    clear get 0 only if Clr_sw is nonzero; sprites with type bit 4 set are
    always cleared
 */
VOID Opening_vis_set(UCHAR Flg, UCHAR Clr_sw);

/*
    sets one Main.Fade[] entry directly: Kido = Ctrl, both tiles' colour =
    Col, and both tiles' position and size from pPos[0] and pPos[1], or the
    full 320x240 screen when pPos is NULL
 */
VOID Opening_fade_set(INT Fade_no, USHORT Ctrl, ULONG Col, ULONG* pPos);

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // OPENING_H
