/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB02.C
 */

#include "DEF\TYPES.H"
#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "ST_SUB02.H"
#include "CD.H"
#include "ESP.H"
#include "GAME.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "SCE1.H"
#include "SND.H"
#include "STATUS.H"
#include "ST_SUB00.H"
#include "ST_SUB04.H"
#include "SUB.H"
#include "DOOR.H"
#include "DEF\FILECODE.H"
#include "DEF\CONTROLLER.H"

// the file-select header uses St_pool_c100 (BUFFERS.C), the same buffer that St_init_disp_file fills

UCHAR timer; // frame counter for the item pickup animation
SHORT yy;    // item/cursor animation Y coordinate (xx is the X counterpart)

VOID St_init02(VOID)
{
    register STATUS* pSt;               // local alias for the global St state
    register ULONG i;                   // picked-up id: below 0x68 an item image (ITP), otherwise 0x68 + file number

    pSt = &St;
    i = (ULONG)G.Get_item_id;

    if (i < 0x68)
    {
        pSt->Main_rtn = 1;
        pSt->Sub_rtn0 = 2;
        Cd.Fno = ITPS_ITP;
        Cd.Fsize = 0x3000;
        pSt->File_flg = 0;
        Cd.Fsector = (UINT)floc[ITPS_ITP].sec_high * 0x10000 + (UINT)floc[ITPS_ITP].sector + i * 6;
        Cd.Fsum = Itp_check_sum[i];
        Cd_read(ITPS_ITP, (ULONG*)St_load_buf, 2, (UCHAR*)"ITP");
        // Ctpage (low byte) and Cclut (high byte) are set together as one halfword store
        *(USHORT*)&G.Ctpage = 0x0817;
        Mapping_tim((ULONG*)St_load_buf);
        St_init_disp_itp(1);
        St_init_disp_frame(0);
        Fade_set(0x200, -0x1800, 7, 1);
        do
        {
            Task_sleep(1);
            St_disp_itp(1);
            St_disp_itemlist();
            St_disp_num();
            St_disp_equip();
            St_disp_ECG(Check_pl_life());
            St_disp_face();
            St_disp_message();
            St_disp_frame(0);
            St_disp_menu0();
        } while (Fade_status(0) == 0);
    }
    else
    {
        ULONG slot = St_file_set(i - 0x68);  // File_tag_bk slot the new file went into (book * 8 + file)
        pSt->F_sel_book = (CHAR)(slot >> 3);
        pSt->F_sel_file = (UCHAR)slot & 7;
        pSt->F_page_no = 0;
        pSt->File_flg = 1;
        pSt->Fread_char = 0;
        Task_execute(2, file_moji_load);
        do
        {
            Task_sleep(1);
        } while (Task_status(2) != 0);
        // Ctpage (low byte) and Cclut (high byte) are set together as one halfword store
        *(USHORT*)&G.Ctpage = 0x0917;
        Mapping_tim((ULONG*)St_load_buf);
        // Ctpage (low byte) and Cclut (high byte) are set together as one halfword store
        *(USHORT*)&G.Ctpage = 0x0A17;
        Mapping_tim((ULONG*)St_load_buf2);
        Bg_set_mode(2, 0);
        St_init_disp_file();
        pSt->File_pos_x = 0x138;
        pSt->Main_rtn = 1;
        pSt->Sub_rtn0 = 4;
        pSt->Sub_rtn1 = 3;
        Fade_set(0x200, -0x1800, 7, 1);
        do
        {
            Task_sleep(1);
            St_disp_file();
        } while (Fade_status(0) == 0);
        Snd_se_stad(0x4080000, (VECTOR*)0x0);
    }
}

VOID St_main02(VOID)
{
    static CODE_PTR St_getitem_proc_tbl[5] =
    {
        St_fade_out_set,  // 0 //
        St_fade_out_wait, // 1 //
        St_get_check,     // 2 //
        St_get_item,      // 3 //
        St_get_file       // 4 //
    };
    ULONG type;                         // player condition (Check_pl_life) selecting the ECG display

    ((CODE_PTR)(St_getitem_proc_tbl[St.Sub_rtn0]))();
    if (St.File_flg == 0)
    {
        St_disp_itp(1);
        St_disp_itemlist();
        St_disp_num();
        St_disp_equip();
        type = Check_pl_life();
        St_disp_ECG(type);
        St_disp_face();
        St_disp_message();
        St_disp_frame(0);
        St_disp_menu0();
    }
}

VOID St_get_check(VOID)
{
    register LONG num;                  // number of free item slots
    register SCE_AOT* pAot;             // the pickup object being examined
    register SCE_AOT* pData;            // its data part (item id, count, flags)
    register UCHAR i;                   // id of the item being picked up
    register ULONG slot;                // item slot index of the stacking search

    num = Search_item(1);
    slot = 0;
    pAot = G.pAot_data;

    // data part at offset 0xC (SCE_AOT is 0xC bytes, so +1 would be wrong)
    if ((pAot->Type & 0x80) != 0)
    {
        pData = (SCE_AOT*)&((SCE_AOT*)&pAot->Data)->W;
    }
    else
    {
        pData = (SCE_AOT*)&pAot->Data;
    }

    i = G.Get_item_id;
#ifdef DISC2
    if (i == 0x4E)
#else
    if (i == 0x52)
#endif
    {
        St.Sub_rtn0 = 3;
        St.Sub_rtn1 = 0x13;
        St.Sub_rtn2 = 0;
        return;
    }
    else
    {
        if ((ULONG)((SHORT)i - 0x14) < 0xC)
        {
            do
            {
                if ((i == G.SaveData.Item_work[slot].Id) && ((INT)G.SaveData.Item_work[slot].Num <= (INT)((UINT)Item_data_tbl[i].Item_max - (UINT)*(USHORT*)&pData->nFloor)))
                {
                    goto found;
                }
                slot++;
            } while (slot < G.SaveData.Max_item_num);
        }
        if (num > 0)
        {
            if (num != 1 || Check_item_space((UINT)G.Get_item_id) == 0)
            {
                goto get;
            }
            Mess_set(0xAF0010, 0xE400, 4, 0);
            goto done;
found:
            St.Same_id_work_no = (UCHAR)slot;
            St.Sub_rtn2 = 1;
get:
            Mess_set(0xAF0010, 0xE400, 0, 0);
            St.Sub_rtn1 = 1;
        }
        else
        {
            Mess_set(0xAF0010, 0xE400, 1, 0);
        }
    }
done:
    St.Sub_rtn0 = 3;
}

VOID St_get_item(VOID)
{
    // per-slot {x, y, add_y, sub_rtn3} item pickup move steps
    static CHAR move_tbl[11][4] =
    {
        { 16,  8, -1, 13 }, // 0 //
        { 14,  9, -1, 15 }, // 1 //
        { 16, 11,  1, 13 }, // 2 //
        { 14, 11,  1, 15 }, // 3 //
        { 17, 15,  3, 13 }, // 4 //
        { 14, 10,  3, 15 }, // 5 //
        { 18,  8,  6, 13 }, // 6 //
        { 14, 10,  5, 15 }, // 7 //
        { 17, 11,  8, 13 }, // 8 //
        { 14, 10,  7, 15 }, // 9 //
        { 14,  2, -3, 15 }  // 10 //
    };
    register STATUS* pSt;               // local alias for the global St state
    register ULONG w_no;                // destination item slot (move_tbl row); 10 for the special key item
    register SCE_AOT* pAot;             // the pickup object being collected
    register USHORT* pData;             // its data words: id, count, item flag bit, model number, effect byte
    register ULONG D0;                  // effect byte (bit 7 enable, bits 6-5 kind), then the Esp_kill type argument
    register ULONG Om_no;               // object model slot hidden once the item is taken (0xFF: none)

    pSt = &St;

    switch (pSt->Sub_rtn1)
    {
    case 0:
        if ((Moji.Mess_flg & 0x80) != 0)
        {
            return;
        }
        goto case_18;
    case 1:
        if ((Moji.Mess_flg & 0x80) == 0)
        {
            if ((Moji.Mess_flg & 1) == 0)
            {
                if (pSt->Sub_rtn2 != 0)
                {
                    w_no = (ULONG)pSt->Same_id_work_no;
                }
                else
                {
                    w_no = Search_item(0);
                }
#ifdef DISC2
                if (G.Get_item_id == 78)
#else
                if (G.Get_item_id == 82)
#endif
                {
                    Snd_se_stad(0x4060000, (VECTOR*)0x0);
                    w_no = 10;
                }
                f_x = (SHORT)(SCHAR)move_tbl[w_no][0];
                f_y = (SHORT)(SCHAR)move_tbl[w_no][1];
                add_y = (LONG)(SCHAR)move_tbl[w_no][2];
                pSt->Sub_rtn3 = move_tbl[w_no][3];
                pSt->Sub_rtn1 = 2;
            }
            else
            {
                pSt->Sub_rtn1 = 4;
            }
        }
        break;
    case 2:
        if (pSt->Sub_rtn3 != 0)
        {
            f_x += pSt->Sub_rtn3 + 8;
            f_y = f_y + (SHORT)add_y;
            xx = xx + -6;
            if (xx < 0x2E)
            {
                xx = 0x2D;
            }
            yy = yy + -4;
            if (yy < 0x1F)
            {
                yy = 0x1E;
            }
            pSt->Sub_rtn3--;
        }
        timer++;
        if (timer != 0x12)
        {
            return;
        }
        /* fall through */
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        pSt->Sub_rtn1++;
        break;
    case 3:
        pAot = G.pAot_data;
        pAot->Id = 0;
        if ((pAot->Type & 0x80) != 0)
        {
            pData = (USHORT*)&pAot->Data + 4;
        }
        else
        {
            pData = (USHORT*)&pAot->Data;
        }
        if (pSt->Sub_rtn2 != 0)
        {
            G.SaveData.Item_work[pSt->Same_id_work_no].Num =
                G.SaveData.Item_work[pSt->Same_id_work_no].Num + (CHAR)pData[1];
        }
        else
        {
#ifdef DISC2
            if (G.Get_item_id == 0x4E)
#else
            if (G.Get_item_id == 0x52)
#endif
            {
#ifdef DISC2
                Set_iwork(10, 0x4E, 1, 0);
#else
                Set_iwork(10, 0x52, 1, 0);
#endif
            }
            else
            {
                Set_item((UINT)G.Get_item_id, (UINT)pData[1], (ULONG*)St_item_tbl);
            }
        }
        G.SaveData.Get_id = pData[0];
        if (G.SaveData.Stage_no >= 4)
        {
            Flg_on(G.SaveData.Item_flg2, (UINT)pData[2]);
        }
        else
        {
            Flg_on(G.SaveData.Item_flg, (UINT)pData[2]);
        }
        Om_no = (UINT)(UCHAR)pData[3];
        if (Om_no != 0xFF)
        {
            G.Ob_model[Om_no].Be_flg = 0;
        }
        {
            D0 = ((UCHAR*)pData)[7];
            if ((D0 & 0x80) != 0)
            {
                D0 = (D0 & 0x60) >> 5;
                if (D0 == 0)
                {
                    D0 = 1;
                }
                // calls through an unprototyped function pointer, passing the unmasked (D0 << 3) | 7 as the type argument
                ((UCHAR (*)())Esp_kill)(5, (D0 << 3) | 7, (MATRIX*)G.Ob_model[Om_no].M);
            }
        }
        Mess_set(0xAF0010, 0xE400, 6, 0);
        pSt->Sub_rtn1 = 0;
        break;
    case 18:
case_18:
        Snd_se_stad(0x4050000, (VECTOR*)0x0);
        pSt->Sub_rtn0 = 0;
        break;
    case 19:
    {
        if (St.Sub_rtn2++ < 0x33)
        {
            return;
        }
        pSt->Sub_rtn1++;
        break;
    }
    case 20:
        pSt->Sub_rtn1 = 2;
        pSt->Sub_rtn2 = 0;
        f_x = (SHORT)(SCHAR)move_tbl[10][0];
        f_y = (SHORT)(SCHAR)move_tbl[10][1];
        add_y = (LONG)(SCHAR)move_tbl[10][2];
        pSt->Sub_rtn3 = move_tbl[10][3];
        Snd_se_stad(0x4060000, (VECTOR*)0x0);
        break;
    }
}

VOID St_disp_file2(VOID)
{
    register SPRT* sp;                  // next sprite of the file-select header pool
    register ULONG* pOt;                // ordering table list the sprites and draw modes are added to
    register STATUS* pSt;               // local alias for the global St state
    register ULONG page_max;            // last page number of the selected file

    sp = (SPRT*)0x8019C100; // St_pool_c100: file-select header sprites
    pOt = &G.Ot0[G.Cbuf_id][5];
    pSt = &St;

    // page count of the selected file
    page_max = File_data[G.SaveData.File_tag_bk[St.F_sel_book * 8 + St.F_sel_file]].Page_max;

    if (G.Cbuf_id)
    {
        sp++;
    }

    setXY0(sp, St.File_pos_x, St.File_pos_y);
    AddPrim(pOt, sp);
    sp += 2;
    AddPrim(pOt, &St.Dmode[0x16][G.Cbuf_id]);

    setXY0(sp, 100, 0x3C);
    AddPrim(pOt, sp);
    sp += 2;
    AddPrim(pOt, &St.Dmode[0x12][G.Cbuf_id]);

    if (St.F_page_no == page_max)
    {
        setWH(sp, 0x2A, 0x0E);
        setUV0(sp, 0x38, 0x0C);
        setXY0(sp, 0x118, 0x6E);
        sp->clut = GetClut(0x100, 0x1EA);
        if (St.Sub_rtn1 == 1)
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
        sp->clut = GetClut(0x100, 0x1EC);
        setRGB0(sp, 0x80, 0x80, 0x80);
    }

    if (pSt->Sub_rtn1 < 2)
    {
        AddPrim(pOt, sp);
    }
    sp += 2;

    setRGB0(sp, 0x80, 0x80, 0x80);
    setXY0(sp, 0x0C - pSt->blink_sw0 * 3, 0x6E);
    if (!pSt->Sub_rtn1 && pSt->F_page_no)
    {
        AddPrim(pOt, sp);
    }

    AddPrim(pOt, &St.Dmode[0x17][G.Cbuf_id]);
}

VOID St_get_file(VOID)
{
    // scroll step table, indexed by the in-progress frame count of the page-turn animation
    static UCHAR add[12] =
    {
        1,   // 0 //
        2,   // 1 //
        4,   // 2 //
        6,   // 3 //
        8,   // 4 //
        10,  // 5 //
        16,  // 6 //
        32,  // 7 //
        48,  // 8 //
        64,  // 9 //
        96,  // 10 //
        112  // 11 //
    };
    register GLOBAL* pG;                // local alias for the global G state
    register STATUS* pSt;               // local alias for the global St state
    register SCE_AOT* pAot;             // the file pickup object being collected
    register ULONG Om_no;               // object model slot hidden once the file is taken (0xFF: none)
    register ULONG max_page;            // last page number of the selected file
    register USHORT* pData;             // data words of the pickup object: id, item flag bit, model number, effect byte
    UCHAR v;                            // page-turn scroll step taken from add[] for this frame

    pG  = &G;
    pSt = &St;

    switch (pSt->Sub_rtn1)
    {
    case 0:
        max_page = File_data[(UINT)G.SaveData.File_tag_bk[pSt->F_sel_book * 8 + (INT)pSt->F_sel_file]].Page_max;
        if (pSt->blink_sw0 != 0)
        {
            if (pSt->blink_timer0 < 10)
            {
                pSt->blink_sw0 = 0;
            }
            pSt->blink_timer0 -= 2;
        }
        else
        {
            if (0x50 < pSt->blink_timer0)
            {
                pSt->blink_sw0 = 1;
            }
            pSt->blink_timer0 += 2;
        }
        if ((pG->Key_trg & KEY_CANCEL) != 0)
        {
            pSt->Sub_rtn1 = 6;
            Mess_set(0xAF0010, 0xE400, 10, 0);
            Snd_se_stad(0x4050000, (VECTOR*)0x0);
            break;
        }
        if ((INT)G.System_flg < 0 && (pG->Padd1 & 0xA000) != 0)
        {
            if ((pG->Padd1 & 0x2000) != 0)
            {
                if (max_page <= (USHORT)pSt->F_page_no)
                {
                    pSt->Sub_rtn1 = 1;
                    Snd_se_stad(0x4040000, (VECTOR*)0x0);
                    goto check_prev;
                }
                pSt->F_page_no++;
                pSt->Sub_rtn1 = 2;
            }
            else
            {
check_prev:
                if ((pG->Padd1 & 0x8000) == 0 || pSt->F_page_no == 0)
                {
                    break;
                }
                pSt->F_page_no--;
                pSt->Sub_rtn1 = 4;
            }
            Snd_se_stad(0x4080000, (VECTOR*)0x0);
            pSt->Fread_char = 1;
            Task_execute(2, file_moji_load);
        }
        break;
    case 1:
        if ((INT)G.System_flg < 0 && (pG->Padd1 & 0x8000) != 0)
        {
            pSt->Sub_rtn1 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        }
        if ((pG->Key_trg & (KEY_CONFIRM | KEY_CANCEL)) != 0)
        {
            pSt->Sub_rtn1 = 6;
            Mess_set(0xAF0010, 0xE400, 10, 0);
            Snd_se_stad(0x4060000, (VECTOR*)0x0);
        }
        break;
    case 2:
    case 3:
        if (pSt->Sub_rtn2++ >= 0xB)
        {
            if (pSt->Sub_rtn1 == 2)
            {
                if (Task_status(2) != 0)
                {
                    pSt->Sub_rtn2 = 0xE;
                    break;
                }
                // Ctpage (low byte) and Cclut (high byte) are set together as one halfword store
                *(USHORT*)&G.Ctpage = 0xA17;
                Mapping_tim((ULONG*)St_load_buf);
                pSt->File_pos_x = 0x138;
                pSt->Sub_rtn1 = 3;
            }
            else
            {
                pSt->Sub_rtn1 = 0;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
            break;
        }
        v = (pSt->Sub_rtn1 == 2) ? add[pSt->Sub_rtn2] : add[0xB - (UINT)pSt->Sub_rtn2];
        pSt->File_pos_x -= v;
        break;
    case 4:
    case 5:
        if (pSt->Sub_rtn2++ >= 0xB)
        {
            if (pSt->Sub_rtn1 == 4)
            {
                if (Task_status(2) != 0)
                {
                    pSt->Sub_rtn2 = 0xE;
                    break;
                }
                // Ctpage (low byte) and Cclut (high byte) are set together as one halfword store
                *(USHORT*)&G.Ctpage = 0xA17;
                Mapping_tim((ULONG*)St_load_buf);
                pSt->File_pos_x = -0x106;
                pSt->Sub_rtn1 = 5;
            }
            else
            {
                pSt->Sub_rtn1 = 0;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
            break;
        }
        v = (pSt->Sub_rtn1 == 4) ? add[pSt->Sub_rtn2] : add[0xB - (UINT)pSt->Sub_rtn2];
        pSt->File_pos_x = v + pSt->File_pos_x;
        break;
    case 6:
        goto get_item;
    default:
        return;
    }
    St_disp_file2();
    return;

    // item pickup (case 6): runs after the dispatch below, which ends cases 0..5 with the St_disp_file2 call; no display call here
get_item:
    if ((Moji.Mess_flg & 0x80) == 0)
    {
        pAot = G.pAot_data;
        pAot->Id = 0;
        if ((pAot->Type & 0x80) != 0)
        {
            pData = (USHORT*)&pAot->Data + 4;
        }
        else
        {
            pData = (USHORT*)&pAot->Data;
        }
        pG->SaveData.Get_id = pData[0];
        if (G.SaveData.Stage_no >= 4)
        {
            Flg_on(G.SaveData.Item_flg2, (UINT)pData[2]);
        }
        else
        {
            Flg_on(G.SaveData.Item_flg, (UINT)pData[2]);
        }
        Om_no = (UINT)(UCHAR)pData[3];
        if (Om_no != 0xFF)
        {
            pG->Ob_model[Om_no].Be_flg = 0;
        }
        {
            UCHAR extra = ((UCHAR*)pData)[7];   // extra flag byte of the pickup entry; bit 7 requests the Esp_kill below, bits 5-6 select its argument
            if ((extra & 0x80) != 0)
            {
                Esp_kill(5, (UCHAR)((extra & 0x60) >> 2) | 7, (MATRIX*)G.Ob_model[Om_no].M);
            }
        }
        Snd_se_stad(0x4050000, (VECTOR*)0x0);
        pSt->Sub_rtn0 = 0;
    }
}

LONG add_y;   // per-frame Y step applied while an item moves to its pickup slot
SHORT xx;     // item/cursor animation X coordinate (yy is the Y counterpart)
SHORT f_x;    // item/cursor sprite X position during the pickup animation
SHORT f_y;    // item/cursor sprite Y position during the pickup animation
