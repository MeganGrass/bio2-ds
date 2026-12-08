/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\ITEM_MIX.H
 */

#ifndef _ITEM_MIX_H_
#define _ITEM_MIX_H_

#include "DEF\ITEM.H"

// no item
ITEM_MIX_DATA Mix_nodata =
{
    ITEM_00, ITEM_MIX_NONE,        ITEM_00, 0x00         // 0 // no item
};

// Hand Gun (ITEM_02, ITEM_03, ITEM_19), C. Hand Gun (ITEM_04)
ITEM_MIX_DATA Mix_beretta[2] =
{
    { ITEM_20, ITEM_MIX_ADD_MAIN,  ITEM_02,   -1 },      // 0 // H. Gun Bullets
    { ITEM_32, ITEM_MIX_CREATE,    ITEM_04, 0x00 }       // 1 // H. Gun Parts
};

// Magnum
ITEM_MIX_DATA Mix_magnam[2] =
{
    { ITEM_22, ITEM_MIX_ADD_MAIN,  ITEM_05,   -1 },      // 0 // M. Bullets
    { ITEM_33, ITEM_MIX_CREATE,    ITEM_06, 0x01 }       // 1 // Magnum Parts
};

// Shotgun
ITEM_MIX_DATA Mix_shotgun[2] =
{
    { ITEM_21, ITEM_MIX_ADD_MAIN,  ITEM_07,   -1 },      // 0 // Shotgun Shells
    { ITEM_34, ITEM_MIX_CREATE,    ITEM_08, 0x02 }       // 1 // Shotgun Parts
};

// S. Machine Gun
ITEM_MIX_DATA Mix_machinegun =
{
    ITEM_27, ITEM_MIX_ADD_MAIN,    ITEM_15,   -1         // 0 // M.G. Bullets
};

// Flamethrower
ITEM_MIX_DATA Mix_fire =
{
    ITEM_23, ITEM_MIX_ADD_MAIN,    ITEM_16,   -1         // 0 // Fuel
};

// Bow Gun
ITEM_MIX_DATA Mix_bowgun =
{
    ITEM_29, ITEM_MIX_ADD_MAIN,    ITEM_12,   -1         // 0 // Bow Gun Bolts
};

// G. Launcher (ITEM_09)
ITEM_MIX_DATA Mix_g_n[3] =
{
    { ITEM_24, ITEM_MIX_ADD_MAIN,  ITEM_09,   -1 },      // 0 // G. Rounds
    { ITEM_25, ITEM_MIX_LOAD_MAIN, ITEM_09, 0x03 },      // 1 // Flame Rounds
    { ITEM_26, ITEM_MIX_LOAD_MAIN, ITEM_09, 0x03 }       // 2 // Acid Rounds
};

// G. Launcher (ITEM_10)
ITEM_MIX_DATA Mix_g_f[3] =
{
    { ITEM_25, ITEM_MIX_ADD_MAIN,  ITEM_10,   -1 },      // 0 // Flame Rounds
    { ITEM_24, ITEM_MIX_LOAD_MAIN, ITEM_10, 0x04 },      // 1 // G. Rounds
    { ITEM_26, ITEM_MIX_LOAD_MAIN, ITEM_10, 0x04 }       // 2 // Acid Rounds
};

// G. Launcher (ITEM_11)
ITEM_MIX_DATA Mix_g_a[3] =
{
    { ITEM_26, ITEM_MIX_ADD_MAIN,  ITEM_11,   -1 },      // 0 // Acid Rounds
    { ITEM_24, ITEM_MIX_LOAD_MAIN, ITEM_11, 0x05 },      // 1 // G. Rounds
    { ITEM_25, ITEM_MIX_LOAD_MAIN, ITEM_11, 0x05 }       // 2 // Flame Rounds
};

// Spark Shot
ITEM_MIX_DATA Mix_spark =
{
    ITEM_28, ITEM_MIX_ADD_MAIN,    ITEM_14,   -1         // 0 // S. Shot Bullets
};

// H. Gun Bullets
ITEM_MIX_DATA Mix_bullet[6] =
{
    { ITEM_02, ITEM_MIX_ADD_SUB,   ITEM_02,   -1 },      // 0 // Hand Gun
    { ITEM_03, ITEM_MIX_ADD_SUB,   ITEM_03,   -1 },      // 1 // Hand Gun
    { ITEM_04, ITEM_MIX_ADD_SUB,   ITEM_04,   -1 },      // 2 // C. Hand Gun
    { ITEM_13, ITEM_MIX_ADD_SUB,   ITEM_13,   -1 },      // 3 // Colt S.A.A.
    { ITEM_19, ITEM_MIX_ADD_SUB,   ITEM_19,   -1 },      // 4 // Hand Gun
    { ITEM_20, ITEM_MIX_ADD_MAIN,  ITEM_20,   -1 }       // 5 // H. Gun Bullets
};

// M.G. Bullets
ITEM_MIX_DATA Mix_dot380[2] =
{
    { ITEM_15, ITEM_MIX_ADD_SUB,   ITEM_15,   -1 },      // 0 // S. Machine Gun
    { ITEM_27, ITEM_MIX_ADD_MAIN,  ITEM_27,   -1 }       // 1 // M.G. Bullets
};

// Shotgun Shells
ITEM_MIX_DATA Mix_shot_dan[3] =
{
    { ITEM_07, ITEM_MIX_ADD_SUB,   ITEM_07,   -1 },      // 0 // Shotgun
    { ITEM_08, ITEM_MIX_ADD_SUB,   ITEM_08,   -1 },      // 1 // C. Shotgun
    { ITEM_21, ITEM_MIX_ADD_MAIN,  ITEM_21,   -1 }       // 2 // Shotgun Shells
};

// Bow Gun Bolts
ITEM_MIX_DATA Mix_arrow[2] =
{
    { ITEM_12, ITEM_MIX_ADD_SUB,   ITEM_12,   -1 },      // 0 // Bow Gun
    { ITEM_29, ITEM_MIX_ADD_MAIN,  ITEM_29,   -1 }       // 1 // Bow Gun Bolts
};

// M. Bullets
ITEM_MIX_DATA Mix_mag_dan[3] =
{
    { ITEM_05, ITEM_MIX_ADD_SUB,   ITEM_05,   -1 },      // 0 // Magnum
    { ITEM_06, ITEM_MIX_ADD_SUB,   ITEM_06,   -1 },      // 1 // C. Magnum
    { ITEM_22, ITEM_MIX_ADD_MAIN,  ITEM_22,   -1 }       // 2 // M. Bullets
};

// Fuel
ITEM_MIX_DATA Mix_nen[2] =
{
    { ITEM_16, ITEM_MIX_ADD_SUB,   ITEM_16,   -1 },      // 0 // Flamethrower
    { ITEM_23, ITEM_MIX_ADD_MAIN,  ITEM_23,   -1 }       // 1 // Fuel
};

// S. Shot Bullets
ITEM_MIX_DATA Mix_battley[2] =
{
    { ITEM_14, ITEM_MIX_ADD_SUB,   ITEM_14,   -1 },      // 0 // Spark Shot
    { ITEM_28, ITEM_MIX_ADD_MAIN,  ITEM_28,   -1 }       // 1 // S. Shot Bullets
};

// G. Rounds
ITEM_MIX_DATA Mix_g_normal[4] =
{
    { ITEM_09, ITEM_MIX_ADD_SUB,   ITEM_09,   -1 },      // 0 // G. Launcher
    { ITEM_10, ITEM_MIX_LOAD_SUB,  ITEM_09, 0x04 },      // 1 // G. Launcher
    { ITEM_11, ITEM_MIX_LOAD_SUB,  ITEM_09, 0x05 },      // 2 // G. Launcher
    { ITEM_24, ITEM_MIX_ADD_MAIN,  ITEM_24,   -1 }       // 3 // G. Rounds
};

// Flame Rounds
ITEM_MIX_DATA Mix_g_fire[4] =
{
    { ITEM_10, ITEM_MIX_ADD_SUB,   ITEM_10,   -1 },      // 0 // G. Launcher
    { ITEM_09, ITEM_MIX_LOAD_SUB,  ITEM_10, 0x03 },      // 1 // G. Launcher
    { ITEM_11, ITEM_MIX_LOAD_SUB,  ITEM_10, 0x05 },      // 2 // G. Launcher
    { ITEM_25, ITEM_MIX_ADD_MAIN,  ITEM_25,   -1 }       // 3 // Flame Rounds
};

// Acid Rounds
ITEM_MIX_DATA Mix_g_acid[4] =
{
    { ITEM_11, ITEM_MIX_ADD_SUB,   ITEM_11,   -1 },      // 0 // G. Launcher
    { ITEM_09, ITEM_MIX_LOAD_SUB,  ITEM_11, 0x03 },      // 1 // G. Launcher
    { ITEM_10, ITEM_MIX_LOAD_SUB,  ITEM_11, 0x04 },      // 2 // G. Launcher
    { ITEM_26, ITEM_MIX_ADD_MAIN,  ITEM_26,   -1 }       // 3 // Acid Rounds
};

// Ink Ribbon
ITEM_MIX_DATA Mix_ink_ribbon =
{
    ITEM_30, ITEM_MIX_ADD_MAIN,    ITEM_30,   -1         // 0 // Ink Ribbon
};

// H. Gun Parts
ITEM_MIX_DATA Mix_parts_a =
{
    ITEM_02, ITEM_MIX_CREATE,      ITEM_04, 0x00         // 0 // Hand Gun
};

// Magnum Parts
ITEM_MIX_DATA Mix_parts_b =
{
    ITEM_05, ITEM_MIX_CREATE,      ITEM_06, 0x01         // 0 // Magnum
};

// Shotgun Parts
ITEM_MIX_DATA Mix_parts_c =
{
    ITEM_07, ITEM_MIX_CREATE,      ITEM_08, 0x02         // 0 // Shotgun
};

// Antivirus bomb  // unused, would create Flame Rounds from G. Rounds
ITEM_MIX_DATA Mix_m_a =
{
    ITEM_24, ITEM_MIX_CONV_SUB,    ITEM_25, 0x04         // 0 // G. Rounds
};

// Chemical AC-W24  // unused, would create Acid Rounds from G. Rounds
ITEM_MIX_DATA Mix_m_b =
{
    ITEM_24, ITEM_MIX_CONV_SUB,    ITEM_26, 0x05         // 0 // G. Rounds
};

// Green Herb
ITEM_MIX_DATA Mix_g[5] =
{
    { ITEM_39, ITEM_MIX_HERB,      ITEM_42, 0x08 },      // 0 // Red Herb
    { ITEM_38, ITEM_MIX_HERB,      ITEM_41, 0x09 },      // 1 // Green Herb
    { ITEM_40, ITEM_MIX_HERB,      ITEM_43, 0x0A },      // 2 // Blue Herb
    { ITEM_41, ITEM_MIX_HERB,      ITEM_44, 0x0B },      // 3 // Mixed Herb
    { ITEM_43, ITEM_MIX_HERB,      ITEM_45, 0x0C }       // 4 // Mixed Herb
};

// Red Herb
ITEM_MIX_DATA Mix_r[2] =
{
    { ITEM_38, ITEM_MIX_HERB,      ITEM_42, 0x08 },      // 0 // Green Herb
    { ITEM_43, ITEM_MIX_HERB,      ITEM_46, 0x0D }       // 1 // Mixed Herb
};

// Blue Herb
ITEM_MIX_DATA Mix_b[3] =
{
    { ITEM_38, ITEM_MIX_HERB,      ITEM_43, 0x0A },      // 0 // Green Herb
    { ITEM_42, ITEM_MIX_HERB,      ITEM_46, 0x0D },      // 1 // Mixed Herb
    { ITEM_41, ITEM_MIX_HERB,      ITEM_45, 0x0C }       // 2 // Mixed Herb
};

// Mixed Herb (ITEM_42)
ITEM_MIX_DATA Mix_gr =
{
    ITEM_40, ITEM_MIX_HERB,        ITEM_46, 0x0D         // 0 // Blue Herb
};

// Mixed Herb (ITEM_41)
ITEM_MIX_DATA Mix_gg[2] =
{
    { ITEM_40, ITEM_MIX_HERB,      ITEM_45, 0x0C },      // 0 // Blue Herb
    { ITEM_38, ITEM_MIX_HERB,      ITEM_44, 0x0B }       // 1 // Green Herb
};

// Mixed Herb (ITEM_43)
ITEM_MIX_DATA Mix_gb[2] =
{
    { ITEM_39, ITEM_MIX_HERB,      ITEM_46, 0x0D },      // 0 // Red Herb
    { ITEM_38, ITEM_MIX_HERB,      ITEM_45, 0x0C }       // 1 // Green Herb
};

// Plastic Bomb
ITEM_MIX_DATA Mix_p_bomb =
{
    ITEM_64, ITEM_MIX_CREATE,      ITEM_66, 0x06         // 0 // Detonator
};

// Detonator
ITEM_MIX_DATA Mix_fuse =
{
    ITEM_65, ITEM_MIX_CREATE,      ITEM_66, 0x06         // 0 // Plastic Bomb
};

// Blue Stone (ITEM_56)
ITEM_MIX_DATA Mix_Jaguar_a =
{
    ITEM_57, ITEM_MIX_CREATE,      ITEM_55, 0x07         // 0 // Blue Stone
};

// Blue Stone (ITEM_57)
ITEM_MIX_DATA Mix_Jaguar_b =
{
    ITEM_56, ITEM_MIX_CREATE,      ITEM_55, 0x07         // 0 // Blue Stone
};

// max item count, alternate name flag, number print mode, count of mix entries, pointer to the mix table(s); the row comments are the item names of en-us MSG_NAMELIST.TXT
ITEM_DATA Item_data_tbl[101] =
{
    {   0, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //   0 // no item
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //   1 // Knife
    {  18, ITEM_ALT_00, ITEM_CNT_GRAY,                  2, Mix_beretta     },   //   2 // Hand Gun
    {  13, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_beretta     },   //   3 // Hand Gun
    {  18, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_beretta     },   //   4 // C. Hand Gun
    {   8, ITEM_ALT_00, ITEM_CNT_GRAY,                  2, Mix_magnam      },   //   5 // Magnum
    {   8, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_magnam      },   //   6 // C. Magnum
    {   5, ITEM_ALT_00, ITEM_CNT_GRAY,                  2, Mix_shotgun     },   //   7 // Shotgun
    {   7, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_shotgun     },   //   8 // C. Shotgun
    { 250, ITEM_ALT_00, ITEM_CNT_GREEN,                 3, Mix_g_n         },   //   9 // G. Launcher
    { 250, ITEM_ALT_00, ITEM_CNT_RED,                   3, Mix_g_f         },   //  10 // G. Launcher
    { 250, ITEM_ALT_00, ITEM_CNT_YELLOW,                3, Mix_g_a         },   //  11 // G. Launcher
    {  18, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, &Mix_bowgun     },   //  12 // Bow Gun
    {   6, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_beretta     },   //  13 // Colt S.A.A.
    { 100, ITEM_ALT_00, ITEM_CNT_GRAY | ITEM_CNT_PERC,  1, &Mix_spark      },   //  14 // Spark Shot
    { 100, ITEM_ALT_00, ITEM_CNT_GRAY | ITEM_CNT_PERC,  1, &Mix_machinegun },   //  15 // S. Machine Gun
    { 100, ITEM_ALT_00, ITEM_CNT_RED | ITEM_CNT_PERC,   1, &Mix_fire       },   //  16 // Flamethrower
    {   4, ITEM_ALT_00, ITEM_CNT_GRAY,                  0, &Mix_nodata     },   //  17 // R. Launcher
    { 100, ITEM_ALT_00, ITEM_CNT_GRAY | ITEM_CNT_PERC,  0, &Mix_nodata     },   //  18 // Gatling Gun
    {  15, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_beretta     },   //  19 // Hand Gun
    { 250, ITEM_ALT_00, ITEM_CNT_GREEN,                 6, Mix_bullet      },   //  20 // H. Gun Bullets
    { 250, ITEM_ALT_00, ITEM_CNT_GREEN,                 3, Mix_shot_dan    },   //  21 // Shotgun Shells
    { 250, ITEM_ALT_00, ITEM_CNT_GREEN,                 3, Mix_mag_dan     },   //  22 // M. Bullets
    { 100, ITEM_ALT_00, ITEM_CNT_RED | ITEM_CNT_PERC,   2, Mix_nen         },   //  23 // Fuel
    { 250, ITEM_ALT_00, ITEM_CNT_GREEN,                 4, Mix_g_normal    },   //  24 // G. Rounds
    { 250, ITEM_ALT_00, ITEM_CNT_RED,                   4, Mix_g_fire      },   //  25 // Flame Rounds
    { 250, ITEM_ALT_00, ITEM_CNT_YELLOW,                4, Mix_g_acid      },   //  26 // Acid Rounds
    { 100, ITEM_ALT_00, ITEM_CNT_GREEN | ITEM_CNT_PERC, 2, Mix_dot380      },   //  27 // M.G. Bullets
    { 100, ITEM_ALT_00, ITEM_CNT_GREEN | ITEM_CNT_PERC, 2, Mix_battley     },   //  28 // S. Shot Bullets
    { 240, ITEM_ALT_00, ITEM_CNT_GREEN,                 2, Mix_arrow       },   //  29 // Bow Gun Bolts
    { 250, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, &Mix_ink_ribbon },   //  30 // Ink Ribbon
    { 250, ITEM_ALT_00, ITEM_CNT_GRAY,                  0, &Mix_nodata     },   //  31 // Small Key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_parts_a    },   //  32 // H. Gun Parts
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_parts_b    },   //  33 // Magnum Parts
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_parts_c    },   //  34 // Shotgun Parts
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  35 // F. Aid Spray
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  36 // Antivirus bomb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  37 // Chemical AC-W24
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  5, Mix_g           },   //  38 // Green Herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  2, Mix_r           },   //  39 // Red Herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  3, Mix_b           },   //  40 // Blue Herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  2, Mix_gg          },   //  41 // Mixed Herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_gr         },   //  42 // Mixed Herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  2, Mix_gb          },   //  43 // Mixed Herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  44 // Mixed Herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  45 // Mixed Herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  46 // Mixed Herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  47 // Lighter
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  48 // Lockpick
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  49 // Picture
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  50 // Valve Handle
    {   1, ITEM_ALT_51, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  51 // Red Jewel
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  52 // Red Card Key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  53 // Blue Card Key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  54 // Serpent Stone
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  55 // Jaguar Stone
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_Jaguar_a   },   //  56 // Blue Stone
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_Jaguar_b   },   //  57 // Blue Stone
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  58 // Eagle Stone
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  59 // Bishop Plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  60 // Rook Plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  61 // Knight Plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  62 // King Plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  63 // W. Box Key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_fuse       },   //  64 // Detonator
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_p_bomb     },   //  65 // Plastic Bomb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  66 // Bomb & Det.
    {   1, ITEM_ALT_67, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  67 // Crank
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  68 // Film
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  69 // Film
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  70 // Film
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  71 // Unicorn Medal
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  72 // Eagle Medal
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  73 // Wolf Medal
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  74 // G. Cogwheel
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  75 // Manhole Opener
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  76 // Main Fuse
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  77 // Fuse Case
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  78 // Vaccine
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  79 // Vaccine Cart.
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  80 // Film
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  81 // Base Vaccine
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  82 // G-virus
    {   1, ITEM_ALT_83, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  83 // Special Key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  84 // Joint S Plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  85 // Joint N Plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  86 // Cord
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  87 // Picture
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  88 // Cabin Key
    {   1, ITEM_ALT_89, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  89 // Precinct Key
    {   1, ITEM_ALT_90, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  90 // Precinct Key
    {   1, ITEM_ALT_91, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  91 // Precinct Key
    {   1, ITEM_ALT_92, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  92 // Precinct Key
    {   1, ITEM_ALT_93, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  93 // C. Panel Key
    {   1, ITEM_ALT_94, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  94 // C. Panel Key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  95 // P. Room Key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  96 // MO disk
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  97 // Lab Card Key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  98 // Master Key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  99 // Platform Key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     }    // 100 // no item
};

#endif      // _ITEM_MIX_H_
