/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM37.H
 */

#ifndef EM37_H
#define EM37_H

#include "TYPES.H"

#include "EM\EM_BE.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "EM37_RNO.H"

// entry names of the two overlays built from EM37.C (OVL_38 selects the second)
#ifdef OVL_38
#define EM_MAIN         Em237
#define PLDAMEGE_EM     Pldamege_Em237
#define PLDIE_EM        Pldie_Em237
#else
#define EM_MAIN         Em137
#define PLDAMEGE_EM     Pldamege_Em137
#define PLDIE_EM        Pldie_Em137
#endif

#define TYPE_37_HOLD   1    // Id 0x37 Type & EM_TYPE_SUB_MASK: starts in move 0f, held at full length until Sce_free0 bit 0
#define TYPE_37_PROXY  8    // Type: collision proxy of a tentacle

#define EM37_SIZE_HOLD  0x01    // EM37_FREE.etc_flg: a move sets the part Size_x itself; EM_MAIN skips its Size_x sync
#define EM37_ATK_HIT    0x02    // Em37_ob_at: the tentacle overlaps the player
#define EM37_ATK_HIT1   0x04    // Em37_ob_at1: the proxy overlaps the player; set together with EM37_ATK_HIT

#define EM37_PARTS_BE_FREEZE_XFORM      (1UL << 6)      // PARTS_W.Be_flg: keep Workm (PARTS_BE_KEEP_WORKM); Em37_part4_reveal_toggle sets it on part 4
#define EM37_PARTS_BE_SIZE_SCALE        (1UL << 10)     // scale by Size_x/y/z (PARTS_BE_SCALE_SIZE); parts[0] from Em37_Init, cleared by Em37_mv0b in state 6 and set in state 9
#define EM37_PARTS_BE_POS_SCALE_PARENT  (1UL << 11)     // scale the offset by the parent's Size (PARTS_BE_PARENT_SCALE); parts[1..3] from Em37_Init, toggled on parts[1] by Em37_mv0b
#define EM37_PARTS_BE_SIZE_SCALE_FIXED  (1UL << 13)     // scale along the world axes (PARTS_BE_WORLD_SCALE); set on parts[0] by Em37_mv0b while EM37_PARTS_BE_SIZE_SCALE is off
#define EM37_PARTS_BE_HIDDEN            (1UL << 14)     // part not drawn on its own (PARTS_BE_NO_DRAW); parts[0..3] from Em37_Init, toggled on part 4 by Em37_part4_reveal_toggle

typedef struct EM37_FREE
{
    UCHAR No;           // slot: G.pEnemy index - 3; tentacles 0..3, their Type 8 proxies 4..7
    UCHAR Nemoto_no;    // root follow mode in EM_MAIN: 0 body offset, 1 none, 2 half the offset, raised
    SHORT Pos_x;        // Em37_mv0b: x where the length reaches 0 (enemy x + 0x2000); Em37_mv09: tip span, not read
    SHORT Size_x;       // parts[0] Size_x saved when the shake starts
    SHORT Px;           // parts[0] world x saved by Em37_mv09, not read
    SHORT etc_flg;      // EM37_SIZE_HOLD, EM37_ATK_HIT, EM37_ATK_HIT1
    UCHAR Q_timer;      // frames left of the quake request (Em37_hari_quake)
    UCHAR Part4_state;  // part 4 reveal: 0 idle, 1 show, 2 hold, 3 hide
    USHORT Part4_timer; // frames left of the hold
} EM37_FREE;

/*
    per-frame update of a tentacle, skipped while STOP_EM is set. a Type 8 work
    (collision proxy) only runs Em37_ob_at1 and clears EM_BE_ENABLED. the others
    follow the body by Nemoto_no, run the Routine_0 handler, then quake, Size_x
    sync, sound and hit test, and re-enable their proxy (G.pEnemy[No + 7]),
    copying EM_BE_EM37_STATE to it

    pEm   tentacle work or its proxy
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    pTafter_func hook: runs G5s_Jh_move while parts[0] is present

    pEm   tentacle work
 */
static VOID Em37_after(ENEMY_WORK* pEm);

/*
    set up a tentacle: life, hit boxes, shadow, slot number, damage handlers,
    part flags, vertex-blend groups (only when Pos_y is 0), body offset when
    Type & 0xFFF is 0, and a Type 8 collision proxy (its own call stops after the
    slot number with four hit boxes). starts in move 08, or move 0f for Type 1

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatch through Em37_Move_type[Type & 0x3F]

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the branch check and the move handler of Routine_1 from the type00 tables

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em37_Move_type00 through the type01 tables, which are empty; Em37_Move_type
    does not list it

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 00

    pEm   tentacle work
 */
static VOID Em37_mv00_br(ENEMY_WORK* pEm);

/*
    idle: hides parts[0], unlocks the neck body yaw and sets Timer0

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 01

    pEm   tentacle work
 */
static VOID Em37_mv01_br(ENEMY_WORK* pEm);

/*
    aim at the player, stretch out, hold briefly, retract and return to move 00;
    no hit test

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 02

    pEm   tentacle work
 */
static VOID Em37_mv02_br(ENEMY_WORK* pEm);

/*
    face the player, stretch out and swing until the tip probe passes y -400
    (EM37_ATK_HIT gives a hit reaction without life loss), curl back, retract
    and return to move 00

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 03

    pEm   tentacle work
 */
static VOID Em37_mv03_br(ENEMY_WORK* pEm);

/*
    strike at the slot's angle in Em37_mv03_dir_tbl with one of two random
    motions; EM37_ATK_HIT1 inside the second Em37_mv03_tbl window damages the
    player while the body's Life >= 0; then retract. sets this tentacle's
    Syoku_flg bit in the body until it is back in move 00

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 04

    pEm   tentacle work
 */
static VOID Em37_mv04_br(ENEMY_WORK* pEm);

/*
    idle motion turning Cdir_x toward the player; when Timer1 runs out picks
    another idle motion once (it reloads Timer0, not Timer1)

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 05

    pEm   tentacle work
 */
static VOID Em37_mv05_br(ENEMY_WORK* pEm);

/*
    aim at the player, stretch to full length, then switch to move 04

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 06

    pEm   tentacle work
 */
static VOID Em37_mv06_br(ENEMY_WORK* pEm);

/*
    shrink the tentacle to nothing, then return to move 00

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 07

    pEm   tentacle work
 */
static VOID Em37_mv07_br(ENEMY_WORK* pEm);

/*
    play motion 7 turning Cdir_x toward a point 500 above the player's root
    part, then switch to move 04

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 08

    pEm   tentacle work
 */
static VOID Em37_mv08_br(ENEMY_WORK* pEm);

/*
    start-up sequence, advanced partly by Em36_mv02 through Routine_2: waits at
    length 0, stretches out (EM37_BOOT_START, EM37_BOOT_STRETCH), jolts in x
    (EM37_BOOT_JOLT_SETUP, EM37_BOOT_JOLT), shakes (EM37_BOOT_SHAKE), then
    shrinks while turning (EM37_BOOT_SHRINK)

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 09

    pEm   tentacle work
 */
static VOID Em37_mv09_br(ENEMY_WORK* pEm);

/*
    stretch out at the slot's pose and swing until the tip probe leaves its y/z
    limits, curl back and wait (EM37_WHIP_HOLD); Em36_mv02 then sets Routine_2
    to EM37_WHIP_SHAKE and EM37_WHIP_RETRACT. stops in EM37_WHIP_END

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 0a

    pEm   tentacle work
 */
static VOID Em37_mv0a_br(ENEMY_WORK* pEm);

/*
    stretch out at the slot's pose and sway, changing the idle motion at random
    intervals; EM37_SWAY_ALT_SETUP (set from outside) plays motion 7 or 8 and
    goes back to swaying

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 0b

    pEm   tentacle work
 */
static VOID Em37_mv0b_br(ENEMY_WORK* pEm);

/*
    stretch out at a random Em37_mv0b_tbl pose and swing (EM37_ATK_HIT costs
    life) until the tip probe leaves its limits, then curl and wait
    (EM37_SWING_HOLD). Em36_mv01 sets Routine_2 to EM37_SWING_SHAKE and
    EM37_SWING_REGROW; from EM37_SWING_HOLD to EM37_SWING_SHAKE_END the length
    follows the tentacle's x movement. the RNO_INIT step clears this
    tentacle's Syoku_flg bit

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 0c

    pEm   tentacle work
 */
static VOID Em37_mv0c_br(ENEMY_WORK* pEm);

/*
    stretch out at Em37_mv03_dir_tbl less 0x400, play motion 0x16 while
    turning Cdir_z, then retract; no hit test. sets this tentacle's Syoku_flg
    bit until it is back in move 00

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 0d

    pEm   tentacle work
 */
static VOID Em37_mv0d_br(ENEMY_WORK* pEm);

/*
    stretch out turning toward the player, then play the slot's motion. on
    frames 26..32 EM37_ATK_HIT1 damages the player (EM37_PLDM_KNOCK), or,
    if this tentacle has not hit yet, the player's Damage_cnt is already set and
    Life >= 0, damages with EM37_PLDM_KNOCK_STEP. then retract. sets this
    tentacle's Syoku_flg bit and EM_BE_EM37_STATE until it is back in move 00

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 0e

    pEm   tentacle work
 */
static VOID Em37_mv0e_br(ENEMY_WORK* pEm);

/*
    death: stretch out and writhe with spray effects, fall and bounce on the
    floor (vibration), darken, then flatten and fade (Routine_2 RNO_INIT..EM37_DEATH_END).
    sets EM_BE_DYING on itself and its proxy and its Syoku_flg bit, which this move
    never clears

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check of move 0f

    pEm   tentacle work
 */
static VOID Em37_mv0f_br(ENEMY_WORK* pEm);

/*
    hold at full length with EM_BE_DYING set until Sce_free0 bit 0 is set, play
    motion 13, then set the length to 0 and switch to move 08

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatch through Em37_dm[Routine_1 - 1][Damage_no]; the table has no entries

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty damage handler; no table lists it

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty damage handler; no table lists it

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatch through Em37_die[Routine_1 - 1][Damage_no]; the table has no entries

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty death handler; no table lists it

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatch through Em37_sce[Routine_1]; the table has no entries

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty scenario handler; no table lists it

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DEAD handler: does nothing

    pEm   tentacle work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage handler registered in G.pPldamage_Em; dispatches through
    Pldamage_Em37_tbl[Routine_1]

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage, EM37_PLDM_HIT_0 and EM37_PLDM_HIT_1: hit reaction with a
    decaying push derived from the direction to the body (G.pEnemy[2])

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage, EM37_PLDM_SLIDE: slide the player until a wall is hit, then
    play the recovery motions

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage, EM37_PLDM_KNOCK: motion 4 with a decaying push from the
    direction to the body, then the recovery motions

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID func_801046AC(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage, EM37_PLDM_KNOCK_STEP: as func_801046AC with motion 5 and two footstep
    sounds

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em37_pldm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death handler registered in G.pPldie_Em; dispatches through
    Pldie_Em37_tbl[Routine_1], which has no entries

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    rebuild the root matrix from the enemy's Cdir and chain the world matrices
    of parts[0..3]

    pEm      tentacle work
    pP_ptr   first of the four parts
 */
static VOID Em37_trans(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    rebuild the local rotation matrices of parts[0..3] from their Cdir

    pEm      not used
    pP_ptr   first of the four parts
 */
static VOID Em37_move(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    set up the three vertex-blend groups on parts[0] from Mem_top

    pEm       tentacle work
    Mem_top   free work address the groups are built at
    returns   next free address
 */
static ULONG G5s_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    blend the three vertex-blend groups into parts[0] and draw it (Jh_sort)

    pEm   tentacle work
 */
static VOID G5s_Jh_move(ENEMY_WORK* pEm);

/*
    Goto00 in the y/z plane: turn Cdir_x toward the point by Add_dir, snapping
    to it when within Add_dir

    pEm       tentacle work
    Vec_y     target y
    Vec_z     target z
    Add_dir   turn step per call, in angle units (0x1000 = full turn)
 */
static VOID Goto00_x(ENEMY_WORK* pEm, LONG Vec_y, LONG Vec_z, SHORT Add_dir);

/*
    place attack boxes 0..3 along parts[1] to parts[0], clear both hit bits and
    set EM37_ATK_HIT from Oba_ck_hit(player, tentacle). that call returns 0
    while the tentacle has EM_BE_FALLING, which Em37_Init sets

    pEm   tentacle work
 */
static VOID Em37_ob_at(ENEMY_WORK* pEm);

/*
    for a Type 8 proxy: place its boxes on parts[3..1] of its owner
    (G.pEnemy[No - 1]), push the player out of them and store both hit bits on
    the owner

    pEm   proxy work
 */
static VOID Em37_ob_at1(ENEMY_WORK* pEm);

/*
    build a new enemy work in the first inactive G.pEnemy slot from index 2,
    in free work memory, with pMoto's model and motion data, and allocate its
    parts

    Id        not used
    pMoto     enemy work the model and motion data are copied from
    returns   the new work, 0 past EM_WORK_LIMIT
 */
static ENEMY_WORK* EM37_Set_enemy_work(UCHAR Id, ENEMY_WORK* pMoto);

/*
    set this tentacle's bit (2 << No) in the body's Q0_t while Q_timer counts
    down, with vibration

    pEm   tentacle work
 */
static VOID Em37_hari_quake(ENEMY_WORK* pEm);

/*
    show part 4 with its matrix frozen for 150 frames, then hide it again
    (steps in Part4_state). nothing calls it, although Em37_mv0b sets
    Part4_state to 1

    pEm   tentacle work
 */
static VOID Em37_part4_reveal_toggle(ENEMY_WORK* pEm);

#endif      // EM37_H
