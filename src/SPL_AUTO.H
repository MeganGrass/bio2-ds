/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SPL_AUTO.H
 */

#ifndef SPL_AUTO_H
#define SPL_AUTO_H

#include "TYPES.H"

#include "EM\EM_BE.H"
#include "EM_SUB.H"

#define SplRoutine(p, r0, r1, r2)    (*(ULONG*)&(p)->Routine_0 = (ULONG)SetActorState(r0, r1, r2))  // stores SetActorState(r0, r1, r2) into p's Routine_0-3 with one word store

#define SPL_EM_PL_AHEAD                  0x00000001   // Spl_em_pos_ck: a near enemy is within ANGLE_90 of the player's heading
#define SPL_EM_PL_BEHIND                 0x00000002   // a near enemy is not, seen from the player
#define SPL_EM_SELF_AHEAD                0x00010000   // a near enemy closer than Lim is within ANGLE_90 of the partner's heading
#define SPL_EM_SELF_BEHIND               0x00020000   // a near enemy closer than Lim is not, seen from the partner
#define SPL_EM_SELF_MASK                 0xFFFF0000   // the partner-test half
#define SPL_R1_NOP                       10   // sub-player Routine_1: empty move (Aida_mv_type00 entry 10)
#define SPL_R1_FACE_PLAYER               11   // turn toward the player's heading
#define SPL_R1_BACK_GOAL                 12   // back away (Aida_mv0b)
#define SPL_R1_FACE_GOAL                 13   // turn toward the goal
#define SHERRY_STAND_IDLE                1    // Routine_2 of Sherry_mv00: idle
#define SHERRY_STAND_SIDE_START          2    // start the side motion
#define SHERRY_STAND_SIDE                3    // side motion
#define SHERRY_STAND_CROUCH              4    // crouch down
#define SHERRY_STAND_CROUCH_WAIT         5    // crouching
#define SHERRY_STAND_RISE                6    // stand up
#define SHERRY_STAND_RISE_END            7    // standing up

#define SPL_FLG(p)                   (*(USHORT*)&SplFree(p)->Move_flg)  // SplFree Move_flg as a USHORT lvalue; reloaded after other stores through pEm
#define SPL_DIST(p)                  (*(USHORT*)&SplFree(p)->Dest_ll)   // SplFree Dest_ll as a USHORT lvalue

typedef struct
{
    SHORT w[5];    // motion number per Status_flg >> STATUS_FLG_AIM_SHIFT
} mv_tbl;

/*
    runs Root_ck toward the goal. unless STAT_SUB_PLAYER is on and pEm is G.pEnemy[1], the
    goal is Sce_free2/Sce_free3 and nothing else is done. otherwise SplFree SPL_FLG_GOAL_MASK bits pick
    it: 0 and 2 a Spl_soba_pos_set point (Spl_r_pos row 1 for Ids 0x45/0x4F), 1 the stored
    Dest_x/Dest_z, 3 an unset local vector. a goal outside every room area becomes the
    player's position. then sets Dest_ll to the XZ distance to the goal and pEnemy_neck to the player

    pEm       sub-player enemy
 */
VOID Spl_Root_ck_sys(register ENEMY_WORK* pEm);

/*
    PL_R0_MOVE handler: per-frame sub-player AI. updates Blink (a 7-bit frame count while
    At_em_flg has AT_EM_PL set, bit 0x80 once it exceeds 0x3C; else cleared) and counts Cool
    down, then runs Sherry_move for Ids 0x45/0x4F and Aida_move for the others

    pEm       sub-player enemy
    Kan       joint table address passed to the move routine
    Seq       sequence table address passed to the move routine
 */
VOID Spl_Auto(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    empty; never called

    pEm       unused
 */
VOID Aida(register ENEMY_WORK* pEm);

#ifdef _SPL_AUTO_C_

/*
    per-frame AI for Ids other than 0x45/0x4F. runs Spl_enemy_ck, then every 16 frames
    (Spl_pos_ck_timer) picks the move type (Type & 0xF) with Spl_em_pos_ck, limit 3000, and
    clears SplFree SPL_FLG_TYPE_CHANGED; a changed type reloads SPL_FLG_GOAL_MASK bits from Aida_St_pos and
    sets 0x8000. then runs Aida_Move_type for the move type

    pEm       sub-player enemy
    Kan       joint table address passed to the move type routine
    Seq       sequence table address passed to the move type routine
 */
static VOID Aida_move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 0: Aida_mv_br_type00 then Aida_mv_type00, both by Routine_1

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 1: as Aida_Move_type00 with Aida_mv_br_type01

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 2: as Aida_Move_type00 with Aida_mv_br_type02

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 3: as Aida_Move_type00 with Aida_mv_br_type03

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 4: as Aida_Move_type00 with Aida_mv_br_type04

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 5: as Aida_Move_type00 with Aida_mv_br_type05

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 6: as Aida_Move_type00 with Aida_mv_br_type06

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 7: as Aida_Move_type00 with Aida_mv_br_type07

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 8: as Aida_Move_type00 with Aida_mv_br_type08

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 9: as Aida_Move_type00 with Aida_mv_br_type09

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type09(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 10: as Aida_Move_type00 with Aida_mv_br_type0a

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Aida_Move_type0a(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida_em_at00_pl entry for selector 0: while Cool is 0, may start the shot (PL_R1_MV_AIM)
    at the nearest enemy, or in move type 10 at the Spl_em_cdir_ck enemy (replaced through
    Spl_pllock_get if dead or EM_TYPE_LOW_PRIO_FLG). aims level; an EM_TYPE_LOW_PRIO_FLG enemy is
    shot, aiming down, only with EM_TYPE_AIM_DOWN and EM_BE_HIT_PART0 set

    pEm       sub-player enemy
    Type      pEm->Type; the low nibble is the move type, 10 selects the Spl_em_cdir_ck target
 */
static VOID Aida_em10_at00_pl(register ENEMY_WORK* pEm, register ULONG Type);

/*
    Aida_em_at00_spl entry for selector 0: as Aida_em10_at00_pl on the nearest enemy, else
    on the second nearest if it is under 3000 away and without EM_TYPE_LOW_PRIO_FLG. an aim-down
    shot on the nearest still falls through to the second test, which can replace the target

    pEm       sub-player enemy
 */
static VOID Aida_em10_at00_spl(register ENEMY_WORK* pEm);

/*
    Aida_em_at00_pl entry for selector 1: picks the target as Aida_em10_at00_pl does
    (without testing Cool or EM_TYPE_LOW_PRIO_FLG). if it is alive, Em_l[0] is under 1500 and
    its Pos_y is within -4999..1999 of pEm's, starts the shot: aim up for -4999..-2001,
    aim down for -499..1999, else level

    pEm       sub-player enemy
    Type      pEm->Type; the low nibble is the move type, 10 selects the Spl_em_cdir_ck target
 */
static VOID Aida_em25_at00_pl(register ENEMY_WORK* pEm, register ULONG Type);

/*
    Aida_em_at00_spl entry for selector 1: shoots the nearest enemy (any distance), else
    the second nearest if under 2000 away, requiring Life >= 0, no EM_TYPE_LOW_PRIO_FLG and the
    same height window and aim choice as Aida_em25_at00_pl

    pEm       sub-player enemy
 */
static VOID Aida_em25_at00_spl(register ENEMY_WORK* pEm);

/*
    Aida_em_at00_pl entry for selector 2: empty
 */
static VOID Aida_em26_at00_pl(VOID);

/*
    Aida_em_at00_spl entry for selector 2: empty
 */
static VOID Aida_em26_at00_spl(VOID);

/*
    PL_R1_MV_STAND decision (even move types): on Routine_2 RNO_INIT sets D_life_u from the life ratio.
    with ROOM_PF_STATE_A set, calls the Aida_em_at00_pl handler for the nearest enemy. goes
    to SPL_R1_BACK_GOAL or PL_R1_MV_WALK (Goto00_ck toward the goal nonzero or 0) when SPL_FLG_TYPE_CHANGED is set,
    in move type 10 over 500 from the goal, or over 3000 from it, overriding a shot just
    started; the SPL_R1_FACE_GOAL/PL_R1_MV_RUN branch after it cannot be reached. otherwise goes to PL_R1_MV_BACK when
    the player runs with L_pl under 4000 or walks with L_pl under 1000 and both
    Cdir_ck2(pEm, player) and Goto00_ck toward the player (step 0x200) return 0

    pEm       sub-player enemy
 */
static VOID Aida_mv00_br(register ENEMY_WORK* pEm);

/*
    PL_R1_MV_STAND decision (odd move types): on Routine_2 RNO_INIT sets D_life_u; calls the
    Aida_em_at00_spl handler for the nearest enemy; over 3000 from the goal goes to
    SPL_R1_BACK_GOAL or PL_R1_MV_WALK, overriding a shot just started. the SPL_R1_FACE_GOAL/PL_R1_MV_RUN branch cannot be reached

    pEm       sub-player enemy
 */
static VOID Aida_mv00_br_1(register ENEMY_WORK* pEm);

/*
    PL_R1_MV_STAND motion: starts the idle motion picked by D_life_u, then plays it with the
    Sub0 tables

    pEm       sub-player enemy
    Kan       unused
    Seq       unused
 */
static VOID Aida_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida_em_at01 entry for selector 0: while Cool is 0, shoots the living nearest enemy:
    level if it has no EM_TYPE_LOW_PRIO_FLG and is under 2500 away; otherwise, aiming down, if
    EM_TYPE_AIM_DOWN and EM_BE_HIT_PART0 are set (at any distance)

    pEm       sub-player enemy
 */
static VOID Aida_em10_at01(register ENEMY_WORK* pEm);

/*
    Aida_em_at01 entry for selector 1: shoots the living nearest enemy without
    EM_TYPE_LOW_PRIO_FLG under 2500 away and inside the height window of Aida_em25_at00_pl

    pEm       sub-player enemy
 */
static VOID Aida_em25_at01(register ENEMY_WORK* pEm);

/*
    Aida_em_at01 entry for selector 2: empty
 */
static VOID Aida_em26_at01(VOID);

/*
    PL_R1_MV_WALK decision (move types 1-10): after more than 60 blocked frames starts a
    30-frame turn and runs it out. otherwise calls the Aida_em_at01 handler for the
    nearest enemy (when D_life_u is nonzero, and again when it is under 2000 away and
    nearer than the player), then goes to SPL_R1_FACE_PLAYER under 300 from the goal, PL_R1_MV_RUN over 5000,
    or PL_R1_MV_BACK by the Cdir_ck2 test on the player, overriding a shot just started; else steers
    away from a near enemy ahead or toward Dest and calls Oma_Spl_updown_ck

    pEm       sub-player enemy
 */
static VOID Aida_mv01_br(register ENEMY_WORK* pEm);

/*
    PL_R1_MV_WALK decision (move type 0): as Aida_mv01_br without the enemy handlers and
    enemy avoidance

    pEm       sub-player enemy
 */
static VOID Aida_mv01_br_1(register ENEMY_WORK* pEm);

/*
    PL_R1_MV_WALK motion: walks with the motion picked by D_life_u and footstep sounds. goes
    to PL_R1_MV_TURN after 60 frames blocked within 1500 of the goal, or 60 frames within 1500
    of the player. takes a third off Spd_x when the water surface is more than 500 above
    the ground, and moves by the speed

    pEm       sub-player enemy
    Kan       unused
    Seq       unused
 */
static VOID Aida_mv01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    PL_R1_MV_RUN decision (move types 1-10): after more than 60 blocked frames starts a
    15-frame turn and runs it out. otherwise goes to PL_R1_MV_WALK under 3000 from the goal,
    else turns away from an enemy under 2000 ahead or toward Dest and calls
    Oma_Spl_updown_ck

    pEm       sub-player enemy
 */
static VOID Aida_mv02_br(register ENEMY_WORK* pEm);

/*
    PL_R1_MV_RUN decision (move type 0): as Aida_mv02_br without enemy avoidance

    pEm       sub-player enemy
 */
static VOID Aida_mv02_br_1(register ENEMY_WORK* pEm);

/*
    PL_R1_MV_RUN motion: runs with the motion picked by D_life_u and footstep sounds,
    halving Spd_x while Hokan_flg is nonzero and slowing it in water as Aida_mv01 does

    pEm       sub-player enemy
    Kan       unused
    Seq       unused
 */
static VOID Aida_mv02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    PL_R1_MV_BACK decision: on Routine_2 RNO_INIT sets Timer1 to a turn step of +-0x60 and clears
    Timer2; adds Timer1 to Cdir_y every frame, going to PL_R1_MV_STAND once within 0x200 of the
    player's heading after more than 5 frames (Timer2), or after more than 120. Aida_mv03
    resets Timer1 to +-0x80 on the first frame, so only one +-0x60 step is made first. the
    Goto00_ck result is scaled straight into Timer1 and the Timer2 tests cast to SCHAR,
    for code generation

    pEm       sub-player enemy
 */
static VOID Aida_mv03_br(register ENEMY_WORK* pEm);

/*
    motion for PL_R1_MV_BACK and SPL_R1_BACK_GOAL: starts the back-walk motion picked by D_life_u, setting
    Timer1 to +-0x80, Timer0 to 0x3C and Timer2 to 0; then plays it with footstep sounds,
    counting Timer2 up, halving Spd_x while Hokan_flg is nonzero, and moves by the speed

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Aida_mv03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    PL_R1_MV_TURN decision: turns toward the player by 0x50 and goes to PL_R1_MV_STAND once within
    that step

    pEm       sub-player enemy
 */
static VOID Aida_mv04_br(register ENEMY_WORK* pEm);

/*
    motion for PL_R1_MV_TURN, SPL_R1_FACE_PLAYER and SPL_R1_FACE_GOAL: zeroes the speed, starts the motion picked by
    D_life_u, then plays it with footstep sounds

    pEm       sub-player enemy
    Kan       unused
    Seq       unused
 */
static VOID Aida_mv04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    PL_R1_MV_AIM decision: calls Aida_mv05_w1_br_tbl[Routine_2]

    pEm       sub-player enemy
 */
static VOID Aida_mv05_br(register ENEMY_WORK* pEm);

/*
    PL_R1_MV_AIM motion (the shot): runs Aida_mv05_w1 with the Sub0 motion tables, then
    Foot_set_pl for foot 1 unless Routine_2 is PL_AIM_RAISE and Hokan_flg is nonzero

    pEm       sub-player enemy
    Kan       unused
    Seq       unused
 */
static VOID Aida_mv05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    calls Aida_mv05_w1_tbl[Routine_2]

    pEm       sub-player enemy
    Kan       joint table address passed to the step
    Seq       sequence table address passed to the step
 */
static VOID Aida_mv05_w1(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    PL_AIM_RAISE decision: empty
 */
static VOID Aida_mv05_w1_t0_br(VOID);

/*
    PL_AIM_RAISE: plays the raise motion (9) while turning toward pEnemy_ptr (unless it is
    pEm), locking the neck, setting SPL_FLG_KEEP_AIM and calling Pl_water in water; when the
    motion ends goes to PL_AIM_READY

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Aida_mv05_w1_t0(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida_em_at05 entry used for selectors 0 and 1. if the target has Damage_cnt 0 and
    Life >= 0: without target EM_TYPE_LOW_PRIO_FLG, goes to PL_AIM_FIRE, resetting Timer3 to
    13 when its countdown goes negative; with that bit, does the same only if pEm's own
    PL_TYPE_MOVE_NEAR and Status_flg aim-down bit are set (the other partner checks test this bit
    position on the target, as EM_TYPE_AIM_DOWN). otherwise goes to PL_AIM_LOWER (the last test repeats
    earlier ones and never returns early)

    pEm       sub-player enemy
 */
static VOID Aida_em10_at05(register ENEMY_WORK* pEm);

/*
    PL_AIM_READY decision: goes to PL_AIM_LOWER when SPL_FLG_KEEP_AIM is clear; otherwise, when
    aiming level or Hokan_flg is 0, calls the Aida_em_at05 handler for the target

    pEm       sub-player enemy
 */
static VOID Aida_mv05_w1_t1_br(register ENEMY_WORK* pEm);

/*
    PL_AIM_READY: holds the aiming pose chosen by STATUS_FLG_AIM_MASK for 30 frames, then
    goes to PL_AIM_LOWER

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Aida_mv05_w1_t1(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    PL_AIM_FIRE decision: empty
 */
static VOID Aida_mv05_w1_t2_br(VOID);

/*
    PL_AIM_FIRE: on entry starts the firing motion for the aim, sets the hand
    height bits (Hand_ck), starts the weapon attack, clears SPL_FLG_KEEP_AIM and spawns two
    effects at part 0xB. every frame runs Weapon_at_ck, setting bit 0x4000 again on a hit;
    returns to PL_AIM_READY when the motion ends

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Aida_mv05_w1_t2(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    PL_AIM_LOWER decision: empty
 */
static VOID Aida_mv05_w1_t3_br(VOID);

/*
    PL_AIM_LOWER: plays motion 9 with Joint_move flags 0x10100, then goes to
    PL_R1_MV_STAND, sets Cool to 30 and unlocks the neck

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Aida_mv05_w1_t3(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    PL_AIM_RELOAD decision: empty
 */
static VOID Aida_mv05_w1_t4_br(VOID);

/*
    PL_AIM_RELOAD: plays motion 0x10, then goes to PL_AIM_READY. no code in this file selects
    PL_AIM_RELOAD

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Aida_mv05_w1_t4(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    PL_AIM_TURN decision: empty
 */
static VOID Aida_mv05_w1_t5_br(VOID);

/*
    PL_AIM_TURN: sets motion 9 without advancing it and turns toward the target until
    within 0x10, then goes to PL_AIM_READY. no code in this file selects PL_AIM_TURN

    pEm       sub-player enemy
 */
static VOID Aida_mv05_w1_t5(register ENEMY_WORK* pEm);

/*
    PL_R1_MV_ITEM_GET decision: empty
 */
static VOID Aida_mv06_br(VOID);

/*
    PL_R1_MV_ITEM_GET motion: stops, plays motion 6 forward, restarts it and plays it with
    Joint_move flags 0x10200 (backwards), then goes to PL_R1_MV_STAND

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Aida_mv06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    PL_R1_MV_STAIRS decision: empty
 */
static VOID Aida_mv07_br(VOID);

#endif      // _SPL_AUTO_C_

/*
    stair walk, Spl_sce entry 0x1A. Sca_hit_stairs sets Timer0 = heading, Timer1 = floors to
    climb - 1, Timer2 = 1 when going down. turns to the heading, changes nFloor by Timer1
    (subtracted when Timer2 is nonzero), plays the room's first stair motion, its cycle
    motion Timer1 - 1 times and its step-off motion, then clears SC_AT and DAMAGE_CNT_HOLD,
    sets Room_flg Set_flg_no and goes to PL_R1_MV_ITEM_GET

    pEm       sub-player enemy
 */
VOID Aida_mv07(register ENEMY_WORK* pEm);

#ifdef _SPL_AUTO_C_

/*
    PL_R1_MV_CLIMB decision: empty
 */
static VOID Aida_mv08_br(VOID);

#endif      // _SPL_AUTO_C_

/*
    climb up one level, stepped by Routine_3: sets Cdir_y from SplClimbDir and eases it
    each frame until Cdir_y & 0x3E0 is 0; then, with Routine_2 bit 1 set, goes on to the
    next Routine_1 (the drop). otherwise plays the room's climb motion and part way through moves pEm forward,
    up 0x708 and one floor (later in the motion for Ids 0x45/0x4F). at the end Routine_1
    becomes PL_R1_MV_STAND for the sub-player, else PL_R1_MV_TURN (from PL_R1_SCE_CLIMB_WALK) or PL_R1_MV_AIM

    pEm       sub-player enemy
 */
VOID Aida_mv08(register ENEMY_WORK* pEm);

#ifdef _SPL_AUTO_C_

/*
    PL_R1_MV_JUMP_DOWN decision: empty
 */
static VOID Aida_mv09_br(VOID);

#endif      // _SPL_AUTO_C_

/*
    jump down one level, stepped by Routine_3: take-off motion, a step forward off the
    edge, a fall with growing speed until within 300 of the ground, then the landing
    motion. at the end Routine_1 becomes PL_R1_MV_STAND for the sub-player (STAT_SUB_PLAYER and
    G.pEnemy[1]), else PL_R1_MV_TURN (from PL_R1_SCE_DROP_WALK) or PL_R1_MV_AIM

    pEm       sub-player enemy
 */
VOID Aida_mv09(register ENEMY_WORK* pEm);

#ifdef _SPL_AUTO_C_

/*
    SPL_R1_NOP decision: empty
 */
static VOID Aida_mv0a_br(VOID);

/*
    SPL_R1_NOP motion (Aida_mv_type00 entry 10): empty
 */
static VOID Aida_mv_nop_br(VOID);

/*
    SPL_R1_FACE_PLAYER decision (move types 0, 1, 2, 5, 6): turns toward the player's heading and
    goes to PL_R1_MV_STAND once within 0x50. the pointer local for G.Player.Cdir_y is kept for
    code generation

    pEm       sub-player enemy
 */
static VOID Aida_mv0a(register ENEMY_WORK* pEm);

/*
    SPL_R1_FACE_PLAYER decision (move types 3, 4, 7-10): turns toward the player's heading plus
    0x800 and goes to PL_R1_MV_STAND once within 0x50

    pEm       sub-player enemy
 */
static VOID Aida_mv0b_br(register ENEMY_WORK* pEm);

/*
    empty; nothing refers to it
 */
static VOID Aida_mv0b_nop(VOID);

/*
    SPL_R1_BACK_GOAL decision (move types 1-10): as Aida_mv0b, but when Em_l[0] is under 1500
    and pEm is not blocked it turns toward (nearest enemy x, own z) instead of away from
    Dest

    pEm       sub-player enemy
 */
static VOID Aida_mv0b_br_1(register ENEMY_WORK* pEm);

/*
    SPL_R1_BACK_GOAL decision (move type 0), with a 60-frame count in Timer0: goes to
    SPL_R1_FACE_PLAYER under 200 from the goal, or SPL_R1_FACE_GOAL over 1000 from it with under 30 frames left.
    otherwise turns away from Dest, also going to SPL_R1_FACE_GOAL when over 700 from the goal
    while the player's Spd_x exceeds 100, or at count 0

    pEm       sub-player enemy
 */
static VOID Aida_mv0b(register ENEMY_WORK* pEm);

/*
    SPL_R1_FACE_GOAL decision: turns toward the goal, going to PL_R1_MV_WALK once within 0x50

    pEm       sub-player enemy
 */
static VOID Aida_mv0c_br(register ENEMY_WORK* pEm);

/*
    per-frame AI for Ids 0x45/0x4F: as Aida_move with Sherry_St_pos and Sherry_Move_type

    pEm       sub-player enemy
    Kan       joint table address passed to the move type routine
    Seq       sequence table address passed to the move type routine
 */
static VOID Sherry_move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 0: Sherry_mv_br_type00 by Routine_1, then Sherry_mv00 for PL_R1_MV_STAND or the
    Aida_mv_type00 entry otherwise

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 1: as Sherry_Move_type00 with Sherry_mv_br_type01 (same entries)

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 2: as Sherry_Move_type00 with Sherry_mv_br_type02 (same entries)

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 3: as Sherry_Move_type00 with Sherry_mv_br_type03 (same entries)

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 4: as Sherry_Move_type00 with Sherry_mv_br_type04 (same entries)

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 5: as Sherry_Move_type00 with Sherry_mv_br_type05 (same entries)

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 6: as Sherry_Move_type00 with Sherry_mv_br_type06 (same entries)

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 7: as Sherry_Move_type00 with Sherry_mv_br_type07 (same entries)

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 8: as Sherry_Move_type00 with Sherry_mv_br_type08 (same entries)

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 9: as Sherry_Move_type00 with Sherry_mv_br_type09 (same entries)

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type09(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    move type 10: as Sherry_Move_type00 with Sherry_mv_br_type0a (same entries)

    pEm       sub-player enemy
    Kan       joint table address passed to the motion step
    Seq       sequence table address passed to the motion step
 */
static VOID Sherry_Move_type0a(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry PL_R1_MV_STAND decision: on Routine_2 RNO_INIT sets D_life_u. with SPL_FLG_LEFT_BEHIND, goes to
    PL_R1_MV_WALK for an enemy under 6000, and under 3000 from the goal moves Routine_2 SHERRY_STAND_CROUCH_WAIT to
    SHERRY_STAND_RISE, or ends the state at SHERRY_STAND_IDLE. otherwise a distance of 8000 or more sets bit 0x2000;
    1501-7999 goes to SPL_R1_BACK_GOAL or PL_R1_MV_WALK (the FACE_GOAL/RUN test for over 2000 that follows
    cannot be reached). under 200 selects SHERRY_STAND_SIDE_START, over 400 returns from that step or
    later to RNO_INIT

    pEm       sub-player enemy
 */
static VOID Sherry_mv00_br(register ENEMY_WORK* pEm);

/*
    Sherry PL_R1_MV_STAND motion, stepped by Routine_2: idle by D_life_u (RNO_INIT, SHERRY_STAND_IDLE); turn
    motion chosen by the player's side, advancing Move_no once when it ends (SHERRY_STAND_SIDE_START, SHERRY_STAND_SIDE). with Move_flg
    bit 0x2000 (and not in deep water) plays motion 6 with the neck locked (SHERRY_STAND_CROUCH), in SHERRY_STAND_CROUCH_WAIT
    rewrites the motion word to frame 0 of motion 6 each frame without calling Joint_move
    (neck locked only when over 6000 from the goal), plays it backwards (SHERRY_STAND_RISE) and clears the
    bit (SHERRY_STAND_RISE_END). in deep water the neck stays locked while it idles

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Sherry_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry PL_R1_MV_WALK decision: after more than 60 blocked frames picks a turn heading
    (toward the nearest enemy if under 3000) and goes to PL_R1_MV_RUN. with SPL_FLG_LEFT_BEHIND,
    goes to PL_R1_MV_RUN or PL_R1_MV_STAND by enemy distance, turning away between, and clears the bit
    under 4000 from the goal. otherwise goes to PL_R1_MV_STAND (setting 0x2000) over 8000 from
    the goal, SPL_R1_FACE_PLAYER under 150, PL_R1_MV_RUN over 2000, or PL_R1_MV_BACK under 2000 by the player test; else steers
    (away from an enemy under 1500 ahead, or toward Dest) and calls Oma_Spl_updown_ck

    pEm       sub-player enemy
 */
static VOID Sherry_mv01_br(register ENEMY_WORK* pEm);

/*
    Sherry PL_R1_MV_RUN decision: blocked handling as Sherry_mv01_br, then runs the turn to
    Sake_dir while SPL_FLG_AVOID_TURN and Sake_timer are set. with SPL_FLG_LEFT_BEHIND turns away from the
    enemy, going to PL_R1_MV_STAND beyond 7000, and clears the bit under 3000 from the goal.
    otherwise goes to PL_R1_MV_STAND (setting 0x2000) over 8000 from the goal or PL_R1_MV_WALK under 1000,
    else steers and calls Oma_Spl_updown_ck

    pEm       sub-player enemy
 */
static VOID Sherry_mv02_br(register ENEMY_WORK* pEm);

/*
    Sherry PL_R1_MV_ITEM_GET decision: empty
 */
static VOID Spl_nop_br(VOID);

/*
    steps motion 6 forward and then backwards with the given motion tables like Aida_mv06;
    no table or call refers to it

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Sherry_mv06_br(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry SPL_R1_FACE_PLAYER decision: same behaviour as Aida_mv0a; the pointer local for
    G.Player.Cdir_y is kept for code generation

    pEm       sub-player enemy
 */
static VOID Sherry_mv06(register ENEMY_WORK* pEm);

/*
    Sherry SPL_R1_BACK_GOAL decision, like Aida_mv0b_br_1 with SPL_R1_FACE_PLAYER under 100 from the
    goal and without the player-speed test. it starts the Timer0 count at 50, but
    Aida_mv03 resets it to 60 on the first frame

    pEm       sub-player enemy
 */
static VOID Sherry_mv0b_br(register ENEMY_WORK* pEm);

#endif      // _SPL_AUTO_C_

/*
    damage reaction for PL_R1_DM_FLINCH_0/1: stops, plays motion 5 with sound, with the neck
    locked and Damage_cnt bit 0x80 set; then returns to PL_R1_MV_STAND

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
VOID Spl_dm00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    damage reaction for PL_R1_DM_STAGGER_0/1: as Spl_dm00 with motion 3 or 4 and Spd_x -200 or 200
    by Routine_1 parity, moving while Hokan_flg is nonzero

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
VOID Spl_dm01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    death: plays motion 2 with sound, disables neck rotation and sets SYS_GAME_OVER at the
    start; goes to PL_R0_DEAD when the motion ends. calls Foot_set_pl while Hokan_flg is 0

    pEm       sub-player enemy
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
VOID Spl_die00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    pTbefore_func callback installed by Spl_in41: runs Aida_Jh_move

    pEm       sub-player enemy
 */
VOID Aida_before(register ENEMY_WORK* pEm);

/*
    empty pTafter_func callback

    pEm       unused
 */
VOID Aida_after(register ENEMY_WORK* pEm);

/*
    makes two points at distance ll from the player, at the player's Cdir_y plus dir and
    plus dir2; writes the x and z of the one nearer to G.pEm (the first on a tie) to
    pPos, leaving vy unwritten

    ll        distance of both points from the player
    dir       heading offset of the first point, added to the player's Cdir_y
    dir2      heading offset of the second point
    pPos      receives x and z of the nearer point
    returns   XZ distance from G.pEm to the nearer point
 */
ULONG Spl_soba_pos_set(register SHORT ll, register SHORT dir, register SHORT dir2, register SVECTOR* pPos);

/*
    finds the three nearest enemies. clears pSpl_near_em; when Enemy_num is nonzero, scans
    the slots from G.pEnemy[2], skipping inactive ones and EM_TYPE_STOP_FLG |
    EM_TYPE_SCE_FLG, and stores each one's XZ distance from pEm in L_spl. the three nearest
    with Life >= 0 and a clear neck-to-neck line go to pSpl_near_em, nearest first, with Em_l
    (0xFFFF for an empty slot) and Em_dir; their L_spl bits 30-31 get the rank 1-3 and Dir_spl
    the direction back toward pEm

    pEm       sub-player enemy that does the scan
 */
VOID Spl_enemy_ck(register ENEMY_WORK* pEm);

/*
    chooses the move type 0-10 from the near enemies. a point is "ahead" when Goto00_ck
    with step 0x400 returns 0. with no near enemy: 0. with any closer than Lim, judged from
    pEm: exactly one such gives 1 (ahead) or 3 (not); two or more give 5 (all ahead), 7
    (none ahead) or 9 (mixed). with none closer than Lim, judged from the player: one near
    enemy gives 2 or 4; two or more give 6, 8 or 10

    pEm       sub-player enemy
    Lim       distance limit for the near enemies judged from pEm
    returns   move type 0-10
 */
ULONG Spl_em_pos_ck(register ENEMY_WORK* pEm, register ULONG Lim);

/*
    picks a near enemy: the last (farthest) one for which pEm's Goto00_ck with step 0x400
    returns 0; failing that the last of the other near enemies; or 0 with none

    pEm       sub-player enemy
    returns   ENEMY_WORK address, 0 if none
 */
ULONG Spl_em_cdir_ck(register ENEMY_WORK* pEm);

/*
    picks the last near enemy that is neither pYo nor the player's current target
    (G.Player.pEnemy_ptr); failing that the player's target if it is among the near
    enemies; else 0

    pEm       unused
    pYo       enemy to exclude
    returns   ENEMY_WORK address, 0 if none
 */
ULONG Spl_pllock_get(register ENEMY_WORK* pEm, register ENEMY_WORK* pYo);

/*
    damages the sub-player (G.pEnemy[1]) on behalf of pEm: takes Down_life from its Life and
    SaveData.Spl_life and sets Routine_0 PL_R0_DAMAGE with Routine_1 = Cdir_ck(pEm, sub-player). does
    nothing while its Damage_cnt is nonzero

    pEm         attacker
    Down_life   life points removed
    Mode        bit 0: clamp a negative life to 0; bit 1: add PL_R1_DM_STAGGER_0 to Routine_1; with 0, a negative
                life sets Routine_0 PL_R0_DIE. other values give no return value
    returns     Damage_cnt if nonzero; 2 when Mode 0 killed it; else 0
 */
#ifdef SPL_AUTO_TU_ALT_DECL
INT Spl_life_down();
#else
ULONG Spl_life_down(register ENEMY_WORK* pEm, register LONG Down_life, register ULONG Mode);
#endif

#endif      // SPL_AUTO_H
