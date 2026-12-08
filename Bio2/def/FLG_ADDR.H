/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\FLG_ADDR.H
 */

#ifndef _FLG_ADDR_H_
#define _FLG_ADDR_H_

// addresses of the flag arrays (in G, plus Moji.Mess_flg), indexed by flag bank numbers (SCENARIO.H) such as the
// Ck/Set operand; bit 0 of an array is the top bit of its first word
ULONG* Flg_addr[40] =
{
    (ULONG*)&G.System_flg,                // 0 //
    (ULONG*)&G.Status_flg,                // 1 //
    (ULONG*)&G.Stop_flg,                  // 2 //
    (ULONG*)&G.SaveData.Scenario_flg[0],  // 3 //
    (ULONG*)&G.SaveData.Common_flg[0],    // 4 //
    (ULONG*)&G.SaveData.Room_flg[0],      // 5 //
    (ULONG*)&G.SaveData.Enemy_flg[0],     // 6 //
    (ULONG*)&G.SaveData.Enemy_flg2[0],    // 7 //
    (ULONG*)&G.SaveData.Item_flg[0],      // 8 //
    (ULONG*)&G.SaveData.Map_flg[0],       // 9 //
    (ULONG*)&G.Use_flg[0],                // 10 //
    (ULONG*)&Moji.Mess_flg,               // 11 //
    (ULONG*)&G.Room_enemy_flg,            // 12: Room_enemy_flg (low half) + Room_player_flg (high half) //
    (ULONG*)&G.SaveData.Pri_be_flg[0][0],  // 13 //
    (ULONG*)&G.SaveData.Pri_be_flg[1][0],  // 14 //
    (ULONG*)&G.SaveData.Pri_be_flg[2][0],  // 15 //
    (ULONG*)&G.SaveData.Pri_be_flg[3][0],  // 16 //
    (ULONG*)&G.SaveData.Pri_be_flg[4][0],  // 17 //
    (ULONG*)&G.SaveData.Pri_be_flg[5][0],  // 18 //
    (ULONG*)&G.SaveData.Pri_be_flg[6][0],  // 19 //
    (ULONG*)&G.SaveData.Pri_be_flg[7][0],  // 20 //
    (ULONG*)&G.SaveData.Pri_be_flg[8][0],  // 21 //
    (ULONG*)&G.SaveData.Pri_be_flg[9][0],  // 22 //
    (ULONG*)&G.SaveData.Pri_be_flg[10][0], // 23 //
    (ULONG*)&G.SaveData.Pri_be_flg[11][0], // 24 //
    (ULONG*)&G.SaveData.Pri_be_flg[12][0], // 25 //
    (ULONG*)&G.SaveData.Pri_be_flg[13][0], // 26 //
    (ULONG*)&G.SaveData.Pri_be_flg[14][0], // 27 //
    (ULONG*)&G.SaveData.Pri_be_flg[15][0], // 28 //
    (ULONG*)&G.SaveData.Zapping_flg[0],    // 29 //
    (ULONG*)&G.Rbj_set_flg,                // 30 //
    (ULONG*)&G.SaveData.Key_flg[0],        // 31 //
    (ULONG*)&G.SaveData.Map_c_flg[1],      // 32 //
    (ULONG*)&G.SaveData.Map_i_flg,         // 33 //
    (ULONG*)&G.SaveData.Item_flg2[0],      // 34 //
    (ULONG*)&G.SaveData.Map_o_flg,         // 35 //
    (ULONG*)&G.SaveData.ExData0[0],        // 36 //
    (ULONG*)&G.SaveData.ExData1[0],        // 37 //
    (ULONG*)&G.SaveData.ExData2[0],        // 38 //
    (ULONG*)&G.SaveData.ExData3[0],        // 39 //
};

#endif      // _FLG_ADDR_H_
