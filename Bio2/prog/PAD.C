/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PAD.C
 */

#include "DEF\TYPES.H"
#include <LIBPAD.H>
#include "PAD.H"
#include "GAME.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "PLAYER.H"
#include "DEF\CONTROLLER.H"
#include "DEF\FLAG.H"

// a file static so that it sits in PAD's .bss block, which is placed before the commons
static UCHAR Pad_type_old;  // Pad_device_now from the previous frame, detects a pad-mode change
UCHAR Pl_stk_in;            // set while d-pad left/right is held, or in demo mode
UCHAR Pad_device_now;       // pad mode of port 1 (4 digital, 7 analog, 0 none or other)

VIB_REQ Vib_stack0[33];   // small-motor vibration request queue
VIB_REQ Vib_stack1[33];   // large-motor vibration request queue

static VIB_REQ* Vib_cur0 = Vib_stack0;   // last request slot handed out, small motor
static VIB_REQ* Vib_cur1 = Vib_stack1;   // last request slot handed out, large motor

// turn speed scale, indexed by Ana_mode; the PLAYER.C walk, run, back-walk and
// turn routines multiply their turn speed by it
UCHAR Pad_speed_scale_tbl[12] =
{
    0x00, // 0 //
    0x10, // 1 //
    0x1F, // 2 //
    0x2D, // 3 //
    0x3A, // 4 //
    0x48, // 5 //
    0x52, // 6 //
    0x5A, // 7 //
    0x5E, // 8 //
    0x62, // 9 //
    0x69, // 10 //
    0x00  // 11 //
};

// button-mask table, 16 USHORT per Key_idx row
USHORT Key_type[3][16] =
{
#ifdef LOCALE_JA_JP
    { 0x1000, 0x2000, 0x4000, 0x8000, 0x1000, 0x4000, 0x00A0, 0x00A0, 0x0008, 0x0040, 0x8000, 0x2000, 0x00A0, 0x0040, 0x0010, 0x0000 }, // 0 //
    { 0x1000, 0x2000, 0x4000, 0x8000, 0x1000, 0x4000, 0x0060, 0x0060, 0x0008, 0x0080, 0x8000, 0x2000, 0x0060, 0x0080, 0x0010, 0x0000 }, // 1 //
    { 0x1000, 0x2000, 0x4000, 0x8000, 0x1000, 0x4000, 0x00C0, 0x00C0, 0x0008, 0x0020, 0x8000, 0x2000, 0x00C0, 0x0020, 0x0010, 0x0000 }  // 2 //
#else
    { 0x1000, 0x2000, 0x4000, 0x8000, 0x1000, 0x4000, 0x0040, 0x0040, 0x0008, 0x0080, 0x8000, 0x2000, 0x0040, 0x0010, 0x0020, 0x0000 }, // 0 //
    { 0x1000, 0x2000, 0x4000, 0x8000, 0x1000, 0x4000, 0x0040, 0x0040, 0x0008, 0x0080, 0x8000, 0x2000, 0x0040, 0x0090, 0x0020, 0x0000 }, // 1 //
    { 0x1000, 0x2000, 0x4000, 0x8000, 0x1000, 0x4000, 0x0040, 0x0040, 0x0008, 0x0080, 0x8000, 0x2000, 0x0040, 0x0010, 0x0020, 0x0000 }  // 2 //
#endif
};

UCHAR Vib_ok_id;        // actuator setup state: 0 not done, 1 done at pad state 2, 2 aligned at pad state 6
UCHAR Act_mtr_lv[2];    // actuator buffer passed to PadSetAct: small and large motor power
UCHAR Ex_demo_skip;     // while set, Pad_set ignores the demo-ending press and end-of-data

VOID Pad_set(VOID)
{
    static INT Stp_bak = 0;      // G.Stop_flg saved while STOP_PAD_LOCK (bit 24) is set
    static UCHAR Key_wait = 1;   // key-repeat countdown

    ULONG Pad_new;        // value stored to G.Padd by the shared store at padd_store: normal mode or demo playback
    UINT Vib = Vib;       // PadInfoMode(0,2,0); left unset when PadGetState < 2
    UINT State;           // compared unsigned
    UCHAR Cnt;            // key-bit loop counter
    UCHAR Stk_x = Stk_x;      // analog stick X, Padd_data[0][6] (mode 7 only; unset otherwise)
    UCHAR Stk_y = Stk_y;      // analog stick Y, Padd_data[0][7] (mode 7 only; unset otherwise)
    UCHAR Stk_act = Stk_act;  // stick X outside the centre range this frame
    LONG Stk_div;         // Stk_x as a signed int for the divide by 8
    LONG Stk_div2;        // same for the right-hand divide
    UCHAR Pow0;           // small-motor power from SetPadActData
    UCHAR Pow1;           // large-motor power from SetPadActData
#ifndef LOCALE_JA_JP
    register GLOBAL* pG = &G;   // keeps the address of G to reach G.Dummy8_3 (beyond 32 KB)
#endif

    Pl_stk_in = 0;
    State = PadGetState(0);
    if (1 < State)
    {
        Pad_device_now = (CHAR)PadInfoMode(0, 1, 0);
        Vib = PadInfoMode(0, 2, 0);
        if (Pad_type_old != Pad_device_now)
        {
            Vib_ok_id = 0;
        }

        // modes 4 and 7 skip the reset below through the goto pad_accepted
        if (Pad_device_now == 4)
        {
        }
        else if (Pad_device_now == 7)
        {
            Stk_x = G.Padd_data[0][6];
            Stk_y = G.Padd_data[0][7];
        }
        else
        {
            goto pad_reset;
        }

        if (Vib_ok_id == 0)
        {
            PadSetAct(0, Act_mtr_lv, 2);
            if (State == 2)
            {
                Vib_ok_id = 1;
            }
            else if ((State == 6) && (PadSetActAlign(0, Pad_act_align) != 0))
            {
                Vib_ok_id = 2;
            }
        }
        goto pad_accepted;
    }

pad_reset:
    G.Padd_data[0][3] = 0xFF;
    G.Padd_data[0][2] = 0xFF;
    G.Padd_data[1][3] = 0xFF;
    G.Padd_data[1][2] = 0xFF;
    Vib_ok_id = 0;
    Pad_device_now = 0;
pad_accepted:
    Pad_type_old = Pad_device_now;
#ifdef LOCALE_JA_JP
    Act_mtr_lv[0] = Act_mtr_lv[1] = 0;
#endif

#ifdef LOCALE_JA_JP
    if ((Vib & 0xFF) != 0)
    {
        if ((((Moji.Mess_flg & 0x80) == 0) || ((G.Status_flg & STAT_CINESCO) != 0)) && ((G.System_flg & SYS_DEMO_MODE) == 0))
        {
            Act_mtr_lv[0] = SetPadActData(Vib_stack0);
            Act_mtr_lv[1] = SetPadActData(Vib_stack1);
        }
    }
    else
    {
        if ((((Moji.Mess_flg & 0x80) == 0) || ((G.Status_flg & STAT_CINESCO) != 0)) && ((G.System_flg & SYS_DEMO_MODE) == 0))
        {
            Pow0 = SetPadActData(Vib_stack0);
            Pow1 = SetPadActData(Vib_stack1);
            if ((Pow0 != 0) || (Pow1 != 0))
            {
                Act_mtr_lv[0] = 64;
                Act_mtr_lv[1] = 0xFF;
            }
        }
    }
#else
    if ((Vib & 0xFF) != 0)
    {
        if (pG->Dummy8_3[0] == 0)
        {
            // Act_mtr_lv[1] is stored before [0]; the chained assignment keeps that order
            Act_mtr_lv[0] = Act_mtr_lv[1] = 0;
            if ((((Moji.Mess_flg & 0x80) == 0) || ((G.Status_flg & STAT_CINESCO) != 0)) && ((G.System_flg & SYS_DEMO_MODE) == 0))
            {
                Act_mtr_lv[0] = SetPadActData(Vib_stack0);
                Act_mtr_lv[1] = SetPadActData(Vib_stack1);
            }
        }
    }
    else
    {
        if (pG->Dummy8_3[0] == 0)
        {
            Act_mtr_lv[0] = Act_mtr_lv[1] = 0;
            if ((((Moji.Mess_flg & 0x80) == 0) || ((G.Status_flg & STAT_CINESCO) != 0)) && ((G.System_flg & SYS_DEMO_MODE) == 0))
            {
                Pow0 = SetPadActData(Vib_stack0);
                Pow1 = SetPadActData(Vib_stack1);
                if ((Pow0 != 0) || (Pow1 != 0))
                {
                    Act_mtr_lv[0] = 64;
                    Act_mtr_lv[1] = 0xFF;
                }
            }
        }
    }
#endif

    if ((G.Sound_mode & 0x80) != 0)
    {
        Act_mtr_lv[1] = 0;
        Act_mtr_lv[0] = 0;
    }

    G.Padd_trg = G.Padd;

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        // Padd_data[0][3] is the left operand of the OR; the operand order changes only the compiled code
        Pad_new = ~((UINT)G.Padd_data[0][3] | ((UINT)G.Padd_data[1][2] * 0x1000000 + (UINT)G.Padd_data[1][3] * 0x10000 + (UINT)G.Padd_data[0][2] * 0x100));
        goto padd_store;
    }
    else
    {
        G.Padd = ~((UINT)G.Padd_data[0][3] | ((UINT)G.Padd_data[1][2] * 0x1000000 + (UINT)G.Padd_data[1][3] * 0x10000 + (UINT)G.Padd_data[0][2] * 0x100));
        if ((((G.Padd_trg ^ G.Padd) & G.Padd & (PAD_START | PAD_R3)) != 0) || ((UINT)G.Pdemo_cnt >= (UINT)demo_tbl0.Pdemo_cnt))
        {
            if (Ex_demo_skip == 0)
            {
                if ((G.System_flg & SYS_IN_GAME) != 0)
                {
                    if (G.Pdemo_cnt < demo_tbl0.Pdemo_cnt)
                    {
                        Main.Padoff_stop_flg[1][1] = 1;
                    }
                    G.Padd = 0;
                    G.Pdemo_cnt = demo_tbl0.Pdemo_cnt + 1;
                }
                else
                {
                    G.System_flg |= SYS_RESET;
                }
            }
        }
        else
        {
            if ((G.System_flg & SYS_IN_GAME) != 0)
            {
                Pad_new = demo_tbl0.Padd[G.Pdemo_cnt++];
padd_store:
                G.Padd = Pad_new;
            }
        }
    }

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        if ((G.Padd & (PAD_LEFT | PAD_RIGHT)) != 0)
        {
            Pl_stk_in = 1;
        }

        if (Pad_device_now == 7)
        {
            Ana_mode = 0;
            Stk_act = 0;

            if (Stk_y < 0x30)
            {
                G.Padd |= PAD_UP;
            }
            if (0xD0 < Stk_y)
            {
                G.Padd |= PAD_DOWN;
            }

            if (Stk_x < 0x50)
            {
                if (Stk_x != 0)
                {
                    Stk_x = 0x50 - Stk_x;
                    Stk_div = Stk_x;
                    Ana_mode = Stk_div / 8;
                }
                else
                {
                    Ana_mode = 10;
                }
                Stk_act |= 1;
                G.Padd |= PAD_LEFT;
            }

            if (0xB0 < Stk_x)
            {
                if (Stk_x < 0xFF)
                {
                    Stk_x += 0x50;
                    Stk_div2 = Stk_x;
                    Ana_mode = Stk_div2 / 8;
                }
                else
                {
                    Ana_mode = 10;
                }
                Stk_act |= 1;
                G.Padd |= PAD_RIGHT;
            }

            if ((G.Padd & PAD_R3) != 0)
            {
                G.Padd |= PAD_START;
            }
        }
    }
    else
    {
        Pl_stk_in = 1;
    }

    G.Key_old = G.Key;
    G.Key = 0;
    Cnt = 0x10;
    do
    {
        Cnt--;
        if ((G.Padd & Key_type[G.SaveData.Key_idx][Cnt]) != 0)
        {
            G.Key |= 1 << Cnt;
        }
    } while (Cnt != 0);

    if ((G.Stop_flg & 0x1000000) != 0)
    {
        Stp_bak = G.Stop_flg;
        G.Key &= (KEY_PREV | KEY_NEXT | KEY_CONFIRM | KEY_CANCEL);
    }
    else
    {
        if ((Stp_bak & 0x1000000U) != 0)
        {
            Stp_bak = 0;
            G.Key_old = G.Key;
        }
    }

    // analog stick X in use: G.Key already holds the direction; the LEFT/RIGHT bits are then
    // removed from G.Padd and the previous-frame copy in G.Padd_trg, except for the side the
    // stick is fully deflected to (Stk_x was rescaled above; 0 and 0xFF are the full ends)
    if (((G.System_flg & SYS_DEMO_MODE) == 0) && (Pad_device_now == 7))
    {
        if (Stk_act != 0)
        {
            if (Stk_x != 0xFF)
            {
                G.Padd &= ~PAD_RIGHT;
                G.Padd_trg &= ~PAD_RIGHT;
            }
            if (Stk_x != 0)
            {
                G.Padd &= ~PAD_LEFT;
                G.Padd_trg &= ~PAD_LEFT;
            }
        }
        else
        {
            if ((G.Key & (KEY_RIGHT | KEY_LEFT)) != 0)
            {
                Ana_mode = 10;
            }
        }
    }

    if (*(SCHAR*)&Pl_stk_in != 0)   // reads this flag as signed
    {
        Ana_mode = 10;
    }

    G.Padd_trg = (G.Padd_trg ^ G.Padd) & G.Padd;
    G.Key_trg = (G.Key_old ^ G.Key) & G.Key;
    G.Padd2 = (USHORT)(G.Padd >> 0x10);
    G.Padd1_trg = (USHORT)G.Padd_trg;
    G.Padd1 = (USHORT)G.Padd;
    G.Padd2_trg = (USHORT)(G.Padd_trg >> 0x10);

    if ((G.Padd_trg & Main.Pad_rmask) != 0)
    {
        Key_wait = Main.Pad_wait_time;
    }
    else if (Key_wait != 0)
    {
        if ((G.Padd & Main.Pad_rmask) != 0)
        {
            Key_wait--;
        }
        G.System_flg &= ~SYS_PAD_REPEAT;
        return;
    }
    else
    {
        Key_wait = Main.Pad_repeat_time;
    }
    G.System_flg |= SYS_PAD_REPEAT;
}

VOID Pad_rep_set(ULONG Mask, USHORT Data)
{
    Main.Pad_rmask = Mask;
    // both bytes are stored with one sh (wait low byte, repeat high byte)
    *(USHORT*)&Main.Pad_wait_time = Data;
}

VOID Pad_vib_set0(LONG Time, LONG Attr)
{
    VIB_REQ* pReq = Vib_stack0;    // local alias for the small-motor request queue

    if (((UINT)Pad_vib_count(pReq) < 32) && (Time != 0))
    {
        Vib_cur0 = Pad_vib_get_free(pReq);
        Vib_cur0->Flg = 1;
        // Time is assigned before Pow: both are stored through the same reload of
        // Vib_cur0, which is reloaded once more for Delay and Step
        Vib_cur0->Time = (SHORT)Time;
        Vib_cur0->Pow = (Time != 0);
        Vib_cur0->Delay = Attr;
        Vib_cur0->Step = 0;
    }
}

VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr)
{
    VIB_REQ* pReq;    // local alias for the large-motor request queue

    pReq = Vib_stack1;
    if (Pad_vib_count(pReq) < 32 && Time)
    {
        Vib_cur1 = Pad_vib_get_free(pReq);
        Vib_cur1->Flg = 1;
        Vib_cur1->Time = Time;
        Vib_cur1->Pow = Power;
        Vib_cur1->Delay = Attr;
        Vib_cur1->Step = 0;
    }
}

VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr)
{
    VIB_REQ* pReq = Vib_stack1;    // local alias for the large-motor request queue
    SHORT Step;                    // power change per frame in 1/128 units, (Pow_ed - Pow_st) * 128 / Time

    if (((UINT)Pad_vib_count(pReq) < 32) && (Time != 0))
    {
        Vib_cur1 = Pad_vib_get_free(pReq);
        Step = (SHORT)((Pow_ed - Pow_st) * 0x80 / Time);
        Vib_cur1->Flg = 1;
        Vib_cur1->Time = (SHORT)Time;
        Vib_cur1->Delay = Attr;
        Vib_cur1->Pow_cur = (USHORT)(Pow_st << 7);
        Vib_cur1->Step = Step;
    }
}

VOID Pad_vib_init(VOID)
{
    UINT i;    // Vib_stack slot index

    for (i = 0; i < 33; i++)
    {
        Vib_stack0[i].Flg = 0;
        Vib_stack1[i].Flg = 0;
    }
    Vib_cur0 = Vib_stack0;
    Vib_cur1 = Vib_stack1;
    Act_mtr_lv[1] = 0;
    Act_mtr_lv[0] = 0;
}

UCHAR SetPadActData(VIB_REQ* pReq)
{
    UINT i;    // vibration request index
    USHORT Sum;     // fade power after this frame's step, 7 fractional bits
    UCHAR Max;      // strongest power among the active requests, the motor output
    SHORT Step;     // per-frame fade step of the request (zero for a constant power)

    Max = 0;
    for (i = 0; i < 32; i++, pReq++)
    {
        if (pReq->Flg == 0)
        {
            continue;
        }
        if (pReq->Delay != 0)
        {
            pReq->Delay--;
            continue;
        }
        if (--pReq->Time == 0)
        {
            pReq->Flg = 0;
        }
        if ((Step = pReq->Step) != 0)
        {
            Sum = pReq->Pow_cur + Step;
            pReq->Pow_cur = Sum;
            pReq->Pow = Sum >> 7;
        }
        if (Max < pReq->Pow)
        {
            Max = pReq->Pow;
        }
    }
    return Max;
}

VIB_REQ* Pad_vib_get_free(VIB_REQ* pReq)
{
    ULONG i;    // vibration request index

    for (i = 0; i < 32; i++, pReq++)
    {
        if (pReq->Flg == 0)
        {
            return pReq;
        }
    }
    return pReq;
}

ULONG Pad_vib_count(VIB_REQ* pReq)
{
    ULONG i;    // vibration request index
    INT Cnt = 0;    // number of requests in use

    for (i = 0; i < 32; i++, pReq++)
    {
        if (pReq->Flg != 0)
        {
            Cnt++;
        }
    }
    return Cnt;
}
