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

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "STATUS.H"
#include "CD.H"
#include "EM_SUB.H"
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
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\MEM_MAP.H"
#include "DEF\PAD_DEF.H"

UCHAR bk_cut;               // camera-cut index saved while the status screen is up, restored by St_exit
STATUS St;                  // status-screen state: equipment, cursors, task sub-state
LIGHT_CUT_DATA* bk_light;   // room light-cut pointer saved while the status screen is up

VOID Status_init(VOID)
{
    // starting item lists: 11 entries of 3 bytes (Id, Num, Size) per character, packed into one array
    // (33-byte rows, no padding) and indexed by Status_init as character slot * 11
    static UCHAR init_item_tbl[88][3] =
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

    register STATUS* pSt;           // local alias for the global St state
    register ITEM_WORK* i_work;     // item slot array being filled (Item_work, then Item_boxwork)
    register ULONG i;               // countdown index over the slots being filled
    register ULONG tblBase;         // first row of init_item_tbl for the selected starting item set

    i_work = G.SaveData.Item_work;
    i = 11;
    tblBase = 0;
    pSt = &St;

    // Extreme Battle selects the item set by Player_life; otherwise STAT_PLAYER and Player.Id select it
    if (G.System_flg & SYS_EX_BATTLE)
    {
        switch (G.SaveData.Player_life)
        {
        case 0:
            tblBase = 44;
            break;
        case 1:
            tblBase = 55;
            break;
        case 2:
            tblBase = 66;
            break;
        case 3:
            tblBase = 77;
            break;
        }
    }
    else
    {
        tblBase = (G.Status_flg & STAT_PLAYER) ? 11 : 0;
        if (G.Player.Id == 12)
        {
            tblBase = 22;
        }
        if (G.Player.Id == 13)
        {
            tblBase = 33;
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

    if (G.System_flg & SYS_EX_BATTLE)
    {
        if (G.SaveData.Player_life >= 2)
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

    if (G.System_flg & SYS_ARRANGE)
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
    Flg_off(G.SaveData.Common_flg, COMMON_FLG_BURST_OFF);

    i = FILE_TAG_NUM;
    do
    {
        i--;
        G.SaveData.File_tag_bk[i] = FILE_TAG_NONE;
    } while (i);

    if (G.System_flg & SYS_EX_BATTLE)
    {
        i_work[2].Id = ITEM_01;
        i_work[2].Num = 1;
        i_work[2].Size = 0;
    }

    // easy mode: with SYS_ENDING and STAT_SCENARIO_B both clear, puts one File_data entry in the file list;
    // then sets inventory slot 3 (ITEM_20 x 120) and item-box slots 1..3 (ITEM_35)
    if (G.Status_flg & STAT_EASY_MODE)
    {
        if (!(G.System_flg & SYS_ENDING) && !(G.Status_flg & STAT_SCENARIO_B))
        {
#ifdef DISC2
            // Page_max of File_data[FILE_NO_ROOKIE_2] is set to 1; Back_h is not written
            File_data[FILE_NO_ROOKIE_2].Page_max = 0x0001;
            G.SaveData.File_tag_bk[0] = FILE_NO_ROOKIE_2;
#else
            // Page_max of File_data[FILE_NO_ROOKIE_1] is set to 1; Back_h is not written
            File_data[FILE_NO_ROOKIE_1].Page_max = 0x0001;
            G.SaveData.File_tag_bk[0] = FILE_NO_ROOKIE_1;
#endif
        }
        G.SaveData.Item_work[3].Id = ITEM_20;
        G.SaveData.Item_work[3].Num = 120;
        G.SaveData.Item_work[3].Size = 0;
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

    if (G.System_flg & SYS_ARRANGE)
    {
        G.SaveData.Item_work[3].Id = ITEM_00;
        G.SaveData.Item_work[3].Num = 0;
        G.SaveData.Item_work[3].Size = 0;
        i_work[0].Id = ITEM_18;
        i_work[0].Num = 0xFF;
        i_work[0].Size = 3;
        i_work[4].Id = ITEM_17;
        i_work[4].Num = 0xFF;
        i_work[4].Size = 3;
        i_work[5].Id = ITEM_01;
        i_work[5].Num = 1;
        i_work[5].Size = 0;
        if (G.Status_flg & STAT_PLAYER)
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
    register STATUS* pSt;           // local alias for the global St state
    register ULONG i;               // countdown index over the slots / draw modes being initialised

    MAP_DATA* pMapData;             // map screen layout entries of the map being rearranged
    ITEM_WORK* pItem;               // the Item_work slots whose icons are uploaded

    i = 10;
    pSt = &St;
    pItem = G.SaveData.Item_work;

    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        switch (G.SaveData.Player_life)
        {
#ifdef DISC2
        case 0:
        case 2:
            Cd_read(ST0_TIM, ST_IMG_BUF, 0, (UCHAR*)"ST0");
            break;
        case 1:
            Cd_read(ST1_TIM, ST_IMG_BUF, 0, (UCHAR*)"ST1");
            break;
#else
        case 0:
            Cd_read(ST0_TIM, ST_IMG_BUF, 0, (UCHAR*)"ST0");
            break;
        case 1:
            Cd_read(ST1_TIM, ST_IMG_BUF, 0, (UCHAR*)"ST1");
            break;
        case 2:
            Cd_read(ST0_TIM, ST_IMG_BUF, 0, (UCHAR*)"ST0");
            break;
#endif
        case 3:
            Cd_read(ST1__TIM, ST_IMG_BUF, 0, (UCHAR*)"ST1");
            break;
        }
    }
    else
    {
#ifdef DISC2
        Cd_read(ST1_TIM, ST_IMG_BUF, 0, (UCHAR*)"ST1");
#else
        Cd_read(ST0_TIM, ST_IMG_BUF, 0, (UCHAR*)"ST0");
#endif
    }

    Set_Ctpage(26, 4);
    Mapping_tim(ST_IMG_BUF);
    Set_Ctpage(27, 10);
    Mapping_tim(ST_TIM_BUF2);
    Cd_read(ITEMALL_PIX, ST_IMG_BUF, 0, (UCHAR*)"ITEM ALL");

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

    // St.Dmode slots 14..17, tpage 0x9A; slot 18 follows with tpage 0x97 and slots 21..23 with 0xB7, 0x17
    // and 0x1B (slots 19 and 20 are not set here)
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

    pSt->St_type        = ST_TYPE_MAIN;
    pSt->Machinegun_trg = 0;
    pSt->Pl_chenge_flg  = 0;
    pSt->dm00 = 0;
    pSt->Equip_pending_flg = 0;
    pSt->Main_rtn = 0;
    pSt->Sub_rtn0 = 0;
    pSt->Sub_rtn1 = 0;
    pSt->Sub_rtn2 = 0;
    pSt->Sub_rtn3 = 0;
    pSt->Sub_rtn4 = 0;
    pSt->Sub_rtn5 = 0;
    pSt->Sub_rtn6 = 0;

    if (G.SaveData.Item_work[pSt->Equip_item_no].Num != 0)
    {
        G.Player.Status_flg |= STATUS_FLG_TAMA_CK;
    }
#ifndef LOCALE_JA_JP
    if (G.SaveData.Key_idx != 0x02)
    {
        Flg_on(&G.SaveData.Weapon_mugen, MUGEN_MANUAL_AIM_NO);
    }
#endif
    if ((G.Status_flg & STAT_SCENARIO_B) != 0)
    {
        Map_info[0x11].pMap_data[4].W = 44;
    }
    else
    {
        Map_info[0x11].pMap_data[4].W = 95;
    }

#ifdef DISC2
    if (((G.System_flg & SYS_EX_BATTLE) != 0) || ((G.Status_flg & (STAT_SPECIAL_RUN | STAT_SCENARIO_B)) != 0))
#else
    if (((G.Status_flg & STAT_SPECIAL_RUN) != 0) || ((G.System_flg & SYS_EX_BATTLE) != 0))
#endif
    {
        pMapData = Map_info[6].pMap_data;
#ifdef DISC2
        pMapData[8].U = 48;
        pMapData[8].V = 72;
        pMapData[8].W = 40;
        pMapData[8].H = 33;
        pMapData[8].C_pos_x = 103;
        pMapData[8].C_pos_y = 103;
#endif
        if ((G.System_flg & SYS_ENDING) == 0)
        {
            Flg_on(G.SaveData.Map_c_flg + 1, 4);
        }
        pMapData[0].Pl1_flg = 0;
        pMapData[1].Pl1_flg = 0;
        pMapData[2].Pl1_flg = 0;
        pMapData[9].Pl1_flg = 0;
        pMapData = Map_info[5].pMap_data;
        pMapData[1].Pl1_flg  = 0;
        pMapData[9].Pl1_flg  = 0;
        pMapData[10].Pl1_flg = 0;
    }
    else
    {
        MAP_DATA* pMapData;    // separate local from the pMapData of the then-arm
        pMapData = Map_info[6].pMap_data;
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
        pMapData = Map_info[5].pMap_data;
        pMapData[1].Pl1_flg  = 0x01;
        pMapData[9].Pl1_flg  = 0x01;
        pMapData[10].Pl1_flg = 0x01;
    }
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        if ((G.System_flg & SYS_ENDING) == 0)
        {
            Flg_on(G.SaveData.Map_c_flg + 1, 1);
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
    // light set used while the status screen is up
    static LIGHT_CUT_DATA st_light =
    {
        2, { 0, 0, 0 },
        { { 240, 240, 240 }, { 240, 240, 240 }, { 240, 240, 240 } },
        { 73, 73, 73 },
        { { -240, 1130, 3330 }, { -1500, -8000, 3000 }, { -1500, -8000, 3000 } },
        { 4800, 3000, 0 }
    };
    register STATUS* pSt;           // local alias for the global St state
    register ULONG i;               // item slot / item id loop index
    register GLOBAL* pG;            // local alias for the global G state; base of the item slot loop: the slot offsets in G exceed 32767
    UCHAR* pNumCol;                 // Item_num_col of the item being updated; advances 8 bytes (one Item_data_tbl entry) per step

    pSt = &St;
    pG = &G;

    Task_suspend(0);
    Bg_set_mode(BG_MODE_CLEAR, RGB(8, 8, 32));
    Pad_rep_set(PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, PAD_REP_TIME(10, 6));
    SetGeomScreen(0xD0);
    Main.Vloop = 0;

    if (St.Pl_chenge_flg != 0)
    {
        Cd_read(ITEMALL_PIX, ST_IMG_BUF, 0, (UCHAR*)"ITEM ALL");
        i = 10;
        do
        {
            i--;
            if (pG->SaveData.Item_work[i].Size == 0x02)
            {
                Pix_trans((i >> 1) + i, ST_IMG_BUF + (pG->SaveData.Item_work[i].Id + 0x56) * 300);
            }
            else
            {
                Pix_trans((i >> 1) + i, ST_IMG_BUF + pG->SaveData.Item_work[i].Id * 300);
            }
        } while (i != 0);
        pSt->Pl_chenge_flg = 0;
    }

    if (Flg_ck(G.SaveData.Item_flg, 0x3F) != 0)
    {
        G.SaveData.Max_item_num = 10;
    }
#ifdef DISC2
    // no scenario-flag grant of the extra-slot item on this disc
#else
    if (Flg_ck(G.SaveData.Scenario_flg, SCENARIO_FLG_LIGHTER) != 0)
    {
        G.SaveData.Item_work[10].Id = ITEM_47;
    }
#endif

    i = ITEM_01;
    pNumCol = &Item_data_tbl[ITEM_01].Item_num_col;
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

    pSt->Main_rtn    = 0;
    pSt->Sub_rtn0    = 0;
    pSt->Sub_rtn1    = 0;
    pSt->Sub_rtn2    = 0;
    pSt->Sub_rtn3    = 0;
    pSt->Sub_rtn4    = 0;
    pSt->Sub_rtn5    = 0;
    pSt->Sub_rtn6    = 0;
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
    register STATUS* pSt;               // local alias for the global St state
    ULONG addr_or_term;                 // address of G.Player.Type, then the term that identity (d) cancels
    ULONG old_type;                     // G.Player.Type before the equipment change
    ULONG new_type;                     // old_type with the item bits cleared
    ULONG new_equip_id;                 // St.Equip_item_id, the id now equipped
    ULONG player_addr;                  // address of G.Player
    UCHAR equipId;                      // St.Equip_item_id before the key-item block clears it
    UCHAR equipNo;                      // St.Equip_item_no before the key-item block sets it to 0x80

    pSt = &St;

    St_pltex_operation(1);

    // key-item use: the equipment in the slot is kept in the pending fields (Equip_pending_no and
    // Equip_pending_id), the slot is cleared, and Equip_pending_flg is set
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

    // equipment change. Identity expressions (a) to (d) below evaluate to their operands (unsigned long
    // arithmetic; the terms cancel), so they change no stored value, call or call argument, but they do
    // change the emitted code and must be kept exactly as written
    if (pSt->Equip_item_id_old != pSt->Equip_item_id)
    {
        addr_or_term = (ULONG)&G.Player.Type;
        do
        {
            old_type = *(USHORT*)addr_or_term;
            // St.Equip_item_id, read at the address that identity (a) gives (&pSt->Equip_item_id)
            new_equip_id = *(UCHAR*)(-(-((ULONG)&pSt->Equip_item_id + old_type) + old_type));
            do
            {
                // identity (b)
                new_equip_id = -(-(new_equip_id + 256UL) + 256UL);
                // clear the item bits
                new_type = old_type & 0xF000;
            } while (0);
        } while (0);
        // identity (c)
        new_type = -(-(new_type + 256UL) + 256UL);
        *(USHORT*)addr_or_term = new_type;
        // a non-zero equipped item id ORs the item's Id (from Item_work) into Type
        if (new_equip_id)
        {
            *(USHORT*)addr_or_term |= G.SaveData.Item_work[pSt->Equip_item_no].Id;
        }

        // identity (d) cancels the equip id and leaves &G.Player
        addr_or_term = new_equip_id;
        player_addr = (ULONG)&G.Player;
        player_addr = -(-(player_addr + addr_or_term) + addr_or_term);
        Weapon_cls((ENEMY_WORK*)player_addr);
        Pl_weapon_ch((ENEMY_WORK*)player_addr);

        if (G.Status_flg & STAT_MIRROR_MATRIX)
        {
            Mirror_weapon_cp((ENEMY_WORK*)player_addr);
        }
        // the bare void cast is required: it passes the full 16-bit Type, which the SND.H prototype would
        // narrow to UCHAR
        ((void (*)(UINT))Snd_sys_arms_set)(G.Player.Type);
    }

    // Bg_chg_flg is 1 after an item or file pickup and 2 otherwise
    if (pSt->St_type == ST_TYPE_ITEM_GET)
    {
        Main.Bg_chg_flg = 1;
    }
    else
    {
        Main.Bg_chg_flg = 2;
    }
    pSt->St_type = ST_TYPE_MAIN;
    if (G.SaveData.Item_work[pSt->Equip_item_no].Num)
    {
        G.Player.Status_flg |= STATUS_FLG_TAMA_CK;
    }

    Main.Vloop = 2;

    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    SetGeomOffset(0xA0, 0x78);
    SetGeomScreen(G.pRoom->pRcut[G.SaveData.Cut_no].ViewR >> 7);

    // Cut_no and Next_cut_no both take the byte bk_cut
    G.Next_cut_no = G.SaveData.Cut_no = bk_cut;
    G.pRoom->pLight = bk_light;

    Task_signal(0);
    Task_exit();
}

VOID St_fade_out_set(VOID)
{
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x1800, FADE_MASK_RGB, 1);
    St.Sub_rtn0 = 0x01;
}

VOID St_fade_out_wait(VOID)
{
    ULONG fadeSt;   // result of Fade_status(0); nonzero once the fade-out has finished

    fadeSt = Fade_status(0);
    if (fadeSt != 0)
    {
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
        Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), NULL);
        St.Main_rtn = 0x02;
    }
}

VOID St_chenge_pl(register ULONG pl_id)
{
    // the Ada and Sherry starting lists, one packed array indexed by St_chenge_pl across both lists (offset 0 or 11)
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

    register GLOBAL* pG;            // local alias for the global G state
    register STATUS* pSt;           // local alias for the global St state
    register ULONG i;               // item slot index
    ULONG offset;                   // first row of init_item_tbl for the new player (0 Ada, 11 Sherry)

    pG  = &G;
    pSt = &St;
    i   = 0;

    if (pl_id >= 0xE && pl_id <= 0xF)
    {
        G.Bk_equip_no = St.Equip_item_no;
        G.Bk_item_num = G.SaveData.Max_item_num;
        Flg_on(G.SaveData.Common_flg, COMMON_FLG_ITEM_BACKUP);
        offset = 11;
        if (pl_id == 0xE)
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
            pG->Bk_item_work[i].Id   = pG->SaveData.Item_work[i].Id;
            pG->Bk_item_work[i].Num  = pG->SaveData.Item_work[i].Num;
            pG->Bk_item_work[i].Size = pG->SaveData.Item_work[i].Size;
            pG->SaveData.Item_work[i].Id   = init_item_tbl[offset + i][0];
            pG->SaveData.Item_work[i].Num  = init_item_tbl[offset + i][1];
            pG->SaveData.Item_work[i].Size = init_item_tbl[offset + i][2];
        }
    }
    else
    {
        if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_ITEM_BACKUP) != 0)
        {
            do
            {
                pG->SaveData.Item_work[i].Id   = pG->Bk_item_work[i].Id;
                pG->SaveData.Item_work[i].Num  = pG->Bk_item_work[i].Num;
                pG->SaveData.Item_work[i].Size = pG->Bk_item_work[i].Size;
                i++;
            } while (i < 10);
            pG->SaveData.Max_item_num = pG->Bk_item_num;
            pSt->Equip_item_no = pG->Bk_equip_no;
            if (pSt->Equip_item_no != 0x80)
            {
                pSt->Equip_item_id = pG->SaveData.Item_work[pG->Bk_equip_no].Id;
            }
            else
            {
                pSt->Equip_item_id = ITEM_00;
            }
            pG->SaveData.Item_work[10].Id = ((pl_id & 1) != 0) ? ITEM_48 : ITEM_47;
            pG->SaveData.Item_work[10].Num  = 0x01;
            pG->SaveData.Item_work[10].Size = 0x00;
        }
        Flg_off(G.SaveData.Common_flg, COMMON_FLG_ITEM_BACKUP);
    }
}

VOID pl_tim_load(register ENEMY_WORK* pEm)
{
    register UCHAR* Buf_top;        // start of the loaded player file
    PL_DATA_TBL* pTbl;              // offset table at the head of the player file
    ULONG* pBase;                   // TMD header inside the model copy buffer
    ULONG unused_slot[6];               // 24-byte block of the frame, never touched

    (VOID)unused_slot;

    Buf_top = (UCHAR*)ST_IMG_BUF;
    Cd_read((ULONG)Pld_no[pEm->Id], ST_IMG_BUF, 1, (UCHAR*)"PLD");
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
    register ULONG i;               // index into File_tag_bk

    for (i = 0; i < FILE_TAG_NUM; i++)
    {
        if (G.SaveData.File_tag_bk[i] == FILE_TAG_NONE)
        {
            G.SaveData.File_tag_bk[i] = (UCHAR)file_no;
            return i;
        }
    }
    // falls through with no return statement when the tag table is full: the return value is not set by the source
}

VOID St_room_set(VOID)
{
    register ULONG flag;                // bit number handed to both Flg_on calls below

    // first Map_flg bit of each stage; the room number is added to it
    flag = 0;
    switch (G.SaveData.Stage_no)
    {
    case 0: break;
    case 1: flag = 0x1E; break;
    case 2: flag = 0x3A; break;
    case 3: flag = 0x48; break;
    case 4: flag = 0x59; break;
    case 5: flag = 99; break;
    case 6: flag = 0x7B; break;
    }
    // Room_no is added before Map_flg's address is formed
    flag += G.SaveData.Room_no;
    Flg_on(G.SaveData.Map_flg, flag);
    flag = Check_map_no((ULONG)G.SaveData.Stage_no, (ULONG)G.SaveData.Room_no);
    Flg_on(&G.SaveData.Map_o_flg, flag);
}

VOID St_disp_name(register LONG x, register LONG y, register ULONG at, register ULONG id)
{
    register ULONG item_at;         // item attribute nibble: selects an alternate name once its Item_c_flg bit is set

    item_at = Item_data_tbl[id].Item_attribute & 0xF;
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
    register GLOBAL* pG;            // local alias for the global G state

    pG = &G;
    pG->SaveData.Item_work[no].Id   = (UCHAR)id;
    pG->SaveData.Item_work[no].Num  = (UCHAR)num;
    pG->SaveData.Item_work[no].Size = (UCHAR)size;
}

VOID Set_iwork_num(register ULONG no, register ULONG num)
{
    register GLOBAL* pG;            // local alias for the global G state

    ULONG itemSize;                 // Size of the slot being written (1 or 2: the item occupies two slots)

    pG = &G;
    itemSize = pG->SaveData.Item_work[no].Size;
    if (itemSize == 0x01)
    {
        pG->SaveData.Item_work[no + 1].Num = num;
        itemSize = pG->SaveData.Item_work[no].Size;
    }
    if (itemSize == 0x02)
    {
        pG->SaveData.Item_work[no - 1].Num = num;
    }
    pG->SaveData.Item_work[no].Num = num;
}

ULONG Check_pl_life(VOID)
{
    register ULONG now_life;        // current player Life
    register ULONG max_life;        // player Max_life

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
    register STATUS* pSt;               // local alias for the global St state
    register ITEM_MIX_DATA* im_data;    // mix entry of the main item being compared against the sub item
    register ULONG id_m;                // item id in the main cursor slot
    register ULONG id_s;                // item id in the sub cursor slot
    register ULONG mix_max;             // number of mix entries of the main item
    register ULONG ctr;                 // index of the mix entry being tested

    pSt  = &St;
    id_m = G.SaveData.Item_work[pSt->Icursol_main].Id;
    id_s = G.SaveData.Item_work[pSt->Icursol_sub].Id;
    ctr = 0;

    if ((pSt->Icursol_sub != pSt->Icursol_main) && (id_s != ITEM_00) && (Item_data_tbl[id_m].Item_mix_num != 0))
    {
        im_data  = Item_data_tbl[id_m].Item_mix_data;
        mix_max  = Item_data_tbl[id_m].Item_mix_num;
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
    register ULONG rt;              // number of empty slots counted so far
    register LONG ret;              // result: first empty slot or -1 (type 0), else the empty-slot count

    ctr = 0;
    rt  = 0;
    while (1)
    {
        if (G.SaveData.Item_work[ctr].Id == ITEM_00)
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
    register ULONG ctr;  // item slot index being tested

    ctr = 0;
    do
    {
        if (G.SaveData.Item_work[ctr].Id == id)
        {
            return (LONG)ctr;
        }
        ctr++;
    } while (ctr < G.SaveData.Max_item_num);
    return -1;
}

VOID Sort_item(VOID)
{
    register ULONG ctr;  // item slot index
    register GLOBAL* pG;            // local alias for the global G state
    register STATUS* pSt;           // local alias for the global St state
    LONG no;                        // first empty slot, or -1 when the list is full

    no  = Search_item(0);
    pG  = &G;
    pSt = &St;
    ctr = no + 1;

    if (no == 9)
    {
        Pix_clear(13);
        G.SaveData.Item_work[9].Id   = ITEM_00;
        G.SaveData.Item_work[9].Num  = 0;
        G.SaveData.Item_work[9].Size = 0;
    }
    else if ((no >= 0) && (ctr < 10))
    {
        // move every slot after the empty one down by one
        do
        {
            // the Pix index of item slot n is (n >> 1) + n, as in Set_item; written inline because a
            // named local moves its computation ahead of the first argument
            Pix_move((ctr >> 1) + ctr, ((ctr - 1) >> 1) + (ctr - 1));
            pG->SaveData.Item_work[ctr - 1].Id   = pG->SaveData.Item_work[ctr].Id;
            pG->SaveData.Item_work[ctr - 1].Num  = pG->SaveData.Item_work[ctr].Num;
            pG->SaveData.Item_work[ctr - 1].Size = pG->SaveData.Item_work[ctr].Size;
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
        pG->SaveData.Item_work[ctr - 1].Id   = ITEM_00;
        pG->SaveData.Item_work[ctr - 1].Num  = 0;
        pG->SaveData.Item_work[ctr - 1].Size = 0;
    }
}

VOID Shift_item(register ULONG type)
{
    register GLOBAL* pG;            // local alias for the global G state
    register STATUS* pSt;           // local alias for the global St state
    register ULONG i;               // item slot index

    pG  = &G;
    pSt = &St;

    if (type == 1)
    {
        i = pG->SaveData.Max_item_num - 2;
        do
        {
            i--;
            pG->SaveData.Item_work[i + 2].Id   = pG->SaveData.Item_work[i].Id;
            pG->SaveData.Item_work[i + 2].Num  = pG->SaveData.Item_work[i].Num;
            pG->SaveData.Item_work[i + 2].Size = pG->SaveData.Item_work[i].Size;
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
            ULONG base = (i >> 1) + i;   // image cell index passed to Pix_move (cells are 3 per slot pair)
            pG->SaveData.Item_work[i].Id   = pG->SaveData.Item_work[i + 2].Id;
            pG->SaveData.Item_work[i].Num  = pG->SaveData.Item_work[i + 2].Num;
            pG->SaveData.Item_work[i].Size = pG->SaveData.Item_work[i + 2].Size;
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
    register ULONG set_no;          // icon cell index of the slot being set
    ULONG* data_adr;                // icon pixel data uploaded into the cell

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
        ULONG dst_y = 0x100 + 0x1E * (object / 3);   // destination Y in VRAM pixels (row of the item image grid)
        MoveImage(&rect, 0x2C0 + (dst_x - 0x80 >> 1), dst_y);
    }
    DrawSync(0);
}

VOID Pix_clear(register ULONG set_no)
{
    auto ULONG dst_x;                   // column offset (0, 40 or 80) of the cleared cell, before conversion to VRAM x
    auto ULONG dst_y;                   // destination y of the cleared cell
    auto ULONG x = 0x102A8;                 // x of the source pixel block; rect.x keeps the low halfword, 0x2A8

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
    ULONG equip_no;                 // equipped slot number, or 0x80 for none

    if ((id == ITEM_18) && (Flg_ck(&G.SaveData.Weapon_mugen, ITEM_18) != 0))
    {
        G.Status_flg |= STAT_INF_AMMO;
    }
    if ((id == ITEM_15) && (G.SaveData.Item_work[St.Equip_item_no].Num == 0xFF))
    {
        G.Status_flg |= STAT_INF_AMMO;
        return 1;
    }
    if ((id == ITEM_17) && (G.SaveData.Item_work[St.Equip_item_no].Num == 0xFF))
    {
        G.Status_flg |= STAT_INF_AMMO;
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
        return (St.Equip_item_no != 0x80) && (G.SaveData.Item_work[St.Equip_item_no].Num >= 3);
    }
    return (St.Equip_item_no != equip_no) && (G.SaveData.Item_work[St.Equip_item_no].Num != 0);
}

ULONG Tama_decrease_i(register ULONG id, register ULONG flag)
{
    register ULONG item_no;         // equipped item slot
    register ULONG num;             // rounds left in the equipped slot

    item_no = St.Equip_item_no;
    num     = G.SaveData.Item_work[item_no].Num;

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
    register ITEM_MIX_DATA* tbl_ptr;    // mix entry of the equipped weapon (its ammo item)

    LONG itemIdx;                       // slot holding the ammo item, or -1
    tbl_ptr = Item_data_tbl[G.SaveData.Item_work[St.Equip_item_no].Id].Item_mix_data;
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
    LONG itemIdx;                       // slot holding the ammo item

    weaponId = G.SaveData.Item_work[St.Equip_item_no].Id;
    num      = Item_data_tbl[weaponId].Item_max;
    itemIdx  = Search_item_id((ULONG)Item_data_tbl[weaponId].Item_mix_data->Object_item_id);
    haveNum  = G.SaveData.Item_work[itemIdx].Num;
    if (num < haveNum)
    {
        G.SaveData.Item_work[itemIdx].Num = haveNum - num;
    }
    else
    {
        num = haveNum;
        G.SaveData.Item_work[itemIdx].Id = ITEM_00;
        Sort_item();
    }
    Set_iwork_num((ULONG)St.Equip_item_no, G.SaveData.Item_work[St.Equip_item_no].Num + num);
}

VOID Check_cursol_distance(register ULONG type)
{
    register STATUS* pSt = &St;     // local alias for the global St state
    register ULONG size;            // Size of a cursor slot, then reused for a cursor index and the row offset

    if (type)
    {
        type = St.Icursol_sub;
        size = G.SaveData.Item_work[type].Size;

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
        } while (0);   // scheduling barrier keeping the two cursor loads above in source order

        size = ((type >> 1) - (size >> 1)) * 3;
        pSt->Add_cp_y0 = size;
    }
    else
    {
        size = G.SaveData.Item_work[St.Icursol_main].Size;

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

