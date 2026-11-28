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
    UCHAR Cc_num;               // number of colour / texture frames; in mode 0, the frame shown
    USHORT Cc_pos_x;            // texture page VRAM x (set by Tex_chg_init): copy destination and frame base
    USHORT Cc_pos_y;            // texture page VRAM y (set by Tex_chg_init): copy destination and frame base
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
extern SHORT Om_fall_dir_x;         // falling-box direction along X: -1, 0 or +1
extern SHORT Om_fall_dir_z;         // falling-box direction along Z: -1, 0 or +1
extern SHORT Om_fall_old_dir_x;     // write-only: box Cdir_x saved when the fall direction was chosen
extern SHORT Om_fall_old_dir_z;     // write-only: box Cdir_z saved when the fall direction was chosen

/*
    set up object slot Om_no for the model at pTmd_adr: map the TMD to the
    slot's texture page and CLUT (skipped if it was the last one mapped),
    clear the routine bytes, set grey Poly_rgb and build the GT3/GT4 packets
    in the work area
 */
VOID Om_init(ULONG Om_no, ULONG* pTmd_adr);

/*
    redirect every polygon of the model to the colour-change CLUT row
    (0x130, 0x1E0 + Col_wk_no) and set up the two DR_MOVE source rects
    (16 x 1 on the packets' original CLUT line)
 */
VOID Col_chg_init(ULONG Col_wk_no, CC_PARTS_WORK* pCcp);

/*
    set up texture animation part Col_wk_no: add one to Cc_num, load Cc_cnt
    with Cc_wait, record the model's texture page origin and size the two
    source rects. does nothing if the model's Tpage was the last one
    registered
 */
VOID Tex_chg_init(ULONG Col_wk_no, CC_PARTS_WORK* pCcp);

/*
    per-frame colour/texture animation: update each part's source rect and
    DR_MOVE and queue the DR_MOVE into Ot2. a part with neither Cc_ctr bit
    0x80 nor 0x40 still has its DR_MOVE queued, without being rebuilt
 */
VOID Tex_ctr(VOID);

/*
    CLUT animation step: sets pRect->x to 16 * frame; modes 1-4 also step
    Cc_cnt. Ctr: 0 shows frame Cc_num, 1 one-shot, 2 loop, 3/4 ping-pong
    forward and backward
 */
VOID Col_chg(CC_PARTS_WORK* pCcp, RECT* pRect, ULONG Ctr);

/*
    texture animation step: sets pRect x/y to the current frame (frames laid
    out 4 per column, 0x20 x 0x40 each); modes 1-4 also step Cc_cnt. Ctr:
    0 shows frame Cc_num (without adding the page origin), 1 one-shot, 2 loop
    restarting at frame 1, 3/4 ping-pong forward and backward, turning
    forward again at frame 1
 */
VOID Tex_chg(CC_PARTS_WORK* pCcp, RECT* pRect, ULONG Ctr);

/*
    per-frame object model update, skipped while STOP_OBJ_MOVE is set:
    colour/texture animation, box falls, object<->enemy/player collision,
    and player pushing of pushable objects
 */
VOID Om_move(VOID);

/*
    for each live, not hidden, object of the room: build its world matrix,
    draw it (water, bomb effect, unlit or lit; non-water models only when in
    the current cut or Be_flg bit 4 is set), then record its position and
    hit-box centre as the previous-frame values. each bomb-effect draw adds 1
    to the part's bomb Cnt0 and disables the object when the whole halfword is
    30. bit 15 is not masked off for that test, so from the 0x8000 that
    Om_explosion_set stores it matches only after 0x801E draws
 */
VOID Om_trans(VOID);

/*
    one frame of a box's fall, stepped by Routine_0 (0 idle): tip over,
    drop to the ground, bounce
 */
VOID Om_move_box(OBJ_MODEL_WORK* pOm);

/*
    choose the fall axis (+/-1 on X or Z) from the player's relative
    position: when the object is within 900 units of the player in X it
    falls along Z, otherwise along X, in both cases away from the player
 */
VOID Om_set_fall_dir(OBJ_MODEL_WORK* pOm);

/*
    debug leftover: builds the test file names on the stack and does nothing else
 */
ULONG Ob_test_load2(VOID);

/*
    place an object's hit box Atd[0] from Pos; W/D and the X/Z offsets are
    swapped (without sign changes) when bit 0x400 of Cdir_y is set
 */
VOID Oma_set_ofs(OBJ_MODEL_WORK* pOm);

/*
    arm the object's part for the bomb effect drawn by Om_trans: set the
    Parts.Free bomb values (counter 0x8000), set Parts.Be_flg bits 0x4A and
    darken the part colour
 */
VOID Om_explosion_set(OBJ_MODEL_WORK* pOm);

#endif      // OM_H
