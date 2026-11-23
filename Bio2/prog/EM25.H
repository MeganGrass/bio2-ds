/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM25.H
 */
#ifndef EM25_H
#define EM25_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"

// Em25 work kept in the enemy generic Free[] area; starts 4 bytes after ENEMY_WORK.Free.
#define EF_OF(pE)   ((EM25_FREE*)&(pE)->Free[1])
#define EF          EF_OF(pEm)

#ifdef OVL_28
#define EM_MAIN     Em225
#else
#define EM_MAIN     Em125
#endif

#define Rnd()       (((LONG (*)(VOID))Rnd)())  // call through this overlay's return type, not the project prototype
#define Sca_get_dir (*(INT (*)())Sca_get_dir)  // called unprototyped

// all plain externs for functions owned elsewhere, called with or without a prototype in scope
extern VOID Pad_vib_set0();  // resident Dual Shock vibration helper, called unprototyped
extern VOID Pad_vib_set1();  // resident Dual Shock vibration helper, called unprototyped
extern VOID Kage_work_set(ULONG* pK, ULONG Off, ULONG Half, ULONG Color, VECTOR* pPos);  // called unprototyped
extern VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Sc_id);
extern ENEMY_WORK* Set_enemy_work();
extern VOID Goto00(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);  // called unprototyped
extern VOID Em_seq_sound(ENEMY_WORK* pEm);  // called unprototyped
extern LONG Water_ck(LONG Pos_x, LONG Pos_z);  // called unprototyped
extern ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);  // called unprototyped

// ---- functions of EM25.C ----

/*
    overlay entry point: runs the Routine_0 dispatch, the floor-height update and the
    Oba/Sca checks, or, while stopped with EF->Water_flt set, clamps Pos_y to
    Water_ck() + 70 against Ground
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    initializes the enemy on spawn: life, damage counters, joint/kage work and the
    per-Type placement (floor/ceiling/wall)
*/
static VOID Em25_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the per-Place movement table and backs up the routine numbers for later restore
static VOID Em25_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches Routine_1 through the floor movement table
static VOID Em25_Move_floor(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// idle routine: waits a random timer then picks the next floor routine
static VOID Em25_mv_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// floor idle AI: turns toward the target, may switch to lock-wall, spit or chase routines by distance
static VOID Em25_mv000(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// walk-forward routine using Em25_mv01_tbl's turn/speed row; stops near the target
static VOID Em25_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// turn-in-place routine using a randomized direction and timer
static VOID Em25_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// scripted turn routine using Em25_mv03_tbl's row, selected by Routine_1
static VOID Em25_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// chase routine: approaches, winds up, lunges and attacks, then recovers
static VOID Em25_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// poison-spit routine: aims the spit and waits on the spit sub-state machine
static VOID Em25_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// spit sub-state machine for Em25_mv08/Em25_Mv_wall70; fires Set_poison() partway through the animation
static LONG Em25_mv08sp(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// jump/pounce routine: builds a launch matrix toward the target and applies the resulting speed
static VOID Em25_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches Routine_1 through the ceiling movement table
static VOID Em25_Move_ceiling(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// ceiling idle AI: mirrors Em25_mv000 with ceiling-specific thresholds
static VOID Em25_mv001(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// ceiling walk routine: checks a nearby Sca hit to drop to the floor or start a wall transition
static VOID Em25_mv011(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// ceiling chase routine: mirrors Em25_mv07 with a poison-spit tick while turning
static VOID Em25_mv071(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// ceiling-to-wall transition: turns to face the wall direction then drops onto it
static VOID Em25_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// turns toward the enemy stored in EF->pPartner for 60 frames while accelerating
static VOID Em25_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches Routine_1 through the wall-descent movement table
static VOID Em25_Move_walldown(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// common wall-entry setup: aligns Cdir to the wall axis and resets the attack/kage state
static VOID Em25_wall_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// picks whether to descend toward the target or settle directly onto the wall
static VOID Em25_Mv_wall000(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// descends toward the wall for Timer0 frames, then hands off to EF->Em_next
static VOID Em25_Mv_wall10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// waits Timer0 frames then branches to the attack or retreat routine
static VOID Em25_Mv_wall200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// turns to face the target along the wall, pausing between turn bursts
static VOID Em25_Mv_wall30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// ceiling-drop setup: turns toward a random or forced angle, then starts a vertical descent once aligned
static VOID Em25_Mv_wall40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// waits for the pPartner enemy to clear, then crawls onto the wall and switches place/flip state
static VOID Em25_Mv_wall50(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// charges along the wall toward the target, checking for an edge or an attack opportunity
static VOID Em25_Mv_wall60(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// turns to face the target, then fires a poison spit via Em25_mv08sp
static VOID Em25_Mv_wall70(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// computes the spit aim direction from the current wall side and scan direction
static SHORT Get_wallshot(ENEMY_WORK* pEm);

// dispatches Routine_1 through the wall-settle movement table
static VOID Em25_Move_wallset(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// settles onto the wall then proceeds to Em25_Mv_wall201
static VOID Em25_Mv_wall001(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// waits near the target or wall edge, then branches to the attack or retreat routine
static VOID Em25_Mv_wall201(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// damage dispatch: records the damage type, caches the water height, calls the per-Routine_1 handler
static VOID Em25_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// normal-damage dispatch via the per-Place table
static VOID Em25_dm_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// normal hit stagger: blood splash, waits for the animation then picks the next routine
static VOID Em25_dm_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// normal hit on the ceiling/wall: resumes a saved routine, or falls back to Em25_dm_nml00
static VOID Em25_dm_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// normal-hit fall: splashes blood then either resumes a saved routine or drops to the floor
static VOID Em25_dm_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fatal-damage dispatch via the per-Place table
static VOID Em25_dm_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fatal hit on the floor: breaks a foot part, waits for the animation, then forces the die routine
static VOID Em25_dm_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fatal hit on the wall: resumes a saved routine, or dispatches dm_ftl11_tbl / Em25_dm_ftl12
static VOID Em25_dm_ftl10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// launches the enemy off the wall with upward speed and spawns broken-foot children
static VOID Em25_dm_ftl110(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// applies the launch speed, rotates toward the wall normal, lands once Ground is reached
static VOID Em25_dm_ftl111(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// waits for the land animation then clears the jump state and forces the die routine
static VOID Em25_dm_ftl112(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fatal hit on the ceiling: resumes a saved routine, dispatches dm_ftl21_tbl, or breaks a foot and spawns children
static VOID Em25_dm_ftl20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// starts the ceiling fatal-fall launch, computing the fall speed toward the wall side
static VOID Em25_dm_ftl210(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// applies the fall speed and lands, forcing the die routine once Ground is reached
static VOID Em25_dm_ftl211(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// combo-hit splash: marks a random foot broken then forwards to Em25_dm_nml
static VOID Em25_dm_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// generic-damage splash from a few random parts, then forwards to Em25_dm_ftl
static VOID Em25_dm_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fire-damage splash from several random parts, then forwards to Em25_dm_nml
static VOID Em25_dm_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// acid-damage splash: marks a foot melted, tints the part, then forwards to Em25_dm_nml
static VOID Em25_dm_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// spark-damage hit: starts the spark effect then forwards to Em25_dm_ftl
static VOID Em25_dm_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fire-damage tick: sprays blood once every No_fire cooldown, then restores the saved routine
static VOID Em25_dm_fire2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// death dispatch: records the damage type, caches the water height, calls the handler, floats, marks dead
static VOID Em25_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// normal-death dispatch via the per-Place table, or Em25_Die_nml30 while Die_weak
static VOID Em25_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// normal death on the floor: waits for the animation then re-floats on water or finishes dying
static VOID Em25_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// normal death on the wall/ceiling, dispatched through die_nml10_tbl
static VOID Em25_Die_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// starts the normal-death wall fall: upward speed and a blood splash
static VOID Em25_Die_nml100(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// applies the fall speed and lands, setting the floor place and spawning a landing splash once grounded
static VOID Em25_Die_nml101(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// landing splash: sprays water particles from each foot part and marks the enemy as floating
static VOID Em25_Die_nml1010(ENEMY_WORK* pEm);

// waits for the death animation on the ceiling, then re-floats on water or finishes dying
static VOID Em25_Die_nml102(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// normal death descending from the ceiling, dispatched through die_nml20_tbl
static VOID Em25_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// starts the ceiling normal-death fall toward the wall side
static VOID Em25_Die_nml200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// applies the fall speed and lands, finishing the normal death once grounded
static VOID Em25_Die_nml201(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// weakened-death finisher: spawns children, splashes blood, settles into the water if hit while submerged
static VOID Em25_Die_nml30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fatal-death dispatch via the per-Place table, or Em25_Die_ftl30 while Die_weak
static VOID Em25_Die_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fatal death on the floor: breaks a part, spawns children, waits, then re-floats or finishes dying
static VOID Em25_Die_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fatal death on the wall/ceiling: breaks a part and spawns children, then forwards to Em25_Die_nml10
static VOID Em25_Die_ftl10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fatal death descending from the ceiling, dispatched through die_ftl20_tbl
static VOID Em25_Die_ftl20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// starts the ceiling fatal-death fall, breaking a part and spawning children
static VOID Em25_Die_ftl200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// weakened fatal-death finisher: spawns children, breaks a part, settles into the water if hit while submerged
static VOID Em25_Die_ftl30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// sets up the broken-neck part and splashes blood around it
static VOID Die_break_set(ENEMY_WORK* pEm);

// generic death splash from a few random parts, then forwards to Em25_Die_ftl
static VOID Em25_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fire death splash and model-color change, then forwards to Em25_Die_nml
static VOID Em25_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// acid death: melts the neck part, tints the model, splashes blood, then forwards to Em25_Die_nml
static VOID Em25_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// spark death: tints the model and splashes a spark effect, then forwards to Em25_Die_nml
static VOID Em25_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// scenario routine, unused for this enemy
static VOID Em25_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// post-death idle: plays the death animation once, then floats and marks the body low-priority
static VOID Em25_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// moves the body while floating: sinks, bobs on the water surface, then settles to bobbing in place
static VOID Em25_float_move(ENEMY_WORK* pEm);

// sets the planted-foot travel speed by comparing the current and previous foot joint matrices
static VOID Em25_foot_set(ENEMY_WORK* pEm, UCHAR Flg);

// turns toward (or away from, when on the ceiling) the current target by at most rr
static SHORT Em25_goto00(ENEMY_WORK* pEm, SHORT rr);

// finds a wall facing the enemy's current direction at or below its floor height
static ULONG Ck_lock_wall(ENEMY_WORK* pEm);

// rotates the enemy around the locked wall axis by rot
static VOID Em25_wall_rot(ENEMY_WORK* pEm, SHORT rot);

// applies Spd_x/y/z rotated by Cdir plus the given offsets to Pos_x/y/z
static VOID Em25_add_speed(ENEMY_WORK* pEm, LONG rx, LONG ry, LONG rz);

// checks whether the enemy is within range of a wall edge in direction Scdir
static LONG Ck_wall_edge(ENEMY_WORK* pEm, SHORT Scdir);

// checks whether the target is within 3000 units of the wall edge in direction dir
static LONG Ck_near_wall(ENEMY_WORK* pEm, SCA_DATA* pSc, SHORT dir);

// checks whether another wall besides the current one is within range r
static LONG Ck_wall_other(ENEMY_WORK* pEm, SHORT r);

// computes the turn toward the target measured from the current wall's base direction
static SHORT Ck_wall_to_pl(ENEMY_WORK* pEm, SHORT rot);

// spawns a blood-splash effect for a body part from blood_id_tbl, aimed by Place
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

// spawns a poison-spit effect, either from a fixed part or rotated by Cdir
static VOID Set_poison(ENEMY_WORK* pEm, ULONG Type, SHORT Dir);

// applies a close-range hit to a player if they're within R and not already invulnerable
static ULONG atck_ck_main(ENEMY_WORK* pEm, ULONG pl, LONG R);

// checks for a melee hit against both players within H height and plays the hit vibration/sound
static ULONG Em25_atck_ck(ENEMY_WORK* pEm, LONG R, LONG H);

// breaks a random unbroken foot and spawns blood parts, or splashes blood if all feet are gone
static LONG Foot_break_set(ENEMY_WORK* pEm);

// spawns up to cnt poison-pool child enemies around the current position
static VOID Em25_Set_child(ENEMY_WORK* pEm, USHORT type, UCHAR cnt);

// applies a damage hit to the given player in direction dir
static VOID Em25_Pl_to_dmg(ULONG pl, UCHAR dir);

// applies a killing hit to the given player
static VOID Em25_Pl_to_die(ULONG pl);

// plays the next footstep sound from foot_se_tbl, or a water splash sound while submerged
static VOID Set_foot_se(ENEMY_WORK* pEm);

// tints every body part's polygon color to Rgb
static VOID Chg_modelcol(ENEMY_WORK* pEm, ULONG Rgb);

// clamps Pos_y between Water and Ground, returning which surface (if any) was hit
static LONG Ck_land(ENEMY_WORK* pEm, LONG Fe, LONG Fg, LONG Fw);

// ---- functions of EM25_S0.C ----

// fatal-damage dispatch for Type & 1 enemies: spawns a child before falling through to Em25_dm_ftl00
static VOID Em25_dm_ftl12(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// shadow-prim fade-in/out state machine driven by whether the enemy is over water
static VOID Em25_kage_move(ENEMY_WORK* pEm);

// picks the player or partner as the AI's current target
static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm);

// spark-damage effect: sprays blood from a random part while Spark_cnt is running
static VOID Em25_spark_move(ENEMY_WORK* pEm);

// sets the Be_flg gun-range bits from the current Place and height difference to the player
static VOID Set_gunrange(ENEMY_WORK* pEm);

#endif // EM25_H
