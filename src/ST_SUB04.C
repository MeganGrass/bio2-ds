/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB04.C
 */

#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "ST_SUB04.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "STATUS.H"
#include "ST_SUB02.H"
#include "SUB.H"
#include "FLAG\FLAG_STATUS.H"
#include "ITEM\ITEM.H"
#include "MEM_MAP.H"
#include "ITEM\ITEM_MIX.H"
#include "MEMO\MEMO_DATA.H"
#include "MAP\MAP_INFO.H"
#include "SPRITE\ECG_TBL.H"
#include "PL\PL_ID.H"
#include "SPRITE\SPR_STATUS.H"
#include "SPRITE\SPR_ECG.H"
#include "SPRITE\SPR_ITEM.H"

static LONG v_p[3] = {0, 550, 1600};   // view point for Set_view, [1] rewritten by ST_Om_trans
static LONG v_r[3] = {0, 0, 0};        // view reference point for Set_view
static VECTOR pp = {0, 0, 0, 0};       // origin added to the book model positions

#define St_num_pos(x, y) ((ULONG)((x) * 0x10000 + y))  // print_num position word from x and y; not used

#define St_num_mode(col) ((ULONG)(col) | ((-((ULONG)(col) >> 7) & 10) << 16))  // print_num mode word: col plus 10 in bits 16-23 when col bit 7 is set; not used

VOID St_init_disp_num(VOID)
{
    register SPRT* sp;
    register ULONG i;

    sp = ST_NUM_SPRT;
    i = 160;
    do
    {
        i--;
        setSprt(sp);
        sp->r0 = 0x80;
        sp->g0 = 0x80;
        sp->b0 = 0x80;
        sp->w = 8;
        sp->h = 9;
        sp++;
    } while (i != 0);
}

VOID St_disp_num(VOID)
{
    register SPRT* sp;   // advanced by print_num, 8 slots per count
    register STATUS* pSt;
    register ITEM_WORK* i_work;
    register ITEM_DATA* i_data;
    register ULONG i;
    register ULONG pps;  // x offset of the equipped item count: +20 when Size is 0, +54 on the item box screen
    register ULONG per;  // suffix glyph, 10 when Item_num_col bit 7 is set (mode bits 16-23)
    register LONG add;   // y offset of the box row scrolling in: 0x52 below the list, -0x26 above

    sp = ST_NUM_SPRT;
    pSt = &St;
    i_data = Item_data_tbl;
    i = 13;
    pps = 0;

    if (G.Cbuf_id != 0)
    {
        sp = ST_NUM_SPRT + 1;
    }
    // slots 11 and 12 read the first two Item_boxwork entries; i >= Max_item_num keeps them undrawn
    do
    {
        i--;
        i_work = &Inventory(i);
        per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
        if (i_work->Size == 2 || i >= G.SaveData.Max_item_num)
        {
            sp += 8;
        }
        else
        {
            sp = (SPRT*)print_num(sp, i_work->Num, ((N_pos[i][0] + pSt->Itemlist_pos_x) << 16) + N_pos[i][1] + pSt->Itemlist_pos_y, i_data[i_work->Id].Item_num_col | (per << 16));
        }
    } while (i != 0);

    i_work = &Inventory(pSt->Equip_item_no);
    if (pSt->Equip_item_no != 0x80)
    {
        per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
        if (i_work->Size == 0)
        {
            pps = 20;
        }
        if (pSt->St_type == ST_TYPE_ITEM_BOX)
        {
            pps += 54;
        }
        sp = (SPRT*)print_num(sp, i_work->Num, ((N_pos[11][0] + pSt->Itemlist_pos_x + pps) << 16) + (N_pos[11][1] + pSt->Itemlist_pos_y), i_data[i_work->Id].Item_num_col | (per << 16));
    }
    else
    {
        sp += 8;
    }

    if (pSt->St_type == ST_TYPE_ITEM_BOX)
    {
        if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_DOWN)
        {
            i_work = &Storage((pSt->Ibox_sel + 5) & 0x3F);
            add = 0x52;
        }
        if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_UP)
        {
            i_work = &Storage((pSt->Ibox_sel - 1) & 0x3F);
            add = -0x26;
        }
        per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
        if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_UP || pSt->Sub_rtn1 == BOX_STEP_SCROLL_DOWN)
        {
            sp = (SPRT*)print_num(sp, i_work->Num, ((N_pos[i + 12][0] + pSt->Itemlist_pos_x) << 16) + (pSt->Itemlist_pos_y + pSt->Ibox_moxe + add), i_data[i_work->Id].Item_num_col | (per << 16));
        }

        i = 5;
        do
        {
            i--;
            i_work = &Storage((pSt->Ibox_sel + i) & 0x3F);
            per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
            sp = (SPRT*)print_num(sp, i_work->Num, ((N_pos[i + 13][0] + pSt->Itemlist_pos_x) << 16) + N_pos[i + 13][1] + pSt->Itemlist_pos_y + pSt->Ibox_moxe, i_data[i_work->Id].Item_num_col | (per << 16));
        } while (i != 0);
    }
    AddPrim(&G.Ot0[G.Cbuf_id][OT_NUM], &St.Dmode[13][G.Cbuf_id]);
}

ULONG print_num(SPRT* sp, ULONG in, ULONG pos, ULONG mode)
{
    static UCHAR num[4];      // glyph indices: [3] hundreds, [2] tens, [1] ones, [0] suffix glyph (0 = none)
    register ULONG* pOt;
    register ULONG j;
    register ULONG offset_x;  // x advance, 7 per drawn glyph

    pOt = &G.Ot0[G.Cbuf_id][OT_NUM];
    offset_x = 0;
    if ((mode & 0x7F) == 4)
    {
        return (ULONG)(sp + 8);
    }
    if (in != 255) // 255 draws the two-glyph pair (u 0x58, 0x60) instead of digits
    {
        num[3] = in / 100;
        num[2] = in % 100 / 10;
        num[1] = in % 100 % 10;
        num[0] = mode >> 16;
    }
    if (in == 255 || mode & 0x10)
    {
        j = 2;
        do
        {
            j--;
            sp->x0 = (pos >> 16) + offset_x;
            sp->y0 = pos;
            sp->u0 = 0x60 - j * 8;
            sp->v0 = 0x1A;
            sp->clut = GetClut(256, (mode & 0xF) + 0x1EC);
            AddPrim(pOt, sp);
            offset_x += 7;
            sp += 2;
        } while (j);
        sp += 4;
    }
    else
    {
        j = 4;
        do
        {
            j--;
            if (num[3] == 0)
            {
                if (j == 3)
                {
                    goto next;
                }
                if (num[2] == 0 && j == 2)
                {
                    goto next;
                }
            }
            if (num[0] == 0 && j == 0)
            {
                goto next;
            }
            sp->x0 = (pos >> 16) + offset_x;
            sp->y0 = pos;
            sp->u0 = num[j] << 3;
            sp->v0 = 0x1A;
            sp->clut = GetClut(256, (mode & 0xF) + 0x1EC);
            AddPrim(pOt, sp);
            offset_x += 7;
next:
            sp += 2;
        } while (j);
    }
    return (ULONG)sp;
}

VOID St_init_disp_cursol0(VOID)
{
    register SPRT* sp;
    register ULONG clut;
    register STATUS* pSt;
    register ULONG i;
    register ULONG j;

    sp = ST_CURSOL0_SPRT;
    pSt = &St;
    clut = GetClut(0x100, 0x1EB);
    i = 3;
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Cursol0_char_tbl[i][0];
            sp->v0 = Cursol0_char_tbl[i][1];
            sp->w = Cursol0_char_tbl[i][2];
            sp->h = Cursol0_char_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    pSt->Mcursol0 = 0;
    pSt->blink_sw0 = 0;
    pSt->blink_timer0 = 0x32;
    pSt->Add_cp_y0 = 0;
    pSt->Add_cp_x0 = 0;
    pSt->Y0 = 0;
    pSt->X0 = 0;
}

VOID St_disp_cursol0(register ULONG type)
{
    register SPRT* sp;
    register ULONG* ot;
    register STATUS* pSt;
    register LONG x;       // item list origin + X0 + slot offset
    register LONG y;       // item list origin + Y0 + slot offset
    register ULONG i;
    register ULONG blink;  // new blink brightness
    register ULONG im;     // Icursol_main, kept zero-extended in one register for the compare, mask and shift

    sp = ST_CURSOL0_SPRT;
    i = 3;
    ot = &G.Ot0[G.Cbuf_id][OT_CURSOR];
    pSt = &St;
    x = St.Itemlist_pos_x + St.X0;
    y = St.Itemlist_pos_y + St.Y0;
    type *= 3;
    if (St.Sub_rtn1 != ITEM_STEP_LIST)
    {
        blink = 0x3C;
    }
    else if (St.blink_sw0 != 0)
    {
        if (St.blink_timer0 < 0x32)
        {
            St.blink_sw0 = 0;
        }
        blink = St.blink_timer0 - 3;
    }
    else
    {
        if (St.blink_timer0 > 0x78)
        {
            St.blink_sw0 = 1;
        }
        blink = St.blink_timer0 + 3;
    }
    St.blink_timer0 = blink;
    im = pSt->Icursol_main;
    if (im == 10)
    {
        x += 0x28;
        y -= 0x26;
    }
    else
    {
        x += (im & 1) * 0x28;
        y += (im >> 1) * 0x1E;
    }
    if (G.Cbuf_id != 0)
    {
        sp++;
    }
    do
    {
        i--;
        sp->x0 = Cursol0_pos_tbl[i + type][0] + x;
        sp->y0 = Cursol0_pos_tbl[i + type][1] + y;
        sp->r0 = pSt->blink_timer0;
        sp->g0 = pSt->blink_timer0;
        sp->b0 = pSt->blink_timer0;
        AddPrim(ot, sp);
        sp += 2;
    } while (i != 0);
    AddPrim(ot, &St.Dmode[0x8][G.Cbuf_id]);
}

VOID St_init_disp_cursol1(VOID)
{
    register SPRT* sp;
    register ULONG clut;
    register STATUS* pSt;
    register ULONG i;
    register ULONG j;

    sp = ST_CURSOL1_SPRT;
    clut = GetClut(0x100, 0x1EB);
    pSt = &St;
    i = 2;
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Cursol1_char_tbl[i][0];
            sp->v0 = Cursol1_char_tbl[i][1];
            sp->w = Cursol1_char_tbl[i][2];
            sp->h = Cursol1_char_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    pSt->blink_sw1 = 0;
    pSt->blink_timer1 = 0x50;
    pSt->Add_cp_y1 = 0;
    pSt->Add_cp_x1 = 0;
    pSt->Y1 = 0;
    pSt->X1 = 0;
    pSt->Mcursol1 = pSt->Mcursol0;
}

VOID St_disp_cursol1(register ULONG type)
{
    register SPRT* sp;
    register ULONG* ot;
    register STATUS* pSt;
    register LONG x;       // item list origin + X1 + slot offset
    register LONG y;       // item list origin + Y1 + slot offset
    register ULONG i;
    register ULONG blink;  // new blink brightness
    register ULONG im;     // Icursol_sub, kept zero-extended in one register for the compare, mask and shift

    sp = ST_CURSOL1_SPRT;
    i = 2;
    ot = &G.Ot0[G.Cbuf_id][OT_CURSOR];
    pSt = &St;
    x = St.Itemlist_pos_x + St.X1;
    y = St.Itemlist_pos_y + St.Y1;
    type *= 3;
    if (St.blink_sw1 != 0)
    {
        if (St.blink_timer1 < 0x46)
        {
            St.blink_sw1 = 0;
        }
        blink = St.blink_timer1 - 3;
    }
    else
    {
        if (St.blink_timer1 > 0x7C)
        {
            St.blink_sw1 = 1;
        }
        blink = St.blink_timer1 + 3;
    }
    St.blink_timer1 = blink;
    im = pSt->Icursol_sub;
    if (im == 10)
    {
        x += 0x28;
        y -= 0x26;
    }
    else
    {
        x += (im & 1) * 0x28;
        y += (im >> 1) * 0x1E;
    }
    if (G.Cbuf_id != 0)
    {
        sp++;
    }
    do
    {
        i--;
        sp->x0 = Cursol1_pos_tbl[i + type][0] + x;
        sp->y0 = Cursol1_pos_tbl[i + type][1] + y;
        sp->r0 = pSt->blink_timer1;
        sp->g0 = pSt->blink_timer1;
        sp->b0 = pSt->blink_timer1;
        AddPrim(ot, sp);
        sp += 2;
    } while (i != 0);
    AddPrim(ot, &St.Dmode[0x9][G.Cbuf_id]);
}

VOID St_init_disp_face(VOID)
{
    register SPRT* sp;
    register ULONG clut;
    register ULONG i;
    register ULONG j;

    sp = ST_FACE_SPRT;
    clut = GetClut(0, 0x1E4);
    i = 13;
    if (G.Player.Id == PLD_0D)
    {
        Face_char_tbl[0][0] = 0x2A;
        Face_char_tbl[2][0] = 0;
        Face_char_tbl[1][0] = 0;
        Face_char_tbl[2][1] = 0xB4;
        Face_char_tbl[1][1] = 0xB4;
        Face_char_tbl[0][1] = 0xB4;
    }
    else
    {
        if (G.Player.Id >= PLD_0E)
        {
            Face_char_tbl[2][0] = 0x2C;
            Face_char_tbl[1][0] = 0x2C;
            Face_char_tbl[0][0] = 0x2C;
        }
        else if (G.Player.Id == PLD_0C)
        {
            Face_char_tbl[2][0] = 0x58;
            Face_char_tbl[1][0] = 0x58;
            Face_char_tbl[0][0] = 0x58;
        }
        else
        {
            Face_char_tbl[2][0] = 0;
            Face_char_tbl[1][0] = 0;
            Face_char_tbl[0][0] = 0;
        }
        Face_char_tbl[0][1] = 200;
        Face_char_tbl[1][1] = 0xD6;
        Face_char_tbl[2][1] = 0xEB;
    }
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Face_char_tbl[i][0];
            sp->v0 = Face_char_tbl[i][1];
            sp->w = Face_char_tbl[i][2];
            sp->h = Face_char_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    sp = ST_FACE_SPRT2;
    i = 10;
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Face_subchar_tbl[i][0];
            sp->v0 = Face_subchar_tbl[i][1];
            sp->w = Face_subchar_tbl[i][2];
            sp->h = Face_subchar_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
}

VOID St_disp_face(VOID)
{
    register SPRT* sp;
    register SPRT* sp2;
    register ULONG* ot;
    register ULONG j;
    register ULONG k;
    register LONG sx;  // Status_pos_x - 0x33
    register LONG sy;  // Status_pos_y - 0xD
    register LONG x1;  // Sub_pos_x + sx
    register LONG y1;  // Sub_pos_y + sy + 6

    sp = ST_FACE_SPRT;
    sp2 = ST_FACE_SPRT2;
    j = 13;
    k = 10;
    ot = &G.Ot0[G.Cbuf_id][OT_PANEL];
    sx = St.Status_pos_x - 0x33;
    sy = St.Status_pos_y - 0xD;
    x1 = St.Sub_pos_x + sx;
    y1 = St.Sub_pos_y + sy + 6;
    if (G.Cbuf_id != 0)
    {
        sp = ST_FACE_SPRT + 1;
    }
    do
    {
        j--;
        sp->x0 = Face_pos_tbl[j][0] + sx;
        sp->y0 = Face_pos_tbl[j][1] + sy;
        AddPrim(ot, sp);
        sp += 2;
    } while (j > 3);
    if (St.St_type == ST_TYPE_MAIN && StatFlag(STAT_SUB_PLAYER))
    {
        do
        {
            k--;
            sp2->x0 = Face_subpos_tbl[k][0] + x1;
            sp2->y0 = Face_subpos_tbl[k][1] + y1;
            AddPrim(ot, sp2);
            sp2 += 2;
        } while (k > 2);
    }
    AddPrim(ot, &St.Dmode[6][G.Cbuf_id]);
    do
    {
        j--;
        sp->x0 = Face_pos_tbl[j][0] + sx;
        sp->y0 = Face_pos_tbl[j][1] + sy;
        sp->clut = GetClut(0, 0x1E6);
        AddPrim(ot, sp);
        sp += 2;
    } while (j != 0);
    if (St.St_type == ST_TYPE_MAIN && StatFlag(STAT_SUB_PLAYER))
    {
        do
        {
            k--;
            sp2->x0 = Face_subpos_tbl[k][0] + x1;
            sp2->y0 = Face_subpos_tbl[k][1] + y1;
            sp2->clut = GetClut(0, 0x1E6);
            AddPrim(ot, sp2);
            sp2 += 2;
        } while (k != 0);
    }
    AddPrim(ot, &St.Dmode[0x11][G.Cbuf_id]);
}

VOID St_init_disp_message(VOID)
{
    register POLY_F4* pf4;
    register SPRT* sp;
    register STATUS* pSt;
    register ULONG clut;
    register LONG i;
    register LONG j;

    pf4 = ST_MESSAGE_F4;
    sp = ST_MESSAGE_SPRT;
    pSt = &St;
    clut = GetClut(0, 0x1E4);
    i = 17;
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Message_char_tbl[i][0];
            sp->v0 = Message_char_tbl[i][1];
            sp->w = Message_char_tbl[i][2];
            sp->h = Message_char_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    i = 2;
    do
    {
        i--;
        setPolyF4(pf4);
        setSemiTrans(pf4, 1);
        pf4->r0 = 0x10;
        pf4->g0 = 0x10;
        pf4->b0 = 0x10;
        pf4++;
    } while (i != 0);
    pSt->Message_pos_x = 7;
    pSt->Message_pos_y = 0xAA;
}

VOID St_disp_message(VOID)
{
    register SPRT* sp;
    register POLY_F4* pf4;
    register ULONG* ot;
    register LONG j;
    register LONG x;
    register LONG y;

    x = St.Message_pos_x;
    y = St.Message_pos_y;
    ot = &G.Ot0[G.Cbuf_id][OT_PANEL];
    pf4 = ST_MESSAGE_F4;
    sp = ST_MESSAGE_SPRT;
    if (G.Cbuf_id != 0)
    {
        pf4 = ST_MESSAGE_F4 + 1;
        sp = ST_MESSAGE_SPRT + 1;
    }
    j = 17;
    do
    {
        j--;
        sp->x0 = Message_pos_tbl[j][0] + x;
        sp->y0 = Message_pos_tbl[j][1] + y;
        AddPrim(ot, sp);
        sp += 2;
    } while (j != 0);
    pf4->x0 = x;
    pf4->y0 = y;
    pf4->x1 = x + 212;
    pf4->y1 = y;
    pf4->x2 = x;
    pf4->y2 = y + 53;
    pf4->x3 = x + 212;
    pf4->y3 = y + 53;
    AddPrim(ot, pf4);
    AddPrim(ot, &St.Dmode[5][G.Cbuf_id]);
}

VOID St_init_disp_frame(ULONG type)
{
    register SPRT* sp;
    register POLY_F4* pf4;
    register ULONG clut;
    register ULONG i;
    register ULONG j;
    register STATUS* status;

    status = &St;
    pf4 = ST_FRAME_F4;
    sp = ST_FRAME_SPRT;
    clut = GetClut(0, 0x1E4);
    i = 6;
    if (type != 0)
    {
        i = 0x11;
    }
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Frame_char_tbl[i][0];
            sp->v0 = Frame_char_tbl[i][1];
            sp->w = Frame_char_tbl[i][2];
            sp->h = Frame_char_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    i = 2;
    do
    {
        i--;
        setPolyF4(pf4);
        setSemiTrans(pf4, 1);
        pf4->r0 = 0x10;
        pf4->g0 = 0x40;
        pf4->b0 = 0x10;
        pf4++;
    } while (i != 0);
    status->Frame_pos_x = 7;
    status->Frame_pos_y = 0x4E;
}

VOID St_disp_frame(ULONG type)
{
    register SPRT* sp;
    register POLY_F4* pf4;
    register ULONG* ot;
    register ULONG i;
    register ULONG x;
    register ULONG y;
    register ULONG h_add;  // backdrop height: 0x5A (short frame); 0x93 is set for the tall frame, which has no backdrop

    pf4 = ST_FRAME_F4;
    sp = ST_FRAME_SPRT;
    i = 6;
    x = St.Frame_pos_x;
    y = St.Frame_pos_y;
    ot = &G.Ot0[G.Cbuf_id][OT_PANEL];
    if (type != 0)
    {
        i = 17;
        h_add = 0x93;
        Frame_pos_tbl[2][1] = Frame_pos_tbl[3][1] = 0x91;
    }
    else
    {
        h_add = 0x5A;
        Frame_pos_tbl[2][1] = Frame_pos_tbl[3][1] = 0x55;
    }
    if (G.Cbuf_id != 0)
    {
        pf4++;
        sp++;
    }
    do
    {
        i--;
        sp->x0 = Frame_pos_tbl[i][0] + x;
        sp->y0 = Frame_pos_tbl[i][1] + y;
        AddPrim(ot, sp);
        sp += 2;
    } while (i != 0);
    pf4->x0 = x;
    pf4->y0 = y;
    pf4->x1 = x + 0xD2;
    pf4->y1 = y;
    pf4->x2 = x;
    pf4->y2 = y + h_add;
    pf4->x3 = x + 0xD2;
    pf4->y3 = y + h_add;
    if (type == 0)
    {
        AddPrim(ot, pf4);
    }
    AddPrim(ot, &St.Dmode[4][G.Cbuf_id]);
}

VOID St_init_disp_menu0(VOID)
{
    register SPRT* sp;
    register STATUS* pSt;
    register ULONG clut;
    register LONG i;
    register LONG j;

    sp = ST_MENU0_SPRT;
    pSt = &St;
    clut = GetClut(0, 0x1E4);
    i = 8;
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Menu0_char_tbl[i][0];
            sp->v0 = Menu0_char_tbl[i][1];
            sp->w = Menu0_char_tbl[i][2];
            sp->h = Menu0_char_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    pSt->Menu0_pos_x = 0x3B;
    pSt->Menu0_pos_y = 0x10;
    pSt->Mcursol0 = 2;
}

VOID St_disp_menu0(VOID)
{
    UINT y;
    register UINT i;
    SPRT* sp;
    LONG x;
    register ULONG* ot;

    x = St.Menu0_pos_x;
    y = St.Menu0_pos_y;
    ot = &G.Ot0[G.Cbuf_id][OT_CURSOR];
    sp = ST_MENU0_SPRT;
    i = 8;
    if (G.Cbuf_id != 0)
    {
        sp++; // buffer 1 uses the odd SPRT slots
    }
    do
    {
        i--;
        sp->x0 = Menu0_pos_tbl[i][0] + x;
        sp->y0 = Menu0_pos_tbl[i][1] + y;
        AddPrim(ot, sp);
        sp += 2;
    } while (i > 4);
    AddPrim(ot, &St.Dmode[1][G.Cbuf_id]);
    do
    {
        i--;
        // St_type is tested first so the 0x28 constant is loaded before 0x80
        if (St.St_type != ST_TYPE_MAIN)
        {
            sp->r0 = 0x28;
            sp->g0 = 0x28;
            sp->b0 = 0x28;
        }
        else
        {
            if (St.Mcursol0 == i)
            {
                if (St.Sub_rtn0 >= ST_MENU_ITEM)
                {
                    sp->r0 = 0x80;
                    sp->g0 = 0x40;
                    sp->b0 = 0x40;
                }
                else
                {
                    sp->r0 = 0x80;
                    sp->g0 = 0x80;
                    sp->b0 = 0x80;
                }
            }
            else
            {
                sp->r0 = 0x28;
                sp->g0 = 0x28;
                sp->b0 = 0x28;
            }
        }
        sp->x0 = Menu0_pos_tbl[i][0] + x;
        sp->y0 = Menu0_pos_tbl[i][1] + y;
        sp->clut = GetClut(0x100, 0x1F0);
        AddPrim(ot, sp);
        sp += 2;
    } while (i != 0);
    AddPrim(ot, &St.Dmode[0xB][G.Cbuf_id]);
}

VOID St_init_disp_menu1(register ULONG ctype, register ULONG wtype)
{
    register SPRT* sp;
    register ULONG clut;  // CLUT of the current group: entries 4 up, then 0..3
    register ULONG i;
    register ULONG j;
    register ULONG code;

    sp = ST_MENU1_SPRT;
    clut = GetClut(0, 0x1E4);
    i = (wtype != 0) ? 9 : 8;
    if ((ctype & 1) != 0)
    {
        Menu1_char_tbl[3][0] = 0;
    }
    else
    {
        Menu1_char_tbl[3][0] = 0x30;
    }
    if ((ctype & 2) != 0)
    {
        Menu1_char_tbl[0][0] = 0x68;
        Menu1_char_tbl[0][1] = 0x13;
    }
    else
    {
        Menu1_char_tbl[0][0] = 0xC0;
        Menu1_char_tbl[0][1] = 0x38;
    }
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Menu1_char_tbl[i][0];
            sp->v0 = Menu1_char_tbl[i][1];
            sp->w = Menu1_char_tbl[i][2];
            sp->h = Menu1_char_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i > 4);
    clut = GetClut(0x100, 0x1EA);
    code = 0x64; // kept in a register for the entry loop
    do
    {
        i--;
        j = 2;
        do
        {
            setlen(sp, 4);
            setcode(sp, code);
            if (i == (LONG)St.Mcursol1)
            {
                sp->r0 = 0x40;
                sp->g0 = 0x40;
            }
            else
            {
                sp->r0 = 0x80;
                sp->g0 = 0x80;
            }
            sp->b0 = 0x80;
            sp->u0 = Menu1_char_tbl[i][0];
            sp->v0 = Menu1_char_tbl[i][1];
            sp->w = Menu1_char_tbl[i][2];
            sp->h = Menu1_char_tbl[i][3];
            GetClut(0x100, 0x1EA); // result discarded
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    St.Menu1_pos_x = 0xA2;
    St.Menu1_pos_y = 0x46;
    St.Mcursol1 = ITEM_CMD_USE;
}

VOID St_disp_menu1(register ULONG wtype)
{
    register SPRT* sp;
    register ULONG* ot;
    register ULONG i;
    register LONG x;
    register LONG y;
    register ULONG cursol;  // Mcursol1 entry, drawn darker

    x = St.Menu1_pos_x;
    y = St.Menu1_pos_y;
    cursol = St.Mcursol1;
    ot = &G.Ot0[G.Cbuf_id][OT_PANEL];
    sp = ST_MENU1_SPRT;
    if (wtype != 0)
    {
        Menu1_pos_tbl[0][1] = 0x4D;
        i = 9;
    }
    else
    {
        Menu1_pos_tbl[0][1] = 0x38;
        i = 8;
    }
    if (G.Cbuf_id != 0)
    {
        sp++;
    }
    do
    {
        i--;
        sp->x0 = Menu1_pos_tbl[i][0] + x;
        sp->y0 = Menu1_pos_tbl[i][1] + y;
        AddPrim(ot, sp);
        sp += 2;
    } while (i > 4);
    AddPrim(ot, &St.Dmode[7][G.Cbuf_id]);
    do
    {
        i--;
        if (i == cursol)
        {
            sp->r0 = 0x40;
            sp->g0 = 0x40;
        }
        else
        {
            sp->r0 = 0x80;
            sp->g0 = 0x80;
        }
        sp->b0 = 0x80;
        sp->x0 = Menu1_pos_tbl[i][0] + x;
        sp->y0 = Menu1_pos_tbl[i][1] + y;
        sp->clut = GetClut(0x100, 0x1EA);
        AddPrim(ot, sp);
        sp += 2;
    } while (i != 0);
    AddPrim(ot, &St.Dmode[0xC][G.Cbuf_id]);
}

VOID St_init_disp_itemlist(VOID)
{
    register SPRT* sp;
    register STATUS* pSt;
    register ULONG clut;
    register ULONG i;
    register ULONG j;

    pSt = &St;
    sp = ST_ITEMLIST_SPRT;
    clut = GetClut(0, 0x1E4);
    i = 7;
    if (G.Player.Id >= PLD_0E)
    {
        Itemlist_char_tbl[0][1] = 0x3C;
    }
    else
    {
        Itemlist_char_tbl[0][1] = 0x1E;
    }
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Itemlist_char_tbl[i][0];
            sp->v0 = Itemlist_char_tbl[i][1];
            sp->w = Itemlist_char_tbl[i][2];
            sp->h = Itemlist_char_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    pSt->Itemlist_pos_x = 0xDC;
    pSt->Itemlist_pos_y = 0x46;
}

VOID St_disp_itemlist(VOID)
{
    register SPRT* sp;
    register ULONG* ot;
    register ULONG j;
    register LONG x;
    register LONG y;
    register ULONG max_num;  // Max_item_num, sets the panel height

    sp = ST_ITEMLIST_SPRT;
    ot = &G.Ot0[G.Cbuf_id][OT_LIST];
    x = St.Itemlist_pos_x;
    y = St.Itemlist_pos_y;
    max_num = G.SaveData.Max_item_num;
    j = 7;

    Itemlist_pos_tbl[4][1] = (max_num - 6) * 15 + 0x5D;

    if (G.Cbuf_id)
    {
        sp++;
    }
    do
    {
        j--;
        setWH(sp, 5, (max_num >> 1) * 30);
        sp->x0 = Itemlist_pos_tbl[j][0] + x;
        sp->y0 = Itemlist_pos_tbl[j][1] + y;
        AddPrim(ot, sp);
        sp += 2;
    } while (j > 5);

    do
    {
        j--;
        sp->x0 = Itemlist_pos_tbl[j][0] + x;
        sp->y0 = Itemlist_pos_tbl[j][1] + y;
        if (St.St_type != ST_TYPE_ITEM_BOX || j != 2)
        {
            AddPrim(ot, sp);
        }
        sp += 2;
    } while (j > 2);
    AddPrim(ot, &St.Dmode[2][G.Cbuf_id]);

    do
    {
        j--;
        sp->x0 = Itemlist_pos_tbl[j][0] + x;
        sp->y0 = Itemlist_pos_tbl[j][1] + y;
        if (j)
        {
            setWH(sp, 0x50, (max_num >> 1) * 30);
        }
        else
        {
            if (Inventory(10).Id == ITEM_78)
            {
                setUV0(sp, 0x50, 0x5A);
            }
            if (Inventory(10).Id == ITEM_82)
            {
                setUV0(sp, 0x50, 0x78);
            }
        }
        sp->clut = GetClut(0, 0x1E5);
        AddPrim(ot, sp);
        sp += 2;
    } while (j);
    AddPrim(ot, &St.Dmode[14][G.Cbuf_id]);
}

VOID St_init_disp_equip(VOID)
{
    register SPRT* sp;
    register ULONG clut;
    register LONG i;
    register LONG j;

    sp = ST_EQUIP_SPRT;
    clut = GetClut(0, 0x1E4);
    i = 7;
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Equip_char_tbl[i][0];
            sp->v0 = Equip_char_tbl[i][1];
            sp->w = Equip_char_tbl[i][2];
            sp->h = Equip_char_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
}

VOID St_disp_equip(VOID)
{
    register SPRT* sp;
    register ULONG* pOt;
    register ULONG x;
    register ULONG y;
    register ULONG equip_no;       // equipped item slot, then the icon cell index
    register ULONG size;           // Size of the equipped slot: 0 = narrow icon (0x28 wide), else 0x50 wide
    register ULONG i;
    register ULONG cbuf_id;
    register ULONG equip_load;     // address of St.Equip_item_no, then its value
    register ULONG list_x;         // address of St.Itemlist_pos_x, then its value
    register ULONG list_y;         // address of St.Itemlist_pos_y, then the panel origin y (value - 41)
    register USHORT equip_clut;
    register ULONG icon_ref;       // address of St.Equip_item_no, then the icon sprite
    register ULONG equip_item_no;  // St.Equip_item_no, re-read for the 0x80 (nothing equipped) test

    sp = ST_EQUIP_SPRT;
    i = 7;
    cbuf_id = G.Cbuf_id;
    pOt = &G.Ot0[cbuf_id][OT_EQUIP];
    equip_load = (ULONG)&St.Equip_item_no;
    equip_load = *(UCHAR*)equip_load;
    equip_no = equip_load;
    equip_no = -(-(equip_no + 256UL) + 256UL);
    list_x = (ULONG)&St.Itemlist_pos_x;
    list_x = (ULONG)*(SHORT*)list_x;
    do
    {
        list_y = (ULONG)&St.Itemlist_pos_y;
        list_y = (ULONG)*(SHORT*)list_y - 41;
    } while (0);
    y = list_y;
    size = Inventory(equip_no).Size;
    x = list_x - 52;
    if (cbuf_id != 0)
    {
        sp++;
    }
    if (St.St_type == ST_TYPE_ITEM_BOX)
    {
        i = 6;
        x = list_x;
        sp += 2;
    }
    x = -(-(x + 256UL) + 256UL);
    pOt = (ULONG*)-(-((ULONG)pOt + 256UL) + 256UL);
    do
    {
        i--;
        sp->x0 = Equip_pos_tbl[i][0] + x;
        sp->y0 = Equip_pos_tbl[i][1] + y;
        AddPrim(pOt, sp);
        sp += 2;
    } while (i > 2);
    AddPrim(pOt, &St.Dmode[3][G.Cbuf_id]);
    if (size)
    {
        sp->x0 = Equip_pos_tbl[0][0] + x;
        sp->y0 = Equip_pos_tbl[0][1] + y;
        setWH(sp, 0x50, 0x1E);
        if (size == 2)
        {
            equip_no--;
        }
    }
    else
    {
        sp->x0 = Equip_pos_tbl[0][0] + x + 20;
        sp->y0 = Equip_pos_tbl[0][1] + y;
        setWH(sp, 0x28, 0x1E);
    }
    setUV0(sp, (equip_no % 2) * 40, (equip_no >> 1) * 30);
    equip_clut = GetClut(0, 0x1E5);
    do { sp->clut = equip_clut; } while (0);
    icon_ref = (ULONG)&St.Equip_item_no;
    equip_item_no = *(UCHAR*)icon_ref;
    icon_ref = (ULONG)sp;
    if (equip_item_no != 0x80)
    {
        AddPrim(pOt, (SPRT*)icon_ref);
    }
    sp += 2;
    sp->x0 = Equip_pos_tbl[1][0] + x;
    sp->y0 = Equip_pos_tbl[1][1] + y;
    sp->clut = GetClut(0, 0x1E5);
    AddPrim(pOt, sp);
    AddPrim(pOt, &St.Dmode[16][G.Cbuf_id]);
}

VOID St_init_disp_wall(VOID)
{
    register SPRT* sp;
    register ULONG clut;
    register ULONG i;

    clut = GetClut(0, 0x1E5); // kept zero-extended in one register through the loop
    sp = ST_PRIM_D;
    i = 0x46;
    do
    {
        i--;
        setSprt(sp);
        sp->r0 = 0x80;
        sp->g0 = 0x80;
        sp->b0 = 0x80;
        sp->u0 = 0x50;
        sp->v0 = 0x96;
        sp->w = 0x30;
        sp->h = 0x30;
        sp->clut = clut;
        sp++;
    } while (i != 0);
}

VOID St_disp_wall(VOID)
{
    register SPRT* sp;
    register ULONG* ot;
    register ULONG i;  // tile row
    register ULONG j;  // tile column

    sp = ST_PRIM_D;
    ot = &G.Ot0[G.Cbuf_id][OT_WALL];
    i = 5;

    if (G.Cbuf_id != 0)
    {
        sp++;
    }
    do
    {
        i--;
        j = 7;
        do
        {
            j--;
            sp->x0 = j * 48;
            sp->y0 = i * 48;
            AddPrim(ot, sp);
            sp += 2;
        } while (j != 0);
    } while (i != 0);
    AddPrim(ot, &St.Dmode[0xF][G.Cbuf_id]);
}

VOID St_init_disp_ECG(VOID)
{
    register SPRT* sp;
    register LINE_F2* lf;
    register ULONG clut;
    register ULONG i;
    register ULONG j;
    register STATUS* pSt;

    sp = ST_PRIM_E;
    lf = ST_PRIM_F;
    pSt = &St;
    clut = GetClut(0, 0x1E4);

    i = 2;
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            setSemiTrans(sp, 1);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = ECG_char_tbl[i][0];
            sp->v0 = ECG_char_tbl[i][1];
            sp->w = ECG_char_tbl[i][2];
            sp->h = ECG_char_tbl[i][3];
            sp->clut = clut;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);

    for (i = 0x40; i != 0; i--)
    {
        setLineF2(lf);
        setSemiTrans(lf, 1);
        lf->r0 = 0x80;
        lf->g0 = 0x80;
        lf->b0 = 0x80;
        lf++;
    }
    pSt->Heal_x = 10;
    pSt->Cure_y = 0x46;
    pSt->Status_pos_x = 0x3A;
    pSt->Ecg_x = 0;
    pSt->Ecg_rtn = 0;
    pSt->Recover_type = ECG_ANIM_TRACE;
    pSt->Status_pos_y = 0x1D;
}

VOID St_disp_ECG(register ULONG type)
{
    LINE_F2* lf;
    register LONG diff;  // sweep head (Ecg_x, Heal_x or Cure_y) minus the column index
    ULONG* ot;
    STATUS* pSt;
    register USHORT x;
    register USHORT cv;  // fade colour value
    register SPRT* sp;   // condition label and frame sprites
    ULONG i;
    register ECG_POINT* pTbl;
    SHORT y;

    sp = ST_PRIM_E;
    lf = ST_PRIM_F;
    pTbl = Ecg_line_tbl[type];
    pSt = &St;
    ot = &G.Ot0[G.Cbuf_id][OT_CURSOR];
    i = 32;
    if (G.Cbuf_id != 0)
    {
        lf = ST_PRIM_F + 1;
        sp = ST_PRIM_E + 1;
    }
    St.Ecg_x = (St.Ecg_x + 1) & 0x7F;
    switch (St.Recover_type)
    {
    case ECG_ANIM_TRACE: // condition trace: up to 32 fading segments behind Ecg_x
        do
        {
            i--;
            diff = pSt->Ecg_x - i;
            if (diff >= 0 && diff < 80)
            {
                lf->r0 = Ecg_col_tbl[type][0] - Ecg_col_tbl[type][3] * i;
                lf->g0 = Ecg_col_tbl[type][1] - Ecg_col_tbl[type][4] * i;
                lf->b0 = Ecg_col_tbl[type][2] - Ecg_col_tbl[type][5] * i;
                lf->x1 = lf->x0 = pSt->Status_pos_x + 12 + diff;
                y = pTbl[diff].Y + 2 + pSt->Status_pos_y;
                lf->y0 = y;
                lf->y1 = y + pTbl[diff].H;
                AddPrim(ot, lf);
            }
            lf += 2;
        } while (i != 0);
        break;
    case ECG_ANIM_HEAL: // heal: green sweep from left to right
        if (St.Ecg_rtn != 0)
        {
            St.Heal_x = 10;
            St.Recover_type = ECG_ANIM_TRACE;
            St.Ecg_rtn = 0;
            St.Ecg_x = 0;
            break;
        }
        St.Heal_x += 3;
        do
        {
            i--;
            diff = pSt->Heal_x - i;
            if (diff >= 11 && diff <= 92)
            {
                cv = 8 * i;
                lf->r0 = 0x10;
                lf->g0 = ~cv;
                lf->b0 = 0x10;
                // one sum shared by x1 and x0
                x = pSt->Status_pos_x + diff;
                lf->x1 = x;
                lf->x0 = x;
                lf->y0 = pSt->Status_pos_y + 4;
                lf->y1 = pSt->Status_pos_y + 35;
                AddPrim(ot, lf);
            }
            lf += 2;
        } while (i != 0);
        if (pSt->Heal_x > 128)
        {
            pSt->Ecg_rtn = 1;
        }
        break;
    case ECG_ANIM_CURE: // cure: blue sweep from bottom to top
        if (St.Ecg_rtn != 0)
        {
            St.Cure_y = 70;
            St.Recover_type = ECG_ANIM_TRACE;
            St.Ecg_rtn = 0;
            St.Ecg_x = 0;
            break;
        }
        St.Cure_y -= 3;
        do
        {
            i--;
            diff = pSt->Cure_y - i;
            if (diff >= 3 && diff <= 35)
            {
                lf->g0 = 0x10;
                lf->r0 = 0x10;
                lf->b0 = (UCHAR)(i * 8);
                lf->x0 = pSt->Status_pos_x + 11;
                lf->x1 = pSt->Status_pos_x + 92;
                // y1 is stored before y0
                y = pSt->Status_pos_y + diff;
                lf->y1 = y;
                lf->y0 = y;
                AddPrim(ot, lf);
            }
            lf += 2;
        } while (i != 0);
        if (pSt->Cure_y <= -21)
        {
            pSt->Ecg_rtn = 1;
        }
        break;
    case ECG_ANIM_HEAL_CURE: // heal with poison cure: yellow sweep from left to right
        if (St.Ecg_rtn != 0)
        {
            St.Heal_x = 10;
            St.Recover_type = ECG_ANIM_TRACE;
            St.Ecg_rtn = 0;
            St.Ecg_x = 0;
            break;
        }
        St.Heal_x += 3;
        do
        {
            i--;
            diff = pSt->Heal_x - i;
            if (diff >= 11 && diff <= 92)
            {
                cv = i * 8;
                cv = 0xFF - cv;
                lf->r0 = cv;
                lf->g0 = cv;
                lf->b0 = 0x10;
                // one sum shared by x1 and x0
                x = pSt->Status_pos_x + diff;
                lf->x1 = x;
                lf->x0 = x;
                lf->y0 = pSt->Status_pos_y + 4;
                lf->y1 = pSt->Status_pos_y + 35;
                AddPrim(ot, lf);
            }
            lf += 2;
        } while (i != 0);
        if (pSt->Heal_x > 128)
        {
            pSt->Ecg_rtn = 1;
        }
        break;
    }
    AddPrim(ot, (ULONG*)&St.Dmode[0x15][G.Cbuf_id]);
    sp->u0 = type * 0x2E;
    sp->v0 = 0x23;
    sp->x0 = pSt->Status_pos_x + 47;
    sp->y0 = pSt->Status_pos_y + 25;
    sp->clut = GetClut(0x100, 0x1EB);
    AddPrim(ot, sp);
    AddPrim(ot, &St.Dmode[0xA][G.Cbuf_id]);
    sp += 2;
    sp->x0 = pSt->Status_pos_x + 2;
    sp->y0 = pSt->Status_pos_y;
    AddPrim(ot, sp);
    AddPrim(ot, &St.Dmode[0][G.Cbuf_id]);
}

VOID St_init_disp_itp(register ULONG type)
{
    register SPRT* sp;
    register POLY_FT4* pft4;
    register ULONG i;
    register ULONG j;
    register ULONG k;
    // setSprt length and code, kept in registers across the sprite loops
    register UCHAR clen;
    register UCHAR ccode;

    pft4 = ST_POOL_0->ft4;
    k = 2;
    sp = ST_ITP_SPRT;
    j = 2;
    do
    {
        j--;
        setSprt(sp);
        setSemiTrans(sp, 1);
        sp->r0 = 0x80;
        sp->g0 = 0x80;
        sp->b0 = 0x80;
        sp->u0 = 0;
        sp->v0 = 0;
        sp->w = 112;
        sp->h = 72;
        sp->clut = GetClut(0, 0x1E8);
        sp++;
    } while (j != 0);
    sp = ST_ITEMGET_SPRT;
    if (type != 0)
    {
        do
        {
            SetPolyFT4(pft4);
            pft4->u0 = 0;
            pft4->v0 = 0;
            pft4->u1 = 0x70;
            pft4->v1 = 0;
            pft4->u2 = 0;
            pft4->v2 = 0x48;
            pft4->u3 = 0x70;
            pft4->v3 = 0x48;
            pft4->r0 = 0x80;
            pft4->g0 = 0x80;
            pft4->b0 = 0x80;
            setSemiTrans(pft4, 1);
            pft4->clut = GetClut(0, 0x1E8);
            pft4->tpage = GetTPage(1, 0, 0x1C0, 0x100);
            pft4++;
            k--;
        } while (k != 0);
        i = 8;
        clen = 4;
        ccode = 0x64;
        do
        {
            i--;
            j = 2;
            do
            {
                setlen(sp, clen);
                setcode(sp, ccode);
                sp->r0 = 0x80;
                sp->g0 = 0x80;
                sp->b0 = 0x80;
                sp->u0 = Itemget_char[i][0];
                sp->v0 = Itemget_char[i][1];
                sp->w = Itemget_char[i][2];
                sp->h = Itemget_char[i][3];
                sp->clut = GetClut(0, 0x1E4); // evaluated once per sprite
                sp++;
                j--;
            } while (j != 0);
        } while (i != 0);
        f_x = 0x10;
        f_y = 10;
        xx = 0x70;
        yy = 0x48;
        timer = 0;
    }
}

VOID St_disp_itp(register ULONG type)
{
    register ULONG* pOt;
    register SPRT* sp;
    register POLY_FT4* pft4;
    register ULONG x;  // Frame_pos_x + f_x
    register ULONG y;  // Frame_pos_y + f_y

    pOt = &G.Ot0[G.Cbuf_id][OT_NUM];
    sp = ST_ITP_SPRT;
    pft4 = ST_POOL_0->ft4;
    // read Frame_pos_x/y as St members: a pointer alias for Frame_pos_y builds its address separately
    x = St.Frame_pos_x + f_x;
    y = St.Frame_pos_y + f_y;

    if (G.Cbuf_id)
    {
        sp = ST_ITP_SPRT + 1;
    }
    if (type)
    {
        setXY0(sp, St.Frame_pos_x + 16, St.Frame_pos_y + 10);
    }
    else
    {
        setXY0(sp, St.Frame_pos_x + 50, St.Frame_pos_y + 10);
    }
    AddPrim(pOt, sp);
    AddPrim(pOt, &St.Dmode[18][G.Cbuf_id]);

    if (type)
    {
        if (G.Cbuf_id)
        {
            pft4++;
        }
        setXY4(pft4, x, y, x + xx, y, x, y + yy, x + xx, y + yy);
        if (St.Sub_rtn1 == GET_STEP_MOVE)
        {
            AddPrim(pOt, pft4);
        }
        AddPrim(pOt, &St.Dmode[7][G.Cbuf_id]);
    }
}

VOID St_init_disp_filesel(VOID)
{
    register SPRT* sp;
    register ULONG i;
    register ULONG j;
    register USHORT clut;

    sp = ST_POOL_0->sp;
    i = 2;

    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            setSemiTrans(sp, 1);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = 0x30 + i * 8;
            sp->v0 = 0x80;
            sp->w = 8;
            sp->h = 8;
            clut = GetClut(0, 0x1E9);
            sp->clut = clut;
            sp++;
        } while (--j);
    } while (i);
}

VOID St_disp_filesel(VOID)
{
    register SPRT* sp;
    register ULONG* ot;
    register ULONG i;

    sp = ST_POOL_0->sp;
    ot = &G.Ot0[G.Cbuf_id][OT_LIST];
    i = 2;

    if (G.Cbuf_id)
    {
        sp++;
    }
    do
    {
        i--;
        if (St.Sub_rtn1 == FILE_STEP_BOOK_PREV + i)
        {
            setUV0(sp, 0x10 + i * 16, 0x88);
        }
        else
        {
            setUV0(sp, 0x18 + i * 16, 0x88);
        }

        setXY0(sp, St.Frame_pos_x + 19 + i * 186 - 10, St.Frame_pos_y + 54);

        AddPrim(ot, sp);
        sp += 2;
    } while (i != 0);
    AddPrim(ot, &St.Dmode[18][G.Cbuf_id]);
}

VOID St_init_disp_file(VOID)
{
    register SPRT* sp;
    register ULONG h;  // Back_h of the file
    register ULONG i;
    register ULONG j;  // file tag of the selected file, then a sprite counter

    i = 2;
    j = G.SaveData.File_tag_bk[St.F_sel_book * FILE_BOOK_FILES + St.F_sel_file];
    h = Memo(j).Back_h;
    sp = ST_POOL_1;
    do
    {
        setSprt(sp);
        setSemiTrans(sp, 1);
        setRGB0(sp, 0x80, 0x80, 0x80);
        setUV0(sp, 0, 0);
        setWH(sp, 256, 256 - h);
        sp->clut = GetClut(0, 0x1EA);
        sp++;
    } while (--i);

    i = 2;
    do
    {
        setSprt(sp);
        setSemiTrans(sp, 1);
        setRGB0(sp, 0x80, 0x80, 0x80);
        setUV0(sp, 0, -h);
        setWH(sp, 0x80, h);
        sp->clut = GetClut(0, 0x1E9);
        sp++;
    } while (--i);

    i = 2;
    do
    {
        i--;
        j = 2;
        do
        {
            setSprt(sp);
            setSemiTrans(sp, 1);
            setRGB0(sp, 0x80, 0x80, 0x80);
            setUV0(sp, 0x1C + i * 14, 0x0C);
            setWH(sp, 0x0C, 0x0D);
            sp->clut = GetClut(256, 0x1EC);
            sp++;
        } while (--j);
    } while (i);
    St.File_pos_x = 0x19;
    St.File_pos_y = 0x1E;
}

VOID St_disp_file(VOID)
{
    register SPRT* sp;
    register ULONG* pOt;
    register STATUS* pSt;
    register ULONG page_max;  // last page number of the selected file
    register ULONG file_no;   // file tag of the selected file

    sp = ST_POOL_1;
    pOt = &G.Ot0[G.Cbuf_id][OT_LIST];
    pSt = &St;

    file_no = G.SaveData.File_tag_bk[St.F_sel_book * FILE_BOOK_FILES + St.F_sel_file];
    page_max = Memo(file_no).Page_max;

    if (G.Cbuf_id)
    {
        sp++;
    }

    setXY0(sp, St.File_pos_x, St.File_pos_y);
    AddPrim(pOt, sp);
    sp += 2;
    AddPrim(pOt, (ULONG*)&St.Dmode[22][G.Cbuf_id]);

    setXY0(sp, 0x64, 0x3C);
    AddPrim(pOt, sp);

    AddPrim(pOt, (ULONG*)&St.Dmode[18][G.Cbuf_id]);
    sp += 2;
    if (St.F_page_no == page_max)
    {
        setWH(sp, 0x2A, 0x0E);
        setUV0(sp, 0x38, 0x0C);
        setXY0(sp, 0x118, 0x6E);
        sp->clut = GetClut(256, 0x1EA);
        if (St.Sub_rtn1 == FILE_STEP_PAGE_END)
        {
            setRGB0(sp, 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(sp, 0x30, 0x30, 0x30);
        }
    }
    else
    {
        setWH(sp, 0x0C, 0x0D);
        setUV0(sp, 0x2A, 0x0C);
        setXY0(sp, 0x11A + St.blink_sw0 * 3, 0x6E);
        sp->clut = GetClut(256, 0x1EC);
        if (St.Sub_rtn1 == FILE_STEP_PAGE || St.blink_sw0)
        {
            setRGB0(sp, 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(sp, 0x40, 0x40, 0x40);
        }
    }
    if (pSt->Sub_rtn1 == FILE_STEP_PAGE || pSt->Sub_rtn1 == FILE_STEP_PAGE_END)
    {
        AddPrim(pOt, sp);
    }
    sp += 2;
    if (pSt->Sub_rtn1 == FILE_STEP_PAGE || pSt->blink_sw0)
    {
        setRGB0(sp, 0x80, 0x80, 0x80);
    }
    else
    {
        setRGB0(sp, 0x40, 0x40, 0x40);
    }
    setXY0(sp, 0x0C - pSt->blink_sw0 * 3, 0x6E);
    if (pSt->Sub_rtn1 == FILE_STEP_PAGE && pSt->F_page_no)
    {
        AddPrim(pOt, sp);
    }
    AddPrim(pOt, (ULONG*)&St.Dmode[23][G.Cbuf_id]);
}

VOID ST_Om_trans(VOID)
{
    register ULONG no_00;  // book index
    register ULONG no;     // file slot index within the book

    no_00 = FILE_BOOK_NUM;
    SetGeomOffset(FILE_BOOK_CENTER_X, St.Frame_pos_y + FILE_BOOK_CENTER_Y);
    Set_view(v_p, v_r);
    // written after Set_view, so a new Goffset_add takes effect on the next call
    v_p[1] = 0x226 - St.Goffset_add;
    do
    {
        no_00--;
        model_disp(&St.Fmodel[no_00 * 10], 0, no_00);    // the book model
        no = FILE_BOOK_FILES;
        do
        {
            no--;
            if (no_00 == St.F_sel_book && no == St.F_sel_file)
            {
                Texture_Move(&St.Fmodel[no_00 * 10 + no + 1], 0x17, 0, 0x1E9);
            }
            else
            {
                Texture_Move(&St.Fmodel[no_00 * 10 + no + 1], 0x17, 0, 0x1EA);
            }
            if (G.SaveData.File_tag_bk[no_00 * FILE_BOOK_FILES + no] != FILE_TAG_NONE)
            {
                model_disp(&St.Fmodel[no_00 * 10 + no + 1], 1, no);
            }
        } while (no != 0);
    } while (no_00 != 0);
}

VOID model_disp(register MODEL_WORK* pOm, register ULONG type, register ULONG no)
{
    MATRIX* m2;
    MATRIX M;
    MATRIX Mx;   // scratch matrix for the light and world-screen products
    SVECTOR sv;  // offset rotated by M
    SVECTOR rot;

    if (type != 0)
    {
        sv.vx = 0;
        rot.vx = 0;
        sv.vy = 0;
        rot.vy = 0;
        sv.vz = 0;
        rot.vz = 0;
        RotMatrix(&rot, &M);
        ApplyMatrix(&M, &sv, (VECTOR*)&sv);
        pOm->Pos_x = (sv.vx + pp.vx - no) - 0x17;
        pOm->Pos_y = sv.vy + pp.vy + no * 0x3E - 0xDE;
        pOm->Pos_z = sv.vz + pp.vz + 0xE9;
    }
    else
    {
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = St.F_move_x + (St.F_sel_book * FILE_BOOK_ANGLE - no * FILE_BOOK_ANGLE);    // a third of a turn (120°)
        RotMatrix(&rot, &M);
        sv.vx = 0x1AE;
        sv.vy = 0;
        sv.vz = 0;
        ApplyMatrix(&M, &sv, (VECTOR*)&sv);
        pOm->Pos_x = sv.vx + pp.vx;
        pOm->Pos_y = sv.vy + pp.vy;
        pOm->Pos_z = sv.vz + pp.vz;
        if (St.Sub_rtn1 == FILE_STEP_BOOK_OPEN)
        {
            pOm->Cdir_y += 0x26;
        }
        if (St.Sub_rtn1 == FILE_STEP_BOOK_CLOSE)
        {
            pOm->Cdir_y -= 0x26;
        }
        if (St.Sub_rtn1 == FILE_STEP_READ_IN)
        {
            pOm->Pos_y += 0x26;
        }
        if (St.Sub_rtn1 == FILE_STEP_READ_OUT)
        {
            pOm->Pos_y -= 0x26;
        }
        if (St.Sub_rtn1 < FILE_STEP_BOOK_CLOSE)
        {
            if (pOm->Pos_x >= 0)
            {
                pOm->Pos_x -= (St.Goffset_add + 2) * 2;
                if (pOm->Pos_x <= 0)
                {
                    pOm->Pos_x = 0;
                }
            }
            if (pOm->Pos_x <= 0)
            {
                pOm->Pos_x += (St.Goffset_add + 2) * 2;
                if (pOm->Pos_x >= 0)
                {
                    pOm->Pos_x = 0;
                }
            }
        }
        else
        {
            pOm->Pos_x = 0;
        }
    }
model_disp_end:
    RotMatrix((SVECTOR*)&pOm->Cdir_x, (MATRIX*)pOm->M);
    m2 = &pOm->Workm;
    CompM((MATRIX*)pOm->pSuper, (MATRIX*)pOm->M, m2);
    Set_light((VECTOR*)&pOm->Workm.t[0]);
    SetColorMatrix((MATRIX*)&COLORMATRIX);
    MulMatrix0((MATRIX*)&LIGHTMATRIX, (MATRIX*)m2, &Mx);
    SetLightMatrix(&Mx);
    CompM(&GsWSMATRIX, m2, &Mx);
    SetRotMatrix(&Mx);
    SetTransMatrix(&Mx);
    SortGT3_neo((TMD_MEM*)pOm->pTmd, (POLY_GT3*)(pOm->pPacket + G.Cbuf_id * 10), pOm->Poly_rgb, 0);
    SortGT4_neo((TMD_MEM*)pOm->pTmd2, (POLY_GT4*)(pOm->pPacket2 + G.Cbuf_id * 0xD), pOm->Poly_rgb, 0);
}
