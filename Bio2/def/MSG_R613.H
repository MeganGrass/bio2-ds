/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\MSG_R613.H
 */

#ifndef _MSG_R613_H_
#define _MSG_R613_H_

/*
    Computer613 (fingerprint and guest registration terminal) strings
     ]      new line
     [ddd   wait ddd frames (three decimal digits)
     |d     text colour d
*/
const UCHAR R613_msg_return_fingerprint[28] = "Register your fingerprint.]";    // first page when entered with STAT_GUEST_REG set
const UCHAR R613_msg_title[56] = "UMBRELLA \"RODEM\" SYSTEM]                      Ver 5.0]\0";    // title banner
const UCHAR R613_msg_staff_registry[44] = "Culture Experiment Room Staff Registry.]]\0\0";    // staff registry title message
const UCHAR R613_msg_accessing[40] = "Accessing[020.[020.[020.[020.[020.]]\0\0\0";    // accessing message
const UCHAR R613_msg_enter_name[24] = "Enter your user name.]>";    // user name prompt
const UCHAR R613_guest_name[8] = "GUEST\0\0";    // user name compared with the keyboard input
const UCHAR R613_msg_not_registered[52] = "|1This name is not in the]researcher data base.|0]\0";    // name not registered message
const UCHAR R613_msg_guest_fingerprint[28] = "Register your fingerprint.\0";    // fingerprint prompt after "GUEST" is entered
const UCHAR R613_msg_please_wait[40] = "Please wait[025.[025.[025.[025.[025.]\0\0";    // please wait message
const UCHAR R613_msg_reg_complete[28] = "Registration complete.]]\0\0\0";    // registration complete message
const UCHAR R613_msg_valid_24h[44] = "Guest registration is valid]for 24 hours.]\0";    // guest registration validity message

#endif // _MSG_R613_H_
