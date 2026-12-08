/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\GAME.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "GAME.H"
#include "DOOR.H"
#include "DOOR_EX.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "EX_BATTLE.H"
#include "JOINT.H"
#include "LINE_SCR.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "OBA.H"
#include "OM.H"
#include "PAD.H"
#include "PC_SYS.H"
#include "PLAYER.H"
#include "PSP.H"
#include "ROOM.H"
#include "SCA.H"
#include "SCE0.H"
#include "SCE_AT.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "TITLE.H"
#include "TRANS.H"
#include "DEF\FLAG.H"
#include "DEF\PAD_DEF.H"
#include "DEF\PRINT.H"

// Last printed digit of the count-up timer display (SYS_TIMER), indexed by Col % 9.
static SCHAR Timer_col_tbl[9] =
{
    0, // 0 //
    3, // 1 //
    6, // 2 //
    1, // 3 //
    4, // 4 //
    7, // 5 //
    2, // 6 //
    5, // 7 //
    9  // 8 //
};

tagGAME Game;           // main game work area: door state, light work, move/doordemo flags
PDEMO demo_tbl0;        // demo playback record, read from a PDEMOxx.DAT file by TITLE.C
UCHAR Key_idx_last_2;   // key config index saved before a demo replaces it; restored when the demo times out

VOID Game_loop(VOID)
{
    register tagGLOBAL* pG = &G; // local alias for global G state
    static INT Stop_bak; // Stop_flg saved across a door/status transition and restored on fade-in
    static ULONG Status_bak; // Status_flg from the last frame that reached the normal update path
    register SHORT Time_cnt; // frame count within the current timer second; also counts frames after SYS_TIMER_EXPIRED
    register SHORT Col; // drives the timer's last digit: printed directly when counting down, a Timer_col_tbl index when counting up

    Title_game_init();
    Task_sleep(1);
    Time_cnt = 0;
    G.Stop_flg = 0;
    Stop_bak = 0;
    Col = 8;
    if (!(G.System_flg & SYS_EX_BATTLE))
    {
        goto first;
    }
    if (!Flg_ck(G.SaveData.Common_flg, COMMON_FLG_EX_STARTED))
    {
        Task_execute(1, pEx_battle);
        Flg_on(G.SaveData.Common_flg, COMMON_FLG_EX_STARTED);
    }
    goto first;
    do
    {
        Game.Move_flg = 0;
        if (Main.Padoff_stop_flg[0][0])
        {
            goto trans;
        }
        if (G.System_flg & SYS_TIMER_EXPIRED)
        {
            if (++Time_cnt == 16)
            {
                Task_lexecute(1, 2);
                Moji.Mess_flg = 0;
                Time_cnt = -30000;
            }
            goto trans;
        }
        if (G.System_flg & SYS_DEMO_MODE)
        {
            if (!Game.Doordemo_flg && pG->Pdemo_cnt > demo_tbl0.Pdemo_cnt)
            {
                pG->SaveData.Key_idx = Key_idx_last_2;
                G.Stop_flg |= STOP_MASK;
                if (Main.Padoff_stop_flg[1][1])
                {
                    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x800, FADE_MASK_RGB, 1);
                }
                else
                {
                    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x200, FADE_MASK_RGB, 1);
                }
                Game.Doordemo_flg = DOORDEMO_ROOM_SWAP;
            }
        }
        switch (Game.Doordemo_flg)
        {
        case DOORDEMO_FADE_OUT:
            if (Moji.Mess_flg & MESS_ON)
            {
                break;
            }
            if (!Fade_status(0))
            {
                break;
            }
            G.Stop_flg |= STOP_MASK;
            if (!(G.Status_flg & STAT_STATUS_SCREEN) && !(G.System_flg & SYS_SAVE_GAME))
            {
                if (G.System_flg & SYS_EX_BATTLE)
                {
                    if (*(UCHAR*)&pG->SaveData.Item_flg[7] == 0xFF)
                    {
                        Flg_on(pG->SaveData.Zapping_flg, ZAPPING_EVENT_63);
                    }
                    if ((G.System_flg & SYS_EX_BATTLE) && Flg_ck(pG->SaveData.Zapping_flg, ZAPPING_EVENT_63))
                    {
                        goto ex_door;
                    }
                }
                G.System_flg |= SYS_FADE_OUT;
                Bg_set_mode(BG_MODE_NONE, RGB(0, 0, 0));
            ex_door:
                pG->Stop_flg = 0;
                Stop_bak = 0;
                G.System_flg |= SYS_DOOR_INIT;
                Set_door();
                goto fade_in;
            }
            Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x1800, FADE_MASK_RGB, 1);
            Game.Doordemo_flg = DOORDEMO_ROOM_SWAP;
        case DOORDEMO_ROOM_SWAP:
            if (!Fade_status(0))
            {
                break;
            }
            Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
            Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), (RECT*)NULL);
            Task_sleep(2);
            if ((G.System_flg & SYS_DEMO_MODE) && pG->Pdemo_cnt > demo_tbl0.Pdemo_cnt)
            {
                Snd_key_off_all();
                goto exit_loop;
            }
            pG->Stop_flg = 0;
            Stop_bak = 0;
            G.System_flg |= SYS_DOOR_INIT;
            if (G.Status_flg & STAT_STATUS_SCREEN)
            {
                if (G.System_flg & SYS_CONFIG)
                {
                    G.System_flg &= ~SYS_CONFIG;
                    Task_lexecute(1, 4);
                    Task_sleep(1);
                    Pl_set_packet();
                }
                else
                {
                    Task_execute(1, Status);
                    Task_sleep(1);
                }
                Stop_bak = *(ULONG*)&Game.Stop_bak;
                *(ULONG*)&Game.Stop_bak = 0;
                G.Status_flg &= ~STAT_PL_BUSY;
                G.Status_flg &= ~STAT_STATUS_SCREEN;
            }
            else if (G.System_flg & SYS_SAVE_GAME)
            {
                G.System_flg &= ~SYS_SAVE_GAME;
                Task_lexecute(1, 1);
                Stop_bak = *(ULONG*)&Game.Stop_bak;
                *(ULONG*)&Game.Stop_bak = 0;
                Task_sleep(1);
                G.System_flg &= ~SYS_CARD_LOAD;
                Pl_set_packet();
                Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
                goto first;
            }
            Task_sleep(1);
            Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
        case DOORDEMO_PLAYER_RESET:
        first:
            pG->pEm = (ENEMY_WORK*)&pG->Player;
            *(LONG*)&pG->Player.Routine_0 = 0;
            Player_move((ENEMY_WORK*)&pG->Player);
        fade_in:
            Stop_bak |= pG->Stop_flg;
            G.System_flg &= ~SYS_DOOR_INIT;
            G.Stop_flg |= (STOP_MASK & ~STOP_ESP_FX);
            Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x1800, FADE_MASK_RGB, 1);
            if ((G.System_flg & SYS_TIMER) && *(ULONG*)&pG->SaveData.Stage_no == 0x1C0000)
            {
                if (Time_cnt == 0)
                {
                    pG->SaveData.Count_down_timer--;
                    Time_cnt = 29;
                }
                else
                {
                    Time_cnt--;
                }
                Col = Time_cnt;
            }
            Game.Doordemo_flg = DOORDEMO_FADE_IN;
            break;
        case DOORDEMO_STOP_FLG_ONLY:
            Game.Doordemo_flg = DOORDEMO_FADE_IN;
            G.Stop_flg |= STOP_MASK;
            break;
        case DOORDEMO_FADE_IN:
            if (!Fade_status(0))
            {
                Game.Doordemo_flg = DOORDEMO_IDLE;
                pG->Stop_flg = Stop_bak;
            }
            break;
        case DOORDEMO_MOVIE_WAIT:
            while (Game.Doordemo_flg == DOORDEMO_MOVIE_WAIT)
            {
                Task_sleep(1);
            }
            break;
        case DOORDEMO_EXIT_WINDOWS:
            Task_execute(1, Windows);
            Game.Doordemo_flg = DOORDEMO_IDLE;
            goto loop_end;
        }
        if (G.Status_flg & STAT_EVENT_PENDING)
        {
            goto ev_check;
        }
        if (G.Status_flg & STAT_TIMER)
        {
            register ULONG Flg = PRINT_GREEN; // Print14 colour: green normally, red when under one minute
            if (G.System_flg & SYS_TIMER)
            {
                if (Time_cnt >= 30 || !(Status_bak & STAT_TIMER))
                {
                    Time_cnt = 0;
                    Col = 0;
                    pG->SaveData.Count_down_timer++;
                }
                // Print14's variadic words are passed on the stack (see PRINT14_VA)
                ((PRINT14_VA)Print14)(0x68, 0x20, PRINT_GREY, MOJI_PRI(2), (UCHAR*)"%2d^%d%d=%d%d", (SHORT)(pG->SaveData.Count_down_timer / 60), (SHORT)((pG->SaveData.Count_down_timer % 60) / 10), (SHORT)((pG->SaveData.Count_down_timer % 60) % 10), (SHORT)(Time_cnt / 3), Timer_col_tbl[(SHORT)(Col % 9)]);
                if (pG->SaveData.Count_down_timer == 5999 && Time_cnt == 27)
                {
                    goto col_reset;
                }
                if (!Game.Doordemo_flg && Fade_status(0) && *(ULONG*)&pG->SaveData.Stage_no != 0x1C0000)
                {
                    Col = ++Time_cnt;
                }
                goto normal;
            }
            if (Time_cnt >= 30 || !(Status_bak & STAT_TIMER))
            {
                Time_cnt = 0;
                Col = 8;
                pG->SaveData.Count_down_timer--;
            }
            if (pG->SaveData.Count_down_timer < 60)
            {
                Flg = PRINT_RED;
            }
            if (pG->SaveData.Count_down_timer >= 0)
            {
                ((PRINT14_VA)Print14)(0x68, 0x20, Flg, MOJI_PRI(2), (UCHAR*)"%2d^%d%d=%d%d", (SHORT)(pG->SaveData.Count_down_timer / 60), (SHORT)((pG->SaveData.Count_down_timer % 60) / 10), (SHORT)((pG->SaveData.Count_down_timer % 60) % 10), 9 - (SHORT)(Time_cnt / 3), Col);
            }
            else
            {
                Print14(0x68, 0x20, PRINT_RED, MOJI_PRI(0), (UCHAR*)" 0^00=00");
            }
            if (pG->SaveData.Count_down_timer < 0)
            {
                if (!Game.Doordemo_flg && Fade_status(0) && !Task_status(1))
                {
                    G.Status_flg &= ~STAT_TIMER;
                    Time_cnt = 0;
                    G.System_flg |= SYS_TIMER_EXPIRED;
                    Col = 0;
                }
                goto trans;
            }
            if (!Game.Doordemo_flg && Fade_status(0))
            {
                Time_cnt++;
                if ((Col -= 3) <= 0)
                {
                col_reset:
                    Col = 8;
                }
            }
        }
    normal:
        Status_bak = pG->Status_flg;
        if (pG->Front_func)
        {
            pG->Front_func();
        }
        if (!(G.Status_flg & STAT_CAM_LOCK))
        {
            Cut_check(0);
        }
        Sce_scheduler();
        if (!Task_status(1))
        {
            if (pG->SaveData.Cut_no == pG->Next_cut_no && !Main.Bg_chg_flg && !Game.Doordemo_flg && !(G.Status_flg & STAT_PL_BUSY) && !(G.Stop_flg & STOP_PAD_LOCK) && !pG->Player.Damage_cnt && !(G.System_flg & (SYS_GAME_OVER | SYS_MOVIE)))
            {
                if ((G.Padd1_trg & PAD_SELECT) && !(G.Status_flg & STAT_STATUS_SCREEN))
                {
                    G.System_flg |= SYS_CONFIG;
                    G.Status_flg |= STAT_STATUS_SCREEN;
                }
#ifdef LOCALE_JA_JP
                if ((G.Padd1_trg & PAD_START) && !(G.Status_flg & STAT_CINESCO))
                {
                    G.Status_flg |= STAT_STATUS_SCREEN;
                }
#endif
                if ((G.Key_trg & KEY_STATUS) && !(G.Status_flg & STAT_CINESCO))
                {
                    G.Status_flg |= STAT_STATUS_SCREEN;
#ifdef LOCALE_JA_JP
                    St.St_type = ST_TYPE_MAP;
#endif
                }
                if (G.Status_flg & STAT_STATUS_SCREEN)
                {
                    G.Status_flg |= STAT_PL_BUSY;
                    Game.Doordemo_flg = DOORDEMO_FADE_OUT;
                    Game.Stop_bak = pG->Stop_flg;
                    G.Stop_flg |= STOP_MASK;
                    if (St.St_type != ST_TYPE_ITEM_GET)
                    {
                        Snd_se_stad(SOUND_CORE_CONFIRM, (VECTOR*)NULL);
                    }
                    goto trans;
                }
            }
        }
        {
            register ENEMY_WORK* pEm; // enemy being processed
            register ENEMY_WORK** ppEm; // walks the enemy pointer table
            register LONG x; // X distance from the player to the enemy
            register LONG z; // Z distance from the player to the enemy
            register ENEMY_WORK* pPl; // player work viewed as an enemy slot

            SetSpadStack();
            Game.Move_flg |= 1;
            pPl = (ENEMY_WORK*)&pG->Player;
            pG->Room_enemy_flg &= 0xFF;
            for (ppEm = &pG->pEnemy[1]; ppEm != pG->ppEnemy_end; ppEm++)
            {
                pG->pEm = pEm = *ppEm;
                if ((pEm->Be_flg & EM_BE_ENABLED) && !(pEm->Type & EM_TYPE_STOP_FLG))
                {
                    x = pEm->Pos_x - pPl->Pos_x;
                    z = pEm->Pos_z - pPl->Pos_z;
                    pEm->L_pl = SquareRoot0(x * x + z * z);
                    pG->Em_move_tbl[pEm->Id - 0x10](pEm);
                }
            }
            pG->pEm = pEm = (ENEMY_WORK*)&pG->Player;
            if (!(pG->Player.Type & EM_TYPE_STOP_FLG))
            {
                static VECTOR V; // player front position probed for SCA hits
                Player_move(pEm);
                Oba_ck_em2(pEm);
                Sca_ck_em(pEm, 0x8000);
                Set_front_pos(pEm);
                V.vx = pG->Player.Fpos_x;
                V.vz = pG->Player.Fpos_z;
                pG->Player.Sca_info |= Sca_ck_hit(&V, 0x1C2, 1 << pG->Player.nFloor, 0x8000) << 16;
            }
        }
        Om_move();
        Sce_at();
        if (pG->Back_func)
        {
            pG->Back_func();
        }
        ResetSpadStack();
    ev_check:
        if ((G.System_flg & SYS_GAME_OVER) && !Task_status(1) && !Main.Bg_chg_flg && G.SaveData.Cut_no == G.Next_cut_no)
        {
            Task_lexecute(1, 2);
            G.System_flg &= ~SYS_GAME_OVER;
        }
    trans:
        if (G.Status_flg & STAT_MIRROR_MATRIX)
        {
            Mirror_matrix_set();
        }
        if (!(G.System_flg & SYS_PSP_TRANS))
        {
            Psp_trans();
        }
        SetSpadStack();
        if (Game.Plight_flg & 1)
        {
            Gun_light_set();
        }
        {
            register ENEMY_WORK* pEm; // enemy being drawn
            register ENEMY_WORK** ppEm; // walks the enemy pointer table
            for (ppEm = &pG->pEnemy[0]; ppEm != pG->ppEnemy_end; ppEm++)
            {
                pG->pEm = pEm = *ppEm;
                if (pEm->Be_flg & EM_BE_ENABLED)
                {
                    register KAGE_WORK* pKage = (KAGE_WORK*)pEm->pKage_work; // shadow work of this enemy
                    if (pEm == (ENEMY_WORK*)&pG->Player)
                    {
                        static VECTOR Kpos; // shadow position with the player's shadow offset applied
                        static SVECTOR Kofs; // player shadow offset rotated by the facing direction
                        Kofs.vx = pG->Player.Kage_ofs;
                        Kofs.vz = 0;
                        Rot_vector(pG->Player.Cdir_y, &Kofs, &Kofs);
                        Kpos.vx = pKage->pPos->vx + Kofs.vx;
                        Kpos.vy = pKage->pPos->vy;
                        Kpos.vz = pKage->pPos->vz + Kofs.vz;
                        pG->Player.Ground = (SHORT)Sca_get_ground(&Kpos, 0, (UINT)pG->Player.Sc_id << 8, 0);
                    }
                    else
                    {
                        pEm->Ground = (SHORT)Sca_get_ground(pKage->pPos, 0, (UINT)pEm->Sc_id << 8, 0);
                    }
                    if (pEm->pTbefore_func)
                    {
                        pEm->pTbefore_func(pEm);
                    }
                    Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, (VECTOR*)&pEm->Pos_x);
                    if (G.Status_flg & STAT_MIRROR_MATRIX)
                    {
                        Mirror_trans(pEm);
                    }
                    MulKage(pKage, pEm->Ground, pEm->Cdir_y, (pEm->Be_flg & KAGE_MASK) >> EM_BE_SHADOW_SHIFT);
                    if (pEm->pTafter_func)
                    {
                        pEm->pTafter_func(pEm);
                    }
                    pEm->Old_x = pEm->Pos_x;
                    pEm->Old_y = pEm->Pos_y;
                    pEm->Old_z = pEm->Pos_z;
                    pEm->Old_x2 = pEm->Atd[0].X;
                    pEm->Old_y2 = pEm->Atd[0].Y;
                    pEm->Old_z2 = pEm->Atd[0].Z;
                }
            }
        }
        if (Game.Plight_flg)
        {
            Gun_light_reset();
        }
        Kage_work_sort();
        Kage_work9_sort();
        Om_trans();
        if (Game.Move_flg)
        {
            Esp_move();
        }
        Prim_trans();
        Scr_effect();
        ResetSpadStack();
    loop_end:
        if (G.System_flg & SYS_ENDING)
        {
            Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
        }
        Task_sleep(1);
        if (G.System_flg & SYS_ENDING)
        {
            Task_lchain(6);
        }
    } while (G.System_flg & SYS_IN_GAME);
    if (!(G.System_flg & SYS_TIMER) && !(G.Status_flg & STAT_SCENARIO_B) && (G.System_flg & (SYS_FRESH_START | SYS_NEW_GAME)) == SYS_NEW_GAME && !Flg_ck(pG->SaveData.Common_flg, COMMON_FLG_6) && !pG->SaveData.Save_cnt)
    {
        G.System_flg |= SYS_FRESH_START;
    }
exit_loop:
    Pad_vib_init();
    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
    if ((G.System_flg & SYS_DEMO_MODE) && !Main.Padoff_stop_flg[1][1])
    {
        Init_global();
        Main.Padoff_stop_flg[0][1] = 0;
        G.System_flg |= SYS_INTRO_PENDING;
        Task_execute(1, Game_pad_wait_task);
    }
    else
    {
        Main.Padoff_stop_flg[1][1] = 1;
        Init_global();
    }
    Task_lchain(0);
}

VOID Game_pad_wait_task(VOID)
{
    while (Main.Padoff_stop_flg[0][1] == 0)
    {
        Task_sleep(1);
    }
    Main.Padoff_stop_flg[0][1] = 0;
    Task_exit();
}

VOID Set_door(VOID)
{
    tagGLOBAL* pG; // local alias for global G state

    Pad_vib_init();
    pG = &G;
    if (G.System_flg & SYS_EX_BATTLE)
    {
        Bgm_unlock_ck();
    }
    G.System_flg |= SYS_DOOR_PROCESS;
    if (!(G.System_flg & SYS_EX_BATTLE) || !Flg_ck(pG->SaveData.Zapping_flg, ZAPPING_EVENT_63))
    {
        Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
        Task_execute(1, Door_main);
        Task_sleep(1);
        Door_snd_trans();
        Task_sleep(1);
    }
    else
    {
        Door_exb_work.rno = 0;
        G.Next_cut_no = G.SaveData.Cut_no;
        Task_execute(1, Door_main_ex);
        while (G.System_flg & SYS_DOOR_PROCESS)
        {
            if (Door_exb_work.rno == 4)
            {
                break;
            }
            Task_sleep(1);
        }
    }
    G.Player.Pos_x = G.Player.Sca_old_x = G.Player.Old_x = G.pSce_aot_on->Next_pos_x;
    G.Player.Pos_y = G.Player.Old_y = G.pSce_aot_on->Next_pos_y;
    G.Player.Pos_z = G.Player.Sca_old_z = G.Player.Old_z = G.pSce_aot_on->Next_pos_z;
    G.Player.Cdir_y = G.pSce_aot_on->Next_cdir_y;
    G.Player.nFloor = G.pSce_aot_on->Next_nfloor;
    G.Player.Ground = -(G.Player.nFloor * 1800);
    G.SaveData.Cut_no = G.Next_cut_no = G.pSce_aot_on->Next_cut;
    G.SaveData.Room_no_old = G.SaveData.Room_no + (G.SaveData.Stage_no + 1) * 256;
    G.SaveData.Room_no = G.pSce_aot_on->Next_room;
    if (G.SaveData.Stage_no != G.pSce_aot_on->Next_stage % 9)
    {
        G.SaveData.Stage_no = G.pSce_aot_on->Next_stage % 9;
        Set_stage();
    }
    while (G.Status_flg & STAT_DOOR_LOAD)
    {
        Task_sleep(1);
    }
    Snd_bgm_ck();
    Kage_work_init();
    Kage_work9_init();
    Set_room();
    while (G.System_flg & SYS_DOOR_PROCESS)
    {
        Task_sleep(1);
    }
    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    Cut_check(1);
    Main.Bg_chg_flg = 1;
    Task_sleep(1);
    if (G.Status_flg & STAT_DOOR_BG_CLEAR)
    {
        Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
        G.Status_flg &= ~STAT_DOOR_BG_CLEAR;
    }
}

VOID Gun_light_set(VOID)
{
    LIGHT_CUT_DATA* pLight; // light cut data of the current camera cut
    SVECTOR* pV; // scratch vector holding the rotated gun-light offset

    pLight = G.pRoom->pLight + G.SaveData.Cut_no;
    Memcpy(Game.Plight_bak, pLight, 0x28);
    pLight->Mode[2] = 0;
    pLight->L[2] = 1;
    pV = ESP_PM_TMP;
    pV->vx = 0x4B0;
    ESP_PM_TMP->vz = 0;
    Rot_vector(G.Player.Cdir_y, pV, pV);
    Game.Plight_pos.vy = -0x960;
    Game.Plight_col[0] = 0xFF;
    Game.Plight_col[1] = 0xE6;
    Game.Plight_col[2] = 0xA0;
    Game.Plight_pos.vx = G.Player.Pos_x + pV->vx;
    Game.Plight_pos.vz = G.Player.Pos_z + ESP_PM_TMP->vz;
    switch (Game.Plight_cnt)
    {
    case 0:
        if (pLight->Col[2][0] < 0xFF)
        {
            pLight->Col[2][0] = 0xFF;
        }
        if (pLight->Col[2][1] < Game.Plight_col[1])
        {
            pLight->Col[2][1] = Game.Plight_col[1];
        }
        if (pLight->Col[2][2] < Game.Plight_col[2])
        {
            pLight->Col[2][2] = Game.Plight_col[2];
        }
        Game.Plight_cnt++;
        break;
    case 1:
        {
            UCHAR Col_lvl = 0x7F; // level Col[2][0] is raised to when lower
            if (pLight->Col[2][0] < Col_lvl)
            {
                pLight->Col[2][0] = Col_lvl;
            }
        }
        if (pLight->Col[2][1] < Game.Plight_col[1] >> 1)
        {
            pLight->Col[2][1] = Game.Plight_col[1] >> 1;
        }
        if (pLight->Col[2][2] < Game.Plight_col[2] >> 1)
        {
            pLight->Col[2][2] = Game.Plight_col[2] >> 1;
        }
        Game.Plight_cnt++;
        break;
    }
    pLight->Pos[2][0] = Game.Plight_pos.vx;
    pLight->Pos[2][1] = Game.Plight_pos.vy;
    pLight->Pos[2][2] = Game.Plight_pos.vz;
    pLight->L[2] = 6000;
}

VOID Gun_light_reset(VOID)
{
    Memcpy(&G.pRoom->pLight[G.SaveData.Cut_no], Game.Plight_bak, 0x28);
    if (Game.Plight_cnt >= 2)
    {
        Game.Plight_flg = 0;
        Game.Plight_cnt = 0;
    }
}
