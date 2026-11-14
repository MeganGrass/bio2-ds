/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM28.H
 */
#ifndef EM28_H
#define EM28_H

#include "DEF\TYPES.H"

#include "DEF\KR_PROTO.H"

extern VOID Pad_vib_set0();      // sets a DualShock vibration pattern
extern VOID Pad_vib_set1();      // sets a DualShock vibration pattern
extern VOID Pad_vib_fade_set();  // fades a DualShock vibration pattern out
extern ULONG Joint_move();       // advances the enemy through its joint-motion table
extern ULONG Joint_move2();      // advances the enemy through its joint-motion table (variant)

#ifdef OVL_2B
#define EM_MAIN     Em228
#define PLDAMEGE_EM Pldamege_Em228
#define PLDIE_EM    Pldie_Em228
#else
#define EM_MAIN     Em128
#define PLDAMEGE_EM Pldamege_Em128
#define PLDIE_EM    Pldie_Em128
#endif


// EM28-specific bits reused in PARTS_W.Be_flg (JOINT.H); file-local since that field's bit
// meaning is defined per overlay. These particular bits are also given generic meaning by the
// shared joint engine (JOINT.C's ko_joint_trans2/J_seq, EM_SUB.C's Jh_sort), confirmed against
// that code rather than guessed from EM28 usage alone -- see those files for the mechanism.
#define EM28_PARTS_BE_MANUAL_XFORM 0x0040  // ko_joint_trans2 skips its auto world-transform rebuild; Em28_ude positions the severed arm (part 9) by hand
#define EM28_PARTS_BE_FIXED_ROT    0x0200  // J_seq skips its auto rotation-matrix rebuild, freezing M; used on the arm debris parts (10-12) while Em28_ude animates them
#define EM28_PARTS_BE_SELF_SCALE   0x0400  // Jh_sort/Joint render: scale this part by its own Size_x/y/z, rotated with the part; set as each regrown arm segment grows from zero
#define EM28_PARTS_BE_PARENT_SCALE 0x0800  // ko_joint_trans2's "parent scale": also scale by the parent part's Size_x/y/z; set with EM28_PARTS_BE_SELF_SCALE on every regrown arm segment but the first, so the chain tapers together
#define EM28_PARTS_BE_AXIS_SCALE   0x2000  // Jh_sort render: scale this part by its own Size_x/y/z without its rotation (axis-aligned); used for the arm-regrow burst and the death/explosion size reset
#define EM28_PARTS_BE_SPIT_GROW    0x4000  // Em28_mv08/Em28_ude: part is inflating/regrowing from near-zero size; cleared once that part's growth timer passes its threshold (no generic engine reader of this bit was found in this file)

extern ENEMY_WORK* Set_enemy_work();

/*
    runs the overlay's per-frame enemy update: movement, attacks, neck
    tracking and hit checks against the player
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    advances the jiggle-bone (Kg_Jh) simulation after the main pose update
 */
static VOID Em28_after(ENEMY_WORK* pEm);

/*
    initialises enemy state, life, attack boxes and joint pose for a new
    instance
 */
static VOID Em28_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the move handler for the enemy's current type
 */
static VOID Em28_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the breakout check then the move routine for Routine_1 under type 0
 */
static VOID Em28_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the breakout check then the move routine for Routine_1 under type 1
 */
static VOID Em28_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    breakout check for move routine 0: checks distance to the player and
    may switch Routine_0 to the approach routine
 */
static VOID Em28_mv00_br(ENEMY_WORK* pEm);

/*
    move routine 0: idle wander before engaging the player
 */
static VOID Em28_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    breakout check for move routine 1: switches Routine_0 to flee, lunge or
    grab depending on distance, facing and obstruction
 */
static VOID Em28_mv01_br(ENEMY_WORK* pEm);

/*
    move routine 1: approaches the player, clearing collision stalls
 */
static VOID Em28_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    breakout check for move routine 2 (no state change)
 */
static VOID Em28_mv02_br(ENEMY_WORK* pEm);

/*
    move routine 2: lunge attack toward the player
 */
static VOID Em28_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    breakout check for move routine 3 (no state change)
 */
static VOID Em28_mv03_br(ENEMY_WORK* pEm);

/*
    move routine 3: melee attack that grabs and drags the player when hit,
    with DualShock vibration
 */
static VOID Em28_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    breakout check for move routine 4 (no state change)
 */
static VOID Em28_mv04_br(ENEMY_WORK* pEm);

/*
    move routine 4: returns to the base routine once its joint motion
    completes
 */
static VOID Em28_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    breakout check for move routine 5 (no state change)
 */
static VOID Em28_mv05_br(ENEMY_WORK* pEm);

/*
    move routine 5: returns to the base routine once its joint motion
    completes
 */
static VOID Em28_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    breakout check for move routine 6 (no state change)
 */
static VOID Em28_mv06_br(ENEMY_WORK* pEm);

/*
    move routine 6: spawns offspring enemies (type 0x27) over time while
    advancing the joint motion
 */
static VOID Em28_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    breakout check for move routine 7 (no state change)
 */
static VOID Em28_mv07_br(ENEMY_WORK* pEm);

/*
    move routine 7: settles for a randomized duration before reverting
 */
static VOID Em28_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    breakout check for move routine 8 (no state change)
 */
static VOID Em28_mv08_br(ENEMY_WORK* pEm);

/*
    move routine 8: spit/vomit attack sequence, growing and shrinking body
    parts over several timers
 */
static VOID Em28_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    breakout check for move routine 9: switches Routine_0 by distance to
    the player
 */
static VOID Em28_mv09_br(ENEMY_WORK* pEm);

/*
    move routine 9: dash toward the player for a random duration
 */
static VOID Em28_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire-type damage effect burst
 */
static VOID Em28_firedm(ENEMY_WORK* pEm);

/*
    breath-type damage effect burst
 */
static VOID Em28_ryudm(ENEMY_WORK* pEm);

/*
    explosion damage effect burst
 */
static VOID Em28_bomdm(ENEMY_WORK* pEm);

/*
    larger explosion damage effect burst used for damage type 17
 */
static VOID Em28_bom2dm(ENEMY_WORK* pEm);

/*
    spit-type damage effect burst across several body parts
 */
static VOID Em28_spdm(ENEMY_WORK* pEm, UCHAR Flg);

/*
    fires a projectile burst toward the player over several frames
 */
static VOID Em28_mgdm(ENEMY_WORK* pEm);

/*
    entry point for the damage reaction: plays the hit effect then
    dispatches to the per-type reaction routine
 */
static VOID Em28_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    default damage reaction: staggers then resumes the saved routine
 */
static VOID Em28_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    arm-part knockoff and regrowth effect state machine
 */
static VOID Em28_ude(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    damage reaction 1: knockback
 */
static VOID Em28_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage reaction 2: knockback that also spawns a damage-type effect for
    specific damage types
 */
static VOID Em28_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    entry point for death: restores the saved routine instead of dying
    while flagged
 */
static VOID Em28_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// Em28_die00 has no prototype: Em28_Die calls it through an implicit declaration

/*
    dispatches to the scenario handler for Routine_1
 */
static VOID Em28_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario handler 0 (no-op)
 */
static VOID Em28_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    post-death idle handler (no-op)
 */
static VOID Em28_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the player-damage callback for Routine_1
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage reaction 0: knockback with a damage sound
 */
static VOID Em28_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage reaction 1: a multi-stage knockback slide
 */
static VOID Em28_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches the player-death callback for Routine_1
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    eases the head's vertical/horizontal sway toward its target and applies
    the resulting texture-scroll offsets
 */
static VOID Em28_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

#endif // EM28_H
