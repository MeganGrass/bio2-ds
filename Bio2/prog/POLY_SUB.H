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

// Polygon effect work blocks: KI holds four corner vectors and two flat quads; KI2 adds three
// matrices and two offsets for the two-quad variant, and KI2_LINE_F3 holds the line primitives
// of that variant. POLY_EFF and POLY_EFF2 are the timed polygon effects handled in POLY_SUB.C.
// None of the three types below are instantiated anywhere in the tree.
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
    CHAR Be_flg;      // nonzero while the effect is active
    SCHAR _R0;        // unused reserved byte
    SHORT Pos_x;      // position x
    SHORT Pos_y;      // position y
    SHORT Pos_z;      // position z
    CHAR _R1;         // unused reserved byte
    CHAR _R2;         // unused reserved byte
    ULONG Rgb;        // flat quad colour
    POLY_GT4 Prim[2]; // the two quad primitives sorted by Sort_poly_eff
};

struct tagPOLY_EFF2
{
    SVECTOR Sv0;       // quad 0 corner 0, set by Move_poly_eff2
    SVECTOR Sv1;       // quad 0 corner 1
    SVECTOR Sv2;       // quad 0 corner 2
    SVECTOR Sv3;       // quad 0 corner 3, chains into the next slot's base point
    SVECTOR Sv4;       // quad 1 corner 0
    SVECTOR Sv5;       // quad 1 corner 1
    POLY_GT4 Prim0[2]; // quad 0's two primitives, sorted by Sort_poly_eff2
    POLY_GT4 Prim1[2]; // quad 1's two primitives, sorted by Sort_poly_eff2
    SHORT Cdir_x;      // facing direction x, consumed by RotMatrix in Move_poly_eff2
    SHORT Cdir_y;      // facing direction y
    SHORT Cdir_z;      // facing direction z
    UCHAR Be_flg;      // nonzero while the slot is active
    CHAR dummy00;      // unused padding byte
    SHORT Pos_x;       // position x
    SHORT Pos_y;       // position y
    SHORT Pos_z;       // position z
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
    CHAR Be_flg;      // 1 once the eight slots are placed; set every call by Move_poly_eff2
    CHAR Id;          // slot identifier
    CHAR _R0;         // 0 before the first call, 1 after; selects init vs. placement in Move_poly_eff2
    CHAR _R1;         // cleared by Poly_eff2_init, never read
    SCHAR Timer1;     // cleared by Poly_eff2_init, never read
    CHAR _R2;         // cleared by Poly_eff2_init, never read
    SHORT Timer0;     // cleared by Poly_eff2_init, never read
    UCHAR Pe_top_no;  // top slot number in the Poly_eff2 ring
    UCHAR Use_Pe_num; // number of slots in use
    USHORT dummy00;   // unused padding word
};

extern SVECTOR Poly_test4[4];         // base quad used by Set_poly_eff/Sort_poly_eff
extern CHAR ascii_tbl2[20];           // 16 characters plus NUL terminator
extern POLY_EFF2_WORK Poly2_work[16]; // per-slot state driving Move_poly_eff2
extern POLY_EFF Poly_eff[32];         // single-slot polygon effect (see Poly_eff_init)
extern POLY_EFF2 Poly_eff2[32];       // 32-slot polygon effect array driven by Poly2_work

/*
    resets all 32 POLY_EFF2 slots: sets up each slot's four GT4 primitives,
    resets its six colour words to mid grey (0x808080), and clears its
    Be_flg and timers so no slot is active
 */
VOID Poly_eff2_init(VOID);

/*
    first call places the eight POLY_EFF2 slots' textures, UVs and
    tpage/clut setup (Poly2_work[0]._R0 == 0); every call after that places
    each slot with a random heading, starting at the player and chaining
    from the previous slot's Sv3
 */
VOID Move_poly_eff2(VOID);

/*
    projects each active POLY_EFF2 slot's two quads and inserts them into
    the OT by depth; stops at the first slot whose Be_flg is clear
 */
VOID Sort_poly_eff2(VOID);

/*
    resets Poly_eff[0] (Be_flg, reserved bytes, colour and both GT4 quads);
    the loop runs 32 times but never advances past slot 0
 */
VOID Poly_eff_init(VOID);

/*
    sets up Poly_eff[0]'s two semi-transparent quads (tpage/clut/UV and a
    four-step grey gradient), clears its direction and position, and points
    pSv4 at Poly_test4
 */
VOID Set_poly_eff(VOID);

/*
    projects Poly_eff[0]'s base quad (via pSv4) into screen space and
    inserts it into the OT by depth
 */
VOID Sort_poly_eff(VOID);

#endif // POLY_SUB_H
