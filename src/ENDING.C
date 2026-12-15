/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ENDING.C
 */

#define _ENDING_C_

#include "PL\PL_BE.H"
#include "TYPES.H"
#include "VIDEO.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <MALLOC.H>
#include <STRINGS.H>
#include "ENDING.H"
#include "CD.H"
#include "EX_BATTLE.H"
#include "MAIN.H"
#include "MEM_CARD.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "PAD.H"
#include "ROOM.H"
#include "SLD.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "MATRIX.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_ITEM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "FLAG\FLAG_ZAPPING.H"
#include "ITEM\ITEM.H"
#include "MEM_MAP.H"
#include "INPUT\PAD_DEF.H"
#include "MSG\MSG_PRINT.H"
#include "OVL\TASK_NO.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_FADE.H"
#include "SCE\SCE_SND.H"
#include "STAGE\STAGE.H"

UCHAR Ending_inittbl_area_0[INIT_TBL_NUM * sizeof(SAVE_DATA)];    // INIT_TBL.DAT (savegame data) load area
POLY_FT4 Ending_ft4_l[2][200];           // double-buffered textured quad pool
SAVE_COPY Ending_save_copy_0;            // copy of the save block from G.SaveData.Game_play_time on

#include "MSG\MSG_ENDING.H"

// fade handlers, indexed by Ending_fade_flg_0 (END_FADE_*)
CODE_PTR Ending_fade_tbl[4] =
{
    Ending_fade_in, // 0 //
    Ending_fade_unk, // 1 //
    Ending_fade_out,  // 2 //
    Ending_exit,     // 3 //
};

// terminator-only row for blank message lines
UCHAR Ending_msg_row_fe[1] =
{
    0xFE    // 0 //
};

#include "SPRITE\SPR_END_STAT.H"
#include "MSG\MSG_END_TBL.H"

#include "SPRITE\SPR_ENDING.H"
#include "FILE\FILE_END.H"

#ifndef DISC2
#ifdef LOCALE_JA_JP
USHORT Ending_tim_unused_0 = 0x1102;    // unread, follows Ending_tim_sect_tbl
USHORT Ending_tim_unused_1 = 0x0211;    // unread, follows Ending_tim_sect_tbl
#else
USHORT Ending_tim_unused_0 = 0xF0D2;    // unread, follows Ending_tim_sect_tbl
USHORT Ending_tim_unused_1 = 0x0014;    // unread, follows Ending_tim_sect_tbl
#endif
#endif

SHORT Ending_scroll_step_0;      // added to Ending_fade_of_y every frame by Ending_main
INT Ending_scrl_spd;             // colour step of the result record fades
INT Ending_msg_col_0;            // character being typed in the current message line
UCHAR Ending_msg_line_work[32];  // partially typed line, 0xFE terminated
UINT Ending_msg_line0;           // line number within the current message page
UINT Ending_type_cnt_type;       // frame counter for typing and the pauses between lines and pages
INT Ending_disp_mode_tbl2;       // scene number of Ending_fade_unk (END_SC_*)
UINT Ending_result_slot_mask_a;  // result records Ending_fade_in switches on when state bit 0x1000 is set
UCHAR Ending_gap07[32];          // unused; keeps the later symbols at their offsets
SHORT Ending_fade_of_y;          // fade 0 level, set by Ending_main
INT Ending_msg_state_tbl0;       // message typing state of Ending_main
ROOM_WORK Ending_room_wrk0;      // room data Ending_init hands to Snd_sys_room_set, pointing into ENDING_LOAD_BUF
UCHAR Ending_fade_flg_0;         // current Ending_fade_tbl handler
UINT Ending_tline_cnt;           // timeline frame counter
UCHAR Ending_msg_col_base_a0;    // first Ending_msg_row_tbl entry of the message page (0 or 11)
UCHAR Ending_load_err_flag_0;    // END_LOAD_ERR_* bits, never read
UCHAR Ending_time_dgt_0[10];     // glyph codes of the clear time and save count (digit + 23)

UCHAR* Ending_stat_work;         // first stat-display record (Ending_stat_rec_tbl)
USHORT Ending_rank_sel_0;        // rank 0 (best) to 4; holds the score total while Ending_score_set computes it
UCHAR Ending_score_item_pos;     // score component from the cure-item use count
UCHAR Ending_score_lif0;         // score component from the save count
UCHAR Ending_score_time_sts;     // score component from the clear time
INT Ending_msg_draw_i;           // message line draw index
POLY_FT4* Ending_packet_ptr;     // next free quad in Ending_ft4_l

ULONG Ending_state_flg_0;        // scene and fade state, END_FLG_* bits
UCHAR Ending_step_f;             // timed scene step: 1 once its first page has been shown
UCHAR Ending_ex_req;             // set by Ending_main for the second message page; the next page end exits
UCHAR Ending_t_hour;             // time-digit scratch (hours)
UCHAR Ending_time_min_no;        // time-digit scratch (minutes)
INT Ending_msg_row_cnt;          // characters typed so far, index into Ending_msg_char_cnt_tbl
UCHAR Ending_time_sc;            // time-digit scratch (seconds)
UCHAR Ending_bonus_v;            // low byte of the save count

#define Ending_time_dig_d10 Ending_time_dgt_0[0] // Ending_time_dgt_0: hours, tens
#define Ending_time_dig_d1  Ending_time_dgt_0[1] // hours, ones
#define Ending_label_chr_a  Ending_time_dgt_0[2] // hour/minute separator
#define Ending_time_dig_h10 Ending_time_dgt_0[3] // minutes, tens
#define Ending_time_dig_h1  Ending_time_dgt_0[4] // minutes, ones
#define Ending_label_chr_b  Ending_time_dgt_0[5] // minute/second separator
#define Ending_time_dig_m10 Ending_time_dgt_0[6] // seconds, tens
#define Ending_time_dig_m1  Ending_time_dgt_0[7] // seconds, ones
#define Ending_bonus_dig_10 Ending_time_dgt_0[8] // save count, tens (blank in the special run)
#define Ending_bonus_dig_1  Ending_time_dgt_0[9] // save count, ones (blank in the special run)

VOID Ending(VOID)
{
    Ending_init();
    if (SysFlag(SYS_EX_BATTLE))
    {
        Ending_main();
        return;
    }
    do
    {
        Ending_fade_tbl[Ending_fade_flg_0]();
        Ending_draw_score();
        Task_sleep(1);
    } while (1);
}

static VOID Ending_init(VOID)
{
    UCHAR cbuf_save;                   // G.Cbuf_id, restored after the fade setup
    ULONG read_size;                   // Cd_read result, 0xFFFFFFFF = failed (retried)
    UCHAR** pFree;                     // &G.pFree_work
    volatile UCHAR frame_pad[0x28];    // unused; stack space between the call arguments and bgm_ctr
    BGMCTR bgm_ctr[4];                 // BGM entry for Snd_bgm_main, via pBgm

    Snd_bgm_fade_ON(0xB4, 24);
    G.Status_flg &= ~STAT_CINESCO;
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    Main.Bg_chg_flg = BG_CHG_NONE;
    KeyRepeat(PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, 8, 3);
    SetGeomScreen(PROJ_ENDING);
    SetGeomOffset(0, 0);
    G.pFree_work = ENDING_LOAD_BUF;
    Main.Vloop = 0;
    Ending_load_err_flag_0 = END_LOAD_ERR_NONE;
    if (SysFlag(SYS_EX_BATTLE))
    {
        do
        {
            read_size = Cd_read(END19_TIM, (ULONG*)G.pFree_work, CD_READ_TASK, (UCHAR*)"END1A_TIM_LD");
        } while (read_size == 0xFFFFFFFF);
        G.Cclut = 17;
        G.Ctpage = 12;
        Mapping_tim((ULONG*)G.pFree_work);
    }
    else
    {
        do
        {
            read_size = Cd_read(END00_TIM, (ULONG*)G.pFree_work, CD_READ_TASK, (UCHAR*)"END00_TIM_LD");
        } while (read_size == 0xFFFFFFFF);
        G.Cclut = 16;
        G.Ctpage = 8;
        Mapping_tim((ULONG*)G.pFree_work);
    }
    do
    {
        read_size = Cd_read(ROOM800_SND, (ULONG*)G.pFree_work, CD_READ_TASK, (UCHAR*)"ROOM800_SND_LD");
    } while (read_size == 0xFFFFFFFF);
    // ROOM800.SND: EDT at +0, VH at +0xC0, VB at +0xCE0
    Ending_room_wrk0.Reverb_lv = 0;
    Ending_room_wrk0.pEdt0 = (ULONG*)ENDING_LOAD_BUF;
    Ending_room_wrk0.pVh0 = (ULONG*)(ENDING_LOAD_BUF + 0xC0);
    Ending_room_wrk0.pVb0 = (ULONG*)(ENDING_LOAD_BUF + 0xCE0);
    pFree = &G.pFree_work;
    G.pRoom = &Ending_room_wrk0;
    *pFree += read_size;
    Snd_sys_room_set();
    Ending_fade_flg_0 = END_FADE_SCENE;
    if (StatFlag(STAT_4TH_SURVIVOR))
    {
        Ending_disp_mode_tbl2 = END_SC_SP_START;
    }
    else
    {
        Ending_disp_mode_tbl2 = END_SC_START;
    }
    if (SysFlag(SYS_EX_BATTLE))
    {
        G.Ex_battle.Level = (UCHAR)G.SaveData.Sce_timer;
        G.Ex_battle.Rec[0] = G.SaveData.Ex_rec[0];
        G.Ex_battle.Rec[1] = G.SaveData.Ex_rec[1];
        G.Ex_battle.Rec[2] = G.SaveData.Ex_rec[2];
        G.Ex_battle.Run_time[0] = G.SaveData.Ex_run_time[0];
        G.Ex_battle.Run_time[1] = G.SaveData.Ex_run_time[1];
        G.Ex_battle.Run_time[2] = G.SaveData.Ex_run_time[2];
        G.Ex_battle.Chara_no = (UCHAR)G.SaveData.Player_life;
    }
    Ending_tline_cnt = 0;
    Ending_state_flg_0 = END_FLG_CLEAR_RECS;
    Ending_result_slot_mask_a = 0;
    // memcpy16 rounds the size up to 0x5A0: 8 bytes past the block (the copies back do the same)
    memcpy16((ULONG*)&Ending_save_copy_0, &G.SaveData.Game_play_time, sizeof(SAVE_COPY));
    Ending_rank_sel_0 = 0;
    Ending_score_time_sts = 0;
    Ending_score_lif0 = 0;
    Ending_score_item_pos = 0;
    Ending_score_set();
    if (SysFlag(SYS_EX_BATTLE))
    {
        do
        {
            Task_sleep(1);
        } while (Fade_rtn != BGM_FADE_IDLE);
        SetBgm(bgm_ctr, 0x38, BGM_NONE);
        pBgm = bgm_ctr;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        SndBgmCtr(BGM_MAIN, BGM_START);
    }
    cbuf_save = G.Cbuf_id;
    G.Cbuf_id = 0;
    FadeAdjust(0, 0xFFFFFFFF, 255, 255, 255, NULL);
    FadeAdjust(1, 0xFFFFFFFF, 255, 255, 255, NULL);
    FadeAdjust(2, 0xFFFFFFFF, 255, 255, 255, NULL);
    FadeAdjust(3, 0xFFFFFFFF, 255, 255, 255, NULL);
    G.Cbuf_id = 1;
    FadeAdjust(0, 0xFFFFFFFF, 255, 255, 255, NULL);
    FadeAdjust(1, 0xFFFFFFFF, 255, 255, 255, NULL);
    FadeAdjust(2, 0xFFFFFFFF, 255, 255, 255, NULL);
    FadeAdjust(3, 0xFFFFFFFF, 255, 255, 255, NULL);
    G.Cbuf_id = cbuf_save;
    return;
}

static VOID Ending_exit(VOID)
{
    INT wait_cnt;   // frames left to wait

    wait_cnt = 60;
    do
    {
        wait_cnt--;
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        Task_sleep(1);
    } while (wait_cnt != 0);
    Init_global();
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    if (SysFlag(SYS_EX_BATTLE))
    {
        G.Ex_battle.Result_on = 1;
    }
    Task_lchain(TASK_TITLE);
    return;
}

static VOID Ending_fade_in(VOID)
{
    ULONG fade_sts;     // Fade_status(0), nonzero once fade 0 is done

    if (EndingFlagCk(END_FLG_FADE_FROM_BLACK))
    {
        fade_sts = Fade_status(0);
        if (fade_sts != 0)
        {
            Ending_fade_flg_0 = END_FADE_SCENE;
            Ending_state_flg_0 ^= END_FLG_FADE_FROM_BLACK;
        }
    }
    else
    {
        FadeSet(0, FADE_BLEND_SUB, -256, FADE_MASK_RGB, 1);
        Ending_fade_flg_0 = END_FADE_FROM_BLACK;
        EndingFlag(END_FLG_FADE_FROM_BLACK);
        if (EndingFlagCk(END_FLG_BG_ROOM))
        {
            BgSetMode(BG_MODE_ROOM, 0, 0, 0);
            Ending_state_flg_0 ^= END_FLG_BG_ROOM;
        }
        else
        {
            BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        }
        if (EndingFlagCk(END_FLG_SHOW_RECS))
        {
            Ending_result_flg_set(Ending_result_slot_mask_a, END_REC_DRAW, 0);
            Ending_result_slot_mask_a = 0;
            Ending_state_flg_0 ^= END_FLG_SHOW_RECS;
        }
    }
    return;
}

static VOID Ending_fade_out(VOID)
{
    ULONG fade_sts;     // Fade_status(0), nonzero once fade 0 is done
    UINT old_state;     // Ending_state_flg_0 before clearing END_FLG_FADE_TO_BLACK
    UINT new_state;     // Ending_state_flg_0 with END_FLG_FADE_TO_BLACK cleared

    if (EndingFlagCk(END_FLG_FADE_TO_BLACK))
    {
        fade_sts = Fade_status(0);
        if (fade_sts != 0)
        {
            old_state = Ending_state_flg_0;
            new_state = old_state ^ END_FLG_FADE_TO_BLACK;
            Ending_state_flg_0 = new_state;
            if ((new_state & END_FLG_NEXT_EXIT) != 0)
            {
                Ending_state_flg_0 = old_state ^ (END_FLG_FADE_TO_BLACK | END_FLG_NEXT_EXIT);
                Ending_fade_flg_0 = END_FADE_EXIT;
            }
            else if ((new_state & END_FLG_NEXT_SCENE) != 0)
            {
                Ending_state_flg_0 = old_state ^ (END_FLG_FADE_TO_BLACK | END_FLG_NEXT_SCENE);
                Ending_fade_flg_0 = END_FADE_SCENE;
            }
            else
            {
                Ending_fade_flg_0 = END_FADE_FROM_BLACK;
            }
            if (EndingFlagCk(END_FLG_CLEAR_RECS))
            {
                Ending_state_flg_0 ^= END_FLG_CLEAR_RECS;
                Ending_result_flg_set(END_REC_ALL, END_REC_OFF, 1);
                Ending_result_rec_tbl[END_HUNK].flg = END_REC_OFF;
                Ending_result_rec_tbl[END_TOFU].flg = END_REC_OFF;
            }
            BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        }
    }
    else
    {
        FadeSet(0, FADE_BLEND_SUB, 256, FADE_MASK_RGB, 1);
        Ending_fade_flg_0 = END_FADE_TO_BLACK;
        EndingFlag(END_FLG_FADE_TO_BLACK);
    }
    return;
}

static VOID Ending_fade_unk(VOID)
{
    SHORT Wait_tbl[2] = { 600, 1200 };    // unused; deliberately not volatile
    BGMCTR bgm_ctr[4];                    // BGM entry via pBgm for Snd_bgm_main and Snd_bgm_sub; only [0] is written

    switch (Ending_disp_mode_tbl2)
    {
    case END_SC_START:
        if (Fade_rtn == BGM_FADE_IDLE)
        {
            if (!StatFlag(STAT_SCENARIO_B))
            {
                SetBgm(bgm_ctr, 0x26, BGM_NONE);
                pBgm = bgm_ctr;
                Seq_ctr[0].Ctrl = 0;
                Seq_ctr[0].Vol.left = 100;
                Seq_ctr[0].Vol.right = 100;
                Snd_bgm_main();
                SndBgmCtr(BGM_MAIN, BGM_START);
                Ending_disp_mode_tbl2 = END_SC_BGM_WAIT;
                Ending_tline_cnt = 0;
            }
            else
            {
                Init_movie_work(MOVIE_R704);
                Ending_disp_mode_tbl2 = END_SC_MOVIE_WAIT;
                Ending_tline_cnt = 0;
            }
        }
        break;

    case END_SC_BGM_WAIT:
        if (Ending_tline_cnt == 300)
        {
            Init_movie_work(MOVIE_R704_2);
            Ending_disp_mode_tbl2 = END_SC_MOVIE_WAIT;
            Ending_tline_cnt = 0;
        }
        break;

    case END_SC_UNUSED_02:
        break;

    case END_SC_MOVIE_WAIT:
        if (!SysFlag(SYS_MOVIE))
        {
            if (!StatFlag(STAT_SCENARIO_B))
            {
                EndingFlag(END_FLG_BG_ROOM);
                Snd_bgm_fade_ON(0xB4, 0x18);
            }
            Ending_disp_mode_tbl2 = END_SC_RANK_INIT;
            Ending_tline_cnt = 0;
        }
        break;

    case END_SC_RANK_INIT:
        if (Fade_rtn == BGM_FADE_IDLE)
        {
            if (!StatFlag(STAT_SCENARIO_B))
            {
                SetBgm(bgm_ctr, BGM_NONE, BGM_NONE);
                pBgm = bgm_ctr;
                Seq_ctr[0].Ctrl = 0;
                Seq_ctr[0].Vol.left = 100;
                Seq_ctr[0].Vol.right = 100;
                Snd_bgm_main();
            }
            if (StatFlag(STAT_PLAYER))
            {
                Ending_tim_load(END_PIC_CLAIRE);
            }
            else
            {
                Ending_tim_load(END_PIC_LEON);
            }
            Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
            EndingFlag(END_FLG_BG_ROOM);
            Ending_fade_in();
            SetBgm(bgm_ctr, 0x2A, BGM_NONE);
            pBgm = bgm_ctr;
            Seq_ctr[0].Ctrl = 0;
            Seq_ctr[0].Vol.left = 100;
            Seq_ctr[0].Vol.right = 100;
            Snd_bgm_main();
            SndBgmCtr(BGM_MAIN, BGM_START);
            Ending_disp_mode_tbl2 = END_SC_RANK;
            Ending_tline_cnt = 0;
            Ending_step_f = 0;
        }
        break;

    case END_SC_RANK:
        if (KeyPressPad1(PAD_START))
        {
            if (Ending_tline_cnt < 300)
            {
                if (Ending_step_f == 0)
                {
                    Ending_tline_cnt = 480;
                }
            }
            else
            {
                if (Ending_step_f == 0)
                {
                    Ending_tline_cnt = 480;
                }
                if (Ending_step_f == 1)
                {
                    Ending_tline_cnt = 1201;
                }
            }
        }
        if (Ending_tline_cnt == 480 && Ending_step_f == 0)
        {
            Ending_result_rec_tbl[Ending_rank_sel_0 + END_RANK].flg = END_REC_SHOW_FADE;
            if (StatFlag(STAT_SCENARIO_B))
            {
                if (StatFlag(STAT_PLAYER))
                {
                    Ending_result_rec_tbl[END_CLAIRE_B].flg = END_REC_SHOW_FADE;
                }
                else
                {
                    Ending_result_rec_tbl[END_LEON_B].flg = END_REC_SHOW_FADE;
                }
            }
            else
            {
                if (StatFlag(STAT_PLAYER))
                {
                    Ending_result_rec_tbl[END_CLAIRE_A].flg = END_REC_SHOW_FADE;
                }
                else
                {
                    Ending_result_rec_tbl[END_LEON_A].flg = END_REC_SHOW_FADE;
                }
            }
            Ending_result_flg_set(EndRecs(END_CONGRATS, END_SAVES), END_REC_SHOW_FADE, 0);
            Ending_scrl_spd = RGB(16, 16, 16);
            Ending_step_f = 1;
            Ending_tline_cnt = 0;
        }
        if (Ending_tline_cnt < 1201)
        {
            break;
        }
        if (EndingFlagCk(END_FLG_ITEM_NEW))
        {
            EndingFlag(END_FLG_SHOW_RECS | END_FLG_CLEAR_RECS);
            Ending_result_slot_mask_a = END_REWARD_SLOT_MASK;
            Ending_disp_mode_tbl2 = END_SC_ITEM;
        }
        else
        {
            Snd_bgm_fade_ON(0xB4, 0x18);
            Ending_disp_mode_tbl2 = END_SC_SAVE;
            EndingFlag(END_FLG_NEXT_SCENE | END_FLG_CLEAR_RECS);
        }
        Ending_fade_out();
        Ending_tline_cnt = 0;
        break;

    case END_SC_ITEM:
        if (Ending_tline_cnt >= 301 && KeyPressPad1(PAD_START))
        {
            Ending_tline_cnt = 901;
        }
        if (Ending_tline_cnt >= 901)
        {
            Snd_bgm_fade_ON(0xB4, 0x18);
            EndingFlag(END_FLG_NEXT_SCENE | END_FLG_CLEAR_RECS);
            Ending_fade_out();
            Ending_disp_mode_tbl2 = END_SC_SAVE;
            Ending_tline_cnt = 0;
        }
        break;

    case END_SC_SAVE:
        if (Fade_rtn != BGM_FADE_IDLE)
        {
            break;
        }
        if (StatFlag(STAT_SCENARIO_B))
        {
            G.Status_flg &= ~STAT_SCENARIO_B;
        }
        else
        {
            G.Status_flg |= STAT_SCENARIO_B;
        }
        if (StatFlag(STAT_PLAYER))
        {
            G.Status_flg &= ~STAT_PLAYER;
        }
        else
        {
            G.Status_flg |= STAT_PLAYER;
        }
        Ending_next_set();
        G.System_flg &= ~SYS_SAVE_GAME;
        Task_lexecute(TASK_SUB, TASK_MEM_CARD);
        Task_sleep(1);
        if (StatFlag(STAT_SCENARIO_B))
        {
            G.Status_flg &= ~STAT_SCENARIO_B;
        }
        else
        {
            G.Status_flg |= STAT_SCENARIO_B;
        }
        if (StatFlag(STAT_PLAYER))
        {
            G.Status_flg &= ~STAT_PLAYER;
        }
        else
        {
            G.Status_flg |= STAT_PLAYER;
        }
        if (!StatFlag(STAT_SCENARIO_B))
        {
            Ending_exit();
            break;
        }
        SetBgm(bgm_ctr, BGM_NONE, BGM_NONE);
        pBgm = bgm_ctr;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        SetBgm(bgm_ctr, BGM_NONE, 0x33);
        pBgm = bgm_ctr;
        Seq_ctr[1].Ctrl = 0;
        Seq_ctr[1].Vol.left = 100;
        Seq_ctr[1].Vol.right = 100;
        Seq_ctr[2].Ctrl = 0;
        Seq_ctr[2].Vol.left = 100;
        Seq_ctr[2].Vol.right = 100;
        Snd_bgm_main();
        Snd_bgm_sub();
        Ending_disp_mode_tbl2 = END_SC_4TH_CHECK;
        Ending_tline_cnt = 0;
        if (!EndingFlagCk(END_FLG_EX_NOTICE))
        {
            break;
        }
        Ending_tim_load(END_PIC_EX_NOTICE);
        Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
        EndingFlag(END_FLG_BG_ROOM);
        Ending_fade_in();
        SndBgmCtr(BGM_SUB0, BGM_START);
        Ending_disp_mode_tbl2 = END_SC_EX_NOTICE;
        Ending_step_f = 0;
        break;

    case END_SC_4TH_CHECK:
        if (EndingFlagCk(END_FLG_4TH_NEW))
        {
            Ending_tim_load(END_PIC_4TH);
            Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
            EndingFlag(END_FLG_BG_ROOM);
            Ending_fade_in();
            SndBgmCtr(BGM_SUB0, BGM_START);
            Ending_disp_mode_tbl2 = END_SC_4TH_NOTICE;
        }
        else
        {
            Ending_disp_mode_tbl2 = END_SC_TOFU_CHECK;
        }
        Ending_tline_cnt = 0;
        // Ending_step_f is 1 except under LOCALE_JA_JP and LOCALE_TEX_PAL; at 1 the count-40
        // steps of cases 9 and 12 never run
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
        Ending_step_f = 0;
#else
        Ending_step_f = 1;
#endif
        break;

    case END_SC_4TH_NOTICE:
        if (KeyPressPad1(PAD_START) && Ending_tline_cnt >= 181 && Ending_step_f == 1)
        {
            Ending_tline_cnt = 341;
        }
        if (Ending_tline_cnt == 40 && Ending_step_f == 0)
        {
            SetEndingFlag(END_UNLOCK_A, END_REC_DRAW);
            Ending_step_f = 1;
        }
        if (Ending_tline_cnt < 341)
        {
            break;
        }
        SetEndingFlag(END_UNLOCK_A, END_REC_OFF);
        EndingFlag(END_FLG_NEXT_SCENE | END_FLG_CLEAR_RECS);
        Ending_fade_out();
        Ending_disp_mode_tbl2 = END_SC_4TH_SAVE;
        Ending_tline_cnt = 0;
        break;

    case END_SC_4TH_SAVE:
        if (Ending_tline_cnt != 60)
        {
            break;
        }
        memcpy16(&G.SaveData.Game_play_time, (ULONG*)&Ending_save_copy_0, sizeof(SAVE_COPY));
        G.System_flg |= SYS_4TH_SURVIVOR;
        Ending_next_set();
        G.System_flg &= ~SYS_SAVE_GAME;
        Task_lexecute(TASK_SUB, TASK_MEM_CARD);
        Task_sleep(1);
        Ending_disp_mode_tbl2 = END_SC_TOFU_CHECK;
        Ending_tline_cnt = 0;
        G.System_flg &= ~SYS_4TH_SURVIVOR;
        break;

    case END_SC_TOFU_CHECK:
        if (EndingFlagCk(END_FLG_TOFU_NEW))
        {
            Ending_tim_load(END_PIC_TOFU);
            Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
            EndingFlag(END_FLG_BG_ROOM);
            Ending_fade_in();
            SndBgmCtr(BGM_SUB0, BGM_START);
            Ending_disp_mode_tbl2 = END_SC_TOFU_NOTICE;
        }
        else
        {
            Ending_disp_mode_tbl2 = END_SC_EXTRA_CHECK;
        }
        Ending_tline_cnt = 0;
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
        Ending_step_f = 0;
#else
        Ending_step_f = 1;
#endif
        break;

    case END_SC_TOFU_NOTICE:
        if (KeyPressPad1(PAD_START) && Ending_tline_cnt >= 181 && Ending_step_f == 1)
        {
            Ending_tline_cnt = 341;
        }
        if (Ending_tline_cnt == 40 && Ending_step_f == 0)
        {
            SetEndingFlag(END_UNLOCK_B, END_REC_DRAW);
            Ending_step_f = 1;
            Ending_tline_cnt = 0;
        }
        if (Ending_tline_cnt < 341)
        {
            break;
        }
        SetEndingFlag(END_UNLOCK_B, END_REC_OFF);
        EndingFlag(END_FLG_NEXT_SCENE | END_FLG_CLEAR_RECS);
        Ending_fade_out();
        Ending_disp_mode_tbl2 = END_SC_TOFU_SAVE;
        Ending_tline_cnt = 0;
        break;

    case END_SC_TOFU_SAVE:
        if (Ending_tline_cnt != 60)
        {
            break;
        }
        memcpy16(&G.SaveData.Game_play_time, (ULONG*)&Ending_save_copy_0, sizeof(SAVE_COPY));
        G.System_flg = G.System_flg | (SYS_4TH_SURVIVOR | SYS_TOFU_SURVIVOR);
        Ending_next_set();
        G.System_flg &= ~SYS_SAVE_GAME;
        Task_lexecute(TASK_SUB, TASK_MEM_CARD);
        Task_sleep(1);
        Ending_disp_mode_tbl2 = END_SC_EXTRA_CHECK;
        G.System_flg &= ~SYS_4TH_SURVIVOR;
        G.System_flg &= ~SYS_TOFU_SURVIVOR;
        Ending_tline_cnt = 0;
        break;

    case END_SC_EXTRA_CHECK:
        if (!EndingFlagCk(END_FLG_EXTRA))
        {
            Ending_exit();
            break;
        }
        Ending_tim_load(END_PIC_EXTRA);
        Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
        EndingFlag(END_FLG_BG_ROOM);
        Ending_fade_in();
        SndBgmCtr(BGM_SUB1, BGM_START);
        Ending_disp_mode_tbl2 = END_SC_EXTRA;
        Ending_tline_cnt = 0;
        Ending_step_f = 0;
        break;

    case END_SC_EXTRA:
        if (Ending_tline_cnt == 40 && Ending_step_f == 0)
        {
            SetEndingFlag(END_EXTRA0, END_REC_SHOW_FADE);
        }
        if (Ending_tline_cnt == 60)
        {
            SetEndingFlag(END_EXTRA2, END_REC_DRAW);
        }
        if (Ending_tline_cnt == 240)
        {
            Ending_result_flg_set(EndRec(END_EXTRA0) | EndRec(END_EXTRA2), END_REC_OFF, 0);
            SetEndingFlag(END_EXTRA1, END_REC_SHOW_FADE);
        }
        if (Ending_tline_cnt == 260)
        {
            SetEndingFlag(END_EXTRA3, END_REC_DRAW);
        }
        if (Ending_tline_cnt < 441)
        {
            break;
        }
        SetEndingFlag(END_EXTRA3, END_REC_OFF);
        EndingFlag(END_FLG_NEXT_SCENE | END_FLG_CLEAR_RECS);
        Ending_fade_out();
        Ending_disp_mode_tbl2 = END_SC_EXTRA_EXIT;
        Ending_tline_cnt = 0;
        break;

    case END_SC_EXTRA_EXIT:
        if (Ending_tline_cnt == 30)
        {
            Ending_result_flg_set(EndRec(END_EXTRA1) | EndRec(END_EXTRA3), END_REC_OFF, 0);
            Ending_exit();
        }
        break;

    case END_SC_SP_START:
        if (Fade_rtn != BGM_FADE_IDLE)
        {
            break;
        }
        SetBgm(bgm_ctr, 0x30, BGM_NONE);
        pBgm = bgm_ctr;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        SndBgmCtr(BGM_MAIN, BGM_START);
        Ending_fade_in();
        Ending_scrl_spd = RGB(16, 16, 16);
        Ending_disp_mode_tbl2 = END_SC_SP_TEXT;
        Ending_tline_cnt = 0;
        break;

    case END_SC_SP_TEXT:
        if (Ending_tline_cnt == 180)
        {
            SetEndingFlag(END_SP_TEXT0, END_REC_SHOW_FADE);
        }
        if (Ending_tline_cnt == 200)
        {
            SetEndingFlag(END_SP_TEXT2, END_REC_DRAW);
        }
        if (Ending_tline_cnt == 500)
        {
            SetEndingFlag(END_SP_TEXT2, END_REC_OFF);
            EndingFlag(END_FLG_NEXT_SCENE | END_FLG_CLEAR_RECS);
            Ending_fade_out();
        }
        if (Ending_tline_cnt == 640)
        {
            SetEndingFlag(END_SP_TEXT1, END_REC_SHOW_FADE);
        }
        if (Ending_tline_cnt == 660)
        {
            SetEndingFlag(END_SP_TEXT3, END_REC_DRAW);
        }
        if (Ending_tline_cnt == 1060)
        {
            SetEndingFlag(END_SP_TEXT3, END_REC_OFF);
            EndingFlag(END_FLG_NEXT_SCENE | END_FLG_CLEAR_RECS);
            Ending_fade_out();
            Snd_bgm_fade_ON(0xB4, 0x18);
        }
        if (Ending_tline_cnt != 1200)
        {
            break;
        }
        Ending_tim_load(SysFlag(SYS_TOFU_SURVIVOR) ? END_PIC_SP_TOFU : END_PIC_SP_4TH);
        Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
        EndingFlag(END_FLG_BG_ROOM);
        Ending_fade_in();
        SetBgm(bgm_ctr, 0x2A, BGM_NONE);
        pBgm = bgm_ctr;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        SndBgmCtr(BGM_MAIN, BGM_START);
        Ending_disp_mode_tbl2 = END_SC_SP_RESULT;
        Ending_tline_cnt = 0;
        Ending_step_f = 0;
        break;

    case END_SC_SP_RESULT:
        // START skips ahead: to count 480 before the page is up (Ending_step_f 0), to 1201
        // (past the fade at 1200) once it has been up for 300 frames
        if (KeyPressPad1(PAD_START))
        {
            if (Ending_tline_cnt < 300)
            {
                if (Ending_step_f == 0)
                {
                    Ending_tline_cnt = 480;
                }
            }
            else
            {
                if (Ending_step_f == 0)
                {
                    Ending_tline_cnt = 480;
                }
                if (Ending_step_f == 1)
                {
                    Ending_tline_cnt = 1201;
                }
            }
        }
        if (Ending_tline_cnt == 480 && Ending_step_f == 0)
        {
            Ending_result_rec_tbl[Ending_rank_sel_0 + END_RANK].flg = END_REC_SHOW_FADE;
            Ending_result_rec_tbl[END_LEON_A].flg = END_REC_OFF;
            Ending_result_rec_tbl[END_CLAIRE_A].flg = END_REC_OFF;
            Ending_result_rec_tbl[END_LEON_B].flg = END_REC_OFF;
            Ending_result_rec_tbl[END_CLAIRE_B].flg = END_REC_OFF;
            Ending_result_flg_set(EndRecs(END_CONGRATS, END_TOTAL_TIME), END_REC_SHOW_FADE, 0);
            if (SysFlag(SYS_TOFU_SURVIVOR))
            {
                Ending_result_rec_tbl[END_HUNK].flg = END_REC_OFF;
                Ending_result_rec_tbl[END_TOFU].flg = END_REC_SHOW_FADE;
            }
            else
            {
                Ending_result_rec_tbl[END_HUNK].flg = END_REC_SHOW_FADE;
                Ending_result_rec_tbl[END_TOFU].flg = END_REC_OFF;
            }
            Ending_scrl_spd = RGB(16, 16, 16);
            Ending_step_f = 1;
            Ending_tline_cnt = 0;
        }
        if (Ending_tline_cnt == 1200)
        {
            Snd_bgm_fade_ON(0xB4, 0x18);
            EndingFlag(END_FLG_NEXT_SCENE | END_FLG_CLEAR_RECS);
            Ending_fade_out();
        }
        if (Ending_tline_cnt >= 1301)
        {
            Ending_exit();
        }
        break;

    case END_SC_EX_NOTICE:
        if (KeyPressPad1(PAD_START) && Ending_tline_cnt >= 181 && Ending_step_f == 1)
        {
            Ending_tline_cnt = 341;
        }
        if (Ending_tline_cnt == 40 && Ending_step_f == 0)
        {
            SetEndingFlag(END_UNLOCK_A, END_REC_DRAW);
            Ending_step_f = 1;
        }
        if (Ending_tline_cnt < 341)
        {
            break;
        }
        SetEndingFlag(END_UNLOCK_A, END_REC_OFF);
        EndingFlag(END_FLG_NEXT_SCENE | END_FLG_CLEAR_RECS);
        Ending_fade_out();
        Ending_disp_mode_tbl2 = END_SC_EX_SAVE;
        Ending_tline_cnt = 0;
        break;

    case END_SC_EX_SAVE:
        if (Ending_tline_cnt != 60)
        {
            break;
        }
        memcpy16(&G.SaveData.Game_play_time, (ULONG*)&Ending_save_copy_0, sizeof(SAVE_COPY));
        G.Status_flg |= STAT_SAVEGAME_EX;
        G.System_flg |= SYS_EX_BATTLE;
        Ending_next_set();
        G.System_flg &= ~SYS_SAVE_GAME;
        Task_lexecute(TASK_SUB, TASK_MEM_CARD);
        Task_sleep(1);
        Ending_disp_mode_tbl2 = END_SC_4TH_CHECK;
        G.Status_flg &= ~STAT_SAVEGAME_EX;
        G.System_flg &= ~SYS_EX_BATTLE;
        Ending_tline_cnt = 0;
        break;

    default:
        break;
    }
    Ending_tline_cnt++;
    return;
}

static VOID Ending_draw_score(VOID)
{
    UCHAR ot_idx;           // ordering-table index (pRec->ot)
    UCHAR ch_idx;           // glyph id from the row's index stream
    USHORT y_pos;           // draw y
    USHORT x_end;           // glyph's right screen x
    USHORT y_end;           // glyph's bottom screen y
    UCHAR u_end;            // glyph's right texel u
    UCHAR v_end;            // glyph's bottom texel v
    POLY_FT4* p;            // next primitive slot (Ending_packet_ptr)
    UINT row_no;            // row counter while scanning Ending_glyph_idx_tbl for 0xFF row ends
    INT scroll_pos;         // pRec->colour after a fade step, tested against the end thresholds
    INT col_word;           // primitive colour word (RGBC)
    INT rem_cnt;            // result records left to draw (starts at 33)
    USHORT x_pos;           // draw x, advanced by each glyph's width
    ENDING_RESULT* pRec;    // current result record
    T_SPR_TBL* pGlyph;      // glyph metrics
    UCHAR* pIdx;            // cursor into the row's glyph-index stream
    UCHAR row_val;
    UCHAR tpage_ofs;        // added to each glyph's tpage word

    pRec = Ending_result_rec_tbl;
    tpage_ofs = 0x80;
    Ending_packet_ptr = Ending_ft4_l[G.Cbuf_id];
    rem_cnt = 33;
    do
    {
        rem_cnt = rem_cnt + -1;
#ifndef LOCALE_JA_JP
        if ((pRec->attr & END_REC_DISABLED) != 0)
        {
            pRec->flg = END_REC_OFF;
        }
#endif
        if ((pRec->flg & END_REC_DRAW) != 0)
        {
            pIdx = Ending_glyph_idx_tbl;
            row_no = 0;
            row_val = pRec->row;
            if (row_val != 0)
            {
                do
                {
                    if (*pIdx == 0xFF)
                    {
                        row_no++;
                    }
                    pIdx++;
                } while (row_val != row_no);
            }
            ot_idx = pRec->ot;
            col_word = FT4_CODE;
            if ((pRec->flg & END_REC_FADE_OUT) != 0)
            {
                col_word = FT4_SEMI_CODE;
                pRec->colour -= Ending_scrl_spd;
                scroll_pos = pRec->colour;
                if (RGB(127, 128, 128) < scroll_pos)
                {
                    pRec->flg = END_REC_OFF;
                    pRec->colour = RGB(0, 0, 0);
                }
            }
            if ((pRec->flg & END_REC_FADE_IN) != 0)
            {
                col_word = FT4_SEMI_CODE;
                pRec->colour += Ending_scrl_spd;
                scroll_pos = pRec->colour;
                if (RGB(239, 240, 240) < scroll_pos)
                {
                    pRec->flg = pRec->flg & ~END_REC_FADE_IN;
                    pRec->colour = RGB(128, 128, 128);
                    col_word = FT4_CODE;
                }
            }
            x_pos = pRec->x;
            col_word += pRec->colour;
            y_pos = pRec->y;
            ch_idx = *pIdx;
            while (ch_idx != 0xFF)
            {
                pGlyph = &Ending_glyph_Tbl[ch_idx];
                p = Ending_packet_ptr;
#if defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR)
                // glyphs 0x3A-0x3C are drawn 3 dots higher (Italian, German and French glyph sheets)
                if (ch_idx == 0x3A || ch_idx == 0x3B || ch_idx == 0x3C)
                {
                    y_pos -= 3;
                }
#endif
                x_end = x_pos + pGlyph->w;
                y_end = y_pos + pGlyph->h;
                u_end = pGlyph->u + pGlyph->uw;
                v_end = pGlyph->v + pGlyph->vh;
                SetPolyFT4(p);
                *(INT*)&p->r0 = col_word;
                p->x0 = x_pos;
                p->y0 = y_pos;
                p->u0 = pGlyph->u;
                p->v0 = pGlyph->v;
                p->clut = pGlyph->clut + 0x400;
                p->x1 = x_end;
                p->y1 = y_pos;
                p->u1 = u_end;
                p->v1 = pGlyph->v;
                p->tpage = pGlyph->tpage + tpage_ofs;
                p->x2 = x_pos;
                p->y2 = y_end;
                p->u2 = pGlyph->u;
                p->v2 = v_end;
                p->x3 = x_end;
                p->y3 = y_end;
                p->u3 = u_end;
                p->v3 = v_end;
                AddPrim(G.pOt1 + ot_idx, p);
#if defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR)
                if (*pIdx == 0x3A || *pIdx == 0x3B || *pIdx == 0x3C)
                {
                    y_pos += 3;
                }
#endif
                pIdx++;
                Ending_packet_ptr++;
                x_pos = x_pos + pGlyph->w;
                ch_idx = *pIdx;
            }
        }
        pRec++;
    } while (rem_cnt != 0);
    if ((Ending_result_rec_tbl[END_CONGRATS].flg & END_REC_DRAW) != 0)
    {
        Ending_draw_rank();
    }
    return;
}

static VOID Ending_draw_rank(VOID)
{
    POLY_FT4* p;            // next primitive slot (Ending_packet_ptr)
    UINT col_code;          // primitive colour word (RGBC) from the CONGRATULATIONS record
    T_SPR_TBL* pGlyph;      // glyph metrics
    INT dig_idx;            // Ending_time_dgt_0 index, counts down from 9
    USHORT x_end;           // glyph's right screen x
    USHORT y_end;           // glyph's bottom screen y
    UCHAR u_end;            // glyph's right texel u
    UCHAR v_end;            // glyph's bottom texel v
#if defined(LOCALE_IT_IT) || defined(LOCALE_ES_ES)
    // per-digit draw x
    USHORT rank_x[10] =
    {
        0x00C3,    // 0 //
        0x00D1,    // 1 //
        0x00DF,    // 2 //
        0x00E9,    // 3 //
        0x00F7,    // 4 //
        0x0105,    // 5 //
        0x010F,    // 6 //
        0x011D,    // 7 //
        0x010F,    // 8 //
        0x011D     // 9 //
    };
    // per-digit draw y
    USHORT rank_y[10] =
    {
        0x0085,    // 0 //
        0x0085,    // 1 //
        0x0085,    // 2 //
        0x0085,    // 3 //
        0x0085,    // 4 //
        0x0085,    // 5 //
        0x0085,    // 6 //
        0x0085,    // 7 //
        0x00A4,    // 8 //
        0x00A4     // 9 //
    };
#elif defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR)
    // per-digit draw x
    USHORT rank_x[10] =
    {
        0x00C3,    // 0 //
        0x00D1,    // 1 //
        0x00DF,    // 2 //
        0x00E9,    // 3 //
        0x00F7,    // 4 //
        0x0105,    // 5 //
        0x010F,    // 6 //
        0x011D,    // 7 //
        0x00E9,    // 8 //
        0x00F7     // 9 //
    };
    // per-digit draw y
    USHORT rank_y[10] =
    {
        0x0085,    // 0 //
        0x0085,    // 1 //
        0x0085,    // 2 //
        0x0085,    // 3 //
        0x0085,    // 4 //
        0x0085,    // 5 //
        0x0085,    // 6 //
        0x0085,    // 7 //
        0x00BE,    // 8 //
        0x00BE     // 9 //
    };
#else
    // per-digit draw x
    USHORT rank_x[10] =
    {
        0x00C3,   // 0 //
        0x00D1,   // 1 //
        0x00DF,   // 2 //
        0x00E9,   // 3 //
        0x00F7,   // 4 //
        0x0105,   // 5 //
        0x010F,   // 6 //
        0x011D,   // 7 //
        0x00E9,   // 8 //
        0x00F7    // 9 //
    };
    // per-digit draw y
    USHORT rank_y[10] =
    {
        0x008C,   // 0 //
        0x008C,   // 1 //
        0x008C,   // 2 //
        0x008C,   // 3 //
        0x008C,   // 4 //
        0x008C,   // 5 //
        0x008C,   // 6 //
        0x008C,   // 7 //
        0x00AC,   // 8 //
        0x00AC    // 9 //
    };
#endif

    col_code = Ending_result_rec_tbl[END_CONGRATS].colour;
    col_code |= (Ending_result_rec_tbl[END_CONGRATS].flg & (END_REC_FADE_IN | END_REC_FADE_OUT)) != 0 ? FT4_SEMI_CODE : FT4_CODE;
    dig_idx = 10;
    do
    {
        dig_idx--;
        p = Ending_packet_ptr;
        pGlyph = &Ending_glyph_Tbl[Ending_time_dgt_0[dig_idx]];
        x_end = rank_x[dig_idx] + pGlyph->w;
        y_end = rank_y[dig_idx] + pGlyph->h;
        u_end = pGlyph->u + pGlyph->uw;
        v_end = pGlyph->v + pGlyph->vh;
        SetPolyFT4(p);
        *(ULONG*)&p->r0 = col_code;
        p->x0 = rank_x[dig_idx];
        p->y0 = rank_y[dig_idx];
        p->u0 = pGlyph->u;
        p->v0 = pGlyph->v;
        p->clut = pGlyph->clut + 0x400;
        p->x1 = x_end;
        p->y1 = rank_y[dig_idx];
        p->u1 = u_end;
        p->v1 = pGlyph->v;
        p->tpage = pGlyph->tpage + 0x80;
        p->x2 = rank_x[dig_idx];
        p->y2 = y_end;
        p->u2 = pGlyph->u;
        p->v2 = v_end;
        p->x3 = x_end;
        p->y3 = y_end;
        p->u3 = u_end;
        p->v3 = v_end;
        AddPrim(G.pOt1 + 10, p);
        Ending_packet_ptr++;
    } while (dig_idx != 0);
    return;
}

static VOID Ending_result_flg_set(UINT Slot_mask, UCHAR Val, CHAR Clr_sw)
{
    ENDING_RESULT* pRec;    // current result record
    UINT slot_no;           // record index, tested against Slot_mask

    pRec = Ending_result_rec_tbl;
    slot_no = 0;
    do
    {
        if ((Slot_mask >> slot_no & 1) != 0)
        {
            pRec->flg = Val;
        }
        else if (Clr_sw != 0)
        {
            pRec->flg = END_REC_OFF;
        }
#ifndef LOCALE_JA_JP
        if ((pRec->attr & END_REC_DISABLED) != 0)
        {
            pRec->flg = END_REC_OFF;
        }
#endif
        slot_no++;
        pRec++;
    } while (slot_no < 0x1F);
    return;
}

static VOID Ending_score_set(VOID)
{
    // minimum score total for each rank
    USHORT rank_thr[5] =
    {
        0x010D,   // 0 //
        0x00C7,   // 1 //
        0x0090,   // 2 //
        0x0063,   // 3 //
        0x0000    // 4 //
    };
    ULONG Time;         // clear time in frames: play time, or Count_down_timer * 60 in the special run
    ULONG t;            // time scratch, then the threshold compared against Time
    ULONG n;            // threshold-walk index, the rank at the end
    USHORT rank_idx;    // final rank (copy of n)
    INT ret_val;        // Ending_item_ck result
    ULONG flg_res;      // Flg_ck result

    if (StatFlag(STAT_4TH_SURVIVOR))
    {
        t = Time = G.SaveData.Count_down_timer * 0x3C;
    }
    else
    {
        t = Time = G.SaveData.Game_play_time + VSync(-1) - G.Game_time_offset;
    }
    // glyph 32 (' ') is '9' and 28 is '5': times past 198:59:59 read 99:59:59 and hour counts of 99 or more
    // read 99; the save count is cut to its low byte and reads 99 from 99 up
    if (t > 0x28FE204)
    {
        Ending_time_dig_d10 = ' ';
        Ending_time_dig_d1 = ' ';
        Ending_label_chr_a = 0x24;
        Ending_time_dig_h10 = 28;
        Ending_time_dig_h1 = ' ';
        Ending_label_chr_b = 0x24;
        Ending_time_dig_m10 = 28;
        Ending_time_dig_m1 = ' ';
    }
    else
    {
        Ending_t_hour = t / 0x34BC0;
        if (Ending_t_hour != 0)
        {
            if (Ending_t_hour >= 99)
            {
                Ending_time_dig_d10 = ' ';
                Ending_time_dig_d1 = ' ';
            }
            else
            {
                Ending_time_dig_d10 = Ending_t_hour / 10 + 23;
                Ending_time_dig_d1 = Ending_t_hour % 10 + 23;
            }
        }
        else
        {
            Ending_time_dig_d10 = 23;
            Ending_time_dig_d1 = 23;
        }
        Ending_label_chr_a = 0x24;
        Ending_label_chr_b = 0x24;
        t = Time % 0x34BC0;
        Ending_time_min_no = t / 0xE10;
        t = Time % 0xE10;
        Ending_time_sc = t / 0x3C;
        Ending_time_dig_h10 = Ending_time_min_no / 10 + 23;
        Ending_time_dig_h1 = Ending_time_min_no % 10 + 23;
        Ending_time_dig_m10 = Ending_time_sc / 10 + 23;
        Ending_time_dig_m1 = Ending_time_sc % 10 + 23;
    }
    Ending_bonus_v = Ending_save_copy_0.Save_cnt;
    if (Ending_bonus_v >= 99)
    {
        Ending_bonus_dig_10 = ' ';
        Ending_bonus_dig_1 = ' ';
    }
    else
    {
        Ending_bonus_dig_10 = Ending_bonus_v / 10 + 23;
        Ending_bonus_dig_1 = Ending_bonus_v % 10 + 23;
    }
    if (StatFlag(STAT_4TH_SURVIVOR))
    {
        Ending_bonus_dig_10 = 0x26;
        Ending_bonus_dig_1 = 0x26;
        t = 0x3840;
        n = 0;
        while (t < Time)
        {
            n++;
            if (n >= 4)
            {
                n = 4;
                break;
            }
            t += 0xE10;
        }
        Ending_rank_sel_0 = n;
        return;
    }
    t = 540000;
    n = 0;
    while (t < Time)
    {
        n++;
        if (n >= 10)
        {
            n = 10;
            break;
        }
        t += 0x34BC0;
    }
    Ending_score_time_sts = 100 - n * 10;
    if (Ending_save_copy_0.Save_cnt >= 0x14)
    {
        Ending_score_lif0 = 0;
    }
    else
    {
        Ending_score_lif0 = 100 - Ending_save_copy_0.Save_cnt * 5;
    }
    if (Ending_save_copy_0.Cure_cnt >= 6)
    {
        Ending_score_item_pos = 0;
    }
    else
    {
        Ending_score_item_pos = 100 - Ending_save_copy_0.Cure_cnt * 15;
    }
    Ending_rank_sel_0 = Ending_score_item_pos + (Ending_score_time_sts + Ending_score_lif0);
    if (StatFlag(STAT_INF_WEAPON_USED))
    {
        if (Ending_rank_sel_0 >= 50)
        {
            Ending_rank_sel_0 -= 50;
        }
        else
        {
            Ending_rank_sel_0 = 0;
        }
    }
    n = 0;    // first rank whose threshold the score total reaches
    while (Ending_rank_sel_0 < rank_thr[n])
    {
        n++;
    }
    Ending_rank_sel_0 = rank_idx = n;
    if (StatFlag(STAT_EASY_MODE))
    {
        return;
    }
    if ((Ending_score_time_sts == 100) && (rank_idx < 2))
    {
        ret_val = Ending_item_ck(ITEM_17);
        if (ret_val == 0)
        {
            Ending_result_rec_tbl[END_ITEM_B].colour = RGB(128, 128, 128);
            EndingFlag(END_FLG_ITEM_17 | END_FLG_ITEM_NEW);
        }
        else
        {
            Ending_result_rec_tbl[END_ITEM_B].colour = RGB(0, 0, 0);
            EndingFlag(END_FLG_ITEM_17);
        }
    }
    else
    {
        ret_val = Ending_item_ck(ITEM_17);
        if (ret_val != 0)
        {
            Ending_result_rec_tbl[END_ITEM_B].colour = RGB(0, 0, 0);
            EndingFlag(END_FLG_ITEM_17);
        }
    }
    if (StatFlag(STAT_SCENARIO_B))
    {
        if ((Ending_score_item_pos == 100) && (Ending_rank_sel_0 < 2))
        {
            ret_val = Ending_item_ck(ITEM_15);
            if (ret_val == 0)
            {
                Ending_result_rec_tbl[END_ITEM_A].colour = RGB(128, 128, 128);
                EndingFlag(END_FLG_ITEM_15 | END_FLG_ITEM_NEW);
            }
            else
            {
                Ending_result_rec_tbl[END_ITEM_A].colour = RGB(0, 0, 0);
                EndingFlag(END_FLG_ITEM_15);
            }
        }
        else
        {
            ret_val = Ending_item_ck(ITEM_15);
            if (ret_val != 0)
            {
                Ending_result_rec_tbl[END_ITEM_A].colour = RGB(0, 0, 0);
                EndingFlag(END_FLG_ITEM_15);
            }
        }
        if ((Ending_score_lif0 == 100) && (Ending_rank_sel_0 < 2))
        {
            ret_val = Ending_item_ck(ITEM_18);
            if (ret_val == 0)
            {
                Ending_result_rec_tbl[END_ITEM_C].colour = RGB(128, 128, 128);
                EndingFlag(END_FLG_ITEM_18 | END_FLG_ITEM_NEW);
            }
            else
            {
                Ending_result_rec_tbl[END_ITEM_C].colour = RGB(0, 0, 0);
                EndingFlag(END_FLG_ITEM_18);
            }
        }
        else
        {
            ret_val = Ending_item_ck(ITEM_18);
            if (ret_val != 0)
            {
                Ending_result_rec_tbl[END_ITEM_C].colour = RGB(0, 0, 0);
                EndingFlag(END_FLG_ITEM_18);
            }
        }
        flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_19);
        if (flg_res != 0)
        {
            flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_20);
            if ((flg_res == 0) && (1 < Ending_save_copy_0.Scenario_clr_cnt))
            {
                Flg_on(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_20);
                EndingFlag(END_FLG_TOFU_NEW);
            }
        }
        else
        {
            if (Ending_rank_sel_0 == 0)
            {
                Flg_on(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_19);
                EndingFlag(END_FLG_4TH_NEW);
            }
        }
        flg_res = Flg_ck(Ending_save_copy_0.Item_flg, ITEM_FLG_156);
        if ((flg_res == 0) && (flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_18), flg_res != 0))
        {
            EndingFlag(END_FLG_EXTRA);
        }
        flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_21);
        if (flg_res == 0)
        {
            Flg_on(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_21);
            EndingFlag(END_FLG_EX_NOTICE);
        }
    }
    else
    {
        ret_val = Ending_item_ck(ITEM_15);
        if (ret_val != 0)
        {
            Ending_result_rec_tbl[END_ITEM_A].colour = RGB(0, 0, 0);
            EndingFlag(END_FLG_ITEM_15);
        }
        ret_val = Ending_item_ck(ITEM_18);
        if (ret_val != 0)
        {
            Ending_result_rec_tbl[END_ITEM_C].colour = RGB(0, 0, 0);
            EndingFlag(END_FLG_ITEM_18);
        }
        flg_res = Flg_ck(Ending_save_copy_0.Item_flg, ITEM_FLG_156);
        if (flg_res != 0)
        {
            return;
        }
        Flg_on(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_18);
    }
    return;
}

static INT Ending_item_ck(CHAR Item_id)
{
    INT idx;    // scan index: Item_work (11 slots), then Item_boxwork (64)

    idx = 11;
    do
    {
        idx--;
        if (Ending_save_copy_0.Item_work[idx].Id == (UCHAR)Item_id)
        {
            if ((Ending_save_copy_0.Item_work[idx].Id != ITEM_17 && Ending_save_copy_0.Item_work[idx].Id != ITEM_15) || Ending_save_copy_0.Item_work[idx].Num == 0xFF)
            {
                return ++idx;
            }
        }
    } while (idx != 0);
    idx = 64;
    do
    {
        idx--;
        if (Ending_save_copy_0.Item_boxwork[idx].Id == (UCHAR)Item_id)
        {
            if ((Ending_save_copy_0.Item_boxwork[idx].Id != ITEM_17 && Ending_save_copy_0.Item_boxwork[idx].Id != ITEM_15) || Ending_save_copy_0.Item_boxwork[idx].Num == 0xFF)
            {
                return ++idx << 16;
            }
        }
    } while (idx != 0);
    return 0;
}

static VOID Ending_next_set(VOID)
{
    BOOL ex_save;       // STAT_SAVEGAME_EX was set on entry
    register GLOBAL* pG = &G;
    ULONG flg_res;      // STAT_SAVEGAME_EX bit, later Flg_ck results
    ULONG status;       // snapshot of G.Status_flg
    INT cnt;            // Extreme Battle record-reset counter, later the next item box slot
    // save area by Save_dat
    UCHAR save_area[6] =
    {
        AREA_15,   // SAV_DATA_LEON_A //
        AREA_16,   // SAV_DATA_LEON_B //
        AREA_15,   // SAV_DATA_CLAIRE_A //
        AREA_16,   // SAV_DATA_CLAIRE_B //
        AREA_17,   // SAV_DATA_4TH_SURVIVOR //
        AREA_18    // SAV_DATA_EX_BATTLE //
    };

    status = G.Status_flg;
    flg_res = status & STAT_SAVEGAME_EX;
    ex_save = flg_res != 0;
    if (ex_save)
    {
        G.Save_dat = SAV_DATA_EX_BATTLE;
    }
    else if (SysFlag(SYS_4TH_SURVIVOR))
    {
        G.Save_dat = SAV_DATA_4TH_SURVIVOR;
    }
    else if ((status & STAT_SCENARIO_B) != 0)
    {
        G.Save_dat = SAV_DATA_LEON_B;
        if ((status & STAT_PLAYER) != 0)
        {
            G.Save_dat = SAV_DATA_CLAIRE_B;
        }
    }
    else
    {
        G.Save_dat = SAV_DATA_LEON_A;
        if ((status & STAT_PLAYER) != 0)
        {
            G.Save_dat = SAV_DATA_CLAIRE_A;
        }
    }
    Ending_inittbl_load();
    if (ex_save)
    {
        cnt = 3;
        pG->SaveData.Sce_timer = 1;
        pG->Ex_battle.Level = 1;
        pG->SaveData.Ex_open_level = 0;
        pG->Ex_battle.Open_level = 0;
        do
        {
            cnt--;
            pG->SaveData.Ex_rec[cnt].Chara_no = EX_PL_LEON;
            pG->SaveData.Ex_rec[cnt].Recorded = 0;
            pG->SaveData.Ex_rec[cnt].Time[0] = 0;
            pG->SaveData.Ex_rec[cnt].Time[1] = 0;
            pG->SaveData.Ex_rec[cnt].Time[2] = 0;
            pG->SaveData.Ex_run_time[cnt] = 0;
            pG->Ex_battle.Rec[cnt].Chara_no = EX_PL_LEON;
            pG->Ex_battle.Rec[cnt].Recorded = 0;
            pG->Ex_battle.Rec[cnt].Time[0] = 0;
            pG->Ex_battle.Rec[cnt].Time[1] = 0;
            pG->Ex_battle.Rec[cnt].Time[2] = 0;
            pG->Ex_battle.Run_time[cnt] = 0;
        } while (cnt != 0);
        pG->Player.Id = PLD_10;
        pG->SaveData.Pl_id = PLD_10;
        pG->Ex_battle.Chara_no = PLD_10;
    }
    else
    {
        if (SysFlag(SYS_4TH_SURVIVOR))
        {
            pG->SaveData.Stage_no = STAGE_3;
            pG->SaveData.Room_no = 4;
            pG->Next_cut_no = 3;
            pG->SaveData.Cut_no = 3;
            pG->Player.Pos_x = -7423;
            pG->Player.Pos_y = 0;
            pG->Player.Pos_z = -24492;
            pG->Player.Cdir_y = ANGLE_180;
            if (SysFlag(SYS_TOFU_SURVIVOR))
            {
                pG->Player.Id = PLD_0D;
                pG->SaveData.Pl_id = PLD_0D;
                pG->SaveData.Pl_life = 400;
                pG->Player.Life = 400;
                pG->SaveData.Spl_life = 400;
            }
            else
            {
                pG->Player.Id = PLD_0C;
                pG->SaveData.Pl_id = PLD_0C;
                pG->SaveData.Pl_life = 200;
                pG->Player.Life = 200;
                pG->SaveData.Spl_life = 200;
            }
        }
        else
        {
            // Next_cut_no, Cut_no, Pos_y and Cdir_y are stored in each arm, for code generation
            if (StatFlag(STAT_SCENARIO_B))
            {
                pG->SaveData.Room_no = 4;
                pG->Player.Pos_x = -17920;
                pG->Player.Pos_z = -21722;
                pG->SaveData.Stage_no = STAGE_1;
                pG->Next_cut_no = 0;
                pG->SaveData.Cut_no = 0;
                pG->Player.Pos_y = 0;
                pG->Player.Cdir_y = 400;
            }
            else
            {
                pG->Player.Pos_x = 18802;
                pG->Player.Pos_z = -3164;
                pG->SaveData.Stage_no = STAGE_1;
                pG->SaveData.Room_no = 0;
                pG->Next_cut_no = 0;
                pG->SaveData.Cut_no = 0;
                pG->Player.Pos_y = 0;
                pG->Player.Cdir_y = ANGLE_180;
            }
            pG->Player.Id = PLD_00;
            pG->SaveData.Pl_id = PLD_00;
            if (StatFlag(STAT_PLAYER))
            {
                pG->Player.Id = PLD_01;
                pG->SaveData.Pl_id = PLD_01;
            }
            pG->SaveData.Pl_life = 200;
            pG->Player.Life = 200;
            pG->SaveData.Spl_life = 200;
            pG->SaveData.Spl_poison = 0;
        }
    }
    Status_init();
    Status_init_m();
    pG->SaveData.Game_play_time = 0;
    pG->SaveData.Max_item_num = 8;
    pG->SaveData.Stereo = pG->Sound_mode;
    pG->SaveData.Save_area = save_area[(UINT)G.Save_dat];
    pG->SaveData.Vol_Se = Volume_Se;
    pG->SaveData.Vol_Bgm = Volume_Bgm;
    pG->SaveData.Key_idx = Main.Key_idx;
    pG->SaveData.Pl_poison_down = 0;
    pG->Player.Poison_down = 0;
    pG->SaveData.Pl_poison_timer = 0;
    pG->Player.Poison_timer = 0;
    pG->SaveData.Dummy16 = Ending_save_copy_0.Save_cnt;
    pG->SaveData.Status_bak = pG->Status_flg & (STAT_PLAYER | STAT_SCENARIO_B | STAT_EASY_MODE);
    pG->Status_flg = pG->SaveData.Status_bak;
    if (SysFlag(SYS_4TH_SURVIVOR))
    {
        Flg_on(&pG->Status_flg, STAT_4TH_SURVIVOR_NO);
        Flg_on(&pG->SaveData.Status_bak, STAT_4TH_SURVIVOR_NO);
    }
    if (SysFlag(SYS_TOFU_SURVIVOR))
    {
        Flg_on(&pG->Status_flg, STAT_4TH_SURVIVOR_NO);
        Flg_on(&pG->SaveData.Status_bak, STAT_4TH_SURVIVOR_NO);
    }
    if (ex_save)
    {
        Flg_on(&pG->Status_flg, STAT_SAVEGAME_EX_NO);
        Flg_on(&pG->SaveData.Status_bak, STAT_SAVEGAME_EX_NO);
    }
    pG->SaveData.Cure_cnt = 0;
    pG->SaveData.Save_cnt = 0xFFFF;
    if (!SysFlag(SYS_4TH_SURVIVOR) && !StatFlag(STAT_SAVEGAME_EX))
    {
        pG->SaveData.Zonbi_cnt = Ending_save_copy_0.Zonbi_cnt;
        if (StatFlag(STAT_SCENARIO_B))
        {
            pG->SaveData.Front_play_time = 0;
            pG->SaveData.Scenario_clr_cnt = Ending_save_copy_0.Scenario_clr_cnt;
            pG->SaveData.Zapping_flg[0] = Ending_save_copy_0.Zapping_flg[0];
            pG->SaveData.Zapping_flg[1] = Ending_save_copy_0.Zapping_flg[1];
        }
        else
        {
            pG->SaveData.Front_play_time = 0;
            pG->SaveData.Scenario_clr_cnt = Ending_save_copy_0.Scenario_clr_cnt + 1;
            flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_20);
            if (flg_res != 0)
            {
                Flg_on(pG->SaveData.Zapping_flg, ZAPPING_EVENT_20);
            }
            flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_19);
            if (flg_res != 0)
            {
                Flg_on(pG->SaveData.Zapping_flg, ZAPPING_EVENT_19);
            }
        }
        pG->SaveData.Weapon_mugen = Ending_save_copy_0.Weapon_mugen & MUGEN_MANUAL_AIM;
        cnt = 2;
        if (EndingFlagCk(END_FLG_ITEM_15))
        {
            cnt = 3;
            pStorage(2).Id = ITEM_15;
            pStorage(2).Num = 0xFF;
            pStorage(2).Size = 1;
        }
        if (EndingFlagCk(END_FLG_ITEM_17))
        {
            pStorage(cnt).Id = ITEM_17;
            pStorage(cnt).Num = 0xFF;
            pStorage(cnt).Size = 1;
            cnt++;
        }
        if (EndingFlagCk(END_FLG_ITEM_18))
        {
            Flg_on(&pG->SaveData.Weapon_mugen, ITEM_18);
            pStorage(cnt).Id = ITEM_18;
            pStorage(cnt).Num = 1;
            pStorage(cnt).Size = 1;
        }
    }
    return;
}

static VOID Ending_inittbl_load(VOID)
{
    ULONG* pInit_buf;   // INIT_TBL.DAT records, one SAVE_DATA per Save_dat

    pInit_buf = (ULONG*)Ending_inittbl_area_0;
    Cd_read(INIT_TBL_DAT, pInit_buf, CD_READ_TASK, (UCHAR*)"Init tbl");
    memcpy16((ULONG*)&G.SaveData, (ULONG*)&((SAVE_DATA*)pInit_buf)[(UINT)G.Save_dat], sizeof(SAVE_DATA));
    return;
}

static VOID Ending_tim_load(UINT Tim_no)
{
    ULONG read_ret;     // Cd_read result, 0xFFFFFFFF = failed

    read_ret = Cd_read((UINT)*(Ending_tim_sect_tbl + (Tim_no & 0xFF)), SCRL_BUF, CD_READ_VSYNC, (UCHAR*)"END_TIM_LD");
    if (read_ret == 0xFFFFFFFF)
    {
        EndingLoadErr(END_LOAD_ERR_TIM);
    }
    return;
}

static VOID Ending_fade_set(INT Fade_no, USHORT Ctrl, UINT Col, ULONG* pPos)
{
    FADE* pFade;
    UCHAR fade_code;    // tile code, from T[0]
    ULONG rect_wh;      // packed rect size (h << 16 | w), shared by both tiles
    UINT col_word;      // Col with fade_code in the top byte

    pFade = &Main.Fade[Fade_no];
    fade_code = pFade->T[0].code;
    pFade->Kido = Ctrl;
    col_word = Col | (UINT)fade_code << 0x18;
    *(UINT*)&pFade->T[0].r0 = col_word;
    *(UINT*)&pFade->T[1].r0 = col_word;
    if (pPos != NULL)
    {
        *(ULONG*)&pFade->T[0].x0 = *pPos;
        *(ULONG*)&pFade->T[0].w = pPos[1];
        *(ULONG*)&pFade->T[1].x0 = *pPos;
        rect_wh = pPos[1];
    }
    else
    {
        rect_wh = ScreenRes;   // full screen
        *(ULONG*)&pFade->T[0].x0 = 0;
        *(ULONG*)&pFade->T[0].w = ScreenRes;
        *(ULONG*)&pFade->T[1].x0 = 0;
    }
    *(ULONG*)&pFade->T[1].w = rect_wh;
    return;
}

static VOID Ending_timeline(VOID)
{
    USHORT wait_cnt;    // frames left to wait

    if (Ending_tline_cnt == 0)
    {
        Ending_stat_work = (UCHAR*)Ending_stat_rec_tbl;
        Ending_msg_state_tbl0 = 0;
        Ending_msg_line0 = 0;
        Ending_msg_col_0 = 0;
        Ending_type_cnt_type = 0;
        Ending_msg_row_cnt = 0;
        Ending_fade_of_y = 0;
        Ending_scroll_step_0 = 0;
        Ending_ex_req = 0;
        Ending_msg_col_base_a0 = 0;
        FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 0);
        wait_cnt = 90;
        do
        {
            wait_cnt--;
            Task_sleep(1);
        } while (wait_cnt != 0);
    }
    if (Ending_tline_cnt == 0x92)
    {
        SetEndingStat(END_STAT_LINE0, END_STAT_SHOW);
    }
    if (Ending_tline_cnt == 0x11E)
    {
        SetEndingStat(END_STAT_LINE0, END_STAT_HIDE);
    }
    if (Ending_tline_cnt == 0x134)
    {
        SetEndingStat(END_STAT_LINE1, END_STAT_SHOW);
    }
    if (Ending_tline_cnt == 0x2A9)
    {
        SetEndingStat(END_STAT_LINE1, END_STAT_HIDE);
    }
    if (Ending_tline_cnt == 0x2C1)
    {
        SetEndingStat(END_STAT_LINE2, END_STAT_SHOW);
    }
    if (Ending_tline_cnt == 0x4B0)
    {
        SetEndingStat(END_STAT_LINE2, END_STAT_HIDE);
    }
    if ((Ending_tline_cnt == 0x4DB) && (G.SaveData.Sce_timer == 3))
    {
        Ending_tim_load(END_PIC_DAWN);
        BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    }
    if (Ending_tline_cnt == 0x4DF)
    {
        SetEndingStat(END_STAT_LINE3, END_STAT_SHOW);
    }
    if (Ending_tline_cnt == 0x663)
    {
        SetEndingStat(END_STAT_LINE3, END_STAT_HIDE);
    }
    if (Ending_tline_cnt == 0x679)
    {
        SetEndingStat(END_STAT_LINE4, END_STAT_SHOW);
    }
    if (Ending_tline_cnt == 0x7F4)
    {
        SetEndingStat(END_STAT_LINE4, END_STAT_HIDE);
    }
    Ending_tline_cnt++;
    return;
}

static VOID Ending_main(VOID)
{
top:
    {
        while (1)
        {
            Ending_timeline();
            Ending_fade_of_y += Ending_scroll_step_0;
            FadeAdjust(0, (INT)Ending_fade_of_y, 0, 0, 0, NULL);
            if (Fade_status(0) != 0)
            {
                goto fade_end;
            }
            switch (Ending_msg_state_tbl0)
            {
            case 0:
                Ending_msg_col_0 = 0;
                Ending_msg_state_tbl0 = 1;
                // fall through
            case 1:
                if (Ending_msg_row_tbl[Ending_msg_line0 + Ending_msg_col_base_a0][Ending_msg_col_0] == 0xFE)
                {
                    Ending_msg_line0++;
                    if (Ending_msg_line0 > 0xA)
                    {
                        Ending_msg_state_tbl0 = 3;
                    }
                    else
                    {
                        SoundEffect(SE_BANK_ROOM, 0x23, SE_2D, NULL);
                        Ending_msg_state_tbl0 = 2;
                    }
                    break;
                }
                Memcpy(Ending_msg_line_work, Ending_msg_row_tbl[Ending_msg_line0 + Ending_msg_col_base_a0], Ending_msg_col_0 + 1);
                Ending_msg_line_work[Ending_msg_col_0 + 1] = 0xFE;
                Mess_print(60, Ending_msg_line0 * 13 + 32, Ending_msg_line_work, MOJI_PROPORTIONAL | MOJI_COL(PRINT_DARK_GREY) | MOJI_PRI_UNDER);
                if (Ending_type_cnt_type == 0)
                {
                    if (Ending_msg_line_work[Ending_msg_col_0] != 0)
                    {
                        SoundEffect(SE_BANK_ROOM, 0x22, SE_2D, NULL);
                    }
                    else
                    {
                        SoundEffect(SE_BANK_ROOM, 0x24, SE_2D, NULL);
                    }
                    if (Ending_type_cnt_type == 0)
                    {
                        Ending_msg_line_work[Ending_msg_col_0] = 0xFE;
                    }
                }
                Mess_print(60, Ending_msg_line0 * 13 + 32, Ending_msg_line_work, MOJI_PROPORTIONAL | MOJI_PRI_TEXT);
                Ending_type_cnt_type++;
                if (Ending_msg_char_cnt_tbl[Ending_msg_row_cnt] < Ending_type_cnt_type)
                {
                    Ending_msg_row_cnt++;
                    Ending_type_cnt_type = 0;
                    Ending_msg_col_0++;
                }
                break;
            case 2:
                Ending_type_cnt_type++;
                if (0x14 < Ending_type_cnt_type)
                {
                    Ending_type_cnt_type = 0;
                    Ending_msg_state_tbl0 = 0;
                }
                break;
            case 3:
                Ending_type_cnt_type = 0x3C;
                Ending_msg_state_tbl0 = 4;
                // fall through
            case 4:
                Ending_type_cnt_type--;
                if (Ending_type_cnt_type == 0)
                {
                    if (Ending_scroll_step_0 == 0)
                    {
                        if (Ending_ex_req != 0)
                        {
                            Ending_scroll_step_0 = 128;
                        }
                        else
                        {
                            Ending_scroll_step_0 = 1024;
                        }
                    }
                    Ending_msg_state_tbl0 = 5;
                }
                break;
            case 5:
                if (Fade_status(0) != 0)
                {
                    goto end;
                }
                break;
            }
            Ending_msg_draw_i = 0;
            if (Ending_msg_line0 != 0)
            {
                do
                {
                    if (Ending_msg_row_tbl[Ending_msg_draw_i + Ending_msg_col_base_a0] != NULL)
                    {
                        Mess_print(60, Ending_msg_draw_i * 13 + 32, Ending_msg_row_tbl[Ending_msg_draw_i + Ending_msg_col_base_a0], MOJI_PROPORTIONAL | MOJI_PRI_TEXT);
                    }
                    Ending_msg_draw_i++;
                } while (Ending_msg_draw_i < Ending_msg_line0);
            }
            Ending_moji_draw();
            Task_sleep(1);
        }
end:
        if (Ending_ex_req != 0)
        {
            goto out;
        }
        if (G.SaveData.Sce_timer == 3)
        {
            FadeSet(3, FADE_BLEND_SUB, -256, FADE_MASK_RGB, 0xB);
        }
        FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 0);
        Ending_ex_req = 1;
        Ending_msg_state_tbl0 = 0;
        Ending_msg_line0 = 0;
        Ending_msg_col_0 = 0;
        Ending_type_cnt_type = 0;
        Ending_msg_row_cnt = 0;
        Ending_fade_of_y = 0;
        Ending_scroll_step_0 = 0;
        Ending_msg_col_base_a0 = 0xB;
        goto top;
    }
fade_end:
    Ending_scroll_step_0 = 0;
    Ending_fade_of_y = -1;
    goto end;
out:
    Ending_exit();
}

static VOID Ending_moji_draw(VOID)
{
    LONG rem_cnt;               // stat records left to draw (starts at 12)
    ENDING_STAT_REC* pStat;     // current stat record
    POLY_FT4* pPrim;            // next primitive slot
    T_PSPR_TBL* pGlyph;         // glyph metrics
    SHORT x_pos;                // draw x
    SHORT y_pos;                // draw y
    SHORT x_end;                // glyph's right screen x
    SHORT y_end;                // glyph's bottom screen y
    UCHAR u_end;                // glyph's right texel u
    UCHAR v_end;                // glyph's bottom texel v

    rem_cnt = 12;
    pPrim = Ending_ft4_l[G.Cbuf_id];
    pStat = (ENDING_STAT_REC*)Ending_stat_work;
    do
    {
        rem_cnt = rem_cnt + -1;
        if ((pStat->Flg & 1) != 0)
        {
            pGlyph = &Ending_stat_glyph_tbl[pStat->Glyph];
            x_pos = pStat->X;
            y_pos = pStat->Y;
            x_end = x_pos + pGlyph->w;
            y_end = y_pos + pGlyph->h;
            u_end = pGlyph->u + pGlyph->tw;
            v_end = pGlyph->v + pGlyph->th;
            SetPolyFT4(pPrim);
            *(ULONG*)&pPrim->r0 = FT4_SEMI_CODE | RGB(128, 128, 128);
            pPrim->x0 = x_pos;
            pPrim->y0 = y_pos;
            pPrim->u0 = pGlyph->u;
            pPrim->v0 = pGlyph->v;
            pPrim->x1 = x_end;
            pPrim->y1 = y_pos;
            pPrim->u1 = u_end;
            pPrim->v1 = pGlyph->v;
            pPrim->clut = GetClut(pGlyph->clut_x * 16, pGlyph->clut_y);
            pPrim->tpage = pGlyph->tpage & 0xF;
            pPrim->x2 = x_pos;
            pPrim->y2 = y_end;
            pPrim->u2 = pGlyph->u;
            pPrim->v2 = v_end;
            pPrim->x3 = x_end;
            pPrim->y3 = y_end;
            pPrim->u3 = u_end;
            pPrim->v3 = v_end;
            AddPrim(Moji.Moji_mode[G.Cbuf_id] + 3, pPrim);
            pPrim++;
        }
        pStat++;
    } while (rem_cnt != 0);
}

static VOID Ending_stat_flg_set(UINT Slot_mask, UCHAR Val, CHAR Clr_sw)
{
    UCHAR* pFlg;        // Flg byte of the current stat record
    UINT slot_no;       // record index, tested against Slot_mask

    pFlg = Ending_stat_work;
    slot_no = 0;
    do
    {
        if ((Slot_mask >> slot_no & 1) != 0)
        {
            *pFlg = Val;
        }
        else
        {
            if (Clr_sw != 0)
            {
                *pFlg = 0;
            }
        }
#ifndef LOCALE_JA_JP
        if ((pFlg[1] & 0x20) != 0)
        {
            *pFlg = 0;
        }
#endif
        slot_no++;
        pFlg += 8;
    } while (slot_no < 0xC);
    return;
}
