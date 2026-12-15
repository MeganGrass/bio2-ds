/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EX_BATTLE.C
 */

#define _EX_BATTLE_C_

#include "TYPES.H"
#include "VIDEO.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "EX_BATTLE.H"
#include "CD.H"
#include "EM_SUB.H"
#include "GAME.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "PAD.H"
#include "ROOM.H"
#include "SND.H"
#include "SUB.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_DOORDEMO.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "MEM_MAP.H"
#include "INPUT\PAD_DEF.H"
#include "MSG\MSG_PRINT.H"
#include "ROOM\ROOM.H"
#include "STAGE\STAGE.H"

/*
    Extreme Battle opening briefing, linked into the stage 6 overlay (see Ex_Battle_main).
    Frame numbers count from Ex_Battle_update's first frame at 60 per second (50 in PAL);
    with no button pressed:

        0 - 1287        page 1 types
        1348 - 1378     page 1 fades out
        1379 - 2486     page 2 types
        2526 - 2801     static
        2547 - 2801     fade-out
        2802            Ex_Battle_exit
 */

#include "MSG\MSG_EX_BATTLE.H"

#include "SCE\SCE_FADE.H"
#include "SCE\SCE_SND.H"
#include "SPRITE\SPR_EX_BATTLE.H"

#include "FILE\FILE_EX.H"

// work data; the linker places uninitialised globals by name, so renaming one can move it and break the match
UCHAR Ex_b_spare_char;                  // never accessed
UCHAR Ex_b_cut_before;                  // cut number saved by Ex_Battle_init, restored by Ex_Battle_exit
UCHAR Ex_b_exit_after_fade;             // nonzero: the next finished fade-out calls Ex_Battle_exit; set by START and for page 2
ULONG Ex_b_obj_target;                  // objects Ex_Battle_set_disp changes, bit n = object n
ULONG Ex_b_page_typed;                  // Stage6_msg_delay_tbl index: characters typed on this page
SHORT Ex_b_fadeout_inc_val;             // fade-out step added to Ex_b_bg_fade_kido every frame; 0: no fade
USHORT Ex_b_unused_set_ff3d_work;       // set to 0xFF3D by Ex_Battle_init, never read
ULONG Ex_b_line_char_count;             // index of the character being typed in the current line
UCHAR Ex_b_print_line[32];              // the part of the current line typed so far
ULONG Ex_b_msg_row_no;                  // line being typed, 0-9 within the page; 10 once the page is typed
ULONG Ex_b_type_timer;                  // frame timer: character delay, line pause, page-end wait
UCHAR Ex_b_end_fade_no;                 // fade slot tested by Ex_Battle_exit, always 0
USHORT Ex_b_scene_phase;                // 0: subtitles, 1: TV static
UCHAR Ex_b_rnd_ofs_old;                 // previous random CLUT offset
LONG Ex_b_unused_frame_cnt;             // frame counter held at -2; read only by its own limit test
UCHAR Ex_b_unused_work[34];             // never accessed
SHORT Ex_b_bg_fade_kido;                // darkness of fade slot 0, 0 none; wrapping negative ends a fade-out
ULONG Ex_b_type_status;                 // message state machine step, 0-5
UCHAR Ex_b_unused_set_1;                // set to 1 by Ex_Battle_init, never read
SHORT Ex_b_obj_num;                     // number of objects (20)
UCHAR Ex_b_unused_one_b;                // set to 1 by Ex_Battle_init, never read
USHORT Ex_b_scene_frame_timer;          // frame counter of the current phase
UCHAR Ex_b_clut_rnd_ofs;                // CLUT offset of the static this frame, in units of 16 colours
USHORT Ex_b_unused_cleared_u16;         // cleared by Ex_Battle_init, never read
UCHAR Ex_b_msg_first_no;                // Stage6_msg_ptr_tbl entry of the first line of the page (0 or 10)
LIGHT_CUT_DATA* Ex_b_backup_room_light; // room's pLight saved by Ex_Battle_init
UCHAR Ex_b_unused_clear_byte;           // cleared by Ex_Battle_init, never read
EX_BATTLE_OBJ* Ex_b_pObj_tbl;           // first object record (Ex_Battle_obj_tbl)
ULONG Ex_b_unused_ulong_work;           // never accessed
ULONG Ex_b_draw_line_idx;               // loop counter that redraws the finished lines
POLY_FT4 Ex_b_poly_buf[2][32];          // object primitives, one block per display buffer (20 of 32 used)

VOID Ex_Battle_main(VOID)
{
    Ex_Battle_init();
    Ex_Battle_update();
}

static VOID Ex_Battle_init(VOID)
{
    // unused; reserves stack frame space
    volatile UCHAR frame_reserve[40];
    USHORT i;               // TIM file index, then frame countdown
    SHORT stageNo_keep;     // stage number saved around Xa_play
    UCHAR cbuf_keep;        // draw buffer index saved while both buffers are faded
    UCHAR* pCclut;          // G.Cclut, the CLUT row Mapping_tim uses next

    Task_suspend(TASK_MAIN);    // freeze Game_loop until Ex_Battle_exit
    G.Stop_flg |= STOP_SCE;
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    // briefing geometry; Ex_Battle_exit restores the room's
    SetGeomScreen(PROJ_EX);
    SetGeomOffset(0, 0);
    Ex_b_unused_one_b = 1;
    Ex_b_rnd_ofs_old = 1;       // not in Ex_Battle_clut_ofs_tbl, so the first pick is always accepted
    Ex_b_unused_set_1 = 1;
    Main.Vloop = 0;             // one pass per VSync instead of the game's one per two
    Ex_b_obj_num = 20;
    Ex_b_backup_room_light = (G.pRoom)->pLight;  // restored by Ex_Battle_exit
    Ex_b_unused_cleared_u16 = 0;
    Ex_b_clut_rnd_ofs = 0;
    Ex_b_scene_phase = 0;
    Ex_b_end_fade_no = 0;
    Ex_b_scene_frame_timer = 0;
    Ex_b_obj_target = 0;
    Ex_b_unused_clear_byte = 0;
    Ex_b_unused_frame_cnt = 0;
    Ex_b_exit_after_fade = 0;
    Ex_b_msg_first_no = 0;
    Ex_b_type_status = 0;
    Ex_b_msg_row_no = 0;
    Ex_b_line_char_count = 0;
    Ex_b_type_timer = 0;
    Ex_b_page_typed = 0;
    Ex_b_bg_fade_kido = 0;
    Ex_b_fadeout_inc_val = 0;
    Ex_b_unused_set_ff3d_work = 0xFF3D;
    Ex_b_cut_before = (UCHAR)G.SaveData.Cut_no;
    // each TIM takes one CLUT row; Ex_Battle_spr_tbl expects the first at row 0x1F1 (G.Cclut 17)
    for (i = 0; i < 3; i++)
    {
        while (Cd_read(Ex_open_tbl[i], EX_BATTLE_TIM_BUF, CD_READ_TASK, (UCHAR*)"OP_TIM_LD") == -1)
        {
            ;
        }
        G.Ctpage = i + 12;
        Mapping_tim(EX_BATTLE_TIM_BUF);
        Task_sleep(1);
    }
    // voice: STAGE_8 makes Xa_play use Xa_sector08, whose entry 2 is the briefing
    pCclut = &G.Cclut;
    stageNo_keep = G.SaveData.Stage_no;
    G.SaveData.Stage_no = STAGE_8;
    *pCclut -= 3;               // give back the three CLUT rows taken above
    Xa_play(XA_MODE_STAGE, 2);
    G.SaveData.Stage_no = stageNo_keep;
    cbuf_keep = G.Cbuf_id;
    Cd.Vol = 0x6C;              // volume Change_volume ramps to and from
    Ex_b_pObj_tbl = Ex_Battle_obj_tbl;
    // fade slots 0-3 off (negative level), tiles white, in both display buffers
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
    G.Cbuf_id = cbuf_keep;
    i = 90;                     // black delay before the first character
    while (i != 0)
    {
        i--;
        Task_sleep(1);
    }
    FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 0);     // Ex_Battle_update drives the level of slot 0
}

static VOID Ex_Battle_exit(VOID)
{
    ULONG fadeSt;

    // never loops: the fade has finished and Cd.Vol is not 0
    while ((fadeSt = Fade_status((UINT)Ex_b_end_fade_no), fadeSt == 0 && (Cd.Vol == 0)))
    {
        Cd.Vol = 0xFFFFFFFE;
        Task_sleep(1);
    }
    if (StatFlag(STAT_VOICE_OVER))
    {
        Xa_error();
    }
    (G.pRoom)->pLight = Ex_b_backup_room_light;
    G.Next_cut_no = G.SaveData.Cut_no = Ex_b_cut_before;
    G.Stop_flg = 0;
    Game.Doordemo_flg = DOORDEMO_IDLE;
    Main.Vloop = 2;             // back to the game's frame rate
    SetGeomOffset(ASPECT_X, ASPECT_Y);
    SetGeomScreen((UINT)(FOCAL_PIXELS((G.pRoom)->pRcut[G.SaveData.Cut_no].ViewR)));
    Main.Bg_chg_flg = BG_CHG_REDRAW;
    BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    // start the room's music and set its BGM table entry (stage 6, ROOM_612, track 0x37, no sub BGM)
    SndBgmCtr(BGM_MAIN, BGM_START);
    SndBgmTblSet(STAGE_6, ROOM_612, 0x37, BGM_NONE);
    Task_signal(TASK_MAIN);                 // resume Game_loop
    G.Game_time_offset = VSync(-1);         // briefing time is not play time
    Task_exit();
}

static VOID Ex_Battle_scene_ctrl(VOID)
{
    UCHAR rndVal;   // random number that picks the next CLUT offset

    switch (Ex_b_scene_phase)
    {
    case 0:
        // subtitle 0: frames 6-425
        if (Ex_b_scene_frame_timer == 6)
        {
            Ex_b_obj_target = 3;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x1AA)
        {
            Ex_b_obj_target = 3;
            Ex_Battle_set_disp(0, 0);
        }
        // subtitle 1: frames 451-832
        if (Ex_b_scene_frame_timer == 0x1C3)
        {
            Ex_b_obj_target = 0xC;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x341)
        {
            Ex_b_obj_target = 0xC;
            Ex_Battle_set_disp(0, 0);
        }
        // subtitle 2: frames 855-1329
        if (Ex_b_scene_frame_timer == 0x357)
        {
            Ex_b_obj_target = 0x30;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x532)
        {
            Ex_b_obj_target = 0x30;
            Ex_Battle_set_disp(0, 0);
        }
        // subtitle 3: frames 1383-1856
        if (Ex_b_scene_frame_timer == 0x567)
        {
            Ex_b_obj_target = 0xC0;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x741)
        {
            Ex_b_obj_target = 0xC0;
            Ex_Battle_set_disp(0, 0);
        }
        // subtitle 4: frames 1879-2386
        if (Ex_b_scene_frame_timer == 0x757)
        {
            Ex_b_obj_target = 0x300;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x953)
        {
            Ex_b_obj_target = 0x300;
            Ex_Battle_set_disp(0, 0);
        }
        // subtitle 5: frames 2428-2524
        if (Ex_b_scene_frame_timer == 0x97C)
        {
            Ex_b_obj_target = 0xC00;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x9DD)
        {
            Ex_b_obj_target = 0xC00;
            Ex_Battle_set_disp(0, 0);
            Ex_b_scene_frame_timer = 0;
            Ex_b_scene_phase = 1;
        }
        break;
    case 1:
        // TV static: objects 12-15 are the upper row of tiles, 16-19 the lower row; the CLUT offset changes every frame
        do
        {
            rndVal = Rnd();
            Ex_b_clut_rnd_ofs = Ex_Battle_clut_ofs_tbl[rndVal & 7];
        } while (Ex_b_clut_rnd_ofs == Ex_b_rnd_ofs_old);
        Ex_b_rnd_ofs_old = Ex_b_clut_rnd_ofs;
        // bursts: frame 1 upper row with a sound, 20 lower, 35 both, 45 lower, 50 upper, 55-56 lower; from 60 both stay
        if (Ex_b_scene_frame_timer == 1)
        {
            SoundEffect(SE_BANK_ROOM, 0x0A, SE_2D, NULL);
            Ex_b_obj_target = 0xF000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 2)
        {
            Ex_b_obj_target = 0xF000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_b_scene_frame_timer == 0x14)
        {
            Ex_b_obj_target = 0xF0000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x15)
        {
            Ex_b_obj_target = 0xF0000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_b_scene_frame_timer == 0x23)
        {
            Ex_b_obj_target = 0xFF000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x24)
        {
            Ex_b_obj_target = 0xFF000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_b_scene_frame_timer == 0x2D)
        {
            Ex_b_obj_target = 0xF0000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x2E)
        {
            Ex_b_obj_target = 0xF0000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_b_scene_frame_timer == 0x32)
        {
            Ex_b_obj_target = 0xF000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x33)
        {
            Ex_b_obj_target = 0xF000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_b_scene_frame_timer == 0x37)
        {
            Ex_b_obj_target = 0xF0000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_b_scene_frame_timer == 0x39)
        {
            Ex_b_obj_target = 0xF0000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_b_scene_frame_timer == 0x3C)
        {
            Ex_b_obj_target = 0xFF000;
            Ex_Battle_set_disp(1, 0);
        }
        break;
    }
    Ex_b_scene_frame_timer++;
}

static VOID Ex_Battle_update(VOID)
{
    ULONG fadeSt;

Ex_Battle_page_start:
    while (1)
    {
        // START skips with a quick fade-out; ignored once the static has begun
        if (KeyTrgPad1(PAD_START) && (Ex_b_scene_phase == 0))
        {
            Ex_b_fadeout_inc_val = 1024;
            Ex_b_exit_after_fade = 1;
        }
        // the level is a SHORT: a fade-out ends when it wraps negative, after 32 steps of 1024 or 256 of 128
        Ex_b_bg_fade_kido += Ex_b_fadeout_inc_val;
        FadeAdjust(0, (INT)Ex_b_bg_fade_kido, 0, 0, 0, NULL);
        fadeSt = Fade_status(0);
        if (fadeSt != 0)
        {
            Ex_b_fadeout_inc_val = 0;
            Ex_b_bg_fade_kido = -1;     // not used again: page 2 resets it to 0
            goto Ex_Battle_page_end;
        }
        // 0: start a line, 1: type it, 2: pause after it, 3: start the page-end wait, 4: wait, 5: wait for the fade-out
        switch (Ex_b_type_status)
        {
        case 0:
            Ex_b_line_char_count = 0;
            Ex_b_type_status = 1;
        case 1:
            if (ExBattleMessage(Ex_b_msg_row_no + Ex_b_msg_first_no) [Ex_b_line_char_count] == 0xFE)
            {
                // end of line (0xFE): after the tenth the page is complete, else sound and pause
                Ex_b_msg_row_no++;
                if (Ex_b_msg_row_no >= 10)
                {
                    Ex_b_type_status = 3;
                }
                else
                {
                    SoundEffect(SE_BANK_ROOM, 0x23, SE_2D, NULL);
                    Ex_b_type_status = 2;
                }
            }
            else
            {
                // grey copy of the line up to the newest character, white copy on top; on the character's first frame
                // the white copy stops short of it, so it shows grey for one frame
                Memcpy(Ex_b_print_line, ExBattleMessage(Ex_b_msg_row_no + Ex_b_msg_first_no), Ex_b_line_char_count + 1);
                Ex_b_print_line[1 + Ex_b_line_char_count] = 0xFE;
                Mess_print(60, Ex_b_msg_row_no * 14 + 32, Ex_b_print_line, MOJI_PROPORTIONAL | MOJI_COL(PRINT_DARK_GREY) | MOJI_PRI_UNDER);
                if (Ex_b_type_timer == 0)
                {
                    if (Ex_b_print_line[Ex_b_line_char_count] != 0)
                    {
                        SoundEffect(SE_BANK_ROOM, 0x22, SE_2D, NULL);
                    }
                    else
                    {
                        SoundEffect(SE_BANK_ROOM, 0x24, SE_2D, NULL);
                    }
                    // always true here
                    if (Ex_b_type_timer == 0)
                    {
                        Ex_b_print_line[Ex_b_line_char_count] = 0xFE;
                    }
                }
                Mess_print(60, Ex_b_msg_row_no * 14 + 32, Ex_b_print_line, MOJI_PROPORTIONAL | MOJI_PRI_TEXT);
                Ex_b_type_timer++;
                // a character stays the newest for its delay entry + 1 frames
                if ((UCHAR)Stage6_msg_delay_tbl[Ex_b_page_typed] < Ex_b_type_timer)
                {
                    Ex_b_line_char_count++;
                    Ex_b_page_typed++;
                    Ex_b_type_timer = 0;
                }
            }
            break;
        case 2:
            Ex_b_type_timer++;
            if (0x14 < Ex_b_type_timer)
            {
                Ex_b_type_timer = 0;
                Ex_b_type_status = 0;
            }
            break;
        case 3:
            Ex_b_type_timer = 0x3C;
            Ex_b_type_status = 4;
        case 4:
            Ex_b_type_timer--;
            if (Ex_b_type_timer == 0)
            {
                if (Ex_b_fadeout_inc_val == 0)
                {
                    if (Ex_b_exit_after_fade == 0)
                    {
                        Ex_b_fadeout_inc_val = 1024;
                    }
                    else
                    {
                        Ex_b_fadeout_inc_val = 128;
                    }
                }
                Ex_b_type_status = 5;
            }
            break;
        case 5:
            // never true: the level was tested at the top of this pass
            fadeSt = Fade_status(0);
            if (fadeSt != 0)
            {
                goto Ex_Battle_page_end;
            }
        }
        // redraw the finished lines of the page in white
        Ex_b_draw_line_idx = 0;
        if (Ex_b_msg_row_no != 0)
        {
            do
            {
                // always true: no table entry is NULL
                if (ExBattleMessage(Ex_b_draw_line_idx + Ex_b_msg_first_no) != NULL)
                {
                    Mess_print(60, Ex_b_draw_line_idx * 14 + 32, ExBattleMessage(Ex_b_draw_line_idx + Ex_b_msg_first_no), MOJI_PROPORTIONAL | MOJI_PRI_TEXT);
                }
                Ex_b_draw_line_idx++;
            } while (Ex_b_draw_line_idx < Ex_b_msg_row_no);
        }
        Ex_Battle_scene_ctrl();
        Ex_Battle_draw();
        Ex_b_unused_frame_cnt++;
        if (Ex_b_unused_frame_cnt == -1)
        {
            Ex_b_unused_frame_cnt = -2;
        }
        Task_sleep(1);
    }
Ex_Battle_page_end:
    if (Ex_b_exit_after_fade != 0)
    {
        Ex_Battle_exit();
        return;
    }
    // page 2: full brightness again, typing delays restart at entry 0
    FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 0);
    Ex_b_exit_after_fade = 1;
    Ex_b_type_status = 0;
    Ex_b_msg_row_no = 0;
    Ex_b_line_char_count = 0;
    Ex_b_type_timer = 0;
    Ex_b_page_typed = 0;
    Ex_b_bg_fade_kido = 0;
    Ex_b_fadeout_inc_val = 0;
    Ex_b_msg_first_no = 10;
    goto Ex_Battle_page_start;
}

static VOID Ex_Battle_draw(VOID)
{
    INT objRem;             // objects left to process
    T_PSPR_TBL* pSpr;
    EX_BATTLE_OBJ* pObj;
    POLY_FT4* pPoly;        // next free primitive in this frame's Ex_b_poly_buf block
    POLY_FT4* pPoly2;       // second pointer to pPoly, used for the lower vertices and AddPrim
    USHORT x0;              // left edge
    USHORT y0;              // top edge
    USHORT x1;              // right edge: x0 + sprite width
    USHORT y2;              // bottom edge: y0 + sprite height
    UCHAR u1;               // right texture coordinate: u0 + width
    UCHAR v2;               // bottom texture coordinate: v0 + height

    pObj = Ex_b_pObj_tbl;
    pPoly = Ex_b_poly_buf[G.Cbuf_id];
    objRem = (INT)Ex_b_obj_num;
    do
    {
        objRem--;
        if ((pObj->disp & 1) != 0)
        {
            x0 = pObj->x;
            y0 = pObj->y;
            pSpr = &Ex_Battle_spr_tbl[pObj->spr_no];
            x1 = x0 + pSpr->w;
            y2 = y0 + pSpr->h;
            u1 = pSpr->u + pSpr->tw;
            v2 = pSpr->v + pSpr->th;
            SetPolyFT4(pPoly);
            *(ULONG*)&pPoly->r0 = 0x2C808080;   // opaque textured quad, neutral colour
            pPoly->x0 = x0;
            pPoly->y0 = y0;
            pPoly->u0 = pSpr->u;
            pPoly->v0 = pSpr->v;
            pPoly->x1 = x1;
            pPoly->y1 = y0;
            pPoly->u1 = u1;
            pPoly->v1 = pSpr->v;
            pPoly2 = pPoly;
            // static: 8-bit page, palette shifted by the random offset; subtitle: 4-bit page
            if ((pObj->type & 0x10) != 0)
            {
                pPoly->clut = GetClut((pSpr->clut_x + Ex_b_clut_rnd_ofs) * 16, pSpr->clut_y);
                pPoly->tpage = (pSpr->tpage & 0xF) | 0x80;
            }
            else
            {
                pPoly->clut = GetClut(pSpr->clut_x << 4, pSpr->clut_y);
                pPoly->tpage = pSpr->tpage & 0xF;
            }
            pPoly2->x2 = x0;
            pPoly2->y2 = y2;
            pPoly2->u2 = pSpr->u;
            pPoly2->v2 = v2;
            pPoly2->x3 = x1;
            pPoly2->y3 = y2;
            pPoly2->u3 = u1;
            pPoly2->v3 = v2;
            AddPrim(Moji.Moji_mode[G.Cbuf_id] + 3, pPoly2);
            pPoly++;
        }
        pObj++;
    } while (objRem != 0);
}

static VOID Ex_Battle_set_disp(UCHAR disp, CHAR clr_other)
{
    EX_BATTLE_OBJ* pObj;
    UINT idx;               // object index, also the bit tested in Ex_b_obj_target

    pObj = Ex_b_pObj_tbl;
    idx = 0;
    do
    {
        if ((Ex_b_obj_target >> idx & 1) != 0)
        {
            pObj->disp = disp;
        }
        else if (clr_other != 0)
        {
            pObj->disp = 0;
        }
#ifndef LOCALE_JA_JP
        // the subtitles are shown in the Japanese build only
        if (pObj->type != 0x10)
        {
            pObj->disp = 0;
        }
#endif
        idx++;
        pObj++;
    } while (idx < (UINT)(INT)Ex_b_obj_num);
}
