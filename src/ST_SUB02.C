/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB02.C
 */

#include "TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "ST_SUB02.H"
#include "CD.H"
#include "ESP.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "PAD.H"
#include "SCE2.H"
#include "SND.H"
#include "STATUS.H"
#include "ST_SUB00.H"
#include "ST_SUB04.H"
#include "SUB.H"
#include "SCE\SCE_SCRIPT.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_MESSAGE.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "MEM_MAP.H"
#include "INPUT\PAD_DEF.H"
#include "SCE\SCE_AOT.H"
#include "SCE\SCE_FADE.H"
#include "SCE\SCE_ITEM.H"
#include "STAGE\STAGE.H"

UCHAR timer;  // frame counter of the pickup animation
SHORT yy;     // item picture quad height, shrinks while it moves
LONG add_y;   // per-frame Y step of the item move
SHORT xx;     // item picture quad width, shrinks while it moves
SHORT f_x;    // item picture quad X offset from Frame_pos_x
SHORT f_y;    // item picture quad Y offset from Frame_pos_y

VOID St_init02(VOID)
{
    register STATUS* pSt;
    register ULONG i;                   // picked-up id: item (below ITEM_FILE_TOP) or ITEM_FILE_TOP + file number

    pSt = &St;
    i = (ULONG)G.Get_item_id;

    if (i < ITEM_FILE_TOP)
    {
        pSt->Main_rtn = ST_PHASE_MAIN;
        pSt->Sub_rtn0 = ST_GET_CHECK;
        Cd.Fno = ITPS_ITP;
        Cd.Fsize = 0x3000;
        pSt->File_flg = 0;
        Cd.Fsector = DiscLBA0(floc[ITPS_ITP]) + i * 6;
        Cd.Fsum = Itp_check_sum[i];
        Cd_read(ITPS_ITP, (ULONG*)ST_LOAD_BUF, CD_READ_PRE_VSYNC, (UCHAR*)"ITP");
        SetTexturePage(23, 8);
        Mapping_tim((ULONG*)ST_LOAD_BUF);
        St_init_disp_itp(1);
        St_init_disp_frame(0);
        FadeSet(0, FADE_BLEND_SUB, -6144, FADE_MASK_RGB, 1);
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
        ULONG slot = St_file_set(i - ITEM_FILE_TOP);  // File_tag_bk slot of the new file (book * FILE_BOOK_FILES + file)
        pSt->F_sel_book = (CHAR)(slot / FILE_BOOK_FILES);
        pSt->F_sel_file = (UCHAR)slot & (FILE_BOOK_FILES - 1);
        pSt->F_page_no = 0;
        pSt->File_flg = 1;
        pSt->Fread_char = 0;
        Task_execute(TASK_AUX, file_moji_load);
        do
        {
            Task_sleep(1);
        } while (Task_status(TASK_AUX) != TCB_FREE);
        SetTexturePage(23, 9);
        Mapping_tim((ULONG*)ST_LOAD_BUF);
        SetTexturePage(23, 10);
        Mapping_tim((ULONG*)ST_LOAD_BUF2);
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        St_init_disp_file();
        pSt->File_pos_x = 312;
        pSt->Main_rtn = ST_PHASE_MAIN;
        pSt->Sub_rtn0 = ST_GET_FILE;
        pSt->Sub_rtn1 = GET_FILE_STEP_NEXT_IN;
        FadeSet(0, FADE_BLEND_SUB, -6144, FADE_MASK_RGB, 1);
        do
        {
            Task_sleep(1);
            St_disp_file();
        } while (Fade_status(0) == 0);
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PAGE, SE_2D, NULL);
    }
}

VOID St_main02(VOID)
{
    // procs of St.Sub_rtn0
    static CODE_PTR St_getitem_proc_tbl[5] =
    {
        St_fade_out_set,  // 0 //
        St_fade_out_wait, // 1 //
        St_get_check,     // 2 //
        St_get_item,      // 3 //
        St_get_file       // 4 //
    };
    ULONG type;                         // Check_pl_life result, selects the ECG display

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
    register LONG num;                  // free item slots
    register SCE_AOT* pAot;             // pickup object
    register SCE_AOT* pData;            // its data part (item id, count, flags)
    register UCHAR i;                   // id of the item being picked up
    register ULONG slot;                // inventory slot of the stacking search

    num = Search_item(1);
    slot = 0;
    pAot = G.pAot_data;

    // item data: +0xC (Data), +0x14 with SAT_POINT4 (four-point area)
    if (AotType(pAot, SAT_POINT4))
    {
        pData = (SCE_AOT*)&((SCE_AOT*)&pAot->Data)->W;
    }
    else
    {
        pData = (SCE_AOT*)&pAot->Data;
    }

    i = G.Get_item_id;
#ifdef DISC2
    if (i == ITEM_78)
#else
    if (i == ITEM_82)
#endif
    {
        St.Sub_rtn0 = ST_GET_ITEM;
        St.Sub_rtn1 = GET_STEP_KEY_WAIT;
        St.Sub_rtn2 = 0;
        return;
    }
    else
    {
        // stackable items (ids 20-31) can merge into a held stack
        if (i >= ITEM_20 && i <= ITEM_31)
        {
            do
            {
                if ((i == Inventory(slot).Id) && ((INT)Inventory(slot).Num <= (INT)((UINT)Item(i).Item_max - (UINT)*(USHORT*)&pData->nFloor)))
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
            MessageSet(16, 175, MESS_ATTR_STATUS, 4, 0);
            goto done;
found:
            St.Same_id_work_no = (UCHAR)slot;
            St.Sub_rtn2 = GET_SLOT_STACK;
get:
            MessageSet(16, 175, MESS_ATTR_STATUS, 0, 0);
            St.Sub_rtn1 = GET_STEP_ASK;
        }
        else
        {
            MessageSet(16, 175, MESS_ATTR_STATUS, 1, 0);
        }
    }
done:
    St.Sub_rtn0 = ST_GET_ITEM;
}

VOID St_get_item(VOID)
{
    // move per destination slot: {f_x, f_y, add_y, Sub_rtn3}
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
    register STATUS* pSt;
    register ULONG w_no;                // destination slot (move_tbl row), 10 for item 82 (78 on DISC2)
    register SCE_AOT* pAot;             // pickup object
    register USHORT* pData;             // its data words: id, count, item flag bit, model number, effect byte
    register ULONG D0;                  // effect byte, then the Esp_kill type argument
    register ULONG Om_no;               // object model hidden once the item is taken (0xFF: none)

    pSt = &St;

    switch (pSt->Sub_rtn1)
    {
    case GET_STEP_MESSAGE:
        if (MessageFlag(MESS_ON))
        {
            return;
        }
        goto case_18;
    case GET_STEP_ASK:
        if (!MessageFlag(MESS_ON))
        {
            if (!MessageFlag(MESS_CANCEL))
            {
                if (pSt->Sub_rtn2 != GET_SLOT_NEW)
                {
                    w_no = (ULONG)pSt->Same_id_work_no;
                }
                else
                {
                    w_no = Search_item(0);
                }
#ifdef DISC2
                if (G.Get_item_id == ITEM_78)
#else
                if (G.Get_item_id == ITEM_82)
#endif
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                    w_no = 10;
                }
                f_x = (SHORT)(SCHAR)move_tbl[w_no][0];
                f_y = (SHORT)(SCHAR)move_tbl[w_no][1];
                add_y = (LONG)(SCHAR)move_tbl[w_no][2];
                pSt->Sub_rtn3 = move_tbl[w_no][3];
                pSt->Sub_rtn1 = GET_STEP_MOVE;
            }
            else
            {
                pSt->Sub_rtn1 = GET_STEP_DECLINE_1;
            }
        }
        break;
    case GET_STEP_MOVE:
        if (pSt->Sub_rtn3 != 0)
        {
            f_x += pSt->Sub_rtn3 + 8;
            f_y = f_y + (SHORT)add_y;
            xx = xx + -6;
            if (xx < 0x2E)
            {
                xx = 45;
            }
            yy = yy + -4;
            if (yy < 0x1F)
            {
                yy = 30;
            }
            pSt->Sub_rtn3--;
        }
        timer++;
        if (timer != 0x12)
        {
            return;
        }
        /* fall through */
    case GET_STEP_DECLINE_1:
    case GET_STEP_DECLINE_2:
    case GET_STEP_DECLINE_3:
    case GET_STEP_DECLINE_4:
    case GET_STEP_DECLINE_5:
    case GET_STEP_DECLINE_6:
    case GET_STEP_DECLINE_7:
    case GET_STEP_DECLINE_8:
    case GET_STEP_DECLINE_9:
    case GET_STEP_DECLINE_10:
    case GET_STEP_DECLINE_11:
    case GET_STEP_DECLINE_12:
    case GET_STEP_DECLINE_13:
    case GET_STEP_DECLINE_14:
        pSt->Sub_rtn1++;
        break;
    case GET_STEP_STORE:
        pAot = G.pAot_data;
        pAot->Id = SCE_NOTHING;
        if (AotType(pAot, SAT_POINT4))
        {
            pData = (USHORT*)&pAot->Data + 4;
        }
        else
        {
            pData = (USHORT*)&pAot->Data;
        }
        if (pSt->Sub_rtn2 != GET_SLOT_NEW)
        {
            Inventory(pSt->Same_id_work_no).Num =
                Inventory(pSt->Same_id_work_no).Num + (CHAR)pData[1];
        }
        else
        {
#ifdef DISC2
            if (G.Get_item_id == ITEM_78)
#else
            if (G.Get_item_id == ITEM_82)
#endif
            {
#ifdef DISC2
                Set_iwork(10, ITEM_78, 1, 0);
#else
                Set_iwork(10, ITEM_82, 1, 0);
#endif
            }
            else
            {
                Set_item((UINT)G.Get_item_id, (UINT)pData[1], (ULONG*)ST_ITEM_TBL);
            }
        }
        G.SaveData.Get_id = pData[0];
        if (G.SaveData.Stage_no >= STAGE_5)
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
            if ((D0 & ITEM_ACTION_80) != 0)
            {
                D0 = (D0 & ITEM_ACTION_SIZE_MASK) >> ITEM_ACTION_SIZE_SHIFT;
                if (D0 == 0)
                {
                    D0 = 1;
                }
                // called unprototyped; the type argument is the unmasked (D0 << 3) | 7
                ((UCHAR (*)())Esp_kill)(5, (D0 << 3) | 7, (MATRIX*)G.Ob_model[Om_no].M);
            }
        }
        MessageSet(16, 175, MESS_ATTR_STATUS, 6, 0);
        pSt->Sub_rtn1 = GET_STEP_MESSAGE;
        break;
    case GET_STEP_LEAVE:
case_18:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
        pSt->Sub_rtn0 = ST_FADE_SET;
        break;
    case GET_STEP_KEY_WAIT:
    {
        if (St.Sub_rtn2++ < 0x33)
        {
            return;
        }
        pSt->Sub_rtn1++;
        break;
    }
    case GET_STEP_KEY_MOVE:
        pSt->Sub_rtn1 = GET_STEP_MOVE;
        pSt->Sub_rtn2 = GET_SLOT_NEW;
        f_x = (SHORT)(SCHAR)move_tbl[10][0];
        f_y = (SHORT)(SCHAR)move_tbl[10][1];
        add_y = (LONG)(SCHAR)move_tbl[10][2];
        pSt->Sub_rtn3 = move_tbl[10][3];
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        break;
    }
}

VOID St_disp_file2(VOID)
{
    register SPRT* sp;                  // next page or arrow sprite in ST_POOL_1
    register ULONG* pOt;                // ordering table list for sprites and draw modes
    register STATUS* pSt;
    register ULONG page_max;            // last page number of the selected file

    sp = ST_POOL_1;
    pOt = &G.Ot0[G.Cbuf_id][OT_LIST];
    pSt = &St;

    page_max = Memo(G.SaveData.File_tag_bk[St.F_sel_book * FILE_BOOK_FILES + St.F_sel_file]).Page_max;

    if (G.Cbuf_id)
    {
        sp++;
    }

    setXY0(sp, St.File_pos_x, St.File_pos_y);
    AddPrim(pOt, sp);
    sp += 2;
    AddPrim(pOt, &St.Dmode[0x16][G.Cbuf_id]);

    setXY0(sp, 100, 60);
    AddPrim(pOt, sp);
    sp += 2;
    AddPrim(pOt, &St.Dmode[0x12][G.Cbuf_id]);

    if (St.F_page_no == page_max)
    {
        setWH(sp, 42, 14);
        setUV0(sp, 0x38, 0x0C);
        setXY0(sp, 280, 110);
        sp->clut = GetClut(256, 490);
        if (St.Sub_rtn1 == GET_FILE_STEP_PAGE_END)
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
        setWH(sp, 12, 13);
        setUV0(sp, 0x2A, 0x0C);
        setXY0(sp, 282 + St.blink_sw0 * 3, 110);
        sp->clut = GetClut(256, 492);
        setRGB0(sp, 0x80, 0x80, 0x80);
    }

    if (pSt->Sub_rtn1 < GET_FILE_STEP_NEXT_OUT)
    {
        AddPrim(pOt, sp);
    }
    sp += 2;

    setRGB0(sp, 0x80, 0x80, 0x80);
    setXY0(sp, 12 - pSt->blink_sw0 * 3, 110);
    if (pSt->Sub_rtn1 == GET_FILE_STEP_PAGE && pSt->F_page_no)
    {
        AddPrim(pOt, sp);
    }

    AddPrim(pOt, &St.Dmode[0x17][G.Cbuf_id]);
}

VOID St_get_file(VOID)
{
    // page-turn scroll step per animation frame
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
    register GLOBAL* pG;
    register STATUS* pSt;
    register SCE_AOT* pAot;             // pickup object
    register ULONG Om_no;               // object model hidden once the file is taken (0xFF: none)
    register ULONG max_page;            // last page number of the selected file
    register USHORT* pData;             // its data words: id, item flag bit, model number, effect byte
    UCHAR v;                            // scroll step from add[] for this frame

    pG  = &G;
    pSt = &St;

    switch (pSt->Sub_rtn1)
    {
    case GET_FILE_STEP_PAGE:
        max_page = Memo((UINT)G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES + (INT)pSt->F_sel_file]).Page_max;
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
        if (pKeyPress(KEY_CANCEL))
        {
            pSt->Sub_rtn1 = GET_FILE_STEP_CLOSE;
            MessageSet(16, 175, MESS_ATTR_STATUS, 10, 0);
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            break;
        }
        if (SysFlag(SYS_PAD_REPEAT) && pKeyPressPad1(PAD_RIGHT | PAD_LEFT))
        {
            if (pKeyPressPad1(PAD_RIGHT))
            {
                if (max_page <= (USHORT)pSt->F_page_no)
                {
                    pSt->Sub_rtn1 = GET_FILE_STEP_PAGE_END;
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                    goto check_prev;
                }
                pSt->F_page_no++;
                pSt->Sub_rtn1 = GET_FILE_STEP_NEXT_OUT;
            }
            else
            {
check_prev:
                if (!pKeyPressPad1(PAD_LEFT) || pSt->F_page_no == 0)
                {
                    break;
                }
                pSt->F_page_no--;
                pSt->Sub_rtn1 = GET_FILE_STEP_PREV_OUT;
            }
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PAGE, SE_2D, NULL);
            pSt->Fread_char = 1;
            Task_execute(TASK_AUX, file_moji_load);
        }
        break;
    case GET_FILE_STEP_PAGE_END:
        if (SysFlag(SYS_PAD_REPEAT) && pKeyPressPad1(PAD_LEFT))
        {
            pSt->Sub_rtn1 = GET_FILE_STEP_PAGE;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        }
        if (pKeyPress(KEY_CONFIRM | KEY_CANCEL))
        {
            pSt->Sub_rtn1 = GET_FILE_STEP_CLOSE;
            MessageSet(16, 175, MESS_ATTR_STATUS, 10, 0);
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        }
        break;
    case GET_FILE_STEP_NEXT_OUT:
    case GET_FILE_STEP_NEXT_IN:
        if (pSt->Sub_rtn2++ >= 0xB)
        {
            if (pSt->Sub_rtn1 == GET_FILE_STEP_NEXT_OUT)
            {
                if (Task_status(TASK_AUX) != TCB_FREE)
                {
                    pSt->Sub_rtn2 = FILE_LOAD_WAIT;
                    break;
                }
                SetTexturePage(23, 10);
                Mapping_tim((ULONG*)ST_LOAD_BUF);
                pSt->File_pos_x = 312;
                pSt->Sub_rtn1 = GET_FILE_STEP_NEXT_IN;
            }
            else
            {
                pSt->Sub_rtn1 = GET_FILE_STEP_PAGE;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
            break;
        }
        v = (pSt->Sub_rtn1 == GET_FILE_STEP_NEXT_OUT) ? add[pSt->Sub_rtn2] : add[0xB - (UINT)pSt->Sub_rtn2];
        pSt->File_pos_x -= v;
        break;
    case GET_FILE_STEP_PREV_OUT:
    case GET_FILE_STEP_PREV_IN:
        if (pSt->Sub_rtn2++ >= 0xB)
        {
            if (pSt->Sub_rtn1 == GET_FILE_STEP_PREV_OUT)
            {
                if (Task_status(TASK_AUX) != TCB_FREE)
                {
                    pSt->Sub_rtn2 = FILE_LOAD_WAIT;
                    break;
                }
                SetTexturePage(23, 10);
                Mapping_tim((ULONG*)ST_LOAD_BUF);
                pSt->File_pos_x = -262;
                pSt->Sub_rtn1 = GET_FILE_STEP_PREV_IN;
            }
            else
            {
                pSt->Sub_rtn1 = GET_FILE_STEP_PAGE;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
            break;
        }
        v = (pSt->Sub_rtn1 == GET_FILE_STEP_PREV_OUT) ? add[pSt->Sub_rtn2] : add[0xB - (UINT)pSt->Sub_rtn2];
        pSt->File_pos_x = v + pSt->File_pos_x;
        break;
    case GET_FILE_STEP_CLOSE:
        goto get_item;
    default:
        return;
    }
    St_disp_file2();
    return;

    // GET_FILE_STEP_CLOSE: nothing is drawn here
get_item:
    if (!MessageFlag(MESS_ON))
    {
        pAot = G.pAot_data;
        pAot->Id = SCE_NOTHING;
        if (AotType(pAot, SAT_POINT4))
        {
            pData = (USHORT*)&pAot->Data + 4;
        }
        else
        {
            pData = (USHORT*)&pAot->Data;
        }
        pG->SaveData.Get_id = pData[0];
        if (G.SaveData.Stage_no >= STAGE_5)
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
            UCHAR extra = ((UCHAR*)pData)[7];   // effect byte; the size field gives the Esp_kill type (0 is not mapped to 1, unlike St_get_item)
            if ((extra & ITEM_ACTION_80) != 0)
            {
                Esp_kill(ESP_ID_FIRE, (UCHAR)((extra & ITEM_ACTION_SIZE_MASK) >> (ITEM_ACTION_SIZE_SHIFT - ESP_TYPE_CLUT_SHIFT)) | ESP_TYPE(7, 0), (MATRIX*)G.Ob_model[Om_no].M);
            }
        }
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
        pSt->Sub_rtn0 = ST_FADE_SET;
    }
}
