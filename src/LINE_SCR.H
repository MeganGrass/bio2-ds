/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\LINE_SCR.H
 */

#ifndef LINE_SCR_H
#define LINE_SCR_H

#include "TYPES.H"
#include "VIDEO.H"

#include <LIBGPU.H>

typedef struct LINE_SCR
{
    UCHAR r_no_0;               // not used
    UCHAR r_no_1;               // not used
    UCHAR Line_ctr0;            // rasta wave phase, advanced by Scr_rasta
    UCHAR Quake_ctr0;           // quake step, 0-15
    ULONG Keep_tag0;            // Null_prim tag saved by line_mode_set; line_scr_end links it after the chain tail
    ULONG* pPrim_keep0;         // chain tail: Null_prim, then the last move chained by line_trans
    ULONG* pOt;                 // ordering table slot selected by line_mode_set
    DR_MOVE Line_move[2][SCREEN_Y];  // per-line move primitives, one set per draw buffer
    ULONG Null_prim[2];         // per-buffer empty primitive that heads the chain
} LINE_SCR;

/*
    runs the screen quake selected by G.Status_flg: STAT_QUAKE_SMALL gives
    amplitude 1, STAT_QUAKE_LARGE amplitude 2 (small wins when both are set);
    with neither flag set, does nothing
 */
VOID Scr_effect(VOID);

/*
    quake effect: steps Quake_ctr0 through a 16-step cycle and takes the X/Y
    offset pair of that step from quake_tbl1 or quake_tbl2. without
    STAT_QUAKE_RASTA all 240 lines move by that pair; with it the pair is
    passed to Scr_rasta instead

    Amp       1 uses quake_tbl1, any other value quake_tbl2
 */
VOID Scr_quake(ULONG Amp);

/*
    rasta wave effect: each of the 240 lines gets an X slide of -Amp_x and a
    Y copy offset of sin_tbl[phase] / sinpuku + Amp_y. the start phase
    Line_ctr0 advances by speed every call, hacho is the phase step between lines

    Amp_x     X slide of every line, pixels
    Amp_y     Y offset added to every line
 */
VOID Scr_rasta(ULONG Amp_x, ULONG Amp_y);

/*
    queues a one-row VRAM move that writes row Line_no + Draw_ofs at x = 0
    from x = -Slide_ofs, 320 + Slide_ofs pixels wide. with a negative Copy_ofs
    the move is linked at the head of the ordering table slot chosen by
    line_mode_set, otherwise it is chained after the previous move

    Line_no     scanline, 0-239
    Slide_ofs   X slide; nothing is queued when it is positive or both offsets are 0
    Copy_ofs    shift of the source row, clamped to rows 0-239 of the field at Draw_ofs
    Draw_ofs    Y offset of the current draw buffer
 */
VOID line_trans(LONG Line_no, LONG Slide_ofs, LONG Copy_ofs, LONG Draw_ofs);

/*
    closes the chain started by line_mode_set: points the chain tail at the
    saved link so the ordering table continues past the line effect
 */
VOID line_scr_end(VOID);

/*
    starts a line-effect chain: links the buffer's Null_prim into slot Prio of
    the current buffer's ordering table and saves the slot and chain state for
    line_trans / line_scr_end

    Ot_no     table: 0 G.Ot0, 1 G.Ot1, 2 G.Ot2; any other value leaves the slot unset
    Prio      slot index in that table
 */
VOID line_mode_set(ULONG Ot_no, ULONG Prio);

/*
    zeroes both Null_prim tags
 */
VOID Line_work_init(VOID);

#endif // LINE_SCR_H
