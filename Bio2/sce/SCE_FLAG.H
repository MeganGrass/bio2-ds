/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_FLAG.H
 */

#ifndef _SCE_FLAG_H_
#define _SCE_FLAG_H_

// Flag banks (Ck, Set, Data0 of a SCE_FLAG_CHG Aot): index of Flg_addr[] (FLAG_ADDR.H)
// @scd FLAG_BANK enum
#define FLAG_SYSTEM     0  // G.System_flg
#define FLAG_STATUS     1  // G.Status_flg
#define FLAG_STOP       2  // G.Stop_flg
#define FLAG_SCENARIO   3  // G.SaveData.Scenario_flg
#define FLAG_COMMON     4  // G.SaveData.Common_flg
#define FLAG_ROOM       5  // G.SaveData.Room_flg
#define FLAG_ENEMY      6  // G.SaveData.Enemy_flg
#define FLAG_ENEMY_2    7  // G.SaveData.Enemy_flg2
#define FLAG_ITEM       8  // G.SaveData.Item_flg
#define FLAG_MAP        9  // G.SaveData.Map_flg
#define FLAG_USE        10 // G.Use_flg; bit = ITEM_ id, set by the area where that item can be used
#define FLAG_MESSAGE    11 // Moji.Mess_flg
#define FLAG_ROOM_ENEMY 12 // G.Room_enemy_flg; the high half is Room_player_flg
#define FLAG_PRI_00     13 // G.SaveData.Pri_be_flg[0][0]
#define FLAG_PRI_01     14 // G.SaveData.Pri_be_flg[1][0]
#define FLAG_PRI_02     15 // G.SaveData.Pri_be_flg[2][0]
#define FLAG_PRI_03     16 // G.SaveData.Pri_be_flg[3][0]
#define FLAG_PRI_04     17 // G.SaveData.Pri_be_flg[4][0]
#define FLAG_PRI_05     18 // G.SaveData.Pri_be_flg[5][0]
#define FLAG_PRI_06     19 // G.SaveData.Pri_be_flg[6][0]
#define FLAG_PRI_07     20 // G.SaveData.Pri_be_flg[7][0]
#define FLAG_PRI_08     21 // G.SaveData.Pri_be_flg[8][0]
#define FLAG_PRI_09     22 // G.SaveData.Pri_be_flg[9][0]
#define FLAG_PRI_10     23 // G.SaveData.Pri_be_flg[10][0]
#define FLAG_PRI_11     24 // G.SaveData.Pri_be_flg[11][0]
#define FLAG_PRI_12     25 // G.SaveData.Pri_be_flg[12][0]
#define FLAG_PRI_13     26 // G.SaveData.Pri_be_flg[13][0]
#define FLAG_PRI_14     27 // G.SaveData.Pri_be_flg[14][0]
#define FLAG_PRI_15     28 // G.SaveData.Pri_be_flg[15][0]
#define FLAG_ZAPPING    29 // G.SaveData.Zapping_flg
#define FLAG_RBJ_SET    30 // G.Rbj_set_flg
#define FLAG_KEY        31 // G.SaveData.Key_flg
#define FLAG_MAP_C      32 // G.SaveData.Map_c_flg
#define FLAG_MAP_I      33 // G.SaveData.Map_i_flg
#define FLAG_ITEM_2     34 // G.SaveData.Item_flg2
#define FLAG_MAP_O      35 // G.SaveData.Map_o_flg
#define FLAG_EX_0       36 // G.SaveData.Ex_item_flg[0]
#define FLAG_EX_1       37 // G.SaveData.Ex_item_flg2[0]
#define FLAG_EX_2       38 // G.SaveData.Ex_enemy_flg[0]
#define FLAG_EX_3       39 // G.SaveData.Ex_enemy_flg2[0]

#endif      // _SCE_FLAG_H_
