/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\LINE_SCR.H
 */

#ifndef LINE_SCR_H
#define LINE_SCR_H

#include <LIBGPU.H>
#include "DEF\TYPES.H"

/*
    screen line effect work area (11544 bytes)
 */
struct tagLINE_SCR
{
    UCHAR r_no_0;               // unused
    UCHAR r_no_1;               // unused
    UCHAR Line_ctr0;            // rasta wave phase accumulator
    UCHAR Quake_ctr0;           // 16-step quake cycle counter (& 0xF)
    ULONG Keep_tag0;            // saved link tag, restored onto the last move by line_scr_end
    ULONG* pPrim_keep0;         // last queued move, chained to by line_trans
    ULONG* pOt;                 // ordering-table slot selected by line_mode_set
    DR_MOVE Line_move[2][240];  // double-buffered per-line move primitives
    ULONG Null_prim[2];         // per-buffer link head for the ordering table
};

extern LINE_SCR Line;              // screen line effect work area
extern SCHAR sin_tbl[256];         // sine table, unscaled index in Scr_rasta
extern UCHAR quake_tbl1[32];       // amplitude-1 quake (X, Y) offset pairs, one per quake step
extern UCHAR quake_tbl2[32];       // amplitude-2 quake (X, Y) offset pairs, one per quake step

/*
    per-frame screen effect; STAT_QUAKE_SMALL selects amplitude 1 and
    STAT_QUAKE_LARGE amplitude 2 (small wins when both are set), and with
    neither flag set there is nothing to draw
 */
VOID Scr_effect(VOID);

/*
    quake effect; a 16-step cycle (Quake_ctr0) indexes a pair of offsets from
    quake_tbl1 (amplitude 1) or quake_tbl2 (amplitude 2); normal quake shifts
    all 240 lines by the same X/Y pair, and the rasta flag hands the same
    pair to Scr_rasta instead
 */
VOID Scr_quake(ULONG Amp);

/*
    rasta wave effect; each of the 240 lines gets an X slide of -Amp_x and a
    Y copy offset taken from sin_tbl; Line_ctr0 advances by speed every call
    so the wave moves, and hacho is the phase step between lines
 */
VOID Scr_rasta(ULONG Amp_x, ULONG Amp_y);

/*
    queue one scan-line move for line Line_no; a zero slide and copy offset
    is a no-op, and a positive slide is skipped; the source row comes from
    Draw_ofs and Copy_ofs, and rows past the 240-line field are placed
    relative to the end of the field; negative Copy_ofs links the move into
    the ordering table, otherwise the move is chained after the previous one
 */
VOID line_trans(LONG Line_no, LONG Slide_ofs, LONG Copy_ofs, LONG Draw_ofs);

/*
    close the chain started by line_mode_set; puts the saved link tag back
    on the last move so the ordering table continues past the line effect
 */
VOID line_scr_end(VOID);

/*
    pick the ordering-table slot the line effect is linked into, offset from
    Ot0[0] by Prio and by the active buffer Id; Ot_no 0, 1 and 2 each have
    their own slot layout; the buffer's null prim is linked into that slot
    and remembered for line_trans / line_scr_end
 */
VOID line_mode_set(ULONG Ot_no, ULONG Prio);

/*
    zero both ping-pong Null_prim link heads
 */
VOID Line_work_init(VOID);

#endif // LINE_SCR_H
