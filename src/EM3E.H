/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM3E.H
 */

#ifndef EM3E_H
#define EM3E_H

#include "TYPES.H"

#include "EM_SUB.H"

// overlay entry: Em23e in EM3E00 (OVL_3D), Em13e in EM3E01
#ifdef OVL_3D
#define EM_MAIN    Em23e
#else
#define EM_MAIN    Em13e
#endif

/*
    runs the Em3e_routine_0 handler for Routine_0, unless STOP_EM is set

    pEm    enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    first-frame setup: switches to Routine_0 2, applies motion 0, turns off the
    collision boxes (nOba 0) and shadow, sets EM_BE_DYING, SC_AT and
    EM_TYPE_SCE_FLG, and presets the first ten ENEMY_FREE words (word 0 JOINT_FWD)

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3e_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays the motion(s) selected by Routine_1, then returns to Routine_0 2

    pEm    enemy work; Routine_1 10 plays motion 0 then 1 forward, 11 plays
           motion 1 then 0 reversed, any other value plays motion
           Routine_1 >> 1, reversed when odd (12 and 13 are the play steps)
    Kan    joint table
    Seq    sequence table
 */
static VOID Em3e_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle state of Routine_0 2, does nothing

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3e_wait(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    state of Routine_0 3, does nothing

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3e_sce(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif      // EM3E_H
