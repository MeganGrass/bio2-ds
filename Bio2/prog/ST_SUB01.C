/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB01.C
 */

#include "DEF\TYPES.H"
#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "ST_SUB01.H"
#include "CD.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "SND.H"
#include "STATUS.H"
#include "ST_SUB04.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\MEM_MAP.H"
#include "DEF\PAD_DEF.H"

SHORT Move_x;   // pulse value 0..0x3F that colours the item box highlight lines
USHORT sw;      // pulse direction of Move_x, non-zero = falling

VOID St_init01(VOID)
{
    register STATUS* pSt;   // local alias for global St status-screen state
    register GLOBAL* pG;    // local alias for global G game state
    register ULONG i;  // visible item box row, counted down

    pSt = &St;

    Cd_read(ITEMALL_PIX, (ULONG*)ST_ITEM_IMG, 0, (UCHAR*)"ITEM_ALL");
    pSt->Main_rtn = 1;
    St.Sub_rtn0 = 3;

    St.Ibox_moxe = 0;
    St.Ibox_sel = 0;

    St_init_itembox();

    SetDrawMode(&pSt->Dmode[0x14][0], 0, 0, (G.Ob_model[St.Itembox_tpage].Tpage & 0xF) | 0x80, 0);
    SetDrawMode(&pSt->Dmode[0x14][1], 0, 0, (G.Ob_model[St.Itembox_tpage].Tpage & 0xF) | 0x80, 0);

    pG = &G;
    Pix_trans_pl(7, pG->SaveData.Item_boxwork[pSt->Ibox_sel].Id,
        (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_boxwork[pSt->Ibox_sel].Id * 0x4B0));

    Move_x = 1;
    sw = 0;

    i = 5;
    do
    {
        i--;
        Pix_trans_pl(i * 3 + 10, pG->SaveData.Item_boxwork[(pSt->Ibox_sel + i) & 0x3F].Id,
            (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_boxwork[(pSt->Ibox_sel + i) & 0x3F].Id * 0x4B0));
    } while (i != 0);

    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x1800, FADE_MASK_RGB, 1);
    do
    {
        Task_sleep(1);

        St_disp_itembox();
        St_disp_itemlist();
        St_disp_num();
        St_disp_equip();
        St_disp_message();
        St_disp_name(0x10, 0xAF, MOJI_PRI(2), pG->SaveData.Item_work[pSt->Icursol_main].Id);
        St_disp_cursol0(pG->SaveData.Item_work[pSt->Icursol_main].Size);
    } while (Fade_status(0) == 0);
}

VOID St_main01(VOID)
{
    static CODE_PTR St_itembox_proc_tbl[4] =
    {
        St_fade_out_set,    // 0 //
        St_fade_out_wait,   // 1 //
        St_select_menu_m,   // 2 //
        St_select_item_m    // 3 //
    };

    St.Exit_flg = 1;
    ((CODE_PTR)(St_itembox_proc_tbl[St.Sub_rtn0]))();
    St_disp_itembox();
    St_disp_itemlist();
    St_disp_num();
    St_disp_equip();
    St_disp_message();
}

VOID St_select_menu_m(VOID)
{
    if ((G.Padd1 & PAD_DOWN) != 0)
    {
        UCHAR* pRtn = &St.Sub_rtn0;  // local alias for St.Sub_rtn0

        St.Icursol_main = 1;
        (*pRtn)++;
        Snd_se_stad(SOUND_CORE_CURSOR, NULL);
    }
    else
    {
        if ((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) != 0)
        {
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
            St.Sub_rtn0 = 0;
        }
    }
}

VOID St_select_item_m(VOID)
{
    register STATUS* pSt;   // local alias for global St status-screen state
    register GLOBAL* pG;    // local alias for global G game state
    register ULONG c_old;   // item-list cursor before this frame's d-pad move; set to 10 when up leaves the list
    register LONG i;  // visible item box row
    ULONG nsel;             // new Ibox_sel (item box top slot) after a one-step up scroll or a five-slot jump
    ULONG id;               // item id whose icon image is being transferred

    pSt = &St;
    pG = &G;

    switch (pSt->Sub_rtn1)
    {
    case 0:
        c_old = (ULONG)pSt->Icursol_main;
        if ((INT)G.System_flg < 0)
        {
            if (((pG->Padd1 & PAD_RIGHT) != 0) && ((INT)c_old < (INT)(pG->SaveData.Max_item_num - 1)))
            {
                if (pG->SaveData.Item_work[c_old].Size == 1)
                {
                    pSt->Icursol_main++;
                }
                pSt->Icursol_main++;
            }
            if (((pG->Padd1 & PAD_LEFT) != 0) && (ULONG)pSt->Icursol_main != 0 && (ULONG)pSt->Icursol_main != 10)
            {
                if (pG->SaveData.Item_work[(ULONG)pSt->Icursol_main].Size == 2)
                {
                    UCHAR tmp;  // cursor value before the decrement below: the 2-slot item's first slot, or 2 when on slot 1 (which stays on slot 1)

                    if ((ULONG)pSt->Icursol_main == 1)
                    {
                        tmp = pSt->Icursol_main + 1;
                    }
                    else
                    {
                        tmp = pSt->Icursol_main - 1;
                    }
                    pSt->Icursol_main = tmp;
                }
                pSt->Icursol_main--;
            }
            if ((pG->Padd1 & PAD_DOWN) != 0)
            {
                if ((INT)(ULONG)pSt->Icursol_main < (INT)(pG->SaveData.Max_item_num - 2))
                {
                    pSt->Icursol_main += 2;
                }
                else if ((ULONG)pSt->Icursol_main == 10)
                {
                    pSt->Icursol_main = 1;
                }
            }
            if ((pG->Padd1 & PAD_UP) != 0)
            {
                if ((ULONG)pSt->Icursol_main >= 2 && (ULONG)pSt->Icursol_main != 10)
                {
                    pSt->Icursol_main -= 2;
                }
                else
                {
                    c_old = 10;
                    pSt->Sub_rtn0--;
                }
            }
            if (c_old != (ULONG)pSt->Icursol_main)
            {
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        if ((pG->Key_trg & KEY_CONFIRM) != 0)
        {
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
            pSt->Sub_rtn1 = 1;
        }
        else if ((pG->Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            pSt->Sub_rtn0 = 0;
        }
        else if (ST_EXIT_TRG != 0 && St.Exit_flg == 1)
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            // state 1 is St_fade_out_wait, so St_fade_out_set is skipped and no fade-out is started
            St.Sub_rtn0 = 1;
        }
        break;

    case 1:
        if ((INT)G.System_flg < 0)
        {
            if ((pG->Padd1 & PAD_UP) != 0)
            {
                Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x14, SE_2D), NULL);
                pSt->Sub_rtn1 = 2;
                id = (ULONG)pG->SaveData.Item_boxwork[(pSt->Ibox_sel - 1) & 0x3F].Id;
                Pix_trans_pl(7, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
                break;
            }
            if ((pG->Padd1 & PAD_DOWN) != 0)
            {
                Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x14, SE_2D), NULL);
                pSt->Sub_rtn1 = 3;
                id = (ULONG)pG->SaveData.Item_boxwork[(pSt->Ibox_sel + 5) & 0x3F].Id;
                Pix_trans_pl(7, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
                break;
            }
            // scrolling by five slots continues in case 2 at no_name_disp
            if ((pG->Padd1 & PAD_L1) != 0)
            {
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                nsel = pSt->Ibox_sel - 5;
                goto no_name_disp;
            }
            if ((pG->Padd1 & PAD_R1) != 0)
            {
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                nsel = pSt->Ibox_sel + 5;
                goto no_name_disp;
            }
        }
        if ((pG->Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            pSt->Sub_rtn1 = 0;
        }
        else if ((pG->Key_trg & KEY_CONFIRM) != 0)
        {
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
            pSt->Sub_rtn1 = 4;
        }
        break;

    case 2:
        pSt->Exit_flg = 0;
        if (pSt->Sub_rtn2++ >= 6)
        {
            if ((pG->Padd1 & PAD_UP) == 0)
            {
                pSt->Sub_rtn1 = 1;
            }
            else
            {
                Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x14, SE_2D), NULL);
            }
            pSt->Ibox_moxe = 0;
            pSt->Sub_rtn2 = 0;
            nsel = pSt->Ibox_sel - 1;
no_name_disp:
            pSt->Ibox_sel = nsel & 0x3F;
            __asm__ volatile ("" : : : "memory");  // forces Ibox_sel to reload from memory after the masked store above
            id = (ULONG)pG->SaveData.Item_boxwork[(pSt->Ibox_sel - 1) & 0x3F].Id;
            Pix_trans_pl(7, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
            for (i = 0; i < 5; i++)
            {
                id = (ULONG)pG->SaveData.Item_boxwork[((ULONG)pSt->Ibox_sel + i) & 0x3F].Id;
                Pix_trans_pl(10 + i * 3, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
            }
        }
        else
        {
            pSt->Ibox_moxe += 3;
        }
        {
            ULONG box_id = (ULONG)pG->SaveData.Item_boxwork[(pSt->Ibox_sel - 1) & 0x3F].Id;  // id of the box entry scrolling in from above

            if (box_id != ITEM_00)
            {
                St_disp_name(pSt->Ibox_pos_x + 7, St.Ibox_moxe + (pSt->Ibox_pos_y + 9), MOJI_PRI(6), box_id);
            }
            else
            {
                St_disp_name(pSt->Ibox_pos_x + 7, St.Ibox_moxe + (pSt->Ibox_pos_y + 9), MOJI_PRI(6), ITEM_NO_ITEM);
            }
        }
        break;

    case 3:
        pSt->Exit_flg = 0;
        if (pSt->Sub_rtn2++ >= 6)
        {
            if ((pG->Padd1 & PAD_DOWN) == 0)
            {
                pSt->Sub_rtn1 = 1;
            }
            else
            {
                Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x14, SE_2D), NULL);
            }
            pSt->Ibox_moxe = 0;
            pSt->Sub_rtn2 = 0;
            pSt->Ibox_sel = (pSt->Ibox_sel + 1) & 0x3F;
            id = (ULONG)pG->SaveData.Item_boxwork[(pSt->Ibox_sel + 5) & 0x3F].Id;
            Pix_trans_pl(7, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
            for (i = 0; i < 5; i++)
            {
                id = (ULONG)pG->SaveData.Item_boxwork[((ULONG)pSt->Ibox_sel + i) & 0x3F].Id;
                Pix_trans_pl(10 + i * 3, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
            }
        }
        else
        {
            pSt->Ibox_moxe -= 3;
        }
        {
            ULONG box_id = (ULONG)pG->SaveData.Item_boxwork[(pSt->Ibox_sel + 5) & 0x3F].Id;  // id of the box entry scrolling in from below

            if (box_id == ITEM_00)
            {
                St_disp_name(pSt->Ibox_pos_x + 7, (pSt->Ibox_pos_y + 0x81) + St.Ibox_moxe, MOJI_PRI(6), ITEM_NO_ITEM);
            }
            else
            {
                St_disp_name(pSt->Ibox_pos_x + 7, (pSt->Ibox_pos_y + 0x81) + St.Ibox_moxe, MOJI_PRI(6), box_id);
            }
        }
        break;

    case 4:
        pSt->Exit_flg = 0;
        pSt->Sub_rtn1 = 0;
        Exchange_item();
        break;

    case 5:
        pSt->Exit_flg = 0;
        if ((Moji.Mess_flg & MESS_ON) == 0)
        {
            pSt->Sub_rtn1 = 1;
        }
        St_disp_cursol0((ULONG)pG->SaveData.Item_work[pSt->Icursol_main].Size);
        return;
    }
    St_disp_name(0x10, 0xAF, MOJI_PRI(6), (ULONG)pG->SaveData.Item_work[pSt->Icursol_main].Id);
    St_disp_cursol0((ULONG)pG->SaveData.Item_work[pSt->Icursol_main].Size);
}

VOID Exchange_item(VOID)
{
    register STATUS* pSt;       // local alias for global St status-screen state
    register GLOBAL* pG;        // local alias for global G game state
    ITEM_WORK bk_work;          // backup of the carried item entry before it is overwritten by the swap
    register LONG space_num;    // Search_item result: first empty carried slot, or the empty-slot count in swap case 1
    register ULONG sel;         // item box slot being exchanged (Ibox_sel + 2, wrapped to 64 slots)
    register ULONG main_idx;    // carried item list slot under the cursor
    register ULONG type;        // swap case: bit1 = carried item is 2-slot, bit0 = box item is 2-slot
    register ULONG sel_id;      // item id in the selected box slot
    register ULONG sel_num;     // quantity of the selected box item, truncated to a byte
    UCHAR imax;                 // maximum stack size for sel_id
    ULONG wk_num;               // imax widened to ULONG for comparison
    ULONG count_work;           // box item quantity, then combined stack count / carried-list scan index

    pSt = &St;
    pG = &G;

    sel = (pSt->Ibox_sel + 2) & 0x3F;
    main_idx = pSt->Icursol_main;

    bk_work.Id = pG->SaveData.Item_work[main_idx].Id;
    bk_work.Num = pG->SaveData.Item_work[main_idx].Num;
    bk_work.Size = pG->SaveData.Item_work[main_idx].Size;

    type = pG->SaveData.Item_work[main_idx].Size ? 2 : 0;

    if (pG->SaveData.Item_boxwork[sel].Size)
    {
        type++;
    }

    sel_id = pG->SaveData.Item_boxwork[sel].Id;
    count_work = pG->SaveData.Item_boxwork[sel].Num;
    sel_num = (UCHAR)count_work;
    if (sel_id >= ITEM_20 && sel_id < ITEM_32)
    {
        // stack onto the cursor slot first
        if (sel_id == pG->SaveData.Item_work[main_idx].Id)
        {
            imax = Item_data_tbl[sel_id].Item_max;
            wk_num = imax;  // widened to ULONG for the comparison below
            if (pG->SaveData.Item_work[main_idx].Num == wk_num)
            {
                pG->SaveData.Item_work[main_idx].Num = (UCHAR)count_work;
                pG->SaveData.Item_boxwork[sel].Num = wk_num;
                return;
            }
            count_work = pG->SaveData.Item_work[main_idx].Num + sel_num;
            if (count_work > imax)
            {
                pG->SaveData.Item_work[main_idx].Num = Item_data_tbl[sel_id].Item_max;
                pG->SaveData.Item_boxwork[sel].Num = count_work - Item_data_tbl[sel_id].Item_max;
                return;
            }
            goto num_add;
        }
        if (pG->SaveData.Item_work[main_idx].Id == ITEM_00)
        {
            count_work = 0;

            do
            {
                if (sel_id == pG->SaveData.Item_work[count_work].Id)
                {
                    if (Item_data_tbl[sel_id].Item_max - sel_num >= pG->SaveData.Item_work[count_work].Num)
                    {
                        main_idx = count_work;
num_add:
                        pG->SaveData.Item_work[main_idx].Num += sel_num;

                        pG->SaveData.Item_boxwork[sel].Id = ITEM_00;
                        pG->SaveData.Item_boxwork[sel].Num = 0;
                        pG->SaveData.Item_boxwork[sel].Size = 0;

                        Pix_trans_pl(16, pG->SaveData.Item_boxwork[sel].Id, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_boxwork[sel].Id * 0x4B0));
                        return;
                    }
                }
            } while (++count_work < pG->SaveData.Max_item_num);
        }
    }

    switch (type)
    {
    case 0:
        if (pSt->Equip_item_no == main_idx)
        {
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = ITEM_00;
        }

        space_num = Search_item(0);
        if (space_num < main_idx)
        {
            main_idx = space_num;
        }

        pG->SaveData.Item_work[main_idx].Id = pG->SaveData.Item_boxwork[sel].Id;
        pG->SaveData.Item_work[main_idx].Num = pG->SaveData.Item_boxwork[sel].Num;
        pG->SaveData.Item_work[main_idx].Size = pG->SaveData.Item_boxwork[sel].Size;

        pG->SaveData.Item_boxwork[sel].Id = bk_work.Id;
        pG->SaveData.Item_boxwork[sel].Num = bk_work.Num;
        pG->SaveData.Item_boxwork[sel].Size = bk_work.Size;

        Pix_trans_pl(16, pG->SaveData.Item_boxwork[sel].Id, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_boxwork[sel].Id * 0x4B0));
        Pix_trans(main_idx / 2 + main_idx, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_work[main_idx].Id * 0x4B0));

        Sort_item();
        break;

    case 1:
        space_num = Search_item(1);

        if (space_num == 1 && pG->SaveData.Item_work[main_idx].Id == ITEM_00)
        {
no_space:
            Mess_set(MESS_POS(16, 175), MESS_ATTR_STATUS, 8, 0);
            pSt->Sub_rtn1 = 5;
        }
        else
        {
            if (!space_num)
            {
                goto no_space;
            }

            if (pSt->Equip_item_no == main_idx)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pG->SaveData.Item_work[main_idx].Id = ITEM_00;
            Sort_item();

            Shift_item(1);

            pG->SaveData.Item_work[0].Id = pG->SaveData.Item_work[1].Id = pG->SaveData.Item_boxwork[sel].Id;
            pG->SaveData.Item_work[0].Num = pG->SaveData.Item_work[1].Num = pG->SaveData.Item_boxwork[sel].Num;
            pG->SaveData.Item_work[0].Size = 1;
            pG->SaveData.Item_work[1].Size = 2;

            pG->SaveData.Item_boxwork[sel].Id = bk_work.Id;
            pG->SaveData.Item_boxwork[sel].Num = bk_work.Num;
            pG->SaveData.Item_boxwork[sel].Size = bk_work.Size;

            Pix_trans_pl(16, pG->SaveData.Item_boxwork[sel].Id, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_boxwork[sel].Id * 0x4B0));
            Pix_trans(0, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_work[0].Id * 0x4B0));
            Pix_trans(1, (ULONG*)(ST_ITEM_IMG + (pG->SaveData.Item_work[0].Id + 0x56) * 0x4B0));
        }
        break;

    case 2:
        if (pG->SaveData.Item_work[main_idx].Size == 2)
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx - 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pG->SaveData.Item_work[main_idx].Id = ITEM_00;
            Sort_item();

            pG->SaveData.Item_work[main_idx - 1].Id = ITEM_00;
            Sort_item();
        }
        else if (pG->SaveData.Item_work[main_idx].Size == 1)
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx + 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pG->SaveData.Item_work[main_idx].Id = ITEM_00;
            Sort_item();

            pG->SaveData.Item_work[main_idx].Id = ITEM_00;
            Sort_item();
        }

        space_num = Search_item(0);

        pG->SaveData.Item_work[space_num].Id = pG->SaveData.Item_boxwork[sel].Id;
        pG->SaveData.Item_work[space_num].Num = pG->SaveData.Item_boxwork[sel].Num;
        pG->SaveData.Item_work[space_num].Size = pG->SaveData.Item_boxwork[sel].Size;

        pG->SaveData.Item_boxwork[sel].Id = bk_work.Id;
        pG->SaveData.Item_boxwork[sel].Num = bk_work.Num;
        pG->SaveData.Item_boxwork[sel].Size = 3;

        Pix_trans_pl(16, pG->SaveData.Item_boxwork[sel].Id, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_boxwork[sel].Id * 0x4B0));
        Pix_trans(space_num / 2 + space_num, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_work[space_num].Id * 0x4B0));
        break;

    case 3:
        if (pG->SaveData.Item_work[main_idx].Size == 1)
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx + 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pG->SaveData.Item_work[main_idx].Id = pG->SaveData.Item_work[main_idx + 1].Id = pG->SaveData.Item_boxwork[sel].Id;
            pG->SaveData.Item_work[main_idx].Num = pG->SaveData.Item_work[main_idx + 1].Num = pG->SaveData.Item_boxwork[sel].Num;
            pG->SaveData.Item_work[main_idx].Size = 1;
            pG->SaveData.Item_work[main_idx + 1].Size = 2;

            pG->SaveData.Item_boxwork[sel].Id = bk_work.Id;
            pG->SaveData.Item_boxwork[sel].Num = bk_work.Num;
            pG->SaveData.Item_boxwork[sel].Size = 3;

            Pix_trans_pl(16, pG->SaveData.Item_boxwork[sel].Id, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_boxwork[sel].Id * 0x4B0));
            Pix_trans(main_idx / 2 + main_idx, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_work[main_idx].Id * 0x4B0));
            Pix_trans((main_idx + 1) / 2 + main_idx + 1, (ULONG*)(ST_ITEM_IMG + (pG->SaveData.Item_work[main_idx].Id + 0x56) * 0x4B0));
        }
        else
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx - 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pG->SaveData.Item_work[main_idx].Id = pG->SaveData.Item_work[main_idx - 1].Id = pG->SaveData.Item_boxwork[sel].Id;
            pG->SaveData.Item_work[main_idx].Num = pG->SaveData.Item_work[main_idx - 1].Num = pG->SaveData.Item_boxwork[sel].Num;
            pG->SaveData.Item_work[main_idx].Size = 2;
            pG->SaveData.Item_work[main_idx - 1].Size = 1;

            pG->SaveData.Item_boxwork[sel].Id = bk_work.Id;
            pG->SaveData.Item_boxwork[sel].Num = bk_work.Num;
            pG->SaveData.Item_boxwork[sel].Size = 3;

            Pix_trans_pl(16, pG->SaveData.Item_boxwork[sel].Id, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_boxwork[sel].Id * 0x4B0));
            Pix_trans(main_idx / 2 + main_idx, (ULONG*)(ST_ITEM_IMG + (pG->SaveData.Item_work[main_idx].Id + 0x56) * 0x4B0));
            Pix_trans((main_idx - 1) / 2 + main_idx - 1, (ULONG*)(ST_ITEM_IMG + pG->SaveData.Item_work[main_idx].Id * 0x4B0));
        }
        break;
    }
}

VOID St_init_itembox(VOID)
{
    // 25 x {u0, v0, w, h} sprite rects
    static UCHAR Ibox_char_tbl[25][4] =
    {
        {0, 248, 128, 4},    // 0 //
        {0, 252, 128, 4},    // 1 //
        {0, 240, 77, 4},     // 2 //
        {0, 244, 77, 4},     // 3 //
        {12, 60, 3, 153},    // 4 //
        {15, 60, 3, 153},    // 5 //
        {0, 228, 39, 12},    // 6 //
        {0, 0, 128, 20},     // 7 //
        {0, 20, 128, 20},    // 8 //
        {0, 40, 62, 20},     // 9 //
        {62, 40, 62, 20},    // 10 //
        {8, 60, 2, 142},     // 11 //
        {10, 60, 2, 142},    // 12 //
        {0, 60, 8, 130},     // 13 //
        {0, 202, 8, 6},      // 14 //
        {0, 214, 8, 6},      // 15 //
        {0, 190, 6, 2},      // 16 //
        {0, 190, 6, 2},      // 17 //
        {0, 190, 6, 2},      // 18 //
        {0, 190, 6, 2},      // 19 //
        {0, 190, 6, 2},      // 20 //
        {20, 78, 20, 20},    // 21 //
        {20, 116, 20, 20},   // 22 //
        {0, 164, 55, 12},    // 23 //
        {144, 46, 47, 10}    // 24 //
    };
    register POLY_FT4* pft4;    // write cursor in the ST_PRIM_A poly-FT4 buffer
    register POLY_F4* pf4;      // write cursor in the ST_PRIM_B poly-F4 buffer
    auto LINE_F2* lf2;          // write cursor in the ST_PRIM_C line buffer
    register SPRT* sp;          // write cursor in the ST_PRIM_D sprite buffer
    register ULONG clut;        // CLUT id shared by the item box sprites
    register ULONG i;  // sprite, quad or line index, counted down
    register ULONG j;  // copy counter, counted down from 2

    pft4 = ST_PRIM_A;
    pf4 = ST_PRIM_B;
    lf2 = ST_PRIM_C;
    sp = ST_PRIM_D;
    clut = GetClut(0, 0x1E7);

    // init the item box frame and button sprites
    for (i = 25; i > 0; )
    {
        i--;
        for (j = 2; j != 0; j--)
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Ibox_char_tbl[i][0];
            sp->v0 = Ibox_char_tbl[i][1];
            sp->w = (USHORT)Ibox_char_tbl[i][2];
            sp->h = (USHORT)Ibox_char_tbl[i][3];
            sp->clut = clut;
            sp++;
        }
    }

    // init the item icon quads: one for the row scrolling in and five for the visible rows
    for (i = 6; i > 0; )
    {
        i--;
        for (j = 2; j != 0; j--)
        {
            SetPolyFT4(pft4);
            pft4->u0 = 0x28;
            pft4->v0 = 0x5A + 0x1E * i;
            pft4->u1 = 0x50;
            pft4->v1 = 0x5A + 0x1E * i;
            pft4->u2 = 0x28;
            pft4->v2 = 0x78 + 0x1E * i;
            pft4->u3 = 0x50;
            pft4->v3 = 0x78 + 0x1E * i;
            pft4->tpage = GetTPage(1, 0, 0x1C0, 0x100);
            pft4->clut = GetClut(0, 0x1E5);
            pft4->code &= 0xFD;
            pft4->r0 = 0x80;
            pft4->g0 = 0x80;
            pft4->b0 = 0x80;
            pft4++;
        }
    }

    // init background poly-F4 cells
    for (i = 4; i > 0; )
    {
        i--;
        for (j = 2; j != 0; j--)
        {
            SetPolyF4(pf4);
            pf4->code |= 0x02;
            pf4->r0 = 0x20;
            pf4->g0 = 0x20;
            pf4->b0 = 0x40;
            pf4++;
        }
    }

    // init line primitives
    for (i = 6; i > 0; )
    {
        i--;
        setLineF2(lf2);
        lf2->r0 = 0x80;
        lf2->g0 = 0x20;
        lf2->b0 = 0x20;
        lf2->code &= 0xFD;
        lf2++;
    }

    St.Ibox_pos_x = 7;
    St.Ibox_pos_y = 0xE;
}

// 4 x {y offset, r, g, b} for the POLY_F4 rows
static UCHAR f4_tbl[4][4] =
{
    {26, 48, 48, 48},     // 0 //
    {46, 48, 48, 48},     // 1 //
    {87, 48, 48, 48},     // 2 //
    {107, 48, 48, 48}     // 3 //
};
// {x, y} of each of the 25 item box sprites, relative to the box origin
static SHORT Ibox_pos_tbl[25][2] =
{
    {3, 0},       // 0 //
    {3, 149},     // 1 //
    {131, 0},     // 2 //
    {131, 149},   // 3 //
    {0, 0},       // 4 //
    {208, 0},     // 5 //
    {211, 0},     // 6 //
    {6, 6},       // 7 //
    {6, 127},     // 8 //
    {134, 6},     // 9 //
    {134, 127},   // 10 //
    {4, 6},       // 11 //
    {196, 6},     // 12 //
    {199, 11},    // 13 //
    {199, 4},     // 14 //
    {199, 142},   // 15 //
    {200, 12},    // 16 //
    {200, 12},    // 17 //
    {200, 12},    // 18 //
    {200, 12},    // 19 //
    {200, 12},    // 20 //
    {94, 5},      // 21 //
    {94, 127},    // 22 //
    {248, 0},     // 23 //
    {252, 1}      // 24 //
};

VOID St_disp_itembox(VOID)
{
    register POLY_FT4* pft4;    // cursor in the ST_PRIM_A poly-FT4 buffer (2 entries per quad, one per draw buffer)
    register POLY_F4* pf4;      // cursor in the ST_PRIM_B poly-F4 buffer
    register LINE_F2* lf2;      // cursor in the ST_PRIM_C line buffer
    register SPRT* sp;          // cursor in the ST_PRIM_D sprite buffer
    register ULONG* pOt;        // ordering table slot for the box frame and sprites
    register ULONG* pOt2;       // ordering table slot for the box item icon quads; the frame and sprites use slot 2
    register ULONG x;           // item box screen origin X (Ibox_pos_x)
    register ULONG y;           // item box screen origin Y (Ibox_pos_y)
    register ULONG i;  // loop index of each draw loop, counted down
    register LONG add_x;        // icon quad width minus 1: 0x30 for a 2-slot item, 0x18 otherwise
    register LONG add_y;        // vertical offset of the incoming icon quad: -20 scrolling up, 100 scrolling down
    register LONG sel;          // box slot offset from Ibox_sel of the row being scrolled in
    register GLOBAL* pG;        // local alias for global G game state
    register STATUS* pSt;       // local alias for global St status-screen state

    pG = &G;
    pSt = &St;
    pft4 = ST_PRIM_A;
    pf4 = ST_PRIM_B;
    lf2 = ST_PRIM_C;
    sp = ST_PRIM_D;

    pOt = &G.Ot0[pG->Cbuf_id][2];
#ifdef LOCALE_JA_JP
    pOt2 = &G.Ot0[pG->Cbuf_id][4];
#else
    pOt2 = &G.Ot0[pG->Cbuf_id][6];
#endif
    x = pSt->Ibox_pos_x;
    y = pSt->Ibox_pos_y;

    if (pG->Cbuf_id)
    {
        sp++;
        pft4++;
        lf2++;
        pf4++;
    }

    // ramp the Move_x pulse between 0 and 0x3F
    if (sw)
    {
        Move_x -= 2;
    }
    else
    {
        Move_x += 2;
    }
    if (Move_x >= 0x3F)
    {
        Move_x = 0x3F;
        sw = 1;
    }
    if (Move_x <= 0)
    {
        Move_x = 0;
        sw = 0;
    }

    i = 4;
    do
    {
        i--;
        setXY4(pf4, x + 6, f4_tbl[i][0] + y, x + 0xC5, f4_tbl[i][0] + y, x + 6, f4_tbl[i][0] + y + 20, x + 0xC5, f4_tbl[i][0] + y + 20);
        setRGB0(pf4, f4_tbl[i][1], f4_tbl[i][2], f4_tbl[i][3]);
        AddPrim(pOt, pf4);
        pf4 += 2;
    } while (i);

    // sprite 24, lit while Sub_rtn0 is 2 (St_select_menu_m)
    setXY0(sp, Ibox_pos_tbl[24][0] + x, Ibox_pos_tbl[24][1] + y);
    sp->clut = GetClut(0x100, 0x1F0);
    if (pSt->Sub_rtn0 == 2)
    {
        setRGB0(sp, 0x80, 0x80, 0x80);
    }
    else
    {
        setRGB0(sp, 0x40, 0x40, 0x40);
    }
    AddPrim(pOt, sp);
    sp += 2;
    AddPrim(pOt, &St.Dmode[11][pG->Cbuf_id]);

    setXY0(sp, Ibox_pos_tbl[23][0] + x, Ibox_pos_tbl[23][1] + y);
    sp->clut = GetClut(0, 0x1E4);
    AddPrim(pOt, sp);
    sp += 2;
    AddPrim(pOt, &St.Dmode[1][pG->Cbuf_id]);

    // down arrow
    setXY0(sp, Ibox_pos_tbl[22][0] + x, Ibox_pos_tbl[22][1] + y);
    if ((pG->Padd1 & (PAD_R1 | PAD_DOWN)) && pSt->Sub_rtn1)
    {
        setUV0(sp, 0x12, 0x64);
    }
    else
    {
        setUV0(sp, 0x12, 0x78);
    }
    AddPrim(pOt, sp);
    sp += 2;

    // up arrow
    setXY0(sp, Ibox_pos_tbl[21][0] + x, Ibox_pos_tbl[21][1] + y);
    if ((pG->Padd1 & (PAD_L1 | PAD_UP)) && pSt->Sub_rtn1)
    {
        setUV0(sp, 0x12, 0x3C);
    }
    else
    {
        setUV0(sp, 0x12, 0x50);
    }
    AddPrim(pOt, sp);
    sp += 2;

    // sprites 20..16: five marks whose y follows the box slot numbers in view
    i = 5;
    do
    {
        i--;
        setXY0(sp, Ibox_pos_tbl[20 - i][0] + x, Ibox_pos_tbl[20 - i][1] + y + ((pSt->Ibox_sel + i) & 0x3F) * 2);
        AddPrim(pOt, sp);
        sp += 2;
    } while (i);

    i = 16;
    do
    {
        i--;
        setXY0(sp, Ibox_pos_tbl[i][0] + x, Ibox_pos_tbl[i][1] + y);
        AddPrim(pOt, sp);
        sp += 2;
    } while (i);
    AddPrim(pOt, &St.Dmode[20][pG->Cbuf_id]);

    if (pSt->Sub_rtn1 == 2 || pSt->Sub_rtn1 == 3)
    {
        if (pSt->Sub_rtn1 == 2)
        {
            add_y = -20;
            sel = -1;
        }
        if (pSt->Sub_rtn1 == 3)
        {
            add_y = 100;
            sel = 5;
        }
        if (pG->SaveData.Item_boxwork[(pSt->Ibox_sel + sel) & 0x3F].Size)
        {
            add_x = 0x30;
            setUV4(pft4, 40, 60, 120, 60, 40, 90, 120, 90);
        }
        else
        {
            setUV4(pft4, 40, 60, 80, 60, 40, 90, 80, 90);
            add_x = 0x18;
        }
        setXY4(pft4, pSt->Ibox_pos_x + 0x92, pSt->Ibox_pos_y + 0x1B + add_y + pSt->Ibox_moxe, pSt->Ibox_pos_x + add_x + 0x93, pSt->Ibox_pos_y + 0x1B + add_y + pSt->Ibox_moxe, pSt->Ibox_pos_x + 0x92, pSt->Ibox_pos_y + 0x2E + add_y + pSt->Ibox_moxe, pSt->Ibox_pos_x + add_x + 0x93, pSt->Ibox_pos_y + 0x2E + add_y + pSt->Ibox_moxe);
        addPrim(pOt2, pft4);
    }
    pft4 += 2;

    // five visible box rows: icon quad and name (name 100 for an empty slot)
    i = 5;
    do
    {
        i--;
        if (pG->SaveData.Item_boxwork[(pSt->Ibox_sel + i) & 0x3F].Size)
        {
            add_x = 0x30;
            setUV4(pft4, 40, i * 30 + 90, 120, i * 30 + 90, 40, i * 30 + 120, 120, i * 30 + 120);
        }
        else
        {
            setUV4(pft4, 40, i * 30 + 90, 80, i * 30 + 90, 40, i * 30 + 120, 80, i * 30 + 120);
            add_x = 0x18;
        }
        setXY4(pft4, x + 0x92, y + 0x1B + i * 20 + pSt->Ibox_moxe, x + add_x + 0x93, y + 0x1B + i * 20 + pSt->Ibox_moxe, x + 0x92, y + 0x2E + i * 20 + pSt->Ibox_moxe, x + add_x + 0x93, y + 0x2E + i * 20 + pSt->Ibox_moxe);
        addPrim(pOt2, pft4);
        pft4 += 2;

        if (pG->SaveData.Item_boxwork[(i + pSt->Ibox_sel) & 0x3F].Id)
        {
            St_disp_name(x + 7, i * 20 + 0x1D + y + pSt->Ibox_moxe, MOJI_PRI(6), pG->SaveData.Item_boxwork[(i + pSt->Ibox_sel) & 0x3F].Id);
        }
        else
        {
            St_disp_name(x + 7, i * 20 + 0x1D + y + pSt->Ibox_moxe, MOJI_PRI(6), ITEM_NO_ITEM);
        }
    } while (i);

    // line marking where the box list wraps from slot 63 to 0, drawn when that point is near the view
    setXY2(lf2, x + 6, y + 7 + (0x3F - ((pSt->Ibox_sel - 4) & 0x3F)) * 20 + pSt->Ibox_moxe, x + 0xC4, y + 7 + (0x3F - ((pSt->Ibox_sel - 4) & 0x3F)) * 20 + pSt->Ibox_moxe);
    if ((ULONG)((pSt->Ibox_sel + 2) & 0x3F) < 5 || ((pSt->Ibox_sel + 2) & 0x3F) == 0x3F)
    {
        AddPrim(pOt, lf2);
    }
    lf2 += 2;

    // two highlight bars
    i = 2;
    do
    {
        i--;
        setXY2(lf2, x + 6, y + 0x42 + i * 20, x + 0xC4, y + 0x42 + i * 20);
        if (pSt->Sub_rtn1)
        {
            setRGB0(lf2, Move_x + 0x50, Move_x + 0x40, Move_x & 0x1F);
        }
        else
        {
            setRGB0(lf2, 0x30, 0x20, 8);
        }
        AddPrim(pOt, lf2);
        lf2 += 2;
    } while (i);
}
