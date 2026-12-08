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

#include "DEF\TYPES.H"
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
#include "ROOM.H"
#include "SND.H"
#include "SUB.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\MEM_MAP.H"
#include "DEF\PAD_DEF.H"
#include "DEF\PRINT.H"

/*
    The Extreme Battle opening briefing. The mode begins in stage 6, so this file is linked into
    the stage 6 overlay, where Stage6 (STAGE6.C) stores Ex_Battle_main in pEx_battle. GAME.C runs
    it once, as task 1, when a new Extreme Battle starts, with the game task suspended:

    - a voice track plays while two pages of 10 lines type out over black
    - the Japanese build shows the message in Japanese below, as six subtitles
    - the screen then breaks up into TV static and fades out into the game

    START skips it, from the first character until the static begins. Frame numbers in this file count
    frames from Ex_Battle_update's first, which is 0, at 60 per second (50 in a PAL build). With no
    button pressed:

        0 - 1287        page 1 types
        1348 - 1378     page 1 fades out
        1379 - 2486     page 2 types
        2526 - 2801     static
        2547 - 2801     fade-out
        2802            Ex_Battle_exit

    The voice, about 50 seconds long, runs in real time while this schedule counts frames: at 60 Hz
    Ex_Battle_exit comes just before the voice would end, and in a PAL build the voice runs out
    before page 2 has typed.
 */

#include "DEF\MSG_EX_BATTLE.H"

#include "DEF\SPR_EX_BATTLE.H"

#include "DEF\FILE_EX.H"

// the briefing's work data. The linker places uninitialised globals by their names (sum of the character
// codes plus length, mod 512), so renaming one of these can move it and break the match
UCHAR Ex_Battle_spare_char;                          // never accessed
UCHAR Ex_Battle_cut_before;                          // cut number saved by Ex_Battle_init, restored by Ex_Battle_exit
UCHAR Ex_Battle_exit_after_fade;                     // nonzero: the next finished fade-out calls Ex_Battle_exit; set by START and for page 2
ULONG Ex_Battle_obj_target;                          // objects Ex_Battle_set_disp changes, bit n = object n
ULONG Ex_Battle_page_typed;                          // Stage6_msg_delay_tbl index: characters typed on this page
SHORT Ex_Battle_fadeout_inc_val;                     // fade-out step added to Ex_Battle_bg_fade_kido every frame; 0: no fade
USHORT Ex_Battle_unused_set_ff3d_work;               // set to 0xFF3D by Ex_Battle_init, never read
ULONG Ex_Battle_line_char_count;                     // index of the character being typed in the current line
UCHAR Ex_Battle_print_line[32];                      // the part of the current line typed so far
ULONG Ex_Battle_msg_row_no;                          // line being typed, 0-9 within the page; 10 once the page is typed
ULONG Ex_Battle_type_timer;                          // frame timer: character delay, line pause, page-end wait
UCHAR Ex_Battle_end_fade_no;                         // fade slot Ex_Battle_exit tests with Fade_status (always 0)
USHORT Ex_Battle_scene_phase;                        // 0: subtitle timing, 1: TV static
UCHAR Ex_Battle_rnd_ofs_old;                         // previous random CLUT offset
LONG Ex_Battle_unused_frame_cnt;                     // counts frames, held at -2; only its own limit test reads it
UCHAR Ex_Battle_unused_work[34];                     // never accessed
SHORT Ex_Battle_bg_fade_kido;                        // darkness of fade slot 0, 0 none; wrapping negative ends a fade-out
ULONG Ex_Battle_type_status;                         // message state machine step, 0-5
UCHAR Ex_Battle_unused_set_1;                        // set to 1 by Ex_Battle_init, never read
SHORT Ex_Battle_obj_num;                             // number of objects (20)
UCHAR Ex_Battle_unused_one_b;                        // set to 1 by Ex_Battle_init, never read
USHORT Ex_Battle_scene_frame_timer;                  // phase 0: the frame number; phase 1: 1 on the static's first frame
UCHAR Ex_Battle_clut_rnd_ofs;                        // CLUT offset of the static this frame, in units of 16 colours
USHORT Ex_Battle_unused_cleared_u16;                 // cleared by Ex_Battle_init, never read
UCHAR Ex_Battle_msg_first_no;                        // Stage6_msg_ptr_tbl entry of the first line of the page (0 or 10)
LIGHT_CUT_DATA* Ex_Battle_backup_room_light;         // room's pLight saved by Ex_Battle_init
UCHAR Ex_Battle_unused_clear_byte;                   // cleared by Ex_Battle_init, never read
EX_BATTLE_OBJ* Ex_Battle_pObj_tbl;                   // first object record (Ex_Battle_obj_tbl)
ULONG Ex_Battle_unused_ulong_work;                   // never accessed
ULONG Ex_Battle_draw_line_idx;                       // loop counter that redraws the finished lines
POLY_FT4 Ex_Battle_poly_buf[2][32];                  // object primitives, one block per display buffer

VOID Ex_Battle_main(VOID)
{
    Ex_Battle_init();
    Ex_Battle_update();
}

static VOID Ex_Battle_init(VOID)
{
    // never read or written; it fixes the size of the stack frame
    volatile UCHAR frame_reserve[40];
    USHORT i;                // TIM file index, then frame countdown
    SHORT stageNo_keep;      // stage number saved around the stage 7 XA playback
    UCHAR cbuf_keep;         // draw buffer index saved while both buffers are faded
    UCHAR* pCclut;           // alias for G.Cclut, the next free CLUT row

    Task_suspend(0);                // freeze Game_loop until Ex_Battle_exit
    G.Stop_flg |= STOP_ROOM_TRANS;  // STOP_ROOM_TRANS, which Game_loop has already set
    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));  // flat black behind everything
    // the briefing draws only 2D primitives, which these two do not affect
    SetGeomScreen(200);
    SetGeomOffset(0, 0);
    Ex_Battle_unused_one_b = 1;
    Ex_Battle_rnd_ofs_old = 1;               // not in Ex_Battle_clut_ofs_tbl, so the first pick is always accepted
    Ex_Battle_unused_set_1 = 1;
    Main.Vloop = 0;                 // one loop pass per VSync instead of the game's one per two
    Ex_Battle_obj_num = 20;
    Ex_Battle_backup_room_light = (G.pRoom)->pLight;         // restored by Ex_Battle_exit, though nothing here changes it
    Ex_Battle_unused_cleared_u16 = 0;
    Ex_Battle_clut_rnd_ofs = 0;
    Ex_Battle_scene_phase = 0;
    Ex_Battle_end_fade_no = 0;
    Ex_Battle_scene_frame_timer = 0;
    Ex_Battle_obj_target = 0;
    Ex_Battle_unused_clear_byte = 0;
    Ex_Battle_unused_frame_cnt = 0;
    Ex_Battle_exit_after_fade = 0;
    Ex_Battle_msg_first_no = 0;
    Ex_Battle_type_status = 0;
    Ex_Battle_msg_row_no = 0;
    Ex_Battle_line_char_count = 0;
    Ex_Battle_type_timer = 0;
    Ex_Battle_page_typed = 0;
    Ex_Battle_bg_fade_kido = 0;
    Ex_Battle_fadeout_inc_val = 0;
    Ex_Battle_unused_set_ff3d_work = 0xFF3D;
    Ex_Battle_cut_before = (UCHAR)G.SaveData.Cut_no;
    // each TIM takes one CLUT row; Ex_Battle_spr_tbl expects the first to be row 0x1F1, G.Cclut 17
    for (i = 0; i < 3; i++)
    {
        while (Cd_read(Ex_open_tbl[i], EX_BATTLE_TIM_BUF, 1, (UCHAR*)"OP_TIM_LD") == -1)
        {
            ;
        }
        G.Ctpage = i + 12;
        Mapping_tim(EX_BATTLE_TIM_BUF);
        Task_sleep(1);
    }
    /*
        The briefing voice. With Stage_no 7 for the call, Xa_play uses the voice file VOICE08
        (VOICE18 on disc 2) and the table Xa_sector08. Entry 2 is the whole of channel 0, about 50
        seconds.
     */
    pCclut = &G.Cclut;
    stageNo_keep = G.SaveData.Stage_no;
    G.SaveData.Stage_no = 7;
    *pCclut -= 3;                   // give back the three CLUT rows taken above
    Xa_play(0, 2);
    G.SaveData.Stage_no = stageNo_keep;
    cbuf_keep = G.Cbuf_id;
    Cd.Vol = 0x6C;                  // the voice keeps the old volume, already applied; later volume ramps use this
    Ex_Battle_pObj_tbl = Ex_Battle_obj_tbl;
    // switch fade slots 0-3 off (negative level) and set their tiles in both display buffers to white
    G.Cbuf_id = 0;
    Fade_adjust(0, 0xFFFFFFFF, RGB(255, 255, 255), NULL);
    Fade_adjust(1, 0xFFFFFFFF, RGB(255, 255, 255), NULL);
    Fade_adjust(2, 0xFFFFFFFF, RGB(255, 255, 255), NULL);
    Fade_adjust(3, 0xFFFFFFFF, RGB(255, 255, 255), NULL);
    G.Cbuf_id = 1;
    Fade_adjust(0, 0xFFFFFFFF, RGB(255, 255, 255), NULL);
    Fade_adjust(1, 0xFFFFFFFF, RGB(255, 255, 255), NULL);
    Fade_adjust(2, 0xFFFFFFFF, RGB(255, 255, 255), NULL);
    Fade_adjust(3, 0xFFFFFFFF, RGB(255, 255, 255), NULL);
    G.Cbuf_id = cbuf_keep;
    i = 90;                         // 1.5 seconds of black before the first character (1.8 in a PAL build)
    while (i != 0)
    {
        i--;
        Task_sleep(1);
    }
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 0);       // slot 0: subtractive on all colours, level 0; Ex_Battle_update drives the level
}

static VOID Ex_Battle_exit(VOID)
{
    ULONG fadeSt;            // fade status read in the loop condition

    // never loops: Ex_Battle_update calls this only after the fade has finished, and
    // Cd.Vol is not 0
    while ((fadeSt = Fade_status((UINT)Ex_Battle_end_fade_no), fadeSt == 0 && (Cd.Vol == 0)))
    {
        Cd.Vol = 0xFFFFFFFE;
        Task_sleep(1);
    }
    if ((G.Status_flg & STAT_XA_VOICE) != 0)
    {
        // stop the voice if it is still playing
        Xa_error();
    }
    (G.pRoom)->pLight = Ex_Battle_backup_room_light;
    G.Next_cut_no = G.SaveData.Cut_no = Ex_Battle_cut_before;
    // Game_loop was frozen part way through its fade-in; end that transition here
    G.Stop_flg = 0;
    Game.Doordemo_flg = DOORDEMO_IDLE;
    Main.Vloop = 2;                 // back to the game's frame rate
    SetGeomOffset(0xA0, 0x78);
    SetGeomScreen((UINT)((G.pRoom)->pRcut[G.SaveData.Cut_no].ViewR >> 7));
    Main.Bg_chg_flg = 2;            // redraw the room background from the compressed picture still in memory
    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    // the room's music has been held silent: start it, and set the room's BGM table entry (stage 6,
    // room 0x12, track 0x37, no sub BGM) so that it starts by itself from now on
    Snd_bgm_ctr(BGM_CTR(BGM_MAIN, BGM_START));
    Snd_bgm_tbl_set(0x612FF37);
    Task_signal(0);                 // resume Game_loop
    G.Game_time_offset = VSync(-1); // do not count the briefing as play time
    Task_exit();
}

static VOID Ex_Battle_scene_ctrl(VOID)
{
    UCHAR rndVal;            // random number that picks the next CLUT offset

    switch (Ex_Battle_scene_phase)
    {
    case 0:
        /*
            Shows the six subtitles one after another. Each is a pair of objects that draw the same
            strip in the same place, selected by two bits of Ex_Battle_obj_target. Outside the
            Japanese build Ex_Battle_set_disp keeps them hidden, but the schedule runs the same
            and still decides when the static starts.
         */
        // subtitle 0, page 1 lines 0-2: frames 6-425
        if (Ex_Battle_scene_frame_timer == 6)
        {
            Ex_Battle_obj_target = 3;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x1AA)
        {
            Ex_Battle_obj_target = 3;
            Ex_Battle_set_disp(0, 0);
        }
        // subtitle 1, page 1 lines 4-6: frames 451-832
        if (Ex_Battle_scene_frame_timer == 0x1C3)
        {
            Ex_Battle_obj_target = 0xC;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x341)
        {
            Ex_Battle_obj_target = 0xC;
            Ex_Battle_set_disp(0, 0);
        }
        // subtitle 2, page 1 lines 7-9: frames 855-1329
        if (Ex_Battle_scene_frame_timer == 0x357)
        {
            Ex_Battle_obj_target = 0x30;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x532)
        {
            Ex_Battle_obj_target = 0x30;
            Ex_Battle_set_disp(0, 0);
        }
        // subtitle 3, page 2 lines 0-3: frames 1383-1856
        if (Ex_Battle_scene_frame_timer == 0x567)
        {
            Ex_Battle_obj_target = 0xC0;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x741)
        {
            Ex_Battle_obj_target = 0xC0;
            Ex_Battle_set_disp(0, 0);
        }
        // subtitle 4, page 2 lines 4-7: frames 1879-2386
        if (Ex_Battle_scene_frame_timer == 0x757)
        {
            Ex_Battle_obj_target = 0x300;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x953)
        {
            Ex_Battle_obj_target = 0x300;
            Ex_Battle_set_disp(0, 0);
        }
        // subtitle 5, page 2 line 9: frames 2428-2524
        if (Ex_Battle_scene_frame_timer == 0x97C)
        {
            Ex_Battle_obj_target = 0xC00;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x9DD)
        {
            Ex_Battle_obj_target = 0xC00;
            Ex_Battle_set_disp(0, 0);
            Ex_Battle_scene_frame_timer = 0;
            Ex_Battle_scene_phase = 1;
        }
        break;
    case 1:
        /*
            TV static: eight tiles of the noise texture cover the text and all of the screen but a
            narrow black border. A different CLUT offset is picked every frame, which makes the still
            picture crawl. Objects 12-15 are the upper row, 16-19 the lower row, which overlaps it.
         */
        do
        {
            rndVal = Rnd();
            Ex_Battle_clut_rnd_ofs = Ex_Battle_clut_ofs_tbl[rndVal & 7];
        } while (Ex_Battle_clut_rnd_ofs == Ex_Battle_rnd_ofs_old);
        Ex_Battle_rnd_ofs_old = Ex_Battle_clut_rnd_ofs;
        // short bursts at timer values 1 (top, with a sound), 20 (bottom), 35 (both), 45 (bottom),
        // 50 (top) and 55 (bottom, two frames), then all eight tiles from 60 on
        if (Ex_Battle_scene_frame_timer == 1)
        {
            Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x0A, SE_2D), NULL);
            Ex_Battle_obj_target = 0xF000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 2)
        {
            Ex_Battle_obj_target = 0xF000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x14)
        {
            Ex_Battle_obj_target = 0xF0000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x15)
        {
            Ex_Battle_obj_target = 0xF0000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x23)
        {
            Ex_Battle_obj_target = 0xFF000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x24)
        {
            Ex_Battle_obj_target = 0xFF000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x2D)
        {
            Ex_Battle_obj_target = 0xF0000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x2E)
        {
            Ex_Battle_obj_target = 0xF0000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x32)
        {
            Ex_Battle_obj_target = 0xF000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x33)
        {
            Ex_Battle_obj_target = 0xF000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x37)
        {
            Ex_Battle_obj_target = 0xF0000;
            Ex_Battle_set_disp(1, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x39)
        {
            Ex_Battle_obj_target = 0xF0000;
            Ex_Battle_set_disp(0, 0);
        }
        if (Ex_Battle_scene_frame_timer == 0x3C)
        {
            Ex_Battle_obj_target = 0xFF000;
            Ex_Battle_set_disp(1, 0);
        }
        break;
    }
    Ex_Battle_scene_frame_timer++;
}

static VOID Ex_Battle_update(VOID)
{
    ULONG fadeSt;            // fade status; also holds the typing sound effect id

Ex_Battle_page_start:
    while (1)
    {
        // START skips with a quick fade-out. It is ignored once the static has begun. R3 counts as START
        // on a pad in analog mode
        if (((G.Padd1_trg & PAD_START) != 0) && (Ex_Battle_scene_phase == 0))
        {
            Ex_Battle_fadeout_inc_val = 0x400;
            Ex_Battle_exit_after_fade = 1;
        }
        // the level is a SHORT: a fade-out is over when it wraps negative, after 32 steps of 0x400
        // or 256 steps of 0x80
        Ex_Battle_bg_fade_kido += Ex_Battle_fadeout_inc_val;
        Fade_adjust(0, (INT)Ex_Battle_bg_fade_kido, RGB(0, 0, 0), NULL);
        fadeSt = Fade_status(0);
        if (fadeSt != 0)
        {
            Ex_Battle_fadeout_inc_val = 0;
            Ex_Battle_bg_fade_kido = -1;             // never used: page 2 starts again at 0, and otherwise the task ends
            goto Ex_Battle_page_end;
        }
        // 0: start a line, 1: type it, 2: pause after it, 3: start the page-end wait, 4: wait,
        // 5: wait for the fade-out
        switch (Ex_Battle_type_status)
        {
        case 0:
            Ex_Battle_line_char_count = 0;
            Ex_Battle_type_status = 1;
        case 1:
            if (Stage6_msg_ptr_tbl[Ex_Battle_msg_row_no + Ex_Battle_msg_first_no] [Ex_Battle_line_char_count] == 0xFE)
            {
                // end of the line (0xFE): after the tenth the page is complete, else sound SE 0x23
                // and pause
                Ex_Battle_msg_row_no++;
                if (Ex_Battle_msg_row_no >= 10)
                {
                    Ex_Battle_type_status = 3;
                }
                else
                {
                    Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x23, SE_2D), NULL);
                    Ex_Battle_type_status = 2;
                }
            }
            else
            {
                /*
                    Print the line up to and including the newest character in grey (0x4034), then in
                    white on top (0x4002). On the character's first frame the white copy stops short
                    of it, so each new character shows grey for one frame.
                 */
                Memcpy(Ex_Battle_print_line, Stage6_msg_ptr_tbl [Ex_Battle_msg_row_no + Ex_Battle_msg_first_no], Ex_Battle_line_char_count + 1);
                Ex_Battle_print_line[1 + Ex_Battle_line_char_count] = 0xFE;
                Mess_print(0x3C, Ex_Battle_msg_row_no * 0xE + 0x20, Ex_Battle_print_line, MOJI_PROPORTIONAL | MOJI_COL(PRINT_DARK_GREY) | MOJI_PRI(4));
                if (Ex_Battle_type_timer == 0)
                {
                    fadeSt = SE_STAD(SE_BANK_ROOM, 0x24, SE_2D);     // SE 0x24 for a space, SE 0x22 for any other character
                    if (Ex_Battle_print_line[Ex_Battle_line_char_count] != 0)
                    {
                        fadeSt = SE_STAD(SE_BANK_ROOM, 0x22, SE_2D);
                    }
                    Snd_se_stad(fadeSt, NULL);
                    // always true here
                    if (Ex_Battle_type_timer == 0)
                    {
                        Ex_Battle_print_line[Ex_Battle_line_char_count] = 0xFE;
                    }
                }
                Mess_print(0x3C, Ex_Battle_msg_row_no * 0xE + 0x20, Ex_Battle_print_line, MOJI_PROPORTIONAL | MOJI_PRI(2));
                Ex_Battle_type_timer++;
                // a character stays the newest one for its delay entry + 1 frames
                if ((UCHAR)Stage6_msg_delay_tbl[Ex_Battle_page_typed] < Ex_Battle_type_timer)
                {
                    Ex_Battle_line_char_count++;
                    Ex_Battle_page_typed++;
                    Ex_Battle_type_timer = 0;
                }
            }
            break;
        case 2:
            Ex_Battle_type_timer++;
            if (0x14 < Ex_Battle_type_timer)
            {
                Ex_Battle_type_timer = 0;
                Ex_Battle_type_status = 0;
            }
            break;
        case 3:
            Ex_Battle_type_timer = 0x3C;
            Ex_Battle_type_status = 4;
        case 4:
            Ex_Battle_type_timer--;
            if (Ex_Battle_type_timer == 0)
            {
                if (Ex_Battle_fadeout_inc_val == 0)
                {
                    if (Ex_Battle_exit_after_fade == 0)
                    {
                        Ex_Battle_fadeout_inc_val = 0x400;
                    }
                    else
                    {
                        Ex_Battle_fadeout_inc_val = 0x80;
                    }
                }
                Ex_Battle_type_status = 5;
            }
            break;
        case 5:
            // never true here: the same level was tested at the top of this pass
            fadeSt = Fade_status(0);
            if (fadeSt != 0)
            {
                goto Ex_Battle_page_end;
            }
        }
        // redraw the finished lines of the page in white
        Ex_Battle_draw_line_idx = 0;
        if (Ex_Battle_msg_row_no != 0)
        {
            do
            {
                // always true: no table entry is NULL
                if (Stage6_msg_ptr_tbl [Ex_Battle_draw_line_idx + Ex_Battle_msg_first_no] != NULL)
                {
                    Mess_print(0x3C, Ex_Battle_draw_line_idx * 0xE + 0x20, Stage6_msg_ptr_tbl [Ex_Battle_draw_line_idx + Ex_Battle_msg_first_no], MOJI_PROPORTIONAL | MOJI_PRI(2));
                }
                Ex_Battle_draw_line_idx++;
            } while (Ex_Battle_draw_line_idx < Ex_Battle_msg_row_no);
        }
        Ex_Battle_scene_ctrl();
        Ex_Battle_draw();
        Ex_Battle_unused_frame_cnt++;
        if (Ex_Battle_unused_frame_cnt == -1)
        {
            Ex_Battle_unused_frame_cnt = -2;
        }
        Task_sleep(1);
    }
Ex_Battle_page_end:
    if (Ex_Battle_exit_after_fade != 0)
    {
        Ex_Battle_exit();
        return;
    }
    // start page 2 in the same frame, at full brightness. The typing delays start over from entry 0
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 0);
    Ex_Battle_exit_after_fade = 1;
    Ex_Battle_type_status = 0;
    Ex_Battle_msg_row_no = 0;
    Ex_Battle_line_char_count = 0;
    Ex_Battle_type_timer = 0;
    Ex_Battle_page_typed = 0;
    Ex_Battle_bg_fade_kido = 0;
    Ex_Battle_fadeout_inc_val = 0;
    Ex_Battle_msg_first_no = 10;
    goto Ex_Battle_page_start;
}

static VOID Ex_Battle_draw(VOID)
{
    INT objRem;              // objects left to process
    PAGE_SPR* pSpr;        // sprite entry of the current object
    EX_BATTLE_OBJ* pObj;     // current object record
    POLY_FT4* pPoly;         // next free primitive in this frame's Ex_Battle_poly_buf block
    POLY_FT4* pPoly2;        // second alias of pPoly used for the lower vertices and AddPrim
    USHORT x0;               // object screen x (left edge)
    USHORT y0;               // object screen y (top edge)
    USHORT x1;               // right edge: x0 + sprite width
    USHORT y2;               // bottom edge: y0 + sprite height
    UCHAR u1;                // right texture coordinate: u0 + width
    UCHAR v2;                // bottom texture coordinate: v0 + height

    pObj = Ex_Battle_pObj_tbl;
    pPoly = Ex_Battle_poly_buf[G.Cbuf_id];
    objRem = (INT)Ex_Battle_obj_num;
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
            *(ULONG*)&pPoly->r0 = 0x2C808080;       // opaque textured quad, texture colours unchanged
            pPoly->x0 = x0;
            pPoly->y0 = y0;
            pPoly->u0 = pSpr->u;
            pPoly->v0 = pSpr->v;
            pPoly->x1 = x1;
            pPoly->y1 = y0;
            pPoly->u1 = u1;
            pPoly->v1 = pSpr->v;
            pPoly2 = pPoly;
            // static: 8-bit page and a shifted palette. subtitle: 4-bit page and its own palette
            if ((pObj->type & 0x10) != 0)
            {
                pPoly->clut = GetClut((pSpr->clut_x + Ex_Battle_clut_rnd_ofs) * 0x10, pSpr->clut_y);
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
            // drawn over the typed text and under the fade
            AddPrim(Moji.Moji_mode[G.Cbuf_id] + 3, pPoly2);
            pPoly++;
        }
        pObj++;
    } while (objRem != 0);
}

static VOID Ex_Battle_set_disp(UCHAR disp, CHAR clr_other)
{
    EX_BATTLE_OBJ* pObj;     // current object record
    UINT idx;                // object index, also the bit tested in Ex_Battle_obj_target

    pObj = Ex_Battle_pObj_tbl;
    idx = 0;
    do
    {
        if ((Ex_Battle_obj_target >> idx & 1) != 0)
        {
            pObj->disp = disp;
        }
        else if (clr_other != 0)
        {
            pObj->disp = 0;
        }
#ifndef LOCALE_JA_JP
        // only the static is shown: the subtitles belong to the Japanese build
        if (pObj->type != 0x10)
        {
            pObj->disp = 0;
        }
#endif
        idx++;
        pObj++;
    } while (idx < (UINT)(INT)Ex_Battle_obj_num);
}
