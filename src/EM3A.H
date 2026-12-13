/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM3A.H
 */

#ifndef EM3A_H
#define EM3A_H

#include "TYPES.H"

#include "EM_SUB.H"

// overlay entry and player-damage handler: Em23a in EM3A00 (OVL_3B), Em13a in EM3A01
#ifdef OVL_3B
#define EM_MAIN     Em23a
#define PLDAMAGE_EM Pldamage_Em23a
#else
#define EM_MAIN     Em13a
#define PLDAMAGE_EM Pldamage_Em13a
#endif

#ifdef LOCALE_JA_JP
#define EM3A_SUCK_DAMAGE  1     // life per hold tick in Em3a_Mv_atck10, also counted off Timer3
#define EM3A_BODY_DAMAGE  14    // life per body attack
#else
#define EM3A_SUCK_DAMAGE  3     // life per hold tick in Em3a_Mv_atck10, also counted off Timer3
#define EM3A_BODY_DAMAGE  20    // life per body attack
#endif

#define EM3A_PARTS_BE_SIZE_SCALE  (1UL << 10)    // PARTS_W.Be_flg: draw matrix scaled by Size_x/y/z
#define EM3A_PARTS_BE_HIDDEN      (1UL << 14)    // part not drawn
#define EM3A_PARTS_BE_RYU         (1UL << 4)     // drawn with the Ryu_Parts sorts, Parts_ryu runs

#define TYPE_3A_NO_ESC  (1 << 0)    // Id 0x3A Type bit 0: Ck_esc_set does not switch to the escape turn; no room sets it
#define TYPE_3A_WALL    (1 << 4)    // Type bit 4: starts clinging to a wall

#define EM3A_FIRE_ROW     0x7F        // Set_fire/Set_smoke Type: blood_id_tbl row
#define EM3A_FIRE_GROUND  (1 << 7)    // Set_fire: spawn through Set_smoke at ground height

#define EM3A_SEQ_FULL_SPD  0x00010000  // frame word: full Spd_x on this frame, else half

#define EM3A_R1_WAIT     0   // Routine_1 of EM_R0_MOVE: stand (Em3a_Move_taiki)
#define EM3A_R1_SELECT   1   // pick the next move (Em3a_Move_select)
#define EM3A_R1_FLY      2   // flight (Em3a_Move_fly)
#define EM3A_R1_GRAB     3   // grab (Em3a_Move_atck)
#define EM3A_R1_TURN     4   // turn toward the target (Em3a_Move_turn)
#define EM3A_R1_WALK     5   // walk (Em3a_Move_walk)
#define EM3A_R1_ESCTURN  6   // escape turn (Em3a_Move_escturn)
#define EM3A_R1_WALL     7   // land and cling on a wall (Em3a_Move_wall)
#define EM3A_R1_THREAT   8   // threat display (Em3a_Move_ikaku)
#define EM3A_R1_WALK2    9   // walk at the main player (Em3a_Move_walk2)
#define EM3A_R1_WALLSET  10  // spawn on a wall (Em3a_Move_wallset)
#define EM3A_R1_NEWFLY   11  // second flight pattern (Em3a_Move_newfly)
#define EM3A_R1_WALK3    12  // walk off after landings in one spot (Em3a_Move_walk3)

#define EM3A_FLY_ARC        1  // Routine_2 of the flight steps: arc or fall (Em3a_Mv_fly10, newfly10)
#define EM3A_FLY_TOUCHDOWN  2  // hop on landing (Em3a_Mv_fly20)
#define EM3A_FLY_REST       3  // on the ground (Em3a_Mv_fly30, newfly30)
#define EM3A_TAKEOFF_RISE   1  // Routine_3 of Em3a_Mv_fly00: rising
#define EM3A_TOUCHDOWN_HOP  1  // Routine_3 of Em3a_Mv_fly20: hopping
#define EM3A_REST_COUNT     1  // Routine_3 of Em3a_Mv_fly30: pause running
#define EM3A_SWOOP_FALL     1  // Routine_3 of Em3a_Mv_newfly10: past the apex
#define EM3A_SWOOP_PULLUP   2  // gravity reversed
#define EM3A_SWOOP_SINK     3  // sinking at a constant speed
#define EM3A_LAND_RUN       1  // Routine_3 of Em3a_Mv_newfly30: running forward
#define EM3A_LAND_PAUSE     2  // pausing

#define EM3A_WAIT_COUNT      1  // Routine_2 of Em3a_Move_taiki: waiting
#define EM3A_GRAB_HOLD       1  // Routine_2 of Em3a_Move_atck: close in and suck (Em3a_Mv_atck10)
#define EM3A_GRAB_LETGO      2  // let go (Em3a_Mv_atck20)
#define EM3A_HOLD_CLING      1  // Routine_3 of Em3a_Mv_atck10: clinging
#define EM3A_LETGO_FALL      1  // Routine_3 of Em3a_Mv_atck20: falling away
#define EM3A_LETGO_REST      2  // resting without wings
#define EM3A_TURN_BURST_SET  1  // Routine_2 of Em3a_Move_turn: start a turning burst
#define EM3A_TURN_BURST      2  // turning
#define EM3A_TURN_PAUSE_SET  3  // start a pause
#define EM3A_TURN_PAUSE      4  // pausing
#define EM3A_WALK_STEP       1  // Routine_2 of Em3a_Move_walk and walk3: walking
#define EM3A_ESCTURN_TURN    1  // Routine_2 of Em3a_Move_escturn: turning
#define EM3A_WALL_CLING      1  // Routine_2 of Em3a_Move_wall and wallset: cling (wall10, wallset10)
#define EM3A_WALL_DROP       2  // drop off (Em3a_Mv_wall20)
#define EM3A_WALL_LANDING    1  // Routine_3 of Em3a_Mv_wall00: landing motion
#define EM3A_CLING_WAIT      1  // Routine_3 of Em3a_Mv_wall10 and wallset10: clinging
#define EM3A_DROP_FALL       1  // Routine_3 of Em3a_Mv_wall20: dropping
#define EM3A_THREAT_HOVER    1  // Routine_2 of Em3a_Move_ikaku: rise and bob
#define EM3A_THREAT_DESCEND  2  // descend
#define EM3A_THREAT_BOB      1  // Routine_3 of Em3a_Move_ikaku: at height
#define EM3A_WALK2_STEP      1  // Routine_2 of Em3a_Move_walk2: walking
#define EM3A_WALK2_STOP      2  // pausing

#define EM3A_BURN_FALL      1  // Routine_2 of the burning reactions: burning fall (Em3a_dmg_fire10)
#define EM3A_BURN_GROUND    2  // burn on the ground (Em3a_dmg_fire20)
#define EM3A_BURN_WALL      3  // drop off a wall (Em3a_dmg_fire30)
#define EM3A_BURN_SHRINK    1  // Routine_3 of Em3a_dmg_fire20: wings shrinking
#define EM3A_BURN_END       2  // finishing
#define EM3A_DIE_FALL       1  // Routine_2 of the death steps: fall (Em3a_Die_nml10)
#define EM3A_DIE_SETTLE     2  // final motion (Em3a_Die_nml20)
#define EM3A_SETTLE_MOTION  1  // Routine_3 of Em3a_Die_nml20: motion started
#define EM3A_DEAD_DONE      1  // Routine_1 of EM_R0_DEAD: set up

#define EM3A_PLDM_START      0  // player Routine_1 in PLDAMAGE_EM: start
#define EM3A_PLDM_HOLD_IN    1  // opening motion
#define EM3A_PLDM_HELD       2  // held; stays until the enemy sets EM3A_PLDM_RELEASE
#define EM3A_PLDM_RELEASE    3  // start the release motion
#define EM3A_PLDM_RELEASING  4  // releasing, then PL_R0_MOVE
#define EM3A_PLDM_SE_REQ     1  // player Routine_2 in PLDAMAGE_EM: play the sound once

#define EM3A_MOT_AIR         4  // motion number in the air: flight, falls and threat hover

typedef struct EM3A_FREE
{
    UCHAR Target_pl;      // 0: target G.Player, 1: the sub-player (Get_target_pl)
    SCHAR Wing_free;      // wing routine counter: Em3a_Wing_dmg flaps 12 frames, Em3a_Wing_right uses it as a 0/1 flag
    SHORT Fwing_ang;      // front wing flap angle
    SHORT Bwing_ang;      // back wing flap angle, copied from Fwing_ang
    UCHAR Wroutine_0;     // wing routine, wing_move_tbl index
    UCHAR Wroutine_1;     // wing_fast_main state: 0 start, 1 rising, 2 falling
    UCHAR Jump_flg;       // 1 while airborne or on a wall
    UCHAR Wing_flg;       // bit 0 wings intact, bit 7 run the wing routine
    UCHAR Fly_type;       // flight pattern, row of fly_spd_tbl: 0 far, 1 mid, 2 near
    SCHAR Turn_rate;      // turn step passed to Goto00_ck
    UCHAR Rno1_stk;       // Routine_1 saved by Em3a_Move
    UCHAR Rno2_stk;       // Routine_2 saved by Em3a_Move
    UCHAR Rno3_stk;       // Routine_3 saved by Em3a_Move
    UCHAR Dmg_set;        // escape request, raised by Esc_dmg_ck
    UCHAR Wall_ok;        // 1: may land on a wall
    UCHAR On_wall;        // 1: clinging to a wall
    UCHAR Catch_ok;       // 1: may grab the player
    UCHAR Atck_ok;        // 1: may make the flight body attack
    UCHAR No_catch;       // frames before another grab is allowed
    UCHAR Esc_limit;      // escapes left
    UCHAR Dmg_free;       // unused
    SCHAR Burn_cnt;       // wing burn level: starts at 30, lowered by fire hits; 0 burnt out
    UCHAR Fire_cnt;       // frames of flame on the wings, one flame every other frame
    UCHAR Kage_routine;   // Em3a_kage_move state
    UCHAR No_fire;        // frames before Em3a_dmg_fire200 adds another flame
    UCHAR Biri_cnt;       // frames of shock sparks left
    SHORT Spdx_stk;       // Spd_x saved by Em3a_Move
    SHORT Spdy_stk;       // Spd_y saved by Em3a_Move
    SHORT Spdz_stk;       // Spd_z saved by Em3a_Move
    UCHAR Old_dmg;        // Routine_1 of the last damage, cleared when Damage_cnt runs out
    UCHAR No_snd;         // 1: skip the next hit cry
    SHORT Em_keep;        // Em3a_Mv_newfly10: half of Pos_y - Ground at the apex
    SHORT Posx_stk;       // Pos_x at take-off
    SHORT Posz_stk;       // Pos_z at take-off
    UCHAR Stuck_cnt;      // landings in a row near the take-off point
    UCHAR Wait_short;     // 1: the next wait in Em3a_Move_taiki is 20 frames
} EM3A_FREE;

/*
    per-frame entry, idle while STOP_EM is set: counts down Damage_cnt (clearing
    Old_dmg when it is out) and No_fire, runs the Routine_0 handler and
    Em3a_Wing, emits shock sparks while Biri_cnt runs, sets the hit parts (1-2
    when airborne or on a wall, else 0-1), then Oba_ck_em and Sca_ck_em

    pEm    enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    Routine_0 EM_R0_INIT: clears the work area, sets life (100 easy, 150 normal),
    shadow, hit box, hidden parts 13-16 and the wings, and registers
    PLDAMAGE_EM. starts waiting, or clinging to a wall when Type bit 0x10 is set

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_MOVE: picks the target, runs the Routine_1 move from
    Em3a_move_tbl and saves its Routine_1..3 and speeds for Em3a_dmg_nml to
    restore. ROOM_EF_05 in Room_enemy_flg holds off the grab (No_catch 60)

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_WAIT: stands for 30-61 frames (20 when Wait_short is set), then
    goes to Em3a_Move_select

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Move_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_SELECT: picks the next move. beyond 6000 from the target (or while
    No_catch runs) a walk or turn with the flight attack enabled; closer, a
    turn or threat display with the mid-air grab enabled. without wings the far
    choice is walk2 and the near one a turn. Fly_type is 0 beyond 10000, 1 for
    the rest of the far case and 2 when near

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Move_select(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unless Type bit 0 is set, switches to the escape turn when Dmg_set is set
    and the wings remain

    pEm    enemy work
 */
static VOID Ck_esc_set(ENEMY_WORK* pEm);

/*
    EM3A_R1_FLY: runs the Routine_2 flight step from move_fly_tbl, advances the
    motion and plays its sequence sounds

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Move_fly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flight step RNO_INIT, take-off: rises with growing upward speed until Spd_y
    passes the Fly_type threshold in fly_spd_tbl, then sets the forward speed
    and goes to the arc step. the first frame saves the take-off x/z and raises
    ground smoke

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_Mv_fly00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns six smoke effects on the ground around the enemy

    pEm    enemy work
 */
static VOID Set_under_smoke(ENEMY_WORK* pEm);

/*
    flight step EM3A_FLY_ARC, arc with Timer0 as gravity: with Atck_ok, each frame
    until a body attack connects, steers at the target and tests for one. near
    the apex it can switch to the wall move (Wall_ok and a wall contact) or
    grab the main player (Catch_ok); once falling close to the ground it goes
    to EM3A_FLY_TOUCHDOWN. also used by the knock-back, burning and death falls

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_Mv_fly10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flight step EM3A_FLY_TOUCHDOWN, touch down: snaps to the ground, hops once more while
    slowing forward, and goes to EM3A_FLY_REST on the second landing

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_Mv_fly20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flight step EM3A_FLY_REST: pauses 15-30 frames on the ground, then reselects a
    move (walk2 if the main player is dead); the escape check runs every frame

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_Mv_fly30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_GRAB: runs the Routine_2 grab step from move_atck_tbl

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grab step RNO_INIT: starts the grab on the main player: switches the player
    to PL_R0_EM_DAMAGE with this enemy's motion data and sets the approach speed

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grab step EM3A_GRAB_HOLD: closes in during the opening motion, then clings and
    bobs, taking EM3A_SUCK_DAMAGE life every fourth frame (Pl_life_down may
    scale the amount lost). the grab ends after 20 frames with a button press,
    when Timer3 (20, less EM3A_SUCK_DAMAGE per tick) runs out, or when the
    player dies

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grab step EM3A_GRAB_LETGO: lets go, spinning while backing off and falling. after
    landing reselects a move, waiting 30 frames first when the wings are gone,
    and holds off the next grab

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_TURN: turns toward the target (away if it is dead) in bursts with
    pauses, for up to 60 frames or until facing it, then goes to newfly, or to
    walk2 without wings or with the main player dead. without wings it can also
    grab on contact

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Move_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk-family steering shared by Em3a_Move_walk and Em3a_Move_walk3: routes to
    the main player with Root_ck, turns toward Dest (away if the main player is
    dead), sways and steps forward

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_steer_update(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_WALK: walks for Timer0 frames (half the target distance / 50); the
    !dir test reads an uninitialised local. then advances Fly_type and goes to
    newfly, or back to move select if the target is still in the far band
    Fly_type names. Fly_type 1 ending in newfly swaps the flight attack for the
    grab

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Move_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_ESCTURN, escape turn: turns to the quarter heading nearest to directly
    away from the target, then launches newfly with wall landing allowed

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Move_escturn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_WALL: runs the Routine_2 wall step from move_wall_tbl

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Move_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall step RNO_INIT: switches to the wall hit box and plays the wall-landing
    motion. when it ends, sets EM_BE_FALLING, moves 783 forward, tilts 0x400
    onto the wall and goes to the cling step

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Mv_wall00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall step EM3A_WALL_CLING: clings to the wall for 135-165 frames or until Dmg_set is
    raised

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Mv_wall10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall step EM3A_WALL_DROP: drops off the wall, spinning and untilting. on landing
    restores the standing hit box and goes to the wait move, or to
    EM3A_BURN_GROUND when Routine_0 is not EM_R0_MOVE (burn-away after Em3a_dmg_fire30)

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Mv_wall20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_THREAT, threat display: rises to 783 above the ground, bobs for six
    half cycles with smoke from the second on, then descends and goes to move
    select

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Move_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_WALK2: walks toward the main player along Root_ck points with random
    pauses, going to the turn move when Timer0 runs out. grabs on contact
    unless No_catch or ROOM_EF_05 in Room_enemy_flg blocks it

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Move_walk2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_WALLSET: runs the Routine_2 spawn-on-wall step from move_wallset_tbl;
    its last step is Em3a_Mv_wall20

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Move_wallset(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wallset step RNO_INIT: places a wall-spawned enemy: moves 783 forward and
    tilts it onto the wall

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Mv_wallset00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wallset step EM3A_WALL_CLING: clings until Sce_free0 is nonzero or Dmg_set is raised

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Mv_wallset10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_NEWFLY: runs the second flight pattern (take-off, swoop, touch down,
    run-out) from move_newfly_tbl, advances the motion and plays its sequence
    sounds

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Move_newfly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    newfly step EM3A_FLY_ARC, swoop: like Em3a_Mv_fly10, but after the apex it
    reverses gravity past the saved height Em_keep and then sinks at a constant
    speed; the height test compares Pos_y with a ground-relative value. wall
    and grab checks apply only in the first two phases

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_Mv_newfly10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    newfly step EM3A_FLY_REST: after landing, runs forward for up to 15 frames or
    until a wall, pauses, then reselects a move (walk2 if the main player is
    dead). the third landing in a row within 800 in x and z of the take-off
    point starts walk3

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_Mv_newfly30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM3A_R1_WALK3: walks with Em3a_steer_update for 450 frames, or until the
    target is within 1700, then returns to move select. entered from
    Em3a_Mv_newfly30 after three landings near the take-off point

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Move_walk3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_DAMAGE: runs the damage reaction for the damage type in Routine_1
    (1-19) from em3a_dmg_tbl

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    light hit reaction: blood or fire effect and cry, escape check, then
    restores the saved move routine and speeds and runs it in the same frame

    pEm    enemy work
    Kan    joint table, passed to the restored move
    Seq    sequence table, passed to the restored move
 */
static VOID Em3a_dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    raises Dmg_set when hit on a wall, or, with wings and Esc_limit left, when
    life is below Esc_limit thirds of full life (using up one Esc_limit)

    pEm    enemy work
 */
static VOID Esc_dmg_ck(ENEMY_WORK* pEm);

/*
    runs the knock-down step from dmg_ftl_tbl, advances the motion unless
    Routine_2 is RNO_INIT, and saves the speeds

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy hit, with a cry: on the ground, twitches the wings and returns to the
    wait move; on a wall, reacts as Em3a_dmg_nml; in the air, bleeds, plays the
    cry a second time unless No_snd is set and starts a knock-down fall

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets up a hit fall in the arc step: no forward speed, vertical speed taken
    from the saved Spdy_stk (40 if that is upward, i.e. negative), gravity 40,
    heading turned up to 0x100 away from the target, attacks and wall landing
    disabled, and the escape check

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Dmg_ftl00_0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    adds blood on part 0 or 1, then reacts as Em3a_dmg_nml

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Em3a_dmg_ftl00 with an extra blood effect on its first frame, then the
    knock-down steps

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the burning step from dmg_fire_tbl, advances the motion unless
    Routine_2 is EM3A_BURN_WALL, and saves the speeds

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire hit: without wings, changes the damage type to 7; otherwise lowers
    Burn_cnt by 15, darkens the wing parts once it is 0, and goes to the
    grounded burn, wall drop or burning fall step

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_fire00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Em3a_Mv_fly10 fall with a flame on a random wing point each frame

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_dmg_fire10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on the ground, flaps while stepping the sizes of parts 3-6 down (drawn
    scaled only when Burn_cnt is 0); then, if burnt out, copies the model data
    of parts 13-16 over them and clears Wing_flg, else keeps burning 16 frames;
    returns to move select

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_dmg_fire20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Em3a_Mv_wall20 drop with a flame on a random wing point each frame

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_fire30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid hit: Em3a_dmg_ftl00 with two extra effects on its first frame, then
    the knock-down steps

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric hit: Em3a_dmg_ftl00 plus 20 frames of sparks, then the knock-down
    steps

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the second burning step from dmg_fire2_tbl, advances the motion
    unless Routine_2 is EM3A_BURN_WALL, and saves the speeds

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_fire2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    weaker fire hit: lowers Burn_cnt by 6; while it stays above 0 or without
    wings, adds a flame (at most every 15 frames) and reacts as Em3a_dmg_nml;
    once burnt out, darkens the wing parts and branches as Em3a_dmg_fire00

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_dmg_fire200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_DIE: runs the death routine for the damage type in Routine_1
    from em3a_die_tbl and sets the enemy's dead flag

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plain death: runs the Routine_2 step from die_nml_tbl

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plain death step RNO_INIT: death blood and cry; on the ground starts the
    final motion at once, else starts a fall (leaving the wall first)

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plain death step EM3A_DIE_FALL: falls with Em3a_Mv_fly10

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Die_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plain death step EM3A_DIE_SETTLE: snaps to the ground and plays the death motion,
    then enters the dead state

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3a_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plain death with extra blood; unless the damage type is 9 with Damage_no 3
    or more, part 2 is thrown off with effects (and for types 9, 17 and 19 the
    body is tinted)

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    burning death: runs the Routine_2 step from die_fire_tbl

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    burning death step RNO_INIT: spawns flames, darkens parts 0-12, then starts
    the plain death

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Die_fire00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid death: effects, tint and size scaling on parts 0-12 and Parts_ryu on
    part 1, then the plain death; while Wing_flg is nonzero, each of parts 3-6
    shrinks by 0x40 a frame as long as its Size_x is above 0xC00

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric death: blood, 45 frames of sparks and a body tint, then the plain
    death

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3a_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_SCENARIO: does nothing

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_DEAD, dead state: the first call sets EM_BE_DYING and
    EM_BE_OBJ_INTERACT and clears ROOM_EF_05 in Room_enemy_flg; every call
    updates the shadow

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3a_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    recolours the shadow quads, then widens them over 90 frames

    pEm    enemy work
 */
static VOID Em3a_kage_move(ENEMY_WORK* pEm);

/*
    player-side handler for this enemy's grab, run with the player's work:
    start, held (random blood and vibration) and, once the enemy sets
    EM3A_PLDM_RELEASE, the release motion that returns control. a nonzero Routine_2 plays a
    sound once

    pEm    player work (not an enemy)
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
VOID PLDAMAGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets the rotation of part No & 0x3F to (-Rx, -Ry) and of the part two above
    to (Rx, Ry); bit 0x40 of No skips the first and bit 0x80 the second

    pEm    enemy work
    No     part number (bits 0-5), plus skip bits 0x40 and 0x80
    Rx     x rotation
    Ry     y rotation
 */
static VOID Wing_set(ENEMY_WORK* pEm, ULONG No, SHORT Rx, SHORT Ry);

/*
    while Fire_cnt runs, flames the winged enemy every other frame; while
    Wing_flg bit 0x80 is set, runs the wing routine Wroutine_0

    pEm    enemy work
 */
static VOID Em3a_Wing(ENEMY_WORK* pEm);

/*
    wing routine 0: flaps parts 3-6 for 12 frames, then stops the wing routine

    pEm    enemy work
    pFp    pEm's EM3A_FREE
 */
static VOID Em3a_Wing_dmg(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    wing routine 1: flaps parts 3-6 until Wing_flg bit 0x80 is cleared elsewhere

    pEm    enemy work
    pFp    pEm's EM3A_FREE
 */
static VOID Em3a_Wing_cont(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    wing routine 2: flaps parts 3 and 4 only through one stroke up and down,
    then stops the wing routine; nothing here selects it

    pEm    enemy work
    pFp    pEm's EM3A_FREE
 */
static VOID Em3a_Wing_right(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    steps the wing angle between -0x100 and 0x300 by 0x200 a frame, using the
    same value for Fwing_ang and Bwing_ang

    pEm    unused
    pFp    pEm's EM3A_FREE
 */
static VOID Wing_fast_main(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    sets Target_pl and returns the target: the sub-player when STAT_SUB_PLAYER
    is set, the top two bits of L_spl are 01 and its distance is below L_pl,
    otherwise the main player

    pEm    enemy work
    returns the chosen target
 */
static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm);

/*
    tests whether a player is touching the enemy

    pEm    enemy work
    Pl     0: the main player, nonzero: the sub-player
    Range  largest distance
    Dir    largest heading difference, as for Goto00_ck
    returns 1 if the player is nearer than Range, within Dir of the heading,
            alive and without Damage_cnt bit 0x80, else 0
 */
static ULONG Touch_ck_main(ENEMY_WORK* pEm, ULONG Pl, LONG Range, SHORT Dir);

/*
    body attack: hits the main player, else the sub-player, if touching, for
    EM3A_BODY_DAMAGE damage

    pEm    enemy work
    returns 0 for no hit, 1 for a hit and 2 for a kill
 */
static ULONG Bodyatck_ck(ENEMY_WORK* pEm);

/*
    puts a player into the damage routine PL_R0_DAMAGE and sets Damage_cnt
    bit 0x80

    pl     0: the main player, nonzero: the sub-player
    dir    stagger direction, added to PL_R1_DM_STAGGER_0 for Routine_1
 */
static VOID Em3a_Pl_to_dmg(ULONG pl, UCHAR dir);

/*
    puts a player into the death routine PL_R0_DIE

    pl     0: the main player, nonzero: the sub-player
 */
static VOID Em3a_Pl_to_die(ULONG pl);

/*
    spawns the blood_id_tbl[type] effect on a part, turned toward the target:
    attached to the part if the Id has BLOOD_ID_ON_PART, else at its world
    position

    pEm    enemy work
    parts  part index
    type   blood_id_tbl row
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    spawns the blood_id_tbl[Type & EM3A_FIRE_ROW] effect at the part and offset
    in a row of fire_ofs_tbl; with EM3A_FIRE_GROUND it is placed through
    Set_smoke at ground height below the part

    pEm    enemy work
    Type   blood_id_tbl row, with EM3A_FIRE_GROUND
    Tbl    fire_ofs_tbl row
 */
static VOID Set_fire(ENEMY_WORK* pEm, ULONG Type, ULONG Tbl);

/*
    spawns the blood_id_tbl[Type & EM3A_FIRE_ROW] effect at a base position
    plus an offset rotated by the enemy's angles

    pEm    enemy work
    Type   blood_id_tbl row
    pBs    base position
    pOf    offset from the base
 */
static VOID Set_smoke(ENEMY_WORK* pEm, ULONG Type, SVECTOR* pBs, SVECTOR* pOf);

/*
    sets the Atd[0] box: Type 0 standing (800 x 1400, At_h 1000), otherwise the
    wall form (4 x 4, At_h 2000, no Y offset)

    pEm    enemy work
    Type   0: standing, else wall
 */
static VOID Set_schit(ENEMY_WORK* pEm, ULONG Type);

#endif      // EM3A_H
