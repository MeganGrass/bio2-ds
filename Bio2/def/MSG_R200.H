/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\MSG_R200.H
 */

#ifndef _MSG_R200_H_
#define _MSG_R200_H_

/*
	Computer200 (door lock service terminal) strings
	 ]      new line
	 [ddd   wait ddd frames (three decimal digits)
	 |d     text colour d
*/
const UCHAR R200_msg_title[52] = "DOOR LOCK SERVICE]------------------------------\0\0\0";    // title and rule line
const UCHAR R200_msg_status_released[36] = "Hall side doors:      |2RELEASED|0]";    // doors released message
const UCHAR R200_msg_status_locked[36] = "Hall side doors:      |2LOCKED|0]\0\0";    // doors locked message
const UCHAR R200_msg_card_key_hint[48] = "]The doors can be unlocked]by a |2CARD KEY|0.]\0"; // card key hint message

// "]" (new line), passed to Cprint by Computer200 state 5 when the ID card is not held or
// MESS_FLG_SEL_NO is set in Moji.Mess_flg after the prompt
const UCHAR R200_msg_new_line[4] =
{
    93, // 0 //
    0,  // 1 //
    0,  // 2 //
    0   // 3 //
};

const UCHAR R200_msg_checking_card[44] = "]Checking up ID CARD[025.[025.[025.[025.\0\0\0";    // ID card check message
const UCHAR R200_msg_lock_released[36] = "]OK!]Hall side doors lock released.";    // doors lock released message
const UCHAR R200_msg_press_any_key[16] = "press any key]>";    // press any key prompt

#endif // _MSG_R200_H_
