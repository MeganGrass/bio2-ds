/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2B.H
 */
#ifndef EM2B_H
#define EM2B_H

#include "TYPES.H"

#include <LIBGTE.H>
#include "EM_SUB.H"

// entry names; OVL_2E selects the second copy of this overlay
#ifdef OVL_2E
#define Em12b       Em22b
#define Em12b_Pldm  Em22b_Pldm
#endif

// life taken by the attacks
#ifdef LOCALE_JA_JP
#define EM2B_CLAW_DAMAGE  15    // two-hand swipe
#define EM2B_DASH_DAMAGE  15    // dash
#else
#define EM2B_CLAW_DAMAGE  25    // two-hand swipe
#define EM2B_DASH_DAMAGE  30    // dash
#endif

#define EM2B_ATTR_DASH     0x01  // EM2B_FREE.Attribute: dash attack running; no hit-reaction roll in Em2b_damage_ck
#define EM2B_ATTR_AIM_CK   0x02  // enables the aimed-shot check in Em12b; set at spawn, never cleared
#define EM2B_ATTR_DEAD     0x04  // death scene started; stops the chest morph
#define EM2B_ATTR_HOLD     0x08  // the player was killed by a grab; the grab draws the player in instead of damaging

#define EM2B_R1_WAIT      0  // Routine_1 of EM_R0_MOVE: idle (Em2b_taiki)
#define EM2B_R1_WALK      1  // walk (Em2b_walk)
#define EM2B_R1_SWIPE     2  // swipe (Em2a_att_t)
#define EM2B_R1_DOUBLE    3  // double swipe (Em2a_att_w)
#define EM2B_R1_DASH      4  // dash attack (Em2b_dash)
#define EM2B_R1_GRAB      5  // grab (Em2a_att_t2)
#define EM2B_R1_WHERE     6  // after the player's death (Em2a_where)
#define EM2B_R1_CRITICAL  7  // kill set-up (Em2a_critical)
#define EM2B_R1_OPENING   8  // opening (Em2a_opening)

#define EM2B_PLDM_KILL   0    // Routine_1 of PL_R0_EM_DAMAGE: Em2b_pl_die
#define EM2B_PLDM_KNOCK  1    // Em2b_pl_dm_f
#define EM2B_PLDM_SLIDE  2    // Em2b_pl_dm_b
#define EM2B_DM_LATCHED  255  // Routine_1 after Em2b_Damage has seen the hit

#define EM2B_SWIPE_PLAY    1  // Routine_2 of Em2a_att_t: swiping
#define EM2B_SWIPE_END     2  // ends the swipe
#define EM2B_DOUBLE_PLAY   1  // Routine_2 of Em2a_att_w: swiping
#define EM2B_DOUBLE_END    2  // ends the double swipe
#define EM2B_DASH_RUN      1  // Routine_2 of Em2b_dash: dashing
#define EM2B_GRAB_REACH    1  // Routine_2 of Em2a_att_t2: reaching
#define EM2B_GRAB_THROW    2  // has hold of the player
#define EM2B_CRIT_DRAW     1  // Routine_2 of Em2a_critical: draws the player in
#define EM2B_CRIT_WAIT     2  // waits, then swipes
#define EM2B_OPEN_WAIT     1  // Routine_2 of Em2a_opening: waits for Sce_free0 1
#define EM2B_OPEN_PLAY     2  // motion 10 up to frame 16
#define EM2B_OPEN_REST     3  // rest of motion 10
#define EM2B_OPEN_DELAY    4  // waits 6 updates
#define EM2B_OPEN_REVERSE  5  // motion 10 reversed

#define EM2B_DMF_PLAY  1  // Routine_3 of Em2b_dm_f: flinching
#define EM2B_DMF_END   2  // starts walking
#define EM2B_DMB_END   1  // Routine_3 of Em2b_dm_b: starts walking

#define EM2B_DEAD_WAIT       1  // Routine_2 of Em2b_dead: waits for Sce_free1 2 and 3
#define EM2B_DEAD_CUT1       2  // first camera cut
#define EM2B_DEAD_CUT2_INIT  3  // sets up the second cut
#define EM2B_DEAD_CUT2       4  // second cut
#define EM2B_DEAD_CUT3_INIT  5  // sets up the third cut
#define EM2B_DEAD_CUT3       6  // third cut
#define EM2B_DEAD_EXPLODE    7  // blows the enemy apart
#define EM2B_DEAD_SCATTER    8  // parts fly until the voice ends
#define EM2B_DEAD_RESTORE    9  // restores the room on Sce_free1 4

#define EM2B_KILL_START  1  // Routine_2 of Em2b_pl_die: starts motion 0
#define EM2B_KILL_PLAY   2  // plays it

#define EM2B_KNOCK_SLIDE           1   // Routine_2 of Em2b_pl_dm_f: sliding
#define EM2B_KNOCK_DOWN_INIT       2   // starts motion 4
#define EM2B_KNOCK_DOWN            3   // motion 4
#define EM2B_KNOCK_END             4   // returns control
#define EM2B_KNOCK_WALL_INIT       5   // hit a wall: starts motion 1
#define EM2B_KNOCK_WALL            6   // motion 1
#define EM2B_KNOCK_WALL_DOWN_INIT  7   // starts motion 5
#define EM2B_KNOCK_WALL_DOWN       8   // motion 5 reversed, mashed out of
#define EM2B_KNOCK_GETUP_INIT      9   // starts motion 2
#define EM2B_KNOCK_GETUP           10  // motion 2
#define EM2B_KNOCK_RECOVER         11  // the player's own motion, reversed

#define EM2B_SLIDE_MOVE       1  // Routine_2 of Em2b_pl_dm_b: sliding
#define EM2B_SLIDE_RISE_INIT  2  // starts motion 2
#define EM2B_SLIDE_RISE       3  // motion 2
#define EM2B_SLIDE_RECOVER    4  // the player's own motion, reversed

typedef struct EM2B_FREE
{
    ULONG Rno_bak;           // Routine_0..3 word of the last update; Mot_play_init compares it to restart motions
    USHORT Attribute;        // EM2B_ATTR_*
    SCHAR Breast_Rno;        // chest morph step, 0-4
    SCHAR Dm_wep;            // weapon that caused the current damage, from Routine_1
    CODE_PTR Dm_eff_func;    // damage effect, called each update while set
    CODE_PTR At_eff_func;    // attack effect, called each update while set; only ever cleared
    UCHAR Dm_eff_rtn;        // damage effect step
    SCHAR At_eff_rtn;        // cleared at init, not used
    SCHAR At_wait;           // attack cooldown, frames
    SCHAR Old_dir;           // low byte of the previous Em2b_walk bearing to the player
    SHORT Pold_x;            // previous part x, for Em2b_att_ck2
    SHORT Pold_z;            // previous part z, for Em2b_att_ck2
    SHORT Bak_x;             // spawn position x, saved during the death scene
    SHORT Bak_z;             // spawn position z, saved during the death scene
    USHORT Escape_cnt;       // frames since the last hit; Em2b_walk starts a dash above 220
    UCHAR Fire_light_flg;    // nonzero: Em2b_fire_light_set runs each update
} EM2B_FREE;

typedef struct PARTS_FLY
{
    USHORT Parts_no;    // flying part
    SHORT Dir_y;        // flight direction, added to Cdir_y
    SHORT Spd;          // horizontal speed
    SHORT Add;          // added to Spd each frame
    SHORT Spd_y;        // vertical speed
    SHORT Timer;        // frames since the last bounce, drives the gravity
    SHORT Cdirspd;      // spin speed added to Cdir_z
    SHORT Cdiradd;      // added to Cdirspd each frame, the bounce spin
    SHORT Cflg;         // 1 while Cdir_z is in 0x400..0xBFF
    SHORT Smoke_flg;    // 1: Em2b_parts_smoke spawns smoke on the part
} PARTS_FLY;

#define EF(p) ((EM2B_FREE*)((CHAR*)(p)->Free + 4))  // this overlay work area, 4 bytes into ENEMY_WORK.Free

/*
    overwrites light 2 of the current cut with the flame light above the enemy,
    brighter and longer-ranged on the frames when G.Cbuf_id is nonzero; called
    from Em12b while Fire_light_flg is set

    pEm  enemy work
 */
static VOID Em2b_fire_light_set(ENEMY_WORK* pEm);

/*
    per-frame update: steers toward the player (Root_ck). unless STOP_EM is set:
    counts down Damage_cnt and sets or clears its bit 7 by whether G.Player.Type
    is 0x11. a STAT_TAMA_CK request that passes Tama_ck_i is consumed, and starts
    the death routine if EM_TYPE_SCE_FLG is clear, KEY_AIM_FIRE is held and the
    player's heading is within 300 of the enemy. then clears Sce_free3 and runs
    Routine_0, the chest morph (until EM2B_ATTR_DEAD), flame light, sound, effect
    callbacks and collision. sets Sce_free2 once Life is below 20000, floors Life
    at 10000 and steps the At_wait and Escape_cnt timers

    pEm  enemy work
 */
VOID Em12b(ENEMY_WORK* pEm);

/*
    EM_R0_INIT: registers the player-damage handler, starts the opening
    routine, sets Life to 20000 plus Em2b_life (Em2b_life_easy when SYS_EASY_MODE
    is clear), the timers and hit box, and creates the flames and shadow

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2b_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_MOVE: runs the break and move handlers for Routine_1, then calls
    Mot_play_init so a changed routine restarts its motion, and saves the routine
    word

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2b_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle break: does nothing

    pEm  enemy work
 */
static VOID Em2b_taiki_br(ENEMY_WORK* pEm);

/*
    idle: while Routine_2 is RNO_INIT, poses frame 10 of motion 5 every update

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2b_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk break: does nothing

    pEm  enemy work
 */
static VOID Em2b_walk_br(ENEMY_WORK* pEm);

/*
    walks (motion 1) toward the destination and picks the next routine by
    distance, direction, cooldown, the player's life and random rolls: a swipe,
    the double swipe or the dash; Em2a_where once the player's Life is negative.
    sets Sce_free3 while L_pl is above 2800

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2b_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    swipe break: does nothing

    pEm  enemy work
 */
static VOID Em2a_att_t_br(ENEMY_WORK* pEm);

/*
    swipe (motion 2, part 10), 15 damage: at frame 20 goes on to the grab
    Em2a_att_t2 if it hit and the living player is still in reach, or if
    EM2B_ATTR_HOLD is set; with HOLD it also draws the hit player in

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_att_t(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    double swipe break: does nothing

    pEm  enemy work
 */
static VOID Em2a_att_w_br(ENEMY_WORK* pEm);

/*
    double swipe (motion 4, parts 10 and 16), EM2B_CLAW_DAMAGE damage: a surviving
    player is pushed back; a kill sets EM2B_ATTR_HOLD and game over and switches
    to Em2a_critical. goes back to walking if a player with Life above 80 has
    L_pl above 2900 in frames 10..12, or at frame 30 when nothing has hit

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_att_w(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dash break: does nothing

    pEm  enemy work
 */
static VOID Em2b_dash_br(ENEMY_WORK* pEm);

/*
    dash attack (motion 8): turns toward the player, skipping to frame 27 if the
    player leaves the 700 turn window before it; dust on parts 9..11, and a hit by
    part 10 in frames 27..33 pushes the player back for EM2B_DASH_DAMAGE damage.
    EM2B_ATTR_DASH is set from the start until that skip or the motion's end, when
    it returns to walking

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2b_dash(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grab break: does nothing

    pEm  enemy work
 */
static VOID Em2a_att_t2_br(ENEMY_WORK* pEm);

/*
    grab (motion 9, 10 damage); with EM2B_ATTR_HOLD set it draws the player in,
    then starts player reaction 0 (Em2b_pl_die), tints parts 8..11 and plays
    motion 3 before going to Em2a_where

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2a_att_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-dead break: does nothing

    pEm  enemy work
 */
static VOID Em2a_where_br(ENEMY_WORK* pEm);

/*
    turns the enemy toward the direction from the player to itself, which faces
    it away from the player; plays motion 1 on the frames when G.Cbuf_id is
    nonzero

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_where(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    kill set-up break: does nothing

    pEm  enemy work
 */
static VOID Em2a_critical_br(ENEMY_WORK* pEm);

/*
    after a double-swipe kill, posing motion 2: for 7 updates draws the player to
    a point 2000 ahead and turns the two toward each other, then waits 15 more and
    starts Em2a_att_t

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    opening break: does nothing

    pEm  enemy work
 */
static VOID Em2a_opening_br(ENEMY_WORK* pEm);

/*
    starting routine, stepped by Sce_free0: poses motion 10, turns the flame light
    on at 1, plays motion 10 up to frame 16, then the rest from 2, and switches to
    walking at 3; if the motion ends first it waits 6 updates and plays it in
    reverse

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_opening(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    for a new hit: clears Escape_cnt, starts the damage effect for weapon Dm_wep,
    and sets Damage_no. outside a dash, weapons 7..9, 11 and 14 flinch 1 time in
    3, weapons 2..4, 10, 12 and 15 never, and any other 1 time in 4. a flinch is
    2 with DAMAGE_FLG_HIT_FRONT, else 1; otherwise Damage_no is 0

    pEm  enemy work
 */
static VOID Em2b_damage_ck(ENEMY_WORK* pEm);

/*
    EM_R0_DAMAGE: for a new hit (Routine_1 not EM2B_DM_LATCHED) saves the weapon type
    and calls Em2b_damage_ck; then runs the Damage_no reaction

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2b_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 0, no reaction: restores the routine word from Tmp_routine and runs
    that move handler at once; switches to walking if the saved routine is not a
    move

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2b_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 1, flinch for a hit without DAMAGE_FLG_HIT_FRONT: plays motion 6 or
    7 at random while turning toward the player, then walks

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2b_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 2, flinch for a hit with DAMAGE_FLG_HIT_FRONT: plays motion 5, then
    walks

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2b_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DIE: always runs Em2b_dead

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2b_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death scene: parks the enemy and player at fixed spots and forces the aim
    keys. waits for Sce_free1 2 and then 3, cuts the camera while the player is
    moved to 10000, 5000 and 3000 ahead of the enemy with hit effects, then blows
    the enemy apart. when the XA voice ends it sets the death flag and restores
    the player; when Sce_free1 is 4 it restores the enemy position and camera and
    moves the scattered parts there

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2b_dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage entry point: runs the Em2b_pldm_tbl handler selected by the
    player's Routine_1

    pEm  player work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
VOID Em12b_Pldm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player reaction 0, the death started by Em2a_att_t2: plays the Kan/Seq motion
    up to frame 108 with effects at the root part and has no exit

    pEm  player work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2b_pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player reaction 1, chosen by Pl_dm_set_push when the two headings differ by
    more than 90 degrees: knocks the player along the enemy's heading, with a
    separate wall-hit branch, then plays the get-up motions and returns control

    pEm  player work
    Kan  not used
    Seq  not used
 */
static VOID Em2b_pl_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player reaction 2, chosen by Pl_dm_set_push when the headings are within 90
    degrees: slides the player along the enemy's heading, plays the recovery
    motions and returns control

    pEm  player work
    Kan  not used
    Seq  not used
 */
static VOID Em2b_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty, and not in Em2b_routine_0

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2b_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    detaches the 15 Parts_fly parts for the death blast: reseeds G.Random with
    0x2DE4, randomises each one's direction, speeds and spin, and resets its timer

    pEm  enemy work
 */
static VOID Em2b_parts_fly_init(ENEMY_WORK* pEm);

/*
    moves the flying parts one frame: gravity, a damped bounce at height 0, spin
    that settles at angle 0x400 or 0xC00, and horizontal travel

    pEm  enemy work
 */
static VOID Em2b_parts_fly_move(ENEMY_WORK* pEm);

/*
    spawns one smoke effect on each flying part with Smoke_flg set

    pEm  enemy work
 */
static VOID Em2b_parts_smoke(ENEMY_WORK* pEm);

/*
    shifts the flying parts from the death-scene spot to (x, z), hides those
    Sca_ck_hit reports a hit for, and sets every part's colour to dark grey

    pEm  enemy work
    x    new centre x
    z    new centre z
 */
static VOID Em2b_parts_fly_end(ENEMY_WORK* pEm, SHORT x, SHORT z);

/*
    swipe hit test: with Timer0 clear and Move_cnt in Start..End, hits a player in
    reach and inside the arc the part swept; spawns an effect and sets Timer0

    pEm       enemy work
    Parts_no  swinging part
    Start     first Move_cnt of the hit window
    End       last Move_cnt of the hit window
    At_dis    arc widening on each side, angle units
    At_w      added to the reach, the player's hit width
    returns   1 on a hit, else 0
 */
static ULONG Em2b_att_ck2(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis, ULONG At_w);

/*
    returns the direction to the player relative to the enemy's facing, in
    -0x7FF..0x800

    pEm  enemy work
 */
static LONG Get_dir_pl(ENEMY_WORK* pEm);

/*
    queues a white flat triangle through the three projected points; no caller in
    this overlay

    pP1  first corner
    pP2  second corner
    pP3  third corner
 */
static VOID Set_tri(SVECTOR* pP1, SVECTOR* pP2, SVECTOR* pP3);

/*
    moves the enemy in x/z so that the foot of leg Foot_no (end of the part chain
    1..3 or 18..20) stays at its Workm position

    pEm      enemy work
    Foot_no  leg, 0 for parts 1..3, 1 for parts 18..20
 */
static VOID Foot_set(ENEMY_WORK* pEm, ULONG Foot_no);

/*
    takes Att off the player's life with Pl_life_down; on a death sets the
    player's routine word to PL_R0_DIE

    Att      life to take
    returns  nothing: the function has no return statement
 */
static ULONG Em2b_add_dm(ULONG Att);

/*
    cycles the morph weight of part 5 (the chest) between 0 and 0x1000 with eased
    10-step ramps and applies it

    pEm  enemy work
 */
static VOID Breast_move(ENEMY_WORK* pEm);

/*
    returns 1 on one random call in each run of N calls, else 0

    N        length of a run of calls
    pBuf     calls left in the run, kept by the caller
    pBuf2    shifting bit mask of the run, kept by the caller
    returns  1 on the one call picked in the run, else 0
 */
static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2);

/*
    spawns an effect in world space at part Parts_no, offset by pSvec rotated by
    the part's matrix

    pEm       enemy work
    Id        effect id
    Type      effect type, ESP_TYPE(move, clut)
    Zoom      effect magnitude
    Cdir_y    effect direction
    Parts_no  part the offset is relative to
    pSvec     offset in the part's space
 */
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    spawns an effect on part Parts_no's matrix with offset pSvec

    pEm       enemy work
    Id        effect id
    Type      effect type, ESP_TYPE(move, clut)
    Zoom      effect magnitude
    Cdir_y    effect direction
    Parts_no  part whose matrix the effect follows
    pSvec     offset in the part's space
 */
static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    spawns No effects at random Blood_tbl entries. Atr bit 1 limits them to one
    18-entry half chosen by relative facing, bit 0 to a 6-entry block chosen by
    Damage_no % 3; bit 2 attaches them to the part matrix

    pEm   enemy work
    No    number of effects
    Id    effect id
    Type  effect type, ESP_TYPE(move, clut)
    Zoom  effect magnitude
    Atr   bit 0 6-entry block, bit 1 18-entry half, bit 2 attach to the part
 */
static VOID Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Atr);

/*
    blood effect for weapons 15 and 18: spawns once, then as Dm_eff_func spawns
    again at steps 4, 7 and 10 if KEY_AIM_FIRE is held, using the Damage_no saved
    at the start

    pEm  enemy work
 */
static VOID Dm_eff_0f(ENEMY_WORK* pEm);

/*
    puts the player into PL_R0_DAMAGE, with PL_R1_DM_FLINCH_0 or _1 from Cdir_ck's
    facing test, and records pEm as its enemy

    pEm  enemy work
 */
static VOID Pl_dm_set(ENEMY_WORK* pEm);

/*
    puts the player into PL_R0_EM_DAMAGE with pEm as its enemy and pEm's sub1 motion
    tables: Routine_1 EM2B_PLDM_SLIDE and a turn toward pEm's heading when the two
    headings are within 90 degrees, else EM2B_PLDM_KNOCK and a turn to the opposite
    heading (each turn one 0x200 step)

    pEm       enemy work
    Old_x     not used
    Old_z     not used
    Parts_no  not used
    returns   nothing: the function has no return statement
 */
static LONG Pl_dm_set_push(ENEMY_WORK* pEm, SHORT Old_x, SHORT Old_z, ULONG Parts_no);

/*
    spark effect: the first call installs itself as Dm_eff_func; each later call
    consumes one chain of Spark_tbl entries (one entry each in this table),
    spawning those without Next_flg bit 1, and uninstalls itself after the 21st
    such call

    pEm  enemy work
 */
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    spawns the 14 Flame_tbl effects on their parts, with Id2 0x90..0x9D so
    Em2b_dead can kill them

    pEm  enemy work
 */
static VOID Set_flame(ENEMY_WORK* pEm);

/*
    turns part Parts_no into an exploding piece: sets PARTS_BE_BIT1,
    PARTS_BE_BOMB and PARTS_BE_KEEP_WORKM, initialises its Parts_bomb fields,
    selects Bomb_tbl row 1 from frame 0 and darkens its colour

    pEm       enemy work
    Parts_no  part to explode
 */
static VOID Em_explosion_set(ENEMY_WORK* pEm, ULONG Parts_no);

/*
    multiplies row 0 of Bomb_tbl by 6; no caller in this overlay
 */
static VOID Bomb_tbl_set(VOID);

/*
    divides row 0 of Bomb_tbl by 6; no caller in this overlay
 */
static VOID Bomb_tbl_reset(VOID);

/*
    sets the RGB of part Num's Poly_rgb, keeping the top byte

    pEm  enemy work
    Num  part number
    r    red, 0-255
    g    green, 0-255
    b    blue, 0-255
 */
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

/*
    places the player Dis ahead of the enemy, heading 50 angle units short of
    straight toward it

    pEm  enemy work
    Dis  distance in front of the enemy
 */
static VOID Pl_launcher_set(ENEMY_WORK* pEm, ULONG Dis);

/*
    adds pEm's Spd vector, rotated by yaw Dir, to its x/z position (used here on
    the player)

    pEm  work whose position moves
    Dir  yaw added to the speed's direction, angle units
 */
static VOID Add_spdXZ(ENEMY_WORK* pEm, LONG Dir);

#endif      // EM2B_H
