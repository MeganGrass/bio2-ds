/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PC_SYS.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "PC_SYS.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "PAD.H"
#include "PC_EVENT.H"
#include "SND.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "DEF\PAD_DEF.H"

// "]" (console new line), printed by Keyboard_Input
const UCHAR PcStr[8] =
{
    93,    // 0 //
    0,     // 1 //
    0,     // 2 //
    0,     // 3 //
    0,     // 4 //
    0,     // 5 //
    0,     // 6 //
    0      // 7 //
};

#include "DEF\SPR_PC.H"

COM_WORK* pCom_work;    // console and keyboard work buffer

VOID Windows(VOID)
{
    Task_suspend(0);
    Fade_off(0);
    do
    {
        switch (G.Window_no & 3)
        {
        case 0:
            Computer200();
            break;
        case 1:
            Computer613();
            break;
        default:
            goto window_end;
        }
        Task_sleep(1);
    } while (1);
window_end:
    Task_signal(0);
    Task_exit();
}

ULONG Keyboard_Input(ULONG Length, ULONG Flg)
{
    COM_WORK* pCom;    // local alias for the console/keyboard work buffer
    ULONG Mend;    // Cprint end flag, set to 1 once the confirm message has been printed
    UCHAR Code;    // key code of the key pressed this frame (1 = cancel, 0x1C = confirm, 0x1D = backspace)
    ULONG Ch;    // glyph or '*' placeholder echoed to the console
    UINT i;    // loop counter

    pCom = pCom_work;
    Mend = 0;
    if (Keyboard() != 0)
    {
        Code = pCom->Moji_code;
        pCom->Key_input_flg = 1;

        if (Code == 1)
        {
            pCom->nMoji = 0;
            goto Confirm;
        }
        if (Length == 0)
        {
            switch (Flg)
            {
            case 0:
                pCom->In_buf[pCom->nMoji] = Code;
                if (pCom->Moji_code == 0x1A)
                {
                    pCom->nMoji = 1;
                    Console_put('Y');
                }
                else if (pCom->Moji_code == 0x0F)
                {
                    pCom->nMoji = 1;
                    Console_put('N');
                }
                else
                {
                    return 0;
                }
                goto Confirm;
            case 1:
                pCom->In_buf[pCom->nMoji] = Code;
                if (pCom->Moji_code == 2)
                {
                    pCom->nMoji = 1;
                    Console_put('A');
                }
                else if (pCom->Moji_code == 3)
                {
                    pCom->nMoji = 1;
                    Console_put('B');
                }
                else if (pCom->Moji_code == 4)
                {
                    pCom->nMoji = 1;
                    Console_put('C');
                }
                else if (pCom->Moji_code == 5)
                {
                    pCom->nMoji = 1;
                    Console_put('D');
                }
                else
                {
                    return 0;
                }
                goto Confirm;
            case 2:
                pCom->nMoji = 1;
                goto Confirm;
            default:
                return 0;
            }
        }

        switch (Code)
        {
        case 0x1C:
        Confirm:
            Cprint(0, PcStr, &Mend);

            // convert every buffered key code to its character; In_buf[nMoji] becomes the terminator
            for (i = 0; i < pCom->nMoji; i++)
            {
                pCom->In_buf[i] = (UCHAR)Get_moji_code(pCom->In_buf[i]);
            }
            pCom->In_buf[i] = 0;
            pCom->nMoji = 0;
            return 1;

        case 0x1D:
            if (pCom->nMoji != 0)
            {
                pCom->Cx--;
                pCom->nMoji--;
                Console_put(' ');
                return 0;
            }
            break;

        default:
            if (pCom->nMoji < Length)
            {
                Ch = '*';
                if (Flg == 0)
                {
                    Ch = (UCHAR)Get_moji_code(pCom->Moji_code);
                }
                Console_put(Ch);
                pCom->In_buf[pCom->nMoji] = pCom->Moji_code;
                pCom->Cx++;
                pCom->nMoji++;
            }
            break;
        }
    }
    return 0;
}

VOID Keyboard_set(ULONG Be_flg, ULONG W, ULONG H, ULONG Col)
{
    COM_WORK* pCom;    // local alias for the console/keyboard work buffer
    USHORT Init_y;    // base Y of the keyboard sprite from the init table, read before the W/H stores

    pCom = pCom_work;
    pCom->Sp_work[0].Be_flg = (UCHAR)Be_flg;
    pCom->Sp_work[0].Col = (UCHAR)Col;
    pCom->Sp_work[0].Pos_x = (USHORT)(Init_work_tbl[0].Pos_x + 0x30);
    // Init_work_tbl[0].Pos_y is read before the W and H stores; those stores write pCom_work only
    Init_y = Init_work_tbl[0].Pos_y;
    pCom->Sp_work[0].W = (USHORT)W;
    pCom->Sp_work[0].H = (USHORT)H;
    pCom->Sp_work[1].Be_flg = (UCHAR)Be_flg;
    pCom->Kx = 1;
    pCom->Ky = 0;
    pCom->Key_input_flg = 0;
    pCom->Sp_work[0].Pos_y = (USHORT)(Init_y + 0x8E);
}

ULONG Keyboard(VOID)
{
    register COM_WORK* pCom;    // local alias for the console/keyboard work buffer
    UCHAR Code;    // linear key index (Kx + Ky * 10) of the confirmed key
    register INT Moved;    // set when the cursor moved this frame, triggers the move sound

    pCom = pCom_work;
    Moved = 0;
    Pad_rep_set(PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, PAD_REP_TIME(10, 2));

    if ((G.System_flg & SYS_PAD_REPEAT) != 0)
    {
        if ((G.Padd1 & PAD_UP) != 0)
        {
            pCom->Ky--;
            Moved = 1;
            if ((pCom->Kx == 9) && (pCom->Ky == 1))
            {
                pCom->Ky = 0;
            }
            if ((SCHAR)pCom->Ky < 0)
            {
                pCom->Ky = 2;
            }
        }
        if ((G.Padd1 & PAD_DOWN) != 0)
        {
            pCom->Ky++;
            Moved = 1;
            if ((SCHAR)pCom->Ky > 2)
            {
                pCom->Ky = 0;
            }
        }
        if ((G.Padd1 & PAD_LEFT) != 0)
        {
            pCom->Kx--;
            Moved = 1;
            if ((SCHAR)pCom->Kx < 0)
            {
                pCom->Kx = 9;
            }
        }
        if ((G.Padd1 & PAD_RIGHT) != 0)
        {
            pCom->Kx++;
            Moved = 1;
            if ((SCHAR)pCom->Kx > 9)
            {
                pCom->Kx = 0;
            }
        }
        if (Moved)
        {
            Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x10, SE_2D), NULL);
        }
    }

    pCom->Kcursor_disp += pCom->Kcursor_add;
    if ((pCom->Kcursor_disp == 0x60) || (pCom->Kcursor_disp == 0x40))
    {
        pCom->Kcursor_add *= -1;
    }

    pCom->Sp_work[1].Col = pCom->Kcursor_disp;
    pCom->Sp_work[1].Pos_x = (USHORT)((SCHAR)pCom->Kx * 0x18 + 0x34);
    pCom->Sp_work[1].Pos_y = (USHORT)((SCHAR)pCom->Ky * 0x18 + 0x9A);
    pCom->Sp_work[1].U = (UCHAR)((SCHAR)pCom->Kx * 0x18 + 4);
    pCom->Sp_work[1].V = (UCHAR)((SCHAR)pCom->Ky * 0x18 + 0x2A - pCom->Key_input_flg);
    pCom->Sp_work[1].W = 0x18;
    pCom->Sp_work[1].H = (USHORT)(0x17 - pCom->Key_input_flg);

    if (((SCHAR)pCom->Kx == 9) && ((SCHAR)pCom->Ky > 0))
    {
        pCom->Sp_work[1].Pos_y = 0xB2;
        pCom->Sp_work[1].V = (UCHAR)(66 - pCom->Key_input_flg);
        pCom->Sp_work[1].H = (USHORT)(0x2F - pCom->Key_input_flg);
    }

    pCom->Key_input_flg = 0;

    if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x09, SE_2D), NULL);
        Code = pCom->Kx + (SCHAR)pCom->Ky * 10;
        pCom->Moji_code = Code;
        if (Code == 9)
        {
            pCom->Moji_code = 0x1E;
        }
        if (pCom->Moji_code < 9)
        {
            pCom->Moji_code++;
        }
        if (pCom->Moji_code == 0x13)
        {
            pCom->Moji_code = 0x1D;
        }
        if (pCom->Moji_code > 0x13)
        {
            pCom->Moji_code--;
        }
        pCom->Cursor_disp = 0x10;
    }
    else
    {
        pCom->Moji_code = 0;
    }

    if ((G.Key_trg & KEY_CANCEL) != 0)
    {
        pCom->Moji_code = 1;
    }

    return pCom->Moji_code;
}

ULONG Wframe_in_out(VOID)
{
    ULONG X;    // frame left edge, also reused for the Wframe_move result
    ULONG Y;    // frame top edge
    ULONG W;    // frame width
    ULONG H;    // frame height
    ULONG Key;    // next Up_key_rtn state, stored before the shared Wframe_move call at Move

    // cases 6, 7 and 8 share one Wframe_move call via the Move label; every
    // path that finishes the frame falls through to the Done tail below.
    switch (G.Up_key_rtn)
    {
    case 1:
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x06, SE_2D), NULL);
        // fall through
    case 5:
        G.Up_wnd_rtn = 0;
        G.Up_key_rtn = 5;
        X = Wframe_move(0x30, 0x8E, 0xF7, 0x57);
        if (X != 0)
        {
            return 1;
        }
        Keyboard_set(1, 0xF7, 0x57, 0x80);
        goto Done;

    case 2:
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x07, SE_2D), NULL);
        // fall through
    case 6:
        Keyboard_set(0, 0, 0, 0x80);
        X = 0x30;
        Y = 0x8E;
        W = 0xF7;
        H = 0x57;
        G.Up_wnd_rtn = 1;
        Key = 6;
        goto Move;

    case 3:
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x06, SE_2D), NULL);
        // fall through
    case 7:
        X = 0x10;
        Y = 0x15;
        W = 0xF0;
        H = 0x78;
        G.Up_wnd_rtn = 0;
        Key = 7;
        goto Move;

    case 4:
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x07, SE_2D), NULL);
        // fall through
    case 8:
        X = 0x10;
        Y = 0x15;
        W = 0xF0;
        H = 0x78;
        G.Up_wnd_rtn = 1;
        Key = 8;
    Move:
        G.Up_key_rtn = Key;
        X = Wframe_move(X, Y, W, H);
        if (X != 0)
        {
            return 1;
        }
        goto Done;

    default:
    Done:
        G.Up_key_rtn = 0;
        return 0;
    }
}

VOID Wframe_set(ULONG X, ULONG Y, ULONG X2, ULONG Y2)
{
    COM_WORK* pCom;    // local alias for the console/keyboard work buffer
    UINT Buf;    // draw buffer index, captured once for filling the line primitives
    INT i;    // loop counter
    LINE_F2* pLine;    // the four line primitives of the frame in the current draw buffer (top, bottom, left, right)

    pCom = pCom_work;
    Buf = G.Cbuf_id;
    pLine = pCom->Line_work[Buf];

    // r0, g0, b0 = 0xFF and code = 0 are stored as one word
    for (i = 0; i < 4; i++)
    {
        *(ULONG*)&pLine[i].r0 = 0x00FFFFFF;
    }

    pLine[0].x0 = (SHORT)X;
    pLine[0].x1 = (SHORT)X2;
    pLine[1].x0 = (SHORT)X;
    pLine[1].x1 = (SHORT)X2;
    pLine[2].x0 = (SHORT)X;
    pLine[2].x1 = (SHORT)X;
    pLine[3].x0 = (SHORT)X2;
    pLine[3].x1 = (SHORT)X2;

    pLine[0].y0 = (SHORT)Y;
    pLine[0].y1 = (SHORT)Y;
    pLine[1].y0 = (SHORT)Y2;
    pLine[1].y1 = (SHORT)Y2;
    pLine[2].y0 = (SHORT)Y;
    pLine[2].y1 = (SHORT)Y2;
    pLine[3].y0 = (SHORT)Y;
    pLine[3].y1 = (SHORT)Y2;

    // G.Cbuf_id is re-read and the prim address rebuilt for each line
    for (i = 3; i >= 0; i--)
    {
        SetLineF2(&pCom->Line_work[G.Cbuf_id][i]);
        AddPrim(G.Ot1[G.Cbuf_id], &pCom->Line_work[G.Cbuf_id][i]);
    }
}

ULONG Wframe_move(ULONG X, ULONG Y, ULONG W, ULONG H)
{
    register COM_WORK* pCom;    // local alias for the console/keyboard work buffer

    pCom = pCom_work;
    switch (G.Up_wnd_rtn)
    {
    case 0:
        if (pCom->Key_timer < 13)
        {
            Wframe_set(X, Y, X + pCom->Key_timer * (W / 12), Y + pCom->Key_timer * (H / 12));
            pCom->Key_timer++;
            return 1;
        }
        pCom->Key_timer = 0;
        G.Up_wnd_rtn = 0;
        return 0;
    case 1:
        if (pCom->Key_timer >= 13)
        {
            pCom->Key_timer = 0;
            G.Up_wnd_rtn = 0;
            return 0;
        }
        Wframe_set(X, Y, X + W - pCom->Key_timer * W / 12, Y + H - pCom->Key_timer * H / 12);
        pCom->Key_timer++;
        return 1;
    }
}

ULONG Get_moji_code(UCHAR Moji)
{
    return Moji + 0x3F;
}

ULONG Cprint(ULONG Speed, UCHAR* pMess, ULONG* Mend)
{
    UCHAR* pBuf;    // console cell being written (character, then colour)
    UCHAR Ret_flg;    // set when a printable character was written, ends the call early when Speed is nonzero
    COM_WORK* pCom;    // local alias for the console/keyboard work buffer

    pCom = pCom_work;
    if (*Mend != 0)
    {
        return 0;
    }

    if (pCom->pMess_start != pMess)
    {
        pCom->pMess_start = pMess;
        pCom->pMess = pMess;
        pCom->Wait = 1;
    }
    if (--pCom->Wait != 0)
    {
        return 0;
    }

    pCom->Wait = Speed;
    Ret_flg = 0;
    // every character is read through pCom->pMess; control codes advance it
    while (*pCom->pMess != 0)
    {
        switch (*pCom->pMess)
        {
        case 0x5D:      // ']' new line
            pCom->Cx = 0;
            pCom->Cy++;
            break;

        case 0x5B:      // '[' + 3 digits: wait count, then stop for this frame
            pCom->Wait = (*++pCom->pMess - 0x30) * 100;
            pCom->Wait += (*++pCom->pMess - 0x30) * 10;
            pCom->Wait += *++pCom->pMess - 0x30;
            pCom->pMess++;
            return 0;

        case 0x5E:      // '^' + 2 digits: move the cursor left
            // the tens digit (first ++) is read before the units digit
            // (second ++); both advances happen before the subtraction from Cx
            pCom->Cx -= (*++pCom->pMess - 0x30) * 10 + (*++pCom->pMess - 0x30);
            break;

        case 0x7C:      // '|' + 1 digit: text colour
            pCom->Ccol = *++pCom->pMess - 0x30;
            break;

        default:
            Ret_flg = 1;
            // cell address is the buffer's row (Cy * 30) plus the column (Cx)
            pBuf = &pCom->Con_buf[pCom->Cy][pCom->Cx];
            *pBuf = *pCom->pMess;
            pBuf = &pCom->Con_col_buf[pCom->Cy][pCom->Cx];
            *pBuf = pCom->Ccol;
            pCom->Cursor_disp = 0x10;
            pCom->Cx++;
            break;
        }

        if (pCom->Cx > 0x1D)
        {
            pCom->Cx = 0;
            pCom->Cy++;
        }
        if (pCom->Cy > 0xB)
        {
            pCom->Cy--;
            Console_roll_up();
        }
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x10, SE_2D), NULL);

        pCom->pMess++;
        if ((Speed != 0) && (Ret_flg != 0))
        {
            return 0;
        }
    }

    pCom->pMess_start = NULL;
    *Mend = 1;
    return 1;
}

VOID Console_put(UCHAR Moji)
{
    pCom_work->Con_buf[pCom_work->Cy][pCom_work->Cx] = Moji;
}

VOID Console_roll_up(VOID)
{
    COM_WORK* pCom;    // local alias for the console/keyboard work buffer
    ULONG i;    // loop counter

    pCom = pCom_work;
    for (i = 0; i < 11; i++)
    {
        Memcpy(pCom->Con_buf[i], pCom->Con_buf[i + 1], 30);
        Memcpy(pCom->Con_col_buf[i], pCom->Con_col_buf[i + 1], 30);
    }
    for (i = 0; i < 30; i++)
    {
        pCom->Con_buf[11][i] = ' ';
        pCom->Con_col_buf[11][i] = 0;
    }
}

VOID Console_clr(VOID)
{
    COM_WORK* pCom;    // local alias for the console/keyboard work buffer
    UCHAR* pCon;    // write cursor through the character buffer (12 rows x 30 columns)
    UCHAR* pCol;    // write cursor through the colour buffer, parallel to pCon
    UINT i;    // loop counter

    pCom = pCom_work;
    pCon = &pCom->Con_buf[0][0];
    pCol = &pCom->Con_col_buf[0][0];
    for (i = 0; i < 360; i++)
    {
        *pCon++ = ' ';
        *pCol++ = 0;
    }
    pCom->Ccol = 0;
    pCom->Cy = 0;
    pCom->Cx = 0;
}

VOID Console_trans(ULONG Be_flg)
{
    COM_WORK* pCom;    // local alias for the console/keyboard work buffer
    UCHAR* pCon;    // read cursor through the character buffer
    UCHAR* pCol;    // read cursor through the colour buffer, parallel to pCon
    SP_WORK* pSp;    // sprite entry for the current console cell
    SP_WORK* pEnd;    // one past the last console cell sprite (Sp_work[364])
    USHORT Uv;    // texture V (high byte) and U (low byte) of the glyph, from its ASCII code
    UCHAR Cl;    // colour index of the cell, added to the 0x7B40 CLUT base
    UCHAR Cy;    // cursor row
    UCHAR Cur;    // cursor blink counter before the increment

    pCom = pCom_work;
    pCon = pCom->Con_buf[0];
    pCol = pCom->Con_col_buf[0];
    pSp = &pCom->Sp_work[4];
    pEnd = &pCom->Sp_work[364];

    // Sp_work[4..363] hold the 360 console character cells
    // (W 8, H 10, U/V/Clut from the character and its colour)
    do
    {
        Uv = *pCon++ - 0x20;
        Uv = ((Uv / 32) * 10 << 8) | ((Uv % 32) << 3);

        *(ULONG*)&pSp->W = 0x000A0008;
        Cl = *pCol++;
        *(ULONG*)&pSp->U = Uv + ((Cl + 0x7B40) << 16);

        pSp->Be_flg = Be_flg;
        pSp++;
    } while (pSp < pEnd);

    pCom->Sp_work[2].Pos_x = (pCom->Cx << 3) + 0x10;
    Cy = pCom->Cy;
    pCom->Sp_work[2].Pos_y = Cy * 10 + 0x15;
    Cur = pCom->Cursor_disp;
    pCom->Cursor_disp = (Cur + 1) & 0x1F;
    pCom->Sp_work[2].Clut = pCom->Ccol + 0x7B40;
    if (Be_flg != 0)
    {
        pCom->Sp_work[2].Be_flg = pCom->Cursor_disp & 0x10;
    }
    else
    {
        pCom->Sp_work[2].Be_flg = 0;
    }

    pCom->Sp_work[3].Be_flg = Be_flg;
}

VOID Sprite_Trans(ULONG nPacket)
{
    COM_WORK* pCom;    // local alias for the console/keyboard work buffer
    SP_WORK* pSp;    // current sprite entry
    SP_WORK* pEnd;    // one past the last sprite to submit (nPacket entries)
    SPRT* pPkt;    // next free SPRT packet in the current draw buffer

    pCom = pCom_work;
    pPkt = &pCom->Packet[G.Cbuf_id][0];
    pSp = pCom->Sp_work;
    pEnd = pSp + nPacket;

    do
    {
        if (pSp->Be_flg != 0)
        {
            // each SPRT field pair is built as one word store: tag (len 4),
            // rgb + code (0x64 + Semi), x0/y0, w/h and u0/v0/clut copied as
            // words from the SP_WORK entry
            *(ULONG*)&pPkt->tag = 0x04000000;
            *(ULONG*)&pPkt->r0 = ((ULONG)pSp->Semi << 24) + 0x64000000 + (ULONG)pSp->Col + ((ULONG)pSp->Col << 8) + ((ULONG)pSp->Col << 16);
            *(ULONG*)&pPkt->x0 = *(ULONG*)pSp;
            *(ULONG*)&pPkt->w = *(ULONG*)&pSp->W;
            *(ULONG*)&pPkt->u0 = *(ULONG*)&pSp->U;
            AddPrim(G.Ot1[0] + G.Cbuf_id * 1024 + pSp->Pri, pPkt);
            pPkt++;
        }
        pSp++;
    } while (pSp < pEnd);

    Dr_mode_set();
}

VOID Set_sp_work(SP_WORK* pSp, SP_WORK* pSw)
{
    *(ULONG*)&pSp->Pos_x = *(ULONG*)&pSw->Pos_x;
    *(ULONG*)&pSp->W = *(ULONG*)&pSw->W;
    *(ULONG*)&pSp->U = *(ULONG*)&pSw->U + ((ULONG)pSw->Clut + 0x7B40) * 0x10000;
    *(ULONG*)&pSp->Pri = (ULONG)pSw->Pri + (ULONG)pSw->Semi * 0x100 + (ULONG)pSw->Col * 0x10000 + (ULONG)pSw->Be_flg * 0x1000000;
}

VOID Dr_mode_set(VOID)
{
    COM_WORK* pCom;    // local alias for the console/keyboard work buffer
    INT Slot;    // Dr_mode and OT slot index, decremented before use (7 down to 0)
    INT i;    // loop counter

    pCom = pCom_work;
    Slot = 8;
    i = 8;
    do
    {
        Slot--;
        SetDrawMode(&pCom->Dr_mode[G.Cbuf_id][Slot], 0, 0, 0x85, NULL);
        i--;
        AddPrim(&G.Ot1[G.Cbuf_id][Slot], &pCom->Dr_mode[G.Cbuf_id][Slot]);
    } while (i != 0);
}
