/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\MAP_FLOOR.H
 */

#ifndef _MAP_FLOOR_H_
#define _MAP_FLOOR_H_

// next map page up from each map page, by floor-change link
UCHAR map_up_floor[24] =
{
    0x00, // 0 //
    0x00, // 1 //
    0x03, // 2 //
    0x04, // 3 //
    0x00, // 4 //
    0x02, // 5 //
    0x00, // 6 //
    0x00, // 7 //
    0x07, // 8 //
    0x00, // 9 //
    0x00, // 10 //
    0x00, // 11 //
    0x00, // 12 //
    0x00, // 13 //
    0x0D, // 14 //
    0x0E, // 15 //
    0x0F, // 16 //
    0x10, // 17 //
    0x00, // 18 //
    0x00, // 19 //
    0x00, // 20 //
    0x00, // 21 //
    0x00, // 22 //
    0x00  // 23 //
};

// 24 down-floor links indexed by map page, then 14 eight-byte door records read by St_init_map_floor
// and St_disp_map_floor. record = { Key_flg, Map_no, Flag, Tex, X (16-bit LE), Y (16-bit LE) }:
//   Key_flg  SaveData.Key_flg bit (LOCK_FLG_*, def\FLAG.H); the marker is drawn only while it is clear
//   Map_no   map page the marker belongs to
//   Flag     bits 0-1 pick the sprite u; 0x40 hides it in scenario A, and in scenario B when
//            Status_flg STAT_PLAYER is set; 0x80 hides it in scenario B
//   Tex      non-zero: u = (Flag & 3) * 8, else that + 0x20
//   X, Y     sprite screen position
UCHAR map_down_floor[136] =
{
    0x00, // 0 //
    0x00, // 1 //
    0x05, // 2 //
    0x02, // 3 //
    0x03, // 4 //
    0x00, // 5 //
    0x00, // 6 //
    0x08, // 7 //
    0x00, // 8 //
    0x00, // 9 //
    0x00, // 10 //
    0x00, // 11 //
    0x00, // 12 //
    0x0E, // 13 //
    0x0F, // 14 //
    0x10, // 15 //
    0x11, // 16 //
    0x00, // 17 //
    0x00, // 18 //
    0x00, // 19 //
    0x00, // 20 //
    0x00, // 21 //
    0x00, // 22 //
    0x00, // 23 //
    // record 0
    LOCK_FLG_4, // 24 //
    0x02, // 25 //
    0x03, // 26 //
    0x01, // 27 //
    0xF4, // 28 //
    0x00, // 29 //
    0x87, // 30 //
    0x00, // 31 //
    // record 1
    LOCK_FLG_19, // 32 //
    0x02, // 33 //
    0x02, // 34 //
    0x01, // 35 //
    0xF4, // 36 //
    0x00, // 37 //
    0x5B, // 38 //
    0x00, // 39 //
    // record 2
    LOCK_FLG_12, // 40 //
    0x02, // 41 //
    0x02, // 42 //
    0x00, // 43 //
    0xD3, // 44 //
    0x00, // 45 //
    0x7A, // 46 //
    0x00, // 47 //
    // record 3
    LOCK_FLG_13, // 48 //
    0x02, // 49 //
    0x01, // 50 //
    0x00, // 51 //
    0xC9, // 52 //
    0x00, // 53 //
    0x52, // 54 //
    0x00, // 55 //
    // record 4
    LOCK_FLG_8, // 56 //
    0x02, // 57 //
    0x01, // 58 //
    0x00, // 59 //
    0x65, // 60 //
    0x00, // 61 //
    0x6C, // 62 //
    0x00, // 63 //
    // record 5
    LOCK_FLG_5, // 64 //
    0x02, // 65 //
    0x00, // 66 //
    0x00, // 67 //
    0x37, // 68 //
    0x00, // 69 //
    0x8C, // 70 //
    0x00, // 71 //
    // record 6
    LOCK_FLG_9, // 72 //
    0x03, // 73 //
    0x80, // 74 //
    0x00, // 75 //
    0x40, // 76 //
    0x00, // 77 //
    0x9F, // 78 //
    0x00, // 79 //
    // record 7
    LOCK_FLG_14, // 80 //
    0x05, // 81 //
    0x02, // 82 //
    0x01, // 83 //
    0xF7, // 84 //
    0x00, // 85 //
    0x89, // 86 //
    0x00, // 87 //
    // record 8
    LOCK_FLG_14, // 88 //
    0x05, // 89 //
    0x02, // 90 //
    0x01, // 91 //
    0xF9, // 92 //
    0x00, // 93 //
    0x89, // 94 //
    0x00, // 95 //
    // record 9
    LOCK_FLG_22, // 96 //
    0x0D, // 97 //
    0x01, // 98 //
    0x00, // 99 //
    0xB0, // 100 //
    0x00, // 101 //
    0x7B, // 102 //
    0x00, // 103 //
    // record 10
    LOCK_FLG_22, // 104 //
    0x0D, // 105 //
    0x01, // 106 //
    0x00, // 107 //
    0xB0, // 108 //
    0x00, // 109 //
    0x7D, // 110 //
    0x00, // 111 //
    // record 11
    LOCK_FLG_24, // 112 //
    0x10, // 113 //
    0x42, // 114 //
    0x00, // 115 //
    0x94, // 116 //
    0x00, // 117 //
    0x35, // 118 //
    0x00, // 119 //
    // record 12
    LOCK_FLG_21, // 120 //
    0x10, // 121 //
    0x00, // 122 //
    0x01, // 123 //
    0xCB, // 124 //
    0x00, // 125 //
    0xAC, // 126 //
    0x00, // 127 //
    // record 13
    LOCK_FLG_23, // 128 //
    0x11, // 129 //
    0x00, // 130 //
    0x00, // 131 //
    0x47, // 132 //
    0x00, // 133 //
    0x3C, // 134 //
    0x00  // 135 //
};

#endif      // _MAP_FLOOR_H_
