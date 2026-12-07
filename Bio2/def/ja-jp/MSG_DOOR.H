/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\ja-jp\MSG_DOOR.H
 *
 *  note: this file is auto-generated before executable build process -- DO NOT MODIFY
 *  source: Bio2\data\message\ja-jp\MSG_DOOR.TXT
 */

#ifndef _MSG_DOOR_JA_JP_H_
#define _MSG_DOOR_JA_JP_H_

// Font codes and the comment notation: see the legend in MSG_MESS.H.

// packed lock-message glyph strings (see door_msg_ptr)
UCHAR door_msg[0x28] =
{
    // [0] +0x0000 (Japanese)
    //   "    しばらくお待ちください"
    0x00, 0x00, 0x00, 0x00, 0x62, 0x94, 0x7D, 0x5E, 0x5B, 0xEF, 0x7A, 0x67, 0x5E, 0x8F, 0x61, 0x58, 0xFE, 0x00,

    // [1] +0x0012 (Japanese)
    //   "  サイドパックを装備しています"
    0x00, 0x00, 0xB1, 0xA8, 0xE3, 0xE9, 0xEE, 0x0C, 0xAE, 0x83, 0xEF, 0x67, 0xEF, 0x83, 0x62, 0x69, 0x58, 0x75, 0x63, 0xFE,
    0x00,

    // +0x0027 unused
    0x00
};

// offsets into door_msg for the two lock messages
USHORT door_msg_ptr[2] =
{
    0,        // 0: "    しばらくお待ちください"
    18        // 1: "  サイドパックを装備しています"
};

#endif      // _MSG_DOOR_JA_JP_H_
