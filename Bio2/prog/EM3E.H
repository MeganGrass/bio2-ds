/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM3E.H
 */

#ifndef EM3E_H
#define EM3E_H

#include "DEF\TYPES.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "CONFIG.H"
#include "ROOM.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "SCA.H"
#include "OMA.H"
#include "JOINT.H"

#ifdef OVL_3D
#define EM_MAIN    Em23e
#else
#define EM_MAIN    Em13e
#endif

// functions of EM3E.C

/*
    runs the Em3e_routine_0 entry for Routine_0, unless STOP_ENEMY_MOVE is set
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    first-frame setup: goes to Routine_0 2, applies motion 0, sets Neck_no to
    0, disables the collision boxes (nOba 0) and shadow, sets Be_flg bits
    0xA and EM_TYPE_INIT_DONE and clears the first ten ENEMY_FREE words
 */
static VOID Em3e_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays the motions selected by Routine_1, then goes to Routine_0 2.  10
    plays motion 0 then 1; 11 plays 1 then 0, both reversed; any other
    starting value plays motion Routine_1 >> 1, reversed when odd.  12 and
    13 are the play steps
 */
static VOID Em3e_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; the Routine_0 2 idle state
 */
static VOID Em3e_wait(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; the Routine_0 3 state
 */
static VOID Em3e_sce(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif    // EM3E_H
