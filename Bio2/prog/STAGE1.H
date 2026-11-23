/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE1.H
 */
#ifndef STAGE1_H
#define STAGE1_H
#include "DEF\TYPES.H"
#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

/*
    sets up stage 1: points the BS size, checksum, and XA sector tables at this stage's data, then ends the task
*/
extern VOID Stage1(VOID);

extern USHORT Bs_size1[30][16];        // 960 bytes
extern UCHAR Bs_check_sum1[30][16];    // 480 bytes
#ifdef DISC2
extern USHORT Xa_sector01[51][3];      // 306 bytes
#else
extern USHORT Xa_sector01[30][3];      // 180 bytes
#endif

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // STAGE1_H
