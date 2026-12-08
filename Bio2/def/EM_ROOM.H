/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\EM_ROOM.H
 */

#ifndef _EM_ROOM_H_
#define _EM_ROOM_H_

 // enemy placement entry for a room's static enemy table
struct tagROOM_ENEMY_TBL
{
    SHORT Pos_x;      // x position
    SHORT Pos_y;      // y position
    SHORT Pos_z;      // z position
    SHORT Cdir_y;     // initial y rotation
    SHORT Type;       // enemy subtype
    UCHAR Work_no;    // work slot number
    UCHAR Id;         // enemy type id
    UCHAR nFloor;     // floor number
    UCHAR Sound_flg;  // sound flag
    UCHAR Model_type; // model load type flags
};

// one room's entry in the per-stage enemy jump table
struct tagSET_EM_JMP
{
    ULONG Num;             // number of entries in pAdr
    ROOM_ENEMY_TBL* pAdr;  // room enemy table pointer
};

// room 0x100 enemy placement table
ROOM_ENEMY_TBL Room_100[2] =
{
    { 11686, 0, 2760, 1024, 0, 1, 16, 0, 0, 0 },   // 0 //
    { 13374, 0, -547, 1024, 0, 2, 16, 0, 0, 0 }    // 1 //
};

// room 0x102 enemy placement table
ROOM_ENEMY_TBL Room_102[1] =
{
    { -13918, -3600, -9937, 1024, 257, 2, 34, 0, 0, 0 }    // 0 //
};

// room 0x101 enemy placement table
ROOM_ENEMY_TBL Room_101[1] =
{
    { -23456, 0, -14444, 0, 0, 2, 72, 0, 0, 0 }    // 0 //
};

// room 0x202 enemy placement table
ROOM_ENEMY_TBL Room_202[1] =
{
    { -7356, 0, -16264, 3072, 0, 2, 74, 0, 0, 0 }    // 0 //
};

// room 0x109 enemy placement table
ROOM_ENEMY_TBL Room_109[1] =
{
    { -14650, 0, -21020, 3072, 0, 2, 16, 0, 0, 0 }    // 0 //
};

// room 0x10B enemy placement table
ROOM_ENEMY_TBL Room_10B[1] =
{
    { -21660, -7200, -21216, 2208, 1282, 1, 34, 0, 0, 0 }    // 0 //
};

// room 0x110 enemy placement table
ROOM_ENEMY_TBL Room_110[4] =
{
    { -1788, 0, -6596, 1024, 0, 2, 16, 0, 0, 0 },        // 0 //
    { -25848, 0, -18646, 3072, 0, 3, 16, 0, 0, 0 },      // 1 //
    { -26188, 0, -3646, 3072, 0, 4, 16, 0, 0, 0 },       // 2 //
    { -13728, -9000, 14854, 3072, 0, 5, 34, 5, 0, 0 }    // 3 //
};

// room 0x117 enemy placement table
ROOM_ENEMY_TBL Room_117[7] =
{
    { 2800, -7200, -1900, 0, 0, 2, 16, 4, 0, 0 },   // 0 //
    { 2800, -7200, -2000, 0, 0, 3, 16, 4, 0, 0 },   // 1 //
    { 2800, -7200, -2000, 0, 0, 4, 16, 4, 0, 0 },   // 2 //
    { 2800, -7200, -2000, 0, 0, 5, 16, 4, 0, 0 },   // 3 //
    { 2800, -7200, -2000, 0, 0, 6, 16, 4, 0, 0 },   // 4 //
    { 2800, -7200, -2000, 0, 0, 7, 16, 4, 0, 0 },   // 5 //
    { 2800, -7200, -2000, 0, 0, 8, 16, 4, 0, 0 }    // 6 //
};

// room 0x700 enemy placement table
ROOM_ENEMY_TBL Room_700[2] =
{
    { -15910, 0, -3033, 1024, 0, 2, 34, 0, 0, 0 },   // 0 //
    { -15000, 0, -8900, 0, 0, 3, 34, 0, 0, 0 }       // 1 //
};

// room 0x702 enemy placement table
ROOM_ENEMY_TBL Room_702[2] =
{
    { -15000, 0, -19000, 0, 0, 2, 16, 0, 0, 0 },   // 0 //
    { -20000, 0, -18000, 0, 0, 3, 16, 0, 0, 0 }    // 1 //
};

// room 0x703 enemy placement table
ROOM_ENEMY_TBL Room_703[2] =
{
    { -2800, 0, -25000, 0, 0, 2, 16, 0, 0, 0 },    // 0 //
    { -16000, 0, -25000, 0, 0, 3, 16, 0, 0, 0 }    // 1 //
};

// room 0x705 enemy placement table
ROOM_ENEMY_TBL Room_705[5] =
{
    { 15159, 0, 8971, 2048, 0, 2, 16, 0, 0, 0 },   // 0 //
    { 15469, 0, 6339, 2048, 0, 3, 16, 0, 0, 0 },   // 1 //
    { 17607, 0, 4836, 2048, 0, 4, 16, 0, 0, 0 },   // 2 //
    { 17571, 0, 7100, 2048, 0, 5, 16, 0, 0, 0 },   // 3 //
    { 17722, 0, 9434, 2048, 0, 6, 16, 0, 0, 0 }    // 4 //
};

// per-room enemy table pointers, stage 1 (room 0x17 names Room_117 with a count of 0)
SET_EM_JMP Em_stbl_st1[28] =
{
    { 2, Room_100 },   // 0 //
    { 1, Room_101 },   // 1 //
    { 1, Room_102 },   // 2 //
    { 0, 0 },          // 3 //
    { 0, 0 },          // 4 //
    { 0, 0 },          // 5 //
    { 0, 0 },          // 6 //
    { 0, 0 },          // 7 //
    { 0, 0 },          // 8 //
    { 1, Room_109 },   // 9 //
    { 0, 0 },          // 10 //
    { 1, Room_10B },   // 11 //
    { 0, 0 },          // 12 //
    { 0, 0 },          // 13 //
    { 0, 0 },          // 14 //
    { 0, 0 },          // 15 //
    { 4, Room_110 },   // 16 //
    { 0, 0 },          // 17 //
    { 0, 0 },          // 18 //
    { 0, 0 },          // 19 //
    { 0, 0 },          // 20 //
    { 0, 0 },          // 21 //
    { 0, 0 },          // 22 //
    { 0, Room_117 },   // 23 //
    { 0, 0 },          // 24 //
    { 0, 0 },          // 25 //
    { 0, 0 },          // 26 //
    { 0, 0 }           // 27 //
};

// per-room enemy table pointers, stage 2
SET_EM_JMP Em_stbl_st2[30] =
{
    { 0, 0 },          // 0 //
    { 0, 0 },          // 1 //
    { 1, Room_202 },   // 2 //
    { 0, 0 },          // 3 //
    { 0, 0 },          // 4 //
    { 0, 0 },          // 5 //
    { 0, 0 },          // 6 //
    { 0, 0 },          // 7 //
    { 0, 0 },          // 8 //
    { 0, 0 },          // 9 //
    { 0, 0 },          // 10 //
    { 0, 0 },          // 11 //
    { 0, 0 },          // 12 //
    { 0, 0 },          // 13 //
    { 0, 0 },          // 14 //
    { 0, 0 },          // 15 //
    { 0, 0 },          // 16 //
    { 0, 0 },          // 17 //
    { 0, 0 },          // 18 //
    { 0, 0 },          // 19 //
    { 0, 0 },          // 20 //
    { 0, 0 },          // 21 //
    { 0, 0 },          // 22 //
    { 0, 0 },          // 23 //
    { 0, 0 },          // 24 //
    { 0, 0 },          // 25 //
    { 0, 0 },          // 26 //
    { 0, 0 },          // 27 //
    { 0, 0 },          // 28 //
    { 0, 0 }           // 29 //
};

// per-room enemy table pointers, stage 7
SET_EM_JMP Em_stbl_st7[6] =
{
    { 1, Room_700 },   // 0 //
    { 0, 0 },          // 1 //
    { 2, Room_702 },   // 2 //
    { 2, Room_703 },   // 3 //
    { 0, 0 },          // 4 //
    { 5, Room_705 }    // 5 //
};

// per-stage enemy table pointer array; not referenced by any code
SET_EM_JMP* Room_Enemy_tbl[8] =
{
    Em_stbl_st1,   // 0 //
    Em_stbl_st2,   // 1 //
    0,             // 2 //
    0,             // 3 //
    0,             // 4 //
    0,             // 5 //
    Em_stbl_st7,   // 6 //
    0              // 7 //
};

#endif      // _EM_ROOM_H_
