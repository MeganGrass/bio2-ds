/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM29.H
 */
#ifndef EM29_H
#define EM29_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"

/*
    this overlay calls Rnd() as a plain int-returning function, with no andi
    after the jal, while EM_SUB.H declares it UCHAR; calling it through a
    LONG-returning type reproduces the call without narrowing the result.
 */
#define Rnd() (((LONG (*)(VOID))Rnd)())

#ifdef OVL_2C
#define EM_MAIN Em229
#define EM_PLDM Em229_Pldm
#else
#define EM_MAIN Em129
#define EM_PLDM Em129_Pldm
#endif

extern VOID Pad_vib_set0();      // starts a fixed-pattern vibration pulse
extern VOID Pad_vib_set1();      // sets the motor-1 vibration power
extern VOID Pad_vib_fade_set();  // schedules a vibration fade-out
extern VOID Snd_se_stad();       // plays a positioned sound effect

/*
    drives the per-frame roach update: hold vibration, hold-point pinning,
    routine dispatch, and the foot-crush clamp/death check
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    initializes a roach enemy instance and its hold state
 */
static VOID Em29_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the current movement state's border check then its action routine
 */
static VOID Em29_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    border check for the idle movement state
 */
static VOID Em29_taiki_br(ENEMY_WORK* pEm);

/*
    idle movement state: waits, then rolls to switch to the run state
 */
static VOID Em29_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    border check for the run movement state
 */
static VOID Em29_run_br(ENEMY_WORK* pEm);

/*
    run movement state: picks a direction and advances along it
 */
static VOID Em29_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    border check for the fly-to-hold movement state
 */
static VOID Em29_fly_br(ENEMY_WORK* pEm);

/*
    fly-to-hold movement state: flies the roach onto the player and starts a hold
 */
static VOID Em29_fly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    border check for the hold movement state
 */
static VOID Em29_hold_br(ENEMY_WORK* pEm);

/*
    hold movement state: pins the roach to its hold point and counts down the hold timer
 */
static VOID Em29_hold(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    border check for the fall movement state
 */
static VOID Em29_fall_br(ENEMY_WORK* pEm);

/*
    fall movement state: drops the roach off the player and lands it on the ground
 */
static VOID Em29_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets the death animation index based on whether the kill was a foot-crush
 */
static VOID Em29_die_ck(ENEMY_WORK* pEm);

/*
    runs the weapon's damage effect once, then dispatches to the selected death animation
 */
static VOID Em29_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario routine; no behavior for this enemy
 */
static VOID Em29_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dead routine; no behavior for this enemy
 */
static VOID Em29_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal death animation: falls, lands, then plays the death motion
 */
static VOID Em29_die0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    foot-crush death animation
 */
static VOID Em29_die1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage-motion entry point; dispatches by the player's current character
 */
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    default player-damage motion
 */
static VOID Em29_Pl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    alternate player-damage motion
 */
static VOID Em29_Pl0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    repositions the roach on its idle orbit and faces it along the orbit tangent
 */
static VOID Em29_Dir_set(ENEMY_WORK* pEm);

/*
    picks a free hold-point slot at random
 */
static ULONG Em29_sel_hold(VOID);

/*
    dispatches a damage effect by weapon number
 */
static ULONG Dm_eff(ENEMY_WORK* pEm, ULONG Wep_no);

/*
    spawns a positioned damage-effect sprite
 */
static ULONG Dm_eff_disp(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Z);

/*
    sets up an explosion effect on a parts-work entry
 */
static ULONG Dm_eff_explosion(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

#endif // EM29_H
