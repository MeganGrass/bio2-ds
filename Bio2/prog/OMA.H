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

// hit area ("atari") of an object or enemy: a centre X/Y/Z, the width and depth (W, D), the height,
// and the offsets used to place it relative to the owner; At_w/At_d/At_h are the attack-box size
struct tagAT_DATA
{
    LONG X;         // hit-box centre X
    LONG Y;         // hit-box centre Y
    LONG Z;         // hit-box centre Z
    USHORT W;       // hit-box half-width on X
    USHORT D;       // hit-box half-width on Z
    SHORT Ofs_x;    // X offset from Pos_x to the hit-box centre
    SHORT Ofs_z;    // Z offset from Pos_z to the hit-box centre
    SHORT Ofs_y;    // Y offset from Pos_y to the hit-box centre
    USHORT At_w;    // attack-box half-width on X
    USHORT At_d;    // attack-box half-width on Z
    USHORT At_h;    // attack-box half-height
    SHORT Atw_x;    // attack-box X offset
    SHORT Atw_z;    // attack-box Z offset
};

// per-parts work area for an object model's sub-parts animation
struct tagOM_PARTS_WORK
{
    ULONG be_flg;           // live/active flag bits for this parts set
    ULONG Attribute;        // display attribute bits
    ULONG* pTmd;            // current TMD model data
    ULONG* pPacket;         // current TMD packet (GPU primitive) data
    ULONG* pTmd2;           // secondary TMD model data
    ULONG* pPacket2;        // secondary TMD packet data
    SHORT M[3][3];          // rotation matrix
    LONG Pos_x;             // world position X
    LONG Pos_y;             // world position Y
    LONG Pos_z;             // world position Z
    SHORT Old_x;            // previous-frame position X
    SHORT Old_y;            // previous-frame position Y
    SHORT Old_z;            // previous-frame position Z
    SHORT Old_x2;           // position X two frames back
    SHORT Old_y2;           // position Y two frames back
    SHORT Old_z2;           // position Z two frames back
    USHORT dummy00;         // padding; never read
    MATRIX Workm;           // working transform matrix
    SHORT Cdir_x;           // current direction X
    SHORT Cdir_y;           // current direction Y (heading)
    SHORT Cdir_z;           // current direction Z
    USHORT dummy01;         // padding; never read
    ULONG Poly_rgb;         // polygon colour for this parts set
    ULONG* pSuper;          // superimposed-model pointer
    UCHAR parts_no;         // parts index within the owning model
    CHAR timer;             // parts animation timer
    SHORT dummy03;          // padding; never read
};

// a placed object model: position, collision box(es), display data and the linked sub-parts work area
struct tagOBJ_MODEL_WORK
{
    ULONG Be_flg;                   // live/attribute flag bits (bit0 live, bit1 no-collide, bit8 climbable, ...)
    UCHAR Routine_0;                // routine-table state index
    UCHAR Routine_1;                // routine-table sub-state index
    UCHAR Routine_2;                // routine-table sub-state index
    UCHAR Routine_3;                // routine-table sub-state index
    UCHAR Id;                       // object model id
    UCHAR Sc_id;                    // scenario/room collision id
    UCHAR At_obj_no;                // index of the object this one is attacking/attacked by
    UCHAR At_sce_no;                // scenario attack-area index
    UCHAR Work_no;                  // index of this entry in G.Ob_model
    UCHAR At_em_no;                 // index of the enemy this object is in contact with
    USHORT At_em_flg;               // enemy-contact flag bits
    ULONG Attribute;                // display attribute bits
    ULONG* pTmd;                    // current TMD model data
    ULONG* pPacket;                 // current TMD packet (GPU primitive) data
    ULONG* pTmd2;                   // secondary TMD model data
    ULONG* pPacket2;                // secondary TMD packet data
    SHORT M[3][3];                  // rotation matrix
    LONG Pos_x;                     // world position X
    LONG Pos_y;                     // world position Y
    LONG Pos_z;                     // world position Z
    SHORT Old_x;                    // previous-frame position X
    SHORT Old_y;                    // previous-frame position Y
    SHORT Old_z;                    // previous-frame position Z
    SHORT Old_x2;                   // position X two frames back
    SHORT Old_y2;                   // position Y two frames back
    SHORT Old_z2;                   // position Z two frames back
    USHORT dummy00;                 // padding; never read
    MATRIX Workm;                   // working transform matrix
    SHORT Cdir_x;                   // current direction X
    SHORT Cdir_y;                   // current direction Y (heading)
    SHORT Cdir_z;                   // current direction Z
    USHORT dummy01;                 // padding; never read
    ULONG Poly_rgb;                 // polygon colour
    ULONG* pSuper;                  // superimposed-model pointer
    AT_DATA Atd[4];                 // hit boxes; Atd[0] is the primary box
    UCHAR Tpage;                    // texture page
    UCHAR Clut;                     // texture CLUT index
    UCHAR nFloor;                   // floor/room index the object stands on
    UCHAR Parts_num;                // number of sub-parts
    ULONG* pKan_t_ptr;              // linked animation/interaction table pointer
    SHORT Water;                    // water-surface Y, used by objects that float
    USHORT Type;                    // object model type
    ULONG Sca_info;                 // room-collision (SCA) info bits
    SCA_DATA* pSca_hit_data;        // room-collision hit data for this object
    SHORT Sca_old_x;                // previous-frame room-collision X
    SHORT Sca_old_z;                // previous-frame room-collision Z
    MATRIX Super_matrix;            // superimposed-model transform matrix
    SVECTOR Super_vector;           // superimposed-model translation
    UCHAR Push_cnt;                 // frames the object has been pushed
    UCHAR Free0;                    // unused
    OM_PARTS_WORK* pSin_parts_ptr;  // linked per-parts work area
    PARTS_W Parts;                  // embedded parts animation state
};

extern SHORT Up_add_tbl[20];          // player climb-up X offset per Id; Id-4 used for Id >= 0x10
extern SHORT Down_add_tbl[20];        // player jump-down X offset per Id; Id+8 used for Id >= 0x10
extern USHORT Up_add_Spl_tbl[32];     // sub-player/enemy climb-up X offset, index Id+0x10
extern SHORT Down_add_Spl_tbl[32];    // sub-player/enemy jump-down X offset, index Id+0x10

/*
    enemy/player attack box vs. object-model box

    Flg 0: push the enemy out of the object
    Flg 1: push the object out of the enemy
    Flg 2: hit test only

    returns 1 on contact
 */
ULONG Oma_ck_oba(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Flg);

/*
    object vs. object: push pOm2 out of pOm

    returns 1 on contact
 */
ULONG Oma_ck_om(OBJ_MODEL_WORK* pOm, OBJ_MODEL_WORK* pOm2);

/*
    is the object directly in front of pEm? (used for pushing)
 */
ULONG Oma_ck_front(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);

/*
    player climb-up / jump-down check in front of the player; Id indexes
    Up_add_tbl / Down_add_tbl
 */
ULONG Oma_pl_updown_ck(ULONG Id);

/*
    sub-player / enemy climb-up and jump-down check
 */
ULONG Oma_Spl_updown_ck(ENEMY_WORK* pEm);

/*
    is the object directly in front of pEm? (used for climbing)
 */
ULONG Oma_front_ck(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);

/*
    first climbable object on pEm's floor directly in front of it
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
    drag pEm back toward the top of pOm by at most Spd per axis
 */
VOID Oma_ob_pull2(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Id, ULONG Spd);

/*
    is the point (with radius R) inside the object's box? Flg != 0 also checks height
 */
ULONG Omd_in_check(VECTOR* pVec, OBJ_MODEL_WORK* pOm, LONG R, ULONG Flg);

/*
    would pEm placed at pPos touch any other live enemy?
 */
ULONG Oma_obj_ck_all(VECTOR* pPos, ENEMY_WORK* pEm);

/*
    first object model whose box contains pV (with pEm's size)
 */
OBJ_MODEL_WORK* Oma_hit_ck_all(VECTOR* pV, ENEMY_WORK* pEm);

/*
    currently a stub: only initialises the local jump vector
 */
VOID Om_Jump_ck(ENEMY_WORK* pEm);

#endif // OMA_H
