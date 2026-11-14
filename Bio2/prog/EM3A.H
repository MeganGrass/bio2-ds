/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM3A.H
 */
#ifndef EM3A_H
#define EM3A_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "DEF\FLAG.H"


/* Bits of tagPARTS_W.Be_flg (JOINT.H) used by this overlay's parts work; JOINT.C's
 * generic ko_joint_trans2 reads these same bit values directly off be_flg, so the
 * meaning below is the true cross-overlay one, not a guess from this file alone --
 * still kept file-local per the per-overlay naming convention. */
#define EM3A_PARTS_BE_SIZE_SCALE  (1UL << 10)  // (0x400) applies this part's own Size_x/y/z as a scale matrix in ko_joint_trans2 instead of the default joint scale; set on the wing parts (3-6) in Em3a_dmg_fire20 while they are shrunk frame-by-frame for the burn-away effect, cleared on the sibling pQ_ptr copy once the burned replacement model (parts 13-16) is swapped in and no longer needs the per-frame resize
#define EM3A_PARTS_BE_HIDDEN      (1UL << 14)  // (0x4000) skips the normal SortGT3_neo/SortGT4_neo draw path in ko_joint_trans2; set once at Init on parts 13-16, the hidden spare burned-wing models that only ever serve as a pTmd/pTmd2/pPacket/Poly_rgb copy source for Em3a_dmg_fire20's case 2, never drawn themselves
#define EM3A_PARTS_BE_RYU         (1UL << 4)   // (0x10) enables the Parts_ryu flowing/falling overlay in ko_joint_trans2; set on part 1 in Em3a_Die_H2SO4 alongside Free[] writes that match JOINT.H's documented Parts_ryu scratch-field reuse, giving the dissolving acid-death part a dripping/falling animation

#define Cdir_ck ((LONG (*)())Cdir_ck)   // called here with an int result, not EM_SUB.H's narrower one
#define Rnd ((LONG (*)())Rnd)   // called here with an int result, not EM_SUB.H's narrower one

#ifdef OVL_3B
#define EM_MAIN     Em23a
#define PLDAMAGE_EM Pldamage_Em23a
#else
#define EM_MAIN     Em13a
#define PLDAMAGE_EM Pldamage_Em13a
#endif

// resident Dual Shock vibration helpers
extern VOID Pad_vib_set0();
extern VOID Pad_vib_set1();

/*
    per-frame enemy-overlay entry point: dispatches Routine_0 and runs the
    scale/attack-box and shadow checks common to every state
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    initializes spawn state: life, hit boxes, wings and starting move
*/
static VOID Em3a_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the Routine_1 movement state and caches its scratch fields
*/
static VOID Em3a_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idles, then picks the next move once the wait timer expires
*/
static VOID Em3a_Move_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    picks the fly, walk or attack routine based on distance to the target
*/
static VOID Em3a_Move_select(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switches to the escape routine once wing damage calls for it
*/
static VOID Ck_esc_set(ENEMY_WORK* pEm);

/*
    dispatches the flight sub-state and plays its sound
*/
static VOID Em3a_Move_fly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    launches the enemy into the air
*/
static VOID Em3a_Mv_fly00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns the ground smoke effects under the enemy
*/
static VOID Set_under_smoke(ENEMY_WORK* pEm);

/*
    rising flight toward the target with a body-slam attack check
*/
static VOID Em3a_Mv_fly10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falling flight until landing
*/
static VOID Em3a_Mv_fly20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    brief ground pause before the next attack or death check
*/
static VOID Em3a_Mv_fly30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the attack sub-state
*/
static VOID Em3a_Move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the grab attack on the player
*/
static VOID Em3a_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    holds and damages the grabbed player over time
*/
static VOID Em3a_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falls from the grab attack back to the ground
*/
static VOID Em3a_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns toward the target before resuming movement
*/
static VOID Em3a_Move_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    steers and moves toward the current destination; Kan and Seq are unused
*/
static VOID func_801013EC(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walks toward the target, switching routine once close or blocked
*/
static VOID Em3a_Move_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns to face away from the target before escaping
*/
static VOID Em3a_Move_escturn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the wall-crawl sub-state
*/
static VOID Em3a_Move_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    lands on and attaches to the wall
*/
static VOID Em3a_Mv_wall00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits on the wall until damaged or timed out
*/
static VOID Em3a_Mv_wall10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    drops off the wall back to the ground
*/
static VOID Em3a_Mv_wall20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays a threat display before resuming movement
*/
static VOID Em3a_Move_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walks toward the player, attacking on contact
*/
static VOID Em3a_Move_walk2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the scripted wall-set sub-state
*/
static VOID Em3a_Move_wallset(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attaches to a scripted wall position
*/
static VOID Em3a_Mv_wallset00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    holds the scripted wall position until released
*/
static VOID Em3a_Mv_wallset10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the extended-flight sub-state
*/
static VOID Em3a_Move_newfly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    climbs and falls while attacking, used by the extended flight
*/
static VOID Em3a_Mv_newfly10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    cruises toward a landing point, escaping after repeated short hops
*/
static VOID Em3a_Mv_newfly30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    extended walk toward the target before resuming normal movement
*/
static VOID func_801026FC(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the damage-reaction routine for the current attack type
*/
static VOID Em3a_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal hit reaction: blood/fire effect, then resumes the move routine
*/
static VOID Em3a_dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    lowers the life threshold that triggers the escape routine
*/
static VOID Esc_dmg_ck(ENEMY_WORK* pEm);

/*
    dispatches the stagger/fall sub-state from a lethal-class hit
*/
static VOID Em3a_dmg_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knocks the enemy down, or switches to a wall/ground recovery
*/
static VOID Em3a_dmg_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flies backward away from the target after being knocked down
*/
static VOID Dmg_ftl00_0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays a blood-effect combo hit, then falls back to the normal reaction
*/
static VOID Em3a_dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grounded normal hit reaction
*/
static VOID Em3a_dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the burning sub-state
*/
static VOID Em3a_dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    catches fire, lighting the wings or falling if ungrounded
*/
static VOID Em3a_dmg_fire00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    burning variant of the rising-flight reaction
*/
static VOID Em3a_dmg_fire10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    shrinks and fades the burning wings
*/
static VOID Em3a_dmg_fire20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    burning variant of the falling-flight reaction
*/
static VOID Em3a_dmg_fire30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid-splash hit reaction
*/
static VOID Em3a_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electrified hit reaction
*/
static VOID Em3a_dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the second burning sub-state
*/
static VOID Em3a_dmg_fire2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    catches fire a second time, scaling the burn severity
*/
static VOID Em3a_dmg_fire200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the death routine for the current attack type
*/
static VOID Em3a_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the normal death-fall sub-state
*/
static VOID Em3a_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays the death blood/sound and begins falling
*/
static VOID Em3a_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flight-style fall during death
*/
static VOID Em3a_Die_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    finishes the death fall on the ground
*/
static VOID Em3a_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grounded death reaction with extra blood/fire on a killing blow
*/
static VOID Em3a_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the burning-death sub-state
*/
static VOID Em3a_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    burns the body on death
*/
static VOID Em3a_Die_fire00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid-dissolve death reaction
*/
static VOID Em3a_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electrified death reaction
*/
static VOID Em3a_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario-triggered routine; the body is empty
*/
static VOID Em3a_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    settles the corpse and moves its shadow
*/
static VOID Em3a_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grows and recolors the shadow sprite after death
*/
static VOID Em3a_kage_move(ENEMY_WORK* pEm);

/*
    runs the player-damage reaction sequence with Dual Shock vibration
*/
VOID PLDAMAGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    rotates a wing part to the given angle
*/
static VOID Wing_set(ENEMY_WORK* pEm, ULONG No, SHORT Rx, SHORT Ry);

/*
    advances the wing animation and sparks each frame
*/
static VOID Em3a_Wing(ENEMY_WORK* pEm);

/*
    flaps the wings rapidly from a wing hit
*/
static VOID Em3a_Wing_dmg(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    flaps the wings continuously
*/
static VOID Em3a_Wing_cont(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    flaps the wings to recover upright
*/
static VOID Em3a_Wing_right(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    steps the fast wing-flap angle state machine
*/
static VOID Wing_fast_main(ENEMY_WORK* pEm, EM3A_FREE* pFp);

// Get_target_pl has no prototype here: Em3a_Move calls it through an implicit declaration by design

/*
    checks whether the target is in range and facing to be hit
*/
static ULONG Touch_ck_main(ENEMY_WORK* pEm, ULONG Pl, LONG Range, SHORT Dir);

/*
    checks and applies a body-slam hit on the player or sub-player
*/
static ULONG Bodyatck_ck(ENEMY_WORK* pEm);

/*
    switches the player into its damage routine
*/
static VOID Em3a_Pl_to_dmg(ULONG pl, UCHAR dir);

/*
    switches the player into its death routine
*/
static VOID Em3a_Pl_to_die(ULONG pl);

/*
    spawns a blood effect on a body part
*/
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    spawns a fire or smoke effect at a body part
*/
static VOID Set_fire(ENEMY_WORK* pEm, ULONG Type, ULONG Tbl);

/*
    spawns a smoke effect offset from the enemy
*/
static VOID Set_smoke(ENEMY_WORK* pEm, ULONG Type, SVECTOR* pBs, SVECTOR* pOf);

/*
    resizes the enemy's hit box for climbing or standing
*/
static VOID Set_schit(ENEMY_WORK* pEm, ULONG Type);

#endif // EM3A_H
