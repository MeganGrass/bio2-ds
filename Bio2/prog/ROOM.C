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

#include "DEF\TYPES.H"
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
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\MEM_MAP.H"

#include "DEF\FILE_RDT.H"

UCHAR Room_set_task_wait; // Set_room clears it and later sleeps while nonzero; no nonzero store found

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
    pG->Player.pOn_om = NULL;
    // keeps STAT_EX_SAVE and the STAT_ bits 20-31, clears all the others
    pG->Status_flg &= STAT_EX_SAVE | STAT_BG_JUST_DRAWN | STAT_INSPECT | STAT_DOOR_BG_CLEAR | STAT_INF_AMMO | STAT_EVENT_PENDING | STAT_SPECIAL_RUN | STAT_EASY_MODE | STAT_TIMER | STAT_SUB_PLAYER | STAT_ARRANGE_SAVED | STAT_SCENARIO_B | STAT_PLAYER;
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
        *(LONG*)&pEm->Routine_0 = 0;
        if ((USHORT)pG->SaveData.Change_player >= 0xE && (USHORT)pG->SaveData.Change_player <= 0xF)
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
        Cd_read((ULONG)pG->Dummy8[0] + ST1_FONT_TIM, FONT_TIM_BUF, 1, (UCHAR*)"FONT TIM");
        Set_Ctpage(29, 0);
        Mapping_tim(FONT_TIM_BUF);
        Task_sleep(1);
        Pl_set_packet();
    }

    Set_Ctpage(5, 13);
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
        if (*pRcut != NULL)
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

    if ((pG->pRoom)->pVb0 != NULL)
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
    G.pFree_work_head = FREE_WORK_BASE + ((Fsize_read + 3) & 0xFFFFFFFC);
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

    if ((G.Stop_flg & STOP_ENEMY_MOVE) != 0)
    {
        G.Stop_flg &= ~STOP_ENEMY_MOVE;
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
        G.Stop_flg |= STOP_ENEMY_MOVE;
    }
}
