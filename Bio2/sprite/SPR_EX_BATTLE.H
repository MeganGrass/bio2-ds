/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sprite\SPR_EX_BATTLE.H
 */

#ifndef _SPR_EX_BATTLE_H_
#define _SPR_EX_BATTLE_H_

// sprites 0-5: 255x32 strips of OPEN05.TIM; 6-13: 120x180 areas of OPEN07.TIM drawn at 80x120.
// clut y is the row Mapping_tim gives the first and third TIM when G.Cclut is 17
//  page  clut x/16  clut y    u     v    tw   th    w    h
T_PSPR_TBL Ex_Battle_spr_tbl[14] =
{
    { 0x0C, 0x00, 0x1F1, 0x00, 0x00, 255,  32, 255,  32 },   // 0 //
    { 0x0C, 0x00, 0x1F1, 0x00, 0x20, 255,  32, 255,  32 },   // 1 //
    { 0x0C, 0x00, 0x1F1, 0x00, 0x40, 255,  32, 255,  32 },   // 2 //
    { 0x0C, 0x00, 0x1F1, 0x00, 0x60, 255,  32, 255,  32 },   // 3 //
    { 0x0C, 0x00, 0x1F1, 0x00, 0x80, 255,  32, 255,  32 },   // 4 //
    { 0x0C, 0x00, 0x1F1, 0x00, 0xA0, 255,  32, 255,  32 },   // 5 //
    { 0x0E, 0x00, 0x1F3, 0x00, 0x00, 120, 180,  80, 120 },   // 6 //
    { 0x0E, 0x00, 0x1F3, 0x03, 0x14, 120, 180,  80, 120 },   // 7 //
    { 0x0E, 0x00, 0x1F3, 0x05, 0x1E, 120, 180,  80, 120 },   // 8 //
    { 0x0E, 0x00, 0x1F3, 0x07, 0x00, 120, 180,  80, 120 },   // 9 //
    { 0x0E, 0x00, 0x1F3, 0x00, 0x4B, 120, 180,  80, 120 },   // 10 //
    { 0x0E, 0x00, 0x1F3, 0x05, 0x32, 120, 180,  80, 120 },   // 11 //
    { 0x0E, 0x00, 0x1F3, 0x03, 0x28, 120, 180,  80, 120 },   // 12 //
    { 0x0E, 0x00, 0x1F3, 0x07, 0x4B, 120, 180,  80, 120 }    // 13 //
};

// screen objects 0-11: subtitles, two per strip (type 0 and 1 act alike), shown in the ja-jp build only;
// 12-19: TV static, two rows of four
//  disp  type  unused  sprite    x    y
EX_BATTLE_OBJ Ex_Battle_obj_tbl[20] =
{
    { 0, 0x00, 2,  0,  32, 180 },   // 0 //
    { 0, 0x01, 2,  0,  32, 180 },   // 1 //
    { 0, 0x00, 2,  1,  32, 180 },   // 2 //
    { 0, 0x01, 2,  1,  32, 180 },   // 3 //
    { 0, 0x00, 2,  2,  32, 180 },   // 4 //
    { 0, 0x01, 2,  2,  32, 180 },   // 5 //
    { 0, 0x00, 2,  3,  32, 180 },   // 6 //
    { 0, 0x01, 2,  3,  32, 180 },   // 7 //
    { 0, 0x00, 2,  4,  32, 180 },   // 8 //
    { 0, 0x01, 2,  4,  32, 180 },   // 9 //
    { 0, 0x00, 2,  5,  32, 180 },   // 10 //
    { 0, 0x01, 2,  5,  32, 180 },   // 11 //
    { 0, 0x10, 0,  6,   5,  15 },   // 12 //
    { 0, 0x10, 0,  7,  80,  15 },   // 13 //
    { 0, 0x10, 0,  8, 160,  15 },   // 14 //
    { 0, 0x10, 0,  9, 235,  15 },   // 15 //
    { 0, 0x10, 0, 10,   5, 105 },   // 16 //
    { 0, 0x10, 0, 11,  80, 105 },   // 17 //
    { 0, 0x10, 0, 12, 160, 105 },   // 18 //
    { 0, 0x10, 0, 13, 235, 105 }    // 19 //
};

// CLUT x offsets (units of 16 colours) the static picks from
UCHAR Ex_Battle_clut_ofs_tbl[8] =
{
    0x00, 0x02, 0x04, 0x06, 0x08, 0x0A, 0x0C, 0x0E   // 0 //
};

#endif      // _SPR_EX_BATTLE_H_
