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

extern UCHAR Pad_device_now;    // pad mode: 4 digital, 7 analog (also used by CONFIG.C)
extern UCHAR Pl_stk_in;         // set when pad activity is seen this frame (also used by PLAYER.C)
extern UCHAR Pad_speed_scale_tbl[12];   // pad speed scale, indexed by Ana_mode (read by PLAYER.C)

extern UCHAR Act_mtr_lv[];      // PSY-Q pad driver buffer, 2 bytes: small and large motor; unsized as the library declares it
extern UCHAR Ex_demo_skip;      // demo playback skip flag
extern UCHAR Vib_ok_id;         // vibration-accepted state for the current pad mode

/*
    queue a vibration request (VIB_REQ) that Pad_vib_init and the per-frame
    pad code step through
 */
VOID Pad_set(VOID);

/*
    set the pad repeat mask and timing: Mask -> Pad_rmask, Data low byte ->
    wait time, high byte -> repeat time
 */
VOID Pad_rep_set(ULONG Mask, USHORT Data);

/*
    queue a fixed-power vibration request on the small-motor queue
 */
VOID Pad_vib_set0(LONG Time, LONG Attr);

/*
    queue a fixed-power vibration request on the large-motor queue
 */
VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr);

/*
    queue a power-fade vibration request on the large-motor queue
 */
VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);

/*
    clear both vibration request queues and the small/large motor levels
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
