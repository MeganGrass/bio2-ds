/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\input\PAD_DEF.H
 */

#ifndef _PAD_DEF_H_
#define _PAD_DEF_H_

#define PAD_L2        0x0001  // G.Padd bit: SIO byte order, inverted so a pressed button reads 1; pad 2 is the high halfword; L2
#define PAD_R2        0x0002  // R2
#define PAD_L1        0x0004  // L1
#define PAD_R1        0x0008  // R1
#define PAD_TRIANGLE  0x0010  // triangle
#define PAD_CIRCLE    0x0020  // circle
#define PAD_X         0x0040  // X
#define PAD_SQUARE    0x0080  // square
#define PAD_SELECT    0x0100  // select
#define PAD_L3        0x0200  // L3 (stick click)
#define PAD_R3        0x0400  // R3 (stick click)
#define PAD_START     0x0800  // start
#define PAD_UP        0x1000  // d-pad up
#define PAD_RIGHT     0x2000  // d-pad right
#define PAD_DOWN      0x4000  // d-pad down
#define PAD_LEFT      0x8000  // d-pad left

#define KEY_FORWARD     0x0001  // G.Key bit n is set by Pad_set while a PAD_* button of Key_type[Key_idx][n] is held; walk forward, same bit as KEY_UP
#define KEY_UP          0x0001  // d-pad up
#define KEY_RIGHT       0x0002  // d-pad right
#define KEY_DOWN        0x0004  // d-pad down
#define KEY_LEFT        0x0008  // d-pad left
#define KEY_AIM_UP      0x0010  // aim up; releasing it ends an object push
#define KEY_AIM_DOWN    0x0020  // aim down
#define KEY_AIM_FIRE    0x0040  // fire; the same buttons as KEY_ACTION
#define KEY_ACTION      0x0080  // inspect, climb stairs
#define KEY_AIM         0x0100  // ready the weapon
#define KEY_RUN         0x0200  // run
#define KEY_PREV        0x0400  // menu: previous choice
#define KEY_NEXT        0x0800  // menu: next choice
#define KEY_CONFIRM     0x1000  // menu: confirm
#define KEY_CANCEL      0x2000  // menu: cancel
#define KEY_STATUS      0x4000  // status screen; the Japanese build opens the map with it
#define KEY_NULL        0x8000  // no button: its Key_type entry is 0 in every row
#define KEY_ALL         0xFFFF  // every action bit

#define KEY_TYPE_A      0  // key-config type, G.SaveData.Key_idx / Main.Key_idx; row of Key_type[]: A
#define KEY_TYPE_B      1  // type B
#define KEY_TYPE_C      2  // type C
#define KEY_TYPE_NUM    3  // number of types

#define PAD_DEVICE_NONE     0   // Pad_device_now: no pad ready or another type (PadInfoMode ID, port 1)
#define PAD_DEVICE_DIGITAL  4   // digital pad
#define PAD_DEVICE_ANALOG   7   // analog pad (sticks)

#define PAD_BUF_STAT        0       // G.Padd_data[port] byte offsets (PadInitDirect receive buffer): status
#define PAD_BUF_BTN_HI      2       // Select, stick clicks, Start, d-pad
#define PAD_BUF_BTN_LO      3       // shoulder and face buttons
#define PAD_BUF_LX          6       // left stick X
#define PAD_BUF_LY          7       // left stick Y
#define PAD_BUF_NO_PAD      0xFF    // PAD_BUF_STAT value: no pad answered
#define PAD_BUF_RELEASED    0xFF    // button byte with nothing held (bits are active low)

#define PAD_REP_TIME(wait, repeat)  ((wait) | ((repeat) << 8))  // Pad_rep_set Data: wait frames before the first repeat, repeat frames between repeats

#endif      // _PAD_DEF_H_
