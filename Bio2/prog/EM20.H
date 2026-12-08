/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM20.H
 */

#ifndef EM20_H
#define EM20_H

#include "DEF\TYPES.H"

struct tagEM20_FREE
{
    UCHAR Area_keep;    // held room-area number for this zombie's wander target
    UCHAR Jump_flg;     // jump/lunge-attack in-progress flag
    SHORT Stress;       // stress level; past 450 forces Spin_flg
    UCHAR Spin_flg;     // requests Routine_2 = 2, then cleared
    UCHAR Fix_cnt;      // frames remaining fixed on the current destination
    UCHAR Hit_type;     // attack hit-check result: 0 no hit yet, else 1 or 2 by hit kind
    UCHAR Blood;        // number of blood effects Set_blood may still spawn
    UCHAR Em_next;      // one-shot latch used by several states
    UCHAR Kage_routine; // shadow-draw routine selector
    UCHAR Bang_ok;      // tested with Jump_flg in a damage check
    UCHAR Combo_flg;    // combo-reaction counter/flags; bit 7 blocks another combo
    SHORT Dash_turn;    // turn-rate limit while dashing
    UCHAR Kill_ok;      // no access found in EM20.C
    UCHAR Target_pl;    // 0 = target G.Player, nonzero = target the sub-player
    SHORT Yori_fx;      // "approach" target offset, x
    SHORT Yori_fz;      // "approach" target offset, z
    UCHAR No_hit;       // while nonzero Atck_hit_ck reports no hit
    UCHAR House_flg;    // set by spawn types 7 and 8; blocks the combo reaction
    UCHAR Outside;      // set by spawn type 9
    UCHAR No_atck;      // attack-cooldown counter
    UCHAR Stay;         // consecutive updates with XZ unchanged or At_em_no set (pushed by another work)
    UCHAR No_voice;     // voice/scream-cooldown counter
    UCHAR No_fire;      // fire/burn-immunity counter
};

// dog Type values
#define TYPE_DOG_WALK  0
#define TYPE_DOG_YORI  1
#define TYPE_DOG_RUN   2
#define TYPE_DOG_EAT   5
#define TYPE_DOG_HOUSE 7
#define TYPE_DOG_SLEEP ((1 << 13) | 3)

#ifdef OVL_24
#define EM_MAIN     Em220
#define PLDIE_EM    Pldie_Em220
#else
#define EM_MAIN     Em120
#define PLDIE_EM    Pldie_Em120
#endif

#ifdef LOCALE_JA_JP
#define EM20_BITE_DAMAGE  12    // life taken by the bite; a target with no more life than this counts as nearly dead
#else
#define EM20_BITE_DAMAGE  20    // life taken by the bite; a target with no more life than this counts as nearly dead
#endif

/*
    per-frame update, skipped while STOP_ENEMY_MOVE is set: counts down
    Damage_cnt and No_fire, runs the Routine_0 handler and the collision
    checks, and counts in Stay the consecutive updates in which the dog
    has not moved in XZ or has At_em_no set
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up a freshly spawned dog: clears 12 words of work area from Free[1]
    (the last past Free[]), rolls Life from the difficulty tables, sets
    shadow, Atd box and neck data (the At_w width goes to Atd[1], not
    Atd[0]), picks the starting move and motion by Type, and registers the
    player-death handler. type 7's own motion is overwritten by type 8's
 */
static VOID Em20_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 movement handler, then plays enemy sound 8 when the
    current animation frame has bit 0x40000
 */
static VOID Em20_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    random wander: walks straight until scenery contact, picks a random
    room area (1 time in 32 standing for 90 frames first) and heads for it
    until out of contact. returns Root_ck's result on frames that call it,
    else 0
 */
static ULONG Em20_rndwalk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wanders; on the player's floor, starts the approach (move 1) when the
    player is within 4000, Root_ck returned 1 or ROOM_EF_ALERT is set, else
    runs (move 2) on Room_player_flg bit 0
 */
static VOID Em20_Move_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    approach: walks toward the target plus a random offset. within 3000 it
    attacks when facing the target from over 600. a counter built up by
    nearness and Room_player_flg bit 2 starts a run, as do Room_player_flg
    bit 0 and ROOM_EF_ALERT
 */
static VOID Em20_Move_yori(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 run step, poses the joints and neck, then checks the
    floor and ROOM_EF_COMBAT
 */
static VOID Em20_Move_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run start: sets the run motion and turn step (random if another active
    enemy with id 0x20 exists) and goes to the chase step, or to the
    area-running step when Outside is set
 */
static VOID Em20_Mv_run00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    chase: runs at the target (holding its heading while Fix_cnt counts
    down). acts on Atck_range_ck: adds Stress on a negative result, escapes
    on -2, attacks on 1. a result of -4 or Stress over 450 starts the
    skid turn. with Fix_cnt running, the target pointer read for the
    Stress reset is uninitialised
 */
static VOID Em20_Mv_run10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    skid turn: turns toward the target while still moving along the old
    heading, slowing to 10 and then speeding back up. returns to the chase
    step once turned half a circle or aligned
 */
static VOID Em20_Mv_run20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs between random room areas, veering for 30 frames when stuck, and
    attacks when No_atck is 0 and Atck_range_ck is nonzero (negative codes
    included) or the target is straight ahead. that straight-ahead test
    passes the target's Pos_y as its z
 */
static VOID Em20_Mv_run30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 attack step, aims the neck and calls
    Set_blood(pEm, 4, 0)
 */
static VOID Em20_Move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap-attack wind-up: after 8 frames launches and raises ROOM_EF_ALERT.
    its 0x20 turn for motions 12 and 13 never happens, since Jump_set has
    already changed Move_no
 */
static VOID Em20_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets the jump speeds, an 8-frame timer, motion 20 and the hit-zone
    bits, and clears Hit_type and Blood
 */
static VOID Jump_set(ENEMY_WORK* pEm, LONG spd_x, LONG spd_y);

/*
    attack leap: vibrates the pad on a hit. once it stops rising, starts
    the critical bite if Hit_type is 2, else switches to the landing step
 */
static VOID Em20_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    one leap frame with gravity and hit test. returns 1 when
    Atck_hit_ck reports hit type 1, -1 once no longer rising without it,
    else 0
 */
static LONG Em20_Mv_jump10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack landing: runs the landing step, then returns to running and
    clears Fix_cnt and Hit_type
 */
static VOID Em20_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    shared landing: falls to the ground (sound 10), then slides while
    slowing toward speed 240. returns 1 when the landing motion ends, else 0
 */
static LONG Em20_Mv_jump20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    rebound after a hit: falls with its motion turned half a circle while
    rotating up to half a circle, then returns to running with a random
    Fix_cnt
 */
static VOID Em20_Mv_atck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 sleep step
 */
static VOID Em20_Move_sleep(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    asleep: wakes when L_pl is within 3500 (5000 while the target's
    Routine_0/1 word is 0x201). on Room_player_flg bit 0 or ROOM_EF_ALERT,
    the first dog wakes at once and sets ROOM_EF_LATCH_B; later ones wake
    after a random delay
 */
static VOID Em20_Mv_sleep00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    counts down Timer0, then starts waking
 */
static VOID Em20_Mv_sleep10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    when the wake motion ends, sets EM_BE_HIT_PART1, clears Type bit 13 and
    goes to the last sleep step
 */
static VOID Em20_Mv_sleep20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays motion 0 for a random time, then starts the approach (move 1)
 */
static VOID Em20_Mv_sleep30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    threat display: plays motion 3 then 4 (with sound 4), then starts
    running
 */
static VOID Em20_Move_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    backs away while turning toward the target for 15 motion frames, then
    starts running when the motion ends
 */
static VOID Em20_Move_back(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the first critical-bite stage while Routine_2 is 0, else the second
 */
static VOID Em20_Move_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    critical bite on the main player: first puts the player in routine 6
    with a vibration sequence, then keeps both posed, marking parts at
    motion frames 0x62 and 0x66, until the motion ends. once Timer2 runs
    out (at once if the player's Id is odd) it also sets the death and game
    over flags and ROOM_EF_COMBAT and lets the dog fall
 */
static VOID Em20_Mv_critical00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    after the bite: plays motion 24, then motion 25 twice, and starts eating
 */
static VOID Em20_Mv_critical10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    escape: adds 300 Stress and runs toward a random area for a random
    time, then returns to running
 */
static VOID Em20_Move_escape(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    used while the player is on another floor (Ck_Floor): stands for 60
    frames, then wanders
 */
static VOID Em20_Move_floorout(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wanders (the starting move of type 4); on the player's floor, runs when
    within 4000 or on ROOM_EF_ALERT or Room_player_flg bit 0
 */
static VOID Em20_Move_walk2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    used once ROOM_EF_COMBAT is set: walks to the player, or to an active
    sub player whose Life is 0, and stops when close and facing or when
    At_em_no is set
 */
static VOID Em20_Move_died(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the eating step while Routine_2 is 0, else the last sleep step
 */
static VOID Em20_Move_eat(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    eats (motion 14) until the player is close or Room_player_flg bit 0
    disturbs it (after a random delay once ROOM_EF_LATCH_B is set); frame
    bits trigger blood effects. does not react while the player's life is
    negative
 */
static VOID Em20_mv_eat00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    house move: runs the motion step while Routine_2 is 0, else the
    running step; then aims the neck
 */
static VOID Em20_Move_house(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays 1-4 random picks of motion 11 or 26, moving only during 11, then
    starts the running step
 */
static VOID Em20_mv_house00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs in a tight turn for a random time, until the heading is within
    0x780-0x880. then either (7 in 16) starts the body-slam leap or runs
    straight until scenery contact and returns to the motion step
 */
static VOID Em20_mv_house10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 rush step, then aims the neck
 */
static VOID Em20_Move_rush(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap wind-up for rush and body slam: waits with Damage_cnt bit 7 set
    while Routine_3 is 0; from Routine_3 1 it sets the jump and launches
    after 8 frames
 */
static VOID Em20_Mv_rush00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap with hits disabled (also used by jump-in): switches to the landing
    step once it stops rising
 */
static VOID Em20_Mv_rush10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    rush landing: then starts running, clearing Damage_cnt bit 7, Fix_cnt
    and No_hit
 */
static VOID Em20_Mv_rush20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 body-slam step, then aims the neck
 */
static VOID Em20_Move_bodyatck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    body-slam leap with hits disabled: lands once it stops rising; on
    scenery contact reverses and halves its speed, sets Sce_free0 to 1 and
    goes to the rebound step
 */
static VOID Em20_Mv_bodyatck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    body-slam landing: then goes to the running step of the house move and
    clears Damage_cnt bit 7
 */
static VOID Em20_Mv_bodyatck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    body-slam rebound: falls to the ground while turning up to a quarter
    circle; when the motion ends, goes to the running step of the house move
 */
static VOID Em20_Mv_bodyatck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 jump-in step
 */
static VOID Em20_Move_jumpin(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jump-in wind-up: sets the jump with scenery collision off, clears
    Outside and launches after 8 frames
 */
static VOID Em20_Mv_jumpin00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jump-in landing: re-enables scenery collision (the height test compares
    Pos_y with itself plus a negative offset, so it passes at once). when
    the landing ends, takes the player's floor number and starts running,
    clearing Damage_cnt bit 7, Fix_cnt and No_hit
 */
static VOID Em20_Mv_jumpin20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the combo handler while Combo_flg bit 7 is set, else the handler
    for damage type Routine_1
 */
static VOID Em20_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 normal-hit step
 */
static VOID Em20_Dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit start: picks the knockback direction from the player's heading plus
    a random offset. with Combo_flg set outside the house state, continues
    as a combo; else knocks back in the air or on the ground, with the hit
    motion and blood. plays sound 1 only in the damage routine
 */
static VOID Em20_Dmg_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockback fall: on landing plays sound 11 and goes to the recovery
    step, or at random (2 in 16, if alive and not in a combo or house
    state) sound 10 and the quick recovery
 */
static VOID Em20_Dmg_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    recovery: while Em_next is 0 slides while slowing to 0 (the hit start
    clears it; a knockback landing, or a further hit that goes straight to
    the combo recovery, sets it). plays the recovery motions, then ends the
    reaction: back to the house move, a threat display if facing the
    target, else backing away
 */
static VOID Em20_Dmg_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    quick recovery: plays motion 22 from frame 15, then restores the
    full-height box and starts running
 */
static VOID Em20_Dmg_nml30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    once: re-rolls Life from the standard tables (ignoring
    SYS_ALT_DATA_SET), clears the hit-zone bits and sets Damage_cnt bit 7
 */
static VOID Em20_Dmg_nml40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 combo step, then makes three Set_blood calls on
    random parts
 */
static VOID Em20_Dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    a further hit during a reaction: adds blood (more for damage types 15
    and 18; otherwise with sound 1), then continues in the air or on the
    ground after the first hit, or goes to the combo recovery
 */
static VOID Em20_Dmg_combo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    airborne combo step: on the first frame moves one randomized step and
    turns a little, then runs the knockback fall
 */
static VOID Em20_Dmg_combo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ground combo step: slides (turning a little at first); when the motion
    ends, goes to the combo recovery
 */
static VOID Em20_Dmg_combo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    combo recovery: once per hit, except damage type 12, nudges and turns
    the dog; then runs the normal recovery, clearing Combo_flg bit 6 from
    Routine_3 2 on
 */
static VOID Em20_Dmg_combo30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Blood to 2 - Damage_no / 3 and spawns effects (the loop also sees
    Set_blood lower Blood), then switches to the normal hit
 */
static VOID Em20_Dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em20_Dmg_gnml with 4 - Damage_no / 3, and sets Damage_cnt bit 7
 */
static VOID Em20_Dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid hit: recolors a random part, spawns the blood_id_tbl[9] effect
    there, then switches to the normal hit
 */
static VOID Em20_Dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric hit: runs the hit start once, then the normal-hit steps every
    frame, adding two spark effects every third frame
 */
static VOID Em20_Dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 step of the second normal-hit table
 */
static VOID Em20_Dmg_nml2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    if EM_BE_HIT_PART1 or EM_BE_HIT_PART2 is set and the dog is not jumping, pops it into
    the air; then runs the normal hit start
 */
static VOID Em20_Dmg_nml2_00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets the Atd[0] box height: Type 0 a 500-high box with hit-zone bit 26
    only (bits 27, 28 cleared), else a 1000-high box setting bits 26 and 27
 */
static VOID Set_dmghit(ENEMY_WORK* pEm, ULONG Type);

/*
    runs the death handler for damage type Routine_1
 */
static VOID Em20_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal death: uses die_nml_init (by Routine_1) while Routine_2 is 0,
    else die_nml_tbl (by Routine_2)
 */
static VOID Em20_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death start: sets the kill flag and runs the hit start with Combo_flg
    cleared, plays sound 7 unless No_voice, and stops the dog if the combo
    count was 2
 */
static VOID Em20_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death finish: while Em_next is 0 (no fall landing) slides while slowing
    to 0. when the current motion ends plays motion 18, and when that ends
    enters the dead routine
 */
static VOID Em20_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    head-burst death: runs the Routine_2 step and calls Set_blood on parts
    3 and 2
 */
static VOID Em20_Die_bang(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    bursts the head only for a jumping dog with Bang_ok, Damage_no below 3,
    and a 3 in 4 roll; if its target is the main player, that player also
    takes the damage reaction. otherwise dies normally
 */
static VOID Em20_Die_bang00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    disables neck tracking and sets the break-apart flags, motion
    parameters and color on 7 parts from bang_parts_no
 */
static VOID Set_head_bomb(ENEMY_WORK* pEm);

/*
    head-burst fall: falls (stopping forward motion within 1400 of the
    player) until landed, then finishes with motion 18 and enters the dead
    routine
 */
static VOID Em20_Die_bang10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    gory death: runs the Routine_2 step from die_gnml_tbl and calls
    Set_blood on parts 3 and 2
 */
static VOID Em20_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage type 9 with Damage_no 3 or more dies normally. otherwise dies
    without the death cry and bursts the head parts; type 9 also tries one
    effect on a random part not already broken off
 */
static VOID Em20_Die_gnml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire death: dies normally; if Damage_no is below 3 or the damage type is
    16, adds 6 effects and recolors 17 parts dark
 */
static VOID Em20_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid death: dies normally; if Damage_no is below 3, recolors 17 parts
    and adds two effects
 */
static VOID Em20_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric death: runs the Routine_2 step, adding two spark effects every
    other frame
 */
static VOID Em20_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric death start: dies normally, recolors 17 parts and spawns spark
    effects
 */
static VOID Em20_Die_spark00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em20_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dead routine: sets EM_BE_DYING once, then updates the blood pool
 */
static VOID Em20_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    recolors the shadow, then grows it by 8 per frame for 90 frames
 */
static VOID Em20_Blood_move(ENEMY_WORK* pEm);

/*
    player death by this enemy (pEm is the player): starts the death motion
    with neck tracking off, then positions the player from the motion
    (facing reversed for that step, Pos_y on the ground) until it ends
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs Rot_neck_em on parts 2 and 3, leaving Neck_no 2
 */
static VOID Dog_rot_neck(ENEMY_WORK* pEm);

/*
    raises Spd_x by g up to limit; does nothing at or above limit
 */
static VOID Rate_speed_up(ENEMY_WORK* pEm, LONG g, LONG limit);

/*
    lowers Spd_x by g down to limit; does nothing at or below limit
 */
static VOID Rate_speed_down(ENEMY_WORK* pEm, LONG g, LONG limit);

/*
    picks the run motion by the sign of the turn step d_tmp; on a change,
    sets Hokan_flg to 15 if it was below 7
 */
static VOID Set_run_motion(ENEMY_WORK* pEm, SHORT d_tmp);

/*
    returns -2 for a dead target; for a target within 4000 on the same
    floor: -1 if not facing it, -4 if its Damage_cnt bit 7 is set, -2 if its
    Life is EM20_BITE_DAMAGE or less, Cdir_ck passes and Stress is below 600, else 1.
    returns 0 otherwise
 */
static LONG Atck_range_ck(ENEMY_WORK* pEm);

/*
    bite test against the player (pl 0) or sub player. a hit needs no hit
    recorded yet, the target's Damage_cnt bit 7 clear, part 4 close enough
    in XZ (1000, or 700 at target Life EM20_BITE_DAMAGE or less), the dog
    less than 1800 above its ground and the same floor; it clears Stress and
    takes EM20_BITE_DAMAGE life.
    a kill with Cdir_ck failing, Target_pl 0 (tested instead of pl) and
    target Id not 15 sets Hit_type 2 (the critical bite); else sets
    Hit_type 1, Routine_2 3 (the rebound step) and the target's damage or
    death routine. returns Hit_type
 */
static ULONG hit_ck_main(ENEMY_WORK* pEm, LONG pl);

/*
    unless No_hit, runs the bite test on the player and, if it has no hit,
    on an active sub player; returns Hit_type or 0
 */
static ULONG Atck_hit_ck(ENEMY_WORK* pEm);

/*
    if Blood is nonzero, spawns one blood_id_tbl[type] effect on a part of
    this dog (of the main player for type 4) and lowers Blood by 1. the
    direction is the facing plus (Rnd() & (Dir * 2 - 1)) - Dir; with Dir 0
    the mask is all ones, so the whole Rnd() value is added
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    puts the player (pl 0) or sub player into the damage routine with
    Routine_1 dir + 2, and sets Damage_cnt bit 7
 */
static VOID Em20_Pl_to_dmg(ULONG pl, UCHAR dir);

/*
    puts the player (pl 0) or sub player into the death routine
 */
static VOID Em20_Pl_to_die(ULONG pl);

/*
    when the player is on another floor, switches to the floor-out move and
    clears ROOM_EF_ALERT
 */
static VOID Ck_Floor(ENEMY_WORK* pEm);

/*
    switches to move 11 (Em20_Move_died) when ROOM_EF_COMBAT is set
 */
static VOID Ck_Died(ENEMY_WORK* pEm);

/*
    returns the target and records it in Target_pl: the player, or an active
    sub player when L_spl's top two bits are 1, or are 2 with the sub player
    nearer than the player and its Life above 20
 */
static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm);

#endif    // EM20_H
