/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM21.H
 */

#ifndef EM21_H
#define EM21_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "PLAYER.H"
#include "ROOM.H"


#ifdef OVL_25
#define EM_MAIN        Em221
#define PLDAMEGE_EM    Pldamege_Em221
#else
#define EM_MAIN        Em121
#define PLDAMEGE_EM    Pldamege_Em121
#endif

#define Rnd         ((LONG (*)())Rnd)            // EM_SUB.H declares Rnd returning UCHAR; this overlay calls it unmasked, as retail does
#define Cdir_ck     ((LONG (*)())Cdir_ck)         // EM_SUB.H declares Cdir_ck returning UCHAR; this overlay calls it unmasked, as retail does
#define Gacha_ch    ((LONG (*)())Gacha_ch)        // EM_SUB.H declares Gacha_ch returning ULONG; this overlay calls it signed, as retail does
#define Sca_get_dir ((LONG (*)())Sca_get_dir)     // SCA.H declares Sca_get_dir returning USHORT; this overlay calls it unmasked, as retail does

/*
    per-frame update: ticks the damage cooldown, checks line of sight to the
    player to arm/disarm the peck hitbox, pulls the hitbox down while
    perched low, dispatches to the current routine, updates the shadow and
    lock-on state, and runs the obstacle and scale/collision checks
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

// scales the shadow down with height above ground, except while in the dedicated flight routine
static VOID Em21_kage_set(ENEMY_WORK* pEm);

/*
    sets up a freshly spawned crow: clears its overlay work area, inits the
    joint move and neck/attack-hitbox fields, computes ground height and
    shadow, special-cases the flock and perched sub-types, and registers
    the player-damage callback
 */
static VOID Em21_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// picks the idle flutter timer, then dispatches to the indoor or outdoor branch/move tables by Type
static VOID Em21_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// branch check from perched wait: switches to takeoff when the player closes in, a room flag is set, or the idle timer runs out
static VOID Em21_br_wait_i(ENEMY_WORK* pEm);

// perched wait: cycles through idle/peck/takeoff animation picks by a small randomized state machine
static VOID Em21_mv_wait_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em21_br_go_wait_i(ENEMY_WORK* pEm);

// counts down, then switches to a flight or perched-wait variant by Type
static VOID Em21_mv_go_wait_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em21_br_take_off_i(ENEMY_WORK* pEm);

// take-off launch: picks an initial climb speed/sound/feather burst by sub-state, then steers toward the player while climbing until the joint move finishes
static VOID Em21_mv_take_off_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em21_br_glide_i(ENEMY_WORK* pEm);

// glide toward the player, accelerating, then transitions to flight once the joint move finishes
static VOID Em21_mv_glide_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check during flight: switches to perch when far from the
    player, periodically rolls a random timer to switch to ascend or
    descend, runs the scale-wall avoidance check, and runs the player-dead
    or attack/retreat checks
 */
static VOID Em21_br_flight_i(ENEMY_WORK* pEm);

// flight movement: picks a flap animation/climb speed, steers toward the current destination, and loops until the timer runs out
static VOID Em21_mv_flight_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// branch check while ascending: switches to flight once past the ceiling or the timer runs out, and runs the scale-wall and attack/retreat checks
static VOID Em21_br_up_i(ENEMY_WORK* pEm);

// ascend movement: climbs toward the destination, picking up speed
static VOID Em21_mv_up_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// branch check while descending: switches to flight once past the floor or the timer runs out, and runs the scale-wall and attack/retreat checks
static VOID Em21_br_down_i(ENEMY_WORK* pEm);

// descend movement: dives toward the destination, picking up speed
static VOID Em21_mv_down_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em21_br_landing_i(ENEMY_WORK* pEm);

// landing sequence: settles toward the ground, then steps through a short touchdown animation before switching to perch
static VOID Em21_mv_landing_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// run-away check only
static VOID Em21_br_quick_turn_i(ENEMY_WORK* pEm);

// quick turn: banks toward the destination while braking, then switches to flight once realigned or the timer runs out
static VOID Em21_mv_quick_turn_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em21_br_jump_i(ENEMY_WORK* pEm);

// short hop toward the destination, then switches to perched wait once the joint move finishes
static VOID Em21_mv_jump_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em21_br_fall_i(ENEMY_WORK* pEm);

// startled fall: plays the cry/impact sounds, applies gravity, settles on landing, then switches to a crash routine
static VOID Em21_mv_fall_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// switches to flight once off the player or the peck hitbox is closed, and runs the run-away check
static VOID Em21_br_crash_f_i(ENEMY_WORK* pEm);

// forced crash-dive on the player: climbs/dives to match the player's height while closing in, then switches to peck once near or stays locked on
static VOID Em21_mv_crash_f_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// run-away check only
static VOID Em21_br_crash_i(ENEMY_WORK* pEm);

// crash landing: sets the pad-vibration pattern and crash sound, falls under gravity, settles, then switches to peck or perched wait
static VOID Em21_mv_crash_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// closes the peck hitbox and switches to flight once off the player, then runs the run-away check
static VOID Em21_br_peck_f_i(ENEMY_WORK* pEm);

// forced peck-dive on the player: closes to peck range while matching the player's height, then switches to the peck attack
static VOID Em21_mv_peck_f_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// run-away check only
static VOID Em21_br_peck_i(ENEMY_WORK* pEm);

/*
    peck attack: dives onto the player and locks them into the grab/peck
    animation (with Dual Shock vibration), applies damage over a flutter
    loop, releases either into a recoil hold or back to perched wait, and
    on release locks the player into the hit reaction
 */
static VOID Em21_mv_peck_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// root check, then dispatches to the current damage sub-handler by Routine_1
static VOID Em21_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// light knockback: plays the hit sound, spawns blood/feathers, pushes back and arcs under gravity, lands, then dies or recovers by life
static VOID Em21_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// heavy hit: scatters every body part into a randomized bounce or fall, spawns a burst of blood and feathers, then marks the crow dead
static VOID Em21_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// sets one body part to tumble with a bounce
static VOID Em21_parts_bobm_set(PARTS_W* pP_ptr, LONG B_y);

// sets one body part to tumble and fall away
static VOID Em21_parts_fall_set(PARTS_W* pP_ptr, LONG D_y);

// light fall damage: plays the hit cry, spawns blood/feathers, slows and tumbles under gravity, lands and settles
static VOID Em21_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// heavy fall damage: plays the hit cry, spawns blood/feathers, and arcs/slides to a stop on landing before settling
static VOID Em21_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no scripted death behavior
static VOID Em21_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// root check, then dispatches to the current scripted sub-state by Routine_1
static VOID Em21_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// runs the perched-wait step, then advances a scripted waiting state machine that toggles a sequencer flag until the script trigger fires
static VOID Em21_sce_wait(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// scripted dive-bombing run: launches at the player through two fixed waypoints, then returns to perched wait
static VOID Em21_sce_rush(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// scripted forced crash: launches, then decelerates into a crash landing
static VOID Em21_sce_crash(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the current post-death sub-state by Routine_1
static VOID Em21_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// post-death corpse: pulses the shadow color and sways through a crumple animation for a random duration, then settles
static VOID Em21_dead_normal(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// marks the shadow transparent on the first frame
static VOID Em21_dead_bomb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// post-death corpse: pulses the shadow color through a crumple animation, then falls under gravity and settles on landing
static VOID Em21_dead_bow(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// post-death corpse: pulses the shadow color and holds its pose for a fixed duration, then settles
static VOID Em21_dead_instant(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// recomputes position so a trailing body part's world point stays anchored while the body rotates
static VOID Em21_foot_set(ENEMY_WORK* pEm);

// sets Routine_0/Routine_1 and resets Routine_2
static VOID Em21_r0_set(ENEMY_WORK* pEm, ULONG Rno0, ULONG Rno1);

// sets Routine_1 and resets Routine_2
static VOID Em21_r1_set(ENEMY_WORK* pEm, ULONG Rno1);

// obstacle-avoidance check: turns away from an approaching scale wall while moving fast, and switches to ascend/descend after lingering in scale info too long
static VOID Em21_sca_avoid_ck(ENEMY_WORK* pEm);

// attack trigger check: forces a crash dive on a scale wall, gates the peck dive by room/approach state, and otherwise cycles perch on a random timer
static VOID Em21_attack_ck(ENEMY_WORK* pEm);

// flees to perched wait when the flee flag is set, resetting the idle/no-attack timers
static VOID Em21_run_away_ck(ENEMY_WORK* pEm);

// switches to flight when the player is dead and close enough
static VOID Em21_pl_dead_ck(ENEMY_WORK* pEm);

// clears the player lock-on once out of peck range, and restarts the post-hit invulnerability timer
static VOID Em21_lock_off_ck(ENEMY_WORK* pEm);

// sets a flag bit on every other active crow not already locked onto the player
static VOID Em21_set_flg_all(ULONG Mask);

// spawns a blood-splatter effect at a random offset from the crow's position
static VOID Em_21_blood_call(ENEMY_WORK* pEm);

// spawns a blood-splatter effect at the crow's exact position
static VOID Em_21_blood_call2(ENEMY_WORK* pEm);

// spawns Num feather particle effects at random offsets from the crow's position
static VOID Em_21_feather_call(ENEMY_WORK* pEm, LONG Num);

// sets the attack hitbox's width and depth
static VOID Em21_atd_set(ENEMY_WORK* pEm, LONG Size);

// dispatches to the current player-damage reaction by Routine_1
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// grab-and-peck reaction: holds the player through the damage animation, repeats a brief flutter loop while draining their life, then releases and resets them
static VOID Em21_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; placeholder for the branch table
static VOID Em21_dummy_br(ENEMY_WORK* pEm);

// empty; placeholder for the move table
static VOID Em21_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif    // EM21_H
