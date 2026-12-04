/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE6.C
 */
#define _STAGE6_C_

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "CONFIG.H"
#include "ROOM.H"
#include <ASM.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "STAGE6.H"
#include "CD.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "SND.H"
#include "SUB.H"
#include "DOOR.H"
#include "ESP_R.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"

#include "DEF\MSG_STG6.H"

#include "DEF\SPR_STG6.H"

// TIM files Stage6_init loads, into texture pages 12, 13 and 14; no sprite uses page 13
USHORT Stage6_tim_tbl[3] = { OPEN05_TIM, OPEN06_TIM, OPEN07_TIM };

#include "DEF\STG6_BS.H"

#include "DEF\STG6_XA.H"

#ifndef DISC2
// disc 1 only: initialised bytes no code reads
UCHAR Stage6_unused_data[4] = { 0x06, 0x4F, 0x6C, 0x64 };
#endif

// uninitialised work data. These are COMMON symbols, which the link places by name, not by
// declaration order: ascending (sum of the name's character codes + its length) mod 512. The
// names are chosen to keep the retail addresses, so check the map after renaming one. Listed in
// address order.
UCHAR Stage6_unused_byte_a;       // never accessed
UCHAR Stage6_room_cut_keep;       // cut number saved by Stage6_init, restored by Stage6_exit
UCHAR Stage6_end_after_fade;      // nonzero: the next finished fade-out calls Stage6_exit
ULONG Stage6_flash_sel;           // objects Stage6_set_disp changes, bit n = object n
ULONG Stage6_type_delay_idx;      // Stage6_msg_delay_tbl index: characters typed on this page
SHORT Stage6_fade_speed;          // added to Stage6_bg_fade_kido every frame
USHORT Stage6_unused_set_ff3d;     // set to 0xFF3D by Stage6_init, never read
ULONG Stage6_msg_chr_no;          // index of the character being typed in the current line
UCHAR Stage6_print_buff[32];      // the part of the current line typed so far
ULONG Stage6_msg_row_no;          // line being typed, 0-9 within the page; 10 once the page is typed
ULONG Stage6_type_timer;          // frame timer: character delay, line pause, page-end wait
UCHAR Stage6_end_fade_no;         // fade slot Stage6_exit tests with Fade_status (always 0)
USHORT Stage6_flash_phase;         // 0: timed sequence, 1: random flicker
UCHAR Stage6_rnd_ofs_old;         // previous random CLUT offset
LONG Stage6_unused_frame_cnt;    // counts frames, held at -2; only its own limit test reads it
UCHAR Stage6_unused_work[34];     // never accessed
SHORT Stage6_bg_fade_kido;        // level written to fade slot 0 every frame
ULONG Stage6_type_status;         // message state machine step, 0-5
UCHAR Stage6_unused_set_1;        // set to 1 by Stage6_init, never read
SHORT Stage6_obj_num;             // number of objects (20)
UCHAR Stage6_unused_one_b;        // set to 1 by Stage6_init, never read
USHORT Stage6_flash_frame_timer;   // frame count within the flash phase
UCHAR Stage6_clut_rnd_ofs;        // current random CLUT offset
USHORT Stage6_unused_cleared_u16;  // cleared by Stage6_init, never read
UCHAR Stage6_msg_first_no;        // Stage6_msg_ptr_tbl entry of the first line of the page (0 or 10)
LIGHT_CUT_DATA* Stage6_backup_room_light;   // room's pLight saved by Stage6_init
UCHAR Stage6_unused_clear_byte;   // cleared by Stage6_init, never read
STAGE6_OBJ* Stage6_pObj_tbl;            // first object record (Stage6_obj_tbl)
ULONG Stage6_unused_ulong_work;   // never accessed
ULONG Stage6_draw_line_idx;       // loop counter that redraws the finished lines
POLY_FT4 Stage6_poly_buf[2][32];     // object primitives, one block per display buffer

static VOID Stage6_main(VOID)
{
    Stage6_init();
    Stage6_update();
}

static VOID Stage6_init(VOID)
{
    /* Reserves 0x10..0x37 of this frame; these bytes are never read or written, only
       reserved to keep the frame's size fixed. */
    volatile UCHAR frame_reserve[40];
    USHORT i;                // TIM file index, then frame countdown
    SHORT stageNo_keep;      // stage number saved around the stage 7 XA playback
    UCHAR cbuf_keep;         // draw buffer index saved while both buffers are faded
    UCHAR* pCclut;           // alias for G.Cclut, which is lowered by 3 before the XA playback and not raised again here

    Task_suspend(0);
    G.Stop_flg |= 0x2000000;
    Bg_set_mode(2, 0);
    SetGeomScreen(200);
    SetGeomOffset(0, 0);
    Stage6_unused_one_b = 1;
    Stage6_rnd_ofs_old = 1;
    Stage6_unused_set_1 = 1;
    Main.Vloop = 0;
    Stage6_obj_num = 20;
    Stage6_backup_room_light = (G.pRoom)->pLight;
    Stage6_unused_cleared_u16 = 0;
    Stage6_clut_rnd_ofs = 0;
    Stage6_flash_phase = 0;
    Stage6_end_fade_no = 0;
    Stage6_flash_frame_timer = 0;
    Stage6_flash_sel = 0;
    Stage6_unused_clear_byte = 0;
    Stage6_unused_frame_cnt = 0;
    Stage6_end_after_fade = 0;
    Stage6_msg_first_no = 0;
    Stage6_type_status = 0;
    Stage6_msg_row_no = 0;
    Stage6_msg_chr_no = 0;
    Stage6_type_timer = 0;
    Stage6_type_delay_idx = 0;
    Stage6_bg_fade_kido = 0;
    Stage6_fade_speed = 0;
    Stage6_unused_set_ff3d = 0xFF3D;
    Stage6_room_cut_keep = (UCHAR)G.SaveData.Cut_no;
    for (i = 0; i < 3; i++)
    {
        while (Cd_read(Stage6_tim_tbl[i], (ULONG*)TIMFile, 1, (UCHAR*)"OP_TIM_LD") == -1)
        {
            ;
        }
        G.Ctpage = i + 12;
        Mapping_tim((ULONG*)TIMFile);
        Task_sleep(1);
    }
    // XA segment 2, with Stage_no 7 for the call: Xa_play then takes the file from Xa_no[8] and the sector entry from Xa_sector00
    pCclut = &G.Cclut;
    stageNo_keep = G.SaveData.Stage_no;
    G.SaveData.Stage_no = 7;
    *pCclut -= 3;
    Xa_play(0, 2);
    G.SaveData.Stage_no = stageNo_keep;
    cbuf_keep = G.Cbuf_id;
    Cd.Vol = 0x6C;
    Stage6_pObj_tbl = Stage6_obj_tbl;
    G.Cbuf_id = 0;
    Fade_adjust(0, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(1, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(2, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(3, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    G.Cbuf_id = 1;
    Fade_adjust(0, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(1, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(2, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(3, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    G.Cbuf_id = cbuf_keep;
    i = 90;
    while (i != 0)
    {
        i--;
        Task_sleep(1);
    }
    Fade_set(0x200, 0, 7, 0);
}

static VOID Stage6_exit(VOID)
{
    ULONG fadeSt;            // fade status read in the loop condition

    // the loop runs only while the fade is unfinished and Cd.Vol is 0, and its body makes Cd.Vol nonzero, so it
    // can wait at most one frame. Stage6_update calls this only after Fade_status(0) has returned nonzero
    while ((fadeSt = Fade_status((UINT)Stage6_end_fade_no), fadeSt == 0 && (Cd.Vol == 0)))
    {
        Cd.Vol = 0xFFFFFFFE;
        Task_sleep(1);
    }
    if ((G.Status_flg & STAT_XA_VOICE) != 0)
    {
        Xa_error();
    }
    (G.pRoom)->pLight = Stage6_backup_room_light;
    G.Next_cut_no = G.SaveData.Cut_no = Stage6_room_cut_keep;
    G.Stop_flg = 0;
    Game.Doordemo_flg = DOORDEMO_IDLE;
    Main.Vloop = 2;
    SetGeomOffset(0xA0, 0x78);
    SetGeomScreen((UINT)((G.pRoom)->pRcut[G.SaveData.Cut_no].ViewR >> 7));
    Main.Bg_chg_flg = 2;
    Bg_set_mode(0, 0);
    Snd_bgm_ctr(0x1000000);
    Snd_bgm_tbl_set(0x612FF37);
    Task_signal(0);
    G.Game_time_offset = VSync(-1);
    Task_exit();
}

static VOID Stage6_flash_ctrl(VOID)
{
    UCHAR rndVal;            // random number that picks the next CLUT offset

    switch (Stage6_flash_phase)
    {
    case 0:
        if (Stage6_flash_frame_timer == 6)
        {
            Stage6_flash_sel = 3;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x1AA)
        {
            Stage6_flash_sel = 3;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x1C3)
        {
            Stage6_flash_sel = 0xC;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x341)
        {
            Stage6_flash_sel = 0xC;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x357)
        {
            Stage6_flash_sel = 0x30;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x532)
        {
            Stage6_flash_sel = 0x30;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x567)
        {
            Stage6_flash_sel = 0xC0;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x741)
        {
            Stage6_flash_sel = 0xC0;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x757)
        {
            Stage6_flash_sel = 0x300;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x953)
        {
            Stage6_flash_sel = 0x300;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x97C)
        {
            Stage6_flash_sel = 0xC00;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x9DD)
        {
            Stage6_flash_sel = 0xC00;
            Stage6_set_disp(0, 0);
            Stage6_flash_frame_timer = 0;
            Stage6_flash_phase = 1;
        }
        break;
    case 1:
        do
        {
            rndVal = Rnd();
            Stage6_clut_rnd_ofs = Stage6_clut_ofs_tbl[rndVal & 7];
        } while (Stage6_clut_rnd_ofs == Stage6_rnd_ofs_old);
        Stage6_rnd_ofs_old = Stage6_clut_rnd_ofs;
        if (Stage6_flash_frame_timer == 1)
        {
            Snd_se_stad(0x20A0000, (VECTOR*)0x0);
            Stage6_flash_sel = 0xF000;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 2)
        {
            Stage6_flash_sel = 0xF000;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x14)
        {
            Stage6_flash_sel = 0xF0000;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x15)
        {
            Stage6_flash_sel = 0xF0000;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x23)
        {
            Stage6_flash_sel = 0xFF000;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x24)
        {
            Stage6_flash_sel = 0xFF000;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x2D)
        {
            Stage6_flash_sel = 0xF0000;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x2E)
        {
            Stage6_flash_sel = 0xF0000;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x32)
        {
            Stage6_flash_sel = 0xF000;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x33)
        {
            Stage6_flash_sel = 0xF000;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x37)
        {
            Stage6_flash_sel = 0xF0000;
            Stage6_set_disp(1, 0);
        }
        if (Stage6_flash_frame_timer == 0x39)
        {
            Stage6_flash_sel = 0xF0000;
            Stage6_set_disp(0, 0);
        }
        if (Stage6_flash_frame_timer == 0x3C)
        {
            Stage6_flash_sel = 0xFF000;
            Stage6_set_disp(1, 0);
        }
        break;
    }
    Stage6_flash_frame_timer++;
}

static VOID Stage6_update(VOID)
{
    ULONG fadeSt;            // fade status; also holds the typing sound effect id

Stage6_page_start:
    while (1)
    {
        if (((G.Padd1_trg & PAD_START) != 0) && (Stage6_flash_phase == 0))
        {
            Stage6_fade_speed = 0x400;
            Stage6_end_after_fade = 1;
        }
        Stage6_bg_fade_kido += Stage6_fade_speed;
        Fade_adjust(0, (INT)Stage6_bg_fade_kido, 0, (RECT*)0x0);
        fadeSt = Fade_status(0);
        if (fadeSt != 0)
        {
            Stage6_fade_speed = 0;
            Stage6_bg_fade_kido = -1;
            goto Stage6_page_end;
        }
        // 0: start a line, 1: type it, 2: pause after it, 3: start the page-end wait, 4: wait,
        // 5: wait for the fade-out
        switch (Stage6_type_status)
        {
        case 0:
            Stage6_msg_chr_no = 0;
            Stage6_type_status = 1;
        case 1:
            if (Stage6_msg_ptr_tbl[Stage6_msg_row_no + Stage6_msg_first_no] [Stage6_msg_chr_no] == 0xFE)
            {
                Stage6_msg_row_no++;
                if (Stage6_msg_row_no >= 10)
                {
                    Stage6_type_status = 3;
                }
                else
                {
                    Snd_se_stad(0x2230000, (VECTOR*)0x0);
                    Stage6_type_status = 2;
                }
            }
            else
            {
                Memcpy(Stage6_print_buff, Stage6_msg_ptr_tbl [Stage6_msg_row_no + Stage6_msg_first_no], Stage6_msg_chr_no + 1);
                Stage6_print_buff[1 + Stage6_msg_chr_no] = 0xFE;
                Mess_print(0x3C, Stage6_msg_row_no * 0xE + 0x20, Stage6_print_buff, 0x4034);
                if (Stage6_type_timer == 0)
                {
                    fadeSt = 0x2240000;
                    if (Stage6_print_buff[Stage6_msg_chr_no] != 0)
                    {
                        fadeSt = 0x2220000;
                    }
                    Snd_se_stad(fadeSt, (VECTOR*)0x0);
                    // always true here
                    if (Stage6_type_timer == 0)
                    {
                        Stage6_print_buff[Stage6_msg_chr_no] = 0xFE;
                    }
                }
                Mess_print(0x3C, Stage6_msg_row_no * 0xE + 0x20, Stage6_print_buff, 0x4002);
                Stage6_type_timer++;
                if ((UCHAR)Stage6_msg_delay_tbl[Stage6_type_delay_idx] < Stage6_type_timer)
                {
                    Stage6_msg_chr_no++;
                    Stage6_type_delay_idx++;
                    Stage6_type_timer = 0;
                }
            }
            break;
        case 2:
            Stage6_type_timer++;
            if (0x14 < Stage6_type_timer)
            {
                Stage6_type_timer = 0;
                Stage6_type_status = 0;
            }
            break;
        case 3:
            Stage6_type_timer = 0x3C;
            Stage6_type_status = 4;
        case 4:
            Stage6_type_timer--;
            if (Stage6_type_timer == 0)
            {
                if (Stage6_fade_speed == 0)
                {
                    if (Stage6_end_after_fade == 0)
                    {
                        Stage6_fade_speed = 0x400;
                    }
                    else
                    {
                        Stage6_fade_speed = 0x80;
                    }
                }
                Stage6_type_status = 5;
            }
            break;
        case 5:
            fadeSt = Fade_status(0);
            if (fadeSt != 0)
            {
                goto Stage6_page_end;
            }
        }
        Stage6_draw_line_idx = 0;
        if (Stage6_msg_row_no != 0)
        {
            do
            {
                // always true: no table entry is NULL
                if (Stage6_msg_ptr_tbl [Stage6_draw_line_idx + Stage6_msg_first_no] != (UCHAR*)0x0)
                {
                    Mess_print(0x3C, Stage6_draw_line_idx * 0xE + 0x20, Stage6_msg_ptr_tbl [Stage6_draw_line_idx + Stage6_msg_first_no], 0x4002);
                }
                Stage6_draw_line_idx++;
            } while (Stage6_draw_line_idx < Stage6_msg_row_no);
        }
        Stage6_flash_ctrl();
        Stage6_draw();
        Stage6_unused_frame_cnt++;
        if (Stage6_unused_frame_cnt == -1)
        {
            Stage6_unused_frame_cnt = -2;
        }
        Task_sleep(1);
    }
Stage6_page_end:
    if (Stage6_end_after_fade != 0)
    {
        Stage6_exit();
        return;
    }
    Fade_set(0x200, 0, 7, 0);
    Stage6_end_after_fade = 1;
    Stage6_type_status = 0;
    Stage6_msg_row_no = 0;
    Stage6_msg_chr_no = 0;
    Stage6_type_timer = 0;
    Stage6_type_delay_idx = 0;
    Stage6_bg_fade_kido = 0;
    Stage6_fade_speed = 0;
    Stage6_msg_first_no = 10;
    goto Stage6_page_start;
}

static VOID Stage6_draw(VOID)
{
    INT objRem;              // objects left to process
    PAGE_SPR* pSpr;        // sprite entry of the current object
    STAGE6_OBJ* pObj;        // current object record
    POLY_FT4* pPoly;         // next free primitive in this frame's Stage6_poly_buf block
    POLY_FT4* pPoly2;        // second alias of pPoly used for the lower vertices and AddPrim
    USHORT x0;               // object screen x (left edge)
    USHORT y0;               // object screen y (top edge)
    USHORT x1;               // right edge: x0 + sprite width
    USHORT y2;               // bottom edge: y0 + sprite height
    UCHAR u1;                // right texture coordinate: u0 + width
    UCHAR v2;                // bottom texture coordinate: v0 + height

    pObj = Stage6_pObj_tbl;
    pPoly = Stage6_poly_buf[G.Cbuf_id];
    objRem = (INT)Stage6_obj_num;
    do
    {
        objRem--;
        if ((pObj->disp & 1) != 0)
        {
            x0 = pObj->x;
            y0 = pObj->y;
            pSpr = &Stage6_spr_tbl[pObj->spr_no];
            x1 = x0 + pSpr->w;
            y2 = y0 + pSpr->h;
            u1 = pSpr->u + pSpr->tw;
            v2 = pSpr->v + pSpr->th;
            SetPolyFT4(pPoly);
            *(ULONG*)&pPoly->r0 = 0x2C808080;
            pPoly->x0 = x0;
            pPoly->y0 = y0;
            pPoly->u0 = pSpr->u;
            pPoly->v0 = pSpr->v;
            pPoly->x1 = x1;
            pPoly->y1 = y0;
            pPoly->u1 = u1;
            pPoly->v1 = pSpr->v;
            pPoly2 = pPoly;
            if ((pObj->type & 0x10) != 0)
            {
                pPoly->clut = GetClut((pSpr->clut_x + Stage6_clut_rnd_ofs) * 0x10, pSpr->clut_y);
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

static VOID Stage6_set_disp(UCHAR disp, CHAR clr_other)
{
    STAGE6_OBJ* pObj;        // current object record
    UINT idx;                // object index, also the bit tested in Stage6_flash_sel

    pObj = Stage6_pObj_tbl;
    idx = 0;
    do
    {
        if ((Stage6_flash_sel >> idx & 1) != 0)
        {
            pObj->disp = disp;
        }
        else if (clr_other != 0)
        {
            pObj->disp = 0;
        }
        if (pObj->type != 0x10)
        {
            pObj->disp = 0;
        }
        idx++;
        pObj++;
    } while (idx < (UINT)(INT)Stage6_obj_num);
}

/*
    overlay entry: points the BS size, checksum and XA tables at stage 6's data,
    stores Stage6_main in pStage6_sce, then ends the task.
*/
VOID Stage6(VOID)
{
    G.pBs_size = (USHORT*)Bs_size6;
    G.pBs_check_sum = (UCHAR*)Bs_check_sum6;
    G.pXa_sector = Xa_sector06[0];
    pStage6_sce = (CODE_PTR)Stage6_main;
    Task_exit();
}
