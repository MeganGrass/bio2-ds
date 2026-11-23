/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STATUS.C
 */
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "CONFIG.H"
#include "ROOM.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include "STATUS.H"
#include "CD.H"
#include "EM_SUB.H"
#include "ESP_R.H"
#include "GAME.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "PAD.H"
#include "PL_WEP.H"
#include "PLAYER.H"
#include "SELECT.H"
#include "SND.H"
#include "ST_SUB00.H"
#include "ST_SUB01.H"
#include "ST_SUB02.H"
#include "ST_SUB04.H"
#include "SUB.H"
#include "DOOR.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"

UCHAR bk_cut;                   // camera-cut index saved while the status screen is up, restored by St_exit

STATUS St;                      // status-screen state: equipment, cursors, task sub-state

LIGHT_CUT_DATA* bk_light;       // room light-cut pointer saved while the status screen is up

// starting item lists: 11 entries of 3 bytes (Id, Num, Size) per character, packed into one array
// (33-byte rows, no padding) and indexed by Status_init as character slot * 11
UCHAR init_item_tbl_Leon[88][3] =
{
    // Leon
    { 0x02, 0x12, 0x00 },   // 0 //
    { 0x01, 0x01, 0x00 },   // 1 //
    { 0x00, 0x00, 0x00 },   // 2 //
    { 0x00, 0x00, 0x00 },   // 3 //
    { 0x00, 0x00, 0x00 },   // 4 //
    { 0x00, 0x00, 0x00 },   // 5 //
    { 0x00, 0x00, 0x00 },   // 6 //
    { 0x00, 0x00, 0x00 },   // 7 //
    { 0x00, 0x00, 0x00 },   // 8 //
    { 0x00, 0x00, 0x00 },   // 9 //
    { 0x2F, 0x01, 0x00 },   // 10 //
    // Claire
    { 0x03, 0x0D, 0x00 },   // 11 //
    { 0x01, 0x01, 0x00 },   // 12 //
    { 0x00, 0x00, 0x00 },   // 13 //
    { 0x00, 0x00, 0x00 },   // 14 //
    { 0x00, 0x00, 0x00 },   // 15 //
    { 0x00, 0x00, 0x00 },   // 16 //
    { 0x00, 0x00, 0x00 },   // 17 //
    { 0x00, 0x00, 0x00 },   // 18 //
    { 0x00, 0x00, 0x00 },   // 19 //
    { 0x00, 0x00, 0x00 },   // 20 //
    { 0x30, 0x01, 0x00 },   // 21 //
    // Hunk
    { 0x02, 0x12, 0x00 },   // 22 //
    { 0x07, 0x05, 0x00 },   // 23 //
    { 0x05, 0x08, 0x00 },   // 24 //
    { 0x14, 0x96, 0x00 },   // 25 //
    { 0x15, 0x0F, 0x00 },   // 26 //
    { 0x16, 0x08, 0x00 },   // 27 //
    { 0x2B, 0x01, 0x00 },   // 28 //
    { 0x2B, 0x01, 0x00 },   // 29 //
    { 0x00, 0x00, 0x00 },   // 30 //
    { 0x00, 0x00, 0x00 },   // 31 //
    { 0x52, 0x01, 0x00 },   // 32 //
    // ToFu
    { 0x01, 0x01, 0x00 },   // 33 //
    { 0x26, 0x01, 0x00 },   // 34 //
    { 0x26, 0x01, 0x00 },   // 35 //
    { 0x28, 0x01, 0x00 },   // 36 //
    { 0x00, 0x00, 0x00 },   // 37 //
    { 0x00, 0x00, 0x00 },   // 38 //
    { 0x00, 0x00, 0x00 },   // 39 //
    { 0x00, 0x00, 0x00 },   // 40 //
    { 0x00, 0x00, 0x00 },   // 41 //
    { 0x00, 0x00, 0x00 },   // 42 //
    { 0x52, 0x01, 0x00 },   // 43 //
    // Leon extra mode
    { 0x02, 0x12, 0x00 },   // 44 //
    { 0x07, 0x05, 0x00 },   // 45 //
    { 0x05, 0x08, 0x00 },   // 46 //
    { 0x1E, 0xFF, 0x00 },   // 47 //
    { 0x23, 0x01, 0x00 },   // 48 //
    { 0x28, 0x01, 0x00 },   // 49 //
    { 0x00, 0x00, 0x00 },   // 50 //
    { 0x00, 0x00, 0x00 },   // 51 //
    { 0x00, 0x00, 0x00 },   // 52 //
    { 0x00, 0x00, 0x00 },   // 53 //
    { 0x2F, 0x01, 0x00 },   // 54 //
    // Claire extra mode
    { 0x09, 0x06, 0x00 },   // 55 //
    { 0x19, 0x06, 0x00 },   // 56 //
    { 0x1A, 0x06, 0x00 },   // 57 //
    { 0x1E, 0xFF, 0x00 },   // 58 //
    { 0x23, 0x01, 0x00 },   // 59 //
    { 0x28, 0x01, 0x00 },   // 60 //
    { 0x00, 0x00, 0x00 },   // 61 //
    { 0x00, 0x00, 0x00 },   // 62 //
    { 0x00, 0x00, 0x00 },   // 63 //
    { 0x00, 0x00, 0x00 },   // 64 //
    { 0x30, 0x01, 0x00 },   // 65 //
    // Ada extra mode
    { 0x0F, 0x64, 0x01 },   // 66 //
    { 0x0F, 0x64, 0x02 },   // 67 //
    { 0x0D, 0x06, 0x00 },   // 68 //
    { 0x1E, 0xFF, 0x00 },   // 69 //
    { 0x0C, 0x12, 0x00 },   // 70 //
    { 0x2E, 0x01, 0x00 },   // 71 //
    { 0x00, 0x00, 0x00 },   // 72 //
    { 0x00, 0x00, 0x00 },   // 73 //
    { 0x00, 0x00, 0x00 },   // 74 //
    { 0x00, 0x00, 0x00 },   // 75 //
    { 0x57, 0x01, 0x00 },   // 76 //
    // Chris extra mode
    { 0x11, 0x05, 0x01 },   // 77 //
    { 0x11, 0x05, 0x02 },   // 78 //
    { 0x08, 0x07, 0x00 },   // 79 //
    { 0x1E, 0xFF, 0x00 },   // 80 //
    { 0x13, 0x0F, 0x00 },   // 81 //
    { 0x23, 0x01, 0x00 },   // 82 //
    { 0x00, 0x00, 0x00 },   // 83 //
    { 0x00, 0x00, 0x00 },   // 84 //
    { 0x00, 0x00, 0x00 },   // 85 //
    { 0x00, 0x00, 0x00 },   // 86 //
    { 0x2F, 0x01, 0x00 }    // 87 //
};

VOID Status_init(VOID)
{
    register STATUS* pSt;           // local alias for the global St state
    register ITEM_WORK* i_work;     // item slot array being filled (Item_work, then Item_boxwork)
    register ULONG i;               // countdown index over the slots being filled
    register ULONG tblBase;         // first row of init_item_tbl_Leon for the selected starting item set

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
        i_work[i].Id = init_item_tbl_Leon[i + tblBase][0];
        i_work[i].Num = init_item_tbl_Leon[i + tblBase][1];
        i_work[i].Size = init_item_tbl_Leon[i + tblBase][2];
    } while (i);

    pSt->Equip_item_id = init_item_tbl_Leon[tblBase][0];
    pSt->Equip_item_no = 0;

    if (G.System_flg & SYS_EX_BATTLE)
    {
        if (G.SaveData.Player_life >= 2)
        {
            pSt->Equip_item_id = init_item_tbl_Leon[tblBase + 2][0];
            pSt->Equip_item_no = 2;
        }
        // Extreme Battle ammo count for item 3 by Sce_timer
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
        i_work[0].Id = 15;
        i_work[0].Num = 0xFF;
        i_work[0].Size = 1;
        i_work[1].Id = 15;
        i_work[1].Num = 0xFF;
        i_work[1].Size = 2;
        pSt->Equip_item_id = 15;
        pSt->Equip_item_no = 0;
    }

    i = 64;
    i_work = G.SaveData.Item_boxwork;
    do
    {
        i--;
        i_work[i].Id = 0;
        i_work[i].Num = 0;
        i_work[i].Size = 0;
    } while (i);

    G.SaveData.Max_item_num = 8;
    G.SaveData.Weapon_mugen = 0;
    Flg_on(&G.SaveData.Weapon_mugen, 0x12);
    Flg_off(G.SaveData.Common_flg, 0x7E);

    i = 24;
    do
    {
        i--;
        G.SaveData.File_tag_bk[i] = 0xFF;
    } while (i);

    if (G.System_flg & SYS_EX_BATTLE)
    {
        i_work[2].Id = 1;
        i_work[2].Num = 1;
        i_work[2].Size = 0;
    }

    // Easy mode: starting items and the file (document) entry 23
    if (G.Status_flg & STAT_EASY_MODE)
    {
        if (!(G.System_flg & SYS_ENDING) && !(G.Status_flg & STAT_SCENARIO_B))
        {
#ifdef DISC2
            // Page_max of File_data[24] is set to 1; Back_h is not written
            File_data[24].Page_max = 0x0001;
            G.SaveData.File_tag_bk[0] = 0x18;
#else
            // Page_max of File_data[23] is set to 1; Back_h is not written
            File_data[23].Page_max = 0x0001;
            G.SaveData.File_tag_bk[0] = 0x17;
#endif
        }
        G.SaveData.Item_work[3].Id = 20;
        G.SaveData.Item_work[3].Num = 120;
        G.SaveData.Item_work[3].Size = 0;
        i_work[1].Id = 35;
        i_work[1].Num = 1;
        i_work[1].Size = 0;
        i_work[2].Id = 35;
        i_work[2].Num = 1;
        i_work[2].Size = 0;
        i_work[3].Id = 35;
        i_work[3].Num = 1;
        i_work[3].Size = 0;
    }

    if (G.System_flg & SYS_ARRANGE)
    {
        G.SaveData.Item_work[3].Id = 0;
        G.SaveData.Item_work[3].Num = 0;
        G.SaveData.Item_work[3].Size = 0;
        i_work[0].Id = 18;
        i_work[0].Num = 0xFF;
        i_work[0].Size = 3;
        i_work[4].Id = 17;
        i_work[4].Num = 0xFF;
        i_work[4].Size = 3;
        i_work[5].Id = 1;
        i_work[5].Num = 1;
        i_work[5].Size = 0;
        if (G.Status_flg & STAT_PLAYER)
        {
            i_work[6].Id = 3;
            i_work[6].Num = 13;
            i_work[6].Size = 0;
        }
        else
        {
            i_work[6].Id = 2;
            i_work[6].Num = 18;
            i_work[6].Size = 0;
        }
        i_work[7].Id = 20;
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
            Cd_read(ST0_TIM, St_img_buf, 0, (UCHAR*)"ST0");
            break;
        case 1:
            Cd_read(ST1_TIM, St_img_buf, 0, (UCHAR*)"ST1");
            break;
#else
        case 0:
            Cd_read(ST0_TIM, St_img_buf, 0, (UCHAR*)"ST0");
            break;
        case 1:
            Cd_read(ST1_TIM, St_img_buf, 0, (UCHAR*)"ST1");
            break;
        case 2:
            Cd_read(ST0_TIM, St_img_buf, 0, (UCHAR*)"ST0");
            break;
#endif
        case 3:
            Cd_read(ST1__TIM, St_img_buf, 0, (UCHAR*)"ST1");
            break;
        }
    }
    else
    {
#ifdef DISC2
        Cd_read(ST1_TIM, St_img_buf, 0, (UCHAR*)"ST1");
#else
        Cd_read(ST0_TIM, St_img_buf, 0, (UCHAR*)"ST0");
#endif
    }

    *(USHORT*)&G.Ctpage = 0x041A;         // Ctpage 0x1A, Cclut 0x04, stored as one halfword
    Mapping_tim(St_img_buf);
    *(USHORT*)&G.Ctpage = 0x0A1B;         // Ctpage 0x1B, Cclut 0x0A
    Mapping_tim(St_tim_buf2);
    Cd_read(ITEMALL_PIX, St_img_buf, 0, (UCHAR*)"ITEM ALL");

    do
    {
        i--;
        if (pItem[i].Size == 0x02)
        {
            Pix_trans((i >> 1) + i, St_img_buf + (pItem[i].Id + 0x56) * 300);
        }
        else
        {
            Pix_trans((i >> 1) + i, St_img_buf + pItem[i].Id * 300);
        }
    } while (i != 0);

    // St.Dmode slots 0..7 (both buffers), tpage 0x9B
    i = 8;
    do
    {
        i--;
        SetDrawMode(&St.Dmode[i][0], 0, 0, 0x9B, (RECT*)0);
        SetDrawMode(&St.Dmode[i][1], 0, 0, 0x9B, (RECT*)0);
    } while (i != 0);

    // St.Dmode slots 8..13, tpage 0x1B
    i = 6;
    do
    {
        i--;
        SetDrawMode(&St.Dmode[i + 0x8][0], 0, 0, 0x1B, (RECT*)0);
        SetDrawMode(&St.Dmode[i + 0x8][1], 0, 0, 0x1B, (RECT*)0);
    } while (i != 0);

    // St.Dmode slots 14..17, tpage 0x9A; slot 18 follows with tpage 0x97, slot 21 is the end-of-list tag of the
    // status screen, slots 22 and 23 the two end-of-list tags of the map screens
    i = 4;
    do
    {
        i--;
        SetDrawMode(&St.Dmode[i + 0xE][0], 0, 0, 0x9A, (RECT*)0);
        SetDrawMode(&St.Dmode[i + 0xE][1], 0, 0, 0x9A, (RECT*)0);
    } while (i != 0);

    SetDrawMode((DR_MODE*)&St.Dmode[0x12][0], 0, 0, 0x97, (RECT*)0);
    SetDrawMode((DR_MODE*)&St.Dmode[0x12][1], 0, 0, 0x97, (RECT*)0);
    SetDrawMode(&St.Dmode[0x15][0], 0, 0, 0xB7, (RECT*)0);
    SetDrawMode(&St.Dmode[0x15][1], 0, 0, 0xB7, (RECT*)0);
    SetDrawMode(&St.Dmode[0x16][0], 0, 0, 0x17, (RECT*)0);
    SetDrawMode(&St.Dmode[0x16][1], 0, 0, 0x17, (RECT*)0);
    SetDrawMode(&St.Dmode[0x17][0], 0, 0, 0x1B, (RECT*)0);
    SetDrawMode(&St.Dmode[0x17][1], 0, 0, 0x1B, (RECT*)0);

    pSt->St_type        = 0;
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
        G.Player.Status_flg |= 1;
    }
    if (G.SaveData.Key_idx != 0x02)
    {
        Flg_on(&G.SaveData.Weapon_mugen, 0x1F);
    }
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

extern VOID St_exit(VOID);

VOID Status(VOID)
{
    // [St_type][Main_rtn] state handlers; St_map_hint sets St_type 4
    static CODE_PTR Status_proc_tbl[5][3] =
    {
        { St_init00, St_main00, St_exit },                  // 0 //
        { St_init01, St_main01, St_exit },                  // 1 //
        { St_init02, St_main02, St_exit },                  // 2 //
        { St_init03, St_main03, St_exit },                  // 3 //
        { St_init_map_rooms, St_main_map_rooms, St_exit }   // 4 //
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
    Bg_set_mode(2, 0x200808);
    Pad_rep_set(0xF01C, 0x60A);
    SetGeomScreen(0xD0);
    Main.Vloop = 0;

    if (St.Pl_chenge_flg != 0)
    {
        Cd_read(ITEMALL_PIX, St_img_buf, 0, (UCHAR*)"ITEM ALL");
        i = 10;
        do
        {
            i--;
            if (pG->SaveData.Item_work[i].Size == 0x02)
            {
                Pix_trans((i >> 1) + i, St_img_buf + (pG->SaveData.Item_work[i].Id + 0x56) * 300);
            }
            else
            {
                Pix_trans((i >> 1) + i, St_img_buf + pG->SaveData.Item_work[i].Id * 300);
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
    if (Flg_ck(G.SaveData.Scenario_flg, 0xA2) != 0)
    {
        G.SaveData.Item_work[10].Id = 47;
    }
#endif

    i = 1;
    pNumCol = &Item_data_tbl[1].Item_num_col;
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
    } while (i < 0x14);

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
        pSt->Equip_item_id_old = 0;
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
    register STATUS* pSt;               // the STATUS struct at St; the next object, StCHANNEL, immediately follows it
    __complex__ unsigned long work_slot, equip_id, sound_type, status_flags, type_input;  // carriers for identity expressions (a) to (d) below; each use is described where it occurs
    UCHAR equipId;                      // St.Equip_item_id before the key-item block clears it
    UCHAR equipNo;                      // St.Equip_item_no before the key-item block sets it to 0x80

    pSt = &St;

    St_pltex_operation(1);

    // key-item use: the equipment in the slot is kept in the pending fields (Equip_pending_no and
    // Equip_pending_id), the slot is cleared, and Equip_pending_flg is set
    if ((G.SaveData.Use_id == 0x32) || (G.SaveData.Use_id == 0x4B) || (G.SaveData.Use_id == 0x43))
    {
        equipNo = pSt->Equip_item_no;
        equipId = pSt->Equip_item_id;
        St.Equip_item_no = 0x80;
        St.Equip_item_id = 0;
        pSt->Equip_pending_flg = 1;
        pSt->Equip_pending_no = equipNo;
        pSt->Equip_pending_id = equipId;
    }

    if (pSt->St_type == 1)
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
        // work_slot (imaginary part) = address of G.Player.Type; type_input (real part) = the Type halfword at that address
        __imag__ work_slot = (unsigned long)&G.Player.Type; do { __real__ type_input = *(unsigned short *)__imag__ work_slot;
        // equip_id (real part) = St.Equip_item_id, read at the address that identity (a) gives (&pSt->Equip_item_id);
        // identity (b) writes the same value back
        __real__ equip_id = *(unsigned char *)(-(-((unsigned long)&pSt->Equip_item_id + __real__ type_input) + __real__ type_input)); do { __real__ equip_id = -(-(__real__ equip_id + 256UL) + 256UL);
        // Type & 0xF000 clears the item bits; identity (c) writes the same value back before the halfword store
        __imag__ type_input = __real__ type_input & 0xF000; } while (0); } while (0); __imag__ type_input = -(-(__imag__ type_input + 256UL) + 256UL); *(unsigned short *)__imag__ work_slot = __imag__ type_input;
        // a non-zero equipped item id ORs the item's Id (from Item_work) into Type
        if (__real__ equip_id)
        {
            *(unsigned short *)__imag__ work_slot |= G.SaveData.Item_work[pSt->Equip_item_no].Id;
        }

        // work_slot (real part) = &G.Player; identity (d) cancels the imaginary part (the equip id); Weapon_cls and Pl_weapon_ch receive &G.Player
        __imag__ work_slot = __real__ equip_id; __real__ work_slot = (unsigned long)&G.Player; __real__ work_slot = -(-(__real__ work_slot + __imag__ work_slot) + __imag__ work_slot); Weapon_cls((ENEMY_WORK *)__real__ work_slot);
        Pl_weapon_ch((ENEMY_WORK *)__real__ work_slot);

        // status_flags (imaginary part) = the 32-bit G.Status_flg word; (real part) = &G.Player, passed to Mirror_weapon_cp when bit 0x10000 is set
        __real__ status_flags = (unsigned long)&G.Status_flg; __imag__ status_flags = *(unsigned long *)__real__ status_flags; __real__ status_flags = __real__ work_slot;
        if (__imag__ status_flags & 0x10000)
        {
            Mirror_weapon_cp((ENEMY_WORK *)__real__ status_flags);
        }
        // sound_type (real part) = the Type halfword, passed unnarrowed so Snd_sys_arms_set gets the full 16-bit value
        __real__ sound_type = (unsigned long)&G.Player.Type; __real__ sound_type = *(unsigned short *)__real__ sound_type;
        ((void (*)(UINT))Snd_sys_arms_set)(__real__ sound_type);  // bare void cast is required: see the identity-expression note above
    }

    // Bg_chg_flg is 1 when St_type is 2 and 2 otherwise
    if (pSt->St_type == 2)
    {
        Main.Bg_chg_flg = 1;
    }
    else
    {
        Main.Bg_chg_flg = 2;
    }
    pSt->St_type = 0;
    if (G.SaveData.Item_work[pSt->Equip_item_no].Num)
    {
        G.Player.Status_flg |= 1;
    }

    Main.Vloop = 2;

    Bg_set_mode(0, 0);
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
    Fade_set(0x200, 0x1800, 7, 1);
    St.Sub_rtn0 = 0x01;
}

VOID St_fade_out_wait(VOID)
{
    ULONG fadeSt;   // result of Fade_status(0); nonzero once the fade-in has finished

    fadeSt = Fade_status(0);
    if (fadeSt != 0)
    {
        Fade_set(0x200, 0, 7, 1);
        Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0);
        St.Main_rtn = 0x02;
    }
}

VOID St_chenge_pl(register ULONG pl_id)
{
    register GLOBAL* pG;            // local alias for the global G state
    register STATUS* pSt;           // local alias for the global St state
    register ULONG i;               // item slot index
    ULONG offset;                   // first row of init_item_tbl_Ada for the new player (0 Ada, 11 Sherry)

    pG  = &G;
    pSt = &St;
    i   = 0;

    if (pl_id - 0xE < 2)
    {
        G.Bk_equip_no = St.Equip_item_no;
        G.Bk_item_num = G.SaveData.Max_item_num;
        Flg_on(G.SaveData.Common_flg, 0x7F);
        offset = 11;
        if (pl_id == 0xE)
        {
            St.Equip_item_id = 3;
            St.Equip_item_no = 0;
            offset = 0;
        }
        else
        {
            St.Equip_item_id = 0;
            St.Equip_item_no = 0x80;
        }
        pG->SaveData.Max_item_num = 8;
        for (; i < 11; i++)
        {
            pG->Bk_item_work[i].Id   = pG->SaveData.Item_work[i].Id;
            pG->Bk_item_work[i].Num  = pG->SaveData.Item_work[i].Num;
            pG->Bk_item_work[i].Size = pG->SaveData.Item_work[i].Size;
            pG->SaveData.Item_work[i].Id   = init_item_tbl_Ada[offset + i][0];
            pG->SaveData.Item_work[i].Num  = init_item_tbl_Ada[offset + i][1];
            pG->SaveData.Item_work[i].Size = init_item_tbl_Ada[offset + i][2];
        }
    }
    else
    {
        if (Flg_ck(G.SaveData.Common_flg, 0x7F) != 0)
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
                pSt->Equip_item_id = 0;
            }
            pG->SaveData.Item_work[10].Id = ((pl_id & 1) != 0) ? 0x30 : 47;
            pG->SaveData.Item_work[10].Num  = 0x01;
            pG->SaveData.Item_work[10].Size = 0x00;
        }
        Flg_off(G.SaveData.Common_flg, 0x7F);
    }
}

VOID pl_tim_load(register ENEMY_WORK* pEm)
{
    register UCHAR* Buf_top;        // start of the loaded player file
    PL_DATA_TBL* pTbl;              // offset table at the head of the player file
    ULONG* pBase;                   // TMD header inside the model copy buffer
    ULONG unused_slot[6];               // 24-byte block of the frame, never touched

    (VOID)unused_slot;

    // reload the player file only for its TIM; the TMD pointers are rebuilt into the model copy
    // that Player_set left at Pl_model_copy_buf (same +3 / +10 word offsets as Player_set)
    Buf_top = (UCHAR*)0x80198000;
    Cd_read((ULONG)Pld_no[pEm->Id], (ULONG*)0x80198000, 1, (UCHAR*)"PLD");
    pTbl = (PL_DATA_TBL*)(Buf_top + *(ULONG*)0x80198000);
    pEm->Clut  = 1;
    pEm->Tpage = 0x17;
    pBase      = (ULONG*)((UCHAR*)0x801CD414 + pTbl->Tmd_ofs);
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

    for (i = 0; i < 0x18; i++)
    {
        if (G.SaveData.File_tag_bk[i] == 0xFF)
        {
            G.SaveData.File_tag_bk[i] = (UCHAR)file_no;
            return i;
        }
    }
    // falls through with no explicit return when the tag table is full: implicitly returns 0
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
    at |= 0x4000;
    if ((item_at != 0) && (Flg_ck(G.SaveData.Item_c_flg, item_at) != 0))
    {
        Name_disp(x, y, at, item_at + 0x81);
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

// stores num as passed (no UCHAR mask) and, for a size-2 item, writes the Num of the preceding slot (no - 1) too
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
                return 1;
            }
            if (now_life < 0x15)
            {
                return 3;
            }
            return 2;
        }
        return 0;
    }
    return 4;
}

ULONG Check_item_space(register ULONG id)
{
    if (id != 0x13)
    {
        return (ULONG)(id - 0xE < 6);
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

    if ((pSt->Icursol_sub != pSt->Icursol_main) && (id_s != 0) && (Item_data_tbl[id_m].Item_mix_num != 0))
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
    register LONG ret;              // result: first empty slot (type 0) or empty-slot count; -1 when none

    ctr = 0;
    rt  = 0;
    while (1)
    {
        if (G.SaveData.Item_work[ctr].Id == 0)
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
        G.SaveData.Item_work[9].Id   = 0;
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
        pG->SaveData.Item_work[ctr - 1].Id   = 0;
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
        Set_iwork(pG->SaveData.Max_item_num - 1, 0, 0, 0);
        Pix_clear(0xB);
        Set_iwork(pG->SaveData.Max_item_num - 2, 0, 0, 0);
        Pix_clear(0xC);
        if ((pSt->Equip_item_no < 2) || (pSt->Equip_item_no == 0x80))
        {
fin:
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = 0;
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
    if ((id != 0x13) && (id - 0xE <= 5))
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
    if ((id != 0x13) && (id - 0xE < 6))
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
        ULONG dst_x = (object % 3) * 0x28;   // destination X in VRAM pixels (column of the item image grid)
        ULONG dst_y = 0x100 + 0x1E * (object / 3);   // destination Y in VRAM pixels (row of the item image grid)
        MoveImage(&rect, 0x2C0 + (dst_x - 0x80 >> 1), dst_y);
    }
    DrawSync(0);
}

VOID Pix_clear(register ULONG set_no)
{
    auto ULONG dst_x;                   // destination x of the cleared cell
    auto ULONG dst_y;                   // destination y of the cleared cell
    auto ULONG x = 0x102A8;                 // x position of the source pixel block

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
    auto RECT rect;                     // VRAM rectangle of the icon cell

    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    if (type != 0)
    {
        LoadImage(&rect, St_pltex_buf);
    }
    else
    {
        StoreImage(&rect, St_pltex_buf);
    }
    DrawSync(0);
}

ULONG Tama_ck_i(register ULONG id)
{
    ULONG equip_no;                 // equipped slot number, or 0x80 for none

    if ((id == 0x12) && (Flg_ck(&G.SaveData.Weapon_mugen, 0x12) != 0))
    {
        G.Status_flg |= STAT_INF_AMMO;
    }
    if ((id == 0x0F) && (G.SaveData.Item_work[St.Equip_item_no].Num == 0xFF))
    {
        G.Status_flg |= STAT_INF_AMMO;
        return 1;
    }
    if ((id == 0x11) && (G.SaveData.Item_work[St.Equip_item_no].Num == 0xFF))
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
    if (id == 0x0E)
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
        if ((id == 0x0F) || (id == 0x12))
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
        if (id == 0x10)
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
        if (id == 0x0E)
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

// returns 0 or 1 in a full word (LONG, not UCHAR)
LONG Tama_reload_ck(VOID)
{
    register ITEM_MIX_DATA* tbl_ptr;    // mix entry of the equipped weapon (its ammo item)

    LONG itemIdx;                       // slot holding the ammo item, or -1
    tbl_ptr = Item_data_tbl[G.SaveData.Item_work[St.Equip_item_no].Id].Item_mix_data;
    itemIdx   = Search_item_id((ULONG)tbl_ptr->Object_item_id);
    if (St.Equip_item_id != 0x11)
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
        G.SaveData.Item_work[itemIdx].Id = 0;
        Sort_item();
    }
    Set_iwork_num((ULONG)St.Equip_item_no, G.SaveData.Item_work[St.Equip_item_no].Num + num);
}

// loads the Item_work Size once, before the Icursol_main parity test, and keeps the cursor index of the
// selected slot in a register for the whole arm; the Add_cp_y* calculation reads both cursors again after
// the Add_cp_x* store
VOID Check_cursol_distance(register ULONG type)
{
    register STATUS* pSt = &St;     // local alias for the global St state
    register ULONG size;            // Size of the cursor slot, then reused for the main cursor index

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

// the Ada and Sherry starting lists, one packed array indexed by St_chenge_pl across both lists (offset 0 or 11)
UCHAR init_item_tbl_Ada[22][3] =
{
    // Ada
    { 0x03, 0x0D, 0x00 },   // 0 //
    { 0x14, 0x2D, 0x00 },   // 1 //
    { 0x23, 0x01, 0x00 },   // 2 //
    { 0x00, 0x00, 0x00 },   // 3 //
    { 0x00, 0x00, 0x00 },   // 4 //
    { 0x00, 0x00, 0x00 },   // 5 //
    { 0x00, 0x00, 0x00 },   // 6 //
    { 0x00, 0x00, 0x00 },   // 7 //
    { 0x00, 0x00, 0x00 },   // 8 //
    { 0x00, 0x00, 0x00 },   // 9 //
    { 0x57, 0x0F, 0x00 },   // 10 //
    // Sherry
    { 0x23, 0x01, 0x00 },   // 11 //
    { 0x00, 0x00, 0x00 },   // 12 //
    { 0x00, 0x00, 0x00 },   // 13 //
    { 0x00, 0x00, 0x00 },   // 14 //
    { 0x00, 0x00, 0x00 },   // 15 //
    { 0x00, 0x00, 0x00 },   // 16 //
    { 0x00, 0x00, 0x00 },   // 17 //
    { 0x00, 0x00, 0x00 },   // 18 //
    { 0x00, 0x00, 0x00 },   // 19 //
    { 0x00, 0x00, 0x00 },   // 20 //
    { 0x31, 0x01, 0x00 }    // 21 //
};
