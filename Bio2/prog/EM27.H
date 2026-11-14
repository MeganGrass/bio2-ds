/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM27.H
 */
#ifndef EM27_H
#define EM27_H

#include "DEF\TYPES.H"

#ifdef OVL_2A
#define EM_MAIN         Em227
#define PLDAMEGE_EM     Pldamege_Em227
#define PLDIE_EM        Pldie_Em227
#else
#define EM_MAIN         Em127
#define PLDAMEGE_EM     Pldamege_Em127
#define PLDIE_EM        Pldie_Em127
#endif

#include "DEF\KR_PROTO.H"

extern VOID Pad_vib_set0();        // Dual Shock vibration: pattern + start frame
extern VOID Pad_vib_set1();        // Dual Shock vibration: pattern + strength + start frame
extern VOID Pad_vib_fade_set();    // Dual Shock vibration fade-out envelope

// PARTS_W.Be_flg bits used by EM27.C (file-local meaning, per the per-overlay note on this field in
// JOINT.H; pP_ptr here always addresses one of this overlay's own pSin_parts_ptr[0..9] entries).
// 0x0080/0x2000/0x4000 are also read generically by JOINT.C's Joint_trans2 for every overlay (part
// colour-blend, fixed-scale/identity-rotation, and draw-cull respectively), so what each bit DOES is
// shared engine behaviour -- it is only the choice of when EM27.C sets/clears it that is file-local.
#define EM27_PARTS_BE_COLOR_TINT    0x0080  // Em27_pldm00: enables Joint_trans2's Model_color_plus blend on this part, using the Free[0]/Free[2] words set alongside it as the colour/alpha params (neck-stump wound tint); write-only in this file, so the tint parameters are the only confirming evidence
#define EM27_PARTS_BE_SHRINK_SCALE  0x2000  // Em27_die00: switches Joint_trans2 to its fixed-scale/identity-rotation path (Size_x/y/z applied in place, bone rotation ignored) for the post-death shrink-and-fade loop; write-only in this file, confirmed only by Joint_trans2's generic consumer
#define EM27_PARTS_BE_HIDDEN        0x4000  // excludes this part from Joint_trans2's draw dispatch entirely; toggled across Em27_Init/Em27_mv03/Em27_mv06/Em27_pldm00 to hide the leader's own body parts while the attached-head enemy rides them, then reveal them again once the head detaches

// ---- functions of EM27.C ----

// per-frame overlay update: runs the routine table, shifts the direction-history buffer,
// plays the footstep/hit sound, and updates the offset collision box
VOID EM_MAIN(ENEMY_WORK* pEm);

// sets up a freshly spawned enemy: clears its damage/timer state, builds its attack box, and
// branches its setup by Type (0: default zombie, 1: dog-pack leader, 2: attached head, 3: alternate life roll)
static VOID Em27_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the Type-00 movement handler
static VOID Em27_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// runs this routine's border check then its movement handler, indexed by Routine_1
static VOID Em27_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// border check for routine 0 (idle, no-op)
static VOID Em27_mv00_br(ENEMY_WORK* pEm);

// movement routine 0 (idle)
static VOID Em27_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// border check for routine 1: switches to the grab approach once close enough and not turning
static VOID Em27_mv01_br(ENEMY_WORK* pEm);

// movement routine 1: wanders near the player with a wavering speed and heading, firing the
// grab attack when close
static VOID Em27_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// border check for routine 2 (no-op)
static VOID Em27_mv02_br(ENEMY_WORK* pEm);

// movement routine 2: jump arc toward the player, lands and switches to walking or the grab approach
static VOID Em27_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// border check for routine 3 (no-op)
static VOID Em27_mv03_br(ENEMY_WORK* pEm);

// movement routine 3 (dog-pack leader): rides the leader's body parts through a multi-stage
// attach/detach sequence
static VOID Em27_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// border check for routine 4 (no-op)
static VOID Em27_mv04_br(ENEMY_WORK* pEm);

// movement routine 4 (grab attack): tracks and grabs the player, holds them, then throws them and lands
static VOID Em27_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// returns the struggle-input strength: 1 for a struggle key press, plus 3 while in the struggle room state
static ULONG Em27_gacha_ch(VOID);

// border check for routine 5 (no-op)
static VOID Em27_mv05_br(ENEMY_WORK* pEm);

// movement routine 5: slows to a stop near the player, pauses, then walks away
static VOID Em27_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// border check for routine 6 (no-op)
static VOID Em27_mv06_br(ENEMY_WORK* pEm);

// movement routine 6 (attached-head arrival): flies in from the leader's parts, lands, grows,
// then settles into routine 1
static VOID Em27_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// border check for routine 7 (no-op)
static VOID Em27_mv07_br(ENEMY_WORK* pEm);

// movement routine 7: walks and slows, then either grabs the player or switches to walking by distance
static VOID Em27_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// positions the enemy at distance L from the player along heading Dir
static VOID Em27_pl_on(ENEMY_WORK* pEm, ULONG L, SHORT Dir);

// damage routine (no-op)
static VOID Em27_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the death routine indexed by Routine_1
static VOID Em27_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// death sequence: fires an explosion effect, fades the body and its shadow, then falls to the ground
static VOID Em27_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// scenario routine (no-op)
static VOID Em27_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// post-death routine: fades the corpse out, then frees the enemy work slot
static VOID Em27_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches the grab-attack damage routine indexed by Routine_1
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// grab-attack sequence: lifts, drags, and releases the player; drives the attached neck parts and effects
static VOID Em27_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches the grab-attack death routine indexed by Routine_1 (table is empty; unused)
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif // EM27_H
