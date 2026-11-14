/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\TRANS.H
 */

#ifndef TRANS_H
#define TRANS_H

#include <LIBGPU.H>
#include <LIBGTE.H>
#include "DEF\TYPES.H"

// types migrated from DATA.H

struct tagT_WORK
{
    ULONG tag;  // ordering-table link/length tag word
    UCHAR D0;   // work byte 0
    UCHAR D1;   // work byte 1
    UCHAR D2;   // work byte 2
    UCHAR Code; // primitive code byte
    MATRIX M;   // transform matrix
};

// polygon transform buffers: two frames of POLY_FT4 quads, double-buffered by Cbuf_id, and the keep
// pointer marking the next free quad in the current frame
struct TRANS
{
    POLY_FT4 Prim_poly_ft4[2][384]; // double-buffered POLY_FT4 work area
    POLY_FT4* pPoly_ft4_keep;       // next free quad in the current buffer

    // no retail function reads or writes these bytes; keeps the struct's extent at the retail
    // offset of the next retail global
    UCHAR Unknown_tail[4];
};

extern TRANS Trans;          // transform work buffer, 2 x 384 POLY_FT4 plus the keep pointer
extern ULONG Poly_ft4_count; // high-water mark of POLY_FT4 entries used this frame, written by Prim_trans

/*
    per-frame transform step: runs the effect sprite pass, then records the high-water mark of
    polygons used this frame in Poly_ft4_count
 */
VOID Prim_trans(VOID);

/*
    sets the keep pointer to the head of the current frame's POLY_FT4 buffer
 */
VOID Trans_pointer_set(VOID);

/*
    effect sprite pass: turns each active ESP work item into POLY_FT4 quads via Esp_trans_main or
    Esp_trans_3d, depending on the item's animation sequence
 */
VOID Eff_sprt_trans(VOID);

/*
    builds POLY_FT4 quads for a run of 2D effect sprites and links them into the ordering table
 */
VOID Esp_trans_main(POLY_FT4* pP, ESP_WORK* pEff, ULONG Def_size, ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset);

/*
    builds POLY_FT4 quads for a run of GTE-projected effect sprites and links them into the ordering table
 */
VOID Esp_trans_3d(POLY_FT4* pP, ESP_WORK* pEff, ULONG Def_size, ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset);

/*
    clears both POLY_FT4 buffers to their default tag, colour and code, then resets the keep pointer
 */
VOID Trans_work_init(VOID);

#endif /* TRANS_H */
