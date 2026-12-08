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

#include "DEF\TYPES.H"

struct tagEM3A_FREE
{
    UCHAR Target_pl;        // 0 = target G.Player, nonzero = target the sub-player
    SCHAR Wing_free;  // wing-flap free-countdown used by the wing routine
    SHORT Fwing_ang;        // front-wing flap angle
    SHORT Bwing_ang;        // back-wing flap angle
    UCHAR Wroutine_0;       // wing-motion routine step (wing_move_tbl index)
    UCHAR Wroutine_1;       // wing-motion sub-state
    UCHAR Jump_flg;         // jump/launch-in-progress flag
    UCHAR Wing_flg;         // &1 wings flying; &0x80 runs the wing_move_tbl routine
    UCHAR Fly_type;         // current flight-pattern selector
    SCHAR Turn_rate;  // turn-rate limit while flying
    UCHAR Rno1_stk;         // saved Routine_1
    UCHAR Rno2_stk;         // saved Routine_2
    UCHAR Rno3_stk;         // saved Routine_3
    UCHAR Dmg_set;          // damage-reaction pending flag
    UCHAR Wall_ok;          // landing-on-wall allowed flag
    UCHAR On_wall;          // currently clinging to a wall flag
    UCHAR Catch_ok;         // catch-attack allowed flag
    UCHAR Atck_ok;          // attack allowed flag
    UCHAR No_catch;         // catch-attack-cooldown counter
    UCHAR Esc_limit;        // escape-attempt limit
    UCHAR Dmg_free;         // no access found in EM3A.C
    SCHAR Burn_cnt;   // wing burn level: starts at 30, lowered by burning, picks the wing colour; 0 = burnt out
    UCHAR Fire_cnt;         // fire/burn-effect frame counter
    UCHAR Kage_routine;     // shadow-draw routine selector
    UCHAR No_fire;          // fire/burn-immunity counter
    UCHAR Biri_cnt;         // electric-shock reaction counter
    SHORT Spdx_stk;         // saved Spd_x
    SHORT Spdy_stk;         // saved Spd_y
    SHORT Spdz_stk;         // saved Spd_z
    UCHAR Old_dmg;          // saved Routine_1 at the time of the last damage
    UCHAR No_snd;           // "sound already played" suppression flag
    SHORT Em_keep;          // saved value kept across routine steps (e.g. climb height)
    SHORT Posx_stk;         // Pos_x saved at take-off, compared to detect the bat stuck in place
    SHORT Posz_stk;         // Pos_z saved at take-off, compared to detect the bat stuck in place
    UCHAR Stuck_cnt;        // consecutive attempts that ended near the saved position
    UCHAR Wait_short;       // when nonzero, the next Timer0 wait in Em3a_Move_taiki is a fixed 20 frames
};

// bits of tagPARTS_W.Be_flg (JOINT.H) used by this overlay, as read by ko_joint_trans2 (JOINT.C)
#define EM3A_PARTS_BE_SIZE_SCALE  (1UL << 10)  // scale the part's draw matrix by its Size_x/y/z; set on parts 3-6 by Em3a_dmg_fire20 (when Burn_cnt is 0), on parts 0-12 by Em3a_Die_H2SO4 and, inside the literal 0x44A, on part 2 by Em3a_Die_gnml
#define EM3A_PARTS_BE_HIDDEN      (1UL << 14)  // do not draw the part; set at init on parts 13-16, the source of the model data Em3a_dmg_fire20 copies over parts 3-6
#define EM3A_PARTS_BE_RYU         (1UL << 4)   // draw with the Ryu_Parts sorts and run Parts_ryu; set on part 1 by Em3a_Die_H2SO4

// Type argument of Set_fire and Set_smoke
#define EM3A_FIRE_ROW     0x7F        // blood_id_tbl row
#define EM3A_FIRE_GROUND  (1 << 7)    // Set_fire: spawn through Set_smoke at ground height

#ifdef OVL_3B
#define EM_MAIN     Em23a
#define PLDAMAGE_EM Pldamage_Em23a
#else
#define EM_MAIN     Em13a
#define PLDAMAGE_EM Pldamage_Em13a
#endif

#ifdef LOCALE_JA_JP
#define EM3A_SUCK_DAMAGE  1    // life taken by each hold tick in Em3a_Mv_atck10, also counted off Timer3
#define EM3A_BODY_DAMAGE  14    // life taken by the body attack
#else
#define EM3A_SUCK_DAMAGE  3    // life taken by each hold tick in Em3a_Mv_atck10, also counted off Timer3
#define EM3A_BODY_DAMAGE  20    // life taken by the body attack
#endif

/*
    per-frame enemy-overlay entry point, idle while STOP_ENEMY_MOVE is
    set: counts down the damage and flame timers, dispatches Routine_0, animates
    the wings, emits shock sparks while Biri_cnt runs, picks Be_flg bits for
    airborne or grounded and runs the Oba and Sca collision checks
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    set up a spawn: clear the work area, life 150 (100 in easy mode), shadow,
    hit box, hidden parts 13-16 and wings; start waiting, or clinging to a
    wall when Type bit 0x10 is set; register the player-damage handler
*/
static VOID Em3a_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    choose the target, run the Routine_1 move and save its routine numbers and
    speeds for Em3a_dmg_nml to restore; Room_enemy_flg bit 0x20 holds off the
    grab for 60 frames
*/
static VOID Em3a_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stand for 30-61 frames (20 when Wait_short is set), then go to
    Em3a_Move_select
*/
static VOID Em3a_Move_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    pick the next move: beyond 6000 from the target (or while No_catch runs) a
    walk or turn with the flight attack enabled; closer, a turn or threat
    display with the mid-air grab enabled. Without wings the far choice is
    walk2 and the near one a turn. Fly_type is 0 beyond 10000, 1 for the rest
    of the far case and 2 when near
*/
static VOID Em3a_Move_select(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unless Type bit 0 is set, switch to the escape turn when Dmg_set is set and
    the wings remain
*/
static VOID Ck_esc_set(ENEMY_WORK* pEm);

/*
    run the flight step, advance the motion and play its sequence sounds
*/
static VOID Em3a_Move_fly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    take off: rise with growing upward speed until Spd_y passes the Fly_type
    threshold in fly_spd_tbl, then set the forward speed and go to the arc step;
    the first frame saves the take-off x/z and raises ground smoke
*/
static VOID Em3a_Mv_fly00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawn six smoke effects on the ground around the enemy
*/
static VOID Set_under_smoke(ENEMY_WORK* pEm);

/*
    flight arc with Timer0 as gravity: with Atck_ok, each frame until a body
    attack connects, steer at the target and test for one. Near the apex it
    can switch to the wall move (Wall_ok and a wall contact) or grab the main
    player (Catch_ok); once falling close to the ground it goes to
    Routine_2 2. Also used by the knock-back, burning and death falls
*/
static VOID Em3a_Mv_fly10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    touch down: snap to the ground, hop once more while slowing forward, and
    go to Routine_2 3 on the second landing
*/
static VOID Em3a_Mv_fly20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    pause 15-30 frames on the ground, then reselect a move (walk2 if the player
    is dead); the escape check runs every frame
*/
static VOID Em3a_Mv_fly30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the grab-attack step
*/
static VOID Em3a_Move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    start the grab on the main player: switch the player to Routine_0 5 with
    this enemy's motion data and set the approach speed
*/
static VOID Em3a_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    close in during the opening motion, then cling and bob, taking EM3A_SUCK_DAMAGE life
    every fourth frame (Pl_life_down may scale the amount lost), until 20 frames with a
    button press or hold ticks totalling 20 EM3A_SUCK_DAMAGE end the grab, or the player
    dies
*/
static VOID Em3a_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    let go: spin while backing off and falling; after landing reselect a move,
    waiting 30 frames first when the wings are gone, and hold off the next grab
*/
static VOID Em3a_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turn toward the target (away if it is dead) in bursts with pauses, for up
    to 60 frames or until facing it, then go to newfly, or walk2 without wings
    or with the main player dead; without wings it can also grab on contact
*/
static VOID Em3a_Move_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk-family steering shared by Em3a_Move_walk and Em3a_Move_walk3: route to
    the main player with Root_ck, turn toward Dest (away if the player is dead),
    sway and step forward; Kan and Seq are unused
 */
static VOID Em3a_steer_update(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk for Timer0 frames (half the target distance / 50), or until the
    never-assigned local dir reads 0; then advance Fly_type and go to newfly,
    or back to move select if the target is still in the far band Fly_type
    names. Fly_type 1 ending in newfly swaps the flight attack for the grab
*/
static VOID Em3a_Move_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turn to the quarter heading nearest to directly away from the target, then
    launch newfly with wall landing allowed
*/
static VOID Em3a_Move_escturn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the wall step
*/
static VOID Em3a_Move_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switch to the wall hit box and play the wall-landing motion; when it ends,
    set EM_BE_FALLING, move 783 forward, tilt 0x400 onto the wall and go to the
    cling step
*/
static VOID Em3a_Mv_wall00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    cling to the wall for 135-165 frames or until Dmg_set is raised
*/
static VOID Em3a_Mv_wall10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    drop off the wall, spinning and untilting; on landing restore the standing
    hit box and go to the wait move, or to Routine_2 2 when Routine_0 is not 1
    (burn-away after Em3a_dmg_fire30)
*/
static VOID Em3a_Mv_wall20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    threat display: rise to 783 above the ground, bob for six half cycles with
    smoke from the second on, then descend and go to move select
*/
static VOID Em3a_Move_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk toward the main player along Root_ck points with random pauses, going
    to the turn move when Timer0 runs out; grab on contact unless No_catch or
    Room_enemy_flg bit 0x20 blocks it
*/
static VOID Em3a_Move_walk2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the spawn-on-wall step; its last step is Em3a_Mv_wall20
*/
static VOID Em3a_Move_wallset(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    place a wall-spawned enemy: move 783 forward and tilt it onto the wall
*/
static VOID Em3a_Mv_wallset00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    cling until Sce_free0 is nonzero or Dmg_set is raised
*/
static VOID Em3a_Mv_wallset10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the second flight pattern (take-off, swoop, touch down, run-out),
    advance the motion and play its sequence sounds
*/
static VOID Em3a_Move_newfly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    swoop: like Em3a_Mv_fly10, but after the apex it reverses gravity past the
    saved height Em_keep and then sinks at a constant speed; the height test
    compares Pos_y with a ground-relative value. Wall and grab checks apply
    only in the first two phases
*/
static VOID Em3a_Mv_newfly10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    after landing, run forward for up to 15 frames or until a wall, pause, then
    reselect a move (walk2 if the player is dead); the third landing in a row
    within 800 in x and z of the take-off point starts walk3
*/
static VOID Em3a_Mv_newfly30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk with Em3a_steer_update for 450 frames, or until the target is within
    1700, then return to move select; entered from Em3a_Mv_newfly30 after three
    landings near the take-off point
 */
static VOID Em3a_Move_walk3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the damage reaction for the damage type in Routine_1 (1-19)
*/
static VOID Em3a_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    light hit reaction: blood or fire effect and cry, escape check, then restore
    the saved move routine and speeds and run it in the same frame
*/
static VOID Em3a_dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    raise Dmg_set when hit on a wall, or, with wings and Esc_limit left, when
    life is below Esc_limit thirds of full life (using up one Esc_limit)
*/
static VOID Esc_dmg_ck(ENEMY_WORK* pEm);

/*
    run the knock-down step and save the speeds
*/
static VOID Em3a_dmg_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy hit, with a cry: on the ground, twitch the wings and return to the
    wait move; on a wall, react as Em3a_dmg_nml; in the air, bleed, play the
    cry a second time unless No_snd is set and start a knock-down fall
*/
static VOID Em3a_dmg_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    set up a hit fall in the arc step: no forward speed, vertical speed taken
    from the saved Spdy_stk (40 if that is upward, i.e. negative), gravity 40,
    heading turned up to 0x100 away from the target, attacks and wall landing
    disabled, and the escape check
*/
static VOID Dmg_ftl00_0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    add blood on part 0 or 1, then react as Em3a_dmg_nml
*/
static VOID Em3a_dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Em3a_dmg_ftl00 with an extra blood effect on its first frame, then the
    knock-down steps
*/
static VOID Em3a_dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the burning step and save the speeds
*/
static VOID Em3a_dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire hit: without wings, change the damage type to 7; otherwise lower
    Burn_cnt by 15, darken the wing parts once it is 0, and go to the grounded
    burn, wall drop or burning fall step
*/
static VOID Em3a_dmg_fire00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Em3a_Mv_fly10 fall with a flame on a random part each frame
*/
static VOID Em3a_dmg_fire10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on the ground, flap while stepping the sizes of parts 3-6 down (drawn scaled
    only when Burn_cnt is 0); then, if burnt out, copy the model data of parts
    13-16 over them and clear Wing_flg, else keep burning 16 frames; return to
    move select
*/
static VOID Em3a_dmg_fire20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Em3a_Mv_wall20 drop with a flame on a random part each frame
*/
static VOID Em3a_dmg_fire30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid hit: Em3a_dmg_ftl00 with two extra effects on its first frame, then the
    knock-down steps
*/
static VOID Em3a_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric hit: Em3a_dmg_ftl00 plus 20 frames of sparks, then the knock-down
    steps
*/
static VOID Em3a_dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the second burning step and save the speeds
*/
static VOID Em3a_dmg_fire2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    weaker fire hit: lower Burn_cnt by 6; while it stays above 0 or without
    wings, add a flame (at most every 15 frames) and react as Em3a_dmg_nml;
    once burnt out, darken the wing parts and branch as Em3a_dmg_fire00
*/
static VOID Em3a_dmg_fire200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the death routine for the damage type in Routine_1 and set the enemy's
    dead flag
*/
static VOID Em3a_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the plain death step
*/
static VOID Em3a_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death blood and cry; on the ground start the final motion at once, else
    start a fall (leaving the wall first)
*/
static VOID Em3a_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fall with Em3a_Mv_fly10
*/
static VOID Em3a_Die_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    snap to the ground and play the death motion, then enter the dead state
*/
static VOID Em3a_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plain death with extra blood; unless the damage type is 9 with Damage_no 3
    or more, part 2 is thrown off with effects (and for types 9, 17 and 19 the
    body is tinted)
*/
static VOID Em3a_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the burning death step
*/
static VOID Em3a_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawn flames, darken parts 0-12, then start the plain death
*/
static VOID Em3a_Die_fire00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid death: effects, tint and size scaling on parts 0-12 and Parts_ryu on
    part 1, then the plain death; while Wing_flg is nonzero, each of parts 3-6
    shrinks by 0x40 a frame as long as its Size_x is above 0xC00
*/
static VOID Em3a_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric death: blood, 45 frames of sparks and a body tint, then the plain
    death
*/
static VOID Em3a_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 4 handler; the body is empty
*/
static VOID Em3a_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dead state: the first call sets EM_BE_DYING and EM_BE_OBJ_INTERACT and clears Room_enemy_flg
    bit 0x20; every call updates the shadow
*/
static VOID Em3a_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    recolour the shadow quads, then widen them over 90 frames
*/
static VOID Em3a_kage_move(ENEMY_WORK* pEm);

/*
    player-side handler for this enemy's grab, called with the player work:
    start, held (random blood and vibration) and, once the enemy sets Routine_1
    3, the release motion that returns control; a nonzero Routine_2 plays a
    sound once
*/
VOID PLDAMAGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    set the rotation of part No & 0x3F to (-Rx, -Ry) and of the part two above
    to (Rx, Ry); bit 0x40 of No skips the first and bit 0x80 the second
*/
static VOID Wing_set(ENEMY_WORK* pEm, ULONG No, SHORT Rx, SHORT Ry);

/*
    while Fire_cnt runs, flame the winged enemy every other frame; while
    Wing_flg bit 0x80 is set, run the wing routine Wroutine_0
*/
static VOID Em3a_Wing(ENEMY_WORK* pEm);

/*
    flap parts 3-6 for 12 frames, then stop the wing routine
*/
static VOID Em3a_Wing_dmg(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    flap parts 3-6 until Wing_flg bit 0x80 is cleared elsewhere
*/
static VOID Em3a_Wing_cont(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    flap parts 3 and 4 only through one stroke up and down, then stop the wing
    routine; no code here sets Wroutine_0 to select it
*/
static VOID Em3a_Wing_right(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    step the wing angle between -0x100 and 0x300 by 0x200 a frame, using the
    same value for Fwing_ang and Bwing_ang
*/
static VOID Wing_fast_main(ENEMY_WORK* pEm, EM3A_FREE* pFp);

/*
    set Target_pl and return the target: the sub-player when STAT_SUB_PLAYER is
    set, the top two bits of L_spl are 01 and its distance is below L_pl,
    otherwise the main player
 */
static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm);

/*
    return 1 if the player (Pl set: the sub-player) is nearer than Range, within
    Dir of the heading, alive and without Damage_cnt bit 0x80, else 0
*/
static ULONG Touch_ck_main(ENEMY_WORK* pEm, ULONG Pl, LONG Range, SHORT Dir);

/*
    body attack: hit the main player, else the sub-player, if touching, for
    EM3A_BODY_DAMAGE damage; return 0 for no hit, 1 for a hit and 2 for a kill
*/
static ULONG Bodyatck_ck(ENEMY_WORK* pEm);

/*
    put the player (pl set: the sub-player) into Routine_0 2 with Routine_1
    dir + 2 and set Damage_cnt bit 0x80
*/
static VOID Em3a_Pl_to_dmg(ULONG pl, UCHAR dir);

/*
    put the player (pl set: the sub-player) into Routine_0 3
*/
static VOID Em3a_Pl_to_die(ULONG pl);

/*
    spawn the blood_id_tbl[type] effect on part parts, turned toward the target:
    attached to the part if Id bit 0x80 is set, else at its world position
*/
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    spawn the blood_id_tbl[Type & EM3A_FIRE_ROW] effect at the part and offset in row Tbl
    of fire_ofs_tbl; with Type bit 0x80 it is placed through Set_smoke at ground
    height below the part
*/
static VOID Set_fire(ENEMY_WORK* pEm, ULONG Type, ULONG Tbl);

/*
    spawn the blood_id_tbl[Type & EM3A_FIRE_ROW] effect at pBs plus pOf rotated by the
    enemy's angles
*/
static VOID Set_smoke(ENEMY_WORK* pEm, ULONG Type, SVECTOR* pBs, SVECTOR* pOf);

/*
    set the Atd[0] box: Type 0 standing (800 x 1400, At_h 1000), otherwise the
    wall form (4 x 4, At_h 2000, no Y offset)
*/
static VOID Set_schit(ENEMY_WORK* pEm, ULONG Type);

#endif // EM3A_H
