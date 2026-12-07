/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLES-00973 (Leon)
 *
 *  D:\Bio2\def\fr-fr\MSG_DOOR.H
 *
 *  note: this file is auto-generated before executable build process -- DO NOT MODIFY
 *  source: Bio2\data\message\fr-fr\MSG_DOOR.TXT
 */

#ifndef _MSG_DOOR_FR_FR_H_
#define _MSG_DOOR_FR_FR_H_

// Font codes (TEX_PAL sheet) and the comment notation: see the legend in fr-fr\MSG_MESS.H.

// packed lock-message glyph strings (see door_msg_ptr)
UCHAR door_msg[0x30] =
{
    // [0, 3] +0x0000
    //   "Veuillez patienter.{end}"
    0x32, 0x41, 0x51, 0x45, 0x48, 0x48, 0x41, 0x56, 0x00, 0x4C, 0x3D, 0x50, 0x45, 0x41, 0x4A, 0x50, 0x41, 0x4E, 0x79, 0xFE,
    0x00,

    // [1] +0x0015
    //   "{end}"
    0xFE, 0x00,

    // [2] +0x0017
    //   "J'ai pris la sacoche.{end}"
    0x26, 0x3A, 0x3D, 0x45, 0x00, 0x4C, 0x4E, 0x45, 0x4F, 0x00, 0x48, 0x3D, 0x00, 0x4F, 0x3D, 0x3F, 0x4B, 0x3F, 0x44, 0x41,
    0x79, 0xFE, 0x00,

    // +0x002E unused
    0x00, 0x00
};

// offsets into door_msg for the three lock messages; message 1, the first line of the pair, is empty
USHORT door_msg_ptr[4] =
{
    0,        // 0: "Veuillez patienter."
    21,       // 1: ""
    23,       // 2: "J'ai pris la sacoche."
    0         // 3: "Veuillez patienter." (same string as entry 0)
};

#endif      // _MSG_DOOR_FR_FR_H_
