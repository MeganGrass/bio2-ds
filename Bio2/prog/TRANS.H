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

// no code uses this struct
struct tagT_WORK
{
    ULONG tag;  // +0x00
    UCHAR D0;   // +0x04
    UCHAR D1;   // +0x05
    UCHAR D2;   // +0x06
    UCHAR Code; // +0x07
    MATRIX M;   // +0x08
};

// polygon transform buffers: two frames of POLY_FT4 quads, double-buffered by Cbuf_id, and the keep
// pointer marking the next free quad in the current frame
struct TRANS
{
    POLY_FT4 Prim_poly_ft4[2][384]; // double-buffered POLY_FT4 work area
    POLY_FT4* pPoly_ft4_keep;       // next free quad in the current buffer

    // never read or written; keeps the struct's extent so the next global lands at its fixed offset
    UCHAR Unknown_tail[4];
};

extern TRANS Trans;          // transform work buffer, 2 x 384 POLY_FT4 plus the keep pointer
extern ULONG Poly_ft4_count; // most POLY_FT4 entries used in any frame; written by Prim_trans, not used elsewhere

/*
    per-frame transform step: runs the effect sprite pass, then raises Poly_ft4_count to the
    number of quads used in this frame's buffer if that is larger
 */
VOID Prim_trans(VOID);

/*
    sets the keep pointer to the head of the current frame's POLY_FT4 buffer
 */
VOID Trans_pointer_set(VOID);

/*
    effect sprite pass over Esp[95] down to Esp[0]: for each entry with Be_flg bits 0xA000 set,
    visible in the current cut and with sprites in its current frame, builds quads with
    Esp_trans_3d (Be_flg 0x200) or Esp_trans_main, a second time for the mirror when it applies.
    an entry whose quads do not fit in the buffer has Be_flg cleared
 */
VOID Eff_sprt_trans(VOID);

/*
    screen-aligned sprites: projects only the effect position and lays the nSpr quads out
    around it in screen space, scaled by depth, Mag and Transx/Transy. all go into one
    ordering-table slot; nothing is linked when the depth is below 512. H_clarity is the packet
    code byte, pG_offset the first sprite geometry index
 */
VOID Esp_trans_main(POLY_FT4* pP, ESP_WORK* pEff, ULONG Def_size, ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset);

/*
    sprites in effect space: builds each quad's four corners in the z = 0 plane and projects them
    with the matrices loaded in the GTE, one ordering-table slot per quad by the first corner's
    depth. when that depth / 4 is below 128 it returns at once, dropping the remaining quads.
    parameters as for Esp_trans_main
 */
VOID Esp_trans_3d(POLY_FT4* pP, ESP_WORK* pEff, ULONG Def_size, ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset);

/*
    sets the tag length, colour and code of every quad in both POLY_FT4 buffers, then resets the
    keep pointer
 */
VOID Trans_work_init(VOID);

#ifdef _TRANS_C_

/*
    sets the GTE rotation and translation matrices to the world-space matrix. no caller
 */
static inline VOID Trans_ws_set(VOID);

#endif      // _TRANS_C_

#endif /* TRANS_H */
