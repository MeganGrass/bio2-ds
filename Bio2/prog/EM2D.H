/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM2D.H
 */
#ifndef EM2D_H
#define EM2D_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"

// this overlay's own Free[] area starts 4 bytes into the shared ENEMY_WORK.Free
#define EM_FREE_AREA(pEm) ((UCHAR*)&(pEm)->Free[1])

#ifdef OVL_30
#define EM_MAIN         Em22d
#define PLDIE_EM        Pldie_Em22d
#define PLDAMEGE_EM     Pldamege_Em22d
#else
#define EM_MAIN         Em12d
#define PLDIE_EM        Pldie_Em12d
#define PLDAMEGE_EM     Pldamege_Em12d
#endif

// ---- functions owned by other translation units ----
extern ULONG Joint_move();                                      // shared joint-move helper; prototyped here so its ULONG return isn't narrowed to int
extern VOID Pad_vib_set0(LONG Time, LONG Attr);                 // starts a Dual Shock vibration
extern VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr);     // starts a Dual Shock vibration at a given power
extern VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr); // fades a Dual Shock vibration between two power levels

// ---- functions of EM2D.C ----

/*
    runs the top-level per-frame dispatch for this enemy: ticks the shared
    room/SE cooldowns, calls the handler for the current routine, then
    checks for a collision with the player
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    initialises enemy state on first entry: resets the damage/flag/speed
    fields, hides the inactive hand parts, and starts the first joint move
*/
static VOID Em2d_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the move handler for this enemy's type
*/
static VOID Em2d_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the type-0 branch check then its move handler for the current
    routine
*/
static VOID Em2d_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the type-1 branch check then its move handler for the current
    routine
*/
static VOID Em2d_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switches to the grab/approach routine once the player is close enough
*/
static VOID Em2d_mv00_br(ENEMY_WORK* pEm);

/*
    runs the approach routine: starts the move, waits out the timer, then
    closes in on the player
*/
static VOID Em2d_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switches to the attack routine once a hand part reaches the player
*/
static VOID Em2d_mv01_br(ENEMY_WORK* pEm);

/*
    runs the idle/wander routine: picks a random move, turns toward the
    player, and times out into the attack routine
*/
static VOID Em2d_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused branch check (always falls through)
*/
static VOID Em2d_mv02_br(ENEMY_WORK* pEm);

/*
    unused move handler (always falls through)
*/
static VOID Em2d_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switches to the player-grab or blocked-grab routine once a hand part
    reaches the player
*/
static VOID Em2d_mv03_br(ENEMY_WORK* pEm);

/*
    runs the approach-to-grab routine: turns toward the player and
    advances the joint move
*/
static VOID Em2d_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused branch check (always falls through)
*/
static VOID Em2d_mv04_br(ENEMY_WORK* pEm);

/*
    runs the player-grab routine: starts the hold with vibration and
    sound, counts down the struggle timer, then releases the player and
    starts the room cooldown
*/
static VOID Em2d_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused branch check (always falls through)
*/
static VOID Em2d_mv05_br(ENEMY_WORK* pEm);

/*
    runs the knockback routine: plays the hit sound, advances the move,
    then kills the enemy once the move finishes
*/
static VOID Em2d_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused branch check (always falls through)
*/
static VOID Em2d_mv06_br(ENEMY_WORK* pEm);

/*
    runs the retreat routine: advances the move, then returns to the idle
    routine once the player's damage flag clears
*/
static VOID Em2d_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused branch check (always falls through)
*/
static VOID Em2d_mv07_br(ENEMY_WORK* pEm);

/*
    unused move handler (always falls through)
*/
static VOID Em2d_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the damage handler for the current damage number
*/
static VOID Em2d_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays a random hit sound and switches to the knockback routine
*/
static VOID Em2d_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the death handler for the current damage number
*/
static VOID Em2d_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns the death effect, resets the life counter, plays a random hit
    sound, and switches to the knockback routine
*/
static VOID Em2d_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the scenario handler for the current routine
*/
static VOID Em2d_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused scenario handler (always falls through)
*/
static VOID Em2d_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused: this enemy has no dead-state handling
*/
static VOID Em2d_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the player-death handler for the current routine
*/
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    shows or hides a hand part set and flips the enemy's main-model
    visibility flag to match
*/
static VOID Hand_display(ENEMY_WORK* pEm, UCHAR L_r, UCHAR On_off);

/*
    dispatches to the player-damage handler for the current routine
*/
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the player-grab damage routine: faces the enemy toward its
    target, plays a shriek sound, advances the joint move, then clears
    the player's damage flag once the sequence finishes
*/
static VOID Em2d_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif // EM2D_H
