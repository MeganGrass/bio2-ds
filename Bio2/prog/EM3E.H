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

// ---- functions of EM3E.C ----

// per-frame update: dispatches to the current Routine_0 state
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up a freshly spawned enemy: clears its overlay work area, resets
    the shared joint-move pose, shadow, and flags
 */
static VOID Em3e_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// movement dispatch by Routine_1: advances the shared joint-move sequence until it finishes
static VOID Em3e_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; unused wait routine
static VOID Em3e_wait(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; unused scenario routine
static VOID Em3e_sce(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif    // EM3E_H
