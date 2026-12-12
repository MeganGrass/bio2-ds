/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\file\FILE_RDT.H
 */

#ifndef _FILE_RDT_H_
#define _FILE_RDT_H_

#define RDT_ALT_OFS (ROOMA000_RDT - ROOM1000_RDT)  // file code offset added to Rdt_tbl entries for the alternate RDT set

// Stage 1 RDT file codes, by Room_no
USHORT Rdt_tbl1[30] =
{
    ROOM1000_RDT,   // 0 //
    ROOM1010_RDT,   // 1 //
    ROOM1020_RDT,   // 2 //
    ROOM1030_RDT,   // 3 //
    ROOM1040_RDT,   // 4 //
    ROOM1050_RDT,   // 5 //
    ROOM1060_RDT,   // 6 //
    ROOM1070_RDT,   // 7 //
    ROOM1080_RDT,   // 8 //
    ROOM1090_RDT,   // 9 //
    ROOM10A0_RDT,   // 10 //
    ROOM10B0_RDT,   // 11 //
    ROOM10C0_RDT,   // 12 //
    ROOM10D0_RDT,   // 13 //
    ROOM10E0_RDT,   // 14 //
    ROOM10F0_RDT,   // 15 //
    ROOM1100_RDT,   // 16 //
    ROOM1110_RDT,   // 17 //
    ROOM1120_RDT,   // 18 //
    ROOM1130_RDT,   // 19 //
    ROOM1140_RDT,   // 20 //
    ROOM1150_RDT,   // 21 //
    ROOM1160_RDT,   // 22 //
    ROOM1170_RDT,   // 23 //
    ROOM1180_RDT,   // 24 //
    ROOM1190_RDT,   // 25 //
    ROOM11A0_RDT,   // 26 //
    ROOM11B0_RDT,   // 27 //
    ROOM11C0_RDT,   // 28 //
    ROOM11D0_RDT    // 29 //
};

// Stage 2 RDT file codes, by Room_no
USHORT Rdt_tbl2[28] =
{
    ROOM2000_RDT,   // 0 //
    ROOM2010_RDT,   // 1 //
    ROOM2020_RDT,   // 2 //
    ROOM2030_RDT,   // 3 //
    ROOM2040_RDT,   // 4 //
    ROOM2050_RDT,   // 5 //
    ROOM2060_RDT,   // 6 //
    ROOM2070_RDT,   // 7 //
    ROOM2080_RDT,   // 8 //
    ROOM2090_RDT,   // 9 //
    ROOM20A0_RDT,   // 10 //
    ROOM20B0_RDT,   // 11 //
    ROOM20C0_RDT,   // 12 //
    ROOM20D0_RDT,   // 13 //
    ROOM20E0_RDT,   // 14 //
    ROOM20F0_RDT,   // 15 //
    ROOM2100_RDT,   // 16 //
    ROOM2110_RDT,   // 17 //
    ROOM2120_RDT,   // 18 //
    ROOM2130_RDT,   // 19 //
    ROOM2140_RDT,   // 20 //
    ROOM2150_RDT,   // 21 //
    ROOM2160_RDT,   // 22 //
    NULL,           // 23 //
    NULL,           // 24 //
    ROOM2190_RDT,   // 25 //
    ROOM21A0_RDT,   // 26 //
    ROOM21B0_RDT    // 27 //
};

// Stage 3 RDT file codes, by Room_no
USHORT Rdt_tbl3[16] =
{
    ROOM3000_RDT,   // 0 //
    ROOM3010_RDT,   // 1 //
    ROOM3020_RDT,   // 2 //
    ROOM3030_RDT,   // 3 //
    ROOM3040_RDT,   // 4 //
    ROOM3050_RDT,   // 5 //
    ROOM3060_RDT,   // 6 //
    ROOM3070_RDT,   // 7 //
    ROOM3080_RDT,   // 8 //
    ROOM3090_RDT,   // 9 //
    ROOM30A0_RDT,   // 10 //
    ROOM30B0_RDT,   // 11 //
    ROOM30C0_RDT,   // 12 //
    ROOM30D0_RDT,   // 13 //
    NULL,           // 14 //
    NULL            // 15 //
};

// Stage 4 RDT file codes, by Room_no
USHORT Rdt_tbl4[20] =
{
    ROOM4000_RDT,   // 0 //
    ROOM4010_RDT,   // 1 //
    ROOM4020_RDT,   // 2 //
    ROOM4030_RDT,   // 3 //
    ROOM4040_RDT,   // 4 //
    ROOM4050_RDT,   // 5 //
    NULL,           // 6 //
    ROOM4070_RDT,   // 7 //
    ROOM4080_RDT,   // 8 //
    ROOM4090_RDT,   // 9 //
    ROOM40A0_RDT,   // 10 //
    ROOM40B0_RDT,   // 11 //
    ROOM40C0_RDT,   // 12 //
    ROOM40D0_RDT,   // 13 //
    ROOM40E0_RDT,   // 14 //
    ROOM40F0_RDT,   // 15 //
    ROOM4100_RDT,   // 16 //
    NULL,           // 17 //
    NULL,           // 18 //
    NULL            // 19 //
};

// Stage 5 RDT file codes, by Room_no
USHORT Rdt_tbl5[12] =
{
    ROOM5000_RDT,   // 0 //
    ROOM5010_RDT,   // 1 //
    ROOM5020_RDT,   // 2 //
    ROOM5030_RDT,   // 3 //
    ROOM5040_RDT,   // 4 //
    ROOM5050_RDT,   // 5 //
    ROOM5060_RDT,   // 6 //
    ROOM5070_RDT,   // 7 //
    ROOM5080_RDT,   // 8 //
    ROOM5090_RDT,   // 9 //
    NULL,           // 10 //
    NULL            // 11 //
};

// Stage 6 RDT file codes, by Room_no
USHORT Rdt_tbl6[24] =
{
    ROOM6000_RDT,   // 0 //
    ROOM6010_RDT,   // 1 //
    ROOM6020_RDT,   // 2 //
    ROOM6030_RDT,   // 3 //
    ROOM6040_RDT,   // 4 //
    ROOM6050_RDT,   // 5 //
    ROOM6060_RDT,   // 6 //
    ROOM6070_RDT,   // 7 //
    ROOM6080_RDT,   // 8 //
    ROOM6090_RDT,   // 9 //
    ROOM60A0_RDT,   // 10 //
    ROOM60B0_RDT,   // 11 //
    ROOM60C0_RDT,   // 12 //
    ROOM60D0_RDT,   // 13 //
    ROOM60E0_RDT,   // 14 //
    ROOM60F0_RDT,   // 15 //
    ROOM6100_RDT,   // 16 //
    ROOM6110_RDT,   // 17 //
    ROOM6120_RDT,   // 18 //
    ROOM6130_RDT,   // 19 //
    ROOM6140_RDT,   // 20 //
    ROOM6150_RDT,   // 21 //
    ROOM6160_RDT,   // 22 //
    ROOM6170_RDT    // 23 //
};

// Stage 7 RDT file codes, by Room_no
USHORT Rdt_tbl7[8] =
{
    ROOM7000_RDT,   // 0 //
    ROOM7010_RDT,   // 1 //
    ROOM7020_RDT,   // 2 //
    ROOM7030_RDT,   // 3 //
    ROOM7040_RDT,   // 4 //
    NULL,           // 5 //
    NULL,           // 6 //
    NULL            // 7 //
};

// Rdt_tbl1-7, by Stage_no
ULONG* Rdt_tbl[7] =
{
    (ULONG*)Rdt_tbl1, // 0 //
    (ULONG*)Rdt_tbl2, // 1 //
    (ULONG*)Rdt_tbl3, // 2 //
    (ULONG*)Rdt_tbl4, // 3 //
    (ULONG*)Rdt_tbl5, // 4 //
    (ULONG*)Rdt_tbl6, // 5 //
    (ULONG*)Rdt_tbl7  // 6 //
};

#endif      // _FILE_RDT_H_
