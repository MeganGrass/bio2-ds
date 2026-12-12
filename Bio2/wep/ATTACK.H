/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\wep\ATTACK.H
 */

#ifndef _ATTACK_H_
#define _ATTACK_H_

#include "PL_WEP.H"

#define AT_DMG(d0, d1, d2) ((ULONG)(d0) | ((ULONG)(d1) << 10) | ((ULONG)(d2) << 20))  // ATTACK_WEAPON_EM.Damage: three 10-bit damages, near / mid / far

#define AT_SUB(p0, p1, p2, c0, c1, c2) \
    ((ULONG)(p0) | ((ULONG)(p1) << 3) | ((ULONG)(p2) << 6) | \
     ((ULONG)(c0) << 9) | ((ULONG)(c1) << 16) | ((ULONG)(c2) << 23))  // ATTACK_WEAPON_EM.SubDamage: p0-p2 3-bit part damages, c0-c2 7-bit damage counts, near / mid / far

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\ATTACK_DMG.H"
#else
#include "LOCALE\en-us\ATTACK_DMG.H"
#endif

#include "WEP\ATTACK_WORK.H"

// damage table per enemy, index Id - 0x10; EM34 replaces its entry
ATTACK_WEAPON_EM* pEnemy_damage_tbl[48] =
{
    Em10_damage_tbl,     // 0 //
    Em10_damage_tbl,     // 1 //
    Em10_damage_tbl,     // 2 //
    Em10_damage_tbl,     // 3 //
    Em10_damage_tbl,     // 4 //
    Em15_damage_tbl,     // 5 //
    Em15_damage_tbl,     // 6 //
    Em15_damage_tbl,     // 7 //
    Em10_damage_tbl,     // 8 //
    Em10_damage_tbl,     // 9 //
    Em10_damage_tbl,     // 10 //
    Em10_damage_tbl,     // 11 //
    Em10_damage_tbl,     // 12 //
    Em10_damage_tbl,     // 13 //
    Em10_damage_tbl,     // 14 //
    Em10_damage_tbl,     // 15 //
    Em20_damage_tbl,     // 16 //
    Em21_damage_tbl,     // 17 //
    Em22_damage_tbl,     // 18 //
    Em23_damage_tbl,     // 19 //
    Em24_damage_tbl,     // 20 //
    Em25_damage_tbl,     // 21 //
    Em25_damage_tbl,     // 22 //
    Em27_damage_tbl,     // 23 //
    Em28_damage_tbl,     // 24 //
    Em29_damage_tbl,     // 25 //
    Em2a_damage_tbl,     // 26 //
    Em2b_damage_tbl,     // 27 //
    Em10_damage_tbl,     // 28 //
    Em2d_damage_tbl,     // 29 //
    Em2e_damage_tbl,     // 30 //
    Em2e_damage_tbl,     // 31 //
    Em30_damage_tbl,     // 32 //
    Em31_damage_tbl,     // 33 //
    Em30_damage_tbl,     // 34 //
    Em33_damage_tbl,     // 35 //
    Em34_damage_tbl0,    // 36 //
    Em30_damage_tbl,     // 37 //
    Em36_damage_tbl,     // 38 //
    Em10_damage_tbl,     // 39 //
    Em10_damage_tbl,     // 40 //
    Em2e_damage_tbl,     // 41 //
    Em3a_damage_tbl,     // 42 //
    Em3b_damage_tbl,     // 43 //
    Em10_damage_tbl,     // 44 //
    Em10_damage_tbl,     // 45 //
    Em10_damage_tbl,     // 46 //
    Em10_damage_tbl      // 47 //
};

#endif      // _ATTACK_H_
