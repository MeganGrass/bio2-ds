/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\wep\ATTACK_WORK.H
 */

#ifndef _ATTACK_WORK_H_
#define _ATTACK_WORK_H_

#include "PL_WEP.H"

// ATTACK_WORK3 rows:
//   { Status, Ck_kin, Ck_tyu, Ck_en,
//     near Off_x, Off_z, R_x, Half_R_z,   mid ...,   far ... }

// all-zero hit boxes, the entry of weapons with no attack
ATTACK_WORK3 Pl_w00[3] =
{
    { 0x00, WEP_CK_NONE,     WEP_CK_NONE,     WEP_CK_NONE,
      0,     0,     0,     0,      0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_NONE,     WEP_CK_NONE,     WEP_CK_NONE,
      0,     0,     0,     0,      0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_NONE,     WEP_CK_NONE,     WEP_CK_NONE,
      0,     0,     0,     0,      0,     0,     0,     0,      0,     0,     0,     0 }
};

// attack steps for Pl_w00
ATTACK_SEQ Pl_w00_s[2] =
{
    { 0x00, 0xFF },    // 0 //
    { 0x00, 0x00 }     // 1 //
};

// weapon 1, column 1: hit boxes
ATTACK_WORK3 Pl_w011[5] =
{
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 0 //
      250,   800,   426,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 1 //
      700,   800,   426,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 2 //
      1150,  300,   426,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 3 //
      1250,  0,     426,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 4 //
      1050,  -200,  426,   121,    0,     0,     0,     0,      0,     0,     0,     0 }
};

// weapon 1, column 1: attack steps
ATTACK_SEQ Pl_w01_s1[7] =
{
    { 0xFF, 0x06 },    // 0 //
    { 0x00, 0x01 },    // 1 //
    { 0x01, 0x01 },    // 2 //
    { 0x02, 0x01 },    // 3 //
    { 0x03, 0x01 },    // 4 //
    { 0x04, 0x01 },    // 5 //
    { 0x00, 0xFF }     // 6 //
};

// unused copy of column 1 hit boxes
ATTACK_WORK3 Pl_w0111[5] =
{
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 0 //
      250,   800,   426,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 1 //
      700,   800,   426,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 2 //
      950,   300,   426,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 3 //
      1050,  0,     426,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 4 //
      850,   -200,  426,   121,    0,     0,     0,     0,      0,     0,     0,     0 }
};

// unused copy of column 1 attack steps
ATTACK_SEQ Pl_w0111_s1[7] =
{
    { 0xFF, 0x06 },    // 0 //
    { 0x00, 0x01 },    // 1 //
    { 0x01, 0x01 },    // 2 //
    { 0x02, 0x01 },    // 3 //
    { 0x03, 0x01 },    // 4 //
    { 0x04, 0x01 },    // 5 //
    { 0x00, 0xFF }     // 6 //
};

// weapon 1, column 2: hit boxes
ATTACK_WORK3 Pl_w010[5] =
{
    { 0x00, WEP_CK_UNSET,    WEP_CK_NONE,     WEP_CK_NONE,      // 0 //
      -500,  800,   326,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_JYO,      WEP_CK_NONE,     WEP_CK_NONE,      // 1 //
      0,     1100,  362,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_JYO,      WEP_CK_NONE,     WEP_CK_NONE,      // 2 //
      700,   800,   410,   157,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_JYO,      WEP_CK_NONE,     WEP_CK_NONE,      // 3 //
      300,   -100,  410,   157,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_JYO,      WEP_CK_NONE,     WEP_CK_NONE,      // 4 //
      1050,  -550,  326,   121,    0,     0,     0,     0,      0,     0,     0,     0 }
};

// weapon 1, column 2: attack steps
ATTACK_SEQ Pl_w01_s0[7] =
{
    { 0xFF, 0x06 },    // 0 //
    { 0x00, 0x01 },    // 1 //
    { 0x01, 0x01 },    // 2 //
    { 0x02, 0x01 },    // 3 //
    { 0x03, 0x01 },    // 4 //
    { 0x04, 0x01 },    // 5 //
    { 0x00, 0xFF }     // 6 //
};

// weapon 1, column 0: hit boxes
ATTACK_WORK3 Pl_w012[5] =
{
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 0 //
      50,    500,   326,   121,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_GE,       WEP_CK_NONE,     WEP_CK_NONE,      // 1 //
      450,   350,   386,   145,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_GE,       WEP_CK_NONE,     WEP_CK_NONE,      // 2 //
      400,   100,   386,   145,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_GE,       WEP_CK_NONE,     WEP_CK_NONE,      // 3 //
      950,   -50,   396,   161,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_GE,       WEP_CK_NONE,     WEP_CK_NONE,      // 4 //
      500,   -150,  266,   121,    0,     0,     0,     0,      0,     0,     0,     0 }
};

// weapon 1, column 0: attack steps
ATTACK_SEQ Pl_w01_s2[7] =
{
    { 0xFF, 0x06 },    // 0 //
    { 0x00, 0x01 },    // 1 //
    { 0x01, 0x01 },    // 2 //
    { 0x02, 0x01 },    // 3 //
    { 0x03, 0x01 },    // 4 //
    { 0x04, 0x01 },    // 5 //
    { 0x00, 0xFF }     // 6 //
};

// weapons 2, 3, 4, 13, 19: hit boxes, one entry per column
ATTACK_WORK3 Pl_w02[3] =
{
    { 0x00, WEP_CK_GE,       WEP_CK_GE_DN1,   WEP_CK_GE_DN2,    // 0 //
      100,   0,     1000,  375,    4100,  0,     1000,  500,    8100,  0,     2500,  625 },
    { 0x00, WEP_CK_TYU,      WEP_CK_TYU,      WEP_CK_TYU,       // 1 //
      200,   0,     1000,  375,    4200,  0,     1000,  500,    8200,  0,     7500,  625 },
    { 0x00, WEP_CK_JYO,      WEP_CK_JYO_UP1,  WEP_CK_JYO_UP2,   // 2 //
      100,   0,     1000,  375,    4100,  0,     1000,  500,    8200,  0,     2500,  625 }
};

// weapons 2, 3, 4, 13, 19: attack steps
ATTACK_SEQ Pl_w02_s[2] =
{
    { 0x00, 0x01 },    // 0 //
    { 0x00, 0xFF }     // 1 //
};

// weapon 5: hit boxes, one entry per column
ATTACK_WORK3 Pl_w05[3] =
{
    { 0x00, WEP_CK_GE,       WEP_CK_GE_DN1,   WEP_CK_GE_DN2,    // 0 //
      100,   0,     1000,  125,    4100,  0,     1000,  150,    8100,  0,     2500,  175 },
    { 0x00, WEP_CK_TYU,      WEP_CK_TYU,      WEP_CK_TYU,       // 1 //
      200,   0,     1000,  125,    4200,  0,     1000,  150,    7200,  0,     7500,  175 },
    { 0x00, WEP_CK_JYO,      WEP_CK_JYO_UP1,  WEP_CK_JYO_UP2,   // 2 //
      100,   0,     1000,  125,    4100,  0,     1000,  150,    8100,  0,     2500,  175 }
};

// weapon 5: attack steps
ATTACK_SEQ Pl_w05_s[2] =
{
    { 0x00, 0x01 },    // 0 //
    { 0x00, 0xFF }     // 1 //
};

// weapon 6: hit boxes, one entry per column
ATTACK_WORK3 Pl_w06[3] =
{
    { 0x00, WEP_CK_GE,       WEP_CK_GE_DN1,   WEP_CK_GE_DN2,    // 0 //
      100,   0,     1000,  125,    4100,  0,     1000,  150,    8100,  0,     2500,  175 },
    { 0x00, WEP_CK_TYU,      WEP_CK_TYU,      WEP_CK_TYU,       // 1 //
      200,   0,     1000,  125,    4200,  0,     1000,  150,    7200,  0,     7500,  175 },
    { 0x00, WEP_CK_JYO,      WEP_CK_JYO_UP1,  WEP_CK_JYO_UP2,   // 2 //
      100,   0,     1000,  125,    4100,  0,     1000,  150,    8100,  0,     2500,  175 }
};

// weapon 6: attack steps
ATTACK_SEQ Pl_w06_s[4] =
{
    { 0x00, 0x01 },    // 0 //
    { 0x00, 0x01 },    // 1 //
    { 0x00, 0x01 },    // 2 //
    { 0x00, 0xFF }     // 3 //
};

// weapon 7: hit boxes, one entry per column
ATTACK_WORK3 Pl_w07[3] =
{
    { 0x00, WEP_CK_GE,       WEP_CK_GE_DN1,   WEP_CK_GE_DN2,    // 0 //
      100,   0,     1000,  500,    4100,  0,     1000,  750,    8100,  0,     2500,  1000 },
    { 0x00, WEP_CK_TYU,      WEP_CK_TYU,      WEP_CK_TYU,       // 1 //
      200,   0,     1000,  625,    4200,  0,     1000,  875,    8200,  0,     7500,  1125 },
    { 0x00, WEP_CK_JYO,      WEP_CK_JYO_UP1,  WEP_CK_JYO_UP2,   // 2 //
      100,   0,     750,   500,    3100,  0,     1500,  750,    9100,  0,     2500,  1000 }
};

// weapon 7: attack steps
ATTACK_SEQ Pl_w07_s[7] =
{
    { 0x00, 0x01 },    // 0 //
    { 0xFF, 0x01 },    // 1 //
    { 0x00, 0x01 },    // 2 //
    { 0xFF, 0x01 },    // 3 //
    { 0x00, 0x01 },    // 4 //
    { 0xFF, 0x01 },    // 5 //
    { 0x00, 0xFF }     // 6 //
};

// weapon 8: hit boxes, one entry per column
ATTACK_WORK3 Pl_w08[3] =
{
    { 0x00, WEP_CK_GE,       WEP_CK_GE_DN1,   WEP_CK_GE_DN2,    // 0 //
      100,   0,     1000,  500,    4100,  0,     1000,  875,    8100,  0,     2500,  1125 },
    { 0x00, WEP_CK_TYU,      WEP_CK_TYU,      WEP_CK_TYU,       // 1 //
      200,   0,     1000,  625,    4200,  0,     1000,  1000,   8200,  0,     7500,  1250 },
    { 0x00, WEP_CK_JYO,      WEP_CK_JYO_UP1,  WEP_CK_JYO_UP2,   // 2 //
      100,   0,     750,   500,    3100,  0,     1000,  875,    7100,  0,     2500,  1125 }
};

// weapon 8: attack steps
ATTACK_SEQ Pl_w08_s[9] =
{
    { 0x00, 0x01 },    // 0 //
    { 0xFF, 0x01 },    // 1 //
    { 0x00, 0x01 },    // 2 //
    { 0xFF, 0x01 },    // 3 //
    { 0x00, 0x01 },    // 4 //
    { 0xFF, 0x01 },    // 5 //
    { 0x00, 0x01 },    // 6 //
    { 0xFF, 0x01 },    // 7 //
    { 0x00, 0xFF }     // 8 //
};

// weapon 14: hit boxes, one entry per column
ATTACK_WORK3 Pl_w0e[3] =
{
    { 0x00, WEP_CK_GE,       WEP_CK_NONE,     WEP_CK_NONE,      // 0 //
      200,   0,     3500,  500,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_TYU,      WEP_CK_NONE,     WEP_CK_NONE,      // 1 //
      200,   0,     3500,  500,    0,     0,     0,     0,      0,     0,     0,     0 },
    { 0x00, WEP_CK_JYO,      WEP_CK_NONE,     WEP_CK_NONE,      // 2 //
      200,   0,     3500,  500,    0,     0,     0,     0,      0,     0,     0,     0 }
};

// weapon 14: attack steps
ATTACK_SEQ Pl_w0e_s[2] =
{
    { 0x00, 0x01 },    // 0 //
    { 0x00, 0xFF }     // 1 //
};

// weapon 15: hit boxes, one entry per column
ATTACK_WORK3 Pl_w0f[3] =
{
    { 0x00, WEP_CK_GE,       WEP_CK_GE_DN1,   WEP_CK_GE_DN2,    // 0 //
      100,   0,     1000,  375,    4100,  0,     1000,  500,    8100,  0,     2500,  625 },
    { 0x00, WEP_CK_TYU,      WEP_CK_TYU,      WEP_CK_TYU,       // 1 //
      200,   0,     1000,  375,    4200,  0,     1000,  500,    8200,  0,     7500,  625 },
    { 0x00, WEP_CK_JYO,      WEP_CK_JYO_UP1,  WEP_CK_JYO_UP2,   // 2 //
      100,   0,     1000,  375,    4100,  0,     1000,  500,    8200,  0,     2500,  625 }
};

// weapon 15: attack steps
ATTACK_SEQ Pl_w0f_s[3] =
{
    { 0x00, 0x01 },    // 0 //
    { 0xFF, 0x02 },    // 1 //
    { 0xFE, 0xFF }     // 2 //
};

// weapon 18: hit boxes, one entry per column
ATTACK_WORK3 Pl_w12[3] =
{
    { 0x00, WEP_CK_GE,       WEP_CK_GE_DN1,   WEP_CK_GE_DN2,    // 0 //
      100,   0,     1000,  500,    4100,  0,     1000,  625,    8100,  0,     2500,  625 },
    { 0x00, WEP_CK_TYU,      WEP_CK_GE,       WEP_CK_JYO,       // 1 //
      200,   0,     7500,  500,    200,   0,     7500,  500,    200,   0,     7500,  500 },
    { 0x00, WEP_CK_JYO,      WEP_CK_JYO_UP1,  WEP_CK_JYO_UP2,   // 2 //
      100,   0,     1000,  375,    4100,  0,     1000,  500,    8200,  0,     2500,  625 }
};

// weapon 18: attack steps
ATTACK_SEQ Pl_w12_s[3] =
{
    { 0x00, 0x02 },    // 0 //
    { 0xFF, 0x01 },    // 1 //
    { 0xFE, 0xFF }     // 2 //
};

// attack tables per weapon: row PlWeapon(pEm) - 1, column Gun_jtg_bit[aim]; entry is { hit boxes, attack steps }
ATTACK_WEAPON_TBL Pl_weapon_tbl[19][3] =
{
    { { Pl_w012, Pl_w01_s2 }, { Pl_w011, Pl_w01_s1 }, { Pl_w010, Pl_w01_s0 } },      // 0 //
    { { Pl_w02, Pl_w02_s }, { &Pl_w02[1], Pl_w02_s }, { &Pl_w02[2], Pl_w02_s } },    // 1 //
    { { Pl_w02, Pl_w02_s }, { &Pl_w02[1], Pl_w02_s }, { &Pl_w02[2], Pl_w02_s } },    // 2 //
    { { Pl_w02, Pl_w02_s }, { &Pl_w02[1], Pl_w02_s }, { &Pl_w02[2], Pl_w02_s } },    // 3 //
    { { Pl_w05, Pl_w05_s }, { &Pl_w05[1], Pl_w05_s }, { &Pl_w05[2], Pl_w05_s } },    // 4 //
    { { Pl_w06, Pl_w06_s }, { &Pl_w06[1], Pl_w06_s }, { &Pl_w06[2], Pl_w06_s } },    // 5 //
    { { Pl_w07, Pl_w07_s }, { &Pl_w07[1], Pl_w07_s }, { &Pl_w07[2], Pl_w07_s } },    // 6 //
    { { Pl_w08, Pl_w08_s }, { &Pl_w08[1], Pl_w08_s }, { &Pl_w08[2], Pl_w08_s } },    // 7 //
    { { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s } },            // 8 //
    { { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s } },            // 9 //
    { { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s } },            // 10 //
    { { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s } },            // 11 //
    { { Pl_w02, Pl_w02_s }, { &Pl_w02[1], Pl_w02_s }, { &Pl_w02[2], Pl_w02_s } },    // 12 //
    { { Pl_w0e, Pl_w0e_s }, { &Pl_w0e[1], Pl_w0e_s }, { &Pl_w0e[2], Pl_w0e_s } },    // 13 //
    { { Pl_w0f, Pl_w0f_s }, { &Pl_w0f[1], Pl_w0f_s }, { &Pl_w0f[2], Pl_w0f_s } },    // 14 //
    { { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s } },            // 15 //
    { { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s }, { Pl_w00, Pl_w00_s } },            // 16 //
    { { Pl_w12, Pl_w12_s }, { &Pl_w12[1], Pl_w12_s }, { &Pl_w12[2], Pl_w12_s } },    // 17 //
    { { Pl_w02, Pl_w02_s }, { &Pl_w02[1], Pl_w02_s }, { &Pl_w02[2], Pl_w02_s } }     // 18 //
};

#endif      // _ATTACK_WORK_H_
