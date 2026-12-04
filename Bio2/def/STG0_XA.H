/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\STG0_XA.H
 */

#ifndef _STG0_XA_H_
#define _STG0_XA_H_

// XA file 00 segment table: {channel, start, length} per entry (see Xa_play)
#ifdef DISC2
USHORT Xa_sector00[18][3] =
{
    { 5, 86, 37 },      // 0  //
    { 3, 60, 54 },      // 1  //
    { 0, 0, 131 },      // 2  //
    { 3, 0, 60 },       // 3  //
    { 2, 0, 67 },       // 4  //
    { 4, 0, 51 },       // 5  //
    { 5, 46, 40 },      // 6  //
    { 2, 67, 64 },      // 7  //
    { 3, 114, 16 },     // 8  //
    { 5, 0, 46 },       // 9  //
    { 6, 37, 34 },      // 10 //
    { 6, 0, 37 },       // 11 //
    { 1, 0, 111 },      // 12 //
    { 4, 51, 51 },      // 13 //
    { 1, 111, 19 },     // 14 //
    { 0, 1, 131 },      // 15 //
    { 66, 1, 0 },       // 16 //
    { 131, 0, 0 }       // 17 //
};
#else
// XA file 00 segment table: {channel, start, length} per entry
USHORT Xa_sector00[16][3] =
{
    { 3, 40, 37 },      // 0  //
    { 2, 0, 54 },       // 1  //
    { 0, 0, 131 },      // 2  //
    { 1, 67, 60 },      // 3  //
    { 1, 0, 67 },       // 4  //
    { 2, 54, 51 },      // 5  //
    { 3, 0, 40 },       // 6  //
    { 4, 0, 29 },       // 7  //
    { 4, 58, 28 },      // 8  //
    { 3, 112, 18 },     // 9  //
    { 4, 29, 29 },      // 10 //
    { 3, 77, 35 },      // 11 //
    { 2, 105, 19 },     // 12 //
    { 0, 1, 131 },      // 13 //
    { 66, 1, 0 },       // 14 //
    { 131, 0, 0 }       // 15 //
};
#endif

#endif      // _STG0_XA_H_
