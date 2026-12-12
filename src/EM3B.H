/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM3B.H
 */

#ifndef EM3B_H
#define EM3B_H

#include "TYPES.H"

#include "EM_SUB.H"

#ifdef OVL_3C
#define EM_MAIN    Em23b
#else
#define EM_MAIN    Em13b
#endif

typedef struct EM3B_FREE
{
    UCHAR Target_pl;    // unused
    UCHAR No_set;       // countdown run down by Em3b_Move; nothing sets it
    UCHAR Set_cnt;      // other active enemy 0x3B works; Ck_total refreshes it, Set_child adds 1 per child
    UCHAR Ck_cnt;       // calls until Ck_total refreshes Set_cnt (reloaded with 15)
    UCHAR No_atck;      // attack hold: 90 when an attack starts, counts down in Em3b_Move, ROOM_EF_04 released at 0
    UCHAR Em_keep;      // children left to spawn
    SHORT Keep_x;       // child spawn centre x; Em3b_Move_loop reuses it as the turn step (+-2)
    SHORT Keep_z;       // child spawn centre z
    UCHAR Set_max;      // limit for Set_cnt in Set_child, from set_max_tbl (parent Type 0x2002)
    UCHAR Area_type;    // unused
    UCHAR Flgset;       // 1: the kill is recorded on death (Em_dead_flg_on)
    UCHAR Em_next;      // unused
} EM3B_FREE;

/*
    per-frame entry: unless STOP_EM is set, counts down Damage_cnt, runs the
    Routine_0 handler, then Oba_ck_em and Sca_ck_em

    pEm    enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    Routine_0 case 0: sets Routine_0 1 and Routine_1 from Type & 0xF, clears the
    work area, sets life, shadow, collision box and a random start frame of
    motion 0, then applies the setup of its Type (child, parent, wall-mounted
    or other)

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3b_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall-mounted setup: sets the rotation, makes the enemy unpushable, exempt
    from scenery collision and shadowless, adds EM_BE_HIT_PART1 (and PART0 when
    less than 3600 above the player), sets Atd[0].Ofs_y to 0, Eff_at_r to 400
    and Flgset

    pEm    enemy work
    rx     Cdir_x
    ry     Cdir_y
    rz     Cdir_z
 */
static VOID Em3b_Init_wall(ENEMY_WORK* pEm, SHORT rx, SHORT ry, SHORT rz);

/*
    Routine_0 case 1: counts down No_atck (releasing ROOM_EF_04 in
    Room_enemy_flg at 0) and No_set, then runs the Routine_1 handler from
    em3b_move_tbl

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3b_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_1 0: chases (Routine_2 0) or attacks (Routine_2 1); does nothing
    while ROOM_FLG_31 is set

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3b_Move_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    chase: moves forward, correcting the heading toward the player every 4th
    frame (the other way while No_atck runs). when facing the player within
    1800 it sometimes starts the attack, if its No_atck is 0 and ROOM_EF_04 in
    Room_enemy_flg is free

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3b_mv_move00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack: plays motion 1 for 30 frames, spawns an effect at part 2, switches
    to motion 0 with a sound and returns to the chase when Hokan_flg runs out

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3b_mv_move10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_1 1, the drop of a spawned child: falls with increasing speed,
    damage-immune, until it reaches Ground, then switches to the chase; does
    nothing while ROOM_FLG_31 is set

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3b_Move_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_1 2, the parent: runs the Routine_2 handler from move_oya_tbl, then
    Ck_total

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3b_Move_oya(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    parent, Routine_2 0: while Sce_free0 is set, counts a random timer down
    (faster for some player move routines). when it expires or the player is
    dead, a random roll queues 2 or 5 children at the player's position; a
    failed roll leaves the timer at 0, so it rolls again on the next call

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3b_mv_oya00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    parent, Routine_2 1: spawns the queued children around Keep_x/z, several
    per call until a nonzero delay is drawn from set_int_tbl; goes to
    Routine_2 2 when the queue is empty or Set_child fails

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3b_mv_oya10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    parent, Routine_2 2: returns to Routine_2 0

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3b_mv_oya20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    every 16th call, sets Set_cnt to the number of other active enemy 0x3B
    works

    pEm    enemy work
 */
static VOID Ck_total(ENEMY_WORK* pEm);

/*
    Routine_1 3, wall-mounted: only plays its motion

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3b_Move_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_1 5: circles forward, reversing the turn direction each time Timer0
    runs out. with the player's Type ITEM_17, Atd[0] gets Ofs_y Pos_y and At_h
    -Pos_y, else -200 and 200

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3b_Move_loop(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_1 4, the second parent kind: runs the Routine_2 handler from
    move_oya2_tbl, then Ck_total

    pEm    enemy work
    Kan    joint table, passed on
    Seq    sequence table, passed on
 */
static VOID Em3b_Move_oya2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    second parent, Routine_2 0: when Sce_free0 is set, clears it and queues 5
    children at its own position. Set_max stays 0 for this kind, so Set_child
    refuses every child

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3b_mv_oya200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    second parent, Routine_2 2: returns to Routine_2 0

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3b_mv_oya220(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 2: does nothing

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3b_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 3: on the first call spawns blood, recolours the shadow,
    records the kill if Flgset, and makes parts 0..2 tinted and scalable; then
    flattens them (Size_y) while widening the shadow, and goes to Routine_0 7
    (Em3b_Dead)

    pEm    enemy work
    Kan    joint table, passed to JointMove
    Seq    sequence table, passed to JointMove
 */
static VOID Em3b_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 4: does nothing

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3b_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 7: after a die_time_tbl delay, shrinks parts 0..2 in x/z and
    the shadow; when the shadow's Half_x reaches 0, releases ROOM_EF_04 if
    No_atck is set, hides the shadow and frees the work. paused while STOP_PL
    is set

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3b_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns the blood_id_tbl[type] effect at the position of a part, directed
    along the bearing to the player

    pEm    enemy work
    parts  index of the part in pSin_parts_ptr
    type   blood_id_tbl index, 0..4
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    sets the player (pl 0) or G.pEnemy[1] to PL_R0_DAMAGE and makes it
    damage-immune; nothing calls it

    pl     0: the player, else G.pEnemy[1]
    dir    Routine_1 of the target
 */
static VOID Em3b_Pl_to_dmg(ULONG pl, UCHAR dir);

/*
    while Set_cnt is below Set_max, gets a new enemy 0x3B work at (Px, pEm's
    Pos_y, Pz), gives it Type and pEm's EM_BE_SND_RELATED, and counts it

    pEm    parent, source of the spawn counters
    Type   Type of the new work
    Px     spawn x
    Pz     spawn z
    returns the new work, or 0 if the limit is reached or none was made
 */
static ENEMY_WORK* Set_child(ENEMY_WORK* pEm, ULONG Type, LONG Px, LONG Pz);

#endif      // EM3B_H
