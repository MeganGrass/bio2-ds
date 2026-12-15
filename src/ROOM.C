/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ROOM.C
 */

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <STRINGS.H>
#include "ROOM.H"
#include "CD.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "ESP.H"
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
#include "PL\PL_ID.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_ZAPPING.H"
#include "MEM_MAP.H"

#include "FILE\FILE_RDT.H"
#include "OVL\TASK_NO.H"

#define RBJ_TBL_OFS     0           // pRbj[] index: offset of the RBJ_ENTRY table
#define RBJ_NUM         1           // pRbj[] index: entry count
#define RBJ_DROP        0x80000000  // Rbj_set_flg bit of the current entry (shifted once per entry)

#define RbjPtr(ofs)     ((UCHAR*)pG->pRoom->pRbj + (ofs))  // address ofs bytes into the RBJ data
#define RbjDataOfs(n)   (*(ULONG*)(((n) * sizeof(RBJ_ENTRY)) + (ULONG)pG->pRoom->pRbj + pG->pRoom->pRbj[RBJ_TBL_OFS]))      // entry n Data_ofs
#define RbjSeqOfs(n)    (*(ULONG*)(pG->pRoom->pRbj[RBJ_TBL_OFS] + (((n) * sizeof(RBJ_ENTRY)) + (ULONG)pG->pRoom->pRbj) + 4))  // entry n Seq_ofs

UCHAR Room_set_task_wait; // Set_room sleeps while nonzero; nothing sets it nonzero

VOID Set_room(VOID)
{
    register GLOBAL* pG = &G;
    register ULONG i;
    register ULONG Size;        // bytes of the RDT read
    register ULONG* pRcut;      // cursor over the room header pointers
    register ENEMY_WORK* pEm;   // the player work, viewed as an enemy work
    register ENEMY_WORK** ppEm; // cursor over the enemy pointer table
    register UCHAR old_pl_id;   // player id before the change; selects whether life is restored

    pEm = (ENEMY_WORK*)&pG->Player;
    pG->Rbj_set_flg = 0;
    pG->Player.pOn_om = NULL;
    // keeps STAT_SAVEGAME_EX and bits 20-31
    pG->Status_flg &= STAT_SAVEGAME_EX | STAT_CAM_CHANGE | STAT_INSPECT | STAT_BG_CLEAR | STAT_INF_WEAPON_USED | STAT_SKIP_UPDATE | STAT_4TH_SURVIVOR | STAT_EASY_MODE | STAT_TIMER | STAT_SUB_PLAYER | STAT_SAVEGAME_ARR | STAT_SCENARIO_B | STAT_PLAYER;
    pG->Player.Status_flg &= ~(STATUS_FLG_BIT9 | STATUS_FLG_BIT10);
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
    // clears Ob_model[0] 32 times, not each element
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
                if (Flg_ck(pG->SaveData.Zapping_flg, ZAPPING_EVENT_6) != 0)
                {
                    pG->SaveData.Change_player = 9;
                }
            }
            else
            {
                if (Flg_ck(pG->SaveData.Zapping_flg, ZAPPING_EVENT_5) != 0)
                {
                    pG->SaveData.Change_player = 8;
                }
                if (Flg_ck(pG->SaveData.Zapping_flg, ZAPPING_EVENT_15) != 0)
                {
                    pG->SaveData.Change_player = 10;
                }
            }
        }
        old_pl_id = pEm->Id;
        pEm->Id = (UCHAR)pG->SaveData.Change_player;
        St_chenge_pl((INT)pG->SaveData.Change_player);
        Player_set(pEm);
        *(LONG*)&pEm->Routine_0 = EM_R0_INIT;
        if ((USHORT)pG->SaveData.Change_player >= 0xE && (USHORT)pG->SaveData.Change_player <= 0xF)
        {
            pG->SaveData.Pl_life = pG->Player.Life;
            pG->SaveData.Pl_poison_down = pG->Player.Poison_down;
            pG->SaveData.Pl_poison_timer = pG->Player.Poison_timer;
            pG->Player.Poison_down = 0;
            pG->Player.Poison_timer = 0;
            pG->Player.Life = pG->Player.Max_life;
        }
        else if (PLD_0B < old_pl_id)
        {
            pG->Player.Life = pG->SaveData.Pl_life;
            pG->Player.Poison_down = pG->SaveData.Pl_poison_down;
            pG->Player.Poison_timer = pG->SaveData.Pl_poison_timer;
        }
        St.Pl_chenge_flg = 1;
        // cast passes the halfword unnarrowed, as an unprototyped call
        ((VOID (*)(LONG, LONG))Snd_sys_core_set)(pG->SaveData.Change_player, CORE_VB_STREAM_ROOM);
    }

    Room_set_task_wait = 0;
    Task_sleep(1);

    if (pG->SaveData.Stage_no != (UINT)pG->Font_stage_no)
    {
        pG->Font_stage_no = (UCHAR)pG->SaveData.Stage_no;
        // reads Font_stage_no back, the byte-truncated stage
        Cd_read((ULONG)pG->Font_stage_no + ST1_FONT_TIM, FONT_TIM_BUF, CD_READ_TASK, (UCHAR*)"FONT TIM");
        SetTexturePage(29, 0);
        Mapping_tim(FONT_TIM_BUF);
        Task_sleep(1);
        Pl_set_packet();
    }

    SetTexturePage(5, 13);
    do
    {
        // keeps the store above ahead of the Font_type load
    } while (0);
    if (pG->Font_type != 0)
    {
        Size = Cd_read((ULONG)(USHORT)RoomFile(pG->SaveData.Stage_no, pG->SaveData.Room_no) + RDT_ALT_OFS, (ULONG*)pG->pRoom, CD_READ_TASK, (UCHAR*)"RDT");
    }
    else
    {
        Size = Cd_read((ULONG)(USHORT)RoomFile(pG->SaveData.Stage_no, pG->SaveData.Room_no), (ULONG*)pG->pRoom, CD_READ_TASK, (UCHAR*)"RDT");
    }

    // header offsets become addresses; null stays
    pRcut = &(pG->pRoom)->pEdt0;
    do
    {
        if (*pRcut != NULL)
        {
            *pRcut = (ULONG*)((INT)*pRcut + (INT)pG->pRoom);
        }
        pRcut++;
    } while (pRcut < (ULONG**)(pG->pRoom)->Cut);

    // each cut's pSp offset becomes an address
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

    if ((pG->pRoom)->pVb0 != NULL)
    {
        pG->pFree_work = (UCHAR*)(pG->pRoom)->pVb0;
    }

    pG->pEm = (ENEMY_WORK*)&pG->Player;
    *(LONG*)&pG->Player.Routine_0 = PL_R0_INIT;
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
    ULONG Fsize_read; // bytes of the stage overlay

    Fsize_read = Task_lexecute(TASK_AUX, (INT)G.SaveData.Stage_no + TASK_STAGE1);
    G.pFree_work_head = FREE_WORK_BASE + ((Fsize_read + 3) & 0xFFFFFFFC);
    Task_sleep(1);
}

VOID Replace_rdt(VOID)
{
    GLOBAL* pG = &G;
    ULONG Ent_ofs;  // data offset of the entry
    ULONG Next_ofs; // next entry's Seq_ofs (copy size), then the size to advance Dst_ofs by
    ULONG Keep_num; // entries kept
    ULONG Rbj_num;  // entry count (pRbj[RBJ_NUM])
    ULONG Dst_ofs;  // write offset of the kept data
    ULONG Adj;      // bytes the EDT and VAB header move down
    ULONG Ent_no;

    if (!pG->pRoom->pRbj)
    {
        return;
    }

    Dst_ofs = *(ULONG*)((ULONG)pG->pRoom->pRbj + pG->pRoom->pRbj[RBJ_TBL_OFS]);
    Rbj_num = pG->pRoom->pRbj[RBJ_NUM];

    for (Keep_num = Ent_no = 0; Ent_no < Rbj_num; Ent_no++)
    {
        Ent_ofs = RbjDataOfs(Ent_no);

        if (!(pG->Rbj_set_flg & RBJ_DROP))
        {
            if (Dst_ofs != Ent_ofs)
            {
                ULONG Diff; // bytes the entry's data moves down
                ULONG Size; // bytes of data to move

                if (Ent_no == Rbj_num - 1)
                {
                    Size = pG->pRoom->pRbj[RBJ_TBL_OFS] - Ent_ofs;
                }
                else
                {
                    // runs to the next entry's Seq_ofs; the advance below uses its Data_ofs
                    Next_ofs = RbjSeqOfs(Ent_no + 1);
                    Size = Next_ofs - Ent_ofs;
                }

                Diff = Ent_ofs - Dst_ofs;
                Memcpy(RbjPtr(Dst_ofs), RbjPtr(Ent_ofs), Size);

                RbjDataOfs(Keep_num) = RbjDataOfs(Ent_no) - Diff;
                RbjSeqOfs(Keep_num) = RbjSeqOfs(Ent_no) - Diff;
            }

            if (Ent_no != Rbj_num - 1)
            {
                Next_ofs = RbjDataOfs(Ent_no + 1) - Ent_ofs;
            }
            else
            {
                Next_ofs = pG->pRoom->pRbj[RBJ_TBL_OFS] - Ent_ofs;
            }
            Dst_ofs += Next_ofs;

            Keep_num++;
        }
        pG->Rbj_set_flg <<= 1;
    }

    Memcpy(RbjPtr(Dst_ofs), RbjPtr(pG->pRoom->pRbj[RBJ_TBL_OFS]), Keep_num * sizeof(RBJ_ENTRY));

    pG->pRoom->pRbj[RBJ_TBL_OFS] = Dst_ofs;
    Dst_ofs += Keep_num * sizeof(RBJ_ENTRY);
    pG->pRoom->pRbj[RBJ_NUM] = Keep_num;

    Adj = (ULONG)pG->pRoom->pEdt0 - ((ULONG)pG->pRoom->pRbj + Dst_ofs);
    Memcpy(RbjPtr(Dst_ofs), pG->pRoom->pEdt0, (ULONG)pG->pRoom->pVb0 - (ULONG)pG->pRoom->pEdt0);

    pG->pRoom->pEdt0 = (ULONG*)((ULONG)pG->pRoom->pEdt0 - Adj);
    pG->pRoom->pVh0 = (ULONG*)((ULONG)pG->pRoom->pVh0 - Adj);

    pG->pFree_work = (UCHAR*)((ULONG)pG->pRoom->pVb0 - Adj);

    Snd_sys_pset();
}

VOID Em_init_move(VOID)
{
    BOOL Stop_save;        // STOP_EM was set and cleared here
    USHORT Type_save;      // Type as found
    USHORT Type_hi;        // EM_TYPE_STOP_FLG bit of Type, restored after the calls
    LONG Timer0_save;      // Timer0 as found; nonzero requests a second call
    UINT Routine;          // Routine_0-3 as a word: 4, Timer0 bits 8-15 less 1, 0, 0 (bytes 1-3 are 0xFF when the bits are 0)
    ENEMY_WORK* pEm;       // enemy being initialised
    ENEMY_WORK** ppEm;     // cursor over the enemy pointer table
    ENEMY_WORK** ppEm_cur; // &G.pEm

    if (StopFlag(STOP_EM))
    {
        G.Stop_flg &= ~STOP_EM;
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
            if ((pEm->Be_flg & EM_BE_ENABLED) != 0)
            {
                Type_save = pEm->Type;
                pEm->Type = Type_save & (USHORT)~EM_TYPE_STOP_FLG;
                Type_hi = Type_save & EM_TYPE_STOP_FLG;
                Timer0_save = pEm->Timer0;
                ((EM_ROUTINE)G.pEnemy[pEm->Id + 0x12])(pEm);
                if ((INT)Timer0_save != 0)
                {
                    Routine = (((INT)Timer0_save & 0xFF00U) - 0x100) | PL_R0_SCENARIO;
                    *(UINT*)&pEm->Routine_0 = Routine;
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
        G.Stop_flg |= STOP_EM;
    }
}
