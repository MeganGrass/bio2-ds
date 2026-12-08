/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB00.C
 */

#define EM_SUB_TU_ALT_DECL

#include "DEF\TYPES.H"
#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "ST_SUB00.H"
#include "CD.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "SCE2.H"
#include "SND.H"
#include "STATUS.H"
#include "ST_SUB04.H"
#include "SUB.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\MEM_MAP.H"
#include "DEF\PAD_DEF.H"

static UCHAR shot; // St_menu0_item's cross-step flag: set when the selected item is id 4, whose submenu has a fourth command (Mcursol1 0..3 instead of 1..3)

#include "DEF\FPOS_MAP.H"

#include "DEF\FPOS_FITS.H"

VOID St_init00(VOID)
{
    register STATUS* pSt;  // local alias for global St (status-screen state)
    ULONG flg_ret;  // scratch: Flg_ck result while setting the file page count, then Check_pl_life/Fade_status results in the wait loop

    pSt = &St;

    pSt->Main_rtn = 1;
    St.Sub_rtn0 = 3;
    St.Mixed_id = ITEM_00;
    St.Mixed_pix_no = 0;
    if ((G.Status_flg & STAT_EASY_MODE) != 0)
    {
#ifdef LOCALE_JA_JP
#ifdef DISC2
        // File_data[FILE_NO_ROOKIE_2].Page_max is set from the story flags; Back_h is not written
        File_data[FILE_NO_ROOKIE_2].Page_max = 1;
        flg_ret = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_15);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_2].Page_max = 2;
        }
        flg_ret = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_0);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_2].Page_max = 3;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x40);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_2].Page_max = 4;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x4F);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_2].Page_max = 5;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x5A);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_2].Page_max = 6;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x69);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_2].Page_max = 7;
        }
        flg_ret = Flg_ck(G.SaveData.Item_flg2, 0x2B);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_2].Page_max = 8;
        }
        flg_ret = Flg_ck(G.SaveData.Scenario_flg, SCENARIO_FLG_67);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_2].Page_max = 10;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x7B);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_2].Page_max = 11;
        }
#else
        // File_data[FILE_NO_ROOKIE_1].Page_max is set from the story flags; Back_h is not written
        File_data[FILE_NO_ROOKIE_1].Page_max = 1;
        flg_ret = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_15);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 2;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x40);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 3;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x3C);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 4;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x4F);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 5;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x5A);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 6;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x69);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 7;
        }
        flg_ret = Flg_ck(G.SaveData.Item_flg2, 0x2B);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 8;
        }
        flg_ret = Flg_ck(G.SaveData.Scenario_flg, SCENARIO_FLG_36);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 9;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x7B);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 10;
        }
#endif
#else
#ifdef DISC2
        // File_data[FILE_NO_ROOKIE_2].Page_max is set from the story flags; Back_h is not written
        File_data[FILE_NO_ROOKIE_2].Page_max = 2;
        flg_ret = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_0);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_2].Page_max = 4;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x40);
        if (flg_ret != 0)
        {
#if defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            File_data[FILE_NO_ROOKIE_2].Page_max = 7;
#else
            File_data[FILE_NO_ROOKIE_2].Page_max = 6;
#endif
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x4F);
        if (flg_ret != 0)
        {
#if defined(LOCALE_DE_DE) || defined(LOCALE_ES_ES)
            File_data[FILE_NO_ROOKIE_2].Page_max = 10;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_FR_FR)
            File_data[FILE_NO_ROOKIE_2].Page_max = 11;
#else
            File_data[FILE_NO_ROOKIE_2].Page_max = 9;
#endif
        }
        flg_ret = Flg_ck(G.SaveData.Item_flg2, 0x2B);
        if (flg_ret != 0)
        {
#if defined(LOCALE_DE_DE) || defined(LOCALE_ES_ES)
            File_data[FILE_NO_ROOKIE_2].Page_max = 11;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_FR_FR)
            File_data[FILE_NO_ROOKIE_2].Page_max = 12;
#else
            File_data[FILE_NO_ROOKIE_2].Page_max = 10;
#endif
        }
        flg_ret = Flg_ck(G.SaveData.Scenario_flg, SCENARIO_FLG_67);
        if (flg_ret != 0)
        {
#if defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            File_data[FILE_NO_ROOKIE_2].Page_max = 15;
#else
            File_data[FILE_NO_ROOKIE_2].Page_max = 14;
#endif
        }
#else
        // File_data[FILE_NO_ROOKIE_1].Page_max is set from the story flags; Back_h is not written
        File_data[FILE_NO_ROOKIE_1].Page_max = 2;
        flg_ret = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_15);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 3;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x40);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 5;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x3C);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 6;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x4F);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 8;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x5A);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 9;
        }
        flg_ret = Flg_ck(G.SaveData.Map_flg, 0x69);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 11;
        }
        flg_ret = Flg_ck(G.SaveData.Item_flg2, 0x2B);
        if (flg_ret != 0)
        {
            File_data[FILE_NO_ROOKIE_1].Page_max = 12;
        }
        flg_ret = Flg_ck(G.SaveData.Scenario_flg, SCENARIO_FLG_36);
        if (flg_ret != 0)
        {
#if defined(LOCALE_DE_DE) || defined(LOCALE_ES_ES)
            File_data[FILE_NO_ROOKIE_1].Page_max = 15;
#else
            File_data[FILE_NO_ROOKIE_1].Page_max = 14;
#endif
        }
#endif
#endif
    }
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x1800, FADE_MASK_RGB, 1);
    do
    {
        Task_sleep(1);
        St_disp_itemlist();
        St_disp_num();
        St_disp_equip();
        flg_ret = Check_pl_life();
        St_disp_ECG(flg_ret);
        St_disp_face();
        St_disp_message();
        St_disp_menu0();
        St_disp_name(0x10, 0xAF, MOJI_PRI(2), G.SaveData.Item_work[pSt->Icursol_main].Id);
        St_disp_cursol0(G.SaveData.Item_work[pSt->Icursol_main].Size);
        flg_ret = Fade_status(0);
    } while (flg_ret == 0);
}

VOID St_main00(VOID)
{
    static CODE_PTR Status_menu0_proc_tbl[6] =
    {
        St_fade_out_set,   // 0 //
        St_fade_out_wait,  // 1 //
        St_menu0_select,   // 2 //
        St_menu0_item,     // 3 //
        St_menu0_map,      // 4 //
        St_menu0_file      // 5 //
    };

    ((CODE_PTR)((Status_menu0_proc_tbl)[St.Sub_rtn0]))();
    St_disp_itemlist();
    St_disp_num();
    St_disp_equip();
    St_disp_ECG(Check_pl_life());
    St_disp_face();
    St_disp_message();
    St_disp_menu0();
}

VOID St_menu0_select(VOID)
{
    register STATUS* pSt;               // local alias for global St (status-screen state)
    register GLOBAL* pG;                // local alias for global G
    register ULONG c_old;  // menu cursor before this frame's input, to detect a move for the cursor SE

    pSt = &St;
    pG = &G;

    c_old = pSt->Mcursol0;
    pSt->Exit_flg = 1;
    if ((INT)pG->System_flg < 0)
    {
        if (((pG->Padd1 & PAD_RIGHT) != 0) && (pSt->Mcursol0 < 3))
        {
            pSt->Mcursol0++;
        }
        if (((pG->Padd1 & PAD_LEFT) != 0) && (pSt->Mcursol0 != 0))
        {
            pSt->Mcursol0--;
        }
        if (c_old != pSt->Mcursol0)
        {
            Snd_se_stad(SOUND_CORE_CURSOR, NULL);
        }
    }
    if ((pG->Key_trg & KEY_CONFIRM) != 0)
    {
        switch (pSt->Mcursol0)
        {
        case 0:
        case 1:
        case 2:
            pSt->Sub_rtn0 = 5 - pSt->Mcursol0;
            pSt->Sub_rtn1 = 0;
            pSt->Sub_rtn2 = 0;
            pSt->Sub_rtn3 = 0;
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn5 = 0;
            pSt->Sub_rtn6 = 0;
            pSt->Icursol_main = 0;
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
            break;
        case 3:
            pSt->Sub_rtn0 = 0;
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            break;
        }
    }
    if ((pG->Key_trg & KEY_CANCEL) != 0)
    {
        Snd_se_stad(SOUND_CORE_CANCEL, NULL);
        pSt->Sub_rtn0 = 0;
    }
    if ((ST_EXIT_TRG != 0) && (St.Exit_flg == 1))
    {
        Snd_se_stad(SOUND_CORE_CANCEL, NULL);
        St.Sub_rtn0 = 0;
    }
}

VOID St_menu0_item(VOID)
{
    STATUS* pSt = &St;  // local alias for global St (status-screen state)
    tagGLOBAL* pG = &G;  // local alias for global G
    UCHAR c_old;  // item cursor before this frame's input, to detect a move for the cursor SE
    UCHAR new_cur;  // new cursor slot, for the two-slot step on a left move and for up moves
    UCHAR item_id;  // ID of the item under the cursor
    ULONG tmp_u;  // scratch: sub-menu option mask, or the COMMON_FLG_BURST_OFF test result
    ULONG tmp_v;  // cursor slot for the item size test; in the COMMON_FLG_BURST_OFF toggle, the new option bit (0 or 2)

    switch (pSt->Sub_rtn1)
    {
    case 0:
        c_old = pSt->Icursol_main;
        pSt->Exit_flg = 1;
        if ((INT)G.System_flg < 0)
        {
            if (((pG->Padd1 & PAD_RIGHT) != 0) && ((INT)pSt->Icursol_main < (INT)(pG->SaveData.Max_item_num - 1)))
            {
                if (pG->SaveData.Item_work[pSt->Icursol_main].Size == 1)
                {
                    pSt->Icursol_main++;
                }
                pSt->Icursol_main++;
            }
            if (((pG->Padd1 & PAD_LEFT) != 0) && (pSt->Icursol_main != 0) && (pSt->Icursol_main != 10))
            {
                tmp_v = pSt->Icursol_main;
                if (pG->SaveData.Item_work[tmp_v].Size == 2)
                {
                    if (tmp_v == 1)
                    {
                        new_cur = pSt->Icursol_main + 1;
                    }
                    else
                    {
                        new_cur = pSt->Icursol_main - 1;
                    }
                    pSt->Icursol_main = new_cur;
                }
                pSt->Icursol_main--;
            }
            if ((pG->Padd1 & PAD_DOWN) != 0)
            {
                if ((INT)pSt->Icursol_main < (INT)(pG->SaveData.Max_item_num - 2))
                {
                    pSt->Icursol_main += 2;
                }
                else if (pSt->Icursol_main == 10)
                {
                    pSt->Icursol_main = 1;
                }
            }
            if (((pG->Padd1 & PAD_UP) != 0) && (pSt->Icursol_main == 10))
            {
                pSt->Sub_rtn0 = 2;
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                goto St_lbl_name;
            }
            if ((pG->Padd1 & PAD_UP) != 0)
            {
                if (pSt->Icursol_main < 2)
                {
                    new_cur = 10;
                }
                else
                {
                    new_cur = pSt->Icursol_main - 2;
                }
                pSt->Icursol_main = new_cur;
            }
            if (c_old != pSt->Icursol_main)
            {
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        if (((pG->Key_trg & KEY_CONFIRM) != 0) && (pG->SaveData.Item_work[pSt->Icursol_main].Id != ITEM_00))
        {
            shot = 0;
            item_id = pG->SaveData.Item_work[pSt->Icursol_main].Id;
            if (item_id < ITEM_20)
            {
                tmp_u = 1;
                if (item_id == ITEM_04)
                {
                    tmp_u = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_BURST_OFF);
                    tmp_u = (tmp_u != 0) << 1;
                    St_init_disp_menu1(tmp_u | 1, 1);
                    shot = 1;
                }
                else
                {
                    St_init_disp_menu1(tmp_u, 0);
                }
            }
            else
            {
                St_init_disp_menu1(0, 0);
            }
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
            pSt->Sub_rtn1 = 3;
            pSt->Sub_rtn2 = 0;
            pSt->Menu1_pos_x += 0x41;
        }
        else if ((pG->Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            pSt->Sub_rtn0 = 2;
        }
        else if ((ST_EXIT_TRG != 0) && (St.Exit_flg == 1))
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            St.Sub_rtn0 = 0;
        }
    St_lbl_name:
        St_disp_name(0x10, 0xAF, MOJI_PRI(2), pG->SaveData.Item_work[pSt->Icursol_main].Id);
        goto St_lbl_afbc;
    case 1:
        pSt->Exit_flg = 1;
        if ((INT)G.System_flg < 0)
        {
            if (shot != 0)
            {
                if (((pG->Padd1 & PAD_DOWN) != 0) && (pSt->Mcursol1 == 0))
                {
                    pSt->Mcursol1 = 3;
                }
                else if ((pG->Padd1 & PAD_DOWN) != 0)
                {
                    pSt->Mcursol1--;
                }
                if (((pG->Padd1 & PAD_UP) != 0) && (pSt->Mcursol1 == 3))
                {
                    pSt->Mcursol1 = 0;
                }
                else if ((pG->Padd1 & PAD_UP) != 0)
                {
                    pSt->Mcursol1++;
                }
            }
            else
            {
                if (((pG->Padd1 & PAD_DOWN) != 0) && (pSt->Mcursol1 == 1))
                {
                    pSt->Mcursol1 = 3;
                }
                else if ((pG->Padd1 & PAD_DOWN) != 0)
                {
                    pSt->Mcursol1--;
                }
                if (((pG->Padd1 & PAD_UP) != 0) && (pSt->Mcursol1 == 3))
                {
                    pSt->Mcursol1 = 1;
                }
                else if ((pG->Padd1 & PAD_UP) != 0)
                {
                    pSt->Mcursol1++;
                }
            }
            if ((pG->Padd1 & (PAD_UP | PAD_DOWN)) != 0)
            {
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        if ((pG->Key_trg & KEY_CONFIRM) != 0)
        {
            pSt->Sub_rtn1 = 2;
            pSt->Sub_rtn3 = 0;
            pSt->Sub_rtn2 = pSt->Mcursol1;
            pSt->Icursol_sub = pSt->Icursol_main;
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
        }
        else if ((pG->Key_trg & KEY_CANCEL) != 0)
        {
            pSt->Sub_rtn1 = 4;
            pSt->Sub_rtn2 = 0;
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
        }
        St_disp_menu1(shot);
        break;
    case 2:
        St_disp_menu1(shot);
        switch (pSt->Sub_rtn2)
        {
        case 0:
            tmp_u = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_BURST_OFF);
            if (tmp_u != 0)
            {
                Flg_off(G.SaveData.Common_flg, COMMON_FLG_BURST_OFF);
                tmp_v = 0;
            }
            else
            {
                Flg_on(G.SaveData.Common_flg, COMMON_FLG_BURST_OFF);
                tmp_v = 2;
            }
            St_init_disp_menu1(tmp_v | 1, 1);
            pSt->Mcursol1 = 0;
            pSt->Sub_rtn1 = 1;
            pSt->Sub_rtn2 = 0;
            break;
        case 1:
            St_com_mix();
            break;
        case 2:
            St_com_inspect();
            break;
        case 3:
            St_com_use_equip();
            break;
        }
        goto St_lbl_afbc;
    case 3:
        if (pSt->Sub_rtn2++ > 3)
        {
            pSt->Sub_rtn1 = 1;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Menu1_pos_x -= 13;
        St_disp_menu1(shot);
        break;
    case 4:
        if (pSt->Sub_rtn2++ > 3)
        {
            pSt->Sub_rtn1 = 0;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Menu1_pos_x += 13;
        St_disp_menu1(shot);
        break;
    default:
        goto St_lbl_afbc;
    }
St_lbl_afbc:
    St_disp_cursol0(pG->SaveData.Item_work[pSt->Icursol_main].Size);
}

VOID St_com_use_equip(VOID)
{
    register STATUS* pSt;  // local alias for global St (status-screen state)
    register tagGLOBAL* pG;  // local alias for global G
    register ULONG item_id;  // ID of the item being used, then rebased by 35 to index the use-effect switch

    pSt = &St;
    pG = &G;

    pSt->Exit_flg = 0;

    if (pG->SaveData.Item_work[pSt->Icursol_main].Id < ITEM_20)
    {
        pSt->Sub_rtn1 = 4;
        pSt->Sub_rtn2 = 0;

        if (pSt->Equip_item_no == pSt->Icursol_main)
        {
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = ITEM_00;
        }
        else
        {
            pSt->Equip_item_no = pSt->Icursol_main;
            pSt->Equip_item_id = pG->SaveData.Item_work[pSt->Icursol_main].Id;
        }
    }
    else
    {
        switch (pSt->Sub_rtn3)
        {
        case 0:
            if ((item_id = pG->SaveData.Item_work[pSt->Icursol_main].Id) < ITEM_30)
            {
                Mess_set(MESS_POS(16, 175), MESS_ATTR_STATUS, 5, 0);
                pSt->Sub_rtn3 = 1;
                break;
            }
            item_id -= ITEM_35;
            switch (item_id)
            {
            case ITEM_35 - ITEM_35:
                pG->SaveData.Cure_cnt++;
                pSt->Add_life = pG->Player.Max_life;
            recover:
                pSt->Recover_type = ECG_ANIM_HEAL;
                pSt->Sub_rtn3 = 4;
                break;
            case ITEM_38 - ITEM_35:
                pSt->Add_life = pG->Player.Max_life >> 2;
                goto recover;
            case ITEM_40 - ITEM_35:
                pSt->Add_life = 0;
                pG->Player.Poison_timer = 0;
                pSt->Recover_type = ECG_ANIM_CURE;
                pSt->Sub_rtn3 = 4;
                break;
            case ITEM_41 - ITEM_35:
                pSt->Add_life = pG->Player.Max_life >> 1;
                goto recover;
            case ITEM_43 - ITEM_35:
                pSt->Add_life = pG->Player.Max_life >> 2;
                goto recover_cure;
            case ITEM_42 - ITEM_35:
            case ITEM_44 - ITEM_35:
                pSt->Add_life = pG->Player.Max_life;
                goto recover;
            case ITEM_45 - ITEM_35:
                pSt->Add_life = pG->Player.Max_life >> 1;
                goto recover_cure;
            case ITEM_46 - ITEM_35:
                pSt->Add_life = pG->Player.Max_life;
            recover_cure:
                pG->Player.Poison_timer = 0;
                pSt->Recover_type = ECG_ANIM_HEAL_CURE;
                pSt->Sub_rtn3 = 4;
                break;
            default:
                if (Flg_ck(G.Use_flg, pG->SaveData.Item_work[pSt->Icursol_main].Id))
                {
                    pSt->Sub_rtn3 = 3;
                    break;
                }
                else
                {
                    Mess_set(MESS_POS(16, 175), MESS_ATTR_STATUS, 7, 0);
                    pSt->Sub_rtn3 = 1;
                }
            }
            break;
        case 1:
            if ((Moji.Mess_flg & MESS_ON) == 0)
            {
                pSt->Sub_rtn1 = 4;
                pSt->Sub_rtn2 = 0;
            }
            break;
        case 2:
            Set_iwork(pSt->Icursol_main, ITEM_00, 0, 0);
            Pix_clear((pSt->Icursol_main >> 1) + pSt->Icursol_main);
            pSt->Sub_rtn2 = 1;
            pSt->Sub_rtn3 = 2;
            pSt->Sub_rtn5 = 0;
            pSt->Sub_rtn4 = 0;
            break;
        case 3:
            pG->SaveData.Use_id = pG->SaveData.Item_work[pSt->Icursol_main].Id;
            pSt->Sub_rtn0 = 0;
            break;
        case 4:
            if (pSt->Recover_type == ECG_ANIM_TRACE)
            {
                pSt->Sub_rtn3 = 2;
                pG->Player.Status_flg &= ~STATUS_FLG_NEAR_DEATH;
                pG->Player.Life += pSt->Add_life;
                if (pG->Player.Life >= pG->Player.Max_life)
                {
                    pG->Player.Life = pG->Player.Max_life;
                }
            }
            break;
        }
    }
}

VOID St_com_mix(VOID)
{
    STATUS* pSt = &St;  // local alias for global St (status-screen state)
    tagGLOBAL* pG = &G;  // local alias for global G
    register ULONG id_main;  // ID of the item at the main cursor
    register ULONG id_sub;  // ID of the item at the sub cursor (mix partner)
    UCHAR tmp_c;  // new sub cursor slot, for the two-slot step on a left move and for up moves
    LONG empty_cnt;  // number of empty item slots (Search_item(1))
    ULONG idx_sub;  // copy of the sub cursor slot, used to test the slot's item size
    ULONG tmp_v;  // slot following the first empty slot, to be shifted down into it
    UCHAR mix_id; // swap temporary in cases 7 and 8; the converted id in cases 9 and 10, which assign it only for items 0x24 and 0x25 (else it is unset)
    register ULONG sum_num;  // combined quantity of the main and sub items
    ULONG old_cur;  // sub cursor before this frame's input, to detect a move for the cursor SE
    ULONG mv_idx;  // first empty item slot (Search_item(0)), the compaction target
    ULONG chg_idx;  // slot whose quantity is tested after the item swap
    ULONG tmp_x;  // pixmap slot of the item being moved
    ULONG se_bits;  // sound effect code: SOUND_CORE_REJECT when the mix is rejected, SOUND_CORE_CONFIRM when accepted
    ULONG pix_no;  // pixmap slot offset for the item being moved ((tmp_v / 2) + 1)
    ULONG mix_rtn;  // Check_item_mix result: next Sub_rtn3 state, 0 when the pair cannot be mixed

    id_main = pG->SaveData.Item_work[pSt->Icursol_main].Id;
    id_sub = pG->SaveData.Item_work[pSt->Icursol_sub].Id;
    sum_num = (ULONG)pG->SaveData.Item_work[pSt->Icursol_main].Num + (ULONG)pG->SaveData.Item_work[pSt->Icursol_sub].Num;
    pSt->Exit_flg = 0;
    switch (pSt->Sub_rtn3)
    {
    case ITEM_MIX_NONE:
        old_cur = pSt->Icursol_sub;
        if ((INT)G.System_flg < 0)
        {
            if (((pG->Padd1 & PAD_RIGHT) != 0) && ((INT)old_cur < (INT)(pG->SaveData.Max_item_num - 1)))
            {
                if (pG->SaveData.Item_work[old_cur].Size == 1)
                {
                    pSt->Icursol_sub++;
                }
                pSt->Icursol_sub++;
            }
            if (((pG->Padd1 & PAD_LEFT) != 0) && (pSt->Icursol_sub != 0) && (pSt->Icursol_sub != 10))
            {
                idx_sub = pSt->Icursol_sub;
                if (pG->SaveData.Item_work[idx_sub].Size == 2)
                {
                    if (idx_sub == 1)
                    {
                        tmp_c = pSt->Icursol_sub + 1;
                    }
                    else
                    {
                        tmp_c = pSt->Icursol_sub - 1;
                    }
                    pSt->Icursol_sub = tmp_c;
                }
                pSt->Icursol_sub--;
            }
            if ((pG->Padd1 & PAD_DOWN) != 0)
            {
                if ((INT)pSt->Icursol_sub < (INT)(pG->SaveData.Max_item_num - 2))
                {
                    pSt->Icursol_sub += 2;
                }
                else if (pSt->Icursol_sub == 10)
                {
                    pSt->Icursol_sub = 1;
                }
            }
            if (((pG->Padd1 & PAD_UP) != 0) && (pSt->Icursol_sub != 10))
            {
                if (pSt->Icursol_sub < 2)
                {
                    tmp_c = 10;
                }
                else
                {
                    tmp_c = pSt->Icursol_sub - 2;
                }
                pSt->Icursol_sub = tmp_c;
            }
            if (old_cur != pSt->Icursol_sub)
            {
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        if ((pG->Key_trg & KEY_CONFIRM) != 0)
        {
            mix_rtn = Check_item_mix();
            pSt->Sub_rtn3 = (UCHAR)mix_rtn;
            se_bits = SOUND_CORE_REJECT;
            if ((mix_rtn & 0xFF) != 0)
            {
                se_bits = SOUND_CORE_CONFIRM;
            }
            Snd_se_stad(se_bits, NULL);
        }
        else if ((pG->Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            pSt->Sub_rtn1 = 1;
            pSt->Sub_rtn2 = 0;
            pSt->Sub_rtn3 = ITEM_MIX_NONE;
        }
        St_disp_cursol1(pG->SaveData.Item_work[pSt->Icursol_sub].Size);
        St_disp_name(0x10, 0xAF, MOJI_PRI(2), pG->SaveData.Item_work[pSt->Icursol_sub].Id);
        break;
    case ITEM_MIX_SLIDE:
        if (pSt->Sub_rtn4++ < 10)
        {
            pSt->X0 += pSt->Add_cp_x0;
            pSt->Y0 += pSt->Add_cp_y0;
            pSt->X1 += pSt->Add_cp_x1;
            pSt->Y1 += pSt->Add_cp_y1;
            St_disp_cursol1(pG->SaveData.Item_work[pSt->Icursol_sub].Size);
        }
        else
        {
            if (pSt->Sub_rtn5 != 0)
            {
                pSt->Icursol_main = pSt->Icursol_sub;
            }
            pSt->Sub_rtn3++;  // advance ITEM_MIX_SLIDE -> ITEM_MIX_PACK
            pSt->Y1 = 0;
            pSt->X1 = 0;
            pSt->Y0 = 0;
            pSt->X0 = 0;
            pSt->Add_cp_y1 = 0;
            pSt->Add_cp_x1 = 0;
            pSt->Add_cp_y0 = 0;
            pSt->Add_cp_x0 = 0;
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn5 = 0;
            return;
        }
        break;
    case ITEM_MIX_PACK:
        pSt->Sub_rtn4++;
        if (pSt->Sub_rtn4 < 4)
        {
            if (pSt->Sub_rtn5 == 0)
            {
                return;
            }
        }
        else
        {
            mv_idx = Search_item(0);
            if (mv_idx < 9)
            {
                empty_cnt = Search_item(1);
                tmp_v = mv_idx + 1;
                if ((INT)mv_idx < (INT)((ULONG)pG->SaveData.Max_item_num - empty_cnt))
                {
                    pix_no = (INT)tmp_v / 2 + 1;
                    tmp_x = pix_no + mv_idx;
                    Pix_move(tmp_x, (INT)mv_idx / 2 + mv_idx);
                    pG->SaveData.Item_work[mv_idx].Id = pG->SaveData.Item_work[mv_idx + 1].Id;
                    pG->SaveData.Item_work[mv_idx].Num = pG->SaveData.Item_work[mv_idx + 1].Num;
                    pG->SaveData.Item_work[mv_idx].Size = pG->SaveData.Item_work[mv_idx + 1].Size;
                    pSt->Sub_rtn4 = 0;
                    if (pSt->Equip_item_no == tmp_v)
                    {
                        pSt->Equip_item_no--;
                    }
                    Pix_clear(tmp_x);
                    Set_iwork(tmp_v, ITEM_00, 0, 0);
                    if (pSt->Sub_rtn5 == 0)
                    {
                        return;
                    }
                }
            }
        }
        pSt->Sub_rtn1 = 4;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn3 = ITEM_MIX_NONE;
        pSt->Sub_rtn2 = 0;
        break;
    case ITEM_MIX_REJECT:
        if (pSt->Sub_rtn4++ == 0)
        {
            Mess_set(MESS_POS(16, 175), MESS_ATTR_STATUS, 2, 0);
        }
        else
        {
            if ((Moji.Mess_flg & MESS_ON) == 0)
            {
                pSt->Sub_rtn4 = 0;
                pSt->Sub_rtn3 = ITEM_MIX_NONE;
                pSt->Sub_rtn2 = 0;
                pSt->Sub_rtn1 = 0;
            }
        }
        break;
    case ITEM_MIX_CREATE:
        Cd_read(MIX_PIX, (ULONG*)ST_LOAD_BUF, 0, (UCHAR*)"MIX ITP");
        Pix_trans((pSt->Icursol_main >> 1) + pSt->Icursol_main, (ULONG*)((UCHAR*)ST_LOAD_BUF + pSt->Mixed_pix_no * 0x4B0));
        pG->SaveData.Item_work[pSt->Icursol_main].Id = pSt->Mixed_id;
        pG->SaveData.Item_work[pSt->Icursol_main].Num = Item_data_tbl[pSt->Mixed_id].Item_max;
        if (pSt->Icursol_main == pSt->Equip_item_no)
        {
            pSt->Equip_item_id = pSt->Mixed_id;
        }
        if (pSt->Icursol_sub == pSt->Equip_item_no)
        {
            pSt->Equip_item_no = pSt->Icursol_main;
            pSt->Equip_item_id = pSt->Mixed_id;
        }
        Set_iwork(pSt->Icursol_sub, ITEM_00, 0, 0);
        Pix_clear((pSt->Icursol_sub >> 1) + pSt->Icursol_sub);
        pSt->Sub_rtn3 = ITEM_MIX_SLIDE;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        Check_cursol_distance(0);
        break;
    case ITEM_MIX_ADD_MAIN:
        if ((pG->SaveData.Item_work[pSt->Icursol_main].Num == Item_data_tbl[id_main].Item_max) &&
            (pG->SaveData.Item_work[pSt->Icursol_main].Id < ITEM_20))
        {
            pSt->Sub_rtn3 = ITEM_MIX_REJECT;
            pSt->Sub_rtn4 = 0;
            break;
        }
        else if ((pG->SaveData.Item_work[pSt->Icursol_main].Id == ITEM_15) && (pG->SaveData.Item_work[pSt->Icursol_main].Num == 0xFF))
        {
            pSt->Sub_rtn3 = ITEM_MIX_REJECT;
            pSt->Sub_rtn4 = 0;
            break;
        }
        if (sum_num <= Item_data_tbl[id_main].Item_max)
        {
            Set_iwork_num(pSt->Icursol_main, sum_num);
            Set_iwork(pSt->Icursol_sub, ITEM_00, 0, 0);
            Pix_clear((pSt->Icursol_sub >> 1) + pSt->Icursol_sub);
        }
        else
        {
            Set_iwork_num(pSt->Icursol_main, Item_data_tbl[id_main].Item_max);
            pG->SaveData.Item_work[pSt->Icursol_sub].Num = sum_num - Item_data_tbl[id_main].Item_max;
        }
        pSt->Sub_rtn3 = ITEM_MIX_SLIDE;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        Check_cursol_distance(0);
        break;
    case ITEM_MIX_ADD_SUB:
        if ((pG->SaveData.Item_work[pSt->Icursol_sub].Num == Item_data_tbl[id_sub].Item_max) &&
            (pG->SaveData.Item_work[pSt->Icursol_sub].Id < ITEM_20))
        {
            pSt->Sub_rtn3 = ITEM_MIX_REJECT;
            pSt->Sub_rtn4 = 0;
            break;
        }
        else if ((pG->SaveData.Item_work[pSt->Icursol_sub].Id == ITEM_15) && (pG->SaveData.Item_work[pSt->Icursol_sub].Num == 0xFF))
        {
            pSt->Sub_rtn3 = ITEM_MIX_REJECT;
            pSt->Sub_rtn4 = 0;
            break;
        }
        if (sum_num <= Item_data_tbl[id_sub].Item_max)
        {
            Set_iwork_num(pSt->Icursol_sub, sum_num);
            Set_iwork(pSt->Icursol_main, ITEM_00, 0, 0);
            Pix_clear((pSt->Icursol_main >> 1) + pSt->Icursol_main);
        }
        else
        {
            Set_iwork_num(pSt->Icursol_sub, Item_data_tbl[id_sub].Item_max);
            pG->SaveData.Item_work[pSt->Icursol_main].Num = sum_num - Item_data_tbl[id_sub].Item_max;
        }
        pSt->Sub_rtn3 = ITEM_MIX_SLIDE;
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn5 = 1;
        Check_cursol_distance(1);
        break;
    case ITEM_MIX_LOAD_MAIN:
        Cd_read(MIX_PIX, (ULONG*)ST_LOAD_BUF, 0, (UCHAR*)"MIX ITP");
        mix_id = pG->SaveData.Item_work[pSt->Icursol_main].Id;
        pG->SaveData.Item_work[pSt->Icursol_main].Id = pG->SaveData.Item_work[pSt->Icursol_sub].Id - ITEM_ROUND_OFS;
        if (pSt->Equip_item_no == pSt->Icursol_main)
        {
            pSt->Equip_item_id = pG->SaveData.Item_work[pSt->Equip_item_no].Id;
        }
        pG->SaveData.Item_work[pSt->Icursol_sub].Id = mix_id + ITEM_ROUND_OFS;
        mix_id = pG->SaveData.Item_work[pSt->Icursol_main].Num;
        pG->SaveData.Item_work[pSt->Icursol_main].Num = pG->SaveData.Item_work[pSt->Icursol_sub].Num;
        pG->SaveData.Item_work[pSt->Icursol_sub].Num = mix_id;
        chg_idx = pSt->Icursol_sub;
        if (pG->SaveData.Item_work[chg_idx].Num != 0)
        {
            Pix_trans((pSt->Icursol_sub >> 1) + chg_idx, (ULONG*)((UCHAR*)ST_LOAD_BUF + pSt->Mixed_pix_no * 0x4B0));
        }
        else
        {
            Set_iwork(chg_idx, ITEM_00, 0, 0);
            Pix_clear((pSt->Icursol_sub >> 1) + pSt->Icursol_sub);
        }
        pSt->Sub_rtn3 = ITEM_MIX_SLIDE;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        Check_cursol_distance(0);
        break;
    case ITEM_MIX_LOAD_SUB:
        Cd_read(MIX_PIX, (ULONG*)ST_LOAD_BUF, 0, (UCHAR*)"MIX ITP");
        Pix_trans((pSt->Icursol_main >> 1) + pSt->Icursol_main, (ULONG*)((UCHAR*)ST_LOAD_BUF + pSt->Mixed_pix_no * 0x4B0));
        mix_id = pG->SaveData.Item_work[pSt->Icursol_sub].Id;
        pG->SaveData.Item_work[pSt->Icursol_sub].Id = pG->SaveData.Item_work[pSt->Icursol_main].Id - ITEM_ROUND_OFS;
        if (pSt->Equip_item_no == pSt->Icursol_sub)
        {
            pSt->Equip_item_id = pG->SaveData.Item_work[pSt->Equip_item_no].Id;
        }
        pG->SaveData.Item_work[pSt->Icursol_main].Id = mix_id + ITEM_ROUND_OFS;
        mix_id = pG->SaveData.Item_work[pSt->Icursol_main].Num;
        pG->SaveData.Item_work[pSt->Icursol_main].Num = pG->SaveData.Item_work[pSt->Icursol_sub].Num;
        pG->SaveData.Item_work[pSt->Icursol_sub].Num = mix_id;
        chg_idx = pSt->Icursol_main;
        if (pG->SaveData.Item_work[chg_idx].Num != 0)
        {
            Pix_trans((pSt->Icursol_main >> 1) + chg_idx, (ULONG*)((UCHAR*)ST_LOAD_BUF + pSt->Mixed_pix_no * 0x4B0));
        }
        else
        {
            Set_iwork(chg_idx, ITEM_00, 0, 0);
            Pix_clear((pSt->Icursol_main >> 1) + pSt->Icursol_main);
        }
        pSt->Sub_rtn3 = ITEM_MIX_SLIDE;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        Check_cursol_distance(1);
        break;
    case ITEM_MIX_CONV_MAIN:
        // no Item_data_tbl row yields Mix_type 9; type 10 appears only in the unreferenced Mix_m_a and Mix_m_b
        Cd_read(MIX_PIX, (ULONG*)ST_LOAD_BUF, 0, (UCHAR*)"MIX ITP");
        if (pG->SaveData.Item_work[pSt->Icursol_sub].Id == ITEM_36)
        {
            mix_id = ITEM_25;
        }
        if (pG->SaveData.Item_work[pSt->Icursol_sub].Id == ITEM_37)
        {
            mix_id = ITEM_26;
        }
        if (pG->SaveData.Item_work[pSt->Icursol_main].Num < 7)
        {
            pG->SaveData.Item_work[pSt->Icursol_main].Id = mix_id;
            Pix_trans((pSt->Icursol_main >> 1) + pSt->Icursol_main, (ULONG*)((UCHAR*)ST_LOAD_BUF + pSt->Mixed_pix_no * 0x4B0));
            Set_iwork(pSt->Icursol_sub, ITEM_00, 0, 0);
            Pix_clear((pSt->Icursol_sub >> 1) + pSt->Icursol_sub);
        }
        else
        {
            pG->SaveData.Item_work[pSt->Icursol_main].Num -= 6;
            pG->SaveData.Item_work[pSt->Icursol_sub].Id = mix_id;
            pG->SaveData.Item_work[pSt->Icursol_sub].Num = 6;
            Pix_trans((pSt->Icursol_sub >> 1) + pSt->Icursol_sub, (ULONG*)((UCHAR*)ST_LOAD_BUF + pSt->Mixed_pix_no * 0x4B0));
        }
        Check_cursol_distance(0);
        pSt->Sub_rtn3 = ITEM_MIX_SLIDE;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        break;
    case ITEM_MIX_CONV_SUB:
        Cd_read(MIX_PIX, (ULONG*)ST_LOAD_BUF, 0, (UCHAR*)"MIX ITP");
        if (pG->SaveData.Item_work[pSt->Icursol_main].Id == ITEM_36)
        {
            mix_id = ITEM_25;
        }
        if (pG->SaveData.Item_work[pSt->Icursol_main].Id == ITEM_37)
        {
            mix_id = ITEM_26;
        }
        if (pG->SaveData.Item_work[pSt->Icursol_sub].Num < 7)
        {
            pG->SaveData.Item_work[pSt->Icursol_sub].Id = mix_id;
            Pix_trans((pSt->Icursol_sub >> 1) + pSt->Icursol_sub, (ULONG*)((UCHAR*)ST_LOAD_BUF + pSt->Mixed_pix_no * 0x4B0));
            Set_iwork(pSt->Icursol_main, ITEM_00, 0, 0);
            Pix_clear((pSt->Icursol_main >> 1) + pSt->Icursol_main);
        }
        else
        {
            pG->SaveData.Item_work[pSt->Icursol_sub].Num -= 6;
            pG->SaveData.Item_work[pSt->Icursol_main].Id = mix_id;
            pG->SaveData.Item_work[pSt->Icursol_main].Num = 6;
            Pix_trans((pSt->Icursol_main >> 1) + pSt->Icursol_main, (ULONG*)((UCHAR*)ST_LOAD_BUF + pSt->Mixed_pix_no * 0x4B0));
        }
        Check_cursol_distance(0);
        pSt->Sub_rtn3 = ITEM_MIX_SLIDE;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        break;
    case ITEM_MIX_HERB:
        if (pSt->Sub_rtn4 == 0)
        {
            Mess_set(MESS_POS(16, 175), MESS_ATTR_STATUS, 0xB, 0);
            pSt->Sub_rtn4++;
        }
        else if ((Moji.Mess_flg & MESS_ON) == 0)
        {
            if ((Moji.Mess_flg & MESS_FLG_SEL_NO) == 0)
            {
                pSt->Sub_rtn3 = ITEM_MIX_CREATE;
            }
            else
            {
                pSt->Sub_rtn5 = 0;
                pSt->Sub_rtn4 = 0;
                pSt->Sub_rtn3 = ITEM_MIX_NONE;
            }
        }
        St_disp_cursol1(pG->SaveData.Item_work[pSt->Icursol_sub].Size);
        break;
    }
}

VOID St_com_inspect(VOID)
{
    STATUS* pSt;  // local alias for global St (status-screen state)
    ULONG item_id;  // ID of the item being inspected
    ULONG mess_no;  // message number of the item's description (item_id + 0x10)

    pSt = &St;
    item_id = G.SaveData.Item_work[St.Icursol_main].Id;
    St.Exit_flg = 0;
    mess_no = item_id + 0x10;
    switch (St.Sub_rtn3)
    {
    case 0:
        Cd.Fno = ITPS_ITP;
        Cd.Fsize = 0x3000;
        Cd.Fsector = CD_LBA(floc[ITPS_ITP]);
        Cd.Fsector += G.SaveData.Item_work[pSt->Icursol_main].Id * 6;
        Cd.Fsum = Itp_check_sum[G.SaveData.Item_work[pSt->Icursol_main].Id];
        Cd_read(ITPS_ITP, (ULONG*)ST_LOAD_BUF, 2, (UCHAR*)"ITP");
        Set_Ctpage(23, 8);
        Mapping_tim((ULONG*)ST_LOAD_BUF);
        St_init_disp_frame(0);
        St_init_disp_itp(0);
        pSt->Frame_pos_y = 0x102;
        pSt->Sub_rtn3++;
        pSt->Sub_rtn4 = 0;
        // falls through
    case 1:
        pSt->Message_pos_x -= 12;
        // falls through
    case 2:
        if (++pSt->Sub_rtn4 >= 5)
        {
            pSt->Sub_rtn3++;
            pSt->Sub_rtn4 = 0;
        }
        pSt->Message_pos_x += 6;
        pSt->Message_pos_y += 8;
        pSt->Menu1_pos_x += 8;
        pSt->Sub_pos_x -= 6;
        break;
    case 3:
        if (++pSt->Sub_rtn4 >= 7)
        {
            pSt->Sub_rtn3++;
            pSt->Sub_rtn4 = 0;
        }
        pSt->Frame_pos_y -= 15;
        break;
    case 4:
        pSt->Frame_pos_y -= 15;
        pSt->Message_pos_x -= 12;
        // falls through
    case 5:
        if (++pSt->Sub_rtn4 >= 5)
        {
            pSt->Sub_rtn3++;
            pSt->Sub_rtn4 = 0;
        }
        pSt->Message_pos_x += 6;
        pSt->Message_pos_y -= 8;
        break;
    case 6:
        if (++pSt->Sub_rtn4 >= 9)
        {
            Mess_set(MESS_POS(16, 175), MESS_ATTR_STATUS, mess_no, 0);
            pSt->Sub_rtn3++;
        }
        break;
    case 7:
        if (!(Moji.Mess_flg & MESS_ON))
        {
            Snd_se_stad(SOUND_CORE_CANCEL, 0);
            Flg_on(G.SaveData.Item_c_flg, Item_data_tbl[item_id].Item_attribute);
            pSt->Sub_rtn3 = 8;
            pSt->Sub_rtn4 = 0;
        }
        break;
    case 8:
        pSt->Message_pos_x -= 12;
        // falls through
    case 9:
        if (++pSt->Sub_rtn4 >= 5)
        {
            pSt->Sub_rtn3++;
            pSt->Sub_rtn4 = 0;
        }
        pSt->Message_pos_x += 6;
        pSt->Message_pos_y += 8;
        break;
    case 10:
        if (++pSt->Sub_rtn4 >= 7)
        {
            pSt->Sub_rtn3++;
            pSt->Sub_rtn4 = 0;
        }
        pSt->Frame_pos_y += 15;
        break;
    case 11:
        pSt->Frame_pos_y += 15;
        pSt->Message_pos_x -= 12;
        // falls through
    case 12:
        if (++pSt->Sub_rtn4 >= 5)
        {
            pSt->Sub_rtn3++;
            pSt->Sub_rtn4 = 0;
        }
        pSt->Message_pos_x += 6;
        pSt->Message_pos_y -= 8;
        pSt->Sub_pos_x += 6;
        break;
    case 13:
        pSt->Sub_rtn1 = pSt->Sub_rtn2 = pSt->Sub_rtn3 = 0;
        pSt->Sub_rtn4 = 0;
        break;
    }
    St_disp_itp(0);
    St_disp_frame(0);
}

VOID St_menu0_file(VOID)
{
    // File_pos_x step for each frame of the page-turn slide
    static UCHAR add[12] =
    {
        1,  // 0 //
        2,  // 1 //
        4,  // 2 //
        6,  // 3 //
        8,  // 4 //
        10, // 5 //
        16, // 6 //
        32, // 7 //
        48, // 8 //
        64, // 9 //
        96, // 10 //
        112 // 11 //
    };
    register MODEL_WORK* pOm;  // file-book model work being initialised
    register GLOBAL* pG;  // local alias for global G
    register STATUS* pSt;  // local alias for global St (status-screen state)
    register ULONG* pw;  // write cursor into the ST_TMD_C model buffer
    register ULONG page_max;  // last page number of the selected file (File_data Page_max)
    register ULONG old_file;  // selected file before this frame's input, to detect a move for the cursor SE
    register ULONG i;  // book index, counted down
    register ULONG j;  // file slot index within the book, counted down
    register ULONG ctpage_code;  // XOR-encoded address of G.Ctpage for the second image upload

    pG = &G;
    pSt = &St;
    pw = (ULONG*)ST_TMD_C;

    St.Exit_flg = 0;

    switch (St.Sub_rtn1)
    {
    case 0:
        Cd_read(ST_FILE_TS, (ULONG*)ST_LOAD_BUF, 0, (UCHAR*)"FILE TIM TM2");

        Set_Ctpage(23, 9);
        Mapping_tim((ULONG*)ST_LOAD_BUF);

        Memcpy(ST_TMD_A, (ST_LOAD_BUF + 0x4E20), 0x64C);
        Mapping_tmd(1, (ULONG*)ST_TMD_A, 0x17, 9);

        Memcpy(ST_TMD_B, (ST_LOAD_BUF + 0x546C), 0x8C);
        Mapping_tmd(1, (ULONG*)ST_TMD_B, 0x17, 9);

        i = 3;
        while (i)
        {
            i--;
            pOm = &St.Fmodel[i * 10];

            pOm->pTmd = (ULONG*)(ST_TMD_A + 0xC);
            pOm->pTmd2 = (ULONG*)(ST_TMD_A + 0x28);
            pOm->Poly_rgb = 0x808080;

            pOm->Old_x = pOm->Pos_x = 0;
            pOm->Old_y = pOm->Pos_y = 0;
            pOm->Old_z = pOm->Pos_z = 0;

            pOm->Cdir_x = 0;
            pOm->Cdir_y = 0xC00;
            pOm->Cdir_z = 0;
            pOm->pSuper = (ULONG*)&GsIDMATRIX;
            *(MATRIX*)pOm->M = GsIDMATRIX;

            pw = (ULONG*)PresetObjectGT3_neo(pOm, pw, 0);

            pw = (ULONG*)PresetObjectGT4_neo(pOm, pw, 0);

            Texture_Move(pOm, 0x17, 0, i + 0x1E9);

            j = 8;
            while (j)
            {
                j--;
                pOm = &St.Fmodel[i * 10 + j + 1];

                pOm->pTmd = (ULONG*)(ST_TMD_B + 0xC);
                pOm->pTmd2 = (ULONG*)(ST_TMD_B + 0x28);
                pOm->Poly_rgb = 0x808080;

                pOm->Cdir_x = pOm->Old_x = pOm->Pos_x = 0;
                pOm->Cdir_y = pOm->Old_y = pOm->Pos_y = 0;
                pOm->Cdir_z = pOm->Old_z = pOm->Pos_z = 0;

                pOm->pSuper = (ULONG*)St.Fmodel[i * 10].M;
                *(MATRIX*)pOm->M = GsIDMATRIX;

                pw = (ULONG*)PresetObjectGT3_neo(pOm, pw, 0);

                pw = (ULONG*)PresetObjectGT4_neo(pOm, pw, 0);
            }
        }

        St_init_disp_frame(1);
        St_init_disp_filesel();

        pSt->Frame_pos_y = 0x11E;
        pSt->F_move_x = 0x400;

        pSt->F_sel_book = 0;
        pSt->F_sel_file = 0;
        pSt->Goffset_add = 0;

        if (G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES] != FILE_TAG_NONE)
        {
            pSt->F_sel_file = 0;
        }
        else
        {
            move_file_tag(0);
        }

        pSt->Sub_rtn1 = 1;
        pSt->Sub_rtn2 = 0;

    case 1:
        if (pSt->Sub_rtn2++ >= 12)
        {
            pSt->Sub_rtn1 = 3;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Message_pos_y += (pSt->Sub_rtn2 + 1) * 2;
        pSt->Frame_pos_y -= (pSt->Sub_rtn2 + 2) * 2;
        pSt->Sub_pos_x -= 6;
        St_disp_filesel();
        ST_Om_trans();
        break;
    case 2:
        if (pSt->Sub_rtn2++ >= 12)
        {
            pSt->Sub_rtn0 = 2;
            pSt->Sub_rtn1 = 0;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Message_pos_y -= 14;
        pSt->Frame_pos_y += 13;
        pSt->Sub_pos_x += 6;
        St_disp_filesel();
        ST_Om_trans();
        break;
    case 3:
        if (G.System_flg & SYS_PAD_REPEAT)
        {
            if (pG->Padd1 & PAD_LEFT)
            {
                pSt->Sub_rtn1 = 4;
                Snd_se_stad(SOUND_CORE_FILE_BOOK, NULL);
            }
            if (pG->Padd1 & PAD_RIGHT)
            {
                pSt->Sub_rtn1 = 5;
                Snd_se_stad(SOUND_CORE_FILE_BOOK, NULL);
            }
        }
        if (pG->Key_trg & KEY_CONFIRM && G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES] != FILE_TAG_NONE)
        {
            pSt->F_page_no = 0;
            pSt->Sub_rtn1 = 6;
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
        }
        else if (pG->Key_trg & KEY_CANCEL)
        {
            pSt->Sub_rtn1 = 2;
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
        }
        St_disp_filesel();
        ST_Om_trans();
        break;
    case 4:
    case 5:
        if (pSt->Sub_rtn2++ >= 12)
        {
            if (pSt->Sub_rtn1 == 4)
            {
                pSt->F_sel_book--;
                if (pSt->F_sel_book < 0)
                {
                    pSt->F_sel_book = FILE_BOOK_NUM - 1;
                }
            }
            else
            {
                pSt->F_sel_book++;
                if (pSt->F_sel_book >= FILE_BOOK_NUM)
                {
                    pSt->F_sel_book = 0;
                }
            }
            if (G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES] != FILE_TAG_NONE)
            {
                pSt->F_sel_file = 0;
            }
            else
            {
                move_file_tag(0);
            }
            pSt->F_move_x = 0x400;
            pSt->F_move_y = 0;
            pSt->Sub_rtn1 = 3;
            pSt->Sub_rtn2 = 0;
            pSt->Sub_rtn3 = 0;
            if (pG->Padd1 & PAD_LEFT)
            {
                pSt->Sub_rtn1 = 4;
                Snd_se_stad(SOUND_CORE_FILE_BOOK, NULL);
            }
            if (pG->Padd1 & PAD_RIGHT)
            {
                pSt->Sub_rtn1 = 5;
                Snd_se_stad(SOUND_CORE_FILE_BOOK, NULL);
            }
        }
        else
        {
            if (pSt->Sub_rtn1 == 4)
            {
                pSt->F_move_x -= pSt->Sub_rtn2 * 16;
            }
            else
            {
                pSt->F_move_x += pSt->Sub_rtn2 * 16;
            }
        }
        St_disp_filesel();
        ST_Om_trans();
        break;
    case 6:
        if (pSt->Sub_rtn2++ >= 11)
        {
            pSt->Sub_rtn1 = 8;
            pSt->Sub_rtn2 = 0;
        }
        else
        {
            pSt->Goffset_add += (SHORT)(pSt->Sub_rtn2 * 4 + 20);
        }
        ST_Om_trans();
        break;
    case 7:
        if (pSt->Sub_rtn2++ >= 11)
        {
            pSt->Sub_rtn1 = 3;
            pSt->Sub_rtn2 = 0;
        }
        else
        {
            pSt->Goffset_add -= (SHORT)(pSt->Sub_rtn2 * 4 + 20);
        }
        ST_Om_trans();
        break;
    case 8:
    case 9:
        if (pSt->Sub_rtn2++ >= 11)
        {
            if (pSt->Sub_rtn1 == 8)
            {
                pSt->Sub_rtn1 = 10;
            }
            else
            {
                pSt->Sub_rtn1 = 7;
            }
            pSt->Sub_rtn2 = 0;
        }
        ST_Om_trans();
        break;
    case 10:
        old_file = pSt->F_sel_file;
        if (G.System_flg & SYS_PAD_REPEAT)
        {
            if (pG->Padd1 & PAD_UP)
            {
                move_file_tag(1);
            }
            if (pG->Padd1 & PAD_DOWN)
            {
                move_file_tag(0);
            }
            if (old_file != pSt->F_sel_file)
            {
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        if (pG->Key_trg & KEY_CONFIRM && G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES + pSt->F_sel_file] != FILE_TAG_NONE)
        {
            pSt->F_page_no = 0;
            pSt->Sub_rtn1 = 11;
            St_init_disp_file();
            pSt->Fread_char = 0;
            Task_execute(2, file_moji_load);
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
        }
        else if (pG->Key_trg & KEY_CANCEL)
        {
            pSt->Sub_rtn1 = 9;
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
        }
        St_disp_name(0x10, 0xCB, MOJI_PRI(2), G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES + pSt->F_sel_file] + ITEM_FILE_TOP);
        ST_Om_trans();
        break;
    case 11:
        if (pSt->Sub_rtn2++ >= 14)
        {
            if (Task_status(2))
            {
                pSt->Sub_rtn2 = 14;
                break;
            }
            Set_Ctpage(23, 9);
            Mapping_tim((ULONG*)ST_LOAD_BUF);
            ctpage_code = ((ULONG)&G.Ctpage + 0x10000UL) ^ (ULONG)pSt;
            *(USHORT*)((ctpage_code ^ (ULONG)pSt) - 0x10000UL) = CLUT_PAGE(23, 10);
            Mapping_tim((ULONG*)ST_LOAD_BUF2);
            pSt->Sub_rtn1 = 16;
            pSt->Sub_rtn2 = 0;
            pSt->File_pos_x = 0x138;
            Snd_se_stad(SOUND_CORE_PAGE, NULL);
            Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
            break;
        }
        else
        {
            pSt->Frame_pos_y += 0x16;
            pSt->Status_pos_x -= 0x16;
            pSt->Menu0_pos_y -= 0x13;
            pSt->Itemlist_pos_x += 0x15;
            pSt->Message_pos_y += 0x15;
        }
        ST_Om_trans();
        break;
    case 12:
RTN_8:
        if (pSt->Sub_rtn2++ >= 13)
        {
            Bg_set_mode(BG_MODE_CLEAR, RGB(8, 8, 32));
            pSt->Sub_rtn1 = 10;
            pSt->Sub_rtn2 = 0;
            pSt->Frame_pos_y -= 0x16;
            pSt->Status_pos_x += 0x16;
            pSt->Menu0_pos_y += 0x13;
            pSt->Itemlist_pos_x -= 0x15;
            pSt->Message_pos_y -= 0x15;
        }
        else
        {
            pSt->Frame_pos_y -= 0x16;
            pSt->Status_pos_x += 0x16;
            pSt->Menu0_pos_y += 0x13;
            pSt->Itemlist_pos_x -= 0x15;
            pSt->Message_pos_y -= 0x15;
        }
        ST_Om_trans();
        break;
    case 13:
        page_max = File_data[(UINT)G.SaveData.File_tag_bk[St.F_sel_book * FILE_BOOK_FILES + St.F_sel_file]].Page_max;
        if (pSt->blink_sw0)
        {
            if (pSt->blink_timer0 < 10)
            {
                pSt->blink_sw0 = 0;
            }
            pSt->blink_timer0 -= 2;
        }
        else
        {
            if (pSt->blink_timer0 >= 0x33)
            {
                pSt->blink_sw0 = 1;
            }
            pSt->blink_timer0 += 2;
        }
        if (pG->Key_trg & KEY_CANCEL)
        {
            Cd_read(ST_FILE_TS, (ULONG*)ST_LOAD_BUF, 0, (UCHAR*)"FILE TIM TM2");
            Set_Ctpage(23, 9);
            Mapping_tim((ULONG*)ST_LOAD_BUF);
            pSt->Sub_rtn1 = 12;
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            goto RTN_8;
        }
        if (G.System_flg & SYS_PAD_REPEAT)
        {
            if (pG->Padd1 & (PAD_RIGHT | PAD_LEFT))
            {
                do
                {
                    if (pG->Padd1 & PAD_RIGHT)
                    {
                        if (pSt->F_page_no < page_max)
                        {
                            pSt->F_page_no++;
                            pSt->Sub_rtn1 = 15;
                            goto file_page_load; // shared page-load tail
                        }
                        {
                            pSt->Sub_rtn1 = 14;
                            Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                        }
                    }
                    if (pG->Padd1 & PAD_LEFT && pSt->F_page_no)
                    {
                        pSt->F_page_no--;
                        pSt->Sub_rtn1 = 17;
file_page_load:
                        switch (0) default: Snd_se_stad(SOUND_CORE_PAGE, NULL);
                        pSt->Fread_char = 1;
                        Task_execute(2, file_moji_load);
                    }
                } while (0);
            }
        }
        St_disp_file();
        break;
    case 14:
        if (pG->Key_trg & (KEY_CONFIRM | KEY_CANCEL))
        {
            Cd_read(ST_FILE_TS, (ULONG*)ST_LOAD_BUF, 0, (UCHAR*)"FILE TIM TM2");
            Set_Ctpage(23, 9);
            Mapping_tim((ULONG*)ST_LOAD_BUF);
            pSt->Sub_rtn1 = 12;
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
            goto RTN_8;
        }
        if (G.System_flg & SYS_PAD_REPEAT && pG->Padd1 & PAD_LEFT)
        {
            pSt->Sub_rtn1 = 13;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        }
        St_disp_file();
        break;
    case 15:
    case 16:
        if (pSt->Sub_rtn2++ >= 11)
        {
            if (pSt->Sub_rtn1 == 15)
            {
                if (Task_status(2))
                {
                    pSt->Sub_rtn2 = 14;
                    goto W_EXIT;
                }
                Set_Ctpage(23, 10);
                Mapping_tim((ULONG*)ST_LOAD_BUF);
                pSt->File_pos_x = 0x138;
                pSt->Sub_rtn1 = 16;
            }
            else
            {
                pSt->Sub_rtn1 = 13;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        }
        else
        {
            if (pSt->Sub_rtn1 == 15)
            {
                pSt->File_pos_x -= add[pSt->Sub_rtn2];
            }
            else
            {
                pSt->File_pos_x -= add[11 - pSt->Sub_rtn2];
            }
        }
        St_disp_file();
        break;
    case 17:
    case 18:
        if (pSt->Sub_rtn2++ >= 11)
        {
            if (pSt->Sub_rtn1 == 17)
            {
                if (Task_status(2))
                {
                    pSt->Sub_rtn2 = 14;
                    goto W_EXIT;
                }
                Set_Ctpage(23, 10);
                Mapping_tim((ULONG*)ST_LOAD_BUF);
                pSt->File_pos_x = -0x106;
                pSt->Sub_rtn1 = 18;
            }
            else
            {
                pSt->Sub_rtn1 = 13;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        }
        else
        {
            if (pSt->Sub_rtn1 == 17)
            {
                pSt->File_pos_x += add[pSt->Sub_rtn2];
            }
            else
            {
                pSt->File_pos_x += add[11 - pSt->Sub_rtn2];
            }
        }
W_EXIT:
        St_disp_file();
    }
    St_disp_frame(1);
}

VOID file_moji_load(VOID)
{
#if defined(LOCALE_JA_JP)
    static UCHAR File_offset[25] =
    {
        0x00, // 0 //
        0x07, // 1 //
        0x0D, // 2 //
        0x10, // 3 //
        0x13, // 4 //
        0x1B, // 5 //
        0x23, // 6 //
        0x2B, // 7 //
        0x30, // 8 //
        0x36, // 9 //
        0x3B, // 10 //
        0x3E, // 11 //
        0x42, // 12 //
        0x46, // 13 //
        0x4A, // 14 //
        0x4E, // 15 //
        0x54, // 16 //
        0x59, // 17 //
        0x60, // 18 //
        0x65, // 19 //
        0x69, // 20 //
        0x6F, // 21 //
        0x73, // 22 //
        0x78, // 23 //
        0x84  // 24 //
    };
#elif defined(LOCALE_IT_IT)
    static UCHAR File_offset[25] =
    {
        0x00, // 0 //
        0x07, // 1 //
        0x0E, // 2 //
        0x11, // 3 //
        0x15, // 4 //
        0x21, // 5 //
        0x2C, // 6 //
        0x37, // 7 //
        0x3F, // 8 //
        0x45, // 9 //
        0x4B, // 10 //
        0x4E, // 11 //
        0x52, // 12 //
        0x57, // 13 //
        0x5B, // 14 //
        0x60, // 15 //
        0x6A, // 16 //
        0x72, // 17 //
        0x7D, // 18 //
        0x84, // 19 //
        0x87, // 20 //
        0x90, // 21 //
        0x97, // 22 //
        0x9D, // 23 //
        0xAD  // 24 //
    };
#elif defined(LOCALE_FR_FR)
    static UCHAR File_offset[25] =
    {
        0x00, // 0 //
        0x07, // 1 //
        0x0E, // 2 //
        0x11, // 3 //
        0x15, // 4 //
        0x20, // 5 //
        0x2B, // 6 //
        0x36, // 7 //
        0x3E, // 8 //
        0x44, // 9 //
        0x4A, // 10 //
        0x4D, // 11 //
        0x51, // 12 //
        0x56, // 13 //
        0x5A, // 14 //
        0x5F, // 15 //
        0x69, // 16 //
        0x71, // 17 //
        0x7C, // 18 //
        0x83, // 19 //
        0x86, // 20 //
        0x8E, // 21 //
        0x94, // 22 //
        0x9A, // 23 //
        0xAA  // 24 //
    };
#elif defined(LOCALE_ES_ES)
    static UCHAR File_offset[25] =
    {
        0x00, // 0 //
        0x07, // 1 //
        0x0F, // 2 //
        0x13, // 3 //
        0x17, // 4 //
        0x22, // 5 //
        0x2D, // 6 //
        0x38, // 7 //
        0x3F, // 8 //
        0x45, // 9 //
        0x4C, // 10 //
        0x4F, // 11 //
        0x53, // 12 //
        0x58, // 13 //
        0x5C, // 14 //
        0x61, // 15 //
        0x6B, // 16 //
        0x72, // 17 //
        0x7D, // 18 //
        0x84, // 19 //
        0x87, // 20 //
        0x90, // 21 //
        0x97, // 22 //
        0x9D, // 23 //
        0xAE  // 24 //
    };
#elif defined(LOCALE_DE_DE)
    static UCHAR File_offset[25] =
    {
        0x00, // 0 //
        0x09, // 1 //
        0x11, // 2 //
        0x14, // 3 //
        0x18, // 4 //
        0x25, // 5 //
        0x31, // 6 //
        0x3D, // 7 //
        0x45, // 8 //
        0x4B, // 9 //
        0x52, // 10 //
        0x55, // 11 //
        0x59, // 12 //
        0x5E, // 13 //
        0x62, // 14 //
        0x67, // 15 //
        0x71, // 16 //
        0x7A, // 17 //
        0x86, // 18 //
        0x8D, // 19 //
        0x90, // 20 //
        0x99, // 21 //
        0xA0, // 22 //
        0xA6, // 23 //
        0xB7  // 24 //
    };
#else
    static UCHAR File_offset[25] =
    {
        0x00, // 0 //
        0x07, // 1 //
        0x0E, // 2 //
        0x11, // 3 //
        0x15, // 4 //
        0x20, // 5 //
        0x2B, // 6 //
        0x36, // 7 //
        0x3E, // 8 //
        0x44, // 9 //
        0x4C, // 10 //
        0x4F, // 11 //
        0x53, // 12 //
        0x58, // 13 //
        0x5C, // 14 //
        0x61, // 15 //
        0x6B, // 16 //
        0x73, // 17 //
        0x7E, // 18 //
        0x85, // 19 //
        0x88, // 20 //
        0x90, // 21 //
        0x97, // 22 //
        0x9D, // 23 //
        0xAE  // 24 //
    };
#endif
    ULONG tmp;  // index into fits_floc: the document's first entry, moved to the page entry when reading a page
    ULONG idx;  // first page entry of the file (base + 1)

    tmp = (UINT)File_offset[G.SaveData.File_tag_bk[St.F_sel_book * FILE_BOOK_FILES + (INT)St.F_sel_file]];
    if (St.Fread_char != 0)
    {
        idx = tmp + 1;
        tmp = idx + (UINT)St.F_page_no;
    }
    Cd.Fno = FILES_TIM;
    Cd.Fsector = CD_LBA(floc[FILES_TIM]);
    Cd.Fsize = fits_floc[tmp].size;
    Cd.Fsum = fits_floc[tmp].sum;
    Cd.Fsector += CD_LBA(fits_floc[tmp]);
    Cd_read(FILES_TIM, (ULONG*)ST_LOAD_BUF, 3, (UCHAR*)"FILE ETC");
    Task_exit();
}

VOID move_file_tag(register ULONG type)
{
    register STATUS* pSt = &St;  // local alias for global St (status-screen state)
    ULONG i;  // tag slot index within the book, counted down
    ULONG cnt;  // number of occupied tag slots in the selected book
    ULONG book_no;  // first File_tag_bk slot of the selected book

    i = FILE_BOOK_FILES;
    cnt = 0;
    book_no = St.F_sel_book * FILE_BOOK_FILES;
    do
    {
        i--;
        if (G.SaveData.File_tag_bk[book_no + i] != FILE_TAG_NONE)
        {
            cnt++;
        }
    } while (i != 0);
    if (cnt != 0)
    {
        if (type != 0)
        {
prev_file:
            pSt->F_sel_file--;
            if (pSt->F_sel_file < 0)
            {
                pSt->F_sel_file = FILE_BOOK_FILES - 1;
            }
            if (G.SaveData.File_tag_bk[book_no + pSt->F_sel_file] == FILE_TAG_NONE)
            {
                goto prev_file;
            }
        }
        else
        {
next_file:
            pSt->F_sel_file++;
            if (pSt->F_sel_file > FILE_BOOK_FILES - 1)
            {
                pSt->F_sel_file = 0;
            }
            if (G.SaveData.File_tag_bk[book_no + pSt->F_sel_file] == FILE_TAG_NONE)
            {
                goto next_file;
            }
        }
    }
}

#include "DEF\MAP_FLOOR.H"

// { u, v, w, h } of the two corner sprites; St_disp_map and St_disp_map_rooms put sprite i at (i * 240 + 10, i * 5 + 16)
static UCHAR Map_char_tbl[2][4] =
{
    { 0x00, 0x00, 0x60, 0x20 }, // 0 //
    { 0x60, 0x00, 0x20, 0x30 }  // 1 //
};

VOID St_menu0_map(VOID)
{
    UCHAR old_map;  // map page before this frame's input, to detect a floor change
    USHORT file_no;  // MAPS_PIX file index of the map page (Map_info File_no)
    ULONG chk;  // Check_map_no result: map page of the player's current room
    RECT rect;  // VRAM rectangle the map image is uploaded to
    STATUS* pSt = &St;  // local alias for global St (status-screen state)
    GLOBAL* pG = &G;  // local alias for global G

    pSt->Exit_flg = 0;
    switch (pSt->Sub_rtn1)
    {
    case 0:
        chk = Check_map_no(G.SaveData.Stage_no, G.SaveData.Room_no);
        pSt->Map_no = (UCHAR)chk;
        file_no = Map_info[chk & 0xFF].File_no;
        Cd.Fno = MAPS_PIX;
        Cd.Fsector = CD_LBA(floc[MAPS_PIX]);
        Cd.Fsize = maps_floc[file_no].size;
        Cd.Fsum = maps_floc[file_no].sum;
        Cd.Fsector += CD_LBA(maps_floc[file_no]);
        Cd_read(MAPS_PIX, (ULONG*)ST_LOAD_BUF, 2, (UCHAR*)"MAP FILE");
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        LoadImage(&rect, (ULONG*)ST_LOAD_BUF);
        DrawSync(0);
        pSt->Sub_rtn1 = 1;
        pSt->Sub_rtn2 = 0;
        pSt->Map_offset_x = 0;
        pSt->Map_offset_y = 0;
        St_init_disp_map();
        break;
    case 1:
        if (0xC < pSt->Sub_rtn2++)
        {
            pSt->Sub_rtn1 = 3;
            pSt->Sub_rtn2 = 0;
            Snd_se_stad(SOUND_CORE_MAP, NULL);
        }
        pSt->Status_pos_x -= 0x16;
        pSt->Menu0_pos_y -= 0x13;
        pSt->Itemlist_pos_x += 0x15;
        pSt->Message_pos_y += 0x15;
        break;
    case 2:
        if (0xC < pSt->Sub_rtn2++)
        {
            pSt->Sub_rtn0 = 2;
            pSt->Sub_rtn1 = 0;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Status_pos_x += 0x16;
        pSt->Menu0_pos_y += 0x13;
        pSt->Itemlist_pos_x -= 0x15;
        pSt->Message_pos_y -= 0x15;
        break;
    case 3:
        old_map = pSt->Map_no;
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
        if (((INT)G.System_flg < 0) && (1 < pSt->Map_no))
        {
            if (((pG->Padd1 & PAD_UP) != 0) && (1 < map_up_floor[pSt->Map_no]) && (Flg_ck(&G.SaveData.Map_o_flg, map_up_floor[pSt->Map_no]) != 0))
            {
                pSt->Map_no = map_up_floor[pSt->Map_no];
            }
            if (((pG->Padd1 & PAD_DOWN) != 0) && (1 < map_down_floor[pSt->Map_no]) && (Flg_ck(&G.SaveData.Map_o_flg, map_down_floor[pSt->Map_no]) != 0))
            {
                pSt->Map_no = map_down_floor[pSt->Map_no];
            }
            if (old_map != pSt->Map_no)
            {
                pSt->Sub_rtn1 = 4;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        if ((pG->Key_trg & KEY_CANCEL) != 0)
        {
            pSt->Sub_rtn1 = 2;
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
        }
        if (pSt->Sub_rtn1 == 3)
        {
            St_disp_map();
        }
        break;
    case 4:
        file_no = Map_info[pSt->Map_no].File_no;
        Cd.Fno = MAPS_PIX;
        Cd.Fsector = CD_LBA(floc[MAPS_PIX]);
        Cd.Fsize = maps_floc[file_no].size;
        Cd.Fsum = maps_floc[file_no].sum;
        Cd.Fsector += CD_LBA(maps_floc[file_no]);
        Cd_read(MAPS_PIX, (ULONG*)ST_LOAD_BUF, 2, (UCHAR*)"MAP FILE");
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        LoadImage(&rect, (ULONG*)ST_LOAD_BUF);
        DrawSync(0);
        St_init_disp_map();
        pSt->blink_timer0 = 2;
        pSt->blink_sw0 = 0;
        pSt->Sub_rtn1 = 3;
        break;
    }
    St_disp_wall();
}

VOID St_init_map_floor(VOID)
{
    SPRT* sp;  // sprite cursor into the ST_SPRT_A pool
    UCHAR* pMapTbl;  // walks the Flag bytes of the map_down_floor door records, last record first
    INT tbl_ofs;  // byte offset of the current door record from the first one, at map_down_floor + 0x18
    INT col_cnt;  // sprites left for this record (two, one per frame buffer)
    UCHAR map_bits;  // record Flag byte; its low two bits pick the sprite u
    SHORT sz;  // sprite width and height (8)
    register UCHAR ccode;  // GPU command byte for the sprite (0x64)
    register UCHAR grey;  // sprite colour modulation (0x80, neutral)
    register UCHAR tex_v;  // sprite v coordinate in the texture page (0xF8)

    sp = (SPRT*)ST_SPRT_A;
    ccode = 0x64;
    grey = 0x80;
    tex_v = 0xF8;
    // pMapTbl and tbl_ofs both step down by 8 per pass, from map_down_floor + 0x82 (St_map_tbl_start, tbl_ofs 0x68)
    // down to map_down_floor + 0x1A (St_map_tbl_end)
    pMapTbl = (UCHAR*)(map_down_floor + 0x8A);
    tbl_ofs = 0x70;
    do
    {
        pMapTbl -= 8;
        tbl_ofs -= 8;
        col_cnt = 2;
        do
        {
            setlen(sp, 4);
            setcode(sp, ccode);
            sp->r0 = grey;
            sp->g0 = grey;
            sp->b0 = grey;
            if (map_down_floor[tbl_ofs + 0x1B] != 0)
            {
                do { map_bits = *pMapTbl; } while (0);
                do { sp->v0 = tex_v; } while (0);
                sp->u0 = (map_bits & 3) << 3;
            }
            else
            {
                map_bits = *pMapTbl;
                sp->v0 = tex_v;
                sp->u0 = (map_bits & 3) * 8 + 0x20;
            }
            sp->x0 = *(SHORT*)(map_down_floor + tbl_ofs + 0x1C);
            sp->y0 = *(SHORT*)(map_down_floor + tbl_ofs + 0x1E);
            sz = 8;
            sp->w = sz;
            sp->h = sz;
            sz = 0;    // never read: a second assignment stops the load of 8 being hoisted out of the loop
            sp->clut = GetClut(0x100, 0x1FC);
            sp++;
            col_cnt--;
        } while (col_cnt != 0);
    } while (pMapTbl != (UCHAR*)St_map_tbl_end);
    SetDrawMode((DR_MODE*)&St.Dmode[0x13][0], 0, 0, 0x17, NULL);
    SetDrawMode((DR_MODE*)&St.Dmode[0x13][1], 0, 0, 0x17, NULL);
}

VOID St_disp_map_floor(VOID)
{
    SPRT* sp;  // sprite cursor into the ST_SPRT_A pool
    ULONG* ot;  // ordering-table slot the door sprites are added to
    ULONG rem_cnt;  // door records left to draw (14 down to 0)
    ULONG idx;  // byte offset of the current door record from the first one, at map_down_floor + 0x18 (rem_cnt * 8)

    ot = G.Ot0[G.Cbuf_id] + 4;
    sp = (SPRT*)ST_SPRT_A;
    rem_cnt = 0xE;
    if (G.Cbuf_id != 0)
    {
        sp++;
    }
    do
    {
        rem_cnt--;
        if (St.blink_sw0 != 0)
        {
            setRGB0(sp, 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(sp, 0x50, 0x50, 0x50);
        }
        // tests the Map_i_flg bit numbered St.Map_no; St_disp_map tests bit Map_info[].Map, which differs on pages 7 and 8
        if (Flg_ck(&G.SaveData.Map_i_flg, St.Map_no) != 0)
        {
            idx = rem_cnt * 8;
            if ((map_down_floor[idx + 0x19] == St.Map_no) && (Flg_ck(G.SaveData.Key_flg, map_down_floor[idx + 0x18]) == 0))
            {
                if ((G.Status_flg & STAT_SCENARIO_B) == 0)
                {
                    if ((map_down_floor[idx + 0x1A] & 0x40) == 0)
                    {
                        AddPrim(ot, (ULONG*)sp);
                    }
                }
                else
                {
                    if (((INT)G.Status_flg < 0) && ((map_down_floor[idx + 0x1A] & 0x40) != 0))
                    {
                        goto next_row;
                    }
                    if ((map_down_floor[idx + 0x1A] & 0x80) == 0)
                    {
                        AddPrim(ot, (ULONG*)sp);
                    }
                }
            }
        }
next_row:
        sp += 2;
    } while (rem_cnt != 0);
    AddPrim(ot, (ULONG*)&St.Dmode[0x13][G.Cbuf_id]);
}

VOID St_init_disp_map(VOID)
{
    SPRT* sp;  // sprite cursor into the map sprite pool
    ULONG i;  // map sprite index, counted down
    ULONG j;  // copy counter, counted down from 2
    ULONG n;  // map sprite index, counted down
    ULONG no;  // map page being built
    MAP_DATA* pRoomTbl;  // room table of the map page
    ULONG room_cnt;  // rooms left to set up (counts down to 0)

    no = St.Map_no;
    sp = ST_SPRT_B;
    j = 2;
    do
    {
        setSprt(sp);
        setSemiTrans(sp, 1);
        sp->r0 = 0x80;
        sp->g0 = 0x80;
        sp->b0 = 0x80;
        sp->u0 = 0;
        sp->v0 = 0;
        sp->w = 0x0C;
        sp->h = 0x0C;
        sp->clut = GetClut(0x100, 0x1EC);
        do { j--; } while (0);
        sp++;
    } while (j != 0);
    do { n = 2; } while (0);
    do
    {
        n--;
        j = 2;
        do
        {
            setSprt(sp);
            setSemiTrans(sp, 1);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = n * 0x0E;
            sp->v0 = 0x0C;
            sp->w = 0x0E;
            sp->h = 0x0C;
            sp->clut = GetClut(0x100, 0x1EC);
            sp++;
            j--;
        } while (j != 0);
    } while (n != 0);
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
            sp->u0 = Map_char_tbl[i][0];
            sp->v0 = Map_char_tbl[i][1];
            sp->w = Map_char_tbl[i][2];
            sp->h = Map_char_tbl[i][3];
            sp->clut = GetClut(0x100, 0x1F1);
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    room_cnt = Map_info[no].Room_num;
    pRoomTbl = Map_info[no].pMap_data;
    do
    {
        room_cnt--;
        j = 2;
        do
        {
            setSprt(sp);
            setSemiTrans(sp, 1);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = pRoomTbl[room_cnt].U;
            sp->v0 = pRoomTbl[room_cnt].V;
            sp->w = (USHORT)pRoomTbl[room_cnt].W;
            sp->h = (USHORT)pRoomTbl[room_cnt].H;
            sp->clut = GetClut(0x100, 0x1F2);
            sp++;
            j--;
        } while (j != 0);
    } while (room_cnt != 0);
    St_init_map_floor();
}

VOID St_disp_map(VOID)
{
    register SPRT* sp;  // sprite cursor into the map sprite pool
    register ULONG* pOt;  // ordering-table slot the map sprites are added to
    register STATUS* pSt;  // local alias for global St (status-screen state)
    register MAP_DATA* pMap_data;  // room table of the displayed map page
    ULONG now_room;  // index of the player's room within the displayed map page
    ULONG now_map;  // map page the player is currently on
    register ULONG col;  // CLUT row (VRAM y) used to colour the room sprite
    register ULONG i;  // player facing sector, then blink brightness, then sprite loop index

    sp = ST_SPRT_B;
    pOt = G.Ot0[G.Cbuf_id] + 5;
    pSt = &St;
    now_map = Check_map_no(G.SaveData.Stage_no, G.SaveData.Room_no);
    if (G.Cbuf_id)
    {
        sp++;
    }
    now_room = Check_room_no(St.Map_no, G.SaveData.Room_no);
    pMap_data = Map_info[St.Map_no].pMap_data;
    if (St.Map_no == now_map)
    {
        St.Map_pos_x = (G.Player.Pos_x + 28000) / 450;
        St.Map_pos_y = -((G.Player.Pos_z + 28000) / 450);
        St.Map_pos_x += St.Map_offset_x;
        St.Map_pos_y += St.Map_offset_y;
        i = ((G.Player.Cdir_y + 0x100) >> 9) & 7;
        setUV0(sp, i * 12, 0);
        i = St.blink_timer0 + 0x28;
        setRGB0(sp, i, i, i);
        setXY0(sp, St.Map_pos_x + pMap_data[now_room].B_pos_x, St.Map_pos_y + pMap_data[now_room].B_pos_y);
        AddPrim(pOt, sp);
    }
    sp += 2;
    if (pSt->Map_no >= 2)
    {
        i = 2;
        while (i)
        {
            i--;
            setXY0(sp, 0x98, i * 194 + 20);
            if (pSt->blink_sw0)
            {
                setRGB0(sp, 0x40, 0x40, 0x40);
            }
            else
            {
                setRGB0(sp, 0x80, 0x80, 0x80);
            }
            if (i)
            {
                if (map_down_floor[pSt->Map_no] >= 2)
                {
                    if (Flg_ck(&G.SaveData.Map_o_flg, map_down_floor[pSt->Map_no]))
                    {
                        do { AddPrim(pOt, sp); } while (0);  // scheduling hint: ranks this AddPrim call ahead of register pressure from sp/i
                    }
                }
            }
            else
            {
                if (map_up_floor[pSt->Map_no] >= 2)
                {
                    if (Flg_ck(&G.SaveData.Map_o_flg, map_up_floor[pSt->Map_no]))
                    {
                        do { AddPrim(pOt, sp); } while (0);  // scheduling hint: ranks this AddPrim call ahead of register pressure from sp/i
                    }
                }
            }
            sp += 2;
        }
    }
    else
    {
        sp += 4;
    }
    AddPrim(pOt, &St.Dmode[23][G.Cbuf_id]);
    i = 2;
    while (i)
    {
        i--;
        setXY0(sp, i * 240 + 10, i * 5 + 16);
        AddPrim(pOt, sp);
        sp += 2;
    }
    i = Map_info[pSt->Map_no].Room_num;
    do
    {
        i--;
        setXY0(sp, pMap_data[i].C_pos_x + pSt->Map_offset_x, pMap_data[i].C_pos_y + pSt->Map_offset_y);
        // page 2 room 14 picks its own u/v and CLUT. with the player in room 14 and Map_c_flg[1] bits 8 and 9
        // both clear, neither is set here, so col keeps the previous pass's value
        if (pSt->Map_no == 2 && i == 14)
        {
            if (G.SaveData.Room_no == 14)
            {
                if (Flg_ck(&G.SaveData.Map_c_flg[1], 8))
                {
                    if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC))
                    {
                        col = 0x1FA;
                        setUV0(sp, pMap_data[14].U, 0x50);
                    }
                    else
                    {
                        col = 0x1FE;
                        setUV0(sp, pMap_data[14].U, 0x98);
                    }
                }
                if (Flg_ck(&G.SaveData.Map_c_flg[1], 9))
                {
                    if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xB))
                    {
                        col = 0x1FA;
                        setUV0(sp, pMap_data[i].U, 0x98);
                    }
                    else
                    {
                        col = 0x1FE;
                        setUV0(sp, pMap_data[i].U, 0x50);
                    }
                }
            }
            else
            {
                if (!Flg_ck(G.SaveData.Map_flg, 0x2C) && !Flg_ck(&G.SaveData.Map_i_flg, Map_info[pSt->Map_no].Map))
                {
                    goto next;
                }
                if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xB))
                {
                    setUV0(sp, pMap_data[14].U, 0x98);
                    if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC))
                    {
                        col = 0x1F5;
                    }
                    else
                    {
                        col = 0x1FD;
                    }
                }
                else
                {
                    setUV0(sp, pMap_data[14].U, 0x50);
                    if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC))
                    {
                        col = 0x1FD;
                    }
                    else
                    {
                        col = 0x1F2;
                    }
                }
            }
            goto put;
        }
        if (Flg_ck(&G.SaveData.Map_c_flg[1], pMap_data[i].Change_flag))
        {
            col = 0x1FA;
        }
        else
        {
            col = 0x1F5;
        }
        if (pSt->Map_no == now_map)
        {
            if (i == now_room)
            {
                col++;
            }
        }
        if (Flg_ck(&G.SaveData.Map_i_flg, Map_info[pSt->Map_no].Map))
        {
            if (Flg_ck(G.SaveData.Map_flg, pMap_data[i].Map_flg) == 0)
            {
                register ULONG tmp;  // player-specific room flag word (bit 0: hide in scenario A, bit 1: hide in scenario B)

                if (G.Player.Id & 1)
                {
                    tmp = pMap_data[i].Pl1_flg;
                }
                else
                {
                    tmp = pMap_data[i].Pl0_flg;
                }
                if (tmp & 1 && !(G.Status_flg & STAT_SCENARIO_B))
                {
                    goto next;
                }
                if (tmp & 2 && G.Status_flg & STAT_SCENARIO_B)
                {
                    goto next;
                }
                if (Flg_ck(&G.SaveData.Map_c_flg[1], pMap_data[i].Change_flag))
                {
                    col = 0x1F7;
                }
                else
                {
                    col = 0x1F2;
                }
            }
        }
        else if (Flg_ck(G.SaveData.Map_flg, pMap_data[i].Map_flg) == 0)
        {
            goto next;
        }
put:
        sp->clut = GetClut(0x100, col);
        do { do { AddPrim(pOt, sp); } while (0); } while (0);  // scheduling hint: two nested no-op wrappers, same device as above
next:
        sp += 2;
    } while (i);
    AddPrim(pOt, &St.Dmode[22][G.Cbuf_id]);
    if (!(G.Status_flg & STAT_SPECIAL_RUN))
    {
        St_disp_map_floor();
    }
}

ULONG Check_map_no(register ULONG stage, register ULONG room)
{
    ULONG floor_no = G.Player.nFloor; // used by stages 0, 3 and 5

    switch (stage)
    {
    case 0:
        if ((room == 0x11) || (room == 0x17) || ((room == 0x12) && (floor_no == 3)))
        {
            return 4;
        }
        if (room < 4)
        {
            return 0;
        }
        if (room < 8)
        {
            return 1;
        }
        if (room < 0x16)
        {
            return 3;
        }
        if (room == 0x16)
        {
            if (floor_no == 4)
            {
                return 3;
            }
            return 2;
        }
        return 0;
    case 1:
        if (room == 0x1B)
        {
            return 3;
        }
        if (room >= 0x11)
        {
            return 5;
        }
        return 2;
    case 2:
        if ((room < 2) || (room == 8))
        {
            return 5;
        }
        return 6;
    case 3:
        if ((room == 0) && (floor_no > 3))
        {
            return 7;
        }
        if ((room == 1) && (floor_no > 3))
        {
            return 7;
        }
        if ((room == 3) && (floor_no > 3))
        {
            return 7;
        }
        if ((room == 0xB) || (room == 2) || (room == 9))
        {
            return 7;
        }
        return 8;
    case 4:
        if (room < 3)
        {
            return 9;
        }
        if (room == 8)
        {
            return 9;
        }
        if (((G.Status_flg & STAT_SCENARIO_B) != 0) && (room == 3))
        {
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_98) != 0)
            {
                return 10;
            }
            return 0xB;
        }
        if (room == 5)
        {
            if ((G.Status_flg & STAT_SCENARIO_B) != 0)
            {
                if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_190) != 0)
                {
                    return 0xD;
                }
            }
            else
            {
                if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_190) != 0)
                {
                    return 0x10;
                }
            }
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_99) != 0)
            {
                return 0xC;
            }
        }
        if (room > 5)
        {
            if (room == 9)
            {
                return 0xC;
            }
            return 0xB;
        }
        return 10;
    case 5:
        if (room == 1)
        {
            if (G.SaveData.Room_no_old == 0x602)
            {
                return 0xD;
            }
            return 0x10;
        }
        if ((room == 3) && (floor_no < 3))
        {
            return 0xE;
        }
        if ((room == 0xE) && (bk_cut == 1))
        {
            return 0x11;
        }
        if (room > 4)
        {
            if (room == 5)
            {
                return 0xF;
            }
            if (room < 0x12)
            {
                return 0x10;
            }
            return 0x11;
        }
        return 0xD;
    case 6:
        if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_137) != 0)
        {
            return 0x13;
        }
        return 0x12;
    default:
        return 0;
    }
}

ULONG Check_room_no(register ULONG map_no, register ULONG room)
{
    switch (map_no)
    {
    case 0:
        if (room > 0x17)
        {
            return room - 0x14;
        }
        return room;
    case 2:
        if (room == 0x16)
        {
            return 0x11;
        }
        return room;
    case 3:
        if (room == 0x1B)
        {
            return 0xE;
        }
        if (room > 0x11)
        {
            room--;
        }
        return room - 8;
    case 4:
        if (room == 0x17)
        {
            room = 0x10;
        }
        return room - 0x10;
    case 5:
        if (room == 8)
        {
            goto ret_two;
        }
        if (room > 0x18)
        {
            return room - 0x10;
        }
        if (room < 0x11)
        {
            return room;
        }
        return room - 0xE;
    case 6:
        if (room > 8)
        {
            return room - 3;
        }
        return room - 2;
    case 7:
        if (room == 9)
        {
            return 4;
        }
        if (room == 0xB)
        {
            return 5;
        }
        return room;
    case 8:
        if (room >= 2)
        {
            goto case8_ranges;
        }
    case 0xD:
    case 0x12:
    ret_room:
        return room;
    case8_ranges:
        if (room < 6)
        {
            return room - 1;
        }
        if (room < 9)
        {
            return room - 2;
        }
        if (room < 0xB)
        {
            return room - 3;
        }
        if (room > 0x10)
        {
            goto ret_room;
        }
    case 1:
        return room - 4;
    case 9:
        if (room == 8)
        {
            return 3;
        }
        return room;
    case 10:
        return room - 3;
    case 0xB:
        if (room != 3)
        {
            return room - 5;
        }
        return 0;
    case 0xC:
        return room != 9;
    case 0x10:
        if (room == 5)
        {
            return 0xC;
        }
        if (room == 1)
        {
            return 0xB;
        }
        if (room != 0x11)
        {
            return room - 6;
        }
    ret_two:
        return 2;
    case 0x11:
        if (room == 0xE)
        {
            return 6;
        }
        return room - 0x12;
    case 0x13:
        return room != 3;
    default:
        return 0;
    }
}

VOID St_menu1_map(VOID)
{
    auto RECT rect;  // VRAM rectangle the map image is uploaded to
    register STATUS* pSt = &St;  // local alias for global St (status-screen state)
    register GLOBAL* pG = &G;  // local alias for global G
    register ULONG old_map_no;  // map page before this frame's input, to detect a floor change
    register ULONG file_no;  // MAPS_PIX file index of the map page (Map_info File_no)

    switch (pSt->Sub_rtn1)
    {
    case 0:
        old_map_no = pSt->Map_no;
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
        if (((INT)G.System_flg < 0) && (1 < pSt->Map_no))
        {
            if (((pG->Padd1 & PAD_UP) != 0) && (1 < map_up_floor[pSt->Map_no]) && (Flg_ck(&G.SaveData.Map_o_flg, map_up_floor[pSt->Map_no]) != 0))
            {
                pSt->Map_no = map_up_floor[pSt->Map_no];
            }
            if (((pG->Padd1 & PAD_DOWN) != 0) && (1 < map_down_floor[pSt->Map_no]) && (Flg_ck(&G.SaveData.Map_o_flg, map_down_floor[pSt->Map_no]) != 0))
            {
                pSt->Map_no = map_down_floor[pSt->Map_no];
            }
            if (old_map_no != pSt->Map_no)
            {
                pSt->Sub_rtn1 = 1;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                return;
            }
        }
        if ((ST_EXIT_TRG != 0) || ((pG->Key_trg & (KEY_CANCEL | KEY_STATUS)) != 0))
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            pSt->Sub_rtn0 = 0;
        }
        break;
    case 1:
        file_no = Map_info[pSt->Map_no].File_no;
        Cd.Fno = MAPS_PIX;
        Cd.Fsector = CD_LBA(floc[MAPS_PIX]);
        Cd.Fsize = maps_floc[file_no].size;
        Cd.Fsum = maps_floc[file_no].sum;
        Cd.Fsector += CD_LBA(maps_floc[file_no]);
        Cd_read(MAPS_PIX, (ULONG*)ST_LOAD_BUF, 2, (UCHAR*)"MAP FILE");
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        LoadImage(&rect, (ULONG*)ST_LOAD_BUF);
        DrawSync(0);
        St_init_disp_map();
        pSt->blink_sw0 = 0;
        pSt->blink_timer0 = 2;
        pSt->Sub_rtn1 = 0;
        break;
    }
}

VOID St_init03(VOID)
{
    register ULONG file_no;  // MAPS_PIX file index of the map page (Map_info File_no)
    auto RECT rect;  // VRAM rectangle the map image is uploaded to

    St.Main_rtn = 1;
    St.Sub_rtn0 = 2;
    St.Map_no = (UCHAR)Check_map_no((INT)G.SaveData.Stage_no, (INT)G.SaveData.Room_no);
    file_no = Map_info[St.Map_no].File_no;
    Cd.Fno = MAPS_PIX;
    Cd.Fsector = CD_LBA(floc[MAPS_PIX]);
    Cd.Fsize = maps_floc[file_no].size;
    Cd.Fsum = maps_floc[file_no].sum;
    Cd.Fsector += CD_LBA(maps_floc[file_no]);
    Cd_read(MAPS_PIX, (ULONG*)ST_LOAD_BUF, 2, (UCHAR*)"MAP FILE");
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    LoadImage(&rect, (ULONG*)ST_LOAD_BUF);
    DrawSync(0);
    St.Map_offset_x = 0;
    St.Map_offset_y = 0;
    St_init_disp_map();
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x1800, FADE_MASK_RGB, 1);
    do
    {
        Task_sleep(1);
        St_disp_map();
        St_disp_wall();
    } while (Fade_status(0) == 0);
    Snd_se_stad(SOUND_CORE_MAP, NULL);
}

VOID St_main03(VOID)
{
    static CODE_PTR Status_direct_map_proc_tbl[3] =
    {
        St_fade_out_set,  // 0 //
        St_fade_out_wait, // 1 //
        St_menu1_map      // 2 //
    };

    ((CODE_PTR)((Status_direct_map_proc_tbl)[St.Sub_rtn0]))();
    if (St.Sub_rtn1 == 0)
    {
        St_disp_map();
    }
    St_disp_wall();
}

// room number per value of St.dm00, used by St_disp_map_rooms
UCHAR St_room_tbl[5] =
{
    0x16, // 0 //
    0x0A, // 1 //
    0x1A, // 2 //
    0x07, // 3 //
    0x08  // 4 //
};

VOID St_disp_map_rooms(VOID)
{
    register SPRT* sp;  // sprite cursor into the map sprite pool
    register ULONG* pOt;  // ordering-table slot the map sprites are added to
    register STATUS* pSt;  // local alias for global St (status-screen state)
    register MAP_DATA* pMap_data;  // room table of the displayed map page
    ULONG now_room;  // index within the map page of the room chosen by St.dm00 (blinks)
    register ULONG col;  // CLUT row (VRAM y) used to colour the room sprite
    register ULONG i;  // map sprite index, counted down

    sp = ST_SPRT_B;
    pOt = G.Ot0[G.Cbuf_id] + 5;
    do {} while (0);  // scheduling barrier: keeps the blink-test load from being issued ahead of pOt
    pSt = &St;         // CSE folds each access to its own absolute address
    if (pSt->blink_sw0)
    {
        if (pSt->blink_timer0 < 10)
        {
            Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x2B, SE_2D), NULL);
            pSt->blink_sw0 = 0;
        }
        pSt->blink_timer0 -= 2;
    }
    else
    {
        if (pSt->blink_timer0 >= 0x51)
        {
            pSt->blink_sw0 = 1;
        }
        pSt->blink_timer0 += 2;
    }

    if (G.Cbuf_id)
    {
        sp++;
    }
    sp += 6;

    pSt = &St;  // reasserts pSt for CSE folding, as above
    now_room = Check_room_no(pSt->Map_no, St_room_tbl[pSt->dm00]);
    pMap_data = Map_info[pSt->Map_no].pMap_data;

    i = 2;
    while (i)
    {
        i--;
        setXY0(sp, i * 240 + 10, i * 5 + 16);
        AddPrim(pOt, sp);
        sp += 2;
    }

    pSt = &St;  // reasserts pSt for CSE folding, as above
    i = Map_info[pSt->Map_no].Room_num;
    do
    {
        i--;
        setXY0(sp, pMap_data[i].C_pos_x + St.Map_offset_x, pMap_data[i].C_pos_y + St.Map_offset_y);
        // special case for page 2 room 14, as in St_disp_map (col likewise keeps the previous pass's value),
        // except that with the player elsewhere only Map_flg bit 0x2C makes it visible here (Map_i_flg is not tested)
        if (St.Map_no == 2 && i == 14)
        {
            if (G.SaveData.Room_no == 14)
            {
                if (Flg_ck(&G.SaveData.Map_c_flg[1], 8))
                {
                    if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC))
                    {
                        col = 0x1FA;
                        setUV0(sp, pMap_data[14].U, 0x50);
                    }
                    else
                    {
                        col = 0x1FE;
                        setUV0(sp, pMap_data[14].U, 0x98);
                    }
                }
                if (Flg_ck(&G.SaveData.Map_c_flg[1], 9))
                {
                    if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xB))
                    {
                        col = 0x1FA;
                        setUV0(sp, pMap_data[i].U, 0x98);
                    }
                    else
                    {
                        col = 0x1FE;
                        setUV0(sp, pMap_data[i].U, 0x50);
                    }
                }
            }
            else
            {
                if (!Flg_ck(G.SaveData.Map_flg, 0x2C))
                {
                    goto next;
                }
                if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xB))
                {
                    setUV0(sp, pMap_data[14].U, 0x98);
                    if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC))
                    {
                        col = 0x1F5;
                    }
                    else
                    {
                        col = 0x1FD;
                    }
                }
                else
                {
                    setUV0(sp, pMap_data[14].U, 0x50);
                    if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC))
                    {
                        col = 0x1FD;
                    }
                    else
                    {
                        col = 0x1F2;
                    }
                }
            }
            goto put;
        }

        if (Flg_ck(&G.SaveData.Map_c_flg[1], pMap_data[i].Change_flag))
        {
            col = 0x1FA;
        }
        else
        {
            col = 0x1F5;
        }

        if (i == now_room)
        {
            if (St.blink_sw0)
            {
                if (Flg_ck(&G.SaveData.Map_c_flg[1], pMap_data[i].Change_flag))
                {
                    col = 0x1F7;
                }
                else
                {
                    col = 0x1F2;
                }
            }
            else
            {
                col++;
            }
            goto put;
        }

        if (Flg_ck(&G.SaveData.Map_i_flg, Map_info[St.Map_no].Map))
        {
            if (Flg_ck(G.SaveData.Map_flg, pMap_data[i].Map_flg) == 0)
            {
                register ULONG tmp;  // player-specific room flag word (bit 0: hide in scenario A, bit 1: hide in scenario B)

                if (G.Player.Id & 1)
                {
                    tmp = pMap_data[i].Pl1_flg;
                }
                else
                {
                    tmp = pMap_data[i].Pl0_flg;
                }
                if (tmp & 1 && !(G.Status_flg & STAT_SCENARIO_B))
                {
                    goto next;
                }
                if (tmp & 2 && G.Status_flg & STAT_SCENARIO_B)
                {
                    goto next;
                }
                if (Flg_ck(&G.SaveData.Map_c_flg[1], pMap_data[i].Change_flag))
                {
                    col = 0x1F7;
                }
                else
                {
                    col = 0x1F2;
                }
            }
        }
        else if (Flg_ck(G.SaveData.Map_flg, pMap_data[i].Map_flg) == 0)
        {
            goto next;
        }
put:
        sp->clut = GetClut(0x100, col);
        AddPrim(pOt, sp);
next:
        sp += 2;
    } while (i);
    AddPrim(pOt, (ULONG*)&St.Dmode[0x16][G.Cbuf_id]);
    if (!(G.Status_flg & STAT_SPECIAL_RUN))
    {
        St_disp_map_floor();
    }
}

// fade-out/cancel dispatch for the map-rooms sub-page
VOID (*Status_direct_map_proc_tbl2[3])(VOID) =
{
    St_fade_out_set,  // 0 //
    St_fade_out_wait, // 1 //
    St_map_cancel     // 2 //
};

VOID St_init_map_rooms(VOID)
{
    RECT Rect;  // VRAM rectangle the map image is uploaded to
    USHORT File_no;  // MAPS_PIX file index of the map page (Map_info File_no)
    ULONG Fade_st;  // Fade_status result, loop ends when the fade completes
    STATUS* pSt = &St;  // local alias for global St (status-screen state)

    pSt->Main_rtn = 1;
    St.Sub_rtn0 = 2;
    St.blink_sw0 = 1;
    St.Map_offset_x = 0;
    St.Map_offset_y = 0;
    St.blink_timer0 = 10;
    switch (St.dm00)
    {
    case 0:
        pSt->Map_no = 5;
        break;
    case 2:
        pSt->Map_no = 5;
        break;
    case 3:
        pSt->Map_no = 0x10;
        break;
    case 1:
    case 4:
        pSt->Map_no = 3;
        break;
    }
    File_no = Map_info[pSt->Map_no].File_no;
    Cd.Fno = MAPS_PIX;
    Cd.Fsector = CD_LBA(floc[MAPS_PIX]);
    Cd.Fsize = maps_floc[File_no].size;
    Cd.Fsum = maps_floc[File_no].sum;
    Cd.Fsector += CD_LBA(maps_floc[File_no]);
    Cd_read(MAPS_PIX, (ULONG*)ST_LOAD_BUF, 2, (UCHAR*)"MAP FILE");
    Rect.x = 0x1C0;
    Rect.y = 0x100;
    Rect.w = 0x40;
    Rect.h = 0x100;
    LoadImage(&Rect, (ULONG*)ST_LOAD_BUF);
    DrawSync(0);
    St_init_disp_map();
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x1800, FADE_MASK_RGB, 1);
    do
    {
        Task_sleep(1);
        St_disp_map_rooms();
        St_disp_wall();
        Fade_st = Fade_status(0);
    } while (Fade_st == 0);
    Snd_se_stad(SOUND_CORE_MAP, NULL);
}

VOID St_map_cancel(VOID)
{
#ifdef LOCALE_JA_JP
    if (((G.Padd1_trg & PAD_START) != 0) || ((G.Key_trg & (KEY_CANCEL | KEY_STATUS)) != 0))
#else
    if ((G.Key_trg & (KEY_CANCEL | KEY_STATUS)) != 0)
#endif
    {
        Snd_se_stad(SOUND_CORE_CANCEL, NULL);
        St.Sub_rtn0 = 0;
    }
}

VOID St_main_map_rooms(VOID)
{
    ((CODE_PTR)(((ULONG*)Status_direct_map_proc_tbl2)[St.Sub_rtn0]))();
    St_disp_map_rooms();
    St_disp_wall();
}
