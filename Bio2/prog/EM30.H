/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM30.H
 */
#ifndef EM30_H
#define EM30_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "OMA.H"
#include "SCA.H"
#include "DEF\FLAG.H"


// EM_SUB.H declares Rnd returning UCHAR; this overlay calls it unmasked, as retail does
#define Rnd()    (((INT (*)())Rnd)())

// Bits of PARTS_W.Be_flg (JOINT.H), file-local to this overlay's parts -- JOINT.H documents that
// field's meaning as per-overlay
// set at init as the baseline grown-size state on most of the 16 main parts (Em30_Init); cleared
// per-part once its Size_z passes 0x1000 as the body grows to full size (Em30_mv00 case 4, line
// 1619), and likewise set/cleared around part 17's own grow-in (Em30_Init Type 2 setup, lines
// 423/483). Never isolated-tested in this file, but the per-part clear-on-full-size pattern matches
// EM31.C's identically-shaped, isolation-tested bit
#define EM30_PARTS_BE_SHELL_CLOSED    (1UL << 10)

// set broadly on all 16 main parts at several routine entries (Em30_Init Type 5, line 527; Em30_mv0a
// case 0, line 1828; the Em30_mv0b-style block at line 2361), then immediately cleared on a specific
// active subset (legs/jaw parts 4,5,6,10-15) within those same blocks; also toggled as a clean
// set/clear pair on the tongue part by Em30_san_mv00/mv01 -- set by default, cleared while the tongue
// extends (Dm_cnt case 0), set again once it fully retracts (Dm_cnt case 3). That tongue toggle is
// the clearest evidence for this bit in this file; it is never isolated-tested, so its exact effect
// is unconfirmed
#define EM30_PARTS_BE_STOWED          (1UL << 14)

#ifdef OVL_33
#define EM_MAIN        Em230
#define PLDAMEGE_EM    Pldamege_Em230
#define PLDIE_EM       Pldie_Em230
#else
#define EM_MAIN        Em130
#define PLDAMEGE_EM    Pldamege_Em130
#define PLDIE_EM       Pldie_Em130
#endif

// ---- functions of EM30.C ----

// per-frame update: ticks counters, dispatches to the current Routine_0 state, rotates the neck
// toward the player, runs the core (torso) move/scale updates, then the sound and obstacle checks
VOID EM_MAIN(ENEMY_WORK* pEm);

// unused; empty
static VOID Em30_after(ENEMY_WORK* pEm);

// sets up a freshly spawned enemy: clears its overlay work area, picks life by difficulty, sets its
// attack hitbox and body/parts sizes, and registers the player-damage/die callbacks
static VOID Em30_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the current movement group routine by a derived Move_type index
static VOID Em30_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// common movement group: picks the next Routine_0 attack/approach state, then runs the current
// Em30_mvXX move routine for this frame
static VOID Em30_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// movement group variant of Em30_Move_type00
static VOID Em30_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// movement group variant of Em30_Move_type00, used by the scripted Room_no 3 encounter
static VOID Em30_Move_type05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// idle/approach check for Em30_mv00: picks the next attack/approach state by distance to the target
static VOID Em30_mv00_br(ENEMY_WORK* pEm);

// idle patrol toward the current destination point
static VOID Em30_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// approach check for Em30_mv01: picks the next attack/approach state by distance to the target
static VOID Em30_mv01_br(ENEMY_WORK* pEm);

// closes toward the destination point, playing a sound on footstep frames
static VOID Em30_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no branch check for Em30_mv02
static VOID Em30_mv02_br(ENEMY_WORK* pEm);

// close-range attack approach, slowing and preparing an attack as the target comes into range
static VOID Em30_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no branch check for Em30_mv03
static VOID Em30_mv03_br(ENEMY_WORK* pEm);

// close-range attack routine
static VOID Em30_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no branch check for Em30_mv04
static VOID Em30_mv04_br(ENEMY_WORK* pEm);

// secondary attack routine
static VOID Em30_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// branch check for Em30_mv05: picks the next attack/approach state by distance to the target
static VOID Em30_mv05_br(ENEMY_WORK* pEm);

// retreat/reposition routine
static VOID Em30_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no branch check for Em30_mv06
static VOID Em30_mv06_br(ENEMY_WORK* pEm);

// alternate attack routine
static VOID Em30_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no branch check for Em30_mv07
static VOID Em30_mv07_br(ENEMY_WORK* pEm);

// alternate attack routine
static VOID Em30_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no branch check for Em30_mv08
static VOID Em30_mv08_br(ENEMY_WORK* pEm);

// attack routine using the mouth/tongue joint parts
static VOID Em30_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no branch check for Em30_mv09
static VOID Em30_mv09_br(ENEMY_WORK* pEm);

// breathing/idle animation routine, driven by Em30_iki
static VOID Em30_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no branch check for Em30_mv0a
static VOID Em30_mv0a_br(ENEMY_WORK* pEm);

// attack/lunge routine
static VOID Em30_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the current San (tongue/mouth sub-part) movement routine
static VOID Em30_san(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// San sub-movement variant
static VOID Em30_san_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// San sub-movement variant
static VOID Em30_san_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// San sub-movement variant
static VOID Em30_san_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// empty; no branch check for Em30_mv0b
static VOID Em30_mv0b_br(ENEMY_WORK* pEm);

// attack routine
static VOID Em30_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no branch check for Em30_mv0c
static VOID Em30_mv0c_br(ENEMY_WORK* pEm);

// attack routine
static VOID Em30_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// root check, then dispatches to the current damage sub-handler by Damage_no
static VOID Em30_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// damage reaction: plays the hit effect/sound, counts down Dm_cnt, then returns to the saved routine
static VOID Em30_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// spawns the fire-damage spray effects
static VOID Em30_firedm(ENEMY_WORK* pEm);

// spawns the acid/liquid-damage spray effects
static VOID Em30_ryudm(ENEMY_WORK* pEm);

// spawns the explosive-damage spray effects
static VOID Em30_bomdm(ENEMY_WORK* pEm);

// spawns the spray effects used by damage type 17
static VOID Em30_dm_type17(ENEMY_WORK* pEm);

// spawns a blood-spray effect for a weapon hit
static VOID Em30_spdm(ENEMY_WORK* pEm);

// scripted muzzle-flash/gunfire effect sequence, driven by Mg_rout0
static VOID Em30_mgdm(ENEMY_WORK* pEm);

// root check, then dispatches to the current secondary damage sub-handler
static VOID Em30_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// root check, then dispatches to the current death sub-handler by Damage_no
static VOID Em30_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// death reaction: plays the death effect/sound, then settles
static VOID Em30_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// root check, then dispatches to the current scripted sub-state by Routine_1
static VOID Em30_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// scripted sub-state used by the Room_no 3 encounter
static VOID Em30_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no post-death behavior
static VOID Em30_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the current player-damage reaction by a derived index
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// player-damage reaction variant
static VOID Em30_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// player-damage reaction variant
static VOID Em30_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the current player-death reaction
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// player-death reaction: plays the kill sound/vibration script
static VOID Em30_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// per-frame update of the core (torso) joint part's movement
static VOID Em30_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// steps the mouth/tongue animation sequence for one part
static VOID Em30_kuchi_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr, UCHAR* pSeq);

// per-frame texture-scroll update of the core (torso) joint part
static VOID Em30_core_me_sa(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// core (torso) texture-scroll sub-state variant
static VOID Em30_core_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// core (torso) texture-scroll sub-state variant
static VOID Em30_core_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// core (torso) texture-scroll sub-state variant
static VOID Em30_core_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// steps a mouth/throat part's own animation timers
static VOID Em30_syoku(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// builds a hand/claw part's matrix from the given base matrix
static VOID Em30_hand(ENEMY_WORK* pEm, MATRIX* pM);

#endif    // EM30_H
