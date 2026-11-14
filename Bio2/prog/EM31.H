/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM31.H
 */
#ifndef EM31_H
#define EM31_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "OMA.H"
#include "SCA.H"
#include "DEF\FLAG.H"


/* Bits of tagEM31_FREE.Etc_flg (EM_SUB.H), this overlay's misc motion/state bitfield */
#define EM31_ETC_SKIP_DM_ACCRUAL    (1UL << 0)  // suppresses Dm_cnt hit-flinch accrual in Em31_Damage; set while pod-teleporting (Em31_mv08) and at the death transition (Em31_mv0a), cleared when a grab attack (mv02/mv04/mv06/mv0b) lands on the player
#define EM31_ETC_DM_COUNTDOWN       (1UL << 1)  // Dm_cnt hit-flinch counter is counting down via Dm_timer0
#define EM31_ETC_LIFE_LOW_LATCH     (1UL << 2)  // latched once Life drops below 200; arms a one-time 50-count Dm_cnt burst in Em31_Damage
#define EM31_ETC_DEATH_SET          (1UL << 4)  // set alongside EM31_ETC_SKIP_DM_ACCRUAL at the death transition (Em31_mv0a); no code in this file tests it back
#define EM31_ETC_BREATHING          (1UL << 5)  // idle breathing-animation cycle (Iki_timer) is running
#define EM31_ETC_TUME_ARMED         (1UL << 6)  // claw hit-particle flag already armed on the three claw parts (Em31_Tume_color one-shot latch)
#define EM31_ETC_NO_FLINCH          (1UL << 7)  // while set, Em31_Damage restores Tmp_routine and resumes Em31_Move instead of entering the flinch animation; held through each grab/slam attack's hit-check window (mv02/mv04/mv06/mv0b) and unconditionally through the roar sequence (mv07)
#define EM31_ETC_CORE_EXPOSED       (1UL << 8)  // core shell is open and Life was restored from Timer1 (Em31_mv0a reveal step); gates entry into the death sequence
#define EM31_ETC_FLINCHING          (1UL << 9)  // damage-flinch animation (Em31_dm00) is currently playing

/* Bits of PARTS_W.Be_flg (JOINT.H), file-local to this overlay's parts -- JOINT.H documents that
 * field's meaning as per-overlay */
#define EM31_PARTS_BE_SHELL_CLOSED  (1UL << 10) // set at init on the torso shell plates (parts 1,3,6,7,8) and the core cap (part 0); tested in isolation in Em31_mv0a's reveal sequence (lines 2162/2247/2270/2292) to gate the shell-growth animation, and cleared once a plate's Size_y reaches full extension (0x1000) as the core finishes opening; force-cleared on parts 6-8 for the tentacle/pod subtypes (Em31_Init, Type 2/3), which have no shell
#define EM31_PARTS_BE_STOWED        (1UL << 14) // set by default on every part for the tentacle/pod subtypes (Em31_Init, Type 2/3); separately re-set on the hand/claw parts (4-8) once a grab attack (mv02/mv04/mv0b) or the room-entry slide (mv0c) finishes, and cleared on those same parts right as that attack/entry animation begins, as well as alongside EM31_PARTS_BE_SHELL_CLOSED while the core shell opens (mv0a); toggled both ways here but never isolated-tested in this file, so its exact effect is unconfirmed

// The project declares Rnd() as UCHAR; the overlay code uses the full int result in register v0 (no zero-extension after the call).
#define Rnd() (((INT (*)())Rnd)())

#ifdef OVL_34
#define EM_MAIN      Em231
#define EM_PLDAMEGE  Pldamege_Em231
#define EM_PLDIE     Pldie_Em231
#else
#define EM_MAIN      Em131
#define EM_PLDAMEGE  Pldamege_Em131
#define EM_PLDIE     Pldie_Em131
#endif

extern VOID Pad_vib_set0(LONG Time, LONG Attr); // Dual Shock vibration, constant power
extern VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr); // Dual Shock vibration, constant power/attr
extern VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr); // Dual Shock vibration, power fade

/*
    enemy-level think routine, called once per frame
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    player-vs-core hit callback, dispatches on Routine_1
 */
VOID EM_PLDAMEGE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death callback, dispatches on Routine_1
 */
VOID EM_PLDIE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty post-think hook
 */
static VOID Em31_after(ENEMY_WORK* pEm);

/*
    sets up life, parts flags and hit boxes for the boss's current subtype
 */
static VOID Em31_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the move state machine for the current Type
 */
static VOID Em31_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move state machine for the plant-core subtype
 */
static VOID Em31_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move state machine for the secondary (tentacle) subtype
 */
static VOID Em31_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move state machine for the stationary pod subtype
 */
static VOID Em31_Move_type02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle AI: picks the next Routine_0 attack/approach based on player range
 */
static VOID Em31_mv00_br(ENEMY_WORK* pEm);

/*
    idle movement: tracks the player at a standoff distance
 */
static VOID Em31_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    approach AI: picks the next Routine_0 based on player range and life
 */
static VOID Em31_mv01_br(ENEMY_WORK* pEm);

/*
    approach AI variant used while enraged
 */
static VOID Em31_mv01_br1(ENEMY_WORK* pEm);

/*
    approach movement toward the player
 */
static VOID Em31_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch for the grab attack
 */
static VOID Em31_mv02_br(ENEMY_WORK* pEm);

/*
    grab attack: reaches for the player and applies damage on a successful hit
 */
static VOID Em31_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    circling AI: picks a flanking or retreat routine based on player heading
 */
static VOID Em31_mv03_br(ENEMY_WORK* pEm);

/*
    circling movement around the player
 */
static VOID Em31_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch for the left-hand grab attack
 */
static VOID Em31_mv04_br(ENEMY_WORK* pEm);

/*
    left-hand grab attack: reaches for the player and applies damage on a successful hit
 */
static VOID Em31_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    retreat AI: picks the next Routine_0 based on player range and life
 */
static VOID Em31_mv05_br(ENEMY_WORK* pEm);

/*
    retreat AI variant with no life/timer gating
 */
static VOID Em31_mv05_br1(ENEMY_WORK* pEm);

/*
    retreat movement away from the player, then follow-up attack choice
 */
static VOID Em31_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch for the slam attack
 */
static VOID Em31_mv06_br(ENEMY_WORK* pEm);

/*
    slam attack: hits the player at close range in front of the core
 */
static VOID Em31_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch for the roar/enrage sequence
 */
static VOID Em31_mv07_br(ENEMY_WORK* pEm);

/*
    roar/enrage sequence: raises Life and clamps it after the animation
 */
static VOID Em31_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    pod teleport AI: picks a new spawn point from Em31_mv08_pod
 */
static VOID Em31_mv08_br(ENEMY_WORK* pEm);

/*
    pod state machine: idle teleport cycling and the permanent-pod variant
 */
static VOID Em31_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch for the pod emerge/retract sequence
 */
static VOID Em31_mv09_br(ENEMY_WORK* pEm);

/*
    pod emerge/retract sequence, including the hit-and-sink variant
 */
static VOID Em31_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch for the core reveal sequence
 */
static VOID Em31_mv0a_br(ENEMY_WORK* pEm);

/*
    core reveal: opens the shell parts and raises the inner core
 */
static VOID Em31_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch for the right-hand grab attack
 */
static VOID Em31_mv0b_br(ENEMY_WORK* pEm);

/*
    right-hand grab attack: reaches for the player and applies damage on a successful hit
 */
static VOID Em31_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch for the room-entry sequence
 */
static VOID Em31_mv0c_br(ENEMY_WORK* pEm);

/*
    room-entry sequence: slides the boss into position and arms its shell parts
 */
static VOID Em31_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    arms the claw-hit particle flag on the three claw parts
 */
static INT Em31_Tume_color(ENEMY_WORK* pEm);

/*
    damage reaction: hit sparks/sound plus the per-weapon effect dispatch
 */
static VOID Em31_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire-weapon hit particle set
 */
static VOID Em31_firedm(ENEMY_WORK* pEm);

/*
    rocket-launcher hit particle set
 */
static VOID Em31_ryudm(ENEMY_WORK* pEm);

/*
    grenade-launcher hit particle set
 */
static VOID Em31_bomdm(ENEMY_WORK* pEm);

/*
    name unknown: damage effect set called between Em31_bomdm and Em31_firedm
    in Em31_Damage and Em31_die00
 */
static VOID func_80105B7C(ENEMY_WORK* pEm);

/*
    sub-machine-gun hit particle set
 */
static VOID Em31_spdm(ENEMY_WORK* pEm);

/*
    magnum hit-reaction state machine, driven off EF->Mg_rout0
 */
static VOID Em31_mgdm(ENEMY_WORK* pEm);

/*
    damage-flinch animation, entered from Em31_Damage
 */
static VOID Em31_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty secondary damage-flinch animation
 */
static VOID Em31_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the death animation for the current Routine_1
 */
static VOID Em31_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty death animation
 */
static VOID Em31_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the scripted scenario for the current Routine_1
 */
static VOID Em31_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty scripted scenario
 */
static VOID Em31_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty dead-state routine
 */
static VOID Em31_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-core collision callback: enters the stadium cutscene
 */
static VOID Em31_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-death callback, forwards to Em31_pldie00
 */
static VOID Em31_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the core part's movement each frame
 */
static VOID Em31_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    dispatches the core part's animation state from Em31_core_me_sa_tbl
 */
static VOID Em31_core_me_sa(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    core animation state 0
 */
static VOID Em31_core_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    core animation state 1
 */
static VOID Em31_core_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    core animation state 2
 */
static VOID Em31_core_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    composes the right-hand/claw part chain matrix
 */
static VOID Em31_hand(ENEMY_WORK* pEm, MATRIX* pM);

/*
    composes the left-hand/claw part chain matrix
 */
static VOID Em31_hand_left(ENEMY_WORK* pEm, MATRIX* pM);

#endif    // EM31_H
