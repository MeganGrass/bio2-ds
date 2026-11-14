/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM3B.H
 */
#ifndef EM3B_H
#define EM3B_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "OMA.H"
#include "SCA.H"


/*
    Rnd() is declared to return UCHAR, but this overlay keeps the
    full register result instead of truncating it
 */
#define Rnd()    (((INT (*)())Rnd)())

#ifdef OVL_3C
#define EM_MAIN    Em23b
#else
#define EM_MAIN    Em13b
#endif

extern ENEMY_WORK* Set_enemy_work();    // allocates a free enemy work slot
extern VOID Kill_enemy_work();          // releases an enemy work slot back to the pool

/*
    per-frame entry point, dispatches on Routine_0
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up a freshly spawned enemy for its type
 */
static VOID Em3b_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets up a wall-mounted enemy's facing and hit box
 */
static VOID Em3b_Init_wall(ENEMY_WORK* pEm, SHORT rx, SHORT ry, SHORT rz);

/*
    per-frame movement dispatch, also ticks the attack/spawn timers
 */
static VOID Em3b_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    movement-state 0 dispatch between the chase and attack sub-states
 */
static VOID Em3b_Move_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    chases the player, picking a new heading on a timer and
    triggering the attack sub-state when in range
 */
static VOID Em3b_mv_move00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays the attack animation and effect, then returns to the chase
 */
static VOID Em3b_mv_move10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falling/knockdown physics, lands once Pos_y reaches Ground
 */
static VOID Em3b_Move_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    parent-enemy movement dispatch, then refreshes the child count
 */
static VOID Em3b_Move_oya(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits out a timer, then queues a batch of children to spawn
 */
static VOID Em3b_mv_oya00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns one queued child per call until the batch is used up
 */
static VOID Em3b_mv_oya10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ends the parent's spawn sub-state
 */
static VOID Em3b_mv_oya20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    refreshes the parent's live-child count on a timer
 */
static VOID Ck_total(ENEMY_WORK* pEm);

/*
    wall-mounted enemy's per-frame movement
 */
static VOID Em3b_Move_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    patrol movement, reverses heading on a timer and swaps hit box
    depending on the player's type
 */
static VOID Em3b_Move_loop(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    second parent-enemy movement dispatch, then refreshes the child count
 */
static VOID Em3b_Move_oya2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    queues a single child to spawn once the scenario flag is set
 */
static VOID Em3b_mv_oya200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ends the second parent's spawn sub-state
 */
static VOID Em3b_mv_oya220(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage-state handler, no per-frame behaviour
 */
static VOID Em3b_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death animation, tints the shadow, spawns blood and shrinks
    the body parts before moving to the dead state
 */
static VOID Em3b_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario-state handler, no per-frame behaviour
 */
static VOID Em3b_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    post-death shrink/fade sequence, frees the work slot once collapsed
 */
static VOID Em3b_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns a blood effect at a body part, facing the player
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    puts a player into the damage/hit-reaction state
 */
static VOID Em3b_Pl_to_dmg(ULONG pl, UCHAR dir);

/*
    allocates and places a new child enemy, up to the parent's set max
 */
static ENEMY_WORK* Set_child(ENEMY_WORK* pEm, ULONG Type, LONG Px, LONG Pz);

#endif // EM3B_H
