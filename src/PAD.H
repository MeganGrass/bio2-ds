/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PAD.H
 */

#ifndef PAD_H
#define PAD_H

#include "TYPES.H"

#define KeyPad1(ofs)    (G.Padd_data[0][ofs])    // byte ofs (PAD_BUF_*) of the port 1 receive buffer
#define KeyPad2(ofs)    (G.Padd_data[1][ofs])    // byte ofs (PAD_BUF_*) of the port 2 receive buffer
#define pKeyPad1(ofs)   (pG->Padd_data[0][ofs])  // byte ofs (PAD_BUF_*) of the port 1 receive buffer
#define pKeyPad2(ofs)   (pG->Padd_data[1][ofs])  // byte ofs (PAD_BUF_*) of the port 2 receive buffer

// releases every button of both ports
#define KeyRelease()                               \
    (KeyPad1(PAD_BUF_BTN_LO) = PAD_BUF_RELEASED,   \
     KeyPad1(PAD_BUF_BTN_HI) = PAD_BUF_RELEASED,   \
     KeyPad2(PAD_BUF_BTN_LO) = PAD_BUF_RELEASED,   \
     KeyPad2(PAD_BUF_BTN_HI) = PAD_BUF_RELEASED)

// releases every button of both ports
#define pKeyRelease()                               \
    (pKeyPad1(PAD_BUF_BTN_LO) = PAD_BUF_RELEASED,   \
     pKeyPad1(PAD_BUF_BTN_HI) = PAD_BUF_RELEASED,   \
     pKeyPad2(PAD_BUF_BTN_LO) = PAD_BUF_RELEASED,   \
     pKeyPad2(PAD_BUF_BTN_HI) = PAD_BUF_RELEASED)

// held PAD_* bits of both ports, port 1 in the low half
#define KeyPressed()                                  \
    (~((UINT)KeyPad1(PAD_BUF_BTN_LO) |                \
       ((UINT)KeyPad2(PAD_BUF_BTN_HI) * 0x1000000 +   \
        (UINT)KeyPad2(PAD_BUF_BTN_LO) * 0x10000 +     \
        (UINT)KeyPad1(PAD_BUF_BTN_HI) * 0x100)))

// held PAD_* bits of both ports, port 1 in the low half
#define pKeyPressed()                                  \
    (~((UINT)pKeyPad1(PAD_BUF_BTN_LO) |                \
       ((UINT)pKeyPad2(PAD_BUF_BTN_HI) * 0x1000000 +   \
        (UINT)pKeyPad2(PAD_BUF_BTN_LO) * 0x10000 +     \
        (UINT)pKeyPad1(PAD_BUF_BTN_HI) * 0x100)))

#define KeyPressPad(mask)           (G.Padd & (mask))           // PAD_* buttons in mask held, both pads
#define KeyPressPad1(mask)          (G.Padd1 & (mask))          // held, pad 1
#define KeyPressPad2(mask)          (G.Padd2 & (mask))          // held, pad 2

#define pKeyPressPad(mask)          (pG->Padd & (mask))         // PAD_* buttons in mask held, both pads
#define pKeyPressPad1(mask)         (pG->Padd1 & (mask))        // held, pad 1
#define pKeyPressPad2(mask)         (pG->Padd2 & (mask))        // held, pad 2

#define KeyTrgPad(mask)             (G.Padd_trg & (mask))       // PAD_* buttons in mask pressed this frame, both pads
#define KeyTrgPad1(mask)            (G.Padd1_trg & (mask))      // pressed this frame, pad 1
#define KeyTrgPad2(mask)            (G.Padd2_trg & (mask))      // pressed this frame, pad 2

#define pKeyTrgPad(mask)            (pG->Padd_trg & (mask))     // PAD_* buttons in mask pressed this frame, both pads
#define pKeyTrgPad1(mask)           (pG->Padd1_trg & (mask))    // pressed this frame, pad 1
#define pKeyTrgPad2(mask)           (pG->Padd2_trg & (mask))    // pressed this frame, pad 2

#define KeyPress(mask)              (G.Key_trg & (mask))        // KEY_* actions in mask pressed this frame
#define pKeyPress(mask)             (pG->Key_trg & (mask))      // KEY_* actions in mask pressed this frame

#define KeyRepeat(mask, wait, rep)  Pad_rep_set(mask, PAD_REP_TIME(wait, rep))  // Pad_rep_set with separate wait and repeat times (PAD_REP_TIME)

typedef struct PAD_VIBRATION
{
    UCHAR Flg;        // 1 while the request is active
    UCHAR Pow;        // motor power
    USHORT Delay;     // frames until the request starts
    USHORT Time;      // frames left
    SHORT Step;       // power change per frame in 1/128 units, 0 for a constant power
    USHORT Pow_cur;   // power accumulator (power << 7), used when Step is nonzero
} PAD_VIBRATION;

extern UCHAR Pad_device_now;
extern UCHAR Pl_stk_in;
extern UCHAR Pad_speed_scale_tbl[12];
extern UCHAR Act_mtr_lv[];
extern UCHAR Ex_demo_skip;

/*
    per-frame pad update: reads the port 1 pad mode, drives the vibration
    motors from the request queues, builds G.Padd (from the pads, or from the
    recorded data in demo mode), adds the analog stick directions and sets
    Ana_mode, maps the buttons to G.Key through Key_type, derives the trigger
    words and updates SYS_PAD_REPEAT. in demo mode a START/R3 press or the end
    of the data ends the demo (a reset request when not in game) unless
    Ex_demo_skip is set. SOUND_MODE_PAD_VIB zeroes both motor levels. the
    Japanese build zeroes the motor levels on every call and does not test
    G.Vib_stop_flg
 */
VOID Pad_set(VOID);

/*
    sets the pad repeat mask and timing

    Mask  PAD_* buttons that repeat (Pad_rmask)
    Data  low byte wait time, high byte repeat time (PAD_REP_TIME packs both)
 */
VOID Pad_rep_set(ULONG Mask, USHORT Data);

/*
    queues a power 1 vibration request on the small-motor queue; ignored when
    Time is 0 or the queue is full

    Time  frames of vibration
    Attr  frames to wait before it starts
 */
VOID Pad_vib_set0(LONG Time, LONG Attr);

/*
    queues a vibration request on the large-motor queue; ignored when Time is
    0 or the queue is full

    Time   frames of vibration
    Power  motor power
    Attr   frames to wait before it starts
 */
VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr);

/*
    queues a request on the large-motor queue whose power goes from Pow_st
    toward Pow_ed over Time frames; ignored when Time is 0 or the queue is
    full. Pow is not set here, so when the per-frame step is 0 the slot's old
    power is used

    Time    frames of vibration
    Pow_st  starting power
    Pow_ed  final power
    Attr    frames to wait before it starts
 */
VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);

/*
    frees every vibration request, resets the queue cursors and zeroes both
    motor levels
 */
VOID Pad_vib_init(VOID);

/*
    advances the active requests of a queue by one frame

    pReq  first slot of a request queue
    returns  the strongest motor power among the active requests
 */
UCHAR SetPadActData(PAD_VIBRATION* pReq);

/*
    finds the first free slot of a request queue

    pReq  first slot of a request queue
    returns  the slot, or the end sentinel when all 32 are busy
 */
PAD_VIBRATION* Pad_vib_get_free(PAD_VIBRATION* pReq);

/*
    counts the active requests of a queue

    pReq  first slot of a request queue
    returns  number of active requests
 */
ULONG Pad_vib_count(PAD_VIBRATION* pReq);

#endif      // PAD_H
