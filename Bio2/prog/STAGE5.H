/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE5.H
 */

#ifndef STAGE5_H
#define STAGE5_H
#include "DEF\TYPES.H"

#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

/*
    points the BS size, checksum and XA sector tables at stage 5's
    data, then ends the task
*/
extern VOID Stage5(VOID);

extern USHORT Bs_size5[10][16];        // 320 bytes
extern UCHAR Bs_check_sum5[10][16];    // 160 bytes
#ifdef DISC2
extern USHORT Xa_sector05[22][3];      // 132 bytes
#else
extern USHORT Xa_sector05[21][3];      // 126 bytes
#endif

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // STAGE5_H
