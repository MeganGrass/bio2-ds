/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\stage\STAGE.H
 */

#ifndef _STAGE_H_
#define _STAGE_H_

#define STAGE_1                     0   // Stage_no 0 (stage 1)
#define STAGE_2                     1   // Stage_no 1 (stage 2)
#define STAGE_3                     2   // Stage_no 2 (stage 3)
#define STAGE_4                     3   // Stage_no 3 (stage 4)
#define STAGE_5                     4   // Stage_no 4 (stage 5)
#define STAGE_6                     5   // Stage_no 5 (stage 6)
#define STAGE_7                     6   // Stage_no 6 (stage 7)
#define STAGE_8                     7   // Stage_no 7 (stage 8) (ex battle)

// room number with the stage digit, stage 1 room 0x17 is 0x117 (SaveData.Room_no_old)
#define GetRoom(stage, room)        (((stage) + 1) * 256 + (room))

// SaveData.Stage_no and Room_no read as one word
#define GetStageRoom(stage, room)   (((room) << 16) | (stage))

#endif     // _STAGE_H_
