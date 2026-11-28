/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\OMA.H
 */

#ifndef OMA_H
#define OMA_H

#include <LIBGTE.H>
#include "DEF\TYPES.H"
#include "JOINT.H"
#include "SCA.H"

// hit box ("atari") of an object or character: centre X/Y/Z, the half-sizes used by the
// collision tests, and the offsets that place the centre relative to the owner's position
struct tagAT_DATA
{
    LONG X;         // hit-box centre X
    LONG Y;         // hit-box centre Y
    LONG Z;         // hit-box centre Z
    USHORT W;       // half-width on X; objects: At_w or At_d by rotation. Sca_ck_em passes it as the radius
    USHORT D;       // half-width on Z
    SHORT Ofs_x;    // local X offset from the owner's position to the centre, before rotation
    SHORT Ofs_z;    // local Z offset, before rotation
    SHORT Ofs_y;    // local Y offset
    USHORT At_w;    // objects: unrotated half-width; characters: radius in character and object checks
    USHORT At_d;    // objects: unrotated half-depth
    USHORT At_h;    // half-height
    SHORT Atw_x;    // current X offset from the owner's position to the centre, rotation applied
    SHORT Atw_z;    // current Z offset, rotation applied
};

// type of OBJ_MODEL_WORK.pSin_parts_ptr; no code accesses these fields
struct tagOM_PARTS_WORK
{
    ULONG be_flg;
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    USHORT dummy00;         // padding
    MATRIX Workm;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    USHORT dummy01;         // padding
    ULONG Poly_rgb;
    ULONG* pSuper;
    UCHAR parts_no;
    CHAR timer;
    SHORT dummy03;          // padding
};

// a placed object model: position, collision box(es), display data and one effect part. its leading
// fields line up with ENEMY_WORK, and some code accesses objects through an ENEMY_WORK pointer
struct tagOBJ_MODEL_WORK
{
    ULONG Be_flg;                   // OM_* bits (bit0 live, bit1 no-collide, bit7 pushable, bit8 climbable, ...)
    UCHAR Routine_0;                // box fall state (Om_move_box); cleared by Om_init with Routine_1-3
    UCHAR Routine_1;                // box fall frame counter
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;                       // OM_ID_*: 0 normal, 1 water, 2 pushable box
    UCHAR Sc_id;                    // ENEMY_WORK.Sc_id slot
    UCHAR At_obj_no;                // set to 0xFF by Sce_work_clr_at; script member access
    UCHAR At_sce_no;                // set to 0xFF by Sce_work_clr_at; script member access
    UCHAR Work_no;                  // ENEMY_WORK.Work_no slot
    UCHAR At_em_no;                 // Work_no of the last character Oma_ck_oba found in contact
    USHORT At_em_flg;               // ENEMY_WORK.At_em_flg slot
    ULONG Attribute;                // OM_* attribute bits (bit1 semi-transparent, bit4 unlit)
    ULONG* pTmd;                    // GT3 TMD object header
    ULONG* pPacket;                 // GT3 packets
    ULONG* pTmd2;                   // GT4 TMD object header
    ULONG* pPacket2;                // GT4 packets
    SHORT M[3][3];                  // rotation matrix, used as a MATRIX that runs on into Pos_x/y/z
    LONG Pos_x;                     // position X
    LONG Pos_y;                     // position Y
    LONG Pos_z;                     // position Z
    SHORT Old_x;                    // previous-frame position X (Om_trans; also set by Om_move_box)
    SHORT Old_y;                    // previous-frame position Y
    SHORT Old_z;                    // previous-frame position Z
    SHORT Old_x2;                   // previous-frame Atd[0].X
    SHORT Old_y2;                   // previous-frame Atd[0].Y
    SHORT Old_z2;                   // previous-frame Atd[0].Z
    USHORT dummy00;                 // padding; never read
    MATRIX Workm;                   // world matrix: pSuper combined with M
    SHORT Cdir_x;                   // rotation X
    SHORT Cdir_y;                   // rotation Y (heading)
    SHORT Cdir_z;                   // rotation Z
    USHORT dummy01;                 // padding; never read
    ULONG Poly_rgb;                 // polygon colour
    ULONG* pSuper;                  // parent matrix
    AT_DATA Atd[4];                 // hit boxes; Atd[0] is the primary box
    UCHAR Tpage;                    // texture page
    UCHAR Clut;                     // texture CLUT index
    UCHAR nFloor;                   // floor level, -(Pos_y / 0x708) in Om_move
    UCHAR Parts_num;                // no direct access found
    ULONG* pKan_t_ptr;              // no direct access found
    SHORT Water;                    // water-surface Y, 0 = none; cleared every frame
    USHORT Type;                    // type value from the Obj_model_set record
    ULONG Sca_info;                 // ENEMY_WORK.Sca_info slot
    SCA_DATA* pSca_hit_data;        // ENEMY_WORK.pSca_hit_data slot
    SHORT Sca_old_x;                // previous-frame Atd[0].X (Om_move)
    SHORT Sca_old_z;                // previous-frame Atd[0].Z (Om_move)
    MATRIX Super_matrix;            // no direct access found
    SVECTOR Super_vector;           // no direct access found
    UCHAR Push_cnt;                 // push frame counter (Om_move)
    UCHAR Free0;                    // item pickup action byte (ITEM_ACTION_*); 0x80 = sparkle
    OM_PARTS_WORK* pSin_parts_ptr;  // no direct access found
    PARTS_W Parts;                  // part work used for the bomb effect
};

extern SHORT Up_add_tbl[20];          // player climb-up probe distance, index player Id + 4
extern SHORT Down_add_tbl[20];        // player jump-down probe distance, index player Id + 4
// Oma_Spl_updown_ck uses Spl table entry Id+0x10 when Id < 0x10; otherwise it indexes the player
// tables (Up_add_tbl[Id-4], Down_add_tbl[Id+8]), which for ids from 0x40 runs on into Spl entry Id-0x40
extern USHORT Up_add_Spl_tbl[32];     // sub-player/enemy climb-up probe distance
extern SHORT Down_add_Spl_tbl[32];    // sub-player/enemy jump-down probe distance

/*
    enemy/player hit box vs. object-model box

    Flg 0: push the enemy out of the object
    Flg 1: push the object out of the enemy
    Flg 2: hit test only

    returns 1 on contact (always 0 if pEm Be_flg bit 6 or pOm Be_flg bit 1
    is set). for Flg 0/1 also stores the object index in pEm->At_obj_no and
    pEm->Work_no in pOm->At_em_no
 */
ULONG Oma_ck_oba(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Flg);

/*
    object vs. object: push pOm2 out of pOm

    returns 1 on contact; no push (0) if either has Be_flg bit 6 or both
    have bit 21. pOm2 is pushed vertically if the vertical overlap began this
    frame, otherwise along X or Z
 */
ULONG Oma_ck_om(OBJ_MODEL_WORK* pOm, OBJ_MODEL_WORK* pOm2);

/*
    is the object directly in front of pEm? (used for pushing) the object box
    is shrunk by 0x80; returns 0 if pEm's X and Z offsets from the object's
    Pos are both outside it. otherwise, on the axis with the larger offset it
    tests that coordinate of a probe point At_w * 1.2 + 0x80 ahead, and on the
    other axis pEm's own coordinate against the extent widened by pEm's W
 */
ULONG Oma_ck_front(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);

/*
    player climb-up / jump-down check in front of the player; Id indexes
    Up_add_tbl / Down_add_tbl (callers pass the player's Id + 4). when one is
    possible, sets player routine 8 (Routine_2 0 up, 2 down), updates pOn_om
    and returns 1, else returns 0
 */
ULONG Oma_pl_updown_ck(ULONG Id);

/*
    sub-player / enemy climb-up and jump-down check, climb-up first. on
    success sets Routine_1 (8 for the sub-player; otherwise 0x16/0x18 up,
    0x17/0x19 down, the lower value when it was 4), Routine_2 0 up or 2 down,
    saves Cdir_y in Free and returns 1, else returns 0
 */
ULONG Oma_Spl_updown_ck(ENEMY_WORK* pEm);

/*
    is the object directly in front of pEm? (used for climbing) as
    Oma_ck_front, with the probe At_w * 1.35 + 0x80 ahead and no widening
 */
ULONG Oma_front_ck(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);

/*
    first climbable object on pEm's floor directly in front of it, skipping
    the one pEm stands on; NULL if none
 */
OBJ_MODEL_WORK* Oma_on_check(ENEMY_WORK* pEm);

/*
    keep pEm (standing on pOm) on top of the object; when walking off an edge
    that continues onto an adjacent object at the same height, stay on
 */
VOID Oma_pull(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);

/*
    snap pEm onto the X edge of pOat on the side X2 indicates
 */
VOID Oma_pull_hosei_x(ENEMY_WORK* pEm, AT_DATA* pOat, LONG X2, LONG W);

/*
    snap pEm onto the Z edge of pOat on the side Z2 indicates
 */
VOID Oma_pull_hosei_z(ENEMY_WORK* pEm, AT_DATA* pOat, LONG Z2, LONG D);

/*
    object whose top pEm is standing on (keeps the current one if none found)
 */
OBJ_MODEL_WORK* Oma_get_on_om(ENEMY_WORK* pEm, AT_DATA* pEat);

/*
    drag pEm back toward the top of pOm by at most Spd per axis (allowing it
    to overhang by half its W); Id is not used
 */
VOID Oma_ob_pull2(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Id, ULONG Spd);

/*
    is the point (with radius R) inside the object's box? Flg != 0 also checks height
 */
ULONG Omd_in_check(VECTOR* pVec, OBJ_MODEL_WORK* pOm, LONG R, ULONG Flg);

/*
    would pEm placed at pPos touch any other live character in G.pEnemy (the player is entry 0)?
 */
ULONG Oma_obj_ck_all(VECTOR* pPos, ENEMY_WORK* pEm);

/*
    first object model without Be_flg bit 1 (the live bit is not tested) whose
    XZ box, grown by pEm's W, contains pV and that passes a height test; the
    test subtracts pV->vy from the object's X, not its Y. NULL if none or if
    pEm Be_flg bit 6 is set
 */
OBJ_MODEL_WORK* Oma_hit_ck_all(VECTOR* pV, ENEMY_WORK* pEm);

/*
    stub: only initialises a local vector that is never used
 */
VOID Om_Jump_ck(ENEMY_WORK* pEm);

#endif // OMA_H
