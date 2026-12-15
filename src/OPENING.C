/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\OPENING.C
 */

#include "TYPES.H"
#include "VIDEO.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBSND.H>
#include "OPENING.H"
#include "CD.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "PAD.H"
#include "SND.H"
#include "SUB.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "MEM_MAP.H"
#include "INPUT\PAD_DEF.H"

// draw handlers, indexed by Open_draw_mode
CODE_PTR Opening_draw_tbl[4] =
{
    Open_bg_fade_in,     // 0 //
    Open_draw_idle,      // 1 //
    Open_bg_fade_out,    // 2 //
    Open_exit            // 3 //
};

// scene handlers, indexed by Open_scene_no
CODE_PTR Opening_scene_tbl[5] =
{
    Open_timeline_a,     // 0 //
    Open_timeline_a,     // 1 //
    Open_timeline_b,     // 2 //
    Open_timeline_c,     // 3 //
    Open_trans_wait      // 4 //
};

#include "SCE\SCE_FADE.H"
#include "SCE\SCE_SND.H"
#include "SPRITE\SPR_OPEN.H"
#include "FILE\FILE_OPEN.H"

// zero-initialised explicitly so they stay in .data after Opening_cd_no in this order (tentative ones become COMMON)
UCHAR Open_fade_no = 0;                      // fade channel of the background fades
USHORT Open_seq_no = OP_SEQ_INIT;            // timeline step
ULONG Open_frame_cnt = 0;                    // frames since the opening started; held at 0 while skipping
USHORT Open_scene_saved = OP_SCENE_PL0_A;    // scene to return to after the skip fade
UCHAR Open_skip_ok = 0;                      // 1 while START may skip
SHORT Open_sprite_num = 0;                   // sprites in the scene
UCHAR Open_draw_mode = OP_DRAW_FADE_IN;      // draw handler, index of Opening_draw_tbl
USHORT Open_timer = 0;                       // frames in the current timeline step
USHORT Open_scene_no = OP_SCENE_PL0_A;       // scene handler, index of Opening_scene_tbl
UCHAR Open_trans_phase = OP_TRANS_NONE;      // skip phase, OP_TRANS_*
POLY_FT4 Open_prim[2][32] = { 0 };           // sprite packets, per draw buffer
OP_WORK* Open_sprite_cur = 0;                // first sprite of the scene
SHORT Open_scroll_dy = 0;                    // Y step of scrolling moji this frame
SHORT Open_blink_dy = 0;                     // size step of zooming moji this frame
USHORT Open_scroll_cnt = 0;                  // frames until the next scroll step
USHORT Open_blink_cnt = 0;                   // frames until the next zoom step
UCHAR Open_bg_flg = 0;                       // OPENING_BG_* bits
ULONG Open_vis_mask = 0;                     // sprites selected by Open_vis_set, one bit each

VOID Open(VOID)
{
    Open_init();
    do
    {
#ifdef LOCALE_JA_JP
        if ((Open_skip_ok != 0) && KeyPressPad1(PAD_START))
#else
        if ((Open_frame_cnt > 400) && (Open_skip_ok != 0) && KeyPressPad1(PAD_START))
#endif
        {
            if (Open_trans_phase == OP_TRANS_NONE)
            {
                Open_trans_phase = OP_TRANS_FADE;
                if (StatFlag(STAT_VOICE_OVER))
                {
                    Xa_error();
                }
                Snd_bgm_fade_ON(0x78, 0x18);
                Open_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
                ((FADE*)Main.Fade)[3].Add = 1;
                Open_fade_no = 0;
                Open_bg_fade_out();
                Open_timer = 0;
                Open_scene_saved = Open_scene_no;
                // scenes 0-3 jump to their movie step
                switch (Open_scene_no)
                {
                case OP_SCENE_PL0_A:
                case OP_SCENE_PL1_A:
                    Open_seq_no = OP_A_MOVIE1;
                    break;
                case OP_SCENE_PL0_B:
                    Open_seq_no = OP_B_MOVIE1;
                    break;
                case OP_SCENE_PL1_B:
                    Open_seq_no = OP_C_MOVIE1;
                    break;
                }
                Open_scene_no = OP_SCENE_WAIT;
            }
            if (Open_trans_phase == OP_TRANS_READY)
            {
                Open_trans_phase = OP_TRANS_LEAVE;
                Open_scene_saved = OP_SCENE_WAIT;
                Open_scene_no = OP_SCENE_WAIT;
                Open_draw_mode = OP_DRAW_EXIT;
            }
        }
        Opening_draw_tbl[Open_draw_mode]();
        Opening_scene_tbl[Open_scene_no]();
        Open_sprite_draw();
        if (++Open_frame_cnt == 0xFFFFFFFF)
        {
            Open_frame_cnt = 0x191;
        }
        Task_sleep(1);
    } while (1);
}

VOID Open_trans_wait(VOID)
{
    UINT i;
    OP_WORK* pSpr;  // current sprite

    pSpr = Open_sprite_cur;
    i = 0;
    do
    {
        if ((pSpr->type & OP_TYPE_PICT) != 0)
        {
            pSpr->flg = OP_FLG_OFF;
        }
        i++;
        pSpr++;
    } while (i < (UINT)(INT)Open_sprite_num);

    if (Open_trans_phase == OP_TRANS_FADE)
    {
        Open_frame_cnt = 0;
        if ((Fade_rtn == BGM_FADE_IDLE) && (Fade_status(0) != 0))
        {
            Open_vis_mask = 0;
            Open_vis_set(OP_FLG_OFF, 1);
            Open_trans_phase = OP_TRANS_READY;
            Open_timer = 0x5A;
            Open_scene_no = Open_scene_saved;
        }
    }
}

VOID Open_init(VOID)
{
    volatile UCHAR frame_gap[40]; // stack gap, never read
    ULONG cd_ret;                 // Cd_read result; 0xFFFFFFFF repeats the read
    UCHAR* pFree_bak;             // G.pFree_work saved around the BGM load
    // never read; reserves a stack slot
    OP_CTPAGE_TBL cclut =
    {
        {
            0,  // 0 //
            0,  // 1 //
            0,  // 2 //
            0,  // 3 //
            0,  // 4 //
        }
    };
    // G.Ctpage for each TIM mapped, indexed like Opening_cd_no
    OP_CTPAGE_TBL ctpage =
    {
        {
            0x05,   // 0 //
            0x0A,   // 1 //
            0x15,   // 2 //
            0x18,   // 3 //
            0x18,   // 4 //
        }
    };
    OP_BGM_IDX u;    // BGM request / loop index

    Task_suspend(TASK_MAIN);
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    G.Status_flg |= STAT_CINESCO;
    SetGeomScreen(PROJ_DEF);
    SetGeomOffset(0, 0);
    Open_skip_ok = 1;
    Open_draw_mode = OP_DRAW_IDLE;
    Main.Vloop = 0;
    Open_fade_no = 0;
    Open_seq_no = OP_SEQ_INIT;
    Open_timer = 0;
    Open_vis_mask = 0;
    Open_scroll_cnt = 0;
    Open_blink_cnt = 0;
    Open_trans_phase = OP_TRANS_NONE;
    Open_frame_cnt = 0;

    if (SysFlag(SYS_NEW_GAME))
    {
        if (!SysFlag(SYS_4TH_SURVIVOR))
        {
            if (StatFlag(STAT_PLAYER))
            {
                if (StatFlag(STAT_SCENARIO_B))
                {
                    Open_scene_no = OP_SCENE_PL1_B;
                }
                else
                {
                    Open_scene_no = OP_SCENE_PL1_A;
                }
            }
            else if (!StatFlag(STAT_SCENARIO_B))
            {
                Open_scene_no = OP_SCENE_PL0_A;
            }
            else
            {
                Open_scene_no = OP_SCENE_PL0_B;
            }
        }
        else
        {
            Open_draw_mode = OP_DRAW_EXIT;
            Open_scene_no = OP_SCENE_WAIT;
        }
    }
    else if (SysFlag(SYS_4TH_SURVIVOR))
    {
        Open_draw_mode = OP_DRAW_EXIT;
        Open_scene_no = OP_SCENE_WAIT;
    }
    else
    {
        u.idx = G.SaveData.Save_area - AREA_15;
        switch (u.idx)
        {
        case 0:
            if (StatFlag(STAT_PLAYER))
            {
                Open_scene_no = OP_SCENE_PL1_A;
            }
            else
            {
                Open_scene_no = OP_SCENE_PL0_A;
            }
            break;
        case 1:
            if (StatFlag(STAT_PLAYER))
            {
                Open_scene_no = OP_SCENE_PL1_B;
            }
            else
            {
                Open_scene_no = OP_SCENE_PL0_B;
            }
            break;
        default:
            Open_exit();
            break;
        }
    }
    if (SysFlag(SYS_EX_BATTLE))
    {
        Open_draw_mode = OP_DRAW_EXIT;
        Open_scene_no = OP_SCENE_WAIT;
    }

    G.Cclut = 0;
    u.idx = 0;
    do
    {
        do
        {
            cd_ret = Cd_read(Opening_cd_no[u.idx], OPENING_TIM_LOAD_BUF, CD_READ_TASK, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        G.Ctpage = ctpage.t[u.idx];
        Mapping_tim(OPENING_TIM_LOAD_BUF);
        Task_sleep(1);
        u.idx++;
    } while (u.idx < 4);

    switch (Open_scene_no)
    {
    case OP_SCENE_PL0_A:
    case OP_SCENE_PL1_A:
        pFree_bak = G.pFree_work;
        G.pFree_work = (UCHAR*)OPENING_TEX_BUF;
        SetBgm(&u.bgm, 0x2B, BGM_NONE);
        pBgm = &u.bgm;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        Open_sprite_num = 28;
        Open_sprite_cur = Opening_sprite_s1;
        G.pFree_work = pFree_bak;
        do
        {
            cd_ret = Cd_read(Opening_cd_no[5], OPENING_TEX_BUF, CD_READ_TASK, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        do
        {
            cd_ret = Cd_read(Opening_cd_no[6], OPENING_SCENE_TIM_BUF, CD_READ_TASK, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        break;
    case OP_SCENE_PL0_B:
        pFree_bak = G.pFree_work;
        G.pFree_work = (UCHAR*)OPENING_TEX_BUF;
        SetBgm(&u.bgm, 0x2C, BGM_NONE);
        pBgm = &u.bgm;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        Open_sprite_num = 12;
        Open_sprite_cur = Opening_sprite_s2;
        G.pFree_work = pFree_bak;
        do
        {
            cd_ret = Cd_read(Opening_cd_no[8], OPENING_TEX_BUF, CD_READ_TASK, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        do
        {
            cd_ret = Cd_read(Opening_cd_no[9], OPENING_SCENE_TIM_BUF, CD_READ_TASK, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        break;
    case OP_SCENE_PL1_B:
        do
        {
            cd_ret = Cd_read(Opening_cd_no[4], OPENING_TIM_LOAD_BUF, CD_READ_TASK, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        G.Cclut--;
        G.Ctpage = ctpage.t[4];
        Mapping_tim(OPENING_TIM_LOAD_BUF);
        Task_sleep(1);
        pFree_bak = G.pFree_work;
        G.pFree_work = (UCHAR*)OPENING_TEX_BUF;
        SetBgm(&u.bgm, 0x2C, BGM_NONE);
        pBgm = &u.bgm;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        Open_sprite_num = 18;
        Open_sprite_cur = Opening_sprite_s3;
        G.pFree_work = pFree_bak;
        do
        {
            cd_ret = Cd_read(Opening_cd_no[7], OPENING_TEX_BUF, CD_READ_TASK, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        do
        {
            cd_ret = Cd_read(Opening_cd_no[9], OPENING_SCENE_TIM_BUF, CD_READ_TASK, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        break;
    }
}

VOID Open_exit(VOID)
{
    BGMCTR bgm;  // BGM request passed through pBgm

wait_fade:
    if (Fade_status(Open_fade_no) == 0)
    {
        Task_sleep(1);
        goto wait_fade;
    }
    if (StatFlag(STAT_VOICE_OVER))
    {
        Xa_error();
    }
    SetBgm(&bgm, BGM_NONE, BGM_NONE);
    pBgm = &bgm;
    Snd_bgm_main();
    Snd_sys_Allvoff();
    G.Status_flg &= ~STAT_CINESCO;
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    Fade_off(0);
    Fade_off(3);
    ((FADE*)Main.Fade)[3].Kido = -1;
    ((FADE*)Main.Fade)[3].Add = 0;
    Cd.Vol = 0x78;
    Task_signal(TASK_MAIN);
    Task_exit();
}

VOID Open_bg_fade_in(VOID)
{
    if ((Open_bg_flg & OPENING_BG_FADE_IN) != 0)
    {
        if (Fade_status(Open_fade_no) != 0)
        {
            Open_draw_mode = OP_DRAW_IDLE;
            Open_bg_flg ^= OPENING_BG_FADE_IN;
        }
    }
    else
    {
        FadeSet(Open_fade_no, FADE_BLEND_SUB, -256, FADE_MASK_RGB, 1);
        Open_draw_mode = OP_DRAW_FADE_IN;
        Open_bg_flg |= OPENING_BG_FADE_IN;
        BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    }
}

VOID Open_bg_fade_out(VOID)
{
    if ((Open_bg_flg & OPENING_BG_FADE_OUT) != 0)
    {
        if (Fade_status(Open_fade_no) != 0)
        {
            Open_bg_flg &= ~OPENING_BG_FADE_OUT;
            if ((Open_bg_flg & OPENING_BG_HIDE_SPRITES) != 0)
            {
                Open_draw_mode = OP_DRAW_EXIT;
                Open_vis_mask = 0;
                Open_vis_set(OP_FLG_OFF, 1);
            }
            else
            {
                if ((Open_bg_flg & OPENING_BG_KEEP_IDLE_DRAW) != 0)
                {
                    Open_draw_mode = OP_DRAW_IDLE;
                }
                else
                {
                    Open_draw_mode = OP_DRAW_FADE_IN;
                }
                Open_bg_flg &= ~OPENING_BG_KEEP_IDLE_DRAW;
            }
            BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        }
    }
    else
    {
        FadeSet(Open_fade_no, FADE_BLEND_SUB, 256, FADE_MASK_RGB, 1);
        Open_draw_mode = OP_DRAW_FADE_OUT;
        Open_bg_flg |= OPENING_BG_FADE_OUT;
    }
}

VOID Open_draw_idle(VOID)
{
}

VOID Open_timeline_a(VOID)
{
    switch (Open_seq_no)
    {
    case OP_SEQ_INIT:
        Open_fade_set(3, 0, RGB(255, 255, 255), NULL);
        SndBgmCtr(BGM_MAIN, BGM_START);
        Cd.Vol = 0x6B;
        Open_seq_no = OP_A_CUE1;
        Open_timer = 0;
        Open_fade_no = 3;
        goto next_timer;
    case OP_A_CUE1:
        if (Open_timer == 0xF0)
        {
            Memcpy(OPENING_BG_BUF, OPENING_TEX_BUF, 153600);
            Open_bg_fade_in();
        }
        if (Open_timer == 0x1A4)
        {
            Xa_play(XA_MODE_OTHER, 1);
        }
        if (Open_timer == 0x1AE)
        {
            Open_vis_mask = 3;
            Open_vis_set(OP_SHOW_FADE_IN, 1);
        }
        if (Open_timer == 0x319)
        {
            Open_vis_mask = 3;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer != 0x337)
        {
            goto next_timer;
        }
        Open_bg_fade_out();
        Open_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
        Open_vis_mask = 0x3C;
        Open_vis_set(OP_SHOW_FADE_IN | OP_FLG_SCROLL, 0);
        Open_seq_no = OP_A_CUE2;
        Open_timer = 0;
        break;
    case OP_A_CUE2:
        if (Open_timer == 0x40)
        {
            Xa_play(XA_MODE_OTHER, 2);
        }
        if (Open_timer == 0x4A)
        {
            Open_vis_mask = 0xC0;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0x15D)
        {
            Open_vis_mask = 0xC0;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer == 0x167)
        {
            Open_vis_mask = 0x300;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0x36B)
        {
            Open_vis_mask = 0x300;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer != 0x389)
        {
            goto next_timer;
        }
        Open_vis_mask = 0x3C;
        Open_vis_set(OP_SHOW_FADE_OUT | OP_FLG_SCROLL, 0);
        Open_vis_mask = 0x400;
        Open_vis_set(OP_SHOW_FADE_IN | OP_FLG_SHRINK, 0);
        Open_seq_no = OP_A_CUE3;
        Open_timer = 0;
        break;
    case OP_A_CUE3:
        if (Open_timer == 0x5E)
        {
            Open_vis_mask = 0x7800;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
            Xa_play(XA_MODE_OTHER, 3);
        }
        if (Open_timer == 0x68)
        {
            Open_vis_mask = 0x18000;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0xCC)
        {
            Open_vis_mask = 0x400;
            Open_vis_set(OP_SHOW_FADE_OUT | OP_FLG_SHRINK, 0);
        }
        if (Open_timer == 0x141)
        {
            Open_vis_mask = 0x18000;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer != 0x15F)
        {
            goto next_timer;
        }
        Memcpy(OPENING_BG_BUF, OPENING_SCENE_TIM_BUF, 153600);
        Open_bg_fade_in();
        Open_vis_mask = 0x7800;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Open_seq_no = OP_A_CUE4;
        Open_timer = 0;
        break;
    case OP_A_CUE4:
        if (Open_timer == 0x5E)
        {
            Open_vis_mask = 0;
            Open_vis_set(OP_FLG_OFF, 1);
            Xa_play(XA_MODE_OTHER, 4);
        }
        if (Open_timer == 0x68)
        {
            Open_vis_mask = 0x60000;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0x226)
        {
            Open_vis_mask = 0x60000;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer != 0x244)
        {
            goto next_timer;
        }
        Open_bg_fade_out();
        Open_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
        Open_vis_mask = 0x80000;
        Open_vis_set(OP_SHOW_FADE_IN | OP_FLG_GROW, 0);
        Open_seq_no = OP_A_CUE5;
        Open_timer = 0;
        break;
    case OP_A_CUE5:
        if (Open_timer == 0x60)
        {
            Open_vis_mask = 0xF00000;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
            Xa_play(XA_MODE_OTHER, 5);
        }
        if (Open_timer == 0x6A)
        {
            Open_vis_mask = 0x3000000;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0xC9)
        {
            Open_vis_mask = 0x3000000;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer == 0xD3)
        {
            Open_vis_mask = 0xC000000;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0x105)
        {
            Open_vis_mask = 0x80000;
            Open_vis_set(OP_SHOW_FADE_OUT | OP_FLG_GROW, 0);
        }
        if (Open_timer == 0x145)
        {
            Open_vis_mask = 0xC000000;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer == 0x1BD)
        {
            Snd_bgm_fade_ON(0x78, 0x18);
            Open_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
            Open_fade_no = 0;
            Open_skip_ok = 0;
            Open_trans_phase = OP_TRANS_READY;
            Open_bg_fade_out();
        }
        if ((Open_timer < 0x1BE) || (Fade_status(Open_fade_no) == 0))
        {
            goto next_timer;
        }
        Open_skip_ok = 1;
        Open_vis_mask = 0;
        Open_vis_set(OP_FLG_OFF, 1);
        Open_seq_no = OP_A_MOVIE1;
        Open_timer = 0;
        break;
    case OP_A_MOVIE1:
        if ((Open_timer != 100) || (Fade_rtn != BGM_FADE_IDLE))
        {
            goto next_timer;
        }
        G.Status_flg &= ~STAT_CINESCO;
        Init_movie_work(MOVIE_OPN1ST);
        Open_seq_no = OP_A_MOVIE1_WAIT;
        Open_timer = 0;
        break;
    case OP_A_MOVIE1_WAIT:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Open_seq_no = OP_A_MOVIE2;
        Open_timer = 0;
        break;
    case OP_A_MOVIE2:
        if (Open_timer != 1)
        {
            goto next_timer;
        }
        Init_movie_work(MOVIE_OPN2ND);
        Open_seq_no = OP_A_MOVIE2_WAIT;
        Open_timer = 0;
        break;
    case OP_A_MOVIE2_WAIT:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Open_seq_no = OP_A_END;
        Open_timer = 0;
        break;
    case OP_A_END:
        if (Open_timer == 10)
        {
            Open_draw_mode = OP_DRAW_EXIT;
            Open_scene_no = OP_SCENE_WAIT;
        }
        goto next_timer;
    default:
        goto next_timer;
    }
next_timer:
    Open_timer++;
}

VOID Open_timeline_b(VOID)
{
    switch (Open_seq_no)
    {
    case OP_SEQ_INIT:
        Open_fade_set(3, 0, RGB(255, 255, 255), NULL);
        SndBgmCtr(BGM_MAIN, BGM_START);
        Cd.Vol = 0x6B;
        Open_seq_no = OP_B_CUE1;
        Open_timer = 0;
        Open_fade_no = 3;
        goto next_timer;
    case OP_B_CUE1:
        if (Open_timer == 0xF0)
        {
            Xa_play(XA_MODE_OTHER, 6);
        }
        if (Open_timer == 0xFA)
        {
            Open_vis_mask = 3;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer != 0x20B)
        {
            goto next_timer;
        }
        Open_vis_mask = 3;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Open_timer = 0;
        Open_seq_no = OP_B_CUE2;
        break;
    case OP_B_CUE2:
        if (Open_timer == 1)
        {
            Xa_play(XA_MODE_OTHER, 7);
        }
        if (Open_timer == 0xB)
        {
            Open_vis_mask = 0xC;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0xBE)
        {
            Xa_play(XA_MODE_OTHER, 8);
        }
        if (Open_timer != 0x184)
        {
            goto next_timer;
        }
        Open_vis_mask = 0xC;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Memcpy(OPENING_BG_BUF, OPENING_TEX_BUF, 153600);
        Open_bg_fade_in();
        Open_timer = 0;
        Open_seq_no = OP_B_CUE3;
        break;
    case OP_B_CUE3:
        if (Open_timer == 0x80)
        {
            Xa_play(XA_MODE_OTHER, 9);
        }
        if (Open_timer == 0x8A)
        {
            Open_vis_mask = 0x30;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0x150)
        {
            Open_vis_mask = 0x30;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer != 0x18C)
        {
            goto next_timer;
        }
        Open_bg_fade_out();
        Open_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
        Open_timer = 0;
        Open_seq_no = OP_B_CUE4;
        break;
    case OP_B_CUE4:
        if (Open_timer == 0x3C)
        {
            Xa_play(XA_MODE_OTHER, 10);
        }
        if (Open_timer == 0x46)
        {
            Open_vis_mask = 0xC0;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer != 0x112)
        {
            goto next_timer;
        }
        Open_vis_mask = 0xC0;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Open_timer = 0;
        Open_seq_no = OP_B_CUE5;
        break;
    case OP_B_CUE5:
        if (Open_timer == 1)
        {
            Xa_play(XA_MODE_OTHER, 0xB);
        }
        if (Open_timer == 0xB)
        {
            Open_vis_mask = 0x300;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer != 0xFD)
        {
            goto next_timer;
        }
        Open_vis_mask = 0x300;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Memcpy(OPENING_BG_BUF, OPENING_SCENE_TIM_BUF, 153600);
        Open_bg_fade_in();
        Open_timer = 0;
        Open_seq_no = OP_B_CUE6;
        break;
    case OP_B_CUE6:
        if (Open_timer == 0x80)
        {
            Xa_play(XA_MODE_OTHER, 0xC);
        }
        if (Open_timer == 0x8A)
        {
            Open_vis_mask = 0xC00;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0x133)
        {
            Open_vis_mask = 0xC00;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer == 0x205)
        {
            Snd_bgm_fade_ON(0x78, 0x18);
            Open_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
            Open_fade_no = 0;
            Open_bg_fade_out();
            Open_skip_ok = 0;
            Open_trans_phase = OP_TRANS_READY;
        }
        if ((Open_timer < 0x206) || (Fade_status(Open_fade_no) == 0))
        {
            goto next_timer;
        }
        Open_vis_mask = 0;
        Open_vis_set(OP_FLG_OFF, 1);
        Open_skip_ok = 1;
        Open_seq_no = OP_B_MOVIE1;
        Open_timer = 0;
        break;
    case OP_B_MOVIE1:
        if ((Open_timer != 100) || (Fade_rtn != BGM_FADE_IDLE))
        {
            goto next_timer;
        }
        G.Status_flg &= ~STAT_CINESCO;
        Init_movie_work(MOVIE_OPN1ST);
        Open_seq_no = OP_B_MOVIE1_WAIT;
        Open_timer = 0;
        break;
    case OP_B_MOVIE1_WAIT:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Open_seq_no = OP_B_MOVIE2;
        Open_timer = 0;
        break;
    case OP_B_MOVIE2:
        if (Open_timer != 1)
        {
            goto next_timer;
        }
        Init_movie_work(MOVIE_OPN2NDR);
        Open_seq_no = OP_B_MOVIE2_WAIT;
        Open_timer = 0;
        break;
    case OP_B_MOVIE2_WAIT:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Open_seq_no = OP_B_END;
        Open_timer = 0;
        break;
    case OP_B_END:
        if (Open_timer == 10)
        {
            Open_draw_mode = OP_DRAW_EXIT;
            Open_scene_no = OP_SCENE_WAIT;
        }
        goto next_timer;
    default:
        goto next_timer;
    }
next_timer:
    Open_timer++;
}

VOID Open_timeline_c(VOID)
{
    switch (Open_seq_no)
    {
    case OP_SEQ_INIT:
        Open_fade_set(3, 0, RGB(255, 255, 255), NULL);
        SndBgmCtr(BGM_MAIN, BGM_START);
        Cd.Vol = 0x6B;
        Open_seq_no = OP_C_CUE1;
        Open_timer = 0;
        Open_fade_no = 3;
        goto next_timer;
    case OP_C_CUE1:
        if (Open_timer == 0xF0)
        {
            Xa_play(XA_MODE_OTHER, 6);
        }
        if (Open_timer == 0xFA)
        {
            Open_vis_mask = 3;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer != 0x20B)
        {
            goto next_timer;
        }
        Open_vis_mask = 3;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Open_timer = 0;
        Open_seq_no = OP_C_CUE2;
        break;
    case OP_C_CUE2:
        if (Open_timer == 1)
        {
            Xa_play(XA_MODE_OTHER, 7);
        }
        if (Open_timer == 0xB)
        {
            Open_vis_mask = 0xC;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer != 0x1B6)
        {
            goto next_timer;
        }
        Open_vis_mask = 0xC;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Open_timer = 0;
        Open_seq_no = OP_C_CUE3;
        break;
    case OP_C_CUE3:
        if (Open_timer == 10)
        {
            Xa_play(XA_MODE_OTHER, 8);
        }
        if (Open_timer == 0x14)
        {
            Open_vis_mask = 0x30;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer != 0x8C)
        {
            goto next_timer;
        }
        Open_vis_mask = 0x30;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Open_timer = 0;
        Open_seq_no = OP_C_CUE4;
        break;
    case OP_C_CUE4:
        if (Open_timer == 1)
        {
            Xa_play(XA_MODE_OTHER, 9);
        }
        if (Open_timer == 0xB)
        {
            Open_vis_mask = 0xC0;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer != 0x142)
        {
            goto next_timer;
        }
        Open_vis_mask = 0xC0;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Memcpy(OPENING_BG_BUF, OPENING_TEX_BUF, 153600);
        Open_bg_fade_in();
        Open_timer = 0;
        Open_seq_no = OP_C_CUE5;
        break;
    case OP_C_CUE5:
        if (Open_timer == 0x80)
        {
            Xa_play(XA_MODE_OTHER, 0xE);
        }
        if (Open_timer != 0x151)
        {
            goto next_timer;
        }
        Open_bg_fade_out();
        Open_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
        Open_timer = 0;
        Open_seq_no = OP_C_CUE6;
        break;
    case OP_C_CUE6:
        if (Open_timer == 0x5A)
        {
            Xa_play(XA_MODE_OTHER, 10);
        }
        if (Open_timer == 100)
        {
            Open_vis_mask = 0x300;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer != 0x150)
        {
            goto next_timer;
        }
        Open_vis_mask = 0x300;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Open_timer = 0;
        Open_seq_no = OP_C_CUE7;
        break;
    case OP_C_CUE7:
        if (Open_timer == 1)
        {
            Xa_play(XA_MODE_OTHER, 0xB);
        }
        if (Open_timer == 0xB)
        {
            Open_vis_mask = 0xC00;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer != 0x10A)
        {
            goto next_timer;
        }
        Open_vis_mask = 0xC00;
        Open_vis_set(OP_SHOW_FADE_OUT, 0);
        Open_timer = 0;
        Open_seq_no = OP_C_CUE8;
        break;
    case OP_C_CUE8:
        if (Open_timer == 1)
        {
            Xa_play(XA_MODE_OTHER, 0xC);
        }
        if (Open_timer == 0xB)
        {
            Open_vis_mask = 0x3000;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0x1B9)
        {
            Open_vis_mask = 0x3000;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
            Memcpy(OPENING_BG_BUF, OPENING_SCENE_TIM_BUF, 153600);
            Open_bg_fade_in();
        }
        if (Open_timer == 0x1C3)
        {
            Open_vis_mask = 0xC000;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0x2E2)
        {
            Open_vis_mask = 0xC000;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer != 0x300)
        {
            goto next_timer;
        }
        Open_timer = 0;
        Open_seq_no = OP_C_CUE9;
        break;
    case OP_C_CUE9:
        if (Open_timer == 1)
        {
            Xa_play(XA_MODE_OTHER, 0xD);
        }
        if (Open_timer == 0xB)
        {
            Open_vis_mask = 0x30000;
            Open_vis_set(OP_SHOW_FADE_IN, 0);
        }
        if (Open_timer == 0x181)
        {
            Open_vis_mask = 0x30000;
            Open_vis_set(OP_SHOW_FADE_OUT, 0);
        }
        if (Open_timer == 0x253)
        {
            Snd_bgm_fade_ON(0x78, 0x18);
            Open_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
            Open_fade_no = 0;
            Open_bg_fade_out();
            Open_skip_ok = 0;
            Open_trans_phase = OP_TRANS_READY;
        }
        if ((Open_timer < 0x254) || (Fade_status(Open_fade_no) == 0))
        {
            goto next_timer;
        }
        Open_vis_mask = 0;
        Open_vis_set(OP_FLG_OFF, 1);
        Open_skip_ok = 1;
        Open_seq_no = OP_C_MOVIE1;
        Open_timer = 0;
        break;
    case OP_C_MOVIE1:
        if ((Open_timer != 100) || (Fade_rtn != BGM_FADE_IDLE))
        {
            goto next_timer;
        }
        G.Status_flg &= ~STAT_CINESCO;
        Init_movie_work(MOVIE_OPN1ST);
        Open_seq_no = OP_C_MOVIE1_WAIT;
        Open_timer = 0;
        break;
    case OP_C_MOVIE1_WAIT:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Open_seq_no = OP_C_MOVIE2;
        Open_timer = 0;
        break;
    case OP_C_MOVIE2:
        if (Open_timer != 1)
        {
            goto next_timer;
        }
        Init_movie_work(MOVIE_OPN2NDR);
        Open_seq_no = OP_C_MOVIE2_WAIT;
        Open_timer = 0;
        break;
    case OP_C_MOVIE2_WAIT:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Open_seq_no = OP_C_END;
        Open_timer = 0;
        break;
    case OP_C_END:
        if (Open_timer == 10)
        {
            Open_draw_mode = OP_DRAW_EXIT;
            Open_scene_no = OP_SCENE_WAIT;
        }
        goto next_timer;
    default:
        goto next_timer;
    }
next_timer:
    Open_timer++;
}

VOID Open_sprite_draw(VOID)
{
    UCHAR flg;       // sprite flag byte, OP_FLG_*
    INT u2;          // right texture U (u + uw)
    POLY_FT4* p;     // next free textured quad in the current primitive buffer
    INT count;       // sprites left to draw
    OP_WORK* pSpr;   // sprite slot being drawn
    SHORT y2;        // bottom screen Y (y + h)
    USHORT y;        // top screen Y
    T_SPR_TBL* pTbl; // source rectangle and size of the current sprite image
    SHORT tpage_add; // semi-transparency and colour-depth bits added to the sprite tpage
    USHORT x;        // left screen X
    INT v2;          // bottom texture V (v + vh)
    ULONG code_rgb;  // packed POLY_FT4 code byte and RGB modulation
    SHORT x2;        // right screen X (x + w)

    // scroll and blink step counters
    if (Open_scroll_cnt != 0)
    {
        Open_scroll_cnt--;
        Open_scroll_dy = 0;
    }
    else
    {
        Open_scroll_cnt = 10;
        Open_scroll_dy = -1;
    }
    if (Open_blink_cnt != 0)
    {
        Open_blink_cnt--;
        Open_blink_dy = 0;
    }
    else
    {
        Open_blink_cnt = 3;
        Open_blink_dy = -1;
    }

    pSpr = Open_sprite_cur;
    count = (INT)Open_sprite_num;
    p = Open_prim[G.Cbuf_id];
    do
    {
        count--;
#if !defined(LOCALE_JA_JP) && !defined(LOCALE_TEX_PAL)
        if ((pSpr->type & OP_TYPE_PICT) != 0)
        {
            pSpr->flg = OP_FLG_OFF;
        }
#endif
        flg = pSpr->flg;
        if ((flg & OP_FLG_SHOWN) != 0)
        {
            // a high nibble above 2 sets none of pTbl, x, y, tpage_add and code_rgb, so the draw uses
            // stale values. outside the JA and TEX_PAL builds OP_TYPE_PICT clears flg above, so the picture
            // case is never reached
            switch (pSpr->type >> OP_KIND_SHIFT)
            {
            case OP_KIND_MOJI:
                // moji: fade in / fade out on the rgb value, optional scroll
                pTbl = &Opening_moji_tbl[pSpr->no];
                if ((pSpr->flg & OP_FLG_FADE_IN) != 0)
                {
                    pSpr->rgb += RGB(2, 2, 2);
                    if ((INT)pSpr->rgb > 0x60605F)
                    {
                        pSpr->rgb = RGB(96, 96, 96);
                        pSpr->flg &= ~(OP_FLG_02 | OP_FLG_FADE_IN);
                    }
                }
                if ((pSpr->flg & OP_FLG_FADE_OUT) != 0)
                {
                    pSpr->rgb -= RGB(2, 2, 2);
                    if ((INT)pSpr->rgb < 1)
                    {
                        pSpr->rgb = 0;
                        pSpr->flg &= ~OP_FLG_FADE_OUT;
                    }
                }
                tpage_add = 160;
                code_rgb = (ULONG)pSpr->rgb + 0x2E000000;
                if ((pSpr->flg & OP_FLG_SCROLL) != 0)
                {
                    pSpr->y += Open_scroll_dy;
                }
                x = pSpr->x;
                y = pSpr->y;
                break;
            case OP_KIND_PICT:
                // picture: opaque fixed grey at x/y; OP_FLG_FADE_OUT clears the sprite
                pSpr->rgb = RGB(128, 128, 128);
                pTbl = &Opening_pict_tbl[pSpr->no];
                if ((pSpr->flg & OP_FLG_FADE_OUT) != 0)
                {
                    pSpr->flg = OP_FLG_OFF;
                }
                tpage_add = 32;
                x = pSpr->x;
                y = pSpr->y;
                code_rgb = (ULONG)pSpr->rgb + 0x2C000000;
                break;
            case OP_KIND_ZOOM:
                // zoom moji: fade on rgb, the table entry's w/h stepped in place by 2 * blink_dy,
                // centred on screen
                pTbl = &Opening_moji_tbl[pSpr->no];
                if ((pSpr->flg & OP_FLG_FADE_IN) != 0)
                {
                    pSpr->rgb += RGB(2, 2, 2);
                    if ((INT)pSpr->rgb > 0x60605F)
                    {
                        pSpr->rgb = RGB(96, 96, 96);
                        pSpr->flg &= ~(OP_FLG_02 | OP_FLG_FADE_IN);
                    }
                }
                if ((pSpr->flg & OP_FLG_FADE_OUT) != 0)
                {
                    pSpr->rgb -= RGB(1, 1, 1);
                    if ((INT)pSpr->rgb < 1)
                    {
                        pSpr->rgb = 0;
                        pSpr->flg &= ~OP_FLG_FADE_OUT;
                    }
                }
                tpage_add = 160;
                code_rgb = (ULONG)pSpr->rgb + 0x2E000000;
                if ((pSpr->flg & OP_FLG_GROW) != 0)
                {
                    pTbl->w = pTbl->w + Open_blink_dy * -2;
                    pTbl->h = pTbl->h + Open_blink_dy * -2;
                }
                if ((pSpr->flg & OP_FLG_SHRINK) != 0)
                {
                    pTbl->w = pTbl->w + Open_blink_dy * 2;
                    pTbl->h = pTbl->h + Open_blink_dy * 2;
                }
                x = (ORTHO_X - (INT)pTbl->w) / 2;
                y = (ORTHO_Y - (INT)pTbl->h) / 2;
                break;
            }

            x2 = x + pTbl->w;
            y2 = y + pTbl->h;
            u2 = pTbl->u + pTbl->uw;
            v2 = pTbl->v + pTbl->vh;

            SetPolyFT4(p);
            *(ULONG*)&p->r0 = code_rgb;
            p->x0 = (SHORT)x;
            p->y0 = (SHORT)y;
            p->u0 = pTbl->u;
            p->v0 = pTbl->v;
            p->clut = pTbl->clut;
            p->x1 = (SHORT)x2;
            p->y1 = (SHORT)y;
            p->u1 = u2;
            p->v1 = pTbl->v;
            p->tpage = tpage_add + pTbl->tpage;
            p->x2 = (SHORT)x;
            p->y2 = (SHORT)y2;
            p->u2 = pTbl->u;
            p->v2 = v2;
            p->x3 = (SHORT)x2;
            p->y3 = (SHORT)y2;
            p->u3 = u2;
            p->v3 = v2;
            AddPrim(G.pOt1 + pSpr->ot, p);
            p++;
        }
        pSpr++;
    } while (count != 0);
}

VOID Open_vis_set(UCHAR Flg, UCHAR Clr_sw)
{
    UINT i;        // bit of Open_vis_mask
    OP_WORK* pSpr; // current sprite

    pSpr = Open_sprite_cur;
    i = 0;
    do
    {
        if (((Open_vis_mask >> i) & 1) != 0)
        {
            pSpr->flg = Flg;
        }
        else if (Clr_sw != 0)
        {
            pSpr->flg = OP_FLG_OFF;
        }
#if !defined(LOCALE_JA_JP) && !defined(LOCALE_TEX_PAL)
        if ((pSpr->type & OP_TYPE_PICT) != 0)
        {
            pSpr->flg = OP_FLG_OFF;
        }
#endif
        i++;
        pSpr++;
    } while (i < (UINT)(INT)Open_sprite_num);
}

VOID Open_fade_set(INT Fade_no, USHORT Ctrl, ULONG Col, ULONG* pPos)
{
    FADE* pF;       // fade entry selected by Fade_no
    ULONG wh_pack;  // packed width/height written to the second fade tile
    ULONG rgb_code; // packed code byte and RGB colour for both fade tiles

    pF = (FADE*)((UCHAR*)Main.Fade + Fade_no * sizeof(FADE));
    rgb_code = Col | ((ULONG)pF->T[0].code << 24);
    pF->Kido = (SHORT)Ctrl;
    *(ULONG*)&pF->T[0].r0 = rgb_code;
    *(ULONG*)&pF->T[1].r0 = rgb_code;
    if (pPos != NULL)
    {
        *(ULONG*)&pF->T[0].x0 = pPos[0];
        *(ULONG*)&pF->T[0].w = pPos[1];
        *(ULONG*)&pF->T[1].x0 = pPos[0];
        wh_pack = pPos[1];
    }
    else
    {
        wh_pack = ScreenRes;
        *(ULONG*)&pF->T[0].x0 = 0;
        *(ULONG*)&pF->T[0].w = ScreenRes;
        *(ULONG*)&pF->T[1].x0 = 0;
    }
    *(ULONG*)&pF->T[1].w = wh_pack;
}
