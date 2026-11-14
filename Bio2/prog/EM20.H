/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM20.H
 */

#ifndef EM20_H
#define EM20_H

#include "DEF\TYPES.H"

#ifdef OVL_24
#define EM_MAIN     Em220
#define PLDIE_EM    Pldie_Em220
#else
#define EM_MAIN     Em120
#define PLDIE_EM    Pldie_Em120
#endif

#include "DEF\KR_PROTO.H"

extern VOID Pad_vib_set0(LONG Time, LONG Attr);                               // PAD.H; starts a fixed-strength Dual Shock vibration
extern VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr);                   // PAD.H; starts a variable-strength Dual Shock vibration
extern VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr); // PAD.H; starts a Dual Shock vibration that fades between two strengths

extern VOID Em_dead_flg_on(ENEMY_WORK* pEm);               // EM_SUB.H; marks the enemy's kill flag in Enemy_flg
extern VOID Em_seq_sound(ENEMY_WORK* pEm);                 // EM_SUB.H; plays the sound effect encoded in the current animation frame
extern ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);    // JOINT.H; advances the motion sequencer one frame
extern VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Sc_id);       // OBA.H; collision against the room's SCA (static collision) data

/*
    per-frame update: ticks the damage and no-fire cooldowns, dispatches to
    the current routine, runs the obstacle and scale/collision checks, and
    tracks how long the dog has stayed in one place
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up a freshly spawned dog: clears its overlay work area, rolls life
    from a difficulty table, inits attack-hitbox and shadow fields,
    special-cases several sub-types for starting pose/flags, and registers
    the player-damage/death callback
 */
static VOID Em20_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the current movement sub-state via em20_move_tbl, then plays a bark sound on a sequence flag
static VOID Em20_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    random-wander state machine: picks a destination, waits out a timer,
    walks there, and loops; advances the joint move, aims the neck, and
    occasionally spawns a blood timer
 */
static ULONG Em20_rndwalk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// advances the random wander, then switches to chase or alert once the player is close, visible, or the room state calls for it
static VOID Em20_Move_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    chase-and-circle: tracks the player with an offset destination, steers
    toward it, builds up or resets an idle timer by distance and room
    flags, and switches to run or lie-in-wait once the timer or turn angle
    crosses a threshold; also aims the neck, checks the floor and death
    state, and occasionally spawns blood
 */
static VOID Em20_Move_yori(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the run sub-state table, aims the neck, and checks the floor and death state
static VOID Em20_Move_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// run start: resets the hit/jump/house flags and dash-turn angle (randomized near another enemy), jumping straight to circling when outside
static VOID Em20_Mv_run00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    closes on the target at run speed, steering toward it unless fixed in
    place; checks the attack range, raising stress or picking a new
    approach angle, switching routines, or stopping once an attack opens
    up
 */
static VOID Em20_Mv_run10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// leap-in approach: ramps speed up then down toward the target, steers by direction delta, and returns to run once off course or no longer turning
static VOID Em20_Mv_run20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    circling at range: alternates between a tracked destination and an
    idle heading, periodically re-picks the circling area, and switches
    to attack once in range and facing the target
 */
static VOID Em20_Mv_run30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the attack sub-state table, aims the neck, and spawns blood at the head
static VOID Em20_Move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// leap-attack takeoff: sets the jump speed and turn for a double bite, then launches at the countdown, flagging the hitbox open
static VOID Em20_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// sets a jump's horizontal/vertical speed, countdown timer, and animation, and clears the overlay work area's hit-type/blood fields
static VOID Jump_set(ENEMY_WORK* pEm, LONG spd_x, LONG spd_y);

// leap/bite in flight: on landing sets the damage vibration pattern, or on a miss returns to retreat and raises stress
static VOID Em20_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    common jump-arc stepper used by the bite/leap attacks: applies
    gravity, checks for a hit while still rising, and advances the joint
    move while airborne; returns whether the leap hit, missed, or is
    still in progress
 */
static LONG Em20_Mv_jump10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// second leap-attack landing: returns to chase and clears the fix/hit-type state once the jump finishes
static VOID Em20_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    common landing stepper: applies gravity until the dog reaches the
    ground (playing the landing sound and clearing the jump flag), then
    decelerates and runs the joint move until it finishes
 */
static LONG Em20_Mv_jump20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    third attack jump: launches, applies gravity until landing, continues
    the joint move, then returns to chase with a random retry delay once
    it finishes; eases the turn rate back toward zero throughout
 */
static VOID Em20_Mv_atck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the sleep sub-state table
static VOID Em20_Move_sleep(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// sleep-wake check: switches to waking once the player is close or the room/enemy flags call for it, otherwise arms a random wait timer
static VOID Em20_Mv_sleep00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// waits out the sleep timer, then switches to waking up
static VOID Em20_Mv_sleep10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// plays the wake-up animation, then marks the dog dead-flagged and clears its sub-type bit once it finishes
static VOID Em20_Mv_sleep20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// alert/bark loop: barks for a random duration, then returns to random wander; aims the neck throughout
static VOID Em20_Mv_sleep30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    startled bark: barks, advances through a short animation sequence
    (barking again partway through), then switches to the died routine;
    aims the neck and spawns blood
 */
static VOID Em20_Move_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// retreat: accelerates away from the target (decelerating near the end), then switches to the died routine once the animation finishes
static VOID Em20_Move_back(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the critical-bite start or hold sub-state depending on whether it has begun
static VOID Em20_Move_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    critical bite start/hold: on the first frame, locks the player into
    the bite animation with a Dual Shock vibration pattern, and sets up
    shared timers; afterward tracks the player's position and advances
    the bite, applying blood effects at specific frames, until the timer
    or the player's invulnerability expires and it transitions to the
    knockdown jump
 */
static VOID Em20_Mv_critical00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// knockdown jump following a critical bite: advances the jump, then on landing switches to recovery once its timer runs out
static VOID Em20_Mv_critical10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// flees to a random area, then switches to alert and clears the fix counter once the retreat timer runs out; also raises stress
static VOID Em20_Move_escape(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// brief pause after falling off the floor: waits out a timer, then returns to random wander
static VOID Em20_Move_floorout(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// advances the random wander (used after escaping), then switches to alert once the player is close, visible, or the room state calls for it
static VOID Em20_Move_walk2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    chase-and-wait loop used once the dog or its linked enemy has died:
    picks a target (the player, unless a dead linked enemy exists), moves
    toward it, and switches to the idle-wait sub-state once close or hit
 */
static VOID Em20_Move_died(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the eating start or the shared sleep-timeout step depending on whether it has begun
static VOID Em20_Move_eat(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    eating loop: starts a random eating animation, then waits for the
    player to approach or a room flag to trigger (or counts down a
    timer) before switching to wake up; plays a bite sound and spawns
    blood on certain animation flags
 */
static VOID Em20_mv_eat00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the kennel-entry or circling sub-state depending on whether it has begun
static VOID Em20_Move_house(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// enters the kennel: plays a random entry animation, repicking it until the countdown expires, then switches to circling
static VOID Em20_mv_house00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    kennel-area circling: runs for a timed duration, then circles toward
    a target heading, switching to the pounce routine on a chance or
    back to holding once aligned, then exits once scale info clears
 */
static VOID Em20_mv_house10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the rush sub-state table, then aims the neck
static VOID Em20_Move_rush(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// rush start: clears the hit/house flags and raises the grab flag, sets the leap jump/turn, and launches once the countdown finishes
static VOID Em20_Mv_rush00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// rush leap in flight: on a missed hit, returns to retreat; otherwise advances the common jump stepper
static VOID Em20_Mv_rush10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// rush landing: returns to chase and clears the hit/fix state once the landing stepper finishes
static VOID Em20_Mv_rush20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the body-slam sub-state table, then aims the neck
static VOID Em20_Move_bodyatck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// body-slam leap in flight: on a missed hit, switches to retreat; on a scale-info hit, switches to knockback with reversed speed
static VOID Em20_Mv_bodyatck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// body-slam landing: returns to wake up and clears the damage cooldown once the landing stepper finishes
static VOID Em20_Mv_bodyatck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    body-slam knockback: launches and falls until grounded, holding
    speed briefly then stopping it; once grounded advances the joint
    move, returning to wake up when it finishes; eases the turn rate
    toward zero throughout
 */
static VOID Em20_Mv_bodyatck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the jump-in sub-state table
static VOID Em20_Move_jumpin(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// jump-in takeoff: on the first frame sets the leap jump/turn and raises the grab/no-outside flags, then launches at the countdown
static VOID Em20_Mv_jumpin00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jump-in landing: clears the grab flag once descending past the leap
    offset, then returns to chase, clearing the hit/fix state and
    syncing the dog's floor to the player's, once the landing stepper
    finishes
 */
static VOID Em20_Mv_jumpin20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the per-damage-type table, or to the combo-hit handler while a combo is in progress
static VOID Em20_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the normal-hit sub-state table
static VOID Em20_Dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal-hit start: computes the knockback direction from the facing
    delta plus a random offset, clears the house/sub-type flags, and
    switches to a jump or ground knockback depending on whether the dog
    was airborne; plays the hit sound, sets the hit motion and timers,
    and spawns blood
 */
static VOID Em20_Dmg_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockback in flight: applies gravity, and on landing clears the
    jump flag, applies the hit knockback, and plays a yelp or bark
    before switching to the recovery sub-state
 */
static VOID Em20_Dmg_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockback recovery: decelerates (unless already in the next combo
    hit) and advances the recovery animation, then resets the combo
    flag, arms a short recovery timer, or clears the hit and routes to
    the player-damage, idle, or chase routine by target distance
 */
static VOID Em20_Dmg_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// combo-hit recovery: plays the recovery animation, then clears the hit/combo flags and switches to chase once it finishes
static VOID Em20_Dmg_nml30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// airborne-hit recovery: rerolls life on the first frame and clears the sub-type/cooldown flags
static VOID Em20_Dmg_nml40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the combo-hit sub-state table, then spawns blood at several random points
static VOID Em20_Dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    combo-hit start: adds blood for a mid-combo hit (occasionally extra,
    with an effect), or plays the hit sound for the first hit; continues
    the jump/ground knockback or switches to the recovery wait depending
    on the combo count, arming the next combo hit
 */
static VOID Em20_Dmg_combo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// combo knockback takeoff: on the first frame applies a randomized horizontal kick and turn, then continues the ground-knockback handler
static VOID Em20_Dmg_combo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// combo knockback recovery: decelerates and randomizes the turn on the first frame, then resets the combo state and routes to the next hit once the animation finishes
static VOID Em20_Dmg_combo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// combo recovery wait: nudges speed and turn once per hit, then continues the normal-hit recovery handler, clearing a combo flag bit once advanced far enough
static VOID Em20_Dmg_combo30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// gory-hit handler: spawns blood scaled by remaining damage stage, then falls through to the normal-hit handler
static VOID Em20_Dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fire-hit handler: spawns blood scaled by remaining damage stage, darkens every part, raises the cooldown flag, then falls through to the normal-hit handler
static VOID Em20_Dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// acid-hit handler: darkens a random part and spawns an acid blood effect there, then falls through to the normal-hit handler
static VOID Em20_Dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// electric-hit handler: on the first frame runs the normal-hit start and arms a spark-effect timer; otherwise dispatches through the normal-hit table and spawns a periodic spark effect
static VOID Em20_Dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the airborne normal-hit sub-state table
static VOID Em20_Dmg_nml2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// airborne normal-hit start: adds an upward/forward kick when airborne and not already jumping, then runs the normal-hit start
static VOID Em20_Dmg_nml2_00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// sets the attack hitbox's vertical offset and height, smaller for a light hit and larger for a heavy one, and sets the matching knockback flag
static VOID Set_dmghit(ENEMY_WORK* pEm, ULONG Type);

// dispatches to the per-damage-type death table
static VOID Em20_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the death-start or death-recovery table depending on whether it has begun
static VOID Em20_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// death start: marks the dog dead, resets the combo flag, runs the normal-hit start, plays the death cry unless silenced, and zeroes speed for one combo case
static VOID Em20_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// death-fall recovery: decelerates and advances the recovery animation, then arms the recovery timer or marks the death finished once it ends
static VOID Em20_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// exploding-head death: dispatches to the head-bomb sub-state table, then spawns blood
static VOID Em20_Die_bang(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    exploding-head start: on a chance (only while airborne and below max
    damage), triggers the head-bomb effect and damages the player if not
    its target; otherwise falls back to the normal death; sets blood and
    the hit motion either way
 */
static VOID Em20_Die_bang00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// spawns the head-bomb gore effect on each listed body part
static VOID Set_head_bomb(ENEMY_WORK* pEm);

// exploding-head knockback: applies gravity while airborne until landing, then advances the joint move, routing to the recovery timer or finishing the death once it ends
static VOID Em20_Die_bang10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// gory death: dispatches to the gory-death sub-state table, then spawns blood
static VOID Em20_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    gory-death start: falls back to the normal death once near max
    damage; otherwise silences the death cry, runs the normal death,
    triggers the head-bomb effect, and for one sub-type adds extra blood
    to an undamaged part
 */
static VOID Em20_Die_gnml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// fire death: runs the normal death, then below max damage (or for one sub-type) spawns a burst of blood and darkens every part
static VOID Em20_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// acid death: runs the normal death, then below max damage darkens every part and spawns two acid blood effects
static VOID Em20_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// electric death: dispatches to the spark-death sub-state table, then spawns a periodic spark effect
static VOID Em20_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// electric-death start: runs the normal death, recolors every part, and spawns the spark/finish blood effects
static VOID Em20_Die_spark00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no scripted behavior
static VOID Em20_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// post-death corpse state: marks the enemy dead on the first frame, then advances the shadow-growth animation
static VOID Em20_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// grows the shadow prim colors on death, then expands the shadow over a fixed duration before settling
static VOID Em20_Blood_move(ENEMY_WORK* pEm);

/*
    player-death reaction: on the first frame sets the lying-dead motion
    and the neck-tracking flag; then holds the player's position offset
    by a fixed angle until the joint move finishes, advancing to the
    hold state
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// aims the dog's neck twice (two neck slots) toward its current heading
static VOID Dog_rot_neck(ENEMY_WORK* pEm);

// ramps speed toward a limit by a fixed rate, clamping at the limit
static VOID Rate_speed_up(ENEMY_WORK* pEm, LONG g, LONG limit);

// decays speed toward a limit by a fixed rate, clamping at the limit
static VOID Rate_speed_down(ENEMY_WORK* pEm, LONG g, LONG limit);

// picks the run/turn/idle animation by turn direction, and raises the motion-blend priority on a change
static VOID Set_run_motion(ENEMY_WORK* pEm, SHORT d_tmp);

/*
    attack-range check: returns a negative code for a dead target,
    too-close stress, or a stun window; 1 when in range and facing, -1
    when in range but not facing, or 0 when out of range
 */
static LONG Atck_range_ck(ENEMY_WORK* pEm);

/*
    melee hit check for one target: applies damage (lesser at low target
    life) when the dog is close, grounded, and the target isn't already
    hit, and on a knockdown that isn't deflected sets up the grapple
    hold; otherwise switches to retreat and applies the player-damage or
    player-death reaction
 */
static ULONG hit_ck_main(ENEMY_WORK* pEm, LONG pl);

// runs the melee hit check against the player, then against a linked enemy if one exists, returning whichever hit-type resulted
static ULONG Atck_hit_ck(ENEMY_WORK* pEm);

// spawns a blood/gore particle effect on a body part, picked from the blood-effect table by type, and decrements the remaining blood count
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

// sets the player into the damage reaction for the given direction
static VOID Em20_Pl_to_dmg(ULONG pl, UCHAR dir);

// sets the player into the death reaction
static VOID Em20_Pl_to_die(ULONG pl);

// switches to the floor-fall routine when the dog's floor no longer matches the player's
static VOID Ck_Floor(ENEMY_WORK* pEm);

// switches to the died routine when the room's died flag is set
static VOID Ck_Died(ENEMY_WORK* pEm);

// picks the current target: the player by default, or a linked enemy when scale info marks it as the target or the closer one
static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm);

#endif    // EM20_H
