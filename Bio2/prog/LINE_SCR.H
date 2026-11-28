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
    ULONG Keep_tag0;            // Null_prim tag saved by line_mode_set; line_scr_end links its address after the chain tail
    ULONG* pPrim_keep0;         // chain tail: Null_prim, then the last move chained by line_trans
    ULONG* pOt;                 // ordering-table slot selected by line_mode_set
    DR_MOVE Line_move[2][240];  // double-buffered per-line move primitives
    ULONG Null_prim[2];         // per-buffer empty primitive that heads the chain
};

extern LINE_SCR Line;              // screen line effect work area
extern SCHAR sin_tbl[256];         // one sine period, peak 127, read by Scr_rasta
extern UCHAR quake_tbl1[32];       // amplitude-1 quake (X, Y) offset pairs, one per quake step
extern UCHAR quake_tbl2[32];       // amplitude-2 quake (X, Y) offset pairs, one per quake step

/*
    run the screen quake from G.Status_flg: STAT_QUAKE_SMALL selects
    amplitude 1 and STAT_QUAKE_LARGE amplitude 2 (small wins when both are
    set); with neither flag set, does nothing
 */
VOID Scr_effect(VOID);

/*
    quake effect; a 16-step cycle (Quake_ctr0) indexes a pair of offsets from
    quake_tbl1 (Amp 1) or quake_tbl2 (any other Amp); without
    STAT_QUAKE_RASTA all 240 lines are moved by the same X/Y pair, with it
    the pair is passed to Scr_rasta instead
 */
VOID Scr_quake(ULONG Amp);

/*
    rasta wave effect; each of the 240 lines gets an X slide of -Amp_x and a
    Y copy offset of sin_tbl[phase] / sinpuku + Amp_y; the start phase
    Line_ctr0 advances by speed every call so the wave moves, and hacho is
    the phase step between lines
 */
VOID Scr_rasta(ULONG Amp_x, ULONG Amp_y);

/*
    queue a one-row VRAM move that writes row Line_no + Draw_ofs at x = 0
    from x = -Slide_ofs, 320 + Slide_ofs pixels wide; the source row is
    shifted by Copy_ofs and clamped to rows 0-239 of the field at Draw_ofs;
    nothing is queued when both offsets are 0 or Slide_ofs is positive; with
    a negative Copy_ofs the move is linked at the head of the selected
    ordering-table slot, otherwise it is chained after the previous one
 */
VOID line_trans(LONG Line_no, LONG Slide_ofs, LONG Copy_ofs, LONG Draw_ofs);

/*
    close the chain started by line_mode_set; copies the saved link address
    into the chain tail so the ordering table continues past the line effect
 */
VOID line_scr_end(VOID);

/*
    start a line-effect chain in slot Prio of the current buffer's G.Ot0,
    Ot1 or Ot2 (Ot_no 0-2; any other value leaves the slot pointer unset):
    links the buffer's Null_prim there and saves the slot and chain state for
    line_trans / line_scr_end
 */
VOID line_mode_set(ULONG Ot_no, ULONG Prio);

/*
    zero both per-buffer Null_prim tags
 */
VOID Line_work_init(VOID);

#endif // LINE_SCR_H
