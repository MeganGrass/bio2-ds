/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\OM.H
 */

#ifndef OM_H
#define OM_H

#include <LIBGPU.H>
#include "DEF\TYPES.H"
#include "OMA.H"

struct tagCC_PARTS_WORK
{
    UCHAR Cc_ctr;               // control/step byte: 0x80 = colour-change active, 0x40 = texture-change active, low bits select the step mode
    UCHAR Cc_cnt;               // running frame counter driving the current step
    UCHAR Cc_wait;              // frames held per step
    UCHAR Cc_num;               // number of CLUT rows / texture frames
    USHORT Cc_pos_x;            // texture page source x, set by Tex_chg_init
    USHORT Cc_pos_y;            // texture page source y, set by Tex_chg_init
    DR_MOVE Cc_dr_move[2];      // double-buffered DR_MOVE packet queued into Ot2
    RECT Cc_dr_rect[2];         // double-buffered source rect for Cc_dr_move
    OBJ_MODEL_WORK* pOm;        // owning object model
};

struct tagCC_WORK
{
    CC_PARTS_WORK Cc_parts[30]; // per-part colour/texture animation state
    USHORT Ccol_old;            // unused
    UCHAR Ccol_no;               // number of active Cc_parts entries
    UCHAR Ctex_old;              // Tpage of the object model last registered for texture animation
    UCHAR Unknown_tail[100];     // unreferenced tail padding
};

extern CC_WORK Cc_work;             // colour/texture-change animation state for all parts
extern SHORT Om_fall_dir_x;         // falling-box direction (+1/-1) along X
extern SHORT Om_fall_dir_z;         // falling-box direction (+1/-1) along Z
extern SHORT Om_fall_old_dir_x;     // write-only: facing saved when the fall direction was chosen
extern SHORT Om_fall_old_dir_z;     // write-only: facing saved when the fall direction was chosen

/*
    map an object model's TMD and preset its GT3/GT4 packets
 */
VOID Om_init(ULONG Om_no, ULONG* pTmd_adr);

/*
    redirect every polygon of the model to the colour-change CLUT row
    (0x130, 0x1E0 + Col_wk_no) and set up the two DR_MOVE source rects
 */
VOID Col_chg_init(ULONG Col_wk_no, CC_PARTS_WORK* pCcp);

/*
    register the model's texture page for texture animation
 */
VOID Tex_chg_init(ULONG Col_wk_no, CC_PARTS_WORK* pCcp);

/*
    per-frame colour/texture animation: update each part's source rect and
    queue a DR_MOVE into Ot2
 */
VOID Tex_ctr(VOID);

/*
    CLUT animation step; Ctr: 0 fixed, 1 one-shot, 2 loop, 3/4 ping-pong
 */
VOID Col_chg(CC_PARTS_WORK* pCcp, RECT* pRect, ULONG Ctr);

/*
    texture animation step (frames laid out 4 per column, 0x20 x 0x40 each)
 */
VOID Tex_chg(CC_PARTS_WORK* pCcp, RECT* pRect, ULONG Ctr);

/*
    per-frame object model update: box falls, object<->enemy/player collision,
    and player pushing of pushable objects
 */
VOID Om_move(VOID);

/*
    draw all object models
 */
VOID Om_trans(VOID);

/*
    pushed box falling off a ledge: tip over, drop to the ground, bounce
 */
VOID Om_move_box(OBJ_MODEL_WORK* pOm);

/*
    choose the fall axis (+/-1 on X or Z) from the player's relative position
 */
VOID Om_set_fall_dir(OBJ_MODEL_WORK* pOm);

/*
    debug leftover: builds the test file names on the stack and does nothing else
 */
ULONG Ob_test_load2(VOID);

/*
    place an object's AT box; W/D and X/Z offsets swap when rotated 90 degrees
 */
VOID Oma_set_ofs(OBJ_MODEL_WORK* pOm);

/*
    set up a destroyed object model's free-fall parts explosion
 */
VOID Om_explosion_set(OBJ_MODEL_WORK* pOm);

#endif      // OM_H
