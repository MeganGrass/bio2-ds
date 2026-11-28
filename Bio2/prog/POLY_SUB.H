/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\POLY_SUB.H
 */

#ifndef POLY_SUB_H
#define POLY_SUB_H

#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "DEF\TYPES.H"

// Polygon effect work blocks. KI, KI2 and KI2_LINE_F3 are not instantiated anywhere in the
// tree; POLY_EFF and POLY_EFF2 are the polygon effects handled in POLY_SUB.C.
struct tagKI
{
    SVECTOR v0;      // corner vector 0
    SVECTOR v1;      // corner vector 1
    SVECTOR v2;      // corner vector 2
    SVECTOR v3;      // corner vector 3
    POLY_F4 prim[2]; // flat quad primitives
};

struct tagKI2
{
    PRIM_F4 prim[2];  // flat quad primitives, first set
    PRIM_F4 prim1[2]; // flat quad primitives, second set
    MATRIX wm0;       // world matrix 0
    MATRIX wm1;       // world matrix 1
    MATRIX wm2;       // world matrix 2
    SVECTOR off0;     // offset 0
    SVECTOR off1;     // offset 1
};

struct tagKI2_LINE_F3
{
    PRIM_LINE_F3 prim[2]; // line primitives
};

struct tagPOLY_EFF
{
    SVECTOR* pSv4;    // base quad's four corner vectors, set by Set_poly_eff to Poly_test4
    SHORT Cdir_x;     // facing direction x, consumed by RotMatrix in Sort_poly_eff
    SHORT Cdir_y;     // facing direction y
    SHORT Cdir_z;     // facing direction z
    CHAR Be_flg;      // cleared by Poly_eff_init, never read
    SCHAR R0;         // cleared by Poly_eff_init, never read
    SHORT Pos_x;      // cleared by Set_poly_eff, never read
    SHORT Pos_y;      // cleared by Set_poly_eff, never read
    SHORT Pos_z;      // cleared by Set_poly_eff, never read
    CHAR R1;          // cleared by Poly_eff_init, never read
    CHAR R2;          // cleared by Poly_eff_init, never read
    ULONG Rgb;        // set to mid grey by Poly_eff_init, never read
    POLY_GT4 Prim[2]; // the two quad primitives sorted by Sort_poly_eff
};

struct tagPOLY_EFF2
{
    SVECTOR Sv0;       // quad 0 corner 0, set by Move_poly_eff2
    SVECTOR Sv1;       // quad 0 corner 1
    SVECTOR Sv2;       // quad 0 corner 2, also quad 1 corner 0
    SVECTOR Sv3;       // quad 0 corner 3, also quad 1 corner 1; chains into the next slot's base point
    SVECTOR Sv4;       // quad 1 corner 2
    SVECTOR Sv5;       // quad 1 corner 3
    POLY_GT4 Prim0[2]; // quad 0's two primitives, sorted by Sort_poly_eff2
    POLY_GT4 Prim1[2]; // quad 1's two primitives, sorted by Sort_poly_eff2
    SHORT Cdir_x;      // facing direction x, consumed by RotMatrix in Move_poly_eff2
    SHORT Cdir_y;      // facing direction y
    SHORT Cdir_z;      // facing direction z
    UCHAR Be_flg;      // set by Move_poly_eff2's setup pass; Sort_poly_eff2 stops at a clear bit 0
    CHAR dummy00;      // unused padding byte
    SHORT Pos_x;       // no access found
    SHORT Pos_y;       // no access found
    SHORT Pos_z;       // no access found
    SHORT dummy01;     // unused padding word
    ULONG Rgb0;        // quad 0 corner 0 colour, reset to mid grey by Poly_eff2_init
    ULONG Rgb1;        // quad 0 corner 1 colour
    ULONG Rgb2;        // quad 0 corner 2 colour
    ULONG Rgb3;        // quad 0 corner 3 colour
    ULONG Rgb4;        // quad 1 corner 2 colour
    ULONG Rgb5;        // quad 1 corner 3 colour
};

struct tagPOLY_EFF2_WORK
{
    CHAR Be_flg;      // set to 1 by every Move_poly_eff2 call, never read
    CHAR Id;          // no access found
    CHAR R0;          // 0 = Move_poly_eff2 runs its setup pass first, 1 = placement only, other = nothing
    CHAR R1;          // cleared by Poly_eff2_init, never read
    SCHAR Timer1;     // cleared by Poly_eff2_init, never read
    CHAR R2;          // cleared by Poly_eff2_init, never read
    SHORT Timer0;     // cleared by Poly_eff2_init, never read
    UCHAR Pe_top_no;  // no access found
    UCHAR Use_Pe_num; // no access found
    USHORT dummy00;   // unused padding word
};

extern SVECTOR Poly_test4[4];         // base quad used by Set_poly_eff/Sort_poly_eff
extern CHAR ascii_tbl2[20];           // 16 characters, the rest zero; no reference found
extern POLY_EFF2_WORK Poly2_work[16]; // Move_poly_eff2 state; only entry 0 is used by it
extern POLY_EFF Poly_eff[32];         // polygon effect; only slot 0 is accessed
extern POLY_EFF2 Poly_eff2[32];       // 32-slot two-quad polygon effect array

/*
    clears 32 POLY_EFF2 slots (Be_flg, four GT4 primitives, six colour words
    set to mid grey 0x808080) and the Be_flg, R0-R2 and timers of 32
    Poly2_work entries; Poly2_work has only 16, so the loop writes past its
    end. no caller found
 */
VOID Poly_eff2_init(VOID);

/*
    while Poly2_work[0].R0 is 0, first sets up slots 0-7 (primitives, UVs,
    tpage/clut, Be_flg, zero direction) and sets R0 to 1. then places eight
    slots as a chain of segments, each heading a random -64..+63 off the
    player's Cdir_y, starting 2000 above the player (Sv4 takes all three
    components from the base x). the slot pointer is not rewound after the
    setup pass, so that call places slots 8-15; later calls place slots 0-7.
    an R0 other than 0 or 1 places nothing. no caller found
 */
VOID Move_poly_eff2(VOID);

/*
    projects each POLY_EFF2 slot's two quads with the GsWSMATRIX rotation
    (the GTE translation is not set here) and adds them to the OT by depth;
    returns at the first slot whose Be_flg bit 0 is clear. no caller found
 */
VOID Sort_poly_eff2(VOID);

/*
    resets Poly_eff[0] (Be_flg, reserved bytes, colour and both GT4 quads);
    the loop runs 32 times but never advances past slot 0. no caller found
 */
VOID Poly_eff_init(VOID);

/*
    sets up Poly_eff[0]'s two semi-transparent quads (tpage/clut/UV and a
    four-step grey gradient), clears its direction and position, and points
    pSv4 at Poly_test4. no caller found
 */
VOID Set_poly_eff(VOID);

/*
    projects Poly_eff[0]'s base quad (via pSv4), rotated by its Cdir and
    placed at the player offset by +1000 x and -1000 y, and adds it to the
    OT by depth; Be_flg and Pos are not consulted. no caller found
 */
VOID Sort_poly_eff(VOID);

#endif // POLY_SUB_H
