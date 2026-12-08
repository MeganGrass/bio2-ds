/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\PAD_DEF.H
 */

#ifndef _PAD_DEF_H_
#define _PAD_DEF_H_

// G.Padd -- PS1 pad button bits in SIO byte order, inverted so a pressed button reads 1 (the high
// halfword holds the second pad)
#define PAD_L2        0x0001
#define PAD_R2        0x0002
#define PAD_L1        0x0004
#define PAD_R1        0x0008
#define PAD_TRIANGLE  0x0010
#define PAD_CIRCLE    0x0020
#define PAD_X         0x0040
#define PAD_SQUARE    0x0080
#define PAD_SELECT    0x0100
#define PAD_L3        0x0200
#define PAD_R3        0x0400
#define PAD_START     0x0800
#define PAD_UP        0x1000
#define PAD_RIGHT     0x2000
#define PAD_DOWN      0x4000
#define PAD_LEFT      0x8000

// G.Key -- game-level input actions, built from G.Padd via the Key_type[] lookup table in Pad_set
#define KEY_FORWARD     0x0001  // walk forward
#define KEY_UP          0x0001  // the same bit as a d-pad direction
#define KEY_RIGHT       0x0002
#define KEY_DOWN        0x0004
#define KEY_LEFT        0x0008
#define KEY_AIM_UP      0x0010  // D-pad Up: aims the weapon up; releasing it ends an object push
#define KEY_AIM_DOWN    0x0020  // D-pad Down: aims the weapon down
#define KEY_AIM_FIRE    0x0040
#define KEY_ACTION      0x0080  // stairs and climbing, otherwise inspect; same buttons as KEY_AIM_FIRE
#define KEY_AIM         0x0100
#define KEY_RUN         0x0200
#define KEY_PREV        0x0400
#define KEY_NEXT        0x0800
#define KEY_CONFIRM     0x1000
#define KEY_CANCEL      0x2000
#define KEY_STATUS      0x4000  // status screen; the Japanese build opens the map with it
#define KEY_NULL        0x8000  // no button: its Key_type entry is 0 in every row
#define KEY_ALL         0xFFFF  // every action bit at once

// Pad_rep_set timing in frames: after the press, a held button waits `wait` frames before its first
// repeat, then `repeat` frames between later ones
#define PAD_REP_TIME(wait, repeat)  ((wait) | ((repeat) << 8))

#endif      // _PAD_DEF_H_
