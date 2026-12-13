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

// draw handlers, indexed by Opening_draw_mode
CODE_PTR Opening_draw_tbl[4] =
{
    Opening_bg_fade_in,     // 0 //
    Opening_draw_idle,      // 1 //
    Opening_bg_fade_out,    // 2 //
    Opening_exit            // 3 //
};

// scene handlers, indexed by Opening_scene_no
CODE_PTR Opening_scene_tbl[5] =
{
    Opening_timeline_a,     // 0 //
    Opening_timeline_a,     // 1 //
    Opening_timeline_b,     // 2 //
    Opening_timeline_c,     // 3 //
    Opening_trans_wait      // 4 //
};

#include "SCE\SCE_FADE.H"
#include "SCE\SCE_SND.H"
#include "SPRITE\SPR_OPEN.H"

// TIM file codes: 0-3 mapped on entry, 4 mapped in scene 3, 5 7 8 loaded to OPENING_TEX_BUF, 6 9 to OPENING_SCENE_TIM_BUF
USHORT Opening_cd_no[10] =
{
    OPEN00_TIM,    // 0 //
    OPEN01_TIM,    // 1 //
    OPEN02_TIM,    // 2 //
    OPEN03_TIM,    // 3 //
    OPEN04_TIM,    // 4 //
    OPEN10_TIM,    // 5 //
    OPEN11_TIM,    // 6 //
    OPEN12_TIM,    // 7 //
    OPEN13_TIM,    // 8 //
    OPEN14_TIM     // 9 //
};

// zero-initialised explicitly so they stay in .data after Opening_cd_no in this order (tentative ones become COMMON)
UCHAR Opening_fade_no = 0;             // fade channel of the background fades
USHORT Opening_seq_no = 0;             // timeline step
ULONG Opening_frame_cnt = 0;           // frames since the opening started; held at 0 while skipping
USHORT Opening_scene_saved = 0;        // scene to return to after the skip fade
UCHAR Opening_skip_ok = 0;             // 1 while START may skip
SHORT Opening_sprite_num = 0;          // sprites in the scene
UCHAR Opening_draw_mode = 0;           // draw handler, index of Opening_draw_tbl
USHORT Opening_timer = 0;              // frames in the current timeline step
USHORT Opening_scene_no = 0;           // scene handler, index of Opening_scene_tbl
UCHAR Opening_trans_phase = 0;         // skip phase: 0 none, 1 fade running, 2 fade over or timeline end fade (START leaves), 3 leaving
POLY_FT4 Opening_prim[2][32] = { 0 };  // sprite packets, per draw buffer
OP_WORK* Opening_sprite_cur = 0;       // first sprite of the scene
SHORT Opening_scroll_dy = 0;           // Y step of scrolling moji this frame
SHORT Opening_blink_dy = 0;            // size step of zooming moji this frame
USHORT Opening_scroll_cnt = 0;         // frames until the next scroll step
USHORT Opening_blink_cnt = 0;          // frames until the next zoom step
UCHAR Opening_bg_flg = 0;              // OPENING_BG_* bits
ULONG Opening_vis_mask = 0;            // sprites selected by Opening_vis_set, one bit each

VOID Opening(VOID)
{
    Opening_init();
    do
    {
#ifdef LOCALE_JA_JP
        if ((Opening_skip_ok != 0) && KeyPressPad1(PAD_START))
#else
        if ((Opening_frame_cnt > 400) && (Opening_skip_ok != 0) && KeyPressPad1(PAD_START))
#endif
        {
            if (Opening_trans_phase == 0)
            {
                Opening_trans_phase = 1;
                if (StatFlag(STAT_VOICE_OVER))
                {
                    Xa_error();
                }
                Snd_bgm_fade_ON(0x78, 0x18);
                Opening_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
                ((FADE*)Main.Fade)[3].Add = 1;
                Opening_fade_no = 0;
                Opening_bg_fade_out();
                Opening_timer = 0;
                Opening_scene_saved = Opening_scene_no;
                // scenes 0-3 jump to their movie step
                switch (Opening_scene_no)
                {
                case 0:
                case 1:
                    Opening_seq_no = 6;
                    break;
                case 2:
                    Opening_seq_no = 7;
                    break;
                case 3:
                    Opening_seq_no = 10;
                    break;
                }
                Opening_scene_no = 4;
            }
            if (Opening_trans_phase == 2)
            {
                Opening_trans_phase = 3;
                Opening_scene_saved = 4;
                Opening_scene_no = 4;
                Opening_draw_mode = 3;
            }
        }
        Opening_draw_tbl[Opening_draw_mode]();
        Opening_scene_tbl[Opening_scene_no]();
        Opening_sprite_draw();
        if (++Opening_frame_cnt == 0xFFFFFFFF)
        {
            Opening_frame_cnt = 0x191;
        }
        Task_sleep(1);
    } while (1);
}

VOID Opening_trans_wait(VOID)
{
    UINT i;
    OP_WORK* pSpr;  // current sprite

    pSpr = Opening_sprite_cur;
    i = 0;
    do
    {
        if ((pSpr->type & 0x10) != 0)
        {
            pSpr->flg = 0;
        }
        i++;
        pSpr++;
    } while (i < (UINT)(INT)Opening_sprite_num);

    if (Opening_trans_phase == 1)
    {
        Opening_frame_cnt = 0;
        if ((Fade_rtn == BGM_FADE_IDLE) && (Fade_status(0) != 0))
        {
            Opening_vis_mask = 0;
            Opening_vis_set(0, 1);
            Opening_trans_phase = 2;
            Opening_timer = 0x5A;
            Opening_scene_no = Opening_scene_saved;
        }
    }
}

VOID Opening_init(VOID)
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
    Opening_skip_ok = 1;
    Opening_draw_mode = 1;
    Main.Vloop = 0;
    Opening_fade_no = 0;
    Opening_seq_no = 0;
    Opening_timer = 0;
    Opening_vis_mask = 0;
    Opening_scroll_cnt = 0;
    Opening_blink_cnt = 0;
    Opening_trans_phase = 0;
    Opening_frame_cnt = 0;

    if (SysFlag(SYS_NEW_GAME))
    {
        if (!SysFlag(SYS_4TH_SURVIVOR))
        {
            if (StatFlag(STAT_PLAYER))
            {
                if (StatFlag(STAT_SCENARIO_B))
                {
                    Opening_scene_no = 3;
                }
                else
                {
                    Opening_scene_no = 1;
                }
            }
            else if (!StatFlag(STAT_SCENARIO_B))
            {
                Opening_scene_no = 0;
            }
            else
            {
                Opening_scene_no = 2;
            }
        }
        else
        {
            Opening_draw_mode = 3;
            Opening_scene_no = 4;
        }
    }
    else if (SysFlag(SYS_4TH_SURVIVOR))
    {
        Opening_draw_mode = 3;
        Opening_scene_no = 4;
    }
    else
    {
        u.idx = G.SaveData.Save_area - AREA_15;
        switch (u.idx)
        {
        case 0:
            if (StatFlag(STAT_PLAYER))
            {
                Opening_scene_no = 1;
            }
            else
            {
                Opening_scene_no = 0;
            }
            break;
        case 1:
            if (StatFlag(STAT_PLAYER))
            {
                Opening_scene_no = 3;
            }
            else
            {
                Opening_scene_no = 2;
            }
            break;
        default:
            Opening_exit();
            break;
        }
    }
    if (SysFlag(SYS_EX_BATTLE))
    {
        Opening_draw_mode = 3;
        Opening_scene_no = 4;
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

    switch (Opening_scene_no)
    {
    case 0:
    case 1:
        pFree_bak = G.pFree_work;
        G.pFree_work = (UCHAR*)OPENING_TEX_BUF;
        SetBgm(&u.bgm, 0x2B, BGM_NONE);
        pBgm = &u.bgm;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        Opening_sprite_num = 28;
        Opening_sprite_cur = Opening_sprite_s1;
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
    case 2:
        pFree_bak = G.pFree_work;
        G.pFree_work = (UCHAR*)OPENING_TEX_BUF;
        SetBgm(&u.bgm, 0x2C, BGM_NONE);
        pBgm = &u.bgm;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        Opening_sprite_num = 12;
        Opening_sprite_cur = Opening_sprite_s2;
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
    case 3:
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
        Opening_sprite_num = 18;
        Opening_sprite_cur = Opening_sprite_s3;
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

VOID Opening_exit(VOID)
{
    BGMCTR bgm;  // BGM request passed through pBgm

wait_fade:
    if (Fade_status(Opening_fade_no) == 0)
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

VOID Opening_bg_fade_in(VOID)
{
    if ((Opening_bg_flg & OPENING_BG_FADE_IN) != 0)
    {
        if (Fade_status(Opening_fade_no) != 0)
        {
            Opening_draw_mode = 1;
            Opening_bg_flg ^= OPENING_BG_FADE_IN;
        }
    }
    else
    {
        FadeSet(Opening_fade_no, FADE_BLEND_SUB, -256, FADE_MASK_RGB, 1);
        Opening_draw_mode = 0;
        Opening_bg_flg |= OPENING_BG_FADE_IN;
        BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    }
}

VOID Opening_bg_fade_out(VOID)
{
    if ((Opening_bg_flg & OPENING_BG_FADE_OUT) != 0)
    {
        if (Fade_status(Opening_fade_no) != 0)
        {
            Opening_bg_flg &= ~OPENING_BG_FADE_OUT;
            if ((Opening_bg_flg & OPENING_BG_HIDE_SPRITES) != 0)
            {
                Opening_draw_mode = 3;
                Opening_vis_mask = 0;
                Opening_vis_set(0, 1);
            }
            else
            {
                if ((Opening_bg_flg & OPENING_BG_KEEP_IDLE_DRAW) != 0)
                {
                    Opening_draw_mode = 1;
                }
                else
                {
                    Opening_draw_mode = 0;
                }
                Opening_bg_flg &= ~OPENING_BG_KEEP_IDLE_DRAW;
            }
            BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        }
    }
    else
    {
        FadeSet(Opening_fade_no, FADE_BLEND_SUB, 256, FADE_MASK_RGB, 1);
        Opening_draw_mode = 2;
        Opening_bg_flg |= OPENING_BG_FADE_OUT;
    }
}

VOID Opening_draw_idle(VOID)
{
}

VOID Opening_timeline_a(VOID)
{
    switch (Opening_seq_no)
    {
    case 0:
        Opening_fade_set(3, 0, RGB(255, 255, 255), NULL);
        SndBgmCtr(BGM_MAIN, BGM_START);
        Cd.Vol = 0x6B;
        Opening_seq_no = 1;
        Opening_timer = 0;
        Opening_fade_no = 3;
        goto next_timer;
    case 1:
        if (Opening_timer == 0xF0)
        {
            Memcpy(OPENING_BG_BUF, OPENING_TEX_BUF, 0x25800);
            Opening_bg_fade_in();
        }
        if (Opening_timer == 0x1A4)
        {
            Xa_play(1, 1);
        }
        if (Opening_timer == 0x1AE)
        {
            Opening_vis_mask = 3;
            Opening_vis_set(7, 1);
        }
        if (Opening_timer == 0x319)
        {
            Opening_vis_mask = 3;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer != 0x337)
        {
            goto next_timer;
        }
        Opening_bg_fade_out();
        Opening_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
        Opening_vis_mask = 0x3C;
        Opening_vis_set(0x17, 0);
        Opening_seq_no = 2;
        Opening_timer = 0;
        break;
    case 2:
        if (Opening_timer == 0x40)
        {
            Xa_play(1, 2);
        }
        if (Opening_timer == 0x4A)
        {
            Opening_vis_mask = 0xC0;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0x15D)
        {
            Opening_vis_mask = 0xC0;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer == 0x167)
        {
            Opening_vis_mask = 0x300;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0x36B)
        {
            Opening_vis_mask = 0x300;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer != 0x389)
        {
            goto next_timer;
        }
        Opening_vis_mask = 0x3C;
        Opening_vis_set(0x1B, 0);
        Opening_vis_mask = 0x400;
        Opening_vis_set(0x47, 0);
        Opening_seq_no = 3;
        Opening_timer = 0;
        break;
    case 3:
        if (Opening_timer == 0x5E)
        {
            Opening_vis_mask = 0x7800;
            Opening_vis_set(7, 0);
            Xa_play(1, 3);
        }
        if (Opening_timer == 0x68)
        {
            Opening_vis_mask = 0x18000;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0xCC)
        {
            Opening_vis_mask = 0x400;
            Opening_vis_set(0x4B, 0);
        }
        if (Opening_timer == 0x141)
        {
            Opening_vis_mask = 0x18000;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer != 0x15F)
        {
            goto next_timer;
        }
        Memcpy(OPENING_BG_BUF, OPENING_SCENE_TIM_BUF, 0x25800);
        Opening_bg_fade_in();
        Opening_vis_mask = 0x7800;
        Opening_vis_set(0xB, 0);
        Opening_seq_no = 4;
        Opening_timer = 0;
        break;
    case 4:
        if (Opening_timer == 0x5E)
        {
            Opening_vis_mask = 0;
            Opening_vis_set(0, 1);
            Xa_play(1, 4);
        }
        if (Opening_timer == 0x68)
        {
            Opening_vis_mask = 0x60000;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0x226)
        {
            Opening_vis_mask = 0x60000;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer != 0x244)
        {
            goto next_timer;
        }
        Opening_bg_fade_out();
        Opening_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
        Opening_vis_mask = 0x80000;
        Opening_vis_set(0x27, 0);
        Opening_seq_no = 5;
        Opening_timer = 0;
        break;
    case 5:
        if (Opening_timer == 0x60)
        {
            Opening_vis_mask = 0xF00000;
            Opening_vis_set(7, 0);
            Xa_play(1, 5);
        }
        if (Opening_timer == 0x6A)
        {
            Opening_vis_mask = 0x3000000;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0xC9)
        {
            Opening_vis_mask = 0x3000000;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer == 0xD3)
        {
            Opening_vis_mask = 0xC000000;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0x105)
        {
            Opening_vis_mask = 0x80000;
            Opening_vis_set(0x2B, 0);
        }
        if (Opening_timer == 0x145)
        {
            Opening_vis_mask = 0xC000000;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer == 0x1BD)
        {
            Snd_bgm_fade_ON(0x78, 0x18);
            Opening_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
            Opening_fade_no = 0;
            Opening_skip_ok = 0;
            Opening_trans_phase = 2;
            Opening_bg_fade_out();
        }
        if ((Opening_timer < 0x1BE) || (Fade_status(Opening_fade_no) == 0))
        {
            goto next_timer;
        }
        Opening_skip_ok = 1;
        Opening_vis_mask = 0;
        Opening_vis_set(0, 1);
        Opening_seq_no = 6;
        Opening_timer = 0;
        break;
    case 6:
        if ((Opening_timer != 100) || (Fade_rtn != BGM_FADE_IDLE))
        {
            goto next_timer;
        }
        G.Status_flg &= ~STAT_CINESCO;
        Init_movie_work(MOVIE_OPN1ST);
        Opening_seq_no = 7;
        Opening_timer = 0;
        break;
    case 7:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Opening_seq_no = 8;
        Opening_timer = 0;
        break;
    case 8:
        if (Opening_timer != 1)
        {
            goto next_timer;
        }
        Init_movie_work(MOVIE_OPN2ND);
        Opening_seq_no = 9;
        Opening_timer = 0;
        break;
    case 9:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Opening_seq_no = 10;
        Opening_timer = 0;
        break;
    case 10:
        if (Opening_timer == 10)
        {
            Opening_draw_mode = 3;
            Opening_scene_no = 4;
        }
        goto next_timer;
    default:
        goto next_timer;
    }
next_timer:
    Opening_timer++;
}

VOID Opening_timeline_b(VOID)
{
    switch (Opening_seq_no)
    {
    case 0:
        Opening_fade_set(3, 0, RGB(255, 255, 255), NULL);
        SndBgmCtr(BGM_MAIN, BGM_START);
        Cd.Vol = 0x6B;
        Opening_seq_no = 1;
        Opening_timer = 0;
        Opening_fade_no = 3;
        goto next_timer;
    case 1:
        if (Opening_timer == 0xF0)
        {
            Xa_play(1, 6);
        }
        if (Opening_timer == 0xFA)
        {
            Opening_vis_mask = 3;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer != 0x20B)
        {
            goto next_timer;
        }
        Opening_vis_mask = 3;
        Opening_vis_set(0xB, 0);
        Opening_timer = 0;
        Opening_seq_no = 2;
        break;
    case 2:
        if (Opening_timer == 1)
        {
            Xa_play(1, 7);
        }
        if (Opening_timer == 0xB)
        {
            Opening_vis_mask = 0xC;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0xBE)
        {
            Xa_play(1, 8);
        }
        if (Opening_timer != 0x184)
        {
            goto next_timer;
        }
        Opening_vis_mask = 0xC;
        Opening_vis_set(0xB, 0);
        Memcpy(OPENING_BG_BUF, OPENING_TEX_BUF, 0x25800);
        Opening_bg_fade_in();
        Opening_timer = 0;
        Opening_seq_no = 3;
        break;
    case 3:
        if (Opening_timer == 0x80)
        {
            Xa_play(1, 9);
        }
        if (Opening_timer == 0x8A)
        {
            Opening_vis_mask = 0x30;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0x150)
        {
            Opening_vis_mask = 0x30;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer != 0x18C)
        {
            goto next_timer;
        }
        Opening_bg_fade_out();
        Opening_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
        Opening_timer = 0;
        Opening_seq_no = 4;
        break;
    case 4:
        if (Opening_timer == 0x3C)
        {
            Xa_play(1, 10);
        }
        if (Opening_timer == 0x46)
        {
            Opening_vis_mask = 0xC0;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer != 0x112)
        {
            goto next_timer;
        }
        Opening_vis_mask = 0xC0;
        Opening_vis_set(0xB, 0);
        Opening_timer = 0;
        Opening_seq_no = 5;
        break;
    case 5:
        if (Opening_timer == 1)
        {
            Xa_play(1, 0xB);
        }
        if (Opening_timer == 0xB)
        {
            Opening_vis_mask = 0x300;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer != 0xFD)
        {
            goto next_timer;
        }
        Opening_vis_mask = 0x300;
        Opening_vis_set(0xB, 0);
        Memcpy(OPENING_BG_BUF, OPENING_SCENE_TIM_BUF, 0x25800);
        Opening_bg_fade_in();
        Opening_timer = 0;
        Opening_seq_no = 6;
        break;
    case 6:
        if (Opening_timer == 0x80)
        {
            Xa_play(1, 0xC);
        }
        if (Opening_timer == 0x8A)
        {
            Opening_vis_mask = 0xC00;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0x133)
        {
            Opening_vis_mask = 0xC00;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer == 0x205)
        {
            Snd_bgm_fade_ON(0x78, 0x18);
            Opening_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
            Opening_fade_no = 0;
            Opening_bg_fade_out();
            Opening_skip_ok = 0;
            Opening_trans_phase = 2;
        }
        if ((Opening_timer < 0x206) || (Fade_status(Opening_fade_no) == 0))
        {
            goto next_timer;
        }
        Opening_vis_mask = 0;
        Opening_vis_set(0, 1);
        Opening_skip_ok = 1;
        Opening_seq_no = 7;
        Opening_timer = 0;
        break;
    case 7:
        if ((Opening_timer != 100) || (Fade_rtn != BGM_FADE_IDLE))
        {
            goto next_timer;
        }
        G.Status_flg &= ~STAT_CINESCO;
        Init_movie_work(MOVIE_OPN1ST);
        Opening_seq_no = 8;
        Opening_timer = 0;
        break;
    case 8:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Opening_seq_no = 9;
        Opening_timer = 0;
        break;
    case 9:
        if (Opening_timer != 1)
        {
            goto next_timer;
        }
        Init_movie_work(MOVIE_OPN2NDR);
        Opening_seq_no = 10;
        Opening_timer = 0;
        break;
    case 10:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Opening_seq_no = 0xB;
        Opening_timer = 0;
        break;
    case 0xB:
        if (Opening_timer == 10)
        {
            Opening_draw_mode = 3;
            Opening_scene_no = 4;
        }
        goto next_timer;
    default:
        goto next_timer;
    }
next_timer:
    Opening_timer++;
}

VOID Opening_timeline_c(VOID)
{
    switch (Opening_seq_no)
    {
    case 0:
        Opening_fade_set(3, 0, RGB(255, 255, 255), NULL);
        SndBgmCtr(BGM_MAIN, BGM_START);
        Cd.Vol = 0x6B;
        Opening_seq_no = 1;
        Opening_timer = 0;
        Opening_fade_no = 3;
        goto next_timer;
    case 1:
        if (Opening_timer == 0xF0)
        {
            Xa_play(1, 6);
        }
        if (Opening_timer == 0xFA)
        {
            Opening_vis_mask = 3;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer != 0x20B)
        {
            goto next_timer;
        }
        Opening_vis_mask = 3;
        Opening_vis_set(0xB, 0);
        Opening_timer = 0;
        Opening_seq_no = 2;
        break;
    case 2:
        if (Opening_timer == 1)
        {
            Xa_play(1, 7);
        }
        if (Opening_timer == 0xB)
        {
            Opening_vis_mask = 0xC;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer != 0x1B6)
        {
            goto next_timer;
        }
        Opening_vis_mask = 0xC;
        Opening_vis_set(0xB, 0);
        Opening_timer = 0;
        Opening_seq_no = 3;
        break;
    case 3:
        if (Opening_timer == 10)
        {
            Xa_play(1, 8);
        }
        if (Opening_timer == 0x14)
        {
            Opening_vis_mask = 0x30;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer != 0x8C)
        {
            goto next_timer;
        }
        Opening_vis_mask = 0x30;
        Opening_vis_set(0xB, 0);
        Opening_timer = 0;
        Opening_seq_no = 4;
        break;
    case 4:
        if (Opening_timer == 1)
        {
            Xa_play(1, 9);
        }
        if (Opening_timer == 0xB)
        {
            Opening_vis_mask = 0xC0;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer != 0x142)
        {
            goto next_timer;
        }
        Opening_vis_mask = 0xC0;
        Opening_vis_set(0xB, 0);
        Memcpy(OPENING_BG_BUF, OPENING_TEX_BUF, 0x25800);
        Opening_bg_fade_in();
        Opening_timer = 0;
        Opening_seq_no = 5;
        break;
    case 5:
        if (Opening_timer == 0x80)
        {
            Xa_play(1, 0xE);
        }
        if (Opening_timer != 0x151)
        {
            goto next_timer;
        }
        Opening_bg_fade_out();
        Opening_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
        Opening_timer = 0;
        Opening_seq_no = 6;
        break;
    case 6:
        if (Opening_timer == 0x5A)
        {
            Xa_play(1, 10);
        }
        if (Opening_timer == 100)
        {
            Opening_vis_mask = 0x300;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer != 0x150)
        {
            goto next_timer;
        }
        Opening_vis_mask = 0x300;
        Opening_vis_set(0xB, 0);
        Opening_timer = 0;
        Opening_seq_no = 7;
        break;
    case 7:
        if (Opening_timer == 1)
        {
            Xa_play(1, 0xB);
        }
        if (Opening_timer == 0xB)
        {
            Opening_vis_mask = 0xC00;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer != 0x10A)
        {
            goto next_timer;
        }
        Opening_vis_mask = 0xC00;
        Opening_vis_set(0xB, 0);
        Opening_timer = 0;
        Opening_seq_no = 8;
        break;
    case 8:
        if (Opening_timer == 1)
        {
            Xa_play(1, 0xC);
        }
        if (Opening_timer == 0xB)
        {
            Opening_vis_mask = 0x3000;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0x1B9)
        {
            Opening_vis_mask = 0x3000;
            Opening_vis_set(0xB, 0);
            Memcpy(OPENING_BG_BUF, OPENING_SCENE_TIM_BUF, 0x25800);
            Opening_bg_fade_in();
        }
        if (Opening_timer == 0x1C3)
        {
            Opening_vis_mask = 0xC000;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0x2E2)
        {
            Opening_vis_mask = 0xC000;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer != 0x300)
        {
            goto next_timer;
        }
        Opening_timer = 0;
        Opening_seq_no = 9;
        break;
    case 9:
        if (Opening_timer == 1)
        {
            Xa_play(1, 0xD);
        }
        if (Opening_timer == 0xB)
        {
            Opening_vis_mask = 0x30000;
            Opening_vis_set(7, 0);
        }
        if (Opening_timer == 0x181)
        {
            Opening_vis_mask = 0x30000;
            Opening_vis_set(0xB, 0);
        }
        if (Opening_timer == 0x253)
        {
            Snd_bgm_fade_ON(0x78, 0x18);
            Opening_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
            Opening_fade_no = 0;
            Opening_bg_fade_out();
            Opening_skip_ok = 0;
            Opening_trans_phase = 2;
        }
        if ((Opening_timer < 0x254) || (Fade_status(Opening_fade_no) == 0))
        {
            goto next_timer;
        }
        Opening_vis_mask = 0;
        Opening_vis_set(0, 1);
        Opening_skip_ok = 1;
        Opening_seq_no = 10;
        Opening_timer = 0;
        break;
    case 10:
        if ((Opening_timer != 100) || (Fade_rtn != BGM_FADE_IDLE))
        {
            goto next_timer;
        }
        G.Status_flg &= ~STAT_CINESCO;
        Init_movie_work(MOVIE_OPN1ST);
        Opening_seq_no = 0xB;
        Opening_timer = 0;
        break;
    case 0xB:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Opening_seq_no = 0xC;
        Opening_timer = 0;
        break;
    case 0xC:
        if (Opening_timer != 1)
        {
            goto next_timer;
        }
        Init_movie_work(MOVIE_OPN2NDR);
        Opening_seq_no = 0xD;
        Opening_timer = 0;
        break;
    case 0xD:
        if (SysFlag(SYS_MOVIE))
        {
            goto next_timer;
        }
        Opening_seq_no = 0xE;
        Opening_timer = 0;
        break;
    case 0xE:
        if (Opening_timer == 10)
        {
            Opening_draw_mode = 3;
            Opening_scene_no = 4;
        }
        goto next_timer;
    default:
        goto next_timer;
    }
next_timer:
    Opening_timer++;
}

VOID Opening_sprite_draw(VOID)
{
    UCHAR flg;       // sprite flag byte, bit 0 = visible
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
    if (Opening_scroll_cnt != 0)
    {
        Opening_scroll_cnt--;
        Opening_scroll_dy = 0;
    }
    else
    {
        Opening_scroll_cnt = 10;
        Opening_scroll_dy = -1;
    }
    if (Opening_blink_cnt != 0)
    {
        Opening_blink_cnt--;
        Opening_blink_dy = 0;
    }
    else
    {
        Opening_blink_cnt = 3;
        Opening_blink_dy = -1;
    }

    pSpr = Opening_sprite_cur;
    count = (INT)Opening_sprite_num;
    p = Opening_prim[G.Cbuf_id];
    do
    {
        count--;
#if !defined(LOCALE_JA_JP) && !defined(LOCALE_TEX_PAL)
        if ((pSpr->type & 0x10) != 0)
        {
            pSpr->flg = 0;
        }
#endif
        flg = pSpr->flg;
        if ((flg & 1) != 0)
        {
            // a high nibble above 2 sets none of pTbl, x, y, tpage_add and code_rgb, so the draw uses
            // stale values. outside the JA and TEX_PAL builds bit 4 clears flg above, so the picture
            // case (1) is never reached
            switch (pSpr->type >> 4)
            {
            case 0:
                // moji: fade in / fade out on the rgb value, optional scroll
                pTbl = &Opening_moji_tbl[pSpr->no];
                if ((pSpr->flg & 4) != 0)
                {
                    pSpr->rgb += 0x20202;
                    if ((INT)pSpr->rgb > 0x60605F)
                    {
                        pSpr->rgb = 0x00606060;
                        pSpr->flg &= 0xF9;
                    }
                }
                if ((pSpr->flg & 8) != 0)
                {
                    pSpr->rgb -= 0x20202;
                    if ((INT)pSpr->rgb < 1)
                    {
                        pSpr->rgb = 0;
                        pSpr->flg &= 0xF7;
                    }
                }
                tpage_add = 0xA0;
                code_rgb = (ULONG)pSpr->rgb + 0x2E000000;
                if ((pSpr->flg & 0x10) != 0)
                {
                    pSpr->y += Opening_scroll_dy;
                }
                x = pSpr->x;
                y = pSpr->y;
                break;
            case 1:
                // picture: opaque fixed grey at x/y; flg bit 3 clears the sprite
                pSpr->rgb = 0x00808080;
                pTbl = &Opening_pict_tbl[pSpr->no];
                if ((pSpr->flg & 8) != 0)
                {
                    pSpr->flg = 0;
                }
                tpage_add = 0x20;
                x = pSpr->x;
                y = pSpr->y;
                code_rgb = (ULONG)pSpr->rgb + 0x2C000000;
                break;
            case 2:
                // zoom moji: fade on rgb, the table entry's w/h stepped in place by 2 * blink_dy,
                // centred on screen
                pTbl = &Opening_moji_tbl[pSpr->no];
                if ((pSpr->flg & 4) != 0)
                {
                    pSpr->rgb += 0x20202;
                    if ((INT)pSpr->rgb > 0x60605F)
                    {
                        pSpr->rgb = 0x00606060;
                        pSpr->flg &= 0xF9;
                    }
                }
                if ((pSpr->flg & 8) != 0)
                {
                    pSpr->rgb -= 0x10101;
                    if ((INT)pSpr->rgb < 1)
                    {
                        pSpr->rgb = 0;
                        pSpr->flg &= 0xF7;
                    }
                }
                tpage_add = 0xA0;
                code_rgb = (ULONG)pSpr->rgb + 0x2E000000;
                if ((pSpr->flg & 0x20) != 0)
                {
                    pTbl->w = pTbl->w + Opening_blink_dy * -2;
                    pTbl->h = pTbl->h + Opening_blink_dy * -2;
                }
                if ((pSpr->flg & 0x40) != 0)
                {
                    pTbl->w = pTbl->w + Opening_blink_dy * 2;
                    pTbl->h = pTbl->h + Opening_blink_dy * 2;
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

VOID Opening_vis_set(UCHAR Flg, UCHAR Clr_sw)
{
    UINT i;        // bit of Opening_vis_mask
    OP_WORK* pSpr; // current sprite

    pSpr = Opening_sprite_cur;
    i = 0;
    do
    {
        if (((Opening_vis_mask >> i) & 1) != 0)
        {
            pSpr->flg = Flg;
        }
        else if (Clr_sw != 0)
        {
            pSpr->flg = 0;
        }
#if !defined(LOCALE_JA_JP) && !defined(LOCALE_TEX_PAL)
        if ((pSpr->type & 0x10) != 0)
        {
            pSpr->flg = 0;
        }
#endif
        i++;
        pSpr++;
    } while (i < (UINT)(INT)Opening_sprite_num);
}

VOID Opening_fade_set(INT Fade_no, USHORT Ctrl, ULONG Col, ULONG* pPos)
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
