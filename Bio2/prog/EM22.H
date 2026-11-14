/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM22.H
 */
#ifndef EM22_H
#define EM22_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "DEF\FLAG.H"

#define Rnd()       (((LONG (*)(VOID))Rnd)())    // EM_SUB.H declares Rnd returning UCHAR; this overlay calls it unmasked, as retail does
#define Cdir_ck     (*(INT (*)())Cdir_ck)         // EM_SUB.H declares Cdir_ck returning UCHAR; this overlay calls it unmasked, as retail does
#define Goto01      (*(INT (*)())Goto01)          // EM_SUB.H declares Goto01 with SHORT Dir/Add_dir params; this overlay calls it unnarrowed, as retail does
#define Rot_vector  (*(INT (*)())Rot_vector)       // SUB.H declares Rot_vector with a SHORT direction param; this overlay calls it unnarrowed, as retail does
#define Sca_get_dir (*(INT (*)())Sca_get_dir)     // SCA.H declares Sca_get_dir returning USHORT; this overlay calls it unmasked, as retail does

#ifdef OVL_26
#define EM_MAIN    Em222
#define EM_PLDM    Em222_Pldm
#else
#define EM_MAIN    Em122
#define EM_PLDM    Em122_Pldm
#endif

extern VOID Pad_vib_set0(LONG Time, LONG Attr);                                   // pad vibration: single pulse
extern VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);      // pad vibration: fades from Pow_st to Pow_ed
extern ULONG Flg_ck(ULONG* p, ULONG x);                                           // used by Em22_Init

// ---- functions of EM22.C ----

// per-frame update: ticks counters, dispatches to the current Routine_0 state, applies any pending
// rotation, runs the tongue/sound/damage-effect updates, then the obstacle and scale/collision checks
VOID EM_MAIN(ENEMY_WORK* pEm);

// sets up a freshly spawned licker: clears its overlay work area, picks life by difficulty, sets its
// attack hitbox and initial posture/direction by Type, and registers the player-damage callback
static VOID Em22_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the current movement routine by Routine_1
static VOID Em22_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// idle patrol: walks a short distance, waits, then repeats; escapes an obstacle wall along the way
static VOID Em22_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// wall/ceiling destination search: finds the nearest wall ahead, approaches it, then turns onto it
static VOID Em22_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// closes to medium range of the target, slowing on approach
static VOID Em22_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// closes to close range of the target for an attack
static VOID Em22_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// closes in on the target until the joint move finishes, then returns to the root state
static VOID Em22_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// re-acquires the target if lost, then turns to face and approach it, giving up after a timeout
static VOID Em22_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// close-range attack decision: picks the next attack routine by facing angle and the target's life,
// retreating if cornered too long
static VOID Em22_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// wall/ceiling-climbing turn: corrects position against the surface ahead and pivots around a corner
// or inside corner, dropping back to floor movement if no wall remains or the target is spotted
static VOID Em22_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// tongue-lunge attack: extends the tongue toward the target and applies damage if it connects
static VOID Em22_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// second tongue-lunge attack variant, closing to a shorter range before applying damage
static VOID Em22_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// leap attack: jumps toward the target, applies damage near the peak of the jump, then lands
static VOID Em22_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// ceiling hang and drop: climbs to the ceiling, waits for the target to come into range, then drops
static VOID Em22_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// hold-and-release jump: alternates a fixed jump animation with a floating wait depending on life,
// switching to a leap attack or retreat when conditions are met
static VOID Em22_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// lands from a wall/ceiling hold: drops to the floor or steps sideways along the surface first
static VOID Em22_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// retreats from the target for a while, then re-acquires a target at the longer search range
static VOID Em22_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// attack-selection check: picks the next Routine_0 attack/approach state from the target's distance,
// facing angle, and life, then still runs the current move routine for this frame
static VOID Em22_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// scripted ceiling drop onto the scene (waits on Sce_free0), reorienting against the floor on landing
static VOID Em22_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// scripted ceiling drop variant with its own landing sound, otherwise like Em22_mv10
static VOID Em22_mv11(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// scripted wait, gated by Sce_free0, with no movement of its own
static VOID Em22_mv12(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// closes to close range of the target, then switches to retreat or attack by the target's life
static VOID Em22_mv13(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// wanders toward a destination point, escaping obstacle walls, until life or a timeout forces a switch
static VOID Em22_mv14(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// approaches the target until close enough or a timeout, then switches to the close-range attack check
static VOID Em22_mv15(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// crouch-and-stand recovery: settles to the floor, then stands before returning to normal movement
static VOID Em22_mv16(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// Em22_mv[23]: a scenario drop like Em22_mv10, waits on Sce_free0, drops, re-orients against the
// floor, and lands
static VOID func_80102C40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// root check, then dispatches to the current damage sub-handler by Damage_no
static VOID Em22_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// picks the damage reaction type (Damage_no) from the current attribute/wall state and weapon id
static VOID Em22_damage_ck(ENEMY_WORK* pEm);

// follow-up check run after a damage reaction finishes: picks the next Routine_0 state by distance to
// the target
static VOID Em22_damage_after_ck(ENEMY_WORK* pEm);

// no-reaction damage: plays the hit sound/blood, then falls through to the previous routine or death
static VOID Em22_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// light knockback: plays the hit sound/blood, slides back, then runs the damage-after check or dies
static VOID Em22_dm_s(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// wall/ceiling fall damage reaction: knocks the licker off its hold and lands it on the floor
static VOID Em22_dm_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// knockback-and-fall damage reaction: slides back, holds briefly, then settles and lands
static VOID Em22_dm_lf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// knockback-slide damage reaction: slides back, decelerating, then settles
static VOID Em22_dm_lb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// vertical-wall counterpart of Em22_dm_fall
static VOID Em22_dm_fall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fire damage reaction: plays the hit sound/blood from the front or back, slides back, then settles
static VOID Em22_dm_flame(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// Em22_dm[7] (Attribute bit 0x200, set during Em22_mv0a's leap): drops the licker from leap height to
// the saved ground height and gets it up, like Em22_dm_fall
static VOID func_80106764(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// picks the death reaction type (Damage_no) from the current attribute/wall/ground state
static VOID Em22_die_ck(ENEMY_WORK* pEm);

// root check, then dispatches to the current death sub-handler by Damage_no
static VOID Em22_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// front death: plays the death sound/blood, falls forward, then settles
static VOID Em22_die_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// back death: plays the death sound/blood, falls backward, then settles
static VOID Em22_die_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// death while on a wall/ceiling: falls off via Em22_dm_fall, then plays the death sound/pose
static VOID Em22_die_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// death while climbing: settles from the climb pose, then plays the death sound/pose
static VOID Em22_die_climb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// vertical-wall counterpart of Em22_die_wall
static VOID Em22_die_wall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// Em22_die[5] (Attribute bit 0x200): Em22_die_wall with func_80106764's leap-fall damage in place of
// Em22_dm_fall
static VOID func_80106FC4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// root check, then dispatches to the current scripted sub-state by Routine_1
static VOID Em22_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no post-death behavior
static VOID Em22_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the current player-damage reaction by Routine_1
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// turns away from an approaching wall at the given turn speed/direction, returning whether one was found
static ULONG Em22_Wall_escape(ENEMY_WORK* pEm, SHORT Spd, ULONG Flg);

// sets bit 0x8000 in Be_flg of all 22 parts; called once from Em22_Die when the death sequence starts
static VOID func_80101790(ENEMY_WORK* pEm);

// empty; unused branch-check placeholder
static VOID Em22_no_br(ENEMY_WORK* pEm);

// Dm_eff_func installed by Em22_mv0a's hit: on even steps rotates one of four effect offsets by the
// player's facing and spawns an effect on the player; clears itself after 7 steps
static VOID func_80104204(ENEMY_WORK* pEm);

// the player's direction relative to the enemy's facing, -0x7FF..0x800; called from Em22_mv0a
static LONG Get_dir_pl(ENEMY_WORK* pEm);

// spawns an effect at a parts-local offset, transformed through the enemy's own matrix
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

// spawns an effect anchored directly to one body part's matrix
static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

// ---- functions of EM22_SUB.C ----

// checks for a wall/ground/ceiling ahead of pSv's offset, returning whether a turn is needed
static ULONG Wall_turn_ck(ENEMY_WORK* pEm, SVECTOR* pSv);

// sets up the destination position and new facing direction for a wall/ceiling turn
static VOID Wall_turn_init(ENEMY_WORK* pEm);

// approaches the turn destination and rotates toward the new wall-relative facing
static VOID Wall_turning(ENEMY_WORK* pEm);

// finishes a wall/ceiling turn: snaps position onto the surface and advances Add_dir by its facing
static VOID Wall_turn_end(ENEMY_WORK* pEm);

// corrects position against the wall surface ahead, returning the detected wall direction (or a
// no-wall/failure code)
static LONG Em22_wall_hosei(ENEMY_WORK* pEm, SVECTOR* pFront_pos);

// steps the tongue-lunge animation through its delay, extend, and retract phases
static ULONG Em22_tongue_move(ENEMY_WORK* pEm);

// scales and positions the shadow with height above ground, and occasionally spawns a drip effect
static VOID Shadow_move(ENEMY_WORK* pEm);

// finds a target to attack at the shorter search range (locked target, nearby enemy, or player by room/distance)
static ENEMY_WORK* Em22_search_lv0(ENEMY_WORK* pEm);

// finds a target to attack at the longer search range, otherwise like Em22_search_lv0
static ENEMY_WORK* Em22_search_lv1(ENEMY_WORK* pEm);

// sets up the attack hitbox geometry for the licker's normal (two-part) posture
static VOID Em22_Atd_set_1(ENEMY_WORK* pEm);

// sets up the attack and tongue hitbox geometry for the licker's wall/ceiling (three-part) posture
static VOID Em22_Atd_set_2(ENEMY_WORK* pEm);

// recomputes position so a trailing foot part's world point stays anchored while the body turns
static VOID Em22_Foot_set(ENEMY_WORK* pEm, ULONG Foot_no);

// spawns blood-splatter effects at the hit weapon's blood points, and recolors parts for some weapons
static INT Blood_move(ENEMY_WORK* pEm, WEP_BLOOD* pWb, ULONG Front_flg);

// scripted spark burst: steps through Spark_tbl, spawning sparks at each flagged point, until Dm_eff_rtn reaches 16
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

// sets the gun-avoidance area bits in Be_flg by Id
static VOID Gunarea_chg(ENEMY_WORK* pEm, ULONG Id);

// recolors the first Num body parts' polygon RGB to (r, g, b)
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

#endif    // EM22_H
