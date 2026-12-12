/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2C.H
 */
#ifndef EM2C_H
#define EM2C_H

#include "TYPES.H"

#include "EM_SUB.H"

// entry name; OVL_2F selects the second copy of this overlay
#ifdef OVL_2F
#define EM_MAIN    Em22c
#else
#define EM_MAIN    Em12c
#endif

/*
    per-frame update: runs Em2c_Init when Routine_0 is 0 and Em2c_Move when it is 1

    pEm  enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    Routine_0 case 0: sets the routine word to 1, plays the first joint step,
    sets Damage_cnt to DAMAGE_CNT_HOLD, adds EM_BE_DYING, SC_AT,
    EM_BE_OBJ_INTERACT and KAGE_MASK to Be_flg, claims a shadow slot and spawns
    the effects

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2c_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 1: waits until Sce_free0 is nonzero, then plays motion 0 once
    and stays idle

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2c_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns one effect on each of parts 0-2; the second offset assignment
    (y 500) is overwritten before it is used

    pEm  enemy work
 */
static VOID Em2c_esp_set(ENEMY_WORK* pEm);

#endif      // EM2C_H
