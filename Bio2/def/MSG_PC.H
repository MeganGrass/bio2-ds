/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\MSG_PC.H
 */

#ifndef _MSG_PC_H_
#define _MSG_PC_H_

// Font codes and the comment notation: see the legend in MSG_MESS.H.

// Computer200 message strings
const UCHAR s_Computer200_header_msg[52] = "DOOR LOCK SERVICE]------------------------------\0\0\0";
const UCHAR s_Computer200_hall_doors_released_msg[36] = "Hall side doors:      |2RELEASED|0]";    // doors released message
const UCHAR s_Computer200_hall_doors_locked_msg[36] = "Hall side doors:      |2LOCKED|0]\0\0";    // doors locked message
const UCHAR s__The_doors_can_be_unlocked_by_a___80010c48[48] = "]The doors can be unlocked]by a |2CARD KEY|0.]\0"; // card key hint message

// "]" (new line), passed to Cprint by Computer200 state 5 when the ID card is not held or
// Moji.Mess_flg bit 0 is set after the prompt
const UCHAR s_Pc_event_msg_80010c78[4] =
{
    93, // 0 //
    0,  // 1 //
    0,  // 2 //
    0   // 3 //
};

const UCHAR s_Pc_event_checking_id_card_msg[44] = "]Checking up ID CARD[025.[025.[025.[025.\0\0\0";    // ID card check message
const UCHAR s_Pc_event_doors_lock_released_msg[36] = "]OK!]Hall side doors lock released.";    // doors lock released message
const UCHAR Pc_event_press_any_key_msg[16] = "press any key]>";    // press any key prompt

// byte data indexed via pc_mes_ofs; Computer200 stores pointers into it that are never read
UCHAR pc_mes_data[160] =
{
    // [0, 9] +0x0000 (Japanese)
    //   "    “ドアロックサービス”"
    //   EN: "Door lock service"
    0x00, 0x00, 0x00, 0x00, 0x09, 0xE3, 0xA7, 0xD1, 0xEE, 0x0C, 0xAE, 0xB1, 0x3B, 0xE5, 0xB3, 0x0A, 0xFE, 0x00,

    // [1] +0x0012 (Japanese)
    //   " “ホールのドア"
    //   EN: "Hall door
    0x00, 0x09, 0xC4, 0x3B, 0xCF, 0x6F, 0xE3, 0xA7, 0xFE, 0x00,

    // [2] +0x001C (Japanese)
    //   "            ロック解除”"
    //   EN: lock released"
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD1, 0xEE, 0x0C, 0xAE, 0xEF, 0x5E, 0xF0, 0x45,
    0x0A, 0xFE, 0x00,

    // [3] +0x0033 (Japanese)
    //   " “ホールのドア"
    //   EN: "Hall door
    0x00, 0x09, 0xC4, 0x3B, 0xCF, 0x6F, 0xE3, 0xA7, 0xFE, 0x00,

    // [4] +0x003D (Japanese)
    //   "             ロック中”"
    //   EN: locked"
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD1, 0xEE, 0x0C, 0xAE, 0xEF, 0x5B, 0x0A,
    0xFE, 0x00,

    // [5] +0x0053 (Japanese)
    //   "   “カードキーでドアの"
    //   EN: "With a card key, the door
    0x00, 0x00, 0x00, 0x09, 0xAC, 0x3B, 0xE3, 0xAD, 0x3B, 0x92, 0xE3, 0xA7, 0x6F, 0xFE, 0x00,

    // [6] +0x0062 (Japanese)
    //   "    ロックを解除できます”"
    //   EN: lock can be released"
    0x00, 0x00, 0x00, 0x00, 0xD1, 0xEE, 0x0C, 0xAE, 0x83, 0xEF, 0x5E, 0xF0, 0x45, 0x92, 0x5D, 0x75, 0x63, 0x0A, 0xFE, 0x00,

    // [7] +0x0076 (Japanese)
    //   "   “カードチェック中・・・”"
    //   EN: "Checking card..."
    0x00, 0x00, 0x00, 0x09, 0xAC, 0x3B, 0xE3, 0xB7, 0xEE, 0x07, 0xEE, 0x0C, 0xAE, 0xEF, 0x5B, 0x3C, 0x3C, 0x3C, 0x0A,
    0xFE, 0x00,

    // [8] +0x008B (Japanese)
    //   "  “ロックが解除されました”"
    //   EN: "The lock has been released"
    0x00, 0x00, 0x09, 0xD1, 0xEE, 0x0C, 0xAE, 0x85, 0xEF, 0x5E, 0xF0, 0x45, 0x61, 0x80, 0x75, 0x62, 0x66, 0x0A, 0xFE, 0x00,

    // +0x009F unused
    0x00
};

// byte offsets into pc_mes_data used by Computer200
USHORT pc_mes_ofs[10] =
{
    0x0000,   // 0: "“ドアロックサービス”" = "Door lock service"
    0x0012,   // 1: "“ホールのドア" = "Hall door
    0x001C,   // 2: "ロック解除”" = lock released"
    0x0033,   // 3: "“ホールのドア" = "Hall door
    0x003D,   // 4: "ロック中”" = locked"
    0x0053,   // 5: "“カードキーでドアの" = "With a card key, the door
    0x0062,   // 6: "ロックを解除できます”" = lock can be released"
    0x0076,   // 7: "“カードチェック中・・・”" = "Checking card..."
    0x008B,   // 8: "“ロックが解除されました”" = "The lock has been released"
    0x0000    // 9: "“ドアロックサービス”" = "Door lock service" (same string as entry 0)
};

#endif      // _MSG_PC_H_
