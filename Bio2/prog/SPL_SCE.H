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
    runs a sub-player (Spl) enemy's scenario step: sets up Type/root-check state for low Ids, dispatches to
    the Spl_sce handler selected by Routine_1 with motion data Kan and Seq, then plays footstep sounds from
    Sce_flg
*/
extern VOID Spl_Scenario(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    runs the Room_kan/Room_seq motion-table scenario step via Spl_sce_mv00
*/
static VOID Spl_sce00(register ENEMY_WORK* pEm);

/*
    runs the scenario step via Spl_sce_mv00 using the caller-supplied Kan/Seq motion data
*/
static VOID Spl_sce01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    runs the Sub0_kan/Sub0_seq motion-table scenario step via Spl_sce_mv00
*/
static VOID Spl_sce02(register ENEMY_WORK* pEm);

/*
    runs the Sub1_kan/Sub1_seq motion-table scenario step via Spl_sce_mv00
*/
static VOID Spl_sce03(register ENEMY_WORK* pEm);

/* walks toward the scenario point using Subpl_walk's speed row, then hands off to routine 6 (or 4) once
    Spl_sce_mv02 reports arrival */
static VOID Spl_sce04(register ENEMY_WORK* pEm);

/* runs toward the scenario point using Subpl_run's speed row, then hands off to routine 6 (or 5) once
    Spl_sce_mv02 reports arrival */
static VOID Spl_sce05(register ENEMY_WORK* pEm);

/*
    sets the standing motion and steps it forward with Joint_move
*/
static VOID Spl_sce06(register ENEMY_WORK* pEm);

/* walks toward the scenario point using the Pl_walk_mot table, then hands off to routine 6 (or 9) once
    Spl_sce_mv01 reports arrival */
static VOID Spl_sce09(register ENEMY_WORK* pEm);

/*
    runs the Room_kan/Room_seq motion-table scenario step via Spl_sce_mv04
*/
static VOID Spl_sce0a(register ENEMY_WORK* pEm);

/*
    runs the Sub0_kan/Sub0_seq motion-table scenario step via Spl_sce_mv04
*/
static VOID Spl_sce0c(register ENEMY_WORK* pEm);

/*
    runs the Sub1_kan/Sub1_seq motion-table scenario step via Spl_sce_mv04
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

/* walks toward the scenario point using Subpl_walk's speed row, checks for a stairs hit, then hands off to
    routine 6 (or 0x12) once Spl_sce_mv02 reports arrival */
static VOID Spl_sce0e(register ENEMY_WORK* pEm);

/*
    runs the Spl_sce_mv03 scenario step, then hands off to routine 6 (or 0x15) once it reports arrival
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

/* runs the sub-player death animation: raises or lowers Pos_y while Timer2/Timer3 count down, steps the
    motion with Joint_move, and spawns the death particle effects */
static VOID Spl_sce20(register ENEMY_WORK* pEm);

/* backs away from the scenario point using Subpl_back's speed row, then hands off to routine 6 (or 7) once
    Spl_sce_mv02 reports arrival */
static VOID Spl_sce07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    sidesteps using Subpl_ato's speed row, then hands off to routine 6 (or 8) once Spl_sce_mv02 reports arrival
*/
static VOID Spl_sce08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    runs the scenario step via Spl_sce_mv04 using the caller-supplied Kan/Seq motion data
*/
static VOID Spl_sce0b(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/* drives the entry's Joint_move step, selecting the flag bit that becomes bit 16 of its flags argument from
    Sce_flg bit 0x80 */
static VOID Spl_sce_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/* walks the enemy toward Dest_x/Dest_z, playing a footstep sound on the sequence's foot-down bit, and
    reports whether the destination was reached */
static UCHAR Spl_sce_mv01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/* turns and moves the enemy toward Dest_x/Dest_z at a rate derived from Sce_free0, playing a footstep sound
    on the sequence's foot-down bit, and reports whether the destination is within 100 units */
static UCHAR Spl_sce_mv02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/* moves the enemy toward Dest_x via Goto01, playing a footstep sound on the sequence's foot-down bit, and
    reports whether the destination was reached */
static UCHAR Spl_sce_mv03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/* drives the entry's Joint_move step with speed from Spd_get, selecting the flag bit that becomes bit 16 of
    its flags argument from Sce_flg bit 0x80 */
static VOID Spl_sce_mv04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

#endif // SPL_SCE_H
