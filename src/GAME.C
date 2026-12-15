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

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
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
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_COMMON.H"
#include "FLAG\FLAG_DOORDEMO.H"
#include "FLAG\FLAG_ITEM.H"
#include "FLAG\FLAG_MESSAGE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "FLAG\FLAG_ZAPPING.H"
#include "INPUT\PAD_DEF.H"
#include "MSG\MSG_PRINT.H"
#include "OVL\TASK_NO.H"
#include "ROOM\ROOM.H"
#include "SCE\SCE_FADE.H"
#include "PL\PL_ID.H"
#include "STAGE\STAGE.H"

// last printed digit of the count-up timer (SYS_4TH_SURVIVOR), indexed by Col % 9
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

GAME Game;              // door sequence state, player light, per-frame move flag
PDEMO demo_tbl0;        // demo playback record, loaded by TITLE.C
UCHAR Key_idx_last_2;   // SaveData.Key_idx saved by TITLE.C when a demo starts, restored when it ends

VOID Game_loop(VOID)
{
    register GLOBAL* pG = &G;
    static INT Stop_bak;        // G.Stop_flg saved across a transition, restored when the fade-in ends
    static ULONG Status_bak;    // Status_flg of the last frame that reached the normal update path
    register SHORT Time_cnt;    // frame count within the timer second; counts frames after SYS_TIMER_EXPIRED
    register SHORT Col;         // timer's last digit: printed as is when counting down, Timer_col_tbl index when counting up

    Title_game_init();
    Task_sleep(1);
    Time_cnt = 0;
    G.Stop_flg = 0;
    Stop_bak = 0;
    Col = 8;
    if (!SysFlag(SYS_EX_BATTLE))
    {
        goto first;
    }
    if (!Flg_ck(G.SaveData.Common_flg, COMMON_FLG_254))
    {
        Task_execute(TASK_SUB, pEx_battle);
        Flg_on(G.SaveData.Common_flg, COMMON_FLG_254);
    }
    goto first;
    do
    {
        Game.Move_flg = 0;
        if (PauseCnt != 0)
        {
            goto trans;
        }
        if (SysFlag(SYS_TIMER_EXPIRED))
        {
            if (++Time_cnt == 16)
            {
                Task_lexecute(TASK_SUB, TASK_DIEDEMO);
                Moji.Mess_flg = 0;
                Time_cnt = -30000;
            }
            goto trans;
        }
        if (SysFlag(SYS_DEMO_MODE))
        {
            if (!Game.Doordemo_flg && pG->Pdemo_cnt > Demo.Pdemo_cnt)
            {
                pG->SaveData.Key_idx = Key_idx_last_2;
                G.Stop_flg |= STOP_MASK;
                if (SkipState != SKIP_NONE)
                {
                    FadeSet(0, FADE_BLEND_SUB, 2048, FADE_MASK_RGB, 1);
                }
                else
                {
                    FadeSet(0, FADE_BLEND_SUB, 512, FADE_MASK_RGB, 1);
                }
                Game.Doordemo_flg = DOORDEMO_SCREEN;
            }
        }
        switch (Game.Doordemo_flg)
        {
        case DOORDEMO_WAIT:
            if (MessageFlag(MESS_ON))
            {
                break;
            }
            if (!Fade_status(0))
            {
                break;
            }
            G.Stop_flg |= STOP_MASK;
            if (!StatFlag(STAT_STATUS_SCREEN) && !SysFlag(SYS_SAVE_GAME))
            {
                if (SysFlag(SYS_EX_BATTLE))
                {
                    if (BombFlag(pG->SaveData.Item_flg) == BOMB_FLG_ALL)
                    {
                        Flg_on(pG->SaveData.Zapping_flg, ZAPPING_EVENT_63);
                    }
                    if (SysFlag(SYS_EX_BATTLE) && Flg_ck(pG->SaveData.Zapping_flg, ZAPPING_EVENT_63))
                    {
                        goto ex_door;
                    }
                }
                G.System_flg |= SYS_FADE_OUT;
                BgSetMode(BG_MODE_NONE, 0, 0, 0);
            ex_door:
                pG->Stop_flg = 0;
                Stop_bak = 0;
                G.System_flg |= SYS_CURTAIN_OFF;
                Set_door();
                goto fade_in;
            }
            FadeSet(0, FADE_BLEND_SUB, 6144, FADE_MASK_RGB, 1);
            Game.Doordemo_flg = DOORDEMO_SCREEN;
        case DOORDEMO_SCREEN:
            if (!Fade_status(0))
            {
                break;
            }
            FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
            FadeAdjust(0, 0x7FFF, 255, 255, 255, (RECT*)NULL);
            Task_sleep(2);
            if (SysFlag(SYS_DEMO_MODE) && pG->Pdemo_cnt > Demo.Pdemo_cnt)
            {
                Snd_key_off_all();
                goto exit_loop;
            }
            pG->Stop_flg = 0;
            Stop_bak = 0;
            G.System_flg |= SYS_CURTAIN_OFF;
            if (StatFlag(STAT_STATUS_SCREEN))
            {
                if (SysFlag(SYS_CONFIG))
                {
                    G.System_flg &= ~SYS_CONFIG;
                    Task_lexecute(TASK_SUB, TASK_CONFIG);
                    Task_sleep(1);
                    Pl_set_packet();
                }
                else
                {
                    Task_execute(TASK_SUB, Status);
                    Task_sleep(1);
                }
                Stop_bak = *(ULONG*)&Game.Stop_bak;
                *(ULONG*)&Game.Stop_bak = 0;
                G.Status_flg &= ~STAT_PL_BUSY;
                G.Status_flg &= ~STAT_STATUS_SCREEN;
            }
            else if (SysFlag(SYS_SAVE_GAME))
            {
                G.System_flg &= ~SYS_SAVE_GAME;
                Task_lexecute(TASK_SUB, TASK_MEM_CARD);
                Stop_bak = *(ULONG*)&Game.Stop_bak;
                *(ULONG*)&Game.Stop_bak = 0;
                Task_sleep(1);
                G.System_flg &= ~SYS_MEM_CARD;
                Pl_set_packet();
                Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
                goto first;
            }
            Task_sleep(1);
            Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
        case DOORDEMO_PLAYER_RESET:
        first:
            pG->pEm = (ENEMY_WORK*)&pG->Player;
            *(LONG*)&pG->Player.Routine_0 = PL_R0_INIT;
            Player_move((ENEMY_WORK*)&pG->Player);
        fade_in:
            Stop_bak |= pG->Stop_flg;
            G.System_flg &= ~SYS_CURTAIN_OFF;
            G.Stop_flg |= (STOP_MASK & ~STOP_ESP);
            FadeSet(0, FADE_BLEND_SUB, -6144, FADE_MASK_RGB, 1);
            if (SysFlag(SYS_4TH_SURVIVOR) && *(ULONG*)&pG->SaveData.Stage_no == GetStageRoom(STAGE_1, ROOM_11C))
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
        case DOORDEMO_STOP:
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
        case DOORDEMO_HOLD:
            while (Game.Doordemo_flg == DOORDEMO_HOLD)
            {
                Task_sleep(1);
            }
            break;
        case DOORDEMO_WINDOWS:
            Task_execute(TASK_SUB, Windows);
            Game.Doordemo_flg = DOORDEMO_IDLE;
            goto loop_end;
        }
        if (StatFlag(STAT_SKIP_UPDATE))
        {
            goto ev_check;
        }
        if (StatFlag(STAT_TIMER))
        {
            register ULONG Flg = PRINT_GREEN; // Print14 colour, red under one minute
            if (SysFlag(SYS_4TH_SURVIVOR))
            {
                if (Time_cnt >= 30 || !(Status_bak & STAT_TIMER))
                {
                    Time_cnt = 0;
                    Col = 0;
                    pG->SaveData.Count_down_timer++;
                }
                // Print14 variadic words go on the stack (PRINT14_VA)
                ((PRINT14_VA)Print14)(0x68, 0x20, PRINT_GREY, MOJI_PRI_TEXT, (UCHAR*)"%2d^%d%d=%d%d", (SHORT)(pG->SaveData.Count_down_timer / 60), (SHORT)((pG->SaveData.Count_down_timer % 60) / 10), (SHORT)((pG->SaveData.Count_down_timer % 60) % 10), (SHORT)(Time_cnt / 3), Timer_col_tbl[(SHORT)(Col % 9)]);
                if (pG->SaveData.Count_down_timer == 5999 && Time_cnt == 27)
                {
                    goto col_reset;
                }
                if (!Game.Doordemo_flg && Fade_status(0) && *(ULONG*)&pG->SaveData.Stage_no != GetStageRoom(STAGE_1, ROOM_11C))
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
                ((PRINT14_VA)Print14)(0x68, 0x20, Flg, MOJI_PRI_TEXT, (UCHAR*)"%2d^%d%d=%d%d", (SHORT)(pG->SaveData.Count_down_timer / 60), (SHORT)((pG->SaveData.Count_down_timer % 60) / 10), (SHORT)((pG->SaveData.Count_down_timer % 60) % 10), 9 - (SHORT)(Time_cnt / 3), Col);
            }
            else
            {
                Print14(104, 32, PRINT_RED, MOJI_PRI_FRONT, (UCHAR*)" 0^00=00");
            }
            if (pG->SaveData.Count_down_timer < 0)
            {
                if (!Game.Doordemo_flg && Fade_status(0) && Task_status(TASK_SUB) == TCB_FREE)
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
        if (!StatFlag(STAT_CAM_LOCK))
        {
            Cut_check(0);
        }
        Sce_scheduler();
        if (Task_status(TASK_SUB) == TCB_FREE)
        {
            if (pG->SaveData.Cut_no == pG->Next_cut_no && Main.Bg_chg_flg == BG_CHG_NONE && !Game.Doordemo_flg && !StatFlag(STAT_PL_BUSY) && !StopFlag(STOP_PAD) && !pG->Player.Damage_cnt && !SysFlag(SYS_GAME_OVER | SYS_MOVIE))
            {
                if (KeyTrgPad1(PAD_SELECT) && !StatFlag(STAT_STATUS_SCREEN))
                {
                    G.System_flg |= SYS_CONFIG;
                    G.Status_flg |= STAT_STATUS_SCREEN;
                }
#ifdef LOCALE_JA_JP
                if (KeyTrgPad1(PAD_START) && !StatFlag(STAT_CINESCO))
                {
                    G.Status_flg |= STAT_STATUS_SCREEN;
                }
#endif
                if (KeyPress(KEY_STATUS) && !StatFlag(STAT_CINESCO))
                {
                    G.Status_flg |= STAT_STATUS_SCREEN;
#ifdef LOCALE_JA_JP
                    St.St_type = ST_TYPE_MAP;
#endif
                }
                if (StatFlag(STAT_STATUS_SCREEN))
                {
                    G.Status_flg |= STAT_PL_BUSY;
                    Game.Doordemo_flg = DOORDEMO_WAIT;
                    Game.Stop_bak = pG->Stop_flg;
                    G.Stop_flg |= STOP_MASK;
                    if (St.St_type != ST_TYPE_ITEM_GET)
                    {
                        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, (VECTOR*)NULL);
                    }
                    goto trans;
                }
            }
        }
        {
            register ENEMY_WORK* pEm;
            register ENEMY_WORK** ppEm;
            register LONG x;            // enemy x minus player x
            register LONG z;            // enemy z minus player z
            register ENEMY_WORK* pPl;   // player work as an enemy slot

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
                    pG->Em_move_tbl[pEm->Id - PLD_COUNT](pEm);
                }
            }
            pG->pEm = pEm = (ENEMY_WORK*)&pG->Player;
            if (!(pG->Player.Type & EM_TYPE_STOP_FLG))
            {
                static VECTOR V; // player front position tested against SCA
                Player_move(pEm);
                Oba_ck_em2(pEm);
                Sca_ck_em(pEm, SCA_PL);
                Set_front_pos(pEm);
                V.vx = pG->Player.Fpos_x;
                V.vz = pG->Player.Fpos_z;
                pG->Player.Sca_info |= Sca_ck_hit(&V, 450, 1 << pG->Player.nFloor, SCA_PL) << PL_SCA_FRONT_SHIFT;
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
        if (SysFlag(SYS_GAME_OVER) && Task_status(TASK_SUB) == TCB_FREE && Main.Bg_chg_flg == BG_CHG_NONE && G.SaveData.Cut_no == G.Next_cut_no)
        {
            Task_lexecute(TASK_SUB, TASK_DIEDEMO);
            G.System_flg &= ~SYS_GAME_OVER;
        }
    trans:
        if (StatFlag(STAT_MIRROR_MATRIX))
        {
            Mirror_matrix_set();
        }
        if (!SysFlag(SYS_PSP_OFF))
        {
            Psp_trans();
        }
        SetSpadStack();
        if (Game.Plight_flg & 1)
        {
            Gun_light_set();
        }
        {
            register ENEMY_WORK* pEm;
            register ENEMY_WORK** ppEm;
            for (ppEm = &pG->pEnemy[0]; ppEm != pG->ppEnemy_end; ppEm++)
            {
                pG->pEm = pEm = *ppEm;
                if (pEm->Be_flg & EM_BE_ENABLED)
                {
                    register KAGE_WORK* pKage = (KAGE_WORK*)pEm->pKage_work;
                    if (pEm == (ENEMY_WORK*)&pG->Player)
                    {
                        static VECTOR Kpos;     // shadow position plus the player's shadow offset
                        static SVECTOR Kofs;    // shadow offset rotated by the facing direction
                        Kofs.vx = pG->Player.Kage_ofs;
                        Kofs.vz = 0;
                        Rot_vector(pG->Player.Cdir_y, &Kofs, &Kofs);
                        Kpos.vx = pKage->pPos->vx + Kofs.vx;
                        Kpos.vy = pKage->pPos->vy;
                        Kpos.vz = pKage->pPos->vz + Kofs.vz;
                        pG->Player.Ground = (SHORT)Sca_get_ground(&Kpos, 0, SCA_GROUND(pG->Player.Sc_id), SCA_GROUND_OM);
                    }
                    else
                    {
                        pEm->Ground = (SHORT)Sca_get_ground(pKage->pPos, 0, SCA_GROUND(pEm->Sc_id), SCA_GROUND_OM);
                    }
                    if (pEm->pTbefore_func)
                    {
                        pEm->pTbefore_func(pEm);
                    }
                    Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, (VECTOR*)&pEm->Pos_x);
                    if (StatFlag(STAT_MIRROR_MATRIX))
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
        if (SysFlag(SYS_ENDING))
        {
            BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        }
        Task_sleep(1);
        if (SysFlag(SYS_ENDING))
        {
            Task_lchain(TASK_ENDING);
        }
    } while (SysFlag(SYS_IN_GAME));
    if (!SysFlag(SYS_4TH_SURVIVOR) && !StatFlag(STAT_SCENARIO_B) && SysFlag(SYS_NEW_GAME_DIED | SYS_NEW_GAME) == SYS_NEW_GAME && !Flg_ck(pG->SaveData.Common_flg, COMMON_FLG_6) && !pG->SaveData.Save_cnt)
    {
        G.System_flg |= SYS_NEW_GAME_DIED;
    }
exit_loop:
    Pad_vib_init();
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    if (SysFlag(SYS_DEMO_MODE) && SkipState == SKIP_NONE)
    {
        Init_global();
        LogoSync = LOGO_SYNC_NONE;
        G.System_flg |= SYS_INTRO_PENDING;
        Task_execute(TASK_SUB, Game_pad_wait_task);
    }
    else
    {
        SkipState = SKIP_DEMO;
        Init_global();
    }
    Task_lchain(TASK_TITLE);
}

VOID Game_pad_wait_task(VOID)
{
    while (LogoSync == LOGO_SYNC_NONE)
    {
        Task_sleep(1);
    }
    LogoSync = LOGO_SYNC_NONE;
    Task_exit();
}

VOID Set_door(VOID)
{
    GLOBAL* pG;

    Pad_vib_init();
    pG = &G;
    if (SysFlag(SYS_EX_BATTLE))
    {
        Bgm_unlock_ck();
    }
    G.System_flg |= SYS_DOOR;
    if (!SysFlag(SYS_EX_BATTLE) || !Flg_ck(pG->SaveData.Zapping_flg, ZAPPING_EVENT_63))
    {
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        Task_execute(TASK_SUB, Door_main);
        Task_sleep(1);
        Door_snd_trans();
        Task_sleep(1);
    }
    else
    {
        Dworkext.rno = 0;
        G.Next_cut_no = G.SaveData.Cut_no;
        Task_execute(TASK_SUB, Door_main_ex);
        while (SysFlag(SYS_DOOR))
        {
            if (Dworkext.rno == 4)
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
    G.SaveData.Room_no_old = GetRoom(G.SaveData.Stage_no, G.SaveData.Room_no);
    G.SaveData.Room_no = G.pSce_aot_on->Next_room;
    if (G.SaveData.Stage_no != G.pSce_aot_on->Next_stage % 9)
    {
        G.SaveData.Stage_no = G.pSce_aot_on->Next_stage % 9;
        Set_stage();
    }
    while (StatFlag(STAT_DOOR_LOAD))
    {
        Task_sleep(1);
    }
    Snd_bgm_ck();
    Kage_work_init();
    Kage_work9_init();
    Set_room();
    while (SysFlag(SYS_DOOR))
    {
        Task_sleep(1);
    }
    BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    Cut_check(1);
    Main.Bg_chg_flg = BG_CHG_NEW_CUT;
    Task_sleep(1);
    if (StatFlag(STAT_BG_CLEAR))
    {
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        G.Status_flg &= ~STAT_BG_CLEAR;
    }
}

VOID Gun_light_set(VOID)
{
    LIGHT_CUT_DATA* pLight; // light data of the current cut
    SVECTOR* pV;            // rotated light offset, kept in EspOfs

    pLight = G.pRoom->pLight + G.SaveData.Cut_no;
    Memcpy(Game.Plight_bak, pLight, 40);
    pLight->Mode[2] = 0;
    pLight->L[2] = 1;
    pV = EspOfs;
    pV->vx = 1200;
    EspOfs->vz = 0;
    Rot_vector(G.Player.Cdir_y, pV, pV);
    Game.Plight_pos.vy = -2400;
    Game.Plight_col[0] = 0xFF;
    Game.Plight_col[1] = 0xE6;
    Game.Plight_col[2] = 0xA0;
    Game.Plight_pos.vx = G.Player.Pos_x + pV->vx;
    Game.Plight_pos.vz = G.Player.Pos_z + EspOfs->vz;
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
            UCHAR Col_lvl = 0x7F; // minimum for Col[2][0]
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
    Memcpy(&G.pRoom->pLight[G.SaveData.Cut_no], Game.Plight_bak, 40);
    if (Game.Plight_cnt >= 2)
    {
        Game.Plight_flg = 0;
        Game.Plight_cnt = 0;
    }
}
