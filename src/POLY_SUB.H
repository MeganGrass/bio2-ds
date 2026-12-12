/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\POLY_SUB.H
 */

#ifndef POLY_SUB_H
#define POLY_SUB_H

#include "TYPES.H"

#include <LIBGPU.H>
#include <LIBGTE.H>

typedef struct POLY_EFF
{
    SVECTOR* pSv4;      // base quad corners, set by Set_poly_eff to Poly_test4
    SHORT Cdir_x;       // facing direction x, rotation of Sort_poly_eff
    SHORT Cdir_y;       // facing direction y
    SHORT Cdir_z;       // facing direction z
    CHAR Be_flg;        // cleared by Poly_eff_init, never read
    SCHAR reserved0b;   // cleared by Poly_eff_init, never read
    SHORT Pos_x;        // cleared by Set_poly_eff, never read
    SHORT Pos_y;        // cleared by Set_poly_eff, never read
    SHORT Pos_z;        // cleared by Set_poly_eff, never read
    CHAR reserved12;    // cleared by Poly_eff_init, never read
    CHAR reserved13;    // cleared by Poly_eff_init, never read
    ULONG Rgb;          // set to grey 0x808080 by Poly_eff_init, never read
    POLY_GT4 Prim[2];   // quad primitive, one per draw buffer
} POLY_EFF;

typedef struct POLY_EFF2
{
    SVECTOR Sv0;        // quad 0 corner 0
    SVECTOR Sv1;        // quad 0 corner 1
    SVECTOR Sv2;        // quad 0 corner 2, also quad 1 corner 0
    SVECTOR Sv3;        // quad 0 corner 3, also quad 1 corner 1; base point of the next slot
    SVECTOR Sv4;        // quad 1 corner 2
    SVECTOR Sv5;        // quad 1 corner 3
    POLY_GT4 Prim0[2];  // quad 0 primitive, one per draw buffer
    POLY_GT4 Prim1[2];  // quad 1 primitive, one per draw buffer
    SHORT Cdir_x;       // facing direction x, rotation of Move_poly_eff2
    SHORT Cdir_y;       // facing direction y
    SHORT Cdir_z;       // facing direction z
    UCHAR Be_flg;       // bit 0: slot set up; Sort_poly_eff2 stops at the first clear one
    CHAR dummy00;       // padding
    SHORT Pos_x;        // unused
    SHORT Pos_y;        // unused
    SHORT Pos_z;        // unused
    SHORT dummy01;      // padding
    ULONG Rgb0;         // quad 0 corner 0 colour, grey 0x808080 after Poly_eff2_init
    ULONG Rgb1;         // quad 0 corner 1 colour
    ULONG Rgb2;         // quad 0 corner 2 colour
    ULONG Rgb3;         // quad 0 corner 3 colour
    ULONG Rgb4;         // quad 1 corner 2 colour
    ULONG Rgb5;         // quad 1 corner 3 colour
} POLY_EFF2;

typedef struct POLY_EFF2_WORK
{
    CHAR Be_flg;        // set to 1 by Move_poly_eff2, never read
    CHAR Id;            // unused
    CHAR Rno;           // Move_poly_eff2: 0 set up the slots first, 1 place only, other nothing
    CHAR reserved03;    // cleared by Poly_eff2_init, never read
    SCHAR Timer1;       // cleared by Poly_eff2_init, never read
    CHAR reserved05;    // cleared by Poly_eff2_init, never read
    SHORT Timer0;       // cleared by Poly_eff2_init, never read
    UCHAR Pe_top_no;    // unused
    UCHAR Use_Pe_num;   // unused
    USHORT dummy00;     // padding
} POLY_EFF2_WORK;

/*
    clears 32 POLY_EFF2 slots (Be_flg, the four GT4 primitives, colours to
    grey 0x808080) and 32 Poly2_work entries; Poly2_work has only 16, so the
    loop writes past its end. no caller found
 */
VOID Poly_eff2_init(VOID);

/*
    while Poly2_work[0].Rno is 0, sets up slots 0-7 (primitives, UVs,
    tpage/clut, Be_flg, zero direction) and sets Rno to 1. then places eight
    slots as a chain of segments, each heading a random -64..+63 off the
    player's Cdir_y, starting 2000 above the player (Sv4 takes all three
    components from the base x). the slot pointer is not rewound after the
    setup, so that call places slots 8-15; later calls place slots 0-7. an Rno
    other than 0 or 1 places nothing. no caller found
 */
VOID Move_poly_eff2(VOID);

/*
    projects each POLY_EFF2 slot's two quads with the GsWSMATRIX rotation (no
    GTE translation is set) and adds them to the OT by depth; returns at the
    first slot whose Be_flg bit 0 is clear. no caller found
 */
VOID Sort_poly_eff2(VOID);

/*
    resets Poly_eff[0] (Be_flg, reserved bytes, colour, both GT4 quads); the
    loop runs 32 times but never advances past slot 0. no caller found
 */
VOID Poly_eff_init(VOID);

/*
    sets up Poly_eff[0]'s two semi-transparent quads (tpage/clut/UV and a
    four-step grey gradient), clears its direction and position and points
    pSv4 at Poly_test4. no caller found
 */
VOID Set_poly_eff(VOID);

/*
    projects Poly_eff[0]'s base quad (via pSv4), rotated by its Cdir and placed
    at the player offset by +1000 x and -1000 y, and adds it to the OT by
    depth; Be_flg and Pos are not consulted. no caller found
 */
VOID Sort_poly_eff(VOID);

#endif      // POLY_SUB_H
