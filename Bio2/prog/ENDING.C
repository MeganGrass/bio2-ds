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

#include "DEF\TYPES.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <MALLOC.H>
#include <STRINGS.H>
#include "ENDING.H"
#include "CD.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "PAD.H"
#include "ROOM.H"
#include "SLD.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\MEM_MAP.H"
#include "DEF\PAD_DEF.H"
#include "DEF\PRINT.H"

UCHAR Ending_inittbl_area_0[INIT_TBL_NUM * sizeof(SAVE_DATA)];    // INIT_TBL.DAT (savegame data) load area
POLY_FT4 Ending_ft4_l[2][200];           // double-buffered textured quad pool
// copy of the save block from G.SaveData.Game_play_time on (SAVE_COPY, ENDING.H)
SAVE_COPY Ending_save_copy_0;

#include "DEF\MSG_ENDING.H"

// Fade dispatch table, indexed by Ending_fade_flg_0.
CODE_PTR Ending_fade_tbl[4] =
{
    Ending_fade_out, // 0 //
    Ending_fade_unk, // 1 //
    Ending_fade_in,  // 2 //
    Ending_exit,     // 3 //
};

// The lone terminator used for the blank message lines.
UCHAR Ending_msg_row_fe[1] =
{
    0xFE    // 0 //
};

// 14 glyph records of the stat screen. Ending_moji_draw reads record n at
// offset n * 10 (byte fields +0/+1, halfword +2, byte fields +4..+9).
PAGE_SPR Ending_stat_glyph_tbl[14] =
{
    { 0x0C, 0x00, 0x01F1, 0x00, 0x00, 0xFF, 0x20, 0xFF, 0x20 },   // 0 //
    { 0x0C, 0x00, 0x01F1, 0x00, 0x20, 0xFF, 0x20, 0xFF, 0x20 },   // 1 //
    { 0x0C, 0x00, 0x01F1, 0x00, 0x40, 0xFF, 0x20, 0xFF, 0x20 },   // 2 //
    { 0x0C, 0x00, 0x01F1, 0x00, 0x60, 0xFF, 0x20, 0xFF, 0x20 },   // 3 //
    { 0x0C, 0x00, 0x01F1, 0x00, 0x80, 0xFF, 0x20, 0xFF, 0x20 },   // 4 //
    { 0x0C, 0x00, 0x01F1, 0x00, 0xA0, 0xFF, 0x20, 0xFF, 0x20 },   // 5 //
    { 0x0E, 0x00, 0x01F3, 0x00, 0x00, 0x78, 0xB4, 0x50, 0x78 },   // 6 //
    { 0x0E, 0x00, 0x01F3, 0x03, 0x14, 0x78, 0xB4, 0x50, 0x78 },   // 7 //
    { 0x0E, 0x00, 0x01F3, 0x05, 0x1E, 0x78, 0xB4, 0x50, 0x78 },   // 8 //
    { 0x0E, 0x00, 0x01F3, 0x07, 0x00, 0x78, 0xB4, 0x50, 0x78 },   // 9 //
    { 0x0E, 0x00, 0x01F3, 0x00, 0x4B, 0x78, 0xB4, 0x50, 0x78 },   // 10 //
    { 0x0E, 0x00, 0x01F3, 0x05, 0x32, 0x78, 0xB4, 0x50, 0x78 },   // 11 //
    { 0x0E, 0x00, 0x01F3, 0x03, 0x28, 0x78, 0xB4, 0x50, 0x78 },   // 12 //
    { 0x0E, 0x00, 0x01F3, 0x07, 0x4B, 0x78, 0xB4, 0x50, 0x78 }    // 13 //
};

// 12 stat-display records of 8 bytes (0x60 bytes). Ending_moji_draw and
// Ending_stat_flg_set walk them through Ending_stat_work in steps of 8: byte +0 is the shown
// flag, byte +1 bit 0x20 disables the record, +3 is the glyph index, +4 and +6 the screen x
// and y. Byte +2 is never read. In the English build every record has bit 0x20 set (0x20 and
// 0x21 alike), so Ending_stat_flg_set always leaves the shown flag 0 and no record is drawn; the
// Japanese build has the bit clear and does not test it.
#ifdef LOCALE_JA_JP
ENDING_STAT_REC Ending_stat_rec_tbl[12] =
{
    { 0x00, 0x00, 0x02, 0, 0x0020, 0x00B4 },   // 0 //
    { 0x00, 0x01, 0x02, 0, 0x0020, 0x00B4 },   // 1 //
    { 0x00, 0x00, 0x02, 1, 0x0020, 0x00B4 },   // 2 //
    { 0x00, 0x01, 0x02, 1, 0x0020, 0x00B4 },   // 3 //
    { 0x00, 0x00, 0x02, 2, 0x0020, 0x00B4 },   // 4 //
    { 0x00, 0x01, 0x02, 2, 0x0020, 0x00B4 },   // 5 //
    { 0x00, 0x00, 0x02, 3, 0x0020, 0x00B4 },   // 6 //
    { 0x00, 0x01, 0x02, 3, 0x0020, 0x00B4 },   // 7 //
    { 0x00, 0x00, 0x02, 4, 0x0020, 0x00B4 },   // 8 //
    { 0x00, 0x01, 0x02, 4, 0x0020, 0x00B4 },   // 9 //
    { 0x00, 0x00, 0x02, 5, 0x0020, 0x00B4 },   // 10 //
    { 0x00, 0x01, 0x02, 5, 0x0020, 0x00B4 }    // 11 //
};
#else
ENDING_STAT_REC Ending_stat_rec_tbl[12] =
{
    { 0x00, 0x20, 0x02, 0, 0x0020, 0x00B4 },   // 0 //
    { 0x00, 0x21, 0x02, 0, 0x0020, 0x00B4 },   // 1 //
    { 0x00, 0x20, 0x02, 1, 0x0020, 0x00B4 },   // 2 //
    { 0x00, 0x21, 0x02, 1, 0x0020, 0x00B4 },   // 3 //
    { 0x00, 0x20, 0x02, 2, 0x0020, 0x00B4 },   // 4 //
    { 0x00, 0x21, 0x02, 2, 0x0020, 0x00B4 },   // 5 //
    { 0x00, 0x20, 0x02, 3, 0x0020, 0x00B4 },   // 6 //
    { 0x00, 0x21, 0x02, 3, 0x0020, 0x00B4 },   // 7 //
    { 0x00, 0x20, 0x02, 4, 0x0020, 0x00B4 },   // 8 //
    { 0x00, 0x21, 0x02, 4, 0x0020, 0x00B4 },   // 9 //
    { 0x00, 0x20, 0x02, 5, 0x0020, 0x00B4 },   // 10 //
    { 0x00, 0x21, 0x02, 5, 0x0020, 0x00B4 }    // 11 //
};
#endif

// 22 row pointers in entry order; entries 1, 6, 17, 18 and 20 share Ending_msg_row_fe.
UCHAR* Ending_msg_row_tbl[22] =
{
    Ending_msg_text + ENDING_MSG_OFS_0,   // 0: "Mission complete!!"
    Ending_msg_row_fe,                    // 1: (blank line)
    Ending_msg_text + ENDING_MSG_OFS_1,   // 2: "Thanks to your efforts,"
    Ending_msg_text + ENDING_MSG_OFS_2,   // 3: "the hazardous virus"
    Ending_msg_text + ENDING_MSG_OFS_3,   // 4: "has been eradicated"
    Ending_msg_text + ENDING_MSG_OFS_4,   // 5: "from our world."
    Ending_msg_row_fe,                    // 6: (blank line)
    Ending_msg_text + ENDING_MSG_OFS_5,   // 7: "All of humanity has"
    Ending_msg_text + ENDING_MSG_OFS_6,   // 8: "been saved from"
    Ending_msg_text + ENDING_MSG_OFS_7,   // 9: "the terror of this"
    Ending_msg_text + ENDING_MSG_OFS_8,   // 10: "Bio Hazard."
    Ending_msg_text + ENDING_MSG_OFS_9,   // 11: "Stories will be"
    Ending_msg_text + ENDING_MSG_OFS_10,  // 12: "told for generations to"
    Ending_msg_text + ENDING_MSG_OFS_11,  // 13: "come about your great"
    Ending_msg_text + ENDING_MSG_OFS_12,  // 14: "achievement"
    Ending_msg_text + ENDING_MSG_OFS_13,  // 15: "of singlehandedly"
    Ending_msg_text + ENDING_MSG_OFS_14,  // 16: "overcoming all adversity."
    Ending_msg_row_fe,                    // 17: (blank line)
    Ending_msg_row_fe,                    // 18: (blank line)
    Ending_msg_text + ENDING_MSG_OFS_15,  // 19: "CONGRATULATIONS"
    Ending_msg_row_fe,                    // 20: (blank line)
    Ending_msg_text + ENDING_MSG_OFS_16   // 21: "HERO!!"
};

// Typing delay per message character: Ending_main moves to the next character once its frame
// count exceeds the entry. Indexed by Ending_msg_row_cnt.
UCHAR Ending_msg_char_cnt_tbl[300] =
{
    0x05, 0x03, 0x05, 0x05, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x05, 0x05, 0x03, 0x05, 0x03,   // 0-15 //
    0x06, 0x04, 0x05, 0x05, 0x03, 0x05, 0x05, 0x05, 0x0A, 0x05, 0x03, 0x0A, 0x05, 0x03, 0x03, 0x05,   // 16-31 //
    0x0A, 0x03, 0x05, 0x05, 0x03, 0x05, 0x05, 0x05, 0x04, 0x05, 0x05, 0x03, 0x0A, 0x05, 0x03, 0x05,   // 32-47 //
    0x03, 0x05, 0x05, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05, 0x03, 0x05, 0x0A,   // 48-63 //
    0x05, 0x03, 0x03, 0x05, 0x0A, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05,   // 64-79 //
    0x05, 0x03, 0x05, 0x0A, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x06, 0x03, 0x05,   // 80-95 //
    0x03, 0x0A, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05, 0x0A, 0x05, 0x03,   // 96-111 //
    0x05, 0x05, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x0A, 0x05, 0x05, 0x03, 0x05,   // 112-127 //
    0x05, 0x05, 0x03, 0x0A, 0x05, 0x03, 0x05, 0x05, 0x03, 0x05, 0x0A, 0x03, 0x05, 0x0A, 0x05, 0x05,   // 128-143 //
    0x03, 0x05, 0x05, 0x03, 0x03, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05, 0x06, 0x05, 0x05, 0x03,   // 144-159 //
    0x05, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05,   // 160-175 //
    0x0A, 0x05, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x03, 0x05, 0x05,   // 176-191 //
    0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x0A, 0x03, 0x05, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03,   // 192-207 //
    0x03, 0x05, 0x0A, 0x05, 0x05, 0x03, 0x03, 0x05, 0x03, 0x05, 0x05, 0x03, 0x03, 0x05, 0x03, 0x05,   // 208-223 //
    0x03, 0x05, 0x05, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x05, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05,   // 224-239 //
    0x03, 0x05, 0x05, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05, 0x0A, 0x03,   // 240-255 //
    0x05, 0x03, 0x0A, 0x03, 0x05, 0x05, 0x03, 0x05, 0x05, 0x03, 0x05, 0x05, 0x06, 0x01, 0x05, 0x03,   // 256-271 //
    0x05, 0x05, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x03, 0x05, 0x05, 0x01, 0x01, 0x01,   // 272-287 //
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x05, 0x03, 0x05, 0x03, 0x04, 0x03   // 288-299 //
};

// result record slot mask Ending_fade_unk hands to the fade-in after the result page when a
// reward item was not already owned
#ifdef LOCALE_JA_JP
#define END_REWARD_SLOT_MASK 0x01DC0000
#else
#define END_REWARD_SLOT_MASK 0x01BC0000
#endif

// Records of Ending_result_rec_tbl that the code addresses by number. The text of each record is its
// row in Ending_glyph_idx_tbl (see the table comments in the DEF\<locale>\SPR_ENDING.H files and below).
#define END_REC_RANK      4    // records 4..8: rank letters "A".."E" ("S", "A".."D" in Japanese), record END_REC_RANK + Ending_rank_sel_0
#define END_REC_LEON_A    9    // "LEON A"
#define END_REC_CLAIRE_A  10   // "CLAIRE A"
#define END_REC_LEON_B    11   // "LEON B"
#define END_REC_CLAIRE_B  12   // "CLAIRE B"
// "CONGRATULATIONS!!", first record of the result page (slot mask bits 13..17); its flg also gates
// Ending_draw_rank and its colour tints the time digits
#define END_REC_CONGRATS  13
#define END_REC_ITEM_A    18   // reward image, glyph 54 (Ending_item_ck(15))
#define END_REC_ITEM_B    19   // reward image, glyph 55 (Ending_item_ck(17))
#define END_REC_ITEM_C    20   // reward image, glyph 56 (Ending_item_ck(18))
#define END_REC_HUNK      31   // "HUNK"
#define END_REC_TOFU      32   // "TOFU"

#include "DEF\SPR_ENDING.H"

#include "DEF\FILE_END.H"

// Words the retail executable holds after Ending_tim_sect_tbl on disc 1; no code reads them.
#ifndef DISC2
#ifdef LOCALE_JA_JP
USHORT Ending_tim_unused_0 = 0x1102;
USHORT Ending_tim_unused_1 = 0x0211;
#else
USHORT Ending_tim_unused_0 = 0xF0D2;
USHORT Ending_tim_unused_1 = 0x0014;
#endif
#endif

// message and result display state
SHORT Ending_scroll_step_0;      // added to Ending_fade_of_y every frame by Ending_main
INT Ending_scrl_spd;              // colour step of the result record fades
INT Ending_msg_col_0;             // character being typed in the current message line
UCHAR Ending_msg_line_work[32];   // partially typed line, 0xFE terminated
UINT Ending_msg_line0;            // line number within the current message page

// Overlay runtime state
UINT Ending_type_cnt_type;         // frame counter for typing and the pauses between lines/pages
INT Ending_disp_mode_tbl2;         // scene number of Ending_fade_unk
UINT Ending_result_slot_mask_a;    // result records Ending_fade_out switches on when state bit 0x1000 is set
// 32 bytes of unused padding, kept so every later COMMON symbol lands at its correct link-time offset.
UCHAR Ending_gap07[32];
SHORT Ending_fade_of_y;            // fade 0 level set by Ending_main
INT Ending_msg_state_tbl0;         // message typing state of Ending_main
// ROOM_WORK block that Ending_init hands to Snd_sys_room_set through G.pRoom.
// The member pointers point into the fixed load area used by Ending_init.
ROOM_WORK Ending_room_wrk0;
UCHAR Ending_fade_flg_0;           // current Ending_fade_tbl handler
UINT Ending_tline_cnt;             // timeline frame counter
UCHAR Ending_msg_col_base_a0;      // first Ending_msg_row_tbl entry of the message page (0 or 11)
UCHAR Ending_load_err_flag_0;      // bit 0 set by Ending_tim_load on a -1 read result, never read
// glyph codes of the clear time and save count drawn by Ending_draw_rank (digit + 23); one
// array object, with a macro naming each element
UCHAR Ending_time_dgt_0[10];
#define Ending_time_dig_d10 Ending_time_dgt_0[0] // hours, tens
#define Ending_time_dig_d1  Ending_time_dgt_0[1] // hours, ones
#define Ending_label_chr_a  Ending_time_dgt_0[2] // hour/minute separator
#define Ending_time_dig_h10 Ending_time_dgt_0[3] // minutes, tens
#define Ending_time_dig_h1  Ending_time_dgt_0[4] // minutes, ones
#define Ending_label_chr_b  Ending_time_dgt_0[5] // minute/second separator
#define Ending_time_dig_m10 Ending_time_dgt_0[6] // seconds, tens
#define Ending_time_dig_m1  Ending_time_dgt_0[7] // seconds, ones
#define Ending_bonus_dig_10 Ending_time_dgt_0[8] // save count, tens (blank in the special run)
#define Ending_bonus_dig_1  Ending_time_dgt_0[9] // save count, ones (blank in the special run)
UCHAR* Ending_stat_work;          // first stat-display record (Ending_stat_rec_tbl)
USHORT Ending_rank_sel_0;         // rank 0 (best) to 4; holds the score total while Ending_score_set computes it
UCHAR Ending_score_item_pos;      // score component from the cure-item use count
UCHAR Ending_score_lif0;          // score component from the save count
UCHAR Ending_score_time_sts;      // score component from the clear time
INT Ending_msg_draw_i;            // message line draw index
POLY_FT4* Ending_packet_ptr;      // next free quad in Ending_ft4_l
/* ending state bits:
     0x1 fade-in from black running
     0x2 fade to black running
     0x4 select Ending_exit after the fade to black (never set)
     0x8 select the scene handler after the fade to black
     0x10/0x20/0x40 put reward item 15/17/18 in the next game's item box
     0x80 a reward item was not already owned
     0x100/0x200 ZAPPING_EVENT_19/ZAPPING_EVENT_20 was set by this clear
     0x400 scenario B, ZAPPING_EVENT_18 set and Item_flg bit 0x9C clear
     0x800 the next fade-in uses BG_MODE_ROOM
     0x1000 the next fade-in switches on the Ending_result_slot_mask_a records
     0x2000 clear the result records when the fade to black ends
     0x10000 ZAPPING_EVENT_21 was set by this clear */
ULONG Ending_state_flg_0;
UCHAR Ending_step_f;         // step of a timed scene: set once its first screen has been handled
UCHAR Ending_ex_req;         // set by Ending_main for the second message page; the next page end exits
UCHAR Ending_t_hour;         // time-digit scratch (hours)
UCHAR Ending_time_min_no;    // time-digit scratch (minutes)
INT Ending_msg_row_cnt;      // characters typed so far, index into Ending_msg_char_cnt_tbl
UCHAR Ending_time_sc;        // time-digit scratch (seconds)
UCHAR Ending_bonus_v;        // low byte of the save count

VOID Ending(VOID)
{
    Ending_init();
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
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
    UCHAR cbuf_save;    // G.Cbuf_id, saved/restored around the two-buffer fade clear
    ULONG read_size;    // Cd_read's byte count, retried until it succeeds
    UCHAR** pFree;      // alias for &G.pFree_work
    // Frame reservation pad: keeps unused stack space between the outgoing argument
    // area and bgm_ctr reserved but never read.
    volatile UCHAR frame_pad[0x28];
    BGMCTR bgm_ctr[4];    // BGM entry that pBgm points at for Snd_bgm_main

    Snd_bgm_fade_ON(0xB4, 24);
    G.Status_flg &= ~STAT_CINESCO;
    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
    Main.Bg_chg_flg = 0;
    Pad_rep_set(PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, PAD_REP_TIME(8, 3));
    SetGeomScreen(200);
    SetGeomOffset(0, 0);
    G.pFree_work = ENDING_LOAD_BUF;
    Main.Vloop = 0;
    Ending_load_err_flag_0 = 0;
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        do
        {
            read_size = Cd_read(END19_TIM, (ULONG*)G.pFree_work, 1, (UCHAR*)"END1A_TIM_LD");
        } while (read_size == 0xFFFFFFFF);
        G.Cclut = 17;
        G.Ctpage = 12;
        Mapping_tim((ULONG*)G.pFree_work);
    }
    else
    {
        do
        {
            read_size = Cd_read(END00_TIM, (ULONG*)G.pFree_work, 1, (UCHAR*)"END00_TIM_LD");
        } while (read_size == 0xFFFFFFFF);
        G.Cclut = 16;
        G.Ctpage = 8;
        Mapping_tim((ULONG*)G.pFree_work);
    }
    do
    {
        read_size = Cd_read(ROOM800_SND, (ULONG*)G.pFree_work, 1, (UCHAR*)"ROOM800_SND_LD");
    } while (read_size == 0xFFFFFFFF);
    // The load area holds the EDT at its start, the VH at +0xC0 and the VB at +0xCE0 of
    // ROOM800.SND, and G.pFree_work then advances by the read size.
    Ending_room_wrk0.Reverb_lv = 0;
    Ending_room_wrk0.pEdt0 = (ULONG*)ENDING_LOAD_BUF;
    Ending_room_wrk0.pVh0 = (ULONG*)(ENDING_LOAD_BUF + 0xC0);
    Ending_room_wrk0.pVb0 = (ULONG*)(ENDING_LOAD_BUF + 0xCE0);
    pFree = &G.pFree_work;
    G.pRoom = &Ending_room_wrk0;
    *pFree += read_size;
    Snd_sys_room_set();
    Ending_fade_flg_0 = 1;
    if ((G.Status_flg & STAT_SPECIAL_RUN) != 0)
    {
        Ending_disp_mode_tbl2 = 0x11;
    }
    else
    {
        Ending_disp_mode_tbl2 = 0;
    }
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        G.ExData[2] = (UCHAR)G.SaveData.Sce_timer;
        *(ENDING_EXDATA_COPY*)&G.ExData[4] = *(ENDING_EXDATA_COPY*)&G.SaveData.ExData3[8];
        *(ENDING_EXDATA_COPY*)&G.ExData[20] = *(ENDING_EXDATA_COPY*)&G.SaveData.ExData3[12];
        *(ENDING_EXDATA_COPY*)&G.ExData[36] = *(ENDING_EXDATA_COPY*)&G.SaveData.ExData3[16];
        *(ULONG*)&G.ExData[52] = G.SaveData.ExData3[20];
        *(ULONG*)&G.ExData[56] = G.SaveData.ExData3[21];
        *(ULONG*)&G.ExData[60] = G.SaveData.ExData3[22];
        G.ExData[3] = (UCHAR)G.SaveData.Player_life;
    }
    Ending_tline_cnt = 0;
    Ending_state_flg_0 = 0x2000;
    Ending_result_slot_mask_a = 0;
    // memcpy16 copies whole 16-byte units, so 0x5A0 bytes move: 8 past the 0x598-byte block
    // (the later copies back into G.SaveData overrun it the same way)
    memcpy16((ULONG*)&Ending_save_copy_0, &G.SaveData.Game_play_time, sizeof(SAVE_COPY));
    Ending_rank_sel_0 = 0;
    Ending_score_time_sts = 0;
    Ending_score_lif0 = 0;
    Ending_score_item_pos = 0;
    Ending_score_set();
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        do
        {
            Task_sleep(1);
        } while (Fade_rtn != 0);
        *(USHORT*)&bgm_ctr[0] = 0xFF38;   // Main = 56, Sub = 0xFF
        pBgm = bgm_ctr;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        Snd_bgm_ctr(BGM_CTR(BGM_MAIN, BGM_START));
    }
    cbuf_save = G.Cbuf_id;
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
    G.Cbuf_id = cbuf_save;
    return;
}

static VOID Ending_exit(VOID)
{
    INT wait_cnt;   // frames to wait before exiting (60)

    wait_cnt = 60;
    do
    {
        wait_cnt--;
        Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
        Task_sleep(1);
    } while (wait_cnt != 0);
    Init_global();
    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        G.ExData[0] = 1;
    }
    Task_lchain(0);
    return;
}

static VOID Ending_fade_out(VOID)
{
    ULONG fade_sts;     // Fade_status's result (nonzero once fade 0 completes)

    if ((Ending_state_flg_0 & 1) != 0)
    {
        fade_sts = Fade_status(0);
        if (fade_sts != 0)
        {
            Ending_fade_flg_0 = 1;
            Ending_state_flg_0 ^= 1;
        }
    }
    else
    {
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x100, FADE_MASK_RGB, 1);
        Ending_fade_flg_0 = 0;
        Ending_state_flg_0 |= 1;
        if ((Ending_state_flg_0 & 0x800) != 0)
        {
            Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
            Ending_state_flg_0 ^= 0x800;
        }
        else
        {
            Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
        }
        if ((Ending_state_flg_0 & 0x1000) != 0)
        {
            Ending_result_flg_set(Ending_result_slot_mask_a, 1, 0);
            Ending_result_slot_mask_a = 0;
            Ending_state_flg_0 ^= 0x1000;
        }
    }
    return;
}

static VOID Ending_fade_in(VOID)
{
    ULONG fade_sts;     // Fade_status's result (nonzero once fade 0 completes)
    UINT old_state;     // Ending_state_flg_0 before clearing bit 0x2
    UINT new_state;     // Ending_state_flg_0 with bit 0x2 cleared, tested for the next handler

    if ((Ending_state_flg_0 & 2) != 0)
    {
        fade_sts = Fade_status(0);
        if (fade_sts != 0)
        {
            old_state = Ending_state_flg_0;
            new_state = old_state ^ 2;
            Ending_state_flg_0 = new_state;
            if ((new_state & 4) != 0)
            {
                Ending_state_flg_0 = old_state ^ 6;
                Ending_fade_flg_0 = 3;
            }
            else if ((new_state & 8) != 0)
            {
                Ending_state_flg_0 = old_state ^ 0xA;
                Ending_fade_flg_0 = 1;
            }
            else
            {
                Ending_fade_flg_0 = 0;
            }
            if ((Ending_state_flg_0 & 0x2000) != 0)
            {
                Ending_state_flg_0 ^= 0x2000;
                Ending_result_flg_set(0xFFFFFFFF, 0, 1);
                Ending_result_rec_tbl[END_REC_HUNK].flg = 0;
                Ending_result_rec_tbl[END_REC_TOFU].flg = 0;
            }
            Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
        }
    }
    else
    {
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x100, FADE_MASK_RGB, 1);
        Ending_fade_flg_0 = 2;
        Ending_state_flg_0 |= 2;
    }
    return;
}

static VOID Ending_fade_unk(VOID)
{
    // Unused, initialised local; kept plain (not volatile) deliberately.
    SHORT Wait_tbl[2] = { 600, 1200 };    // unused, initialised
    // Only element 0 of bgm_ctr is written.
    BGMCTR bgm_ctr[4];    // BGM entry that pBgm points at for Snd_bgm_main and Snd_bgm_sub

    switch (Ending_disp_mode_tbl2)
    {
    case 0:
        if (Fade_rtn == 0)
        {
            if ((G.Status_flg & STAT_SCENARIO_B) == 0)
            {
                *(USHORT*)bgm_ctr = 0xFF26;
                pBgm = bgm_ctr;
                Seq_ctr[0].Ctrl = 0;
                Seq_ctr[0].Vol.left = 100;
                Seq_ctr[0].Vol.right = 100;
                Snd_bgm_main();
                Snd_bgm_ctr(BGM_CTR(BGM_MAIN, BGM_START));
                Ending_disp_mode_tbl2 = 1;
                Ending_tline_cnt = 0;
            }
            else
            {
                Init_movie_work(0x0E);
                Ending_disp_mode_tbl2 = 3;
                Ending_tline_cnt = 0;
            }
        }
        break;

    case 1:
        if (Ending_tline_cnt == 300)
        {
            Init_movie_work(0x11);
            Ending_disp_mode_tbl2 = 3;
            Ending_tline_cnt = 0;
        }
        break;

    case 2:
        break;

    case 3:
        if ((G.System_flg & SYS_MOVIE) == 0)
        {
            if ((G.Status_flg & STAT_SCENARIO_B) == 0)
            {
                Ending_state_flg_0 |= 0x800;
                Snd_bgm_fade_ON(0xB4, 0x18);
            }
            Ending_disp_mode_tbl2 = 4;
            Ending_tline_cnt = 0;
        }
        break;

    case 4:
        if (Fade_rtn == 0)
        {
            if ((G.Status_flg & STAT_SCENARIO_B) == 0)
            {
                // Main is the low byte and Sub the high byte, so one halfword store sets both.
                *(USHORT*)bgm_ctr = 0xFFFF;
                pBgm = bgm_ctr;
                Seq_ctr[0].Ctrl = 0;
                Seq_ctr[0].Vol.left = 100;
                Seq_ctr[0].Vol.right = 100;
                Snd_bgm_main();
            }
            if ((G.Status_flg & STAT_PLAYER) != 0)
            {
                Ending_tim_load(1);
            }
            else
            {
                Ending_tim_load(0);
            }
            Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
            Ending_state_flg_0 |= 0x800;
            Ending_fade_out();
            *(USHORT*)bgm_ctr = 0xFF2A;
            pBgm = bgm_ctr;
            Seq_ctr[0].Ctrl = 0;
            Seq_ctr[0].Vol.left = 100;
            Seq_ctr[0].Vol.right = 100;
            Snd_bgm_main();
            Snd_bgm_ctr(BGM_CTR(BGM_MAIN, BGM_START));
            Ending_disp_mode_tbl2 = 5;
            Ending_tline_cnt = 0;
            Ending_step_f = 0;
        }
        break;

    case 5:
        if ((G.Padd1 & PAD_START) != 0)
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
            Ending_result_rec_tbl[Ending_rank_sel_0 + END_REC_RANK].flg = 5;
            if ((G.Status_flg & STAT_SCENARIO_B) != 0)
            {
                if ((G.Status_flg & STAT_PLAYER) != 0)
                {
                    Ending_result_rec_tbl[END_REC_CLAIRE_B].flg = 5;
                }
                else
                {
                    Ending_result_rec_tbl[END_REC_LEON_B].flg = 5;
                }
            }
            else
            {
                if ((G.Status_flg & STAT_PLAYER) != 0)
                {
                    Ending_result_rec_tbl[END_REC_CLAIRE_A].flg = 5;
                }
                else
                {
                    Ending_result_rec_tbl[END_REC_LEON_A].flg = 5;
                }
            }
            Ending_result_flg_set(0x3E000, 5, 0);
            Ending_scrl_spd = 0x00101010;
            Ending_step_f = 1;
            Ending_tline_cnt = 0;
        }
        if (Ending_tline_cnt < 1201)
        {
            break;
        }
        if ((Ending_state_flg_0 & 0x80) != 0)
        {
            Ending_state_flg_0 |= 0x3000;
            Ending_result_slot_mask_a = END_REWARD_SLOT_MASK;
            Ending_disp_mode_tbl2 = 6;
        }
        else
        {
            Snd_bgm_fade_ON(0xB4, 0x18);
            Ending_disp_mode_tbl2 = 7;
            Ending_state_flg_0 |= 0x2008;
        }
        Ending_fade_in();
        Ending_tline_cnt = 0;
        break;

    case 6:
        if (Ending_tline_cnt >= 301 && (G.Padd1 & PAD_START) != 0)
        {
            Ending_tline_cnt = 901;
        }
        if (Ending_tline_cnt >= 901)
        {
            Snd_bgm_fade_ON(0xB4, 0x18);
            Ending_state_flg_0 |= 0x2008;
            Ending_fade_in();
            Ending_disp_mode_tbl2 = 7;
            Ending_tline_cnt = 0;
        }
        break;

    case 7:
        if (Fade_rtn != 0)
        {
            break;
        }
        if ((G.Status_flg & STAT_SCENARIO_B) != 0)
        {
            G.Status_flg &= ~STAT_SCENARIO_B;
        }
        else
        {
            G.Status_flg |= STAT_SCENARIO_B;
        }
        if ((G.Status_flg & STAT_PLAYER) != 0)
        {
            G.Status_flg &= ~STAT_PLAYER;
        }
        else
        {
            G.Status_flg |= STAT_PLAYER;
        }
        Ending_next_set();
        G.System_flg &= ~SYS_SAVE_GAME;
        Task_lexecute(1, 1);
        Task_sleep(1);
        if ((G.Status_flg & STAT_SCENARIO_B) != 0)
        {
            G.Status_flg &= ~STAT_SCENARIO_B;
        }
        else
        {
            G.Status_flg |= STAT_SCENARIO_B;
        }
        if ((G.Status_flg & STAT_PLAYER) != 0)
        {
            G.Status_flg &= ~STAT_PLAYER;
        }
        else
        {
            G.Status_flg |= STAT_PLAYER;
        }
        if ((G.Status_flg & STAT_SCENARIO_B) == 0)
        {
            Ending_exit();
            break;
        }
        *(USHORT*)bgm_ctr = 0xFFFF;
        pBgm = bgm_ctr;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        *(USHORT*)bgm_ctr = 0x33FF;
        pBgm = bgm_ctr;
        Seq_ctr[1].Ctrl = 0;
        Seq_ctr[1].Vol.left = 100;
        Seq_ctr[1].Vol.right = 100;
        Seq_ctr[2].Ctrl = 0;
        Seq_ctr[2].Vol.left = 100;
        Seq_ctr[2].Vol.right = 100;
        Snd_bgm_main();
        Snd_bgm_sub();
        Ending_disp_mode_tbl2 = 8;
        Ending_tline_cnt = 0;
        if ((Ending_state_flg_0 & 0x10000) == 0)
        {
            break;
        }
        Ending_tim_load(8);
        Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
        Ending_state_flg_0 |= 0x800;
        Ending_fade_out();
        Snd_bgm_ctr(BGM_CTR(BGM_SUB0, BGM_START));
        Ending_disp_mode_tbl2 = 0x14;
        Ending_step_f = 0;
        break;

    case 8:
        // cases 8 and 11 leave Ending_step_f at 1 (0 in the Japanese, Italian, German, French and Spanish builds); at 1 the count-40
        // tests of cases 9 and 12 never pass
        if ((Ending_state_flg_0 & 0x100) != 0)
        {
            Ending_tim_load(2);
            Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
            Ending_state_flg_0 |= 0x800;
            Ending_fade_out();
            Snd_bgm_ctr(BGM_CTR(BGM_SUB0, BGM_START));
            Ending_disp_mode_tbl2 = 9;
        }
        else
        {
            Ending_disp_mode_tbl2 = 0x0B;
        }
        Ending_tline_cnt = 0;
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
        Ending_step_f = 0;
#else
        Ending_step_f = 1;
#endif
        break;

    case 9:
        if ((G.Padd1 & PAD_START) != 0 && Ending_tline_cnt >= 181 && Ending_step_f == 1)
        {
            Ending_tline_cnt = 341;
        }
        if (Ending_tline_cnt == 40 && Ending_step_f == 0)
        {
            Ending_result_flg_set(0x2000000, 1, 0);
            Ending_step_f = 1;
        }
        if (Ending_tline_cnt < 341)
        {
            break;
        }
        Ending_result_flg_set(0x2000000, 0, 0);
        Ending_state_flg_0 |= 0x2008;
        Ending_fade_in();
        Ending_disp_mode_tbl2 = 0x0A;
        Ending_tline_cnt = 0;
        break;

    case 10:
        if (Ending_tline_cnt != 60)
        {
            break;
        }
        memcpy16(&G.SaveData.Game_play_time, (ULONG*)&Ending_save_copy_0, sizeof(SAVE_COPY));
        G.System_flg |= SYS_TIMER;
        Ending_next_set();
        G.System_flg &= ~SYS_SAVE_GAME;
        Task_lexecute(1, 1);
        Task_sleep(1);
        Ending_disp_mode_tbl2 = 0x0B;
        Ending_tline_cnt = 0;
        G.System_flg &= ~SYS_TIMER;
        break;

    case 11:
        if ((Ending_state_flg_0 & 0x200) != 0)
        {
            Ending_tim_load(4);
            Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
            Ending_state_flg_0 |= 0x800;
            Ending_fade_out();
            Snd_bgm_ctr(BGM_CTR(BGM_SUB0, BGM_START));
            Ending_disp_mode_tbl2 = 0x0C;
        }
        else
        {
            Ending_disp_mode_tbl2 = 0x0E;
        }
        Ending_tline_cnt = 0;
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
        Ending_step_f = 0;
#else
        Ending_step_f = 1;
#endif
        break;

    case 12:
        if ((G.Padd1 & PAD_START) != 0 && Ending_tline_cnt >= 181 && Ending_step_f == 1)
        {
            Ending_tline_cnt = 341;
        }
        if (Ending_tline_cnt == 40 && Ending_step_f == 0)
        {
            Ending_result_flg_set(0x4000000, 1, 0);
            Ending_step_f = 1;
            Ending_tline_cnt = 0;
        }
        if (Ending_tline_cnt < 341)
        {
            break;
        }
        Ending_result_flg_set(0x4000000, 0, 0);
        Ending_state_flg_0 |= 0x2008;
        Ending_fade_in();
        Ending_disp_mode_tbl2 = 0x0D;
        Ending_tline_cnt = 0;
        break;

    case 13:
        if (Ending_tline_cnt != 60)
        {
            break;
        }
        memcpy16(&G.SaveData.Game_play_time, (ULONG*)&Ending_save_copy_0, sizeof(SAVE_COPY));
        G.System_flg = G.System_flg | (SYS_TIMER | SYS_TOFU_SURVIVOR);
        Ending_next_set();
        G.System_flg &= ~SYS_SAVE_GAME;
        Task_lexecute(1, 1);
        Task_sleep(1);
        Ending_disp_mode_tbl2 = 0x0E;
        G.System_flg &= ~SYS_TIMER;
        G.System_flg &= ~SYS_TOFU_SURVIVOR;
        Ending_tline_cnt = 0;
        break;

    case 14:
        if ((Ending_state_flg_0 & 0x400) == 0)
        {
            Ending_exit();
            break;
        }
        Ending_tim_load(3);
        Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
        Ending_state_flg_0 |= 0x800;
        Ending_fade_out();
        Snd_bgm_ctr(BGM_CTR(BGM_SUB1, BGM_START));
        Ending_disp_mode_tbl2 = 0x0F;
        Ending_tline_cnt = 0;
        Ending_step_f = 0;
        break;

    case 15:
        if (Ending_tline_cnt == 40 && Ending_step_f == 0)
        {
            Ending_result_flg_set(0x8000000, 5, 0);
        }
        if (Ending_tline_cnt == 60)
        {
            Ending_result_flg_set(0x20000000, 1, 0);
        }
        if (Ending_tline_cnt == 240)
        {
            Ending_result_flg_set(0x28000000, 0, 0);
            Ending_result_flg_set(0x10000000, 5, 0);
        }
        if (Ending_tline_cnt == 260)
        {
            Ending_result_flg_set(0x40000000, 1, 0);
        }
        if (Ending_tline_cnt < 441)
        {
            break;
        }
        Ending_result_flg_set(0x40000000, 0, 0);
        Ending_state_flg_0 |= 0x2008;
        Ending_fade_in();
        Ending_disp_mode_tbl2 = 0x10;
        Ending_tline_cnt = 0;
        break;

    case 16:
        if (Ending_tline_cnt == 30)
        {
            Ending_result_flg_set(0x50000000, 0, 0);
            Ending_exit();
        }
        break;

    case 17:
        if (Fade_rtn != 0)
        {
            break;
        }
        *(USHORT*)bgm_ctr = 0xFF30;
        pBgm = bgm_ctr;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        Snd_bgm_ctr(BGM_CTR(BGM_MAIN, BGM_START));
        Ending_fade_out();
        Ending_scrl_spd = 0x00101010;
        Ending_disp_mode_tbl2 = 0x12;
        Ending_tline_cnt = 0;
        break;

    case 18:
        if (Ending_tline_cnt == 180)
        {
            Ending_result_flg_set(1, 5, 0);
        }
        if (Ending_tline_cnt == 200)
        {
            Ending_result_flg_set(4, 1, 0);
        }
        if (Ending_tline_cnt == 500)
        {
            Ending_result_flg_set(4, 0, 0);
            Ending_state_flg_0 |= 0x2008;
            Ending_fade_in();
        }
        if (Ending_tline_cnt == 640)
        {
            Ending_result_flg_set(2, 5, 0);
        }
        if (Ending_tline_cnt == 660)
        {
            Ending_result_flg_set(8, 1, 0);
        }
        if (Ending_tline_cnt == 1060)
        {
            Ending_result_flg_set(8, 0, 0);
            Ending_state_flg_0 |= 0x2008;
            Ending_fade_in();
            Snd_bgm_fade_ON(0xB4, 0x18);
        }
        if (Ending_tline_cnt != 1200)
        {
            break;
        }
        Ending_tim_load((G.System_flg & SYS_TOFU_SURVIVOR) != 0 ? 6 : 5);
        Ending_fade_set(0, 0, RGB(0, 0, 0), NULL);
        Ending_state_flg_0 |= 0x800;
        Ending_fade_out();
        *(USHORT*)bgm_ctr = 0xFF2A;
        pBgm = bgm_ctr;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        Snd_bgm_ctr(BGM_CTR(BGM_MAIN, BGM_START));
        Ending_disp_mode_tbl2 = 0x13;
        Ending_tline_cnt = 0;
        Ending_step_f = 0;
        break;

    case 19:
        // before the page is up START jumps to count 480; once it has been up for 300 frames
        // START jumps to 1201, past the fade started at 1200, and while it is held the count is
        // reset to 1201 every frame
        if ((G.Padd1 & PAD_START) != 0)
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
            Ending_result_rec_tbl[Ending_rank_sel_0 + END_REC_RANK].flg = 5;
            Ending_result_rec_tbl[END_REC_LEON_A].flg = 0;
            Ending_result_rec_tbl[END_REC_CLAIRE_A].flg = 0;
            Ending_result_rec_tbl[END_REC_LEON_B].flg = 0;
            Ending_result_rec_tbl[END_REC_CLAIRE_B].flg = 0;
            Ending_result_flg_set(0x1E000, 5, 0);
            if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
            {
                Ending_result_rec_tbl[END_REC_HUNK].flg = 0;
                Ending_result_rec_tbl[END_REC_TOFU].flg = 5;
            }
            else
            {
                Ending_result_rec_tbl[END_REC_HUNK].flg = 5;
                Ending_result_rec_tbl[END_REC_TOFU].flg = 0;
            }
            Ending_scrl_spd = 0x00101010;
            Ending_step_f = 1;
            Ending_tline_cnt = 0;
        }
        if (Ending_tline_cnt == 1200)
        {
            Snd_bgm_fade_ON(0xB4, 0x18);
            Ending_state_flg_0 |= 0x2008;
            Ending_fade_in();
        }
        if (Ending_tline_cnt >= 1301)
        {
            Ending_exit();
        }
        break;

    case 20:
        if ((G.Padd1 & PAD_START) != 0 && Ending_tline_cnt >= 181 && Ending_step_f == 1)
        {
            Ending_tline_cnt = 341;
        }
        if (Ending_tline_cnt == 40 && Ending_step_f == 0)
        {
            Ending_result_flg_set(0x2000000, 1, 0);
            Ending_step_f = 1;
        }
        if (Ending_tline_cnt < 341)
        {
            break;
        }
        Ending_result_flg_set(0x2000000, 0, 0);
        Ending_state_flg_0 |= 0x2008;
        Ending_fade_in();
        Ending_disp_mode_tbl2 = 0x15;
        Ending_tline_cnt = 0;
        break;

    case 21:
        if (Ending_tline_cnt != 60)
        {
            break;
        }
        memcpy16(&G.SaveData.Game_play_time, (ULONG*)&Ending_save_copy_0, sizeof(SAVE_COPY));
        G.Status_flg |= STAT_EX_SAVE;
        G.System_flg |= SYS_EX_BATTLE;
        Ending_next_set();
        G.System_flg &= ~SYS_SAVE_GAME;
        Task_lexecute(1, 1);
        Task_sleep(1);
        Ending_disp_mode_tbl2 = 8;
        G.Status_flg &= ~STAT_EX_SAVE;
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
    UCHAR ot_idx;       // this record's ordering-table layer (pRec->ot)
    UCHAR ch_idx;       // current glyph id from the row's index stream
    USHORT y_pos;       // this record's draw y, the same for all its glyphs
    USHORT x_end;       // current glyph's bottom-right screen x
    USHORT y_end;       // current glyph's bottom-right screen y
    UCHAR u_end;        // current glyph's bottom-right texel u
    UCHAR v_end;        // current glyph's bottom-right texel v
    POLY_FT4* p;        // next primitive slot (Ending_packet_ptr)
    UINT row_no;        // row index reached while scanning Ending_glyph_idx_tbl's 0xFF separators
    INT scroll_pos;     // pRec->colour after a fade step, tested against the end thresholds
    INT col_word;       // primitive colour (RGBC), built from the fade state
    INT rem_cnt;        // remaining result records to draw (starts at 0x21)
    USHORT x_pos;       // this record's draw x, advances per glyph width
    ENDING_RESULT* pRec;    // walking result-record pointer
    OP_MOJI_TBL* pGlyph;       // current glyph's metrics (Ending_glyph_Tbl[ch_idx])
    UCHAR* pIdx;        // walking cursor into this row's glyph-index stream
    UCHAR row_val;      // this record's row number (pRec->row)
    UCHAR tpage_ofs;    // tpage offset added to each glyph's tpage word

    pRec = Ending_result_rec_tbl;
    tpage_ofs = 0x80;
    Ending_packet_ptr = Ending_ft4_l[G.Cbuf_id];
    rem_cnt = 0x21;
    do
    {
        rem_cnt = rem_cnt + -1;
#ifndef LOCALE_JA_JP
        if ((pRec->attr & 0x20) != 0)
        {
            pRec->flg = 0;
        }
#endif
        if ((pRec->flg & 1) != 0)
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
            col_word = 0x2C000000;
            if ((pRec->flg & 8) != 0)
            {
                col_word = 0x2E000000;
                pRec->colour -= Ending_scrl_spd;
                scroll_pos = pRec->colour;
                if (0x80807F < scroll_pos)
                {
                    pRec->flg = 0;
                    pRec->colour = 0;
                }
            }
            if ((pRec->flg & 4) != 0)
            {
                col_word = 0x2E000000;
                pRec->colour += Ending_scrl_spd;
                scroll_pos = pRec->colour;
                if (0xF0F0EF < scroll_pos)
                {
                    pRec->flg = pRec->flg & 0xFB;
                    pRec->colour = 0x808080;
                    col_word = 0x2C000000;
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
    if ((Ending_result_rec_tbl[END_REC_CONGRATS].flg & 1) != 0)
    {
        Ending_draw_rank();
    }
    return;
}

static VOID Ending_draw_rank(VOID)
{
    POLY_FT4* p;            // next primitive slot (Ending_packet_ptr)
    UINT col_code;          // primitive colour (RGBC), built from the congrats record's fade state
    OP_MOJI_TBL* pGlyph;   // current time/save-count glyph metrics
    INT dig_idx;            // Ending_time_dgt_0 index, counts down from 9
    USHORT x_end;           // current glyph's bottom-right screen x
    USHORT y_end;           // current glyph's bottom-right screen y
    UCHAR u_end;            // current glyph's bottom-right texel u
    UCHAR v_end;            // current glyph's bottom-right texel v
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

    col_code = Ending_result_rec_tbl[END_REC_CONGRATS].colour;
    col_code |= (Ending_result_rec_tbl[END_REC_CONGRATS].flg & 0xC) != 0 ? 0x2E000000 : 0x2C000000;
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
    ENDING_RESULT* pRec;    // walking result-record pointer
    UINT slot_no;               // result-record index, tested against Slot_mask's bits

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
            pRec->flg = 0;
        }
#ifndef LOCALE_JA_JP
        if ((pRec->attr & 0x20) != 0)
        {
            pRec->flg = 0;
        }
#endif
        slot_no++;
        pRec++;
    } while (slot_no < 0x1F);
    return;
}

static VOID Ending_score_set(VOID)
{
    USHORT rank_thr[5] =
    {
        0x010D,   // 0 //
        0x00C7,   // 1 //
        0x0090,   // 2 //
        0x0063,   // 3 //
        0x0000    // 4 //
    };
    ULONG Time;     // clear time in 1/60 s: play time, or Count_down_timer * 60 in the special run
    ULONG t;        // time scratch, then the threshold stepped up and compared against Time
    ULONG n;        // reused bucket/rank index, result of each threshold walk below
    USHORT rank_idx;    // final rank (copy of n), tested for the reward item B check
    INT ret_val;        // Ending_item_ck's result
    ULONG flg_res;      // Flg_ck's result, reused per zapping/item flag test below

    if ((G.Status_flg & STAT_SPECIAL_RUN) != 0)
    {
        t = Time = G.SaveData.Count_down_timer * 0x3C;
    }
    else
    {
        t = Time = G.SaveData.Game_play_time + VSync(-1) - G.Game_time_offset;
    }
    // ' ' is 32, the glyph for '9', and 28 is the glyph for '5': past 198:59:59 the display
    // reads 99:59:59, and an hour count of 99 or more reads 99. The save count is cut to its
    // low byte first; 99 reads when that byte is 99 or more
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
    if ((G.Status_flg & STAT_SPECIAL_RUN) != 0)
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
    if ((G.Status_flg & STAT_INF_AMMO) != 0)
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
    n = 0; // walks rank_thr[] to find the first threshold the score total reaches
    while (Ending_rank_sel_0 < rank_thr[n])
    {
        n++;
    }
    Ending_rank_sel_0 = rank_idx = n;
    if ((G.Status_flg & STAT_EASY_MODE) != 0)
    {
        return;
    }
    if ((Ending_score_time_sts == 100) && (rank_idx < 2))
    {
        ret_val = Ending_item_ck(ITEM_17);
        if (ret_val == 0)
        {
            Ending_result_rec_tbl[END_REC_ITEM_B].colour = 0x808080;
            Ending_state_flg_0 |= 0xA0;
        }
        else
        {
            Ending_result_rec_tbl[END_REC_ITEM_B].colour = 0;
            Ending_state_flg_0 |= 0x20;
        }
    }
    else
    {
        ret_val = Ending_item_ck(ITEM_17);
        if (ret_val != 0)
        {
            Ending_result_rec_tbl[END_REC_ITEM_B].colour = 0;
            Ending_state_flg_0 |= 0x20;
        }
    }
    if ((G.Status_flg & STAT_SCENARIO_B) != 0)
    {
        if ((Ending_score_item_pos == 100) && (Ending_rank_sel_0 < 2))
        {
            ret_val = Ending_item_ck(ITEM_15);
            if (ret_val == 0)
            {
                Ending_result_rec_tbl[END_REC_ITEM_A].colour = 0x808080;
                Ending_state_flg_0 |= 0x90;
            }
            else
            {
                Ending_result_rec_tbl[END_REC_ITEM_A].colour = 0;
                Ending_state_flg_0 |= 0x10;
            }
        }
        else
        {
            ret_val = Ending_item_ck(ITEM_15);
            if (ret_val != 0)
            {
                Ending_result_rec_tbl[END_REC_ITEM_A].colour = 0;
                Ending_state_flg_0 |= 0x10;
            }
        }
        if ((Ending_score_lif0 == 100) && (Ending_rank_sel_0 < 2))
        {
            ret_val = Ending_item_ck(ITEM_18);
            if (ret_val == 0)
            {
                Ending_result_rec_tbl[END_REC_ITEM_C].colour = 0x808080;
                Ending_state_flg_0 |= 0xC0;
            }
            else
            {
                Ending_result_rec_tbl[END_REC_ITEM_C].colour = 0;
                Ending_state_flg_0 |= 0x40;
            }
        }
        else
        {
            ret_val = Ending_item_ck(ITEM_18);
            if (ret_val != 0)
            {
                Ending_result_rec_tbl[END_REC_ITEM_C].colour = 0;
                Ending_state_flg_0 |= 0x40;
            }
        }
        flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_19);
        if (flg_res != 0)
        {
            flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_20);
            if ((flg_res == 0) && (1 < Ending_save_copy_0.Dummy1[0]))
            {
                Flg_on(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_20);
                Ending_state_flg_0 |= 0x200;
            }
        }
        else
        {
            if (Ending_rank_sel_0 == 0)
            {
                Flg_on(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_19);
                Ending_state_flg_0 |= 0x100;
            }
        }
        flg_res = Flg_ck(Ending_save_copy_0.Item_flg, 0x9C);
        if ((flg_res == 0) && (flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_18), flg_res != 0))
        {
            Ending_state_flg_0 |= 0x400;
        }
        flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_21);
        if (flg_res == 0)
        {
            Flg_on(Ending_save_copy_0.Zapping_flg, ZAPPING_EVENT_21);
            Ending_state_flg_0 |= 0x10000;
        }
    }
    else
    {
        ret_val = Ending_item_ck(ITEM_15);
        if (ret_val != 0)
        {
            Ending_result_rec_tbl[END_REC_ITEM_A].colour = 0;
            Ending_state_flg_0 |= 0x10;
        }
        ret_val = Ending_item_ck(ITEM_18);
        if (ret_val != 0)
        {
            Ending_result_rec_tbl[END_REC_ITEM_C].colour = 0;
            Ending_state_flg_0 |= 0x40;
        }
        flg_res = Flg_ck(Ending_save_copy_0.Item_flg, 0x9C);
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
    INT idx;    // reused: Item_work scan index (11 slots), then Item_boxwork scan index (64 slots)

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
    BOOL ex_save;       // true when STAT_EX_SAVE is set on entry
    register GLOBAL* pG = &G;  // local alias for &G
    ULONG flg_res;      // STAT_EX_SAVE bit, tested to set ex_save; later Flg_ck results
    ULONG status;       // snapshot of G.Status_flg
    INT cnt;            // Extreme Battle record-reset loop counter, later the next item box slot
    // per-Dummy8[1]-case save-area id
    UCHAR save_area[6] =
    {
        AREA_15,   // 0 //
        AREA_16,   // 1 //
        AREA_15,   // 2 //
        AREA_16,   // 3 //
        AREA_17,   // 4 //
        AREA_18    // 5 //
    };

    status = G.Status_flg;
    flg_res = status & STAT_EX_SAVE;
    ex_save = flg_res != 0;
    if (ex_save)
    {
        G.Dummy8[1] = 5;
    }
    else if ((G.System_flg & SYS_TIMER) != 0)
    {
        G.Dummy8[1] = 4;
    }
    else if ((status & STAT_SCENARIO_B) != 0)
    {
        G.Dummy8[1] = 1;
        if ((status & STAT_PLAYER) != 0)
        {
            G.Dummy8[1] = 3;
        }
    }
    else
    {
        G.Dummy8[1] = 0;
        if ((status & STAT_PLAYER) != 0)
        {
            G.Dummy8[1] = 2;
        }
    }
    Ending_inittbl_load();
    if (ex_save)
    {
        cnt = 3;
        pG->SaveData.Sce_timer = 1;
        pG->ExData[2] = 1;
        pG->SaveData.Dummy[1] = 0;
        pG->ExData[1] = 0;
        do
        {
            cnt--;
            ((ENDING_SAVE_EX_VIEW*)pG)->Rec[cnt].Rank = 0;
            ((ENDING_SAVE_EX_VIEW*)pG)->Rec[cnt].Recorded = 0;
            ((ENDING_SAVE_EX_VIEW*)pG)->Rec[cnt].Time[0] = 0;
            ((ENDING_SAVE_EX_VIEW*)pG)->Rec[cnt].Time[1] = 0;
            ((ENDING_SAVE_EX_VIEW*)pG)->Rec[cnt].Time[2] = 0;
            ((ENDING_SAVE_EX_VIEW*)pG)->Run[cnt] = 0;
            *(USHORT*)&pG->ExData[4 + cnt * 16] = 0;
            *(USHORT*)&pG->ExData[6 + cnt * 16] = 0;
            *(ULONG*)&pG->ExData[8 + cnt * 16] = 0;
            *(ULONG*)&pG->ExData[12 + cnt * 16] = 0;
            *(ULONG*)&pG->ExData[16 + cnt * 16] = 0;
            *(ULONG*)&pG->ExData[52 + cnt * 4] = 0;
        } while (cnt != 0);
        pG->Player.Id = 16;
        pG->SaveData.Pl_id = 16;
        pG->ExData[3] = 16;
    }
    else
    {
        if ((G.System_flg & SYS_TIMER) != 0)
        {
            pG->SaveData.Stage_no = 2;
            pG->SaveData.Room_no = 4;
            pG->Next_cut_no = 3;
            pG->SaveData.Cut_no = 3;
            pG->Player.Pos_x = -0x1CFF;
            pG->Player.Pos_y = 0;
            pG->Player.Pos_z = -0x5FAC;
            pG->Player.Cdir_y = 0x800;
            if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
            {
                pG->Player.Id = 13;
                pG->SaveData.Pl_id = 13;
                pG->SaveData.Pl_life = 400;
                pG->Player.Life = 400;
                pG->SaveData.Dummy[0] = 400;
            }
            else
            {
                pG->Player.Id = 12;
                pG->SaveData.Pl_id = 12;
                pG->SaveData.Pl_life = 200;
                pG->Player.Life = 200;
                pG->SaveData.Dummy[0] = 200;
            }
        }
        else
        {
            // Next_cut_no/Cut_no/Pos_y/Cdir_y stay duplicated in both arms for code generation;
            // each arm ends with its own literal Cdir_y store.
            if ((G.Status_flg & STAT_SCENARIO_B) != 0)
            {
                pG->SaveData.Room_no = 4;
                pG->Player.Pos_x = -0x4600;
                pG->Player.Pos_z = -0x54DA;
                pG->SaveData.Stage_no = 0;
                pG->Next_cut_no = 0;
                pG->SaveData.Cut_no = 0;
                pG->Player.Pos_y = 0;
                pG->Player.Cdir_y = 400;
            }
            else
            {
                pG->Player.Pos_x = 0x4972;
                pG->Player.Pos_z = -0xC5C;
                pG->SaveData.Stage_no = 0;
                pG->SaveData.Room_no = 0;
                pG->Next_cut_no = 0;
                pG->SaveData.Cut_no = 0;
                pG->Player.Pos_y = 0;
                pG->Player.Cdir_y = 0x800;
            }
            pG->Player.Id = 0;
            pG->SaveData.Pl_id = 0;
            if ((G.Status_flg & STAT_PLAYER) != 0)
            {
                pG->Player.Id = 1;
                pG->SaveData.Pl_id = 1;
            }
            pG->SaveData.Pl_life = 200;
            pG->Player.Life = 200;
            pG->SaveData.Dummy[0] = 200;
            pG->SaveData.Dummy1[1] = 0;
        }
    }
    Status_init();
    Status_init_m();
    pG->SaveData.Game_play_time = 0;
    pG->SaveData.Max_item_num = 8;
    pG->SaveData.Stereo = pG->Sound_mode;
    pG->SaveData.Save_area = save_area[(UINT)G.Dummy8[1]];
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
    if ((G.System_flg & SYS_TIMER) != 0)
    {
        Flg_on(&pG->Status_flg, STAT_SPECIAL_RUN_NO);
        Flg_on(&pG->SaveData.Status_bak, STAT_SPECIAL_RUN_NO);
    }
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        Flg_on(&pG->Status_flg, STAT_SPECIAL_RUN_NO);
        Flg_on(&pG->SaveData.Status_bak, STAT_SPECIAL_RUN_NO);
    }
    if (ex_save)
    {
        Flg_on(&pG->Status_flg, STAT_EX_SAVE_NO);
        Flg_on(&pG->SaveData.Status_bak, STAT_EX_SAVE_NO);
    }
    pG->SaveData.Cure_cnt = 0;
    pG->SaveData.Save_cnt = 0xFFFF;
    if (((G.System_flg & SYS_TIMER) == 0) && ((G.Status_flg & STAT_EX_SAVE) == 0))
    {
        pG->SaveData.Zonbi_cnt = Ending_save_copy_0.Zonbi_cnt;
        if ((G.Status_flg & STAT_SCENARIO_B) != 0)
        {
            pG->SaveData.Front_play_time = 0;
            pG->SaveData.Dummy1[0] = Ending_save_copy_0.Dummy1[0];
            pG->SaveData.Zapping_flg[0] = Ending_save_copy_0.Zapping_flg[0];
            pG->SaveData.Zapping_flg[1] = Ending_save_copy_0.Zapping_flg[1];
        }
        else
        {
            pG->SaveData.Front_play_time = 0;
            pG->SaveData.Dummy1[0] = Ending_save_copy_0.Dummy1[0] + 1;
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
        if ((Ending_state_flg_0 & 0x10) != 0)
        {
            cnt = 3;
            pG->SaveData.Item_boxwork[2].Id = ITEM_15;
            pG->SaveData.Item_boxwork[2].Num = 0xFF;
            pG->SaveData.Item_boxwork[2].Size = 1;
        }
        if ((Ending_state_flg_0 & 0x20) != 0)
        {
            pG->SaveData.Item_boxwork[cnt].Id = ITEM_17;
            pG->SaveData.Item_boxwork[cnt].Num = 0xFF;
            pG->SaveData.Item_boxwork[cnt].Size = 1;
            cnt++;
        }
        if ((Ending_state_flg_0 & 0x40) != 0)
        {
            Flg_on(&pG->SaveData.Weapon_mugen, ITEM_18);
            pG->SaveData.Item_boxwork[cnt].Id = ITEM_18;
            pG->SaveData.Item_boxwork[cnt].Num = 1;
            pG->SaveData.Item_boxwork[cnt].Size = 1;
        }
    }
    return;
}

static VOID Ending_inittbl_load(VOID)
{
    ULONG* pInit_buf;   // loaded init-table buffer (array of SAVE_DATA, one per Dummy8[1] case)

    pInit_buf = (ULONG*)Ending_inittbl_area_0;
    Cd_read(INIT_TBL_DAT, pInit_buf, 1, (UCHAR*)"Init tbl");
    memcpy16((ULONG*)&G.SaveData, (ULONG*)&((SAVE_DATA*)pInit_buf)[(UINT)G.Dummy8[1]], sizeof(SAVE_DATA));
    return;
}

static VOID Ending_tim_load(UINT Tim_no)
{
    ULONG read_ret;     // Cd_read's result, compared with 0xFFFFFFFF

    read_ret = Cd_read((UINT)*(Ending_tim_sect_tbl + (Tim_no & 0xFF)), SCRL_BUF, 0, (UCHAR*)"END_TIM_LD");
    if (read_ret == 0xFFFFFFFF)
    {
        Ending_load_err_flag_0 |= 1;
    }
    return;
}

static VOID Ending_fade_set(INT Fade_no, USHORT Ctrl, UINT Col, ULONG* pPos)
{
    FADE* pFade;        // this fade slot (&Main.Fade[Fade_no])
    UCHAR fade_code;    // this fade's tile code, from T[0]
    ULONG rect_wh;       // packed rect size (h<<16 | w), shared by both tiles
    UINT col_word;       // primitive colour (Col with fade_code in the top byte)

    // FADE fields: Kido; T[0]/T[1] are TILE records (r0 colour word, x0/y0 position, w/h size).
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
        rect_wh = 0xF00140;   // packed screen rect: h=0xF0 (240) << 16 | w=0x140 (320)
        *(ULONG*)&pFade->T[0].x0 = 0;
        *(ULONG*)&pFade->T[0].w = 0xF00140;
        *(ULONG*)&pFade->T[1].x0 = 0;
    }
    *(ULONG*)&pFade->T[1].w = rect_wh;
    return;
}

static VOID Ending_timeline(VOID)
{
    USHORT wait_cnt;    // frames to wait after the initial setup (90)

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
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 0);
        wait_cnt = 90;
        do
        {
            wait_cnt--;
            Task_sleep(1);
        } while (wait_cnt != 0);
    }
    if (Ending_tline_cnt == 0x92)
    {
        Ending_stat_flg_set(3, 1, 0);
    }
    if (Ending_tline_cnt == 0x11E)
    {
        Ending_stat_flg_set(3, 0, 0);
    }
    if (Ending_tline_cnt == 0x134)
    {
        Ending_stat_flg_set(0xC, 1, 0);
    }
    if (Ending_tline_cnt == 0x2A9)
    {
        Ending_stat_flg_set(0xC, 0, 0);
    }
    if (Ending_tline_cnt == 0x2C1)
    {
        Ending_stat_flg_set(0x30, 1, 0);
    }
    if (Ending_tline_cnt == 0x4B0)
    {
        Ending_stat_flg_set(0x30, 0, 0);
    }
    if ((Ending_tline_cnt == 0x4DB) && (G.SaveData.Sce_timer == 3))
    {
        Ending_tim_load(7);
        Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    }
    if (Ending_tline_cnt == 0x4DF)
    {
        Ending_stat_flg_set(0xC0, 1, 0);
    }
    if (Ending_tline_cnt == 0x663)
    {
        Ending_stat_flg_set(0xC0, 0, 0);
    }
    if (Ending_tline_cnt == 0x679)
    {
        Ending_stat_flg_set(0x300, 1, 0);
    }
    if (Ending_tline_cnt == 0x7F4)
    {
        Ending_stat_flg_set(0x300, 0, 0);
    }
    Ending_tline_cnt++;
    return;
}

static VOID Ending_main(VOID)
{
    ULONG Se;   // sound-effect code for a newly typed character
top:
    {
        while (1)
        {
            Ending_timeline();
            Ending_fade_of_y += Ending_scroll_step_0;
            Fade_adjust(0, (INT)Ending_fade_of_y, RGB(0, 0, 0), NULL);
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
                        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x23, SE_2D), NULL);
                        Ending_msg_state_tbl0 = 2;
                    }
                    break;
                }
                Memcpy(Ending_msg_line_work, Ending_msg_row_tbl[Ending_msg_line0 + Ending_msg_col_base_a0], Ending_msg_col_0 + 1);
                Ending_msg_line_work[Ending_msg_col_0 + 1] = 0xFE;
                Mess_print(0x3C, Ending_msg_line0 * 0xD + 0x20, Ending_msg_line_work, MOJI_PROPORTIONAL | MOJI_COL(PRINT_DARK_GREY) | MOJI_PRI(4));
                if (Ending_type_cnt_type == 0)
                {
                    Se = SE_STAD(SE_BANK_ROOM, 0x24, SE_2D);
                    if (Ending_msg_line_work[Ending_msg_col_0] != 0)
                    {
                        Se = SE_STAD(SE_BANK_ROOM, 0x22, SE_2D);
                    }
                    Snd_se_stad(Se, NULL);
                    if (Ending_type_cnt_type == 0)
                    {
                        Ending_msg_line_work[Ending_msg_col_0] = 0xFE;
                    }
                }
                Mess_print(0x3C, Ending_msg_line0 * 0xD + 0x20, Ending_msg_line_work, MOJI_PROPORTIONAL | MOJI_PRI(2));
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
                            Ending_scroll_step_0 = 0x80;
                        }
                        else
                        {
                            Ending_scroll_step_0 = 0x400;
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
                        Mess_print(0x3C, Ending_msg_draw_i * 0xD + 0x20, Ending_msg_row_tbl[Ending_msg_draw_i + Ending_msg_col_base_a0], MOJI_PROPORTIONAL | MOJI_PRI(2));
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
            Fade_set(FADE_ATTR(3, FADE_BLEND_SUB), -0x100, FADE_MASK_RGB, 0xB);
        }
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 0);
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
    LONG rem_cnt;               // remaining status records to draw (starts at 0xC)
    ENDING_STAT_REC* pStat;     // walking status-record pointer
    POLY_FT4* pPrim;            // next primitive slot
    PAGE_SPR* pGlyph;  // current record's glyph metrics
    SHORT x_pos;                // this record's draw x
    SHORT y_pos;                // this record's draw y
    SHORT x_end;                // glyph's bottom-right screen x
    SHORT y_end;                // glyph's bottom-right screen y
    UCHAR u_end;                 // glyph's bottom-right texel u
    UCHAR v_end;                 // glyph's bottom-right texel v

    rem_cnt = 0xC;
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
            *(ULONG*)&pPrim->r0 = 0x2E808080;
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
    UCHAR* pFlg;        // walking pointer to each status record's Flg byte
    UINT slot_no;       // status-record index, tested against Slot_mask's bits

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

