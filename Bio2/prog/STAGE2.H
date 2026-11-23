/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE2.H
 */
#ifndef STAGE2_H
#define STAGE2_H
#include "DEF\TYPES.H"
#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

extern USHORT Bs_size2[28][16];        // 896 bytes
extern UCHAR Bs_check_sum2[28][16];    // 448 bytes
#ifdef DISC2
extern USHORT Xa_sector02[45][3];      // 270 bytes
#else
extern USHORT Xa_sector02[33][3];      // 198 bytes
#endif

/*
    stage 2 setup: points the BS size, checksum and XA tables at this
    stage's data, then ends the task
*/
extern VOID Stage2(VOID);

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // STAGE2_H
