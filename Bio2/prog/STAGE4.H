/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE4.H
 */
#ifndef STAGE4_H
#define STAGE4_H
#include "DEF\TYPES.H"
#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

/*
    points the BS size, checksum and XA tables at stage 4's data, then
    ends the task.
 */
extern VOID Stage4(VOID);
extern USHORT Bs_size4[17][16];        // 544 bytes
extern UCHAR Bs_check_sum4[17][16];    // 272 bytes
#ifdef DISC2
extern USHORT Xa_sector04[53][3];      // 318 bytes
#else
extern USHORT Xa_sector04[42][3];      // 252 bytes
#endif

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // STAGE4_H
