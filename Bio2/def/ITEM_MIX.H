/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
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

// handgun (h&k, browning, custom h&k, barretta)
ITEM_MIX_DATA Mix_beretta[2] =
{
    { ITEM_20, ITEM_MIX_ADD_MAIN,  ITEM_02,   -1 },      // 0 // handgun ammo
    { ITEM_32, ITEM_MIX_CREATE,    ITEM_04, 0x00 }       // 1 // handgun parts
};

// magnum
ITEM_MIX_DATA Mix_magnam[2] =
{
    { ITEM_22, ITEM_MIX_ADD_MAIN,  ITEM_05,   -1 },      // 0 // magnum ammo
    { ITEM_33, ITEM_MIX_CREATE,    ITEM_06, 0x01 }       // 1 // magnum parts
};

// shotgun
ITEM_MIX_DATA Mix_shotgun[2] =
{
    { ITEM_21, ITEM_MIX_ADD_MAIN,  ITEM_07,   -1 },      // 0 // shotgun ammo
    { ITEM_34, ITEM_MIX_CREATE,    ITEM_08, 0x02 }       // 1 // shotgun parts
};

// sub machine gun
ITEM_MIX_DATA Mix_machinegun =
{
    ITEM_27, ITEM_MIX_ADD_MAIN,    ITEM_15,   -1         // 0 // sub machine gun ammo
};

// flamethrower
ITEM_MIX_DATA Mix_fire =
{
    ITEM_23, ITEM_MIX_ADD_MAIN,    ITEM_16,   -1         // 0 // fuel cannister
};

// crossbow
ITEM_MIX_DATA Mix_bowgun =
{
    ITEM_29, ITEM_MIX_ADD_MAIN,    ITEM_12,   -1         // 0 // crossbow ammo
};

// grenade launcher (explosive)
ITEM_MIX_DATA Mix_g_n[3] =
{
    { ITEM_24, ITEM_MIX_ADD_MAIN,  ITEM_09,   -1 },      // 0 // grenade (explosive)
    { ITEM_25, ITEM_MIX_LOAD_MAIN, ITEM_09, 0x03 },      // 1 // grenade (fire)
    { ITEM_26, ITEM_MIX_LOAD_MAIN, ITEM_09, 0x03 }       // 2 // grenade (acid)
};

// grenade launcher (fire)
ITEM_MIX_DATA Mix_g_f[3] =
{
    { ITEM_25, ITEM_MIX_ADD_MAIN,  ITEM_10,   -1 },      // 0 // grenade (fire)
    { ITEM_24, ITEM_MIX_LOAD_MAIN, ITEM_10, 0x04 },      // 1 // grenade (explosive)
    { ITEM_26, ITEM_MIX_LOAD_MAIN, ITEM_10, 0x04 }       // 2 // grenade (acid)
};

// grenade launcher (acid)
ITEM_MIX_DATA Mix_g_a[3] =
{
    { ITEM_26, ITEM_MIX_ADD_MAIN,  ITEM_11,   -1 },      // 0 // grenade (acid)
    { ITEM_24, ITEM_MIX_LOAD_MAIN, ITEM_11, 0x05 },      // 1 // grenade (explosive)
    { ITEM_25, ITEM_MIX_LOAD_MAIN, ITEM_11, 0x05 }       // 2 // grenade (fire)
};

// spark shot
ITEM_MIX_DATA Mix_spark =
{
    ITEM_28, ITEM_MIX_ADD_MAIN,    ITEM_14,   -1         // 0 // spark shot battery
};

// handgun ammo
ITEM_MIX_DATA Mix_bullet[6] =
{
    { ITEM_02, ITEM_MIX_ADD_SUB,   ITEM_02,   -1 },      // 0 // handgun (h&k)
    { ITEM_03, ITEM_MIX_ADD_SUB,   ITEM_03,   -1 },      // 1 // handgun (browning)
    { ITEM_04, ITEM_MIX_ADD_SUB,   ITEM_04,   -1 },      // 2 // handgun (custom)
    { ITEM_13, ITEM_MIX_ADD_SUB,   ITEM_13,   -1 },      // 3 // colt s.a.a.
    { ITEM_19, ITEM_MIX_ADD_SUB,   ITEM_19,   -1 },      // 4 // handgun (barretta)
    { ITEM_20, ITEM_MIX_ADD_MAIN,  ITEM_20,   -1 }       // 5 // handgun ammo
};

// sub machine gun ammo
ITEM_MIX_DATA Mix_dot380[2] =
{
    { ITEM_15, ITEM_MIX_ADD_SUB,   ITEM_15,   -1 },      // 0 // sub machine gun
    { ITEM_27, ITEM_MIX_ADD_MAIN,  ITEM_27,   -1 }       // 1 // sub machine gun ammo
};

// shotgun ammo
ITEM_MIX_DATA Mix_shot_dan[3] =
{
    { ITEM_07, ITEM_MIX_ADD_SUB,   ITEM_07,   -1 },      // 0 // shotgun
    { ITEM_08, ITEM_MIX_ADD_SUB,   ITEM_08,   -1 },      // 1 // shotgun (custom)
    { ITEM_21, ITEM_MIX_ADD_MAIN,  ITEM_21,   -1 }       // 2 // shotgun ammo
};

// crossbow ammo
ITEM_MIX_DATA Mix_arrow[2] =
{
    { ITEM_12, ITEM_MIX_ADD_SUB,   ITEM_12,   -1 },      // 0 // crossbow
    { ITEM_29, ITEM_MIX_ADD_MAIN,  ITEM_29,   -1 }       // 1 // crossbow ammo
};

// magnum ammo
ITEM_MIX_DATA Mix_mag_dan[3] =
{
    { ITEM_05, ITEM_MIX_ADD_SUB,   ITEM_05,   -1 },      // 0 // magnum
    { ITEM_06, ITEM_MIX_ADD_SUB,   ITEM_06,   -1 },      // 1 // magnum (custom)
    { ITEM_22, ITEM_MIX_ADD_MAIN,  ITEM_22,   -1 }       // 2 // magnum ammo
};

// fuel cannister
ITEM_MIX_DATA Mix_nen[2] =
{
    { ITEM_16, ITEM_MIX_ADD_SUB,   ITEM_16,   -1 },      // 0 // flamethrower
    { ITEM_23, ITEM_MIX_ADD_MAIN,  ITEM_23,   -1 }       // 1 // fuel cannister
};

// spark shot battery
ITEM_MIX_DATA Mix_battley[2] =
{
    { ITEM_14, ITEM_MIX_ADD_SUB,   ITEM_14,   -1 },      // 0 // spark shot
    { ITEM_28, ITEM_MIX_ADD_MAIN,  ITEM_28,   -1 }       // 1 // spark shot battery
};

// grenade (explosive)
ITEM_MIX_DATA Mix_g_normal[4] =
{
    { ITEM_09, ITEM_MIX_ADD_SUB,   ITEM_09,   -1 },      // 0 // grenade launcher (explosive)
    { ITEM_10, ITEM_MIX_LOAD_SUB,  ITEM_09, 0x04 },      // 1 // grenade launcher (fire)
    { ITEM_11, ITEM_MIX_LOAD_SUB,  ITEM_09, 0x05 },      // 2 // grenade launcher (acid)
    { ITEM_24, ITEM_MIX_ADD_MAIN,  ITEM_24,   -1 }       // 3 // grenade (explosive)
};

// grenade (fire)
ITEM_MIX_DATA Mix_g_fire[4] =
{
    { ITEM_10, ITEM_MIX_ADD_SUB,   ITEM_10,   -1 },      // 0 // grenade launcher (fire)
    { ITEM_09, ITEM_MIX_LOAD_SUB,  ITEM_10, 0x03 },      // 1 // grenade launcher (explosive)
    { ITEM_11, ITEM_MIX_LOAD_SUB,  ITEM_10, 0x05 },      // 2 // grenade launcher (acid)
    { ITEM_25, ITEM_MIX_ADD_MAIN,  ITEM_25,   -1 }       // 3 // grenade (fire)
};

// grenade (acid)
ITEM_MIX_DATA Mix_g_acid[4] =
{
    { ITEM_11, ITEM_MIX_ADD_SUB,   ITEM_11,   -1 },      // 0 // grenade launcher (acid)
    { ITEM_09, ITEM_MIX_LOAD_SUB,  ITEM_11, 0x03 },      // 1 // grenade launcher (explosive)
    { ITEM_10, ITEM_MIX_LOAD_SUB,  ITEM_11, 0x04 },      // 2 // grenade launcher (fire)
    { ITEM_26, ITEM_MIX_ADD_MAIN,  ITEM_26,   -1 }       // 3 // grenade (acid)
};

// ink ribbon
ITEM_MIX_DATA Mix_ink_ribbon =
{
    ITEM_30, ITEM_MIX_ADD_MAIN,    ITEM_30,   -1         // 0 // ink ribbon
};

// handgun parts
ITEM_MIX_DATA Mix_parts_a =
{
    ITEM_02, ITEM_MIX_CREATE,      ITEM_04, 0x00         // 0 // handgun (h&k)
};

// magnum parts
ITEM_MIX_DATA Mix_parts_b =
{
    ITEM_05, ITEM_MIX_CREATE,      ITEM_06, 0x01         // 0 // magnum
};

// shotgun parts
ITEM_MIX_DATA Mix_parts_c =
{
    ITEM_07, ITEM_MIX_CREATE,      ITEM_08, 0x02         // 0 // shotgun
};

// chemical fr-w09  // unused, would create fire grenades from explosive grenades
ITEM_MIX_DATA Mix_m_a =
{
    ITEM_24, ITEM_MIX_CONV_SUB,    ITEM_25, 0x04         // 0 // grenade (explosive)
};

// chemical ac-w24  // unused, would create acid grenades from explosive grenades
ITEM_MIX_DATA Mix_m_b =
{
    ITEM_24, ITEM_MIX_CONV_SUB,    ITEM_26, 0x05         // 0 // grenade (explosive)
};

// green herb
ITEM_MIX_DATA Mix_g[5] =
{
    { ITEM_39, ITEM_MIX_HERB,      ITEM_42, 0x08 },      // 0 // red herb
    { ITEM_38, ITEM_MIX_HERB,      ITEM_41, 0x09 },      // 1 // green herb
    { ITEM_40, ITEM_MIX_HERB,      ITEM_43, 0x0A },      // 2 // blue herb
    { ITEM_41, ITEM_MIX_HERB,      ITEM_44, 0x0B },      // 3 // mixed herb (green + green)
    { ITEM_43, ITEM_MIX_HERB,      ITEM_45, 0x0C }       // 4 // mixed herb (green + blue)
};

// red herb
ITEM_MIX_DATA Mix_r[2] =
{
    { ITEM_38, ITEM_MIX_HERB,      ITEM_42, 0x08 },      // 0 // green herb
    { ITEM_43, ITEM_MIX_HERB,      ITEM_46, 0x0D }       // 1 // mixed herb (green + blue)
};

// blue herb
ITEM_MIX_DATA Mix_b[3] =
{
    { ITEM_38, ITEM_MIX_HERB,      ITEM_43, 0x0A },      // 0 // green herb
    { ITEM_42, ITEM_MIX_HERB,      ITEM_46, 0x0D },      // 1 // mixed herb (green + red)
    { ITEM_41, ITEM_MIX_HERB,      ITEM_45, 0x0C }       // 2 // mixed herb (green + green)
};

// mixed herb (green + red)
ITEM_MIX_DATA Mix_gr =
{
    ITEM_40, ITEM_MIX_HERB,        ITEM_46, 0x0D         // 0 // blue herb
};

// mixed herb (green + green)
ITEM_MIX_DATA Mix_gg[2] =
{
    { ITEM_40, ITEM_MIX_HERB,      ITEM_45, 0x0C },      // 0 // blue herb
    { ITEM_38, ITEM_MIX_HERB,      ITEM_44, 0x0B }       // 1 // green herb
};

// mixed herb (green + blue)
ITEM_MIX_DATA Mix_gb[2] =
{
    { ITEM_39, ITEM_MIX_HERB,      ITEM_46, 0x0D },      // 0 // red herb
    { ITEM_38, ITEM_MIX_HERB,      ITEM_45, 0x0C }       // 1 // green herb
};

// bomb
ITEM_MIX_DATA Mix_p_bomb =
{
    ITEM_64, ITEM_MIX_CREATE,      ITEM_66, 0x06         // 0 // detonator
};

// detonator
ITEM_MIX_DATA Mix_fuse =
{
    ITEM_65, ITEM_MIX_CREATE,      ITEM_66, 0x06         // 0 // bomb
};

// jaguar stone 1/2
ITEM_MIX_DATA Mix_Jaguar_a =
{
    ITEM_57, ITEM_MIX_CREATE,      ITEM_55, 0x07         // 0 // jaguar stone 2/2
};

// jaguar stone 2/2
ITEM_MIX_DATA Mix_Jaguar_b =
{
    ITEM_56, ITEM_MIX_CREATE,      ITEM_55, 0x07         // 0 // jaguar stone 1/2
};

// max item count, alternate name flag, number print mode, count of mix entries, pointer to the mix table(s)
ITEM_DATA Item_data_tbl[101] =
{
    {   0, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //   0 // no item
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //   1 // knife
    {  18, ITEM_ALT_00, ITEM_CNT_GRAY,                  2, Mix_beretta     },   //   2 // handgun (h&k)
    {  13, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_beretta     },   //   3 // handgun (browning)
    {  18, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_beretta     },   //   4 // handgun (custom)
    {   8, ITEM_ALT_00, ITEM_CNT_GRAY,                  2, Mix_magnam      },   //   5 // magnum
    {   8, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_magnam      },   //   6 // magnum (custom)
    {   5, ITEM_ALT_00, ITEM_CNT_GRAY,                  2, Mix_shotgun     },   //   7 // shotgun
    {   7, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_shotgun     },   //   8 // shotgun (custom)
    { 250, ITEM_ALT_00, ITEM_CNT_GREEN,                 3, Mix_g_n         },   //   9 // grenade launcher (explosive)
    { 250, ITEM_ALT_00, ITEM_CNT_RED,                   3, Mix_g_f         },   //  10 // grenade launcher (fire)
    { 250, ITEM_ALT_00, ITEM_CNT_YELLOW,                3, Mix_g_a         },   //  11 // grenade launcher (acid)
    {  18, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, &Mix_bowgun     },   //  12 // crossbow
    {   6, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_beretta     },   //  13 // colt s.a.a.
    { 100, ITEM_ALT_00, ITEM_CNT_GRAY | ITEM_CNT_PERC,  1, &Mix_spark      },   //  14 // spark shot
    { 100, ITEM_ALT_00, ITEM_CNT_GRAY | ITEM_CNT_PERC,  1, &Mix_machinegun },   //  15 // sub machine gun
    { 100, ITEM_ALT_00, ITEM_CNT_RED | ITEM_CNT_PERC,   1, &Mix_fire       },   //  16 // flamethrower
    {   4, ITEM_ALT_00, ITEM_CNT_GRAY,                  0, &Mix_nodata     },   //  17 // rocket launcher
    { 100, ITEM_ALT_00, ITEM_CNT_GRAY | ITEM_CNT_PERC,  0, &Mix_nodata     },   //  18 // gatling gun
    {  15, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, Mix_beretta     },   //  19 // handgun (barretta)
    { 250, ITEM_ALT_00, ITEM_CNT_GREEN,                 6, Mix_bullet      },   //  20 // handgun ammo
    { 250, ITEM_ALT_00, ITEM_CNT_GREEN,                 3, Mix_shot_dan    },   //  21 // shotgun ammo
    { 250, ITEM_ALT_00, ITEM_CNT_GREEN,                 3, Mix_mag_dan     },   //  22 // magnum ammo
    { 100, ITEM_ALT_00, ITEM_CNT_RED | ITEM_CNT_PERC,   2, Mix_nen         },   //  23 // fuel cannister
    { 250, ITEM_ALT_00, ITEM_CNT_GREEN,                 4, Mix_g_normal    },   //  24 // grenade (explosive)
    { 250, ITEM_ALT_00, ITEM_CNT_RED,                   4, Mix_g_fire      },   //  25 // grenade (fire)
    { 250, ITEM_ALT_00, ITEM_CNT_YELLOW,                4, Mix_g_acid      },   //  26 // grenade (acid)
    { 100, ITEM_ALT_00, ITEM_CNT_GREEN | ITEM_CNT_PERC, 2, Mix_dot380      },   //  27 // sub machine gun ammo
    { 100, ITEM_ALT_00, ITEM_CNT_GREEN | ITEM_CNT_PERC, 2, Mix_battley     },   //  28 // spark shot ammo
    { 240, ITEM_ALT_00, ITEM_CNT_GREEN,                 2, Mix_arrow       },   //  29 // crossbow ammo
    { 250, ITEM_ALT_00, ITEM_CNT_GRAY,                  1, &Mix_ink_ribbon },   //  30 // ink ribbon
    { 250, ITEM_ALT_00, ITEM_CNT_GRAY,                  0, &Mix_nodata     },   //  31 // small key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_parts_a    },   //  32 // handgun parts
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_parts_b    },   //  33 // magnum parts
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_parts_c    },   //  34 // shotgun parts
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  35 // first aid spray
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  36 // chemical fr-w09
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  37 // chemical ac-w24
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  5, Mix_g           },   //  38 // green herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  2, Mix_r           },   //  39 // red herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  3, Mix_b           },   //  40 // blue herb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  2, Mix_gg          },   //  41 // mixed herb (green + green)
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_gr         },   //  42 // mixed herb (green + red)
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  2, Mix_gb          },   //  43 // mixed herb (green + blue)
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  44 // mixed herb (green + green + green)
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  45 // mixed herb (green + green + blue)
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  46 // mixed herb (green + red + blue)
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  47 // lighter
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  48 // lock pick
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  49 // picture
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  50 // valve handle
    {   1, ITEM_ALT_51, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  51 // red jewel
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  52 // red keycard
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  53 // blue keycard
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  54 // serpent stone
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  55 // jaguar stone
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_Jaguar_a   },   //  56 // jaguar stone 1/2
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_Jaguar_b   },   //  57 // jaguar stone 2/2
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  58 // eagle stone
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  59 // bishop plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  60 // rook plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  61 // knight plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  62 // king plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  63 // weapon box key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_fuse       },   //  64 // detonator
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  1, &Mix_p_bomb     },   //  65 // bomb
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  66 // bomb and detonator
    {   1, ITEM_ALT_67, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  67 // crank
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  68 // film
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  69 // film
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  70 // film
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  71 // unicorn medal
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  72 // eagle medal
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  73 // wolf medal
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  74 // gear cogwheel
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  75 // manhole opener
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  76 // main fuse
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  77 // fuse case
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  78 // vaccine
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  79 // vaccine cart
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  80 // film
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  81 // base vaccine
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  82 // g-virus
    {   1, ITEM_ALT_83, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  83 // special key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  84 // joint s plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  85 // joint n plug
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  86 // cord
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  87 // film
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  88 // cabin key
    {   1, ITEM_ALT_89, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  89 // precinct key
    {   1, ITEM_ALT_90, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  90 // precinct key
    {   1, ITEM_ALT_91, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  91 // precinct key
    {   1, ITEM_ALT_92, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  92 // precinct key
    {   1, ITEM_ALT_93, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  93 // control panel key
    {   1, ITEM_ALT_94, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  94 // control panel key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  95 // personal room key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  96 // mo disk
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  97 // lab card key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  98 // master key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     },   //  99 // platform key
    {   1, ITEM_ALT_00, ITEM_CNT_NONE,                  0, &Mix_nodata     }    // 100 // no item
};

#endif      // _ITEM_MIX_H_
