/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM26.H
 */

#ifndef EM26_H
#define EM26_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "PLAYER.H"

#define EM26_BLOOD_ROW          0x7F        // Set_blood type: row of blood_id_tbl
#define EM26_BLOOD_AT_WATER     (1 << 7)    // Set_blood type: water above the ground: Y becomes Water + 10

#define EM_FREE_AREA(pEm) ((UCHAR*)&(pEm)->Free[1])    // address of this overlay's EM26_FREE: one word past ENEMY_WORK.Free

// overlay entry points
#ifdef OVL_29
#define EM_MAIN     Em226
#define PLDAMAGE_EM Pldamage_Em226
#else
#define EM_MAIN     Em126
#define PLDAMAGE_EM Pldamage_Em126
#endif

#define EM26_R1_IDLE  0  // Routine_1 of EM_R0_MOVE: Em26_Mv_dummy
#define EM26_R1_WALK  1  // Em26_Mv_walk
#define EM26_R1_FALL  2  // Em26_Mv_fall
#define EM26_R1_JUMP  3  // Em26_Mv_jump
#define EM26_R1_SWIM  4  // Em26_Mv_swim

#define EM26_WALK_PAUSE  0  // Routine_2 of EM26_R1_WALK: Em26_Mv_walk00
#define EM26_WALK_MOVE   1  // Em26_Mv_walk10
#define EM26_WALK_WAIT   1  // Routine_3 of Em26_Mv_walk00: Timer0 runs
#define EM26_WALK_STEP   1  // Routine_3 of Em26_Mv_walk10: moving

#define EM26_FALL_AIR   1  // Routine_2 of Em26_Mv_fall: falling
#define EM26_JUMP_AIR   1  // Routine_2 of Em26_Mv_jump: in the air
#define EM26_SWIM_ON    1  // Routine_2 of Em26_Mv_swim: swimming
#define EM26_DM00_HOLD  1  // Routine_2 of Em26_dm00, set on the first call
#define EM26_DM00_END   2  // Em26_dm00: no code stores it
#define EM26_DIE_FREE   1  // Routine_2 of Em26_Die00: frees the work

typedef struct EM26_FREE
{
    PLAYER_WORK* pTarget_pl;    // player or sub player being chased
    SHORT No_catch_cnt;         // frames left before the next jump attack may start
    SCHAR kasakasarot;          // wobble step added to Cdir_y; sign flips each frame
    SCHAR Catch_dir;            // not used
    UCHAR First_catch;          // not used
    UCHAR Atck_flg;             // 1 once a jump attack has hit; blocks a second hit
    UCHAR Jump_flg;             // 1 while falling or jumping
    SCHAR Chase_rot;            // turn limit of the chase, +0x40 or -0x40
} EM26_FREE;

typedef struct EM26_CATCH_TBL
{
    USHORT Id;    // not used, the type is never referenced
    SHORT fx;     // not used
    SHORT fy;     // not used
    SHORT fz;     // not used
} EM26_CATCH_TBL;

/*
    per-frame update, skipped while STOP_EM is set; counts down Damage_cnt,
    runs the Routine_0 handler, sets nFloor from Pos_y and, while Be_flg is
    nonzero, runs the object and scenery collision

    pEm   enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    spawn setup: clears 12 words from Free[1] (the last is past Free[]), targets
    the player, sets the Atd[0] box and the shadow (hidden over water), and picks
    Routine_1 from routine_tbl by Type (not range-checked); TYPE_26_HIDDEN also gets Life -1,
    TYPE_26_FALL and TYPE_26_FALL_WATER get Spd_x 200

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the movement handler of Routine_1

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em26_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    movement 0: plays the motion only

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em26_Mv_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walking: runs the Routine_2 sub-state, then starts a jump (EM26_R1_JUMP) when
    the target is within 2000, nearly straight ahead, the retry delay is over and
    the target is not in damage hold. Kills the enemy (EM_R0_DIE) when the player,
    or the sub player, is within 500 on the same floor in PL_R0_MOVE with Routine_1
    PL_R1_MV_WALK to PL_R1_MV_TURN; the player case also needs ROOM_PF_STATE_B or
    ROOM_PF_LOUD_STEP and vibrates the pad. The jump range test reads L_spl unmasked
    (bits 30-31 included)

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em26_Mv_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk sub-state EM26_WALK_PAUSE: pauses for a random time (Timer0), then goes to
    EM26_WALK_MOVE.
    On entry sets Chase_rot to 0x40, or -0x40 one time in four, and with a sub
    player targets the nearer player. Starts a fall (EM26_R1_FALL) when Get_sc_hit
    returns 0

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_Mv_walk00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk sub-state EM26_WALK_MOVE: moves for a random time (Timer0) turning toward
    the target by Chase_rot with an alternating wobble, then goes back to
    EM26_WALK_PAUSE. A step into water is undone; starts a fall (EM26_R1_FALL) when
    Get_sc_hit returns 0

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_Mv_walk10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falling: accelerates downward (Spd_y capped at 800) with Damage_cnt held at
    0xFF, until it reaches the ground (then walks) or water (then swims, with an
    effect at the water line)

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em26_Mv_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jump attack: leaps under gravity, testing a hit on the player and then the
    sub player (Em26_atck_ck). Landing on the ground returns to walking with a
    retry delay; landing in water kills the enemy

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_Mv_jump(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    swimming: stays at Water + 10, wobbling without applying speed, and spawns a
    water-line effect (Set_blood type 0x82) every 16 frames or so. Starts a jump
    when the target is within 2000, nearly straight ahead and not in damage hold
    (L_spl unmasked, no retry delay); a Get_sc_hit result of 0 or more then
    switches to walking instead. Dies after 450 frames in water

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em26_Mv_swim(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage routine; does nothing

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    advances Routine_2 from RNO_INIT to EM26_DM00_HOLD; not called

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not called

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not called

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death routine: runs Em26_Die00 when Water_ck is at or below the ground (no
    water above it) or Jump_flg is set, else Em26_Die10

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em26_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death on land or in the air: on the first frame recolors the shadow (hides it
    when Jump_flg is set), plays enemy sound 7 and spawns the effect type
    dieblood_type_tbl[Routine_1 - 1] (out of range for Routine_1 0); the next frame
    frees the work

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_Die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death in water: sinks while rotating; frees the work once Pos_y reaches Ground
    or is above Water

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em26_Die10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario routine; does nothing

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dead routine; does nothing

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em26_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage handler; does nothing

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
VOID PLDAMAGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jump attack hit test against the player or the sub player: needs the target
    within its At_w + 10, a height difference of 0-2999, Atck_flg clear and the
    target not in damage hold. On a hit damages the target, spawns blood, sets
    Atck_flg and turns the enemy around

    pEm   enemy work
    pl    0 = player, nonzero = sub player
    returns   1 on a hit, 0 otherwise
 */
static ULONG Em26_atck_ck(ENEMY_WORK* pEm, ULONG pl);

/*
    spawn blood_id_tbl[type & EM26_BLOOD_ROW] at a body part, facing Cdir_y plus the
    row's Dir; with EM26_BLOOD_AT_WATER set and water above the ground, Y is Water + 10

    pTg     enemy work
    parts   index of the body part in pSin_parts_ptr
    type    blood_id_tbl row, with EM26_BLOOD_AT_WATER optionally set
 */
static VOID Set_blood(ENEMY_WORK* pTg, UCHAR parts, UCHAR type);

/*
    put the player into the damage routine (PL_R0_DAMAGE) and set Damage_cnt bit 7

    pPl   player work
    dir   damage direction, stored in Routine_1
 */
static VOID Em26_Pl_to_dmg(PLAYER_WORK* pPl, UCHAR dir);

/*
    ground and water test at the enemy's position; callers treat a negative
    result as water

    pEm   enemy work
    returns   1 when Pos_y is at or below the ground, else the Water_ck level when
              Pos_y - 10 is at or below it, else 0
 */
static LONG Get_sc_hit(ENEMY_WORK* pEm);

#endif      // EM26_H
