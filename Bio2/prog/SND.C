/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SND.C
 */
#include "DEF\TYPES.H"
extern SCHAR Vab_id[];    // no size here: CCPSX then keeps Vab_id addresses in registers across neighbouring accesses
#include <LIBCD.H>
#include <LIBDS.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <LIBSPU.H>
// Detailed voice-volume calls, not declared by LIBSND.H
extern SHORT SsUtGetDetVVol(SHORT vc, SHORT* detvoll, SHORT* detvolr);
extern SHORT SsUtSetDetVVol(SHORT vc, SHORT detvoll, SHORT detvolr);
#include "CONFIG.H"
#include "SND.H"
#include "PAD.H"
#include "CD.H"
#include "DIESPR.H"
#include "DOOR.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "DEF\RND.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MONITOR.H"
#include "OMA.H"
#include "PLAYER.H"
#include "SCA.H"
#include "SCE_AT.H"
#include "SUB.H"
#include "DIEDEMO.H"
#include "MOVIE.H"
#include "PL_WEP.H"
#include "ROOM.H"
#include "SCE2.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\DIV_CK.H"

// per-enemy-type SE CD file location table
tagfpos EnemSE_floc[146] =
{
    { 0x00000CA8, 0x0000, 0x00, 0x00 },   // 0 //
    { 0x00011FE0, 0x0002, 0x00, 0x09 },   // 1 //
    { 0x00000CA8, 0x0026, 0x00, 0x00 },   // 2 //
    { 0x000128E0, 0x0028, 0x00, 0x36 },   // 3 //
    { 0x00000CA8, 0x004E, 0x00, 0x00 },   // 4 //
    { 0x00012810, 0x0050, 0x00, 0x1B },   // 5 //
    { 0x00000CA8, 0x0076, 0x00, 0x00 },   // 6 //
    { 0x00012ED0, 0x0078, 0x00, 0x5F },   // 7 //
    { 0x00000CA8, 0x009E, 0x00, 0x00 },   // 8 //
    { 0x00011B90, 0x00A0, 0x00, 0x75 },   // 9 //
    { 0x00000CA8, 0x00C4, 0x00, 0x00 },   // 10 //
    { 0x000124C0, 0x00C6, 0x00, 0x7A },   // 11 //
    { 0x00000CA8, 0x00EB, 0x00, 0x00 },   // 12 //
    { 0x0000F8F0, 0x00ED, 0x00, 0x7E },   // 13 //
    { 0x00000CA8, 0x010D, 0x00, 0x00 },   // 14 //
    { 0x0000BCF0, 0x010F, 0x00, 0x38 },   // 15 //
    { 0x00000CA8, 0x0127, 0x00, 0x00 },   // 16 //
    { 0x00015150, 0x0129, 0x00, 0x26 },   // 17 //
    { 0x00000CA8, 0x0154, 0x00, 0x00 },   // 18 //
    { 0x00015150, 0x0156, 0x00, 0x26 },   // 19 //
    { 0x00000CA8, 0x0181, 0x00, 0x00 },   // 20 //
    { 0x00007E50, 0x0183, 0x00, 0x5E },   // 21 //
    { 0x00000CA8, 0x0193, 0x00, 0x00 },   // 22 //
    { 0x000096D0, 0x0195, 0x00, 0x77 },   // 23 //
    { 0x00000CA8, 0x01A8, 0x00, 0x00 },   // 24 //
    { 0x00006880, 0x01AA, 0x00, 0x20 },   // 25 //
    { 0x00000CA8, 0x01B8, 0x00, 0x00 },   // 26 //
    { 0x000180E0, 0x01BA, 0x00, 0x56 },   // 27 //
    { 0x00000CA8, 0x01EB, 0x00, 0x00 },   // 28 //
    { 0x0000F0C0, 0x01ED, 0x00, 0x24 },   // 29 //
    { 0x00000CA8, 0x020C, 0x00, 0x00 },   // 30 //
    { 0x00016400, 0x020E, 0x00, 0x3E },   // 31 //
    { 0x00000EA8, 0x023B, 0x00, 0x00 },   // 32 //
    { 0x000094A0, 0x023D, 0x00, 0x53 },   // 33 //
    { 0x00000CA8, 0x0250, 0x00, 0x00 },   // 34 //
    { 0x0000F430, 0x0252, 0x00, 0x12 },   // 35 //
    { 0x00000CA8, 0x0271, 0x00, 0x00 },   // 36 //
    { 0x000102C0, 0x0273, 0x00, 0x1C },   // 37 //
    { 0x00000CA8, 0x0294, 0x00, 0x00 },   // 38 //
    { 0x0001ECC0, 0x0296, 0x00, 0x5C },   // 39 //
    { 0x00000CA8, 0x02D4, 0x00, 0x00 },   // 40 //
    { 0x0001DD20, 0x02D6, 0x00, 0x1A },   // 41 //
    { 0x00000CA8, 0x0312, 0x00, 0x00 },   // 42 //
    { 0x0001FE00, 0x0314, 0x00, 0x72 },   // 43 //
    { 0x00000CA8, 0x0354, 0x00, 0x00 },   // 44 //
    { 0x0000DA70, 0x0356, 0x00, 0x10 },   // 45 //
    { 0x00000EA8, 0x0372, 0x00, 0x00 },   // 46 //
    { 0x0001D8B0, 0x0374, 0x00, 0x1F },   // 47 //
    { 0x00000EA8, 0x03B0, 0x00, 0x00 },   // 48 //
    { 0x00019530, 0x03B2, 0x00, 0x25 },   // 49 //
    { 0x00000EA8, 0x03E5, 0x00, 0x00 },   // 50 //
    { 0x00017A10, 0x03E7, 0x00, 0x2A },   // 51 //
    { 0x00000CA8, 0x0417, 0x00, 0x00 },   // 52 //
    { 0x0000D950, 0x0419, 0x00, 0x63 },   // 53 //
    { 0x00000CA8, 0x0435, 0x00, 0x00 },   // 54 //
    { 0x000014A0, 0x0437, 0x00, 0x2C },   // 55 //
    { 0x00000EA8, 0x043A, 0x00, 0xFF },   // 56 //
    { 0x00005E50, 0x043C, 0x00, 0x3B },   // 57 //
    { 0x00000EA8, 0x0448, 0x00, 0xFF },   // 58 //
    { 0x00005E30, 0x044A, 0x00, 0x01 },   // 59 //
    { 0x00000EA8, 0x0456, 0x00, 0xFF },   // 60 //
    { 0x00007100, 0x0458, 0x00, 0x04 },   // 61 //
    { 0x00000EA8, 0x0467, 0x00, 0xFF },   // 62 //
    { 0x00006130, 0x0469, 0x00, 0x22 },   // 63 //
    { 0x00000EA8, 0x0476, 0x00, 0x00 },   // 64 //
    { 0x0001D1A0, 0x0478, 0x00, 0x28 },   // 65 //
    { 0x00000EA8, 0x04B3, 0x00, 0x00 },   // 66 //
    { 0x0001C770, 0x04B5, 0x00, 0x67 },   // 67 //
    { 0x00000EA8, 0x04EE, 0x00, 0x00 },   // 68 //
    { 0x0001C770, 0x04F0, 0x00, 0x67 },   // 69 //
    { 0x00000EA8, 0x0529, 0x00, 0x00 },   // 70 //
    { 0x00019D50, 0x052B, 0x00, 0x32 },   // 71 //
    { 0x00000EA8, 0x055F, 0x00, 0x00 },   // 72 //
    { 0x0001D890, 0x0561, 0x00, 0x66 },   // 73 //
    { 0x00000EA8, 0x059D, 0x00, 0x00 },   // 74 //
    { 0x000191A0, 0x059F, 0x00, 0x1F },   // 75 //
    { 0x00000EA8, 0x05D2, 0x00, 0x00 },   // 76 //
    { 0x000180E0, 0x05D4, 0x00, 0x3B },   // 77 //
    { 0x00000EA8, 0x0605, 0x00, 0x00 },   // 78 //
    { 0x0001C1B0, 0x0607, 0x00, 0x4E },   // 79 //
    { 0x00000EA8, 0x0640, 0x00, 0x00 },   // 80 //
    { 0x0001C770, 0x0642, 0x00, 0x67 },   // 81 //
    { 0x00000EA8, 0x067B, 0x00, 0x00 },   // 82 //
    { 0x0001DD80, 0x067D, 0x00, 0x0A },   // 83 //
    { 0x00000EA8, 0x06B9, 0x00, 0x00 },   // 84 //
    { 0x0001DFB0, 0x06BB, 0x00, 0x2A },   // 85 //
    { 0x00000EA8, 0x06F7, 0x00, 0x00 },   // 86 //
    { 0x00019AA0, 0x06F9, 0x00, 0x0B },   // 87 //
    { 0x00000EA8, 0x072D, 0x00, 0x00 },   // 88 //
    { 0x000189E0, 0x072F, 0x00, 0x3E },   // 89 //
    { 0x00000EA8, 0x0761, 0x00, 0x00 },   // 90 //
    { 0x0001C770, 0x0763, 0x00, 0x67 },   // 91 //
    { 0x00000EA8, 0x079C, 0x00, 0x00 },   // 92 //
    { 0x00013850, 0x079E, 0x00, 0x20 },   // 93 //
    { 0x00000CA8, 0x07C6, 0x00, 0x00 },   // 94 //
    { 0x00012810, 0x07C8, 0x00, 0x1B },   // 95 //
    { 0x00000EA8, 0x07EE, 0x00, 0x00 },   // 96 //
    { 0x0001BEB0, 0x07F0, 0x00, 0x64 },   // 97 //
    { 0x00000EA8, 0x0828, 0x00, 0x00 },   // 98 //
    { 0x0001D1A0, 0x082A, 0x00, 0x28 },   // 99 //
    { 0x00000EA8, 0x0865, 0x00, 0x00 },   // 100 //
    { 0x0001D1A0, 0x0867, 0x00, 0x28 },   // 101 //
    { 0x00000EA8, 0x08A2, 0x00, 0x00 },   // 102 //
    { 0x0001D2D0, 0x08A4, 0x00, 0x7E },   // 103 //
    { 0x00000EA8, 0x08DF, 0x00, 0x00 },   // 104 //
    { 0x0001D3A0, 0x08E1, 0x00, 0x53 },   // 105 //
    { 0x00000EA8, 0x091C, 0x00, 0x00 },   // 106 //
    { 0x00019D50, 0x091E, 0x00, 0x34 },   // 107 //
    { 0x00000EA8, 0x0952, 0x00, 0x00 },   // 108 //
    { 0x00018C90, 0x0954, 0x00, 0x02 },   // 109 //
    { 0x00000EA8, 0x0986, 0x00, 0x00 },   // 110 //
    { 0x00018530, 0x0988, 0x00, 0x03 },   // 111 //
    { 0x00000EA8, 0x09B9, 0x00, 0x00 },   // 112 //
    { 0x0001BC60, 0x09BB, 0x00, 0x20 },   // 113 //
    { 0x00000EA8, 0x09F3, 0x00, 0x00 },   // 114 //
    { 0x00017C90, 0x09F5, 0x00, 0x6F },   // 115 //
    { 0x00000EA8, 0x0A25, 0x00, 0x00 },   // 116 //
    { 0x000185C0, 0x0A27, 0x00, 0x6D },   // 117 //
    { 0x00000EA8, 0x0A58, 0x00, 0x00 },   // 118 //
    { 0x0001F710, 0x0A5A, 0x00, 0x0F },   // 119 //
    { 0x00000EA8, 0x0A99, 0x00, 0x00 },   // 120 //
    { 0x0000C980, 0x0A9B, 0x00, 0x52 },   // 121 //
    { 0x00000EA8, 0x0AB5, 0x00, 0x00 },   // 122 //
    { 0x0001CA00, 0x0AB7, 0x00, 0x65 },   // 123 //
    { 0x00000EA8, 0x0AF1, 0x00, 0x00 },   // 124 //
    { 0x00014C30, 0x0AF3, 0x00, 0x31 },   // 125 //
    { 0x00000EA8, 0x0B1D, 0x00, 0x00 },   // 126 //
    { 0x00013B70, 0x0B1F, 0x00, 0x3C },   // 127 //
    { 0x00000EA8, 0x0B47, 0x00, 0x00 },   // 128 //
    { 0x00011E20, 0x0B49, 0x00, 0x58 },   // 129 //
    { 0x00000EA8, 0x0B6D, 0x00, 0x00 },   // 130 //
    { 0x00010890, 0x0B6F, 0x00, 0x3F },   // 131 //
    { 0x00000EA8, 0x0B91, 0x00, 0x00 },   // 132 //
    { 0x0000F7D0, 0x0B93, 0x00, 0x4D },   // 133 //
    { 0x00000CA8, 0x0BB2, 0x00, 0x00 },   // 134 //
    { 0x0000F430, 0x0BB4, 0x00, 0x12 },   // 135 //
    { 0x00000CA8, 0x0BD3, 0x00, 0x00 },   // 136 //
    { 0x0000F430, 0x0BD5, 0x00, 0x12 },   // 137 //
    { 0x00000EA8, 0x0BF4, 0x00, 0x00 },   // 138 //
    { 0x00012DF0, 0x0BF6, 0x00, 0x60 },   // 139 //
    { 0x00000EA8, 0x0C1C, 0x00, 0x00 },   // 140 //
    { 0x0001D5C0, 0x0C1E, 0x00, 0x30 },   // 141 //
    { 0x00000EA8, 0x0C59, 0x00, 0x00 },   // 142 //
    { 0x0001C500, 0x0C5B, 0x00, 0x12 },   // 143 //
    { 0x00000EA8, 0x0C94, 0x00, 0xFF },   // 144 //
    { 0x00017060, 0x0C96, 0x00, 0x37 }    // 145 //
};

ULONG Cd_watchdog_cnt = 0;    // CD stall counter, bumped by Snd_cd_watchdog

// left/right volume table, indexed by direction
UCHAR LRVT[128] =
{
    0x7F,   // 0 //
    0x7F,   // 1 //
    0x7F,   // 2 //
    0x7F,   // 3 //
    0x7F,   // 4 //
    0x7F,   // 5 //
    0x7E,   // 6 //
    0x7E,   // 7 //
    0x7E,   // 8 //
    0x7E,   // 9 //
    0x7E,   // 10 //
    0x7D,   // 11 //
    0x7D,   // 12 //
    0x7D,   // 13 //
    0x7D,   // 14 //
    0x7C,   // 15 //
    0x7C,   // 16 //
    0x7C,   // 17 //
    0x7B,   // 18 //
    0x7B,   // 19 //
    0x7B,   // 20 //
    0x7A,   // 21 //
    0x7A,   // 22 //
    0x79,   // 23 //
    0x79,   // 24 //
    0x78,   // 25 //
    0x77,   // 26 //
    0x76,   // 27 //
    0x75,   // 28 //
    0x74,   // 29 //
    0x73,   // 30 //
    0x72,   // 31 //
    0x71,   // 32 //
    0x70,   // 33 //
    0x6F,   // 34 //
    0x6E,   // 35 //
    0x6D,   // 36 //
    0x6C,   // 37 //
    0x6B,   // 38 //
    0x6A,   // 39 //
    0x69,   // 40 //
    0x68,   // 41 //
    0x67,   // 42 //
    0x66,   // 43 //
    0x65,   // 44 //
    0x64,   // 45 //
    0x63,   // 46 //
    0x62,   // 47 //
    0x61,   // 48 //
    0x60,   // 49 //
    0x5F,   // 50 //
    0x5E,   // 51 //
    0x5D,   // 52 //
    0x5C,   // 53 //
    0x5B,   // 54 //
    0x5A,   // 55 //
    0x59,   // 56 //
    0x58,   // 57 //
    0x57,   // 58 //
    0x56,   // 59 //
    0x55,   // 60 //
    0x54,   // 61 //
    0x53,   // 62 //
    0x52,   // 63 //
    0x51,   // 64 //
    0x50,   // 65 //
    0x4F,   // 66 //
    0x4E,   // 67 //
    0x4D,   // 68 //
    0x4C,   // 69 //
    0x4B,   // 70 //
    0x4A,   // 71 //
    0x49,   // 72 //
    0x48,   // 73 //
    0x47,   // 74 //
    0x46,   // 75 //
    0x45,   // 76 //
    0x44,   // 77 //
    0x43,   // 78 //
    0x42,   // 79 //
    0x41,   // 80 //
    0x40,   // 81 //
    0x3F,   // 82 //
    0x3E,   // 83 //
    0x3D,   // 84 //
    0x3C,   // 85 //
    0x3B,   // 86 //
    0x3A,   // 87 //
    0x39,   // 88 //
    0x38,   // 89 //
    0x37,   // 90 //
    0x36,   // 91 //
    0x35,   // 92 //
    0x34,   // 93 //
    0x33,   // 94 //
    0x32,   // 95 //
    0x31,   // 96 //
    0x30,   // 97 //
    0x2F,   // 98 //
    0x2E,   // 99 //
    0x2D,   // 100 //
    0x2C,   // 101 //
    0x2B,   // 102 //
    0x2A,   // 103 //
    0x29,   // 104 //
    0x28,   // 105 //
    0x27,   // 106 //
    0x26,   // 107 //
    0x25,   // 108 //
    0x24,   // 109 //
    0x23,   // 110 //
    0x22,   // 111 //
    0x21,   // 112 //
    0x20,   // 113 //
    0x1F,   // 114 //
    0x1E,   // 115 //
    0x1D,   // 116 //
    0x1C,   // 117 //
    0x1B,   // 118 //
    0x1A,   // 119 //
    0x19,   // 120 //
    0x18,   // 121 //
    0x17,   // 122 //
    0x16,   // 123 //
    0x15,   // 124 //
    0x14,   // 125 //
    0x13,   // 126 //
    0x12    // 127 //
};

// pan attenuation table, indexed by 3D distance index
UCHAR PANVT[128] =
{
    0x00,   // 0 //
    0x02,   // 1 //
    0x04,   // 2 //
    0x06,   // 3 //
    0x08,   // 4 //
    0x0A,   // 5 //
    0x0C,   // 6 //
    0x0E,   // 7 //
    0x10,   // 8 //
    0x11,   // 9 //
    0x12,   // 10 //
    0x13,   // 11 //
    0x14,   // 12 //
    0x15,   // 13 //
    0x16,   // 14 //
    0x17,   // 15 //
    0x18,   // 16 //
    0x19,   // 17 //
    0x1A,   // 18 //
    0x1B,   // 19 //
    0x1C,   // 20 //
    0x1D,   // 21 //
    0x1E,   // 22 //
    0x1F,   // 23 //
    0x20,   // 24 //
    0x21,   // 25 //
    0x22,   // 26 //
    0x23,   // 27 //
    0x23,   // 28 //
    0x24,   // 29 //
    0x24,   // 30 //
    0x25,   // 31 //
    0x25,   // 32 //
    0x26,   // 33 //
    0x26,   // 34 //
    0x27,   // 35 //
    0x27,   // 36 //
    0x28,   // 37 //
    0x28,   // 38 //
    0x29,   // 39 //
    0x29,   // 40 //
    0x29,   // 41 //
    0x2A,   // 42 //
    0x2A,   // 43 //
    0x2A,   // 44 //
    0x2B,   // 45 //
    0x2B,   // 46 //
    0x2B,   // 47 //
    0x2C,   // 48 //
    0x2C,   // 49 //
    0x2C,   // 50 //
    0x2D,   // 51 //
    0x2D,   // 52 //
    0x2D,   // 53 //
    0x2E,   // 54 //
    0x2E,   // 55 //
    0x2E,   // 56 //
    0x2F,   // 57 //
    0x2F,   // 58 //
    0x2F,   // 59 //
    0x30,   // 60 //
    0x30,   // 61 //
    0x30,   // 62 //
    0x31,   // 63 //
    0x31,   // 64 //
    0x31,   // 65 //
    0x32,   // 66 //
    0x32,   // 67 //
    0x32,   // 68 //
    0x33,   // 69 //
    0x33,   // 70 //
    0x33,   // 71 //
    0x34,   // 72 //
    0x34,   // 73 //
    0x34,   // 74 //
    0x35,   // 75 //
    0x35,   // 76 //
    0x35,   // 77 //
    0x36,   // 78 //
    0x36,   // 79 //
    0x36,   // 80 //
    0x37,   // 81 //
    0x37,   // 82 //
    0x37,   // 83 //
    0x38,   // 84 //
    0x38,   // 85 //
    0x38,   // 86 //
    0x39,   // 87 //
    0x39,   // 88 //
    0x39,   // 89 //
    0x3A,   // 90 //
    0x3A,   // 91 //
    0x3A,   // 92 //
    0x3B,   // 93 //
    0x3B,   // 94 //
    0x3B,   // 95 //
    0x3C,   // 96 //
    0x3C,   // 97 //
    0x3C,   // 98 //
    0x3D,   // 99 //
    0x3D,   // 100 //
    0x3D,   // 101 //
    0x3E,   // 102 //
    0x3E,   // 103 //
    0x3E,   // 104 //
    0x3F,   // 105 //
    0x3F,   // 106 //
    0x3F,   // 107 //
    0x40,   // 108 //
    0x40,   // 109 //
    0x40,   // 110 //
    0x41,   // 111 //
    0x41,   // 112 //
    0x41,   // 113 //
    0x42,   // 114 //
    0x42,   // 115 //
    0x42,   // 116 //
    0x43,   // 117 //
    0x43,   // 118 //
    0x43,   // 119 //
    0x44,   // 120 //
    0x44,   // 121 //
    0x44,   // 122 //
    0x45,   // 123 //
    0x45,   // 124 //
    0x45,   // 125 //
    0x45,   // 126 //
    0x46    // 127 //
};

// Bgm_room_tbl base index per stage
UCHAR nroom[8] =
{
    0x00,   // 0 //
    0x1F,   // 1 //
    0x3D,   // 2 //
    0x4D,   // 3 //
    0x60,   // 4 //
    0x6C,   // 5 //
    0x86,   // 6 //
    0x00    // 7 //
};

// COREnn_EDH names (FILECODE.H), by core_type_no
USHORT Core_edh[24] =
{
    CORE00_EDH,   // 0 //
    CORE01_EDH,   // 1 //
    CORE00_EDH,   // 2 //
    CORE01_EDH,   // 3 //
    CORE00_EDH,   // 4 //
    CORE01_EDH,   // 5 //
    CORE00_EDH,   // 6 //
    CORE01_EDH,   // 7 //
    CORE00_EDH,   // 8 //
    CORE01_EDH,   // 9 //
    CORE00_EDH,   // 10 //
    CORE0B_EDH,   // 11 //
    CORE0C_EDH,   // 12 //
    CORE0D_EDH,   // 13 //
    CORE0E_EDH,   // 14 //
    CORE0F_EDH,   // 15 //
    CORE10_EDH,   // 16 //
    CORE11_EDH,   // 17 //
    CORE12_EDH,   // 18 //
    CORE13_EDH,   // 19 //
    CORE14_EDH,   // 20 //
    CORE15_EDH,   // 21 //
    CORE00_EDH,   // 22 //
    CORE00_EDH    // 23 //
};

// COREnn_VB names (FILECODE.H), by core_type_no
USHORT Core_vbd[24] =
{
    CORE00_VB,   // 0 //
    CORE01_VB,   // 1 //
    CORE00_VB,   // 2 //
    CORE01_VB,   // 3 //
    CORE00_VB,   // 4 //
    CORE01_VB,   // 5 //
    CORE00_VB,   // 6 //
    CORE01_VB,   // 7 //
    CORE00_VB,   // 8 //
    CORE01_VB,   // 9 //
    CORE00_VB,   // 10 //
    CORE0B_VB,   // 11 //
    CORE0C_VB,   // 12 //
    CORE0D_VB,   // 13 //
    CORE0E_VB,   // 14 //
    CORE0F_VB,   // 15 //
    CORE10_VB,   // 16 //
    CORE11_VB,   // 17 //
    CORE12_VB,   // 18 //
    CORE13_VB,   // 19 //
    CORE14_VB,   // 20 //
    CORE15_VB,   // 21 //
    CORE00_VB,   // 22 //
    CORE00_VB    // 23 //
};

// ARMSnn_EDH names (FILECODE.H), by arms_type_no
USHORT Arms_edh[20] =
{
    ARMS01_EDH,   // 0 //
    ARMS01_EDH,   // 1 //
    ARMS02_EDH,   // 2 //
    ARMS03_EDH,   // 3 //
    ARMS04_EDH,   // 4 //
    ARMS05_EDH,   // 5 //
    ARMS06_EDH,   // 6 //
    ARMS07_EDH,   // 7 //
    ARMS08_EDH,   // 8 //
    ARMS09_EDH,   // 9 //
    ARMS0A_EDH,   // 10 //
    ARMS0B_EDH,   // 11 //
    ARMS0C_EDH,   // 12 //
    ARMS0D_EDH,   // 13 //
    ARMS0E_EDH,   // 14 //
    ARMS0F_EDH,   // 15 //
    ARMS10_EDH,   // 16 //
    ARMS11_EDH,   // 17 //
    ARMS12_EDH,   // 18 //
    ARMS13_EDH    // 19 //
};

UCHAR Fade_rtn;    // BGM fade state (0 idle, 1 fading, 2 done)
EDT_TABLE_WORK* pEdt_adr[6];    // per-bank EDT table pointers (zero until each bank loads)
UCHAR Fade_time;    // BGM fade time countdown
INT Sesz;    // 3D SE distance index (0..0x7F)

VOID Snd_sys_init(VOID)
{
    LONG i;  // result of SpuClearReverbWorkArea, retried until it succeeds

    Snd_sys_init_sub();
    SsInit();
    SsSetTableSize((CHAR*)Seq_table, 3, 1);
    SsSetTickMode(1);
    SsUtSetReverbType(3);
    do
    {
        i = SpuClearReverbWorkArea(3);
    } while (i == -1);
    SsUtReverbOn();
    SsUtSetReverbDepth(RevD_vol.left, RevD_vol.right);
    SsSetReservedVoice(22);
    Snd_sys_start(1);
    return;
}

VOID Snd_vab_close(INT Slot, INT Flg)
{
    if (Flg != 0)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[Slot]);
        // stores -1 as a signed byte, so the element is written through a signed char pointer
        *((SCHAR*)&Vab_id[Slot]) = -1;
    }
    return;
}

VOID Snd_sys_init2(VOID)
{
    /* Both walks are index loops on one unsigned counter: CCPSX turns each into pointer steps and removes
       the counter, since an unsigned counter gives the end test used in both loops. */
    ULONG cnt0;  // sequence slot index

    RoomVbSize = 0;
    MainVbSize = 0;
    Reverb_flg = 0;
    /* Release the three sequence slots: a slot in use (Flg set) is stopped if SsIsEos reports it still playing
       and its Flg is cleared; an open slot (Seq_no >= 0) is closed and marked free with -1. */
    for (cnt0 = 0; cnt0 < 3; cnt0++)
    {
        if (Seq_ctr[cnt0].Flg != 0)
        {
            if (SsIsEos((SHORT)Seq_ctr[cnt0].Seq_no, 0) != 0)
            {
                SsSeqStop((SHORT)Seq_ctr[cnt0].Seq_no);
            }
            Seq_ctr[cnt0].Flg = 0;
        }
        if (Seq_ctr[cnt0].Seq_no >= 0)
        {
            SsSeqClose((SHORT)Seq_ctr[cnt0].Seq_no);
            Seq_ctr[cnt0].Seq_no = -1;
        }
    }
    SsUtAllKeyOff(0);
    /* Close every open VAB slot (Vab_id[0..6]); -1 is kept in one saved register for both the compare and the
       store, so the element is written through a signed char pointer -- an unsigned store would need a second
       constant (255). */
    for (cnt0 = 0; cnt0 < 7; cnt0++)
    {
        if ((SCHAR)Vab_id[cnt0] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[cnt0]);
            *((SCHAR*)&Vab_id[cnt0]) = -1;
        }
    }
    return;
}

VOID Snd_sys_Allvoff(VOID)
{
    SsUtAllKeyOff(0);
    return;
}

VOID Snd_sys_init_sub(VOID)
{
    INT i;  // Se_pri entry index, counted down

    Snd_fade_state = 0;
    Fade_time = 0;
    Snd_sys_once = 0;
    Snd_cd_on = 0;
    *(ULONG*)&Main_vol = 0x7F007F;
    *(ULONG*)&Rev_vol = 0x400040;
    *(ULONG*)&RevD_vol = 0x400040;
    *(ULONG*)&Cd_vol = 0x7F007F;
    *((SCHAR*)&Vab_id[3]) = -1;
    *((SCHAR*)&Vab_id[2]) = -1;
    *((SCHAR*)&Vab_id[1]) = -1;
    *((SCHAR*)&Vab_id[0]) = -1;
    *((SCHAR*)&Vab_id[6]) = -1;
    *((SCHAR*)&Vab_id[5]) = -1;
    *((SCHAR*)&Vab_id[4]) = -1;
    i = 24;
    do
    {
        i--;
        *(USHORT*)&Se_pri[i] = 0;
        *(ULONG*)(sel_no + i * 0x20) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 4) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 8) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 12) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 16) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 20) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 24) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 28) = 0;
    } while (i != 0);
    pEdt_adr[0] = (EDT_TABLE_WORK*)0x801FB700;    // door sound bank buffer, addressed by a fixed-RAM constant
    pEdt_adr[1] = (EDT_TABLE_WORK*)Arms_edt_buf;
    pEdt_adr[5] = 0;
    pEdt_adr[3] = 0;
    pEdt_adr[2] = 0;
    return;
}

VOID Snd_key_off_all(VOID)
{
    INT i;  // voice index, counted down
    INT Ofs;    // byte offset of record i in sel_no (i * 0x20)
    ULONG voice_bit;    // SPU voice mask for voice i
    SpuVoiceAttr Voice_info;    // SPU attribute readback for the voice; its start address is tested against the VAB area

    i = 24;
    do
    {
        i--;
        voice_bit = 1 << i;
        if (SpuGetKeyStatus(voice_bit) != 0)
        {
            Voice_info.voice = voice_bit;
            SpuGetVoiceAttr(&Voice_info);
            // Voice_info.addr: SPU start address field
            if ((ULONG)(Voice_info.addr - 0x14441) < 169999)
            {
                SpuSetKey(0, voice_bit);
            }
        }
    } while (i != 0);
    /* Second walk over the 24 sel_no request records (0x20 bytes each), from record 23 down to record 0.
       Each field is reached as sel_no + field + offset. */
    i = 24;
    do
    {
        i--;
        Ofs = i * 0x20;
        if ((*(SHORT*)(sel_no + Ofs + 4) != 4) || (sel_no[Ofs + 1] != 3))
        {
            sel_no[Ofs] = 0;
            *(SHORT*)(sel_no + Ofs + 0x12) = 0;
        }
    } while (i != 0);
    return;
}

VOID Snd_sys_init_sub2(VOID)
{
    INT k;  // Seq_ctr slot index, counted down

    RoomVbSize = 0;
    MainVbSize = 0;
    Bgm.Sub = 0xFF;
    Bgm.Main = 0xFF;
    /* Walks the three SEQCTR entries from the last one down. Each entry is written as two words: Flg (0), Ctrl,
       Seq_no and Vab_id (0xFF, -1) as 0xFFFFFF00, and Vol.left and Vol.right (0x6E) as 0x006E006E. */
    k = 3;
    do
    {
        k--;
        *(ULONG*)&Seq_ctr[k] = 0xFFFFFF00;
        *(ULONG*)&Seq_ctr[k].Vol = 0x006E006E;
    } while (k != 0);
    return;
}

VOID Snd_sys_start(UCHAR ck)
{
    if (ck != 0)
    {
        SsStart();
    }
    SsSetMVol(Main_vol.left, Main_vol.right);
    SsSetRVol(Rev_vol.left, Rev_vol.right);
    SsSetSerialAttr(0, 0, 0);
    SsSetSerialVol(0, Cd_vol.left, Cd_vol.right);
    return;
}

VOID Snd_sys_stereo(UCHAR sorm)
{
    DslATV volume[2];    // CD audio mix attributes passed to DsMix; only element 0 is written, element 1 is an unused stack slot

    if ((sorm & 1) != 0)
    {
        Cd_set_stereo(0);
        SsSetMono();
        volume[0].val0 = 63;
        volume[0].val1 = 63;
        volume[0].val2 = 63;
        volume[0].val3 = 63;
    }
    else
    {
        Cd_set_stereo(1);
        SsSetStereo();
        volume[0].val0 = 127;
        volume[0].val1 = 0;
        volume[0].val2 = 127;
        volume[0].val3 = 0;
    }
    DsMix(volume);
    return;
}

VOID Snd_sys_core_set(UCHAR core_type_no, UCHAR sw)
{
    register ULONG Size;    // byte size returned by Cd_read for the EDH file; locates the trailer words
    register UCHAR* pData;    // load buffer (Core_edt_buf) holding the EDH data and VAB header
    register ULONG Retry;    // VAB header open failure count (gives up at 8)
    register ULONG Retry2;    // VAB body transfer failure count (gives up at 8)

    Snd_cd_on = 1;
    Retry = 0;
    Retry2 = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
    if (((SCHAR*)Vab_id)[4] != -1)
    {
        SsVabClose(((SCHAR*)Vab_id)[4]);
        ((SCHAR*)Vab_id)[4] = -1;
    }
    pData = Core_edt_buf;
    pEdt_adr[4] = (EDT_TABLE_WORK*)pData;
    Size = Cd_read(Core_edh[core_type_no], (ULONG*)pData, 1, (UCHAR*)"              CORE EDH");
    pVh_tbl[4] = (ULONG*)(pData + *(ULONG*)(pData + Size - 8));
    do
    {
        Task_sleep(1);
    } while (SsVabTransCompleted(0) == 0);
    ((SCHAR*)Vab_id)[4] = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[4], 4, 0x1020);
    if (((SCHAR*)Vab_id)[4] == -1)
    {
        Retry++;
        Snd_vab_close(4, 0);
        if (Retry == 8) goto give_up;
        goto retry;
    }
    Retry = 0;
    if (sw == 4)
    {
        Cd_read(Core_vbd[core_type_no], (ULONG*)0x80198000, 0, (UCHAR*)"              CORE VBD");
        if (SsVabTransBody((UCHAR*)0x80198000, ((SCHAR*)Vab_id)[4]) == -1)
        {
            Retry2++;
            Snd_vab_close(((SCHAR*)Vab_id)[4], 0x1020);
            if (Retry2 != 8) goto retry;
give_up:
            Task_sleep(1);
            return;
        }
        Cd_watchdog_cnt = 0;
        while (SsVabTransCompleted(0) == 0)
        {
            Snd_cd_watchdog();
            Task_sleep(1);
        }
    }
    else
    {
        if (Cd_read_s(Core_vbd[core_type_no], 0, (ULONG*)0x801BFA14, ((SCHAR*)Vab_id)[4], (UCHAR*)"              CORE VBD") == -1) goto retry;
        Pl_set_packet();
    }
    Task_sleep(1);
    Snd_cd_on = 0;
}

/* The oversize-VAB wait loop reuses VbSize itself as its own countdown, keeping it live
   across the Task_sleep call in a callee-saved register. */
VOID Snd_sys_arms_set(UCHAR arms_type_no)
{
    SHORT sts;    // SPU VAB transfer/open status
    ULONG cd_ret;    // Cd_read result: EDT byte size, then the VBD read result (0xFFFFFFFF = failed)
    INT vab_off;    // offset of the VAB header inside the loaded EDT
    register ULONG VbSize;    // VAB body size in bytes; also reused as the wait countdown
    register UCHAR* pData;    // EDT load buffer (Arms_edt_buf)
    INT retry_cnt;    // VAB open failure count (gives up at 8)

    Snd_cd_on = 1;
    retry_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
    if ((SCHAR)Vab_id[1] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[1]);
        *((SCHAR*)&Vab_id[1]) = -1;
    }
    pData = Arms_edt_buf;
    cd_ret = Cd_read((UINT)((USHORT*)Arms_edh)[arms_type_no], (ULONG*)pData, 1, (UCHAR*)"              ARMS EDT");
    vab_off = EDT_VAB_OFS(pData, cd_ret);
    pVh_tbl[1] = (ULONG*)(pData + vab_off);
    VbSize = ((VabHdr*)pVh_tbl[1])->fsize;
    VbSize -= 0xA10 + ((UINT)((VabHdr*)pVh_tbl[1])->ps << 9);
    VbSize &= 0xFFFFFFF0;
    if (36000 < VbSize)
    {
        VbSize = 0x96;
        do
        {
            Task_sleep(1);
            VbSize--;
        } while (VbSize != 0);
        return;
    }
    do
    {
        Task_sleep(1);
        sts = SsVabTransCompleted(0);
    } while (sts == 0);
    sts = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[1], 1, 0xB7A0);
    Vab_id[1] = (CHAR)sts;
    if ((INT)(SCHAR)Vab_id[1] == -1)
    {
        retry_cnt++;
        Snd_vab_close(1, 0);
        if (retry_cnt == 8)
        {
            Task_sleep(1);
            return;
        }
        goto retry;
    }
    retry_cnt = 0;
    cd_ret = Cd_read_s((UINT)((USHORT*)Arms_vbd)[arms_type_no], 0, (ULONG*)0x801BFA14, (INT)(SCHAR)Vab_id[1], (UCHAR*)"              ARMS VBD");    // 0x801BFA14 is the Font_tim_buf scratch buffer
    if (cd_ret != 0xFFFFFFFF)
    {
        Pl_set_packet();
        Task_sleep(1);
        Snd_cd_on = 0;
        return;
    }
    goto retry;
}

/* The header loads for Reverb_flg and RoomVbSize come first, then the room EDT pointer goes to
   pEdt_adr[2] and pEdt_adr[5] (two stores of one value, slot 5 first), then the VAB header pointer
   to pVh_tbl[2]. */
VOID Snd_sys_room_set(VOID)
{
    SHORT sts;    // SPU VAB transfer/open status
    INT retry_cnt;    // VAB open failure count (gives up at 8)
    INT trans_cnt;    // VAB body transfer failure count (gives up at 8)

    Snd_cd_on = 1;
    retry_cnt = 0;
    trans_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
    Snd_key_off_all();
    if ((SCHAR)Vab_id[2] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[2]);
        *((SCHAR*)&Vab_id[2]) = -1;
    }
    if ((SCHAR)Vab_id[3] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[3]);
        *((SCHAR*)&Vab_id[3]) = -1;
    }
    if ((G.pRoom)->pVh0 == (ULONG*)0x0)
    {
        RoomVbSize = 0;
        return;
    }
    Reverb_flg = (G.pRoom)->Reverb_lv << 2;
    RoomVbSize = ((VabHdr*)(G.pRoom)->pVh0)->fsize;
    RoomVbSize -= 0xA20 + (((VabHdr*)(G.pRoom)->pVh0)->ps << 9);
    RoomVbSize &= ~0xF;
    pEdt_adr[2] = pEdt_adr[5] = (EDT_TABLE_WORK*)(G.pRoom)->pEdt0;
    pVh_tbl[2] = (G.pRoom)->pVh0;
    do
    {
        Task_sleep(1);
        sts = SsVabTransCompleted(0);
    } while (sts == 0);
    sts = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[2], 2, 0x14440);
    Vab_id[2] = (CHAR)sts;
    if ((SCHAR)Vab_id[2] == -1)
    {
        retry_cnt++;
        Snd_vab_close(2, 0);
        if (retry_cnt == 8) goto room_load_done;
        goto retry;
    }
    retry_cnt = 0;
    sts = SsVabTransBody((UCHAR*)(G.pRoom)->pVb0, (SHORT)(SCHAR)Vab_id[2]);
    if (sts == -1)
    {
        trans_cnt++;
        Snd_vab_close((INT)(SCHAR)Vab_id[2], 0x14440);
        if (trans_cnt != 8) goto retry;
room_load_done:
        Task_sleep(1);
        return;
    }
    Cd_watchdog_cnt = 0;
    while (sts = SsVabTransCompleted(0), sts == 0)
    {
        Snd_cd_watchdog();
        Task_sleep(1);
    }
    Task_sleep(1);
    Snd_cd_on = 0;
    return;
}

VOID Snd_sys_enem_set(VOID)
{
    SHORT sts;    // SPU VAB transfer/open status
    ULONG cd_ret;    // Cd_read result: enemy EDT byte size
    ULONG snd_buf;    // SPU destination address for the enemy VAB (0x14440 + RoomVbSize), then the VBD read result (0xFFFFFFFF = failed)
    UINT enem_type_no;    // enemy SE set index from G.Em_se_set_no (0xFF = none)
    INT retry_cnt;    // VAB open failure count (gives up at 8)

    Snd_cd_on = 1;
    retry_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
    enem_type_no = (UINT)G.Em_se_set_no;
    snd_buf = 0x14440;
    snd_buf += RoomVbSize;
    if ((SCHAR)Vab_id[3] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[3]);
        *((SCHAR*)&Vab_id[3]) = -1;
    }
    if (enem_type_no == 0xFF) return;
    pEdt_adr[3] = (EDT_TABLE_WORK*)0x801F8E10;    // Enemy_edt, fixed RAM
    Cd.Fsize = EnemSE_floc[enem_type_no * 2].size;
    Cd.Fno = ENEMSE_VBS;
    Cd.Fsector = ((UINT)floc[ENEMSE_VBS].sector + (UINT)floc[ENEMSE_VBS].sec_high * 0x10000) +
                 ((UINT)EnemSE_floc[enem_type_no * 2].sector + (UINT)EnemSE_floc[enem_type_no * 2].sec_high * 0x10000);
    Cd.Fsum = EnemSE_floc[enem_type_no * 2].sum;
    cd_ret = Cd_read(ENEMSE_VBS, (ULONG*)0x801F8E10, 3, (UCHAR*)"              ENEM EDT");    // Enemy_edt, fixed RAM
    pVh_tbl[3] = (ULONG*)((UCHAR*)0x801F8E10 + EDT_VAB_OFS((UCHAR*)0x801F8E10, cd_ret));    // Enemy_edt, fixed RAM
    do
    {
        Task_sleep(1);
        sts = SsVabTransCompleted(0);
    } while (sts == 0);
    sts = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[3], 3, snd_buf);
    Vab_id[3] = (CHAR)sts;
    if ((SCHAR)Vab_id[3] == -1)
    {
        retry_cnt++;
        Snd_vab_close(3, 0);
        if (retry_cnt == 8)
        {
            Task_sleep(1);
            return;
        }
        goto retry;
    }
    retry_cnt = 0;
    Cd.Fsize = EnemSE_floc[enem_type_no * 2 | 1].size;
    Cd.Fno = ENEMSE_VBS;
    Cd.Fsector = ((UINT)floc[ENEMSE_VBS].sector + (UINT)floc[ENEMSE_VBS].sec_high * 0x10000) +
                 ((UINT)EnemSE_floc[enem_type_no * 2 | 1].sector + (UINT)EnemSE_floc[enem_type_no * 2 | 1].sec_high * 0x10000);
    Cd.Fsum = EnemSE_floc[enem_type_no * 2 | 1].sum;
    snd_buf = Cd_read_s(ENEMSE_VBS, 1, (ULONG*)0x801BFA14, (INT)(SCHAR)Vab_id[3], (UCHAR*)"              ENEM VBD");    // 0x801BFA14 is the Font_tim_buf scratch buffer
    if (snd_buf != 0xFFFFFFFF)
    {
        Pl_set_packet();
        Task_sleep(1);
        Snd_cd_on = 0;
        return;
    }
    goto retry;
}

VOID Snd_sys_pset(VOID)
{
    SHORT sts;    // SPU VAB fake-load status

    if ((SCHAR)Vab_id[2] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[2]);
        *((SCHAR*)&Vab_id[2]) = -1;
    }
    pEdt_adr[2] = pEdt_adr[5] = (EDT_TABLE_WORK*)(G.pRoom)->pEdt0;
    pVh_tbl[2] = (G.pRoom)->pVh0;
    do
    {
        sts = SsVabFakeHead((UCHAR*)pVh_tbl[2], 2, 0x14440);
        Vab_id[2] = (CHAR)sts;
    } while ((SCHAR)Vab_id[2] == -1);
    do
    {
        sts = SsVabFakeBody((SHORT)(SCHAR)Vab_id[2]);
        Vab_id[2] = (CHAR)sts;
    } while ((SCHAR)Vab_id[2] == -1);
    return;
}

VOID Snd_bgm_data(USHORT* pTbl)
{
    USHORT* pDst;    // write cursor into the save-data F_atari block (walks backwards)
    USHORT* pSrc;    // read cursor into the BGM data table (walks backwards)
    INT cnt0;  // remaining table entries, counted down

    cnt0 = 0x8E;
    pDst = (USHORT*)&G.SaveData.F_atari;
    pSrc = pTbl + 0x8E;
    do
    {
        pDst = pDst + -1;
        pSrc = pSrc + -1;
        cnt0 = cnt0 + -1;
        *pDst = *pSrc;
    } while (cnt0 != 0);
    return;
}

VOID Snd_bgm_set(VOID)
{
    UCHAR bgm_Main;    // Main BGM byte of the new room (low 6 bits track, top 2 bits mode)
    USHORT bgm_Sub;    // Sub BGM word of the new room (low 6 bits track, bits 6 and 7 per-sequence control)
    BOOL changed;    // 1 when the main track changed and was reloaded
    SCHAR res;    // BGM load result (nonzero = load failed)
    USHORT vol16;    // sequence volume scaled by Volume_Bgm

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        pBgm = &Bgm_room_tbl[nroom[G.SaveData.Stage_no]];
        pBgm = pBgm + G.SaveData.Room_no;
        bgm_Main = pBgm->Main;
        bgm_Sub = pBgm->Sub;
        if (Snd_fade_state != 0)
        {
            do
            {
                Task_sleep(1);
            } while (Snd_fade_state != 0);
        }
        if ((bgm_Main & 0x3F) != (Bgm.Main & 0x3F))
        {
            changed = 1;
            res = Snd_bgm_main();
            if (res != 0)
            {
                Seq_ctr[0].Ctrl = 0xFF;
            }
            else
            {
                Seq_ctr[0].Ctrl = bgm_Main >> 6;
            }
        }
        else
        {
            changed = 0;
            if (bgm_Main >> 6 != 0)
            {
                if ((Seq_ctr[0].Flg != 0) && (Seq_ctr[0].Flg != 0xFF))
                {
                    SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0x7F, 0x5A);
                    Seq_ctr[0].Flg = 15;
                }
            }
            else if (Seq_ctr[0].Flg == 2)
            {
                if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
                {
                    SsSeqPlay((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0, 1);
                    vol16 = (USHORT)
                            ((((INT)Seq_ctr[0].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
                    SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, vol16, vol16);
                }
                Seq_ctr[0].Ctrl = 0;
            }
        }
        if (((bgm_Sub & 0x3F) != (Bgm.Sub & 0x3F)) || (changed == 1))
        {
            res = Snd_bgm_sub();
            if (res != 0)
            {
                Seq_ctr[1].Ctrl = 0xFF;
                Seq_ctr[2].Ctrl = 0xFF;
            }
            else
            {
                Seq_ctr[1].Ctrl = bgm_Sub >> 6 & 1;
                Seq_ctr[2].Ctrl = bgm_Sub >> 7;
            }
        }
        else
        {
            if (((bgm_Sub >> 6 & 1) != 0) && (Seq_ctr[1].Flg != 0))
            {
                SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0x7F, 0x5A);
            }
            if (((bgm_Sub >> 7) != 0) && (Seq_ctr[2].Flg != 0))
            {
                SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0x7F, 0x5A);
            }
        }
        Bgm = *pBgm;
    }
    return;
}

VOID Snd_bgm_ck(VOID)
{
    INT wait_cnt;    // frames left in the 90-frame wait

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        pBgm = &Bgm_room_tbl[nroom[G.SaveData.Stage_no]];
        pBgm = pBgm + G.SaveData.Room_no;
        if ((pBgm->Main & 0x3F) != (Bgm.Main & 0x3F))
        {
            Snd_bgm_fade_ON(90, 22);
        }
        else
        {
            if ((pBgm->Sub & 0x3F) != (Bgm.Sub & 0x3F))
            {
                if ((Seq_ctr[1].Flg == 1) && (SsIsEos((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0) != 0))
                {
                    SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0x7F, 0x5A);
                    Seq_ctr[1].Flg = 50;
                }
                if ((Seq_ctr[2].Flg == 1) && (SsIsEos((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0) != 0))
                {
                    SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0x7F, 0x5A);
                    Seq_ctr[2].Flg = 50;
                }
            }
            wait_cnt = 0x5A;
            do
            {
                wait_cnt--;
                Task_sleep(1);
            } while (wait_cnt != 0);
        }
    }
    return;
}

VOID Snd_bgm_play_ck(VOID)
{
    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        if (((Seq_ctr[0].Ctrl != 0xFF) && (Seq_ctr[0].Ctrl == 0)) && (-1 < (SCHAR)Seq_ctr[0].Seq_no))
        {
            SsSeqReplay((SHORT)(SCHAR)Seq_ctr[0].Seq_no);
            Seq_ctr[0].Flg = 1;
        }
        if (((Seq_ctr[1].Ctrl != 0xFF) && (Seq_ctr[1].Ctrl == 0)) && (-1 < (SCHAR)Seq_ctr[1].Seq_no))
        {
            SsSeqReplay((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
            Seq_ctr[1].Flg = 1;
        }
        if (((Seq_ctr[2].Ctrl != 0xFF) && (Seq_ctr[2].Ctrl == 0)) && (-1 < (SCHAR)Seq_ctr[2].Seq_no))
        {
            SsSeqReplay((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
            Seq_ctr[2].Flg = 1;
        }
    }
    return;
}

LONG Snd_bgm_main(VOID)
{
    register UCHAR* pDatam;    // unaligned work-buffer cursor into the loaded BGM file
    register UCHAR* pDatam2;    // 16-byte aligned start of the loaded BGM file
    register UCHAR* pVhm;    // VAB header inside the copied header buffer
    register UCHAR* pVbm;    // VAB body inside the loaded BGM file
    register ULONG* pSeqm;    // sequence data inside the copied header buffer
    register ULONG Size;    // byte size returned by Cd_read (0xFFFFFFFF = failed)
    register ULONG Retry;    // VAB header open failure count (gives up at 8)
    register ULONG Retry2;    // VAB body transfer failure count (gives up at 8)
    USHORT vol16;    // sequence volume scaled by Volume_Bgm

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        Snd_cd_on = 1;
        Retry = 0;
        Retry2 = 0;
main_bgm_retry:
        Task_sleep(1);
        SpuSetTransferMode(0);
        MainVbSize = 0;
        if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
        {
            if (Seq_ctr[0].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[0].Seq_no);
                }
                Seq_ctr[0].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[0].Seq_no);
            Seq_ctr[0].Seq_no = -1;
        }
        if ((SCHAR)Vab_id[5] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[5]);
            *((SCHAR*)&Vab_id[5]) = -1;
        }
        if (pBgm->Main == 0xFF) return -1;
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            if (Seq_ctr[1].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
                }
                Seq_ctr[1].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
            Seq_ctr[1].Seq_no = -1;
        }
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            if (Seq_ctr[2].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
                }
                Seq_ctr[2].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
            Seq_ctr[2].Seq_no = -1;
        }
        if ((SCHAR)Vab_id[6] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[6]);
            *((SCHAR*)&Vab_id[6]) = -1;
        }
        pDatam = G.pFree_work;
        pDatam += 0x10;
        pDatam2 = (UCHAR*)((UINT)pDatam & 0xFFFFFFF0);
        Size = Cd_read((UINT)((USHORT*)Main_bgm)[pBgm->Main & 0x3F], (ULONG*)pDatam2, 1, (UCHAR*)"              MAIN BGM");
        if (Size == 0xFFFFFFFF) return -1;
        pDatam = pDatam2 + Size;
        pDatam -= 4;
        pSeqm = (ULONG*)Bgm_main_vh_buf;
        pSeqm = (ULONG*)(*(ULONG*)pDatam + (ULONG)pSeqm);
        pDatam -= 4;
        pVhm = Bgm_main_vh_buf;
        pVhm = (UCHAR*)(*(ULONG*)pDatam + (ULONG)pVhm);
        pVh_tbl[5] = (ULONG*)pVhm;
        pDatam -= 4;
        pVbm = pDatam2;
        pVbm += *(ULONG*)pDatam;
        Memcpy(Bgm_main_vh_buf, pDatam2, *(ULONG*)pDatam);
        MainVbSize = ((VabHdr*)pVh_tbl[5])->fsize;
        MainVbSize -= 0xA20 + ((UINT)((VabHdr*)pVh_tbl[5])->ps << 9);
        if (MainVbSize > 0x38800)
        {
            MainVbSize = 0x96;
            do
            {
                Task_sleep(1);
                MainVbSize--;
            } while (MainVbSize != 0);
            return -1;
        }
        do
        {
            Task_sleep(1);
        } while (SsVabTransCompleted(0) == 0);
        Vab_id[5] = (CHAR)SsVabOpenHeadSticky(pVhm, 5, 0x42FC0);
        if ((SCHAR)Vab_id[5] == -1)
        {
            Retry++;
            Snd_vab_close(5, 0);
            if (Retry == 8) goto main_bgm_giveup;
            goto main_bgm_retry;
        }
        Retry = 0;
        if (SsVabTransBody(pVbm, (SHORT)(SCHAR)Vab_id[5]) == -1)
        {
            Retry2++;
            Snd_vab_close((INT)(SCHAR)Vab_id[5], 0x42FC0);
            if (Retry2 != 8) goto main_bgm_retry;
main_bgm_giveup:
            Task_sleep(1);
            return;    // returns whatever the last call left in v0 on this path; callers only test for 0
        }
        Cd_watchdog_cnt = 0;
        while (SsVabTransCompleted(0) == 0)
        {
            Snd_cd_watchdog();
            Task_sleep(1);
        }
        Seq_ctr[0].Seq_no = (CHAR)SsSeqOpen(pSeqm, (SHORT)(SCHAR)Vab_id[5]);
        if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0, 1);
            vol16 = (USHORT)
                    ((((INT)Seq_ctr[0].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, vol16, vol16);
        }
        Seq_ctr[0].Flg = 0;
        Task_sleep(1);
        Snd_cd_on = 0;
        return 0;
    }
}

LONG Snd_bgm_sub(VOID)
{
    register UCHAR* pData;    // unaligned work-buffer cursor into the loaded BGM file
    register UCHAR* pData2;    // 16-byte aligned start of the loaded BGM file
    register UCHAR* pVh;    // VAB header inside the copied header buffer
    register UCHAR* pVb;    // VAB body inside the loaded BGM file
    register ULONG* pSeq0;    // first sequence (Seq_ctr[1]) data inside the copied header buffer
    register ULONG* pSeq1;    // second sequence (Seq_ctr[2]) data inside the copied header buffer
    register ULONG Size;    // byte size returned by Cd_read (0xFFFFFFFF = failed)
    register ULONG Retry;    // VAB header open failure count (gives up at 8)
    register ULONG Retry2;    // VAB body transfer failure count (gives up at 8)
    register ULONG snd_buf;    // SPU destination address of the sub VAB; first used as the VAB size for the overflow test
    USHORT vol16;    // sequence volume scaled by Volume_Bgm

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        Snd_cd_on = 1;
        Retry = 0;
        Retry2 = 0;
sub_bgm_retry:
        Task_sleep(1);
        SpuSetTransferMode(0);
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            if (Seq_ctr[1].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
                }
                Seq_ctr[1].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
            Seq_ctr[1].Seq_no = -1;
        }
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            if (Seq_ctr[2].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
                }
                Seq_ctr[2].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
            Seq_ctr[2].Seq_no = -1;
        }
        if ((SCHAR)Vab_id[6] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[6]);
            *((SCHAR*)&Vab_id[6]) = -1;
        }
        if (pBgm->Sub == 0xFF) return -1;
        pData = G.pFree_work;
        pData += 0x10;
        pData2 = (UCHAR*)((UINT)pData & 0xFFFFFFF0);
        Size = Cd_read((UINT)((USHORT*)Sub_bgm)[pBgm->Sub & 0x3F], (ULONG*)pData2, 1, (UCHAR*)"              SUB BGM");
        if (Size == 0xFFFFFFFF) return -1;
        pData = pData2 + Size;
        pSeq0 = (ULONG*)Bgm_sub_vh_buf;
        pData -= 8;
        pSeq1 = (ULONG*)Bgm_sub_vh_buf;
        pSeq1 = (ULONG*)(*(ULONG*)pData + (ULONG)pSeq1);
        pData -= 4;
        pVh = (UCHAR*)(*(ULONG*)pData + (ULONG)pSeq0);
        pVh_tbl[6] = (ULONG*)pVh;
        pData -= 4;
        pVb = pData2;
        pVb += *(ULONG*)pData;
        Memcpy(Bgm_sub_vh_buf, pData2, *(ULONG*)pData);
        snd_buf = ((VabHdr*)pVh_tbl[6])->fsize;
        snd_buf -= 0xA20 + ((UINT)((VabHdr*)pVh_tbl[6])->ps << 9);
        snd_buf += MainVbSize;
        if (snd_buf > 0x38800)
        {
            snd_buf = 0x96;
            do
            {
                snd_buf--;
            } while (snd_buf != 0);
            return -1;
        }
        snd_buf = 0x42FC0;
        snd_buf = MainVbSize + snd_buf;
        do
        {
            Task_sleep(1);
        } while (SsVabTransCompleted(0) == 0);
        Vab_id[6] = (CHAR)SsVabOpenHeadSticky(pVh, 6, snd_buf);
        if ((SCHAR)Vab_id[6] == -1)
        {
            Retry++;
            Snd_vab_close(6, 0);
            if (Retry == 8) goto sub_bgm_giveup;
            goto sub_bgm_retry;
        }
        Retry = 0;
        if (SsVabTransBody(pVb, (SHORT)(SCHAR)Vab_id[6]) == -1)
        {
            Retry2++;
            Snd_vab_close((INT)(SCHAR)Vab_id[6], snd_buf);
            if (Retry2 != 8) goto sub_bgm_retry;
sub_bgm_giveup:
            Task_sleep(1);
            return;    // returns whatever the last call left in v0 on this path; callers only test for 0
        }
        Cd_watchdog_cnt = 0;
        while (SsVabTransCompleted(0) == 0)
        {
            Snd_cd_watchdog();
            Task_sleep(1);
        }
        Seq_ctr[1].Seq_no = (CHAR)SsSeqOpen(pSeq0, (SHORT)(SCHAR)Vab_id[6]);
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0, 1);
            vol16 = (USHORT)
                    ((((INT)Seq_ctr[1].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, vol16, vol16);
        }
        Seq_ctr[2].Seq_no = (CHAR)SsSeqOpen(pSeq1, (SHORT)(SCHAR)Vab_id[6]);
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0, 1);
            vol16 = (USHORT)
                    ((((INT)Seq_ctr[2].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, vol16, vol16);
        }
        Seq_ctr[1].Flg = 0;
        Seq_ctr[2].Flg = 0;
        Snd_cd_on = 0;
        return 0;
    }
}

VOID Snd_bgm_fade_ON(UCHAR time, UCHAR mode)
{
    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        Snd_fade_state = 1;
        Fade_mode = mode;
        Fade_time = time;
        if (Seq_ctr[0].Flg == 1)
        {
            SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0x7F, (UINT)time);
        }
        if (Seq_ctr[1].Flg == 1)
        {
            SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0x7F, (UINT)Fade_time);
        }
        if (Seq_ctr[2].Flg == 1)
        {
            SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0x7F, (UINT)Fade_time);
        }
    }
    return;
}

static VOID Snd_bgm_fade(VOID)
{
    INT cnt;  // Seq_ctr slot index, counted down

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        switch (Snd_fade_state)
        {
        case 0:
            if (Seq_ctr[0].Flg >= 6)
            {
                if (--Seq_ctr[0].Flg == 5)
                {
                    Seq_ctr[0].Flg = 0;
                    if (SsIsEos(Seq_ctr[0].Seq_no, 0))
                    {
                        SsSeqStop(Seq_ctr[0].Seq_no);
                    }
                }
            }
            if (Seq_ctr[1].Flg >= 6)
            {
                if (--Seq_ctr[1].Flg == 5)
                {
                    Seq_ctr[1].Flg = 0;
                    if (SsIsEos(Seq_ctr[1].Seq_no, 0))
                    {
                        SsSeqStop(Seq_ctr[1].Seq_no);
                    }
                }
            }
            if (Seq_ctr[2].Flg >= 6)
            {
                if (--Seq_ctr[2].Flg == 5)
                {
                    Seq_ctr[2].Flg = 0;
                    if (SsIsEos(Seq_ctr[2].Seq_no, 0))
                    {
                        SsSeqStop(Seq_ctr[2].Seq_no);
                    }
                }
            }
            break;
        case 1:
            Fade_time--;
            if (Fade_mode == 0x18)
            {
                Main_vol.left = Main_vol.left * 98 / 100;
                Main_vol.right = Main_vol.right * 98 / 100;
                SsSetMVol(Main_vol.left, Main_vol.right);
            }
            if (Fade_time == 1)
            {
                cnt = 3;
                do
                {
                    cnt--;
                    if (Seq_ctr[cnt].Flg != 0)
                    {
                        Seq_ctr[cnt].Flg = 0;
                        if (SsIsEos(Seq_ctr[cnt].Seq_no, 0))
                        {
                            SsSeqStop(Seq_ctr[cnt].Seq_no);
                        }
                    }
                } while (cnt != 0);
                if (Fade_mode == 0x18)
                {
                    *(LONG*)&Main_vol = 0x7F007F;
                    SsSetMVol(Main_vol.left, Main_vol.right);
                }
                Snd_fade_state = 2;
            }
            break;
        case 2:
            SsUtAllKeyOff(0);
            while (SpuClearReverbWorkArea(3) == -1)
            {
            }
            Fade_time = 0;
            Snd_fade_state = 0;
            break;
        }
    }
}

// VAB header view used by Snd_bgm_ctr (ProgAtr[] is 0x10 bytes each, program numbers are 1-based).
typedef struct
{
    UCHAR Unk_00;       // +0x00 unused
    UCHAR Mvol;         // +0x01 program volume
    UCHAR Unk_02[2];    // +0x02 unused
    UCHAR Pan;          // +0x04 program pan
    UCHAR Unk_05[11];   // +0x05 unused
} SND_PROG_ATR;

typedef struct
{
    UCHAR Unk_00[0x18];       // +0x00 unused
    UCHAR Mvol;               // +0x18 main volume
    UCHAR Pan;                // +0x19 main pan
    UCHAR Unk_1a[6];          // +0x1A unused
    SND_PROG_ATR Prog[16];    // +0x20 per-program attribute table
} SND_VAB_HDR;

VOID Snd_bgm_ctr(ULONG code)
{
    USHORT vol16;    // sequence volume scaled by Volume_Bgm
    UCHAR ch;    // BGM channel (0 = main, else sub), code bits 28-31
    UCHAR cmd;    // command number, code bits 24-27
    UCHAR idx;    // program index (0 = master), code bits 16-23
    UCHAR vol;    // volume byte, code bits 8-15 (stored +1; 0 = no change)
    UCHAR pan;    // pan byte, code bits 0-7 (stored +1; 0 = no change)
    ULONG* pVh;    // VAB header of the channel's bank (pVh_tbl[5] main, pVh_tbl[6] sub)
    SND_PROG_ATR* pVh_prog;    // program attribute table of that VAB header

    if ((G.System_flg & SYS_DEMO_MODE) != 0)
    {
        return;
    }
    ch = code >> 0x1C;
    cmd = code >> 0x18 & 0xF;
    idx = code >> 0x10;
    vol = code >> 8;
    pan = code;
    if (Seq_ctr[ch].Ctrl == 0xFF)
    {
        return;
    }
    if (Seq_ctr[ch].Seq_no == -1)
    {
        return;
    }
    if (ch != 0)
    {
        pVh = pVh_tbl[6];
    }
    else
    {
        pVh = pVh_tbl[5];
    }
    switch (cmd)
    {
    // the jump table has an entry for index 0; it leads to the same exit as the end of the switch
    case 0:
        break;
    case 1:
        vol16 = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
        SsSeqSetVol(Seq_ctr[ch].Seq_no, vol16, vol16);
        SsSeqPlay(Seq_ctr[ch].Seq_no, 1, 1);
        Seq_ctr[ch].Flg = 1;
        break;
    case 2:
        if (Seq_ctr[ch].Flg == 0)
        {
            break;
        }
        if (SsIsEos(Seq_ctr[ch].Seq_no, 0) != 0)
        {
            SsSeqSetVol(Seq_ctr[ch].Seq_no, 0, 0);
            SsSeqStop(Seq_ctr[ch].Seq_no);
        }
        Seq_ctr[ch].Flg = 2;
        break;
    case 3:
        vol16 = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
        SsSeqSetVol(Seq_ctr[ch].Seq_no, vol16, vol16);
        SsSeqReplay(Seq_ctr[ch].Seq_no);
        Seq_ctr[ch].Flg = 1;
        break;
    case 4:
        SsSeqSetVol(Seq_ctr[ch].Seq_no, 0, 0);
        SsSeqPause(Seq_ctr[ch].Seq_no);
        Seq_ctr[ch].Flg = 4;
        break;
    case 5:
        SsSeqSetDecrescendo(Seq_ctr[ch].Seq_no, 0x7F, 0x5A);
        Seq_ctr[ch].Flg = 50;
    }
    if (vol != 0)
    {
        vol--;
        pVh_prog = ((SND_VAB_HDR*)pVh)->Prog;
        if (idx != 0)
        {
            pVh_prog[idx - 1].Mvol = vol;
        }
        else
        {
            ((SND_VAB_HDR*)pVh)->Mvol = vol;
        }
    }
    if (pan != 0)
    {
        pVh_prog = ((SND_VAB_HDR*)pVh)->Prog;
        if (idx != 0)
        {
            pVh_prog[idx - 1].Pan = pan - 1;
        }
        else
        {
            ((SND_VAB_HDR*)pVh)->Pan = pan - 1;
        }
    }
    return;
}

VOID Snd_bgm_tbl_set(ULONG code)
{
    BGMCTR* pTbl;    // row of Bgm_room_tbl being patched

    pTbl = &Bgm_room_tbl[PANVT[(code >> 0x18) + 0x7F]];
    // BGMCTR is 2 bytes: entry n starts at byte offset n << 1, with n = (code >> 16) & 0xFF.
    *(SHORT*)((UCHAR*)pTbl + ((code >> 0x10 & 0xFF) << 1)) = (SHORT)code;
    return;
}

/* Sound-effect request record: 0x20 bytes, one per SE channel. sel_no holds 24 of them;
   channel ch_idx is at sel_no + ch_idx * 0x20. */
typedef struct
{
    CHAR active;        // +0x00 channel active flag
    CHAR se_no;         // +0x01 SE number
    UCHAR Unk_02[2];    // +0x02 not read by Snd_se_call
    SHORT vab_type;     // +0x04 vab type (read as INT, SHORT and USHORT views)
    SHORT Pno;          // +0x06 program number, SsUtKeyOn arg 2
    SHORT Tno;          // +0x08 tone number, SsUtKeyOn arg 3
    SHORT note;         // +0x0A note, SsUtKeyOn arg 4
    SHORT Fine;       // +0x0C SsUtKeyOn arg 5 (fine tune)
    USHORT pan_left;    // +0x0E pan volume left
    USHORT pan_right;   // +0x10 pan volume right
    SHORT flg_3D;       // +0x12 0 = use pan, else Snd_se_3D flag
    LONG Pos_x;         // +0x14 position x for Snd_se_3D
    LONG Pos_y;         // +0x18 position y
    LONG Pos_z;         // +0x1C position z
} SND_SEL_REC;

VOID Snd_se_stad(ULONG bits, VECTOR* pVec)
{
    register ULONG bank;    // VAB bank index, bits 24-31 of bits
    register ULONG SENo_b;    // SE number inside the bank, bits 16-23 of bits
    register ULONG flg3d;    // 3D mode flag, bits 0-7 of bits
    register UCHAR Pno;    // program number from the EDT entry
    register ULONG Tno;    // tone number from the EDT entry
    register ULONG extra_cnt;    // number of extra consecutive tones to start
    register ULONG vch;    // voice channel, advanced for each extra tone
    register ULONG pri_lo;    // priority nibble from the EDT entry (bit 3 = wins ties)
    register LONG vab_type;    // VAB id of the bank (the EDT id_check overrides it when bit 7 is set)
    register ULONG vab_flg;    // VagAtr mode flags, with reverb applied, copied to the extra tones
    register VagAtr* pVag;    // tone attribute of the SE inside the VAB header
    register UCHAR* pVh;    // VAB header base of the bank
    register EDT_TABLE_WORK* pEdt_ent;    // EDT entry of the requested SE
    register ULONG ofs_a;    // scratch: the active flag, then the tone attribute offset
    register SND_SEL_REC* pRec;    // request record being filled

    bank = bits >> 24;
    if (((SCHAR*)Vab_id)[bank] == -1) return;
    vab_type = ((SCHAR*)Vab_id)[bank];
    SENo_b = (bits >> 16) & 0xFF;
    flg3d = bits & 0xFF;
    pEdt_ent = pEdt_adr[bank];
    pEdt_ent += SENo_b;
    if (*(LONG*)pEdt_ent == -1) return;
    if (pEdt_ent->id_check & 0x80)
    {
        vab_type = pEdt_ent->id_check & 0x7F;
    }
    pVh = (UCHAR*)pVh_tbl[bank];
    vch = pEdt_ent->monopoly & 0x1F;
    Tno = pEdt_ent->tone_pri >> 4;
    extra_cnt = pEdt_ent->monopoly >> 5;
    Pno = pEdt_ent->pan_prog & 0x7F;
    pVag = (VagAtr*)(pVh + ((Pno << 9) + ({ (Tno << 5) + 0x820; })));
    pri_lo = pEdt_ent->tone_pri & 0xF;
    if (vab_type == 4 && SENo_b >= 4)
    {
        pVag->mode &= ~4;
    }
    else if (vab_type == 2)
    {
        if ((pVag->mode & 4) && Reverb_flg)
        {
            pVag->mode |= Reverb_flg;
        }
        else
        {
            pVag->mode &= ~4;
        }
    }
    else
    {
        if (Reverb_flg && vab_type)
        {
            pVag->mode |= Reverb_flg;
        }
        else
        {
            pVag->mode &= ~4;
        }
    }
    vab_flg = pVag->mode;
    if (Snd_se_pri_ck((UCHAR)vch, pri_lo)) return;

    ofs_a = 1;
    Se_pri[vch].Pri = pri_lo & 7;
    Se_pri[vch].Vch = vch;
    pRec = (SND_SEL_REC*)sel_no + vch;
    do
    {
        pRec->se_no = SENo_b;
    } while (0);
    pRec->active = ofs_a;
    pRec->vab_type = vab_type;
    do
    {
        pRec->Pno = Pno;
        pRec->Tno = Tno;
    } while (0);
    pRec->note = pVag->min;
    pRec->Fine = pVag->shift;
    pRec->pan_left = pVag->vol;
    pRec->pan_right = pVag->vol;
    pRec->Pos_x = pVec->vx;
    pRec->Pos_y = pVec->vy;
    pRec->Pos_z = pVec->vz;
    pRec->flg_3D = flg3d;
    while (extra_cnt)
    {
        extra_cnt--;
        vch++;
        Tno++;
        pVh = (UCHAR*)pVh_tbl[bank];
        ofs_a = (Tno << 5) + 0x820;
        pVag = (VagAtr*)(pVh + ((Pno << 9) + ofs_a));
        pVag->mode = vab_flg;
        Se_pri[vch].Pri = pri_lo & 7;
        Se_pri[vch].Vch = vch;
        pRec = (SND_SEL_REC*)sel_no + vch;
        pRec->se_no = SENo_b;
        pRec->active = 1;
        pRec->vab_type = vab_type;
        pRec->Pno = Pno;
        pRec->Tno = Tno;
        pRec->note = pVag->min;
        pRec->Fine = pVag->shift;
        pRec->pan_left = pVag->vol;
        pRec->pan_right = pVag->vol;
        pRec->Pos_x = pVec->vx;
        pRec->Pos_y = pVec->vy;
        pRec->Pos_z = pVec->vz;
        pRec->flg_3D = flg3d;
    }
}

VOID Snd_se_enem(UCHAR SENo, ENEMY_WORK* pEm)
{
    register ULONG Pno;    // program number from the EDT entry
    register ULONG Tno;    // tone number from the EDT entry
    register ULONG extra_cnt;    // number of extra consecutive tones to start
    register ULONG vch;    // voice channel, advanced for each extra tone
    register ULONG pri_lo;    // priority nibble from the EDT entry (bit 3 = wins ties)
    register LONG vab_type;    // VAB id of the enemy bank (Vab_id[3]; the EDT id_check overrides it when bit 7 is set)
    register VagAtr* pVag;    // tone attribute of the SE inside the VAB header
    register EDT_TABLE_WORK* pEdt_ent;    // EDT entry of the requested SE
    register ULONG ofs_a;    // tone attribute offset inside the VAB header
    register SND_SEL_REC* pRec;    // VAB header base of the enemy bank, then the request record being filled

    if (pEm->Be_flg & 0x2000)
    {
        SENo += 0x10;
    }
    pEdt_ent = pEdt_adr[3];
    vab_type = ((SCHAR*)Vab_id)[3];
    pEdt_ent += SENo;
    if (*(LONG*)pEdt_ent == -1 || vab_type == -1) return;
    if (pEdt_ent->id_check & 0x80)
    {
        vab_type = pEdt_ent->id_check & 0x7F;
    }
    pri_lo = pEdt_ent->tone_pri & 0xF;
    vch = pEdt_ent->monopoly & 0x1F;
    if (Snd_se_pri_ck((UCHAR)vch, pri_lo)) return;
    pRec = (SND_SEL_REC*)pVh_tbl[3];
    Pno = pEdt_ent->pan_prog & 0x7F;
    Tno = pEdt_ent->tone_pri >> 4;
    extra_cnt = pEdt_ent->monopoly >> 5;
    ofs_a = (Tno << 5) + 0x820;
    pVag = (VagAtr*)((UCHAR*)pRec + ((Pno << 9) + ofs_a));
    if (Reverb_flg)
    {
        pVag->mode |= Reverb_flg;
    }
    else
    {
        pVag->mode &= ~4;
    }
    Se_pri[vch].Pri = pri_lo & 7;
    Se_pri[vch].Vch = vch;
    pRec = (SND_SEL_REC*)sel_no + vch;
    pRec->se_no = SENo;
    pRec->active = 1;
    pRec->vab_type = vab_type;
    pRec->Pno = Pno;
    pRec->Tno = Tno;
    pRec->note = pVag->min;
    pRec->Fine = pVag->shift;
    pRec->pan_left = pVag->vol;
    pRec->pan_right = pVag->vol;
    pRec->Pos_x = pEm->Pos_x;
    pRec->Pos_y = pEm->Pos_y;
    pRec->Pos_z = pEm->Pos_z;
    pRec->flg_3D = 1;
    while (extra_cnt)
    {
        extra_cnt--;
        vch++;
        Tno++;
        pRec = (SND_SEL_REC*)pVh_tbl[3];
        ofs_a = (Tno << 5) + 0x820;
        pVag = (VagAtr*)((UCHAR*)pRec + ((Pno << 9) + ofs_a));
        if (Reverb_flg)
        {
            pVag->mode |= Reverb_flg;
        }
        else
        {
            pVag->mode &= ~4;
        }
        Se_pri[vch].Pri = pri_lo & 7;
        Se_pri[vch].Vch = vch;
        pRec = (SND_SEL_REC*)sel_no + vch;
        pRec->se_no = SENo;
        pRec->active = 1;
        pRec->vab_type = vab_type;
        pRec->Pno = Pno;
        pRec->Tno = Tno;
        pRec->note = pVag->min;
        pRec->Fine = pVag->shift;
        pRec->pan_left = pVag->vol;
        pRec->pan_right = pVag->vol;
        pRec->Pos_x = pEm->Pos_x;
        pRec->Pos_y = pEm->Pos_y;
        pRec->Pos_z = pEm->Pos_z;
        pRec->flg_3D = 1;
    }
}


// Floor_check is called undeclared (implicit int), so its UCHAR result is used without a byte mask.
#define FLOOR_CHECK_INT(x, z, n)    (((INT (*)(LONG, LONG, ULONG))Floor_check)((x), (z), (n)))

VOID Snd_se_walk(no, lr, pEm)
USHORT no;
USHORT lr;
ENEMY_WORK* pEm;
{
    register USHORT kutu;    // floor material index (11 for Id 0x0D, 0x1A in water)
    register ULONG Pno;    // program number from the EDT entry
    register ULONG Tno;    // tone number from the EDT entry
    register ULONG Sch;    // SE channel (voice) used for this step
    register ULONG Pri;    // priority nibble from the EDT entry
    register LONG Vid;    // VAB id of the footstep bank
    SVECTOR stsvec;    // offset of the splash effect from the foot part
    register UCHAR* pVh;    // VAB header base of the footstep bank
    register VagAtr* pVag;    // tone attribute of the SE inside the VAB header
    register EDT_TABLE_WORK* pSseff;    // EDT entry table of the footstep bank, then the selected entry
    register SND_SEL_REC* pReq;    // request record being filled
    register PARTS_W* pParts;    // foot part of the enemy used as the splash origin
    USHORT floor_mask;    // kutu & 0x7F: row of the footstep sounds

    if (pEm->Id == 0x0D)
    {
        Sch = (lr != 4);
        pSseff = pEdt_adr[4];
        Vid = ((SCHAR*)Vab_id)[4];
        kutu = 11;
        pVh = (UCHAR*)pVh_tbl[4];
    }
    else
    {
        kutu = FLOOR_CHECK_INT(pEm->Pos_x, pEm->Pos_z, pEm->nFloor);
        pSseff = pEdt_adr[2];
        Vid = ((SCHAR*)Vab_id)[2];
        pVh = (UCHAR*)pVh_tbl[2];
        if (pEm->Id >= 0x10)
        {
            Sch = (lr == 4) ? 2 : 3;
        }
        else
        {
            Sch = (lr != 4);
        }
    }
    if (pEm->Water)
    {
        kutu = 0x1A;
        pParts = pEm->pSin_parts_ptr;
        pSseff = pEdt_adr[2];
        Vid = ((SCHAR*)Vab_id)[2];
        pParts++;
        pVh = (UCHAR*)pVh_tbl[2];
        stsvec.vy = pEm->Water - pParts->Workm.t[1];
        if (lr == 4)
        {
            stsvec.vz = -0xA0;
        }
        else
        {
            stsvec.vz = 0xA0;
        }
        if (pEm->Id == 0x0F)
        {
            if (stsvec.vy < 500)
            {
                pVag = (VagAtr*)1;    // keeps step number 1 in the register pVag gets later
                if (no == 0)
                {
                    Pad_vib_fade_set(1, 0x82, 0x64, 0);
                    Pad_vib_fade_set(9, 0x55, 0x0A, 1);
                }
                if (no == (ULONG)pVag)
                {
                    Pad_vib_fade_set(3, 0x32, 0x64, 0);
                    Pad_vib_fade_set(5, 0x55, 0, 3);
                }
            }
            stsvec.vy += 100;
            if (no == 0)
            {
                stsvec.vx = 100;
                Esp_call(0x1A000E00, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(0x1A000C00, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(0x1A000C00, G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
            }
            if (no == 1)
            {
                stsvec.vx = 300;
                Esp_call(0x1A001200, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(0x1A000E00, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(0x1A000E00, G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
            }
        }
        else
        {
            if (stsvec.vy < 1200 && pEm->Id < 0x10)
            {
                if (no == 0)
                {
                    Pad_vib_fade_set(1, 0x82, 0x64, 0);
                    Pad_vib_fade_set(9, 0x55, 0x0A, 1);
                }
                if (no == 1)
                {
                    Pad_vib_fade_set(3, 0x32, 0x64, 0);
                    Pad_vib_fade_set(5, 0x55, 0x0A, 3);
                }
            }
            if (no == 0)
            {
                stsvec.vx = 200;
                Esp_call(0x1A000E00, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(0x1A000C00, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(0x1A000C00, G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
            }
            if (no == 1)
            {
                stsvec.vx = 600;
                Esp_call(0x1A001600, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(0x1A001100, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(0x1A001100, G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
            }
        }
    }
    floor_mask = kutu & 0x7F;
    if (pEm->pOn_om)
    {
        no = 6;
    }
    else
    {
        no += floor_mask;
    }
    pSseff += no;
    if (*(LONG*)pSseff == -1 || Vid == -1) return;
    Pri = pSseff->tone_pri & 0xF;
    Pri--;
    if (Snd_se_pri_ck(Sch, Pri & 0xFF))
    {
        Sch = 0x17;
    }
    Pno = pSseff->pan_prog & 0x7F;
    Tno = pSseff->tone_pri >> 4;
    // GNU statement expression keeps Pno << 9 ahead of Tno << 5
    pVag = (VagAtr*)(pVh + ((Pno << 9) + ({ (Tno << 5) + 0x820; })));
    if (Reverb_flg)
    {
        pVag->mode |= Reverb_flg;
    }
    else
    {
        pVag->mode &= ~4;
    }
    Se_pri[Sch].Pri = Pri & 7;
    Se_pri[Sch].Vch = Sch;
    pReq = (SND_SEL_REC*)sel_no + Sch;
    pReq->se_no = no;
    pReq->active = 1;
    pReq->vab_type = Vid;
    pReq->Pno = Pno;
    pReq->Tno = Tno;
    pReq->note = pVag->min + Rnd_s32() % 2;
    pReq->Fine = pVag->shift;
    pReq->pan_left = pVag->vol;
    pReq->pan_right = pVag->vol;
    pReq->Pos_x = pEm->Pos_x;
    pReq->Pos_y = pEm->Pos_y;
    pReq->Pos_z = pEm->Pos_z;
    pReq->flg_3D = 1;
}

VOID Snd_se_call(VOID)
{
    register ULONG cnt;  // voice index, counted down
    register SND_SEL_REC* pR;    // request record being processed
    register LONG Status;    // SPU key status of voice cnt
    SpuVoiceAttr Attr;    // unused, reserves 0x40 bytes of frame
    SHORT Vol_l;    // left volume read back from the voice
    SHORT Vol_r;    // right volume read back from the voice

    cnt = 24;
    pR = (SND_SEL_REC*)sel_no + cnt;
    do
    {
        pR--;
        cnt--;
        if (pR->active)
        {
            if (pR->flg_3D)
            {
                Snd_se_3D((VECTOR*)&pR->Pos_x, pR->flg_3D);
                if (*(LONG*)&pR->vab_type == 1)
                {
                    Pan_vol.left += 10;
                    if (Pan_vol.left > 0x7F)
                    {
                        Pan_vol.left = 0x7F;
                    }
                    Pan_vol.right += 10;
                    if (Pan_vol.right > 0x7F)
                    {
                        Pan_vol.right = 0x7F;
                    }
                }
            }
            else
            {
                Pan_vol.left = pR->pan_left;
                Pan_vol.right = pR->pan_right;
            }
            if (Volume_Se)
            {
                Pan_vol.left = Pan_vol.left * Volume_Se / 100;
                Pan_vol.right = Pan_vol.right * Volume_Se / 100;
                if (Se_pri[cnt].Vch < 0x10)
                {
                    SsUtKeyOn(pR->vab_type, pR->Pno, pR->Tno, pR->note, pR->Fine, Pan_vol.left, Pan_vol.right);
                    pR->active = 0;
                }
                else if (pR->vab_type == 2 && pR->se_no == 0)
                {
                    SsUtGetDetVVol(Se_pri[cnt].Vch, &Vol_l, &Vol_r);
                    Vol_l = Vol_l * 90 / 100;
                    Vol_r = Vol_r * 90 / 100;
                    SsUtSetDetVVol(Se_pri[cnt].Vch, Vol_l, Vol_r);
                    if (++pR->active == 16)
                    {
                        pR->active = 0;
                    }
                    Se_pri[cnt].Pri = 0;
                }
                else
                {
                    SsUtKeyOnV(Se_pri[cnt].Vch, pR->vab_type, pR->Pno, pR->Tno, pR->note, pR->Fine, Pan_vol.left, Pan_vol.right);
                    pR->active = 0;
                }
            }
            else
            {
                pR->active = 0;
            }
        }
        if (cnt < 0x16)
        {
            Se_pri[cnt].Pri = 0;
        }
        else
        {
            Status = SpuGetKeyStatus(1 << cnt);
            if (Status == 3 || Status == 0)
            {
                Se_pri[cnt].Pri = 0;
            }
        }
    } while (cnt);
    Snd_bgm_fade();
}

UCHAR Snd_se_pri_ck(UCHAR Sv_ch, UCHAR Sv_pri)
{
    BOOL preempt;    // 1 when the new SE may take over the channel

    if ((Sv_pri & 7) < Se_pri[Sv_ch].Pri)
    {
        preempt = 1;
    }
    else
    {
        preempt = 0;
        if (Se_pri[Sv_ch].Pri == (Sv_pri & 7))
        {
            if (Sv_pri & 8)
            {
                preempt = 1;
            }
        }
    }
    return preempt;
}

VOID Snd_se_3D(VECTOR* pVec, INT flg_3D)
{
    register LONG ck_flg0;    // 1 when the right channel is attenuated (Sedir bit 0x800)
    register LONG ck_flg1;    // 1 when the left channel is attenuated
    register LONG vol0;    // angle camera to SE source relative to camera origin, later full volume (0x7F)
    register LONG vol1;    // angle camera to look-at relative to camera origin, later the attenuated volume (LRVT)
    register RCUT* pView;    // camera of the current cut
    VECTOR Pos;    // absolute camera-to-source distance, later the line-of-sight end point

    pView = &(G.pRoom)->pRcut[G.SaveData.Cut_no];
    Pos.vx = abs(pView->View_p[0] - pVec->vx);
    Pos.vy = abs(pView->View_p[1] - pVec->vy);
    Pos.vz = abs(pView->View_p[2] - pVec->vz);

    Sesz = SquareRoot0(Pos.vy * Pos.vy + SquareRoot0(Pos.vx * Pos.vx + Pos.vz * Pos.vz) * SquareRoot0(Pos.vx * Pos.vx + Pos.vz * Pos.vz)) / 250;
    if (Sesz > 0x7F)
    {
        Sesz = 0x7F;
    }

    vol0 = Snd_se_dir_ck(pView->View_p[0], pView->View_p[2], pVec->vx, pVec->vz);
    vol1 = Snd_se_dir_ck(pView->View_p[0], pView->View_p[2], pView->View_r[0], pView->View_r[2]);
    vol0 -= Snd_se_dir_ck(0, 0, pView->View_p[0], pView->View_p[2]);
    vol1 -= Snd_se_dir_ck(0, 0, pView->View_p[0], pView->View_p[2]);
    if (vol0 < vol1)
    {
        Sedir = vol0 - (vol1 - 0x1000);
    }
    else
    {
        Sedir = vol0 - vol1;
    }

    if (Sedir == 0 || Sedir == 0x1000 || Sedir == 0x800)
    {
        Pan_vol.left = Pan_vol.right = 0x7F;
    }
    else
    {
        if (Sedir & 0x800)
        {
            ck_flg0 = 1;
            ck_flg1 = 0;
        }
        else
        {
            ck_flg0 = 0;
            ck_flg1 = 1;
        }
        Sedir &= 0x7FF;
        if (Sedir & 0x400)
        {
            Sedir = 0x800 - Sedir;
        }
        Sedir /= 8;
        vol0 = 0x7F;
        vol1 = LRVT[Sedir];
        Pan_vol.right = ck_flg0 * vol1 + ck_flg1 * vol0;
        Pan_vol.left = ck_flg0 * vol0 + ck_flg1 * vol1;
    }
    Sedir2 = Sedir;

    if (Pan_vol.left > PANVT[Sesz])
    {
        Pan_vol.left -= PANVT[Sesz];
    }
    if (Pan_vol.right > PANVT[Sesz])
    {
        Pan_vol.right -= PANVT[Sesz];
    }

    Pos.vx = pVec->vx;
    Pos.vy = pVec->vy - 1500;
    Pos.vz = pVec->vz;

    if (flg_3D != 2 && Sca_ck_line((VECTOR*)pView->View_p, &Pos, 0x8400, 1))
    {
        Pan_vol.left = Pan_vol.left * 65 / 100;
        Pan_vol.right = Pan_vol.right * 65 / 100;
    }
    if (Pan_vol.left > 0x7F)
    {
        Pan_vol.left = 0x7F;
    }
    if (Pan_vol.right > 0x7F)
    {
        Pan_vol.right = 0x7F;
    }
}

SHORT Snd_se_dir_ck(LONG B_x, LONG B_z, LONG T_x, LONG T_z)
{
    SHORT base_ang;    // 0x1000, or 0x800 when dx is negative
    USHORT ang;    // resulting angle (0..0xFFF)
    INT slope;    // dz * 0x1000 / dx
    INT cang;    // catan of slope
    INT dx;    // X delta from B to T
    INT dz;    // Z delta from B to T

    dx = T_x - B_x;
    dz = T_z - B_z;
    if (dx != 0)
    {
        slope = dz * 0x1000;
        DIV_S(slope, slope, dx);    // div with zero and overflow break checks
        do
        {
            cang = catan(slope);
        } while (0);
        base_ang = 0x1000;
        if (dx < 0)
        {
            base_ang = 0x800;
        }
        ang = (base_ang - (SHORT)cang) & 0xFFF;
    }
    else
    {
        ang = 0x400;
        if (0 < dz)
        {
            ang = 0xC00;
        }
    }
    return ang;
}

VOID Snd_bgm_pause(INT Resume)
{
    INT i;  // Seq_ctr slot index, counted down
    INT pause_flg;    // Flg value that marks a paused sequence
    USHORT Vol;    // sequence volume scaled by Volume_Bgm

    pause_flg = 5;
    i = 3;
    do
    {
        i--;
        if (Resume != 0)
        {
            if (Seq_ctr[i].Flg == pause_flg)
            {
                Vol = (USHORT)(((INT)Seq_ctr[i].Vol.left * (INT)Volume_Bgm) / 100);
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[i].Seq_no, Vol, Vol);
                SsSeqReplay((SHORT)(SCHAR)Seq_ctr[i].Seq_no);
                Seq_ctr[i].Flg = 1;
            }
        }
        else if ((Seq_ctr[i].Flg == 1) && (SsIsEos((SHORT)(SCHAR)Seq_ctr[i].Seq_no, 0) != 0))
        {
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[i].Seq_no, 0, 0);
            SsSeqPause((SHORT)(SCHAR)Seq_ctr[i].Seq_no);
            Seq_ctr[i].Flg = pause_flg;
        }
    } while (i != 0);
    return;
}

VOID Snd_cd_watchdog(VOID)
{
    Cd_watchdog_cnt++;
    if (100 < Cd_watchdog_cnt)
    {
        EnterCriticalSection();
        DeliverEvent(0xF0000009, 0x20);
        ExitCriticalSection();
    }
    return;
}

// ARMSnn_VB names (FILECODE.H), by arms_type_no
USHORT Arms_vbd[20] =
{
    ARMS01_VB,   // 0 //
    ARMS01_VB,   // 1 //
    ARMS02_VB,   // 2 //
    ARMS03_VB,   // 3 //
    ARMS04_VB,   // 4 //
    ARMS05_VB,   // 5 //
    ARMS06_VB,   // 6 //
    ARMS07_VB,   // 7 //
    ARMS08_VB,   // 8 //
    ARMS09_VB,   // 9 //
    ARMS0A_VB,   // 10 //
    ARMS0B_VB,   // 11 //
    ARMS0C_VB,   // 12 //
    ARMS0D_VB,   // 13 //
    ARMS0E_VB,   // 14 //
    ARMS0F_VB,   // 15 //
    ARMS10_VB,   // 16 //
    ARMS11_VB,   // 17 //
    ARMS12_VB,   // 18 //
    ARMS13_VB    // 19 //
};

// MAINnn_BGM names (FILECODE.H), by pBgm->Main
USHORT Main_bgm[64] =
{
    MAIN00_BGM,   // 0 //
    MAIN01_BGM,   // 1 //
    MAIN02_BGM,   // 2 //
    MAIN03_BGM,   // 3 //
    MAIN04_BGM,   // 4 //
    MAIN05_BGM,   // 5 //
    MAIN06_BGM,   // 6 //
    MAIN07_BGM,   // 7 //
    MAIN08_BGM,   // 8 //
    MAIN09_BGM,   // 9 //
    MAIN0A_BGM,   // 10 //
    MAIN0B_BGM,   // 11 //
    MAIN0C_BGM,   // 12 //
    MAIN0D_BGM,   // 13 //
    MAIN0E_BGM,   // 14 //
    MAIN0F_BGM,   // 15 //
    MAIN10_BGM,   // 16 //
    MAIN11_BGM,   // 17 //
    MAIN12_BGM,   // 18 //
    MAIN13_BGM,   // 19 //
    MAIN14_BGM,   // 20 //
    MAIN15_BGM,   // 21 //
    MAIN16_BGM,   // 22 //
    MAIN17_BGM,   // 23 //
    MAIN18_BGM,   // 24 //
    MAIN19_BGM,   // 25 //
    MAIN1A_BGM,   // 26 //
    MAIN1B_BGM,   // 27 //
    MAIN1C_BGM,   // 28 //
    MAIN1D_BGM,   // 29 //
    MAIN1E_BGM,   // 30 //
    MAIN1F_BGM,   // 31 //
    MAIN20_BGM,   // 32 //
    MAIN21_BGM,   // 33 //
    MAIN22_BGM,   // 34 //
    MAIN23_BGM,   // 35 //
    MAIN24_BGM,   // 36 //
    MAIN25_BGM,   // 37 //
    MAIN26_BGM,   // 38 //
    MAIN27_BGM,   // 39 //
    MAIN28_BGM,   // 40 //
    MAIN29_BGM,   // 41 //
    MAIN2A_BGM,   // 42 //
    MAIN2B_BGM,   // 43 //
    MAIN2C_BGM,   // 44 //
    MAIN2D_BGM,   // 45 //
    MAIN2E_BGM,   // 46 //
    MAIN2F_BGM,   // 47 //
    MAIN30_BGM,   // 48 //
    MAIN31_BGM,   // 49 //
    MAIN00_BGM,   // 50 //
    MAIN33_BGM,   // 51 //
    MAIN34_BGM,   // 52 //
    MAIN35_BGM,   // 53 //
    MAIN36_BGM,   // 54 //
    MAIN37_BGM,   // 55 //
    MAIN38_BGM,   // 56 //
    MAIN39_BGM,   // 57 //
    MAIN3A_BGM,   // 58 //
    MAIN00_BGM,   // 59 //
    MAIN00_BGM,   // 60 //
    MAIN00_BGM,   // 61 //
    MAIN00_BGM,   // 62 //
    MAIN00_BGM    // 63 //
};

// SUB_nn_BGM names (FILECODE.H), by pBgm->Sub
USHORT Sub_bgm[64] =
{
    SUB_00_BGM,   // 0 //
    SUB_01_BGM,   // 1 //
    SUB_02_BGM,   // 2 //
    SUB_03_BGM,   // 3 //
    SUB_04_BGM,   // 4 //
    SUB_05_BGM,   // 5 //
    SUB_06_BGM,   // 6 //
    SUB_07_BGM,   // 7 //
    SUB_08_BGM,   // 8 //
    SUB_09_BGM,   // 9 //
    SUB_0A_BGM,   // 10 //
    SUB_0B_BGM,   // 11 //
    SUB_0C_BGM,   // 12 //
    SUB_0D_BGM,   // 13 //
    SUB_0E_BGM,   // 14 //
    SUB_0F_BGM,   // 15 //
    SUB_10_BGM,   // 16 //
    SUB_11_BGM,   // 17 //
    SUB_12_BGM,   // 18 //
    SUB_13_BGM,   // 19 //
    SUB_14_BGM,   // 20 //
    SUB_15_BGM,   // 21 //
    SUB_16_BGM,   // 22 //
    SUB_17_BGM,   // 23 //
    SUB_18_BGM,   // 24 //
    SUB_19_BGM,   // 25 //
    SUB_1A_BGM,   // 26 //
    SUB_1B_BGM,   // 27 //
    SUB_1C_BGM,   // 28 //
    SUB_1D_BGM,   // 29 //
    SUB_1E_BGM,   // 30 //
    SUB_1F_BGM,   // 31 //
    SUB_20_BGM,   // 32 //
    SUB_21_BGM,   // 33 //
    SUB_22_BGM,   // 34 //
    SUB_23_BGM,   // 35 //
    SUB_24_BGM,   // 36 //
    SUB_25_BGM,   // 37 //
    SUB_26_BGM,   // 38 //
    SUB_27_BGM,   // 39 //
    SUB_28_BGM,   // 40 //
    SUB_29_BGM,   // 41 //
    SUB_2A_BGM,   // 42 //
    SUB_2B_BGM,   // 43 //
    SUB_2C_BGM,   // 44 //
    SUB_2D_BGM,   // 45 //
    SUB_2E_BGM,   // 46 //
    SUB_2F_BGM,   // 47 //
    SUB_30_BGM,   // 48 //
    SUB_31_BGM,   // 49 //
    SUB_32_BGM,   // 50 //
    SUB_33_BGM,   // 51 //
    SUB_34_BGM,   // 52 //
    SUB_35_BGM,   // 53 //
    SUB_36_BGM,   // 54 //
    SUB_37_BGM,   // 55 //
    SUB_00_BGM,   // 56 //
    SUB_00_BGM,   // 57 //
    SUB_00_BGM,   // 58 //
    SUB_00_BGM,   // 59 //
    SUB_00_BGM,   // 60 //
    SUB_00_BGM,   // 61 //
    SUB_00_BGM,   // 62 //
    SUB_00_BGM    // 63 //
};

UCHAR Reverb_flg;    // room reverb depth, shifted into pVag->mode

SHORT Snd_sys_once;    // sound-system one-time init guard

UCHAR Fade_mode;    // active BGM fade mode

ULONG MainVbSize;    // main BGM VAB body size

ULONG RoomVbSize;    // room VAB body size

SHORT Sedir;    // current 3D SE direction value

SHORT Sedir2;    // last computed 3D SE direction value

UCHAR* BgmSadr;    // unused leftover global; no code references it

UCHAR Bgm_sw;    // unused leftover global; sound calls are guarded by G.System_flg & SYS_DEMO_MODE instead

SndVolume Seqvol[3];    // unused leftover global; no code references it

SndVolume Cd_vol;    // CD audio volume

SEENTRY Se_pri[24];    // per-channel SE priority/voice-channel table

SndVolume Pan_vol;    // current SE pan volume (left/right)

SndVolume Rev_vol;    // reverb volume

BGMCTR Bgm;    // currently playing BGM main/sub id pair

SndVolume RevD_vol;    // reverb depth volume

SndVolume Main_vol;    // BGM main volume

ULONG Snd_cd_on;    // set while a sound-bank CD transfer is in progress

CHAR Seq_table[528];    // SS_SEQ_TABSIZ (176) * 3 sequences * 1 track, the size SsSetTableSize(Seq_table, 3, 1) needs

// Enemy_edt (0xEA8 bytes) is fixed RAM, not a .bss object: Snd_sys_enem_set addresses it through the literal 0x801F8E10.

SCHAR Vab_id[7];    // per-bank VAB slot id (-1 = closed), one per pEdt_adr bank

UCHAR sel_no[0x300];    // 24 SE request records of 0x20 bytes each

ULONG* pVh_tbl[8];    // per-bank VAB header pointers

SEQCTR Seq_ctr[3];    // BGM sequencer channel control (0 = main, 1/2 = sub)

BGMCTR* pBgm;    // current room's BGM table entry

UCHAR Volume_Se;    // SE master volume (percent)

UCHAR Volume_Bgm;    // BGM master volume (percent)
