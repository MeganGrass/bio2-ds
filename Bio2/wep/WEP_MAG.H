/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\wep\WEP_MAG.H
 */

#ifndef _WEP_MAG_H_
#define _WEP_MAG_H_

#include "PL_WEP.H"
#include "MATRIX.H"

// Hand_ck: Ghand_len column offset (0 or 1), by player Id
CHAR Mw_ck[16] =
{
    0x00,    // 0 //
    0x01,    // 1 //
    0x00,    // 2 //
    0x01,    // 3 //
    0x00,    // 4 //
    0x01,    // 5 //
    0x00,    // 6 //
    0x01,    // 7 //
    0x00,    // 8 //
    0x01,    // 9 //
    0x00,    // 10 //
    0x00,    // 11 //
    0x00,    // 12 //
    0x01,    // 13 //
    0x01,    // 14 //
    0x01     // 15 //
};

// dropped magazine per weapon, index PlWeapon(pEm) - 1: 0 none, n = Pl_mag[n - 1]
UCHAR Pl_wep_mag_type[21] =
{
    0x00,    // 0 //
    0x01,    // 1 //
    0x01,    // 2 //
    0x01,    // 3 //
    0x01,    // 4 //
    0x01,    // 5 //
    0x00,    // 6 //
    0x00,    // 7 //
    0x00,    // 8 //
    0x00,    // 9 //
    0x00,    // 10 //
    0x00,    // 11 //
    0x00,    // 12 //
    0x00,    // 13 //
    0x02,    // 14 //
    0x04,    // 15 //
    0x00,    // 16 //
    0x00,    // 17 //
    0x01,    // 18 //
    0x00,    // 19 //
    0x00     // 20 //
};

// dropped magazine: part and motion
PL_MAG_TBL Pl_mag[4] =
{
    { 0x10, 0x00, 0x1E, 0x02, ANGLE_90 },    // 0 //
    { 0x10, 0x00, 0x1E, 0x02, ANGLE_90 },    // 1 //
    { 0x11, 0xCE, 0x32, 0x00, ANGLE_90 },    // 2 //
    { 0x10, 0x00, 0x1E, 0x02, ANGLE_90 }     // 3 //
};

#endif      // _WEP_MAG_H_
