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

#define EM3E_R0_WAIT                  2    // Routine_0: wait for a script
#define EM3E_R0_SCE                   3    // Routine_0: empty scripted state
#define EM3E_R1_PLAY_PAIR             10   // Routine_1: motion 0 then 1
#define EM3E_R1_PLAY_PAIR_REV         11   // motion 1 then 0, reversed
#define EM3E_R1_PLAY_FIRST            12   // play step of the pair
#define EM3E_R1_PLAY_LAST             13   // play step of the pair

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
    first-frame setup: switches to Routine_0 EM3E_R0_WAIT, applies motion 0, turns off the
    collision boxes (nOba 0) and shadow, sets EM_BE_DYING, SC_AT and
    EM_TYPE_SCE_FLG, and presets the first ten EmFree words (word 0 JOINT_FWD)

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3e_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays the motion(s) selected by Routine_1, then returns to Routine_0 EM3E_R0_WAIT

    pEm    enemy work; EM3E_R1_PLAY_PAIR plays motion 0 then 1 forward, PLAY_PAIR_REV plays
           motion 1 then 0 reversed, any other value plays motion
           Routine_1 >> 1, reversed when odd (PLAY_FIRST and PLAY_LAST are the play steps)
    Kan    joint table
    Seq    sequence table
 */
static VOID Em3e_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle state of EM3E_R0_WAIT, does nothing

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3e_wait(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    state of EM3E_R0_SCE, does nothing

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em3e_sce(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif      // EM3E_H
