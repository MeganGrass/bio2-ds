/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM3B.H
 */
#ifndef EM3B_H
#define EM3B_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "OMA.H"
#include "SCA.H"

/*
    Rnd() is declared to return UCHAR, but this overlay keeps the
    full register result instead of truncating it
 */
#define Rnd()    (((INT (*)())Rnd)())

#ifdef OVL_3C
#define EM_MAIN    Em23b
#else
#define EM_MAIN    Em13b
#endif

struct tagEM3B_FREE
{
    UCHAR Target_pl;    // no access found in EM3B.C
    UCHAR No_set;       // countdown, decremented each update while nonzero
    UCHAR Set_cnt;      // number of linked bats currently placed
    UCHAR Ck_cnt;       // interval counter before re-checking Set_cnt against Set_max
    UCHAR No_atck;      // attack-cooldown counter
    UCHAR Em_keep;      // number of swarm points left to scatter this step
    SHORT Keep_x;       // scattered swarm-point base x; also reused as a turn step or saved position
    SHORT Keep_z;       // scattered swarm-point base z; also reused as a saved position
    UCHAR Set_max;      // maximum number of linked bats allowed (set_max_tbl)
    UCHAR Area_type;    // no access found in EM3B.C
    UCHAR Flgset;       // placement-done flag
    UCHAR Em_next;       // no access found in EM3B.C
};

/*
    per-frame entry point: unless Stop_flg bit 29 is set, counts down
    Damage_cnt, runs the Routine_0 handler and does the enemy and scenery
    collision checks
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    Routine_0 case 0: picks Routine_1 from Type & 0xF, clears the work area,
    sets life, shadow, collision box and a random motion frame, then applies
    the setup for the Type value (child, parent, wall-mounted or other)
 */
static VOID Em3b_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall-mounted setup: sets the rotation; sets Be_flg bits so the enemy is
    not pushed, skips scenery collision, hides its shadow and adds hit-zone
    bit 27; zeroes box 0's y offset, sets Eff_at_r to 400 and marks the kill
    to be recorded on death (Flgset)
 */
static VOID Em3b_Init_wall(ENEMY_WORK* pEm, SHORT rx, SHORT ry, SHORT rz);

/*
    Routine_0 case 1: counts down No_atck (releasing Room_enemy_flg bit 0x10
    when it reaches 0) and No_set, then dispatches Routine_1 through
    em3b_move_tbl
 */
static VOID Em3b_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the chase (Routine_2 0) or the attack; does nothing while Room_flg bit
    0x1F is set
 */
static VOID Em3b_Move_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    moves forward, correcting its heading toward the player every 4th frame
    (turning the other way while No_atck runs). when facing the player within
    1800 it sometimes starts the attack, if its own No_atck is 0 and
    Room_enemy_flg bit 0x10 is free
 */
static VOID Em3b_mv_move00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack: plays motion 1 for 30 frames, spawns an effect at part 2, switches
    to motion 0 with a sound and returns to the chase when Hokan_flg runs out
 */
static VOID Em3b_mv_move10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starting drop (spawned children, Type & 0xF of 1): falls with increasing
    speed, invulnerable, until it reaches Ground, then switches to the chase;
    does nothing while Room_flg bit 0x1F is set
 */
static VOID Em3b_Move_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    parent: dispatches Routine_2 through move_oya_tbl, then Ck_total
 */
static VOID Em3b_Move_oya(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    while Sce_free0 is set, counts a random timer down (faster in some player
    routines). when it expires or the player is dead, with a random chance
    queues 2 or 5 children at the player's position. a failed roll leaves
    the timer at 0, so it rolls again on the next call with Sce_free0 set
 */
static VOID Em3b_mv_oya00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns the queued children around Keep_x/z, several in one call until a
    nonzero delay is drawn from set_int_tbl; advances Routine_2 when the queue
    is empty or Set_child fails
 */
static VOID Em3b_mv_oya10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    returns the parent to Routine_2 0
 */
static VOID Em3b_mv_oya20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    every 16th call, sets Set_cnt to the number of other active enemy 0x3B
    works
 */
static VOID Ck_total(ENEMY_WORK* pEm);

/*
    wall-mounted: only plays its motion
 */
static VOID Em3b_Move_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    circles forward, reversing the turn direction each time Timer0 runs out.
    when the player's Type is 0x11, collision box 0 gets y offset Pos_y and
    half-height -Pos_y, else -200 and 200
 */
static VOID Em3b_Move_loop(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    second parent kind: dispatches Routine_2 through move_oya2_tbl, then
    Ck_total
 */
static VOID Em3b_Move_oya2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    when Sce_free0 is set, clears it and queues 5 children at its own
    position. nothing in this file sets Set_max for this parent kind, and
    with it left at 0 Set_child refuses every child
 */
static VOID Em3b_mv_oya200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    returns the second parent to Routine_2 0
 */
static VOID Em3b_mv_oya220(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 2: does nothing
 */
static VOID Em3b_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 3: first spawns blood, recolours the shadow, records the
    kill if Flgset, and makes parts 0..2 tinted and scalable; then flattens
    them (Size_y) while widening the shadow, and goes to Em3b_Dead
 */
static VOID Em3b_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 4: does nothing
 */
static VOID Em3b_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 7: after a die_time_tbl delay, shrinks parts 0..2 in x/z and
    the shadow; when the shadow's Half_x reaches 0, hides the shadow, releases
    an attack hold and deactivates the work. paused while Stop_flg bit 31 is
    set
 */
static VOID Em3b_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns the blood_id_tbl[type] effect at the position of part parts, with
    the bearing to the player as its direction
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    sets the player (pl 0) or G.pEnemy[1] to Routine_0 2 with Routine_1 dir and
    makes it invulnerable; nothing in EM3B.C calls it
 */
static VOID Em3b_Pl_to_dmg(ULONG pl, UCHAR dir);

/*
    while Set_cnt is below Set_max, gets a new enemy 0x3B work, gives it Type,
    the position (Px, pEm's Pos_y, Pz) and pEm's Be_flg bit 0x2000, and counts
    it; returns the work, or 0 if none was made
 */
static ENEMY_WORK* Set_child(ENEMY_WORK* pEm, ULONG Type, LONG Px, LONG Pz);

#endif // EM3B_H
