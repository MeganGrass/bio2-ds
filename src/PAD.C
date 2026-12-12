/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PAD.C
 */

#include "TYPES.H"
#include <LIBPAD.H>
#include "PAD.H"
#include "GAME.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "PLAYER.H"
#include "FLAG\FLAG_MESSAGE.H"
#include "FLAG\FLAG_SND_MODE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "INPUT\PAD_DEF.H"

// static so it stays in PAD's .bss block, ahead of the commons
static UCHAR Pad_type_old;  // Pad_device_now of the previous frame
UCHAR Pl_stk_in;            // 1 while d-pad left/right is held, or in demo mode
UCHAR Pad_device_now;       // PAD_DEVICE_* of the port 1 pad
SPRT2* pDemo_moji;          // unused

PAD_VIBRATION Vib_stack0[33];   // small-motor request queue, 32 slots and an end sentinel
PAD_VIBRATION Vib_stack1[33];   // large-motor request queue, 32 slots and an end sentinel

static PAD_VIBRATION* Vib_cur0 = Vib_stack0;   // last slot handed out, small motor
static PAD_VIBRATION* Vib_cur1 = Vib_stack1;   // last slot handed out, large motor

// turn speed scale indexed by Ana_mode; the PLAYER.C walk, run, back-walk and turn routines multiply their turn speed by it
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

// position of this include fixes the data order within the object
#include "INPUT\PAD_CONFIG.H"

UCHAR Vib_ok_id;        // actuator setup: 0 not done, 1 done at pad state 2, 2 aligned at pad state 6
UCHAR Act_mtr_lv[2];    // PadSetAct buffer: small and large motor power
UCHAR Ex_demo_skip;     // while set, Pad_set ignores the demo-ending press and the end of the data

VOID Pad_set(VOID)
{
    static INT Stp_bak = 0;      // G.Stop_flg saved while STOP_PAD is set
    static UCHAR Key_wait = 1;   // key-repeat countdown

    ULONG Pad_new;            // pad word stored to G.Padd at padd_store
    UINT Vib = Vib;           // PadInfoMode(0, 2, 0); unset when PadGetState < 2
    UINT State;               // PadGetState, compared unsigned
    UCHAR Cnt;                // key bit index
    UCHAR Stk_x = Stk_x;      // analog stick X, Padd_data[0][6]; unset unless PAD_DEVICE_ANALOG
    UCHAR Stk_y = Stk_y;      // analog stick Y, Padd_data[0][7]; unset unless PAD_DEVICE_ANALOG
    UCHAR Stk_act = Stk_act;  // stick X outside the centre range this frame
    LONG Stk_div;             // Stk_x as a signed int for the divide by 8
    LONG Stk_div2;            // same for the right-hand divide
    UCHAR Pow0;               // small-motor power from SetPadActData
    UCHAR Pow1;               // large-motor power from SetPadActData
#ifndef LOCALE_JA_JP
    register GLOBAL* pG = &G;   // keeps the address of G to reach G.Vib_stop_flg (beyond 32 KB)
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

        // only digital and analog pads are accepted
        if (Pad_device_now == PAD_DEVICE_DIGITAL)
        {
        }
        else if (Pad_device_now == PAD_DEVICE_ANALOG)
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
    Pad_device_now = PAD_DEVICE_NONE;
pad_accepted:
    Pad_type_old = Pad_device_now;
#ifdef LOCALE_JA_JP
    Act_mtr_lv[0] = Act_mtr_lv[1] = 0;
#endif

#ifdef LOCALE_JA_JP
    if ((Vib & 0xFF) != 0)
    {
        if ((!MessageFlag(MESS_ON) || StatFlag(STAT_CINESCO)) && !SysFlag(SYS_DEMO_MODE))
        {
            Act_mtr_lv[0] = SetPadActData(Vib_stack0);
            Act_mtr_lv[1] = SetPadActData(Vib_stack1);
        }
    }
    else
    {
        if ((!MessageFlag(MESS_ON) || StatFlag(STAT_CINESCO)) && !SysFlag(SYS_DEMO_MODE))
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
        if (pG->Vib_stop_flg == 0)
        {
            // Act_mtr_lv[1] is stored before [0]; the chained assignment keeps that order
            Act_mtr_lv[0] = Act_mtr_lv[1] = 0;
            if ((!MessageFlag(MESS_ON) || StatFlag(STAT_CINESCO)) && !SysFlag(SYS_DEMO_MODE))
            {
                Act_mtr_lv[0] = SetPadActData(Vib_stack0);
                Act_mtr_lv[1] = SetPadActData(Vib_stack1);
            }
        }
    }
    else
    {
        if (pG->Vib_stop_flg == 0)
        {
            Act_mtr_lv[0] = Act_mtr_lv[1] = 0;
            if ((!MessageFlag(MESS_ON) || StatFlag(STAT_CINESCO)) && !SysFlag(SYS_DEMO_MODE))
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

    if ((G.Sound_mode & SOUND_MODE_PAD_VIB) != 0)
    {
        Act_mtr_lv[1] = 0;
        Act_mtr_lv[0] = 0;
    }

    G.Padd_trg = G.Padd;

    if (!SysFlag(SYS_DEMO_MODE))
    {
        // Padd_data[0][3] is the left operand of the OR; the order matters for the compiled code
        Pad_new = ~((UINT)G.Padd_data[0][3] | ((UINT)G.Padd_data[1][2] * 0x1000000 + (UINT)G.Padd_data[1][3] * 0x10000 + (UINT)G.Padd_data[0][2] * 0x100));
        goto padd_store;
    }
    else
    {
        G.Padd = ~((UINT)G.Padd_data[0][3] | ((UINT)G.Padd_data[1][2] * 0x1000000 + (UINT)G.Padd_data[1][3] * 0x10000 + (UINT)G.Padd_data[0][2] * 0x100));
        if ((((G.Padd_trg ^ G.Padd) & G.Padd & (PAD_START | PAD_R3)) != 0) || ((UINT)G.Pdemo_cnt >= (UINT)Demo.Pdemo_cnt))
        {
            if (Ex_demo_skip == 0)
            {
                if (SysFlag(SYS_IN_GAME))
                {
                    if (G.Pdemo_cnt < Demo.Pdemo_cnt)
                    {
                        SkipState = SKIP_DEMO;
                    }
                    G.Padd = 0;
                    G.Pdemo_cnt = Demo.Pdemo_cnt + 1;
                }
                else
                {
                    G.System_flg |= SYS_RESET;
                }
            }
        }
        else
        {
            if (SysFlag(SYS_IN_GAME))
            {
                Pad_new = Demo.Padd[G.Pdemo_cnt++];
padd_store:
                G.Padd = Pad_new;
            }
        }
    }

    if (!SysFlag(SYS_DEMO_MODE))
    {
        if (KeyPressPad(PAD_LEFT | PAD_RIGHT))
        {
            Pl_stk_in = 1;
        }

        if (Pad_device_now == PAD_DEVICE_ANALOG)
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

            if (KeyPressPad(PAD_R3))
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
        if (KeyPressPad(Key_type[G.SaveData.Key_idx][Cnt]))
        {
            G.Key |= 1 << Cnt;
        }
    } while (Cnt != 0);

    if (StopFlag(STOP_PAD))
    {
        Stp_bak = G.Stop_flg;
        G.Key &= (KEY_PREV | KEY_NEXT | KEY_CONFIRM | KEY_CANCEL);
    }
    else
    {
        if ((Stp_bak & STOP_PAD) != 0)
        {
            Stp_bak = 0;
            G.Key_old = G.Key;
        }
    }

    // stick X in use: G.Key already holds the direction, so LEFT/RIGHT are removed from G.Padd and
    // G.Padd_trg except on the side the stick is fully deflected to (Stk_x was rescaled above)
    if (!SysFlag(SYS_DEMO_MODE) && (Pad_device_now == PAD_DEVICE_ANALOG))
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

    if (KeyTrgPad(Main.Pad_rmask))
    {
        Key_wait = Main.Pad_wait_time;
    }
    else if (Key_wait != 0)
    {
        if (KeyPressPad(Main.Pad_rmask))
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
    PAD_VIBRATION* pReq = Vib_stack0;    // small-motor queue

    if (((UINT)Pad_vib_count(pReq) < 32) && (Time != 0))
    {
        Vib_cur0 = Pad_vib_get_free(pReq);
        Vib_cur0->Flg = 1;
        // Time is stored before Pow, both through the same reload of Vib_cur0
        Vib_cur0->Time = (SHORT)Time;
        Vib_cur0->Pow = (Time != 0);
        Vib_cur0->Delay = Attr;
        Vib_cur0->Step = 0;
    }
}

VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr)
{
    PAD_VIBRATION* pReq;    // large-motor queue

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
    PAD_VIBRATION* pReq = Vib_stack1;    // large-motor queue
    SHORT Step;                          // power change per frame in 1/128 units, (Pow_ed - Pow_st) * 128 / Time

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
    UINT i;    // slot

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

UCHAR SetPadActData(PAD_VIBRATION* pReq)
{
    UINT i;         // slot
    USHORT Sum;     // fade power after this frame's step, 7 fractional bits
    UCHAR Max;      // strongest power among the active requests
    SHORT Step;     // per-frame fade step of the request, 0 for a constant power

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

PAD_VIBRATION* Pad_vib_get_free(PAD_VIBRATION* pReq)
{
    ULONG i;    // slot

    for (i = 0; i < 32; i++, pReq++)
    {
        if (pReq->Flg == 0)
        {
            return pReq;
        }
    }
    return pReq;
}

ULONG Pad_vib_count(PAD_VIBRATION* pReq)
{
    ULONG i;        // slot
    INT Cnt = 0;    // active requests

    for (i = 0; i < 32; i++, pReq++)
    {
        if (pReq->Flg != 0)
        {
            Cnt++;
        }
    }
    return Cnt;
}
