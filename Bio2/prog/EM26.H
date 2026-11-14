/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM26.H
 */
#ifndef EM26_H
#define EM26_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"

#define EM_FREE_AREA(pEm) ((UCHAR*)&(pEm)->Free[1]) // the overlay's EM26_FREE starts one halfword past ENEMY_WORK.Free

#ifdef OVL_29
#define EM_MAIN     Em226
#define PLDAMAGE_EM Pldamage_Em226
#else
#define EM_MAIN     Em126
#define PLDAMAGE_EM Pldamage_Em126
#endif

extern VOID Pad_vib_set0(); // Dual Shock vibration; unprototyped, retail passes ints unnarrowed
extern VOID Pad_vib_set1(); // Dual Shock vibration; unprototyped, retail passes ints unnarrowed
extern VOID Pad_vib_fade_set(); // Dual Shock vibration; unprototyped, retail passes ints unnarrowed
extern ULONG Spl_life_down(); // damages a sub-player (pEm, Down_life, Mode); unprototyped here

/*
    advances this enemy one frame: runs its routine-table entry, updates
    its floor index, and checks obstacle/scenario collision while active
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up a freshly spawned enemy: clears its work area, picks its
    attack box and initial speed by type, and places its shadow
*/
static VOID Em26_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the current movement sub-routine
*/
static VOID Em26_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle movement: keeps the joints posed without advancing
*/
static VOID Em26_Mv_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walking movement: chases the target, checks the catch distance, and
    vibrates the pad when the player is cornered nearby
*/
static VOID Em26_Mv_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk sub-state 0: picks the next pause timer and turn direction,
    and may switch targets while scenario mode is active
*/
static VOID Em26_Mv_walk00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk sub-state 1: turns toward the target and counts down the walk timer
*/
static VOID Em26_Mv_walk10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falling movement: accelerates downward until it lands on ground or water
*/
static VOID Em26_Mv_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jump-attack movement: leaps, checks for a bite hit, and lands
*/
static VOID Em26_Mv_jump(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    swimming movement: chases the target through water, leaving a
    trail of blood while submerged
*/
static VOID Em26_Mv_swim(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage reaction: no special reaction for this enemy
*/
static VOID Em26_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage sub-state 0: no special reaction for this enemy
*/
static VOID Em26_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage sub-state 1: no special reaction for this enemy
*/
static VOID Em26_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage sub-state 2: no special reaction for this enemy
*/
static VOID Em26_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    picks between the two death sequences by whether the enemy is over
    ground or water, or already mid-jump
*/
static VOID Em26_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death on land or mid-jump: flattens the shadow primitives (or marks
    it floating), plays the death sound, spawns blood, then frees the work
*/
static VOID Em26_Die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death in water: sinks and tumbles until clear of the ground/water
    band, then frees the work
*/
static VOID Em26_Die10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario reaction: no special reaction for this enemy
*/
static VOID Em26_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dead-state update: no special reaction for this enemy
*/
static VOID Em26_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage reaction: no special reaction for this enemy
*/
VOID PLDAMAGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    checks whether this enemy can bite the given player (0 = main,
    1 = sub) and applies the hit when it can
*/
static ULONG Em26_atck_ck(ENEMY_WORK* pEm, ULONG pl);

/*
    spawns a blood effect at the given body part, clamping it to the
    water line when the part is a splash-type hit
*/
static VOID Set_blood(ENEMY_WORK* pTg, UCHAR parts, UCHAR type);

/*
    puts the player into its damage-reaction routine, facing the given direction
*/
static VOID Em26_Pl_to_dmg(PLAYER_WORK* pPl, UCHAR dir);

/*
    returns the enemy's ground/water collision result for this frame
*/
static LONG Get_sc_hit(ENEMY_WORK* pEm);

#endif // EM26_H
