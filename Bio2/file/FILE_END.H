/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\file\FILE_END.H
 */

#ifndef _FILE_END_H_
#define _FILE_END_H_

// END10-18_TIM file codes, by Tim_no & 0xFF; entry 9 (END19_TIM) is never selected
#ifdef LOCALE_JA_JP
USHORT Ending_tim_sect_tbl[10] =
{
    END10_TIM,   // 0 //
    END11_TIM,   // 1 //
    END12_TIM,   // 2 //
    END13_TIM,   // 3 //
    END14_TIM,   // 4 //
    END15_TIM,   // 5 //
    END16_TIM,   // 6 //
    END17_TIM,   // 7 //
    END18_TIM,   // 8 //
    END19_TIM    // 9 //
};
#else
USHORT Ending_tim_sect_tbl[9] =
{
    END10_TIM,   // 0 //
    END11_TIM,   // 1 //
    END12_TIM,   // 2 //
    END13_TIM,   // 3 //
    END14_TIM,   // 4 //
    END15_TIM,   // 5 //
    END16_TIM,   // 6 //
    END17_TIM,   // 7 //
    END18_TIM    // 8 //
};
#endif

#endif      // _FILE_END_H_
