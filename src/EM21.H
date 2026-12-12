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
#define EM21_FLG_SCE_MUTE       0x0020  // no idle caw in Em21_mv_wait_i while Em21_sce_wait has Routine_3 at 0 or 1
#define EM21_FLG_GROUP_HOLD     0x0040  // set on the other crows when one grabs the player; no wandering in Em21_Move while the player lives
#define EM21_FLG_PLAYER_KILLED  0x0080  // set on the other crows when a peck kills the player; Em21_lock_off_ck starts Pl_dead_cnt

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
    unless dead (Routine_0 7), sets both shadow half-sizes: 400 at or below
    250 over the ground, smaller the higher the crow is above that

    pEm   crow work
 */
static VOID Em21_kage_set(ENEMY_WORK* pEm);

/*
    sets up a new crow: clears its work area, poses the joints, sets neck,
    attack box, ground height and shadow, and registers PLDAMEGE_EM.
    EM_TYPE_SCE_FLG (then cleared) sets EM21_FLG_TIMED_WAKE and starts the
    scenario routine at once, sub-state Type & 0xF; Type bit 6 sets SC_AT and
    Damage_cnt 0x80

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 1 handler: sometimes picks a random wander area and duration,
    counts Pl_dead_cnt down while the player's Life is negative, runs Root_ck
    toward the wander area or the player, then the Routine_1 branch check and
    move. it wanders only while Idly_cnt is nonzero and, with the player alive,
    EM21_FLG_GROUP_HOLD is clear (dead player: Pl_dead_cnt nonzero). Type bit 7
    selects the outdoor tables, which match the indoor ones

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
    every frame), then glides (Type bit 6 set) or takes off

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
    enters dead state 1

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Be_flg bits 0x4A, the Free[] parameters (heading B_y) and the color
    of a part for the first break-apart motion

    pP_ptr   part to set
    B_y      heading of the blow
 */
static VOID Em21_parts_bobm_set(PARTS_W* pP_ptr, LONG B_y);

/*
    sets Be_flg bits 0x1062 and randomized motion parameters (around D_y) of
    a part for the second break-apart motion

    pP_ptr   part to set
    D_y      heading of the blow
 */
static VOID Em21_parts_fall_set(PARTS_W* pP_ptr, LONG D_y);

/*
    fatal hit: falls on its remaining velocity, then slides to a stop and
    enters dead state 0; touching scenery on the way instead tilts it and
    enters dead state 2

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fatal hit that flings the crow along the player's heading: on landing it
    slides into dead state 3; hitting scenery bounces it back to fall into
    that state

    pEm   crow work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em21_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not referenced (Routine_0 3 also uses Em21_Damage)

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
    Sce_free0 bit 0 is set. while Routine_3 is 0 or 1 sound 6 is muted; from 2
    on it is allowed and ROOM_PF_STATE_A in Room_player_flg also triggers the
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
    releases the attack lock once Routine_1 leaves the attack moves 11-14, and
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
    struggle motion until the crow sets Routine_2 to 3; then dies if Life is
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
