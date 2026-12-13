/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM24.H
 */
#ifndef EM24_H
#define EM24_H

#include "TYPES.H"

#include <LIBGTE.H>

#include "EM_SUB.H"

#define TYPE_24_SCE_DROP 1           // Type & EM_TYPE_RTN_MASK: Em24_mv0b waits for Sce_free0 before dropping; no room spawns it

#define EM24_ATTR_DISPATCH_LOCK    0x0001  // EM22_FREE.Attribute: search_lv0/lv1 return the player, mv0f skips the leap; cleared at the end of mv0f
#define EM24_ATTR_ATTACK_MOVE      0x0002  // posture: mv08/mv09/mv0a test it to decide whether motion 6 plays first
#define EM24_ATTR_MUTE_SEQ_SOUND   0x0004  // EM_MAIN skips Em_seq_sound (never set)
#define EM24_ATTR_WALL_XZ_DONE     0x0010  // Wall_turning skips the XZ approach
#define EM24_ATTR_WALL_Y_DONE      0x0020  // Wall_turning skips the Y approach
#define EM24_ATTR_DAMAGE_IMMUNE    0x0040  // Em24_damage_ck forces Damage_no 0 (never set)
#define EM24_ATTR_SCA_RESYNC       0x0100  // EM_MAIN skips Sca_ck_em once and resyncs Sca_old_x/z (never set)
#define EM24_ATTR_LEAP_FALLING     0x0200  // Em24_mv0a is in flight; never tested

#ifdef OVL_EM24_S0
#define EM_MAIN  Em224
#define EM_PLDM  Em224_Pldm
#else
#define EM_MAIN  Em124
#define EM_PLDM  Em124_Pldm
#endif

#define EM24_R1_IDLE          0    // Routine_1 of EM_R0_MOVE: look around or wander (Em24_mv00)
#define EM24_R1_CREEP         2    // turn toward the target while creeping (Em24_mv02)
#define EM24_R1_REAR_UP       3    // motion 6 reversed, up from the moving posture (Em24_mv03)
#define EM24_R1_SETTLE        4    // motion 5, then idle (Em24_mv04)
#define EM24_R1_BACKOFF       5    // wait, or back away facing the target (Em24_mv05)
#define EM24_R1_WALK_BACK     6    // walk backwards (Em24_mv06)
#define EM24_R1_TONGUE        8    // tongue attack (Em24_mv08)
#define EM24_R1_CLAW          9    // close attack (Em24_mv09)
#define EM24_R1_LEAP          10   // leap attack (Em24_mv0a)
#define EM24_R1_DROP          11   // wait overhead, then drop (Em24_mv0b)
#define EM24_R1_STALK         12   // advance in stages (Em24_mv0c)
#define EM24_R1_ALERT         14   // motion 4 twice (Em24_mv0e)
#define EM24_R1_SELECT        15   // choose the next move (Em24_mv0f)
#define EM24_R1_CHASE         19   // run at the target (Em24_mv13)
#define EM24_R1_WALK          20   // move toward the target or the route point (Em24_mv14)
#define EM24_R1_SCE_DROPWAIT  23   // scripted drop (Em24_mv17)
#define EM24_R1_HIT_DONE      255  // Routine_1: damage or death already set up

#define EM24_IDLE_LOOK           1    // Routine_2 of Em24_mv00: motion 3
#define EM24_IDLE_LOOK_REV       2    // motion reversed; nothing stores it
#define EM24_IDLE_LOOK_AGAIN     3    // second look
#define EM24_IDLE_WALK           4    // walking
#define EM24_IDLE_LOOPS          2    // Routine_3 of Em24_mv00: looks before walking
#define EM24_CREEP_MOVE          1    // Routine_2 of Em24_mv02: creeping
#define EM24_CREEP_STOP          2    // start the stop motion
#define EM24_CREEP_HOLD          3    // holding
#define EM24_CREEP_HOLD_END      5    // Routine_3 of Em24_mv02: hold frames before Em24_mv0f
#define EM24_REAR_PLAY           1    // Routine_2 of Em24_mv03: playing
#define EM24_SETTLE_PLAY         1    // Routine_2 of Em24_mv04: playing
#define EM24_BACKOFF_WAIT        1    // Routine_2 of Em24_mv05: waiting for a target
#define EM24_BACKOFF_STEP        2    // backing away
#define EM24_BACKOFF_WAIT_END    121  // Routine_3 of Em24_mv05: search frames
#define EM24_BACKOFF_STEP_MAX    32   // Routine_3 of Em24_mv05: past this, restart
#define EM24_WALKBACK_STEP       1    // Routine_2 of Em24_mv06: walking
#define EM24_TONGUE_READY        1    // Routine_2 of Em24_mv08: posture ready
#define EM24_TONGUE_LASH         2    // tongue going out
#define EM24_TONGUE_RETRACT      3    // waiting for the tongue
#define EM24_TONGUE_REACH_BASE   17   // Routine_3 of Em24_mv08 at Tongue_hit_l entry 0
#define EM24_TONGUE_HIT_FIRST    18   // first frame that can hit
#define EM24_TONGUE_HIT_END      26   // frame after the last one
#define EM24_CLAW_START          1    // Routine_2 of Em24_mv09: start the swing
#define EM24_CLAW_STRIKE         2    // swinging
#define EM24_CLAW_HIT_FIRST      2    // Routine_3 of Em24_mv09: first frame that can hit
#define EM24_CLAW_HIT_END        7    // frame after the last one
#define EM24_LEAP_CROUCH         1    // Routine_2 of Em24_mv0a: motion 6 reversed
#define EM24_LEAP_TAKEOFF        2    // start the jump
#define EM24_LEAP_AIM            3    // aiming
#define EM24_LEAP_LAUNCH         4    // leave the ground
#define EM24_LEAP_FLIGHT         5    // in flight
#define EM24_LEAP_DESCEND        6    // coming down
#define EM24_LEAP_LAND           7    // landing motion
#define EM24_DROP_WAIT           1    // Routine_2 of Em24_mv0b and Em24_mv17: waiting overhead
#define EM24_DROP_FALL           2    // first fall motion
#define EM24_DROP_DETACH         3    // reset to floor orientation
#define EM24_DROP_TO_FLOOR       4    // falling
#define EM24_DROP_LAND           5    // landing motion
#define EM24_STALK_RISE          1    // Routine_2 of Em24_mv0c: motion 6
#define EM24_STALK_WALK          2    // walking
#define EM24_STALK_PAUSE         3    // pausing
#define EM24_STALK_PAUSE_END     6    // Routine_3 of Em24_mv0c: pause frames
#define EM24_ALERT_FIRST         1    // Routine_2 of Em24_mv0e: first motion
#define EM24_ALERT_SECOND        2    // second motion
#define EM24_ALERT_SEARCH_FRAME  11   // Routine_3 of Em24_mv0e: searches from this frame
#define EM24_CHASE_STEP          1    // Routine_2 of Em24_mv13: running
#define EM24_WALK_STEP           1    // Routine_2 of Em24_mv14: moving

#define EM24_HIT_SLIDE         1  // Routine_3 of Em24_dm_s and Em24_dm_flame: sliding
#define EM24_HIT_END           2  // motion over
#define EM24_FALL_DETACH_PLAY  1  // Routine_3 of Em24_dm_fall: first motion
#define EM24_FALL_DETACH       2  // leave the surface
#define EM24_FALL_DROP         3  // falling
#define EM24_FALL_LAND_PLAY    4  // landing motion
#define EM24_FALL_GETUP        5  // get up, or stay down when dead
#define EM24_FALL_GETUP_PLAY   6  // getting up
#define EM24_FALL_END          7  // recovered
#define EM24_KNOCK_FALL        1  // Routine_3 of Em24_dm_lf and Em24_dm_lb: falling
#define EM24_KNOCK_LIE         2  // down
#define EM24_KNOCK_GETUP       3  // getting up
#define EM24_DIEF_FALL         1  // Routine_2 of Em24_die_f: first motion
#define EM24_DIEF_FALL_END     2  // first motion over
#define EM24_DIEF_SETTLE       3  // motion 11
#define EM24_DIEF_DONE         4  // shadow set
#define EM24_DIEF_HOLD         5  // holds
#define EM24_DIEB_FALL         1  // Routine_2 of Em24_die_b: falling
#define EM24_DIEB_DONE         2  // shadow set
#define EM24_DIEW_SOUND        1  // Routine_2 of the wall deaths after the fall: death sound
#define EM24_DIEW_COLLAPSE     2  // motion 11

#define EM24_DROPHIT_FALL        1  // Routine_3 of Em24_dm_up: falling
#define EM24_DROPHIT_LAND        2  // landing motion
#define EM24_DROPHIT_GETUP       3  // get up, or stay down when dead
#define EM24_DROPHIT_GETUP_PLAY  4  // getting up
#define EM24_DROPHIT_END         5  // recovered

/*
    probes a point for a blocked position; unused

    pEm       enemy work
    pSv       probe offset from the enemy, in its own frame
    returns   1 when blocked: an SCA wall hit when Get_axis of the super matrix is 0, else
              the point past the ground or ceiling height (stored in EF->Dest_y)
 */
static ULONG Wall_turn_ck(ENEMY_WORK* pEm, SVECTOR* pSv);

/*
    sets the wall-turn destination and Wall_dir_new from the first SCA hit, or from Get_axis
    and Dest_y when there is none; sets SC_AT. unused

    pEm    enemy work
 */
static VOID Wall_turn_init(ENEMY_WORK* pEm);

/*
    steps Pos toward the wall-turn destination and turns toward Wall_dir_new; an arrival on Y
    sets the XZ done bit, not the Y one. unused

    pEm    enemy work
 */
static VOID Wall_turning(ENEMY_WORK* pEm);

/*
    moves Pos to the wall-turn destination plus the rotated corner offset, loads Add_dir
    from Axis_add_tbl and clears SC_AT. unused

    pEm    enemy work
 */
static VOID Wall_turn_end(ENEMY_WORK* pEm);

/*
    checks the walls at an offset ahead; sets Timer2 to that offset's heading quadrant and
    stores each new wall in EF->pSca_dat. unused

    pEm          enemy work
    pFront_pos   probe offset ahead of the enemy, in its own frame
    returns      0x40000000 for no hit; the direction (0-3) of a new wall on the other axis
                 from Timer3; else 0x80000000, plus 0x20000000 for a hit without Id bit 0x200
 */
static LONG Em24_wall_hosei(ENEMY_WORK* pEm, SVECTOR* pFront_pos);

/*
    runs the tongue sequence EF->Tongue_Rno: after a 17-frame delay shows part 22 and drives
    its SA block weights, then hides it and clears Tongue_flg

    pEm       enemy work
    returns   always 0
 */
static ULONG Em24_tongue_move(ENEMY_WORK* pEm);

/*
    shadow callback (pTbefore_func). EF->Kage_Rno 0: scales the shadow by the height above the
    ground. 1 and up: moves it to part 2, sets EM_BE_DYING and SC_AT, then widens it for 112
    frames and recolors it for the first 15. also spawns an effect on part 9 at random (1 in
    32 frames) while Life > 0

    pEm    enemy work
 */
static VOID Shadow_move(ENEMY_WORK* pEm);

/*
    finds a target at sense level 0

    pEm       enemy work returns   G.pEnemy[At_em_no] when At_em_no < 2, or the player when the
    room flags for its distance band are set (both set Sence_lv 1); the player outright under
    EM24_ATTR_DISPATCH_LOCK; 0 when the player is dead or Routine_0 is EM_R0_DEAD (which clears
    Sence_lv) or nothing is sensed
 */
static ENEMY_WORK* Em24_search_lv0(ENEMY_WORK* pEm);

/*
    like Em24_search_lv0 with shorter distance bands, Sence_lv 2 (1 under the dispatch lock)
    and, within 3000, a test of G.Player.Routine_1 instead of room flags

    pEm       enemy work
    returns   the target or 0
 */
static ENEMY_WORK* Em24_search_lv1(ENEMY_WORK* pEm);

/*
    sets nOba to 2 and fills Eff_at_r, Atd[0] and Atd[1]

    pEm    enemy work
 */
static VOID Em24_Atd_set_1(ENEMY_WORK* pEm);

/*
    sets nOba to 3 and fills Eff_at_r and Atd[0..2]

    pEm    enemy work
 */
static VOID Em24_Atd_set_2(ENEMY_WORK* pEm);

/*
    shifts Pos_x/Pos_z so that a foot part stays at its last world position. unused

    pEm       enemy work
    Foot_no   foot index; the part is Foot_no * 4 + 16
 */
static VOID Em24_Foot_set(ENEMY_WORK* pEm, ULONG Foot_no);

/*
    spawns blood effects at random Blood_point_tbl rows, restarts Dm_eff_rtn, then by
    EF->Wep_no recolors the parts and/or starts the spark effect

    pEm         enemy work
    pWb         Wep_blood_tbl row: effect count, row group, effect id, type and zoom
    Front_flg   nonzero picks the Ofs_b rows, zero the Ofs_f rows
    returns     nothing; the function ends without a return
 */
static INT Blood_move(ENEMY_WORK* pEm, WEP_BLOOD* pWb, ULONG Front_flg);

/*
    Dm_eff_func spark effect. With Dm_eff_rtn 0 it installs itself and resets the table
    cursor; each later call spawns the next Spark_tbl group (nothing for a skipped entry) and
    the 16th removes it. the cursor is one static shared by all enemies of this overlay

    pEm    enemy work
 */
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    replaces the EM_BE_HIT_PART_MASK field (gun hit areas) of Be_flg

    pEm    enemy work
    Id     0 PART2, 1 PART1 + PART2, 2 PART1, 3 PART0 + PART1, 4 PART0 (PART0 + PART1 when the
           player's weapon type is ITEM_07 or ITEM_08), 5 none
 */
static VOID Gunarea_chg(ENEMY_WORK* pEm, ULONG Id);

/*
    sets the poly color of the first Num parts

    pEm    enemy work
    Num    number of parts, counted from part 0
    r      red
    g      green
    b      blue
 */
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

/*
    turns away from a wall found 1800 units ahead: adds a step of Spd to Cdir_y (direction
    chosen at first contact); with no wall clears EF->Wall_at

    pEm       enemy work
    Spd       turn step per frame
    Flg       nonzero reverses the turn direction
    returns   1 when a wall is ahead, else 0
 */
static ULONG Em24_Wall_escape(ENEMY_WORK* pEm, SHORT Spd, ULONG Flg);

/*
    sets PARTS_BE_CUT_CK on the first 22 parts; Em24_Die calls it once at death

    pEm    enemy work
 */
static VOID Em24_set_cut_ck(ENEMY_WORK* pEm);

/*
    empty; unused

    pEm    enemy work
 */
static VOID Em24_no_br(ENEMY_WORK* pEm);

/*
    move EM24_R1_IDLE: a target from Em24_search_lv0 goes to mv0e (Sence_lv 1) or mv0f
    (Sence_lv 2); otherwise walks, turning at walls and restarting its motions at random

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_CREEP: turns toward the target while moving at quarter speed for one motion,
    plays motion 4 for 5 frames, then goes to mv0f

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_REAR_UP: plays motion 6 in reverse while turning toward the target, then goes
    to mv05

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_SETTLE: plays motion 5 once, then goes to mv00

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_BACKOFF: without a target, waits in motion 4 for Em24_search_lv0 (mv04 after
    121 frames). With one, steps backward while turning toward it: more than 0x200 off goes to
    mv13 (the unset turn step is then read, and a zero there picks mv02 instead); aligned goes
    to mv02; restarts when Routine_3 passes EM24_BACKOFF_STEP_MAX

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_WALK_BACK: plays motion 1 in reverse with its root speed; with At_cnt clear and
    the player within 2000, goes to mv09 if roughly facing the target, else mv02. Goes to mv0f
    at motion frame 0x2E

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_TONGUE, tongue attack: goes to mv0f if the tongue is taken, else runs it while
    turning to the target; on frames 18-25 from the start of the move one facing hit within
    Tongue_hit_l reach damages the player

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_CLAW, close attack: moves in while turning; on attack frames 2-6 one hit
    (facing, within 2800) damages the player. Goes to mv0f when the motion ends

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_STALK: plays motion 6 from frame 5, then walks toward the target; goes to mv0f
    under 2500; when the walk motion ends goes to mv00 beyond 8000 or to mv0f under 2000

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_ALERT: plays motion 4 twice, then goes to mv04; from the 11th frame, goes to
    mv0f as soon as Em24_search_lv1 finds a target

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_CHASE: moves forward turning toward the target; goes to mv0f when the motion
    ends, to mv14 beyond 4000, to mv09 within 2000 with At_cnt clear

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv13(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_WALK: moves toward the target or the Dest_x/z route point, steering off
    sustained scenery contact; goes to mv0f within 2200, to mv00 when Timer0 reaches 180 (it
    counts twice per frame once contact has lasted 6 frames)

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv14(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_SCE_DROPWAIT: like Em24_mv0b but always waits for Sce_free0, with
    EM_TYPE_SCE_FLG set while waiting

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv17(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    per-frame entry: updates the route, then unless stopped ticks the counters, dispatches by
    Routine_0, applies hit areas and super-matrix rotation, runs the tongue, sound and damage
    effect, and does the enemy and scenery collision checks

    pEm    enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    Routine_0 EM_R0_INIT: initializes the enemy: random life (table by SYS_WESTERN_VER and
    SYS_EASY_MODE, lowered by 40 or 30 when COMMON_FLG_164 is set), EM_PLDM into
    G.pPldamage_Em[20], neck, tongue part, work fields, shadow, initial Routine_1 by Type &
    EM_TYPE_RTN_MASK, and hit boxes and orientation by the placement field (EM_TYPE_PLACE_*)

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_MOVE: dispatches to Em24_mv by Routine_1

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_LEAP, leap attack: jumps toward the target; in flight (motion frames 11-14) one
    close, roughly frontal hit takes 80 or 100 life, leaving at least 40 unless it kills.
    Goes to mv0f after landing

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Dm_eff_func for the leap hit: every other call spawns an effect on the player at the next
    of four offsets rotated by G.Player.Timer0 << 11; removes itself after 7 calls

    pEm    enemy work
 */
static VOID Dm_eff_bite_blood(ENEMY_WORK* pEm);

/*
    move EM24_R1_DROP: waits for its trigger (Sce_free0 for TYPE_24_SCE_DROP, else
    Sence_lv 2 or a target from Em24_search_lv0), then drops, resets the super matrix, lands
    at y 0 and goes to mv00

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM24_R1_SELECT, move selector: picks the next move from distance, angle, cooldown and
    chance (mv0e if the target is dead) and runs it in the same frame

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_DAMAGE: on a new hit saves the weapon number, targets the player with
    Sence_lv 2, frees an owned tongue and calls Em24_damage_ck (a nonzero Damage_no also clears
    EM_BE_DYING, EM_BE_FALLING, SC_AT and some Attribute bits); then runs Em24_dm[Damage_no]

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no from the weapon number and relative heading (5 when pSca_dat is set or the
    enemy is above ground, 0 when immune); weapons 10 and 17 also set or clear
    DAMAGE_FLG_HIT_FRONT from the heading. An unlisted weapon number leaves Damage_no as it
    was; state 2 is never chosen here

    pEm    enemy work
 */
static VOID Em24_damage_ck(ENEMY_WORK* pEm);

/*
    picks the next move after a damage reaction, by distance and whether the target faces
    this enemy

    pEm    enemy work
 */
static VOID Em24_damage_after_ck(ENEMY_WORK* pEm);

/*
    damage state 0: restores Tmp_routine with a hit sound and blood and runs that move at
    once; goes to death if Life < 0

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 1: turns once, by up to 0x80, toward the target's heading (its reverse
    without DAMAGE_FLG_HIT_FRONT) and slides along the target's heading while decelerating,
    then picks a move or dies

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_dm_s(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 2: knocked along X or Z by the Timer3 direction. Falls while the next step
    stays above y 0 (otherwise Pos_y = Ground); once Pos_y reaches Ground_y, restores the
    floor hit boxes and gets up. With Life < 0 it then increments Routine_2 instead

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_dm_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 3 (headings differ): turns once, by up to 0x80, toward the reverse of the
    target's heading and is pushed along the target's heading in motion 9, holds Timer0 frames,
    then recovers. With Life < 0 it increments Routine_2 and restarts at Routine_3 RNO_INIT

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_dm_lf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 4 (headings match): turns once, by up to 0x80, toward the target's heading
    and is pushed along it in motion 0x0A, then plays motion 5 in reverse and picks a move.
    With Life < 0 it instead increments Routine_2 and restarts at Routine_3 RNO_INIT

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_dm_lb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 6 (weapons 10 and 17): same steps as Em24_dm_s

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_dm_flame(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 5: falls to Ground_y, restores the floor hit boxes and gets up; with
    Life < 0 it increments Routine_2 instead (used by Em24_die_wall_v)

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_dm_up(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no to the death state: 5 when pSca_dat is set or above ground, else 1 if the
    player's heading is within 0x400 of this enemy's, else 0

    pEm    enemy work
 */
static VOID Em24_die_ck(ENEMY_WORK* pEm);

/*
    Routine_0 EM_R0_DIE: on entry marks the enemy dead and picks the state with Em24_die_ck;
    then runs Em24_die[Damage_no]

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death state 0: frees the tongue (whichever enemy holds it), plays motion 0x14, then
    motion 0x0B, then starts the spreading shadow

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_die_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death state 1: plays motion 0x15, then starts the spreading shadow

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_die_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death state 5: falls with Em24_dm_up, then plays motion 0x0B and starts the spreading
    shadow

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em24_die_wall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage callback: dispatches through Em24_pldm_tbl by Routine_1; the table is empty

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    converts a part-space offset to a world position and spawns an effect there. unused

    pEm        enemy work
    Id         effect id
    Type       effect type
    Zoom       effect scale
    Cdir_y     effect direction
    Parts_no   part whose world matrix is used
    pSvec      offset in that part's frame
 */
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    spawns an effect attached to a part

    pEm        enemy work
    Id         effect id
    Type       effect type
    Zoom       effect scale
    Cdir_y     effect direction
    Parts_no   part the effect is attached to
    pSvec      offset in that part's frame
 */
static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    gets the signed angle from the enemy's heading to the player

    pEm       enemy work
    returns   angle, -0x7FF to 0x800
 */
static LONG Get_dir_pl(ENEMY_WORK* pEm);

#endif      // EM24_H
