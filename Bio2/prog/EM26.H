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

#include "DEF\TYPES.H"

struct tagEM26_FREE
{
    PLAYER_WORK* pTarget_pl;    // target (G.Player or sub-player) this enemy is chasing
    SHORT No_catch_cnt;         // frames remaining before another catch attempt is allowed
    SCHAR kasakasarot;   // side-to-side "scuttle" turn step, sign flips each frame
    SCHAR Catch_dir;     // no access found in EM26.C
    UCHAR First_catch;         // no access found in EM26.C
    UCHAR Atck_flg;            // set once the current attack has hit; blocks a second hit
    UCHAR Jump_flg;            // jump/lunge-in-progress flag
    SCHAR Chase_rot;     // turn-rate limit while chasing
};

// not referenced by any C code
struct tagEM26_CATCH_TBL
{
    USHORT Id;    // catch-pose/part id
    SHORT fx;     // catch-hold position offset, x
    SHORT fy;     // catch-hold position offset, y
    SHORT fz;     // catch-hold position offset, z
};

// type argument of Set_blood
#define EM26_BLOOD_ROW       0x7F        // blood_id_tbl row
#define EM26_BLOOD_AT_WATER  (1 << 7)    // with water above the ground, Y is moved to Water + 10

#define EM_FREE_AREA(pEm) ((UCHAR*)&(pEm)->Free[1]) // the overlay's EM26_FREE starts one word (4 bytes) past ENEMY_WORK.Free

#ifdef OVL_29
#define EM_MAIN     Em226
#define PLDAMAGE_EM Pldamage_Em226
#else
#define EM_MAIN     Em126
#define PLDAMAGE_EM Pldamage_Em126
#endif

/*
    per-frame update, skipped while STOP_ENEMY_MOVE is set: counts down
    Damage_cnt, runs the Routine_0 handler, recomputes nFloor from Pos_y,
    and runs enemy and scenery collision while Be_flg is nonzero
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up a freshly spawned enemy: clears 12 words from Free[1] (the last
    one lies past Free[]), targets the player, sets the Atd[0] box, picks the
    starting move routine from routine_tbl by Type (not range-checked), sets
    extra flags for types 0, 4 and 5 (type 0 also gets Life -1, types 4 and
    5 get Spd_x 200), and creates the shadow, hidden when Water_ck finds water
*/
static VOID Em26_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 movement handler
*/
static VOID Em26_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    movement 0: only runs Joint_move
*/
static VOID Em26_Mv_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walking movement: runs the walk sub-state, then starts a jump when the
    target is within 2000, nearly straight ahead, not already hit and the
    retry delay is over. kills this enemy when a player or sub player on its
    floor is within 500 with Routine_0 1 and Routine_1 1-4; the main player
    case also needs Room_player_flg bit 1 or 2 and vibrates the pad. the
    jump-range test reads L_spl unmasked, including bits 30-31
*/
static VOID Em26_Mv_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk sub-state 0: pauses for a random time. on entry picks the turn step
    for sub-state 1 (0x40, or -0x40 to steer away, 1 chance in 4) and, with a
    sub player active, targets whichever player is nearer. starts a fall when
    Get_sc_hit returns 0
*/
static VOID Em26_Mv_walk00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk sub-state 1: runs for a random time, steering by Chase_rot relative
    to the target with an alternating side-to-side wobble. a move into water
    is undone; starts a fall when Get_sc_hit returns 0
*/
static VOID Em26_Mv_walk10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falling movement: accelerates downward (speed capped at 800), keeping
    Damage_cnt at 0xFF, until it reaches the ground (then walks) or water
    (then swims, with an effect at the water line)
*/
static VOID Em26_Mv_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jump-attack movement: leaps under gravity, testing for a hit on the
    player and then the sub player. landing on the ground returns to walking
    with a retry delay; landing in water kills the enemy
*/
static VOID Em26_Mv_jump(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    swimming movement: stays just below the water line, turning without
    applying any speed, and calls Set_blood type 0x82 (a water-line effect)
    at intervals. starts a jump when the target is within 2000, nearly
    straight ahead and not already hit (L_spl is again read unmasked and
    there is no retry delay), but a Get_sc_hit result of 0 or more then
    switches to walking instead. dies after 450 frames in the water
*/
static VOID Em26_Mv_swim(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage routine: does nothing
*/
static VOID Em26_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    only advances Routine_2 from 0 to 1; no code calls it
*/
static VOID Em26_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; no code calls it
*/
static VOID Em26_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; no code calls it
*/
static VOID Em26_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death routine: runs Em26_Die00 when the Water_ck level is not above the
    ground (compared as >= Ground) or Jump_flg is set, else Em26_Die10
*/
static VOID Em26_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death on land or mid-air: on the first frame recolors the shadow (or
    hides it if Jump_flg is set), plays enemy sound 7 and spawns the effect
    dieblood_type_tbl gives for Routine_1 - 1; the next frame frees the
    work. the deaths started in this file leave Routine_1 at 0, so they read
    one byte before the table
*/
static VOID Em26_Die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death in water: sinks while rotating, and frees the work once Pos_y
    reaches Ground or is above Water
*/
static VOID Em26_Die10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario routine: does nothing
*/
static VOID Em26_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dead routine: does nothing
*/
static VOID Em26_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage handler for this enemy: does nothing
*/
VOID PLDAMAGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit test against the player (pl 0) or sub player (pl nonzero): needs
    range, a height difference of 0-2999, no earlier hit this jump and a
    target not already hit. on a hit damages the target, spawns blood, turns
    this enemy around and returns 1, else returns 0
*/
static ULONG Em26_atck_ck(ENEMY_WORK* pEm, ULONG pl);

/*
    spawns the blood_id_tbl[type & EM26_BLOOD_ROW] effect at body part parts; with
    EM26_BLOOD_AT_WATER set and water above the ground, its Y is moved to Water + 10
*/
static VOID Set_blood(ENEMY_WORK* pTg, UCHAR parts, UCHAR type);

/*
    puts the player into the damage routine (Routine_0 2) with dir as
    Routine_1, and sets bit 7 of its Damage_cnt
*/
static VOID Em26_Pl_to_dmg(PLAYER_WORK* pPl, UCHAR dir);

/*
    returns 1 when Pos_y is at or below the ground; else the Water_ck level
    when Pos_y - 10 is at or below that level; else 0. callers treat a
    negative result as water. with no water the level is 0
*/
static LONG Get_sc_hit(ENEMY_WORK* pEm);

#endif // EM26_H
