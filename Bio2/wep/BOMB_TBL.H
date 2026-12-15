/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\wep\BOMB_TBL.H
 */

#ifndef _BOMB_TBL_H_
#define _BOMB_TBL_H_

// bomb polygon blast distance per frame (30 frames); row picked by Cnt0 bit 15
SHORT Bomb_tbl[2][30] =
{
    {
        30,     59,     87,     114,    140,    165,    189,    212,    234,    255,    275,    294,    312,    329,    345,      // 0-14 //
        360,    374,    387,    399,    410,    420,    429,    437,    444,    450,    455,    459,    462,    464,    465      // 15-29 //
    },
    {
        180,    354,    522,    684,    840,    990,    1134,   1272,   1404,   1530,   1650,   1764,   1872,   1974,   2070,     // 0-14 //
        2160,   2244,   2322,   2394,   2460,   2520,   2574,   2622,   2664,   2700,   2730,   2754,   2772,   2784,   2790     // 15-29 //
    },
};

#endif      // _BOMB_TBL_H_
