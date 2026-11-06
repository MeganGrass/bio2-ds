/*
 * LINE_SCR.C - Line-scroll screen effects (quake and rasta wave)
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\LINE_SCR.C
 */
#include "TYPES.H"
#include "CONFIG.H"
#include <ASM.H>
#include <LIBGPU.H>
#include "LINE_SCR.h"
#include "MAIN.H"
#include "SCE1.H"
#include "flag.h"


/* DS 0x800dfd68 (Line) */
LINE_SCR Line;

/* DS 0x8009d9f4 (sin_tbl) */
/* signed char: DS reads it with lb; plain CHAR is unsigned in CCPSX */
signed char sin_tbl[256] = {
	3, 6, 9, 12, 15, 18, 21, 24, 28, 31, 34, 37, 40, 43, 46, 48,
	51, 54, 57, 60, 63, 65, 68, 71, 73, 76, 78, 81, 83, 85, 88, 90,
	92, 94, 96, 98, 100, 102, 104, 106, 108, 109, 111, 112, 114, 115, 117, 118,
	119, 120, 121, 122, 123, 124, 124, 125, 126, 126, 127, 127, 127, 127, 127, 127,
	127, 127, 127, 127, 127, 126, 126, 125, 124, 124, 123, 122, 121, 120, 119, 118,
	117, 115, 114, 112, 111, 109, 108, 106, 104, 102, 100, 98, 96, 94, 92, 90,
	88, 85, 83, 81, 78, 76, 73, 71, 68, 65, 63, 60, 57, 54, 51, 48,
	46, 43, 40, 37, 34, 31, 28, 24, 21, 18, 15, 12, 9, 6, 3, 0,
	-3, -6, -9, -12, -15, -18, -21, -24, -28, -31, -34, -37, -40, -43, -46, -48,
	-51, -54, -57, -60, -63, -65, -68, -71, -73, -76, -78, -81, -83, -85, -88, -90,
	-92, -94, -96, -98, -100, -102, -104, -106, -108, -109, -111, -112, -114, -115, -117, -118,
	-119, -120, -121, -122, -123, -124, -124, -125, -126, -126, -127, -127, -127, -127, -127, -127,
	-127, -127, -127, -127, -127, -126, -126, -125, -124, -124, -123, -122, -121, -120, -119, -118,
	-117, -115, -114, -112, -111, -109, -108, -106, -104, -102, -100, -98, -96, -94, -92, -90,
	-88, -85, -83, -81, -78, -76, -73, -71, -68, -65, -63, -60, -57, -54, -51, -48,
	-46, -43, -40, -37, -34, -31, -28, -24, -21, -18, -15, -12, -9, -6, -3, 0
};

/* DS 0x8009daf4 (quake_tbl1) */
UCHAR quake_tbl1[32] = {
	0, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0,
	0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0
};

/* DS 0x8009db14 (quake_tbl2) */
UCHAR quake_tbl2[32] = {
	0, 2, 0, 0, 0, 2, 0, 3, 1, 0, 0, 1, 0, 2, 0, 0,
	0, 2, 0, 0, 2, 1, 0, 2, 0, 2, 0, 0, 1, 1, 0, 2
};

/* Scr_rasta state: sinpuku, hacho and speed (DS 0x8009db34..0x8009db3c), then mode (DS 0x8009db40) */
static LONG   sinpuku = 64;	/* DS 0x8009db34: divisor for sin_tbl */
static LONG   hacho = 2;	/* DS 0x8009db38: phase step per line */
static LONG   speed = 2;	/* DS 0x8009db3c: phase advance per call */
static LONG   mode = 0;	/* DS 0x8009db40 */

/* Per-frame screen effect. STAT_QUAKE_SMALL selects amplitude 1 and STAT_QUAKE_LARGE amplitude 2
 * (small wins when both are set). With neither flag set there is nothing to draw. */
/* DS 0x8002aa28 (Scr_effect) */
/* STRICT */
VOID Scr_effect(VOID) {
	ULONG Amp;

	if (G.Status_flg & STAT_QUAKE_SMALL) {
		Amp = 1;
	} else if (G.Status_flg & STAT_QUAKE_LARGE) {
		Amp = 2;
	} else {
		return;
	}
	Scr_quake(Amp);
}

/* Quake: a 16-step cycle (Quake_ctr0) indexes a pair of offsets from quake_tbl1 (amplitude 1) or
 * quake_tbl2 (amplitude 2). Normal quake shifts all 240 lines by the same X/Y pair; the rasta flag
 * hands the same pair to Scr_rasta instead. */
/* DS 0x8002aa6c (Scr_quake) */
VOID Scr_quake(ULONG Amp) {
    ULONG Idx;
    LONG i;
    LONG D1;
    LONG D2;
    LONG Ofs;

    Line.Quake_ctr0 = (Line.Quake_ctr0 + 1) & 0xF;
    Idx = Line.Quake_ctr0;
    Idx *= 2;

    if (Amp == 1) {
        D1 = quake_tbl1[Idx];
        D2 = quake_tbl1[Idx + 1];
    } else {
        D1 = quake_tbl2[Idx];
        D2 = quake_tbl2[Idx + 1];
    }

    if (G.Status_flg & STAT_QUAKE_RASTA) {
        Scr_rasta(D1, D2);
        return;
    }

    Ofs = Main.pDb->Draw.ofs[1];

    line_mode_set(0, 7);

    i = 0;
    do {
        line_trans(i, -D1, D2, Ofs);

        i++;
    } while (i != 0xF0);

    line_scr_end();
}

/* Rasta wave: each of the 240 lines gets an X slide of -Amp_x and a Y copy offset taken from sin_tbl.
 * Line_ctr0 advances by speed every call, so the wave moves; hacho is the phase step between lines. */
/* DS 0x8002ab84 (Scr_rasta) */
/* STRICT */
VOID Scr_rasta(ULONG Amp_x, ULONG Amp_y) {
	LONG   i;
	ULONG  D0;
	LONG   Ofs;

	Line.Line_ctr0 += speed;
	D0 = Line.Line_ctr0;
	Ofs = ((Main.pDb)->Draw).ofs[1];
	line_mode_set(0, 7);
	i = 0;
	do {
		D0 = (D0 + hacho) & 0xff;
		line_trans(i, -Amp_x, (LONG)sin_tbl[D0] / sinpuku + Amp_y, (LONG)Ofs);
		i++;
	} while (i != 0xf0);
	line_scr_end();
}

/* Queue one scan-line move for line Line_no. A zero slide and copy offset is a no-op, and a positive
 * slide is skipped. The source row comes from Draw_ofs and Copy_ofs; rows past the 240-line field are
 * placed relative to the end of the field. Negative Copy_ofs links the move
 * into the ordering table; otherwise the move is chained after the previous one (pPrim_keep0). */
/* DS 0x8002ac94 (line_trans) */
void line_trans(long Line_no, long Slide_ofs, long Copy_ofs, long Draw_ofs)
{
	register DR_MOVE *pMove;
	RECT Rect;
	register unsigned long D0;
	register unsigned long Id;
	register long D1;
	register LINE_SCR *pLine;
	if ((Slide_ofs | Copy_ofs) != 0 && Slide_ofs <= 0) {

		pLine = &Line;
		D0 = Line_no + Draw_ofs;
		Id = G.Cbuf_id;


		pMove = &Line.Line_move[Id][Line_no];

		Rect.x = -Slide_ofs;
		Rect.w = Slide_ofs + 0x140;
		Rect.h = 1;

		D1 = Line_no + Copy_ofs;
		if (D1 >= 0xF0)

			Rect.y = Draw_ofs + 0xEF;
		else if (D1 < 0)

			Rect.y = Draw_ofs;
		else Rect.y = D0 + Copy_ofs;



		SetDrawMove(pMove, &Rect, 0, D0);

		if (Copy_ofs < 0) {
			addPrim(pLine->pOt, pMove);
			return;
		}
		catPrim(pLine->pPrim_keep0, pMove);

		pLine->pPrim_keep0 = (unsigned long *)pMove;
	}
}

/* Close the chain started by line_mode_set: put the saved link tag back on the last move so the
 * ordering table continues past the line effect. */
/* DS 0x8002addc (line_scr_end) */
/* STRICT */
VOID line_scr_end(VOID) {
	*Line.pPrim_keep0 = (*Line.pPrim_keep0 & 0xff000000) | (Line.Keep_tag0 & 0xffffff);
}

/* Pick the ordering-table slot the line effect is linked into, offset from Ot0[0] by Prio and by the
 * active buffer Id. Ot_no 0, 1 and 2 each have their own slot layout. For any other value DS skips the
 * slot computation and links through whatever the slot register still holds, so pOt is left unassigned
 * there. The buffer's null prim is linked into that slot and remembered for line_trans / line_scr_end. */
/* DS 0x8002ae10 (line_mode_set) */
VOID line_mode_set(ULONG Ot_no, ULONG Prio) {
	LINE_SCR *pLine;
	tagGLOBAL *pG;
	ULONG    *pOt;
	ULONG    *pNull;
	ULONG     Id;

	pG = &G;
	pLine = &Line;
	Id = G.Cbuf_id;
	/* the slot is relative to G (Ot0 and the other buffers that follow it) */
	switch (Ot_no) {
	case 0:
		pOt = &pG->Ot0[Id][Prio];
		break;
	case 1:
		pOt = &pG->Ot1[Id][Prio];
		break;
	case 2:
		pOt = &pG->Ot2[Id][Prio];
		break;
	}
	pNull = &pLine->Null_prim[Id];
	addPrim(pOt, pNull);
	pLine->Keep_tag0 = *pNull;
	pLine->pPrim_keep0 = pNull;
	pLine->pOt = pOt;
}

/* DS 0x8002aec8 (Line_work_init) */
/* STRICT */
VOID Line_work_init(VOID) {
	Line.Null_prim[0] = 0;
	Line.Null_prim[1] = 0;
}
