/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SELECT.C
 */
#include "DEF\TYPES.H"
#include "ROOM.H"
#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBPAD.H>
#include <LIBSND.H>
#include <MEMORY.H>
#include <STRINGS.H>
#include "SELECT.H"
#include "CD.H"
#include "CONFIG.H"
#include "DIESPR.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MONITOR.H"
#include "SND.H"
#include "SUB.H"
#include "DIEDEMO.H"
#include "DOOR.H"
#include "DEF\FILECODE.H"
#include "DEF\CONTROLLER.H"

SELECT_SPRT_DEF Select_sprt_def[12] =    // rectangles of sprite slots 0..11: background pieces and cursor arrows 8, 9
{
    { 0, 151, 256, 9, 0, 176, 0, 1 },      // 0 //
    { 256, 151, 64, 9, 64, 144, 0, 1 },    // 1 //
    { 0, 8, 256, 24, 0, 120, 0, 1 },       // 2 //
    { 256, 8, 64, 24, 0, 144, 0, 1 },      // 3 //
    { 0, 154, 256, 80, 0, 176, 0, 1 },     // 4 //
    { 256, 154, 64, 24, 64, 144, 0, 1 },   // 5 //
    { 256, 178, 64, 24, 128, 144, 0, 1 },  // 6 //
    { 256, 202, 64, 32, 192, 144, 0, 1 },  // 7 //
    { 40, 115, 10, 20, 240, 30, 1, 2 },    // 8 //
    { 170, 115, 10, 20, 240, 50, 1, 2 },   // 9 //
    { 0, 232, 160, 10, 0, 120, 0, 1 },     // 10 //
    { 160, 232, 160, 10, 0, 120, 0, 1 },   // 11 //
};

SELECT_PL_INIT Select_pl_init[4] =    // starting position, direction and character id per scenario
{
    { 0, 0, -2250, 0, 0, 0, 0x0E, 0x00 },     // 0 //
    { 2250, 0, 0, 0, 3584, 0, 0x00, 0x00 },   // 1 //
    { 0, 0, 2250, 0, 3904, 0, 0x01, 0x00 },   // 2 //
    { -2250, 0, 0, 0, 2048, 0, 0x0B, 0x00 },  // 3 //
};

ULONG Select_moji_tbl[161][4] =    // initial message-window records (SELECT_MOJI_REC layout); Select_moji_init copies the first 141
{
    { 0x00000000, 0x000A0008, 0x00000AE0, 0x00800200 },    // 0 //
    { 0x009E000E, 0x000A0008, 0x00000000, 0x00800201 },    // 1 //
    { 0x009E0016, 0x000A0008, 0x00000000, 0x00800201 },    // 2 //
    { 0x009E001E, 0x000A0008, 0x00000000, 0x00800201 },    // 3 //
    { 0x009E0026, 0x000A0008, 0x00000000, 0x00800201 },    // 4 //
    { 0x009E002E, 0x000A0008, 0x00000000, 0x00800201 },    // 5 //
    { 0x009E0036, 0x000A0008, 0x00000000, 0x00800201 },    // 6 //
    { 0x009E003E, 0x000A0008, 0x00000000, 0x00800201 },    // 7 //
    { 0x009E0046, 0x000A0008, 0x00000000, 0x00800201 },    // 8 //
    { 0x009E004E, 0x000A0008, 0x00000000, 0x00800201 },    // 9 //
    { 0x009E0056, 0x000A0008, 0x00000000, 0x00800201 },    // 10 //
    { 0x009E005E, 0x000A0008, 0x00000000, 0x00800201 },    // 11 //
    { 0x009E0066, 0x000A0008, 0x00000000, 0x00800201 },    // 12 //
    { 0x009E006E, 0x000A0008, 0x00000000, 0x00800201 },    // 13 //
    { 0x009E0076, 0x000A0008, 0x00000000, 0x00800201 },    // 14 //
    { 0x009E007E, 0x000A0008, 0x00000000, 0x00800201 },    // 15 //
    { 0x009E0086, 0x000A0008, 0x00000000, 0x00800201 },    // 16 //
    { 0x009E008E, 0x000A0008, 0x00000000, 0x00800201 },    // 17 //
    { 0x009E0096, 0x000A0008, 0x00000000, 0x00800201 },    // 18 //
    { 0x009E009E, 0x000A0008, 0x00000000, 0x00800201 },    // 19 //
    { 0x009E00A6, 0x000A0008, 0x00000000, 0x00800201 },    // 20 //
    { 0x00AA000E, 0x000A0008, 0x00000000, 0x00800201 },    // 21 //
    { 0x00AA0016, 0x000A0008, 0x00000000, 0x00800201 },    // 22 //
    { 0x00AA001E, 0x000A0008, 0x00000000, 0x00800201 },    // 23 //
    { 0x00AA0026, 0x000A0008, 0x00000000, 0x00800201 },    // 24 //
    { 0x00AA002E, 0x000A0008, 0x00000000, 0x00800201 },    // 25 //
    { 0x00AA0036, 0x000A0008, 0x00000000, 0x00800201 },    // 26 //
    { 0x00AA003E, 0x000A0008, 0x00000000, 0x00800201 },    // 27 //
    { 0x00AA0046, 0x000A0008, 0x00000000, 0x00800201 },    // 28 //
    { 0x00AA004E, 0x000A0008, 0x00000000, 0x00800201 },    // 29 //
    { 0x00AA0056, 0x000A0008, 0x00000000, 0x00800201 },    // 30 //
    { 0x00AA005E, 0x000A0008, 0x00000000, 0x00800201 },    // 31 //
    { 0x00AA0066, 0x000A0008, 0x00000000, 0x00800201 },    // 32 //
    { 0x00AA006E, 0x000A0008, 0x00000000, 0x00800201 },    // 33 //
    { 0x00AA0076, 0x000A0008, 0x00000000, 0x00800201 },    // 34 //
    { 0x00AA007E, 0x000A0008, 0x00000000, 0x00800201 },    // 35 //
    { 0x00AA0086, 0x000A0008, 0x00000000, 0x00800201 },    // 36 //
    { 0x00AA008E, 0x000A0008, 0x00000000, 0x00800201 },    // 37 //
    { 0x00AA0096, 0x000A0008, 0x00000000, 0x00800201 },    // 38 //
    { 0x00AA009E, 0x000A0008, 0x00000000, 0x00800201 },    // 39 //
    { 0x00AA00A6, 0x000A0008, 0x00000000, 0x00800201 },    // 40 //
    { 0x00B4000E, 0x000A0008, 0x00000000, 0x00800201 },    // 41 //
    { 0x00B40016, 0x000A0008, 0x00000000, 0x00800201 },    // 42 //
    { 0x00B4001E, 0x000A0008, 0x00000000, 0x00800201 },    // 43 //
    { 0x00B40026, 0x000A0008, 0x00000000, 0x00800201 },    // 44 //
    { 0x00B4002E, 0x000A0008, 0x00000000, 0x00800201 },    // 45 //
    { 0x00B40036, 0x000A0008, 0x00000000, 0x00800201 },    // 46 //
    { 0x00B4003E, 0x000A0008, 0x00000000, 0x00800201 },    // 47 //
    { 0x00B40046, 0x000A0008, 0x00000000, 0x00800201 },    // 48 //
    { 0x00B4004E, 0x000A0008, 0x00000000, 0x00800201 },    // 49 //
    { 0x00B40056, 0x000A0008, 0x00000000, 0x00800201 },    // 50 //
    { 0x00B4005E, 0x000A0008, 0x00000000, 0x00800201 },    // 51 //
    { 0x00B40066, 0x000A0008, 0x00000000, 0x00800201 },    // 52 //
    { 0x00B4006E, 0x000A0008, 0x00000000, 0x00800201 },    // 53 //
    { 0x00B40076, 0x000A0008, 0x00000000, 0x00800201 },    // 54 //
    { 0x00B4007E, 0x000A0008, 0x00000000, 0x00800201 },    // 55 //
    { 0x00B40086, 0x000A0008, 0x00000000, 0x00800201 },    // 56 //
    { 0x00B4008E, 0x000A0008, 0x00000000, 0x00800201 },    // 57 //
    { 0x00B40096, 0x000A0008, 0x00000000, 0x00800201 },    // 58 //
    { 0x00B4009E, 0x000A0008, 0x00000000, 0x00800201 },    // 59 //
    { 0x00B400A6, 0x000A0008, 0x00000000, 0x00800201 },    // 60 //
    { 0x00BE000E, 0x000A0008, 0x00000000, 0x00800201 },    // 61 //
    { 0x00BE0016, 0x000A0008, 0x00000000, 0x00800201 },    // 62 //
    { 0x00BE001E, 0x000A0008, 0x00000000, 0x00800201 },    // 63 //
    { 0x00BE0026, 0x000A0008, 0x00000000, 0x00800201 },    // 64 //
    { 0x00BE002E, 0x000A0008, 0x00000000, 0x00800201 },    // 65 //
    { 0x00BE0036, 0x000A0008, 0x00000000, 0x00800201 },    // 66 //
    { 0x00BE003E, 0x000A0008, 0x00000000, 0x00800201 },    // 67 //
    { 0x00BE0046, 0x000A0008, 0x00000000, 0x00800201 },    // 68 //
    { 0x00BE004E, 0x000A0008, 0x00000000, 0x00800201 },    // 69 //
    { 0x00BE0056, 0x000A0008, 0x00000000, 0x00800201 },    // 70 //
    { 0x00BE005E, 0x000A0008, 0x00000000, 0x00800201 },    // 71 //
    { 0x00BE0066, 0x000A0008, 0x00000000, 0x00800201 },    // 72 //
    { 0x00BE006E, 0x000A0008, 0x00000000, 0x00800201 },    // 73 //
    { 0x00BE0076, 0x000A0008, 0x00000000, 0x00800201 },    // 74 //
    { 0x00BE007E, 0x000A0008, 0x00000000, 0x00800201 },    // 75 //
    { 0x00BE0086, 0x000A0008, 0x00000000, 0x00800201 },    // 76 //
    { 0x00BE008E, 0x000A0008, 0x00000000, 0x00800201 },    // 77 //
    { 0x00BE0096, 0x000A0008, 0x00000000, 0x00800201 },    // 78 //
    { 0x00BE009E, 0x000A0008, 0x00000000, 0x00800201 },    // 79 //
    { 0x00BE00A6, 0x000A0008, 0x00000000, 0x00800201 },    // 80 //
    { 0x00C8000E, 0x000A0008, 0x00000000, 0x00800201 },    // 81 //
    { 0x00C80016, 0x000A0008, 0x00000000, 0x00800201 },    // 82 //
    { 0x00C8001E, 0x000A0008, 0x00000000, 0x00800201 },    // 83 //
    { 0x00C80026, 0x000A0008, 0x00000000, 0x00800201 },    // 84 //
    { 0x00C8002E, 0x000A0008, 0x00000000, 0x00800201 },    // 85 //
    { 0x00C80036, 0x000A0008, 0x00000000, 0x00800201 },    // 86 //
    { 0x00C8003E, 0x000A0008, 0x00000000, 0x00800201 },    // 87 //
    { 0x00C80046, 0x000A0008, 0x00000000, 0x00800201 },    // 88 //
    { 0x00C8004E, 0x000A0008, 0x00000000, 0x00800201 },    // 89 //
    { 0x00C80056, 0x000A0008, 0x00000000, 0x00800201 },    // 90 //
    { 0x00C8005E, 0x000A0008, 0x00000000, 0x00800201 },    // 91 //
    { 0x00C80066, 0x000A0008, 0x00000000, 0x00800201 },    // 92 //
    { 0x00C8006E, 0x000A0008, 0x00000000, 0x00800201 },    // 93 //
    { 0x00C80076, 0x000A0008, 0x00000000, 0x00800201 },    // 94 //
    { 0x00C8007E, 0x000A0008, 0x00000000, 0x00800201 },    // 95 //
    { 0x00C80086, 0x000A0008, 0x00000000, 0x00800201 },    // 96 //
    { 0x00C8008E, 0x000A0008, 0x00000000, 0x00800201 },    // 97 //
    { 0x00C80096, 0x000A0008, 0x00000000, 0x00800201 },    // 98 //
    { 0x00C8009E, 0x000A0008, 0x00000000, 0x00800201 },    // 99 //
    { 0x00C800A6, 0x000A0008, 0x00000000, 0x00800201 },    // 100 //
    { 0x00D2000E, 0x000A0008, 0x00000000, 0x00800201 },    // 101 //
    { 0x00D20016, 0x000A0008, 0x00000000, 0x00800201 },    // 102 //
    { 0x00D2001E, 0x000A0008, 0x00000000, 0x00800201 },    // 103 //
    { 0x00D20026, 0x000A0008, 0x00000000, 0x00800201 },    // 104 //
    { 0x00D2002E, 0x000A0008, 0x00000000, 0x00800201 },    // 105 //
    { 0x00D20036, 0x000A0008, 0x00000000, 0x00800201 },    // 106 //
    { 0x00D2003E, 0x000A0008, 0x00000000, 0x00800201 },    // 107 //
    { 0x00D20046, 0x000A0008, 0x00000000, 0x00800201 },    // 108 //
    { 0x00D2004E, 0x000A0008, 0x00000000, 0x00800201 },    // 109 //
    { 0x00D20056, 0x000A0008, 0x00000000, 0x00800201 },    // 110 //
    { 0x00D2005E, 0x000A0008, 0x00000000, 0x00800201 },    // 111 //
    { 0x00D20066, 0x000A0008, 0x00000000, 0x00800201 },    // 112 //
    { 0x00D2006E, 0x000A0008, 0x00000000, 0x00800201 },    // 113 //
    { 0x00D20076, 0x000A0008, 0x00000000, 0x00800201 },    // 114 //
    { 0x00D2007E, 0x000A0008, 0x00000000, 0x00800201 },    // 115 //
    { 0x00D20086, 0x000A0008, 0x00000000, 0x00800201 },    // 116 //
    { 0x00D2008E, 0x000A0008, 0x00000000, 0x00800201 },    // 117 //
    { 0x00D20096, 0x000A0008, 0x00000000, 0x00800201 },    // 118 //
    { 0x00D2009E, 0x000A0008, 0x00000000, 0x00800201 },    // 119 //
    { 0x00D200A6, 0x000A0008, 0x00000000, 0x00800201 },    // 120 //
    { 0x00DC000E, 0x000A0008, 0x00000000, 0x00800201 },    // 121 //
    { 0x00DC0016, 0x000A0008, 0x00000000, 0x00800201 },    // 122 //
    { 0x00DC001E, 0x000A0008, 0x00000000, 0x00800201 },    // 123 //
    { 0x00DC0026, 0x000A0008, 0x00000000, 0x00800201 },    // 124 //
    { 0x00DC002E, 0x000A0008, 0x00000000, 0x00800201 },    // 125 //
    { 0x00DC0036, 0x000A0008, 0x00000000, 0x00800201 },    // 126 //
    { 0x00DC003E, 0x000A0008, 0x00000000, 0x00800201 },    // 127 //
    { 0x00DC0046, 0x000A0008, 0x00000000, 0x00800201 },    // 128 //
    { 0x00DC004E, 0x000A0008, 0x00000000, 0x00800201 },    // 129 //
    { 0x00DC0056, 0x000A0008, 0x00000000, 0x00800201 },    // 130 //
    { 0x00DC005E, 0x000A0008, 0x00000000, 0x00800201 },    // 131 //
    { 0x00DC0066, 0x000A0008, 0x00000000, 0x00800201 },    // 132 //
    { 0x00DC006E, 0x000A0008, 0x00000000, 0x00800201 },    // 133 //
    { 0x00DC0076, 0x000A0008, 0x00000000, 0x00800201 },    // 134 //
    { 0x00DC007E, 0x000A0008, 0x00000000, 0x00800201 },    // 135 //
    { 0x00DC0086, 0x000A0008, 0x00000000, 0x00800201 },    // 136 //
    { 0x00DC008E, 0x000A0008, 0x00000000, 0x00800201 },    // 137 //
    { 0x00DC0096, 0x000A0008, 0x00000000, 0x00800201 },    // 138 //
    { 0x00DC009E, 0x000A0008, 0x00000000, 0x00800201 },    // 139 //
    { 0x00DC00A6, 0x000A0008, 0x00000000, 0x00800201 },    // 140 //
    { 0x00E6000E, 0x000A0008, 0x00000000, 0x00800201 },    // 141 //
    { 0x00E60016, 0x000A0008, 0x00000000, 0x00800201 },    // 142 //
    { 0x00E6001E, 0x000A0008, 0x00000000, 0x00800201 },    // 143 //
    { 0x00E60026, 0x000A0008, 0x00000000, 0x00800201 },    // 144 //
    { 0x00E6002E, 0x000A0008, 0x00000000, 0x00800201 },    // 145 //
    { 0x00E60036, 0x000A0008, 0x00000000, 0x00800201 },    // 146 //
    { 0x00E6003E, 0x000A0008, 0x00000000, 0x00800201 },    // 147 //
    { 0x00E60046, 0x000A0008, 0x00000000, 0x00800201 },    // 148 //
    { 0x00E6004E, 0x000A0008, 0x00000000, 0x00800201 },    // 149 //
    { 0x00E60056, 0x000A0008, 0x00000000, 0x00800201 },    // 150 //
    { 0x00E6005E, 0x000A0008, 0x00000000, 0x00800201 },    // 151 //
    { 0x00E60066, 0x000A0008, 0x00000000, 0x00800201 },    // 152 //
    { 0x00E6006E, 0x000A0008, 0x00000000, 0x00800201 },    // 153 //
    { 0x00E60076, 0x000A0008, 0x00000000, 0x00800201 },    // 154 //
    { 0x00E6007E, 0x000A0008, 0x00000000, 0x00800201 },    // 155 //
    { 0x00E60086, 0x000A0008, 0x00000000, 0x00800201 },    // 156 //
    { 0x00E6008E, 0x000A0008, 0x00000000, 0x00800201 },    // 157 //
    { 0x00E60096, 0x000A0008, 0x00000000, 0x00800201 },    // 158 //
    { 0x00E6009E, 0x000A0008, 0x00000000, 0x00800201 },    // 159 //
    { 0x00E600A6, 0x000A0008, 0x00000000, 0x00800201 },    // 160 //
};

UCHAR Select_str[4][7][30] =    // 7 message strings per scenario: name, three weapons, Ink Ribbon, two further item lines
{
    {    // 0: Ada //
        { 'A', 'd', 'a', ' ', 'W', 'o', 'n', 'g', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                  // 0 //
        { '[', '0', '0', '7', 'C', 'o', 'l', 't', '.', 'S', '.', 'A', '.', 'A', '.', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                    // 1 //
        { '[', '0', '0', '5', 'M', 'A', 'C', '1', '1', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                // 2 //
        { '[', '0', '0', '5', 'B', 'o', 'w', ' ', 'G', 'u', 'n', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                            // 3 //
        { '[', '0', '0', '5', 'I', 'n', 'k', ' ', 'R', 'i', 'b', 'b', 'o', 'n', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                      // 4 //
        { '[', '0', '0', '5', 'M', 'i', 'x', 'e', 'd', ' ', 'H', 'a', 'r', 'b', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                        // 5 //
        { ' ', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                                  // 6 //
    },
    {    // 1: Leon //
        { 'L', 'e', 'o', 'n', ' ', 'S', '.', 'K', 'e', 'n', 'n', 'e', 'd', 'y', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                      // 0 //
        { '[', '0', '0', '7', 'H', '&', 'K', ' ', 'V', 'P', '7', '0', '.', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                        // 1 //
        { '[', '0', '0', '5', 'R', 'e', 'm', 'i', 'n', 't', 'o', 'n', ' ', 'M', '1', '1', '0', '0', '-', 'P', '.', ']', 0, 0, 0, 0, 0, 0, 0, 0 },        // 2 //
        { '[', '0', '0', '5', 'D', 'e', 's', 'e', 'r', 't', ' ', 'E', 'a', 'g', 'l', 'e', ' ', '5', '0', 'A', '.', 'E', '.', ']', 0, 0, 0, 0, 0, 0 },    // 3 //
        { '[', '0', '0', '5', 'I', 'n', 'k', ' ', 'R', 'i', 'b', 'b', 'o', 'n', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                      // 4 //
        { '[', '0', '0', '5', 'F', '.', 'A', 'i', 'd', ' ', 'S', 'p', 'r', 'a', 'y', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                    // 5 //
        { '[', '0', '0', '5', 'B', 'l', 'u', 'e', ' ', 'H', 'a', 'r', 'b', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                          // 6 //
    },
    {    // 2: Claire //
        { 'C', 'l', 'a', 'i', 'r', 'e', ' ', 'R', 'e', 'd', 'f', 'i', 'e', 'l', 'd', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                    // 0 //
        { '[', '0', '0', '7', 'M', '7', '9', ' ', 'G', 'r', 'e', 'n', 'a', 'd', 'e', ' ', 'L', 'a', 'u', 'n', 'c', 'h', 'e', 'r', 0, 0, 0, 0, 0, 0 },    // 1 //
        { '[', '0', '0', '5', 'G', 'r', 'e', 'n', 'a', 'd', 'e', ' ', 'F', 'l', 'a', 'm', 'e', ' ', 'R', 'o', 'u', 'n', 'd', 's', 0, 0, 0, 0, 0, 0 },    // 2 //
        { '[', '0', '0', '5', 'G', 'r', 'e', 'n', 'a', 'd', 'e', ' ', 'A', 'c', 'i', 'd', ' ', 'R', 'o', 'u', 'n', 'd', 's', ']', 0, 0, 0, 0, 0, 0 },    // 3 //
        { '[', '0', '0', '5', 'I', 'n', 'k', ' ', 'R', 'i', 'b', 'b', 'o', 'n', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                      // 4 //
        { '[', '0', '0', '5', 'F', '.', 'A', 'i', 'd', ' ', 'S', 'p', 'r', 'a', 'y', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                    // 5 //
        { '[', '0', '0', '5', 'B', 'l', 'u', 'e', ' ', 'H', 'a', 'r', 'b', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                          // 6 //
    },
    {    // 3: Chris //
        { 'C', 'h', 'r', 'i', 's', ' ', 'R', 'e', 'd', 'f', 'i', 'e', 'l', 'd', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                      // 0 //
        { '[', '0', '0', '7', 'B', 'e', 'r', 'e', 't', 't', 'a', '-', 'M', '9', '2', 'F', 'S', '.', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },              // 1 //
        { '[', '0', '0', '5', 'R', 'e', 'm', 'i', 'n', 'g', 't', 'o', 'n', ' ', 'M', '1', '1', '0', '0', '.', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0 },          // 2 //
        { '[', '0', '0', '5', 'R', 'o', 'c', 'k', 'e', 't', ' ', 'L', 'a', 'u', 'n', 'c', 'h', 'e', 'r', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },            // 3 //
        { '[', '0', '0', '5', 'I', 'n', 'k', ' ', 'R', 'i', 'b', 'b', 'o', 'n', ']', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                      // 4 //
        { '[', '0', '0', '5', 'F', '.', 'A', 'i', 'd', ' ', 'S', 'p', 'r', 'a', 'y', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                      // 5 //
        { ' ', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                                  // 6 //
    },
};

MATRIX Select_light_mtx[4] = { 0 };    // per-model light direction matrix

MATRIX Select_light_col[4] = { 0 };    // per-model light colour matrix

ULONG Select_dir_L[4][4] =    // [current cursor][model] target L_spl for the turntable
{
    { 0x400, 0x0, 0xC00, 0x800 },  // 0 //
    { 0x800, 0x400, 0x0, 0xC00 },  // 1 //
    { 0xC00, 0x800, 0x400, 0x0 },  // 2 //
    { 0x0, 0xC00, 0x800, 0x400 },  // 3 //
};

SHORT Select_dir_fpos[4][4] =    // [current cursor][model] target Fpos_y
{
    { 0xE00, 0xF40, 0x800, 0x0 },  // 0 //
    { 0x0, 0xE00, 0xF40, 0x800 },  // 1 //
    { 0x800, 0x0, 0xE00, 0xF40 },  // 2 //
    { 0xF40, 0x800, 0x0, 0xE00 },  // 3 //
};

SELECT_NAME_UV Select_name_uv[16] =    // name-label glyph UVs, indexed by Select_name_idx
{
    { 40, 30, 0, 30 },     // 0 //
    { 80, 30, 40, 30 },    // 1 //
    { 40, 30, 120, 30 },   // 2 //
    { 40, 30, 160, 30 },   // 3 //
    { 40, 30, 200, 30 },   // 4 //
    { 40, 30, 0, 60 },     // 5 //
    { 40, 30, 40, 60 },    // 6 //
    { 40, 30, 80, 60 },    // 7 //
    { 40, 30, 120, 60 },   // 8 //
    { 40, 30, 160, 60 },   // 9 //
    { 40, 30, 200, 60 },   // 10 //
    { 40, 30, 0, 90 },     // 11 //
    { 40, 30, 40, 90 },    // 12 //
    { 80, 30, 80, 90 },    // 13 //
    { 40, 30, 160, 90 },   // 14 //
    { 40, 30, 200, 90 },   // 15 //
};

SELECT_XY Select_sprt_pos[6] =    // name label slot positions
{
    { 184, 168 },  // 0 //
    { 224, 168 },  // 1 //
    { 264, 168 },  // 2 //
    { 184, 198 },  // 3 //
    { 224, 198 },  // 4 //
    { 264, 198 },  // 5 //
};

USHORT Select_cur_x[4][2] =    // [current cursor][slot 8/9] cursor arrow x
{
    { 65, 155 },  // 0 //
    { 40, 170 },  // 1 //
    { 60, 160 },  // 2 //
    { 40, 170 },  // 3 //
};

UCHAR Select_name_idx[4][6] =    // [scenario][name part] glyph index into Select_name_uv, 0xFF = none
{
    { 0x04, 0x0D, 0xFF, 0x06, 0x0C, 0x0F },  // 0 //
    { 0x00, 0x05, 0x07, 0x0C, 0x0B, 0x0E },  // 1 //
    { 0x03, 0x09, 0x0A, 0x0C, 0x0B, 0x0E },  // 2 //
    { 0x08, 0x02, 0x0C, 0x01, 0xFF, 0x0B },  // 3 //
};

USHORT Select_pl_cd[4] =    // CD file of each model
{
    PL0ECH_PLD,  // 0 //
    PL00CH_PLD,  // 1 //
    PL01CH_PLD,  // 2 //
    PL0BCH_PLD,  // 3 //
};

USHORT Select_tim_cd[4] =    // PLW file whose TIM is loaded into each model's texture (Select_pl_tim_load)
{
    PL0EW0D_PLW,  // 0 //
    PL00W02_PLW,  // 1 //
    PL01W09_PLW,  // 2 //
    PL0BW08_PLW,  // 3 //
};

VOID* Select_main_proc_tbl[6] =    // Select_main state routines
{
    (VOID*)Select_init,         // 0 //
    (VOID*)Select_fade_in,      // 1 //
    (VOID*)Select_cursor_move,  // 2 //
    (VOID*)Select_decide,       // 3 //
    (VOID*)Select_fade_out,     // 4 //
    (VOID*)Select_exit,         // 5 //
};

VOID* Select_light_proc_tbl[4] =    // Select_light_ctrl state routines
{
    (VOID*)Select_light_wait,  // 0 //
    (VOID*)Select_light_up,    // 1 //
    (VOID*)Select_light_on,    // 2 //
    (VOID*)Select_light_down,  // 3 //
};

ULONG Select_moji_end = 0;    // message print finished flag

// filler bytes between Select_moji_end and Select_view, not referenced by code. the explicit initializer makes cc1psx
// emit them as .data content (the values differ between the disc builds) for the matching build
#ifdef DISC2
UCHAR Select_view_pad[4] =    // alignment padding bytes between Select_moji_end and Select_view
{
    0x00,     // 0 //
    0x00,     // 1 //
    0x00,     // 2 //
    0x00      // 3 //
};
#else
UCHAR Select_view_pad[4] =    // alignment padding bytes between Select_moji_end and Select_view
{
    0x2D,     // 0 //
    0x00,     // 1 //
    0xFD,     // 2 //
    0xDC      // 3 //
};
#endif

SELECT_VIEW Select_view;    // camera used by Select_view_init and Select_pl_trans

SELECT_WORK Select_wk;    // overlay work block

VOID Select_main(VOID)
{
    Select_wk.Main_no = 0;
    Select_wk.Pad001 = 0;
    Select_wk.Moji_no = 0;
    Select_wk.Pad003 = 0;

    do
    {
        ((VOID (*)(VOID))Select_main_proc_tbl[Select_wk.Main_no])();
        Select_pl_move();
        Select_pl_main();
        Select_moji_ctrl();
        Task_sleep(1);
    } while (TRUE);
}

VOID Select_init(VOID)
{
    BGMCTR bgm;         // BGM request packed Main/Sub, passed to Snd_bgm_main through pBgm
    UCHAR* pFree;       // saved G.pFree_work, restored after the BGM load
    ENEMY_WORK* pEmTop; // walks the four ENEMY_WORK blocks carved from the heap top
    ULONG k;    // loop counter
    register ULONG Size;       // sizeof(ENEMY_WORK), the block stride
    register GLOBAL* pG;       // local alias for global G state
    register SELECT_WORK* pWk; // local alias for global Select_wk state

    pWk = &Select_wk;
    Task_suspend(0);
    Main.Vloop = 2;

    Select_wk.pHeap = (UCHAR*)SELECT_HEAP_BASE;
    Bg_set_mode(2, 0);
    Snd_sys_init2();

    pG = &G;
    pFree = pG->pFree_work;
    // Main = 0x39 and Sub = 0xFF are stored with one halfword store
    *(USHORT*)&bgm = 0xFF39;
    pBgm = &bgm;
    Seq_ctr[0].Ctrl = 0;
    Seq_ctr[0].Vol.left = 100;
    Seq_ctr[0].Vol.right = 100;
    pG->pFree_work = Select_wk.pHeap;
    Snd_bgm_main();
    pG->pFree_work = pFree;

    Snd_bgm_ctr(0x1000000);
    Snd_sys_core_set(0x15, 4);
    Select_bg_load();
    Main.Scrl_type = 1;
    Select_sprt_init();

    // Four ENEMY_WORK blocks at the top of the heap
    pG = &G;
    Size = sizeof(ENEMY_WORK);
    pEmTop = (ENEMY_WORK*)Select_wk.pHeap;
    Select_wk.pHeap += Size * 4;
    for (k = 0; k < 4; k++)
    {
        pG->pEnemy[k] = pEmTop;
        pEmTop->Be_flg = 1;
        pEmTop = (ENEMY_WORK*)((UCHAR*)pEmTop + Size);
        pG->pEnemy[k]->Id = Select_pl_init[k].Id;
    }

    // Load the four models; Cursor_no is the model index during the load
    for (k = 0; k < 4; k++)
    {
        pWk->Cursor_no = k;
        pWk->pHeap = (UCHAR*)Select_pl_load(pG->pEnemy[k], (ULONG*)pWk->pHeap, 5 + k * 2, k * 2);
    }

    // Message window work, 0x20C0 bytes, sits after the models
    Select_wk.pHeap = (UCHAR*)(Select_wk.pMoji = (SELECT_MOJI*)Select_wk.pHeap) + 0x20C0;

    for (k = 0; k < 4; k++)
    {
        Select_pl_set(pG->pEnemy[k], k);
        Select_light_init(pG->pEnemy[k]);
    }

    Select_view_init();

    pWk->Cursor_no = 1;
    pWk->Blink_cnt = 0;
    pWk->Blink_dir = 0;
    pWk->Flg = 0;
    // Dummy[1] 0 hides models 0 and 3, 1 hides model 3
    switch (G.SaveData.Dummy[1])
    {
    case 0:
        pWk->Flg = SELECT_FLG_LOCK_CURSOR0 | SELECT_FLG_LOCK_CURSOR3;
        Select_pl_hide(G.pEnemy[0]);
        Select_pl_hide(G.pEnemy[3]);
        break;
    case 1:
        pWk->Flg = SELECT_FLG_LOCK_CURSOR3;
        Select_pl_hide(G.pEnemy[3]);
        break;
    }

    Fade_set(0x200, -0xC00, 7, 1);
    Bg_set_mode(0, 0);
    pWk->Main_no = 1;
}

VOID Select_pl_hide(ENEMY_WORK* pEm)
{
    ULONG n;     // parts left to process
    PARTS_W* pP; // walks the model parts

    n = pEm->Parts_num;
    pP = pEm->pSin_parts_ptr;
    do
    {
        pP->Poly_rgb = 0;
        n--;
        pP++;
    } while (n != 0);
}

VOID Select_view_init(VOID)
{
    Select_view.Eye.vx = 0x1446;
    Select_view.Eye.vy = -0x960;
    Select_view.Eye.vz = 0x30C;
    Select_view.Unk = 0;
    Select_view.Ref.vx = 0;
    Select_view.Ref.vy = -0x7D0;
    Select_view.Ref.vz = 0x82;
}

VOID Select_sprt_init(VOID)
{
    ULONG cb; // draw buffer index (Cbuf_id of the two double buffers)
    ULONG k;    // loop counter
    SELECT_WORK* pW = &Select_wk; // local alias for global Select_wk state
    SPRT* pSp;                    // sprite packet being initialised
    DR_MODE* pDr;                 // draw-mode packet paired with the sprite

    for (cb = 0; cb < 2; cb++)
    {
        // Slots 0..7: grey sprites from Select_sprt_def[0..7]
        for (k = 0; k < 8; k++)
        {
            pSp = &pW->Prim[k].Sp[cb];
            pDr = &pW->Prim[k].Dm[cb];
            *(ULONG*)&pSp->r0 = 0x808080;
            pSp->x0 = Select_sprt_def[k].X;
            pSp->y0 = Select_sprt_def[k].Y;
            pSp->w = Select_sprt_def[k].W;
            pSp->h = Select_sprt_def[k].H;
            pSp->u0 = Select_sprt_def[k].U;
            pSp->v0 = Select_sprt_def[k].V;
            pSp->clut = 0x7BC0;
            SetSprt(pSp);
            SetSemiTrans(pSp, Select_sprt_def[k].Abr);
            SetDrawMode(pDr, 0, 0, GetTPage(1, Select_sprt_def[k].Tp, 640, 256), NULL);
        }

        // Slots 8,9: black sprites from Select_sprt_def[8,9]
        for (k = 8; k < 10; k++)
        {
            pSp = &pW->Prim[k].Sp[cb];
            pDr = &pW->Prim[k].Dm[cb];
            *(ULONG*)&pSp->r0 = 0;
            pSp->x0 = Select_sprt_def[k].X;
            pSp->y0 = Select_sprt_def[k].Y;
            pSp->w = Select_sprt_def[k].W;
            pSp->h = Select_sprt_def[k].H;
            pSp->u0 = Select_sprt_def[k].U;
            pSp->v0 = Select_sprt_def[k].V;
            pSp->clut = 0x7BC0;
            SetSprt(pSp);
            SetSemiTrans(pSp, Select_sprt_def[k].Abr);
            SetDrawMode(pDr, 0, 0, GetTPage(1, Select_sprt_def[k].Tp, 640, 256), NULL);
        }

        // Slots 10,11: black sprites from Select_sprt_def[10,11]
        for (k = 10; k < 12; k++)
        {
            pSp = &pW->Prim[k].Sp[cb];
            pDr = &pW->Prim[k].Dm[cb];
            *(ULONG*)&pSp->r0 = 0;
            pSp->x0 = Select_sprt_def[k].X;
            pSp->y0 = Select_sprt_def[k].Y;
            pSp->w = Select_sprt_def[k].W;
            pSp->h = Select_sprt_def[k].H;
            pSp->u0 = Select_sprt_def[k].U;
            pSp->v0 = Select_sprt_def[k].V;
            pSp->clut = 0x7BC0;
            SetSprt(pSp);
            SetSemiTrans(pSp, Select_sprt_def[k].Abr);
            SetDrawMode(pDr, 0, 0, GetTPage(1, Select_sprt_def[k].Tp, 640, 256), NULL);
        }

        // Slots 12..17: six name label sprites, positions from Select_sprt_pos
        for (k = 12; k < 18; k++)
        {
            pSp = &pW->Prim[k].Sp[cb];
            pDr = &pW->Prim[k].Dm[cb];
            *(ULONG*)&pSp->r0 = 0x808080;
            pSp->x0 = Select_sprt_pos[k - 12].X;
            pSp->y0 = Select_sprt_pos[k - 12].Y;
            pSp->clut = 0x7C00;
            SetSprt(pSp);
            SetSemiTrans(pSp, 0);
            SetDrawMode(pDr, 0, 0, GetTPage(1, 0, 640, 256), NULL);
        }
    }
}

VOID Select_pl_tim_load(ENEMY_WORK* pEm, ULONG* pWork)
{
    TIM_IMAGE tim; // TIM header filled in by ReadTIM
    TIM_IMAGE* pT; // TIM image descriptor returned by ReadTIM (aliases tim)
    LONG* piVar;   // PLW file header words (word 3 is the TIM offset)

    Cd_read(Select_tim_cd[Select_wk.Cursor_no], pWork, 0, (UCHAR*)"PLW");

    // pWork[0] is the offset of the header; header word 3 is the TIM offset
    piVar = (LONG*)((UCHAR*)pWork + pWork[0]);
    OpenTIM((ULONG*)((UCHAR*)pWork + piVar[3]));
    pT = ReadTIM(&tim);

    pT->prect->x = (USHORT)pEm->Tpage * 0x40 - 0x39C;
    pT->prect->y = 0xE0;
    pT->prect->w = 0x1C;
    pT->prect->h = 0x20;
    LoadImage(pT->prect, pT->paddr);
    DrawSync(0);

    pT->crect->x = 0xF0;
    pT->crect->y = pEm->Clut + 0x1E1;
    pT->crect->w = 0x10;
    LoadImage(pT->crect, pT->caddr);
    DrawSync(0);
}

ULONG* Select_pl_load(ENEMY_WORK* pEm, ULONG* pWork, UCHAR Tpage, UCHAR Clut)
{
    LONG* pHdr;    // model file header: offsets of seq/kan/TMD/TIM
    ULONG* pTmd;   // start of the TMD block (pEm->pTmd before the +3 / +10 adjustment)
    ULONG Tim_adr; // address of the Ada TIM area kept for Aida_Jh_init (Id 14 only)

    Cd_read(Select_pl_cd[Select_wk.Cursor_no], pWork, 0, (UCHAR*)"PLD");

    // Header words: seq table, kan table, TMD, TIM (offsets from pWork)
    pHdr = (LONG*)((UCHAR*)pWork + pWork[0]);
    pEm->pSeq_t_ptr = (ULONG*)((UCHAR*)pWork + pHdr[0]);
    pEm->pKan_t_ptr = (ULONG*)((UCHAR*)pWork + pHdr[1]);
    pEm->Clut = Clut;
    pEm->Tpage = Tpage;
    pEm->pTmd = (ULONG*)((UCHAR*)pWork + pHdr[2]);
    G.Cclut = Clut;
    G.Ctpage = Tpage;

    Mapping_tim((ULONG*)((UCHAR*)pWork + pHdr[3]));
    DrawSync(0);
    Mapping_tmd(1, pEm->pTmd, Tpage, Clut);

    pTmd = pEm->pTmd;
    pEm->pTmd = pTmd + 3;
    pEm->pTmd2 = pTmd + 10;

    // The parts work goes over the TIM; for Ada (Id 14) the first 0x2800 bytes there are set aside for Aida_Jh_init
    pWork = (ULONG*)((UCHAR*)pWork + pHdr[3]);
    if (pEm->Id == 14)
    {
        Tim_adr = (ULONG)pWork;
        pWork = (ULONG*)((UCHAR*)pWork + 0x2800);
    }

    pWork = (ULONG*)PartsWork_set(pEm, (ULONG)pWork);
    G.pPl_emd_top = pWork;
    pWork = (ULONG*)PartsWork_link(pEm, (ULONG)pWork, pEm->pKan_t_ptr, 1);

    if (pEm->Id == 14)
    {
        Aida_Jh_init(pEm, Tim_adr);
        pEm->pSin_parts_ptr->Be_flg |= 0x4000;
    }

    pEm->Parts0_pos_y = 4096;
    Select_pl_tim_load(pEm, pWork);
    return pWork;
}

VOID Select_mapping_tim(ULONG* pTim)
{
    TIM_IMAGE tim; // TIM header filled in by ReadTIM
    TIM_IMAGE* pT; // TIM image descriptor returned by ReadTIM (aliases tim)
    ULONG page_x;  // VRAM x of the texture page, 64 pixels per page

    OpenTIM(pTim);
    pT = ReadTIM(&tim);

    // texture pages 0..15 are on VRAM row 0, 16.. on row 256
    page_x = G.Ctpage * 64;
    pT->prect->x = (G.Ctpage > 15) ? page_x - 1024 : page_x;
    pT->prect->y = (G.Ctpage >= 16) << 8;
    LoadImage(pT->prect, pT->paddr);

    G.Ctpage += (pT->prect->w + 63) / 64;

    if (pT->caddr != NULL)
    {
        pT->crect->y = G.Cclut + 480;
        LoadImage(pT->crect, pT->caddr);
        G.Cclut += pT->crect->h;
    }

    // one VRAM row below the same CLUT rect, upload a further CLUT taken from pTim + 0x4088 words; this runs
    // even when the TIM has no CLUT of its own
    pT->crect->y++;
    pT->caddr = pTim + 0x4088;
    LoadImage(pT->crect, pTim + 0x4088);
    DrawSync(0);
}

VOID Select_bg_load(VOID)
{
    Cd_read(SELECT_B_TIM, (ULONG*)TIMFile, 0, (UCHAR*)"Select BG");
    Cd_read(SELECT_W_TIM, SELECT_HEAP_BASE, 0, (UCHAR*)"Select\0\0\0\0\0");

    *(USHORT*)&G.Ctpage = 0x0F1A; // Ctpage 0x1A and Cclut 0x0F packed into one halfword store
    Select_mapping_tim(SELECT_HEAP_BASE);
}

VOID Select_claire_set(ENEMY_WORK* pEm)
{
    register PARTS_W* pP;    // walks the model parts (base of the parts array)
    register PARTS_W* pRoot; // root part of the model; part 0x13's pOya_parts points at its Pos_x

    pEm->Atd[0].At_w = 0x15E;
    pEm->Atd[0].Ofs_y = -0x546;
    pEm->Atd[0].At_d = 0x15E;
    pEm->Atd[0].W = 0x15E;
    pEm->Atd[0].D = 0x15E;
    pEm->Atd[0].At_h = 0x546;
    pP = pEm->pSin_parts_ptr;
    pP[0xF].Pos_x = -0x28;
    pP[0xF].Pos_y = -0x170;
    pP[0x10].Pos_x = -0x30;
    pP[0x10].Pos_y = -0x20;
    pP[0x11].Pos_x = -0x5B;
    pP[0x11].Pos_y = 0x61;
    pP[0x12].Pos_x = -1;
    pP[0xF].Pos_z = 0;
    pP[0xF].Free[0] = 0;
    pP[0xF].Free[1] = 0;
    pP[0xF].Cdir_y = 0;
    pP[0xF].Be_flg |= 0x41;
    pP[0x10].Pos_z = 0;
    pP[0x10].Free[0] = 0;
    pP[0x10].Free[1] = 0;
    pP[0x10].Cdir_y = 0;
    pP[0x10].Be_flg |= 0x41;
    pP[0x11].Pos_z = 0;
    pP[0x11].Free[0] = 0;
    pP[0x11].Free[1] = 0;
    pP[0x11].Cdir_y = 0;
    pP[0x11].Be_flg |= 0x41;
    pP[0x12].Pos_y = 0x7F;
    pP[0x12].Pos_z = 0;
    pP[0x12].Free[0] = 0;
    pP[0x12].Free[1] = 0;
    pP[0x12].Cdir_y = 0;
    pP[0x12].Be_flg |= 0x41;
    pP[0x13].Be_flg = 1;
    pP[0x13].pSuper = (ULONG*)&pEm->pSin_parts_ptr[0xB].Workm;
    pRoot = pEm->pSin_parts_ptr;
    pP[0x13].Pos_x = 0x40;
    pP[0x13].Pos_y = 0x3C0;
    pP[0x13].Pos_z = 0;
    pP[0x13].Timer3 = 0xFF;
    pP[0x13].pOya_parts = (ULONG*)&pRoot->Pos_x;
}

VOID Select_ada_set(ENEMY_WORK* pEm)
{
    PARTS_W* pP; // base of the model parts array

    pEm->Atd[0].Ofs_y = -0x546;
    pP = pEm->pSin_parts_ptr;
    pEm->Atd[0].At_w = 0x15E;
    pEm->Atd[0].At_h = 0x546;
    pEm->Atd[0].At_d = 0x15E;
    pEm->Atd[0].W = 0x15E;
    pEm->Atd[0].D = 0x15E;

    pP[0xF].pSuper = (ULONG*)&pP->Workm;
    pP[0xF].Pos_x = 0x42;
    pP[0xF].Be_flg = 0;
    pP[0xF].pOya_parts = &pP->Be_flg;
    pP[0xF].Pos_y = -0x28E;
    pP[0xF].Pos_z = 0;
    pP[0xF].Cdir_x = 0;
    pP[0xF].Cdir_y = 0;
    pP[0xF].Cdir_z = 0;
    pP[0xF].Free[0] = 0;
    pP[0xF].Free[1] = 0;
}

VOID Select_pl_set(ENEMY_WORK* pEm, ULONG No)
{
    PARTS_W* pP; // base of the model parts array

    pP = pEm->pSin_parts_ptr;
    pEm->Neck_no = 8;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->pEnemy_ptr = (ULONG*)pEm;
    pEm->pEnemy_neck = (ULONG*)&pEm->Be_flg;
    pEm->Neck_flg = 0;

    pP[8].Free[2] = 0x60;
    pP[8].Free[3] = 0x60;
    pP[8].Free[4] = 0x200;
    pP[8].Free[0] = 0;
    pP[8].Free[1] = 0;
    pP[8].Free[5] = 0x138;

    if (pEm->Id == 0x01)
    {
        Select_claire_set(pEm);
    }
    if (pEm->Id == 0x0E)
    {
        Select_ada_set(pEm);
    }

    pEm->Pos_x = Select_pl_init[No].Pos_x;
    pEm->Pos_y = Select_pl_init[No].Pos_y;
    pEm->Pos_z = Select_pl_init[No].Pos_z;
    pEm->Cdir_x = Select_pl_init[No].Cdir_x;
    pEm->Cdir_y = Select_pl_init[No].Cdir_y;
    pEm->Cdir_z = Select_pl_init[No].Cdir_z;
    pEm->Routine_0 = (UCHAR)No;
    pEm->Routine_1 = 0;
    pEm->Routine_2 = 0;

    // Initial L_pl and L_spl for each model: 0x800 / 0x400 / 0 / 0xC00; unchanged for No > 3
    switch (No)
    {
    case 0:
        pEm->L_pl = 0x800;
        pEm->L_spl = 0x800;
        break;
    case 1:
        pEm->L_pl = 0x400;
        pEm->L_spl = 0x400;
        break;
    case 2:
        pEm->L_pl = 0;
        pEm->L_spl = 0;
        break;
    case 3:
        pEm->L_pl = 0xC00;
        pEm->L_spl = 0xC00;
        break;
    }

    pEm->Spd_y = 0;
    pEm->Fpos_y = Select_dir_fpos[1][No];
    *(UINT*)&pEm->Move_no = 0x0; // Move_no 0, Move_cnt 0, Hokan_flg 0, Mplay_flg 0
}

VOID Select_cursor_move(VOID)
{
    register SELECT_WORK* pSel = &Select_wk; // local alias for global Select_wk state
    SCHAR cVar;                              // new cursor index after stepping (signed so -1 wraps)

    if ((Select_wk.Flg & SELECT_FLG_ROTATING) == 0)
    {
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            pSel->Main_no = 3;
            Snd_se_stad(0x4060000, (VECTOR*)0);
            return;
        }

        if ((G.Padd1 & PAD_LEFT) != 0)
        {
            // Left is refused for cursor 1 with LOCK_CURSOR0, and for cursor 0 with LOCK_CURSOR3 (the right test is skipped too)
            if (((Select_wk.Cursor_no == 1) && ((Select_wk.Flg & SELECT_FLG_LOCK_CURSOR0) != 0)) || ((Select_wk.Cursor_no == 0) && ((Select_wk.Flg & SELECT_FLG_LOCK_CURSOR3) != 0)))
            {
                goto update_rot;
            }
            cVar = Select_wk.Cursor_no - 1;
            Select_wk.Cursor_no = cVar;
            if (cVar < 0)
            {
                Select_wk.Cursor_no = 3;
            }
            Select_pl_dir_set();
            Snd_se_stad(0x4040000, (VECTOR*)0);
        }

        // Right is refused for cursor 2 with LOCK_CURSOR3
        if (((G.Padd1 & PAD_RIGHT) != 0) && !((pSel->Cursor_no == 2) && ((pSel->Flg & SELECT_FLG_LOCK_CURSOR3) != 0)))
        {
            cVar = pSel->Cursor_no + 1;
            pSel->Cursor_no = cVar;
            if (cVar > 3)
            {
                pSel->Cursor_no = 0;
            }
            Select_pl_dir_set();
            Snd_se_stad(0x4040000, (VECTOR*)0);
        }
    }

update_rot:
    Select_pl_rot();
}

VOID Select_decide(VOID)
{
    ENEMY_WORK* pEm; // model of the selected character

    pEm = G.pEnemy[Select_wk.Cursor_no];
    if (Select_wk.Cursor_no != 0)
    {
        *(UINT*)&pEm->Move_no = 0x2; // Move_no 2, Move_cnt 0, Hokan_flg 0, Mplay_flg 0
        pEm->Routine_2 = 3;
    }
    else
    {
        *(UINT*)&pEm->Move_no = 0x1; // Move_no 1, Move_cnt 0, Hokan_flg 0, Mplay_flg 0
        pEm->Routine_2 = 1;
    }

    Fade_set(0x100, -0x400, 7, 1);
    while (Fade_status(0) == 0)
    {
        Select_pl_move();
        Select_pl_main();
        Select_moji_ctrl();
        Task_sleep(1);
    }
    Fade_set(0x200, 0xC00, 7, 1);
    Select_wk.Main_no = 4;
}

VOID Select_sprt_disp(VOID)
{
    register SELECT_WORK* pSel = &Select_wk; // local alias for global Select_wk state
    ULONG k;                                 // sprite slot index
    ULONG cb;                                // draw buffer index
    SPRT* pSp;                               // sprite packet of the current slot
    SPRT2* pPrim;                            // primitive pair (sprite + draw mode) of the current slot
    DR_MODE* pDr;                            // draw-mode packet of the current slot

    // Slots 0..7: grey sprites
    for (k = 0; k < 8; k++)
    {
        pPrim = &pSel->Prim[k];
        cb = G.Cbuf_id;
        pSp = &pPrim->Sp[cb];
        pDr = &pPrim->Dm[cb];
        pSp->r0 = pSp->g0 = pSp->b0 = 0x80;
        AddPrim(&G.Ot1[G.Cbuf_id][2], pSp);
        AddPrim(&G.Ot1[G.Cbuf_id][2], pDr);
    }

    // Slots 10,11: black sprites
    for (k = 10; k < 12; k++)
    {
        pPrim = &pSel->Prim[k];
        cb = G.Cbuf_id;
        pSp = &pPrim->Sp[cb];
        pDr = &pPrim->Dm[cb];
        pSp->r0 = pSp->g0 = pSp->b0 = 0;
        AddPrim(&G.Ot1[G.Cbuf_id][3], pSp);
        AddPrim(&G.Ot1[G.Cbuf_id][3], pDr);
    }

    // Cursor arrows, only while Main_no is 0..2; while the models rotate the blink is reset and no arrow is drawn
    if (Select_wk.Main_no <= 2)
    {
        if ((pSel->Flg & SELECT_FLG_ROTATING) != 0)
        {
            pSel->Blink_cnt = 0;
            pSel->Blink_dir = 0;
        }
        else
        {
            if (pSel->Blink_dir == 0)
            {
                pSel->Blink_cnt += 8;
                if (pSel->Blink_cnt == 0x80)
                {
                    pSel->Blink_dir = 1 - pSel->Blink_dir;
                }
            }
            else
            {
                pSel->Blink_cnt -= 8;
                if (pSel->Blink_cnt == 0)
                {
                    pSel->Blink_dir = 1 - pSel->Blink_dir;
                }
            }

            /* Slots 8,9: cursor arrows, skipped when that move is locked: slot 8 for cursor 1
               with LOCK_CURSOR0 and for cursor 0 with LOCK_CURSOR3, slot 9 for cursor 2 with LOCK_CURSOR3 */
            for (k = 8; k < 10; k++)
            {
                if (k == 8)
                {
                    if (Select_wk.Cursor_no == 1 && (pSel->Flg & SELECT_FLG_LOCK_CURSOR0))
                    {
                        continue;
                    }
                    if (Select_wk.Cursor_no == 0 && (pSel->Flg & SELECT_FLG_LOCK_CURSOR3))
                    {
                        continue;
                    }
                }
                else
                {
                    if (Select_wk.Cursor_no == 2 && (pSel->Flg & SELECT_FLG_LOCK_CURSOR3))
                    {
                        continue;
                    }
                }
                cb = G.Cbuf_id;
                pSp = &pSel->Prim[k].Sp[cb];
                pDr = &pSel->Prim[k].Dm[cb];
                pSp->r0 = pSp->g0 = pSp->b0 = pSel->Blink_cnt;
                pSp->x0 = Select_cur_x[pSel->Cursor_no][k - 8];
                SetSemiTrans(pSp, 1);
                SetDrawMode(pDr, 0, 0, GetTPage(1, 1, 0x280, 0x100), NULL);
                AddPrim(&G.Ot1[G.Cbuf_id][2], pSp);
                AddPrim(&G.Ot1[G.Cbuf_id][2], pDr);
            }
        }
    }

    Select_name_disp(pSel);
}

VOID Select_name_disp(SELECT_WORK* pSel)
{
    UCHAR* pIdx;  // Select_name_uv index of each name sprite for the current cursor (0xFF = unused slot)
    UCHAR k;      // sprite slot, 12..17
    ULONG cb;     // draw buffer index
    SPRT* pSp;    // sprite packet of the current slot
    DR_MODE* pDr; // draw-mode packet of the current slot

    pIdx = Select_name_idx[pSel->Cursor_no]; // Cursor_no is signed
    k = 12;
    do
    {
        if (pIdx[k - 12] != 0xFF)
        {
            cb = G.Cbuf_id;
            pSp = &pSel->Prim[k].Sp[cb];
            pDr = &pSel->Prim[k].Dm[cb];
            pSp->r0 = pSp->g0 = pSp->b0 = 0x80;
            pSp->w = Select_name_uv[pIdx[k - 12]].W;
            pSp->h = Select_name_uv[pIdx[k - 12]].H;
            pSp->u0 = Select_name_uv[pIdx[k - 12]].U;
            pSp->v0 = Select_name_uv[pIdx[k - 12]].V;
            AddPrim(&G.Ot1[G.Cbuf_id][1], pSp);
            AddPrim(&G.Ot1[G.Cbuf_id][1], pDr);
        }
        k++;
    } while (k < 0x12);
}

VOID Select_exit(VOID)
{
    Snd_bgm_fade_ON(0x1E, 0x18);
    Snd_sys_init2();

    G.Player.Id = Select_pl_init[Select_wk.Cursor_no].Id;

    Bg_set_mode(2, 0);
    Bg_set_mode(1, 0);
    Main.Scrl_type = 0;
    Task_signal(0);
    Task_exit();
}

VOID Select_ada_disp(ENEMY_WORK* pEm)
{
    MATRIX mtx1;     // world-screen matrix copy used as the rotation/translation
    MATRIX mtx2;     // light matrix copy
    PARTS_W* pP;     // root part of the Ada model
    ULONG cb;        // draw buffer index
    ULONG Cv;        // polygon colour passed to SortGT3_neo/SortGT4_neo
    ULONG D0;        // double-sided flag (Attribute bit 1)
    TMD_MEM* pTmd;   // TMD for the triangle packets
    TMD_MEM* pTmd2;  // TMD for the quad packets
    POLY_GT3* pPkt;  // triangle packet buffer for this draw buffer
    POLY_GT4* pPkt2; // quad packet buffer for this draw buffer

    SetColorMatrix(&COLORMATRIX);
    CompM(&GsWSMATRIX, &GsIDMATRIX, &mtx1);
    CompM(&LIGHTMATRIX, &GsIDMATRIX, &mtx2);
    SetRotMatrix(&mtx1);
    SetTransMatrix(&mtx1);
    SetLightMatrix(&mtx2);

    cb = G.Cbuf_id;
    pP = pEm->pSin_parts_ptr;
    pTmd = (TMD_MEM*)pP->pTmd;
    pPkt = (POLY_GT3*)(pP->pPacket + cb * 10);
    Cv = pP->Poly_rgb;
    D0 = (pP->Attribute & 2) >> 1;
    pPkt2 = (POLY_GT4*)(pP->pPacket2 + cb * 13);
    pTmd2 = (TMD_MEM*)pP->pTmd2;
    SortGT3_neo(pTmd, pPkt, Cv, D0);
    SortGT4_neo(pTmd2, pPkt2, Cv, D0);
}

VOID Select_ada_sort(ENEMY_WORK* pEm)
{
    MATRIX M; // unused, kept only so sp offsets line up
    PARTS_W* pH;   // root part of the Ada model
    MATRIX* m2_00; // world matrix of the root part
    MATRIX* m2;    // world matrix of part 1

    (VOID)M;
    pH = pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);

    m2_00 = &pH->Workm;
    CompM((MATRIX*)pEm->M, (MATRIX*)pH->M, m2_00);
    m2 = &pH[1].Workm;
    CompM(m2_00, (MATRIX*)pH[1].M, m2);
    CompM(m2, (MATRIX*)pH[2].M, &pH[2].Workm);
    CompM(m2, (MATRIX*)pH[5].M, &pH[5].Workm);
    CompM(m2_00, (MATRIX*)pH[9].M, &pH[9].Workm);
    CompM(m2_00, (MATRIX*)pH[0xC].M, &pH[0xC].Workm);

    MulJh(pEm, pH, &Aida_jh0_head);
    MulJh(pEm, pH, &Aida_jh1_head);
    MulJh(pEm, pH, &Aida_jh2_head);
    MulJh(pEm, pH, &Aida_jh4_head);
    MulJh(pEm, pH, &Aida_jh5_head);

    Select_ada_disp(pEm);
}

VOID Select_pl_sort(ENEMY_WORK* pEm)
{
    if (pEm->Id == 0x01)
    {
        Op_PartsSort05(pEm);
    }
    else if (pEm->Id == 0x0E)
    {
        Select_ada_sort(pEm);
    }
}

VOID Select_light_ctrl(ENEMY_WORK* pEm)
{
    SELECT_LIGHT* pLt; // light state of this model

    pLt = &Select_wk.Light[pEm->Routine_0];
    ((VOID (*)(ENEMY_WORK*, ULONG*))Select_light_proc_tbl[pLt->Wait])(pEm, (ULONG*)&pLt->Wait);

    pLt->X = (SHORT)pEm->Pos_x + 0x4B0;
    pLt->Y = (SHORT)pEm->Pos_y - 1000;
    pLt->Z = (SHORT)pEm->Pos_z;

    Select_light_calc(pEm->pSin_parts_ptr->Workm.t, pEm);

    SetColorMatrix(&Select_light_col[pEm->Routine_0]);
    LIGHTMATRIX = Select_light_mtx[pEm->Routine_0];
    COLORMATRIX = Select_light_col[pEm->Routine_0];
}

VOID Select_light_wait(ENEMY_WORK* pEm, ULONG* pLight)
{
    if ((ULONG)pEm->Routine_0 == Select_wk.Cursor_no)
    {
        *pLight = 1;
    }
}

VOID Select_light_up(ENEMY_WORK* pEm, SELECT_LIGHT* pLt)
{
    ULONG next; // next light state, written to Wait

    if ((ULONG)pEm->Routine_0 == Select_wk.Cursor_no)
    {
        if (pLt->R < 0xDD)
        {
            pLt->R += 0x14;
            pLt->G += 0x14;
            pLt->B += 0x14;
            return;
        }
        next = 2;
    }
    else
    {
        next = 3;
    }
    pLt->Wait = next;
}

VOID Select_light_on(ENEMY_WORK* pEm, ULONG* pLight)
{
    if ((ULONG)pEm->Routine_0 != Select_wk.Cursor_no)
    {
        *pLight = 3;
    }
}

VOID Select_light_down(ENEMY_WORK* pEm, SELECT_LIGHT* pLt)
{
    if ((ULONG)pEm->Routine_0 == Select_wk.Cursor_no)
    {
        pLt->Wait = 1;
    }
    else if (pLt->R != 0)
    {
        pLt->R -= 0x14;
        pLt->G -= 0x14;
        pLt->B -= 0x14;
    }
    else
    {
        pLt->Wait = 0;
    }
}

VOID Select_light_init(ENEMY_WORK* pEm)
{
    SELECT_LIGHT* pLt; // light state of this model

    pLt = &Select_wk.Light[pEm->Routine_0];

    pLt->On = 1;
    pLt->Wait = 0;
    pLt->Range = 8000;
    pLt->R = 0;
    pLt->G = 0;
    pLt->B = 0;
    pLt->X = (SHORT)Select_pl_init[pEm->Routine_0].Pos_x + 0x4B0;
    pLt->Y = (SHORT)Select_pl_init[pEm->Routine_0].Pos_y - 1000;
    pLt->Z = (SHORT)Select_pl_init[pEm->Routine_0].Pos_z;
}

VOID Select_light_calc(LONG* pPos, ENEMY_WORK* pEm)
{
    SELECT_LIGHT* pLt; // light state of this model
    VECTOR vec;        // direction from the light to the model (scaled down by 16)
    UCHAR col[4];      // light colour RGB after distance falloff
    LONG dist;         // horizontal distance from the light to the model
    LONG k;            // remaining light range after the distance falloff

    pLt = &Select_wk.Light[pEm->Routine_0];

    vec.vx = (pPos[0] - pLt->X) >> 4;
    vec.vy = (pPos[1] - pLt->Y) >> 4;
    vec.vz = (pPos[2] - pLt->Z) >> 4;
    dist = SquareRoot0(vec.vx * vec.vx + vec.vz * vec.vz);

    k = (LONG)(pLt->Range >> 4) - dist;
    if (k < 0)
    {
        k = 0;
    }

    // Range == 0 gives black; a Range of 1..15 makes the divisor zero and the divide check traps
    if (pLt->Range != 0)
    {
        col[0] = (UCHAR)(((LONG)pLt->R * k) / (LONG)(pLt->Range >> 4));
        col[1] = (UCHAR)(((LONG)pLt->G * k) / (LONG)(pLt->Range >> 4));
        col[2] = (UCHAR)(((LONG)pLt->B * k) / (LONG)(pLt->Range >> 4));
    }
    else
    {
        *(ULONG*)col = 0;
    }

    Select_light_set(pEm->Routine_0, &vec, col);
    SetBackColor(0x40, 0x40, 0x40);
}

VOID Select_light_set(ULONG No, VECTOR* pVec, UCHAR* pCol)
{
    SELECT_LIGHT* pLt; // light state of this model
    MATRIX* pMtx;      // light direction matrix being written
    MATRIX* pCl;       // light colour matrix being written
    VECTOR nrm;        // normalised light direction

    pLt = &Select_wk.Light[No];
    pMtx = &Select_light_mtx[No];
    pCl = &Select_light_col[No];
    VectorNormal(pVec, &nrm);

    pMtx->m[0][0] = nrm.vx * -pLt->On;
    pMtx->m[0][1] = nrm.vy * -pLt->On;
    pMtx->m[0][2] = nrm.vz * -pLt->On;

    pCl->m[0][0] = pCol[0] << 4;
    pCl->m[1][0] = pCol[1] << 4;
    pCl->m[2][0] = pCol[2] << 4;
}

VOID Select_pl_trans(ENEMY_WORK* pEm, PARTS_W* pParts, ULONG Be_flg, LONG* pPos)
{
    MATRIX M; // unused, kept only so sp offsets line up for the matching build
    VECTOR v; // unused, same reason
    UCHAR n;                           // parts left to process
    SELECT_VIEW* pView = &Select_view; // local alias for global Select_view camera

    (VOID)M;
    (VOID)v;
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    Set_view((LONG*)&pView->Eye, (LONG*)&pView->Ref);
    SetGeomOffset(0xA0, 0x78);
    SetGeomScreen(300);

    n = pEm->Parts_num;
    do
    {
        if ((pParts->Be_flg & 1) != 0)
        {
            do
            {
                do
                {
                    ko_joint_trans2(pEm, pParts, pParts->Be_flg, &pParts->Workm);
                } while (0);
            } while (0);
        }
        pParts++;
    } while (--n != 0);
}

VOID Select_pl_main(VOID)
{
    ULONG i;    // loop counter
    ENEMY_WORK* pEm; // current model, stepping through the four blocks

    // steps through the four consecutive ENEMY_WORK records starting at G.pEnemy[0]
    pEm = G.pEnemy[0];
    for (i = 0; i < 4; i++)
    {
        G.pEm = pEm;
        Select_light_ctrl(pEm);

        // G.Player takes the model's matrix, padding and position (0x20 bytes from M)
        G.Player.pSin_parts_ptr = pEm->pSin_parts_ptr;
        memcpy(G.Player.M, pEm->M, 0x20);

        Select_pl_sort(pEm);
        SetSpadStack();
        Select_pl_trans(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, &pEm->Pos_x);
        ResetSpadStack();
        pEm++;
    }

    Select_sprt_disp();
}

VOID Select_pl_move(VOID)
{
    ULONG i;    // loop counter
    ENEMY_WORK* pEm; // current model, stepping through the four blocks
    ULONG ret;       // Joint_move completion result
    UCHAR* pRt;      // points at the model Routine_2 state

    // walks the four models as one array from G.pEnemy[0] (Select_init allocates them together)
    pEm = G.pEnemy[0];
    for (i = 0; i < 4; pEm++, i++)
    {
        G.pEm = pEm;
        pRt = &pEm->Routine_2;

        switch (pEm->Id)
        {
        case 0:
            switch (*pRt)
            {
            case 0:
                // Move_no, Move_cnt, Hokan_flg, Mplay_flg cleared by one word store
                *(UINT*)&pEm->Move_no = 0;
                pEm->Timer0 = 0;
                *pRt = 1;
            case 1:
                ret = Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                if (ret != 0)
                {
                    // Move_no = 1, the other three bytes 0
                    *(UINT*)&pEm->Move_no = 1;
                    *pRt = 2;
                }
                break;
            case 2:
                Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                break;
            case 3:
                ret = Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                if (ret != 0)
                {
                    *pRt = 4;
                }
                break;
            case 4:
                // five states exist; state 4 leaves the model alone
                break;
            }
            break;
        case 1:
            switch (*pRt)
            {
            case 0:
                // Move_no, Move_cnt, Hokan_flg, Mplay_flg cleared by one word store
                *(UINT*)&pEm->Move_no = 0;
                pEm->Timer0 = 0;
                *pRt = 1;
            case 1:
                ret = Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                if (ret != 0)
                {
                    // Move_no = 1, the other three bytes 0
                    *(UINT*)&pEm->Move_no = 1;
                    *pRt = 2;
                }
                break;
            case 2:
                Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                break;
            case 3:
                ret = Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                if (ret != 0)
                {
                    *pRt = 4;
                }
                break;
            case 4:
                // five states exist; state 4 leaves the model alone
                break;
            }
            break;
        case 14:
            // Ada: state 0 moves the joints, state 1 moves until done, then latches state 2
            switch (*pRt)
            {
            case 0:
                Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                break;
            case 1:
                ret = Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                if (ret != 0)
                {
                    *pRt = 2;
                }
                break;
            case 2:
                // no action
                break;
            }
            break;
        case 11:
            switch (*pRt)
            {
            case 0:
                // Move_no, Move_cnt, Hokan_flg, Mplay_flg cleared by one word store
                *(UINT*)&pEm->Move_no = 0;
                pEm->Timer0 = 0;
                *pRt = 1;
            case 1:
                ret = Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                if (ret != 0)
                {
                    // Move_no = 1, the other three bytes 0
                    *(UINT*)&pEm->Move_no = 1;
                    *pRt = 2;
                }
                break;
            case 2:
                Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                break;
            case 3:
                ret = Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x200);
                if (ret != 0)
                {
                    *pRt = 4;
                }
                break;
            case 4:
                // five states exist; state 4 leaves the model alone
                break;
            }
            break;
        }
    }
}

VOID Select_fade_in(VOID)
{
    if (Fade_status(0) != 0)
    {
        Fade_set(0x200, 0, 7, 1);
        Select_wk.Main_no = 2;
    }
}

VOID Select_fade_out(VOID)
{
    if (Fade_status(0) != 0)
    {
        Fade_set(0x200, 0, 7, 1);
        Fade_adjust(0, 0x7FFF, 0xFFFFFF, NULL);
        Select_wk.Main_no = 5;
    }
}

VOID Select_pl_dir_set(VOID)
{
    ULONG i;    // loop counter
    ENEMY_WORK* pEm; // current model, stepping through the four blocks
    UCHAR* pFlg;     // points at Select_wk.Flg

    // walks the four models as one array from G.pEnemy[0] (Select_init allocates them together)
    pEm = G.pEnemy[0];
    for (i = 0; i < 4; i++, pEm++)
    {
        pEm->L_spl = Select_dir_L[Select_wk.Cursor_no][i];
        pEm->Fpos_y = Select_dir_fpos[Select_wk.Cursor_no][i];
        pEm->Spd_y = 0;
    }
    pFlg = &Select_wk.Flg;
    Select_wk.Moji_no = 0;
    *pFlg |= SELECT_FLG_ROTATING;
}

VOID Select_pl_rot(VOID)
{
    ULONG i;    // loop counter
    ENEMY_WORK* pEm; // current model, stepping through the four blocks
    UCHAR* pFlg; // points at Select_wk.Flg
    ULONG uVal;  // current L_pl angle
    SHORT sVal;  // current Cdir_y angle
    LONG d;      // Cdir_y distance to Fpos_y

    // The four models are consecutive ENEMY_WORK blocks (see Select_init)
    pEm = G.pEnemy[0];
    for (i = 0; i < 4; i++, pEm++)
    {
        // Turntable: L_pl is the current angle, L_spl the target angle
        if (pEm->L_pl == pEm->L_spl)
        {
            if (pEm->L_spl == 0x1000)
            {
                pEm->L_pl = 0;
                pEm->L_spl = 0;
            }
            pFlg = &Select_wk.Flg;
            *pFlg = *pFlg & ~SELECT_FLG_ROTATING;
        }
        else
        {
            if ((pEm->L_pl > 0xBFF) && (pEm->L_spl == 0))
            {
                pEm->L_spl = 0x1000;
            }
            if ((pEm->L_pl == 0) && (pEm->L_spl > 0xBFF))
            {
                pEm->L_pl = 0x1000;
            }
            uVal = pEm->L_pl;
            if (pEm->L_spl <= uVal)
            {
                pEm->L_pl = uVal - 0x40;
            }
            else
            {
                pEm->L_pl = uVal + 0x40;
            }
            pEm->Pos_x = (rsin(pEm->L_pl) * 0x8CA) >> 12;
            pEm->Pos_z = (rcos(pEm->L_pl) * 0x8CA) >> 12;
        }

        // Cdir_y eases towards Fpos_y
        sVal = pEm->Cdir_y;
        if (sVal == pEm->Fpos_y)
        {
            if (sVal == 0x1000)
            {
                pEm->Cdir_y = 0;
                pEm->Fpos_y = 0;
            }
            pEm->Spd_y = 0;
        }
        else
        {
            if ((pEm->Fpos_y == 0) && (sVal > 3000))
            {
                pEm->Fpos_y = 0x1000;
            }
            if ((pEm->Cdir_y == 0) && (pEm->Fpos_y > 3000))
            {
                pEm->Cdir_y = 0x1000;
            }
            if (pEm->Spd_y == 0)
            {
                d = (LONG)pEm->Fpos_y - (LONG)pEm->Cdir_y;
                if (d < 0)
                {
                    d += 0xF;
                }
                pEm->Spd_y = (SHORT)(d >> 4);
            }
            pEm->Cdir_y += pEm->Spd_y;
        }
    }
}

VOID Select_moji_set(ULONG* pDst, ULONG* pSrc)
{
    SELECT_MOJI_REC* pD; // destination record
    SELECT_MOJI_REC* pS; // source record

    pD = (SELECT_MOJI_REC*)pDst;
    pS = (SELECT_MOJI_REC*)pSrc;
    pD->Word0 = pS->Word0;
    pD->Word1 = pS->Word1;
    pD->Word2 = pS->Word2 + ((ULONG)GetClut(0, 0x1EF) << 16);
    // the fourth word is rebuilt from its four bytes (byte 0 in the low position)
    pDst[3] = pS->Ot + (pS->R << 8) + (pS->G << 16) + (pS->Vis << 24);
}

VOID Select_moji_dm_set(VOID)
{
    SELECT_MOJI* pM; // message window work
    LONG i;    // loop counter

    pM = Select_wk.pMoji;
    i = 8;
    do
    {
        i--;
        SetDrawMode((DR_MODE*)((UCHAR*)pM + sizeof(SELECT_MOJI) + G.Cbuf_id * 0x60 + i * 0xC), 0, 0, 0x9A, NULL);
        AddPrim(&G.Ot1[G.Cbuf_id][i], (UCHAR*)pM + sizeof(SELECT_MOJI) + G.Cbuf_id * 0x60 + i * 0xC);
    } while (i != 0);
}

VOID Select_moji_init(VOID)
{
    SELECT_MOJI* pM; // message window work
    ULONG i;    // loop counter

    pM = Select_wk.pMoji;
    Select_moji_clear();
    for (i = 0; i < 0x8D; i++)
    {
        Select_moji_set((ULONG*)&pM->Rec[i], Select_moji_tbl[i]);
    }
    pM->Blink = 0;
}

ULONG Select_moji_print(LONG Wait, UCHAR* pStr, ULONG* pEnd)
{
    register SELECT_MOJI* pM; // message window work
    UCHAR printed;            // set once a printable character was drawn this call

    pM = Select_wk.pMoji;
    if (*pEnd != 0)
    {
        return 0;
    }

    if (pM->pStr != pStr)
    {
        pM->pStr = pStr;
        pM->pCur = pStr;
        pM->Wait = 1;
    }
    if (--pM->Wait)
    {
        return 0;
    }

    pM->Wait = (UCHAR)Wait;
    printed = 0;

    while (*pM->pCur != 0)
    {
        switch (*pM->pCur)
        {
        case 93:
            // newline
            pM->Col = 0;
            pM->Row++;
            break;
        case 91:
            // "[ddd": three digit delay in decimal, then stop for this frame
            pM->Wait = (*++pM->pCur - 48) * 100;
            pM->Wait += (*++pM->pCur - 48) * 10;
            pM->Wait += *++pM->pCur - 48;
            pM->pCur++;
            return 0;
        case 124:
            // "|d": colour digit, two characters consumed
            pM->pCur++;
            pM->Color = *pM->pCur - 48;
            break;
        default:
            printed = 1;
            *((UCHAR*)pM + (SHORT)(pM->Row * 20 + 4) + pM->Col) = *pM->pCur;
            *((UCHAR*)pM + (SHORT)(pM->Row * 20 + 0x90) + pM->Col) = pM->Color;
            pM->Blink = 0x10;
            pM->Col++;
            break;
        }

        if (pM->Col >= 20)
        {
            pM->Col = 0;
            pM->Row++;
        }
        Snd_se_stad(0x4100000, (VECTOR*)0);

        pM->pCur++;
        if ((Wait != 0) && (printed != 0))
        {
            return 0;
        }
    }

    pM->pStr = NULL;
    *pEnd = 1;
    return 1;
}

VOID Select_moji_ctrl(VOID)
{
    SELECT_WORK* pWk; // local alias for global Select_wk state

    pWk = &Select_wk;
    switch (pWk->Moji_no)
    {
    case 0:
        Select_moji_init();
        Select_moji_end = 0;
        pWk->Moji_no = 1;
        break;
    case 1:
        Select_moji_print(1, Select_str[pWk->Cursor_no][0], &Select_moji_end);
        if (Select_moji_end == 0)
        {
            goto update_moji;
        }
        pWk->Moji_no = 2;
        break;
    case 2:
        Select_moji_print(1, Select_str[pWk->Cursor_no][1], &Select_moji_end);
        if (Select_moji_end == 0)
        {
            goto update_moji;
        }
        pWk->Moji_no = 3;
        break;
    case 3:
        Select_moji_print(1, Select_str[pWk->Cursor_no][2], &Select_moji_end);
        if (Select_moji_end == 0)
        {
            goto update_moji;
        }
        pWk->Moji_no = 4;
        break;
    case 4:
        Select_moji_print(1, Select_str[pWk->Cursor_no][3], &Select_moji_end);
        if (Select_moji_end == 0)
        {
            goto update_moji;
        }
        pWk->Moji_no = 5;
        break;
    case 5:
        Select_moji_print(1, Select_str[pWk->Cursor_no][4], &Select_moji_end);
        if (Select_moji_end == 0)
        {
            goto update_moji;
        }
        pWk->Moji_no = 6;
        break;
    case 6:
        Select_moji_print(1, Select_str[pWk->Cursor_no][5], &Select_moji_end);
        if (Select_moji_end == 0)
        {
            goto update_moji;
        }
        // scenarios 0 and 3 have no seventh line
        if ((pWk->Cursor_no == 3) || (pWk->Cursor_no == 0))
        {
            goto last_line;
        }
        pWk->Moji_no = 7;
        break;
    case 7:
        Select_moji_print(1, Select_str[pWk->Cursor_no][6], &Select_moji_end);
        if (Select_moji_end == 0)
        {
            goto update_moji;
        }
last_line:
        pWk->Moji_no = 8;
        break;
    case 8:
        break;
    }
    if (Select_moji_end != 0)
    {
        Select_moji_end = 0;
    }

update_moji:
    Select_moji_update(1);
    Select_moji_trans(0x8D);
}

VOID Select_moji_clear(VOID)
{
    SELECT_MOJI* pM; // message window work
    UCHAR* pText;    // cursor into the text buffer
    UCHAR* pAttr;    // cursor into the attribute (colour) buffer
    ULONG k;    // loop counter

    pM = Select_wk.pMoji;
    pText = pM->Text;
    pAttr = pM->Attr;
    for (k = 0; k < 0x8C; k++)
    {
        *pText++ = 0x20;
        *pAttr++ = 0;
    }
    pM->Color = 0;
    pM->Row = 0;
    pM->Col = 0;
}

VOID Select_moji_update(LONG Disp)
{
    register SELECT_MOJI* pM;       // message window work
    register SELECT_MOJI_REC* pRec; // walks the glyph records
    register SELECT_MOJI_REC* pEnd; // end of the glyph record walk
    register UCHAR* pText;          // walks the text characters
    USHORT Uv;                      // glyph UV word built from the character code

    pM = Select_wk.pMoji;

    /* Records 1..140 are the text characters (Text[k] -> Rec[k + 1]); the record of a space is left as it
       is, and Attr is not read. GetClut is called inside the loop, once per drawn character. The loop
       compares the visible-flag address (Rec + 15) against Rec[141] + 15 */
    pText = pM->Text;
    pEnd = &pM->Rec[141];
    pRec = &pM->Rec[1];
    do
    {
        if (*pText != 0x20)
        {
            Uv = *pText - 0x20;
            Uv = ((Uv / 32) * 0xA00) | ((Uv % 32) << 3);
            pRec->Word1 = 0xA0008;
            pRec->Word2 = Uv + ((ULONG)GetClut(0, 0x1EF) << 16);
            pRec->Vis = (UCHAR)Disp;
        }
        pRec++;
        pText++;
    } while (&pRec->Vis < &pEnd->Vis);

    // Record 0 is the blinking cursor: x and y halfwords of Word0, clut halfword of Word2
    ((USHORT*)&pM->Rec[0].Word2)[1] = 0x7BC0;
    ((USHORT*)&pM->Rec[0].Word0)[0] = pM->Col * 8 + 0xE;
    ((USHORT*)&pM->Rec[0].Word0)[1] = pM->Row * 10 + 0xA0;
    pM->Blink = (pM->Blink + 1) & 0x1F;
    if (Disp != 0)
    {
        // the volatile read of Blink is not folded into the value just stored
        pM->Rec[0].Vis = *(volatile UCHAR*)&pM->Blink & 0x10;
    }
    else
    {
        pM->Rec[0].Vis = 0;
    }
}

VOID Select_moji_trans(LONG Num)
{
    SELECT_MOJI* pM;     // message window work
    SELECT_MOJI_REC* pR; // walks the glyph records
    ULONG* pW;           // walks the record Word0 (x/y) fields
    ULONG* pEnd;         // end of the record Word0 walk
    SPRT* pSp;           // next SPRT packet to fill
    ULONG ofs;           // byte offset of this draw buffer packets inside the work

    pM = Select_wk.pMoji;
    // the buffer offset is computed before adding the work address
    ofs = G.Cbuf_id * 0xB04 + 0xAB8;
    pSp = (SPRT*)((UCHAR*)pM + ofs);
    pR = &pM->Rec[0];
    pW = &pM->Rec[0].Word0;
    pEnd = pW + Num * 4;

    do
    {
        if (pR->Vis != 0)
        {
            *(ULONG*)pSp = 0x04000000;
            *(ULONG*)&pSp->r0 = ((ULONG)pR->R << 24) + 0x64000000 + (ULONG)pR->G + ((ULONG)pR->G << 8) + ((ULONG)pR->G << 16);
            *(ULONG*)&pSp->x0 = *pW;
            *(ULONG*)&pSp->w = pR->Word1;
            *(ULONG*)&pSp->u0 = pR->Word2;
            AddPrim(&G.Ot1[G.Cbuf_id][pR->Ot], pSp);
            pSp++;
        }
        pW += 4;
        pR++;
    } while (pW < pEnd);

    Select_moji_dm_set();
}
