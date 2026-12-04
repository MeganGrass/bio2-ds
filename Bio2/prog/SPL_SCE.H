/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SPL_SCE.H
 */
#ifndef SPL_SCE_H
#define SPL_SCE_H

#include "DEF\TYPES.H"

/*
    Routine_0 4: scripted movement. for Ids below 0x10, without Type bit 0x4000 sets
    bits 0x5000; without bit 0x1000 runs Root_ck toward Sce_free2/Sce_free3. Ids
    0x10-0x1F use their own Kan/Seq tables. calls Spl_sce[Routine_1] unless Sce_flg bits
    SCE_FLG_SKIP_GATE and SCE_FLG_SKIP_TOGGLE are both set, toggles the latter, then
    calls Foot_set_pl for each SCE_FLG_FOOT_PL bit that is set
*/
extern VOID Spl_Scenario(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

#ifdef _SPL_SCE_C_

/*
    runs Spl_sce_mv00 with the room motion tables
*/
static VOID Spl_sce00(register ENEMY_WORK* pEm);

/*
    runs Spl_sce_mv00 with the caller's Kan/Seq tables
*/
static VOID Spl_sce01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    runs Spl_sce_mv00 with the Sub0 motion tables
*/
static VOID Spl_sce02(register ENEMY_WORK* pEm);

/*
    runs Spl_sce_mv00 with the Sub1 motion tables
*/
static VOID Spl_sce03(register ENEMY_WORK* pEm);

/*
    walk to Dest: turns to face it (Spl_sce_mv01), then moves at the Subpl_walk speed
    (Spl_sce_mv02), calling Oma_Spl_updown_ck. when under 100 away, sets Room_flg
    Set_flg_no and goes to Routine_1 6, or with SCE_FLG_HOLD_STEP stays in 4 at step 2
*/
static VOID Spl_sce04(register ENEMY_WORK* pEm);

/*
    run to Dest: as Spl_sce04 with the Subpl_run speed, turning with motion 0 and moving
    with motion 1; SCE_FLG_HOLD_STEP stays in Routine_1 5
*/
static VOID Spl_sce05(register ENEMY_WORK* pEm);

/*
    starts the idle motion (2), then plays it from the Sub0 tables
*/
static VOID Spl_sce06(register ENEMY_WORK* pEm);

/*
    turn to face Dest with the walk motion; when Spl_sce_mv01 returns 1, sets Room_flg
    Set_flg_no and goes to Routine_1 6, or with SCE_FLG_HOLD_STEP to 9 at step 2, which
    does nothing
*/
static VOID Spl_sce09(register ENEMY_WORK* pEm);

/*
    runs Spl_sce_mv04 with the room motion tables
*/
static VOID Spl_sce0a(register ENEMY_WORK* pEm);

/*
    runs Spl_sce_mv04 with the Sub0 motion tables
*/
static VOID Spl_sce0c(register ENEMY_WORK* pEm);

/*
    runs Spl_sce_mv04 with the Sub1 motion tables
*/
static VOID Spl_sce0d(register ENEMY_WORK* pEm);

/*
    empty handler for Routine_1 0x0E
*/
static VOID Spl_sce_none0e(VOID);

/*
    empty handler for Routine_1 0x0F
*/
static VOID Spl_sce_none0f(VOID);

/*
    empty handler for Routine_1 0x10
*/
static VOID Spl_sce_none10(VOID);

/*
    empty handler for Routine_1 0x11
*/
static VOID Spl_sce_none11(VOID);

/*
    empty handler for Routine_1 0x13
*/
static VOID Spl_sce_none13(VOID);

/*
    empty handler for Routine_1 0x14
*/
static VOID Spl_sce_none14(VOID);

/*
    entry 0x12: as Spl_sce04, but in place of Oma_Spl_updown_ck, when bit 4 of
    Sca_info's high half is set and Sca_hit_stairs starts a stair walk, it returns
    without moving; SCE_FLG_HOLD_STEP stays in Routine_1 0x12
*/
static VOID Spl_sce0e(register ENEMY_WORK* pEm);

/*
    entry 0x15: turns to the heading in Dest_x with the walk motion (Spl_sce_mv03); when
    done, sets Room_flg Set_flg_no and goes to Routine_1 6, or with SCE_FLG_HOLD_STEP to
    0x15 at step 2, which does nothing
*/
static VOID Spl_sce12(register ENEMY_WORK* pEm);

/*
    stub, not referenced by the handler table
*/
static VOID Spl_sce16(VOID);

/*
    stub, not referenced by the handler table
*/
static VOID Spl_sce17(VOID);

/*
    stub, not referenced by the handler table
*/
static VOID Spl_sce18(VOID);

/*
    entry 0x20: plays motion 13 from the Sub1 tables with neck rotation disabled, doing
    nothing once it ends. each frame until then Null_pos_set places pEm from the motion with the heading turned by 0x800; the
    Pos_y steps of +-50 counted by Timer2/Timer3 are made before it and overwritten by
    it. spawns effects at part 8 on even motion frames 42-98 and on frames 100-104,
    where it also sets Be_flg bit 0x80 and Free values on parts 8 and 0
*/
static VOID Spl_sce20(register ENEMY_WORK* pEm);

/*
    back to Dest: sets a negative Subpl_back speed and motion 0, so Spl_sce_mv02 turns
    away from Dest and moves backwards toward it. arrival as Spl_sce04;
    SCE_FLG_HOLD_STEP stays in Routine_1 7
*/
static VOID Spl_sce07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    as Spl_sce07 with the Subpl_ato speed and motion 1; SCE_FLG_HOLD_STEP stays in
    Routine_1 8. the speed is stored as a word, so a nonzero value also sets Spd_y to -1
*/
static VOID Spl_sce08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    runs Spl_sce_mv04 with the caller's Kan/Seq tables
*/
static VOID Spl_sce0b(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    plays the current motion once, with Hokan_flg 7 (0 with SCE_FLG_NO_HOKAN) and bit 16
    of the Joint_move flags taken from SCE_FLG_JOINT_HI. adds Sce_free0 to Cdir_y each
    frame and Sce_free1 when the motion ends; the end goes to Routine_2 2 (idle), or
    stays at 1 with SCE_FLG_HOLD_STEP. SCE_FLG_DUAL_MOVE advances the motion a second
    time per frame; an end on that pass adds Sce_free1 and then Sce_free0 too
*/
static VOID Spl_sce_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    while pEm's heading is more than 0x15E from the direction to Dest, turns toward it by
    Sce_free0, plays the motion and footstep sounds and returns 0; else returns 1. does
    not change the position
*/
static UCHAR Spl_sce_mv01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    turns by Sce_free0 toward Dest (away from it when Spd_x is negative), moves by the
    speed, plays the motion and footstep sounds, and returns 1 when the XZ distance to
    Dest is under 100
*/
static UCHAR Spl_sce_mv02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    while pEm's heading is more than 0x80 from the angle Dest_x, turns toward it by the
    step Dest_z, plays the motion and footstep sounds and returns 0; else returns 1
*/
static UCHAR Spl_sce_mv03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    as Spl_sce_mv00, but also takes the speed from the motion (Spd_get, R_flg from
    SCE_FLG_JOINT_HI; once more on entry with SCE_FLG_SPD_INIT), moves by it with
    Add_speedXYZ (twice on a dual-move frame) and plays footstep sounds
*/
static VOID Spl_sce_mv04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

#endif      // _SPL_SCE_C_

#endif // SPL_SCE_H
