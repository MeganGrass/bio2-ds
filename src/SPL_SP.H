/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SPL_SP.H
 */

#ifndef SPL_SP_H
#define SPL_SP_H

#include "TYPES.H"

#include "EM_SUB.H"

#define SPL_SP_MOTION        1    // Routine_2 of Spl_sp40_00 and Spl_sp44_00: first motion
#define SPL_SP_TIMER_START   2    // set up the timer
#define SPL_SP_TIMER         3    // timed phase
#define SPL_SP_DONE          4    // finished
#define SPL_SP_SLOT3_CUE     5    // Routine_2 the handlers store in G.pEnemy[3]

typedef struct
{
    ULONG Hdr[3];       // vertex frame 0 offset, frame length in bytes, block count (low 16 bits of Hdr[2])
    struct
    {
        SHORT Weight;   // blend weight of the block, ONE = full
        SHORT Hi;       // position frame index of the block
    } Blk[2];
} SA_HEAD;

/*
    handler of enemy Routine_0 SPL_R0_SP for Ids 0x40 and up: runs Spl_sp[Id - 0x40][Routine_1]. only Routine_1 0
    of Ids 0x40, 0x44 and 0x46 has a handler; the other table entries are 0 and are called unchecked

    pEm     enemy
    Kan     motion data, passed to the handler (ignored by both handlers)
    Seq     motion data, passed to the handler (ignored by both handlers)
 */
VOID Spl_Sp_Move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    special move of Id 0x40: plays the room motion tables with JointMove, animates the morph weights
    of parts 0 and 0x10, spawns effects and moves mouth and neck textures; sets enemy slot 3's
    Routine_2 to SPL_SP_SLOT3_CUE at Move_cnt 70. afterwards a 151-frame timer adds weight changes and effects and
    advances slot 3's Routine_2 twice

    pEm     enemy
    Kan     unused, the room tables are used
    Seq     unused, the room tables are used
 */
static VOID Spl_sp40_00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    special move of Ids 0x44 and 0x46: plays the room motion tables with JointMove, animates the morph
    weights of parts 0 and 0xF, spawns effects and moves mouth, neck and eye textures; sets enemy
    slot 3's Routine_2 to SPL_SP_SLOT3_CUE at Move_cnt 70. afterwards sets Timer0 to 150 and stops

    pEm     enemy
    Kan     unused, the room tables are used
    Seq     unused, the room tables are used
 */
static VOID Spl_sp44_00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

#endif      // SPL_SP_H
