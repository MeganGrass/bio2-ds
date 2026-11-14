/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PC_EVENT.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "MAIN.H"
#include "CONFIG.H"
#include "PC_SYS.H"
#include "PC_EVENT.H"
#include "ESP_R.H"
#include "MEM_CARD.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "PAD.H"
#include "SCE1.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "DOOR.H"
#include "GAME.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"

// Computer200 message strings
const UCHAR s_DOOR_LOCK_SERVICE________________80010bcc[52] = "DOOR LOCK SERVICE]------------------------------\0\0\0";
const UCHAR s_Hall_side_doors___2RELEASED_0__80010c00[36] = "Hall side doors:      |2RELEASED|0]";
const UCHAR s_Hall_side_doors___2LOCKED_0__80010c24[36] = "Hall side doors:      |2LOCKED|0]\0\0";
const UCHAR s__The_doors_can_be_unlocked_by_a___80010c48[48] = "]The doors can be unlocked]by a |2CARD KEY|0.]\0"; // ends where s_Pc_event_msg_80010c78 begins

const UCHAR s_Pc_event_msg_80010c78[4] =
{
    93, // 0 //
    0,  // 1 //
    0,  // 2 //
    0   // 3 //
};

const UCHAR s__Checking_up_ID_CARD_025__025__0_80010c7c[44] = "]Checking up ID CARD[025.[025.[025.[025.\0\0\0";
const UCHAR s__OK__Hall_side_doors_lock_releas_80010ca8[36] = "]OK!]Hall side doors lock released.";
const UCHAR s_press_any_key___80010ccc[16] = "press any key]>";

// packed message continuation bytes shared by Computer200's messages, indexed via pc_mes_ofs
UCHAR pc_mes_data[160] =
{
    0x00, 0x00, 0x00, 0x00, 0x09, 0xE3, 0xA7, 0xD1, 0xEE, 0x0C, 0xAE, 0xB1, 0x3B, 0xE5, 0xB3, 0x0A,
    0xFE, 0x00, 0x00, 0x09, 0xC4, 0x3B, 0xCF, 0x6F, 0xE3, 0xA7, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD1, 0xEE, 0x0C, 0xAE, 0xEF, 0x5E, 0xF0, 0x45,
    0x0A, 0xFE, 0x00, 0x00, 0x09, 0xC4, 0x3B, 0xCF, 0x6F, 0xE3, 0xA7, 0xFE, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD1, 0xEE, 0x0C, 0xAE, 0xEF, 0x5B,
    0x0A, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x09, 0xAC, 0x3B, 0xE3, 0xAD, 0x3B, 0x92, 0xE3, 0xA7, 0x6F,
    0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD1, 0xEE, 0x0C, 0xAE, 0x83, 0xEF, 0x5E, 0xF0, 0x45, 0x92,
    0x5D, 0x75, 0x63, 0x0A, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x09, 0xAC, 0x3B, 0xE3, 0xB7, 0xEE, 0x07,
    0xEE, 0x0C, 0xAE, 0xEF, 0x5B, 0x3C, 0x3C, 0x3C, 0x0A, 0xFE, 0x00, 0x00, 0x00, 0x09, 0xD1, 0xEE,
    0x0C, 0xAE, 0x85, 0xEF, 0x5E, 0xF0, 0x45, 0x61, 0x80, 0x75, 0x62, 0x66, 0x0A, 0xFE, 0x00, 0x00
};

// byte offsets into pc_mes_data for each Computer200 message's continuation text
USHORT pc_mes_ofs[10] =
{
    0x0000, // 0 //
    0x0012, // 1 //
    0x001C, // 2 //
    0x0033, // 3 //
    0x003D, // 4 //
    0x0053, // 5 //
    0x0062, // 6 //
    0x0076, // 7 //
    0x008B, // 8 //
    0x0000  // 9 //
};

VOID Computer200(VOID)
{
    register COM_WORK* pCom;
    ULONG Flg_ret;
    LONG Item;
    UINT Rtn_bak;
    LONG Cut_old;
    INT i;
    static CHAR Id_card_work;
    static CHAR Wait;
    static UCHAR* pM1;
    static UCHAR* pM2;
    static ULONG Kend = 0;      // key-end flag, set to 1 when the player ends the current text page with a button or key press
    static ULONG Mend = 0;      // message-end flag, filled in by Cprint through its out parameter when the text page has been drawn completely
    static UCHAR Key_mode = 0;  // 0: keyboard input, 1: wait for any pad button (PAD.H owns Key_type[][16])

    pCom = pCom_work;
    if (Wframe_in_out() == 0)
    {
        switch (Key_mode)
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
            pM2 = (UCHAR*)0;
            pM1 = (UCHAR*)0;
        }

        Rtn_bak = G.Up_eve_rtn;

        switch (Rtn_bak)
        {
        case C200_INIT:
            pCom = pCom_work = (COM_WORK*)G.pFree_work;
            G.pFree_work = G.pFree_work + sizeof(COM_WORK);
            Computer_init((UINT)(G.Window_no >> 4), 1);
            Item = Search_item_id(0x35);
            Id_card_work = (CHAR)Item;
            if ((SCHAR)Item < 0)
            {
                Item = Search_item_id(0x35);
                Id_card_work = (CHAR)Item;
            }
            Mend = 0;
            Kend = 0;
            G.Up_eve_rtn = 1;
            // fall through

        case 1:
            pM2 = pc_mes_data + pc_mes_ofs[0];
            Cprint(1, (UCHAR*)s_DOOR_LOCK_SERVICE________________80010bcc, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = 2;
            }
            break;

        case 2:
            Flg_ret = Flg_ck(G.SaveData.Common_flg, 0x46);
            if (Flg_ret != 0)
            {
                pM1 = pc_mes_data + pc_mes_ofs[1];
                pM2 = pc_mes_data + pc_mes_ofs[2];
                Cprint(1, (UCHAR*)s_Hall_side_doors___2RELEASED_0__80010c00, &Mend);
                if ((Mend & Kend) != 0)
                {
                    G.Up_eve_rtn = 11;
                }
                break;
            }
            pM1 = pc_mes_data + pc_mes_ofs[3];
            pM2 = pc_mes_data + pc_mes_ofs[4];
            Cprint(1, (UCHAR*)s_Hall_side_doors___2LOCKED_0__80010c24, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = 3;
            }
            break;

        case 3:
            pM1 = pc_mes_data + pc_mes_ofs[5];
            pM2 = pc_mes_data + pc_mes_ofs[6];
            Cprint(1, (UCHAR*)s__The_doors_can_be_unlocked_by_a___80010c48, &Mend);
            if ((Mend & Kend) != 0)
            {
                if (Flg_ck(G.SaveData.Common_flg, 0x46) != 0)
                {
                    G.Up_eve_rtn = 11;
                }
                else
                {
                    G.Up_eve_rtn = 4;
                }
            }
            break;

        case 4:
            Item = Search_item_id(0x35);
            if (Item >= 0)
            {
                Moji.Mess_item = 53;
                Mess_set(0, 0x100, 7, 0xFF000000);
            }
            else
            {
                G.Up_eve_rtn = 11;  // overwritten by 5 just below when the card is missing
            }
            G.Up_eve_rtn = 5;
            break;

        case 5:
            if ((Moji.Mess_flg & 0x80) == 0)
            {
                Item = Search_item_id(0x35);
                if (Item >= 0)
                {
                    if ((Moji.Mess_flg & 1) == 0)
                    {
                        Flg_on(G.SaveData.Common_flg, 0x46);
                        Item = Search_item_id(0x35);
                        G.SaveData.Item_work[Item].Id = 0;
                        G.SaveData.Item_work[Item].Num = 0;
                        G.SaveData.Item_work[Item].Size = 0;
                        Sort_item();
                        G.Up_eve_rtn = 6;
                    }
                    else
                    {
                        Cprint(0, s_Pc_event_msg_80010c78, &Mend);
                        Console_clr();
                        G.Up_eve_rtn = 11;
                    }
                }
                else
                {
                    G.Up_eve_rtn = 11;
                    Cprint(0, s_Pc_event_msg_80010c78, &Mend);
                }
            }
            break;

        case 6:
            pM2 = pc_mes_data + pc_mes_ofs[7];
            Cprint(1, (UCHAR*)s__Checking_up_ID_CARD_025__025__0_80010c7c, &Mend);
            if (Mend != 0)
            {
                G.Up_eve_rtn = 7;
            }
            break;

        case 7:
            Cut_old = G.SaveData.Cut_no;
            if (((G.Status_flg & STAT_SCENARIO_B) == 0) || (Flg_ck(G.SaveData.Key_flg, 0x11) == 0))
            {
                G.Next_cut_no = 9;
                Main.Bg_chg_flg = 1;
                i = 0;
                do
                {
                    Task_sleep(1);
                    i++;
                } while (i < 0x3C);
                Snd_se_stad(0x2120000, (VECTOR*)0);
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
            Snd_se_stad(0x2120000, (VECTOR*)0);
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
                Snd_se_stad(0x2120000, (VECTOR*)0);
                i = 0;
                do
                {
                    Task_sleep(1);
                    i++;
                } while (i < 0x3C);
            }
            Main.Bg_chg_flg = 1;
            G.Next_cut_no = (UCHAR)Cut_old;
            G.Up_eve_rtn = 8;
            break;

        case 8:
            pM2 = pc_mes_data + pc_mes_ofs[8];
            Cprint(1, (UCHAR*)s__OK__Hall_side_doors_lock_releas_80010ca8, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = 11;
            }
            break;

        case 9:
            pM2 = pc_mes_data + pc_mes_ofs[9];
            Cprint(1, (UCHAR*)s_press_any_key___80010ccc, &Mend);
            Key_mode = 1;
            if ((Mend & Kend) != 0)
            {
                Console_clr();
                G.Up_eve_rtn = 11;
                Key_mode = 0;
            }
            break;

        case 10:
            Flg_ret = Keyboard_Input(0, 2);
            if (Flg_ret != 0)
            {
                Console_clr();
                G.Up_key_rtn = 2;
                G.Up_eve_rtn = 11;
            }
            break;

        case C200_EXIT_1:
            Computer_exit(1);
            return;
        }

        if (pCom->Moji_code == 1)
        {
            pCom->Moji_code = 0;
            G.Up_eve_rtn = 11;
        }
    }

    if (((Kend & Mend) != 0) || (Rtn_bak != G.Up_eve_rtn))
    {
        Mend = 0;
        Kend = 0;
        pM2 = (UCHAR*)0;
        pM1 = (UCHAR*)0;
    }
    Console_trans(1);
    Sprite_Trans(0x16C);
}

// Computer613 message strings (kept after Computer200's own strings)
const UCHAR s_Register_your_fingerprint___80010d0c[28] = "Register your fingerprint.]";
const UCHAR s_UMBRELLA__RODEM__SYSTEM__Ver_5_0_80010d28[56] = "UMBRELLA \"RODEM\" SYSTEM]                      Ver 5.0]\0";
const UCHAR s_Culture_Experiment_Room_Staff_Re_80010d60[44] = "Culture Experiment Room Staff Registry.]]\0\0";
const UCHAR s_Accessing_020__020__020__020__02_80010d8c[40] = "Accessing[020.[020.[020.[020.[020.]]\0\0\0";
const UCHAR s_Enter_your_user_name__80010db4[24] = "Enter your user name.]>";
const UCHAR s_GUEST_80010dcc[8] = "GUEST\0\0";
const UCHAR s__1This_name_is_not_in_the_resear_80010dd4[52] = "|1This name is not in the]researcher data base.|0]\0";
const UCHAR s_Register_your_fingerprint__80010e08[28] = "Register your fingerprint.\0";
const UCHAR s_Please_wait_025__025__025__025___80010e24[40] = "Please wait[025.[025.[025.[025.[025.]\0\0";
const UCHAR s_Registration_complete____80010e4c[28] = "Registration complete.]]\0\0\0";
const UCHAR s_Guest_registration_is_valid_for_2_80010e68[44] = "Guest registration is valid]for 24 hours.]\0";

VOID Computer613(VOID)
{
    register COM_WORK* pCom;
    ULONG Key_ret;
    UINT Rtn_bak;
    static CHAR Id_card_work;    // Computer613's own copy, never read or written
    static CHAR Wait;            // never read or written
    static UCHAR M1;             // only cleared, never read
    static UCHAR M2;             // only cleared, never read
    static ULONG Kend = 0;       // own copy; Computer200 keeps another one
    static ULONG Mend = 0;
    static UCHAR Key_mode = 0;   // never written, so always 0

    pCom = pCom_work;
    if (Wframe_in_out() == 0)
    {
        switch (Key_mode)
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
        case 0:
            pCom = pCom_work = (COM_WORK*)G.pFree_work;
            G.pFree_work = G.pFree_work + sizeof(COM_WORK);
            if ((G.Status_flg & STAT_GUEST_REG) != 0)
            {
                Computer_init((UINT)(G.Window_no >> 4), 0);
                Cprint(0, (UCHAR*)s_Register_your_fingerprint___80010d0c, &Mend);
            }
            else
            {
                Computer_init((UINT)(G.Window_no >> 4), 1);
            }
            Mend = 0;
            Kend = 0;
            if ((G.Status_flg & STAT_GUEST_REG) != 0)
            {
                G.Up_eve_rtn = 8;
                break;
            }
            G.Up_eve_rtn = 1;
            // fall through

        case 1:
            Cprint(1, (UCHAR*)s_UMBRELLA__RODEM__SYSTEM__Ver_5_0_80010d28, &Mend);
            if (Mend != 0)
            {
                G.Up_eve_rtn = 2;
            }
            break;

        case 2:
            Cprint(1, (UCHAR*)s_Culture_Experiment_Room_Staff_Re_80010d60, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = 3;
            }
            break;

        case 3:
            Cprint(1, (UCHAR*)s_Accessing_020__020__020__020__02_80010d8c, &Mend);
            if (Mend != 0)
            {
                G.Up_eve_rtn = 4;
            }
            break;

        case C613_ENTER_USER_NAME:
            Cprint(1, (UCHAR*)s_Enter_your_user_name__80010db4, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = 5;
                G.Up_key_rtn = 1;
            }
            break;

        case C613_KEYBOARD_NAME:
            Key_ret = Keyboard_Input(8, 0);
            if (Key_ret != 0)
            {
                G.Up_key_rtn = 2;
                if (strcmp((CHAR*)pCom->In_buf, s_GUEST_80010dcc) == 0)
                {
                    G.Up_eve_rtn = 7;
                    Console_clr();
                }
                else
                {
                    G.Up_eve_rtn = 6;
                }
            }
            break;

        case 6:
            Cprint(1, (UCHAR*)s__1This_name_is_not_in_the_resear_80010dd4, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = 4;
            }
            break;

        case 7:
            Cprint(1, (UCHAR*)s_Register_your_fingerprint__80010e08, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Status_flg |= STAT_GUEST_REG;
                Flg_on(G.SaveData.Common_flg, 0x5B);
                G.Up_eve_rtn = 12;
            }
            break;

        case 8:
            Cprint(1, (UCHAR*)s_Please_wait_025__025__025__025___80010e24, &Mend);
            if (Mend != 0)
            {
                G.Up_eve_rtn = 9;
            }
            break;

        case 9:
            Cprint(1, (UCHAR*)s_Registration_complete____80010e4c, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = 10;
            }
            break;

        case 10:
            Cprint(1, (UCHAR*)s_Guest_registration_is_valid_for_2_80010e68, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Status_flg &= ~STAT_GUEST_REG;
                Computer_exit(1);
                return;
            }
            break;

        case C613_EXIT_1:
            Computer_exit(1);
            return;

        case C613_EXIT_0:
            Computer_exit(0);
            return;
        }

        if (pCom->Moji_code == 1)
        {
            pCom->Moji_code = 0;
            G.Up_eve_rtn = 11;
        }
    }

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
    Main.Bg_chg_flg = 1;
    Task_sleep(1);

    if (Open_flg != 0)
    {
        Snd_se_stad(0x2060000, (VECTOR*)0);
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
        Snd_se_stad(0x2070000, (VECTOR*)0);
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

