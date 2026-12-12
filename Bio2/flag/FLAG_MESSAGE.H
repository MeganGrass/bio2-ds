/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_MESSAGE.H
 */

#ifndef FLAG_MESSAGE_H
#define FLAG_MESSAGE_H

#define MESS_CHOICE                 0x0F        // Moji.Mess_flg (also flag bank FLAG_MESSAGE): bits 0-3: option highlighted or chosen in a branch prompt, from 0
#define MESS_CANCEL                 (1 << 0)    // bit 0 of MESS_CHOICE; in a yes/no prompt: clear = Yes, set = No
#define MESS_TEXT_STARTED           (1 << 6)    // first character shown; reveal steps count only once set
#define MESS_ON                     (1 << 7)    // message or prompt open: scripts, menus and the door fade-out wait for it

#endif     // FLAG_MESSAGE_H
