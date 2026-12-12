/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLES-00975 (Leon)
 *
 *  D:\Bio2\def\it-it\MSG_DOOR.H
 *
 *  note: this file is auto-generated before executable build process -- DO NOT MODIFY
 *  source: Bio2\data\message\it-it\MSG_DOOR.TXT
 */

#ifndef _MSG_DOOR_IT_IT_H_
#define _MSG_DOOR_IT_IT_H_

// Font codes (TEX_PAL sheet) and the comment notation: see the legend in it-it\MSG_MESS.H.

// packed lock-message glyph strings (see door_msg_ptr)
UCHAR door_msg[0x30] =
{
    // [0, 3] +0x0000
    //   "Attendi un minuto.{end}"
    0x1D, 0x50, 0x50, 0x41, 0x4A, 0x40, 0x45, 0x00, 0x51, 0x4A, 0x00, 0x49, 0x45, 0x4A, 0x51, 0x50, 0x4B, 0x79, 0xFE, 0x00,

    // [1] +0x0014
    //   "{end}"
    0xFE, 0x00,

    // [2] +0x0016
    //   "La borsa è stata presa.{end}"
    0x28, 0x3D, 0x00, 0x3E, 0x4B, 0x4E, 0x4F, 0x3D, 0x00, 0x63, 0x00, 0x4F, 0x50, 0x3D, 0x50, 0x3D, 0x00, 0x4C, 0x4E, 0x41,
    0x4F, 0x3D, 0x79, 0xFE, 0x00,

    // +0x002F unused
    0x00
};

// offsets into door_msg for the three lock messages; message 1, the first line of the pair, is empty
USHORT door_msg_ptr[4] =
{
    0,        // 0: "Attendi un minuto."
    20,       // 1: ""
    22,       // 2: "La borsa è stata presa."
    0         // 3: "Attendi un minuto." (same string as entry 0)
};

#endif      // _MSG_DOOR_IT_IT_H_
