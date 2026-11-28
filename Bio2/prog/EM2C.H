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
    runs Em2c_Init when Routine_0 is 0 and Em2c_Move when it is 1
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    first-frame setup: sets the routine word to 1, steps the joint motion,
    sets Damage_cnt to 0x80 and Be_flg bits 0x44A, claims a shadow slot and
    spawns the effects
 */
static VOID Em2c_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits until Sce_free0 is nonzero, then plays motion 0 once and stays idle
 */
static VOID Em2c_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns one effect on each of parts 0-2; the second offset assignment
    (y 500) is overwritten before it is used
 */
static VOID Em2c_esp_set(ENEMY_WORK* pEm);

#endif // EM2C_H
