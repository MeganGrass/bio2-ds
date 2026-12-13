/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM3F.H
 */

#ifndef EM3F_H
#define EM3F_H

#include "TYPES.H"

#include "EM_SUB.H"

#define EM3F_R0_WAIT               2    // Routine_0: wait for a script
#define EM3F_R0_POSE_RESET         3    // Routine_0: Em3f_pose_reset
#define EM3F_R1_PLAY               1    // Routine_1: motion playing

// overlay entry name: the one source builds both overlays, EM3F01 (Em13f) and EM3F00 (Em23f, OVL_3E)
#ifdef OVL_3E
#define EM_MAIN    Em23f
#else
#define EM_MAIN    Em13f
#endif

/*
    enemy 3F entry point; unless STOP_EM is set, runs the Routine_0 handler,
    then switches to Em3f_pose_reset when Sce_free0 is 1 (clearing it)

    pEm    this enemy's work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    first-frame setup: switches to Em3f_wait, starts motion 0, clears Neck_no
    and nOba, takes a shadow slot and clears its Be_flg (not drawn), sets
    EM_BE_DYING and SC_AT in Be_flg and EM_TYPE_SCE_FLG in Type

    pEm    this enemy's work
 */
static VOID Em3f_init(ENEMY_WORK* pEm);

/*
    plays motion 0 once while moving the Pos_y of parts 1, 2, 4, 6, 8 and 10
    by fixed steps in set Move_cnt ranges, then switches to Em3f_wait

    pEm    this enemy's work
 */
static VOID Em3f_main(ENEMY_WORK* pEm);

/*
    idle routine; does nothing

    pEm    this enemy's work, not used
 */
static VOID Em3f_wait(ENEMY_WORK* pEm);

/*
    sets the Pos_y of parts 1, 2, 4, 6, 8 and 10 to fixed values, plays motion
    0 from frame 59 until it ends, then switches to Em3f_wait

    pEm    this enemy's work
 */
static VOID Em3f_pose_reset(ENEMY_WORK* pEm);

#endif      // EM3F_H
