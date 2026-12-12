/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\TRANS.H
 */

#ifndef TRANS_H
#define TRANS_H

#include "TYPES.H"

#include <LIBGPU.H>
#include "ESP.H"

typedef struct TRANS
{
    POLY_FT4 Prim_poly_ft4[2][384]; // POLY_FT4 quads, one buffer per Cbuf_id
    POLY_FT4* pPoly_ft4_keep;       // next free quad in the current buffer
} TRANS;

/*
    per-frame transform step: draws the effect sprites, then raises Poly_ft4_count
    to the number of quads used in this frame's buffer if that is larger
 */
VOID Prim_trans(VOID);

/*
    sets the keep pointer to the start of the current frame's POLY_FT4 buffer
 */
VOID Trans_pointer_set(VOID);

#ifdef _TRANS_C_

/*
    loads the GTE rotation and translation from the world-space matrix GsWSMATRIX; no caller
 */
static inline VOID Trans_ws_set(VOID);

#endif      // _TRANS_C_

/*
    builds POLY_FT4 quads for the visible effect sprites Esp[95] down to Esp[0] (ESP_BE_DRAW
    set in Be_flg, inside the current camera cut, sprites in the current frame), with
    Esp_trans_3d for ESP_BE_ROT3D effects, else Esp_trans_main, and a second set for
    the mirror when it applies. an effect that does not fit in the buffer gets
    Be_flg = ESP_BE_FREE
 */
VOID Eff_sprt_trans(VOID);

/*
    builds screen-aligned quads around the effect's projected position; none when depth < 512

    pP          first quad to fill (nSpr quads are written)
    pEff        effect to draw
    Def_size    sprite size in texels (Twh of the animation frame)
    nSpr        number of sprites
    Projection  projection distance from the cut's ViewR
    pOt         ordering table of the draw buffer
    H_clarity   packet code byte: 0x2E semi-transparent, 0x2C opaque
    pG_offset   first sprite geometry index in pEff->pSprg
 */
VOID Esp_trans_main(POLY_FT4* pP, ESP_WORK* pEff, ULONG Def_size, ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset);

/*
    like Esp_trans_main, in effect space; drops the remaining quads when a quad's depth / 4 is below 128

    pP          first quad to fill (nSpr quads are written)
    pEff        effect to draw
    Def_size    sprite size in texels (Twh of the animation frame)
    nSpr        number of sprites
    Projection  projection distance from the cut's ViewR, used as Projection / 16
    pOt         ordering table of the draw buffer
    H_clarity   packet code byte: 0x2E semi-transparent, 0x2C opaque
    pG_offset   first sprite geometry index in pEff->pSprg
 */
VOID Esp_trans_3d(POLY_FT4* pP, ESP_WORK* pEff, ULONG Def_size, ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset);

/*
    sets the tag length, colour and code of every quad in both buffers, then
    resets the keep pointer
 */
VOID Trans_work_init(VOID);

#endif      // TRANS_H
