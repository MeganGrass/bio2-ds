/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MESS_TBL.H
 */

#ifndef _MESS_TBL_H_
#define _MESS_TBL_H_

#define MESS_TBL_NO_RIBBON        0   // MESS_PRESET_TBL Mess_no (string index in MSG_MESS.H): typewriter, no ink ribbon
#define MESS_TBL_SAVE_ASK         1   // typewriter, save prompt
#define MESS_TBL_DESK_LOCKED      2   // the desk is locked
#define MESS_TBL_DESK_KEY_ASK     3   // the desk is locked; use the named item?
#define MESS_TBL_NOTHING_MORE     4   // nothing more in the drawer
#define MESS_TBL_KEY_USED         5   // you have used the named item
#define MESS_TBL_USE_ITEM_ASK     7   // use the named item?
#define MESS_TBL_SHERRY_ALONE     8   // cannot leave Sherry alone
#define MESS_TBL_KEY_DISCARD_ASK  9   // key is useless now, discard?
#define MESS_TBL_UNLOCKED         10  // you unlocked it
#define MESS_TBL_LOCKED_INSIDE    11  // locked from inside
#define MESS_TBL_LOCKED_KEY       12  // locked-door message of key ITEM_88; those of the keys up to ITEM_99 follow in item order

#endif      // _MESS_TBL_H_
