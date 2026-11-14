/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ENDING.C
 */

#include "DEF\TYPES.H"
#include <ASM.H>
#include <LIBCD.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <LIBSPU.H>
#include <MALLOC.H>
#include <STDLIB.H>
#include <STRINGS.H>
#include "MAIN.H"
#include "SLD.H"
#include "ENDING.H"
#include "CD.H"
#include "CONFIG.H"
#include "DEF\CONTROLLER.H"
#include "ESP_R.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "PAD.H"
#include "ROOM.H"
#include "SCE1.H"
#include "SND.H"
#include "STATUS.H"
#include "ST_SUB00.H"
#include "SUB.H"
#include "DOOR.H"
#include "GAME.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"

UCHAR Ending_inittbl_area_0[0x2D90];     // INIT_TBL.DAT load area
POLY_FT4 Ending_ft4_l[2][200];           // flat-shaded quad primitive pool
// Copy of the save block, typed as SAVE_COPY (ENDING.H) and accessed through its
// named fields directly at every use site below, instead of raw-array byte-offset
// arithmetic over a ULONG[0x598/4].
SAVE_COPY Ending_save_copy_0;
// Fixed load area used by Ending_init for END00.TIM (0x41020 bytes, the largest load; END19.TIM
// is 0x8040) and then ROOM800.SND (0x9C4C bytes, over the same start). The later END1x.TIM and
// INIT_TBL.DAT loads go to Bg_img_buf and Ending_inittbl_area_0. Every reference to this area is
// the literal pointer cast (UCHAR*)0x8012A000, so no named global is declared for it here.

// Glyph/record tables used by Ending_draw_score, Ending_draw_rank, Ending_moji_draw.
// Ending message text: one packed array, each line a run of font codes ending at the 0xFE
// terminator and followed by a 0x00 byte (Ending_main copies a line up to the 0xFE). The 0x00
// bytes inside a line are word breaks. Line offsets are in Ending_msg_ofs_tbl; Ending_msg_row_tbl
// points at the lines.
UCHAR Ending_msg_text[335] =
{
    0x29, 0x45, 0x4F, 0x4F, 0x45, 0x4B, 0x4A, 0x00, 0x3F, 0x4B, 0x49, 0x4C, 0x48, 0x41, 0x50, 0x41,
    0x1A, 0x1A, 0xFE, 0x00, 0x30, 0x44, 0x3D, 0x4A, 0x47, 0x4F, 0x00, 0x50, 0x4B, 0x00, 0x55, 0x4B,
    0x51, 0x4E, 0x00, 0x41, 0x42, 0x42, 0x4B, 0x4E, 0x50, 0x4F, 0x18, 0xFE, 0x00, 0x50, 0x44, 0x41,
    0x00, 0x44, 0x3D, 0x56, 0x3D, 0x4E, 0x40, 0x4B, 0x51, 0x4F, 0x00, 0x52, 0x45, 0x4E, 0x51, 0x4F,
    0xFE, 0x00, 0x44, 0x3D, 0x4F, 0x00, 0x3E, 0x41, 0x41, 0x4A, 0x00, 0x41, 0x4E, 0x3D, 0x40, 0x45,
    0x3F, 0x3D, 0x50, 0x41, 0x40, 0xFE, 0x00, 0x42, 0x4E, 0x4B, 0x49, 0x00, 0x4B, 0x51, 0x4E, 0x00,
    0x53, 0x4B, 0x4E, 0x48, 0x40, 0x01, 0xFE, 0x00, 0x1D, 0x48, 0x48, 0x00, 0x4B, 0x42, 0x00, 0x44,
    0x51, 0x49, 0x3D, 0x4A, 0x45, 0x50, 0x55, 0x00, 0x44, 0x3D, 0x4F, 0xFE, 0x00, 0x3E, 0x41, 0x41,
    0x4A, 0x00, 0x4F, 0x3D, 0x52, 0x41, 0x40, 0x00, 0x42, 0x4E, 0x4B, 0x49, 0xFE, 0x00, 0x50, 0x44,
    0x41, 0x00, 0x50, 0x41, 0x4E, 0x4E, 0x4B, 0x4E, 0x00, 0x4B, 0x42, 0x00, 0x50, 0x44, 0x45, 0x4F,
    0xFE, 0x00, 0x1E, 0x45, 0x4B, 0x00, 0x24, 0x3D, 0x56, 0x3D, 0x4E, 0x40, 0x01, 0xFE, 0x00, 0x2F,
    0x50, 0x4B, 0x4E, 0x45, 0x41, 0x4F, 0x00, 0x53, 0x45, 0x48, 0x48, 0x00, 0x3E, 0x41, 0xFE, 0x00,
    0x50, 0x4B, 0x48, 0x40, 0x00, 0x42, 0x4B, 0x4E, 0x00, 0x43, 0x41, 0x4A, 0x41, 0x4E, 0x3D, 0x50,
    0x45, 0x4B, 0x4A, 0x4F, 0x00, 0x50, 0x4B, 0xFE, 0x00, 0x3F, 0x4B, 0x49, 0x41, 0x00, 0x3D, 0x3E,
    0x4B, 0x51, 0x50, 0x00, 0x55, 0x4B, 0x51, 0x4E, 0x00, 0x43, 0x4E, 0x41, 0x3D, 0x50, 0xFE, 0x00,
    0x3D, 0x3F, 0x44, 0x45, 0x41, 0x52, 0x41, 0x49, 0x41, 0x4A, 0x50, 0xFE, 0x00, 0x4B, 0x42, 0x00,
    0x4F, 0x45, 0x4A, 0x43, 0x48, 0x41, 0x44, 0x3D, 0x4A, 0x40, 0x41, 0x40, 0x48, 0x55, 0xFE, 0x00,
    0x4B, 0x52, 0x41, 0x4E, 0x3F, 0x4B, 0x49, 0x45, 0x4A, 0x43, 0x00, 0x3D, 0x48, 0x48, 0x00, 0x3D,
    0x40, 0x52, 0x41, 0x4E, 0x4F, 0x45, 0x50, 0x55, 0x01, 0xFE, 0x00, 0x00, 0x1F, 0x2B, 0x2A, 0x23,
    0x2E, 0x1D, 0x30, 0x31, 0x28, 0x1D, 0x30, 0x25, 0x2B, 0x2A, 0x2F, 0xFE, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x21, 0x2E, 0x2B, 0x1A, 0x1A, 0xFE, 0x00, 0x00,
};

// Offset of each of the 17 lines in Ending_msg_text; unreferenced outside this file.
USHORT Ending_msg_ofs_tbl[17] =
{
    0x0000, 0x0014, 0x002D, 0x0042, 0x0057, 0x0068, 0x007D, 0x008E, 0x00A2,
    0x00AF, 0x00C0, 0x00D9, 0x00F0, 0x00FD, 0x0110, 0x012B, 0x013D,
};

// Fade dispatch table, indexed by Ending_fade_flg_0.
VOID* Ending_fade_tbl[4] =
{
    (VOID*)Ending_fade_out, // 0 //
    (VOID*)Ending_fade_unk, // 1 //
    (VOID*)Ending_fade_in,  // 2 //
    (VOID*)Ending_exit,     // 3 //
};

// The lone terminator used for the blank message lines.
UCHAR Ending_msg_row_fe[1] =
{
    0xFE
};

// 14 glyph records of the stat screen. Ending_moji_draw reads record n at
// offset n * 10 (byte fields +0/+1, halfword +2, byte fields +4..+9).
typedef struct
{
    UCHAR Tpage;   // +0, low four bits are the tpage number
    UCHAR Clut_x;  // +1, CLUT x in 16-pixel units
    USHORT Clut_y; // +2
    UCHAR U;       // +4
    UCHAR V;       // +5
    UCHAR Uw;      // +6, texture width
    UCHAR Vh;      // +7, texture height
    UCHAR W;       // +8, screen width
    UCHAR H;       // +9, screen height
} ENDING_STAT_GLYPH;
ENDING_STAT_GLYPH Ending_stat_glyph_tbl[14] =
{
    { 0x0C, 0x00, 0x01F1, 0x00, 0x00, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x0C, 0x00, 0x01F1, 0x00, 0x20, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x0C, 0x00, 0x01F1, 0x00, 0x40, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x0C, 0x00, 0x01F1, 0x00, 0x60, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x0C, 0x00, 0x01F1, 0x00, 0x80, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x0C, 0x00, 0x01F1, 0x00, 0xA0, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x0E, 0x00, 0x01F3, 0x00, 0x00, 0x78, 0xB4, 0x50, 0x78 },
    { 0x0E, 0x00, 0x01F3, 0x03, 0x14, 0x78, 0xB4, 0x50, 0x78 },
    { 0x0E, 0x00, 0x01F3, 0x05, 0x1E, 0x78, 0xB4, 0x50, 0x78 },
    { 0x0E, 0x00, 0x01F3, 0x07, 0x00, 0x78, 0xB4, 0x50, 0x78 },
    { 0x0E, 0x00, 0x01F3, 0x00, 0x4B, 0x78, 0xB4, 0x50, 0x78 },
    { 0x0E, 0x00, 0x01F3, 0x05, 0x32, 0x78, 0xB4, 0x50, 0x78 },
    { 0x0E, 0x00, 0x01F3, 0x03, 0x28, 0x78, 0xB4, 0x50, 0x78 },
    { 0x0E, 0x00, 0x01F3, 0x07, 0x4B, 0x78, 0xB4, 0x50, 0x78 },
};

// 12 stat-display records of 8 bytes (0x60 bytes). Ending_moji_draw and
// Ending_stat_flg_set walk them through Ending_stat_work in steps of 8: byte +0 is the shown
// flag, byte +1 bit 0x20 disables the record, +3 is the glyph index, +4 and +6 the screen x
// and y. Byte +2 is never read.
typedef struct
{
    UCHAR Flg;    // +0
    UCHAR Opt;    // +1
    UCHAR Kind;   // +2, unread (0x02 in every record)
    UCHAR Glyph;  // +3, index into Ending_stat_glyph_tbl
    USHORT X;     // +4
    USHORT Y;     // +6
} ENDING_STAT_REC;
ENDING_STAT_REC Ending_stat_rec_tbl[12] =
{
    { 0x00, 0x20, 0x02, 0, 0x0020, 0x00B4 },
    { 0x00, 0x21, 0x02, 0, 0x0020, 0x00B4 },
    { 0x00, 0x20, 0x02, 1, 0x0020, 0x00B4 },
    { 0x00, 0x21, 0x02, 1, 0x0020, 0x00B4 },
    { 0x00, 0x20, 0x02, 2, 0x0020, 0x00B4 },
    { 0x00, 0x21, 0x02, 2, 0x0020, 0x00B4 },
    { 0x00, 0x20, 0x02, 3, 0x0020, 0x00B4 },
    { 0x00, 0x21, 0x02, 3, 0x0020, 0x00B4 },
    { 0x00, 0x20, 0x02, 4, 0x0020, 0x00B4 },
    { 0x00, 0x21, 0x02, 4, 0x0020, 0x00B4 },
    { 0x00, 0x20, 0x02, 5, 0x0020, 0x00B4 },
    { 0x00, 0x21, 0x02, 5, 0x0020, 0x00B4 },
};

// 22 row pointers in entry order; entries 1, 6, 17, 18 and 20 share Ending_msg_row_fe.
UCHAR* Ending_msg_row_tbl[22] =
{
    Ending_msg_text, Ending_msg_row_fe,
    Ending_msg_text + 0x14, Ending_msg_text + 0x2D,
    Ending_msg_text + 0x42, Ending_msg_text + 0x57,
    Ending_msg_row_fe, Ending_msg_text + 0x68,
    Ending_msg_text + 0x7D, Ending_msg_text + 0x8E,
    Ending_msg_text + 0xA2, Ending_msg_text + 0xAF,
    Ending_msg_text + 0xC0, Ending_msg_text + 0xD9,
    Ending_msg_text + 0xF0, Ending_msg_text + 0xFD,
    Ending_msg_text + 0x110, Ending_msg_row_fe,
    Ending_msg_row_fe, Ending_msg_text + 0x12B,
    Ending_msg_row_fe, Ending_msg_text + 0x13D
};
// Typing delay per message character. Indexed by Ending_msg_row_cnt in Ending_main.
UCHAR Ending_msg_char_cnt_tbl[300] =
{
    0x05, 0x03, 0x05, 0x05, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x05, 0x05, 0x03, 0x05, 0x03,
    0x06, 0x04, 0x05, 0x05, 0x03, 0x05, 0x05, 0x05, 0x0A, 0x05, 0x03, 0x0A, 0x05, 0x03, 0x03, 0x05,
    0x0A, 0x03, 0x05, 0x05, 0x03, 0x05, 0x05, 0x05, 0x04, 0x05, 0x05, 0x03, 0x0A, 0x05, 0x03, 0x05,
    0x03, 0x05, 0x05, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05, 0x03, 0x05, 0x0A,
    0x05, 0x03, 0x03, 0x05, 0x0A, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05,
    0x05, 0x03, 0x05, 0x0A, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x06, 0x03, 0x05,
    0x03, 0x0A, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05, 0x0A, 0x05, 0x03,
    0x05, 0x05, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x0A, 0x05, 0x05, 0x03, 0x05,
    0x05, 0x05, 0x03, 0x0A, 0x05, 0x03, 0x05, 0x05, 0x03, 0x05, 0x0A, 0x03, 0x05, 0x0A, 0x05, 0x05,
    0x03, 0x05, 0x05, 0x03, 0x03, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05, 0x06, 0x05, 0x05, 0x03,
    0x05, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05,
    0x0A, 0x05, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x03, 0x05, 0x05,
    0x0A, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x0A, 0x03, 0x05, 0x03, 0x03, 0x05, 0x0A, 0x05, 0x03,
    0x03, 0x05, 0x0A, 0x05, 0x05, 0x03, 0x03, 0x05, 0x03, 0x05, 0x05, 0x03, 0x03, 0x05, 0x03, 0x05,
    0x03, 0x05, 0x05, 0x03, 0x05, 0x0A, 0x05, 0x03, 0x05, 0x05, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05,
    0x03, 0x05, 0x05, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05, 0x03, 0x05, 0x03, 0x05, 0x05, 0x0A, 0x03,
    0x05, 0x03, 0x0A, 0x03, 0x05, 0x05, 0x03, 0x05, 0x05, 0x03, 0x05, 0x05, 0x06, 0x01, 0x05, 0x03,
    0x05, 0x05, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x03, 0x03, 0x05, 0x05, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x05, 0x03, 0x05, 0x03, 0x04, 0x03
};
// 16-byte word-aligned block: Ending_init copies SaveData.ExData3[8..19] into G.ExData[4..51]
// with three structure assignments.
typedef struct
{
    ULONG Word[4]; // one 16-byte ranking/run-time record, copied as a unit
} ENDING_EXDATA_COPY;

// G.SaveData.ExData3 from word 8 on: three 16-byte ranking records then three run times (the
// copy of G.ExData[4..63]). The view starts at G so that the field offsets stay constant.
typedef struct
{
    USHORT Head;     // non-zero once this ranking slot holds a recorded time
    SHORT Recorded;  // clear/recorded flag for the slot
    ULONG Time[3];   // recorded run time, one word per field
} ENDING_EX_REC;
typedef struct
{
    UCHAR Before[(INT)&((GLOBAL*)0)->SaveData.ExData3[8]]; // padding up to ExData3[8]
    ENDING_EX_REC Rec[3];                                   // the three ranking records
    ULONG Run[3];                                           // the three run-time words
} ENDING_SAVE_EX_VIEW;

// Glyph record (10 bytes) of Ending_glyph_Tbl, read by Ending_draw_score and Ending_draw_rank:
// halfword tpage, halfword clut, byte fields u/v/uw/vh/w/h. uw/vh are the texture width/height,
// w/h the screen width/height (equal except on the three reward images, glyphs 54..56).
// Natural alignment gives these offsets; sizeof is 10.
typedef struct
{
    USHORT tpage; // +0
    USHORT clut;  // +2
    UCHAR u;      // +4
    UCHAR v;      // +5
    UCHAR uw;     // +6
    UCHAR vh;     // +7
    UCHAR w;      // +8
    UCHAR h;      // +9
} ENDING_GLYPH;

// Result-screen record (12 bytes) of Ending_result_rec_tbl, walked by Ending_draw_score and
// Ending_result_flg_set:
//   flg     bit 0 draw, bit 2 colour fades in, bit 3 colour fades out.
//           Ending_result_flg_set stores Val (0, 1 or 5) and Ending_fade_unk stores 0 or 5 (draw + fade in).
//   attr    bit 0x20 keeps the record off (its flg is cleared every frame).
//   ot      ordering-table index, the quads go to G.pOt1 + ot.
//   row     row number in Ending_glyph_idx_tbl (the row starts after `row` 0xFF bytes).
//   x       screen x of the first glyph; each glyph advances it by its w.
//   y       screen y.
//   colour  RGB added to the POLY_FT4 code word. The fades step it by Ending_scrl_spd
//           and stop at 0 (faded out) or 0x808080 (faded in).
// Natural alignment gives these offsets (no padding); sizeof is 12, and the INT member keeps the
// array 4-aligned, so the halfword and word accesses are aligned.
typedef struct
{
    UCHAR flg;  // +0
    UCHAR attr; // +1
    UCHAR ot;   // +2
    UCHAR row;  // +3
    SHORT x;    // +4
    SHORT y;    // +6
    INT colour; // +8
} ENDING_RESULT_REC;

// Records of Ending_result_rec_tbl that the code addresses by number. The text of each record is its
// row in Ending_glyph_idx_tbl (see the table comments below).
#define END_REC_RANK      4    // records 4..8: rank letters "A".."E", record END_REC_RANK + Ending_rank_sel_0
#define END_REC_LEON_A    9    // "LEON A"
#define END_REC_CLAIRE_A  10   // "CLAIRE A"
#define END_REC_LEON_B    11   // "LEON B"
#define END_REC_CLAIRE_B  12   // "CLAIRE B"
#define END_REC_CONGRATS  13   /* "CONGRATULATIONS!!", first record of the result page (slot mask bits 13..17);
                                  its flg also gates Ending_draw_rank and its colour tints the time digits */
#define END_REC_ITEM_A    18   // reward image, glyph 54 (Ending_item_ck(15))
#define END_REC_ITEM_B    19   // reward image, glyph 55 (Ending_item_ck(17))
#define END_REC_ITEM_C    20   // reward image, glyph 56 (Ending_item_ck(18))
#define END_REC_HUNK      31   // "HUNK"
#define END_REC_TOFU      32   // "TOFU"

// Font and image glyphs of the result screen, 62 records; records 57..61 are not reached through
// Ending_glyph_idx_tbl. Ending_glyph_idx_tbl holds glyphs 0..56 (largest 0x38, row 29), and
// Ending_draw_rank reads glyphs 23..38 through the time digits (Ending_score_set stores
// digit + 23, 32, 28, 0x24 and 0x26). No code writes the index list, so nothing else can be drawn.
// The letters were decoded from the rows of Ending_glyph_idx_tbl, which spell words with one
// consistent map; the digits follow from Ending_score_set (glyph = digit + 23).
//      tpage   clut    u     v     uw    vh    w     h
ENDING_GLYPH Ending_glyph_Tbl[62] =
{
    { 0x000E, 0x79C0, 0x00, 0x00, 0x0D, 0x0E, 0x0D, 0x0E },   // 0 'A'
    { 0x000E, 0x79C0, 0x0F, 0x00, 0x0D, 0x0E, 0x0D, 0x0E },   // 1 'B'
    { 0x000E, 0x79C0, 0x1D, 0x00, 0x0D, 0x0E, 0x0D, 0x0E },   // 2 'C'
    { 0x000E, 0x79C0, 0x2B, 0x00, 0x0D, 0x0E, 0x0D, 0x0E },   // 3 'D'
    { 0x000E, 0x79C0, 0x3A, 0x00, 0x0B, 0x0E, 0x0B, 0x0E },   // 4 'E'
    { 0x000E, 0x79C0, 0x47, 0x00, 0x0B, 0x0E, 0x0B, 0x0E },   // 5 'F'
    { 0x000E, 0x79C0, 0x54, 0x00, 0x0E, 0x0E, 0x0E, 0x0E },   // 6 'G'
    { 0x000E, 0x79C0, 0x71, 0x20, 0x0C, 0x0E, 0x0C, 0x0E },   // 7 'H'
    { 0x000E, 0x79C0, 0x66, 0x00, 0x06, 0x0E, 0x06, 0x0E },   // 8 'I'
    { 0x000E, 0x79C0, 0x70, 0x00, 0x0D, 0x0E, 0x0D, 0x0E },   // 9 'K'
    { 0x000E, 0x79C0, 0x7F, 0x00, 0x0B, 0x0E, 0x0B, 0x0E },   // 10 'L'
    { 0x000E, 0x79C0, 0x8C, 0x00, 0x0E, 0x0E, 0x0E, 0x0E },   // 11 'M'
    { 0x000E, 0x79C0, 0x9A, 0x00, 0x0D, 0x0E, 0x0D, 0x0E },   // 12 'N'
    { 0x000E, 0x79C0, 0xA8, 0x00, 0x0E, 0x0E, 0x0E, 0x0E },   // 13 'O'
    { 0x000E, 0x79C0, 0xB7, 0x00, 0x0B, 0x0E, 0x0B, 0x0E },   // 14 not used by the rows or the digit code
    { 0x000E, 0x79C0, 0xC5, 0x00, 0x0D, 0x0E, 0x0D, 0x0E },   // 15 'R'
    { 0x000E, 0x79C0, 0xD4, 0x00, 0x0A, 0x0E, 0x0A, 0x0E },   // 16 'S'
    { 0x000E, 0x79C0, 0xE1, 0x00, 0x0C, 0x0E, 0x0C, 0x0E },   // 17 'T'
    { 0x000E, 0x79C0, 0xEE, 0x00, 0x0D, 0x0E, 0x0D, 0x0E },   // 18 'U'
    { 0x000E, 0x79C0, 0x00, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 19 'V'
    { 0x000E, 0x79C0, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 20 'W'
    { 0x000E, 0x79C0, 0x1C, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 21 'X'
    { 0x000E, 0x79C0, 0x2A, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 22 'Y'
    { 0x000E, 0x79C0, 0x38, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 23 digit '0'
    { 0x000E, 0x79C0, 0x46, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 24 digit '1'
    { 0x000E, 0x79C0, 0x54, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 25 digit '2'
    { 0x000E, 0x79C0, 0x62, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 26 digit '3'
    { 0x000E, 0x79C0, 0x70, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 27 digit '4'
    { 0x000E, 0x79C0, 0x7E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 28 digit '5'
    { 0x000E, 0x79C0, 0x8C, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 29 digit '6'
    { 0x000E, 0x79C0, 0x9A, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 30 digit '7'
    { 0x000E, 0x79C0, 0xA8, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 31 digit '8'
    { 0x000E, 0x79C0, 0xB6, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 32 digit '9'
    { 0x000E, 0x79C0, 0xC4, 0x0E, 0x0A, 0x0E, 0x0A, 0x0E },   // 33 not used by the rows or the digit code
    { 0x000E, 0x79C0, 0xD5, 0x0E, 0x08, 0x0E, 0x08, 0x0E },   // 34 '!'
    { 0x000E, 0x79C0, 0xE0, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E },   // 35 not used by the rows or the digit code
    { 0x000E, 0x79C0, 0xF0, 0x0E, 0x0A, 0x0E, 0x0A, 0x0E },   // 36 time separator (Ending_label_chr_a/b)
    { 0x000E, 0x79C0, 0x98, 0x20, 0x0A, 0x0E, 0x0A, 0x0E },   // 37 not used by the rows or the digit code
    { 0x000E, 0x79C0, 0xF1, 0x20, 0x08, 0x0E, 0x08, 0x0E },   // 38 blank (word gap in the rows)
    { 0x000E, 0x79C0, 0x00, 0x20, 0x2A, 0x0E, 0x2A, 0x0E },   // 39 not used by the rows or the digit code
    { 0x000E, 0x79C0, 0x38, 0x20, 0x2A, 0x0E, 0x2A, 0x0E },   // 40 not used by the rows or the digit code
    { 0x000E, 0x79C0, 0x00, 0x20, 0x38, 0x0E, 0x38, 0x0E },   // 41 not used by the rows or the digit code
    { 0x000E, 0x79C0, 0x38, 0x20, 0x38, 0x0E, 0x38, 0x0E },   // 42 not used by the rows or the digit code
    { 0x000C, 0x7980, 0x00, 0x00, 0xFE, 0x30, 0xFE, 0x30 },   // 43 image
    { 0x000C, 0x7980, 0x00, 0x30, 0xFE, 0x20, 0xFE, 0x20 },   // 44 image
    { 0x000C, 0x7980, 0x00, 0x50, 0xFE, 0x20, 0xFE, 0x20 },   // 45 image
    { 0x000C, 0x7980, 0x00, 0x70, 0xFE, 0x20, 0xFE, 0x20 },   // 46 image
    { 0x000A, 0x7940, 0x00, 0xA0, 0xFE, 0x20, 0xFE, 0x20 },   // 47 image
    { 0x000A, 0x7940, 0x00, 0xC0, 0xFE, 0x20, 0xFE, 0x20 },   // 48 image
    { 0x000A, 0x7940, 0x00, 0xE0, 0xFE, 0x1F, 0xFE, 0x1F },   // 49 image
    { 0x000A, 0x7900, 0x00, 0x00, 0xFE, 0x40, 0xFE, 0x40 },   // 50 image
    { 0x000A, 0x7900, 0x00, 0x40, 0xFE, 0x20, 0xFE, 0x20 },   // 51 image
    { 0x000A, 0x7900, 0x00, 0x60, 0xFE, 0x20, 0xFE, 0x20 },   // 52 image
    { 0x000A, 0x7900, 0x00, 0x80, 0xFE, 0x20, 0xFE, 0x20 },   // 53 image
    { 0x0008, 0x7800, 0x00, 0x00, 0x70, 0x48, 0x54, 0x36 },   // 54 image, reward item A
    { 0x0008, 0x7840, 0x00, 0x48, 0x70, 0x48, 0x54, 0x36 },   // 55 image, reward item B
    { 0x0008, 0x7880, 0x00, 0x90, 0x70, 0x48, 0x54, 0x36 },   // 56 image, reward item C
    { 0x000E, 0x79C0, 0x80, 0x20, 0x0A, 0x0E, 0x0A, 0x0E },   // 57
    { 0x000E, 0x79C0, 0x8C, 0x20, 0x0E, 0x0E, 0x0E, 0x0E },   // 58
    { 0x000E, 0x79C0, 0x9C, 0x20, 0x0A, 0x0E, 0x0A, 0x0E },   // 59
    { 0x000E, 0x79C0, 0x00, 0x30, 0x2A, 0x0E, 0x2A, 0x0E },   // 60
    { 0x000E, 0x79C0, 0x2A, 0x30, 0x38, 0x0E, 0x38, 0x0E }    // 61
};

// The 33 records of the result screen. Ending_draw_score walks records 0..0x20, and
// Ending_result_flg_set covers records 0..30 (one slot-mask bit each); records 31 and
// 32 are set by number.
//      flg   attr  ot  row   x    y    colour
ENDING_RESULT_REC Ending_result_rec_tbl[33] =
{
    { 0x00, 0x00, 10, 16,  32,  90, 0x00000000 },   // 0: row 16, image glyph 43
    { 0x00, 0x00, 10, 17,  32,  97, 0x00000000 },   // 1: row 17, image glyph 44
    { 0x00, 0x20, 10, 18,  32, 180, 0x00808080 },   // 2: row 18, image glyph 45
    { 0x00, 0x20, 10, 19,  32, 180, 0x00808080 },   // 3: row 19, image glyph 46
    { 0x00, 0x00, 10,  7, 240,  76, 0x00000000 },   // 4: row  7, "A" (END_REC_RANK)
    { 0x00, 0x00, 10,  8, 240,  76, 0x00000000 },   // 5: row  8, "B"
    { 0x00, 0x00, 10,  9, 240,  76, 0x00000000 },   // 6: row  9, "C"
    { 0x00, 0x00, 10, 10, 240,  76, 0x00000000 },   // 7: row 10, "D"
    { 0x00, 0x00, 10, 11, 240,  76, 0x00000000 },   // 8: row 11, "E"
    { 0x00, 0x00, 10,  2, 210, 108, 0x00000000 },   // 9: row  2, "LEON A"
    { 0x00, 0x00, 10,  3, 201, 108, 0x00000000 },   // 10: row  3, "CLAIRE A"
    { 0x00, 0x00, 10,  4, 210, 108, 0x00000000 },   // 11: row  4, "LEON B"
    { 0x00, 0x00, 10,  5, 201, 108, 0x00000000 },   // 12: row  5, "CLAIRE B"
    { 0x00, 0x00, 10,  0,  60,  25, 0x00000000 },   // 13: row  0, "CONGRATULATIONS!!"
    { 0x00, 0x00, 10,  6,  30,  76, 0x00000000 },   // 14: row  6, "RANKING"
    { 0x00, 0x00, 10,  1,  30, 108, 0x00000000 },   // 15: row  1, "CLEAR GAME"
    { 0x00, 0x00, 10, 12,  30, 140, 0x00000000 },   // 16: row 12, "TOTAL TIME"
    { 0x00, 0x00, 10, 13,  30, 172, 0x00000000 },   // 17: row 13, "NUMBER OF SAVES"
    { 0x00, 0x10, 10, 27,  28,  80, 0x00000000 },   // 18: row 27, image glyph 54 (END_REC_ITEM_A)
    { 0x00, 0x11, 10, 28, 122,  80, 0x00000000 },   // 19: row 28, image glyph 55 (END_REC_ITEM_B)
    { 0x00, 0x12, 10, 29, 216,  80, 0x00000000 },   // 20: row 29, image glyph 56 (END_REC_ITEM_C)
    { 0x00, 0x00, 10, 21,  32, 150, 0x00808080 },   // 21: row 21, image glyph 48
    { 0x00, 0x20, 10, 22,  32, 150, 0x00808080 },   // 22: row 22, image glyph 49
    { 0x00, 0x00, 10, 14,  99,  30, 0x00808080 },   // 23: row 14, "YOUR REWARD"
    { 0x00, 0x00, 10, 15,  71, 200, 0x00808080 },   // 24: row 15, "CHECK ITEM BOX!!"
    { 0x00, 0x20, 10, 20,  32, 180, 0x00808080 },   // 25: row 20, image glyph 47
    { 0x00, 0x20, 10, 20,  32, 180, 0x00808080 },   // 26: row 20, image glyph 47
    { 0x00, 0x00, 10, 23,  32,  70, 0x00000000 },   // 27: row 23, image glyph 50
    { 0x00, 0x00, 10, 24,  32, 100, 0x00000000 },   // 28: row 24, image glyph 51
    { 0x00, 0x20, 10, 25,  32, 180, 0x00808080 },   // 29: row 25, image glyph 52
    { 0x00, 0x20, 10, 26,  32, 180, 0x00808080 },   // 30: row 26, image glyph 53
    { 0x00, 0x00, 10, 30, 224, 108, 0x00000000 },   // 31: row 30, "HUNK" (END_REC_HUNK)
    { 0x00, 0x00, 10, 31, 217, 108, 0x00000000 }    // 32: row 31, "TOFU" (END_REC_TOFU)
};

// Glyph index rows of the result records, each ended by 0xFF.
// Ending_draw_score finds row n by skipping n 0xFF bytes, then draws glyphs up to the next 0xFF.
// The largest row number in Ending_result_rec_tbl is 31 (record 32), so 32 rows are reachable.
UCHAR Ending_glyph_idx_tbl[173] =
{
    0x02, 0x0D, 0x0C, 0x06, 0x0F, 0x00, 0x11, 0x12, 0x0A, 0x00, 0x11, 0x08, 0x0D, 0x0C, 0x10, 0x22, 0x22, 0xFF,   // row  0: "CONGRATULATIONS!!"
    0x02, 0x0A, 0x04, 0x00, 0x0F, 0x26, 0x06, 0x00, 0x0B, 0x04, 0xFF,   // row  1: "CLEAR GAME"
    0x0A, 0x04, 0x0D, 0x0C, 0x26, 0x00, 0xFF,   // row  2: "LEON A"
    0x02, 0x0A, 0x00, 0x08, 0x0F, 0x04, 0x26, 0x00, 0xFF,   // row  3: "CLAIRE A"
    0x0A, 0x04, 0x0D, 0x0C, 0x26, 0x01, 0xFF,   // row  4: "LEON B"
    0x02, 0x0A, 0x00, 0x08, 0x0F, 0x04, 0x26, 0x01, 0xFF,   // row  5: "CLAIRE B"
    0x0F, 0x00, 0x0C, 0x09, 0x08, 0x0C, 0x06, 0xFF,   // row  6: "RANKING"
    0x00, 0xFF,   // row  7: "A"
    0x01, 0xFF,   // row  8: "B"
    0x02, 0xFF,   // row  9: "C"
    0x03, 0xFF,   // row 10: "D"
    0x04, 0xFF,   // row 11: "E"
    0x11, 0x0D, 0x11, 0x00, 0x0A, 0x26, 0x11, 0x08, 0x0B, 0x04, 0xFF,   // row 12: "TOTAL TIME"
    0x0C, 0x12, 0x0B, 0x01, 0x04, 0x0F, 0x26, 0x0D, 0x05, 0x26, 0x10, 0x00, 0x13, 0x04, 0x10, 0xFF,   // row 13: "NUMBER OF SAVES"
    0x16, 0x0D, 0x12, 0x0F, 0x26, 0x0F, 0x04, 0x14, 0x00, 0x0F, 0x03, 0xFF,   // row 14: "YOUR REWARD"
    0x02, 0x07, 0x04, 0x02, 0x09, 0x26, 0x08, 0x11, 0x04, 0x0B, 0x26, 0x01, 0x0D, 0x15, 0x22, 0x22, 0xFF,   // row 15: "CHECK ITEM BOX!!"
    0x2B, 0xFF,   // row 16: image glyph 43
    0x2C, 0xFF,   // row 17: image glyph 44
    0x2D, 0xFF,   // row 18: image glyph 45
    0x2E, 0xFF,   // row 19: image glyph 46
    0x2F, 0xFF,   // row 20: image glyph 47
    0x30, 0xFF,   // row 21: image glyph 48
    0x31, 0xFF,   // row 22: image glyph 49
    0x32, 0xFF,   // row 23: image glyph 50
    0x33, 0xFF,   // row 24: image glyph 51
    0x34, 0xFF,   // row 25: image glyph 52
    0x35, 0xFF,   // row 26: image glyph 53
    0x36, 0xFF,   // row 27: image glyph 54
    0x37, 0xFF,   // row 28: image glyph 55
    0x38, 0xFF,   // row 29: image glyph 56
    0x07, 0x12, 0x0C, 0x09, 0xFF,   // row 30: "HUNK"
    0x11, 0x0D, 0x05, 0x12, 0xFF    // row 31: "TOFU"
};
// TIM sector-table, 12 USHORT entries indexed by Tim_no & 0xFF.
// Entries 0-8 are FILECODE TIM ids (FILECODE.H END10_TIM..END18_TIM); entries 9-11 are raw
// values, not file codes. Call sites pass Tim_no 0-8 (largest index 8).
//   [0]  0x009A  END10_TIM (154)
//   [1]  0x009B  END11_TIM (155)
//   [2]  0x009C  END12_TIM (156)
//   [3]  0x009D  END13_TIM (157)
//   [4]  0x009E  END14_TIM (158)
//   [5]  0x009F  END15_TIM (159)
//   [6]  0x00A0  END16_TIM (160)
//   [7]  0x00A1  END17_TIM (161)
//   [8]  0x00A2  END18_TIM (162)
//   [9]  0xF0D2  raw value, not a file code
//   [10] 0x0014  raw value, not a file code
//   [11] 0x0000  raw value, not a file code
USHORT Ending_tim_sect_tbl[12] =
{
    0x009A, 0x009B, 0x009C, 0x009D, 0x009E, 0x009F, 0x00A0, 0x00A1,
    0x00A2, 0xF0D2, 0x0014, 0x0000,
};

// Result/score display state. The members record 0 .y, END_REC_CONGRATS .flg and .colour,
// END_REC_ITEM_A/B/C .colour and END_REC_HUNK/END_REC_TOFU .flg double as scratch scalars
// for the timeline step, colour fades and scroll position.
SHORT Ending_scroll_step_0;      // timeline step increment
INT Ending_scrl_spd;              // stat scroll speed
INT Ending_msg_col_0;             // message column index
UCHAR Ending_msg_line_work[32];   // message line buffer
UINT Ending_msg_line0;            // message row index

// Overlay runtime state
UINT Ending_type_cnt_type;         // text typewriter counter
INT Ending_disp_mode_tbl2;         // display mode
UINT Ending_result_slot_mask_a;    // result slot mask
// 32 bytes of unused padding, kept so every later COMMON symbol lands at its correct link-time offset.
UCHAR Ending_gap07[32];
SHORT Ending_fade_of_y;            // scroll/fade offset
INT Ending_msg_state_tbl0;         // message state (switch selector)
// ROOM_WORK block that Ending_init hands to Snd_sys_room_set through G.pRoom.
// The member pointers point into the fixed load area used by Ending_init.
ROOM_WORK Ending_room_wrk0;
UCHAR Ending_fade_flg_0;           // fade direction state
UINT Ending_tline_cnt;             // timeline frame counter
UCHAR Ending_msg_col_base_a0;      // message table column base
UCHAR Ending_load_err_flag_0;      // load error flags (byte store)
// One real array, with a macro for each digit/label-char name so every call site keeps
// reading/writing the same field under the same name while the storage stays one COMMON object.
UCHAR Ending_time_dgt_0[10];
#define Ending_time_dig_d10 Ending_time_dgt_0[0] // time/score digit 0
#define Ending_time_dig_d1  Ending_time_dgt_0[1] // time/score digit 1
#define Ending_label_chr_a  Ending_time_dgt_0[2] // label char
#define Ending_time_dig_h10 Ending_time_dgt_0[3] // time digit (tens, hour)
#define Ending_time_dig_h1  Ending_time_dgt_0[4] // time digit (ones, hour)
#define Ending_label_chr_b  Ending_time_dgt_0[5] // label char
#define Ending_time_dig_m10 Ending_time_dgt_0[6] // time digit (tens, minute)
#define Ending_time_dig_m1  Ending_time_dgt_0[7] // time digit (ones, minute)
#define Ending_bonus_dig_10 Ending_time_dgt_0[8] // bonus digit (tens)
#define Ending_bonus_dig_1  Ending_time_dgt_0[9] // bonus digit (ones)
UCHAR* Ending_stat_work;          // stat-display record pointer
USHORT Ending_rank_sel_0;         // final rank index
UCHAR Ending_score_item_pos;      // score component (item/ammo)
UCHAR Ending_score_lif0;          // score component (health)
UCHAR Ending_score_time_sts;      // score component (time)
INT Ending_msg_draw_i;            // message draw index
POLY_FT4* Ending_packet_ptr;      // next free POLY_FT4 in OT buffer
ULONG Ending_state_flg_0;         // ending state flag word
// The copy of G.SaveData from Game_play_time holds the flag words the ending tests:
// Item_flg, Zapping_flg[0] and Zapping_flg[1].
UCHAR Ending_step_f;         // sub-step done flag
UCHAR Ending_ex_req;         // exit-request flag
UCHAR Ending_t_hour;         // time-digit scratch (hours)
UCHAR Ending_time_min_no;    // time-digit scratch (minutes)
INT Ending_msg_row_cnt;      // message row counter
UCHAR Ending_time_sc;        // time-digit scratch (seconds)
UCHAR Ending_bonus_v;        // bonus-digit scratch
// The shared TIM load buffer is Bg_img_buf (DIESPR.C).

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
        (((VOID (*)(VOID))Ending_fade_tbl[Ending_fade_flg_0])());
        Ending_draw_score();
        Task_sleep(1);
    } while (1);
}

static VOID Ending_init(VOID)
{
    UCHAR cbuf_save;
    ULONG read_size;
    UCHAR** pFree;
    // Frame reservation pad: keeps unused stack space between the outgoing argument
    // area and bgm_ctr reserved but never read.
    volatile UCHAR frame_pad[0x28];
    BGMCTR bgm_ctr[4];

    Snd_bgm_fade_ON(0xB4, 24);
    G.Status_flg &= ~STAT_CINESCO;
    Bg_set_mode(2, 0);
    Main.Bg_chg_flg = 0;
    Pad_rep_set(0xF01C, 0x308);
    SetGeomScreen(200);
    SetGeomOffset(0, 0);
    G.pFree_work = (UCHAR*)0x8012A000;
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
    Ending_room_wrk0.pEdt0 = (ULONG*)0x8012A000;
    Ending_room_wrk0.pVh0 = (ULONG*)0x8012A0C0;
    Ending_room_wrk0.pVb0 = (ULONG*)0x8012ACE0;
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
    memcpy16((ULONG*)&Ending_save_copy_0, &G.SaveData.Game_play_time, 0x598);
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
        Snd_bgm_ctr(0x1000000);
    }
    cbuf_save = G.Cbuf_id;
    G.Cbuf_id = 0;
    Fade_adjust(0, 0xFFFFFFFF, 0xFFFFFF, NULL);
    Fade_adjust(1, 0xFFFFFFFF, 0xFFFFFF, NULL);
    Fade_adjust(2, 0xFFFFFFFF, 0xFFFFFF, NULL);
    Fade_adjust(3, 0xFFFFFFFF, 0xFFFFFF, NULL);
    G.Cbuf_id = 1;
    Fade_adjust(0, 0xFFFFFFFF, 0xFFFFFF, NULL);
    Fade_adjust(1, 0xFFFFFFFF, 0xFFFFFF, NULL);
    Fade_adjust(2, 0xFFFFFFFF, 0xFFFFFF, NULL);
    Fade_adjust(3, 0xFFFFFFFF, 0xFFFFFF, NULL);
    G.Cbuf_id = cbuf_save;
    return;
}

static VOID Ending_exit(VOID)
{
    INT wait_cnt;

    wait_cnt = 60;
    do
    {
        wait_cnt--;
        Bg_set_mode(2, 0);
        Task_sleep(1);
    } while (wait_cnt != 0);
    Init_global();
    Bg_set_mode(2, 0);
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        G.ExData[0] = 1;
    }
    Task_lchain(0);
    return;
}

static VOID Ending_fade_out(VOID)
{
    ULONG fade_sts;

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
        Fade_set(0x200, -0x100, 7, 1);
        Ending_fade_flg_0 = 0;
        Ending_state_flg_0 |= 1;
        if ((Ending_state_flg_0 & 0x800) != 0)
        {
            Bg_set_mode(0, 0);
            Ending_state_flg_0 ^= 0x800;
        }
        else
        {
            Bg_set_mode(2, 0);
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
    ULONG fade_sts;
    UINT old_state;
    UINT new_state;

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
            Bg_set_mode(2, 0);
        }
    }
    else
    {
        Fade_set(0x200, 0x100, 7, 1);
        Ending_fade_flg_0 = 2;
        Ending_state_flg_0 |= 2;
    }
    return;
}

static VOID Ending_fade_unk(VOID)
{
    // Unused, initialised local; kept plain (not volatile) deliberately.
    SHORT Wait_tbl[2] = { 600, 1200 };
    // Only element 0 of bgm_ctr is written.
    BGMCTR bgm_ctr[4];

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
                Snd_bgm_ctr(0x01000000);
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
        if ((G.System_flg & SYS_STR_MOVIE) == 0)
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
            Ending_fade_set(0, 0, 0, NULL);
            Ending_state_flg_0 |= 0x800;
            Ending_fade_out();
            *(USHORT*)bgm_ctr = 0xFF2A;
            pBgm = bgm_ctr;
            Seq_ctr[0].Ctrl = 0;
            Seq_ctr[0].Vol.left = 100;
            Seq_ctr[0].Vol.right = 100;
            Snd_bgm_main();
            Snd_bgm_ctr(0x01000000);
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
            Ending_result_slot_mask_a = 0x01BC0000;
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
        Ending_fade_set(0, 0, 0, NULL);
        Ending_state_flg_0 |= 0x800;
        Ending_fade_out();
        Snd_bgm_ctr(0x11000000);
        Ending_disp_mode_tbl2 = 0x14;
        Ending_step_f = 0;
        break;

    case 8:
        if ((Ending_state_flg_0 & 0x100) != 0)
        {
            Ending_tim_load(2);
            Ending_fade_set(0, 0, 0, NULL);
            Ending_state_flg_0 |= 0x800;
            Ending_fade_out();
            Snd_bgm_ctr(0x11000000);
            Ending_disp_mode_tbl2 = 9;
        }
        else
        {
            Ending_disp_mode_tbl2 = 0x0B;
        }
        Ending_tline_cnt = 0;
        Ending_step_f = 1;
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
        memcpy16(&G.SaveData.Game_play_time, (ULONG*)&Ending_save_copy_0, 0x598);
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
            Ending_fade_set(0, 0, 0, NULL);
            Ending_state_flg_0 |= 0x800;
            Ending_fade_out();
            Snd_bgm_ctr(0x11000000);
            Ending_disp_mode_tbl2 = 0x0C;
        }
        else
        {
            Ending_disp_mode_tbl2 = 0x0E;
        }
        Ending_tline_cnt = 0;
        Ending_step_f = 1;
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
        memcpy16(&G.SaveData.Game_play_time, (ULONG*)&Ending_save_copy_0, 0x598);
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
        Ending_fade_set(0, 0, 0, NULL);
        Ending_state_flg_0 |= 0x800;
        Ending_fade_out();
        Snd_bgm_ctr(0x21000000);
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
        Snd_bgm_ctr(0x01000000);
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
        Ending_fade_set(0, 0, 0, NULL);
        Ending_state_flg_0 |= 0x800;
        Ending_fade_out();
        *(USHORT*)bgm_ctr = 0xFF2A;
        pBgm = bgm_ctr;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        Snd_bgm_ctr(0x01000000);
        Ending_disp_mode_tbl2 = 0x13;
        Ending_tline_cnt = 0;
        Ending_step_f = 0;
        break;

    case 19:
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
        memcpy16(&G.SaveData.Game_play_time, (ULONG*)&Ending_save_copy_0, 0x598);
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
    UCHAR ot_idx;
    UCHAR ch_idx;
    USHORT y_pos;
    USHORT x_end;
    USHORT y_end;
    UCHAR u_end;
    UCHAR v_end;
    POLY_FT4* p;
    UINT row_no;
    INT scroll_pos;
    INT col_word;
    INT rem_cnt;
    USHORT x_pos;
    ENDING_RESULT_REC* pRec;
    ENDING_GLYPH* pGlyph;
    UCHAR* pIdx;
    UCHAR row_val;

    pRec = Ending_result_rec_tbl;
    Ending_packet_ptr = Ending_ft4_l[G.Cbuf_id];
    rem_cnt = 0x21;
    do
    {
        rem_cnt = rem_cnt + -1;
        if ((pRec->attr & 0x20) != 0)
        {
            pRec->flg = 0;
        }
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
                x_end = x_pos + pGlyph->w;
                y_end = y_pos + pGlyph->h;
                u_end = pGlyph->u + pGlyph->uw;
                v_end = pGlyph->v + pGlyph->vh;
                SetPolyFT4(p);
                p->x0 = x_pos;
                *(INT*)&p->r0 = col_word;
                p->y0 = y_pos;
                p->u0 = pGlyph->u;
                p->v0 = pGlyph->v;
                p->x1 = x_end;
                p->y1 = y_pos;
                p->u1 = u_end;
                p->clut = pGlyph->clut + 0x400;
                p->v1 = pGlyph->v;
                p->x2 = x_pos;
                p->y2 = y_end;
                p->tpage = pGlyph->tpage + 0x80;
                p->v2 = v_end;
                p->x3 = x_end;
                p->y3 = y_end;
                p->u3 = u_end;
                p->v3 = v_end;
                p->u2 = pGlyph->u;
                AddPrim(G.pOt1 + ot_idx, p);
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
    POLY_FT4* p;
    UINT col_code;
    ENDING_GLYPH* pGlyph;
    INT dig_idx;
    USHORT x_end;
    USHORT y_end;
    UCHAR u_end;
    UCHAR v_end;
    USHORT rank_x[10] = { 0x00C3, 0x00D1, 0x00DF, 0x00E9, 0x00F7, 0x0105, 0x010F, 0x011D, 0x00E9, 0x00F7 };
    USHORT rank_y[10] = { 0x008C, 0x008C, 0x008C, 0x008C, 0x008C, 0x008C, 0x008C, 0x008C, 0x00AC, 0x00AC };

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
    ENDING_RESULT_REC* pRec;
    UINT slot_no;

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
        if ((pRec->attr & 0x20) != 0)
        {
            pRec->flg = 0;
        }
        slot_no++;
        pRec++;
    } while (slot_no < 0x1F);
    return;
}

static VOID Ending_score_set(VOID)
{
    USHORT rank_thr[5] = { 0x010D, 0x00C7, 0x0090, 0x0063, 0x0000 };
    ULONG Time, t, n;
    USHORT rank_idx;
    INT ret_val;
    ULONG flg_res;

    if ((G.Status_flg & STAT_SPECIAL_RUN) != 0)
    {
        t = Time = G.SaveData.Count_down_timer * 0x3C;
    }
    else
    {
        t = Time = G.SaveData.Game_play_time + VSync(-1) - G.Game_time_offset;
    }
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
    n = 0; // walks rank_thr[] to find the first threshold the play time is under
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
        ret_val = Ending_item_ck(17);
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
        ret_val = Ending_item_ck(17);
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
            ret_val = Ending_item_ck(15);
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
            ret_val = Ending_item_ck(15);
            if (ret_val != 0)
            {
                Ending_result_rec_tbl[END_REC_ITEM_A].colour = 0;
                Ending_state_flg_0 |= 0x10;
            }
        }
        if ((Ending_score_lif0 == 100) && (Ending_rank_sel_0 < 2))
        {
            ret_val = Ending_item_ck(18);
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
            ret_val = Ending_item_ck(18);
            if (ret_val != 0)
            {
                Ending_result_rec_tbl[END_REC_ITEM_C].colour = 0;
                Ending_state_flg_0 |= 0x40;
            }
        }
        flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, 0x13);
        if (flg_res != 0)
        {
            flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, 0x14);
            if ((flg_res == 0) && (1 < Ending_save_copy_0.Dummy1[0]))
            {
                Flg_on(Ending_save_copy_0.Zapping_flg, 0x14);
                Ending_state_flg_0 |= 0x200;
            }
        }
        else
        {
            if (Ending_rank_sel_0 == 0)
            {
                Flg_on(Ending_save_copy_0.Zapping_flg, 0x13);
                Ending_state_flg_0 |= 0x100;
            }
        }
        flg_res = Flg_ck(Ending_save_copy_0.Item_flg, 0x9C);
        if ((flg_res == 0) && (flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, 0x12), flg_res != 0))
        {
            Ending_state_flg_0 |= 0x400;
        }
        flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, 0x15);
        if (flg_res == 0)
        {
            Flg_on(Ending_save_copy_0.Zapping_flg, 0x15);
            Ending_state_flg_0 |= 0x10000;
        }
    }
    else
    {
        ret_val = Ending_item_ck(15);
        if (ret_val != 0)
        {
            Ending_result_rec_tbl[END_REC_ITEM_A].colour = 0;
            Ending_state_flg_0 |= 0x10;
        }
        ret_val = Ending_item_ck(18);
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
        Flg_on(Ending_save_copy_0.Zapping_flg, 0x12);
    }
    return;
}

static INT Ending_item_ck(CHAR Item_id)
{
    INT idx;

    // Item_work[11] and Item_boxwork[64] are real ITEM_WORK arrays (Id then Num, 4 bytes
    // each), searched from the last entry down; a key item (ids 17 and 15) only counts
    // when its Num byte is 0xFF.
    idx = 11;
    do
    {
        idx--;
        if (Ending_save_copy_0.Item_work[idx].Id == (UCHAR)Item_id)
        {
            if ((Ending_save_copy_0.Item_work[idx].Id != 17 && Ending_save_copy_0.Item_work[idx].Id != 15) || Ending_save_copy_0.Item_work[idx].Num == 0xFF)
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
            if ((Ending_save_copy_0.Item_boxwork[idx].Id != 17 && Ending_save_copy_0.Item_boxwork[idx].Id != 15) || Ending_save_copy_0.Item_boxwork[idx].Num == 0xFF)
            {
                return ++idx << 16;
            }
        }
    } while (idx != 0);
    return 0;
}

static VOID Ending_next_set(VOID)
{
    BOOL ex_save;
    register GLOBAL* pG = &G;
    ULONG flg_res;
    ULONG status;
    INT cnt;
    UCHAR save_area[6] = { 0x0F, 0x10, 0x0F, 0x10, 0x11, 0x12 };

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
            ((ENDING_SAVE_EX_VIEW*)pG)->Rec[cnt].Head = 0;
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
            // Next_cut_no/Cut_no/Pos_y/Cdir_y are duplicated into both arms rather than factored
            // out after the if/else; each arm ends with its own literal Cdir_y store.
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
            __asm__ volatile (""); // keeps the Status_flg load behind the preceding Player stores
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
        Flg_on(&pG->Status_flg, 6);
        Flg_on(&pG->SaveData.Status_bak, 6);
    }
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        Flg_on(&pG->Status_flg, 6);
        Flg_on(&pG->SaveData.Status_bak, 6);
    }
    if (ex_save)
    {
        Flg_on(&pG->Status_flg, 0x11);
        Flg_on(&pG->SaveData.Status_bak, 0x11);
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
            flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, 0x14);
            if (flg_res != 0)
            {
                Flg_on(pG->SaveData.Zapping_flg, 0x14);
            }
            flg_res = Flg_ck(Ending_save_copy_0.Zapping_flg, 0x13);
            if (flg_res != 0)
            {
                Flg_on(pG->SaveData.Zapping_flg, 0x13);
            }
        }
        pG->SaveData.Weapon_mugen = Ending_save_copy_0.Weapon_mugen & 1;
        cnt = 2;
        if ((Ending_state_flg_0 & 0x10) != 0)
        {
            cnt = 3;
            pG->SaveData.Item_boxwork[2].Id = 15;
            pG->SaveData.Item_boxwork[2].Num = 0xFF;
            pG->SaveData.Item_boxwork[2].Size = 1;
        }
        if ((Ending_state_flg_0 & 0x20) != 0)
        {
            pG->SaveData.Item_boxwork[cnt].Id = 17;
            pG->SaveData.Item_boxwork[cnt].Num = 0xFF;
            pG->SaveData.Item_boxwork[cnt].Size = 1;
            cnt++;
        }
        if ((Ending_state_flg_0 & 0x40) != 0)
        {
            Flg_on(&pG->SaveData.Weapon_mugen, 0x12);
            pG->SaveData.Item_boxwork[cnt].Id = 18;
            pG->SaveData.Item_boxwork[cnt].Num = 1;
            pG->SaveData.Item_boxwork[cnt].Size = 1;
        }
    }
    return;
}

static VOID Ending_inittbl_load(VOID)
{
    ULONG* pInit_buf;

    pInit_buf = (ULONG*)Ending_inittbl_area_0;
    Cd_read(INIT_TBL_DAT, pInit_buf, 1, (UCHAR*)"Init tbl");
    memcpy16((ULONG*)&G.SaveData, (ULONG*)&((SAVE_DATA*)pInit_buf)[(UINT)G.Dummy8[1]], 0x798);
    return;
}

static VOID Ending_tim_load(UINT Tim_no)
{
    ULONG read_ret;

    read_ret = Cd_read((UINT)*(Ending_tim_sect_tbl + (Tim_no & 0xFF)), (ULONG*)0x80198000, 0, (UCHAR*)"END_TIM_LD");
    if (read_ret == 0xFFFFFFFF)
    {
        Ending_load_err_flag_0 |= 1;
    }
    return;
}

static VOID Ending_fade_set(INT Fade_no, USHORT Ctrl, UINT Col, ULONG* pPos)
{
    FADE* pFade;
    UCHAR fade_code;
    ULONG rect_wh;
    UINT col_word;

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
    USHORT wait_cnt;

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
        Fade_set(0x200, 0, 7, 0);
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
        Bg_set_mode(0, 0);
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
    ULONG Se;
top:
    {
        while (1)
        {
            Ending_timeline();
            Ending_fade_of_y += Ending_scroll_step_0;
            Fade_adjust(0, (INT)Ending_fade_of_y, 0, NULL);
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
                        Snd_se_stad(0x2230000, (VECTOR*)0x0);
                        Ending_msg_state_tbl0 = 2;
                    }
                    break;
                }
                Memcpy(Ending_msg_line_work, Ending_msg_row_tbl[Ending_msg_line0 + Ending_msg_col_base_a0], Ending_msg_col_0 + 1);
                Ending_msg_line_work[Ending_msg_col_0 + 1] = 0xFE;
                Mess_print(0x3C, Ending_msg_line0 * 0xD + 0x20, Ending_msg_line_work, 0x4034);
                if (Ending_type_cnt_type == 0)
                {
                    Se = 0x2240000;
                    if (Ending_msg_line_work[Ending_msg_col_0] != 0)
                    {
                        Se = 0x2220000;
                    }
                    Snd_se_stad(Se, (VECTOR*)0x0);
                    if (Ending_type_cnt_type == 0)
                    {
                        Ending_msg_line_work[Ending_msg_col_0] = 0xFE;
                    }
                }
                Mess_print(0x3C, Ending_msg_line0 * 0xD + 0x20, Ending_msg_line_work, 0x4002);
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
                        Mess_print(0x3C, Ending_msg_draw_i * 0xD + 0x20, Ending_msg_row_tbl[Ending_msg_draw_i + Ending_msg_col_base_a0], 0x4002);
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
            Fade_set(0x203, -0x100, 7, 0xB);
        }
        Fade_set(0x200, 0, 7, 0);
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
    LONG rem_cnt;
    ENDING_STAT_REC* pStat;
    POLY_FT4* pPrim;
    ENDING_STAT_GLYPH* pGlyph;
    SHORT x_pos;
    SHORT y_pos;
    SHORT x_end;
    SHORT y_end;
    UCHAR u_end;
    UCHAR v_end;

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
            x_end = x_pos + pGlyph->W;
            y_end = y_pos + pGlyph->H;
            u_end = pGlyph->U + pGlyph->Uw;
            v_end = pGlyph->V + pGlyph->Vh;
            SetPolyFT4(pPrim);
            *(ULONG*)&pPrim->r0 = 0x2E808080;
            pPrim->x0 = x_pos;
            pPrim->y0 = y_pos;
            pPrim->u0 = pGlyph->U;
            pPrim->v0 = pGlyph->V;
            pPrim->x1 = x_end;
            pPrim->y1 = y_pos;
            pPrim->u1 = u_end;
            pPrim->v1 = pGlyph->V;
            pPrim->clut = GetClut(pGlyph->Clut_x * 16, pGlyph->Clut_y);
            pPrim->tpage = pGlyph->Tpage & 0xF;
            pPrim->x2 = x_pos;
            pPrim->y2 = y_end;
            pPrim->u2 = pGlyph->U;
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
    UCHAR* pFlg;
    UINT slot_no;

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
        if ((pFlg[1] & 0x20) != 0)
        {
            *pFlg = 0;
        }
        slot_no++;
        pFlg += 8;
    } while (slot_no < 0xC);
    return;
}

