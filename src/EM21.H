/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM21.H
 */

#ifndef EM21_H
#define EM21_H

#include "TYPES.H"

#include "EM\EM_BE.H"
#include "EM_SUB.H"
#include "JOINT.H"

#ifdef OVL_25
#define EM_MAIN        Em221
#define PLDAMEGE_EM    Pldamege_Em221
#else
#define EM_MAIN        Em121
#define PLDAMEGE_EM    Pldamege_Em121
#endif

#define EM21_FLG_TIMED_WAKE     0x0001  // EM21F.Flg: set once airborne (take-off, glide, scripted start); Em21_br_wait_i then also wakes on Timer0
#define EM21_FLG_SIGHT_CLEAR    0x0002  // line to the player is unobstructed (EM_MAIN); needed to start or keep a dive
#define EM21_FLG_GRABBED_PLAYER 0x0004  // holds the attack lock (ROOM_EF_00); makes Em21_mv_peck_i grab and damage the player
#define EM21_FLG_NOTIFIED       0x0008  // set on the other crows when one grabs the player; with SIGHT_CLEAR, Em21_attack_ck starts a peck dive
#define EM21_FLG_FLEE           0x0010  // set on the other crows when a peck ends; Em21_run_away_ck sends the crow back to flight
#define EM21_FLG_SCE_MUTE       0x0020  // no idle caw in Em21_mv_wait_i while Em21_sce_wait has Routine_3 at RNO_INIT or EM21_SCE_WAIT_MUTED
#define EM21_FLG_GROUP_HOLD     0x0040  // set on the other crows when one grabs the player; no wandering in Em21_Move while the player lives
#define EM21_FLG_PLAYER_KILLED  0x0080  // set on the other crows when a peck kills the player; Em21_lock_off_ck starts Pl_dead_cnt

#define TYPE_CROW_GLIDE   (1 << 6)  // Type: starts with SC_AT and damage held, leaves its perch gliding; cleared by the glide
#define TYPE_CROW_OUTDOOR (1 << 7)  // Type: Em21_Move uses the outdoor tables

#define EM21_R1_WAIT           0   // ENEMY_WORK.Routine_1 of EM_R0_MOVE (Em21_indoor_br/mv index): perched wait
#define EM21_R1_GO_WAIT        1   // wait before leaving the perch
#define EM21_R1_TAKE_OFF       2   // take-off
#define EM21_R1_GLIDE          3   // glide off the perch
#define EM21_R1_FLIGHT         4   // level flight
#define EM21_R1_UP             5   // climb
#define EM21_R1_DOWN           6   // descend
#define EM21_R1_LANDING        7   // landing
#define EM21_R1_QUICK_TURN     8   // quick turn
#define EM21_R1_JUMP           9   // turn on the ground
#define EM21_R1_FALL           10  // fall
#define EM21_R1_CRASH_DIVE     11  // crash dive
#define EM21_R1_CRASH          12  // crash into the player
#define EM21_R1_PECK_DIVE      13  // peck dive
#define EM21_R1_PECK           14  // peck attack

#define EM21_DEAD_NORMAL       0   // Routine_1 of EM_R0_DEAD: Em21_dead_normal
#define EM21_DEAD_BOMB         1   // Em21_dead_bomb
#define EM21_DEAD_BOW          2   // Em21_dead_bow
#define EM21_DEAD_INSTANT      3   // Em21_dead_instant

#define EM21_WAIT_MOT0         1   // Routine_2 of Em21_mv_wait_i: play motion 0
#define EM21_WAIT_MOT1         2   // play motion 1
#define EM21_WAIT_MOT1_REV     3   // play motion 1, then backwards
#define EM21_WAIT_MOT1_HOLD    4   // play motion 1, hold, then backwards
#define EM21_WAIT_MOT2         5   // play motion 2
#define EM21_WAIT_HOP          6   // start the hop with motion 10
#define EM21_WAIT_PAUSE        7   // count down, then pick the next idle
#define EM21_WAIT_PLAY         8   // motion playing
#define EM21_WAIT_PLAY_REV     9   // motion playing backwards
#define EM21_WAIT_PLAY_CAW     10  // motion 0 playing, may caw
#define EM21_WAIT_PLAY_HOLD    11  // motion 1 playing before the hold
#define EM21_WAIT_HOLD_REV     12  // hold, then backwards
#define EM21_WAIT_HOP_REV      13  // hop: motion 10 backwards
#define EM21_WAIT_HOP_FWD      14  // hop: motion 10 forwards, then restore the position

#define EM21_GO_WAIT_LOOP      1   // Routine_2 of Em21_mv_go_wait_i: waiting

#define EM21_TAKE_OFF_RISE1    1   // Routine_2 of Em21_mv_take_off_i: Spd_y -80
#define EM21_TAKE_OFF_RISE2    2   // Spd_y -60
#define EM21_TAKE_OFF_RISE3    3   // Spd_y -100
#define EM21_TAKE_OFF_RISE4    4   // Spd_y -80 until the motion ends
#define EM21_TAKE_OFF_MOVE     5   // move for the current speed step

#define EM21_GLIDE_DIVE_SETUP  1   // Routine_2 of Em21_mv_glide_i: collision on, start descending
#define EM21_GLIDE_MOVE        2   // moving
#define EM21_GLIDE_END         3   // fly

#define EM21_FLIGHT_FLAP       1   // Routine_2 of Em21_mv_flight_i: flapping

#define EM21_UP_CLIMB          1   // Routine_2 of Em21_mv_up_i: climbing

#define EM21_DOWN_DESCEND      1   // Routine_2 of Em21_mv_down_i: descending

#define EM21_LANDING_APPROACH  1   // Routine_2 of Em21_mv_landing_i: descend to the ground
#define EM21_LANDING_TOUCH     2   // touchdown, motion 10
#define EM21_LANDING_STEP2     3   // second timed part
#define EM21_LANDING_STEP3     4   // third timed part, on the ground
#define EM21_LANDING_MOVE      5   // timed part running
#define EM21_LANDING_TURN      6   // turn toward Dest

#define EM21_QUICK_TURN_LOOP   1   // Routine_2 of Em21_mv_quick_turn_i: turning

#define EM21_JUMP_PLAY         1   // Routine_2 of Em21_mv_jump_i: motion 8 playing

#define EM21_FALL_ANIM         1   // Routine_2 of Em21_mv_fall_i: motion 9 playing
#define EM21_FALL_DROP         2   // dropping
#define EM21_FALL_LIE          3   // lying
#define EM21_FALL_GET_UP       4   // getting up

#define EM21_CRASH_DIVE_FLY    1   // Routine_2 of Em21_mv_crash_f_i: diving

#define EM21_CRASH_ANIM        1   // Routine_2 of Em21_mv_crash_i: motion 9 playing
#define EM21_CRASH_DROP        2   // dropping
#define EM21_CRASH_LIE         3   // lying
#define EM21_CRASH_GET_UP      4   // getting up

#define EM21_PECK_DIVE_FLY     1   // Routine_2 of Em21_mv_peck_f_i: diving

#define EM21_PECK_BITE         1   // Routine_2 of Em21_mv_peck_i: pecking
#define EM21_PECK_HOLD         2   // holding on
#define EM21_PECK_LIFT         3   // bobbing up
#define EM21_PECK_DROP         4   // bobbing down
#define EM21_PECK_END          5   // let go and fly off

#define EM21_KNOCK_ANIM        1   // Routine_2 of Em21_dm00: motion 9 playing
#define EM21_KNOCK_FALL        2   // falling
#define EM21_KNOCK_LIE         3   // lying
#define EM21_KNOCK_GET_UP      4   // getting up
#define EM21_KNOCK_DIE_WAIT    5   // dead, waiting

#define EM21_KILL_ANIM         1   // Routine_2 of Em21_dm02: motion 9 playing
#define EM21_KILL_FALL         2   // falling
#define EM21_KILL_SLIDE        3   // sliding
#define EM21_KILL_SETTLE       4   // settling
#define EM21_KILL_END          5   // empty

#define EM21_FLING_ANIM        1   // Routine_2 of Em21_dm03: motion 9 playing
#define EM21_FLING_FLY         2   // flung
#define EM21_FLING_SLIDE       3   // sliding
#define EM21_FLING_BOUNCE      4   // falling back off scenery

#define EM21_SCE_WAIT_MUTED    1   // Routine_3 of Em21_sce_wait: muted, waiting for Sce_free0 bit 0
#define EM21_SCE_WAIT_UNMUTE   2   // allow the caw again
#define EM21_SCE_WAIT_LISTEN   3   // waiting, also for ROOM_PF_STATE_A

#define EM21_SCE_RUSH_FIRST    1   // Routine_2 of Em21_sce_rush: flying to the first point
#define EM21_SCE_RUSH_SECOND   2   // flying to the second point

#define EM21_SCE_CRASH_WAIT    1   // Routine_2 of Em21_sce_crash: hidden until Sce_free0 bit 2
#define EM21_SCE_CRASH_FLY     2   // flying in

#define EM21_CORPSE_PAUSE      1   // Routine_2 of the corpse handlers: pause
#define EM21_CORPSE_TWITCH     2   // twitching
#define EM21_CORPSE_STILL      3   // still

#define EM21_BOMB_DONE         1   // Routine_2 of Em21_dead_bomb: set up, nothing more

#define EM21_BOW_DROP          3   // Routine_2 of Em21_dead_bow: drop to the ground
#define EM21_BOW_LAND          4   // landing motion
#define EM21_BOW_STILL         5   // still

#define EM21_INSTANT_SHADOW    1   // Routine_2 of Em21_dead_instant: motion and shadow
#define EM21_INSTANT_STILL     2   // still

#define EM21_PLDM_START        1   // G.Player.Routine_2 of Em21_pldm00: start motion
#define EM21_PLDM_STRUGGLE     2   // struggling
#define EM21_PLDM_RELEASE      3   // set by the crow: released
#define EM21_PLDM_RECOVER      4   // release motion
#define EM21_PLDM_END          5   // empty

#define EM21_SCE_WAIT          0   // Routine_1 of EM_R0_SCENARIO (from Type): Em21_sce_wait
#define EM21_SCE_RUSH          1   // Em21_sce_rush
#define EM21_SCE_CRASH         2   // Em21_sce_crash

typedef struct EM21F
{
    UCHAR Tmp;              // scratch value, per motion state
    UCHAR Cnt;              // work counter
    UCHAR Cnt2;             // work counter 2
    UCHAR Cnt3;             // work counter 3
    UCHAR Na_cnt;           // no-attack delay: Em21_attack_ck starts no attack while nonzero; 30 after fleeing
    UCHAR Sca_cnt;          // frames in scenery contact (Sca_info bit 0)
    UCHAR Obj_cnt;          // frames with At_em_no == 0
    UCHAR Idly_flg;         // wander target area
    UCHAR Idly_cnt;         // wander frames left
    SCHAR Pl_dead_cnt;      // dead-player countdown from 120; ticks down while the player's Life < 0
    USHORT Dummy1;          // pad
    SHORT Tmp_0;            // scratch word 0
    SHORT Tmp_1;            // scratch word 1
    SHORT Tmp_2;            // scratch word 2
    USHORT Flg;             // EM21_FLG_*
    ULONG Padd1;            // unused
    ULONG Padd2;            // unused
    ULONG Padd3;            // unused
    ULONG Padd4;            // unused
} EM21F;

/*
    per-frame update, skipped while STOP_EM is set: counts down Damage_cnt,
    updates EM21_FLG_SIGHT_CLEAR, lifts the Atd[0] box by 350 while the player
    is within 900, runs the Routine_0 handler, then the shadow, attack-lock and
    collision checks

    pEm   crow work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    unless dead (EM_R0_DEAD), sets both shadow half-sizes: 400 at or below
    250 over the ground, smaller the higher the crow is above that

    pEm   crow work
 */
static VOID Em21_kage_set(ENEMY_WORK* pEm);

/*
    sets up a new crow: clears its work area, poses the joints, sets neck,
    attack box, ground height and shadow, and registers PLDAMEGE_EM.
    EM_TYPE_SCE_FLG (then cleared) sets EM21_FLG_TIMED_WAKE and starts the
    scenario routine at once, sub-state Type & EM_TYPE_RTN_MASK;
    TYPE_CROW_GLIDE sets SC_AT and Damage_cnt 0x80

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_MOVE handler: sometimes picks a random wander area and duration,
    counts Pl_dead_cnt down while the player's Life is negative, runs Root_ck
    toward the wander area or the player, then the Routine_1 branch check and
    move. it wanders only while Idly_cnt is nonzero and, with the player alive,
    EM21_FLG_GROUP_HOLD is clear (dead player: Pl_dead_cnt nonzero).
    TYPE_CROW_OUTDOOR selects the outdoor tables, which match the indoor ones

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    perched wait check: goes to the pre-takeoff wait (move 1) when the player
    is within 1800, on ROOM_PF_LOUD_STEP within 5400 or ROOM_PF_STATE_A at any
    range, or, with EM21_FLG_TIMED_WAKE set, when Timer0 runs out. does nothing
    near a dead player once Pl_dead_cnt has expired

    pEm   crow work
 */
static VOID Em21_br_wait_i(ENEMY_WORK* pEm);

/*
    perched wait: after a random pause picks an idle motion (some with sound
    6, one replayed backwards after a hold, and a rare one that moves the crow
    and then restores its position), then pauses again

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_wait_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; the pre-takeoff wait has no branch check

    pEm   crow work
 */
static VOID Em21_br_go_wait_i(ENEMY_WORK* pEm);

/*
    pre-takeoff wait: ends with a 1 in 8 chance each frame (Cnt is re-rolled
    every frame), then glides (TYPE_CROW_GLIDE set) or takes off

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_go_wait_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; take-off has no branch check

    pEm   crow work
 */
static VOID Em21_br_take_off_i(ENEMY_WORK* pEm);

/*
    take-off: steps through timed vertical speeds with sounds and feathers
    while accelerating forward, then flies once the motion ends. each frame it
    turns toward either the player or, at random, the point given by the
    player's offset from the crow

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_take_off_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; the glide has no branch check

    pEm   crow work
 */
static VOID Em21_br_glide_i(ENEMY_WORK* pEm);

/*
    glide: moves straight for 13 frames, then turns collision back on, clears
    Damage_cnt bit 7 and descends while turning toward the player; flies once
    the motion ends

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_glide_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flight checks: beyond 7200 from the player picks landing or quick turn at
    random. 1 frame in 16 sets a random Timer0 and climbs if less than 3600
    above the player's ground, else descends. then runs the wall check and
    either the dead-player check or the attack and flee checks. later checks
    override earlier choices

    pEm   crow work
 */
static VOID Em21_br_flight_i(ENEMY_WORK* pEm);

/*
    flight: plays one of two flapping motions for a random time while turning
    toward Dest and accelerating, then picks again

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_flight_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    climb checks: flies level once more than 4800 above the player's ground
    or when Timer0 runs out; then the same checks as in flight

    pEm   crow work
 */
static VOID Em21_br_up_i(ENEMY_WORK* pEm);

/*
    climbs (Spd_y -40) while turning toward Dest and accelerating

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_up_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    descent checks: flies level once less than 1800 above the player's ground
    or when Timer0 runs out; then the same checks as in flight

    pEm   crow work
 */
static VOID Em21_br_down_i(ENEMY_WORK* pEm);

/*
    descends (Spd_y 40) while turning toward Dest and accelerating

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_down_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; landing has no branch check

    pEm   crow work
 */
static VOID Em21_br_landing_i(ENEMY_WORK* pEm);

/*
    landing: descends toward 250 above the ground, runs a short touchdown
    sequence and a turn toward Dest, then takes off again, or waits if the
    player is dead and Pl_dead_cnt has expired

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_landing_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs only the flee check

    pEm   crow work
 */
static VOID Em21_br_quick_turn_i(ENEMY_WORK* pEm);

/*
    quick turn: turns toward Dest at 0x60 per frame, adding the leftover
    EF->Tmp value to the heading, then flies once aligned or after a random
    time

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_quick_turn_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; the jump has no branch check

    pEm   crow work
 */
static VOID Em21_br_jump_i(ENEMY_WORK* pEm);

/*
    turns toward Dest while playing motion 8 (no speed is applied), then
    waits with a random Timer0

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_jump_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; the fall has no branch check

    pEm   crow work
 */
static VOID Em21_br_fall_i(ENEMY_WORK* pEm);

/*
    fall: plays sound 3, drops under gravity, lies for a random time with
    sound 5 on landing, then gets up into move 9

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_fall_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crash-dive checks: flies on if not facing the player or the line to the
    player is blocked; then the flee check

    pEm   crow work
 */
static VOID Em21_br_crash_f_i(ENEMY_WORK* pEm);

/*
    crash dive: turns toward the player, speeding up, while closing on a
    height 2700 above the player's ground (climb or descent is fixed at the
    start). it advances only while At_em_no is nonzero; while it is 0 and
    within 360 of that height, it switches to the crash if faster than 230,
    else quick-turns away. sound 1's repeat timer reloads Cnt2 instead of
    Cnt, so it replays only when Cnt wraps

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_crash_f_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs only the flee check

    pEm   crow work
 */
static VOID Em21_br_crash_i(ENEMY_WORK* pEm);

/*
    crash into the player: starts the player's damage routine (side by
    facing) with vibration, then the crow falls, lies for a random time and
    goes to move 9 if facing Dest, else to waiting

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_crash_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    peck-dive checks: if not facing the player or the line to the player is
    blocked, restores the 350 attack box and flies; then the flee check

    pEm   crow work
 */
static VOID Em21_br_peck_f_i(ENEMY_WORK* pEm);

/*
    peck dive: homes on the player (turning and accelerating differently if
    EM21_FLG_GRABBED_PLAYER is clear) toward a fixed height over the player's
    ground (2880, 2700 on disc 2), shrinking the attack box within 900.
    within 650 it stops advancing, and pecks once also within 100 of that
    height. sound 1 has the same repeat quirk as the crash dive

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_peck_f_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs only the flee check

    pEm   crow work
 */
static VOID Em21_br_peck_i(ENEMY_WORK* pEm);

/*
    peck attack: the crow holding EM21_FLG_GRABBED_PLAYER puts the player into
    this overlay's damage reaction, flags the other crows, and takes 5 life
    with vibration on every pass of a bobbing loop. it ends when the hold
    timer (drained faster while Gacha_ch is true) goes negative or the damage
    call reports a death or near-death; it then flies off and, if it held the
    player, releases them and tells the other crows to flee

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_mv_peck_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs Root_ck toward the player, then the Routine_1 damage handler

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knocked down: falls while rolling and sliding away from the player,
    shedding blood and feathers. on landing it dies if Life is negative, else
    lies a while and gets up

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    blown apart: sets each of parts 0-12 to one of two break-apart motions
    (randomly for most), spawns blood and feathers, marks the crow dead and
    enters EM21_DEAD_BOMB

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets PARTS_BE_BIT1, PARTS_BE_BOMB and PARTS_BE_KEEP_WORKM, the PartsBomb values
    (heading B_y) and the color of a part for the first break-apart motion

    pP_ptr   part to set
    B_y      heading of the blow
 */
static VOID Em21_parts_bobm_set(PARTS_W* pP_ptr, LONG B_y);

/*
    sets PARTS_BE_BIT1, PARTS_BE_DOWN, PARTS_BE_KEEP_WORKM, PARTS_BE_OWN_LIGHT and randomized
    motion parameters (around D_y) of a part for the second break-apart motion

    pP_ptr   part to set
    D_y      heading of the blow
 */
static VOID Em21_parts_fall_set(PARTS_W* pP_ptr, LONG D_y);

/*
    fatal hit: falls on its remaining velocity, then slides to a stop and
    enters EM21_DEAD_NORMAL; touching scenery on the way instead tilts it and
    enters EM21_DEAD_BOW

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fatal hit that flings the crow along the player's heading: on landing it
    slides into EM21_DEAD_INSTANT; hitting scenery bounces it back to fall into
    that state

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not referenced (EM_R0_DIE also uses Em21_Damage)

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs Root_ck toward the player, then the Routine_1 scenario handler

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario perched wait: runs the normal wait and leaves for move 1 when
    Sce_free0 bit 0 is set. while Routine_3 is RNO_INIT or EM21_SCE_WAIT_MUTED
    sound 6 is muted; from EM21_SCE_WAIT_UNMUTE on it is allowed and ROOM_PF_STATE_A in Room_player_flg also triggers the
    exit

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_sce_wait(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted flight: on Sce_free0 bit 1 flies toward two fixed points in turn,
    then resumes normal flight

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_sce_rush(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted entrance: stays hidden without scenery collision until
    Sce_free0 bit 2, then flies forward while slowing for 7 frames, turns
    collision on and resumes normal flight

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_sce_crash(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 dead-state handler

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    corpse: recolors the shadow and grows it for 60 frames, and twitches with
    lengthening pauses until it stays still

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dead_normal(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on the first frame turns the shadow off and sets EM_BE_DYING and
    Damage_cnt 0x80

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dead_bomb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    corpse with no shadow: twitches with lengthening pauses, then drops to the
    ground, plays the landing motion and stays there

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dead_bow(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    corpse: plays 11 frames of motion 11 while a recolored shadow grows for 60
    frames, then stays still

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dead_instant(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    shifts Pos_x/Pos_z so that part 11, posed from the current matrices, stays
    at its previous world position

    pEm   crow work
 */
static VOID Em21_foot_set(ENEMY_WORK* pEm);

/*
    sets Routine_0 and Routine_1 and clears Routine_2/Routine_3

    pEm    crow or player work
    Rno0   new Routine_0
    Rno1   new Routine_1
 */
static VOID Em21_r0_set(ENEMY_WORK* pEm, ULONG Rno0, ULONG Rno1);

/*
    sets Routine_1 and clears Routine_2/Routine_3

    pEm    crow work
    Rno1   new Routine_1
 */
static VOID Em21_r1_set(ENEMY_WORK* pEm, ULONG Rno1);

/*
    while in scenery contact (Sca_info bit 0): a fast crow heading into the
    face on its first contact frame falls; after more than 10 frames it goes
    to landing (1 in 128) or quick turn. also slows it and counts the frames

    pEm   crow work
 */
static VOID Em21_sca_avoid_ck(ENEMY_WORK* pEm);

/*
    with the player alive: a notified crow with a clear line joins with a peck
    dive. otherwise, after the no-attack delay, a crow facing a player
    900-7200 away takes the attack lock and starts a peck or (1 in 16) crash
    dive. failing that, while At_em_no is 0 it may crash into the player or,
    after more than 10 such frames, quick-turn away

    pEm   crow work
 */
static VOID Em21_attack_ck(ENEMY_WORK* pEm);

/*
    on EM21_FLG_FLEE: restores the attack box, picks a wander area, delays
    attacks for 30 frames, resumes flight and clears the flock flags

    pEm   crow work
 */
static VOID Em21_run_away_ck(ENEMY_WORK* pEm);

/*
    goes to landing when within 1800 of the player (called when the player is
    dead)

    pEm   crow work
 */
static VOID Em21_pl_dead_ck(ENEMY_WORK* pEm);

/*
    releases the attack lock once Routine_1 leaves the attack moves EM21_R1_CRASH_DIVE to EM21_R1_PECK, and
    on EM21_FLG_PLAYER_KILLED starts Pl_dead_cnt at 120

    pEm   crow work
 */
static VOID Em21_lock_off_ck(ENEMY_WORK* pEm);

/*
    sets Mask and clears the wander state on every work from G.pEnemy[2] on
    with Id EMD_21 that does not hold the player; Be_flg is not tested

    Mask   EM21_FLG_* bits to set
 */
static VOID Em21_set_flg_all(ULONG Mask);

/*
    spawns a blood effect up to 128 units from the crow on each axis

    pEm   crow work
 */
static VOID Em_21_blood_call(ENEMY_WORK* pEm);

/*
    spawns a blood effect at the crow's position; no code calls it

    pEm   crow work
 */
static VOID Em_21_blood_call2(ENEMY_WORK* pEm);

/*
    spawns Num feather effects at random offsets from the crow

    pEm   crow work
    Num   number of feathers
 */
static VOID Em_21_feather_call(ENEMY_WORK* pEm, LONG Num);

/*
    sets the width and depth of the Atd[0] box

    pEm    crow work
    Size   width and depth
 */
static VOID Em21_atd_set(ENEMY_WORK* pEm, LONG Size);

/*
    player-damage handler for this enemy: runs the reaction selected by the
    player's Routine_1

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    the player's reaction to being pecked: plays the start motion, then the
    struggle motion until the crow sets Routine_2 to EM21_PLDM_RELEASE; then dies if Life is
    negative, else plays the release motion and returns to normal. it takes no
    life itself

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not referenced by any table

    pEm   crow work
 */
static VOID Em21_dummy_br(ENEMY_WORK* pEm);

/*
    empty; not referenced by any table

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif      // EM21_H
