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

// these ten symbols are declared only: nothing defines or references them. Spl_sp40_00 and Spl_sp44_00
// each build their polygon lists (count byte + polygon indices) as local arrays of these sizes
extern const UCHAR Spl_sp40_kuchi3_rom[33];    // Spl_sp40_00's GT3 mouth (kuchi) list: count + 32 indices
extern const UCHAR Spl_sp40_kuchi4_rom[12];    // Spl_sp40_00's GT4 mouth (kuchi) list: count + 11 indices
extern const UCHAR Spl_sp40_kubi3_rom[14];     // Spl_sp40_00's GT3 neck (kubi) list: count + 13 indices
extern const UCHAR Spl_sp40_kubi4_rom[5];      // Spl_sp40_00's GT4 neck (kubi) list: count + 4 indices
extern const UCHAR Spl_sp44_kuchi3_rom[26];    // Spl_sp44_00's GT3 mouth (kuchi) list: count + 25 indices
extern const UCHAR Spl_sp44_kuchi4_rom[6];     // Spl_sp44_00's GT4 mouth (kuchi) list: count + 5 indices
extern const UCHAR Spl_sp44_kubi3_rom[4];      // Spl_sp44_00's GT3 neck (kubi) list: count + 3 indices
extern const UCHAR Spl_sp44_kubi4_rom[5];      // Spl_sp44_00's GT4 neck (kubi) list: count + 4 indices
extern const UCHAR Spl_sp44_me3_rom[9];        // Spl_sp44_00's GT3 eye (me) list: count + 8 indices
extern const UCHAR Spl_sp44_me4_rom[14];       // Spl_sp44_00's GT4 eye (me) list: count + 13 indices

/*
    runs the handler Spl_sp[Id - 0x40][Routine_1] with the motion data Kan and Seq. only
    Routine_1 0 of Ids 0x40, 0x44 and 0x46 has a handler; the other entries are 0 and are
    not checked for.
*/
extern VOID Spl_Sp_Move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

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
