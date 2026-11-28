/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SCA.H
 */

#ifndef SCA_H
#define SCA_H

#include <LIBGPU.H>
#include "DEF\TYPES.H"

// Types migrated from DATA.H.

struct tagSCA_DATA
{
    SHORT X;                // box left edge, world X
    SHORT Z;                // box near edge, world Z
    USHORT W;               // box width along X
    USHORT D;               // box depth along Z
    USHORT Id;              // shape code (low nibble) plus collision-test flag bits
    USHORT Type;            // bits 0-3 area mask, bits 4-5 slope/stairs direction, bits 6-10 floor levels, bits 11-15 steps of 100
    ULONG Floor;            // floor bitmask this entry belongs to
};

struct tagSCA_HEAD
{
    SHORT Cx;               // X that splits the room into area quadrants (same offset as an entry's X)
    SHORT Cz;               // Z that splits the room into area quadrants (same offset as an entry's Z)
    ULONG Num;              // number of SCA_DATA entries in the list, header included
    LONG Ceiling;           // initial value of Ceiling in Sca_get_ground
    ULONG Dummy;            // unused
};

// no code in Bio2 uses this struct
struct tagDISP_POLY
{
    SHORT Xmax;
    SHORT Ymax;
    SHORT Xmin;
    SHORT Ymin;
    UCHAR Atari;
    UCHAR Area;
    USHORT Id;
    UCHAR High;
    UCHAR Shape;
    USHORT Dummy16;
    ULONG Floor;
    POLY_G3 Poly[10];
};

// no code in Bio2 uses this struct
struct tagSC_UTIL
{
    LONG Max;
    CHAR Rno_0;
    CHAR Rno_1;
    CHAR Rno_2;
    CHAR Rno_3;
    CHAR Rno_4;
    CHAR Rno_5;
    CHAR Rno_6;
    CHAR Rno_7;
    LONG Viewx;
    LONG Viewy;
    LONG Viewz;
    LONG Gx;
    LONG Gy;
    LONG Dxmax;
    LONG Dxmin;
    LONG Dymax;
    LONG Dymin;
    LONG Bg_bak;
    SHORT No;
    SHORT Sort_flr;
    SHORT Aspd;
    CHAR Timer;
    CHAR Comp_sw;
    SHORT Cent_X;
    SHORT Cent_Y;
    SHORT Num[4];
    SHORT StoreXmax;
    SHORT StoreYmax;
    SHORT StoreXmin;
    SHORT StoreYmin;
    LINE_F2 Line[4][3];
    UCHAR LineDispFlg[4];
    UCHAR Ldisp_flg;
    UCHAR Bk_ldisp_flg;
    UCHAR Ddisp_flg;
    UCHAR Adisp_flg;
    CHAR Ceil_M10;
    CHAR Ceil_M1;
    CHAR Ceil_CM10;
    CHAR Ceil_CM1;
    LONG Ceil_height;
};

// Cross-module globals, defined in SCA.C. World Y grows downward.
extern LONG Ceiling;            // largest bottom Y of the entries with bottom at or above the position, from the room header's Ceiling; set by Sca_get_ground
extern LONG Ground_in_flg;      // set by Sca_get_ground: bit 0 position Y > 0 or inside a box, bit 1 position above the bottom of a box that holds it or tops out at it
extern LONG Ground_in_pos;      // smallest (highest) top Y of the boxes that hold the position, 0 if none; set by Sca_get_ground
extern LONG Ceiling_in_pos;     // largest bottom Y of the bit 1 boxes, from the room header's Ceiling; set by Sca_get_ground

/*
    returns the one-bit area mask (1, 2, 4 or 8) of the quadrant of (X, Z)
    around (Sx, Sz): X < Sx adds 1 to the bit number and Z < Sz adds 2.
    the mask is tested against SCA_DATA.Type
*/
ULONG Sca_get_area(LONG X, LONG Z, LONG Sx, LONG Sz);

/*
    tests a box of half width R at pPos against the map entries of its
    area. entries need an Id bit in Flg & 0xFFFF, none of the Flg >> 16
    bits and a Floor bit; each match is listed in G.pSca_hit_data (no
    count limit). with Flg >> 16 nonzero the shape handler pushes G.pEm
    out, its movement is added to Pos_x/z and Base_pos_x/z, and the result
    is 1 if any handler returned nonzero. otherwise the result ORs 1
    (shapes 0, 7, 8, and 1-6 when their test passes, which uses G.pEm->Atd
    rather than pPos), 3 (shape 9), 4 (shape 10), 8 (shape 11) and 0x10
    (shape 12, which also sets pStairs). an odd R is recomputed from
    G.pEm's box and heading and kept for the later entries
*/
ULONG Sca_ck_hit(VECTOR* pPos, LONG R, ULONG Floor, ULONG Flg);

/*
    tests an object model's box (nothing if Be_flg bit 3 is set) against
    the map entries of its area that have Id bit 0x4000, none of the Flg
    bits and the model's floor, all as boxes. returns bit 2 for shape 10,
    bit 0 for any other shape; for those, a nonzero Flg also pushes the
    model out with Sca_hit_box. Att is not read
*/
ULONG Sca_ck_hit_om(OBJ_MODEL_WORK* pOm, ULONG Att, ULONG Flg);

/*
    finds on each axis the shorter move (X with Atd[0].W, Z with R) that
    puts the enemy box just outside the map box, and applies the pair
    through Sca_hosei_box
*/
ULONG Sca_hit_box2(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    pushes the enemy box out of a map box on each axis on which the saved
    position (Sca_old_x/z) did not overlap it, placing it just outside, on
    the side opposite to the movement. a saved offset (position + half
    width - box edge) of exactly -1 or span + 1 selects that axis alone,
    Z overriding X. when no axis is selected, returns Sca_hit_box2
    instead; otherwise returns 1. R is only passed to Sca_hit_box2
*/
ULONG Sca_hit_box(ENEMY_WORK* pEm, LONG R, SCA_DATA* pScd);

/*
    applies a correction (X, Z) to Atd[0], judged against the movement
    from Sca_old_x/z. if neither axis opposes the movement, applies only
    the smaller of the two. if exactly one opposes it, applies that one
    when it is at most 400. otherwise applies the smaller of the two when
    it is at most 800, else restores the saved position. pOld is not read;
    always returns 1
*/
ULONG Sca_hosei_box(ENEMY_WORK* pEm, SVECTOR* pOld, LONG X, LONG Z);

/*
    diagonal wall from (X, Z + D) to (X + W, Z), solid on the +X/+Z
    side. returns 0 when Atd[0] is not past the line widened by R. if the
    saved position was already on the solid side, returns Sca_hit_box
    inside the box range, else 1 without moving. otherwise pushes
    perpendicular to the wall, restoring the saved position when a push
    exceeds 400 or the side test (made on the position before the push)
    fails, and returns 1
*/
ULONG Sca_hit_naname_a(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    returns 1 when pPos is on the +X/+Z side of the naname_a diagonal,
    widened by R
*/
ULONG Sca_ck_naname_a(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    as Sca_hit_naname_a for a diagonal wall from (X, Z) to
    (X + W, Z + D), solid on the -X/+Z side
*/
ULONG Sca_hit_naname_b(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    returns 1 when pPos is on the -X/+Z side of the naname_b diagonal,
    widened by R
*/
ULONG Sca_ck_naname_b(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    as Sca_hit_naname_a for a diagonal wall from (X, Z) to
    (X + W, Z + D), solid on the +X/-Z side
*/
ULONG Sca_hit_naname_c(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    returns 1 when pPos is on the +X/-Z side of the naname_c diagonal,
    widened by R
*/
ULONG Sca_ck_naname_c(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    as Sca_hit_naname_a for a diagonal wall from (X, Z + D) to
    (X + W, Z), solid on the -X/-Z side
*/
ULONG Sca_hit_naname_d(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    returns 1 when pPos is on the -X/-Z side of the naname_d diagonal,
    widened by R: z - (Z - R) <
    (x - (X + W + R)) * (-D - 2R) / (W + 2R).
    kept as one expression with a plain signed divide for code generation
*/
ULONG Sca_ck_naname_d(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    diamond obstacle (vertices at the box edge midpoints): the quadrant of
    Atd[0] around the centre selects an edge. returns 0 when the enemy is
    outside it; otherwise pushes out perpendicular to the edge, restores
    the saved position if a push exceeds 400 or it ends on the wrong side,
    and returns 1. the edge tests add Atw_x/z to Atd[0].X/Z, which
    Oba_set_ofs already includes
*/
ULONG Sca_hit_hishi(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    returns 1 when pPos is inside the diamond, each edge widened by R
*/
ULONG Sca_ck_hishi(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    circle of radius W / 2 centred at (X + W / 2, Z + W / 2): if the enemy
    circle of radius R overlaps it, pushes Atd[0] out along the line of
    centres (8 is added to each offset component) and returns 1, else 0
*/
ULONG Sca_hit_circle(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    returns 1 when a circle of radius R at pPos overlaps the circle of
    radius W / 2 at (X + W / 2, Z + W / 2)
*/
ULONG Sca_ck_circle(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    rounded-end obstacle lying along X: within D / 2 of either end calls
    Sca_hit_circle on a scratch circle of diameter D at that end, between
    them calls Sca_hit_box. no return statement: the caller gets whatever
    the callee left as its result (nothing is called in the fourth zone,
    possible only when W < D)
*/
ULONG Sca_hit_koban_x(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    overlap test for the shape of Sca_hit_koban_x: the middle zone returns
    1, the end zones return Sca_ck_circle; used by Sca_get_ground. no
    return value is set in the fourth zone
*/
ULONG Sca_ck_koban_x(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    Sca_hit_koban_x with the long axis along Z and circles of diameter W;
    likewise has no return statement
*/
ULONG Sca_hit_koban_z(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Sca_ck_koban_x with the long axis along Z and circles of diameter W
*/
ULONG Sca_ck_koban_z(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    slope along Z (Type bit 5 set) or X. if the saved position is outside
    the box on the other axis (widened by R), returns Sca_hit_box. else,
    with Atd[0] outside the box on the slope axis, snaps nFloor and Pos_y
    to the nearest floor level; inside it, sets Pos_y from the slope
    surface and nFloor from Pos_y. returns 1. the X-slope test adds Atw_z
    to Sca_old_z, which already includes it
*/
ULONG Sca_hit_slope(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    when Atd[0] is in the stairs' entry range (returns 0 otherwise), puts
    the enemy in Routine_1 7 (26 when Routine_0 is 4) with Routine_2 0,
    sets Timer0 to the facing, Timer1 to the floor levels - 1 and Timer2
    to 0 or 1 from the end entered and Type bit 4, moves Atd[0] to R
    outside that end, sets Be_flg bit 3 and STAT_PL_BUSY, and returns 1
*/
ULONG Sca_hit_stairs(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    curved surface of radius D / 2 running along X: when Atd[0].Z is more
    than D / 4 from the centre line, adds a correction to Pos_y; then, if
    more than 10 units off the radius, moves Atd[0].Z and Pos_y radially
    onto it. R is not read; returns 1. Atw_z is added to Atd[0].Z, which
    already includes it
*/
ULONG Sca_hit_curve(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    returns the Y offset (+Y is down, clamped to 0..0x708) of the slope
    surface below the entry's top level: it grows linearly along the axis
    and direction given by Type bits 4-5. R is only the result variable;
    the value passed in is not used
*/
LONG Sca_get_slope_high(LONG Pos_x, LONG Pos_z, LONG R, SCA_DATA* pT_xz);

/*
    returns the Y offset (+Y is down) of the stairs surface below the top
    level: 0x1C2 for each whole 0x21C of run from the edge given by Type
    bits 4-5, clamped to 0..Low_y - High_y
*/
LONG Sca_get_stairs_high(VECTOR* pPos, LONG Low_y, LONG High_y, SCA_DATA* pT_xz);

/*
    returns the world Y of the curved surface at pPos->vz: Low_y - D / 2
    plus the half chord of the radius D / 2 circle around the box's centre
    Z. High_y is not read
*/
LONG Sca_get_curve_high(VECTOR* pPos, LONG Low_y, LONG High_y, SCA_DATA* pT_xz);

/*
    returns the ground Y at pPos: the smallest (highest) surface Y at or
    below it found among object-model boxes (only when Flg is 0) and the
    map entries with an Att bit (shape 10 excluded), starting from 0.
    inside a box, that box counts as ground at pPos->vy - 1 (object
    models only). also sets Ground_in_flg, Ground_in_pos, Ceiling and
    Ceiling_in_pos
*/
LONG Sca_get_ground(VECTOR* pPos, LONG R, ULONG Att, ULONG Flg);

/*
    returns which side of a box pPos faces, split along its diagonals:
    0 the +X edge, 1 the -Z edge, 2 the -X edge, 3 the +Z edge
*/
USHORT Sca_get_dir(VECTOR* pPos, SCA_DATA* pT_xz);

/*
    Sca_get_dir_super_tmp in the plane chosen from pSuper's orientation:
    Get_axis (0 X/Z, 1 Z/Y, 2 Y/X) when Flg is 0, else Get_axis2 (two per
    plane in the same order, the odd values mirroring the code as
    (-dir) & 3). there is no default return
*/
LONG Sca_get_dir_super(VECTOR* pPos, SCA_DATA* pSca_dat, MATRIX* pSuper, ULONG Flg);

/*
    Sca_get_dir on plain coordinates: point (X, Z) against the rectangle
    (Sx, Sz) of size Sw by Sd in the caller's plane
*/
USHORT Sca_get_dir_super_tmp(LONG X, LONG Z, LONG Sx, LONG Sz, LONG Sw, LONG Sd);

/*
    rotates (0, -0x7FFF, 0) by pM and returns 2 if |z| > 0x4000, else 1 if
    |x| > 0x4000, else 0
*/
ULONG Get_axis(MATRIX* pM);

/*
    rotates (0, 0x7FFF, 0) by pM and returns the last matching of: 1
    y < -0x4000, 2 x > 0x4000, 3 x < -0x4000, 4 z > 0x4000,
    5 z < -0x4000; 0 if none match
*/
ULONG Get_axis2(MATRIX* pM);

/*
    returns the edge coordinate for a Sca_get_dir code: 0 X + W, 1 Z, 2 X,
    3 Z + D. no return value is set for any other Dir
*/
LONG Sca_get_pos(LONG Dir, SCA_DATA* pSca_dat);

/*
    writes into one component of pVec the coordinate of the box edge that
    pPos faces, in the plane selected by Get_axis(pSuper)
*/
VOID Sca_get_pos_super(VECTOR* pPos, SCA_DATA* pSca_dat, MATRIX* pSuper, VECTOR* pVec);

/*
    runs the Sca_get_dir_super_tmp side test (repeated inline) and stores
    the selected edge coordinate in *pX (codes 0, 2) or *pZ (codes 1, 3).
    no return statement; Sca_get_pos_super does not read the result
*/
USHORT Sca_get_pos_super_tmp(LONG X, LONG Z, LONG Sx, LONG Sz, LONG Sw, LONG Sd, LONG* pX, LONG* pZ);

/*
    returns 1 if the segment pV1-pV2 is blocked by a map entry with an Att
    bit and a shape not skipped by Sca_no_ck_tbl: it has an end inside the
    box in X/Z or crosses a box diagonal. with Flg set the Z/Y and Y/X projections
    must pass too, and the entry is ignored when the end-inside test
    succeeds in all three projections. else returns 0
*/
ULONG Sca_ck_line(VECTOR* pV1, VECTOR* pV2, ULONG Att, ULONG Flg);

/*
    returns the top Y of a map entry (zero or negative): -0x708 per floor
    level (Type bits 6-10) and -100 per step (bits 11-15)
*/
LONG Sca_get_high(SCA_DATA* pSca_dat);

/*
    returns the bottom Y of a map entry: -0x708 for each zero bit below
    the lowest set bit of Floor
*/
LONG Sca_get_low(SCA_DATA* pSca_dat);

/*
    lists in G.pSca_hit_data, null terminated, the map entries matching
    the Area, Att and Floor masks, with no position test. stops after 32,
    when the terminator has been written one past the 32-entry list
*/
VOID Sca_search(ULONG Area, LONG Att, ULONG Floor);

// Global defined in SCA.C.
extern SCA_DATA* pStairs;      // last shape 12 (stairs) entry matched by Sca_ck_hit with Flg >> 16 zero

#endif // SCA_H
