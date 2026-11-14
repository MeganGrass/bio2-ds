/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM2C.H
 */
#ifndef EM2C_H
#define EM2C_H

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

#ifdef OVL_2F
#define EM_MAIN    Em22c
#else
#define EM_MAIN    Em12c
#endif

/*
    dispatches the enemy main routine by Routine_0
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up the enemy on first entry and starts its joint motion
*/
static VOID Em2c_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    advances the enemy's joint motion once it is clear to move
*/
static VOID Em2c_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs three particle effects on parts 0-2; the first vector setup is
    overwritten before use
*/
static VOID func_8010014C(ENEMY_WORK* pEm);

#endif // EM2C_H
