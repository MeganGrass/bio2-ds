/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\PAD_CONFIG.H
 */

#ifndef _PAD_CONFIG_H_
#define _PAD_CONFIG_H_

// buttons of each action: one row per key-config type (G.SaveData.Key_idx), one entry per G.Key bit.
// Pad_set sets bit n of G.Key while any PAD_* button of entry n is held
USHORT Key_type[3][16] =
{
#ifdef LOCALE_JA_JP
    {   // type A
        PAD_UP,                     // KEY_UP
        PAD_RIGHT,                  // KEY_RIGHT
        PAD_DOWN,                   // KEY_DOWN
        PAD_LEFT,                   // KEY_LEFT
        PAD_UP,                     // KEY_AIM_UP
        PAD_DOWN,                   // KEY_AIM_DOWN
        PAD_CIRCLE | PAD_SQUARE,    // KEY_AIM_FIRE
        PAD_CIRCLE | PAD_SQUARE,    // KEY_ACTION
        PAD_R1,                     // KEY_AIM
        PAD_X,                      // KEY_RUN
        PAD_LEFT,                   // KEY_PREV
        PAD_RIGHT,                  // KEY_NEXT
        PAD_CIRCLE | PAD_SQUARE,    // KEY_CONFIRM
        PAD_X,                      // KEY_CANCEL
        PAD_TRIANGLE,               // KEY_STATUS
        0                           // KEY_NULL
    },
    {   // type B
        PAD_UP,                     // KEY_UP
        PAD_RIGHT,                  // KEY_RIGHT
        PAD_DOWN,                   // KEY_DOWN
        PAD_LEFT,                   // KEY_LEFT
        PAD_UP,                     // KEY_AIM_UP
        PAD_DOWN,                   // KEY_AIM_DOWN
        PAD_CIRCLE | PAD_X,         // KEY_AIM_FIRE
        PAD_CIRCLE | PAD_X,         // KEY_ACTION
        PAD_R1,                     // KEY_AIM
        PAD_SQUARE,                 // KEY_RUN
        PAD_LEFT,                   // KEY_PREV
        PAD_RIGHT,                  // KEY_NEXT
        PAD_CIRCLE | PAD_X,         // KEY_CONFIRM
        PAD_SQUARE,                 // KEY_CANCEL
        PAD_TRIANGLE,               // KEY_STATUS
        0                           // KEY_NULL
    },
    {   // type C
        PAD_UP,                     // KEY_UP
        PAD_RIGHT,                  // KEY_RIGHT
        PAD_DOWN,                   // KEY_DOWN
        PAD_LEFT,                   // KEY_LEFT
        PAD_UP,                     // KEY_AIM_UP
        PAD_DOWN,                   // KEY_AIM_DOWN
        PAD_X | PAD_SQUARE,         // KEY_AIM_FIRE
        PAD_X | PAD_SQUARE,         // KEY_ACTION
        PAD_R1,                     // KEY_AIM
        PAD_CIRCLE,                 // KEY_RUN
        PAD_LEFT,                   // KEY_PREV
        PAD_RIGHT,                  // KEY_NEXT
        PAD_X | PAD_SQUARE,         // KEY_CONFIRM
        PAD_CIRCLE,                 // KEY_CANCEL
        PAD_TRIANGLE,               // KEY_STATUS
        0                           // KEY_NULL
    }
#else
    {   // type A
        PAD_UP,                     // KEY_UP
        PAD_RIGHT,                  // KEY_RIGHT
        PAD_DOWN,                   // KEY_DOWN
        PAD_LEFT,                   // KEY_LEFT
        PAD_UP,                     // KEY_AIM_UP
        PAD_DOWN,                   // KEY_AIM_DOWN
        PAD_X,                      // KEY_AIM_FIRE
        PAD_X,                      // KEY_ACTION
        PAD_R1,                     // KEY_AIM
        PAD_SQUARE,                 // KEY_RUN
        PAD_LEFT,                   // KEY_PREV
        PAD_RIGHT,                  // KEY_NEXT
        PAD_X,                      // KEY_CONFIRM
        PAD_TRIANGLE,               // KEY_CANCEL
        PAD_CIRCLE,                 // KEY_STATUS
        0                           // KEY_NULL
    },
    {   // type B
        PAD_UP,                     // KEY_UP
        PAD_RIGHT,                  // KEY_RIGHT
        PAD_DOWN,                   // KEY_DOWN
        PAD_LEFT,                   // KEY_LEFT
        PAD_UP,                     // KEY_AIM_UP
        PAD_DOWN,                   // KEY_AIM_DOWN
        PAD_X,                      // KEY_AIM_FIRE
        PAD_X,                      // KEY_ACTION
        PAD_R1,                     // KEY_AIM
        PAD_SQUARE,                 // KEY_RUN
        PAD_LEFT,                   // KEY_PREV
        PAD_RIGHT,                  // KEY_NEXT
        PAD_X,                      // KEY_CONFIRM
        PAD_TRIANGLE | PAD_SQUARE,  // KEY_CANCEL
        PAD_CIRCLE,                 // KEY_STATUS
        0                           // KEY_NULL
    },
    {   // type C
        PAD_UP,                     // KEY_UP
        PAD_RIGHT,                  // KEY_RIGHT
        PAD_DOWN,                   // KEY_DOWN
        PAD_LEFT,                   // KEY_LEFT
        PAD_UP,                     // KEY_AIM_UP
        PAD_DOWN,                   // KEY_AIM_DOWN
        PAD_X,                      // KEY_AIM_FIRE
        PAD_X,                      // KEY_ACTION
        PAD_R1,                     // KEY_AIM
        PAD_SQUARE,                 // KEY_RUN
        PAD_LEFT,                   // KEY_PREV
        PAD_RIGHT,                  // KEY_NEXT
        PAD_X,                      // KEY_CONFIRM
        PAD_TRIANGLE,               // KEY_CANCEL
        PAD_CIRCLE,                 // KEY_STATUS
        0                           // KEY_NULL
    }
#endif
};

#endif      // _PAD_CONFIG_H_
