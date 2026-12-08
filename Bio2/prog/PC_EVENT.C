/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PC_EVENT.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "PC_EVENT.H"
#include "MAIN.H"
#include "MEM_CARD.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "PC_SYS.H"
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
#include "ROOM.H"      // ROOM_WORK message table
#endif
#include "SCE1.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\MSG_R200.H"
#include "DEF\MSG_PC.H"
#include "DEF\PAD_DEF.H"

VOID Computer200(VOID)
{
    register COM_WORK* pCom;     // local alias for the computer work area pCom_work
    ULONG Flg_ret;               // result of the Common_flg / keyboard test in the current state
    LONG Item;                   // item slot index returned by Search_item_id (negative when not held)
    UINT Rtn_bak;                // G.Up_eve_rtn at entry, compared at the end to detect a state change
    LONG Cut_old;                // cut number to restore after the ID card check cuts
    INT i;    // loop counter
    static CHAR Id_card_work;    // ID card item slot, stored in the init state but never read
    static CHAR Wait;            // never read or written
    static UCHAR* pM1;           // pc_mes_data pointer or NULL; the upper line, drawn only by the Japanese, Italian, German, French and Spanish builds
    static UCHAR* pM2;           // pc_mes_data pointer or NULL; the lower line, drawn only by the Japanese, Italian, German, French and Spanish builds
    static ULONG Kend = 0;      // key-end flag, set to 1 when the player ends the current text page with a button or key press
    static ULONG Mend = 0;      // message-end flag, filled in by Cprint through its out parameter when the text page has been drawn completely
    static UCHAR Key_type = 0;  // how a page is ended: 0 KEY_CONFIRM, 1 any face or shoulder button (hides PAD's Key_type table here)

    pCom = pCom_work;
    if (Wframe_in_out() == 0)
    {
        switch (Key_type)
        {
        case 0:
            if ((Mend != 0) && ((G.Key & KEY_CONFIRM) != 0))
            {
                Kend = 1;
            }
            break;

        case 1:
            if (Mend != 0)
            {
                if ((G.Padd1_trg & (PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE)) != 0)
                {
                    Kend = 1;
                }
                if ((G.Padd1_trg & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) != 0)
                {
                    Kend = 1;
                }
            }
            break;
        }

        if (Kend != 0)
        {
            pM2 = NULL;
            pM1 = NULL;
        }

        Rtn_bak = G.Up_eve_rtn;

        switch (Rtn_bak)
        {
        case E1_INIT:
            pCom = pCom_work = (COM_WORK*)G.pFree_work;
            G.pFree_work = G.pFree_work + sizeof(COM_WORK);
            Computer_init((UINT)(G.Window_no >> 4), 1);
            Item = Search_item_id(ITEM_53);
            Id_card_work = (CHAR)Item;
            if ((SCHAR)Item < 0)
            {
                Item = Search_item_id(ITEM_53);
                Id_card_work = (CHAR)Item;
            }
            Mend = 0;
            Kend = 0;
            G.Up_eve_rtn = E1_A1;
            // fall through

        case E1_A1:
            pM2 = pc_mes_data + pc_mes_ofs[MES_A00];
            Cprint(1, (UCHAR*)R200_msg_title, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = E1_A3;
            }
            break;

        case E1_A3:
            Flg_ret = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_CARD_USED);
            if (Flg_ret != 0)
            {
                pM1 = pc_mes_data + pc_mes_ofs[MES_A10];
                pM2 = pc_mes_data + pc_mes_ofs[MES_A11];
                Cprint(1, (UCHAR*)R200_msg_status_released, &Mend);
                if ((Mend & Kend) != 0)
                {
                    G.Up_eve_rtn = E1_EXIT;
                }
                break;
            }
            pM1 = pc_mes_data + pc_mes_ofs[MES_A20];
            pM2 = pc_mes_data + pc_mes_ofs[MES_A21];
            Cprint(1, (UCHAR*)R200_msg_status_locked, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = E1_A8;
            }
            break;

        case E1_A8:
            pM1 = pc_mes_data + pc_mes_ofs[MES_CARD00];
            pM2 = pc_mes_data + pc_mes_ofs[MES_CARD01];
            Cprint(1, (UCHAR*)R200_msg_card_key_hint, &Mend);
            if ((Mend & Kend) != 0)
            {
                if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_CARD_USED) != 0)
                {
                    G.Up_eve_rtn = E1_EXIT;
                }
                else
                {
                    G.Up_eve_rtn = E1_A9;
                }
            }
            break;

        case E1_A9:
            Item = Search_item_id(ITEM_53);
            if (Item >= 0)
            {
                Moji.Mess_item = ITEM_53;
                Mess_set(0, MESS_PRESET_TBL, 7, STOP_MASK);
            }
            else
            {
                G.Up_eve_rtn = E1_EXIT;  // overwritten by E1_A10 just below when the card is missing
            }
            G.Up_eve_rtn = E1_A10;
            break;

        case E1_A10:
            if ((Moji.Mess_flg & MESS_ON) == 0)
            {
                Item = Search_item_id(ITEM_53);
                if (Item >= 0)
                {
                    if ((Moji.Mess_flg & MESS_FLG_SEL_NO) == 0)
                    {
                        Flg_on(G.SaveData.Common_flg, COMMON_FLG_CARD_USED);
                        Item = Search_item_id(ITEM_53);
                        G.SaveData.Item_work[Item].Id = ITEM_00;
                        G.SaveData.Item_work[Item].Num = 0;
                        G.SaveData.Item_work[Item].Size = 0;
                        Sort_item();
                        G.Up_eve_rtn = E1_A11;
                    }
                    else
                    {
                        Cprint(0, R200_msg_new_line, &Mend);
                        Console_clr();
                        G.Up_eve_rtn = E1_EXIT;
                    }
                }
                else
                {
                    G.Up_eve_rtn = E1_EXIT;
                    Cprint(0, R200_msg_new_line, &Mend);
                }
            }
            break;

        case E1_A11:
            pM2 = pc_mes_data + pc_mes_ofs[MES_CARD10];
            Cprint(1, (UCHAR*)R200_msg_checking_card, &Mend);
            if (Mend != 0)
            {
                G.Up_eve_rtn = E1_A12;
            }
            break;

        case E1_A12:
            Cut_old = G.SaveData.Cut_no;
            if (((G.Status_flg & STAT_SCENARIO_B) == 0) || (Flg_ck(G.SaveData.Key_flg, LOCK_FLG_17) == 0))
            {
                G.Next_cut_no = 9;
                Main.Bg_chg_flg = 1;
                i = 0;
                do
                {
                    Task_sleep(1);
                    i++;
                } while (i < 0x3C);
                Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x12, SE_2D), NULL);
                i = 0;
                do
                {
                    Task_sleep(1);
                    i++;
                } while (i < 0x3C);
            }
            G.Next_cut_no = 2;
            Main.Bg_chg_flg = 1;
            i = 0;
            do
            {
                Task_sleep(1);
                i++;
            } while (i < 0x3C);
            Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x12, SE_2D), NULL);
            i = 0;
            do
            {
                Task_sleep(1);
                i++;
            } while (i < 0x3C);
            if ((G.Status_flg & STAT_SCENARIO_B) != 0)
            {
                G.Next_cut_no = 12;
                Main.Bg_chg_flg = 1;
                i = 0;
                do
                {
                    Task_sleep(1);
                    i++;
                } while (i < 0x3C);
                Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x12, SE_2D), NULL);
                i = 0;
                do
                {
                    Task_sleep(1);
                    i++;
                } while (i < 0x3C);
            }
            Main.Bg_chg_flg = 1;
            G.Next_cut_no = (UCHAR)Cut_old;
            G.Up_eve_rtn = E1_A13;
            break;

        case E1_A13:
            pM2 = pc_mes_data + pc_mes_ofs[MES_CARD20];
            Cprint(1, (UCHAR*)R200_msg_lock_released, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = E1_EXIT;
            }
            break;

        case E1_PRESS_KEY:
            pM2 = pc_mes_data + pc_mes_ofs[MES_PRESS];
            Cprint(1, (UCHAR*)R200_msg_press_any_key, &Mend);
            Key_type = 1;
            if ((Mend & Kend) != 0)
            {
                Console_clr();
                G.Up_eve_rtn = E1_EXIT;
                Key_type = 0;
            }
            break;

        case E1_PRESS_KEY2:
            Flg_ret = Keyboard_Input(0, 2);
            if (Flg_ret != 0)
            {
                Console_clr();
                G.Up_key_rtn = 2;
                G.Up_eve_rtn = E1_EXIT;
            }
            break;

        case E1_EXIT:
            Computer_exit(1);
            return;
        }

        if (pCom->Moji_code == 1)
        {
            pCom->Moji_code = 0;
            G.Up_eve_rtn = E1_EXIT;
        }
    }

#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
    if (pM1 != NULL)
    {
        Mess_print(0x22, 0xB9, pM1, MOJI_PRI(2));
    }
    if (pM2 != NULL)
    {
        Mess_print(0x22, 0xC9, pM2, MOJI_PRI(2));
    }
#endif
    if (((Kend & Mend) != 0) || (Rtn_bak != G.Up_eve_rtn))
    {
        Mend = 0;
        Kend = 0;
        pM2 = NULL;
        pM1 = NULL;
    }
    Console_trans(1);
    Sprite_Trans(0x16C);
}

#include "DEF\MSG_R613.H"

VOID Computer613(VOID)
{
    register COM_WORK* pCom;     // local alias for the computer work area pCom_work
    ULONG Key_ret;               // non-zero once Keyboard_Input has finished the user name entry
    UINT Rtn_bak;                // G.Up_eve_rtn at entry, compared at the end to detect a state change
    static CHAR Id_card_work;    // Computer613's own copy, never read or written
    static CHAR Wait;            // never read or written
    static UCHAR M1;             // room message number of the upper line, 0 for none; used only by the Japanese, Italian, German, French and Spanish builds
    static UCHAR M2;             // room message number of the lower line, 0 for none; used only by the Japanese, Italian, German, French and Spanish builds
    static ULONG Kend = 0;       // set when the player ends the current text page (separate from Computer200's)
    static ULONG Mend = 0;       // set by Cprint when the text page is fully drawn (separate from Computer200's)
    static UCHAR Key_type = 0;   // never written, so always 0

    pCom = pCom_work;
    if (Wframe_in_out() == 0)
    {
        switch (Key_type)
        {
        case 0:
            if ((Mend != 0) && ((G.Key & KEY_CONFIRM) != 0))
            {
                Kend = 1;
            }
            break;

        case 1:
            if (Mend != 0)
            {
                if ((G.Padd1_trg & (PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE)) != 0)
                {
                    Kend = 1;
                }
                if ((G.Padd1_trg & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) != 0)
                {
                    Kend = 1;
                }
            }
            break;
        }

        if (Kend != 0)
        {
            M2 = 0;
            M1 = 0;
        }

        Rtn_bak = G.Up_eve_rtn;
        switch (Rtn_bak)
        {
        case E2_INIT:
            pCom = pCom_work = (COM_WORK*)G.pFree_work;
            G.pFree_work = G.pFree_work + sizeof(COM_WORK);
            if ((G.Status_flg & STAT_GUEST_REG) != 0)
            {
                Computer_init((UINT)(G.Window_no >> 4), 0);
                Cprint(0, (UCHAR*)R613_msg_return_fingerprint, &Mend);
            }
            else
            {
                Computer_init((UINT)(G.Window_no >> 4), 1);
            }
            Mend = 0;
            Kend = 0;
            if ((G.Status_flg & STAT_GUEST_REG) != 0)
            {
                G.Up_eve_rtn = E2_ENTRY_END;
                break;
            }
            G.Up_eve_rtn = E2_SET_UP;
            // fall through

        case E2_SET_UP:
            Cprint(1, (UCHAR*)R613_msg_title, &Mend);
            if (Mend != 0)
            {
                G.Up_eve_rtn = E2_SET_UP2;
            }
            break;

        case E2_SET_UP2:
#if defined(LOCALE_JA_JP)
            M2 = 12;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            M1 = 2;
            M2 = 3;
#endif
            Cprint(1, (UCHAR*)R613_msg_staff_registry, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = E2_SET_UP3;
            }
            break;

        case E2_SET_UP3:
#if defined(LOCALE_JA_JP)
            M2 = 2;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            M1 = 2;
            M2 = 3;
#endif
            Cprint(1, (UCHAR*)R613_msg_accessing, &Mend);
            if (Mend != 0)
            {
                G.Up_eve_rtn = E2_INPUT1;
            }
            break;

        case E2_INPUT1:
#if defined(LOCALE_JA_JP)
            M2 = 3;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            M1 = 4;
            M2 = 5;
#endif
            Cprint(1, (UCHAR*)R613_msg_enter_name, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = E2_INPUT2;
                G.Up_key_rtn = 1;
            }
            break;

        case E2_INPUT2:
            Key_ret = Keyboard_Input(8, 0);
            if (Key_ret != 0)
            {
                G.Up_key_rtn = 2;
                if (strcmp((CHAR*)pCom->In_buf, R613_guest_name) == 0)
                {
                    G.Up_eve_rtn = E2_GUEST;
                    Console_clr();
                }
                else
                {
                    G.Up_eve_rtn = E2_NO_GUEST;
                }
            }
            break;

        case E2_NO_GUEST:
#if defined(LOCALE_JA_JP)
            M2 = 4;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            M1 = 6;
            M2 = 7;
#endif
            Cprint(1, (UCHAR*)R613_msg_not_registered, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = E2_INPUT1;
            }
            break;

        case E2_GUEST:
#if defined(LOCALE_JA_JP)
            M2 = 6;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            M1 = 10;
            M2 = 11;
#endif
            Cprint(1, (UCHAR*)R613_msg_guest_fingerprint, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Status_flg |= STAT_GUEST_REG;
                Flg_on(G.SaveData.Common_flg, COMMON_FLG_GUEST_REG);
                G.Up_eve_rtn = E2_EXIT2;
            }
            break;

        case E2_ENTRY_END:
#if defined(LOCALE_JA_JP)
            M2 = 8;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            M2 = 13;
#endif
            Cprint(1, (UCHAR*)R613_msg_please_wait, &Mend);
            if (Mend != 0)
            {
                G.Up_eve_rtn = E2_ENTRY_END2;
            }
            break;

        case E2_ENTRY_END2:
#if defined(LOCALE_JA_JP)
            M2 = 9;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            M1 = 14;
            M2 = 15;
#endif
            Cprint(1, (UCHAR*)R613_msg_reg_complete, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = E2_ENTRY_END3;
            }
            break;

        case E2_ENTRY_END3:
#if defined(LOCALE_JA_JP)
            M1 = 10;
            M2 = 11;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            M1 = 16;
            M2 = 17;
#endif
            Cprint(1, (UCHAR*)R613_msg_valid_24h, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Status_flg &= ~STAT_GUEST_REG;
                Computer_exit(1);
                return;
            }
            break;

        case E2_EXIT:
            Computer_exit(1);
            return;

        case E2_EXIT2:
            Computer_exit(0);
            return;
        }

        if (pCom->Moji_code == 1)
        {
            pCom->Moji_code = 0;
            G.Up_eve_rtn = E2_EXIT;
        }
    }

#if defined(LOCALE_JA_JP)
    if (M1 != 0)
    {
        Mess_print(0x22, 0xB9, G.pRoom->pMessage + *(USHORT*)(G.pRoom->pMessage + (M1 << 1)), MOJI_PRI(2));
    }
    if (M2 != 0)
    {
        Mess_print(0x22, 0xC9, G.pRoom->pMessage + *(USHORT*)(G.pRoom->pMessage + (M2 << 1)), MOJI_PRI(2));
    }
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
    // the Italian, German, French and Spanish lines are in the room's second message table: the retail block of the
    // terminal room (19 messages in both languages, the line pairs 2/3, 4/5, 6/7, 10/11, 14/15 and
    // 16/17, message 13 as the lower line of the wait prompt) is stored there whole, and the
    // retail Italian, German, French and Spanish executables select the lines with the same numbers (the two
    // executables of each disc differ only in relocated addresses and in the movie, ring, caption
    // and Page_max constants, so the Computer613 message numbers are equal)
    if (M1 != 0)
    {
        Mess_print(0x22, 0xB9, G.pRoom->pMessage_sub + *(USHORT*)(G.pRoom->pMessage_sub + (M1 << 1)), MOJI_PRI(2));
    }
    if (M2 != 0)
    {
        Mess_print(0x22, 0xC9, G.pRoom->pMessage_sub + *(USHORT*)(G.pRoom->pMessage_sub + (M2 << 1)), MOJI_PRI(2));
    }
#endif
    if (((Kend & Mend) != 0) || (Rtn_bak != G.Up_eve_rtn))
    {
        Mend = 0;
        Kend = 0;
        M2 = 0;
        M1 = 0;
    }
    Console_trans(1);
    Sprite_Trans(0x16C);
}

VOID Computer_init(ULONG Cut_no, ULONG Open_flg)
{
    COM_WORK* pCom;   // local alias for the computer work area pCom_work
    ULONG i;    // loop counter

    pCom = pCom_work;
    Main.Vloop = 0;
    Console_clr();
    for (i = 0; i < 364; i++)
    {
        Set_sp_work(&pCom->Sp_work[i], &Init_work_tbl[i]);
    }

    pCom->Kcursor_disp = 64;
    pCom->Ky = 0;
    pCom->Kx = 0;
    pCom->Cursor_disp = 0;
    pCom->nMoji = 0;
    pCom->Kcursor_add = 4;
    pCom->Key_timer = 0;
    pCom->Cut_no_old = G.Next_cut_no;
    G.Next_cut_no = (UCHAR)Cut_no;
    Main.Bg_chg_flg = 1;
    Task_sleep(1);

    if (Open_flg != 0)
    {
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x06, SE_2D), NULL);
        G.Up_wnd_rtn = 0;
        while (Wframe_move(0xC, 10, 0xFC, 0x8B) != 0)
        {
            Sprite_Trans(0x16C);
            Task_sleep(1);
        }
    }
}

VOID Computer_exit(ULONG Close_flg)
{
    COM_WORK* pCom;   // local alias for the computer work area pCom_work

    pCom = pCom_work;
    if (Close_flg != 0)
    {
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x07, SE_2D), NULL);
        G.Up_wnd_rtn = 1;
        while (Wframe_move(0xC, 10, 0xFC, 0x8B) != 0)
        {
            Task_sleep(1);
        }
    }
    G.Up_event_no = 0;
    G.Up_eve_rtn = 0;
    G.pFree_work = G.pFree_work - sizeof(COM_WORK);
    G.Next_cut_no = pCom->Cut_no_old;
    Main.Bg_chg_flg = 1;
    Main.Vloop = 2;
    Task_signal(0);
    Task_exit();
}

