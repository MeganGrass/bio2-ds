/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\map\MAP_INFO.H
 */

#ifndef _MAP_INFO_H_
#define _MAP_INFO_H_

#include "STATUS.H"
#include "FLAG\FLAG_MAP.H"
#include "FLAG\FLAG_MAP_C.H"
#include "FLAG\FLAG_MAP_O.H"

// room sprites of map page 0
MAP_DATA Map_stage1_0[8] =
{
    { 0x00, 0x30, 0x6D, 0x56, 105,    27,     86,     99,     MAP_FLG_100,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0xA8, 0x80, 0x19, 0x21, 81,     79,     71,     112,    MAP_FLG_101,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0x90, 0x10, 0x26, 0x50, 81,     112,    75,     216,    MAP_FLG_102,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 2 //
    { 0x00, 0x90, 0x7D, 0x29, 169,    164,    165,    201,    MAP_FLG_103,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 3 //
    { 0x98, 0xA8, 0x2B, 0x49, 40,     119,    33,     189,    MAP_FLG_118,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 4 //
    { 0x00, 0xC8, 0x42, 0x1A, 43,     191,    -2,     216,    MAP_FLG_119,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 5 //
    { 0xC8, 0x80, 0x30, 0x0C, 91,     191,    45,     252,    MAP_FLG_11A,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 6 //
    { 0x48, 0xC8, 0x48, 0x1C, 120,    191,    85,     215,    MAP_FLG_11B,      MAP_C_FLG_NONE, 0x00, 0x00 } // 7 //
};

// room sprites of map page 1
MAP_DATA Map_stage1_1[4] =
{
    { 0x00, 0x48, 0x7E, 0x1E, 61,     67,     54,     91,     MAP_FLG_104,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x00, 0x20, 0x5D, 0x26, 107,    95,     85,     128,    MAP_FLG_105,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0x80, 0x10, 0x18, 0x14, 199,    95,     193,    166,    MAP_FLG_106,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 2 //
    { 0xA0, 0x10, 0x31, 0x4A, 223,    95,     192,    164,    MAP_FLG_107,      MAP_C_FLG_NONE, 0x00, 0x00 } // 3 //
};

// room sprites of map page 3
MAP_DATA Map_stage1_2[15] =
{
    { 0x90, 0x38, 0x36, 0x39, 227,    75,     219,    130,    MAP_FLG_108,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x80, 0x78, 0x3D, 0x3D, 216,    108,    209,    165,    MAP_FLG_109,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0xC8, 0x68, 0x21, 0x63, 207,    70,     201,    163,    MAP_FLG_10A,      MAP_C_FLG_10A, 0x00, 0x00 }, // 2 //
    { 0x80, 0x10, 0x18, 0x20, 216,    128,    208,    157,    MAP_FLG_10B,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 3 //
    { 0x00, 0x58, 0x50, 0x2D, 41,     73,     34,     135,    MAP_FLG_10C,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 4 //
    { 0x28, 0x20, 0x29, 0x28, 180,    104,    173,    141,    MAP_FLG_10D,      MAP_C_FLG_NONE, 0x01, 0x00 }, // 5 //
    { 0xE8, 0x38, 0x16, 0x20, 186,    112,    179,    139,    MAP_FLG_10E,      MAP_C_FLG_NONE, 0x01, 0x00 }, // 6 //
    { 0xD0, 0x10, 0x1D, 0x1A, 179,    143,    173,    164,    MAP_FLG_10F,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 7 //
    { 0x28, 0x88, 0x54, 0x5A, 100,    77,     113,    163,    MAP_FLG_110,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 8 //
    { 0x58, 0x38, 0x30, 0x25, 72,     106,    65,     138,    MAP_FLG_112,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 9 //
    { 0xA0, 0xC0, 0x21, 0x3D, 64,     106,    59,     162,    MAP_FLG_113,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 10 //
    { 0x00, 0x88, 0x23, 0x3A, 31,     109,    28,     162,    MAP_FLG_114,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 11 //
    { 0xC8, 0x38, 0x18, 0x28, 42,     118,    34,     154,    MAP_FLG_115,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 12 //
    { 0x80, 0xC0, 0x1F, 0x12, 248,    151,    242,    165,    MAP_FLG_116_P3,   MAP_C_FLG_NONE, 0x00, 0x00 }, // 13 //
    { 0xA0, 0x10, 0x30, 0x1D, 179,    75,     172,    100,    MAP_FLG_21B,      MAP_C_FLG_21B, 0x01, 0x00 } // 14 //
};

// room sprites of map page 4
MAP_DATA Map_stage1_3[3] =
{
    { 0x00, 0x20, 0x07, 0x5A, 168,    75,     161,    161,    MAP_FLG_117,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x40, 0x20, 0x14, 0x1F, 150,    139,    144,    160,    MAP_FLG_111,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0x08, 0x20, 0x33, 0x26, 120,    102,    114,    135,    MAP_FLG_112_P4,   MAP_C_FLG_NONE, 0x00, 0x00 } // 2 //
};

// room sprites of map page 2
MAP_DATA Map_stage2_0[18] =
{
    { 0x00, 0x70, 0x5C, 0x5A, 127,    92,     118,    169,    MAP_FLG_200,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 0 //
    { 0x18, 0x50, 0x20, 0x19, 99,     139,    92,     160,    MAP_FLG_201,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 1 //
    { 0x80, 0x10, 0x34, 0x26, 79,     115,    72,     152,    MAP_FLG_202,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 2 //
    { 0x40, 0x40, 0x16, 0x1E, 57,     123,    50,     151,    MAP_FLG_203,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 3 //
    { 0xA8, 0x50, 0x35, 0x31, 46,     115,    21,     180,    MAP_FLG_204,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 4 //
    { 0x60, 0x70, 0x39, 0x2D, 46,     70,     40,     111,    MAP_FLG_205,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 5 //
    { 0x80, 0x38, 0x20, 0x2E, 53,     77,     50,     120,    MAP_FLG_206,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 6 //
    { 0x20, 0x20, 0x1E, 0x2D, 102,    70,     95,     112,    MAP_FLG_207,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 7 //
    { 0x40, 0x20, 0x15, 0x1C, 111,    87,     94,     112,    MAP_FLG_208,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 8 //
    { 0xC0, 0x88, 0x18, 0x12, 79,     97,     71,     111,    MAP_FLG_209,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 9 //
    { 0xB8, 0x10, 0x40, 0x39, 179,    117,    152,    189,    MAP_FLG_20A,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 10 //
    { 0x60, 0xA0, 0x3D, 0x26, 191,    136,    184,    169,    MAP_FLG_20B,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 11 //
    { 0x58, 0x30, 0x28, 0x31, 203,    80,     196,    125,    MAP_FLG_20C,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 12 //
    { 0x00, 0x20, 0x1C, 0x26, 209,    91,     206,    125,    MAP_FLG_20D,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 13 //
    { 0xE0, 0x50, 0x19, 0x25, 178,    80,     172,    113,    MAP_FLG_20E,      MAP_C_FLG_20E_A_NOW, 0x00, 0x00 }, // 14 //
    { 0xA0, 0x88, 0x19, 0x3A, 243,    80,     236,    132,    MAP_FLG_20F,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 15 //
    { 0x00, 0x48, 0x12, 0x20, 243,    93,     235,    121,    MAP_FLG_210,      MAP_C_FLG_NONE,     0x00, 0x00 }, // 16 //
    { 0xC0, 0xA0, 0x13, 0x12, 251,    156,    232,    170,    MAP_FLG_116_P2,   MAP_C_FLG_NONE,     0x00, 0x00 } // 17 //
};

// room sprites of map page 5
MAP_DATA Map_stage2_1[11] =
{
    { 0x50, 0x60, 0x16, 0x1E, 140,    74,     113,    120,    MAP_FLG_300,      MAP_C_FLG_NONE, 0x03, 0x03 }, // 0 //
    { 0x00, 0x90, 0x1E, 0x1E, 33,     147,    27,     169,    MAP_FLG_301,      MAP_C_FLG_NONE, 0x00, 0x01 }, // 1 //
    { 0x20, 0x90, 0x31, 0x26, 152,    66,     125,    120,    MAP_FLG_308,      MAP_C_FLG_NONE, 0x03, 0x03 }, // 2 //
    { 0x80, 0x10, 0x5A, 0x4D, 184,    87,     178,    159,    MAP_FLG_211,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 3 //
    { 0x98, 0x60, 0x2A, 0x2B, 232,    78,     226,    117,    MAP_FLG_212,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 4 //
    { 0x58, 0x30, 0x21, 0x2D, 200,    86,     194,    127,    MAP_FLG_213,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 5 //
    { 0x80, 0x90, 0x11, 0x1D, 184,    102,    158,    147,    MAP_FLG_214,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 6 //
    { 0x70, 0x60, 0x1E, 0x27, 240,    139,    234,    174,    MAP_FLG_215,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 7 //
    { 0x00, 0x20, 0x4F, 0x4A, 106,    114,    88,     207,    MAP_FLG_216,      MAP_C_FLG_216, 0x00, 0x00 }, // 8 //
    { 0x00, 0x70, 0x49, 0x1A, 33,     138,    28,     170,    MAP_FLG_219,      MAP_C_FLG_NONE, 0x00, 0x01 }, // 9 //
    { 0x58, 0x90, 0x1F, 0x25, 75,     118,    47,     172,    MAP_FLG_21A,      MAP_C_FLG_NONE, 0x00, 0x01 } // 10 //
};

// room sprites of map page 6
#ifdef DISC2
MAP_DATA Map_stage3_0[11] =
{
    { 0x60, 0x30, 0x1A, 0x43, 85,     135,    57,     216,    MAP_FLG_302,      MAP_C_FLG_NONE, 0x00, 0x01 }, // 0 //
    { 0x30, 0x20, 0x2F, 0x20, 95,     71,     96,     99,     MAP_FLG_303,      MAP_C_FLG_NONE, 0x00, 0x01 }, // 1 //
    { 0x80, 0x40, 0x3A, 0x15, 103,    50,     97,     68,     MAP_FLG_304,      MAP_C_FLG_NONE, 0x00, 0x01 }, // 2 //
    { 0x80, 0x10, 0x4C, 0x2A, 142,    70,     135,    107,    MAP_FLG_305,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 3 //
    { 0x00, 0x58, 0x20, 0x15, 158,    50,     152,    68,     MAP_FLG_306,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 4 //
    { 0xD0, 0x10, 0x28, 0x3E, 216,    102,    190,    179,    MAP_FLG_307,      MAP_C_FLG_307, 0x00, 0x00 }, // 5 //
    { 0x00, 0x20, 0x1C, 0x31, 134,    139,    109,    203,    MAP_FLG_309,      MAP_C_FLG_NONE, 0x01, 0x00 }, // 6 //
    { 0x80, 0x58, 0x3A, 0x12, 134,    122,    108,    155,    MAP_FLG_30A,      MAP_C_FLG_NONE, 0x01, 0x00 }, // 7 //
    { 0x28, 0x78, 0x14, 0x12, 123,    102,    77,     151,    MAP_FLG_30B,      MAP_C_FLG_30B, 0x00, 0x00 }, // 8 //
    { 0xC8, 0x58, 0x0D, 0x0E, 91,     114,    65,     143,    MAP_FLG_30C,      MAP_C_FLG_NONE, 0x00, 0x01 }, // 9 //
    { 0xE0, 0x58, 0x0D, 0x0D, 236,    135,    209,    163,    MAP_FLG_30D,      MAP_C_FLG_NONE, 0x00, 0x00 } // 10 //
};
#else
MAP_DATA Map_stage3_0[11] =
{
    { 0x60, 0x30, 0x1A, 0x43, 85,     135,    57,     216,    MAP_FLG_302,      MAP_C_FLG_NONE, 0x00, 0x01 }, // 0 //
    { 0x30, 0x20, 0x2F, 0x20, 95,     71,     96,     99,     MAP_FLG_303,      MAP_C_FLG_NONE, 0x00, 0x01 }, // 1 //
    { 0x80, 0x40, 0x3A, 0x15, 103,    50,     97,     68,     MAP_FLG_304,      MAP_C_FLG_NONE, 0x00, 0x01 }, // 2 //
    { 0x80, 0x10, 0x4C, 0x2A, 142,    70,     135,    107,    MAP_FLG_305,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 3 //
    { 0x00, 0x58, 0x20, 0x15, 158,    50,     152,    68,     MAP_FLG_306,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 4 //
    { 0x68, 0x78, 0x28, 0x3E, 216,    102,    190,    179,    MAP_FLG_307,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 5 //
    { 0x00, 0x20, 0x1C, 0x31, 134,    139,    109,    203,    MAP_FLG_309,      MAP_C_FLG_NONE, 0x01, 0x00 }, // 6 //
    { 0x80, 0x58, 0x3A, 0x12, 134,    122,    108,    155,    MAP_FLG_30A,      MAP_C_FLG_NONE, 0x01, 0x00 }, // 7 //
    { 0x30, 0x48, 0x28, 0x21, 103,    103,    77,     151,    MAP_FLG_30B,      MAP_C_FLG_30B, 0x00, 0x00 }, // 8 //
    { 0xC8, 0x58, 0x0D, 0x0E, 91,     114,    65,     143,    MAP_FLG_30C,      MAP_C_FLG_NONE, 0x00, 0x01 }, // 9 //
    { 0xE0, 0x58, 0x0D, 0x0D, 236,    135,    209,    163,    MAP_FLG_30D,      MAP_C_FLG_NONE, 0x00, 0x00 } // 10 //
};
#endif

// room sprites of map page 7
MAP_DATA Map_stage4_0[6] =
{
    { 0xB0, 0x38, 0x2E, 0x1D, 232,    190,    226,    214,    MAP_FLG_400,      MAP_C_FLG_NONE, 0x03, 0x00 }, // 0 //
    { 0xB0, 0x10, 0x26, 0x22, 220,    166,    213,    196,    MAP_FLG_401_P7,   MAP_C_FLG_NONE, 0x03, 0x00 }, // 1 //
    { 0x38, 0x20, 0x1D, 0x32, 259,    94,     252,    139,    MAP_FLG_402,      MAP_C_FLG_NONE, 0x00, 0x03 }, // 2 //
    { 0x80, 0x10, 0x26, 0x22, 242,    78,     240,    108,    MAP_FLG_403_P7,   MAP_C_FLG_NONE, 0x00, 0x03 }, // 3 //
    { 0x00, 0x20, 0x32, 0x32, 109,    122,    69,     209,    MAP_FLG_409,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 4 //
    { 0x78, 0x40, 0x2D, 0x0A, 158,    145,    151,    150,    MAP_FLG_40B,      MAP_C_FLG_NONE, 0x03, 0x03 } // 5 //
};

// room sprites of map page 8
MAP_DATA Map_stage4_1[13] =
{
    { 0xB0, 0x38, 0x28, 0x16, 238,    190,    226,    216,    MAP_FLG_400,      MAP_C_FLG_NONE, 0x03, 0x00 }, // 0 //
    { 0xB0, 0x10, 0x26, 0x22, 220,    166,    213,    196,    MAP_FLG_401_P8,   MAP_C_FLG_401, 0x03, 0x00 }, // 1 //
    { 0x80, 0x10, 0x26, 0x22, 242,    78,     240,    108,    MAP_FLG_403_P8,   MAP_C_FLG_NONE, 0x00, 0x03 }, // 2 //
    { 0xD0, 0x58, 0x25, 0x40, 217,    107,    210,    167,    MAP_FLG_404,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 3 //
    { 0x00, 0x50, 0x2D, 0x3E, 177,    102,    170,    159,    MAP_FLG_405,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 4 //
    { 0x38, 0x68, 0x39, 0x15, 120,    102,    113,    119,    MAP_FLG_407,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 5 //
    { 0x00, 0x20, 0x31, 0x24, 109,    122,    68,     209,    MAP_FLG_408,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 6 //
    { 0x78, 0x68, 0x4E, 0x42, 66,     144,    59,     205,    MAP_FLG_40A,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 7 //
    { 0xE0, 0x10, 0x19, 0x16, 153,    164,    155,    181,    MAP_FLG_40C,      MAP_C_FLG_NONE, 0x03, 0x03 }, // 8 //
    { 0x38, 0x88, 0x2D, 0x1F, 76,     82,     71,     108,    MAP_FLG_40D,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 9 //
    { 0x38, 0x30, 0x3E, 0x2E, 74,     37,     69,     79,     MAP_FLG_40E,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 10 //
    { 0x00, 0x98, 0x2C, 0x0A, 177,    170,    170,    176,    MAP_FLG_40F,      MAP_C_FLG_NONE, 0x03, 0x03 }, // 11 //
    { 0x80, 0x38, 0x22, 0x24, 120,    162,    60,     205,    MAP_FLG_410,      MAP_C_FLG_NONE, 0x00, 0x00 } // 12 //
};

// room sprites of map page 9
MAP_DATA Map_stage5_0[4] =
{
    { 0x40, 0x20, 0x1D, 0x0D, 85,     113,    79,     121,    MAP_FLG_500,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x40, 0x38, 0x2A, 0x1A, 85,     100,    -3,     122,    MAP_FLG_501,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0x00, 0x20, 0x31, 0x37, 126,    95,     119,    145,    MAP_FLG_502,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 2 //
    { 0x80, 0x10, 0x37, 0x3F, 173,    87,     166,    145,    MAP_FLG_508,      MAP_C_FLG_NONE, 0x00, 0x00 } // 3 //
};

// room sprites of map page 10
MAP_DATA Map_stage5_1[3] =
{
    { 0x00, 0x20, 0x1A, 0x13, 138,    125,    132,    139,    MAP_FLG_503,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x80, 0x10, 0x60, 0x30, 120,    90,     113,    133,    MAP_FLG_504,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0x28, 0x20, 0x1C, 0x0A, 182,    109,    167,    114,    MAP_FLG_505,      MAP_C_FLG_NONE, 0x00, 0x00 } // 2 //
};

// room sprites of map page 11
MAP_DATA Map_stage5_2[3] =
{
    { 0x00, 0x20, 0x1A, 0x13, 143,    113,    137,    127,    MAP_FLG_503,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x80, 0x10, 0x45, 0x24, 125,    90,     118,    121,    MAP_FLG_506,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0x28, 0x20, 0x18, 0x29, 169,    123,    163,    163,    MAP_FLG_507,      MAP_C_FLG_NONE, 0x00, 0x00 } // 2 //
};

// room sprites of map page 12
MAP_DATA Map_stage5_3[2] =
{
    { 0xB0, 0x10, 0x60, 0x30, 120,    90,     66,     133,    MAP_FLG_509,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x28, 0x20, 0x1C, 0x0A, 135,    109,    120,    115,    MAP_FLG_505,      MAP_C_FLG_NONE, 0x00, 0x00 } // 1 //
};

// room sprites of map page 13
MAP_DATA Map_stage6_0[6] =
{
    { 0x78, 0x50, 0x3F, 0x30, 130,    49,     90,     92,     MAP_FLG_600,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x60, 0x30, 0x10, 0x10, 91,     67,     83,     79,     MAP_FLG_601,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0xC0, 0x10, 0x19, 0x35, 106,    69,     82,     129,    MAP_FLG_602,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 2 //
    { 0x80, 0x10, 0x3A, 0x3A, 121,    121,    113,    174,    MAP_FLG_603_P13,  MAP_C_FLG_NONE, 0x00, 0x00 }, // 3 //
    { 0x00, 0x20, 0x4E, 0x34, 177,    106,    168,    153,    MAP_FLG_604,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 4 //
    { 0x00, 0x58, 0x1C, 0x0A, 159,    68,     144,    73,     MAP_FLG_505,      MAP_C_FLG_NONE, 0x00, 0x00 } // 5 //
};

// room sprites of map page 14
MAP_DATA Map_stage6_1[1] =
{
    { 0x80, 0x10, 0x42, 0x3A, 92,     106,    87,     159,    MAP_FLG_603_P14,  MAP_C_FLG_NONE, 0x00, 0x00 } // 0 //
};

// room sprites of map page 15
MAP_DATA Map_stage6_2[1] =
{
    { 0x00, 0x20, 0x4E, 0x34, 128,    90,     124,    137,    MAP_FLG_605,      MAP_C_FLG_NONE, 0x00, 0x00 } // 0 //
};

// room sprites of map page 16
MAP_DATA Map_stage6_3[13] =
{
    { 0x80, 0x10, 0x57, 0x31, 126,    39,     110,    82,     MAP_FLG_606,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x60, 0x30, 0x16, 0x1B, 135,    35,     126,    60,     MAP_FLG_607,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0x00, 0x20, 0x52, 0x52, 117,    87,     111,    164,    MAP_FLG_608,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 2 //
    { 0x88, 0x88, 0x18, 0x1D, 63,     136,    36,     181,    MAP_FLG_609,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 3 //
    { 0x68, 0x78, 0x1E, 0x18, 69,     113,    42,     152,    MAP_FLG_60A,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 4 //
    { 0x88, 0x48, 0x34, 0x39, 86,     136,    79,     189,    MAP_FLG_60B,      MAP_C_FLG_60B, 0x00, 0x00 }, // 5 //
    { 0xC8, 0x48, 0x35, 0x38, 178,    136,    102,    189,    MAP_FLG_60C,      MAP_C_FLG_60C, 0x00, 0x00 }, // 6 //
    { 0x60, 0x50, 0x1E, 0x22, 205,    115,    199,    144,    MAP_FLG_60D,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 7 //
    { 0xE0, 0x10, 0x15, 0x26, 137,    171,    131,    194,    MAP_FLG_60E_P16,  MAP_C_FLG_NONE, 0x00, 0x00 }, // 8 //
    { 0x00, 0x78, 0x2E, 0x2A, 157,    171,    150,    211,    MAP_FLG_60F,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 9 //
    { 0x38, 0x78, 0x28, 0x22, 203,    171,    198,    199,    MAP_FLG_610,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 10 //
    { 0xA8, 0x88, 0x10, 0x10, 111,    59,     104,    71,     MAP_FLG_601,      MAP_C_FLG_NONE, 0x01, 0x01 }, // 11 //
    { 0x00, 0xA8, 0x1C, 0x0A, 179,    58,     164,    63,     MAP_FLG_505,      MAP_C_FLG_NONE, 0x00, 0x00 } // 12 //
};

// room sprites of map page 17
MAP_DATA Map_stage6_4[7] =
{
    { 0x80, 0x10, 0x36, 0x36, 130,    68,     121,    118,    MAP_FLG_612,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x50, 0x30, 0x25, 0x1A, 73,     58,     66,     81,     MAP_FLG_613,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0x00, 0x58, 0x45, 0x42, 62,     58,     56,     119,    MAP_FLG_614,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 2 //
    { 0x00, 0x20, 0x42, 0x2C, 78,     104,    71,     144,    MAP_FLG_615,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 3 //
    { 0x50, 0x58, 0x5F, 0x47, 126,    120,    120,    186,    MAP_FLG_616,      MAP_C_FLG_616, 0x00, 0x00 }, // 4 //
    { 0xC0, 0x10, 0x2E, 0x3A, 191,    97,     177,    150,    MAP_FLG_617,      MAP_C_FLG_NONE, 0x02, 0x02 }, // 5 //
    { 0xC0, 0x58, 0x17, 0x25, 132,    147,    126,    212,    MAP_FLG_60E_P17,  MAP_C_FLG_NONE, 0x00, 0x00 } // 6 //
};

// room sprites of map page 18
MAP_DATA Map_stage7_0[6] =
{
    { 0x78, 0x50, 0x39, 0x5A, 188,    33,     133,    154,    MAP_FLG_700,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x00, 0x20, 0x3A, 0x3A, 131,    101,    132,    154,    MAP_FLG_701,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 1 //
    { 0x40, 0x38, 0x2A, 0x29, 99,     138,    93,     173,    MAP_FLG_702,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 2 //
    { 0xC0, 0x58, 0x3F, 0x11, 174,    122,    166,    134,    MAP_FLG_703,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 3 //
    { 0x80, 0x10, 0x6B, 0x12, 67,     121,    61,     134,    MAP_FLG_704,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 4 //
    { 0x40, 0x20, 0x10, 0x0F, 187,    95,     80,     121,    MAP_FLG_601,      MAP_C_FLG_NONE, 0x00, 0x00 } // 5 //
};

// room sprites of map page 19
MAP_DATA Map_stage7_1[2] =
{
    { 0xC0, 0x58, 0x3F, 0x12, 174,    121,    166,    134,    MAP_FLG_703,      MAP_C_FLG_NONE, 0x00, 0x00 }, // 0 //
    { 0x80, 0x10, 0x6B, 0x12, 67,     121,    61,     134,    MAP_FLG_704,      MAP_C_FLG_NONE, 0x00, 0x00 } // 1 //
};

// indexed by map page: { room table, room count, Map_i_flg bit, maps_floc index }; pages 7 and 8 have swapped bits
MAP_STAGE_INFO Map_info[20] =
{
    { Map_stage1_0, 0x08, MAP_PAGE_1_0, 0x0000 }, // 0 //
    { Map_stage1_1, 0x04, MAP_PAGE_1_1, 0x0001 }, // 1 //
    { Map_stage2_0, 0x12, MAP_PAGE_2_0, 0x0004 }, // 2 //
    { Map_stage1_2, 0x0F, MAP_PAGE_1_2, 0x0002 }, // 3 //
    { Map_stage1_3, 0x03, MAP_PAGE_1_3, 0x0003 }, // 4 //
    { Map_stage2_1, 0x0B, MAP_PAGE_2_1, 0x0005 }, // 5 //
    { Map_stage3_0, 0x0B, MAP_PAGE_3_0, 0x0006 }, // 6 //
    { Map_stage4_0, 0x06, MAP_PAGE_4_1, 0x0007 }, // 7 //
    { Map_stage4_1, 0x0D, MAP_PAGE_4_0, 0x0008 }, // 8 //
    { Map_stage5_0, 0x04, MAP_PAGE_5_0, 0x0009 }, // 9 //
    { Map_stage5_1, 0x03, MAP_PAGE_5_1, 0x000A }, // 10 //
    { Map_stage5_2, 0x03, MAP_PAGE_5_2, 0x000B }, // 11 //
    { Map_stage5_3, 0x02, MAP_PAGE_5_3, 0x000C }, // 12 //
    { Map_stage6_0, 0x06, MAP_PAGE_6_0, 0x000D }, // 13 //
    { Map_stage6_1, 0x01, MAP_PAGE_6_1, 0x000E }, // 14 //
    { Map_stage6_2, 0x01, MAP_PAGE_6_2, 0x000F }, // 15 //
    { Map_stage6_3, 0x0D, MAP_PAGE_6_3, 0x0010 }, // 16 //
    { Map_stage6_4, 0x07, MAP_PAGE_6_4, 0x0011 }, // 17 //
    { Map_stage7_0, 0x06, MAP_PAGE_7_0, 0x0012 }, // 18 //
    { Map_stage7_1, 0x02, MAP_PAGE_7_1, 0x0013 } // 19 //
};

#endif      // _MAP_INFO_H_
