/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SPL_SP.H
 */

#ifndef SPL_SP_H
#define SPL_SP_H

#include "DEF\TYPES.H"

extern const UCHAR Spl_sp40_kuchi3_rom[33];    // Spl_sp40_00's mouth (kuchi) poly-id table: count + 32 ids
extern const UCHAR Spl_sp40_kuchi4_rom[12];    // Spl_sp40_00's mouth (kuchi) poly-id table: count + 11 ids
extern const UCHAR Spl_sp40_kubi3_rom[14];     // Spl_sp40_00's neck (kubi) poly-id table: count + 13 ids
extern const UCHAR Spl_sp40_kubi4_rom[5];      // Spl_sp40_00's neck (kubi) poly-id table: count + 4 ids
extern const UCHAR Spl_sp44_kuchi3_rom[26];    // Spl_sp44_00's mouth (kuchi) poly-id table: count + 25 ids
extern const UCHAR Spl_sp44_kuchi4_rom[6];     // Spl_sp44_00's mouth (kuchi) poly-id table: count + 5 ids
extern const UCHAR Spl_sp44_kubi3_rom[4];      // Spl_sp44_00's neck (kubi) poly-id table: count + 3 ids
extern const UCHAR Spl_sp44_kubi4_rom[5];      // Spl_sp44_00's neck (kubi) poly-id table: count + 4 ids
extern const UCHAR Spl_sp44_me3_rom[9];        // Spl_sp44_00's eye (me) poly-id table: count + 8 ids
extern const UCHAR Spl_sp44_me4_rom[14];       // Spl_sp44_00's eye (me) poly-id table: count + 13 ids

/*
    dispatches to the special-move handler selected from Spl_sp[Id - 0x40][Routine_1]
    and runs it with the motion data Kan and Seq.
*/
extern VOID Spl_Sp_Move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    runs Id 0x40's special-move state machine: blends its sub-air-particle (SA) weight,
    spawns Esp particles, retextures its mouth/neck polys, and hands motion off to Joint_move.
*/
static VOID Spl_sp40_00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    runs Id 0x44/0x46's special-move state machine: blends its sub-air-particle (SA) weight,
    spawns Esp particles, retextures its mouth/neck/eye polys, and hands motion off to Joint_move.
*/
static VOID Spl_sp44_00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

#endif // SPL_SP_H
