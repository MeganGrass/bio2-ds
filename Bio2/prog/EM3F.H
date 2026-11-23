/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM3F.H
 */
#ifndef EM3F_H
#define EM3F_H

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

#ifdef OVL_3E
#define EM_MAIN    Em23f
#else
#define EM_MAIN    Em13f
#endif

// ---- functions of EM3F.C ----

// per-frame update: dispatches to the current Routine_0 state, then switches to the final
// routine once Sce_free0 is set
VOID EM_MAIN(ENEMY_WORK* pEm);

// sets up the initial routine state, pose, shadow, and flags for a freshly spawned enemy
static VOID Em3f_init(ENEMY_WORK* pEm);

// runs the joint motion and adjusts several parts' heights as the motion advances
static VOID Em3f_main(ENEMY_WORK* pEm);

// empty; no behavior
static VOID Em3f_wait(ENEMY_WORK* pEm);

// routine 3, entered from EM_MAIN when Sce_free0 is set: sets the parts' final heights,
// plays motion 0x3B00, then runs the joint motion until it finishes
static VOID Em3f_pose_reset(ENEMY_WORK* pEm);

#endif    // EM3F_H
