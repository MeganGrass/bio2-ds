/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ROOM.C
 */

#include "DEF\TYPES.H"
#include "GAME.H"
#include <STRINGS.H>
#include "ROOM.H"
#include "CD.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "OMA.H"
#include "PLAYER.H"
#include "PSP.H"
#include "SCE0.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "DOOR.H"
#include "GAME.H"
#include "SCE1.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"

// file number offset to the alternate RDT block (Font_type != 0): Set_room adds it to the
// Rdt_tbl entry to load the room's A-prefixed file instead
#define RDT_ALT_OFS (ROOMA000_RDT - ROOM1000_RDT)

// ROOMxxxx_RDT names (FILECODE.H), room list 1. in lists 2-5 and 7, some room numbers hold
// CONFIG_BIN instead of an RDT
USHORT Rdt_tbl1[30] =
{
    ROOM1000_RDT,   // 0 //
    ROOM1010_RDT,   // 1 //
    ROOM1020_RDT,   // 2 //
    ROOM1030_RDT,   // 3 //
    ROOM1040_RDT,   // 4 //
    ROOM1050_RDT,   // 5 //
    ROOM1060_RDT,   // 6 //
    ROOM1070_RDT,   // 7 //
    ROOM1080_RDT,   // 8 //
    ROOM1090_RDT,   // 9 //
    ROOM10A0_RDT,   // 10 //
    ROOM10B0_RDT,   // 11 //
    ROOM10C0_RDT,   // 12 //
    ROOM10D0_RDT,   // 13 //
    ROOM10E0_RDT,   // 14 //
    ROOM10F0_RDT,   // 15 //
    ROOM1100_RDT,   // 16 //
    ROOM1110_RDT,   // 17 //
    ROOM1120_RDT,   // 18 //
    ROOM1130_RDT,   // 19 //
    ROOM1140_RDT,   // 20 //
    ROOM1150_RDT,   // 21 //
    ROOM1160_RDT,   // 22 //
    ROOM1170_RDT,   // 23 //
    ROOM1180_RDT,   // 24 //
    ROOM1190_RDT,   // 25 //
    ROOM11A0_RDT,   // 26 //
    ROOM11B0_RDT,   // 27 //
    ROOM11C0_RDT,   // 28 //
    ROOM11D0_RDT    // 29 //

};

// ROOMxxxx_RDT names (FILECODE.H), room list 2
USHORT Rdt_tbl2[28] =
{
    ROOM2000_RDT,   // 0 //
    ROOM2010_RDT,   // 1 //
    ROOM2020_RDT,   // 2 //
    ROOM2030_RDT,   // 3 //
    ROOM2040_RDT,   // 4 //
    ROOM2050_RDT,   // 5 //
    ROOM2060_RDT,   // 6 //
    ROOM2070_RDT,   // 7 //
    ROOM2080_RDT,   // 8 //
    ROOM2090_RDT,   // 9 //
    ROOM20A0_RDT,   // 10 //
    ROOM20B0_RDT,   // 11 //
    ROOM20C0_RDT,   // 12 //
    ROOM20D0_RDT,   // 13 //
    ROOM20E0_RDT,   // 14 //
    ROOM20F0_RDT,   // 15 //
    ROOM2100_RDT,   // 16 //
    ROOM2110_RDT,   // 17 //
    ROOM2120_RDT,   // 18 //
    ROOM2130_RDT,   // 19 //
    ROOM2140_RDT,   // 20 //
    ROOM2150_RDT,   // 21 //
    ROOM2160_RDT,   // 22 //
    CONFIG_BIN,     // 23 //
    CONFIG_BIN,     // 24 //
    ROOM2190_RDT,   // 25 //
    ROOM21A0_RDT,   // 26 //
    ROOM21B0_RDT    // 27 //

};

// ROOMxxxx_RDT names (FILECODE.H), room list 3
USHORT Rdt_tbl3[16] =
{
    ROOM3000_RDT,   // 0 //
    ROOM3010_RDT,   // 1 //
    ROOM3020_RDT,   // 2 //
    ROOM3030_RDT,   // 3 //
    ROOM3040_RDT,   // 4 //
    ROOM3050_RDT,   // 5 //
    ROOM3060_RDT,   // 6 //
    ROOM3070_RDT,   // 7 //
    ROOM3080_RDT,   // 8 //
    ROOM3090_RDT,   // 9 //
    ROOM30A0_RDT,   // 10 //
    ROOM30B0_RDT,   // 11 //
    ROOM30C0_RDT,   // 12 //
    ROOM30D0_RDT,   // 13 //
    CONFIG_BIN,     // 14 //
    CONFIG_BIN      // 15 //

};

// ROOMxxxx_RDT names (FILECODE.H), room list 4
USHORT Rdt_tbl4[20] =
{
    ROOM4000_RDT,   // 0 //
    ROOM4010_RDT,   // 1 //
    ROOM4020_RDT,   // 2 //
    ROOM4030_RDT,   // 3 //
    ROOM4040_RDT,   // 4 //
    ROOM4050_RDT,   // 5 //
    CONFIG_BIN,     // 6 //
    ROOM4070_RDT,   // 7 //
    ROOM4080_RDT,   // 8 //
    ROOM4090_RDT,   // 9 //
    ROOM40A0_RDT,   // 10 //
    ROOM40B0_RDT,   // 11 //
    ROOM40C0_RDT,   // 12 //
    ROOM40D0_RDT,   // 13 //
    ROOM40E0_RDT,   // 14 //
    ROOM40F0_RDT,   // 15 //
    ROOM4100_RDT,   // 16 //
    CONFIG_BIN,     // 17 //
    CONFIG_BIN,     // 18 //
    CONFIG_BIN      // 19 //

};

// ROOMxxxx_RDT names (FILECODE.H), room list 5
USHORT Rdt_tbl5[12] =
{
    ROOM5000_RDT,   // 0 //
    ROOM5010_RDT,   // 1 //
    ROOM5020_RDT,   // 2 //
    ROOM5030_RDT,   // 3 //
    ROOM5040_RDT,   // 4 //
    ROOM5050_RDT,   // 5 //
    ROOM5060_RDT,   // 6 //
    ROOM5070_RDT,   // 7 //
    ROOM5080_RDT,   // 8 //
    ROOM5090_RDT,   // 9 //
    CONFIG_BIN,     // 10 //
    CONFIG_BIN      // 11 //

};

// ROOMxxxx_RDT names (FILECODE.H), room list 6
USHORT Rdt_tbl6[24] =
{
    ROOM6000_RDT,   // 0 //
    ROOM6010_RDT,   // 1 //
    ROOM6020_RDT,   // 2 //
    ROOM6030_RDT,   // 3 //
    ROOM6040_RDT,   // 4 //
    ROOM6050_RDT,   // 5 //
    ROOM6060_RDT,   // 6 //
    ROOM6070_RDT,   // 7 //
    ROOM6080_RDT,   // 8 //
    ROOM6090_RDT,   // 9 //
    ROOM60A0_RDT,   // 10 //
    ROOM60B0_RDT,   // 11 //
    ROOM60C0_RDT,   // 12 //
    ROOM60D0_RDT,   // 13 //
    ROOM60E0_RDT,   // 14 //
    ROOM60F0_RDT,   // 15 //
    ROOM6100_RDT,   // 16 //
    ROOM6110_RDT,   // 17 //
    ROOM6120_RDT,   // 18 //
    ROOM6130_RDT,   // 19 //
    ROOM6140_RDT,   // 20 //
    ROOM6150_RDT,   // 21 //
    ROOM6160_RDT,   // 22 //
    ROOM6170_RDT    // 23 //

};

// ROOMxxxx_RDT names (FILECODE.H), room list 7
USHORT Rdt_tbl7[8] =
{
    ROOM7000_RDT,   // 0 //
    ROOM7010_RDT,   // 1 //
    ROOM7020_RDT,   // 2 //
    ROOM7030_RDT,   // 3 //
    ROOM7040_RDT,   // 4 //
    CONFIG_BIN,     // 5 //
    CONFIG_BIN,     // 6 //
    CONFIG_BIN      // 7 //

};

// RDT table pointers, indexed by stage
ULONG* Rdt_tbl[7] =
{
    (ULONG*)Rdt_tbl1, // 0 //
    (ULONG*)Rdt_tbl2, // 1 //
    (ULONG*)Rdt_tbl3, // 2 //
    (ULONG*)Rdt_tbl4, // 3 //
    (ULONG*)Rdt_tbl5, // 4 //
    (ULONG*)Rdt_tbl6, // 5 //
    (ULONG*)Rdt_tbl7  // 6 //
};

// enemy routine, called as G.pEnemy[Id + 0x12](pEm): indexing past pEnemy[34] reaches
// G.Em_move_tbl[Id - 0x10]
typedef VOID (*EM_ROUTINE)(ENEMY_WORK* pEm);

VOID Set_room(VOID)
{
    register tagGLOBAL* pG = &G;    // local alias for global game state G
    register ULONG i;    // loop counter
    register ULONG Size;            // value returned by Cd_read for the RDT, added to pFree_work
    register ULONG* pRcut;          // walks the room header's pointer table while relocating entries
    register ENEMY_WORK* pEm;       // the player work area, viewed as an enemy work
    register ENEMY_WORK** ppEm;     // walks the enemy pointer table while resetting slots
    register UCHAR old_pl_id;       // player id before the change, selects whether life is restored

    pEm = (ENEMY_WORK*)&pG->Player;
    pG->Rbj_set_flg = 0;
    pG->Player.pOn_om = (OBJ_MODEL_WORK*)0;
    // keeps STAT_ bit 14 and bits 20-31, clears all the others
    pG->Status_flg &= 0xFFF04000;
    pG->Player.Status_flg &= 0xF9FF;
    pG->pFree_work = pG->pFree_work_head;
    pG->pRoom = (ROOM_WORK*)pG->pFree_work_head;
    Snd_bgm_set();
    pG->ppEnemy_end = &pG->pEnemy[2];
    pG->Enemy_num = 0;
    ppEm = &pG->pEnemy[1];
    i = 0x21;
    do
    {
        *ppEm++ = (ENEMY_WORK*)&pG->Em_default;
    } while (--i);
    pG->Em_bin_info[0].Use = 0;
    pG->Em_bin_info[1].Use = 0;
    pG->pObj_work_end = pG->Ob_model;
    // the index is fixed at 0: only Ob_model[0].Be_flg is cleared, 32 times
    for (i = 0; i < 32; i++)
    {
        pG->Ob_model[0].Be_flg = 0;
    }

    if ((USHORT)pEm->Id != pG->SaveData.Change_player)
    {
        if (pG->SaveData.Change_player < 0xC)
        {
            if ((pG->SaveData.Change_player & 1U) != 0)
            {
                if (Flg_ck(pG->SaveData.Zapping_flg, 6) != 0)
                {
                    pG->SaveData.Change_player = 9;
                }
            }
            else
            {
                if (Flg_ck(pG->SaveData.Zapping_flg, 5) != 0)
                {
                    pG->SaveData.Change_player = 8;
                }
                if (Flg_ck(pG->SaveData.Zapping_flg, 0xF) != 0)
                {
                    pG->SaveData.Change_player = 10;
                }
            }
        }
        old_pl_id = pEm->Id;
        pEm->Id = (UCHAR)pG->SaveData.Change_player;
        St_chenge_pl((INT)pG->SaveData.Change_player);
        Player_set(pEm);
        *(LONG*)&pEm->Routine_0 = 0;
        if ((UINT)((USHORT)pG->SaveData.Change_player - 0xE) < 2)
        {
            pG->SaveData.Pl_life = pG->Player.Life;
            pG->SaveData.Pl_poison_down = pG->Player.Poison_down;
            pG->SaveData.Pl_poison_timer = pG->Player.Poison_timer;
            pG->Player.Poison_down = 0;
            pG->Player.Poison_timer = 0;
            pG->Player.Life = pG->Player.Max_life;
        }
        else if (0xB < old_pl_id)
        {
            pG->Player.Life = pG->SaveData.Pl_life;
            pG->Player.Poison_down = pG->SaveData.Pl_poison_down;
            pG->Player.Poison_timer = pG->SaveData.Pl_poison_timer;
        }
        St.Pl_chenge_flg = 1;
        // cast: the signed halfword is passed unnarrowed, as if called without a prototype
        ((VOID (*)(LONG, LONG))Snd_sys_core_set)(pG->SaveData.Change_player, 1);
    }

    Room_set_task_wait = 0;
    Task_sleep(1);

    if (pG->SaveData.Stage_no != (UINT)pG->Dummy8[0])
    {
        pG->Dummy8[0] = (UCHAR)pG->SaveData.Stage_no;
        // Dummy8[0] is read back here, giving the byte-truncated stage number, rather than re-masking Stage_no
        Cd_read((ULONG)pG->Dummy8[0] + ST1_FONT_TIM, (ULONG*)PLDFile, 1, (UCHAR*)"FONT TIM");
        // Ctpage (low byte) and Cclut (high byte) are stored together as one halfword
        *(USHORT*)&G.Ctpage = 0x001D;
        Mapping_tim((ULONG*)PLDFile);
        Task_sleep(1);
        Pl_set_packet();
    }

    *(USHORT*)&G.Ctpage = 0x0D05;
    do
    {
        // keeps the halfword store above ahead of the Font_type load below
    } while (0);
    if (pG->Font_type != 0)
    {
        Size = Cd_read((ULONG)((USHORT*)Rdt_tbl[pG->SaveData.Stage_no])[pG->SaveData.Room_no] + RDT_ALT_OFS, (ULONG*)pG->pRoom, 1, (UCHAR*)"RDT");
    }
    else
    {
        Size = Cd_read((ULONG)((USHORT*)Rdt_tbl[pG->SaveData.Stage_no])[pG->SaveData.Room_no], (ULONG*)pG->pRoom, 1, (UCHAR*)"RDT");
    }

    // relocate room-internal pointers (non-null entries) to absolute addresses
    pRcut = &(pG->pRoom)->pEdt0;
    do
    {
        if (*pRcut != (ULONG*)0)
        {
            *pRcut = (ULONG*)((INT)*pRcut + (INT)pG->pRoom);
        }
        pRcut++;
    } while (pRcut < (ULONG**)(pG->pRoom)->Cut);

    // each cut's pSp byte offset becomes absolute (added as integers, not by pointer arithmetic)
    for (i = 0; i < (pG->pRoom)->nCut; i++)
    {
        (pG->pRoom)->pRcut[i].pSp = (ULONG*)((INT)(pG->pRoom)->pRcut[i].pSp + (INT)pG->pRoom);
    }

    pG->pFree_work += Size;

    for (i = 0; i < (pG->pRoom)->nOmodel; i++)
    {
        (pG->pRoom)->pOmodel[i].Tim_adr = (ULONG*)((INT)(pG->pRoom)->pOmodel[i].Tim_adr + (INT)pG->pRoom);
        (pG->pRoom)->pOmodel[i].Tmd_adr = (ULONG*)((INT)(pG->pRoom)->pOmodel[i].Tmd_adr + (INT)pG->pRoom);
    }

    Cut_change((INT)pG->SaveData.Cut_no);
    Esp_init_R();
    Snd_sys_room_set();
    Sce_model_init();
    Snd_bgm_play_ck();

    if ((pG->pRoom)->pVb0 != (ULONG*)0)
    {
        pG->pFree_work = (UCHAR*)(pG->pRoom)->pVb0;
    }

    pG->pEm = (ENEMY_WORK*)&pG->Player;
    *(LONG*)&pG->Player.Routine_0 = 0;
    Player_move((ENEMY_WORK*)&pG->Player);
    Sce_scheduler_set();
    Snd_sys_enem_set();
    Rbj_set();
    Psp_init0();
    Em_set();
    Em_init_move();
    Psp_init1();

    while (Room_set_task_wait != 0)
    {
        Task_sleep(1);
    }
    St_room_set();
}

VOID Set_stage(VOID)
{
    ULONG Fsize_read;  // size of the loaded stage file, in bytes

    Fsize_read = Task_lexecute(2, (INT)G.SaveData.Stage_no + 8);
    G.pFree_work_head = Free_work_base + ((Fsize_read + 3) & 0xFFFFFFFC);
    Task_sleep(1);
}

VOID Replace_rdt(VOID)
{
    GLOBAL* pG = &G; // local alias for global game state G
    ULONG Ent_ofs;   // start offset of the entry being examined
    ULONG Next_ofs;  // the next entry's Seq_ofs (for the copy size), then the distance to advance Dst_ofs by
    ULONG Keep_num;  // entries kept after the flag filter
    ULONG Rbj_num;   // number of RBJ entries (pRbj[1])
    ULONG Dst_ofs;   // running destination offset for kept data
    ULONG Adj;       // bytes the tail of the RDT shifts down by after compaction
    ULONG Ent_no;    // index of the entry being examined

    if (!pG->pRoom->pRbj)
    {
        return;
    }

    Dst_ofs = *(ULONG*)((ULONG)pG->pRoom->pRbj + pG->pRoom->pRbj[0]);
    Rbj_num = pG->pRoom->pRbj[1];

    for (Keep_num = Ent_no = 0; Ent_no < Rbj_num; Ent_no++)
    {
        Ent_ofs = *(ULONG*)((Ent_no * sizeof(RBJ_ENTRY)) + (ULONG)pG->pRoom->pRbj + pG->pRoom->pRbj[0]);

        if (!(pG->Rbj_set_flg & 0x80000000))
        {
            if (Dst_ofs != Ent_ofs)
            {
                ULONG Diff;  // distance the entry moves down by
                ULONG Size;  // byte size of the entry's data

                if (Ent_no == Rbj_num - 1)
                {
                    Size = pG->pRoom->pRbj[0] - Ent_ofs;
                }
                else
                {
                    // +12 is the next entry's Seq_ofs, while the advance below uses its Data_ofs (+8)
                    Next_ofs = *(ULONG*)((Ent_no * sizeof(RBJ_ENTRY)) + (ULONG)pG->pRoom->pRbj + pG->pRoom->pRbj[0] + 12);
                    Size = Next_ofs - Ent_ofs;
                }

                Diff = Ent_ofs - Dst_ofs;
                Memcpy((UCHAR*)pG->pRoom->pRbj + Dst_ofs, (UCHAR*)pG->pRoom->pRbj + Ent_ofs, Size);

                *(ULONG*)((Keep_num * sizeof(RBJ_ENTRY)) + (ULONG)pG->pRoom->pRbj + pG->pRoom->pRbj[0]) = *(ULONG*)((Ent_no * sizeof(RBJ_ENTRY)) + (ULONG)pG->pRoom->pRbj + pG->pRoom->pRbj[0]) - Diff;
                *(ULONG*)(pG->pRoom->pRbj[0] + ((Keep_num * sizeof(RBJ_ENTRY)) + (ULONG)pG->pRoom->pRbj) + 4) = *(ULONG*)(pG->pRoom->pRbj[0] + ((Ent_no * sizeof(RBJ_ENTRY)) + (ULONG)pG->pRoom->pRbj) + 4) - Diff;
            }

            if (Ent_no != Rbj_num - 1)
            {
                Next_ofs = *(ULONG*)((Ent_no * sizeof(RBJ_ENTRY)) + (ULONG)pG->pRoom->pRbj + pG->pRoom->pRbj[0] + 8) - Ent_ofs;
            }
            else
            {
                Next_ofs = pG->pRoom->pRbj[0] - Ent_ofs;
            }
            Dst_ofs += Next_ofs;

            Keep_num++;
        }
        pG->Rbj_set_flg <<= 1;
    }

    Memcpy((UCHAR*)pG->pRoom->pRbj + Dst_ofs, (UCHAR*)pG->pRoom->pRbj + pG->pRoom->pRbj[0], Keep_num * sizeof(RBJ_ENTRY));

    pG->pRoom->pRbj[0] = Dst_ofs;
    Dst_ofs += Keep_num * sizeof(RBJ_ENTRY);
    pG->pRoom->pRbj[1] = Keep_num;

    Adj = (ULONG)pG->pRoom->pEdt0 - ((ULONG)pG->pRoom->pRbj + Dst_ofs);
    Memcpy((UCHAR*)pG->pRoom->pRbj + Dst_ofs, pG->pRoom->pEdt0, (ULONG)pG->pRoom->pVb0 - (ULONG)pG->pRoom->pEdt0);

    pG->pRoom->pEdt0 = (ULONG*)((ULONG)pG->pRoom->pEdt0 - Adj);
    pG->pRoom->pVh0 = (ULONG*)((ULONG)pG->pRoom->pVh0 - Adj);

    pG->pFree_work = (UCHAR*)((ULONG)pG->pRoom->pVb0 - Adj);

    Snd_sys_pset();
}

VOID Em_init_move(VOID)
{
    BOOL Stop_save;              // set when the stop-flag bit was cleared here and must be restored
    USHORT Type_save;            // enemy Type as found, including the high flag bit
    USHORT Type_hi;              // high flag bit of Type, put back after the init calls
    LONG Timer0_save;            // Timer0 as found; non-zero requests a second call with Routine_0 set to 4
    UINT Routine;                // routine word: Routine_0 = 4, Routine_1 = Timer0 high byte - 1; a zero
                                 // high byte leaves Routine_1 to Routine_3 all 0xFF
    ENEMY_WORK* pEm;             // enemy being initialised
    ENEMY_WORK** ppEm;           // walks the enemy pointer table
    ENEMY_WORK** ppEm_cur;       // points at G.pEm, the current-enemy slot

    if ((G.Stop_flg & 0x20000000) != 0)
    {
        G.Stop_flg &= 0xDFFFFFFF;
        Stop_save = 1;
    }
    else
    {
        Stop_save = 0;
    }

    ppEm = G.pEnemy + 1;
    if (G.ppEnemy_end != G.pEnemy + 1)
    {
        ppEm_cur = &G.pEm;
        do
        {
            pEm = *ppEm;
            *ppEm_cur = pEm;
            if ((pEm->Be_flg & 1) != 0)
            {
                Type_save = pEm->Type;
                pEm->Type = Type_save & 0x7FFF;
                Type_hi = Type_save & 0x8000;
                Timer0_save = pEm->Timer0;
                ((EM_ROUTINE)G.pEnemy[pEm->Id + 0x12])(pEm);
                if ((INT)Timer0_save != 0)
                {
                    Routine = (((INT)Timer0_save & 0xFF00U) - 0x100) | 4;
                    *(UINT*)&pEm->Routine_0 = Routine; // Routine_0 to Routine_3 are the four bytes of Routine
                    pEm->Move_no = (UCHAR)Timer0_save;
                    pEm->Sce_flg = pEm->Timer1;
                    ((EM_ROUTINE)G.pEnemy[pEm->Id + 0x12])(pEm);
                }
                pEm->Type |= Type_hi;
            }
            ppEm++;
        } while (ppEm != G.ppEnemy_end);
    }

    if (Stop_save)
    {
        G.Stop_flg |= 0x20000000;
    }
}

UCHAR Room_set_task_wait; // Set_room clears it and later sleeps while nonzero; no nonzero store found
