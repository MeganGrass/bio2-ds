/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SCA.H
 */

#ifndef SCA_H
#define SCA_H

#include "TYPES.H"

#define SCA_FLOOR_HEIGHT        (1800)  // world Y per floor level

#define SCA_SHAPE               0x000F  // SCA_DATA.Id bits 0-3: shape code, index of Sca_rtn_tbl and Sca_no_ck_tbl
#define SCA_BOX                 0       // rectangle
#define SCA_NANAME_A            1       // diagonal wall, solid on the +X/+Z side
#define SCA_NANAME_B            2       // diagonal wall, solid on the -X/+Z side
#define SCA_NANAME_C            3       // diagonal wall, solid on the +X/-Z side
#define SCA_NANAME_D            4       // diagonal wall, solid on the -X/-Z side
#define SCA_HISHI               5       // rhombus
#define SCA_CIRCLE              6       // cylinder of radius W / 2, centred in the W by W box
#define SCA_KOBAN_X             7       // oblong cylinder, long axis along X
#define SCA_KOBAN_Z             8       // oblong cylinder, long axis along Z
#define SCA_CLIMB               9       // box that can be climbed onto (Sca_ck_hit result bits 1 and 0)
#define SCA_DROP                10      // box that can be jumped down from, never ground
#define SCA_SLOPE               11      // walkway slope, a right-angled triangle in side view
#define SCA_STAIRS              12      // stairs (Sca_ck_hit sets pStairs)
#define SCA_CURVE               13      // half-round trough along X of radius D / 2 (sewer pipe)
#define SCA_NUM                 14      // number of shapes

#define SCA_AREA_PX_PZ          1    // SCA_DATA.Type bits 0-3, room quadrants an entry reaches, split at SCA_HEAD (Cx, Cz): X >= Cx, Z >= Cz
#define SCA_AREA_NX_PZ          2    // X <  Cx, Z >= Cz
#define SCA_AREA_PX_NZ          4    // X >= Cx, Z <  Cz
#define SCA_AREA_NX_NZ          8    // X <  Cx, Z <  Cz
#define SCA_AREA_ALL            0xF  // all four quadrants

#define SCA_STAIRS_SIGN         (1 << 4)  // SCA_DATA.Type bit 4 (SCA_SLOPE and SCA_STAIRS): set = rises in the negative direction
#define SCA_STAIRS_AXIS         (1 << 5)  // Type bit 5: set = Z axis, clear = X axis
#define SCA_STAIRS_MASK         0x30      // Type bits 4-5: direction the surface rises
#define SCA_STAIRS_SHIFT        4         // (Type & SCA_STAIRS_MASK) >> SCA_STAIRS_SHIFT is SCA_STAIRS_PX to SCA_STAIRS_NZ
#define SCA_STAIRS_PX           0         // +X
#define SCA_STAIRS_NX           1         // -X
#define SCA_STAIRS_PZ           2         // +Z
#define SCA_STAIRS_NZ           3         // -Z

#define SCA_FLOOR_SHIFT         6                                     // SCA_DATA.Type bits 6-10: whole floor levels; top Y = -(floors * SCA_FLOOR_HEIGHT) - (steps * SCA_STEP_HEIGHT)
#define SCA_STEP_SHIFT          11                                    // Type bits 11-15: steps
#define SCA_FLOOR(type)         (((type) >> SCA_FLOOR_SHIFT) & 0x1F)  // whole floor levels of a Type word
#define SCA_STEPS(type)         ((type) >> SCA_STEP_SHIFT)            // steps of a Type word
#define SCA_STEP_HEIGHT         100                                   // world Y per step

#define SCA_WEP                 (1 << 7)               // SCA_DATA.Id bits 7-15 are collision classes (a test takes an entry with one of the required bits): weapon fire and auto-aim lines, the knife
#define SCA_NO_PUSH             (1 << 8)               // does not push characters or falling boxes out
#define SCA_EM_WALL             (1 << 9)               // walls of the lickers (EM22, EM24) and EM25; EM34's wide check
#define SCA_EM                  (1 << 10)              // enemies
#define SCA_SHERRY              (1 << 11)              // Sherry: push-out and climbing
#define SCA_SPL                 (1 << 12)              // the other Spl characters: push-out and climbing; EM34's wall probe
#define SCA_ESP                 (1 << 13)              // effects, detached pieces, arrows; sight and partner targeting lines
#define SCA_OM                  (1 << 14)              // object models
#define SCA_PL                  (1 << 15)              // the player; also the partner characters' ground
#define SCA_GROUND(sc_id)       ((ULONG)(sc_id) << 8)  // Id bit of a character's Sc_id: 0x04 gives SCA_EM, 0x80 SCA_PL

#define SCA_EXCLUDE(att)        ((ULONG)(att) << 16)  // Sca_ck_hit Flg, high half: attribute bits an entry must not have

#define SCA_GROUND_OM           0  // Sca_get_ground Mode: object-model boxes and map entries
#define SCA_GROUND_MAP          1  // Sca_get_ground Mode: map entries only

#define SCA_LINE_XZ             0  // Sca_ck_line Mode: X/Z plane only
#define SCA_LINE_3D             1  // Sca_ck_line Mode: also Z/Y and Y/X

#define SCA_DIR_AXIS            0  // Sca_get_dir_super Mode: Get_axis, three planes
#define SCA_DIR_AXIS2           1  // Sca_get_dir_super Mode, any nonzero value: Get_axis2, two cases per plane

#define SCA_HIT_SOLID           0x01  // Sca_ck_hit result bit: solid box or a passed shape test; with a push-out: a handler returned nonzero
#define SCA_HIT_CLIMB           0x03  // SCA_CLIMB: SCA_HIT_SOLID plus bit 1 (OMA.C tests bit 1 alone)
#define SCA_HIT_CLIMB_BIT       0x02  // bit 1 of SCA_HIT_CLIMB, without SCA_HIT_SOLID
#define SCA_HIT_DROP            0x04  // SCA_DROP
#define SCA_HIT_SLOPE           0x08  // SCA_SLOPE
#define SCA_HIT_STAIRS          0x10  // SCA_STAIRS (also sets pStairs)

#define SCA_PUSH_MAX            400  // shape handlers: largest push-out per axis; a larger push restores the saved position
#define SCA_CIRCLE_PUSH_BIAS    8    // Sca_hit_circle: added to each centre offset, skews the push to +X/+Z
#define SCA_CURVE_EDGE_RISE     160  // Sca_hit_curve: Pos_y correction at the wall, 0 at D / 4 off the centre line

#define SCA_STAIRS_SIDE_MARGIN  250  // Sca_hit_stairs entry window: box inset on the cross axis
#define SCA_STAIRS_END_REACH    650  // Sca_hit_stairs entry window: reach past both ends on the run axis

#define SCA_STAIR_RUN           540  // stairs surface: run per SCA_STAIR_RISE of height, from the high-end edge
#define SCA_STAIR_RISE          450  // stairs surface: height per whole SCA_STAIR_RUN of run

#define SCA_AXIS_LENGTH         0x7FFF  // Get_axis, Get_axis2: length of the rotated vector
#define SCA_AXIS_THRESHOLD      0x4000  // Get_axis, Get_axis2: a component beyond this (half the length) points along that axis

#define SCA_PLANE_XZ            0  // Get_axis result, the plane Sca_get_dir_super and Sca_get_pos_super test: X/Z
#define SCA_PLANE_ZY            1  // Z/Y
#define SCA_PLANE_YX            2  // Y/X

#define SCA_AXIS2_NONE          0  // Get_axis2 result: no component beyond SCA_AXIS_THRESHOLD
#define SCA_AXIS2_NY            1  // y < -SCA_AXIS_THRESHOLD
#define SCA_AXIS2_PX            2  // x >  SCA_AXIS_THRESHOLD
#define SCA_AXIS2_NX            3  // x < -SCA_AXIS_THRESHOLD
#define SCA_AXIS2_PZ            4  // z >  SCA_AXIS_THRESHOLD
#define SCA_AXIS2_NZ            5  // z < -SCA_AXIS_THRESHOLD

#define SCA_EDGE_PX             0  // Sca_get_dir result, the box edge the position faces: +X edge (X + W)
#define SCA_EDGE_NZ             1  // -Z edge (Z)
#define SCA_EDGE_NX             2  // -X edge (X)
#define SCA_EDGE_PZ             3  // +Z edge (Z + D)

#define SCA_HIT_MAX             32  // Sca_search: most entries listed in G.pSca_hit_data (its array size in GLOBAL)

typedef struct SCA_DATA
{
    SHORT X;        // box left edge, world X
    SHORT Z;        // box near edge, world Z
    USHORT W;       // box width along X
    USHORT D;       // box depth along Z
    USHORT Id;      // bits 0-3 shape (SCA_BOX to SCA_CURVE), bits 4-6 unused, bits 7-15 SCA_WEP to SCA_PL
    USHORT Type;    // bits 0-3 SCA_AREA_*, 4-5 SCA_STAIRS_SIGN/AXIS (SCA_SLOPE, SCA_STAIRS), 6-10 floor levels, 11-15 steps
    ULONG Floor;    // floor levels of the entry, bit n is the level at Y = -n * SCA_FLOOR_HEIGHT; lowest set bit is the bottom
} SCA_DATA;

typedef struct SCA_HEAD
{
    SHORT Cx;       // X that splits the room into area quadrants (same offset as an entry's X)
    SHORT Cz;       // Z that splits the room into area quadrants (same offset as an entry's Z)
    ULONG Num;      // number of entries in the list, header included
    LONG Ceiling;   // initial Ceiling of Sca_get_ground
    ULONG Dummy;    // unused
} SCA_HEAD;

// after the structs: EM_SUB.H and OMA.H use SCA_DATA. OMA.H can include this header before it
// defines OBJ_MODEL_WORK, hence the "struct OBJ_MODEL_WORK*" of Sca_ck_hit_om
#include "EM_SUB.H"
#include "OMA.H"

// shape hit handler (entry of Sca_rtn_tbl)
typedef ULONG (*SCA_RTN_FN)(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

extern LONG Ceiling;
#define GROUND_IN_SOLID         0x1   // Ground_in_flg: Y > 0 or inside a box
#define GROUND_IN_CEIL          0x2   // above the bottom of a box holding the position or topping out at it

extern LONG Ground_in_flg;
extern LONG Ground_in_pos;
extern LONG Ceiling_in_pos;
extern SCA_DATA* pStairs;

/*
    returns the one-bit SCA_AREA_* mask of the quadrant of (X, Z) around (Cx, Cz),
    tested against SCA_DATA.Type

    X         position X
    Z         position Z
    Cx        split X, SCA_HEAD.Cx
    Cz        split Z, SCA_HEAD.Cz
    returns   SCA_AREA_PX_PZ, SCA_AREA_NX_PZ, SCA_AREA_PX_NZ or SCA_AREA_NX_NZ
 */
ULONG Sca_get_area(LONG X, LONG Z, LONG Cx, LONG Cz);

/*
    lists in G.pSca_hit_data the map entries of the box's area that have an Id bit of Flg & 0xFFFF,
    none of the SCA_EXCLUDE bits (Flg >> 16) and a Floor bit; returns their SCA_HIT_* bits ORed
    (SCA_NANAME_A to SCA_CIRCLE only when their test on G.pEm->Atd passes, SCA_CURVE none). with
    SCA_EXCLUDE bits the shape handler instead pushes G.pEm out (the move is added to Pos_x/z and
    Base_pos_x/z) and the result is SCA_HIT_SOLID if any handler returned nonzero

    pPos      position of the box
    R         half width of the box; an odd R is recomputed from G.pEm's box and heading
    Floor     floor bit mask the entry's Floor must share
    Flg       low 16 bits: required attribute bits (SCA_WEP to SCA_PL); high 16 bits: SCA_EXCLUDE bits
 */
ULONG Sca_ck_hit(VECTOR* pPos, LONG R, ULONG Floor, ULONG Flg);

/*
    tests an object model's box against the map entries of its area that have
    SCA_OM, none of the Exclude bits and the model's floor, all as boxes. returns 0
    when OM_NO_HIT_TEST is set. a nonzero Exclude also pushes the model out of the
    entry with Sca_hit_box (not for SCA_DROP)

    pOm       object model
    Att       not read
    Exclude   attribute bits (SCA_WEP to SCA_PL, unshifted) an entry must not have
    returns   SCA_HIT_DROP (bit 2) for an SCA_DROP entry, SCA_HIT_SOLID (bit 0) for any other, ORed
 */
ULONG Sca_ck_hit_om(struct OBJ_MODEL_WORK* pOm, ULONG Att, ULONG Exclude);

/*
    finds on each axis the shorter move (X with Atd[0].W, Z with R) that puts the
    enemy box just outside the map box, and applies the pair through Sca_hosei_box

    pEm       enemy to push out
    R         enemy half depth, for the Z move
    pT_xz     map entry
    returns   Sca_hosei_box result, always 1
 */
ULONG Sca_hit_box2(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    pushes the enemy box out of a map box on each axis on which the saved position
    (Sca_old_x/z) did not overlap it, placing it just outside, on the side opposite
    to the movement. a saved offset (position + half width - box edge) of exactly
    -1 or span + 1 selects that axis alone, Z overriding X. when no axis is
    selected, returns Sca_hit_box2 instead

    pEm       enemy to push out
    R         only passed to Sca_hit_box2
    pScd      map entry
    returns   1
 */
ULONG Sca_hit_box(ENEMY_WORK* pEm, LONG R, SCA_DATA* pScd);

/*
    applies a correction (X, Z) to Atd[0], judged against the movement from Sca_old_x/z: if neither
    axis opposes the movement only the smaller is applied; if exactly one does, that one when it is at
    most SCA_PUSH_MAX; otherwise the smaller when it is at most twice that, else the saved position
    is restored. always returns 1

    pEm       enemy to correct
    pOld      not read
    X         X correction
    Z         Z correction
 */
ULONG Sca_hosei_box(ENEMY_WORK* pEm, SVECTOR* pOld, LONG X, LONG Z);

/*
    diagonal wall from (X, Z + D) to (X + W, Z), solid on the +X/+Z side; returns 0 when Atd[0] is
    not past the line from (X - R, Z + D) to (X + W + R, Z - 2R). if the saved position was already
    on the solid side, returns Sca_hit_box inside the box grown by R on its +X and +Z edges, else 1
    without moving. otherwise pushes to the foot of the perpendicular onto the wall line, restoring
    the saved position when a push exceeds SCA_PUSH_MAX or the enemy was already on the solid side
    of the real wall; returns 1

    pEm       enemy to push out
    R         enemy half width
    pT_xz     map entry
 */
ULONG Sca_hit_naname_a(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    tests whether pPos is on the +Z side of the line from (X - R, Z + D + R) to
    (X + W + R, Z - R): (z - (Z + D + R)) > (x - (X - R)) * (-D - 2R) / (W + 2R).
    kept as one expression with a plain signed divide (DIV_S) for code generation

    pPos      position to test
    R         widening of the wall
    pT_xz     map entry
    returns   1 when on the +Z side
 */
ULONG Sca_ck_naname_a(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    as Sca_hit_naname_a for a diagonal wall from (X, Z) to (X + W, Z + D), solid on
    the -X/+Z side; the tested line runs from (X, Z - R) to (X + W + R, Z + D). the
    ck_ variants use a different widening; that mismatch is original behaviour and
    is kept

    pEm       enemy to push out
    R         enemy half width
    pT_xz     map entry
    returns   0 when Atd[0] is not past the line, else 1 (or the Sca_hit_box result)
 */
ULONG Sca_hit_naname_b(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    tests whether pPos is on the -X/+Z side of the diagonal widened by R:
    z - (Z + D + R) > (x - (X + W + R)) * (D + 2R) / (W + 2R); exactly on the line
    is outside

    pPos      position to test
    R         widening of the wall
    pT_xz     map entry
    returns   1 when on the -X/+Z side
 */
ULONG Sca_ck_naname_b(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    as Sca_hit_naname_a for a diagonal wall from (X, Z) to (X + W, Z + D), solid on
    the +X/-Z side; the tested line runs from (X - R, Z) to (X + W, Z + D + R)

    pEm       enemy to push out
    R         enemy half width
    pT_xz     map entry
    returns   0 when Atd[0] is not past the line, else 1 (or the Sca_hit_box result)
 */
ULONG Sca_hit_naname_c(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    tests whether pPos is on the +X/-Z side of the diagonal widened by R:
    z - (Z - R) < (x - (X - R)) * (D + 2R) / (W + 2R); exactly on the line is
    outside

    pPos      position to test
    R         widening of the wall
    pT_xz     map entry
    returns   1 when on the +X/-Z side
 */
ULONG Sca_ck_naname_c(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    as Sca_hit_naname_a for a diagonal wall from (X, Z + D) to (X + W, Z), solid on
    the -X/-Z side; the tested line runs from (X, Z + D + R) to (X + W + R, Z)

    pEm       enemy to push out
    R         enemy half width
    pT_xz     map entry
    returns   0 when Atd[0] is not past the line, else 1 (or the Sca_hit_box result)
 */
ULONG Sca_hit_naname_d(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    tests whether pPos is on the -X/-Z side of the naname_d diagonal widened by R:
    z - (Z - R) < (x - (X + W + R)) * (-D - 2R) / (W + 2R). kept as one expression
    with a plain signed divide for code generation

    pPos      position to test
    R         widening of the wall
    pT_xz     map entry
    returns   1 when on the -X/-Z side
 */
ULONG Sca_ck_naname_d(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    diamond obstacle with its vertices at the box edge midpoints: the quadrant of Atd[0] around the
    centre selects an edge. returns 0 when the enemy is outside it, else pushes to the foot of the
    perpendicular onto the edge (altitude of the right triangle with legs XX, the edge run, and ZZ,
    the Z distance past the edge line), restores the saved position if a push exceeds SCA_PUSH_MAX
    or ends on the wrong side of the unwidened edge, and returns 1. the edge ends are shifted
    outward by R along X and Z; the edge tests add Atw_x/z although Atd[0] already includes it

    pEm       enemy to push out
    R         enemy half width
    pT_xz     map entry
 */
ULONG Sca_hit_hishi(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    tests whether pPos is inside the diamond, each edge's end vertices shifted
    outward by R along X and Z (not perpendicular)

    pPos      position to test
    R         widening of the edges
    pT_xz     map entry
    returns   1 when inside
 */
ULONG Sca_ck_hishi(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    circle of radius W / 2 centred at (X + W / 2, Z + W / 2): when the enemy circle
    of radius R overlaps it, pushes Atd[0] out along the line of centres
    (SCA_CIRCLE_PUSH_BIAS is added to each offset component). a touching circle
    (penetration < 1) is not a hit; exactly coincident centres divide by zero in
    the push (not guarded)

    pEm       enemy to push out
    R         enemy radius
    pT_xz     map entry
    returns   1 when pushed, else 0
 */
ULONG Sca_hit_circle(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    tests whether a circle of radius R at pPos overlaps the circle of radius W / 2
    at (X + W / 2, Z + W / 2)

    pPos      centre of the circle to test
    R         its radius
    pT_xz     map entry
    returns   1 when they overlap
 */
ULONG Sca_ck_circle(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    rounded-end obstacle lying along X: within D / 2 of either end calls
    Sca_hit_circle on a scratch circle of diameter D at that end, between them
    calls Sca_hit_box. no return statement: the caller gets whatever the callee
    left as its result (nothing is called in the fourth zone, possible only when
    W < D)

    pEm       enemy to push out
    R         enemy half width
    pT_xz     map entry
 */
ULONG Sca_hit_koban_x(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    overlap test for the shape of Sca_hit_koban_x, used by Sca_get_ground: the
    middle zone returns 1, the end zones return Sca_ck_circle. no return value is
    set in the fourth zone

    pPos      position to test
    R         radius of the position
    pT_xz     map entry
    returns   1 when overlapping
 */
ULONG Sca_ck_koban_x(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    Sca_hit_koban_x with the long axis along Z and circles of diameter W; likewise
    has no return statement

    pEm       enemy to push out
    R         enemy half width
    pT_xz     map entry
 */
ULONG Sca_hit_koban_z(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    Sca_ck_koban_x with the long axis along Z and circles of diameter W

    pPos      position to test
    R         radius of the position
    pT_xz     map entry
    returns   1 when overlapping
 */
ULONG Sca_ck_koban_z(VECTOR* pPos, LONG R, SCA_DATA* pT_xz);

/*
    slope along Z (SCA_STAIRS_AXIS set in Type) or X. if the saved position is
    outside the box on the other axis (widened by R), returns Sca_hit_box. else,
    with Atd[0] outside the box on the slope axis, snaps nFloor and Pos_y to the
    nearest floor level; inside it, sets Pos_y from the slope surface and nFloor
    from Pos_y. the X-slope test adds Atw_z to Sca_old_z, which already includes it

    pEm       enemy on the slope
    R         enemy half width
    pT_xz     map entry
    returns   1 (or the Sca_hit_box result)
 */
ULONG Sca_hit_slope(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    when Atd[0] is in the stairs' entry range, puts the enemy in Routine_1 PL_R1_MV_STAIRS (PL_R1_SCE_STAIRS
    when Routine_0 is PL_R0_SCENARIO) with Routine_2 RNO_INIT, sets Timer0 to the facing, Timer1 to the
    floor levels - 1 and Timer2 to 0 or 1 (1 = entered at the high end, descending)
    from the end entered and SCA_STAIRS_SIGN, moves Atd[0] to R outside that end
    and sets SC_AT and STAT_PL_BUSY

    pEm       enemy to put on the stairs
    R         enemy half width
    pT_xz     map entry
    returns   1 when started, 0 when Atd[0] is outside the entry range
 */
ULONG Sca_hit_stairs(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    curved surface of radius D / 2 running along X: when Atd[0].Z is more than D / 4
    from the centre line, adds a correction to Pos_y; then, if more than 10 units off
    the radius, moves Atd[0].Z and Pos_y radially onto it. Atw_z is added to
    Atd[0].Z, which already includes it

    pEm       enemy on the curve
    R         not read
    pT_xz     map entry
    returns   always 1
 */
ULONG Sca_hit_curve(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

/*
    returns the Y offset (+Y is down, clamped to 0..SCA_FLOOR_HEIGHT) of the slope
    surface below the entry's top level: 0 at the high end (the +X edge for
    SCA_STAIRS_PX, -X for NX, likewise +Z/-Z), growing linearly to
    SCA_FLOOR_HEIGHT at the opposite edge. the steps of Type (SCA_STEPS) are ignored

    Pos_x     position X
    Pos_z     position Z
    Drop      not read, only the result variable
    pT_xz     map entry
 */
LONG Sca_get_slope_high(LONG Pos_x, LONG Pos_z, LONG Drop, SCA_DATA* pT_xz);

/*
    returns the Y offset (+Y is down) of the stairs surface below the top level:
    SCA_STAIR_RISE for each whole SCA_STAIR_RUN of run from the high-end edge given
    by SCA_STAIRS_* in Type, clamped to 0..Low_y - High_y

    pPos      position
    Low_y     bottom Y of the entry
    High_y    top Y of the entry
    pT_xz     map entry
 */
LONG Sca_get_stairs_high(VECTOR* pPos, LONG Low_y, LONG High_y, SCA_DATA* pT_xz);

/*
    returns the world Y of the curved surface at pPos->vz: Low_y - D / 2 plus the
    half chord of the radius D / 2 circle around the box's centre Z

    pPos      position
    Low_y     bottom Y of the entry
    High_y    not read
    pT_xz     map entry
 */
LONG Sca_get_curve_high(VECTOR* pPos, LONG Low_y, LONG High_y, SCA_DATA* pT_xz);

/*
    returns the ground Y at pPos: the smallest (highest) surface Y at or below it
    among the object-model boxes (only when Mode is SCA_GROUND_OM) and the map
    entries with an Att bit (SCA_DROP excluded), starting from 0. inside an object
    model's box, that box counts as ground at pPos->vy - 1. also sets Ground_in_flg,
    Ground_in_pos, Ceiling and Ceiling_in_pos

    pPos      position
    R         half width of the position's box
    Att       attribute bits (SCA_WEP to SCA_PL) an entry must have one of
    Mode      SCA_GROUND_OM or SCA_GROUND_MAP
 */
#ifdef SCA_TU_GROUND_ALT_DECL
LONG Sca_get_ground();
#else
LONG Sca_get_ground(VECTOR* pPos, LONG R, ULONG Att, ULONG Mode);
#endif

/*
    returns which side of a box pPos faces, split along its diagonals

    pPos      position
    pT_xz     map entry
    returns   SCA_EDGE_PX, SCA_EDGE_NZ, SCA_EDGE_NX or SCA_EDGE_PZ
 */
#if defined(SCA_TU_ALT_DECL)
INT Sca_get_dir(VOID* pPos, SCA_DATA* pT_xz);
#else
USHORT Sca_get_dir(VECTOR* pPos, SCA_DATA* pT_xz);
#endif

/*
    Sca_get_dir_super_tmp in the plane chosen from pSuper's orientation: Mode
    SCA_DIR_AXIS picks it with Get_axis (SCA_PLANE_*), otherwise Get_axis2 picks one
    of six orientations and SCA_AXIS2_NY, NX and NZ negate the code as (-dir) & 3.
    there is no default return

    pPos      position
    pSca_dat  map entry
    pSuper    orientation matrix
    Mode      SCA_DIR_AXIS or SCA_DIR_AXIS2
    returns   SCA_EDGE_* code
 */
LONG Sca_get_dir_super(VECTOR* pPos, SCA_DATA* pSca_dat, MATRIX* pSuper, ULONG Mode);

/*
    Sca_get_dir on plain coordinates: point (X, Z) against the rectangle (Sx, Sz) of
    size Sw by Sd in the caller's plane

    X         point X
    Z         point Z
    Sx        rectangle X
    Sz        rectangle Z
    Sw        rectangle width
    Sd        rectangle depth
    returns   SCA_EDGE_* code
 */
USHORT Sca_get_dir_super_tmp(LONG X, LONG Z, LONG Sx, LONG Sz, LONG Sw, LONG Sd);

/*
    rotates (0, -SCA_AXIS_LENGTH, 0) by pM and returns SCA_PLANE_YX if |z| exceeds
    SCA_AXIS_THRESHOLD, else SCA_PLANE_ZY if |x| does, else SCA_PLANE_XZ

    pM        matrix
 */
ULONG Get_axis(MATRIX* pM);

/*
    rotates (0, SCA_AXIS_LENGTH, 0) by pM and returns the last matching SCA_AXIS2_*
    of: NY y < -SCA_AXIS_THRESHOLD, PX x > SCA_AXIS_THRESHOLD, NX x <
    -SCA_AXIS_THRESHOLD, PZ z > SCA_AXIS_THRESHOLD, NZ z < -SCA_AXIS_THRESHOLD;
    SCA_AXIS2_NONE if none match

    pM        matrix
 */
ULONG Get_axis2(MATRIX* pM);

/*
    returns the edge coordinate for a Sca_get_dir code: SCA_EDGE_PX X + W,
    SCA_EDGE_NZ Z, SCA_EDGE_NX X, SCA_EDGE_PZ Z + D. no value is returned for any
    other Dir

    Dir       SCA_EDGE_* code
    pSca_dat  map entry
 */
LONG Sca_get_pos(LONG Dir, SCA_DATA* pSca_dat);

/*
    writes into one component of pVec the coordinate of the box edge that pPos
    faces, in the plane selected by Get_axis(pSuper). the planes are passed in the
    opposite coordinate order to Sca_get_dir_super: SCA_PLANE_ZY tests (Y, Z) and
    SCA_PLANE_YX tests (X, Y); kept as in the original

    pPos      position
    pSca_dat  map entry
    pSuper    orientation matrix
    pVec      receives the edge coordinate
 */
VOID Sca_get_pos_super(VECTOR* pPos, SCA_DATA* pSca_dat, MATRIX* pSuper, VECTOR* pVec);

/*
    stores the selected SCA_EDGE_* edge coordinate in *pX (PX, NX) or *pZ (NZ, PZ); no return value

    X         point X
    Z         point Z
    Sx        rectangle X
    Sz        rectangle Z
    Sw        rectangle width
    Sd        rectangle depth
    pX        receives the X edge
    pZ        receives the Z edge
 */
USHORT Sca_get_pos_super_tmp(LONG X, LONG Z, LONG Sx, LONG Sz, LONG Sw, LONG Sd, LONG* pX, LONG* pZ);

/*
    tests whether the segment pV1-pV2 is blocked by a map entry with an Att bit and a shape not
    skipped by Sca_no_ck_tbl: an end inside the box in X/Z or a crossed box diagonal. with
    SCA_LINE_3D the Z/Y and Y/X projections must pass too, and the entry is ignored when the
    end-inside test succeeds in all three projections

    pV1       segment start
    pV2       segment end
    Att       attribute bits (SCA_WEP to SCA_PL) an entry must have one of
    Mode      SCA_LINE_XZ or SCA_LINE_3D
    returns   1 when blocked, else 0
 */
ULONG Sca_ck_line(VECTOR* pV1, VECTOR* pV2, ULONG Att, ULONG Mode);

/*
    returns the top Y of a map entry (zero or negative): -SCA_FLOOR_HEIGHT per floor
    level (SCA_FLOOR) and -SCA_STEP_HEIGHT per step (SCA_STEPS)

    pSca_dat  map entry
 */
LONG Sca_get_high(SCA_DATA* pSca_dat);

/*
    returns the bottom Y of a map entry: -SCA_FLOOR_HEIGHT for each empty level
    below the lowest set bit of Floor

    pSca_dat  map entry
 */
LONG Sca_get_low(SCA_DATA* pSca_dat);

/*
    lists in G.pSca_hit_data, null terminated, the map entries with Type & Area, Id &
    Att and Floor & Floor all nonzero, with no position test. stops after
    SCA_HIT_MAX entries, when the terminator has been written one past the end of
    the list (a bug that stays)

    Area      mask matched against the whole Type word; SCA_AREA_ALL is all four quadrants
    Att       attribute bits (SCA_WEP to SCA_PL)
    Floor     floor mask, -1 is every floor
 */
VOID Sca_search(ULONG Area, LONG Att, ULONG Floor);

#endif      // SCA_H
