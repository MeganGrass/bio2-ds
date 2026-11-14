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
    USHORT Type;            // floor-level count/extra-step bits, plus per-shape flags
    ULONG Floor;            // floor bitmask this entry belongs to
};

struct tagSCA_HEAD
{
    SHORT Cx;               // room centre X, read in place of the first entry's X
    SHORT Cz;               // room centre Z, read in place of the first entry's Z
    ULONG Num;              // number of SCA_DATA entries in the list, header included
    LONG Ceiling;           // starting ceiling height for the room
    ULONG Dummy;            // unused
};

struct tagDISP_POLY
{
    SHORT Xmax;             //clip-rect right edge
    SHORT Ymax;             //clip-rect bottom edge
    SHORT Xmin;             //clip-rect left edge
    SHORT Ymin;             //clip-rect top edge
    UCHAR Atari;            //hit/collision flag
    UCHAR Area;             //quadrant/area mask
    USHORT Id;              //shape or object id
    UCHAR High;             //upper height bound
    UCHAR Shape;            //shape code
    USHORT Dummy16;         // unused
    ULONG Floor;            //floor bitmask
    POLY_G3 Poly[10];       //display polygons for the shape
};

struct tagSC_UTIL
{
    LONG Max;               //limit/max value
    CHAR Rno_0;             //room-history ring entry 0
    CHAR Rno_1;             //room-history ring entry 1
    CHAR Rno_2;             //room-history ring entry 2
    CHAR Rno_3;             //room-history ring entry 3
    CHAR Rno_4;             //room-history ring entry 4
    CHAR Rno_5;             //room-history ring entry 5
    CHAR Rno_6;             //room-history ring entry 6
    CHAR Rno_7;             //room-history ring entry 7
    LONG Viewx;             // view-space X
    LONG Viewy;             // view-space Y
    LONG Viewz;             // view-space Z
    LONG Gx;                //screen-space projection X
    LONG Gy;                //screen-space projection Y
    LONG Dxmax;             //display clip bound, max X
    LONG Dxmin;             //display clip bound, min X
    LONG Dymax;             //display clip bound, max Y
    LONG Dymin;             //display clip bound, min Y
    LONG Bg_bak;            //saved background value
    SHORT No;               //index/number
    SHORT Sort_flr;         //floor used for sort order
    SHORT Aspd;             //acceleration speed
    CHAR Timer;             //countdown timer
    CHAR Comp_sw;           //compare switch/flag
    SHORT Cent_X;           //centre X
    SHORT Cent_Y;           //centre Y
    SHORT Num[4];           //per-plane counts
    SHORT StoreXmax;        //saved clip bound, max X
    SHORT StoreYmax;        //saved clip bound, max Y
    SHORT StoreXmin;        //saved clip bound, min X
    SHORT StoreYmin;        //saved clip bound, min Y
    LINE_F2 Line[4][3];     //display line segments, 4 planes by 3 lines
    UCHAR LineDispFlg[4];   //per-plane line-display flag
    UCHAR Ldisp_flg;        //line display flag
    UCHAR Bk_ldisp_flg;     //previous line display flag
    UCHAR Ddisp_flg;        //display flag
    UCHAR Adisp_flg;        //area display flag
    CHAR Ceil_M10;          //ceiling height, metres tens digit
    CHAR Ceil_M1;           //ceiling height, metres units digit
    CHAR Ceil_CM10;         //ceiling height, centimetres tens digit
    CHAR Ceil_CM1;          //ceiling height, centimetres units digit
    LONG Ceil_height;       //ceiling height value
};

// Cross-module globals, defined in SCA.C and shared with OMA.C.
extern LONG Ceiling;            // current ceiling height, set by Sca_get_ground
extern LONG Ground_in_flg;      // ground/ceiling overlap flags, set by Sca_get_ground
extern LONG Ground_in_pos;      // lowest ground offset under the position, set by Sca_get_ground
extern LONG Ceiling_in_pos;     // highest ceiling offset above the position, set by Sca_get_ground

/*
    Returns the quadrant bitmask for a position against a box centre,
    used to pick the map-entry list to test.
*/
ULONG Sca_get_area(LONG X, LONG Z, LONG Sx, LONG Sz);

/*
    Tests an enemy's box against every map entry sharing the enemy's
    area, running each shape's push-out handler and folding the result
    into the returned hit-flag bitmask.
*/
ULONG Sca_ck_hit(VECTOR* pPos, LONG R, ULONG Floor, ULONG Flg);

/*
    Tests an object model's box against every map entry sharing the
    model's area and returns the matching hit-flag bitmask.
*/
ULONG Sca_ck_hit_om(OBJ_MODEL_WORK* pOm, ULONG Att, ULONG Flg);

/*
    Pushes an enemy's box out of a map entry's box along whichever axis
    gives the smaller correction.
*/
ULONG Sca_hit_box2(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Pushes an enemy's box out of a map entry's box, picking the push
    side from the overlap on each axis and falling back to Sca_hit_box2
    when neither axis is clearly outside.
*/
ULONG Sca_hit_box(ENEMY_WORK* pEm, LONG R, SCA_DATA* pScd);

/*
    Applies a corrective move to an enemy, sliding along one axis when
    the other step is small, or reverting to the saved position when
    neither step is safe.
*/
ULONG Sca_hosei_box(ENEMY_WORK* pEm, SVECTOR* pOld, LONG X, LONG Z);

/*
    Diagonal-wall push-out test and correction for the naname_a wall
    orientation.
*/
ULONG Sca_hit_naname_a(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Diagonal-wall overlap test for the naname_a wall orientation, used
    by Sca_ck_hit and Sca_get_ground.
*/
ULONG Sca_ck_naname_a(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    Diagonal-wall push-out test and correction for the naname_b wall
    orientation.
*/
ULONG Sca_hit_naname_b(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Diagonal-wall overlap test for the naname_b wall orientation.
*/
ULONG Sca_ck_naname_b(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    Diagonal-wall push-out test and correction for the naname_c wall
    orientation.
*/
ULONG Sca_hit_naname_c(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Diagonal-wall overlap test for the naname_c wall orientation.
*/
ULONG Sca_ck_naname_c(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    Diagonal-wall push-out test and correction for the naname_d wall
    orientation.
*/
ULONG Sca_hit_naname_d(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Diagonal-wall overlap test for the naname_d wall orientation.
*/
ULONG Sca_ck_naname_d(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    Diamond-shaped obstacle push-out test and correction, picking one of
    four quadrant cases from the enemy's position relative to the box
    centre.
*/
ULONG Sca_hit_hishi(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Diamond-shaped obstacle overlap test, the Sca_ck_hit/Sca_get_ground
    counterpart of Sca_hit_hishi.
*/
ULONG Sca_ck_hishi(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    Circular obstacle push-out test and correction, moving the enemy
    out along the centre-to-centre line when it penetrates the circle.
*/
ULONG Sca_hit_circle(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Circular obstacle overlap test, the Sca_ck_hit/Sca_get_ground
    counterpart of Sca_hit_circle.
*/
ULONG Sca_ck_circle(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    Coin-shaped obstacle push-out test along X: builds a temporary
    circle at whichever end the enemy is near, or a plain box test in
    the middle zone.
*/
ULONG Sca_hit_koban_x(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Coin-shaped obstacle overlap test along X, the Sca_ck_hit/
    Sca_get_ground counterpart of Sca_hit_koban_x.
*/
ULONG Sca_ck_koban_x(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    Coin-shaped obstacle push-out test along Z, the Z-axis counterpart
    of Sca_hit_koban_x.
*/
ULONG Sca_hit_koban_z(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Coin-shaped obstacle overlap test along Z, the Sca_ck_hit/
    Sca_get_ground counterpart of Sca_hit_koban_z.
*/
ULONG Sca_ck_koban_z(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    Slope push-out and floor-snap handler: pushes the enemy out of the
    slope box when it has not yet entered along the rising axis, else
    sets the enemy's height and floor from the slope surface.
*/
ULONG Sca_hit_slope(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Stairs entry handler: validates the enemy is within the stair box
    and sets up its stair-climbing routine, direction and timers.
*/
ULONG Sca_hit_stairs(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Curved-ramp handler: lifts the enemy toward the arc when it is off
    the centre line and pulls it onto the arc radius.
*/
ULONG Sca_hit_curve(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Returns the slope surface height at a position, clamped to the
    slope box's floor-level span.
*/
LONG Sca_get_slope_high(LONG Pos_x, LONG Pos_z, LONG R, SCA_DATA* pT_xz);

/*
    Returns the stairs surface height at a position, clamped to the
    box's low/high step span.
*/
LONG Sca_get_stairs_high(VECTOR* pPos, LONG Low_y, LONG High_y, SCA_DATA* pT_xz);

/*
    Returns the curved-ramp surface height at a position, from the
    distance to the arc centre.
*/
LONG Sca_get_curve_high(VECTOR* pPos, LONG Low_y, LONG High_y, SCA_DATA* pT_xz);

/*
    Finds the ground and ceiling height under a position: walks the
    object-model list, then every map entry sharing the position's
    area, and returns the nearest ground height found.
*/
LONG Sca_get_ground(VECTOR* pPos, LONG R, ULONG Att, ULONG Flg);

/*
    Returns which edge of a box a position is nearest to (0..3), from
    the box's diagonal split.
*/
USHORT Sca_get_dir(VECTOR* pPos, SCA_DATA* pT_xz);

/*
    Returns the nearest-edge direction of a box in whichever world
    plane a super matrix's orientation selects.
*/
LONG Sca_get_dir_super(VECTOR* pPos, SCA_DATA* pSca_dat, MATRIX* pSuper, ULONG Flg);

/*
    Shared edge-direction test used by Sca_get_dir and Sca_get_dir_super,
    taking the box edges as plain coordinates in whichever plane the
    caller is testing.
*/
USHORT Sca_get_dir_super_tmp(LONG X, LONG Z, LONG Sx, LONG Sz, LONG Sw, LONG Sd);

/*
    Returns which world axis (X/Y/Z) a super matrix's orientation is
    closest to, from a down-pointing reference vector.
*/
ULONG Get_axis(MATRIX* pM);

/*
    Returns which of six world-axis directions a super matrix's
    orientation is closest to, from an up-pointing reference vector.
*/
ULONG Get_axis2(MATRIX* pM);

/*
    Returns the box edge coordinate for a Sca_get_dir direction (0..3).
*/
LONG Sca_get_pos(LONG Dir, SCA_DATA* pSca_dat);

/*
    Writes the box edge position for whichever world plane a super
    matrix's orientation selects, the position counterpart of
    Sca_get_dir_super.
*/
VOID Sca_get_pos_super(VECTOR* pPos, SCA_DATA* pSca_dat, MATRIX* pSuper, VECTOR* pVec);

/*
    Shared edge-position test used by Sca_get_pos_super, writing the box
    edge for whichever coordinate pair the caller is testing.
*/
USHORT Sca_get_pos_super_tmp(LONG X, LONG Z, LONG Sx, LONG Sz, LONG Sw, LONG Sd, LONG* pX, LONG* pZ);

/*
    Tests a line segment against every map entry for a blocking
    crossing in X/Z and, when Flg is set, in height as well.
*/
ULONG Sca_ck_line(VECTOR* pV1, VECTOR* pV2, ULONG Att, ULONG Flg);

/*
    Returns the top height of a map entry's box, from its floor-level
    count and extra-step bits.
*/
LONG Sca_get_high(SCA_DATA* pSca_dat);

/*
    Returns the base height of a map entry's box, from the lowest set
    bit of its floor bitmask.
*/
LONG Sca_get_low(SCA_DATA* pSca_dat);

/*
    Collects up to 32 map entries matching an area/attribute/floor test
    into G's hit-data list.
*/
VOID Sca_search(ULONG Area, LONG Att, ULONG Floor);

// Global defined in SCA.C.
extern SCA_DATA* pStairs;      // last stairs entry hit by Sca_ck_hit

#endif // SCA_H
