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

#include "TYPES.H"
#include <LIBGTE.H>
#include "PC_EVENT.H"
#include "MAIN.H"
#include "MEM_CARD.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "PAD.H"
#include "PC_SYS.H"
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
#include "ROOM.H"
#endif
#include "SCE1.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_COMMON.H"
#include "FLAG\FLAG_KEY.H"
#include "FLAG\FLAG_MESSAGE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "ITEM\ITEM.H"
#include "MSG\MESS_TBL.H"
#include "MSG\MSG_PC.H"
#include "INPUT\PAD_DEF.H"

VOID Computer200(VOID)
{
    register COM_WORK* pCom;
    ULONG Flg_ret;                // flag or keyboard test result
    LONG Item;                    // inventory slot of ITEM_53, negative when not held
    UINT Rtn_bak;                 // G.Up_eve_rtn at entry
    LONG Cut_old;                 // cut to restore after the ID card check cuts
    INT i;
    static CHAR Id_card_work;     // stored in E1_INIT, never read
    static CHAR Wait;             // not used
    static UCHAR* pM1;            // upper room message line, drawn only in the JA/IT/DE/FR/ES builds; NULL for none
    static UCHAR* pM2;            // lower room message line, same
    static ULONG Kend = 0;        // 1 when the player ends the current page
    static ULONG Mend = 0;        // set by Cprint when the page is fully printed
    static UCHAR Key_type = 0;    // page end key: 0 KEY_CONFIRM, 1 any face or shoulder button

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
                if (KeyTrgPad1(PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE))
                {
                    Kend = 1;
                }
                if (KeyTrgPad1(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1))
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
            pM2 = ComputerMessage(MES_A00);
            // the trailing \0 bytes pad each string to a multiple of 4 bytes
            Cprint(1, (UCHAR*)"DOOR LOCK SERVICE]------------------------------\0\0\0", &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = E1_A3;
            }
            break;

        case E1_A3:
            Flg_ret = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_70);
            if (Flg_ret != 0)
            {
                pM1 = ComputerMessage(MES_A10);
                pM2 = ComputerMessage(MES_A11);
                Cprint(1, (UCHAR*)"Hall side doors:      |2RELEASED|0]", &Mend);
                if ((Mend & Kend) != 0)
                {
                    G.Up_eve_rtn = E1_EXIT;
                }
                break;
            }
            pM1 = ComputerMessage(MES_A20);
            pM2 = ComputerMessage(MES_A21);
            Cprint(1, (UCHAR*)"Hall side doors:      |2LOCKED|0]\0\0", &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = E1_A8;
            }
            break;

        case E1_A8:
            pM1 = ComputerMessage(MES_CARD00);
            pM2 = ComputerMessage(MES_CARD01);
            Cprint(1, (UCHAR*)"]The doors can be unlocked]by a |2CARD KEY|0.]\0", &Mend);
            if ((Mend & Kend) != 0)
            {
                if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_70) != 0)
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
                MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_USE_ITEM_ASK, STOP_MASK);
            }
            else
            {
                G.Up_eve_rtn = E1_EXIT;    // always overwritten below
            }
            G.Up_eve_rtn = E1_A10;
            break;

        case E1_A10:
            if (!MessageFlag(MESS_ON))
            {
                Item = Search_item_id(ITEM_53);
                if (Item >= 0)
                {
                    if (!MessageFlag(MESS_CANCEL))
                    {
                        Flg_on(G.SaveData.Common_flg, COMMON_FLG_70);
                        Item = Search_item_id(ITEM_53);
                        Inventory(Item).Id = ITEM_00;
                        Inventory(Item).Num = 0;
                        Inventory(Item).Size = 0;
                        Sort_item();
                        G.Up_eve_rtn = E1_A11;
                    }
                    else
                    {
                        Cprint(0, (UCHAR*)"]", &Mend);
                        Console_clr();
                        G.Up_eve_rtn = E1_EXIT;
                    }
                }
                else
                {
                    G.Up_eve_rtn = E1_EXIT;
                    Cprint(0, (UCHAR*)"]", &Mend);
                }
            }
            break;

        case E1_A11:
            pM2 = ComputerMessage(MES_CARD10);
            Cprint(1, (UCHAR*)"]Checking up ID CARD[025.[025.[025.[025.\0\0\0", &Mend);
            if (Mend != 0)
            {
                G.Up_eve_rtn = E1_A12;
            }
            break;

        case E1_A12:
            Cut_old = G.SaveData.Cut_no;
            if (!StatFlag(STAT_SCENARIO_B) || (Flg_ck(G.SaveData.Key_flg, DOOR_LOCK_17) == 0))
            {
                G.Next_cut_no = 9;
                Main.Bg_chg_flg = BG_CHG_NEW_CUT;
                i = 0;
                do
                {
                    Task_sleep(1);
                    i++;
                } while (i < 0x3C);
                SoundEffect(SE_BANK_ROOM, 0x12, SE_2D, NULL);
                i = 0;
                do
                {
                    Task_sleep(1);
                    i++;
                } while (i < 0x3C);
            }
            G.Next_cut_no = 2;
            Main.Bg_chg_flg = BG_CHG_NEW_CUT;
            i = 0;
            do
            {
                Task_sleep(1);
                i++;
            } while (i < 0x3C);
            SoundEffect(SE_BANK_ROOM, 0x12, SE_2D, NULL);
            i = 0;
            do
            {
                Task_sleep(1);
                i++;
            } while (i < 0x3C);
            if (StatFlag(STAT_SCENARIO_B))
            {
                G.Next_cut_no = 12;
                Main.Bg_chg_flg = BG_CHG_NEW_CUT;
                i = 0;
                do
                {
                    Task_sleep(1);
                    i++;
                } while (i < 0x3C);
                SoundEffect(SE_BANK_ROOM, 0x12, SE_2D, NULL);
                i = 0;
                do
                {
                    Task_sleep(1);
                    i++;
                } while (i < 0x3C);
            }
            Main.Bg_chg_flg = BG_CHG_NEW_CUT;
            G.Next_cut_no = (UCHAR)Cut_old;
            G.Up_eve_rtn = E1_A13;
            break;

        case E1_A13:
            pM2 = ComputerMessage(MES_CARD20);
            Cprint(1, (UCHAR*)"]OK!]Hall side doors lock released.", &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = E1_EXIT;
            }
            break;

        case E1_PRESS_KEY:
            pM2 = ComputerMessage(MES_PRESS);
            Cprint(1, (UCHAR*)"press any key]>", &Mend);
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
        Mess_print(34, 185, pM1, MOJI_PRI_TEXT);
    }
    if (pM2 != NULL)
    {
        Mess_print(34, 201, pM2, MOJI_PRI_TEXT);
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

VOID Computer613(VOID)
{
    register COM_WORK* pCom;
    ULONG Key_ret;                // nonzero once the user name entry has ended
    UINT Rtn_bak;                 // G.Up_eve_rtn at entry
    static CHAR Id_card_work;     // not used
    static CHAR Wait;             // not used
    static UCHAR M1;              // upper room message number, drawn only in the JA/IT/DE/FR/ES builds; 0 for none
    static UCHAR M2;              // lower room message number, same
    static ULONG Kend = 0;        // 1 when the player ends the current page
    static ULONG Mend = 0;        // set by Cprint when the page is fully printed
    static UCHAR Key_type = 0;    // page end key, never changed: 0 KEY_CONFIRM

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
                if (KeyTrgPad1(PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE))
                {
                    Kend = 1;
                }
                if (KeyTrgPad1(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1))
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
            if (StatFlag(STAT_GUEST_REG))
            {
                Computer_init((UINT)(G.Window_no >> 4), 0);
                Cprint(0, (UCHAR*)"Register your fingerprint.]", &Mend);
            }
            else
            {
                Computer_init((UINT)(G.Window_no >> 4), 1);
            }
            Mend = 0;
            Kend = 0;
            if (StatFlag(STAT_GUEST_REG))
            {
                G.Up_eve_rtn = E2_ENTRY_END;
                break;
            }
            G.Up_eve_rtn = E2_SET_UP;
            // fall through

        case E2_SET_UP:
            // the trailing \0 bytes pad each string to a multiple of 4 bytes
            Cprint(1, (UCHAR*)"UMBRELLA \"RODEM\" SYSTEM]                      Ver 5.0]\0", &Mend);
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
            Cprint(1, (UCHAR*)"Culture Experiment Room Staff Registry.]]\0\0", &Mend);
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
            Cprint(1, (UCHAR*)"Accessing[020.[020.[020.[020.[020.]]\0\0\0", &Mend);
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
            Cprint(1, (UCHAR*)"Enter your user name.]>", &Mend);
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
                if (strcmp((CHAR*)pCom->In_buf, "GUEST\0\0") == 0)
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
            Cprint(1, (UCHAR*)"|1This name is not in the]researcher data base.|0]\0", &Mend);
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
            Cprint(1, (UCHAR*)"Register your fingerprint.\0", &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Status_flg |= STAT_GUEST_REG;
                Flg_on(G.SaveData.Common_flg, COMMON_FLG_91);
                G.Up_eve_rtn = E2_EXIT2;
            }
            break;

        case E2_ENTRY_END:
#if defined(LOCALE_JA_JP)
            M2 = 8;
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
            M2 = 13;
#endif
            Cprint(1, (UCHAR*)"Please wait[025.[025.[025.[025.[025.]\0\0", &Mend);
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
            Cprint(1, (UCHAR*)"Registration complete.]]\0\0\0", &Mend);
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
            Cprint(1, (UCHAR*)"Guest registration is valid]for 24 hours.]\0", &Mend);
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
        Mess_print(34, 185, G.pRoom->pMessage + *(USHORT*)(G.pRoom->pMessage + (M1 << 1)), MOJI_PRI_TEXT);
    }
    if (M2 != 0)
    {
        Mess_print(34, 201, G.pRoom->pMessage + *(USHORT*)(G.pRoom->pMessage + (M2 << 1)), MOJI_PRI_TEXT);
    }
#elif defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
    // the Italian, German, French and Spanish lines come from the room's second message table
    if (M1 != 0)
    {
        Mess_print(34, 185, G.pRoom->pMessage_sub + *(USHORT*)(G.pRoom->pMessage_sub + (M1 << 1)), MOJI_PRI_TEXT);
    }
    if (M2 != 0)
    {
        Mess_print(34, 201, G.pRoom->pMessage_sub + *(USHORT*)(G.pRoom->pMessage_sub + (M2 << 1)), MOJI_PRI_TEXT);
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
    COM_WORK* pCom;
    ULONG i;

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
    Main.Bg_chg_flg = BG_CHG_NEW_CUT;
    Task_sleep(1);

    if (Open_flg != 0)
    {
        SoundEffect(SE_BANK_ROOM, 0x06, SE_2D, NULL);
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
    COM_WORK* pCom;

    pCom = pCom_work;
    if (Close_flg != 0)
    {
        SoundEffect(SE_BANK_ROOM, 0x07, SE_2D, NULL);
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
    Main.Bg_chg_flg = BG_CHG_NEW_CUT;
    Main.Vloop = 2;
    Task_signal(TASK_MAIN);
    Task_exit();
}
