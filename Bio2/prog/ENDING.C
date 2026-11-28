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
POLY_FT4 Ending_ft4_l[2][200];           // double-buffered textured quad pool
// copy of the save block from G.SaveData.Game_play_time on (SAVE_COPY, ENDING.H)
SAVE_COPY Ending_save_copy_0;
// Ending_init loads END00.TIM or END19.TIM to ENDING_LOAD_BUF (MEM_MAP.H) and then ROOM800.SND
// over the same start. The later END1x.TIM loads go to TIMFile and INIT_TBL.DAT to
// Ending_inittbl_area_0.

// Ending message text: one packed array, each line a run of font codes ending at the 0xFE
// terminator and followed by a 0x00 byte (Ending_main copies a line up to the 0xFE). The 0x00
// bytes inside a line are word breaks. Line offsets are in Ending_msg_ofs_tbl; Ending_msg_row_tbl
// points at the lines.
UCHAR Ending_msg_text[335] =
{
    0x29,   // 0 //
    0x45,   // 1 //
    0x4F,   // 2 //
    0x4F,   // 3 //
    0x45,   // 4 //
    0x4B,   // 5 //
    0x4A,   // 6 //
    0x00,   // 7 //
    0x3F,   // 8 //
    0x4B,   // 9 //
    0x49,   // 10 //
    0x4C,   // 11 //
    0x48,   // 12 //
    0x41,   // 13 //
    0x50,   // 14 //
    0x41,   // 15 //
    0x1A,   // 16 //
    0x1A,   // 17 //
    0xFE,   // 18 //
    0x00,   // 19 //
    0x30,   // 20 //
    0x44,   // 21 //
    0x3D,   // 22 //
    0x4A,   // 23 //
    0x47,   // 24 //
    0x4F,   // 25 //
    0x00,   // 26 //
    0x50,   // 27 //
    0x4B,   // 28 //
    0x00,   // 29 //
    0x55,   // 30 //
    0x4B,   // 31 //
    0x51,   // 32 //
    0x4E,   // 33 //
    0x00,   // 34 //
    0x41,   // 35 //
    0x42,   // 36 //
    0x42,   // 37 //
    0x4B,   // 38 //
    0x4E,   // 39 //
    0x50,   // 40 //
    0x4F,   // 41 //
    0x18,   // 42 //
    0xFE,   // 43 //
    0x00,   // 44 //
    0x50,   // 45 //
    0x44,   // 46 //
    0x41,   // 47 //
    0x00,   // 48 //
    0x44,   // 49 //
    0x3D,   // 50 //
    0x56,   // 51 //
    0x3D,   // 52 //
    0x4E,   // 53 //
    0x40,   // 54 //
    0x4B,   // 55 //
    0x51,   // 56 //
    0x4F,   // 57 //
    0x00,   // 58 //
    0x52,   // 59 //
    0x45,   // 60 //
    0x4E,   // 61 //
    0x51,   // 62 //
    0x4F,   // 63 //
    0xFE,   // 64 //
    0x00,   // 65 //
    0x44,   // 66 //
    0x3D,   // 67 //
    0x4F,   // 68 //
    0x00,   // 69 //
    0x3E,   // 70 //
    0x41,   // 71 //
    0x41,   // 72 //
    0x4A,   // 73 //
    0x00,   // 74 //
    0x41,   // 75 //
    0x4E,   // 76 //
    0x3D,   // 77 //
    0x40,   // 78 //
    0x45,   // 79 //
    0x3F,   // 80 //
    0x3D,   // 81 //
    0x50,   // 82 //
    0x41,   // 83 //
    0x40,   // 84 //
    0xFE,   // 85 //
    0x00,   // 86 //
    0x42,   // 87 //
    0x4E,   // 88 //
    0x4B,   // 89 //
    0x49,   // 90 //
    0x00,   // 91 //
    0x4B,   // 92 //
    0x51,   // 93 //
    0x4E,   // 94 //
    0x00,   // 95 //
    0x53,   // 96 //
    0x4B,   // 97 //
    0x4E,   // 98 //
    0x48,   // 99 //
    0x40,   // 100 //
    0x01,   // 101 //
    0xFE,   // 102 //
    0x00,   // 103 //
    0x1D,   // 104 //
    0x48,   // 105 //
    0x48,   // 106 //
    0x00,   // 107 //
    0x4B,   // 108 //
    0x42,   // 109 //
    0x00,   // 110 //
    0x44,   // 111 //
    0x51,   // 112 //
    0x49,   // 113 //
    0x3D,   // 114 //
    0x4A,   // 115 //
    0x45,   // 116 //
    0x50,   // 117 //
    0x55,   // 118 //
    0x00,   // 119 //
    0x44,   // 120 //
    0x3D,   // 121 //
    0x4F,   // 122 //
    0xFE,   // 123 //
    0x00,   // 124 //
    0x3E,   // 125 //
    0x41,   // 126 //
    0x41,   // 127 //
    0x4A,   // 128 //
    0x00,   // 129 //
    0x4F,   // 130 //
    0x3D,   // 131 //
    0x52,   // 132 //
    0x41,   // 133 //
    0x40,   // 134 //
    0x00,   // 135 //
    0x42,   // 136 //
    0x4E,   // 137 //
    0x4B,   // 138 //
    0x49,   // 139 //
    0xFE,   // 140 //
    0x00,   // 141 //
    0x50,   // 142 //
    0x44,   // 143 //
    0x41,   // 144 //
    0x00,   // 145 //
    0x50,   // 146 //
    0x41,   // 147 //
    0x4E,   // 148 //
    0x4E,   // 149 //
    0x4B,   // 150 //
    0x4E,   // 151 //
    0x00,   // 152 //
    0x4B,   // 153 //
    0x42,   // 154 //
    0x00,   // 155 //
    0x50,   // 156 //
    0x44,   // 157 //
    0x45,   // 158 //
    0x4F,   // 159 //
    0xFE,   // 160 //
    0x00,   // 161 //
    0x1E,   // 162 //
    0x45,   // 163 //
    0x4B,   // 164 //
    0x00,   // 165 //
    0x24,   // 166 //
    0x3D,   // 167 //
    0x56,   // 168 //
    0x3D,   // 169 //
    0x4E,   // 170 //
    0x40,   // 171 //
    0x01,   // 172 //
    0xFE,   // 173 //
    0x00,   // 174 //
    0x2F,   // 175 //
    0x50,   // 176 //
    0x4B,   // 177 //
    0x4E,   // 178 //
    0x45,   // 179 //
    0x41,   // 180 //
    0x4F,   // 181 //
    0x00,   // 182 //
    0x53,   // 183 //
    0x45,   // 184 //
    0x48,   // 185 //
    0x48,   // 186 //
    0x00,   // 187 //
    0x3E,   // 188 //
    0x41,   // 189 //
    0xFE,   // 190 //
    0x00,   // 191 //
    0x50,   // 192 //
    0x4B,   // 193 //
    0x48,   // 194 //
    0x40,   // 195 //
    0x00,   // 196 //
    0x42,   // 197 //
    0x4B,   // 198 //
    0x4E,   // 199 //
    0x00,   // 200 //
    0x43,   // 201 //
    0x41,   // 202 //
    0x4A,   // 203 //
    0x41,   // 204 //
    0x4E,   // 205 //
    0x3D,   // 206 //
    0x50,   // 207 //
    0x45,   // 208 //
    0x4B,   // 209 //
    0x4A,   // 210 //
    0x4F,   // 211 //
    0x00,   // 212 //
    0x50,   // 213 //
    0x4B,   // 214 //
    0xFE,   // 215 //
    0x00,   // 216 //
    0x3F,   // 217 //
    0x4B,   // 218 //
    0x49,   // 219 //
    0x41,   // 220 //
    0x00,   // 221 //
    0x3D,   // 222 //
    0x3E,   // 223 //
    0x4B,   // 224 //
    0x51,   // 225 //
    0x50,   // 226 //
    0x00,   // 227 //
    0x55,   // 228 //
    0x4B,   // 229 //
    0x51,   // 230 //
    0x4E,   // 231 //
    0x00,   // 232 //
    0x43,   // 233 //
    0x4E,   // 234 //
    0x41,   // 235 //
    0x3D,   // 236 //
    0x50,   // 237 //
    0xFE,   // 238 //
    0x00,   // 239 //
    0x3D,   // 240 //
    0x3F,   // 241 //
    0x44,   // 242 //
    0x45,   // 243 //
    0x41,   // 244 //
    0x52,   // 245 //
    0x41,   // 246 //
    0x49,   // 247 //
    0x41,   // 248 //
    0x4A,   // 249 //
    0x50,   // 250 //
    0xFE,   // 251 //
    0x00,   // 252 //
    0x4B,   // 253 //
    0x42,   // 254 //
    0x00,   // 255 //
    0x4F,   // 256 //
    0x45,   // 257 //
    0x4A,   // 258 //
    0x43,   // 259 //
    0x48,   // 260 //
    0x41,   // 261 //
    0x44,   // 262 //
    0x3D,   // 263 //
    0x4A,   // 264 //
    0x40,   // 265 //
    0x41,   // 266 //
    0x40,   // 267 //
    0x48,   // 268 //
    0x55,   // 269 //
    0xFE,   // 270 //
    0x00,   // 271 //
    0x4B,   // 272 //
    0x52,   // 273 //
    0x41,   // 274 //
    0x4E,   // 275 //
    0x3F,   // 276 //
    0x4B,   // 277 //
    0x49,   // 278 //
    0x45,   // 279 //
    0x4A,   // 280 //
    0x43,   // 281 //
    0x00,   // 282 //
    0x3D,   // 283 //
    0x48,   // 284 //
    0x48,   // 285 //
    0x00,   // 286 //
    0x3D,   // 287 //
    0x40,   // 288 //
    0x52,   // 289 //
    0x41,   // 290 //
    0x4E,   // 291 //
    0x4F,   // 292 //
    0x45,   // 293 //
    0x50,   // 294 //
    0x55,   // 295 //
    0x01,   // 296 //
    0xFE,   // 297 //
    0x00,   // 298 //
    0x00,   // 299 //
    0x1F,   // 300 //
    0x2B,   // 301 //
    0x2A,   // 302 //
    0x23,   // 303 //
    0x2E,   // 304 //
    0x1D,   // 305 //
    0x30,   // 306 //
    0x31,   // 307 //
    0x28,   // 308 //
    0x1D,   // 309 //
    0x30,   // 310 //
    0x25,   // 311 //
    0x2B,   // 312 //
    0x2A,   // 313 //
    0x2F,   // 314 //
    0xFE,   // 315 //
    0x00,   // 316 //
    0x00,   // 317 //
    0x00,   // 318 //
    0x00,   // 319 //
    0x00,   // 320 //
    0x00,   // 321 //
    0x00,   // 322 //
    0x00,   // 323 //
    0x00,   // 324 //
    0x00,   // 325 //
    0x24,   // 326 //
    0x21,   // 327 //
    0x2E,   // 328 //
    0x2B,   // 329 //
    0x1A,   // 330 //
    0x1A,   // 331 //
    0xFE,   // 332 //
    0x00,   // 333 //
    0x00    // 334 //
};

// Offset of each of the 17 lines in Ending_msg_text; no code reads this table.
USHORT Ending_msg_ofs_tbl[17] =
{
    0x0000,   // 0 //
    0x0014,   // 1 //
    0x002D,   // 2 //
    0x0042,   // 3 //
    0x0057,   // 4 //
    0x0068,   // 5 //
    0x007D,   // 6 //
    0x008E,   // 7 //
    0x00A2,   // 8 //
    0x00AF,   // 9 //
    0x00C0,   // 10 //
    0x00D9,   // 11 //
    0x00F0,   // 12 //
    0x00FD,   // 13 //
    0x0110,   // 14 //
    0x012B,   // 15 //
    0x013D    // 16 //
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
    0xFE    // 0 //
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
// and y. Byte +2 is never read. Every record has bit 0x20 set (0x20 and 0x21 alike), so
// Ending_stat_flg_set always leaves the shown flag 0 and no record is drawn.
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

// 22 row pointers in entry order; entries 1, 6, 17, 18 and 20 share Ending_msg_row_fe.
UCHAR* Ending_msg_row_tbl[22] =
{
    Ending_msg_text,           // 0 //
    Ending_msg_row_fe,         // 1 //
    Ending_msg_text + 0x14,    // 2 //
    Ending_msg_text + 0x2D,    // 3 //
    Ending_msg_text + 0x42,    // 4 //
    Ending_msg_text + 0x57,    // 5 //
    Ending_msg_row_fe,         // 6 //
    Ending_msg_text + 0x68,    // 7 //
    Ending_msg_text + 0x7D,    // 8 //
    Ending_msg_text + 0x8E,    // 9 //
    Ending_msg_text + 0xA2,    // 10 //
    Ending_msg_text + 0xAF,    // 11 //
    Ending_msg_text + 0xC0,    // 12 //
    Ending_msg_text + 0xD9,    // 13 //
    Ending_msg_text + 0xF0,    // 14 //
    Ending_msg_text + 0xFD,    // 15 //
    Ending_msg_text + 0x110,   // 16 //
    Ending_msg_row_fe,         // 17 //
    Ending_msg_row_fe,         // 18 //
    Ending_msg_text + 0x12B,   // 19 //
    Ending_msg_row_fe,         // 20 //
    Ending_msg_text + 0x13D    // 21 //
};
// Typing delay per message character: Ending_main moves to the next character once its frame
// count exceeds the entry. Indexed by Ending_msg_row_cnt.
UCHAR Ending_msg_char_cnt_tbl[300] =
{
    0x05,   // 0 //
    0x03,   // 1 //
    0x05,   // 2 //
    0x05,   // 3 //
    0x03,   // 4 //
    0x03,   // 5 //
    0x05,   // 6 //
    0x0A,   // 7 //
    0x05,   // 8 //
    0x03,   // 9 //
    0x05,   // 10 //
    0x05,   // 11 //
    0x05,   // 12 //
    0x03,   // 13 //
    0x05,   // 14 //
    0x03,   // 15 //
    0x06,   // 16 //
    0x04,   // 17 //
    0x05,   // 18 //
    0x05,   // 19 //
    0x03,   // 20 //
    0x05,   // 21 //
    0x05,   // 22 //
    0x05,   // 23 //
    0x0A,   // 24 //
    0x05,   // 25 //
    0x03,   // 26 //
    0x0A,   // 27 //
    0x05,   // 28 //
    0x03,   // 29 //
    0x03,   // 30 //
    0x05,   // 31 //
    0x0A,   // 32 //
    0x03,   // 33 //
    0x05,   // 34 //
    0x05,   // 35 //
    0x03,   // 36 //
    0x05,   // 37 //
    0x05,   // 38 //
    0x05,   // 39 //
    0x04,   // 40 //
    0x05,   // 41 //
    0x05,   // 42 //
    0x03,   // 43 //
    0x0A,   // 44 //
    0x05,   // 45 //
    0x03,   // 46 //
    0x05,   // 47 //
    0x03,   // 48 //
    0x05,   // 49 //
    0x05,   // 50 //
    0x03,   // 51 //
    0x03,   // 52 //
    0x05,   // 53 //
    0x0A,   // 54 //
    0x05,   // 55 //
    0x03,   // 56 //
    0x05,   // 57 //
    0x03,   // 58 //
    0x05,   // 59 //
    0x05,   // 60 //
    0x03,   // 61 //
    0x05,   // 62 //
    0x0A,   // 63 //
    0x05,   // 64 //
    0x03,   // 65 //
    0x03,   // 66 //
    0x05,   // 67 //
    0x0A,   // 68 //
    0x03,   // 69 //
    0x05,   // 70 //
    0x03,   // 71 //
    0x05,   // 72 //
    0x03,   // 73 //
    0x05,   // 74 //
    0x03,   // 75 //
    0x05,   // 76 //
    0x03,   // 77 //
    0x05,   // 78 //
    0x05,   // 79 //
    0x05,   // 80 //
    0x03,   // 81 //
    0x05,   // 82 //
    0x0A,   // 83 //
    0x03,   // 84 //
    0x03,   // 85 //
    0x05,   // 86 //
    0x0A,   // 87 //
    0x05,   // 88 //
    0x03,   // 89 //
    0x05,   // 90 //
    0x03,   // 91 //
    0x05,   // 92 //
    0x06,   // 93 //
    0x03,   // 94 //
    0x05,   // 95 //
    0x03,   // 96 //
    0x0A,   // 97 //
    0x03,   // 98 //
    0x05,   // 99 //
    0x0A,   // 100 //
    0x05,   // 101 //
    0x03,   // 102 //
    0x05,   // 103 //
    0x03,   // 104 //
    0x05,   // 105 //
    0x03,   // 106 //
    0x05,   // 107 //
    0x05,   // 108 //
    0x0A,   // 109 //
    0x05,   // 110 //
    0x03,   // 111 //
    0x05,   // 112 //
    0x05,   // 113 //
    0x03,   // 114 //
    0x03,   // 115 //
    0x05,   // 116 //
    0x0A,   // 117 //
    0x05,   // 118 //
    0x03,   // 119 //
    0x05,   // 120 //
    0x03,   // 121 //
    0x05,   // 122 //
    0x0A,   // 123 //
    0x05,   // 124 //
    0x05,   // 125 //
    0x03,   // 126 //
    0x05,   // 127 //
    0x05,   // 128 //
    0x05,   // 129 //
    0x03,   // 130 //
    0x0A,   // 131 //
    0x05,   // 132 //
    0x03,   // 133 //
    0x05,   // 134 //
    0x05,   // 135 //
    0x03,   // 136 //
    0x05,   // 137 //
    0x0A,   // 138 //
    0x03,   // 139 //
    0x05,   // 140 //
    0x0A,   // 141 //
    0x05,   // 142 //
    0x05,   // 143 //
    0x03,   // 144 //
    0x05,   // 145 //
    0x05,   // 146 //
    0x03,   // 147 //
    0x03,   // 148 //
    0x0A,   // 149 //
    0x05,   // 150 //
    0x03,   // 151 //
    0x05,   // 152 //
    0x03,   // 153 //
    0x05,   // 154 //
    0x05,   // 155 //
    0x06,   // 156 //
    0x05,   // 157 //
    0x05,   // 158 //
    0x03,   // 159 //
    0x05,   // 160 //
    0x03,   // 161 //
    0x03,   // 162 //
    0x05,   // 163 //
    0x0A,   // 164 //
    0x05,   // 165 //
    0x03,   // 166 //
    0x05,   // 167 //
    0x03,   // 168 //
    0x0A,   // 169 //
    0x05,   // 170 //
    0x03,   // 171 //
    0x05,   // 172 //
    0x03,   // 173 //
    0x05,   // 174 //
    0x05,   // 175 //
    0x0A,   // 176 //
    0x05,   // 177 //
    0x03,   // 178 //
    0x05,   // 179 //
    0x0A,   // 180 //
    0x05,   // 181 //
    0x03,   // 182 //
    0x05,   // 183 //
    0x03,   // 184 //
    0x05,   // 185 //
    0x03,   // 186 //
    0x05,   // 187 //
    0x03,   // 188 //
    0x03,   // 189 //
    0x05,   // 190 //
    0x05,   // 191 //
    0x0A,   // 192 //
    0x05,   // 193 //
    0x03,   // 194 //
    0x05,   // 195 //
    0x03,   // 196 //
    0x05,   // 197 //
    0x03,   // 198 //
    0x0A,   // 199 //
    0x03,   // 200 //
    0x05,   // 201 //
    0x03,   // 202 //
    0x03,   // 203 //
    0x05,   // 204 //
    0x0A,   // 205 //
    0x05,   // 206 //
    0x03,   // 207 //
    0x03,   // 208 //
    0x05,   // 209 //
    0x0A,   // 210 //
    0x05,   // 211 //
    0x05,   // 212 //
    0x03,   // 213 //
    0x03,   // 214 //
    0x05,   // 215 //
    0x03,   // 216 //
    0x05,   // 217 //
    0x05,   // 218 //
    0x03,   // 219 //
    0x03,   // 220 //
    0x05,   // 221 //
    0x03,   // 222 //
    0x05,   // 223 //
    0x03,   // 224 //
    0x05,   // 225 //
    0x05,   // 226 //
    0x03,   // 227 //
    0x05,   // 228 //
    0x0A,   // 229 //
    0x05,   // 230 //
    0x03,   // 231 //
    0x05,   // 232 //
    0x05,   // 233 //
    0x05,   // 234 //
    0x03,   // 235 //
    0x05,   // 236 //
    0x03,   // 237 //
    0x05,   // 238 //
    0x05,   // 239 //
    0x03,   // 240 //
    0x05,   // 241 //
    0x05,   // 242 //
    0x05,   // 243 //
    0x03,   // 244 //
    0x05,   // 245 //
    0x03,   // 246 //
    0x05,   // 247 //
    0x05,   // 248 //
    0x03,   // 249 //
    0x05,   // 250 //
    0x03,   // 251 //
    0x05,   // 252 //
    0x05,   // 253 //
    0x0A,   // 254 //
    0x03,   // 255 //
    0x05,   // 256 //
    0x03,   // 257 //
    0x0A,   // 258 //
    0x03,   // 259 //
    0x05,   // 260 //
    0x05,   // 261 //
    0x03,   // 262 //
    0x05,   // 263 //
    0x05,   // 264 //
    0x03,   // 265 //
    0x05,   // 266 //
    0x05,   // 267 //
    0x06,   // 268 //
    0x01,   // 269 //
    0x05,   // 270 //
    0x03,   // 271 //
    0x05,   // 272 //
    0x05,   // 273 //
    0x05,   // 274 //
    0x03,   // 275 //
    0x05,   // 276 //
    0x03,   // 277 //
    0x05,   // 278 //
    0x03,   // 279 //
    0x05,   // 280 //
    0x03,   // 281 //
    0x03,   // 282 //
    0x05,   // 283 //
    0x05,   // 284 //
    0x01,   // 285 //
    0x01,   // 286 //
    0x01,   // 287 //
    0x01,   // 288 //
    0x01,   // 289 //
    0x01,   // 290 //
    0x01,   // 291 //
    0x01,   // 292 //
    0x01,   // 293 //
    0x05,   // 294 //
    0x03,   // 295 //
    0x05,   // 296 //
    0x03,   // 297 //
    0x04,   // 298 //
    0x03    // 299 //
};
// 16-byte word-aligned block: Ending_init copies SaveData.ExData3[8..19] into G.ExData[4..51]
// with three structure assignments.
typedef struct
{
    ULONG Word[4]; // one 16-byte ranking/run-time record, copied as a unit
} ENDING_EXDATA_COPY;

// G.SaveData.ExData3 from word 8 on: three 16-byte ranking records then three run times (the
// save-data counterpart of G.ExData[4..63]). The view starts at G so that the field offsets stay
// constant.
typedef struct
{
    USHORT Rank;     // low byte: the G.ExData[3] mode value RESULT.C stored with the run
    SHORT Recorded;  // set to 1 by RESULT.C once a run is stored
    ULONG Time[3];   // the three time counters of the stored run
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
//   flg     bit 0 draw, bit 2 colour fades in, bit 3 colour fades out (no code sets bit 3).
//           Ending_result_flg_set stores Val (0, 1 or 5) and Ending_fade_unk stores 0 or 5 (draw + fade in).
//   attr    bit 0x20 keeps the record off (its flg is cleared every frame).
//   ot      ordering-table index, the quads go to G.pOt1 + ot.
//   row     row number in Ending_glyph_idx_tbl (the row starts after `row` 0xFF bytes).
//   x       screen x of the first glyph; each glyph advances it by its w.
//   y       screen y.
//   colour  RGB added to the POLY_FT4 code word. The fades step it by Ending_scrl_spd.
//           Fade in ends once it exceeds 0xF0F0EF and then sets it to 0x808080, so it passes
//           0x808080 on the way. Fade out ends, with flg and colour 0, only when the signed
//           value exceeds 0x80807F after a step.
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
// "CONGRATULATIONS!!", first record of the result page (slot mask bits 13..17); its flg also gates
// Ending_draw_rank and its colour tints the time digits
#define END_REC_CONGRATS  13
#define END_REC_ITEM_A    18   // reward image, glyph 54 (Ending_item_ck(15))
#define END_REC_ITEM_B    19   // reward image, glyph 55 (Ending_item_ck(17))
#define END_REC_ITEM_C    20   // reward image, glyph 56 (Ending_item_ck(18))
#define END_REC_HUNK      31   // "HUNK"
#define END_REC_TOFU      32   // "TOFU"

// Font and image glyphs of the result screen, 62 records; records 57..61 are not reached through
// Ending_glyph_idx_tbl. Ending_glyph_idx_tbl holds glyphs 0..56 (largest 0x38, row 29), and
// Ending_draw_rank reads glyphs 23..38 through the time digits (Ending_score_set stores
// digit + 23, 32, 28, 0x24 and 0x26). No code writes the index list, so nothing else can be drawn.
// The letters noted below are the ones the rows of Ending_glyph_idx_tbl spell; for the digits,
// glyph = digit + 23.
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
// 32 are set by number. Records 2, 3, 22, 25, 26, 29 and 30 have attr bit 0x20 and are never
// shown, including where the slot masks of cases 9, 12, 15, 18 and 20 of Ending_fade_unk name
// them.
//      flg  attr  ot  row   x    y    colour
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
    // row  0: "CONGRATULATIONS!!"
    0x02,   // 0 //
    0x0D,   // 1 //
    0x0C,   // 2 //
    0x06,   // 3 //
    0x0F,   // 4 //
    0x00,   // 5 //
    0x11,   // 6 //
    0x12,   // 7 //
    0x0A,   // 8 //
    0x00,   // 9 //
    0x11,   // 10 //
    0x08,   // 11 //
    0x0D,   // 12 //
    0x0C,   // 13 //
    0x10,   // 14 //
    0x22,   // 15 //
    0x22,   // 16 //
    0xFF,   // 17 //
    // row  1: "CLEAR GAME"
    0x02,   // 18 //
    0x0A,   // 19 //
    0x04,   // 20 //
    0x00,   // 21 //
    0x0F,   // 22 //
    0x26,   // 23 //
    0x06,   // 24 //
    0x00,   // 25 //
    0x0B,   // 26 //
    0x04,   // 27 //
    0xFF,   // 28 //
    // row  2: "LEON A"
    0x0A,   // 29 //
    0x04,   // 30 //
    0x0D,   // 31 //
    0x0C,   // 32 //
    0x26,   // 33 //
    0x00,   // 34 //
    0xFF,   // 35 //
    // row  3: "CLAIRE A"
    0x02,   // 36 //
    0x0A,   // 37 //
    0x00,   // 38 //
    0x08,   // 39 //
    0x0F,   // 40 //
    0x04,   // 41 //
    0x26,   // 42 //
    0x00,   // 43 //
    0xFF,   // 44 //
    // row  4: "LEON B"
    0x0A,   // 45 //
    0x04,   // 46 //
    0x0D,   // 47 //
    0x0C,   // 48 //
    0x26,   // 49 //
    0x01,   // 50 //
    0xFF,   // 51 //
    // row  5: "CLAIRE B"
    0x02,   // 52 //
    0x0A,   // 53 //
    0x00,   // 54 //
    0x08,   // 55 //
    0x0F,   // 56 //
    0x04,   // 57 //
    0x26,   // 58 //
    0x01,   // 59 //
    0xFF,   // 60 //
    // row  6: "RANKING"
    0x0F,   // 61 //
    0x00,   // 62 //
    0x0C,   // 63 //
    0x09,   // 64 //
    0x08,   // 65 //
    0x0C,   // 66 //
    0x06,   // 67 //
    0xFF,   // 68 //
    // row  7: "A"
    0x00,   // 69 //
    0xFF,   // 70 //
    // row  8: "B"
    0x01,   // 71 //
    0xFF,   // 72 //
    // row  9: "C"
    0x02,   // 73 //
    0xFF,   // 74 //
    // row 10: "D"
    0x03,   // 75 //
    0xFF,   // 76 //
    // row 11: "E"
    0x04,   // 77 //
    0xFF,   // 78 //
    // row 12: "TOTAL TIME"
    0x11,   // 79 //
    0x0D,   // 80 //
    0x11,   // 81 //
    0x00,   // 82 //
    0x0A,   // 83 //
    0x26,   // 84 //
    0x11,   // 85 //
    0x08,   // 86 //
    0x0B,   // 87 //
    0x04,   // 88 //
    0xFF,   // 89 //
    // row 13: "NUMBER OF SAVES"
    0x0C,   // 90 //
    0x12,   // 91 //
    0x0B,   // 92 //
    0x01,   // 93 //
    0x04,   // 94 //
    0x0F,   // 95 //
    0x26,   // 96 //
    0x0D,   // 97 //
    0x05,   // 98 //
    0x26,   // 99 //
    0x10,   // 100 //
    0x00,   // 101 //
    0x13,   // 102 //
    0x04,   // 103 //
    0x10,   // 104 //
    0xFF,   // 105 //
    // row 14: "YOUR REWARD"
    0x16,   // 106 //
    0x0D,   // 107 //
    0x12,   // 108 //
    0x0F,   // 109 //
    0x26,   // 110 //
    0x0F,   // 111 //
    0x04,   // 112 //
    0x14,   // 113 //
    0x00,   // 114 //
    0x0F,   // 115 //
    0x03,   // 116 //
    0xFF,   // 117 //
    // row 15: "CHECK ITEM BOX!!"
    0x02,   // 118 //
    0x07,   // 119 //
    0x04,   // 120 //
    0x02,   // 121 //
    0x09,   // 122 //
    0x26,   // 123 //
    0x08,   // 124 //
    0x11,   // 125 //
    0x04,   // 126 //
    0x0B,   // 127 //
    0x26,   // 128 //
    0x01,   // 129 //
    0x0D,   // 130 //
    0x15,   // 131 //
    0x22,   // 132 //
    0x22,   // 133 //
    0xFF,   // 134 //
    // row 16: image glyph 43
    0x2B,   // 135 //
    0xFF,   // 136 //
    // row 17: image glyph 44
    0x2C,   // 137 //
    0xFF,   // 138 //
    // row 18: image glyph 45
    0x2D,   // 139 //
    0xFF,   // 140 //
    // row 19: image glyph 46
    0x2E,   // 141 //
    0xFF,   // 142 //
    // row 20: image glyph 47
    0x2F,   // 143 //
    0xFF,   // 144 //
    // row 21: image glyph 48
    0x30,   // 145 //
    0xFF,   // 146 //
    // row 22: image glyph 49
    0x31,   // 147 //
    0xFF,   // 148 //
    // row 23: image glyph 50
    0x32,   // 149 //
    0xFF,   // 150 //
    // row 24: image glyph 51
    0x33,   // 151 //
    0xFF,   // 152 //
    // row 25: image glyph 52
    0x34,   // 153 //
    0xFF,   // 154 //
    // row 26: image glyph 53
    0x35,   // 155 //
    0xFF,   // 156 //
    // row 27: image glyph 54
    0x36,   // 157 //
    0xFF,   // 158 //
    // row 28: image glyph 55
    0x37,   // 159 //
    0xFF,   // 160 //
    // row 29: image glyph 56
    0x38,   // 161 //
    0xFF,   // 162 //
    // row 30: "HUNK"
    0x07,   // 163 //
    0x12,   // 164 //
    0x0C,   // 165 //
    0x09,   // 166 //
    0xFF,   // 167 //
    // row 31: "TOFU"
    0x11,   // 168 //
    0x0D,   // 169 //
    0x05,   // 170 //
    0x12,   // 171 //
    0xFF    // 172 //
};
// File numbers read by Ending_tim_load, indexed by Tim_no & 0xFF. Entries 0-8 are
// END10_TIM..END18_TIM (FILECODE.H). Call sites pass Tim_no 0-8 only, so entries 9-11 are never
// selected; they are zero on disc 2 and differ in the other build.
#ifdef DISC2
USHORT Ending_tim_sect_tbl[12] =
{
    0x009A,   // 0 //
    0x009B,   // 1 //
    0x009C,   // 2 //
    0x009D,   // 3 //
    0x009E,   // 4 //
    0x009F,   // 5 //
    0x00A0,   // 6 //
    0x00A1,   // 7 //
    0x00A2,   // 8 //
    0x0000,   // 9 //
    0x0000,   // 10 //
    0x0000    // 11 //
};
#else
USHORT Ending_tim_sect_tbl[12] =
{
    0x009A,   // 0 //
    0x009B,   // 1 //
    0x009C,   // 2 //
    0x009D,   // 3 //
    0x009E,   // 4 //
    0x009F,   // 5 //
    0x00A0,   // 6 //
    0x00A1,   // 7 //
    0x00A2,   // 8 //
    0xF0D2,   // 9 //
    0x0014,   // 10 //
    0x0000    // 11 //
};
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
     0x1 fade-in from black running, 0x2 fade to black running
     0x4 select Ending_exit after the fade to black (never set)
     0x8 select the scene handler after the fade to black
     0x10/0x20/0x40 put reward item 15/17/18 in the next game's item box
     0x80 a reward item was not already owned
     0x100/0x200 Zapping_flg bit 0x13/0x14 was set by this clear
     0x400 scenario B, Zapping_flg bit 0x12 set and Item_flg bit 0x9C clear
     0x800 the next fade-in uses background mode 0
     0x1000 the next fade-in switches on the Ending_result_slot_mask_a records
     0x2000 clear the result records when the fade to black ends
     0x10000 Zapping_flg bit 0x15 was set by this clear */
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
        (((VOID (*)(VOID))Ending_fade_tbl[Ending_fade_flg_0])());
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
    BGMCTR bgm_ctr[4];    // BGM control block handed to Snd_bgm_ctr

    Snd_bgm_fade_ON(0xB4, 24);
    G.Status_flg &= ~STAT_CINESCO;
    Bg_set_mode(2, 0);
    Main.Bg_chg_flg = 0;
    Pad_rep_set(0xF01C, 0x308);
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
    INT wait_cnt;   // frames to wait before exiting (60)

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
    SHORT Wait_tbl[2] = { 600, 1200 };    // unused, initialised
    // Only element 0 of bgm_ctr is written.
    BGMCTR bgm_ctr[4];    // BGM control block handed to Snd_bgm_ctr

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
        // cases 8 and 11 both leave Ending_step_f at 1, so the count-40 tests of cases 9 and 12
        // never pass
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
    ENDING_RESULT_REC* pRec;    // walking result-record pointer
    ENDING_GLYPH* pGlyph;       // current glyph's metrics (Ending_glyph_Tbl[ch_idx])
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
    ENDING_GLYPH* pGlyph;   // current time/save-count glyph metrics
    INT dig_idx;            // Ending_time_dgt_0 index, counts down from 9
    USHORT x_end;           // current glyph's bottom-right screen x
    USHORT y_end;           // current glyph's bottom-right screen y
    UCHAR u_end;            // current glyph's bottom-right texel u
    UCHAR v_end;            // current glyph's bottom-right texel v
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
    ENDING_RESULT_REC* pRec;    // walking result-record pointer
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
    INT idx;    // reused: Item_work scan index (11 slots), then Item_boxwork scan index (64 slots)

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
    BOOL ex_save;       // true when STAT_EX_SAVE is set on entry
    register GLOBAL* pG = &G;  // local alias for &G
    ULONG flg_res;      // STAT_EX_SAVE bit, tested to set ex_save; later Flg_ck results
    ULONG status;       // snapshot of G.Status_flg
    INT cnt;            // Extreme Battle record-reset loop counter, later the next item box slot
    // per-Dummy8[1]-case save-area id
    UCHAR save_area[6] =
    {
        0x0F,   // 0 //
        0x10,   // 1 //
        0x0F,   // 2 //
        0x10,   // 3 //
        0x11,   // 4 //
        0x12    // 5 //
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
    // Flg_on counts from the top bit: 6 is STAT_SPECIAL_RUN, 0x11 is STAT_EX_SAVE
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
    ULONG* pInit_buf;   // loaded init-table buffer (array of SAVE_DATA, one per Dummy8[1] case)

    pInit_buf = (ULONG*)Ending_inittbl_area_0;
    Cd_read(INIT_TBL_DAT, pInit_buf, 1, (UCHAR*)"Init tbl");
    memcpy16((ULONG*)&G.SaveData, (ULONG*)&((SAVE_DATA*)pInit_buf)[(UINT)G.Dummy8[1]], 0x798);
    return;
}

static VOID Ending_tim_load(UINT Tim_no)
{
    ULONG read_ret;     // Cd_read's result, compared with 0xFFFFFFFF

    read_ret = Cd_read((UINT)*(Ending_tim_sect_tbl + (Tim_no & 0xFF)), (ULONG*)TIMFile, 0, (UCHAR*)"END_TIM_LD");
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
    ULONG Se;   // sound-effect code for a newly typed character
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
    LONG rem_cnt;               // remaining status records to draw (starts at 0xC)
    ENDING_STAT_REC* pStat;     // walking status-record pointer
    POLY_FT4* pPrim;            // next primitive slot
    ENDING_STAT_GLYPH* pGlyph;  // current record's glyph metrics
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
        if ((pFlg[1] & 0x20) != 0)
        {
            *pFlg = 0;
        }
        slot_no++;
        pFlg += 8;
    } while (slot_no < 0xC);
    return;
}

