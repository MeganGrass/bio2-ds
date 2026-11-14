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
    UCHAR flg;          // bit0 disp, bit2 fade in, bit3 fade out, bit4 scroll up, bit5 zoom out, bit6 zoom in
    UCHAR type;         // hi nibble 0 moji, 1 picture, 2 zoom moji; bit4 set = always cleared
    UCHAR ot;           // OT priority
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

extern USHORT Opening_cd_no[10];       // Cd_read file codes for Opening_init and the scene timelines
extern VOID* Opening_draw_tbl[4];      // draw-mode dispatch table
extern VOID* Opening_scene_tbl[5];     // scene dispatch table

extern UCHAR Opening_fade_no;          // index into Main.Fade[] used by the current OP_FADE call
extern USHORT Opening_seq_no;          // current step of the active timeline
extern ULONG Opening_frame_cnt;        // frames elapsed since Opening_init; drives the skip gate
extern USHORT Opening_scene_saved;     // scene to resume after the skip transition
extern UCHAR Opening_skip_ok;          // nonzero while the pad skip is allowed
extern SHORT Opening_sprite_num;       // number of entries in Opening_sprite_cur
extern UCHAR Opening_draw_mode;        // index into Opening_draw_tbl
extern USHORT Opening_timer;           // per-timeline frame counter
extern USHORT Opening_scene_no;        // index into Opening_scene_tbl
extern UCHAR Opening_trans_phase;      // skip-transition phase (0-3)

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
/* Bits of Opening_bg_flg, the background crossfade state */
#define OPENING_BG_FADE_IN          (1UL << 0)  // fade-in active
#define OPENING_BG_FADE_OUT         (1UL << 1)  // fade-out active
#define OPENING_BG_HIDE_SPRITES     (1UL << 2)  // hide sprites when fade-out completes
#define OPENING_BG_KEEP_IDLE_DRAW   (1UL << 3)  // keep idle draw mode when fade-out completes

extern UCHAR Opening_bg_flg;           // bit0 fade-in active, bit1 fade-out active, bit2 hide sprites when fade-out completes, bit3 keep idle draw mode when fade-out completes
extern ULONG Opening_vis_mask;         // bitmask of sprite indices affected by the next Opening_vis_set call

/*
    draws the active draw/scene handlers and the sprites, then advances
    Opening_frame_cnt; after frame 400, holding the pad skip button starts
    the BGM fade and skip transition to scene 4
 */
VOID Opening(VOID);

/*
    skip-transition handler: clears the 0x10-flagged sprites every call;
    once the fade finishes it sets phase 2 with a 0x5A-frame timer and
    restores the scene saved before the skip
 */
VOID Opening_trans_wait(VOID);

/*
    selects the scene from System_flg / Status_flg / Save_area, loads the
    TIM banks for the chosen scene, and starts its BGM and sprite list
 */
VOID Opening_init(VOID);

/*
    waits for the current fade to finish, mutes both BGM channels and all
    voices, restores the background mode, resets the edit fades, and exits
    the task
 */
VOID Opening_exit(VOID);

/*
    drives the background crossfade-in: starts the OP_FADE fade-in and
    switches to the fade draw mode, then on completion clears the flag and
    returns to the idle draw mode
 */
VOID Opening_bg_fade_in(VOID);

/*
    drives the background crossfade-out: starts the OP_FADE fade-out and
    switches to the fade draw mode, then on completion clears the flag,
    hides the sprites or restores the idle/draw-tbl[1] mode per
    Opening_bg_flg, and restores the background mode
 */
VOID Opening_bg_fade_out(VOID);

/*
    idle draw handler; does nothing
 */
VOID Opening_draw_idle(VOID);

/*
    scene 0/1 timeline: steps Opening_seq_no through its per-frame cue
    list of visibility masks, XA voice cues and BGM/fade transitions,
    driven by Opening_timer, and starts the FMV sequence at the end
 */
VOID Opening_timeline_a(VOID);

/*
    scene 2 timeline; same structure as Opening_timeline_a
 */
VOID Opening_timeline_b(VOID);

/*
    scene 3 timeline; same structure as Opening_timeline_a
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
    clear get 0 only if Clr_sw is nonzero; 0x10-type sprites are always
    cleared
 */
VOID Opening_vis_set(UCHAR Flg, UCHAR Clr_sw);

/*
    initialises one Main.Fade[] entry for use by OP_FADE: sets the kido
    and colour and, when pPos is given, the rectangle to pPos[0]/pPos[1];
    otherwise defaults to the full screen
 */
VOID Opening_fade_set(INT Fade_no, USHORT Ctrl, ULONG Col, ULONG* pPos);

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // OPENING_H
