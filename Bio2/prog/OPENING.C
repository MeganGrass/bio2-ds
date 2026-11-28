/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\OPENING.C
 */

#include "DEF\TYPES.H"
#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include "OPENING.H"
#include "CD.H"
#include "CONFIG.H"
#include "DIESPR.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "SND.H"
#include "SUB.H"
#include "DIEDEMO.H"
#include "DOOR.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"

// OPENING overlay data tables, followed by the zero-initialised runtime variables
VOID* Opening_draw_tbl[4] =
{
    (VOID*)Opening_bg_fade_in,     // 0 //
    (VOID*)Opening_draw_idle,      // 1 //
    (VOID*)Opening_bg_fade_out,    // 2 //
    (VOID*)Opening_exit            // 3 //
};

VOID* Opening_scene_tbl[5] =
{
    (VOID*)Opening_timeline_a,     // 0 //
    (VOID*)Opening_timeline_a,     // 1 //
    (VOID*)Opening_timeline_b,     // 2 //
    (VOID*)Opening_timeline_c,     // 3 //
    (VOID*)Opening_trans_wait      // 4 //
};

OP_MOJI_TBL Opening_moji_tbl[14] =
{
    { 0x0005, 0x7800, 0x00, 0x00, 0xA0, 0xA0, 0xA0, 0xA0 },  // 0  //
    { 0x0006, 0x7800, 0x20, 0x00, 0x9F, 0xA0, 0xA0, 0xA0 },  // 1  //
    { 0x0007, 0x7800, 0x40, 0x00, 0xA0, 0xA0, 0xA0, 0xA0 },  // 2  //
    { 0x0008, 0x7800, 0x60, 0x00, 0x9F, 0xA0, 0xA0, 0xA0 },  // 3  //
    { 0x0015, 0x78C0, 0x00, 0x00, 0xBD, 0xBE, 0xC8, 0xC8 },  // 4  //
    { 0x000A, 0x7840, 0x00, 0x00, 0xA0, 0xA0, 0xA0, 0xA0 },  // 5  //
    { 0x000A, 0x7840, 0x00, 0xA0, 0x9F, 0x50, 0xA0, 0xA0 },  // 6  //
    { 0x000B, 0x7840, 0x20, 0x00, 0xA0, 0xA0, 0xA0, 0xA0 },  // 7  //
    { 0x000B, 0x7840, 0x20, 0xA0, 0x9F, 0x50, 0xA0, 0x50 },  // 8  //
    { 0x0016, 0x7900, 0x40, 0x00, 0xBD, 0xBE, 0x14, 0x14 },  // 9  //
    { 0x000C, 0x7880, 0x40, 0x00, 0xA0, 0xA0, 0xA0, 0xA0 },  // 10 //
    { 0x000C, 0x7880, 0x40, 0xA0, 0xA0, 0x50, 0xA0, 0x50 },  // 11 //
    { 0x000D, 0x7880, 0x60, 0x00, 0x9F, 0xA0, 0xA0, 0xA0 },  // 12 //
    { 0x000D, 0x7880, 0x60, 0xA0, 0x9F, 0x50, 0xA0, 0x50 }   // 13 //
};

OP_MOJI_TBL Opening_pict_tbl[22] =
{
    { 0x0018, 0x7940, 0x00, 0x00, 0xFF, 0x20, 0xFF, 0x20 },  // 0  //
    { 0x0018, 0x7940, 0x00, 0x20, 0xFF, 0x20, 0xFF, 0x20 },  // 1  //
    { 0x0018, 0x7940, 0x00, 0x40, 0xFF, 0x20, 0xFF, 0x20 },  // 2  //
    { 0x0018, 0x7940, 0x00, 0x60, 0xFF, 0x20, 0xFF, 0x20 },  // 3  //
    { 0x0018, 0x7940, 0x00, 0x80, 0xFF, 0x20, 0xFF, 0x20 },  // 4  //
    { 0x0018, 0x7940, 0x00, 0xA0, 0xFF, 0x20, 0xFF, 0x20 },  // 5  //
    { 0x0018, 0x7940, 0x00, 0xC0, 0xFF, 0x20, 0xFF, 0x20 },  // 6  //
    { 0x0019, 0x7940, 0x00, 0x00, 0xFF, 0x20, 0xFF, 0x20 },  // 7  //
    { 0x0019, 0x7940, 0x00, 0x20, 0xFF, 0x20, 0xFF, 0x20 },  // 8  //
    { 0x0019, 0x7940, 0x00, 0x40, 0xFF, 0x20, 0xFF, 0x20 },  // 9  //
    { 0x0019, 0x7940, 0x00, 0x60, 0xFF, 0x20, 0xFF, 0x20 },  // 10 //
    { 0x0019, 0x7940, 0x00, 0x80, 0xFF, 0x20, 0xFF, 0x20 },  // 11 //
    { 0x0019, 0x7940, 0x00, 0xA0, 0xFF, 0x20, 0xFF, 0x20 },  // 12 //
    { 0x0019, 0x7940, 0x00, 0x00, 0xFF, 0x20, 0xFF, 0x20 },  // 13 //
    { 0x0019, 0x7940, 0x00, 0x20, 0xFF, 0x20, 0xFF, 0x20 },  // 14 //
    { 0x0019, 0x7940, 0x00, 0x40, 0xFF, 0x10, 0xFF, 0x10 },  // 15 //
    { 0x0019, 0x7940, 0x00, 0x50, 0xFF, 0x20, 0xFF, 0x20 },  // 16 //
    { 0x0019, 0x7940, 0x00, 0x70, 0xFF, 0x10, 0xFF, 0x10 },  // 17 //
    { 0x0019, 0x7940, 0x00, 0x80, 0xFF, 0x20, 0xFF, 0x20 },  // 18 //
    { 0x0019, 0x7940, 0x00, 0xA0, 0xFF, 0x20, 0xFF, 0x20 },  // 19 //
    { 0x0019, 0x7940, 0x00, 0xC0, 0xFF, 0x10, 0xFF, 0x10 },  // 20 //
    { 0x0019, 0x7940, 0x00, 0xD0, 0xFF, 0x10, 0xFF, 0x10 }   // 21 //
};

OP_WORK Opening_sprite_s1[28] =
{
    { 0x06, 0x10, 0x10, 0x00, 0x0020, 0x00B4, 0x00000000 },  // 0  //
    { 0x06, 0x10, 0x10, 0x00, 0x0020, 0x00B4, 0x00000000 },  // 1  //
    { 0x00, 0x00, 0x20, 0x00, 0x0000, 0x000A, 0x00000000 },  // 2  //
    { 0x00, 0x00, 0x20, 0x01, 0x00A0, 0x000A, 0x00000000 },  // 3  //
    { 0x00, 0x00, 0x20, 0x02, 0x0000, 0x00AA, 0x00000000 },  // 4  //
    { 0x00, 0x00, 0x20, 0x03, 0x00A0, 0x00AA, 0x00000000 },  // 5  //
    { 0x06, 0x11, 0x10, 0x01, 0x0020, 0x00B4, 0x00000000 },  // 6  //
    { 0x06, 0x11, 0x10, 0x01, 0x0020, 0x00B4, 0x00000000 },  // 7  //
    { 0x06, 0x12, 0x10, 0x02, 0x0020, 0x00B4, 0x00000000 },  // 8  //
    { 0x06, 0x12, 0x10, 0x02, 0x0020, 0x00B4, 0x00000000 },  // 9  //
    { 0x00, 0x20, 0x15, 0x04, 0x00A0, 0x0078, 0x00000000 },  // 10 //
    { 0x00, 0x01, 0x20, 0x05, 0x0000, 0x0000, 0x00000000 },  // 11 //
    { 0x00, 0x01, 0x20, 0x06, 0x0000, 0x00A0, 0x00000000 },  // 12 //
    { 0x00, 0x01, 0x20, 0x07, 0x00A0, 0x0000, 0x00000000 },  // 13 //
    { 0x00, 0x01, 0x20, 0x08, 0x00A0, 0x00A0, 0x00000000 },  // 14 //
    { 0x06, 0x13, 0x10, 0x03, 0x0020, 0x00B4, 0x00000000 },  // 15 //
    { 0x06, 0x13, 0x10, 0x03, 0x0020, 0x00B4, 0x00000000 },  // 16 //
    { 0x06, 0x14, 0x10, 0x04, 0x0020, 0x00B4, 0x00000000 },  // 17 //
    { 0x06, 0x14, 0x10, 0x04, 0x0020, 0x00B4, 0x00000000 },  // 18 //
    { 0x00, 0x20, 0x15, 0x09, 0x00A0, 0x0078, 0x00000000 },  // 19 //
    { 0x00, 0x02, 0x20, 0x0A, 0x0000, 0x0000, 0x00000000 },  // 20 //
    { 0x00, 0x02, 0x20, 0x0B, 0x0000, 0x00A0, 0x00000000 },  // 21 //
    { 0x00, 0x02, 0x20, 0x0C, 0x00A0, 0x0000, 0x00000000 },  // 22 //
    { 0x00, 0x02, 0x20, 0x0D, 0x00A0, 0x00A0, 0x00000000 },  // 23 //
    { 0x06, 0x15, 0x10, 0x05, 0x0020, 0x00B4, 0x00000000 },  // 24 //
    { 0x06, 0x15, 0x10, 0x05, 0x0020, 0x00B4, 0x00000000 },  // 25 //
    { 0x06, 0x16, 0x10, 0x06, 0x0020, 0x00B4, 0x00000000 },  // 26 //
    { 0x06, 0x16, 0x10, 0x06, 0x0020, 0x00B4, 0x00000000 }   // 27 //
};

OP_WORK Opening_sprite_s2[12] =
{
    { 0x06, 0x10, 0x10, 0x07, 0x0020, 0x00B4, 0x00000000 },  // 0  //
    { 0x06, 0x10, 0x10, 0x07, 0x0020, 0x00B4, 0x00000000 },  // 1  //
    { 0x06, 0x11, 0x10, 0x08, 0x0020, 0x00B4, 0x00000000 },  // 2  //
    { 0x06, 0x11, 0x10, 0x08, 0x0020, 0x00B4, 0x00000000 },  // 3  //
    { 0x06, 0x12, 0x10, 0x09, 0x0020, 0x00B4, 0x00000000 },  // 4  //
    { 0x06, 0x12, 0x10, 0x09, 0x0020, 0x00B4, 0x00000000 },  // 5  //
    { 0x06, 0x13, 0x10, 0x0A, 0x0020, 0x00B4, 0x00000000 },  // 6  //
    { 0x06, 0x13, 0x10, 0x0A, 0x0020, 0x00B4, 0x00000000 },  // 7  //
    { 0x06, 0x14, 0x10, 0x0B, 0x0020, 0x00B4, 0x00000000 },  // 8  //
    { 0x06, 0x14, 0x10, 0x0B, 0x0020, 0x00B4, 0x00000000 },  // 9  //
    { 0x06, 0x15, 0x10, 0x0C, 0x0020, 0x00B4, 0x00000000 },  // 10 //
    { 0x06, 0x15, 0x10, 0x0C, 0x0020, 0x00B4, 0x00000000 }   // 11 //
};

OP_WORK Opening_sprite_s3[18] =
{
    { 0x06, 0x10, 0x10, 0x0D, 0x0020, 0x00B4, 0x00000000 },  // 0  //
    { 0x06, 0x10, 0x10, 0x0D, 0x0020, 0x00B4, 0x00000000 },  // 1  //
    { 0x06, 0x11, 0x10, 0x0E, 0x0020, 0x00B4, 0x00000000 },  // 2  //
    { 0x06, 0x11, 0x10, 0x0E, 0x0020, 0x00B4, 0x00000000 },  // 3  //
    { 0x06, 0x12, 0x10, 0x0F, 0x0020, 0x00C4, 0x00000000 },  // 4  //
    { 0x06, 0x12, 0x10, 0x0F, 0x0020, 0x00C4, 0x00000000 },  // 5  //
    { 0x06, 0x13, 0x10, 0x10, 0x0020, 0x00B4, 0x00000000 },  // 6  //
    { 0x06, 0x13, 0x10, 0x10, 0x0020, 0x00B4, 0x00000000 },  // 7  //
    { 0x06, 0x14, 0x10, 0x11, 0x0020, 0x00C4, 0x00000000 },  // 8  //
    { 0x06, 0x14, 0x10, 0x11, 0x0020, 0x00C4, 0x00000000 },  // 9  //
    { 0x06, 0x15, 0x10, 0x12, 0x0020, 0x00B4, 0x00000000 },  // 10 //
    { 0x06, 0x15, 0x10, 0x12, 0x0020, 0x00B4, 0x00000000 },  // 11 //
    { 0x06, 0x16, 0x10, 0x13, 0x0020, 0x00B4, 0x00000000 },  // 12 //
    { 0x06, 0x16, 0x10, 0x13, 0x0020, 0x00B4, 0x00000000 },  // 13 //
    { 0x06, 0x17, 0x10, 0x14, 0x0020, 0x00C4, 0x00000000 },  // 14 //
    { 0x06, 0x17, 0x10, 0x14, 0x0020, 0x00C4, 0x00000000 },  // 15 //
    { 0x06, 0x18, 0x10, 0x15, 0x0020, 0x00C4, 0x00000000 },  // 16 //
    { 0x06, 0x18, 0x10, 0x15, 0x0020, 0x00C4, 0x00000000 }   // 17 //
};

// Cd_read file codes. Opening_init loads and maps [0..3] as TIMs first; its
// scene branches also load and map [4] (scene 3), and load [5], [7], [8] into
// OPENING_TEX_BUF and [6], [9] into Opening_scene_tim_buf.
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

// explicitly zero-initialised (not tentative/COMMON) so these land in .data, at their natural
// (non-4-byte) alignment, in declaration order directly after Opening_cd_no; a plain tentative
// definition becomes a COMMON symbol instead, which the linker places by name-hash order
UCHAR Opening_fade_no = 0;    // fade channel id
USHORT Opening_seq_no = 0;    // sequence step number
ULONG Opening_frame_cnt = 0;    // frame counter
USHORT Opening_scene_saved = 0;    // scene number to resume at
UCHAR Opening_skip_ok = 0;    // 1 when the skip button is accepted
SHORT Opening_sprite_num = 0;    // sprite count of the current scene
UCHAR Opening_draw_mode = 0;    // index into Opening_draw_tbl
USHORT Opening_timer = 0;    // scene timer
USHORT Opening_scene_no = 0;    // current scene number
UCHAR Opening_trans_phase = 0;    // skip-transition phase (see OPENING.H)
POLY_FT4 Opening_prim[2][32] = { 0 };    // sprite packets, two draw buffers
OP_WORK* Opening_sprite_cur = 0;    // sprite work entry being drawn
SHORT Opening_scroll_dy = 0;    // this frame's Y step for scrolling moji sprites
SHORT Opening_blink_dy = 0;    // this frame's size step for zooming moji sprites
USHORT Opening_scroll_cnt = 0;    // frames until the next scroll step
USHORT Opening_blink_cnt = 0;    // frames until the next zoom step
UCHAR Opening_bg_flg = 0;    // background crossfade flags (see OPENING.H)
ULONG Opening_vis_mask = 0;    // bit mask of the visible sprites

// local 5-byte table; Opening_init has two such initialised locals (one all zero and unread,
// the other holding the Ctpage values 05 0A 15 18 18) and indexes the second one
typedef struct
{
    UCHAR t[5];    // Ctpage values
} OP_CTPAGE_TBL;

VOID Opening(VOID)
{
    Opening_init();
    do
    {
        if ((Opening_frame_cnt > 400) && (Opening_skip_ok != 0) && ((G.Padd1 & PAD_START) != 0))
        {
            if (Opening_trans_phase == 0)
            {
                Opening_trans_phase = 1;
                if ((G.Status_flg & STAT_XA_VOICE) != 0)
                {
                    Xa_error();
                }
                Snd_bgm_fade_ON(0x78, 0x18);
                Opening_bg_flg = OPENING_BG_KEEP_IDLE_DRAW;
                ((OP_FADE*)Main.Fade)[3].Add = 1;
                Opening_fade_no = 0;
                Opening_bg_fade_out();
                Opening_timer = 0;
                Opening_scene_saved = Opening_scene_no;
                // scenes 0-3 pick their resume step; any other scene keeps Opening_seq_no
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
        ((VOID (*)(VOID))Opening_draw_tbl[Opening_draw_mode])();
        ((VOID (*)(VOID))Opening_scene_tbl[Opening_scene_no])();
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
    UINT i;    // loop counter
    OP_WORK* pSpr;  // current sprite slot being updated, starts at Opening_sprite_cur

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
        if ((Fade_rtn == 0) && (Fade_status(0) != 0))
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
    // 40-byte stack gap below the ctpage copy, never read
    volatile UCHAR frame_gap[40];    // unused stack gap
    ULONG cd_ret;       // Cd_read result; the read is repeated while it is 0xFFFFFFFF
    UCHAR* pFree_bak;   // G.pFree_work saved around the BGM load so the work area can be released
    // all zero and never read; it only reserves this stack slot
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
    // G.Ctpage value set before mapping each TIM, indexed by its Opening_cd_no slot (0..4)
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
    // the loop index and the BGM request occupy the same 2-byte stack slot
    union
    {
        BGMCTR bgm;    // BGM request
        USHORT idx;    // loop index
    } u;

    Task_suspend(0);
    Bg_set_mode(2, 0);
    G.Status_flg |= STAT_CINESCO;
    SetGeomScreen(0xD0);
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

    // scene selection from System_flg / Status_flg / Save_area
    if ((G.System_flg & SYS_NEW_GAME) != 0)
    {
        if ((G.System_flg & SYS_TIMER) == 0)
        {
            if ((G.Status_flg & STAT_PLAYER) != 0)
            {
                if ((G.Status_flg & STAT_SCENARIO_B) != 0)
                {
                    Opening_scene_no = 3;
                }
                else
                {
                    Opening_scene_no = 1;
                }
            }
            else if ((G.Status_flg & STAT_SCENARIO_B) == 0)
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
    else if ((G.System_flg & SYS_TIMER) != 0)
    {
        Opening_draw_mode = 3;
        Opening_scene_no = 4;
    }
    else
    {
        u.idx = G.SaveData.Save_area - 0xF;
        switch (u.idx)
        {
        case 0:
            if ((G.Status_flg & STAT_PLAYER) != 0)
            {
                Opening_scene_no = 1;
            }
            else
            {
                Opening_scene_no = 0;
            }
            break;
        case 1:
            if ((G.Status_flg & STAT_PLAYER) != 0)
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
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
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
            cd_ret = Cd_read(Opening_cd_no[u.idx], Opening_tim_load_buf, 1, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        G.Ctpage = ctpage.t[u.idx];
        Mapping_tim(Opening_tim_load_buf);
        Task_sleep(1);
        u.idx++;
    } while (u.idx < 4);

    switch (Opening_scene_no)
    {
    case 0:
    case 1:
        pFree_bak = G.pFree_work;
        G.pFree_work = (UCHAR*)OPENING_TEX_BUF;
        *(USHORT*)&u.bgm = 0xFF2B;    // Main = 43, Sub = 0xFF (one sh)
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
            cd_ret = Cd_read(Opening_cd_no[5], OPENING_TEX_BUF, 1, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        do
        {
            cd_ret = Cd_read(Opening_cd_no[6], Opening_scene_tim_buf, 1, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        break;
    case 2:
        pFree_bak = G.pFree_work;
        G.pFree_work = (UCHAR*)OPENING_TEX_BUF;
        *(USHORT*)&u.bgm = 0xFF2C;    // Main = 44, Sub = 0xFF (one sh)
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
            cd_ret = Cd_read(Opening_cd_no[8], OPENING_TEX_BUF, 1, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        do
        {
            cd_ret = Cd_read(Opening_cd_no[9], Opening_scene_tim_buf, 1, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        break;
    case 3:
        do
        {
            cd_ret = Cd_read(Opening_cd_no[4], Opening_tim_load_buf, 1, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        G.Cclut--;
        G.Ctpage = ctpage.t[4];
        Mapping_tim(Opening_tim_load_buf);
        Task_sleep(1);
        pFree_bak = G.pFree_work;
        G.pFree_work = (UCHAR*)OPENING_TEX_BUF;
        *(USHORT*)&u.bgm = 0xFF2C;    // Main = 44, Sub = 0xFF (one sh)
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
            cd_ret = Cd_read(Opening_cd_no[7], OPENING_TEX_BUF, 1, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        do
        {
            cd_ret = Cd_read(Opening_cd_no[9], Opening_scene_tim_buf, 1, (UCHAR*)"OP_TIM_LD");
        } while (cd_ret == 0xFFFFFFFF);
        break;
    }
}

VOID Opening_exit(VOID)
{
    BGMCTR bgm;  // BGM request passed to Snd_bgm_ctr through pBgm

wait_fade:
    if (Fade_status(Opening_fade_no) == 0)
    {
        Task_sleep(1);
        goto wait_fade;
    }
    if ((G.Status_flg & STAT_XA_VOICE) != 0)
    {
        Xa_error();
    }
    *(USHORT*)&bgm = 0xFFFF;    // Main = Sub = 0xFF (one sh)
    pBgm = &bgm;
    Snd_bgm_main();
    Snd_sys_Allvoff();
    G.Status_flg &= ~STAT_CINESCO;
    Bg_set_mode(2, 0);
    Fade_off(0);
    Fade_off(3);
    ((OP_FADE*)Main.Fade)[3].Kido = -1;
    ((OP_FADE*)Main.Fade)[3].Add = 0;
    Cd.Vol = 0x78;
    Task_signal(0);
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
        Fade_set(Opening_fade_no | 0x200, -0x100, 7, 1);
        Opening_draw_mode = 0;
        Opening_bg_flg |= OPENING_BG_FADE_IN;
        Bg_set_mode(0, 0);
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
            Bg_set_mode(2, 0);
        }
    }
    else
    {
        Fade_set(Opening_fade_no | 0x200, 0x100, 7, 1);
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
        Opening_fade_set(3, 0, 0xFFFFFF, NULL);
        Snd_bgm_ctr(0x1000000);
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
        Memcpy(OPENING_BG_BUF, Opening_scene_tim_buf, 0x25800);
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
        if ((Opening_timer != 100) || (Fade_rtn != 0))
        {
            goto next_timer;
        }
        G.Status_flg &= ~STAT_CINESCO;
        Init_movie_work(3);
        Opening_seq_no = 7;
        Opening_timer = 0;
        break;
    case 7:
        if ((G.System_flg & SYS_STR_MOVIE) != 0)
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
        Init_movie_work(0xF);
        Opening_seq_no = 9;
        Opening_timer = 0;
        break;
    case 9:
        if ((G.System_flg & SYS_STR_MOVIE) != 0)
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
        Opening_fade_set(3, 0, 0xFFFFFF, NULL);
        Snd_bgm_ctr(0x1000000);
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
        Memcpy(OPENING_BG_BUF, Opening_scene_tim_buf, 0x25800);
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
        if ((Opening_timer != 100) || (Fade_rtn != 0))
        {
            goto next_timer;
        }
        G.Status_flg &= ~STAT_CINESCO;
        Init_movie_work(3);
        Opening_seq_no = 8;
        Opening_timer = 0;
        break;
    case 8:
        if ((G.System_flg & SYS_STR_MOVIE) != 0)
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
        Init_movie_work(0x10);
        Opening_seq_no = 10;
        Opening_timer = 0;
        break;
    case 10:
        if ((G.System_flg & SYS_STR_MOVIE) != 0)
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
        Opening_fade_set(3, 0, 0xFFFFFF, NULL);
        Snd_bgm_ctr(0x1000000);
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
            Memcpy(OPENING_BG_BUF, Opening_scene_tim_buf, 0x25800);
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
        if ((Opening_timer != 100) || (Fade_rtn != 0))
        {
            goto next_timer;
        }
        G.Status_flg &= ~STAT_CINESCO;
        Init_movie_work(3);
        Opening_seq_no = 0xB;
        Opening_timer = 0;
        break;
    case 0xB:
        if ((G.System_flg & SYS_STR_MOVIE) != 0)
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
        Init_movie_work(0x10);
        Opening_seq_no = 0xD;
        Opening_timer = 0;
        break;
    case 0xD:
        if ((G.System_flg & SYS_STR_MOVIE) != 0)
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
    UCHAR flg;          // sprite flag byte, bit 0 = visible
    INT u2;             // right texture U (u + uw)
    POLY_FT4* p;        // next free textured quad in the current primitive buffer
    INT count;          // sprites left to draw
    OP_WORK* pSpr;      // sprite slot being drawn
    SHORT y2;           // bottom screen Y (y + h)
    USHORT y;           // top screen Y
    OP_MOJI_TBL* pTbl;  // source rectangle and size of the current sprite image
    SHORT tpage_add;    // semi-transparency and colour-depth bits added to the sprite tpage
    USHORT x;           // left screen X
    INT v2;             // bottom texture V (v + vh)
    ULONG code_rgb;     // packed POLY_FT4 code byte and RGB modulation
    SHORT x2;           // right screen X (x + w)

    // scroll and blink phase counters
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
        if ((pSpr->type & 0x10) != 0)
        {
            pSpr->flg = 0;
        }
        flg = pSpr->flg;
        if ((flg & 1) != 0)
        {
            // a type with high nibble above 2 sets none of pTbl, x, y, tpage_add or
            // code_rgb, so the draw block uses the values left over (or never set). a
            // type with bit 4 set (every odd high nibble, so every type 1 picture) has
            // flg cleared above: only even nibbles 4..14 get that far, and the picture
            // case is never reached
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
                x = (0x140 - (INT)pTbl->w) / 2;
                y = (0xF0 - (INT)pTbl->h) / 2;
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
    UINT i;    // bit index into Opening_vis_mask
    OP_WORK* pSpr;  // current sprite slot, starts at Opening_sprite_cur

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
        if ((pSpr->type & 0x10) != 0)
        {
            pSpr->flg = 0;
        }
        i++;
        pSpr++;
    } while (i < (UINT)(INT)Opening_sprite_num);
}

VOID Opening_fade_set(INT Fade_no, USHORT Ctrl, ULONG Col, ULONG* pPos)
{
    OP_FADE* pF;        // fade entry selected by Fade_no
    ULONG wh_pack;      // packed width/height written to the second fade tile
    ULONG rgb_code;     // packed code byte and RGB colour for both fade tiles

    pF = (OP_FADE*)((UCHAR*)Main.Fade + Fade_no * sizeof(OP_FADE));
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
        wh_pack = 0x00F00140;
        *(ULONG*)&pF->T[0].x0 = 0;
        *(ULONG*)&pF->T[0].w = 0x00F00140;
        *(ULONG*)&pF->T[1].x0 = 0;
    }
    *(ULONG*)&pF->T[1].w = wh_pack;
}
