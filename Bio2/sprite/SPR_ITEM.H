/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sprite\SPR_ITEM.H
 */

#ifndef _SPR_ITEM_H_
#define _SPR_ITEM_H_

// item-get sprite texture rects (u, v, w, h)
static UCHAR Itemget_char[8][4] =
{
    {62, 201, 27, 20}, // 0 //
    {62, 221, 27, 20}, // 1 //
    {90, 218, 7, 19}, // 2 //
    {90, 218, 7, 19}, // 3 //
    {90, 218, 7, 19}, // 4 //
    {90, 218, 7, 19}, // 5 //
    {90, 218, 7, 19}, // 6 //
    {98, 218, 12, 19} // 7 //
};

// item-get sprite offsets (x, y); not read
static SHORT Itemget_pos_tbl[8][2] __attribute__((unused)) =
{
    {148, 90}, // 0 //
    {175, 90}, // 1 //
    {150, 130}, // 2 //
    {158, 130}, // 3 //
    {166, 130}, // 4 //
    {174, 130}, // 5 //
    {182, 130}, // 6 //
    {190, 130} // 7 //
};

#endif      // _SPR_ITEM_H_
