/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SPL_SCE.H
 */

#ifndef SPL_SCE_H
#define SPL_SCE_H

#include "TYPES.H"

#include "EM_SUB.H"

#define SPL_SCE_TURN         1    // Routine_2 of the walk handlers: turning
#define SPL_SCE_MOVE         2    // Routine_2 of the walk handlers: moving
#define SPL_SCE_PLAY         1    // Routine_2 of the motion handlers: playing
#define SPL_SCE_END          2    // Routine_2 after the end with SCE_FLG_LOOP_ON

/*
    PL_R0_SCENARIO handler: scripted movement by Routine_1 (DEST_*). for Ids below 0x10, sets
    EM_TYPE_SCE_FLG | EM_TYPE_ROOTCK_OFF when EM_TYPE_SCE_FLG is clear and, without
    EM_TYPE_ROOTCK_OFF, runs Root_ck toward Sce_free2/Sce_free3. Ids 0x10-0x1F replace Kan
    and Seq with their own tables. calls Spl_sce[Routine_1] unless SCE_FLG_HALF_SPEED and
    SCE_FLG_HALF_SPEED_PHASE are both set, toggles the phase bit, then calls Foot_set_pl for
    each SCE_FLG_FOOT_LOCK_R/L bit set

    pEm       enemy to move
    Kan       joint table address passed to the handler
    Seq       sequence table address passed to the handler
 */
VOID Spl_Scenario(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

#ifdef _SPL_SCE_C_

/*
    runs Spl_sce_mv00 with the room motion tables

    pEm       enemy to move
 */
static VOID Spl_sce00(register ENEMY_WORK* pEm);

/*
    runs Spl_sce_mv00 with the caller's Kan/Seq tables

    pEm       enemy to move
    Kan       joint table address
    Seq       sequence table address
 */
static VOID Spl_sce01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    runs Spl_sce_mv00 with the Sub0 motion tables

    pEm       enemy to move
 */
static VOID Spl_sce02(register ENEMY_WORK* pEm);

/*
    runs Spl_sce_mv00 with the Sub1 motion tables

    pEm       enemy to move
 */
static VOID Spl_sce03(register ENEMY_WORK* pEm);

/*
    walk to Dest: turns to face it (Spl_sce_mv01), then moves at the Subpl_walk speed
    (Spl_sce_mv02), calling Oma_Spl_updown_ck. when under 100 away, sets Room_flg
    Set_flg_no and goes to Routine_1 DEST_IDLE, or with SCE_FLG_LOOP_ON stays in DEST_WALK at SPL_SCE_MOVE

    pEm       enemy to move
 */
static VOID Spl_sce04(register ENEMY_WORK* pEm);

/*
    run to Dest: as Spl_sce04 with the Subpl_run speed, turning with motion 0 and moving
    with motion 1; SCE_FLG_LOOP_ON stays in DEST_RUN

    pEm       enemy to move
 */
static VOID Spl_sce05(register ENEMY_WORK* pEm);

/*
    starts the idle motion (2), then plays it from the Sub0 tables

    pEm       enemy to move
 */
static VOID Spl_sce06(register ENEMY_WORK* pEm);

/*
    back to Dest: sets a negative Subpl_back speed and motion 0, so Spl_sce_mv02 turns
    away from Dest and moves backwards toward it. arrival as Spl_sce04;
    SCE_FLG_LOOP_ON stays in DEST_BACK

    pEm       enemy to move
    Kan       joint table address passed to Spl_sce_mv02
    Seq       sequence table address passed to Spl_sce_mv02
 */
static VOID Spl_sce07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    as Spl_sce07 with the Subpl_ato speed and motion 1; SCE_FLG_LOOP_ON stays in
    DEST_SBACK. the speed is stored as a word, so a nonzero value also sets Spd_y to -1

    pEm       enemy to move
    Kan       joint table address passed to Spl_sce_mv02
    Seq       sequence table address passed to Spl_sce_mv02
 */
static VOID Spl_sce08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    turn to face Dest with the walk motion; when Spl_sce_mv01 returns 1, sets Room_flg
    Set_flg_no and goes to Routine_1 DEST_IDLE, or with SCE_FLG_LOOP_ON to DEST_TURN at SPL_SCE_END, which
    does nothing

    pEm       enemy to move
 */
static VOID Spl_sce09(register ENEMY_WORK* pEm);

/*
    runs Spl_sce_mv04 with the room motion tables

    pEm       enemy to move
 */
static VOID Spl_sce0a(register ENEMY_WORK* pEm);

/*
    runs Spl_sce_mv04 with the caller's Kan/Seq tables

    pEm       enemy to move
    Kan       joint table address
    Seq       sequence table address
 */
static VOID Spl_sce0b(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    runs Spl_sce_mv04 with the Sub0 motion tables

    pEm       enemy to move
 */
static VOID Spl_sce0c(register ENEMY_WORK* pEm);

/*
    runs Spl_sce_mv04 with the Sub1 motion tables

    pEm       enemy to move
 */
static VOID Spl_sce0d(register ENEMY_WORK* pEm);

/*
    empty handler for Spl_sce slot 14
 */
static VOID Spl_sce_none0e(VOID);

/*
    empty handler for Spl_sce slot 15
 */
static VOID Spl_sce_none0f(VOID);

/*
    empty handler for Spl_sce slot 16
 */
static VOID Spl_sce_none10(VOID);

/*
    empty handler for Spl_sce slot 17
 */
static VOID Spl_sce_none11(VOID);

/*
    entry PLC_FORWARD_ALT: as Spl_sce04, but takes stairs in place of Oma_Spl_updown_ck.
    when SCA_HIT_STAIRS is set in the high half of Sca_info and Sca_hit_stairs succeeds,
    that call has set Routine_1 PL_R1_SCE_STAIRS, and it returns without walking on; the
    stair walk ends by setting the Set_flg_no Room_flg and going to DEST_IDLE.
    SCE_FLG_LOOP_ON stays in Routine_1 PLC_FORWARD_ALT

    pEm       enemy to move
 */
static VOID Spl_sce0e(register ENEMY_WORK* pEm);

/*
    empty handler for Spl_sce slot 19
 */
static VOID Spl_sce_none13(VOID);

/*
    empty handler for DEST_STOP
 */
static VOID Spl_sce_none14(VOID);

/*
    entry 0x15: turns to the heading in Dest_x with the walk motion (Spl_sce_mv03); when
    done, sets Room_flg Set_flg_no and goes to Routine_1 DEST_IDLE, or with SCE_FLG_LOOP_ON to
    DEST_DIR at SPL_SCE_END, which does nothing

    pEm       enemy to move
 */
static VOID Spl_sce12(register ENEMY_WORK* pEm);

/*
    empty; not in the handler table
 */
static VOID Spl_sce16(VOID);

/*
    empty; not in the handler table
 */
static VOID Spl_sce17(VOID);

/*
    empty; not in the handler table
 */
static VOID Spl_sce18(VOID);

/*
    entry 0x20: plays motion 13 from the Sub1 tables with neck rotation disabled, doing
    nothing once it ends. each frame until then Null_pos_set places pEm from the motion with
    the heading turned by 0x800; the Pos_y steps of +-50 counted by Timer2/Timer3 are made
    before it and overwritten by it. spawns effects at part 8 on even motion frames 42-98
    and on frames 100-104, where it also sets PARTS_BE_COLOR_PLUS and colour values on parts 8
    and 0

    pEm       enemy to move
 */
static VOID Spl_sce20(register ENEMY_WORK* pEm);

/*
    plays the current motion once, with Hokan_flg 7 (0 with SCE_FLG_NO_HOKAN) and the
    Joint_move direction taken from SCE_FLG_REVERSE. adds Sce_free0 to Cdir_y each frame
    and Sce_free1 when the motion ends; the end goes to Routine_2 SPL_SCE_END (idle), or stays at SPL_SCE_PLAY
    with SCE_FLG_LOOP_ON. SCE_FLG_DOUBLE_SPEED advances the motion a second time per frame;
    an end on that pass adds Sce_free1 and then Sce_free0 too

    pEm       enemy to move
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Spl_sce_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    while pEm's heading is more than 0x15E from the direction to Dest, turns toward it by
    Sce_free0, plays the motion and footstep sounds and returns 0; else returns 1. does
    not change the position

    pEm       enemy to move
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
    returns   0 while turning, 1 once facing Dest
 */
static UCHAR Spl_sce_mv01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    turns by Sce_free0 toward Dest (away from it when Spd_x is negative), moves by the
    speed, plays the motion and footstep sounds

    pEm       enemy to move
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
    returns   1 when the XZ distance to Dest is under 100, else 0
 */
static UCHAR Spl_sce_mv02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    while pEm's heading is more than 0x80 from the angle Dest_x, turns toward it by the
    step Dest_z, plays the motion and footstep sounds and returns 0; else returns 1

    pEm       enemy to move
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
    returns   0 while turning, 1 once within 0x80 of the angle
 */
static UCHAR Spl_sce_mv03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    as Spl_sce_mv00, but also takes the speed from the motion (Spd_get, R_flg from
    SCE_FLG_REVERSE; once more on entry with SCE_FLG_SPD_INIT), moves by it with
    Add_speedXYZ (twice with SCE_FLG_DOUBLE_SPEED) and plays footstep sounds

    pEm       enemy to move
    Kan       joint table address passed to Joint_move
    Seq       sequence table address passed to Joint_move
 */
static VOID Spl_sce_mv04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

#endif      // _SPL_SCE_C_

#endif      // SPL_SCE_H
