/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\MSG_SEL.H
 */

#ifndef _MSG_SEL_H_
#define _MSG_SEL_H_

/* Character-select profile text, [cursor][line][30], printed by Select_moji_print. Each line is a
   zero-terminated string of up to 29 characters; the unused bytes are zero. Control codes:
     ]      new line
     [ddd   wait ddd frames (three decimal digits)
     |d     text colour d
   Lines: 0 name, 1-3 weapons, 4 Ink Ribbon, 5-6 further items. */
UCHAR Select_str[4][7][30] =
{
    {   // 0: Ada //
        "Ada Wong]",                          // 0 //
        "[007Colt.S.A.A.]",                   // 1 //
        "[005MAC11]",                         // 2 //
        "[005Bow Gun]",                       // 3 //
        "[005Ink Ribbon]",                    // 4 //
        "[005Mixed Harb",                     // 5 //
        " "                                   // 6 //
    },
    {   // 1: Leon //
        "Leon S.Kennedy]",                    // 0 //
        "[007H&K VP70.]",                     // 1 //
        "[005Reminton M1100-P.]",             // 2 //
        "[005Desert Eagle 50A.E.]",           // 3 //
        "[005Ink Ribbon]",                    // 4 //
        "[005F.Aid Spray]",                   // 5 //
        "[005Blue Harb"                       // 6 //
    },
    {   // 2: Claire //
        "Claire Redfield]",                   // 0 //
        "[007M79 Grenade Launcher",           // 1 //
        "[005Grenade Flame Rounds",           // 2 //
        "[005Grenade Acid Rounds]",           // 3 //
        "[005Ink Ribbon]",                    // 4 //
        "[005F.Aid Spray]",                   // 5 //
        "[005Blue Harb"                       // 6 //
    },
    {   // 3: Chris //
        "Chris Redfield]",                    // 0 //
        "[007Beretta-M92FS.]",                // 1 //
        "[005Remington M1100.]",              // 2 //
        "[005Rocket Launcher]",               // 3 //
        "[005Ink Ribbon]",                    // 4 //
        "[005F.Aid Spray",                    // 5 //
        " "                                   // 6 //
    }
};

#endif      // _MSG_SEL_H_
