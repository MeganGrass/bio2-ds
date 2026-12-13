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

#include "TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "ST_SUB01.H"
#include "CD.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "PAD.H"
#include "SND.H"
#include "STATUS.H"
#include "ST_SUB04.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_MESSAGE.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "MEM_MAP.H"
#include "INPUT\PAD_DEF.H"
#include "SCE\SCE_FADE.H"

SHORT Move_x;  // highlight line pulse, 0..0x3F
USHORT sw;     // Move_x pulse direction, nonzero when falling

VOID St_init01(VOID)
{
    register STATUS* pSt;
    register GLOBAL* pG;
    register ULONG i;  // item box row, counted down

    pSt = &St;

    Cd_read(ITEMALL_PIX, (ULONG*)ST_ITEM_IMG, CD_READ_VSYNC, (UCHAR*)"ITEM_ALL");
    pSt->Main_rtn = ST_PHASE_MAIN;
    St.Sub_rtn0 = ST_BOX_ITEM;

    St.Ibox_moxe = 0;
    St.Ibox_sel = 0;

    St_init_itembox();

    SetDrawMode(&pSt->Dmode[0x14][0], 0, 0, (G.Ob_model[St.Itembox_tpage].Tpage & 0xF) | 0x80, 0);
    SetDrawMode(&pSt->Dmode[0x14][1], 0, 0, (G.Ob_model[St.Itembox_tpage].Tpage & 0xF) | 0x80, 0);

    pG = &G;
    Pix_trans_pl(7, pStorage(pSt->Ibox_sel).Id,
        (ULONG*)(ST_ITEM_IMG + pStorage(pSt->Ibox_sel).Id * 0x4B0));

    Move_x = 1;
    sw = 0;

    i = 5;
    do
    {
        i--;
        Pix_trans_pl(i * 3 + 10, pStorage((pSt->Ibox_sel + i) & 0x3F).Id,
            (ULONG*)(ST_ITEM_IMG + pStorage((pSt->Ibox_sel + i) & 0x3F).Id * 0x4B0));
    } while (i != 0);

    FadeSet(0, FADE_BLEND_SUB, -6144, FADE_MASK_RGB, 1);
    do
    {
        Task_sleep(1);

        St_disp_itembox();
        St_disp_itemlist();
        St_disp_num();
        St_disp_equip();
        St_disp_message();
        St_disp_name(0x10, 0xAF, MOJI_PRI_TEXT, pInventory(pSt->Icursol_main).Id);
        St_disp_cursol0(pInventory(pSt->Icursol_main).Size);
    } while (Fade_status(0) == 0);
}

VOID St_main01(VOID)
{
    // handler per St.Sub_rtn0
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
    if (KeyPressPad1(PAD_DOWN))
    {
        UCHAR* pRtn = &St.Sub_rtn0;

        St.Icursol_main = 1;
        (*pRtn)++;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
    }
    else
    {
        if (KeyPress(KEY_CONFIRM | KEY_CANCEL))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
            St.Sub_rtn0 = ST_FADE_SET;
        }
    }
}

VOID St_select_item_m(VOID)
{
    register STATUS* pSt;
    register GLOBAL* pG;
    register ULONG c_old;  // list cursor before this frame's input; 10 once up leaves the list
    register LONG i;       // box row
    ULONG nsel;            // new Ibox_sel after a one-slot up scroll or a five-slot jump
    ULONG id;              // item id whose icon is being transferred

    pSt = &St;
    pG = &G;

    switch (pSt->Sub_rtn1)
    {
    case BOX_STEP_LIST:
        c_old = (ULONG)pSt->Icursol_main;
        if (SysFlag(SYS_PAD_REPEAT))
        {
            if (pKeyPressPad1(PAD_RIGHT) && ((INT)c_old < (INT)(pG->SaveData.Max_item_num - 1)))
            {
                if (pInventory(c_old).Size == 1)
                {
                    pSt->Icursol_main++;
                }
                pSt->Icursol_main++;
            }
            if (pKeyPressPad1(PAD_LEFT) && (ULONG)pSt->Icursol_main != 0 && (ULONG)pSt->Icursol_main != 10)
            {
                if (pInventory((ULONG)pSt->Icursol_main).Size == 2)
                {
                    UCHAR tmp;  // cursor value before the final decrement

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
            if (pKeyPressPad1(PAD_DOWN))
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
            if (pKeyPressPad1(PAD_UP))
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
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
        }
        if (pKeyPress(KEY_CONFIRM))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
            pSt->Sub_rtn1 = BOX_STEP_BOX;
        }
        else if (pKeyPress(KEY_CANCEL))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            pSt->Sub_rtn0 = ST_FADE_SET;
        }
        else if (ST_EXIT_TRG != 0 && St.Exit_flg == 1)
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            // ST_FADE_WAIT skips St_fade_out_set, so no fade-out starts
            St.Sub_rtn0 = ST_FADE_WAIT;
        }
        break;

    case BOX_STEP_BOX:
        if (SysFlag(SYS_PAD_REPEAT))
        {
            if (pKeyPressPad1(PAD_UP))
            {
                SoundEffect(SE_BANK_ROOM, 0x14, SE_2D, NULL);
                pSt->Sub_rtn1 = BOX_STEP_SCROLL_UP;
                id = (ULONG)pStorage((pSt->Ibox_sel - 1) & 0x3F).Id;
                Pix_trans_pl(7, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
                break;
            }
            if (pKeyPressPad1(PAD_DOWN))
            {
                SoundEffect(SE_BANK_ROOM, 0x14, SE_2D, NULL);
                pSt->Sub_rtn1 = BOX_STEP_SCROLL_DOWN;
                id = (ULONG)pStorage((pSt->Ibox_sel + 5) & 0x3F).Id;
                Pix_trans_pl(7, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
                break;
            }
            // five-slot jump continues at no_name_disp in BOX_STEP_SCROLL_UP
            if (pKeyPressPad1(PAD_L1))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                nsel = pSt->Ibox_sel - 5;
                goto no_name_disp;
            }
            if (pKeyPressPad1(PAD_R1))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                nsel = pSt->Ibox_sel + 5;
                goto no_name_disp;
            }
        }
        if (pKeyPress(KEY_CANCEL))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            pSt->Sub_rtn1 = BOX_STEP_LIST;
        }
        else if (pKeyPress(KEY_CONFIRM))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
            pSt->Sub_rtn1 = BOX_STEP_EXCHANGE;
        }
        break;

    case BOX_STEP_SCROLL_UP:
        pSt->Exit_flg = 0;
        if (pSt->Sub_rtn2++ >= 6)
        {
            if (!pKeyPressPad1(PAD_UP))
            {
                pSt->Sub_rtn1 = BOX_STEP_BOX;
            }
            else
            {
                SoundEffect(SE_BANK_ROOM, 0x14, SE_2D, NULL);
            }
            pSt->Ibox_moxe = 0;
            pSt->Sub_rtn2 = 0;
            nsel = pSt->Ibox_sel - 1;
no_name_disp:
            pSt->Ibox_sel = nsel & 0x3F;
            __asm__ volatile ("" : : : "memory");  // barrier: reloads Ibox_sel after the masked store
            id = (ULONG)pStorage((pSt->Ibox_sel - 1) & 0x3F).Id;
            Pix_trans_pl(7, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
            for (i = 0; i < 5; i++)
            {
                id = (ULONG)pStorage(((ULONG)pSt->Ibox_sel + i) & 0x3F).Id;
                Pix_trans_pl(10 + i * 3, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
            }
        }
        else
        {
            pSt->Ibox_moxe += 3;
        }
        {
            ULONG box_id = (ULONG)pStorage((pSt->Ibox_sel - 1) & 0x3F).Id;  // box entry scrolling in from above

            if (box_id != ITEM_00)
            {
                St_disp_name(pSt->Ibox_pos_x + 7, St.Ibox_moxe + (pSt->Ibox_pos_y + 9), MOJI_PRI_BACK, box_id);
            }
            else
            {
                St_disp_name(pSt->Ibox_pos_x + 7, St.Ibox_moxe + (pSt->Ibox_pos_y + 9), MOJI_PRI_BACK, ITEM_NO_ITEM);
            }
        }
        break;

    case BOX_STEP_SCROLL_DOWN:
        pSt->Exit_flg = 0;
        if (pSt->Sub_rtn2++ >= 6)
        {
            if (!pKeyPressPad1(PAD_DOWN))
            {
                pSt->Sub_rtn1 = BOX_STEP_BOX;
            }
            else
            {
                SoundEffect(SE_BANK_ROOM, 0x14, SE_2D, NULL);
            }
            pSt->Ibox_moxe = 0;
            pSt->Sub_rtn2 = 0;
            pSt->Ibox_sel = (pSt->Ibox_sel + 1) & 0x3F;
            id = (ULONG)pStorage((pSt->Ibox_sel + 5) & 0x3F).Id;
            Pix_trans_pl(7, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
            for (i = 0; i < 5; i++)
            {
                id = (ULONG)pStorage(((ULONG)pSt->Ibox_sel + i) & 0x3F).Id;
                Pix_trans_pl(10 + i * 3, id, (ULONG*)(ST_ITEM_IMG + id * 0x4B0));
            }
        }
        else
        {
            pSt->Ibox_moxe -= 3;
        }
        {
            ULONG box_id = (ULONG)pStorage((pSt->Ibox_sel + 5) & 0x3F).Id;  // box entry scrolling in from below

            if (box_id == ITEM_00)
            {
                St_disp_name(pSt->Ibox_pos_x + 7, (pSt->Ibox_pos_y + 0x81) + St.Ibox_moxe, MOJI_PRI_BACK, ITEM_NO_ITEM);
            }
            else
            {
                St_disp_name(pSt->Ibox_pos_x + 7, (pSt->Ibox_pos_y + 0x81) + St.Ibox_moxe, MOJI_PRI_BACK, box_id);
            }
        }
        break;

    case BOX_STEP_EXCHANGE:
        pSt->Exit_flg = 0;
        pSt->Sub_rtn1 = BOX_STEP_LIST;
        Exchange_item();
        break;

    case BOX_STEP_NO_SPACE:
        pSt->Exit_flg = 0;
        if (!MessageFlag(MESS_ON))
        {
            pSt->Sub_rtn1 = BOX_STEP_BOX;
        }
        St_disp_cursol0((ULONG)pInventory(pSt->Icursol_main).Size);
        return;
    }
    St_disp_name(0x10, 0xAF, MOJI_PRI_BACK, (ULONG)pInventory(pSt->Icursol_main).Id);
    St_disp_cursol0((ULONG)pInventory(pSt->Icursol_main).Size);
}

VOID Exchange_item(VOID)
{
    register STATUS* pSt;
    register GLOBAL* pG;
    ITEM_WORK bk_work;        // carried item entry, saved before the swap
    register LONG space_num;  // Search_item result: first empty carried slot, or the empty-slot count in case 1
    register ULONG sel;       // box slot being exchanged (Ibox_sel + 2, wrapped to 64)
    register ULONG main_idx;  // carried list slot under the cursor
    register ULONG type;      // bit 1: carried item is 2-slot, bit 0: box item is 2-slot
    register ULONG sel_id;    // item id in the box slot
    register ULONG sel_num;   // quantity of the box item, as a byte
    UCHAR imax;               // Item_max of sel_id
    ULONG wk_num;             // imax widened to ULONG for the comparison
    ULONG count_work;         // box quantity, then combined count or carried list scan index

    pSt = &St;
    pG = &G;

    sel = (pSt->Ibox_sel + 2) & 0x3F;
    main_idx = pSt->Icursol_main;

    bk_work.Id = pInventory(main_idx).Id;
    bk_work.Num = pInventory(main_idx).Num;
    bk_work.Size = pInventory(main_idx).Size;

    type = pInventory(main_idx).Size ? 2 : 0;

    if (pStorage(sel).Size)
    {
        type++;
    }

    sel_id = pStorage(sel).Id;
    count_work = pStorage(sel).Num;
    sel_num = (UCHAR)count_work;
    if (sel_id >= ITEM_20 && sel_id < ITEM_32)
    {
        // ids 20..31: merge the counts into a matching stack
        if (sel_id == pInventory(main_idx).Id)
        {
            imax = Item(sel_id).Item_max;
            wk_num = imax;
            if (pInventory(main_idx).Num == wk_num)
            {
                pInventory(main_idx).Num = (UCHAR)count_work;
                pStorage(sel).Num = wk_num;
                return;
            }
            count_work = pInventory(main_idx).Num + sel_num;
            if (count_work > imax)
            {
                pInventory(main_idx).Num = Item(sel_id).Item_max;
                pStorage(sel).Num = count_work - Item(sel_id).Item_max;
                return;
            }
            goto num_add;
        }
        if (pInventory(main_idx).Id == ITEM_00)
        {
            count_work = 0;

            do
            {
                if (sel_id == pInventory(count_work).Id)
                {
                    if (Item(sel_id).Item_max - sel_num >= pInventory(count_work).Num)
                    {
                        main_idx = count_work;
num_add:
                        pInventory(main_idx).Num += sel_num;

                        pStorage(sel).Id = ITEM_00;
                        pStorage(sel).Num = 0;
                        pStorage(sel).Size = 0;

                        Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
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

        pInventory(main_idx).Id = pStorage(sel).Id;
        pInventory(main_idx).Num = pStorage(sel).Num;
        pInventory(main_idx).Size = pStorage(sel).Size;

        pStorage(sel).Id = bk_work.Id;
        pStorage(sel).Num = bk_work.Num;
        pStorage(sel).Size = bk_work.Size;

        Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
        Pix_trans(main_idx / 2 + main_idx, (ULONG*)(ST_ITEM_IMG + pInventory(main_idx).Id * 0x4B0));

        Sort_item();
        break;

    case 1:
        space_num = Search_item(1);

        if (space_num == 1 && pInventory(main_idx).Id == ITEM_00)
        {
no_space:
            MessageSet(16, 175, MESS_ATTR_STATUS, 8, 0);
            pSt->Sub_rtn1 = BOX_STEP_NO_SPACE;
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

            pInventory(main_idx).Id = ITEM_00;
            Sort_item();

            Shift_item(1);

            pInventory(0).Id = pInventory(1).Id = pStorage(sel).Id;
            pInventory(0).Num = pInventory(1).Num = pStorage(sel).Num;
            pInventory(0).Size = 1;
            pInventory(1).Size = 2;

            pStorage(sel).Id = bk_work.Id;
            pStorage(sel).Num = bk_work.Num;
            pStorage(sel).Size = bk_work.Size;

            Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
            Pix_trans(0, (ULONG*)(ST_ITEM_IMG + pInventory(0).Id * 0x4B0));
            Pix_trans(1, (ULONG*)(ST_ITEM_IMG + (pInventory(0).Id + 0x56) * 0x4B0));
        }
        break;

    case 2:
        if (pInventory(main_idx).Size == 2)
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx - 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pInventory(main_idx).Id = ITEM_00;
            Sort_item();

            pInventory(main_idx - 1).Id = ITEM_00;
            Sort_item();
        }
        else if (pInventory(main_idx).Size == 1)
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx + 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pInventory(main_idx).Id = ITEM_00;
            Sort_item();

            pInventory(main_idx).Id = ITEM_00;
            Sort_item();
        }

        space_num = Search_item(0);

        pInventory(space_num).Id = pStorage(sel).Id;
        pInventory(space_num).Num = pStorage(sel).Num;
        pInventory(space_num).Size = pStorage(sel).Size;

        pStorage(sel).Id = bk_work.Id;
        pStorage(sel).Num = bk_work.Num;
        pStorage(sel).Size = 3;

        Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
        Pix_trans(space_num / 2 + space_num, (ULONG*)(ST_ITEM_IMG + pInventory(space_num).Id * 0x4B0));
        break;

    case 3:
        if (pInventory(main_idx).Size == 1)
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx + 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pInventory(main_idx).Id = pInventory(main_idx + 1).Id = pStorage(sel).Id;
            pInventory(main_idx).Num = pInventory(main_idx + 1).Num = pStorage(sel).Num;
            pInventory(main_idx).Size = 1;
            pInventory(main_idx + 1).Size = 2;

            pStorage(sel).Id = bk_work.Id;
            pStorage(sel).Num = bk_work.Num;
            pStorage(sel).Size = 3;

            Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
            Pix_trans(main_idx / 2 + main_idx, (ULONG*)(ST_ITEM_IMG + pInventory(main_idx).Id * 0x4B0));
            Pix_trans((main_idx + 1) / 2 + main_idx + 1, (ULONG*)(ST_ITEM_IMG + (pInventory(main_idx).Id + 0x56) * 0x4B0));
        }
        else
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx - 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pInventory(main_idx).Id = pInventory(main_idx - 1).Id = pStorage(sel).Id;
            pInventory(main_idx).Num = pInventory(main_idx - 1).Num = pStorage(sel).Num;
            pInventory(main_idx).Size = 2;
            pInventory(main_idx - 1).Size = 1;

            pStorage(sel).Id = bk_work.Id;
            pStorage(sel).Num = bk_work.Num;
            pStorage(sel).Size = 3;

            Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
            Pix_trans(main_idx / 2 + main_idx, (ULONG*)(ST_ITEM_IMG + (pInventory(main_idx).Id + 0x56) * 0x4B0));
            Pix_trans((main_idx - 1) / 2 + main_idx - 1, (ULONG*)(ST_ITEM_IMG + pInventory(main_idx).Id * 0x4B0));
        }
        break;
    }
}

VOID St_init_itembox(VOID)
{
    // {u0, v0, w, h} of the 25 item box sprites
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
    register POLY_FT4* pft4;  // write cursor in the ST_PRIM_A buffer
    register POLY_F4* pf4;    // write cursor in the ST_PRIM_B buffer
    auto LINE_F2* lf2;        // write cursor in the ST_PRIM_C buffer
    register SPRT* sp;        // write cursor in the ST_PRIM_D buffer
    register ULONG clut;      // CLUT shared by the box sprites
    register ULONG i;         // sprite, quad or line index, counted down
    register ULONG j;         // copy counter (one primitive per buffer)

    pft4 = ST_PRIM_A;
    pf4 = ST_PRIM_B;
    lf2 = ST_PRIM_C;
    sp = ST_PRIM_D;
    clut = GetClut(0, 0x1E7);

    // frame and button sprites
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

    // item icon quads: one for the row scrolling in, five for the visible rows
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

    // background poly-F4 cells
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

    // line primitives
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

// POLY_F4 background rows {y offset, r, g, b}
static UCHAR f4_tbl[4][4] =
{
    {26, 48, 48, 48},     // 0 //
    {46, 48, 48, 48},     // 1 //
    {87, 48, 48, 48},     // 2 //
    {107, 48, 48, 48}     // 3 //
};

// {x, y} of the 25 item box sprites, relative to the box origin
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
    register POLY_FT4* pft4;  // cursor in the ST_PRIM_A buffer (two entries per quad, one per draw buffer)
    register POLY_F4* pf4;    // cursor in the ST_PRIM_B buffer
    register LINE_F2* lf2;    // cursor in the ST_PRIM_C buffer
    register SPRT* sp;        // cursor in the ST_PRIM_D buffer
    register ULONG* pOt;      // OT slot for the box frame and sprites
    register ULONG* pOt2;     // OT slot for the item icon quads
    register ULONG x;         // box origin X (Ibox_pos_x)
    register ULONG y;         // box origin Y (Ibox_pos_y)
    register ULONG i;         // loop index, counted down
    register LONG add_x;      // icon quad width minus 1: 0x30 for a 2-slot item, 0x18 otherwise
    register LONG add_y;      // y offset of the incoming icon quad: -20 scrolling up, 100 scrolling down
    register LONG sel;        // box slot offset from Ibox_sel of the row scrolling in
    register GLOBAL* pG;
    register STATUS* pSt;

    pG = &G;
    pSt = &St;
    pft4 = ST_PRIM_A;
    pf4 = ST_PRIM_B;
    lf2 = ST_PRIM_C;
    sp = ST_PRIM_D;

    pOt = &G.Ot0[pG->Cbuf_id][OT_CURSOR];
#ifdef LOCALE_JA_JP
    pOt2 = &G.Ot0[pG->Cbuf_id][OT_EQUIP];
#else
    pOt2 = &G.Ot0[pG->Cbuf_id][OT_PANEL];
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

    // sprite 24: lit while Sub_rtn0 is ST_BOX_MENU
    setXY0(sp, Ibox_pos_tbl[24][0] + x, Ibox_pos_tbl[24][1] + y);
    sp->clut = GetClut(0x100, 0x1F0);
    if (pSt->Sub_rtn0 == ST_BOX_MENU)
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
    if (KeyPressPad1(PAD_R1 | PAD_DOWN) && pSt->Sub_rtn1 != BOX_STEP_LIST)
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
    if (KeyPressPad1(PAD_L1 | PAD_UP) && pSt->Sub_rtn1 != BOX_STEP_LIST)
    {
        setUV0(sp, 0x12, 0x3C);
    }
    else
    {
        setUV0(sp, 0x12, 0x50);
    }
    AddPrim(pOt, sp);
    sp += 2;

    // sprites 20..16: five marks, y offset by 2 per box slot number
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

    if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_UP || pSt->Sub_rtn1 == BOX_STEP_SCROLL_DOWN)
    {
        if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_UP)
        {
            add_y = -20;
            sel = -1;
        }
        if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_DOWN)
        {
            add_y = 100;
            sel = 5;
        }
        if (pStorage((pSt->Ibox_sel + sel) & 0x3F).Size)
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

    // five visible box rows: icon quad and name (ITEM_NO_ITEM for an empty slot)
    i = 5;
    do
    {
        i--;
        if (pStorage((pSt->Ibox_sel + i) & 0x3F).Size)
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

        if (pStorage((i + pSt->Ibox_sel) & 0x3F).Id)
        {
            St_disp_name(x + 7, i * 20 + 0x1D + y + pSt->Ibox_moxe, MOJI_PRI_BACK, pStorage((i + pSt->Ibox_sel) & 0x3F).Id);
        }
        else
        {
            St_disp_name(x + 7, i * 20 + 0x1D + y + pSt->Ibox_moxe, MOJI_PRI_BACK, ITEM_NO_ITEM);
        }
    } while (i);

    // wrap line between slots 63 and 0, drawn when near the view
    setXY2(lf2, x + 6, y + 7 + (0x3F - ((pSt->Ibox_sel - 4) & 0x3F)) * 20 + pSt->Ibox_moxe, x + 0xC4, y + 7 + (0x3F - ((pSt->Ibox_sel - 4) & 0x3F)) * 20 + pSt->Ibox_moxe);
    if ((ULONG)((pSt->Ibox_sel + 2) & 0x3F) < 5 || ((pSt->Ibox_sel + 2) & 0x3F) == 0x3F)
    {
        AddPrim(pOt, lf2);
    }
    lf2 += 2;

    // two highlight lines
    i = 2;
    do
    {
        i--;
        setXY2(lf2, x + 6, y + 0x42 + i * 20, x + 0xC4, y + 0x42 + i * 20);
        if (pSt->Sub_rtn1 != BOX_STEP_LIST)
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
