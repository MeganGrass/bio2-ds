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

// RDT list index: +125 selects the alternate block (Font_type != 0)
#define RDT_ALT_OFS 0x7D

// ROOMxxxx_RDT names (FILECODE.H), room list 1
USHORT Rdt_tbl1[30] =
{
    ROOM1000_RDT, ROOM1010_RDT, ROOM1020_RDT, ROOM1030_RDT,
    ROOM1040_RDT, ROOM1050_RDT, ROOM1060_RDT, ROOM1070_RDT,
    ROOM1080_RDT, ROOM1090_RDT, ROOM10A0_RDT, ROOM10B0_RDT,
    ROOM10C0_RDT, ROOM10D0_RDT, ROOM10E0_RDT, ROOM10F0_RDT,
    ROOM1100_RDT, ROOM1110_RDT, ROOM1120_RDT, ROOM1130_RDT,
    ROOM1140_RDT, ROOM1150_RDT, ROOM1160_RDT, ROOM1170_RDT,
    ROOM1180_RDT, ROOM1190_RDT, ROOM11A0_RDT, ROOM11B0_RDT,
    ROOM11C0_RDT, ROOM11D0_RDT
};

// ROOMxxxx_RDT names (FILECODE.H), room list 2
USHORT Rdt_tbl2[28] =
{
    ROOM2000_RDT, ROOM2010_RDT, ROOM2020_RDT, ROOM2030_RDT,
    ROOM2040_RDT, ROOM2050_RDT, ROOM2060_RDT, ROOM2070_RDT,
    ROOM2080_RDT, ROOM2090_RDT, ROOM20A0_RDT, ROOM20B0_RDT,
    ROOM20C0_RDT, ROOM20D0_RDT, ROOM20E0_RDT, ROOM20F0_RDT,
    ROOM2100_RDT, ROOM2110_RDT, ROOM2120_RDT, ROOM2130_RDT,
    ROOM2140_RDT, ROOM2150_RDT, ROOM2160_RDT, CONFIG_BIN,
    CONFIG_BIN, ROOM2190_RDT, ROOM21A0_RDT, ROOM21B0_RDT
};

// ROOMxxxx_RDT names (FILECODE.H), room list 3
USHORT Rdt_tbl3[16] =
{
    ROOM3000_RDT, ROOM3010_RDT, ROOM3020_RDT, ROOM3030_RDT,
    ROOM3040_RDT, ROOM3050_RDT, ROOM3060_RDT, ROOM3070_RDT,
    ROOM3080_RDT, ROOM3090_RDT, ROOM30A0_RDT, ROOM30B0_RDT,
    ROOM30C0_RDT, ROOM30D0_RDT, CONFIG_BIN, CONFIG_BIN
};

// ROOMxxxx_RDT names (FILECODE.H), room list 4
USHORT Rdt_tbl4[20] =
{
    ROOM4000_RDT, ROOM4010_RDT, ROOM4020_RDT, ROOM4030_RDT,
    ROOM4040_RDT, ROOM4050_RDT, CONFIG_BIN, ROOM4070_RDT,
    ROOM4080_RDT, ROOM4090_RDT, ROOM40A0_RDT, ROOM40B0_RDT,
    ROOM40C0_RDT, ROOM40D0_RDT, ROOM40E0_RDT, ROOM40F0_RDT,
    ROOM4100_RDT, CONFIG_BIN, CONFIG_BIN, CONFIG_BIN
};

// ROOMxxxx_RDT names (FILECODE.H), room list 5
USHORT Rdt_tbl5[12] =
{
    ROOM5000_RDT, ROOM5010_RDT, ROOM5020_RDT, ROOM5030_RDT,
    ROOM5040_RDT, ROOM5050_RDT, ROOM5060_RDT, ROOM5070_RDT,
    ROOM5080_RDT, ROOM5090_RDT, CONFIG_BIN, CONFIG_BIN
};

// ROOMxxxx_RDT names (FILECODE.H), room list 6
USHORT Rdt_tbl6[24] =
{
    ROOM6000_RDT, ROOM6010_RDT, ROOM6020_RDT, ROOM6030_RDT,
    ROOM6040_RDT, ROOM6050_RDT, ROOM6060_RDT, ROOM6070_RDT,
    ROOM6080_RDT, ROOM6090_RDT, ROOM60A0_RDT, ROOM60B0_RDT,
    ROOM60C0_RDT, ROOM60D0_RDT, ROOM60E0_RDT, ROOM60F0_RDT,
    ROOM6100_RDT, ROOM6110_RDT, ROOM6120_RDT, ROOM6130_RDT,
    ROOM6140_RDT, ROOM6150_RDT, ROOM6160_RDT, ROOM6170_RDT
};

// ROOMxxxx_RDT names (FILECODE.H), room list 7
USHORT Rdt_tbl7[8] =
{
    ROOM7000_RDT, ROOM7010_RDT, ROOM7020_RDT, ROOM7030_RDT,
    ROOM7040_RDT, CONFIG_BIN, CONFIG_BIN, CONFIG_BIN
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

// enemy routine, called as G.pEnemy[Id + 0x12](pEm)
typedef VOID (*EM_ROUTINE)(ENEMY_WORK* pEm);

VOID Set_room(VOID)
{
    register tagGLOBAL* pG = &G;
    register ULONG i, ret_val;
    register ULONG* pRcut;
    register ENEMY_WORK* pEm;
    register ENEMY_WORK** ppEm;
    register UCHAR old_pl_id;

    pEm = (ENEMY_WORK*)&pG->Player;
    pG->Rbj_set_flg = 0;
    pG->Player.pOn_om = (OBJ_MODEL_WORK*)0;
    // clears every STAT_ bit except these (0x01104000: unnamed bits 24, 20, 14)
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
        // the signed halfword is passed unnarrowed (lh, no andi), as if called without a prototype
        ((VOID (*)(LONG, LONG))Snd_sys_core_set)(pG->SaveData.Change_player, 1);
    }

    Room_set_task_wait = 0;
    Task_sleep(1);

    if (pG->SaveData.Stage_no != (UINT)pG->Dummy8[0])
    {
        pG->Dummy8[0] = (UCHAR)pG->SaveData.Stage_no;
        // Dummy8[0] is read back here (lbu masks to 0xFF) rather than re-masking Stage_no directly
        Cd_read((ULONG)pG->Dummy8[0] + ST1_FONT_TIM, ((ULONG*)0x801BFA14), 1, (UCHAR*)"FONT TIM");
        // Ctpage (low byte) and Cclut (high byte) are stored together as one halfword
        *(USHORT*)&G.Ctpage = 0x001D;
        Mapping_tim(((ULONG*)0x801BFA14));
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
        ret_val = Cd_read((ULONG)((USHORT*)Rdt_tbl[pG->SaveData.Stage_no])[pG->SaveData.Room_no] + RDT_ALT_OFS, (ULONG*)pG->pRoom, 1, (UCHAR*)"RDT");
    }
    else
    {
        ret_val = Cd_read((ULONG)((USHORT*)Rdt_tbl[pG->SaveData.Stage_no])[pG->SaveData.Room_no], (ULONG*)pG->pRoom, 1, (UCHAR*)"RDT");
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

    // byte offsets in the RDT become absolute (pG->pRoom itself is added, not 4 * pG->pRoom)
    for (i = 0; i < (pG->pRoom)->nCut; i++)
    {
        (pG->pRoom)->pRcut[i].pSp = (ULONG*)((INT)(pG->pRoom)->pRcut[i].pSp + (INT)pG->pRoom);
    }

    pG->pFree_work += ret_val;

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
    ULONG Fsize_read;

    Fsize_read = Task_lexecute(2, (INT)G.SaveData.Stage_no + 8);
    G.pFree_work_head = Free_work_base + ((Fsize_read + 3) & 0xFFFFFFFC);
    Task_sleep(1);
}

VOID Replace_rdt(VOID)
{
    GLOBAL* pG = &G;
    ULONG Ent_ofs;  // start offset of the entry being examined
    ULONG Next_ofs;
    ULONG Keep_num; // entries kept after the flag filter
    ULONG Rbj_num;  // number of RBJ entries (pRbj[1])
    ULONG Dst_ofs;  // running destination offset for kept data
    ULONG Adj;
    ULONG Ent_no;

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
                ULONG Diff, Size;

                if (Ent_no == Rbj_num - 1)
                {
                    Size = pG->pRoom->pRbj[0] - Ent_ofs;
                }
                else
                {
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
    BOOL Stop_save;
    USHORT Type_save;
    USHORT Type_hi;
    LONG Timer0_save;
    UINT Routine;
    ENEMY_WORK* pEm;
    ENEMY_WORK** ppEm;
    ENEMY_WORK** ppEm_cur;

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

UCHAR Room_set_task_wait; // wait flag polled by Set_room's Task_sleep loop
