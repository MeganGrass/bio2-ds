/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLES-00972 (Leon), SLES-10972 (Claire)
 *
 *  D:\Bio2\def\en-gb\MSG_DOOR.H
 *
 *  note: this file is auto-generated before executable build process -- DO NOT MODIFY
 *  source: Bio2\data\message\en-gb\MSG_DOOR.TXT
 */

#ifndef _MSG_DOOR_EN_GB_H_
#define _MSG_DOOR_EN_GB_H_

// Font codes and the comment notation: see the legend in MSG_MESS.H.

// packed lock-message glyph strings (see door_msg_ptr)
UCHAR door_msg[0x3C] =
{
    // [0, 3] +0x0000
    //   "Please wait a minute."
    0x2C, 0x48, 0x41, 0x3D, 0x4F, 0x41, 0x00, 0x53, 0x3D, 0x45, 0x50, 0x00, 0x3D, 0x00, 0x49, 0x45, 0x4A, 0x51, 0x50, 0x41,
    0x01, 0xFE, 0x00,

    // [1] +0x0017
    //   "The side pack is being"
    0x30, 0x44, 0x41, 0x00, 0x4F, 0x45, 0x40, 0x41, 0x00, 0x4C, 0x3D, 0x3F, 0x47, 0x00, 0x45, 0x4F, 0x00, 0x3E, 0x41, 0x45,
    0x4A, 0x43, 0xFE, 0x00,

    // [2] +0x002F
    //   "equipped."
    0x41, 0x4D, 0x51, 0x45, 0x4C, 0x4C, 0x41, 0x40, 0x01, 0xFE, 0x00,

    // +0x003A unused
    0x00, 0x00
};

// offsets into door_msg for the three lock messages
USHORT door_msg_ptr[4] =
{
    0,        // 0: "Please wait a minute."
    23,       // 1: "The side pack is being"
    47,       // 2: "equipped."
    0         // 3: "Please wait a minute." (same string as entry 0)
};

#endif      // _MSG_DOOR_EN_GB_H_
