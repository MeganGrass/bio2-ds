/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\STATUS.C
 */

#define SND_TU_ARMS_SET_ALT_DECL

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include "VIDEO.H"
#include <LIBGPU.H>
#include "STATUS.H"
#include "CD.H"
#include "EM_SUB.H"
#include "EX_BATTLE.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "PAD.H"
#include "PLAYER.H"
#include "PL_WEP.H"
#include "ROOM.H"
#include "SND.H"
#include "ST_SUB00.H"
#include "ST_SUB01.H"
#include "ST_SUB02.H"
#include "ST_SUB04.H"
#include "SUB.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_COMMON.H"
#include "FLAG\FLAG_ITEM.H"
#include "FLAG\FLAG_MAP.H"
#include "FLAG\FLAG_MAP_C.H"
#include "FLAG\FLAG_SCENARIO.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "MEM_MAP.H"
#include "INPUT\PAD_DEF.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_FADE.H"

UCHAR bk_cut;               // cut saved while the status screen is up, restored by St_exit
STATUS St;                  // status-screen state
LIGHT_CUT_DATA* bk_light;   // room light saved while the status screen is up

VOID Status_init(VOID)
{
    // starting items: INIT_ITEM_ROWS rows of {Id, Num, Size} per set, indexed INIT_ITEM_* + slot
    static UCHAR init_item_tbl[INIT_ITEM_SET_NUM * INIT_ITEM_ROWS][3] =
    {
        // Leon
        { ITEM_02, 0x12, 0x00 },   // 0 //
        { ITEM_01, 0x01, 0x00 },   // 1 //
        { ITEM_00, 0x00, 0x00 },   // 2 //
        { ITEM_00, 0x00, 0x00 },   // 3 //
        { ITEM_00, 0x00, 0x00 },   // 4 //
        { ITEM_00, 0x00, 0x00 },   // 5 //
        { ITEM_00, 0x00, 0x00 },   // 6 //
        { ITEM_00, 0x00, 0x00 },   // 7 //
        { ITEM_00, 0x00, 0x00 },   // 8 //
        { ITEM_00, 0x00, 0x00 },   // 9 //
        { ITEM_47, 0x01, 0x00 },   // 10 //
        // Claire
        { ITEM_03, 0x0D, 0x00 },   // 11 //
        { ITEM_01, 0x01, 0x00 },   // 12 //
        { ITEM_00, 0x00, 0x00 },   // 13 //
        { ITEM_00, 0x00, 0x00 },   // 14 //
        { ITEM_00, 0x00, 0x00 },   // 15 //
        { ITEM_00, 0x00, 0x00 },   // 16 //
        { ITEM_00, 0x00, 0x00 },   // 17 //
        { ITEM_00, 0x00, 0x00 },   // 18 //
        { ITEM_00, 0x00, 0x00 },   // 19 //
        { ITEM_00, 0x00, 0x00 },   // 20 //
        { ITEM_48, 0x01, 0x00 },   // 21 //
        // Hunk
        { ITEM_02, 0x12, 0x00 },   // 22 //
        { ITEM_07, 0x05, 0x00 },   // 23 //
        { ITEM_05, 0x08, 0x00 },   // 24 //
        { ITEM_20, 0x96, 0x00 },   // 25 //
        { ITEM_21, 0x0F, 0x00 },   // 26 //
        { ITEM_22, 0x08, 0x00 },   // 27 //
        { ITEM_43, 0x01, 0x00 },   // 28 //
        { ITEM_43, 0x01, 0x00 },   // 29 //
        { ITEM_00, 0x00, 0x00 },   // 30 //
        { ITEM_00, 0x00, 0x00 },   // 31 //
        { ITEM_82, 0x01, 0x00 },   // 32 //
        // ToFu
        { ITEM_01, 0x01, 0x00 },   // 33 //
        { ITEM_38, 0x01, 0x00 },   // 34 //
        { ITEM_38, 0x01, 0x00 },   // 35 //
        { ITEM_40, 0x01, 0x00 },   // 36 //
        { ITEM_00, 0x00, 0x00 },   // 37 //
        { ITEM_00, 0x00, 0x00 },   // 38 //
        { ITEM_00, 0x00, 0x00 },   // 39 //
        { ITEM_00, 0x00, 0x00 },   // 40 //
        { ITEM_00, 0x00, 0x00 },   // 41 //
        { ITEM_00, 0x00, 0x00 },   // 42 //
        { ITEM_82, 0x01, 0x00 },   // 43 //
        // Leon extra mode
        { ITEM_02, 0x12, 0x00 },   // 44 //
        { ITEM_07, 0x05, 0x00 },   // 45 //
        { ITEM_05, 0x08, 0x00 },   // 46 //
        { ITEM_30, 0xFF, 0x00 },   // 47 //
        { ITEM_35, 0x01, 0x00 },   // 48 //
        { ITEM_40, 0x01, 0x00 },   // 49 //
        { ITEM_00, 0x00, 0x00 },   // 50 //
        { ITEM_00, 0x00, 0x00 },   // 51 //
        { ITEM_00, 0x00, 0x00 },   // 52 //
        { ITEM_00, 0x00, 0x00 },   // 53 //
        { ITEM_47, 0x01, 0x00 },   // 54 //
        // Claire extra mode
        { ITEM_09, 0x06, 0x00 },   // 55 //
        { ITEM_25, 0x06, 0x00 },   // 56 //
        { ITEM_26, 0x06, 0x00 },   // 57 //
        { ITEM_30, 0xFF, 0x00 },   // 58 //
        { ITEM_35, 0x01, 0x00 },   // 59 //
        { ITEM_40, 0x01, 0x00 },   // 60 //
        { ITEM_00, 0x00, 0x00 },   // 61 //
        { ITEM_00, 0x00, 0x00 },   // 62 //
        { ITEM_00, 0x00, 0x00 },   // 63 //
        { ITEM_00, 0x00, 0x00 },   // 64 //
        { ITEM_48, 0x01, 0x00 },   // 65 //
        // Ada extra mode
        { ITEM_15, 0x64, 0x01 },   // 66 //
        { ITEM_15, 0x64, 0x02 },   // 67 //
        { ITEM_13, 0x06, 0x00 },   // 68 //
        { ITEM_30, 0xFF, 0x00 },   // 69 //
        { ITEM_12, 0x12, 0x00 },   // 70 //
        { ITEM_46, 0x01, 0x00 },   // 71 //
        { ITEM_00, 0x00, 0x00 },   // 72 //
        { ITEM_00, 0x00, 0x00 },   // 73 //
        { ITEM_00, 0x00, 0x00 },   // 74 //
        { ITEM_00, 0x00, 0x00 },   // 75 //
        { ITEM_87, 0x01, 0x00 },   // 76 //
        // Chris extra mode
        { ITEM_17, 0x05, 0x01 },   // 77 //
        { ITEM_17, 0x05, 0x02 },   // 78 //
        { ITEM_08, 0x07, 0x00 },   // 79 //
        { ITEM_30, 0xFF, 0x00 },   // 80 //
        { ITEM_19, 0x0F, 0x00 },   // 81 //
        { ITEM_35, 0x01, 0x00 },   // 82 //
        { ITEM_00, 0x00, 0x00 },   // 83 //
        { ITEM_00, 0x00, 0x00 },   // 84 //
        { ITEM_00, 0x00, 0x00 },   // 85 //
        { ITEM_00, 0x00, 0x00 },   // 86 //
        { ITEM_47, 0x01, 0x00 }    // 87 //
    };

    register STATUS* pSt;
    register ITEM_WORK* i_work;     // slots being filled: Item_work, then Item_boxwork
    register ULONG i;               // slot countdown
    register ULONG tblBase;         // first row of init_item_tbl for the set

    i_work = G.SaveData.Item_work;
    i = INIT_ITEM_ROWS;
    tblBase = INIT_ITEM_LEON;
    pSt = &St;

    // set: Extreme Battle by Player_life, else by STAT_PLAYER and Player.Id
    if (SysFlag(SYS_EX_BATTLE))
    {
        switch (G.SaveData.Player_life)
        {
        case EX_CHARA_LEON:
            tblBase = INIT_ITEM_EX_LEON;
            break;
        case EX_CHARA_CLAIRE:
            tblBase = INIT_ITEM_EX_CLAIRE;
            break;
        case EX_CHARA_ADA:
            tblBase = INIT_ITEM_EX_ADA;
            break;
        case EX_CHARA_CHRIS:
            tblBase = INIT_ITEM_EX_CHRIS;
            break;
        }
    }
    else
    {
        tblBase = StatFlag(STAT_PLAYER) ? INIT_ITEM_CLAIRE : INIT_ITEM_LEON;
        if (G.Player.Id == PLD_0C)
        {
            tblBase = INIT_ITEM_HUNK;
        }
        if (G.Player.Id == PLD_0D)
        {
            tblBase = INIT_ITEM_TOFU;
        }
    }

    do
    {
        i--;
        i_work[i].Id = init_item_tbl[i + tblBase][0];
        i_work[i].Num = init_item_tbl[i + tblBase][1];
        i_work[i].Size = init_item_tbl[i + tblBase][2];
    } while (i);

    pSt->Equip_item_id = init_item_tbl[tblBase][0];
    pSt->Equip_item_no = 0;

    if (SysFlag(SYS_EX_BATTLE))
    {
        if (G.SaveData.Player_life >= EX_CHARA_ADA)
        {
            pSt->Equip_item_id = init_item_tbl[tblBase + 2][0];
            pSt->Equip_item_no = 2;
        }
        // Extreme Battle count of item slot 3, by Sce_timer
        switch (G.SaveData.Sce_timer)
        {
        case 1:
        default:
            i_work[3].Num = 5;
            break;
        case 2:
            i_work[3].Num = 3;
            break;
        case 3:
            i_work[3].Num = 1;
        }
    }

    if (SysFlag(SYS_ARRANGE))
    {
        i_work[0].Id = ITEM_15;
        i_work[0].Num = 0xFF;
        i_work[0].Size = 1;
        i_work[1].Id = ITEM_15;
        i_work[1].Num = 0xFF;
        i_work[1].Size = 2;
        pSt->Equip_item_id = ITEM_15;
        pSt->Equip_item_no = 0;
    }

    // from here on i_work indexes the item box
    i = 64;
    i_work = G.SaveData.Item_boxwork;
    do
    {
        i--;
        i_work[i].Id = ITEM_00;
        i_work[i].Num = 0;
        i_work[i].Size = 0;
    } while (i);

    G.SaveData.Max_item_num = 8;
    G.SaveData.Weapon_mugen = 0;
    Flg_on(&G.SaveData.Weapon_mugen, ITEM_18);
    Flg_off(G.SaveData.Common_flg, COMMON_FLG_126);

    i = FILE_TAG_NUM;
    do
    {
        i--;
        G.SaveData.File_tag_bk[i] = FILE_TAG_NONE;
    } while (i);

    if (SysFlag(SYS_EX_BATTLE))
    {
        i_work[2].Id = ITEM_01;
        i_work[2].Num = 1;
        i_work[2].Size = 0;
    }

    // easy mode: a rookie file in the file list (SYS_ENDING and STAT_SCENARIO_B clear), ITEM_20 x 120 in slot 3,
    // ITEM_35 in box slots 1..3
    if (StatFlag(STAT_EASY_MODE))
    {
        if (!SysFlag(SYS_ENDING) && !StatFlag(STAT_SCENARIO_B))
        {
#ifdef DISC2
            Memo(FILE_NO_ROOKIE_2).Page_max = 0x0001;
            G.SaveData.File_tag_bk[0] = FILE_NO_ROOKIE_2;
#else
            Memo(FILE_NO_ROOKIE_1).Page_max = 0x0001;
            G.SaveData.File_tag_bk[0] = FILE_NO_ROOKIE_1;
#endif
        }
        Inventory(3).Id = ITEM_20;
        Inventory(3).Num = 120;
        Inventory(3).Size = 0;
        i_work[1].Id = ITEM_35;
        i_work[1].Num = 1;
        i_work[1].Size = 0;
        i_work[2].Id = ITEM_35;
        i_work[2].Num = 1;
        i_work[2].Size = 0;
        i_work[3].Id = ITEM_35;
        i_work[3].Num = 1;
        i_work[3].Size = 0;
    }

    if (SysFlag(SYS_ARRANGE))
    {
        Inventory(3).Id = ITEM_00;
        Inventory(3).Num = 0;
        Inventory(3).Size = 0;
        i_work[0].Id = ITEM_18;
        i_work[0].Num = 0xFF;
        i_work[0].Size = 3;
        i_work[4].Id = ITEM_17;
        i_work[4].Num = 0xFF;
        i_work[4].Size = 3;
        i_work[5].Id = ITEM_01;
        i_work[5].Num = 1;
        i_work[5].Size = 0;
        if (StatFlag(STAT_PLAYER))
        {
            i_work[6].Id = ITEM_03;
            i_work[6].Num = 13;
            i_work[6].Size = 0;
        }
        else
        {
            i_work[6].Id = ITEM_02;
            i_work[6].Num = 18;
            i_work[6].Size = 0;
        }
        i_work[7].Id = ITEM_20;
        i_work[7].Num = 120;
        i_work[7].Size = 0;
    }
}

VOID Status_init_m(VOID)
{
    register STATUS* pSt;
    register ULONG i;               // slot / draw mode countdown

    MAP_DATA* pMapData;             // map page layout table
    ITEM_WORK* pItem;               // Item_work

    i = 10;
    pSt = &St;
    pItem = G.SaveData.Item_work;

    if (SysFlag(SYS_EX_BATTLE))
    {
        switch (G.SaveData.Player_life)
        {
#ifdef DISC2
        case EX_CHARA_LEON:
        case EX_CHARA_ADA:
            Cd_read(ST0_TIM, ST_IMG_BUF, CD_READ_VSYNC, (UCHAR*)"ST0");
            break;
        case EX_CHARA_CLAIRE:
            Cd_read(ST1_TIM, ST_IMG_BUF, CD_READ_VSYNC, (UCHAR*)"ST1");
            break;
#else
        case EX_CHARA_LEON:
            Cd_read(ST0_TIM, ST_IMG_BUF, CD_READ_VSYNC, (UCHAR*)"ST0");
            break;
        case EX_CHARA_CLAIRE:
            Cd_read(ST1_TIM, ST_IMG_BUF, CD_READ_VSYNC, (UCHAR*)"ST1");
            break;
        case EX_CHARA_ADA:
            Cd_read(ST0_TIM, ST_IMG_BUF, CD_READ_VSYNC, (UCHAR*)"ST0");
            break;
#endif
        case EX_CHARA_CHRIS:
            Cd_read(ST1__TIM, ST_IMG_BUF, CD_READ_VSYNC, (UCHAR*)"ST1");
            break;
        }
    }
    else
    {
#ifdef DISC2
        Cd_read(ST1_TIM, ST_IMG_BUF, CD_READ_VSYNC, (UCHAR*)"ST1");
#else
        Cd_read(ST0_TIM, ST_IMG_BUF, CD_READ_VSYNC, (UCHAR*)"ST0");
#endif
    }

    SetTexturePage(26, 4);
    Mapping_tim(ST_IMG_BUF);
    SetTexturePage(27, 10);
    Mapping_tim(ST_TIM_BUF2);
    Cd_read(ITEMALL_PIX, ST_IMG_BUF, CD_READ_VSYNC, (UCHAR*)"ITEM ALL");

    do
    {
        i--;
        if (pItem[i].Size == 0x02)
        {
            Pix_trans((i >> 1) + i, ST_IMG_BUF + (pItem[i].Id + 0x56) * 300);
        }
        else
        {
            Pix_trans((i >> 1) + i, ST_IMG_BUF + pItem[i].Id * 300);
        }
    } while (i != 0);

    // St.Dmode slots 0..7 (both buffers), tpage 0x9B
    i = 8;
    do
    {
        i--;
        SetDrawMode(&St.Dmode[i][0], 0, 0, 0x9B, NULL);
        SetDrawMode(&St.Dmode[i][1], 0, 0, 0x9B, NULL);
    } while (i != 0);

    // St.Dmode slots 8..13, tpage 0x1B
    i = 6;
    do
    {
        i--;
        SetDrawMode(&St.Dmode[i + 0x8][0], 0, 0, 0x1B, NULL);
        SetDrawMode(&St.Dmode[i + 0x8][1], 0, 0, 0x1B, NULL);
    } while (i != 0);

    // St.Dmode slots 14..17, tpage 0x9A; then 18 (0x97) and 21..23 (0xB7, 0x17, 0x1B); 19 and 20 stay unset
    i = 4;
    do
    {
        i--;
        SetDrawMode(&St.Dmode[i + 0xE][0], 0, 0, 0x9A, NULL);
        SetDrawMode(&St.Dmode[i + 0xE][1], 0, 0, 0x9A, NULL);
    } while (i != 0);

    SetDrawMode((DR_MODE*)&St.Dmode[0x12][0], 0, 0, 0x97, NULL);
    SetDrawMode((DR_MODE*)&St.Dmode[0x12][1], 0, 0, 0x97, NULL);
    SetDrawMode(&St.Dmode[0x15][0], 0, 0, 0xB7, NULL);
    SetDrawMode(&St.Dmode[0x15][1], 0, 0, 0xB7, NULL);
    SetDrawMode(&St.Dmode[0x16][0], 0, 0, 0x17, NULL);
    SetDrawMode(&St.Dmode[0x16][1], 0, 0, 0x17, NULL);
    SetDrawMode(&St.Dmode[0x17][0], 0, 0, 0x1B, NULL);
    SetDrawMode(&St.Dmode[0x17][1], 0, 0, 0x1B, NULL);

    pSt->St_type = ST_TYPE_MAIN;
    pSt->Machinegun_trg = 0;
    pSt->Pl_chenge_flg  = 0;
    pSt->dm00 = 0;
    pSt->Equip_pending_flg = 0;
    pSt->Main_rtn = ST_PHASE_INIT;
    pSt->Sub_rtn0 = ST_FADE_SET;
    pSt->Sub_rtn1 = ST_STATE_CLEAR;
    pSt->Sub_rtn2 = ST_STATE_CLEAR;
    pSt->Sub_rtn3 = ST_STATE_CLEAR;
    pSt->Sub_rtn4 = ST_STATE_CLEAR;
    pSt->Sub_rtn5 = ST_STATE_CLEAR;
    pSt->Sub_rtn6 = ST_STATE_CLEAR;

    if (Inventory(pSt->Equip_item_no).Num != 0)
    {
        G.Player.Status_flg |= STATUS_FLG_TAMA_CK;
    }
#ifndef LOCALE_JA_JP
    if (G.SaveData.Key_idx != KEY_TYPE_C)
    {
        Flg_on(&G.SaveData.Weapon_mugen, MUGEN_MANUAL_AIM_NO);
    }
#endif
    if (StatFlag(STAT_SCENARIO_B))
    {
        Map(0x11).pMap_data[4].W = 44;
    }
    else
    {
        Map(0x11).pMap_data[4].W = 95;
    }

#ifdef DISC2
    if (SysFlag(SYS_EX_BATTLE) || StatFlag(STAT_4TH_SURVIVOR | STAT_SCENARIO_B))
#else
    if (StatFlag(STAT_4TH_SURVIVOR) || SysFlag(SYS_EX_BATTLE))
#endif
    {
        pMapData = Map(6).pMap_data;
#ifdef DISC2
        pMapData[8].U = 48;
        pMapData[8].V = 72;
        pMapData[8].W = 40;
        pMapData[8].H = 33;
        pMapData[8].C_pos_x = 103;
        pMapData[8].C_pos_y = 103;
#endif
        if (!SysFlag(SYS_ENDING))
        {
            Flg_on(&G.SaveData.Map_c_flg, MAP_C_FLG_30B);
        }
        pMapData[0].Pl1_flg = 0;
        pMapData[1].Pl1_flg = 0;
        pMapData[2].Pl1_flg = 0;
        pMapData[9].Pl1_flg = 0;
        pMapData = Map(5).pMap_data;
        pMapData[1].Pl1_flg  = 0;
        pMapData[9].Pl1_flg  = 0;
        pMapData[10].Pl1_flg = 0;
    }
    else
    {
        MAP_DATA* pMapData;    // shadows the outer pMapData
        pMapData = Map(6).pMap_data;
#ifdef DISC2
        pMapData[8].U = 40;
        pMapData[8].V = 120;
        pMapData[8].W = 20;
        pMapData[8].H = 18;
        pMapData[8].C_pos_x = 123;
        pMapData[8].C_pos_y = 102;
#endif
        pMapData[0].Pl1_flg = 0x01;
        pMapData[1].Pl1_flg = 0x01;
        pMapData[2].Pl1_flg = 0x01;
        pMapData[9].Pl1_flg = 0x01;
        pMapData = Map(5).pMap_data;
        pMapData[1].Pl1_flg  = 0x01;
        pMapData[9].Pl1_flg  = 0x01;
        pMapData[10].Pl1_flg = 0x01;
    }
    if (SysFlag(SYS_EX_BATTLE))
    {
        if (!SysFlag(SYS_ENDING))
        {
            Flg_on(&G.SaveData.Map_c_flg, MAP_C_FLG_10A);
        }
    }
}

VOID Status(VOID)
{
    // [St_type][Main_rtn] state handlers
    static CODE_PTR Status_proc_tbl[5][3] =
    {
        { St_init00, St_main00, St_exit },                  // ST_TYPE_MAIN //
        { St_init01, St_main01, St_exit },                  // ST_TYPE_ITEM_BOX //
        { St_init02, St_main02, St_exit },                  // ST_TYPE_ITEM_GET //
        { St_init03, St_main03, St_exit },                  // ST_TYPE_MAP //
        { St_init_map_rooms, St_main_map_rooms, St_exit }   // ST_TYPE_MAP_HINT //
    };
    // light used while the status screen is up
    static LIGHT_CUT_DATA st_light =
    {
        2, { 0, 0, 0 },
        { { 240, 240, 240 }, { 240, 240, 240 }, { 240, 240, 240 } },
        { 73, 73, 73 },
        { { -240, 1130, 3330 }, { -1500, -8000, 3000 }, { -1500, -8000, 3000 } },
        { 4800, 3000, 0 }
    };
    register STATUS* pSt;
    register ULONG i;               // slot or item id index
    register GLOBAL* pG;            // G alias: the slot offsets in G exceed 32767
    UCHAR* pNumCol;                 // Item_num_col cursor, 8 bytes (one Item entry) per step

    pSt = &St;
    pG = &G;

    Task_suspend(TASK_MAIN);
    BgSetMode(BG_MODE_CLEAR, 8, 8, 32);
    KeyRepeat(PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, 10, 6);
    SetGeomScreen(PROJ_DEF);
    Main.Vloop = 0;

    if (St.Pl_chenge_flg != 0)
    {
        Cd_read(ITEMALL_PIX, ST_IMG_BUF, CD_READ_VSYNC, (UCHAR*)"ITEM ALL");
        i = 10;
        do
        {
            i--;
            if (pInventory(i).Size == 0x02)
            {
                Pix_trans((i >> 1) + i, ST_IMG_BUF + (pInventory(i).Id + 0x56) * 300);
            }
            else
            {
                Pix_trans((i >> 1) + i, ST_IMG_BUF + pInventory(i).Id * 300);
            }
        } while (i != 0);
        pSt->Pl_chenge_flg = 0;
    }

    if (Flg_ck(G.SaveData.Item_flg, ITEM_FLG_63) != 0)
    {
        G.SaveData.Max_item_num = 10;
    }
#ifdef DISC2
    // disc 2: no ITEM_47 grant
#else
    if (Flg_ck(G.SaveData.Scenario_flg, SCENARIO_FLG_162) != 0)
    {
        Inventory(10).Id = ITEM_47;
    }
#endif

    i = ITEM_01;
    pNumCol = &Item(ITEM_01).Item_num_col;
    do
    {
        if (Flg_ck(&G.SaveData.Weapon_mugen, i) != 0)
        {
            *pNumCol |= 0x10;
        }
        else
        {
            *pNumCol &= ~0x10;
        }
        i++;
        pNumCol += 8;
    } while (i < ITEM_20);

    bk_light = (G.pRoom)->pLight;
    bk_cut = (UCHAR)G.SaveData.Cut_no;
    G.SaveData.Cut_no  = 0;
    G.Next_cut_no      = 0;
    (G.pRoom)->pLight  = &st_light;

    St_init_disp_itemlist();
    St_init_disp_num();
    St_init_disp_equip();
    St_init_disp_ECG();
    St_init_disp_face();
    St_init_disp_cursol0();
    St_init_disp_cursol1();
    St_init_disp_menu0();
    St_init_disp_wall();
    St_init_disp_message();

    pSt->Main_rtn    = ST_PHASE_INIT;
    pSt->Sub_rtn0    = ST_FADE_SET;
    pSt->Sub_rtn1    = ST_STATE_CLEAR;
    pSt->Sub_rtn2    = ST_STATE_CLEAR;
    pSt->Sub_rtn3    = ST_STATE_CLEAR;
    pSt->Sub_rtn4    = ST_STATE_CLEAR;
    pSt->Sub_rtn5    = ST_STATE_CLEAR;
    pSt->Sub_rtn6    = ST_STATE_CLEAR;
    pSt->Icursol_main = 0;
    pSt->Icursol_sub  = 0;

    if (pSt->Equip_pending_flg != 0)
    {
        pSt->Equip_item_no_old = 0x80;
        pSt->Equip_item_id_old = ITEM_00;
        pSt->Equip_pending_flg = 0;
        pSt->Equip_item_no = pSt->Equip_pending_no;
        pSt->Equip_item_id = pSt->Equip_pending_id;
    }
    else
    {
        pSt->Equip_item_no_old = pSt->Equip_item_no;
        pSt->Equip_item_id_old = pSt->Equip_item_id;
    }

    pSt->Exit_flg  = 0x01;
    pSt->Sub_pos_x = 0;
    pSt->Sub_pos_y = 0;
    St_pltex_operation(0);
    Sort_item();

    do
    {
        (Status_proc_tbl[pSt->St_type][pSt->Main_rtn])();
        Task_sleep(1);
    } while (1);
}

VOID St_exit(VOID)
{
    register STATUS* pSt;
    ULONG addr_or_term;                 // &G.Player.Type, then the term identity (d) cancels
    ULONG old_type;                     // G.Player.Type before the change
    ULONG new_type;                     // old_type with the item bits cleared
    ULONG new_equip_id;                 // St.Equip_item_id
    ULONG player_addr;                  // &G.Player
    UCHAR equipId;                      // Equip_item_id before the key-item block clears it
    UCHAR equipNo;                      // Equip_item_no before the key-item block sets it to 0x80

    pSt = &St;

    St_pltex_operation(1);

    // key items 0x32, 0x43, 0x4B: park the equipment in Equip_pending_*, empty the slot
    if ((G.SaveData.Use_id == ITEM_50) || (G.SaveData.Use_id == ITEM_75) || (G.SaveData.Use_id == ITEM_67))
    {
        equipNo = pSt->Equip_item_no;
        equipId = pSt->Equip_item_id;
        St.Equip_item_no = 0x80;
        St.Equip_item_id = ITEM_00;
        pSt->Equip_pending_flg = 1;
        pSt->Equip_pending_no = equipNo;
        pSt->Equip_pending_id = equipId;
    }

    if (pSt->St_type == ST_TYPE_ITEM_BOX)
    {
        pl_tim_load((ENEMY_WORK*)&G.Player);
        Weapon_cls((ENEMY_WORK*)&G.Player);
        Pl_weapon_ch((ENEMY_WORK*)&G.Player);
    }

    // equipment change. identity expressions (a)-(d) evaluate to their operands but change the emitted
    // code, so they stay as written
    if (pSt->Equip_item_id_old != pSt->Equip_item_id)
    {
        addr_or_term = (ULONG)&G.Player.Type;
        do
        {
            old_type = *(USHORT*)addr_or_term;
            // identity (a): reads St.Equip_item_id
            new_equip_id = *(UCHAR*)(-(-((ULONG)&pSt->Equip_item_id + old_type) + old_type));
            do
            {
                // identity (b)
                new_equip_id = -(-(new_equip_id + 256UL) + 256UL);
                // clear the item bits
                new_type = old_type & PL_TYPE_FLG_MASK;
            } while (0);
        } while (0);
        // identity (c)
        new_type = -(-(new_type + 256UL) + 256UL);
        *(USHORT*)addr_or_term = new_type;
        // OR the equipped slot's item Id into Type
        if (new_equip_id)
        {
            *(USHORT*)addr_or_term |= Inventory(pSt->Equip_item_no).Id;
        }

        // identity (d) cancels the equip id and leaves &G.Player
        addr_or_term = new_equip_id;
        player_addr = (ULONG)&G.Player;
        player_addr = -(-(player_addr + addr_or_term) + addr_or_term);
        Weapon_cls((ENEMY_WORK*)player_addr);
        Pl_weapon_ch((ENEMY_WORK*)player_addr);

        if (StatFlag(STAT_MIRROR_MATRIX))
        {
            Mirror_weapon_cp((ENEMY_WORK*)player_addr);
        }
        Snd_sys_arms_set(G.Player.Type);
    }

    if (pSt->St_type == ST_TYPE_ITEM_GET)
    {
        Main.Bg_chg_flg = BG_CHG_NEW_CUT;
    }
    else
    {
        Main.Bg_chg_flg = BG_CHG_REDRAW;
    }
    pSt->St_type = ST_TYPE_MAIN;
    if (Inventory(pSt->Equip_item_no).Num)
    {
        G.Player.Status_flg |= STATUS_FLG_TAMA_CK;
    }

    Main.Vloop = 2;

    BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    SetGeomOffset(ASPECT_X, ASPECT_Y);
    SetGeomScreen(FOCAL_PIXELS(G.pRoom->pRcut[G.SaveData.Cut_no].ViewR));

    G.Next_cut_no = G.SaveData.Cut_no = bk_cut;
    G.pRoom->pLight = bk_light;

    Task_signal(TASK_MAIN);
    Task_exit();
}

VOID St_fade_out_set(VOID)
{
    FadeSet(0, FADE_BLEND_SUB, 6144, FADE_MASK_RGB, 1);
    St.Sub_rtn0 = ST_FADE_WAIT;
}

VOID St_fade_out_wait(VOID)
{
    ULONG fadeSt;   // nonzero once the fade has finished

    fadeSt = Fade_status(0);
    if (fadeSt != 0)
    {
        FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
        FadeAdjust(0, 0x7FFF, 255, 255, 255, NULL);
        St.Main_rtn = ST_PHASE_EXIT;
    }
}

VOID St_chenge_pl(register ULONG pl_id)
{
    // Ada and Sherry starting items, 11 rows of {Id, Num, Size} each
    static UCHAR init_item_tbl[22][3] =
    {
        // Ada
        { ITEM_03, 0x0D, 0x00 },   // 0 //
        { ITEM_20, 0x2D, 0x00 },   // 1 //
        { ITEM_35, 0x01, 0x00 },   // 2 //
        { ITEM_00, 0x00, 0x00 },   // 3 //
        { ITEM_00, 0x00, 0x00 },   // 4 //
        { ITEM_00, 0x00, 0x00 },   // 5 //
        { ITEM_00, 0x00, 0x00 },   // 6 //
        { ITEM_00, 0x00, 0x00 },   // 7 //
        { ITEM_00, 0x00, 0x00 },   // 8 //
        { ITEM_00, 0x00, 0x00 },   // 9 //
        { ITEM_87, 0x0F, 0x00 },   // 10 //
        // Sherry
        { ITEM_35, 0x01, 0x00 },   // 11 //
        { ITEM_00, 0x00, 0x00 },   // 12 //
        { ITEM_00, 0x00, 0x00 },   // 13 //
        { ITEM_00, 0x00, 0x00 },   // 14 //
        { ITEM_00, 0x00, 0x00 },   // 15 //
        { ITEM_00, 0x00, 0x00 },   // 16 //
        { ITEM_00, 0x00, 0x00 },   // 17 //
        { ITEM_00, 0x00, 0x00 },   // 18 //
        { ITEM_00, 0x00, 0x00 },   // 19 //
        { ITEM_00, 0x00, 0x00 },   // 20 //
        { ITEM_49, 0x01, 0x00 }    // 21 //
    };

    register GLOBAL* pG;
    register STATUS* pSt;
    register ULONG i;
    ULONG offset;                   // first row of init_item_tbl: 0 Ada, 11 Sherry

    pG  = &G;
    pSt = &St;
    i   = 0;

    if (pl_id >= PLD_0E && pl_id <= PLD_0F)
    {
        G.Bk_equip_no = St.Equip_item_no;
        G.Bk_item_num = G.SaveData.Max_item_num;
        Flg_on(G.SaveData.Common_flg, COMMON_FLG_127);
        offset = 11;
        if (pl_id == PLD_0E)
        {
            St.Equip_item_id = ITEM_03;
            St.Equip_item_no = 0;
            offset = 0;
        }
        else
        {
            St.Equip_item_id = ITEM_00;
            St.Equip_item_no = 0x80;
        }
        pG->SaveData.Max_item_num = 8;
        for (; i < 11; i++)
        {
            pG->Bk_item_work[i].Id   = pInventory(i).Id;
            pG->Bk_item_work[i].Num  = pInventory(i).Num;
            pG->Bk_item_work[i].Size = pInventory(i).Size;
            pInventory(i).Id   = init_item_tbl[offset + i][0];
            pInventory(i).Num  = init_item_tbl[offset + i][1];
            pInventory(i).Size = init_item_tbl[offset + i][2];
        }
    }
    else
    {
        if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_127) != 0)
        {
            do
            {
                pInventory(i).Id   = pG->Bk_item_work[i].Id;
                pInventory(i).Num  = pG->Bk_item_work[i].Num;
                pInventory(i).Size = pG->Bk_item_work[i].Size;
                i++;
            } while (i < 10);
            pG->SaveData.Max_item_num = pG->Bk_item_num;
            pSt->Equip_item_no = pG->Bk_equip_no;
            if (pSt->Equip_item_no != 0x80)
            {
                pSt->Equip_item_id = pInventory(pG->Bk_equip_no).Id;
            }
            else
            {
                pSt->Equip_item_id = ITEM_00;
            }
            pInventory(ITEM_SLOT_PERSONAL).Id = ((pl_id & 1) != 0) ? ITEM_48 : ITEM_47;
            pInventory(ITEM_SLOT_PERSONAL).Num  = 0x01;
            pInventory(ITEM_SLOT_PERSONAL).Size = 0x00;
        }
        Flg_off(G.SaveData.Common_flg, COMMON_FLG_127);
    }
}

VOID pl_tim_load(register ENEMY_WORK* pEm)
{
    register UCHAR* Buf_top;        // loaded player file
    PL_DATA_TBL* pTbl;              // offset table at the head of the player file
    ULONG* pBase;                   // TMD header in the model copy buffer
    ULONG unused_slot[6];           // unused; keeps the frame layout

    (VOID)unused_slot;

    Buf_top = (UCHAR*)ST_IMG_BUF;
    Cd_read((ULONG)Pld_no[pEm->Id], ST_IMG_BUF, CD_READ_TASK, (UCHAR*)"PLD");
    pTbl = (PL_DATA_TBL*)(Buf_top + *ST_IMG_BUF);
    pEm->Clut  = 1;
    pEm->Tpage = 0x17;
    pBase      = (ULONG*)(PL_MODEL_COPY_BUF + pTbl->Tmd_ofs);
    pEm->pTmd  = pBase + 3;
    pEm->pTmd2 = pBase + 10;
    G.Cclut  = 1;
    G.Ctpage = 0x17;
    Mapping_tim((ULONG*)(Buf_top + pTbl->Tim_ofs));
    DrawSync(0);
}

ULONG St_file_set(register ULONG file_no)
{
    register ULONG i;

    for (i = 0; i < FILE_TAG_NUM; i++)
    {
        if (G.SaveData.File_tag_bk[i] == FILE_TAG_NONE)
        {
            G.SaveData.File_tag_bk[i] = (UCHAR)file_no;
            return i;
        }
    }
    // no return statement when the tag table is full
}

VOID St_room_set(VOID)
{
    register ULONG flag;                // Map_flg bit, then Map_o_flg bit

    // first Map_flg bit of each stage; the room number is added to it
    flag = MAP_FLG_STG1;
    switch (G.SaveData.Stage_no)
    {
    case 0: break;
    case 1: flag = MAP_FLG_STG2; break;
    case 2: flag = MAP_FLG_STG3; break;
    case 3: flag = MAP_FLG_STG4; break;
    case 4: flag = MAP_FLG_STG5; break;
    case 5: flag = MAP_FLG_STG6; break;
    case 6: flag = MAP_FLG_STG7; break;
    }
    // Room_no is added before Map_flg's address is formed
    flag += G.SaveData.Room_no;
    Flg_on(G.SaveData.Map_flg, flag);
    flag = Check_map_no((ULONG)G.SaveData.Stage_no, (ULONG)G.SaveData.Room_no);
    Flg_on(&G.SaveData.Map_o_flg, flag);
}

VOID St_disp_name(register LONG x, register LONG y, register ULONG at, register ULONG id)
{
    register ULONG item_at;         // attribute nibble: Item_c_flg bit that selects the alternate name

    item_at = Item(id).Item_attribute & 0xF;
    at |= MOJI_PROPORTIONAL;
    if ((item_at != 0) && (Flg_ck(G.SaveData.Item_c_flg, item_at) != 0))
    {
        Name_disp(x, y, at, item_at + ITEM_NAME_ALT_TOP);
    }
    else
    {
        Name_disp(x, y, at, id);
    }
}

VOID Set_iwork(register ULONG no, register ULONG id, register ULONG num, register ULONG size)
{
    register GLOBAL* pG;

    pG = &G;
    pInventory(no).Id   = (UCHAR)id;
    pInventory(no).Num  = (UCHAR)num;
    pInventory(no).Size = (UCHAR)size;
}

VOID Set_iwork_num(register ULONG no, register ULONG num)
{
    register GLOBAL* pG;

    ULONG itemSize;                 // Size of slot no; 1 or 2 is a two-slot item

    pG = &G;
    itemSize = pInventory(no).Size;
    if (itemSize == 0x01)
    {
        pInventory(no + 1).Num = num;
        itemSize = pInventory(no).Size;
    }
    if (itemSize == 0x02)
    {
        pInventory(no - 1).Num = num;
    }
    pInventory(no).Num = num;
}

ULONG Check_pl_life(VOID)
{
    register ULONG now_life;
    register ULONG max_life;

    now_life = (ULONG)G.Player.Life;
    max_life = (ULONG)G.Player.Max_life;
    if (G.Player.Poison_timer == 0)
    {
        if (now_life <= (max_life >> 1))
        {
            if (now_life >= 0x29)
            {
                return PL_COND_CAUTION0;
            }
            if (now_life < 0x15)
            {
                return PL_COND_DANGER;
            }
            return PL_COND_CAUTION1;
        }
        return PL_COND_FINE;
    }
    return PL_COND_POISON;
}

ULONG Check_item_space(register ULONG id)
{
    if (id != ITEM_19)
    {
        return (ULONG)(id >= ITEM_14 && id <= ITEM_19);
    }
    return 0;
}

ULONG Check_item_mix(VOID)
{
    register STATUS* pSt;
    register ITEM_MIX_DATA* im_data;    // mix entry being tested
    register ULONG id_m;                // item id of the main cursor slot
    register ULONG id_s;                // item id of the sub cursor slot
    register ULONG mix_max;             // mix entry count of the main item
    register ULONG ctr;                 // entry index

    pSt  = &St;
    id_m = Inventory(pSt->Icursol_main).Id;
    id_s = Inventory(pSt->Icursol_sub).Id;
    ctr = 0;

    if ((pSt->Icursol_sub != pSt->Icursol_main) && (id_s != ITEM_00) && (Item(id_m).Item_mix_num != 0))
    {
        im_data  = Item(id_m).Item_mix_data;
        mix_max  = Item(id_m).Item_mix_num;
        do
        {
            if (im_data->Object_item_id == id_s)
            {
                goto found;
            }
            ctr++;
            im_data++;
        } while (ctr < mix_max);
    }
    return 0;
found:
    pSt->Mixed_id     = im_data->Result_item;
    pSt->Mixed_pix_no = im_data->Mixed_pix_no;
    return (ULONG)im_data->Mix_type;
}

LONG Search_item(register ULONG type)
{
    register ULONG ctr;             // slot index
    register ULONG rt;              // empty slots counted
    register LONG ret;              // first empty slot or -1 (type 0), else the empty count

    ctr = 0;
    rt  = 0;
    while (1)
    {
        if (Inventory(ctr).Id == ITEM_00)
        {
            if (type == 0)
            {
                ret = ctr;
                break;
            }
            rt++;
        }
        ctr++;
        if (G.SaveData.Max_item_num <= ctr)
        {
            if (type != 0)
            {
                ret = rt;
            }
            else
            {
                ret = -1;
            }
            break;
        }
    }
    return ret;
}

LONG Search_item_id(register ULONG id)
{
    register ULONG ctr;

    ctr = 0;
    do
    {
        if (Inventory(ctr).Id == id)
        {
            return (LONG)ctr;
        }
        ctr++;
    } while (ctr < G.SaveData.Max_item_num);
    return -1;
}

VOID Sort_item(VOID)
{
    register ULONG ctr;
    register GLOBAL* pG;
    register STATUS* pSt;
    LONG no;                        // first empty slot, or -1 when the list is full

    no  = Search_item(0);
    pG  = &G;
    pSt = &St;
    ctr = no + 1;

    if (no == 9)
    {
        Pix_clear(13);
        Inventory(9).Id   = ITEM_00;
        Inventory(9).Num  = 0;
        Inventory(9).Size = 0;
    }
    else if ((no >= 0) && (ctr < 10))
    {
        // move every slot after the empty one down by one
        do
        {
            // icon cell of slot n is (n >> 1) + n; written inline because a named local moves its
            // computation ahead of the first argument
            Pix_move((ctr >> 1) + ctr, ((ctr - 1) >> 1) + (ctr - 1));
            pInventory(ctr - 1).Id   = pInventory(ctr).Id;
            pInventory(ctr - 1).Num  = pInventory(ctr).Num;
            pInventory(ctr - 1).Size = pInventory(ctr).Size;
            if (pSt->Equip_item_no == ctr)
            {
                pSt->Equip_item_no--;
            }
            if (pSt->Equip_pending_no == ctr)
            {
                pSt->Equip_pending_no--;
            }
            ctr++;
        } while (ctr < pG->SaveData.Max_item_num);
        Pix_clear(((ctr - 1) >> 1) + (ctr - 1));
        pInventory(ctr - 1).Id   = ITEM_00;
        pInventory(ctr - 1).Num  = 0;
        pInventory(ctr - 1).Size = 0;
    }
}

VOID Shift_item(register ULONG type)
{
    register GLOBAL* pG;
    register STATUS* pSt;
    register ULONG i;

    pG  = &G;
    pSt = &St;

    if (type == 1)
    {
        i = pG->SaveData.Max_item_num - 2;
        do
        {
            i--;
            pInventory(i + 2).Id   = pInventory(i).Id;
            pInventory(i + 2).Num  = pInventory(i).Num;
            pInventory(i + 2).Size = pInventory(i).Size;
            Pix_move((i >> 1) + i, (i >> 1) + i + 3);
        } while (i != 0);
        if (((LONG)(ULONG)pSt->Equip_item_no < (LONG)(pG->SaveData.Max_item_num - 2)) && (pSt->Equip_item_no != 0x80))
        {
            pSt->Equip_item_no += 0x02;
            return;
        }
        goto fin;
    }
    else
    {
        i = 0;
        do
        {
            ULONG base = (i >> 1) + i;   // icon cell of slot i
            pInventory(i).Id   = pInventory(i + 2).Id;
            pInventory(i).Num  = pInventory(i + 2).Num;
            pInventory(i).Size = pInventory(i + 2).Size;
            Pix_move(base + 3, base);
            i++;
        } while (i < pG->SaveData.Max_item_num - 2);
        Set_iwork(pG->SaveData.Max_item_num - 1, ITEM_00, 0, 0);
        Pix_clear(0xB);
        Set_iwork(pG->SaveData.Max_item_num - 2, ITEM_00, 0, 0);
        Pix_clear(0xC);
        if ((pSt->Equip_item_no < 2) || (pSt->Equip_item_no == 0x80))
        {
fin:
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = ITEM_00;
        }
        else
        {
            pSt->Equip_item_no -= 0x02;
        }
    }
}

VOID Set_item(register ULONG id, register ULONG num, register ULONG* adr)
{
    register ULONG work_no;         // first empty slot
    register ULONG set_no;          // icon cell
    ULONG* data_adr;                // icon image uploaded into the cell

    work_no = Search_item(0);
    if ((id != ITEM_19) && (id >= ITEM_14 && id <= ITEM_19))
    {
        Shift_item(1);
        Set_iwork(0, id, num, 1);
        Pix_trans(0, adr);
        Set_iwork(1, id, num, 2);
        set_no = 1;
        data_adr = adr + 300;
    }
    else
    {
        Set_iwork(work_no, id, num, 0);
        set_no = work_no >> 1;
        set_no += work_no;
        data_adr = adr;
    }
    Pix_trans(set_no, data_adr);
}

VOID Pix_trans(register ULONG set_no, register ULONG* data_addr)
{
    auto RECT rect;                     // VRAM rectangle of the icon cell

    rect.w = 0x14;
    rect.h = 0x1E;
    rect.x = (SHORT)(((set_no % 3) * 0x28 - 0x80) >> 1) + 0x2C0;
    rect.y = (set_no / 3) * 0x1E + 0x100;
    LoadImage(&rect, data_addr);
    DrawSync(0);
}

VOID Pix_trans_pl(register ULONG set_no, register ULONG id, register ULONG* data_addr)
{
    auto RECT rect;                     // VRAM rectangle of the icon cell

    rect.w = 0x14;
    rect.h = 0x1E;
    rect.x = (SHORT)(((set_no % 3) * 0x28 - 0x80) >> 1) + 0x200;
    rect.y = (set_no / 3) * 0x1E + 0x100;
    LoadImage(&rect, data_addr);
    DrawSync(0);
    if ((id != ITEM_19) && (id >= ITEM_14 && id <= ITEM_19))
    {
        rect.x = (SHORT)((((set_no + 1) % 3) * 0x28 - 0x80) >> 1) + 0x200;
        rect.y = ((set_no + 1) / 3) * 0x1E + 0x100;
        LoadImage(&rect, data_addr);
        DrawSync(0);
        LoadImage(&rect, data_addr + 0x64C8);
        DrawSync(0);
    }
}

VOID Pix_move(register ULONG base, register ULONG object)
{
    auto RECT rect;                     // VRAM rectangle of the icon cell

    rect.w = 0x14;
    rect.h = 0x1E;
    rect.x = (SHORT)(((base % 3) * 0x28 - 0x80) >> 1) + 0x2C0;
    rect.y = (base / 3) * 0x1E + 0x100;
    {
        ULONG dst_x = (object % 3) * 0x28;   // column offset (0, 40 or 80); VRAM x is 0x2C0 + (dst_x - 128) / 2
        ULONG dst_y = 0x100 + 0x1E * (object / 3);   // VRAM y of the cell row
        MoveImage(&rect, 0x2C0 + (dst_x - 0x80 >> 1), dst_y);
    }
    DrawSync(0);
}

VOID Pix_clear(register ULONG set_no)
{
    auto ULONG dst_x;                   // column offset (0, 40 or 80), before conversion to VRAM x
    auto ULONG dst_y;                   // VRAM y of the cleared cell
    auto ULONG x = 0x102A8;             // source block x; rect.x keeps the low halfword, 0x2A8

    auto RECT rect;                     // VRAM rectangle of the icon cell
    rect.x = x;
    rect.y = 0x100;
    rect.w = 0x14;
    dst_x = (set_no % 3) * 0x28;
    rect.h = 0x1E;
    dst_y = 0x100 + 0x1E * (set_no / 3);
    MoveImage(&rect, 0x2C0 + (dst_x - 0x80 >> 1), dst_y);
    DrawSync(0);
}

VOID St_pltex_operation(register ULONG type)
{
    auto RECT rect;                     // VRAM rectangle of the player texture region

    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    if (type != 0)
    {
        LoadImage(&rect, ST_PLTEX_BUF);
    }
    else
    {
        StoreImage(&rect, ST_PLTEX_BUF);
    }
    DrawSync(0);
}

ULONG Tama_ck_i(register ULONG id)
{
    ULONG equip_no;                 // equipped slot, 0x80 for none

    if ((id == ITEM_18) && (Flg_ck(&G.SaveData.Weapon_mugen, ITEM_18) != 0))
    {
        G.Status_flg |= STAT_INF_WEAPON_USED;
    }
    if ((id == ITEM_15) && (Inventory(St.Equip_item_no).Num == 0xFF))
    {
        G.Status_flg |= STAT_INF_WEAPON_USED;
        return 1;
    }
    if ((id == ITEM_17) && (Inventory(St.Equip_item_no).Num == 0xFF))
    {
        G.Status_flg |= STAT_INF_WEAPON_USED;
        return 1;
    }

    equip_no = St.Equip_item_no;
    if ((equip_no != 0x80) && (Flg_ck(&G.SaveData.Weapon_mugen, id) != 0))
    {
        return 1;
    }

    equip_no = 0x80;
    if (id == ITEM_14)
    {
        return (St.Equip_item_no != 0x80) && (Inventory(St.Equip_item_no).Num >= 3);
    }
    return (St.Equip_item_no != equip_no) && (Inventory(St.Equip_item_no).Num != 0);
}

ULONG Tama_decrease_i(register ULONG id, register ULONG flag)
{
    register ULONG item_no;         // equipped slot
    register ULONG num;             // rounds in the equipped slot

    item_no = St.Equip_item_no;
    num     = Inventory(item_no).Num;

    if (Flg_ck(&G.SaveData.Weapon_mugen, id) != 0)
    {
        return 1;
    }

    if (num != 0xFF)
    {
        if ((id == ITEM_15) || (id == ITEM_18))
        {
            St.Machinegun_trg++;
            if ((SHORT)St.Machinegun_trg < 8)
            {
                return 1;
            }
            St.Machinegun_trg = 0;
            if (num == 0)
            {
                return 0;
            }
            num--;
            Set_iwork_num(item_no, num);
        }
        if (id == ITEM_16)
        {
            St.Machinegun_trg++;
            if ((SHORT)St.Machinegun_trg < 8)
            {
                return 1;
            }
            St.Machinegun_trg = 0;
            if (num == 0)
            {
                return 0;
            }
            num--;
            Set_iwork_num(item_no, num);
        }
        if (id == ITEM_14)
        {
            if (flag != 0)
            {
                num -= 2;
            }
            else
            {
                num--;
            }
            Set_iwork_num(item_no, num);
        }
        else
        {
            if (num == 0)
            {
                return 0;
            }
            Set_iwork_num(item_no, num - 1);
        }
    }
    return 1;
}

LONG Tama_reload_ck(VOID)
{
    register ITEM_MIX_DATA* tbl_ptr;    // mix entry of the equipped weapon, its ammo item

    LONG itemIdx;                       // ammo item slot, or -1
    tbl_ptr = Item(Inventory(St.Equip_item_no).Id).Item_mix_data;
    itemIdx   = Search_item_id((ULONG)tbl_ptr->Object_item_id);
    if (St.Equip_item_id != ITEM_17)
    {
        return (itemIdx >= 0);
    }
    return 0;
}

VOID Tama_reload(VOID)
{
    UCHAR weaponId;                     // item id of the equipped weapon
    ULONG num;                          // magazine size, then the rounds moved
    UCHAR haveNum;                      // rounds held by the ammo item
    LONG itemIdx;                       // ammo item slot

    weaponId = Inventory(St.Equip_item_no).Id;
    num      = Item(weaponId).Item_max;
    itemIdx  = Search_item_id((ULONG)Item(weaponId).Item_mix_data->Object_item_id);
    haveNum  = Inventory(itemIdx).Num;
    if (num < haveNum)
    {
        Inventory(itemIdx).Num = haveNum - num;
    }
    else
    {
        num = haveNum;
        Inventory(itemIdx).Id = ITEM_00;
        Sort_item();
    }
    Set_iwork_num((ULONG)St.Equip_item_no, Inventory(St.Equip_item_no).Num + num);
}

VOID Check_cursol_distance(register ULONG type)
{
    register STATUS* pSt = &St;
    register ULONG size;            // Size of a cursor slot, then reused for a cursor index and row offset

    if (type)
    {
        type = St.Icursol_sub;
        size = Inventory(type).Size;

        if (St.Icursol_main & 1)
        {
            if (size)
            {
                St.Add_cp_x0 = -2;
            }
            else if (!(type & 1))
            {
                St.Add_cp_x0 = -4;
            }
            else
            {
                St.Add_cp_x0 = 0;
            }
        }
        else
        {
            if (size)
            {
                St.Add_cp_x0 = 2;
            }
            else if (type & 1)
            {
                St.Add_cp_x0 = 4;
            }
            else
            {
                St.Add_cp_x0 = 0;
            }
        }

        size = pSt->Icursol_main;
        type = pSt->Icursol_sub;
        do
        {
        } while (0);   // scheduling barrier: keeps the two cursor loads above in source order

        size = ((type >> 1) - (size >> 1)) * 3;
        pSt->Add_cp_y0 = size;
    }
    else
    {
        size = Inventory(St.Icursol_main).Size;

        if (St.Icursol_main & 1)
        {
            if (size)
            {
                if (St.Icursol_sub & 1)
                {
                    St.Add_cp_x1 = -2;
                }
                else
                {
                    St.Add_cp_x1 = 2;
                }
            }
            else
            {
                if (St.Icursol_sub & 1)
                {
                    St.Add_cp_x1 = 0;
                }
                else
                {
                    St.Add_cp_x1 = 4;
                }
            }
        }
        else
        {
            if (size)
            {
                if (St.Icursol_sub & 1)
                {
                    St.Add_cp_x1 = -2;
                }
                else
                {
                    St.Add_cp_x1 = 2;
                }
            }
            else
            {
                if (St.Icursol_sub & 1)
                {
                    St.Add_cp_x1 = -4;
                }
                else
                {
                    St.Add_cp_x1 = 0;
                }
            }
        }

        type = pSt->Icursol_main;
        size = pSt->Icursol_sub;
        pSt->Add_cp_y1 = ((type >> 1) - (size >> 1)) * 3;
    }
}

