/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLES-00974 (Leon)
 *
 *  D:\Bio2\def\de-de\MSG_DOOR.H
 *
 *  note: this file is auto-generated before executable build process -- DO NOT MODIFY
 *  source: Bio2\data\message\de-de\MSG_DOOR.TXT
 */

#ifndef _MSG_DOOR_DE_DE_H_
#define _MSG_DOOR_DE_DE_H_

// Font codes (TEX_PAL sheet) and the comment notation: see the legend in de-de\MSG_MESS.H.

// packed lock-message glyph strings (see door_msg_ptr)
UCHAR door_msg[0x40] =
{
    // [0, 3] +0x0000
    //   "Bitte eine Minute warten.{end}"
    0x1E, 0x45, 0x50, 0x50, 0x41, 0x00, 0x41, 0x45, 0x4A, 0x41, 0x00, 0x29, 0x45, 0x4A, 0x51, 0x50, 0x41, 0x00, 0x53, 0x3D,
    0x4E, 0x50, 0x41, 0x4A, 0x79, 0xFE, 0x00,

    // [1] +0x001B
    //   "Die Tasche ist jetzt{end}"
    0x20, 0x45, 0x41, 0x00, 0x30, 0x3D, 0x4F, 0x3F, 0x44, 0x41, 0x00, 0x45, 0x4F, 0x50, 0x00, 0x46, 0x41, 0x50, 0x56, 0x50,
    0xFE, 0x00,

    // [2] +0x0031
    //   "umgeschnallt.{end}"
    0x51, 0x49, 0x43, 0x41, 0x4F, 0x3F, 0x44, 0x4A, 0x3D, 0x48, 0x48, 0x50, 0x79, 0xFE, 0x00
};

// offsets into door_msg for the three lock messages; messages 1 and 2 are the first and second line of one text
USHORT door_msg_ptr[4] =
{
    0,        // 0: "Bitte eine Minute warten."
    27,       // 1: "Die Tasche ist jetzt"
    49,       // 2: "umgeschnallt."
    0         // 3: "Bitte eine Minute warten." (same string as entry 0)
};

#endif      // _MSG_DOOR_DE_DE_H_
