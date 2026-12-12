/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_BG_MODE.H
 */

#ifndef FLAG_BG_MODE_H
#define FLAG_BG_MODE_H

#define BG_MODE_ROOM        0       // room background: Bg_draw on a change, otherwise the scroll buffers
#define BG_MODE_NONE        1       // neither the room background nor the clear tile is drawn
#define BG_MODE_CLEAR       2       // the flat colour clear tile (Main.Db[].Bg_clr) is drawn

#define BG_CHG_NONE         0       // no background change pending
#define BG_CHG_NEW_CUT      1       // Bg_draw makes Next_cut_no the current cut and loads its background from CD
#define BG_CHG_REDRAW       2       // redraw the current cut's background from the BS data still in memory

#endif      // FLAG_BG_MODE_H
