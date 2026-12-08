/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\RDT_COUNT.H
 */

#ifndef _RDT_COUNT_H_
#define _RDT_COUNT_H_

#include "DEF\FILECODE.H"

// SaveData.Bgm_tbl has one block per stage, indexed nroom[Stage_no] + Room_no; Extreme Battle uses the same
// blocks. A block has a slot for each RDT file of the stage, counted from the file codes, plus the number
// added after it: slots with no file (room numbers the stage skips and spares after its last room)
#define RDT_STAGE1_TOP              0
#define RDT_STAGE2_TOP              (RDT_STAGE1_TOP + (ROOM2000_RDT - ROOM1000_RDT) + 1)
#define RDT_STAGE3_TOP              (RDT_STAGE2_TOP + (ROOM3000_RDT - ROOM2000_RDT) + 4)
#define RDT_STAGE4_TOP              (RDT_STAGE3_TOP + (ROOM4000_RDT - ROOM3000_RDT) + 2)
#define RDT_STAGE5_TOP              (RDT_STAGE4_TOP + (ROOM5000_RDT - ROOM4000_RDT) + 3)
#define RDT_STAGE6_TOP              (RDT_STAGE5_TOP + (ROOM6000_RDT - ROOM5000_RDT) + 2)
#define RDT_STAGE7_TOP              (RDT_STAGE6_TOP + (ROOM7000_RDT - ROOM6000_RDT) + 2)
#define RDT_COUNT                   (RDT_STAGE7_TOP + (ROOMA000_RDT - ROOM7000_RDT) + 3)

#endif      // _RDT_COUNT_H_
