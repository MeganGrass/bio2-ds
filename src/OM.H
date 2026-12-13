/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\OM.H
 */

#ifndef OM_H
#define OM_H

#include "TYPES.H"

#include <LIBGPU.H>
#include "OMA.H"

#define OM_FALL_IDLE               0    // Routine_0 of a falling box: not falling
#define OM_FALL_START              1    // set up the fall
#define OM_FALL_DROP               2    // tip over and drop
#define OM_FALL_BOUNCE             3    // bounce
#define OM_FALL_SETTLE             4    // settle
#define OM_FALL_TIP_FRAMES         13   // Routine_1 frame count: gravity and ground test start

typedef struct CC_PARTS_WORK
{
    UCHAR Cc_ctr;               // COL_CHG (bit 7) colour change, bit 6 texture change; low bits step mode (0-4)
    UCHAR Cc_cnt;               // frame counter, advanced by the step mode
    UCHAR Cc_wait;              // frames held per animation frame
    UCHAR Cc_num;               // number of animation frames; the frame shown in step mode 0
    USHORT Cc_pos_x;            // texture page origin x in VRAM, set by Tex_chg_init
    USHORT Cc_pos_y;            // texture page origin y in VRAM, set by Tex_chg_init
    DR_MOVE Cc_dr_move[2];      // VRAM copy packet queued into Ot2, one per draw buffer
    RECT Cc_dr_rect[2];         // source rect of the copy, one per draw buffer
    OBJ_MODEL_WORK* pOm;        // object model the part animates
} CC_PARTS_WORK;

typedef struct CC_WORK
{
    CC_PARTS_WORK Cc_parts[30]; // animated parts
    USHORT Ccol_old;            // unused
    UCHAR Ccol_no;              // number of Cc_parts entries in use
    UCHAR Ctex_old;             // Tpage registered last by Tex_chg_init, 0xFF when none
    UCHAR Unknown_tail[100];    // padding, never accessed
} CC_WORK;

extern CC_WORK Cc_work;

/*
    sets up object slot Om_no for a model: maps the TMD to the slot's texture
    page and CLUT (skipped when it is the TMD mapped last), clears the routine
    bytes, sets Poly_rgb to grey and builds the GT3/GT4 packets at G.pFree_work

    Om_no     slot of G.Ob_model
    pTmd_adr  TMD of the model
 */
VOID Om_init(ULONG Om_no, ULONG* pTmd_adr);

/*
    points every polygon packet of the part's model at its own colour CLUT row
    (VRAM x 0x130, y 0x1E0 + Col_wk_no) and sets up the two source rects of the
    copy (16 x 1, on the packets' original CLUT line)

    Col_wk_no  index of the part in Cc_work.Cc_parts
    pCcp       the part
 */
VOID Col_chg_init(ULONG Col_wk_no, CC_PARTS_WORK* pCcp);

/*
    starts texture animation of a part unless its model's Tpage is the one
    registered last: records the Tpage, adds 1 to Cc_num, loads Cc_cnt from
    Cc_wait, sets the page origin and sizes both source rects (0x20 x 0x40)

    Col_wk_no  index of the part in Cc_work.Cc_parts
    pCcp       the part (pOm gives the model)
 */
VOID Tex_chg_init(ULONG Col_wk_no, CC_PARTS_WORK* pCcp);

/*
    per-frame colour/texture animation: updates each part's source rect and
    copy packet and queues the packet into Ot2. a part with neither COL_CHG nor
    bit 6 in Cc_ctr is queued without being rebuilt
 */
VOID Tex_ctr(VOID);

/*
    colour animation step: sets pRect->x to 16 * the current frame; modes 1-4
    also step Cc_cnt

    pCcp   the part
    pRect  source rect to set
    Ctr    step mode: 0 shows frame Cc_num, 1 plays once, 2 loops,
           3/4 ping-pong forward/backward
 */
VOID Col_chg(CC_PARTS_WORK* pCcp, RECT* pRect, ULONG Ctr);

/*
    texture animation step: sets pRect x/y to the current frame (frames laid
    out 4 per column, 0x20 x 0x40 each); modes 1-4 also step Cc_cnt

    pCcp   the part
    pRect  source rect to set
    Ctr    step mode: 0 shows frame Cc_num (without the page origin), 1 plays
           once, 2 loops back to frame 1, 3/4 ping-pong forward/backward,
           turning forward again at frame 1
 */
VOID Tex_chg(CC_PARTS_WORK* pCcp, RECT* pRect, ULONG Ctr);

/*
    per-frame object model update, skipped while STOP_OM is set: colour/texture
    animation, box falls, object vs. enemy/player collision, and the player
    pushing a pushable object
 */
VOID Om_move(VOID);

/*
    draws every live, visible object of the room (water, bomb effect, unlit or
    lit; other than water only when in the current cut or OM_FORCE_DRAW is set)
    and records the position and hit-box centre as the previous-frame values.
    each bomb-effect draw adds 1 to the part's Cnt0, and the object is
    disabled when the whole halfword is 30; bit 15 is part of that test, so
    from the 0x8000 stored by Om_explosion_set it matches after 0x801E draws
 */
VOID Om_trans(VOID);

/*
    one frame of a box's fall, stepped by Routine_0 (OM_FALL_IDLE when not falling): tip over, drop to
    the ground, bounce

    pOm  the box
 */
VOID Om_move_box(OBJ_MODEL_WORK* pOm);

/*
    chooses the fall direction of a box (-1 or +1 on one axis) away from the
    player: along Z when the box is within 900 units of the player in X,
    otherwise along X

    pOm  the box
 */
VOID Om_set_fall_dir(OBJ_MODEL_WORK* pOm);

/*
    debug leftover: returns at once, without a value
 */
ULONG Ob_test_load2(VOID);

/*
    places the object's hit box Atd[0] from Pos; W/D and the X/Z offsets are
    swapped (no sign change) when bit 0x400 of Cdir_y is set

    pOm  the object
 */
VOID Oma_set_ofs(OBJ_MODEL_WORK* pOm);

/*
    arms the object's part for the bomb effect drawn by Om_trans: sets the
    PartsBomb values of Parts (Cnt0 0x8000), sets PARTS_BE_BIT1,
    PARTS_BE_BOMB and PARTS_BE_KEEP_WORKM and darkens the part colour

    pOm  the object
 */
VOID Om_explosion_set(OBJ_MODEL_WORK* pOm);

#endif      // OM_H
