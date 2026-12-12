/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MOJIDISP.C
 */

#include "TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "MOJIDISP.H"
#include "MAIN.H"
#include "MEM_CARD.H"
#include "PAD.H"
#include "ROOM.H"
#include "SND.H"
#include "ST_SUB04.H"
#include "SUB.H"
#include "FLAG\FLAG_MESSAGE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "MSG\MSG_PROP.H"
#include "MSG\MSG_BRANCH_TBL.H"
#include "MSG\MSG_NAMELIST.H"
#include "MSG\MSG_MESS.H"
#include "MSG\MSG_SUB.H"
#include "MSG\MSG_BRANCH.H"
#include "MSG\MSG_ASCII.H"
#include "INPUT\PAD_DEF.H"
#include "MSG\MSG_PRINT.H"

// 14-dot font metrics; the TEX_PAL font (it-IT, de-DE, fr-FR, es-ES) has fixed 8x14 cells and never proportional spacing
#ifdef LOCALE_TEX_PAL
#define MOJI_CELL_W             8                       // glyph cell width and default advance
#define MOJI_CELL_WH            0x000E0008              // packed w | (h << 16) of a glyph sprite
#define MOJI_ATTR_PROP          0                       // proportional-spacing bit set by Mess_set
#define MOJI_ALT_ATTR(attr)     ((attr) & (0xFFFF ^ MOJI_PROPORTIONAL))       // caller attribute for the alternate text
#define MOJI_MARKER_SUB_X       0x44                    // next-page mark x, mess_sub position
#define MOJI_MARKER_X           0x9C                    // next-page mark x
#else
#define MOJI_CELL_W             14
#define MOJI_CELL_WH            0x000E000E
#define MOJI_ATTR_PROP          MOJI_PROPORTIONAL
#define MOJI_ALT_ATTR(attr)     ((attr) | MOJI_PROPORTIONAL)
#define MOJI_MARKER_SUB_X       0x6B
#define MOJI_MARKER_X           0x99
#endif

// next-page mark string
const UCHAR MojiMarkerStr[8] =
{
    47, // 0 //
    0,  // 1 //
    0,  // 2 //
    0,  // 3 //
    0,  // 4 //
    0,  // 5 //
    0,  // 6 //
    0,  // 7 //
};

MOJIDISP Moji;   // message and glyph display state

LONG Print8(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr)
{
    LONG Len;

    Len = Print_main(x, y, c << 4 | p, &pPtr);
    return Len;
}

LONG Print14(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr)
{
    LONG Len;

    c <<= 4;
    p |= MOJI_FONT14;
    Len = Print_main(x, y, c | p, &pPtr);
    return Len;
}

LONG Print_main(ULONG x, ULONG y, ULONG attr, UCHAR** pSave)
{
    register UCHAR* pOut;   // write cursor into the packet
    register UCHAR* pDigit; // digit characters (ascii_tbl[0])
    register UCHAR* pFmt;   // read cursor into the format string
    register LONG i;        // scratch: '%' address, digit divisor, loop count, then packet length
    register LONG Pad;      // %d: pad characters still to emit
    register LONG Arg;      // current variadic argument
    register LONG j;        // variadic arguments consumed
    register LONG Keta;     // %d: number of decimal digits
    register LONG Width;    // %d: field width (0 = none), counted down as characters are emitted
    register LONG Sign;     // %d: +1 for non-negative, -1 for negative
    register UCHAR** pAp;   // variadic argument cursor (stack slots after pSave)
    LONG packet_start;      // start of the packet (Moji.pBuff_ptr)
    LONG packet_len;        // pOut minus packet_start

    pFmt = *pSave;
    pAp = pSave + 1;
    j = 0;

    if (*pFmt)
    {
        pOut = Moji.pBuff_ptr;
        if (pOut < Moji.Moji_buff + 0x2C0)
        {
            *(USHORT*)pOut = (USHORT)x;
            *(USHORT*)(pOut + 2) = (USHORT)y;
            *(USHORT*)(pOut + 4) = (USHORT)attr;
            pOut += 6;

            do
            {
                pDigit = ascii_tbl[0];
                if (*pFmt == 0x25)
                {
                    i = (LONG)pFmt;
                    j++;
                    pAp++;
                    Arg = (LONG)pAp[-1];

                    pFmt = (UCHAR*)i + 1;

                    Width = 0;
                    if (((UCHAR*)i)[1] >= '0' && ((UCHAR*)i)[1] <= '9')
                    {
                        do
                        {
                            Width *= 10;
                            Width += *pFmt - '0';
                            pFmt++;
                        } while (*pFmt >= '0' && *pFmt <= '9');
                    }

                    switch (*pFmt++)
                    {
                    case 0x25:
                        *pOut++ = 0x25;
                        break;
                    case 0x73:
                        while (*(UCHAR*)Arg)
                        {
                            *pOut++ = *(UCHAR*)Arg;
                            Arg++;
                        }
                        break;
                    case 99:
                        *pOut++ = (UCHAR)Arg;
                        break;
                    case 100:
                        Sign = 1;
                        if (Arg < 0)
                        {
                            Sign = -1;
                            *pOut++ = 0x2D;
                        }
                        Keta = 1;
                        i = 1;
                        x = Arg * Sign;
                        while ((LONG)x / i >= 10)
                        {
                            i *= 10;
                            Keta++;
                        }
                        if (Width)
                        {
                            Pad = Width - Keta;
                            if (Sign == -1)
                            {
                                Pad--;
                                Width--;
                                while (Pad > 0)
                                {
                                    *pOut = 0x2D;
                                    *(pOut - 1) = 0x20;
                                    pOut++;
                                    Pad--;
                                    Width--;
                                }
                            }
                            else
                            {
                                while (Pad > 0)
                                {
                                    *pOut++ = 0x20;
                                    Pad--;
                                    Width--;
                                }
                            }
                            while (Width)
                            {
                                *pOut++ = pDigit[Arg / i % 10 * Sign];
                                Arg %= i;
                                i /= 10;
                                Width--;
                            }
                            break;
                        }
                        do
                        {
                            *pOut++ = pDigit[Arg / i % 10 * Sign];
                            Arg %= i;
                            i /= 10;
                        } while (--Keta);
                        break;
                    default:
                        pAp = pSave + 1;
                        j--;
                        for (i = 0; i < j; i++)
                        {
                            pAp++;
                        }
                        pFmt = (UCHAR*)i; // i is the loop count here, not an address
                        goto skip;
                    }
                }
                else
                {
skip:
                    *pOut++ = *pFmt++;
                }
            } while (*pFmt);

            *pOut++ = 0;

            packet_start = (LONG)Moji.pBuff_ptr;
            i = pOut - (UCHAR*)packet_start;
            packet_len = -(-((ULONG)i + (ULONG)packet_start) + (ULONG)packet_start); // equals i; form kept for code generation
            Moji.pBuff_ptr = (UCHAR*)(((ULONG)pOut + 1) >> 1 << 1);

            return packet_len - 7;
        }
    }
}

LONG Mess_set(ULONG Pos_xy, USHORT Attr, ULONG Mess_no, ULONG Stop_data)
{
    register MOJIDISP* pMoji; // alias of Moji
    register GLOBAL* pG;      // alias of G

    pMoji = &Moji;
    pG = &G;

    if (MessageFlag(MESS_ON))
    {
        return -1;
    }

    Moji.Mess_attr = MOJI_PRI_MESSAGE;
    Moji.Mess_flg = MESS_ON;
    Moji.Stop_data = Stop_data;
    Moji.Mess_r_no0 = 0;
    G.Status_flg |= STAT_PL_BUSY;
    Moji.Stop_keep = G.Stop_flg;

    // with LOCALE_TEX_PAL MOJI_PROPORTIONAL is not added; MOJI_ALT_ATTR clears it from the caller's Attr
    switch (Attr & MESS_PRESET_MASK)
    {
    case MESS_PRESET_TBL:
        Moji.Pos_x_def = 34;
        Moji.Pos_y_def = 185;
        Moji.Mess_attr = MESS_ATTR_SEL_SE | MOJI_PRI_MESSAGE;
        Moji.Mess_type = 0x80;
        if (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) == SYS_WESTERN_VER)
        {
            Moji.Mess_attr = MESS_ATTR_SEL_SE | MOJI_PRI_MESSAGE | MOJI_ATTR_PROP;
            Moji.Mess_top = MainMessage(Mess_no);
        }
        else
        {
            Moji.Mess_top = MainMessageJP(Mess_no);
        }
        break;
    case MESS_PRESET_SUB:
        Moji.Pos_x_def = 34;
        Moji.Pos_y_def = 186;
        Moji.Mess_attr = MESS_SRC_SUB | MOJI_PRI_MESSAGE;
        Moji.Mess_type = 0x80;
        if (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) == SYS_WESTERN_VER)
        {
            Moji.Mess_attr = MESS_SRC_SUB | MOJI_PRI_MESSAGE | MOJI_ATTR_PROP;
            Moji.Mess_top = SubMessage(Mess_no);
        }
        else
        {
            Moji.Mess_top = mess_sub_data + mess_sub_ofs[Mess_no];
        }
        break;
    case MESS_PRESET_ROOM:
        Moji.Pos_x_def = 34;
        Moji.Pos_y_def = 185;
        Moji.Mess_attr = MESS_SRC_ROOM | MOJI_PRI_MESSAGE;
        Moji.Mess_type = 0x80;
#ifndef LOCALE_TEX_PAL
        if (Attr & MESS_ATTR_ROOM_PROP)
        {
            Moji.Mess_attr = MOJI_PROPORTIONAL | MESS_SRC_ROOM | MOJI_PRI_MESSAGE;
        }
#endif
        if (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) == SYS_WESTERN_VER)
        {
#ifndef LOCALE_TEX_PAL
            Moji.Mess_attr |= MOJI_PROPORTIONAL;
#endif
            Moji.Mess_top = G.pRoom->pMessage_sub;
        }
        else
        {
            Moji.Mess_top = G.pRoom->pMessage;
        }
        pMoji->Mess_top += *(USHORT*)(pMoji->Mess_top + (Mess_no << 1));
        break;
    default:
        pMoji->Pos_x_def = Pos_xy;
        pMoji->Pos_y_def = Pos_xy >> 16;
        pMoji->Mess_type = (Attr & MESS_ATTR_SPEEDUP) >> 8;
        pMoji->Mess_attr = Attr;
        switch (Attr & MESS_SRC_MASK)
        {
        case MESS_SRC_TBL:
            if (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) == SYS_WESTERN_VER)
            {
                pMoji->Mess_attr = MOJI_ALT_ATTR(Attr);
                pMoji->Mess_top = MainMessage(Mess_no);
            }
            else
            {
                pMoji->Mess_top = MainMessageJP(Mess_no);
            }
            break;
        case MESS_SRC_SUB:
            if (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) == SYS_WESTERN_VER)
            {
                pMoji->Mess_attr = MOJI_ALT_ATTR(Attr);
                pMoji->Mess_top = SubMessage(Mess_no);
            }
            else
            {
                pMoji->Mess_top = mess_sub_data + mess_sub_ofs[Mess_no];
            }
            break;
        case MESS_SRC_ROOM:
            if (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) == SYS_WESTERN_VER)
            {
#ifndef LOCALE_TEX_PAL
                pMoji->Mess_attr = Attr | MOJI_PROPORTIONAL;
#endif
                pMoji->Mess_top = pG->pRoom->pMessage_sub;
            }
            else
            {
                pMoji->Mess_top = pG->pRoom->pMessage;
            }
            pMoji->Mess_top += *(USHORT*)(pMoji->Mess_top + (Mess_no << 1));
            break;
        case MESS_SRC_PTR:
            pMoji->Mess_top = (UCHAR*)Mess_no;
            break;
        }
    }
    return 0;
}

VOID Moji_trans_main(VOID)
{
    MOJIDISP* pMoji = &Moji;

    if (pMessageFlag(MESS_ON))
    {
        Mess_disp(pMoji);
    }
    moji_trans_main(pMoji);
    Moji_buff_init();
    return;
}

VOID Mess_disp(MOJIDISP* pMoji)
{
    register ULONG Item_id;    // item whose name an 0xF8 code splices into the text
    register ULONG Vloop_ck;   // 1 when Main.Vloop is 0 (doubles every delay), else 0
    register UCHAR* pMess_end; // read cursor into the text, saved back to Mess_end
    register ULONG Loop_ctr;   // text steps this frame: 1, up to 4 while confirm/cancel speeds the text
    register ULONG D0;         // branch byte after the 0xFB code (state 4)
    ULONG resume_time;         // new Mess_time when a key wait or timed pause (states 2/3) ends
    ULONG resume_color;        // Mcol_next, stored to Mcol_init at mess_resume_store

    Vloop_ck = (Main.Vloop == 0);
    pMess_end = pMoji->Mess_end;

    switch (pMoji->Mess_r_no0)
    {
    case 0:
        pMoji->Mess_r_no0 = 1;
        pMoji->Mess_time = 1 << Vloop_ck;
        pMoji->Mess_wait = 1 << Vloop_ck;
        pMess_end = pMoji->Mess_top;
        pMoji->Mcol_init = 0;
        pMoji->Mcol_next = 0;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Stop_flg |= pMoji->Stop_data;
        // fall through
    case 1:
        pMoji->Mess_time--;
        Loop_ctr = 1;
        if (pMoji->Mess_type && (G.Key & (KEY_CONFIRM | KEY_CANCEL)))
        {
            pMoji->Mess_time -= 3;
            if (pMoji->Mess_time > 0)
            {
                break;
            }
            switch (pMoji->Mess_wait)
            {
            case 0:
            case 1:
                Loop_ctr = 4;
                break;
            case 2:
                Loop_ctr = 2;
                break;
            case 3:
                Loop_ctr = 2;
                break;
            default:
                Loop_ctr = 1;
                break;
            }
        }
        if (pMoji->Mess_time > 0)
        {
            break;
        }

        do
        {
            for (; *pMess_end == 0 || *pMess_end >= 0xEE;)
            {
                switch (*pMess_end)
                {
                case 0xFE:
                    pMess_end++;
                    if (*pMess_end)
                    {
                        goto mess_finish_timed;
                    }
                    pMoji->Mess_r_no0 = 5;
                    goto mess_render;
                case 0xFD:
                    pMess_end++;
                    if (*pMess_end)
                    {
                        pMoji->Mess_r_no0 = 3;
                        pMoji->Mess_time = *pMess_end << Vloop_ck;
                    }
                    else
                    {
                        pMoji->Mess_r_no0 = 2;
                    }
                    pMess_end++;
                    goto mess_render;
                case 0xFB:
                    pMoji->Mess_r_no0 = 4;
                    pMoji->Timer = 8 << Vloop_ck;
                    goto mess_render;
                case 0xFA:
                    pMess_end++;
                    if (*pMess_end == 0)
                    {
                        pMess_end++;
                        while (*pMess_end != 0xFA)
                        {
                            switch (*pMess_end)
                            {
                            case 0xEE:
                            case 0xEF:
                            case 0xF0:
                            case 0xF8:
                            case 0xF9:
                                pMess_end++;
                            }
                            pMess_end++;
                        }
                        pMess_end++;
                    }
                    if (*pMess_end < 2)
                    {
                        pMoji->Mess_wait = 1 << Vloop_ck;
                    }
                    else
                    {
                        pMoji->Mess_wait = (*pMess_end >> 1) << Vloop_ck;
                    }
                case 0xF5:
                case 0xFC:
                case 0:
                    pMess_end++;
                    break;
                case 0xF9:
                    pMess_end++;
                    pMoji->Mcol_next = *pMess_end;
                    pMess_end++;
                    break;
                case 0xF8:
                    pMoji->Mess_svp = pMess_end;
                    Item_id = pMess_end[1];
                    if (Item_id == ITEM_00)
                    {
                        Item_id = pMoji->Mess_item;
                    }
                    pMess_end = name_ptr_set(Item_id);
                    break;
                case 0xF7:
                    pMess_end = pMoji->Mess_svp + 2;
                    break;
                case 0xEE:
                case 0xEF:
                case 0xF0:
                    pMess_end++;
                    goto mess_end_inc;
                }
            }
mess_end_inc:
            if (*pMess_end)
            {
                pMoji->Mess_flg |= MESS_TEXT_STARTED;
            }
            pMess_end++;
            if (pMessageFlag(MESS_TEXT_STARTED))
            {
                Loop_ctr--;
            }
        } while (Loop_ctr);

        pMoji->Mess_time = pMoji->Mess_wait;
        break;
    case 2:
        if (KeyPress(KEY_CONFIRM))
        {
            G.Key = KEY_ALL;
            do
            {
                pMoji->Mess_r_no0 = 1;
            } while (0);

            resume_time = 1 << Vloop_ck;
            resume_color = pMoji->Mcol_next;
            pMoji->Mess_top = pMess_end;
            goto mess_resume_store;
        }
        else
        {
            pMoji->Mess_time--;
            if (pMoji->Mess_time & (0x18 << Vloop_ck))
            {
                if (pMoji->Mess_attr & MESS_SRC_SUB)
                {
                    ((PRINT14_VA)Print14)(MOJI_MARKER_SUB_X, pMoji->Pos_y_def + 0x2A, PRINT_GREY, MOJI_PRI_MESSAGE, MojiMarkerStr, 0);
                }
                else
                {
                    ((PRINT14_VA)Print14)(MOJI_MARKER_X, pMoji->Pos_y_def + 0x1C, PRINT_GREY, MOJI_PRI_MESSAGE, MojiMarkerStr, 0);
                }
            }
        }
        break;
    case 3:
        pMoji->Mess_time--;
        if (pMoji->Mess_time == 0)
        {
            do
            {
                pMoji->Mess_r_no0 = 1;
            } while (0);

            resume_time = pMoji->Mess_wait;
            resume_color = pMoji->Mcol_next;
            do
            {
                pMoji->Mess_top = pMess_end;
            } while (0);
            resume_time <<= Vloop_ck;
mess_resume_store:
            pMoji->Mess_time = resume_time;
            pMoji->Mcol_init = resume_color;
        }
        break;
    case 4:
        D0 = pMess_end[1];
        if (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) == SYS_WESTERN_VER)
        {
#ifdef LOCALE_TEX_PAL
            Branch_disp(pMoji, &Branch_u_tbl[D0 & BRANCH_NO_MASK], D0, 0);
#else
            Branch_disp(pMoji, &Branch_u_tbl[D0 & BRANCH_NO_MASK], D0, 1);
#endif
        }
        else
        {
            Branch_disp(pMoji, &Branch_tbl[D0 & BRANCH_NO_MASK], D0, 0);
        }
        break;
    case 5:
        if (KeyPress(KEY_CONFIRM | KEY_CANCEL))
        {
            G.Key = KEY_ALL;
            pMoji->Mess_flg &= ~MESS_ON;
            G.Stop_flg = pMoji->Stop_keep;
            return;
        }
        break;
    case 6:
        pMoji->Mess_time--;
        if (pMoji->Mess_time == 0)
        {
            pMoji->Mess_flg &= ~MESS_ON;
            G.Stop_flg = pMoji->Stop_keep;
            return;
        }
        break;
mess_finish_timed:
        pMoji->Mess_r_no0 = 6;
        pMoji->Mess_time = *pMess_end << Vloop_ck;
    }
mess_render:
    pMoji->Mess_end = pMess_end;
    mess_trans(pMoji);
    return;
}

// branch_ofs index of option i
#ifdef LOCALE_TEX_PAL
#define BRANCH_STR(idx, i, mode)    ((idx) + (i) + (mode))
#else
#define BRANCH_STR(idx, i, mode)    ((idx) + (i) * 2 + (mode))
#endif

// selection cursor string of Branch_disp; defined after Mess_disp to follow its switch table in rodata
const UCHAR MojiSelStr[4] =
{
    38, // 0 //
    0,  // 1 //
    0,  // 2 //
    0,  // 3 //
};

VOID Branch_disp(MOJIDISP* pMoji, BRANCH_TBL* pBtbl, ULONG Flg, ULONG Mode)
{
    register ULONG D0;     // Mess_time after the decrement; its low bits blink the cursor
    register ULONG i;      // option index
    auto ULONG M_ofs;      // x of the first option without BRANCH_AT_TEXT_END
    register ULONG Num;    // number of options
    register ULONG Skip;   // x distance between options
    auto ULONG Pos_x;      // x of the first option with BRANCH_AT_TEXT_END (Mess_pos_x)
    auto ULONG Pos_y;      // y of the options with BRANCH_AT_TEXT_END (Mess_pos_y)
    register ULONG Sel_no; // highlighted option, kept in Mess_flg under MESS_CHOICE
    ULONG Se_no;           // sound effect played on confirm
    ULONG Str_idx;         // base index into branch_ofs (Str_no * 2)

    Num = pBtbl->Select_num;
    Skip = pBtbl->Skip_size;
    M_ofs = pBtbl->Mess_ofs;
    Pos_x = pMoji->Mess_pos_x;
    Sel_no = pMessageFlag(MESS_CHOICE);
    Pos_y = pMoji->Mess_pos_y;
    if (pMoji->Timer != 0)
    {
        pMoji->Timer--;
    }
    if (KeyPress(KEY_CONFIRM))
    {
        if (pMoji->Timer == 0)
        {
            G.Key = KEY_ALL;
            pMoji->Mess_flg &= ~MESS_ON;
            G.Stop_flg = pMoji->Stop_keep;
            if (((pMoji->Mess_attr & MESS_ATTR_SEL_SE) == 0) && ((Flg & (BRANCH_SE | BRANCH_SE_NOT_FIRST)) == 0))
            {
                return;
            }
            if (pMessageFlag(MESS_CHOICE))
            {
                Se_no = SE_STAD(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D);
                if (pMessageFlag(MESS_CHOICE) != 1)
                {
                    Se_no = SE_STAD(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D);
                }
            }
            else
            {
                Se_no = SE_STAD(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D);
                if ((Flg & BRANCH_SE_NOT_FIRST) != 0)
                {
                    return;
                }
            }
            Snd_se_stad(Se_no, NULL);
            return;
        }
    }
    else
    {
        if (KeyPress(KEY_NEXT))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            if (Num - 1 == Sel_no)
            {
                Sel_no = 0;
            }
            else
            {
                Sel_no++;
            }
            pMoji->Mess_time = 0;
        }
        if (KeyPress(KEY_PREV))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            if (Sel_no == 0)
            {
                Sel_no = Num - 1;
            }
            else
            {
                Sel_no--;
            }
            pMoji->Mess_time = 0;
        }
    }
    D0 = pMoji->Mess_time = pMoji->Mess_time - 1;
    if (((Main.Vloop == 0) && ((D0 & 0x30) != 0)) || ((Main.Vloop != 0) && ((D0 & 0x18) != 0)))
    {
        if ((Flg & BRANCH_AT_TEXT_END) != 0)
        {
            ((PRINT14_VA)Print14)(Pos_x - MOJI_CELL_W + Skip * Sel_no, Pos_y, PRINT_GREY, MOJI_PRI_FRONT, MojiSelStr, 0);
        }
        else
        {
            ((PRINT14_VA)Print14)(M_ofs - MOJI_CELL_W + Skip * Sel_no, pMoji->Pos_y_def + 16, PRINT_GREY, MOJI_PRI_FRONT, MojiSelStr, 0);
        }
    }
#ifdef LOCALE_TEX_PAL
    Str_idx = pBtbl->Str_no;
#else
    Str_idx = pBtbl->Str_no << 1;
#endif
    if ((Flg & BRANCH_AT_TEXT_END) != 0)
    {
        for (i = 0; i < Num; i++)
        {
            Mess_print(Pos_x + Skip * i, Pos_y, BranchMessage(BRANCH_STR(Str_idx, i, Mode)), Mode * MOJI_PROPORTIONAL | MOJI_PRI_MESSAGE);
        }
    }
    else
    {
        for (i = 0; i < Num; i++)
        {
            Mess_print(M_ofs + Skip * i, pMoji->Pos_y_def + 16, BranchMessage(BRANCH_STR(Str_idx, i, Mode)), Mode * MOJI_PROPORTIONAL | MOJI_PRI_MESSAGE);
        }
    }
    pMoji->Mess_flg = (pMoji->Mess_flg & (0xFF & ~MESS_CHOICE)) | (UCHAR)Sel_no;
    return;
}

UCHAR* name_ptr_set(UCHAR Item_id)
{
    USHORT Ofs;   // offset of the name within namelist_data
    UINT item_at; // Item_attribute: if nonzero, the Item_c_flg bit that selects name ITEM_NAME_ALT_TOP + item_at

    item_at = (UINT)Item(Item_id).Item_attribute;
    if (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) == SYS_WESTERN_VER)
    {
        if (item_at != 0 && Flg_ck(G.SaveData.Item_c_flg, item_at) != 0)
        {
            return NamelistMessage(item_at + ITEM_NAME_ALT_TOP);
        }
        return NamelistMessage(Item_id);
    }
    if (item_at != 0 && Flg_ck(G.SaveData.Item_c_flg, item_at) != 0)
    {
        Ofs = namelist_ofs[item_at + ITEM_NAME_ALT_TOP];
    }
    else
    {
        Ofs = namelist_ofs[Item_id];
    }
    return namelist_data + Ofs;
}

VOID mess_trans(MOJIDISP* pMoji)
{
    register UCHAR* pMp;        // read cursor into the text
    register UCHAR* pMp_keep;   // position saved at an 0xF8 name, restored by 0xF7
    register ULONG D0;          // scratch: item id, then glyph code (doubled to index Prop_tbl)
    register ULONG D1;          // glyph code before the current one
    register ULONG Size;        // advance of the current glyph
    register ULONG Attr;        // Mess_attr & MOJI_PROPORTIONAL
    register ULONG Clt;         // CLUT word of the sprites (colour set by 0xF9 codes)
    register ULONG Prio;        // draw mode slot of the priority
    register ULONG Pos_xy;      // x | (y << 16) of the next glyph
    register ULONG* pOt;        // draw mode primitive the sprites are linked after
    register SPRT* pP;          // next free sprite
    register SPRT* pP_limit;    // end of the sprite buffer
    register DR_MODE* pDr_mode; // draw mode pair of the priority

    pP = Moji.pSprt_keep;
    pP_limit = Moji.Prim_sprt[G.Cbuf_id] + 256;
    Clt = 0x7810;
    pMoji->Mess_pos_y = pMoji->Pos_y_def;
    Pos_xy = pMoji->Pos_x_def | (pMoji->Mess_pos_y << 16);
    if (pMoji->Mess_attr & MOJI_PRI_FIELD)
    {
        Prio = (pMoji->Mess_attr & MOJI_PRI_MASK) << 1;
    }
    else
    {
        Prio = 6;
    }
    pDr_mode = &pMoji->Moji_mode[G.Cbuf_id][Prio];
    Attr = pMoji->Mess_attr & MOJI_PROPORTIONAL;
    pMp = pMoji->Mess_top;
    while (pMp != pMoji->Mess_end)
    {
        Size = MOJI_CELL_W;
        if (*pMp)
        {
            switch (*pMp)
            {
            case 0xFD:
                pMoji->Mess_pos_y = pMoji->Pos_y_def;
            case 0xFA:
                pMp++;
            case 0xFE:
                pMp++;
                pMoji->Mess_pos_y = pMoji->Pos_y_def;
                continue;
            case 0xF9:
                pMp++;
                Clt = (*pMp << 7) | 0x7810;
                pMp++;
                continue;
            case 0xFC:
                pMp++;
                pMoji->Mess_pos_y += 16;
                Pos_xy = pMoji->Pos_x_def | (pMoji->Mess_pos_y << 16);
                continue;
            case 0xEE:
                pMp++;
                do
                {
                    pP->v0 = (*pMp / 18) * 14 - 0x2E;
                } while (0);
                pOt = (ULONG*)pDr_mode;
                goto moji_touroku;
            case 0xEF:
                pMp++;
                pOt = (ULONG*)(pDr_mode + 1);
                pP->v0 = (*pMp / 18) * 14;
                goto moji_touroku;
            case 0xF0:
                pMp++;
                pOt = (ULONG*)(pDr_mode + 1);
                pP->v0 = (*pMp / 18) * 14 - 0x3C;
                goto moji_touroku;
            case 0xF8:
                pMp_keep = pMp;
                if (pMp[1])
                {
                    D0 = pMp[1];
                }
                else
                {
                    D0 = pMoji->Mess_item;
                }
                pMp = name_ptr_set(D0);
                continue;
            case 0xF7:
                pMp = pMp_keep + 2;
                continue;
            case 0xF5:
                break;
            default:
                do
                {
                    pP->v0 = (*pMp / 18) * 14 + 0x1C;
                } while (0);
                pOt = (ULONG*)pDr_mode;
// glyph tail shared by default and the 0xEE/0xEF/0xF0 cases: proportional trim, then the sprite
moji_touroku:
                if (Attr)
                {
                    D0 = *pMp;
                    if (D0 < 0x57)
                    {
                        D1 = pMp[-1];
                        if (D1 != 0xEE && D1 != 0xEF && D1 != 0xF0)
                        {
                            D0 <<= 1;
                            Pos_xy -= (SCHAR)Prop_tbl[D0];
                            Size = (SCHAR)Prop_tbl[D0 + 1] + (SCHAR)Prop_tbl[D0];
                        }
                    }
                }
                *(ULONG*)&pP->x0 = Pos_xy;
                *(ULONG*)&pP->r0 = 0x64808080;
                pP->u0 = (*pMp % 18) * MOJI_CELL_W;
                pP->clut = Clt;
                *(ULONG*)&pP->w = MOJI_CELL_WH;
                AddPrim(pOt, pP);
                pP++;
                if (pP == pP_limit)
                {
                    goto message_exit;
                }
            }
        }
        else if (Attr)
        {
            Pos_xy -= (SCHAR)Prop_tbl[0];
            Size = (SCHAR)Prop_tbl[1] + (SCHAR)Prop_tbl[0];
        }
        pMp++;
        Size = -(-(Size + 256UL) + 256UL); // leaves Size unchanged; form kept for code generation
        Pos_xy += Size;
    }
message_exit:
    Moji.pSprt_keep = pP;
    pMoji->Mess_pos_x = Pos_xy;
}

VOID Name_disp(LONG Pos_x, LONG Pos_y, ULONG Attr, ULONG Item_id)
{
    register UCHAR* pName;       // read cursor into the name
    register DR_MODE* pOt;       // draw mode primitive the sprite is linked after
    register DR_MODE* pOt_keep0; // draw mode of the base glyph page
    register DR_MODE* pOt_keep1; // draw mode of the second glyph page
    register ULONG Clt;          // CLUT word of the sprites
    register ULONG Prio;         // draw mode slot of the priority
    register ULONG D0;           // glyph code doubled to index Prop_tbl
    register ULONG Adv;          // advance of the current glyph
    register SPRT* pP;           // next free sprite
    register SPRT* pP_limit;     // end of the sprite buffer
    ULONG y_high;                // Pos_y << 16, the y half of the packed x0|y0

    pP = Moji.pSprt_keep;
    pP_limit = Moji.Prim_sprt[G.Cbuf_id] + 256;

    Prio = (Attr & MOJI_PRI_MASK) << 1;
    if (!Prio)
    {
        Prio = 6;
    }

    pOt_keep0 = Moji.Moji_mode[G.Cbuf_id] + Prio;

    Clt = ((Attr & MOJI_COL(3)) << 3) | 0x7810;

    pName = name_ptr_set((UCHAR)Item_id);

#ifdef LOCALE_TEX_PAL
    Attr = 0;
#else
    Attr &= MOJI_PROPORTIONAL;
#endif
    pOt_keep1 = pOt_keep0 + 1;
    while (*pName != 0xF7)
    {
        Adv = MOJI_CELL_W;
        switch (*pName)
        {
        case 0:
            if (Attr)
            {
                Pos_x -= (SCHAR)Prop_tbl[0];
                Adv = (SCHAR)Prop_tbl[1] + (SCHAR)Prop_tbl[0];
            }
            goto p_inc;
        case 0xEE:
            pName++;
            pOt = pOt_keep0;
            pP->v0 = (*pName / 18) * 14 - 0x2E;
            break;
        case 0xEF:
            pName++;
            pOt = pOt_keep1;
            pP->v0 = (*pName / 18) * 14;
            break;
        case 0xF0:
            pName++;
            pOt = pOt_keep1;
            pP->v0 = (*pName / 18) * 14 - 0x3C;
            break;
        default:
            pOt = pOt_keep0;
            pP->v0 = (*pName / 18) * 14 + 0x1C;
            if (Attr)
            {
                D0 = *pName;
                if (D0 < 0x57)
                {
                    D0 <<= 1;
                    Pos_x -= (SCHAR)Prop_tbl[D0];
                    Adv = (SCHAR)Prop_tbl[D0 + 1] + (SCHAR)Prop_tbl[D0];
                }
            }
            break;
        }
        y_high = Pos_y << 16;
        do
        {
        } while (0);
        // sprite stored as words: rgb+code, x0|y0, w|h
        *(ULONG*)&pP->r0 = 0x64808080;
        *(ULONG*)&pP->x0 = (Pos_x & 0xFFFF) | y_high;
        *(ULONG*)&pP->w = MOJI_CELL_WH;
        pP->u0 = (*pName % 18) * MOJI_CELL_W;
        pP->clut = Clt;
        AddPrim(pOt, pP);
        pP++;
        if (pP == pP_limit)
        {
            goto name_disp_exit;
        }
p_inc:
        pName++;
        Pos_x += Adv;
    }
name_disp_exit:
    Moji.pSprt_keep = pP;
}

VOID Mess_print(ULONG Pos_x, ULONG Pos_y, UCHAR* pMess, ULONG Attr)
{
    register ULONG* pOt;       // draw mode primitive the sprite is linked after
    register ULONG* pOt_keep0; // draw mode of the base glyph page
    register ULONG* pOt_keep1; // draw mode of the second glyph page (3 words on)
    register ULONG D0;         // glyph code doubled to index Prop_tbl
    register ULONG Size;       // advance of the current glyph
    register ULONG Clt;        // CLUT word of the sprites
    register ULONG column;     // draw mode slot (priority * 2)
    register SPRT* pP;         // next free sprite
    register SPRT* pP_limit;   // end of the sprite buffer

    pP = Moji.pSprt_keep;
    pP_limit = Moji.Prim_sprt[G.Cbuf_id] + 256;

    column = (Attr & MOJI_PRI_MASK) << 1;

    pOt_keep0 = (ULONG*)&Moji.Moji_mode[G.Cbuf_id][column];
    pOt_keep1 = pOt_keep0 + 3;

    Clt = ((Attr & MOJI_COL_MASK) << 3) | 0x7810;

#ifdef LOCALE_TEX_PAL
    Attr = 0;
#else
    Attr &= MOJI_PROPORTIONAL;
#endif

    while (*pMess != 0xFE)
    {
        Size = MOJI_CELL_W;
        if (*pMess)
        {
            switch (*pMess)
            {
            case 0xF7:
            case 0xFE:
                return;

            case 0xF5:
                goto moji_next;
            case 0xF6:
                Pos_x += MOJI_CELL_W / 2;
                goto moji_next;

            case 0xEE:
                pMess++;
                pOt = pOt_keep0;
                pP->v0 = (*pMess / 18) * 14 - 0x2E;
                break;

            case 0xEF:
                pMess++;
                pOt = pOt_keep1;
                pP->v0 = (*pMess / 18) * 14;
                break;

            case 0xF0:
                pMess++;
                pOt = pOt_keep1;
                pP->v0 = (*pMess / 18) * 14 - 0x3C;
                break;

            default:
                pOt = pOt_keep0;
                pP->v0 = (*pMess / 18) * 14 + 0x1C;
                if (Attr)
                {
                    D0 = *pMess;
                    if (D0 < 0x57)
                    {
                        D0 <<= 1;
                        Pos_x -= (SCHAR)Prop_tbl[D0];
                        Size = (SCHAR)Prop_tbl[D0 + 1] + (SCHAR)Prop_tbl[D0];
                    }
                }
            }

            *(ULONG*)&pP->r0 = 0x64808080;
            *(ULONG*)&pP->w = MOJI_CELL_WH;
            *(ULONG*)&pP->x0 = Pos_x | (Pos_y << 16);
            pP->u0 = (*pMess % 18) * MOJI_CELL_W;
            pP->clut = Clt;

            addPrim(pOt, pP);
            pP++;
            if (pP == pP_limit)
            {
                goto name_disp_exit;
            }
        }
        else
        {
            if (Attr)
            {
                Pos_x -= (SCHAR)Prop_tbl[0];
                Size = (SCHAR)Prop_tbl[1] + (SCHAR)Prop_tbl[0];
            }
        }
        Pos_x += Size;

moji_next:
        pMess++;
    }

name_disp_exit:
    Moji.pSprt_keep = pP;
}

VOID moji_trans_main(MOJIDISP* pMoji)
{
    register LONG Pos;      // x + (y << 16); x is signed, so a negative x lowers the y half by 1
    register UCHAR* pBuff0; // read cursor into Moji_buff
    register UCHAR* pBuff1; // end of the queued packets

    if (pMoji->pBuff_ptr != pMoji->Moji_buff)
    {
        pBuff0 = pMoji->Moji_buff;
        pBuff1 = pMoji->pBuff_ptr;
        do
        {
            Pos = *(SHORT*)pBuff0;
            pBuff0 += sizeof(SHORT);
            Pos += *(SHORT*)pBuff0 << 16;
            pBuff0 += sizeof(SHORT);
            if ((*(USHORT*)pBuff0 & MOJI_FONT14) != 0)
            {
                pBuff0 = moji_trans_14(pBuff0, Pos, pMoji);
            }
            else
            {
                pBuff0 = moji_trans_8(pBuff0, Pos, pMoji);
            }
        } while (pBuff0 < pBuff1);
    }
    return;
}

UCHAR* moji_trans_8(UCHAR* pBuff0, ULONG Pos, MOJIDISP* pMoji)
{
    register LONG i;           // priority, then the glyph index in the font page
    register ULONG column;     // draw mode slot (priority * 2)
    register ULONG* pOld_prim; // last primitive linked; its tag gets the next sprite's address
    register ULONG Moji_back;  // attribute bit 8: semi-transparency
    register ULONG Clt;        // CLUT word in the high half of the u0/v0/clut word
    register ULONG Keep_tag;   // original tag of the draw mode primitive, ends the sprite chain
    register ULONG D0;         // packet attribute word
    register ULONG bias;       // CLUT row base: 0x1E0 plus the semi-transparency flag
    register ULONG color;      // attribute bits 4-7, scaled for the CLUT
    register SPRT_8* pP;       // next free sprite
    register SPRT_8* pP_limit; // end of the sprite buffer

    pP = Moji.pSprt_8_keep;
    pP_limit = Moji.Prim_sprt_8[G.Cbuf_id] + 384;

    if (pP == pP_limit)
    {
        return pMoji->pBuff_ptr;
    }

    D0 = *(USHORT*)pBuff0;
    i = D0 & MOJI_PRI_MASK;

    column = i << 1;

    Moji_back = D0 >> 8;
    Moji_back &= 1;
    color = (D0 & MOJI_COL_MASK) >> 3;
    bias = Moji_back + 0x1E0;
    Clt = (((color + bias) << 6) | 0x10) << 16;

    pBuff0 += 2;

    pOld_prim = (ULONG*)&pMoji->Moji_mode[G.Cbuf_id][column];
    Keep_tag = *pOld_prim;
    do
    {
        if (*pBuff0 != ' ')
        {
            // sprite stored as words: rgb+code (bit 25 = semi-transparency), x0|y0, u0|v0|clut
            *(ULONG*)&pP->r0 = (Moji_back << 25) | 0x74808080;
            *(ULONG*)&pP->x0 = Pos;
            i = *pBuff0 - ' ';
            *(ULONG*)&pP->u0 = ((i & 0x1F) << 3) + ((i & 0xE0) << 6) + Clt;

            *pOld_prim = (*pOld_prim & 0xFF000000UL) | ((ULONG)pP & 0xFFFFFFUL);

            pOld_prim = (ULONG*)pP;

            pP++;
            if (pP == pP_limit)
            {
                break;
            }
        }

        pBuff0++;
        Pos += 8;
        if (!*pBuff0)
        {
            break;
        }
    } while (1);
    *pOld_prim = (*pOld_prim & 0xFF000000UL) | (Keep_tag & 0xFFFFFFUL);

    Moji.pSprt_8_keep = pP;

    return (UCHAR*)(((ULONG)pBuff0 + 2) >> 1 << 1);
}

UCHAR* moji_trans_14(UCHAR* pBuff0, ULONG Pos, MOJIDISP* pMoji)
{
    register LONG i;           // priority from the packet attribute
    register LONG D0;          // draw mode slot (priority * 2)
    register LONG Size;        // advance of the current glyph
    register ULONG* pOld_prim; // last primitive linked; its tag gets the next sprite's address
    LONG glyph_offset;         // character code minus 0x24, the glyph number for Prop_tbl
    LONG prop_index;           // Prop_tbl index of the glyph's {left trim, width} pair
    ULONG sprite_code;         // rgb and code word of the sprite
    register ULONG Moji_back;  // attribute bit 8: semi-transparency, later shifted to bit 25
    register ULONG Clt;        // CLUT word in the high half of the u0/v0/clut word
    register ULONG Keep_tag;   // original tag of the draw mode primitive, ends the sprite chain
    register ULONG Prop;       // attribute MOJI_PROPORTIONAL
    register ULONG D1;         // packet attribute word
    register SPRT* pP;         // next free sprite
    register SPRT* pP_limit;   // end of the sprite buffer

    pP = Moji.pSprt_keep;
    pP_limit = Moji.Prim_sprt[G.Cbuf_id] + 256;

    if (pP == pP_limit)
    {
        return pMoji->pBuff_ptr;
    }

    D1 = *(USHORT*)pBuff0;
    i = D1 & MOJI_PRI_MASK;

    D0 = i << 1;

    Moji_back = (D1 >> 8) & 1;

#ifdef LOCALE_TEX_PAL
    Prop = 0;
#else
    Prop = D1 & MOJI_PROPORTIONAL;
#endif

    Clt = ((((D1 & MOJI_COL_MASK) >> 3) + (USHORT)(Moji_back + 0x1E0)) << 6 | 0x10) << 16;

    pBuff0 += 2;

    pOld_prim = (ULONG*)&pMoji->Moji_mode[G.Cbuf_id][D0];
    Keep_tag = *pOld_prim;
    Moji_back <<= 25;
    sprite_code = Moji_back | 0x64808080;
    do
    {
        Size = MOJI_CELL_W;
        if (*pBuff0 != ' ')
        {
            if (Prop)
            {
                glyph_offset = *pBuff0 - 0x24;
                if ((ULONG)glyph_offset < 0x57)
                {
                    prop_index = glyph_offset << 1;
                    prop_index |= prop_index & 3; // leaves prop_index unchanged
                    Pos -= (SCHAR)Prop_tbl[prop_index];
                    Size = (SCHAR)Prop_tbl[prop_index + 1] + (SCHAR)Prop_tbl[prop_index];
                }
            }

            *(ULONG*)&pP->r0 = sprite_code;

            *(ULONG*)&pP->x0 = Pos;
            *(ULONG*)&pP->u0 = (*pBuff0 % 18) * MOJI_CELL_W + (((*pBuff0 / 18) * 14) << 8) + Clt;

            *(ULONG*)&pP->w = MOJI_CELL_WH;

            *pOld_prim = (*pOld_prim & 0xFF000000UL) | ((ULONG)pP & 0xFFFFFFUL);

            pOld_prim = (ULONG*)pP;

            pP++;
            if (pP == pP_limit)
            {
                break;
            }
            pBuff0++;
        }
        else
        {
            if (Prop)
            {
                Pos -= (SCHAR)Prop_tbl[0];
                Size = (SCHAR)Prop_tbl[1] + (SCHAR)Prop_tbl[0];
            }

            pBuff0++;
        }
        Pos += Size;
    } while (*pBuff0);

    *pOld_prim = (*pOld_prim & 0xFF000000UL) | (Keep_tag & 0xFFFFFFUL);

    Moji.pSprt_keep = pP;

    return (UCHAR*)(((ULONG)pBuff0 + 2) >> 1 << 1);
}

VOID Moji_buff_init(VOID)
{
    INT i;         // words left to clear (0xC0 = 0x300 bytes)
    ULONG* pBuff1; // clear cursor

    pBuff1 = (ULONG*)Moji.Moji_buff;
    i = 0xC0;
    do
    {
        *pBuff1 = 0;
        i--;
        pBuff1++;
    } while (i != 0);
    Moji.pBuff_ptr = Moji.Moji_buff;
    return;
}

VOID Moji_init(VOID)
{
    USHORT tpage;      // texture page of the draw mode being set
    INT i;             // draw mode pairs left
    INT j;             // 14-dot sprites left
    INT k;             // 8-dot sprites left
    DR_MODE* pDr_mode; // draw mode being set
    SPRT* pSpr;        // 14-dot sprite being set
    SPRT_8* pSpr8;     // 8-dot sprite being set

    pDr_mode = Moji.Moji_mode[0];
    i = 0x10;
    do
    {
        tpage = GetTPage(0, 0, 0x300, 0x100);
        SetDrawMode(pDr_mode, 0, 0, tpage, NULL);
        tpage = GetTPage(0, 0, 0x340, 0x100);
        SetDrawMode(pDr_mode + 1, 0, 0, tpage, NULL);
        pDr_mode += 2;
        i--;
    } while (i != 0);
    pSpr = Moji.Prim_sprt[0];
    pSpr8 = Moji.Prim_sprt_8[0];
    j = 0x200;
    k = 0x300;
    do
    {
        pSpr->tag = 0x4000000;
        *(ULONG*)&pSpr->r0 = 0x64808080;
        pSpr++;
        j--;
    } while (j != 0);
    do
    {
        pSpr8->tag = 0x3000000;
        *(ULONG*)&pSpr8->r0 = 0x74808080;
        pSpr8++;
        k--;
    } while (k != 0);
    Moji_buff_init();
    Moji_mode_init();
    return;
}

VOID Moji_mode_init(VOID)
{
    UINT i;            // draw mode pairs left
    DR_MODE* pDr_mode; // draw mode being linked
    ULONG* pOt;        // ordering table entry the pair goes into

    i = 8;
    pDr_mode = Moji.Moji_mode[G.Cbuf_id];
    pOt = (ULONG*)(G.Ot0 + G.Cbuf_id);
    do
    {
        AddPrim(pOt, pDr_mode);
        AddPrim(pOt, pDr_mode + 1);
        pDr_mode += 2;
        i--;
        pOt = pOt + 1;
    } while (i != 0);
    Moji.pSprt_keep = Moji.Prim_sprt[G.Cbuf_id];
    Moji.pSprt_8_keep = Moji.Prim_sprt_8[G.Cbuf_id];
    return;
}
