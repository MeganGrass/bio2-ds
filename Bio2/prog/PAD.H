/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PAD.H
 */

#ifndef PAD_H
#define PAD_H

#include "DEF\TYPES.H"

// 10-byte vibration request record (queue stride 10, 32 slots + end sentinel)
typedef struct VIB_REQ
{
    UCHAR Flg;        // active flag
    UCHAR Pow;        // motor power
    USHORT Delay;     // start delay countdown
    USHORT Time;      // remaining time countdown
    SHORT Step;       // power change per frame (fade)
    USHORT Pow_cur;   // power accumulator (power << 7)
} VIB_REQ;

extern USHORT Key_type[][16];   // button-mask table, 16 USHORT per Key_idx row

extern UCHAR Pad_device_now;    // pad mode: 4 digital, 7 analog, 0 none or other (also used by CONFIG.C)
extern UCHAR Pl_stk_in;         // set while d-pad left/right is held, or in demo mode (also used by PLAYER.C)
extern UCHAR Pad_speed_scale_tbl[12];   // turn speed scale, indexed by Ana_mode (read by PLAYER.C)

extern UCHAR Act_mtr_lv[];      // actuator buffer for PadSetAct, 2 bytes: small and large motor; declared unsized
extern UCHAR Ex_demo_skip;      // while set, Pad_set ignores the demo-ending press and end-of-data
extern UCHAR Vib_ok_id;         // actuator setup state: 0 not done, 1 done at pad state 2, 2 aligned at pad state 6

/*
    per-frame pad update: read the port 1 pad mode, set up and drive the
    vibration motors from the request queues, build G.Padd (from the pads, or
    from the recorded data during an in-game demo; in demo mode a START/0x400
    press or the end of the data ends the demo, with a reset request when not
    in game, unless Ex_demo_skip is set), add the analog stick directions and
    set Ana_mode, map buttons to G.Key through Key_type, derive the trigger
    words and update SYS_PAD_REPEAT
 */
VOID Pad_set(VOID);

/*
    set the pad repeat mask and timing: Mask -> Pad_rmask, Data low byte ->
    wait time, high byte -> repeat time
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
UCHAR SetPadActData(VIB_REQ* pReq);

/*
    find the first free slot on a vibration request queue, or the end
    sentinel if all slots are busy
 */
VIB_REQ* Pad_vib_get_free(VIB_REQ* pReq);

/*
    count the active requests on a vibration request queue
 */
ULONG Pad_vib_count(VIB_REQ* pReq);

#endif // PAD_H
