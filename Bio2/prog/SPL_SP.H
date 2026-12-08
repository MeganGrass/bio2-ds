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

#include "DEF\TYPES.H"

// per-part SA (morph) header found at PARTS_W.pSa_dat_head: three header words, then one word per
// morph block. Spl_sp40_00 animates the weight in Blk[1] and Spl_sp44_00 the weight in Blk[0].
typedef struct
{
    ULONG Hdr[3];       // frame data offset, frame length and block count; read by Sa_parts_allmv
    struct
    {
        SHORT Weight;   // morph blend weight, animated by these state machines
        SHORT Hi;       // frame index, read by Sa_parts_allmv; not accessed by SPL_SP.C
    } Blk[2];
} SA_HEAD;

/*
    runs the handler Spl_sp[Id - 0x40][Routine_1] with the motion data Kan and Seq. only
    Routine_1 0 of Ids 0x40, 0x44 and 0x46 has a handler; the other entries are 0 and are
    not checked for.
*/
VOID Spl_Sp_Move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Id 0x40's special move (Kan and Seq are ignored; the room motion tables are used). while
    Joint_move plays it: enables part 0x10, sets Be_flg bit 0x8000 on parts 9..0xB, animates the
    SA (morph) weights of parts 0 and 0x10, spawns effects, moves texture UVs on several parts and
    polygon lists, and sets enemy slot 3's Routine_2 to 5. after the motion it runs a 151-frame
    timer with more weight changes and effects, advancing slot 3's Routine_2 twice.
*/
static VOID Spl_sp40_00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    special move of Ids 0x44 and 0x46 (Kan and Seq are ignored; the room motion tables are used).
    while Joint_move plays it: enables part 0xF, animates the SA (morph) weights of parts 0 and
    0xF, spawns effects, moves texture UVs on several parts and polygon lists (mouth, neck, eye),
    and sets enemy slot 3's Routine_2 to 5. after the motion it only sets Timer0 to 150 and stops.
*/
static VOID Spl_sp44_00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

#endif // SPL_SP_H
