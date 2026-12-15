/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\OMA.H
 */

#ifndef OMA_H
#define OMA_H

#include "TYPES.H"

#include <LIBGTE.H>
#include "EM_SUB.H"
#include "JOINT.H"
#include "SCA.H"
#include "SCE\SCE_SCRIPT.H"

typedef struct OBJ_MODEL_WORK
{
    ULONG Be_flg;                   // OM_* bits: OM_ENABLED live, OM_NO_COLLISION no collision, OM_PLAYER_PUSH pushable, OM_MV climbable
    UCHAR Routine_0;                // box fall state (Om_move_box); Om_init clears Routine_0-3 together
    UCHAR Routine_1;                // box fall frame counter
    UCHAR Routine_2;                // cleared by Om_init
    UCHAR Routine_3;                // cleared by Om_init
    UCHAR Id;                       // NORMAL_OM, MIZU or OM_BOX (SCE\SCE_OM.H), from the room script
    UCHAR Sc_id;                    // ENEMY_WORK.Sc_id slot
    UCHAR At_obj_no;                // set to 0xFF by Sce_work_clr_at
    UCHAR At_sce_no;                // set to 0xFF by Sce_work_clr_at
    UCHAR Work_no;                  // ENEMY_WORK.Work_no slot
    UCHAR At_em_no;                 // Work_no of the character last found in contact by Oma_ck_oba
    USHORT At_em_flg;               // ENEMY_WORK.At_em_flg slot
    ULONG Attribute;                // OM_ATTR bits: SEMI_ON semi-transparent, LIGHT_OFF unlit
    ULONG* pTmd;                    // GT3 TMD object header
    ULONG* pPacket;                 // GT3 packets
    ULONG* pTmd2;                   // GT4 TMD object header
    ULONG* pPacket2;                // GT4 packets
    SHORT M[3][3];                  // rotation matrix; with the pad and Pos_x/y/z it forms a MATRIX
    LONG Pos_x;                     // position X
    LONG Pos_y;                     // position Y
    LONG Pos_z;                     // position Z
    SHORT Old_x;                    // previous-frame position X (Om_trans, Om_move_box)
    SHORT Old_y;                    // previous-frame position Y
    SHORT Old_z;                    // previous-frame position Z
    SHORT Old_x2;                   // previous-frame Atd[0].X
    SHORT Old_y2;                   // previous-frame Atd[0].Y
    SHORT Old_z2;                   // previous-frame Atd[0].Z
    USHORT dummy00;                 // padding, never read
    MATRIX Workm;                   // world matrix: pSuper combined with M
    SHORT Cdir_x;                   // rotation X
    SHORT Cdir_y;                   // rotation Y (heading)
    SHORT Cdir_z;                   // rotation Z
    USHORT dummy01;                 // padding, never read
    ULONG Poly_rgb;                 // polygon colour
    ULONG* pSuper;                  // parent matrix
    AT_DATA Atd[4];                 // hit boxes; Atd[0] is the primary box
    UCHAR Tpage;                    // texture page
    UCHAR Clut;                     // CLUT index
    UCHAR nFloor;                   // floor level, -(Pos_y / 0x708) in Om_move
    UCHAR Parts_num;                // unused
    ULONG* pKan_t_ptr;              // unused
    SHORT Water;                    // water surface Y, 0 = none; cleared every frame
    USHORT Type;                    // type from the Obj_model_set record
    ULONG Sca_info;                 // ENEMY_WORK.Sca_info slot
    SCA_DATA* pSca_hit_data;        // ENEMY_WORK.pSca_hit_data slot
    SHORT Sca_old_x;                // previous-frame Atd[0].X (Om_move)
    SHORT Sca_old_z;                // previous-frame Atd[0].Z (Om_move)
    MATRIX Super_matrix;            // unused
    SVECTOR Super_vector;           // unused
    UCHAR Push_cnt;                 // frames the player has pushed the object (Om_move)
    UCHAR Free0;                    // item pickup action (ITEM_ACTION_*), bit 7 sparkle
    PARTS_W* pSin_parts_ptr;        // unused
    PARTS_W Parts;                  // part work of the bomb effect
} OBJ_MODEL_WORK;

#define OMA_CK_PUSH_EM      0   // Oma_ck_oba Flg: push the enemy or player out of the object
#define OMA_CK_PUSH_OM      1   // push the object out of them
#define OMA_CK_HIT_ONLY     2   // hit test only; nothing is moved or stored

#define OMD_CK_XZ           0   // Omd_in_check Flg: X and Z only
#define OMD_CK_HEIGHT       1   // the height too

#define OMA_PULL_OM         0x1 // Oma_pull Flg: the object stood on (pOm)
#define OMA_PULL_OM2        0x2 // the neighbouring object (pOm2)
#define OMA_PULL_BOTH       (OMA_PULL_OM | OMA_PULL_OM2)

#define OMA_OFF_X           0x1 // off the object on X (Now_at / Old_at of Oma_pull, Flg of Oma_get_on_om, Oma_ob_pull2)
#define OMA_OFF_Z           0x2 // off it on Z

extern USHORT Up_add_Spl_tbl[32];
extern SHORT Down_add_Spl_tbl[32];

/*
    tests an enemy/player hit box against an object's box and pushes one out
    of the other. on contact, except with OMA_CK_HIT_ONLY, also stores the object index in
    pEm->At_obj_no and pEm->Work_no in pOm->At_em_no

    pEm   enemy or player
    pOm   object
    Flg   OMA_CK_*
    returns  1 on contact; 0 when there is none, pEm has EM_BE_OBJ_INTERACT
             or pOm has OM_NO_COLLISION
 */
ULONG Oma_ck_oba(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Flg);

/*
    object vs. object: pushes pOm2 out of pOm. pOm2 is pushed vertically when
    the vertical overlap began this frame, otherwise along X or Z

    pOm   object that stays
    pOm2  object that is pushed
    returns  1 on contact; 0 when there is none, either has OM_SKIP_OM_HIT or
             both have OM_NO_MUTUAL_HIT
 */
ULONG Oma_ck_om(OBJ_MODEL_WORK* pOm, OBJ_MODEL_WORK* pOm2);

/*
    tests whether the object is directly in front of pEm, for pushing. the
    object box is shrunk by 128; 0 when pEm's X and Z offsets from the
    object's Pos are both outside it. otherwise, on the axis with the larger
    offset, a probe point At_w * 1.2 + 128 ahead of pEm is tested, and on the
    other axis pEm's own coordinate against the extent widened by pEm's W

    pEm   enemy or player
    pOm   object
    returns  1 when the object is in front
 */
ULONG Oma_ck_front(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);

/*
    player climb-up / jump-down check in front of the player. when one is
    possible, sets player Routine_1 PL_R1_MV_CLIMB with Routine_2 up or down,
    updates pOn_om and returns 1

    Id  index of Up_add_tbl / Down_add_tbl (callers pass the player's Id + 4)
    returns  1 when the player starts to climb, else 0
 */
ULONG Oma_pl_updown_ck(ULONG Id);

/*
    sub-player / enemy climb-up and jump-down check, climb-up first. on
    success sets Routine_1 (PL_R1_MV_CLIMB for the sub-player; otherwise PL_R1_SCE_CLIMB_WALK/RUN up,
    PL_R1_SCE_DROP_WALK/RUN down, the WALK value when it was DEST_WALK) and Routine_2 (PL_R2_CLIMB_UP or
    down), saves Cdir_y in SplClimbDir and returns 1

    pEm  sub-player or enemy
    returns  1 when it starts to climb or jump, else 0
 */
ULONG Oma_Spl_updown_ck(ENEMY_WORK* pEm);

/*
    tests whether the object is directly in front of pEm, for climbing: as
    Oma_ck_front, with the probe At_w * 1.35 + 128 ahead and no widening

    pEm   enemy or player
    pOm   object
    returns  1 when the object is in front
 */
ULONG Oma_front_ck(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);

/*
    finds the first climbable (OM_MV) object on pEm's floor directly in front
    of it, skipping the one pEm stands on

    pEm  enemy or player
    returns  the object, or NULL if none
 */
OBJ_MODEL_WORK* Oma_on_check(ENEMY_WORK* pEm);

/*
    keeps pEm on top of the object it stands on; when it walks off an edge
    that continues onto an adjacent object at the same height, it stays on

    pEm  enemy or player standing on pOm
    pOm  object stood on
 */
VOID Oma_pull(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);

/*
    snaps pEm onto the X edge of an object box, on the side X2 indicates

    pEm   enemy or player
    pOat  object hit box
    X2    pOat X minus pEm's box X; its sign picks the side
    W     distance kept from the box centre
 */
VOID Oma_pull_hosei_x(ENEMY_WORK* pEm, AT_DATA* pOat, LONG X2, LONG W);

/*
    snaps pEm onto the Z edge of an object box, on the side Z2 indicates

    pEm   enemy or player
    pOat  object hit box
    Z2    pOat Z minus pEm's box Z; its sign picks the side
    D     distance kept from the box centre
 */
VOID Oma_pull_hosei_z(ENEMY_WORK* pEm, AT_DATA* pOat, LONG Z2, LONG D);

/*
    finds the object whose top pEm stands on

    pEm   enemy or player
    pEat  pEm's hit box
    returns  the object, or the current pEm->pOn_om if none
 */
OBJ_MODEL_WORK* Oma_get_on_om(ENEMY_WORK* pEm, AT_DATA* pEat);

/*
    drags pEm back toward the top of pOm by at most Spd per axis, allowing it
    to overhang by half its W

    pEm  enemy or player
    pOm  object
    Id   not used
    Spd  largest step per axis
 */
VOID Oma_ob_pull2(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Id, ULONG Spd);

/*
    tests whether a point, grown by a radius, is inside the object's box

    pVec  point
    pOm   object
    R     radius added to the box half-width and half-depth
    Flg   OMD_CK_*
    returns  1 when inside
 */
ULONG Omd_in_check(VECTOR* pVec, OBJ_MODEL_WORK* pOm, LONG R, ULONG Flg);

/*
    tests whether pEm placed at pPos would touch any other live character in
    G.pEnemy (the player is entry 0)

    pPos  position to test
    pEm   character to place; a dying one never touches
    returns  1 on contact
 */
ULONG Oma_obj_ck_all(VECTOR* pPos, ENEMY_WORK* pEm);

/*
    finds the first object model without OM_NO_COLLISION (OM_ENABLED is not
    tested) whose XZ box, grown by pEm's W, contains pV and that passes a
    height test; the test subtracts pV->vy from the object's X, not its Y

    pV   point
    pEm  character; returns NULL when it has EM_BE_OBJ_INTERACT
    returns  the object, or NULL if none
 */
OBJ_MODEL_WORK* Oma_hit_ck_all(VECTOR* pV, ENEMY_WORK* pEm);

/*
    stub: only initialises a local vector that is never used

    pEm  not used
 */
VOID Om_Jump_ck(ENEMY_WORK* pEm);

#endif      // OMA_H
