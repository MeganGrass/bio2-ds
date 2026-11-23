/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE3.H
 */
#ifndef STAGE3_H
#define STAGE3_H
#include "DEF\TYPES.H"
#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

extern USHORT Bs_size3[14][16];        // 448 bytes, 14 rows x 16 words
extern UCHAR Bs_check_sum3[14][16];    // 224 bytes, 14 rows x 16 bytes
#ifdef DISC2
extern USHORT Xa_sector03[52][3];      // 312 bytes, 52 entries x 3 words
#else
extern USHORT Xa_sector03[72][3];      // 432 bytes, 72 entries x 3 words
#endif

/*
    stage 3 setup: points the BS size, checksum and XA tables at this stage's data, then ends the task
*/
extern VOID Stage3(VOID);

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // STAGE3_H
