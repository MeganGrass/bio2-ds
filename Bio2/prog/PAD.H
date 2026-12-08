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

#include "DEF\TYPES.H"

// 10-byte vibration request record (queue stride 10, 32 slots + end sentinel)
typedef struct PAD_VIBRATION
{
    UCHAR Flg;        // active flag
    UCHAR Pow;        // motor power
    USHORT Delay;     // start delay countdown
    USHORT Time;      // remaining time countdown
    SHORT Step;       // power change per frame (fade)
    USHORT Pow_cur;   // power accumulator (power << 7)
} PAD_VIBRATION;

// Pad_device_now: the port 1 pad's current mode ID (PadInfoMode), kept only for the two accepted modes
#define PAD_DEVICE_NONE     0   // no pad ready, or a pad of another type
#define PAD_DEVICE_DIGITAL  4   // digital pad
#define PAD_DEVICE_ANALOG   7   // analog pad (sticks)

extern UCHAR Pad_device_now;    // PAD_DEVICE_* (also used by CONFIG.C)
extern UCHAR Pl_stk_in;         // set while d-pad left/right is held, or in demo mode (also used by PLAYER.C)
extern UCHAR Pad_speed_scale_tbl[12];   // turn speed scale, indexed by Ana_mode (read by PLAYER.C)

extern UCHAR Act_mtr_lv[];      // actuator buffer for PadSetAct, 2 bytes: small and large motor; declared unsized
extern UCHAR Ex_demo_skip;      // while set, Pad_set ignores the demo-ending press and end-of-data

/*
    per-frame pad update: read the port 1 pad mode, set up and drive the
    vibration motors from the request queues, build G.Padd (from the pads, or
    from the recorded data during an in-game demo; in demo mode a START/R3
    press or the end of the data ends the demo, with a reset request when not
    in game, unless Ex_demo_skip is set), add the analog stick directions and
    set Ana_mode, map buttons to G.Key through Key_type, derive the trigger
    words and update SYS_PAD_REPEAT. the Japanese build zeroes the motor
    levels on every call and does not test G.Dummy8_3[0].  SOUND_MODE_PAD_VIB
    zeroes both motor levels
 */
VOID Pad_set(VOID);

/*
    set the pad repeat mask and timing: Mask -> Pad_rmask, Data low byte ->
    wait time, high byte -> repeat time (PAD_REP_TIME in def\PAD_DEF.H packs the two)
 */
VOID Pad_rep_set(ULONG Mask, USHORT Data);

/*
    queue a Time-frame, power 1 vibration request on the small-motor queue,
    starting after Attr frames; ignored if Time is 0 or the queue is full
 */
VOID Pad_vib_set0(LONG Time, LONG Attr);

/*
    queue a Time-frame vibration request of strength Power on the large-motor
    queue, starting after Attr frames; ignored if Time is 0 or the queue is
    full
 */
VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr);

/*
    queue a Time-frame request on the large-motor queue whose power goes from
    Pow_st toward Pow_ed, starting after Attr frames; ignored if Time is 0 or
    the queue is full. Pow is not set here, so when the per-frame step is 0
    the slot's old power is used
 */
VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);

/*
    free every vibration request, reset the queue cursors and zero both motor
    levels
 */
VOID Pad_vib_init(VOID);

/*
    advance the active requests on a queue one frame, return the max motor
    power
 */
UCHAR SetPadActData(PAD_VIBRATION* pReq);

/*
    find the first free slot on a vibration request queue, or the end
    sentinel if all slots are busy
 */
PAD_VIBRATION* Pad_vib_get_free(PAD_VIBRATION* pReq);

/*
    count the active requests on a vibration request queue
 */
ULONG Pad_vib_count(PAD_VIBRATION* pReq);

#endif // PAD_H
