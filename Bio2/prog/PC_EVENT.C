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
const UCHAR s_Computer200_header_msg[52] = "DOOR LOCK SERVICE]------------------------------\0\0\0";
const UCHAR s_Computer200_hall_doors_released_msg[36] = "Hall side doors:      |2RELEASED|0]";    // doors released message
const UCHAR s_Computer200_hall_doors_locked_msg[36] = "Hall side doors:      |2LOCKED|0]\0\0";    // doors locked message
const UCHAR s__The_doors_can_be_unlocked_by_a___80010c48[48] = "]The doors can be unlocked]by a |2CARD KEY|0.]\0"; // ends where s_Pc_event_msg_80010c78 begins

const UCHAR s_Pc_event_msg_80010c78[4] =
{
    93, // 0 //
    0,  // 1 //
    0,  // 2 //
    0   // 3 //
};

const UCHAR s_Pc_event_checking_id_card_msg[44] = "]Checking up ID CARD[025.[025.[025.[025.\0\0\0";    // ID card check message
const UCHAR s_Pc_event_doors_lock_released_msg[36] = "]OK!]Hall side doors lock released.";    // doors lock released message
const UCHAR Pc_event_press_any_key_msg[16] = "press any key]>";    // press any key prompt

// packed message continuation bytes shared by Computer200's messages, indexed via pc_mes_ofs
UCHAR pc_mes_data[160] =
{
    0x00,    // 0 //
    0x00,    // 1 //
    0x00,    // 2 //
    0x00,    // 3 //
    0x09,    // 4 //
    0xE3,    // 5 //
    0xA7,    // 6 //
    0xD1,    // 7 //
    0xEE,    // 8 //
    0x0C,    // 9 //
    0xAE,    // 10 //
    0xB1,    // 11 //
    0x3B,    // 12 //
    0xE5,    // 13 //
    0xB3,    // 14 //
    0x0A,    // 15 //
    0xFE,    // 16 //
    0x00,    // 17 //
    0x00,    // 18 //
    0x09,    // 19 //
    0xC4,    // 20 //
    0x3B,    // 21 //
    0xCF,    // 22 //
    0x6F,    // 23 //
    0xE3,    // 24 //
    0xA7,    // 25 //
    0xFE,    // 26 //
    0x00,    // 27 //
    0x00,    // 28 //
    0x00,    // 29 //
    0x00,    // 30 //
    0x00,    // 31 //
    0x00,    // 32 //
    0x00,    // 33 //
    0x00,    // 34 //
    0x00,    // 35 //
    0x00,    // 36 //
    0x00,    // 37 //
    0x00,    // 38 //
    0x00,    // 39 //
    0xD1,    // 40 //
    0xEE,    // 41 //
    0x0C,    // 42 //
    0xAE,    // 43 //
    0xEF,    // 44 //
    0x5E,    // 45 //
    0xF0,    // 46 //
    0x45,    // 47 //
    0x0A,    // 48 //
    0xFE,    // 49 //
    0x00,    // 50 //
    0x00,    // 51 //
    0x09,    // 52 //
    0xC4,    // 53 //
    0x3B,    // 54 //
    0xCF,    // 55 //
    0x6F,    // 56 //
    0xE3,    // 57 //
    0xA7,    // 58 //
    0xFE,    // 59 //
    0x00,    // 60 //
    0x00,    // 61 //
    0x00,    // 62 //
    0x00,    // 63 //
    0x00,    // 64 //
    0x00,    // 65 //
    0x00,    // 66 //
    0x00,    // 67 //
    0x00,    // 68 //
    0x00,    // 69 //
    0x00,    // 70 //
    0x00,    // 71 //
    0x00,    // 72 //
    0x00,    // 73 //
    0xD1,    // 74 //
    0xEE,    // 75 //
    0x0C,    // 76 //
    0xAE,    // 77 //
    0xEF,    // 78 //
    0x5B,    // 79 //
    0x0A,    // 80 //
    0xFE,    // 81 //
    0x00,    // 82 //
    0x00,    // 83 //
    0x00,    // 84 //
    0x00,    // 85 //
    0x09,    // 86 //
    0xAC,    // 87 //
    0x3B,    // 88 //
    0xE3,    // 89 //
    0xAD,    // 90 //
    0x3B,    // 91 //
    0x92,    // 92 //
    0xE3,    // 93 //
    0xA7,    // 94 //
    0x6F,    // 95 //
    0xFE,    // 96 //
    0x00,    // 97 //
    0x00,    // 98 //
    0x00,    // 99 //
    0x00,    // 100 //
    0x00,    // 101 //
    0xD1,    // 102 //
    0xEE,    // 103 //
    0x0C,    // 104 //
    0xAE,    // 105 //
    0x83,    // 106 //
    0xEF,    // 107 //
    0x5E,    // 108 //
    0xF0,    // 109 //
    0x45,    // 110 //
    0x92,    // 111 //
    0x5D,    // 112 //
    0x75,    // 113 //
    0x63,    // 114 //
    0x0A,    // 115 //
    0xFE,    // 116 //
    0x00,    // 117 //
    0x00,    // 118 //
    0x00,    // 119 //
    0x00,    // 120 //
    0x09,    // 121 //
    0xAC,    // 122 //
    0x3B,    // 123 //
    0xE3,    // 124 //
    0xB7,    // 125 //
    0xEE,    // 126 //
    0x07,    // 127 //
    0xEE,    // 128 //
    0x0C,    // 129 //
    0xAE,    // 130 //
    0xEF,    // 131 //
    0x5B,    // 132 //
    0x3C,    // 133 //
    0x3C,    // 134 //
    0x3C,    // 135 //
    0x0A,    // 136 //
    0xFE,    // 137 //
    0x00,    // 138 //
    0x00,    // 139 //
    0x00,    // 140 //
    0x09,    // 141 //
    0xD1,    // 142 //
    0xEE,    // 143 //
    0x0C,    // 144 //
    0xAE,    // 145 //
    0x85,    // 146 //
    0xEF,    // 147 //
    0x5E,    // 148 //
    0xF0,    // 149 //
    0x45,    // 150 //
    0x61,    // 151 //
    0x80,    // 152 //
    0x75,    // 153 //
    0x62,    // 154 //
    0x66,    // 155 //
    0x0A,    // 156 //
    0xFE,    // 157 //
    0x00,    // 158 //
    0x00     // 159 //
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
    register COM_WORK* pCom;     // local alias for the computer work area pCom_work
    ULONG Flg_ret;               // result of the Common_flg / keyboard test in the current state
    LONG Item;                   // item slot index returned by Search_item_id (negative when not held)
    UINT Rtn_bak;                // G.Up_eve_rtn at entry, compared at the end to detect a state change
    LONG Cut_old;                // cut number to restore after the ID card check cuts
    INT i;    // loop counter
    static CHAR Id_card_work;    // ID card item slot, stored in the init state but never read
    static CHAR Wait;            // never read or written
    static UCHAR* pM1;           // continuation text of the first line, only written, never read
    static UCHAR* pM2;           // continuation text of the current line, only written, never read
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
            Cprint(1, (UCHAR*)s_Computer200_header_msg, &Mend);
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
                Cprint(1, (UCHAR*)s_Computer200_hall_doors_released_msg, &Mend);
                if ((Mend & Kend) != 0)
                {
                    G.Up_eve_rtn = 11;
                }
                break;
            }
            pM1 = pc_mes_data + pc_mes_ofs[3];
            pM2 = pc_mes_data + pc_mes_ofs[4];
            Cprint(1, (UCHAR*)s_Computer200_hall_doors_locked_msg, &Mend);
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
            Cprint(1, (UCHAR*)s_Pc_event_checking_id_card_msg, &Mend);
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
            Cprint(1, (UCHAR*)s_Pc_event_doors_lock_released_msg, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = 11;
            }
            break;

        case 9:
            pM2 = pc_mes_data + pc_mes_ofs[9];
            Cprint(1, (UCHAR*)Pc_event_press_any_key_msg, &Mend);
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
const UCHAR s_UMBRELLA__RODEM__SYSTEM__Ver_5_0_80010d28[56] = "UMBRELLA \"RODEM\" SYSTEM]                      Ver 5.0]\0";    // title banner
const UCHAR s_C613_staff_registry_title_msg[44] = "Culture Experiment Room Staff Registry.]]\0\0";    // staff registry title message
const UCHAR s_C613_accessing_msg[40] = "Accessing[020.[020.[020.[020.[020.]]\0\0\0";    // accessing message
const UCHAR s_C613_enter_user_name_msg[24] = "Enter your user name.]>";    // user name prompt
const UCHAR s_GUEST_80010dcc[8] = "GUEST\0\0";    // guest user name
const UCHAR s_Pc_event_name_not_registered_msg[52] = "|1This name is not in the]researcher data base.|0]\0";    // name not registered message
const UCHAR s_Register_your_fingerprint__80010e08[28] = "Register your fingerprint.\0";    // fingerprint registration prompt
const UCHAR s_Please_wait_025__025__025__025___80010e24[40] = "Please wait[025.[025.[025.[025.[025.]\0\0";    // please wait message
const UCHAR s_Registration_complete____80010e4c[28] = "Registration complete.]]\0\0\0";    // registration complete message
const UCHAR s_C613_guest_reg_valid_24h_msg[44] = "Guest registration is valid]for 24 hours.]\0";    // guest registration validity message

VOID Computer613(VOID)
{
    register COM_WORK* pCom;     // local alias for the computer work area pCom_work
    ULONG Key_ret;               // non-zero once Keyboard_Input has finished the user name entry
    UINT Rtn_bak;                // G.Up_eve_rtn at entry, compared at the end to detect a state change
    static CHAR Id_card_work;    // Computer613's own copy, never read or written
    static CHAR Wait;            // never read or written
    static UCHAR M1;             // only cleared, never read
    static UCHAR M2;             // only cleared, never read
    static ULONG Kend = 0;       // own copy; Computer200 keeps another one
    static ULONG Mend = 0;       // own copy; Computer200 keeps another one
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
            Cprint(1, (UCHAR*)s_C613_staff_registry_title_msg, &Mend);
            if ((Mend & Kend) != 0)
            {
                G.Up_eve_rtn = 3;
            }
            break;

        case 3:
            Cprint(1, (UCHAR*)s_C613_accessing_msg, &Mend);
            if (Mend != 0)
            {
                G.Up_eve_rtn = 4;
            }
            break;

        case C613_ENTER_USER_NAME:
            Cprint(1, (UCHAR*)s_C613_enter_user_name_msg, &Mend);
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
            Cprint(1, (UCHAR*)s_Pc_event_name_not_registered_msg, &Mend);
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
            Cprint(1, (UCHAR*)s_C613_guest_reg_valid_24h_msg, &Mend);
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
    COM_WORK* pCom;   // local alias for the computer work area pCom_work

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

