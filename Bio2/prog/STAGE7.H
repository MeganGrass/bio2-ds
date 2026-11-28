/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE7.H
 */
#ifndef STAGE7_H
#define STAGE7_H

#include "DEF\TYPES.H"

#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

/*
    sets up stage 7: points the BS size, checksum and XA tables at
    this stage's data, then ends the task
*/
extern VOID Stage7(VOID);

extern USHORT Bs_size7[5][16];        // 160 bytes: BS background read sizes, [Room_no][Cut_no]
extern UCHAR Bs_check_sum7[5][16];    // 80 bytes: checksum per Bs_size7 entry
extern USHORT Xa_sector07[16][3];     // 96 bytes: XA {channel, offset, length} table

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // STAGE7_H
