/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLES-00976 (Leon)
 *
 *  D:\Bio2\def\es-es\MSG_DOOR.H
 *
 *  note: this file is auto-generated before executable build process -- DO NOT MODIFY
 *  source: Bio2\data\message\es-es\MSG_DOOR.TXT
 */

#ifndef _MSG_DOOR_ES_ES_H_
#define _MSG_DOOR_ES_ES_H_

// Font codes (TEX_PAL sheet) and the comment notation: see the legend in es-es\MSG_MESS.H.

// packed lock-message glyph strings (see door_msg_ptr)
UCHAR door_msg[0x44] =
{
    // [0, 3] +0x0000
    //   "Espera un minuto por favor.{end}"
    0x21, 0x4F, 0x4C, 0x41, 0x4E, 0x3D, 0x00, 0x51, 0x4A, 0x00, 0x49, 0x45, 0x4A, 0x51, 0x50, 0x4B, 0x00, 0x4C, 0x4B, 0x4E,
    0x00, 0x42, 0x3D, 0x52, 0x4B, 0x4E, 0x79, 0xFE, 0x00,

    // [1] +0x001D
    //   "La bandolera está siendo{end}"
    0x28, 0x3D, 0x00, 0x3E, 0x3D, 0x4A, 0x40, 0x4B, 0x48, 0x41, 0x4E, 0x3D, 0x00, 0x41, 0x4F, 0x50, 0x8B, 0x00, 0x4F, 0x45,
    0x41, 0x4A, 0x40, 0x4B, 0xFE, 0x00,

    // [2] +0x0037
    //   "equipada.{end}"
    0x41, 0x4D, 0x51, 0x45, 0x4C, 0x3D, 0x40, 0x3D, 0x79, 0xFE, 0x00,

    // +0x0042 unused
    0x00, 0x00
};

// offsets into door_msg for the three lock messages; messages 1 and 2 are the first and second line of one text
USHORT door_msg_ptr[4] =
{
    0,        // 0: "Espera un minuto por favor."
    29,       // 1: "La bandolera está siendo"
    55,       // 2: "equipada."
    0         // 3: "Espera un minuto por favor." (same string as entry 0)
};

#endif      // _MSG_DOOR_ES_ES_H_
