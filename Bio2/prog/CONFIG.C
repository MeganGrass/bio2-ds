/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\CONFIG.C
 */

#include "DEF\TYPES.H"
#include "ROOM.H"
#include <ASM.H>
#include <LIBCD.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <STDLIB.H>
#include <STRINGS.H>
#include "CONFIG.H"
#include "PAD.H"
#include "SND.H"
#include "MAIN.H"
#include "CD.H"
#include "ESP_R.H"
#include "MONITOR.H"
#include "SCE1.H"
#include "SELECT.H"
#include "ST_SUB00.H"
#include "DOOR.H"
#include "PLAYER.H"
#include "PL_WEP.H"
#include "SCE2.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"

#define CNF_SE(id) Snd_se_stad((id), (VECTOR*)0)

// first sprite (Cnf_work index) and sprite count of each option row
MODE Cnf_st[CNF_ROW_COUNT] =
{
    { 0x00, 14 },   // 0 //
    { 0x0E, 25 },   // 1 //
    { 0x27,  5 },   // 2 //
    { 0x2C, 16 },   // 3 //
    { 0x3C,  2 },   // 4 //
    { 0x3E,  6 },   // 5 //
};

// glyph u, v, w, h in the CONFIG TIM page; 72 glyphs
UCHAR Cnf_char[72][4] =
{
    { 0x00, 0x00, 13, 14 }, // 0 //
    { 0x0F, 0x00, 13, 14 }, // 1 //
    { 0x1D, 0x00, 13, 14 }, // 2 //
    { 0x2B, 0x00, 13, 14 }, // 3 //
    { 0x3A, 0x00, 11, 14 }, // 4 //
    { 0x47, 0x00, 11, 14 }, // 5 //
    { 0x54, 0x00, 14, 14 }, // 6 //
    { 0xE1, 0x0E, 12, 14 }, // 7 //
    { 0x66, 0x00,  6, 14 }, // 8 //
    { 0x70, 0x00, 13, 14 }, // 9 //
    { 0x7F, 0x00, 11, 14 }, // 10 //
    { 0x8C, 0x00, 14, 14 }, // 11 //
    { 0x9A, 0x00, 13, 14 }, // 12 //
    { 0xA8, 0x00, 14, 14 }, // 13 //
    { 0xB7, 0x00, 11, 14 }, // 14 //
    { 0xC5, 0x00, 13, 14 }, // 15 //
    { 0xD4, 0x00, 10, 14 }, // 16 //
    { 0xE1, 0x00, 12, 14 }, // 17 //
    { 0xEE, 0x00, 13, 14 }, // 18 //
    { 0x00, 0x0E, 14, 14 }, // 19 //
    { 0x0E, 0x0E, 14, 14 }, // 20 //
    { 0x1C, 0x0E, 14, 14 }, // 21 //
    { 0x2A, 0x0E, 14, 14 }, // 22 //
    { 0x38, 0x0E, 14, 14 }, // 23 //
    { 0x46, 0x0E, 14, 14 }, // 24 //
    { 0x54, 0x0E, 14, 14 }, // 25 //
    { 0x62, 0x0E, 14, 14 }, // 26 //
    { 0x70, 0x0E, 14, 14 }, // 27 //
    { 0x7E, 0x0E, 14, 14 }, // 28 //
    { 0x8C, 0x0E, 14, 14 }, // 29 //
    { 0x9A, 0x0E, 14, 14 }, // 30 //
    { 0xA8, 0x0E, 14, 14 }, // 31 //
    { 0xB6, 0x0E, 14, 14 }, // 32 //
    { 0xC6, 0x0E,  8, 14 }, // 33 //
    { 0xF0, 0x0E, 10, 14 }, // 34 //
    { 0x20, 0x30, 14, 14 }, // 35 //
    { 0xF0, 0x0E, 10, 14 }, // 36 //
    { 0xD3, 0x0F, 11, 14 }, // 37 //
    { 0xA4, 0x30, 90, 14 }, // 38 //
    { 0x28, 0x20, 72, 16 }, // 39 //
    { 0x37, 0x30, 41, 16 }, // 40 //
    { 0x70, 0x20, 72, 16 }, // 41 //
    { 0x70, 0x30, 72, 16 }, // 42 //
    { 0x00, 0x20, 14, 14 }, // 43 //
    { 0x0E, 0x20, 14, 14 }, // 44 //
    { 0x00, 0x30, 14, 14 }, // 45 //
    { 0x0E, 0x30, 14, 14 }, // 46 //
    { 0xB8, 0x20, 71, 16 }, // 47 //
    { 0xB8, 0x30, 71, 16 }, // 48 //
    { 0x94, 0x20,  2,  5 }, // 49 //
    { 0x94, 0x20,  2,  1 }, // 50 //
    { 0x94, 0x20,  2,  3 }, // 51 //
    { 0x1C, 0x38, 64,  8 }, // 52 //
    { 0x1C, 0x38, 42,  8 }, // 53 //
    { 0x1C, 0x38, 20,  8 }, // 54 //
    { 0x60, 0x30, 13, 14 }, // 55 //
    { 0x00, 0x40, 64, 48 }, // 56 //
    { 0x00, 0x70, 64, 48 }, // 57 //
    { 0x00, 0xA0, 64, 48 }, // 58 //
    { 0x40, 0x40, 64, 48 }, // 59 //
    { 0x40, 0x70, 64, 48 }, // 60 //
    { 0x40, 0xA0, 64, 48 }, // 61 //
    { 0x80, 0x40, 64, 48 }, // 62 //
    { 0x80, 0x70, 64, 48 }, // 63 //
    { 0x80, 0xA0, 62, 46 }, // 64 //
    { 0x00, 0xD0, 62, 46 }, // 65 //
    { 0xC0, 0x70, 62, 46 }, // 66 //
    { 0x40, 0xD0, 62, 46 }, // 67 //
    { 0xC0, 0xA0, 62, 46 }, // 68 //
    { 0x80, 0xD0, 62, 46 }, // 69 //
    { 0xC0, 0x40, 62, 46 }, // 70 //
    { 0xC0, 0xD0, 62, 46 }  // 71 //
};

// flags, row, otz, glyph sequence, x, y; rows 6-8 are the background tiles and the scrolling marquee rows
CNF_SPR Cnf_work[CNF_SPR_COUNT] =
{
    { 0x27, 0, 10, 0x11,   37,  77 },   // 0 //
    { 0x05, 0, 10, 0x37,   37,  95 },   // 1 //
    { 0x05, 0, 10, 0x12,   37, 113 },   // 2 //
    { 0x05, 0, 10, 0x13,   37, 131 },   // 3 //
    { 0x05, 0, 10, 0x14,   37, 149 },   // 4 //
    { 0x05, 0, 10, 0x15,   37, 174 },   // 5 //
    { 0x40, 0, 10, 0x1A,  206,  77 },   // 6 //
    { 0x40, 0, 10, 0x1B,  206,  77 },   // 7 //
    { 0x40, 0, 10, 0x1C,  206,  77 },   // 8 //
    { 0x40, 0, 10, 0x16,  210, 113 },   // 9 //
    { 0x40, 0, 10, 0x17,  176, 113 },   // 10 //
    { 0x40, 0, 10, 0x38,  234,  95 },   // 11 //
    { 0x40, 0, 10, 0x1E,  226,  95 },   // 12 //
    { 0x01, 0, 10, 0x10,  125,  51 },   // 13 //
    { 0x40, 1, 10, 0x1A,  195,  20 },   // 14 //
    { 0x40, 1, 10, 0x1B,  195,  20 },   // 15 //
    { 0x40, 1, 10, 0x1C,  195,  20 },   // 16 //
    { 0x05, 1, 10, 0x15,  209,  37 },   // 17 //
    { 0x00, 1, 10, 0x28,  181,  20 },   // 18 //
    { 0x01, 1, 11, 0x29,  181,  20 },   // 19 //
    { 0x00, 1, 10, 0x2A,  270,  20 },   // 20 //
    { 0x01, 1, 11, 0x2B,  270,  20 },   // 21 //
    { 0x00, 1, 10, 0x2D,   31,  89 },   // 22 //
    { 0x00, 1, 10, 0x27,  239, 137 },   // 23 //
    { 0x00, 1, 10, 0x26,  202, 157 },   // 24 //
    { 0x00, 1, 10, 0x24,  202, 117 },   // 25 //
    { 0x00, 1, 10, 0x25,  181, 137 },   // 26 //
    { 0x00, 1, 10, 0x2D,   31,  89 },   // 27 //
    { 0x00, 1, 10, 0x27,  239, 137 },   // 28 //
    { 0x00, 1, 10, 0x26,  202, 157 },   // 29 //
    { 0x00, 1, 10, 0x24,  202, 117 },   // 30 //
    { 0x00, 1, 10, 0x2C,  164, 137 },   // 31 //
    { 0x00, 1, 10, 0x30,   50,  91 },   // 32 //
    { 0x00, 1, 10, 0x27,  239, 137 },   // 33 //
    { 0x00, 1, 10, 0x26,  202, 157 },   // 34 //
    { 0x00, 1, 10, 0x24,  202, 117 },   // 35 //
    { 0x00, 1, 10, 0x25,  181, 137 },   // 36 //
    { 0x00, 1, 10, 0x2F,  123,  91 },   // 37 //
    { 0x00, 1, 10, 0x2E,  136,  91 },   // 38 //
    { 0x05, 2, 10, 0x38,  111, 110 },   // 39 //
    { 0x05, 2, 10, 0x1E,  180, 110 },   // 40 //
    { 0x05, 2, 10, 0x15,  138, 167 },   // 41 //
    { 0x01, 2, 10, 0x21,  154, 110 },   // 42 //
    { 0x01, 2, 10, 0x37,  108,  51 },   // 43 //
    { 0x05, 3, 10, 0x16,   37,  83 },   // 44 //
    { 0x05, 3, 10, 0x18,   37, 108 },   // 45 //
    { 0x05, 3, 10, 0x19,   37, 131 },   // 46 //
    { 0x05, 3, 10, 0x15,   37, 167 },   // 47 //
    { 0x05, 3, 10, 0x17,  176,  83 },   // 48 //
    { 0x00, 3, 10, 0x1E,  209, 108 },   // 49 //
    { 0x00, 3, 10, 0x1E,  209, 131 },   // 50 //
    { 0x00, 3, 10, 0x28,  192, 108 },   // 51 //
    { 0x01, 3, 11, 0x29,  192, 108 },   // 52 //
    { 0x00, 3, 10, 0x2A,  248, 108 },   // 53 //
    { 0x01, 3, 11, 0x2B,  248, 108 },   // 54 //
    { 0x00, 3, 10, 0x28,  192, 131 },   // 55 //
    { 0x01, 3, 11, 0x29,  192, 131 },   // 56 //
    { 0x00, 3, 10, 0x2A,  248, 131 },   // 57 //
    { 0x01, 3, 11, 0x2B,  248, 131 },   // 58 //
    { 0x01, 3, 10, 0x12,  128,  51 },   // 59 //
    { 0x05, 4, 10, 0x15,  250, 202 },   // 60 //
    { 0x01, 4, 10, 0x13,   74,  38 },   // 61 //
    { 0x05, 5, 10, 0x22,  180, 122 },   // 62 //
    { 0x05, 5, 10, 0x20,  111, 122 },   // 63 //
    { 0x05, 5, 10, 0x15,  138, 167 },   // 64 //
    { 0x01, 5, 10, 0x36,   72,  94 },   // 65 //
    { 0x01, 5, 10, 0x21,  154, 122 },   // 66 //
    { 0x01, 5, 10, 0x14,  131,  51 },   // 67 //
    { 0x01, 6, 20, 0x00,   32,  72 },   // 68 //
    { 0x01, 6, 20, 0x01,   32, 120 },   // 69 //
    { 0x01, 6, 20, 0x02,   96,  72 },   // 70 //
    { 0x01, 6, 20, 0x03,   96, 120 },   // 71 //
    { 0x01, 6, 20, 0x04,  160,  72 },   // 72 //
    { 0x01, 6, 20, 0x05,  160, 120 },   // 73 //
    { 0x01, 6, 20, 0x06,  224,  72 },   // 74 //
    { 0x01, 6, 20, 0x07,  224, 120 },   // 75 //
    { 0x01, 7, 20, 0x08, -120,   0 },   // 76 //
    { 0x01, 7, 20, 0x09,  -60,   0 },   // 77 //
    { 0x01, 7, 20, 0x0A,    0,   0 },   // 78 //
    { 0x01, 7, 20, 0x0B,   60,   0 },   // 79 //
    { 0x01, 7, 20, 0x08,  120,   0 },   // 80 //
    { 0x01, 7, 20, 0x09,  180,   0 },   // 81 //
    { 0x01, 7, 20, 0x0A,  240,   0 },   // 82 //
    { 0x01, 7, 20, 0x0B,  300,   0 },   // 83 //
    { 0x01, 8, 20, 0x0C, -120, 191 },   // 84 //
    { 0x01, 8, 20, 0x0D,  -60, 191 },   // 85 //
    { 0x01, 8, 20, 0x0E,    0, 191 },   // 86 //
    { 0x01, 8, 20, 0x0F,   60, 191 },   // 87 //
    { 0x01, 8, 20, 0x0C,  120, 191 },   // 88 //
    { 0x01, 8, 20, 0x0D,  180, 191 },   // 89 //
    { 0x01, 8, 20, 0x0E,  240, 191 },   // 90 //
    { 0x01, 8, 20, 0x0F,  300, 191 }    // 91 //
};

// glyph sequences (Cnf_char ids), each ended by 0xFF
UCHAR Mojiretu[235] =
{
    0x38,   // 0 //
    0xFF,   // 1 //
    0x39,   // 2 //
    0xFF,   // 3 //
    0x3A,   // 4 //
    0xFF,   // 5 //
    0x3B,   // 6 //
    0xFF,   // 7 //
    0x3C,   // 8 //
    0xFF,   // 9 //
    0x3D,   // 10 //
    0xFF,   // 11 //
    0x3E,   // 12 //
    0xFF,   // 13 //
    0x3F,   // 14 //
    0xFF,   // 15 //
    0x40,   // 16 //
    0xFF,   // 17 //
    0x41,   // 18 //
    0xFF,   // 19 //
    0x42,   // 20 //
    0xFF,   // 21 //
    0x43,   // 22 //
    0xFF,   // 23 //
    0x44,   // 24 //
    0xFF,   // 25 //
    0x45,   // 26 //
    0xFF,   // 27 //
    0x46,   // 28 //
    0xFF,   // 29 //
    0x47,   // 30 //
    0xFF,   // 31 //
    0x0D,   // 32 //
    0x0E,   // 33 //
    0x11,   // 34 //
    0x08,   // 35 //
    0x0D,   // 36 //
    0x0C,   // 37 //
    0xFF,   // 38 //
    0x09,   // 39 //
    0x04,   // 40 //
    0x16,   // 41 //
    0x37,   // 42 //
    0x02,   // 43 //
    0x0D,   // 44 //
    0x0C,   // 45 //
    0x05,   // 46 //
    0x08,   // 47 //
    0x06,   // 48 //
    0x21,   // 49 //
    0xFF,   // 50 //
    0x10,   // 51 //
    0x0D,   // 52 //
    0x12,   // 53 //
    0x0C,   // 54 //
    0x03,   // 55 //
    0xFF,   // 56 //
    0x0B,   // 57 //
    0x0D,   // 58 //
    0x0C,   // 59 //
    0x08,   // 60 //
    0x11,   // 61 //
    0x0D,   // 62 //
    0x0F,   // 63 //
    0x37,   // 64 //
    0x00,   // 65 //
    0x03,   // 66 //
    0x22,   // 67 //
    0x12,   // 68 //
    0x10,   // 69 //
    0x11,   // 70 //
    0xFF,   // 71 //
    0x0F,   // 72 //
    0x04,   // 73 //
    0x10,   // 74 //
    0x04,   // 75 //
    0x11,   // 76 //
    0xFF,   // 77 //
    0x04,   // 78 //
    0x15,   // 79 //
    0x08,   // 80 //
    0x11,   // 81 //
    0xFF,   // 82 //
    0x10,   // 83 //
    0x11,   // 84 //
    0x04,   // 85 //
    0x0F,   // 86 //
    0x04,   // 87 //
    0x0D,   // 88 //
    0xFF,   // 89 //
    0x0B,   // 90 //
    0x0D,   // 91 //
    0x0C,   // 92 //
    0x00,   // 93 //
    0x12,   // 94 //
    0x0F,   // 95 //
    0x00,   // 96 //
    0x0A,   // 97 //
    0xFF,   // 98 //
    0x01,   // 99 //
    0x06,   // 100 //
    0x0B,   // 101 //
    0x21,   // 102 //
    0x13,   // 103 //
    0x0D,   // 104 //
    0x0A,   // 105 //
    0xFF,   // 106 //
    0x10,   // 107 //
    0x04,   // 108 //
    0x21,   // 109 //
    0x13,   // 110 //
    0x0D,   // 111 //
    0x0A,   // 112 //
    0xFF,   // 113 //
    0x11,   // 114 //
    0x16,   // 115 //
    0x0E,   // 116 //
    0x04,   // 117 //
    0x37,   // 118 //
    0x00,   // 119 //
    0xFF,   // 120 //
    0x11,   // 121 //
    0x16,   // 122 //
    0x0E,   // 123 //
    0x04,   // 124 //
    0x37,   // 125 //
    0x01,   // 126 //
    0xFF,   // 127 //
    0x11,   // 128 //
    0x16,   // 129 //
    0x0E,   // 130 //
    0x04,   // 131 //
    0x37,   // 132 //
    0x02,   // 133 //
    0xFF,   // 134 //
    0x0D,   // 135 //
    0x09,   // 136 //
    0xFF,   // 137 //
    0x0D,   // 138 //
    0x05,   // 139 //
    0x05,   // 140 //
    0xFF,   // 141 //
    0x02,   // 142 //
    0x00,   // 143 //
    0x0C,   // 144 //
    0x02,   // 145 //
    0x04,   // 146 //
    0x0A,   // 147 //
    0xFF,   // 148 //
    0x16,   // 149 //
    0x04,   // 150 //
    0x10,   // 151 //
    0xFF,   // 152 //
    0x23,   // 153 //
    0xFF,   // 154 //
    0x0C,   // 155 //
    0x0D,   // 156 //
    0xFF,   // 157 //
    0x06,   // 158 //
    0xFF,   // 159 //
    0x27,   // 160 //
    0xFF,   // 161 //
    0x28,   // 162 //
    0xFF,   // 163 //
    0x29,   // 164 //
    0xFF,   // 165 //
    0x2A,   // 166 //
    0xFF,   // 167 //
    0x2B,   // 168 //
    0xFF,   // 169 //
    0x2C,   // 170 //
    0xFF,   // 171 //
    0x2D,   // 172 //
    0xFF,   // 173 //
    0x2E,   // 174 //
    0xFF,   // 175 //
    0x2F,   // 176 //
    0xFF,   // 177 //
    0x30,   // 178 //
    0xFF,   // 179 //
    0x00,   // 180 //
    0x12,   // 181 //
    0x11,   // 182 //
    0x0D,   // 183 //
    0xFF,   // 184 //
    0x0B,   // 185 //
    0x00,   // 186 //
    0x0C,   // 187 //
    0x12,   // 188 //
    0x00,   // 189 //
    0x0A,   // 190 //
    0xFF,   // 191 //
    0x00,   // 192 //
    0x08,   // 193 //
    0x0B,   // 194 //
    0xFF,   // 195 //
    0x34,   // 196 //
    0xFF,   // 197 //
    0x35,   // 198 //
    0xFF,   // 199 //
    0x36,   // 200 //
    0xFF,   // 201 //
    0x26,   // 202 //
    0xFF,   // 203 //
    0x07,   // 204 //
    0xFF,   // 205 //
    0x0F,   // 206 //
    0x04,   // 207 //
    0x10,   // 208 //
    0x04,   // 209 //
    0x11,   // 210 //
    0x37,   // 211 //
    0x11,   // 212 //
    0x07,   // 213 //
    0x04,   // 214 //
    0x37,   // 215 //
    0x06,   // 216 //
    0x00,   // 217 //
    0x0B,   // 218 //
    0x04,   // 219 //
    0x25,   // 220 //
    0xFF,   // 221 //
    0x13,   // 222 //
    0x08,   // 223 //
    0x01,   // 224 //
    0x0F,   // 225 //
    0x00,   // 226 //
    0x11,   // 227 //
    0x08,   // 228 //
    0x0D,   // 229 //
    0x0C,   // 230 //
    0xFF,   // 231 //
    0x0D,   // 232 //
    0x0C,   // 233 //
    0xFF    // 234 //
};

ULONG Botan_offset[3] = { 0xFFFE801F, 0xFFFE83E0, 0xFFFF7800 };   // key-config sprite visibility bits, one word per Key_idx

// state jump table, indexed by Cnf_r_no
VOID (*Config_tblj[6])(VOID) =
{
    Config_fade_in_wait,
    Config_main,
    Config_fade_out_set,
    Config_fade_out_wait,
    Config_exit,
    Config_lrgb
};

// row jump table, indexed by Cnf_mode_naw
VOID (*Config_padd[6])(VOID) =
{
    Config_padd_opt,
    Config_padd_con,
    Config_padd_vib,
    Config_padd_snd,
    Config_padd_clr,
    Config_padd_res
};

#ifdef DISC2
ULONG Cnf_unused_word RAM_SECTION("CONFIG.data") = 0;   // no code reads this
#else
ULONG Cnf_unused_word = 0xAA867000;   // no code reads this
#endif

UCHAR Cnf_status;   // screen flags, bit list in CONFIG.H
UCHAR Bak_cut;      // Cut_no saved on entry
UCHAR Cnf_fo_frame; // set on the first Config_fade_out_set frame
UCHAR Cnf_se_chg_x; // volume step, 1 or 10 once a volume key stays held
UCHAR Cnf_se_ctr_c; // volume changes made while left/right is held
UCHAR Cnf_lit;      // index into the TIM file table of Config_lrgb
UCHAR Cnf_cur[3] RAM_SECTION("CONFIG.curs") = {0, 0, 0};
UCHAR Cnf_cursorx0 RAM_SECTION("CONFIG.curs") = 0;   // row 3 cursor
UCHAR Cnf_cursorx1 RAM_SECTION("CONFIG.curs") = 0;   // row 4 cursor
UCHAR Cnf_cursorx2 RAM_SECTION("CONFIG.curs") = 0;   // row 5 cursor; also Cnf_cdd, the key-config working copy
UCHAR Cnf_mode_naw RAM_SECTION("CONFIG.curs") = 0;   // current option row (0-5)
UCHAR Cnf_cheat_sw RAM_SECTION("CONFIG.curs") = 0;   // counts Square presses while R1 is held
UCHAR Cnf_scrl_old RAM_SECTION("CONFIG.curs") = 0;   // saved Main.Scrl_type
UCHAR Cnf_kido RAM_SECTION("CONFIG.curs") = 0;       // frame counter for the colour pulse
UCHAR Cnf_ecltpad[4] RAM_SECTION("CONFIG.curs") = {0, 0, 0, 0};   // alignment padding
USHORT Cnf_eclt[512] RAM_SECTION("CONFIG.curs") = {0};   // saved VRAM rows 510-511, 256 x 2 pixels
UCHAR Cnf_r_no RAM_SECTION("CONFIG.curs") = 0;       // state index (0-5), dispatched by Config_tblj
UCHAR Cnf_pad_md_sw RAM_SECTION("CONFIG.curs") = 0;  // copy of Pad_device_now
UCHAR Cnf_mode_next RAM_SECTION("CONFIG.curs") = 0;  // option row to switch to
UCHAR Cnf_rgbpad RAM_SECTION("CONFIG.curs") = 0;     // alignment padding
ULONG B_rgb RAM_SECTION("CONFIG.curs") = 0;          // pulse colour (RGBC)
VOID* pBak_light RAM_SECTION("CONFIG.curs") = (VOID*)0;   // saved pRoom->pLight
UCHAR Cnf_debug RAM_SECTION("CONFIG.tail1") = 0;     // load error bits
POLY_FT4 Cnf_Oprim[2][120] RAM_SECTION("CONFIG.tail2") = {0};   // double buffer, one 120-primitive list per display buffer
UCHAR Suuji[6] RAM_SECTION("CONFIG.tail3") = {0};    // volume digit glyph ids
VOID* pOprim RAM_SECTION("CONFIG.tail4") = (VOID*)0; // current prim pointer

VOID Config(VOID)
{
    Config_init();
    do
    {
        pOprim = Cnf_Oprim[G.Cbuf_id];
        Config_tblj[Cnf_r_no]();
        Config_move();
        Config_main_trans();
        Task_sleep(1);
    } while (1);
}

VOID Config_main(VOID)
{
    Config_padd_main();
}

VOID Config_fade_in_wait(VOID)
{
    volatile INT Rsv[2];   // 8 bytes of stack padding; never read
    ULONG fade_st;      // result of Fade_status(0); non-zero once the fade has finished

    fade_st = Fade_status(0);
    if (fade_st != 0)
    {
        Fade_set(0x200, 0, 7, 1);
        Cnf_r_no = 1;
        Cnf_status &= 0xF7;
    }
}

VOID Config_fade_out_set(VOID)
{
    RECT rect;          // screen rectangle passed to Fade_adjust as the fade area

    if ((Cnf_status & 8) != 0)
    {
        Fade_set(0x200, 0xC00, 7, 1);
        if (Cnf_mode_next != 4 && Cnf_mode_naw != 4 && Cnf_mode_next != 1 && Cnf_mode_naw != 1)
        {
            *(ULONG*)&rect.x = 0x300000;
            *(ULONG*)&rect.w = 0x8F0140;
            Fade_adjust(0, 0, 0xFFFFFF, &rect);
        }
        else
        {
            Fade_adjust(0, 0, 0xFFFFFF, NULL);
        }
    }
    else
    {
        Fade_set(0x200, 0x1800, 7, 1);
        Fade_adjust(0, 0, 0xFFFFFF, NULL);
    }
    if (Cnf_fo_frame != 0)
    {
        Cnf_r_no = 3;
        Cnf_fo_frame = 0;
    }
    else
    {
        Cnf_fo_frame = 1;
    }
}

VOID Config_fade_out_wait(VOID)
{
    RECT rect;          // screen rectangle passed to Fade_adjust as the fade area

    if (Fade_status(0) == 0)
    {
        return;
    }

    CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;

    if ((Cnf_status & 8) != 0)
    {
        Fade_set(0x200, -0xC00, 7, 1);

        if (Cnf_mode_next == 1 || Cnf_mode_naw == 1 || Cnf_mode_next == 4 || Cnf_mode_naw == 4)
        {
            if (Cnf_mode_next == 4 || Cnf_mode_next == 1)
            {
                // entering row 1 or 4: load that screen's TIM (state 5)
                Bg_set_mode(2, 0);
                Cnf_status |= 1;
                Bg_set_mode(0, 0);
                if (Cnf_mode_next == 4)
                {
                    Cnf_lit = 1;
                }
                else
                {
                    if (Cnf_pad_md_sw == 7)
                    {
                        Cnf_lit = 2;
                    }
                    if (Cnf_pad_md_sw == 4)
                    {
                        Cnf_lit = 0;
                    }
                }
                Cnf_r_no = 5;
            }
            else
            {
                // leaving row 1 or 4: clear Cnf_status bit 0 and go to state 0
                Bg_set_mode(2, 0);
                Cnf_r_no = 0;
                Cnf_status &= 0xFE;
            }
            Fade_adjust(0, 0x7FFF, 0xFFFFFF, NULL);
        }
        else
        {
            // neither row is 1 or 4: fade back in over the partial area and go to state 0
            *(ULONG*)&rect.x = 0x300000;
            *(ULONG*)&rect.w = 0x8F0140;
            Fade_adjust(0, 0x7FFF, 0xFFFFFF, &rect);
            Cnf_r_no = 0;
        }
        Cnf_mode_naw = Cnf_mode_next;
    }
    else
    {
        Fade_set(0x200, 0, 7, 1);
        Fade_adjust(0, 0x7FFF, 0, NULL);
        Cnf_r_no = 4;
    }
}

VOID Config_init(VOID)
{
    RECT rect0;         // VRAM destination rectangle for the CONFIG TIM pixel data
    RECT rect1;         // VRAM rows 510-511: saved to Cnf_eclt, then reused to upload two CLUT rows
    TIM_IMAGE tim_image; // parsed header of the loaded CONFIG TIM
    TIM_IMAGE* ptim;    // Cd_read result, then the ReadTIM result
    UCHAR cbuf_save;    // G.Cbuf_id saved while both draw buffers are cleared

    Cnf_debug = 0;
    Task_suspend(0);
    Bg_set_mode(2, 0);

    cbuf_save = G.Cbuf_id;
    G.Cbuf_id = 0;
    Fade_adjust(0, 0x7FFF, 0, NULL);
    G.Cbuf_id = 1;
    Fade_adjust(0, 0x7FFF, 0, NULL);

    G.Cbuf_id = cbuf_save;
    Cnf_scrl_old = Main.Scrl_type;
    Main.Scrl_type = 0;

    Pad_rep_set(0xF00C, 0x40C);
    SetGeomScreen(0xD0);
    SetGeomOffset(0, 0);
    Main.Vloop = 0;
    pBak_light = G.pRoom->pLight;
    Cnf_r_no = 0;
    Cnf_kido = 0;
    B_rgb = 0x2C808080;
    Cnf_status = 0;
    Cnf_lit = 0;
    Cnf_cdd = 0;
    Bak_cut = (UCHAR)G.SaveData.Cut_no;

    if ((G.Sound_mode & 0x20) != 0)
    {
        Cnf_status = 0x20;
    }

    Cnf_mode_next = 0;
    Cnf_mode_naw = 0;
    Cnf_cur[0] = 0;
    Cnf_cur[1] = 0;
    Cnf_cur[2] = 0;
    Cnf_cursorx0 = 0;
    Cnf_cursorx1 = 0;
    Cnf_fo_frame = 0;
    Cnf_cheat_sw = 0;
    Cnf_se_chg_x = 0;

    *(ULONG*)&rect1.x = 0x1FE0000;
    *(ULONG*)&rect1.w = 0x20100;
    StoreImage(&rect1, (ULONG*)Cnf_eclt);
    DrawSync(0);

    ptim = (TIM_IMAGE*)Cd_read(CONFIG_TIM, (ULONG*)TIMFile, 1, (UCHAR*)"CONFIG_TIM_LD");
    if ((LONG)ptim == -1)
    {
        Cnf_debug |= 1;
    }

    if (OpenTIM((ULONG*)TIMFile) != 0)
    {
        Cnf_debug |= 2;
    }

    ptim = ReadTIM(&tim_image);
    if (ptim == NULL)
    {
        Cnf_debug |= 4;
    }

    *(ULONG*)&rect0.x = 0x1000380;
    *(ULONG*)&rect0.w = 0x1000080;
    LoadImage(&rect0, ptim->paddr);
    DrawSync(0);

    rect1.h = 1;
    LoadImage(&rect1, ptim->caddr);
    DrawSync(0);

    rect1.y++;
    LoadImage(&rect1, CNF_PAL_BUF);
    DrawSync(0);

    while (Pad_device_now == 0)
    {
        Task_sleep(1);
    }

    Cnf_pad_md_sw = Pad_device_now;
    Fade_set(0x200, -0x1800, 7, 1);
}

VOID Config_exit(VOID)
{
    ULONG ret;          // Cd_read result, tested against 0xFFFFFFFF, which Cd_read never returns
    RECT rect0;         // VRAM destination rectangle for the restored CORE01 TIM and palette
    TIM_IMAGE tim_image;   // unused; reserves stack space

    ret = Cd_read(CORE01_TIM, (ULONG*)TIMFile, 1, (UCHAR*)"CORE01_TIM_LD");
    Bg_set_mode(2, 0);

    if (ret == 0xFFFFFFFF)
    {
        Cnf_debug |= 1;
    }

    *(ULONG*)&rect0.x = 0x1000380;
    *(ULONG*)&rect0.w = 0x1000080;
    LoadImage(&rect0, (ULONG*)TIMFile);
    DrawSync(0);

    *(ULONG*)&rect0.x = 0x1FE0000;
    *(ULONG*)&rect0.w = 0x20100;
    LoadImage(&rect0, (ULONG*)Cnf_eclt);
    DrawSync(0);

    Main.Scrl_type = Cnf_scrl_old;

    if ((Cnf_status & 0x10) != 0)
    {
        G.System_flg |= SYS_RESET;
    }

    // G.Sound_mode is stored after each of the two tests
    if ((G.SaveData.Weapon_mugen & 1) != 0)
    {
        G.Sound_mode |= 0x40;
    }
    else
    {
        G.Sound_mode &= 0xBF;
    }

    if ((G.SaveData.Weapon_mugen & 0xFFFFDF00) != 0)
    {
        G.Sound_mode |= 0x20;
    }
    else
    {
        G.Sound_mode &= 0xDF;
    }

    if ((G.System_flg & SYS_CONFIG) == 0)
    {
        G.pRoom->pLight = pBak_light;
        G.SaveData.Cut_no = Bak_cut;
        G.Next_cut_no = Bak_cut;
        Main.Vloop = 2;
        SetGeomOffset(0xA0, 0x78);
        SetGeomScreen((UINT)(G.pRoom->pRcut[G.SaveData.Cut_no].ViewR >> 7));
        Main.Bg_chg_flg = 2;
        Bg_set_mode(0, 0);
    }

    Task_signal(0);
    Task_exit();
}

VOID Config_padd_main(VOID)
{
    if ((Cnf_status & 0xC) == 0)
    {
        if ((G.Padd1_trg & PAD_SELECT) != 0)
        {
            CNF_SE(SOUND_CORE_CANCEL);
            Cnf_r_no = 2;
        }
        else
        {
            Config_padd[Cnf_mode_naw]();
        }
    }
}

VOID Config_padd_opt(VOID)
{
    MODE* pSt1;     // selected sub-screen's row entry in Cnf_st (for its Moji_tbl_top)

    if ((G.Key_trg & KEY_CANCEL) != 0)
    {
        Cnf_r_no = 2;
        Cnf_status |= 4;
        CNF_SE(SOUND_CORE_CANCEL);
    }
    else if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        if (Cnf_cur[Cnf_mode_naw] == 5)
        {
            Cnf_r_no = 2;
            Cnf_status |= 4;
            CNF_SE(SOUND_CORE_CANCEL);
        }
        else
        {
            Cnf_r_no = 2;
            Cnf_status |= 8;
            CNF_SE(SOUND_CORE_CONFIRM);
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Cnf_mode_next = Cnf_cur[Cnf_mode_naw] + 1;
            switch (Cnf_mode_next)
            {
            case 0:
            default:
                return;

            case 1:
                // key configuration sub-screen
                if ((G.SaveData.Weapon_mugen & 1) != 0)
                {
                    Cnf_status |= 0x40;
                }
                else
                {
                    Cnf_status &= 0xBF;
                }
                pSt1 = &Cnf_st[1];
                Cnf_cdd = Cnf_cur[1] = G.SaveData.Key_idx;   // one chained assignment of Cnf_cursorx2 and Cnf_cur[1], not two
                Cnf_work[pSt1->Moji_tbl_top + 0].Be_flg = 0;
                Cnf_work[pSt1->Moji_tbl_top + 1].Be_flg = 0;
                Cnf_work[pSt1->Moji_tbl_top + 2].Be_flg = 0;
                Cnf_work[pSt1->Moji_tbl_top + Cnf_cdd].Be_flg = 5;
                while (Pad_device_now == 0)
                {
                    Task_sleep(1);
                }
                Cnf_pad_md_sw = Pad_device_now;
                return;

            case 2:
                // vibration sub-screen: Sound_mode bit 0x80 means vibration off (cursor 1)
                if ((G.Sound_mode & 0x80) != 0)
                {
                    CNF_GET_SPR(2, 0).Be_flg = 5;
                    CNF_GET_SPR(2, 1).Be_flg = 1;
                    Cnf_cur[Cnf_mode_next] = 1;
                    Cnf_status |= 0x80;
                }
                else
                {
                    CNF_GET_SPR(2, 0).Be_flg = 1;
                    CNF_GET_SPR(2, 1).Be_flg = 5;
                    Cnf_cur[Cnf_mode_next] = 0;
                    Cnf_status &= 0x7F;
                }
                return;

            case 3:
                // volume sub-screen: show both volume values
                Cnf_se_chg_x = 1;
                Cnf_se_ctr_c = 0;
                Config_suuji(0, Volume_Bgm, Cnf_mode_next);
                Config_suuji(3, Volume_Se, Cnf_mode_next);
                if ((G.Sound_mode & 1) != 0)
                {
                    Cnf_cur[Cnf_mode_next] = 4;
                    return;
                }
                // stereo selected (bit 0 clear): falls through to the cursor reset of cases 4 and 5
            case 4:
            case 5:
                Cnf_cur[Cnf_mode_next] = 0;
                return;
            }
        }
    }
    else
    {
        // cursor move (up / down) on the option list
        if ((G.System_flg & SYS_PAD_REPEAT) == 0)
        {
            return;
        }
        if ((G.Padd1 & PAD_UP) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
            Cnf_cur[Cnf_mode_naw]--;
            if (Cnf_cur[Cnf_mode_naw] == 0xFF)
            {
                Cnf_cur[Cnf_mode_naw] = 0;
            }
            else
            {
                CNF_SE(SOUND_CORE_CURSOR);
            }
        }
        if ((G.Padd1 & PAD_DOWN) == 0)
        {
            return;
        }
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
        Cnf_cur[Cnf_mode_naw]++;
        if (Cnf_cur[Cnf_mode_naw] == 6)
        {
            Cnf_cur[Cnf_mode_naw] = 5;
            return;
        }
        CNF_SE(SOUND_CORE_CURSOR);
    }
}

VOID Config_padd_con(VOID)
{
    if ((G.System_flg & SYS_IN_GAME) != 0)
    {
        // with R1 (0x8) held, Square (0x80) as the only new press counts up; the tenth toggles the cheat state
        if ((G.Padd & 8) != 0 && G.Padd_trg == 0x80)
        {
            Cnf_cheat_sw++;
            if (Cnf_cheat_sw < 10)
            {
                return;
            }
            if ((Cnf_status & 0x20) != 0)
            {
                Cnf_status &= 0xDF;
                G.SaveData.Weapon_mugen &= 0x20FF;
            }
            else
            {
                Cnf_status |= 0x20;
                G.SaveData.Weapon_mugen |= 0xFFFFDF00;
                CNF_SE(SOUND_CORE_CONFIRM);
            }
            Cnf_cheat_sw = 0;
            return;
        }
        if ((G.Padd & 8) == 0 || G.Padd_trg != 0)
        {
            Cnf_cheat_sw = 0;
        }
    }

    // a change to a different connected pad mode reopens the key-config screen (a disconnect is ignored);
    // an unchanged, connected pad mode is stored back
    if (Cnf_pad_md_sw == Pad_device_now)
    {
        if (Pad_device_now != 0)
        {
            Cnf_pad_md_sw = Pad_device_now;
        }
    }
    else if (Pad_device_now != 0)
    {
        Cnf_r_no = 2;
        Cnf_status |= 8;
        CNF_SE(SOUND_CORE_CONFIRM);
        B_rgb = 0x2C808080;
        Cnf_kido = 0;
        Cnf_mode_next = 1;
        Cnf_pad_md_sw = Pad_device_now;
        return;
    }

    if ((G.Key_trg & KEY_CANCEL) != 0)
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= 8;
        CNF_SE(SOUND_CORE_CANCEL);
        return;
    }

    if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        // accept: store the key-config index; Weapon_mugen bit 0 is cleared for index 2 and set
        // otherwise. the sound played is the cancel one
        if (Cnf_cdd == 2)
        {
            G.SaveData.Weapon_mugen &= 0xFFFFFFFE;
        }
        else
        {
            G.SaveData.Weapon_mugen |= 1;
        }
        Cnf_r_no = 2;
        B_rgb = 0x2C808080;
        Cnf_kido = 0;
        Cnf_mode_next = 0;
        Cnf_status |= 8;
        G.SaveData.Key_idx = Cnf_cdd;
        Main.Key_idx = Cnf_cdd;
        CNF_SE(SOUND_CORE_CANCEL);
        return;
    }

    if ((G.System_flg & SYS_PAD_REPEAT) != 0)
    {
        if ((G.Padd1 & PAD_UP) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == 3)
            {
                CNF_SE(SOUND_CORE_CURSOR);
            }
            CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 1).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 3).Be_flg = 5;
            Cnf_cur[Cnf_mode_naw] = Cnf_cdd;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
        }
        if ((G.Padd1 & PAD_DOWN) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] != 3)
            {
                CNF_SE(SOUND_CORE_CURSOR);
            }
            CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 1).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cdd).Be_flg = 5;
            Cnf_cur[Cnf_mode_naw] = 3;
            CNF_GET_SPR(Cnf_mode_naw, 3).Be_flg = 5;
        }
        if (((G.Padd1 & PAD_LEFT) != 0) && (Cnf_cur[Cnf_mode_naw] != 3))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_SE(SOUND_CORE_CURSOR);
            Cnf_cdd--;
            if (Cnf_cdd == 0xFF)
            {
                Cnf_cdd = 2;
            }
            Cnf_cur[Cnf_mode_naw] = Cnf_cdd;
            CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 1).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
        }
        if (((G.Padd1 & PAD_RIGHT) != 0) && (Cnf_cur[Cnf_mode_naw] != 3))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_SE(SOUND_CORE_CURSOR);
            Cnf_cdd++;
            if (Cnf_cdd == 3)
            {
                Cnf_cdd = 0;
            }
            Cnf_cur[Cnf_mode_naw] = Cnf_cdd;
            CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 1).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
        }
    }

    // arrow sprites: 4/6 replace 5/7 while Left/Right is held and the cursor is not on entry 3
    CNF_GET_SPR(Cnf_mode_naw, 4).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 5).Be_flg = 1;
    CNF_GET_SPR(Cnf_mode_naw, 6).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 7).Be_flg = 1;
    if (((G.Padd1 & PAD_LEFT) != 0) && (Cnf_cur[Cnf_mode_naw] != 3))
    {
        CNF_GET_SPR(Cnf_mode_naw, 4).Be_flg = 1;
        CNF_GET_SPR(Cnf_mode_naw, 5).Be_flg = 0;
    }
    if (((G.Padd1 & PAD_RIGHT) != 0) && (Cnf_cur[Cnf_mode_naw] != 3))
    {
        CNF_GET_SPR(Cnf_mode_naw, 6).Be_flg = 1;
        CNF_GET_SPR(Cnf_mode_naw, 7).Be_flg = 0;
    }
}

VOID Config_padd_vib(VOID)
{
    if ((G.Key_trg & KEY_CANCEL) != 0)
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= 8;
        CNF_SE(SOUND_CORE_CANCEL);
    }
    else if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        if ((Cnf_status & 0x80) != 0)
        {
            G.Sound_mode |= 0x80;
        }
        else
        {
            Pad_vib_set0(0xF, 0);
            Pad_vib_set1(0xF, 0xFF, 0);
            G.Sound_mode &= 0x7F;
        }
        CNF_SE(SOUND_CORE_CONFIRM);
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= 8;
    }
    else if ((G.System_flg & SYS_PAD_REPEAT) != 0)
    {
        if ((G.Padd1 & PAD_UP) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == 2)
            {
                CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 0)
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                if ((Cnf_status & 0x80) != 0)
                {
                    Cnf_cur[Cnf_mode_naw] = 1;
                }
                else
                {
                    Cnf_cur[Cnf_mode_naw] = 0;
                }
            }
        }
        if ((G.Padd1 & PAD_DOWN) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
            if (Cnf_cur[Cnf_mode_naw] != 2)
            {
                CNF_SE(SOUND_CORE_CURSOR);
            }
            Cnf_cur[Cnf_mode_naw] = 2;
        }
        if (Cnf_cur[Cnf_mode_naw] != 2)
        {
            if ((G.Padd1 & PAD_RIGHT) != 0)
            {
                B_rgb = 0x2C808080;
                Cnf_kido = 0;
                CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 1)
                {
                    Cnf_status |= 0x80;
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 1;
            }
            if ((G.Padd1 & PAD_LEFT) != 0)
            {
                Cnf_kido = 0;
                B_rgb = 0x2C808080;
                CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 0)
                {
                    Cnf_status &= 0x7F;
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 0;
            }
        }
    }
}

VOID Config_padd_snd(VOID)
{
    UCHAR cur_now;      // current cursor row of the active menu
    ULONG mode;         // working copy of G.Sound_mode while its mono bit (bit 0) is cleared or set

    Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
    Config_suuji(3, Volume_Se, Cnf_mode_naw);

    // the cancel key, or the confirm key on the exit entry
    if ((G.Key_trg & KEY_CANCEL) != 0 || ((G.Key_trg & KEY_CONFIRM) != 0 && Cnf_cur[Cnf_mode_naw] == 3))
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= 8;
        CNF_SE(SOUND_CORE_CANCEL);
        return;
    }
    if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        return;
    }

    if ((G.Padd1 & (PAD_LEFT | PAD_RIGHT)) != 0)
    {
        if (Cnf_se_ctr_c > 9)
        {
            Cnf_se_ctr_c--;
            Cnf_se_chg_x = 10;
        }
    }
    else
    {
        Cnf_se_chg_x = 1;
        Cnf_se_ctr_c = 0;
    }

    if ((G.System_flg & SYS_PAD_REPEAT) != 0)
    {
        if ((G.Padd1 & PAD_UP) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
            if (Cnf_cur[Cnf_mode_naw] < 4)
            {
                Cnf_cur[Cnf_mode_naw]--;
                if (Cnf_cur[Cnf_mode_naw] == 0xFF)
                {
                    Cnf_cur[Cnf_mode_naw] = 0;
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
            }
        }

        if ((G.Padd1 & PAD_DOWN) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            cur_now = Cnf_cur[Cnf_mode_naw];
            if (cur_now == 0 || cur_now == 4)
            {
                CNF_GET_SPR(Cnf_mode_naw, cur_now).Be_flg = 1;
            }
            else
            {
                CNF_GET_SPR(Cnf_mode_naw, cur_now).Be_flg = 5;
            }
            if (Cnf_cur[Cnf_mode_naw] < 4)
            {
                Cnf_cur[Cnf_mode_naw]++;
                if (Cnf_cur[Cnf_mode_naw] == 4)
                {
                    Cnf_cur[Cnf_mode_naw] = 3;   // exit entry: no sound
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
            }
            else
            {
                Cnf_cur[Cnf_mode_naw] = 1;
                CNF_SE(SOUND_CORE_CURSOR);
            }
        }

        if ((G.Padd1 & PAD_LEFT) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            cur_now = Cnf_cur[Cnf_mode_naw];
            switch (cur_now)
            {
            case 0:
                CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 5;
                Cnf_cur[Cnf_mode_naw] = 0;
                mode = G.Sound_mode;
                mode &= 0xFE;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                CNF_SE(SOUND_CORE_CURSOR);
                break;
            case 1:
                Cnf_se_ctr_c++;
                Volume_Bgm -= Cnf_se_chg_x;
                if (Volume_Bgm >= 0x65)
                {
                    Volume_Bgm = 0;
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
                CNF_GET_SPR(Cnf_mode_naw, 7).Be_flg = 1;
                // Seq_no is a sign-extended byte, so a closed slot passes -1.
                // The volume is a signed INT division by 100.
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, (SHORT)((Seq_ctr[0].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[0].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, (SHORT)((Seq_ctr[1].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[1].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, (SHORT)((Seq_ctr[2].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[2].Vol.right * Volume_Bgm) / 100));
                break;
            case 2:
                Cnf_se_ctr_c++;
                Volume_Se -= Cnf_se_chg_x;
                if (Volume_Se >= 0x65)
                {
                    Volume_Se = 0;
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Config_suuji(3, Volume_Se, Cnf_mode_naw);
                CNF_GET_SPR(Cnf_mode_naw, 0xB).Be_flg = 1;
                break;
            case 4:
                CNF_GET_SPR(Cnf_mode_naw, 4).Be_flg = 5;
                Cnf_cur[Cnf_mode_naw] = 0;
                mode = G.Sound_mode;
                mode &= 0xFE;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                CNF_SE(SOUND_CORE_CURSOR);
                break;
            }
        }

        if ((G.Padd1 & PAD_RIGHT) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            cur_now = Cnf_cur[Cnf_mode_naw];
            switch (cur_now)
            {
            case 0:
                CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 5;
                Cnf_cur[Cnf_mode_naw] = 4;
                mode = G.Sound_mode;
                mode |= 1;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                CNF_SE(SOUND_CORE_CURSOR);
                break;
            case 1:
                Cnf_se_ctr_c++;
                Volume_Bgm += Cnf_se_chg_x;
                if (Volume_Bgm >= 0x65)
                {
                    Volume_Bgm = 100;
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
                CNF_GET_SPR(Cnf_mode_naw, 9).Be_flg = 1;
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, (SHORT)((Seq_ctr[0].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[0].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, (SHORT)((Seq_ctr[1].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[1].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, (SHORT)((Seq_ctr[2].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[2].Vol.right * Volume_Bgm) / 100));
                break;
            case 2:
                Cnf_se_ctr_c++;
                Volume_Se += Cnf_se_chg_x;
                if (Volume_Se >= 0x65)
                {
                    Volume_Se = 100;
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Config_suuji(3, Volume_Se, Cnf_mode_naw);
                CNF_GET_SPR(Cnf_mode_naw, 0xD).Be_flg = 1;
                break;
            case 4:
                CNF_GET_SPR(Cnf_mode_naw, 4).Be_flg = 5;
                Cnf_cur[Cnf_mode_naw] = 0;
                mode = G.Sound_mode;
                mode |= 1;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                CNF_SE(SOUND_CORE_CURSOR);
                break;
            }
        }
    }

    // arrow sprites: reset all, then light the held direction on the BGM or SE entry
    // (this overwrites the sprite flags set in the Left/Right cases above)
    CNF_GET_SPR(Cnf_mode_naw, 7).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 8).Be_flg = 1;
    CNF_GET_SPR(Cnf_mode_naw, 9).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 0xA).Be_flg = 1;
    CNF_GET_SPR(Cnf_mode_naw, 0xB).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 0xC).Be_flg = 1;
    CNF_GET_SPR(Cnf_mode_naw, 0xD).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 0xE).Be_flg = 1;
    if ((G.Padd1 & PAD_LEFT) != 0)
    {
        if (Cnf_cur[Cnf_mode_naw] == 1)
        {
            CNF_GET_SPR(Cnf_mode_naw, 7).Be_flg = 1;
            CNF_GET_SPR(Cnf_mode_naw, 8).Be_flg = 0;
        }
        if (Cnf_cur[Cnf_mode_naw] == 2)
        {
            CNF_GET_SPR(Cnf_mode_naw, 0xB).Be_flg = 1;
            CNF_GET_SPR(Cnf_mode_naw, 0xC).Be_flg = 0;
        }
    }
    if ((G.Padd1 & PAD_RIGHT) != 0)
    {
        if (Cnf_cur[Cnf_mode_naw] == 1)
        {
            CNF_GET_SPR(Cnf_mode_naw, 9).Be_flg = 1;
            CNF_GET_SPR(Cnf_mode_naw, 0xA).Be_flg = 0;
        }
        if (Cnf_cur[Cnf_mode_naw] == 2)
        {
            CNF_GET_SPR(Cnf_mode_naw, 0xD).Be_flg = 1;
            CNF_GET_SPR(Cnf_mode_naw, 0xE).Be_flg = 0;
        }
    }
}

VOID Config_padd_clr(VOID)
{
    if ((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) != 0)
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= 8;
        Main.Scrl_type = Main.Scrl_type;   // reloaded and stored back unchanged
        if ((G.Key_trg & KEY_CONFIRM) != 0)
        {
            CNF_SE(SOUND_CORE_CONFIRM);
        }
        else
        {
            CNF_SE(SOUND_CORE_CANCEL);
        }
    }
}

VOID Config_padd_res(VOID)
{
    if ((G.Key_trg & KEY_CANCEL) != 0)
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= 8;
        CNF_SE(SOUND_CORE_CANCEL);
    }
    else if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        CNF_SE(SOUND_CORE_CONFIRM);
        if (Cnf_cur[Cnf_mode_naw] == 1)
        {
            Cnf_r_no = 2;
            Cnf_status |= 0x10;
        }
        else
        {
            Cnf_r_no = 2;
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Cnf_mode_next = 0;
            Cnf_status |= 8;
        }
    }
    else if ((G.System_flg & SYS_PAD_REPEAT) != 0)
    {
        if ((G.Padd1 & PAD_UP) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == 2)
            {
                CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 0)
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 0;
            }
        }
        if ((G.Padd1 & PAD_DOWN) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
            if (Cnf_cur[Cnf_mode_naw] != 2)
            {
                CNF_SE(SOUND_CORE_CURSOR);
            }
            Cnf_cur[Cnf_mode_naw] = 2;
        }
        if (Cnf_cur[Cnf_mode_naw] != 2)
        {
            if ((G.Padd1 & PAD_LEFT) != 0)
            {
                B_rgb = 0x2C808080;
                Cnf_kido = 0;
                CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 1)
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 1;
            }
            if ((G.Padd1 & PAD_RIGHT) != 0)
            {
                Cnf_kido = 0;
                B_rgb = 0x2C808080;
                CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 0)
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 0;
            }
        }
    }
}

VOID Config_move(VOID)
{
    UINT r0;        // key-config bit index into Botan_offset[Cnf_cdd], runs 16 down to 0
    UINT base1;     // Cnf_work index of the first of those 17 sprites

    switch (Cnf_mode_naw)
    {
    case 0:
        Cnf_work[6].Be_flg = 0x40;
        Cnf_work[7].Be_flg = 0x40;
        Cnf_work[8].Be_flg = 0x40;
        Cnf_work[9].Be_flg = 0x40;
        Cnf_work[10].Be_flg = 0x40;
        Cnf_work[11].Be_flg = 0x40;
        Cnf_work[12].Be_flg = 0x40;
        Cnf_work[G.SaveData.Key_idx + 6].Be_flg = 0x41;
        Cnf_work[(G.Sound_mode & 1) + 9].Be_flg = 0x41;
        Cnf_work[(G.Sound_mode >> 7) + 0xB].Be_flg = 0x41;
        break;
    case 1:
        base1 = Cnf_st[1].Moji_tbl_top + 8;
        r0 = 0x11;
        do
        {
            r0--;
            Cnf_work[base1 + r0].Be_flg = 0;
            Cnf_work[base1 + r0].Be_flg =
                (UCHAR)((Botan_offset[Cnf_cdd] >> r0) & 1);
        } while (r0 != 0);
        break;
    case 2:
        if ((Cnf_status & 0x80) != 0)
        {
            CNF_GET_SPR(2, 1).Be_flg = 5;
            CNF_GET_SPR(Cnf_mode_naw, 1).Be_flg = 1;
        }
        else
        {
            CNF_GET_SPR(2, 0).Be_flg = 5;
            CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 1;
        }
        break;
    case 3:
        if (Cnf_cursorx0 == 0)
        {
            if ((G.Sound_mode & 1) != 0)
            {
                Cnf_cursorx0 = 4;
            }
            else
            {
                Cnf_cursorx0 = 0;
            }
        }
        Config_suuji_trans();
        break;
    }
}

VOID Config_main_trans(VOID)
{
    UINT row;           // sprite's row id, read via pb[-5]
    UINT cnt;           // count of sequence ends passed while scanning Mojiretu
    UINT glyph;         // glyph-sequence index to stop at, from pb[-3]
    UCHAR otz;          // ordering-table (depth) layer for this sprite, from pb[-4]
    UCHAR u1;           // right texel coord of the current glyph
    UCHAR v2;           // bottom texel coord of the current glyph
    USHORT flg;         // CLUT id to draw with; 0 means skip drawing this sprite
    ULONG rgb;          // primitive colour (RGBC)
    SHORT px;           // draw x of the current glyph, advanced by each glyph's width
    SHORT py;           // draw y of the first glyph
    SHORT x1;           // bottom-right screen x of the current glyph quad
    SHORT y2;           // bottom-right screen y of the current glyph quad
    UCHAR* uv;          // glyph metrics row from Cnf_char (u, v, w, h)
    UCHAR* pChars;      // cursor into the Mojiretu glyph-id stream
    CNF_SPR* pc;        // walking pointer over Cnf_work[]
    SHORT* ps;          // aliases pc's row/otz/glyph/x/y fields, see comment below
    UCHAR* pb;          // byte view of ps, used to reach the fields before it
    POLY_FT4* pPoly;    // next free primitive slot (from pOprim)

    pc = Cnf_work;
    if ((Cnf_kido & 0x20) != 0)
    {
        B_rgb += 0x20202;
    }
    else
    {
        B_rgb -= 0x20202;
    }
    Cnf_kido++;

    do
    {
        ps = &pc->Ofs_y;   // the row, otz, glyph, x and y fields are addressed through one pointer at the y field
        pb = (UCHAR*)ps;
        if ((pc->Be_flg & 1) != 0)
        {
            row = pb[-5];
            flg = 0;
            if (row == Cnf_mode_naw)
            {
                Cnf_work[Cnf_st[row].Moji_tbl_top + Cnf_cur[row]].Be_flg |= 0x22;
                rgb = 0x2C808080;
                if ((pc->Be_flg & 4) != 0)
                {
                    rgb = 0x2EA07070;
                }
                if (((G.System_flg & SYS_ALT_DATA_SET) != 0) && (pc == &Cnf_work[37]))
                {
                    rgb = 0x2C505050;
                }
                if ((Cnf_status & 0x20) != 0)
                {
                    if (pc == &Cnf_work[37])
                    {
                        rgb = 0x2C0000A0;
                    }
                    if (pc == &Cnf_work[38])
                    {
                        rgb = 0x2C0000A0;
                    }
                }
                if ((pc->Be_flg & 0x20) != 0)
                {
                    rgb = B_rgb;
                }
                if ((pc->Be_flg & 0x40) != 0)
                {
                    rgb = 0x2EFF5858;
                }
                flg = ((Cnf_status & 2) == 0) ? 0x7F80 : 0;
            }
            else
            {
                if (row > 5)
                {
                    rgb = 0x2C606060;
                    flg = 0x7FC0;
                    if (G.Cbuf_id != 0)
                    {
                        // scrolling rows (7 moves right, 8 left, with wrap), stepped only when Cbuf_id is nonzero
                        if (row == 7)
                        {
                            ps[-1]++;
                            if (ps[-1] > 0x168)
                            {
                                ps[-1] = -0x77;
                            }
                        }
                        if (pb[-5] == 8)
                        {
                            ps[-1]--;
                            if (ps[-1] < -0x78)
                            {
                                ps[-1] = 0x167;
                            }
                        }
                    }
                }
                if ((Cnf_status & 1) != 0)
                {
                    flg = 0;
                }
            }

            if (flg != 0)
            {
                pChars = Mojiretu;
                cnt = 0;
                if (pb[-3] != 0)
                {
                    glyph = pb[-3];
                    do
                    {
                        if (*pChars == 0xFF)
                        {
                            cnt++;
                        }
                        pChars++;
                    } while (glyph != cnt);
                }
                px = ps[-1];
                otz = pb[-4];
                py = ps[0];
                while (*pChars != 0xFF)
                {
                    pPoly = (POLY_FT4*)pOprim;
                    uv = Cnf_char[*pChars];
                    u1 = uv[0] + uv[2];
                    v2 = uv[1] + uv[3];
                    x1 = px + (USHORT)uv[2];
                    y2 = py + (USHORT)uv[3];
                    SetPolyFT4(pPoly);
                    *(ULONG*)&pPoly->r0 = rgb;
                    pPoly->x0 = px;
                    pPoly->y0 = py;
                    pPoly->u0 = uv[0];
                    pPoly->v0 = uv[1];
                    pPoly->clut = flg;
                    pPoly->x1 = x1;
                    pPoly->y1 = py;
                    pPoly->u1 = u1;
                    pPoly->v1 = uv[1];
                    pPoly->tpage = 0x9E;
                    pPoly->x2 = px;
                    pPoly->y2 = y2;
                    pPoly->u2 = uv[0];
                    pPoly->v2 = v2;
                    pPoly->x3 = x1;
                    pPoly->y3 = y2;
                    pPoly->u3 = u1;
                    pPoly->v3 = v2;
                    AddPrim(G.pOt1 + otz, pPoly);
                    px += uv[2];
                    pOprim = (POLY_FT4*)pOprim + 1;
                    pChars++;
                }
            }
        }
        pc++;
    } while (pc != &Cnf_work[CNF_SPR_COUNT]);
}

VOID Config_suuji_trans(VOID)
{
    SHORT x1;           // bottom-right screen x of the current digit quad
    SHORT y2;           // bottom-right screen y of the current digit quad
    UCHAR u1;           // bottom-right texel x of the current digit
    UCHAR v2;           // bottom-right texel y of the current digit
    INT i;              // digit slot index into Suuji[]/pos_x[]/pos_y[], counts down from 5
    UCHAR* uv;          // glyph metrics row from Cnf_char (u, v, w, h)
    POLY_FT4* pPoly;    // next free primitive slot (from pOprim)

    // draw x of each digit slot
    SHORT pos_x[6] =
    {
        0xED,   // 0 //
        0xDF,   // 1 //
        0xD1,   // 2 //
        0xED,   // 3 //
        0xDF,   // 4 //
        0xD1    // 5 //
    };
    // draw y of each digit slot
    SHORT pos_y[6] =
    {
        0x6C,   // 0 //
        0x6C,   // 1 //
        0x6C,   // 2 //
        0x83,   // 3 //
        0x83,   // 4 //
        0x83    // 5 //
    };

    i = 6;
    do
    {
        i--;
        if (Suuji[i] == 0xFF)
        {
            i -= 2;
        }
        else
        {
            pPoly = (POLY_FT4*)pOprim;
            uv = Cnf_char[Suuji[i]];
            u1 = uv[0] + uv[2];
            v2 = uv[1] + uv[3];
            x1 = pos_x[i] + (USHORT)uv[2];
            y2 = pos_y[i] + (USHORT)uv[3];
            SetPolyFT4(pPoly);
            *(ULONG*)&pPoly->r0 = 0x2C58A058;
            pPoly->x0 = pos_x[i];
            pPoly->y0 = pos_y[i];
            pPoly->u0 = uv[0];
            pPoly->v0 = uv[1];
            pPoly->clut = 0x7F80;
            pPoly->x1 = x1;
            pPoly->y1 = pos_y[i];
            pPoly->u1 = u1;
            pPoly->v1 = uv[1];
            pPoly->tpage = 0x9E;
            pPoly->x2 = pos_x[i];
            pPoly->y2 = y2;
            pPoly->u2 = uv[0];
            pPoly->v2 = v2;
            pPoly->x3 = x1;
            pPoly->y3 = y2;
            pPoly->u3 = u1;
            pPoly->v3 = v2;
            AddPrim(G.pOt1 + 10, pPoly);
            pOprim = (POLY_FT4*)pOprim + 1;
        }
    } while (i != 0);
}

VOID Config_lrgb(VOID)
{
    USHORT lrgb_file[3] = { PADDU_TIM, COLOR_TIM, PADDDSU_TIM };   // TIM file numbers
    ULONG ret;          // Cd_read result, tested against 0xFFFFFFFF, which Cd_read never returns
    // the trailing bytes after the NUL are alignment padding
#ifdef DISC2
    static const UCHAR color_tim_ld_mess[16] =
    {
        'C',    // 0 //
        'O',    // 1 //
        'L',    // 2 //
        'O',    // 3 //
        'R',    // 4 //
        '_',    // 5 //
        'T',    // 6 //
        'I',    // 7 //
        'M',    // 8 //
        '_',    // 9 //
        'L',    // 10 //
        'D',    // 11 //
        '\0',   // 12 //
        0x80,   // 13 //
        0xF9,   // 14 //
        0xF2    // 15 //
    };
#else
    static const UCHAR color_tim_ld_mess[16] =
    {
        'C',    // 0 //
        'O',    // 1 //
        'L',    // 2 //
        'O',    // 3 //
        'R',    // 4 //
        '_',    // 5 //
        'T',    // 6 //
        'I',    // 7 //
        'M',    // 8 //
        '_',    // 9 //
        'L',    // 10 //
        'D',    // 11 //
        '\0',   // 12 //
        0x82,   // 13 //
        0x82,   // 14 //
        0x82    // 15 //
    };
#endif

    ret = Cd_read((UINT)lrgb_file[Cnf_lit], (ULONG*)TIMFile, 0, (UCHAR*)color_tim_ld_mess);
    if (ret == 0xFFFFFFFF)
    {
        Cnf_debug |= 1;
    }
    Cnf_r_no = 0;
}

VOID Config_suuji(INT channel, UINT vol, INT option)
{
    INT spr_idx;    // Cnf_work index of this channel's zero-volume sprite
    INT on;             // Be_flg value that shows that sprite

    if (vol != 0)
    {
        if (vol >= 100)
        {
            Suuji[channel] = 0x17;
            Suuji[channel + 1] = 0x17;
            Suuji[channel + 2] = 0x18;
        }
        else
        {
            Suuji[channel + 1] = (vol / 10 == 0) ? 55 : vol / 10 + 23;
            Suuji[channel + 2] = 0x37;
            Suuji[channel] = vol % 10 + 23;
        }
        if (channel != 0)
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + 6;
        }
        else
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + 5;
        }
        Cnf_work[spr_idx].Be_flg = 0;
    }
    else
    {
        Suuji[channel] = 0xFF;
        Suuji[channel + 1] = 0xFF;
        Suuji[channel + 2] = 0xFF;
        if (channel != 0)
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + 6;
            on = 1;
        }
        else
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + 5;
            on = 1;
        }
        Cnf_work[spr_idx].Be_flg = on;
    }
}
