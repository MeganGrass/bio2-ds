/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\MD_SUB.H
 */

#ifndef MD_SUB_H
#define MD_SUB_H

#include <LIBGS.H>
#include <LIBGTE.H>
#include "DEF\TYPES.H"
#include "DEF\GTE_OPS.H"

// declared only: no code uses this type
struct tagBOM_WORK
{
    UCHAR wk_no;
};

// PARTS_W.Free layout of an exploding part (Parts_bomb in JOINT.C, Bomb_Parts_SortGT3/GT4)
struct tagPARTS_BOMB_FREE_WORK
{
    SHORT V0_x;     // heading (y rotation) of the horizontal motion
    SHORT V0_y;     // vertical speed per frame
    SHORT V0_z;     // horizontal speed per frame along the heading
    SHORT G;        // added to V0_y every frame by Parts_bomb
    USHORT Cnt0;    // bit 15: Bomb_tbl row; bits 0-14: frame count
    SHORT Offset_y; // no use by this name found
    SHORT Gxz;      // added to V0_z every frame by Parts_bomb, which clamps a negative result to 0
};

// PARTS_W.Free layout of a part drawn by Ryu_Parts_SortGT3/GT4 (updated by Parts_ryu)
struct tagPARTS_RYU_FREE_WORK
{
    SHORT Gt3_y;    // vertical offset used by Ryu_Parts_SortGT3
    SHORT Gt4_y;    // vertical offset used by Ryu_Parts_SortGT4
    CHAR Gt3_gy;    // added to Gt3_y every frame while the timer runs
    CHAR Gt4_gy;    // added to Gt4_y every frame while the timer runs
    SHORT R_timer;  // counts down while bits 0-14 are non-zero; on reaching 0x8000 the part starts to fall
    UCHAR Down_flg; // no use by this name found
};

struct tagTMD_MEM
{
    ULONG* ver_top;  // vertex table pointer (relocated TMD data)
    ULONG n_ver;     // vertex count (unused by any caller in this tree)
    ULONG* nor_top;  // normal table pointer (relocated TMD data)
    ULONG n_nor;     // normal count (unused by any caller in this tree)
    ULONG* prim_top; // primitive/packet table pointer (relocated TMD data)
    ULONG n_poly;    // primitive count
    ULONG scale;     // 7th header word, never accessed by this name: mapModelingData relocates it and
                     // PresetObjectGT3_neo/GT4_neo use it as the pointer to the per-polygon uv words,
                     // then may replace it with the tagged address of the built packets
};

struct tagMODEL_WORK
{
    ULONG Attribute;     // TMD/light attribute flags
    ULONG* pTmd;         // active TMD (vertex/normal/GT3 primitive) data
    ULONG* pPacket;      // GT3 packet buffer built for pTmd
    ULONG* pTmd2;        // active TMD (GT4 primitive) data
    ULONG* pPacket2;     // GT4 packet buffer built for pTmd2
    SHORT M[3][3];       // local rotation matrix
    LONG Pos_x;          // world X position
    LONG Pos_y;          // world Y position
    LONG Pos_z;          // world Z position
    SHORT Old_x;         // previous frame X position
    SHORT Old_y;         // previous frame Y position
    SHORT Old_z;         // previous frame Z position
    SHORT Old_x2;        // X position two frames back
    SHORT Old_y2;        // Y position two frames back
    SHORT Old_z2;        // Z position two frames back
    USHORT dummy00;      // alignment padding
    MATRIX Workm;        // composed world matrix
    SHORT Cdir_x;        // current rotation angle about X
    SHORT Cdir_y;        // current rotation angle about Y
    SHORT Cdir_z;        // current rotation angle about Z
    USHORT dummy01;      // alignment padding
    ULONG Poly_rgb;      // packet base colour for lit models
    ULONG* pSuper;       // parent matrix (PartsWork_link: a part's Workm, the actor's M for part 0,
                         // or &GsIDMATRIX once the link table is used up)
};

struct tagRCUT
{
    USHORT end_flg;  // list terminator flag (unused by any caller in this tree)
    USHORT ViewR;    // view distance, passed to SetGeomScreen as (ViewR >> 7)
    LONG View_p[3];  // camera position
    LONG View_r[3];  // camera look-at point
    ULONG* pSp;      // room background sprite group pointer
};

// exploding-part push distance per frame, indexed [Free[4] >> 15][Free[4] & 0x7FFF];
// EM23.C multiplies row 0 by 6 and later restores it
extern SHORT Bomb_tbl[2][30];

// GsWSMATRIX and GsIDMATRIX are declared in LIBGS.H
extern MATRIX GsMWSMATRIX; // mirrored world/screen matrix, built by Mirror_matrix_set

/*
    build the double-buffered POLY_GT3 packets (2 * 0x28 bytes per polygon)
    for pMw->pTmd at G_packet, point pMw->pPacket there and return the end
    address; Flg == 0 caches the first build (pTmd[6] is replaced by
    0xFF000000 | packet address so later calls only memcpy16 the image)
 */
ULONG PresetObjectGT3_neo(MODEL_WORK* pMw, ULONG* G_packet, ULONG Flg);

/*
    same as PresetObjectGT3_neo for the POLY_GT4 list (pTmd2, 2 * 0x34 bytes)
 */
ULONG PresetObjectGT4_neo(MODEL_WORK* pMw, ULONG* G_packet, ULONG Flg);

/*
    m2 = m0 * m1 (rotation and translation), done column by column on the
    GTE: loads m0 as the GTE rotation and translation, rotates each column
    of m1 (ldclmv + rtir) and stores it into m2; m2->t is m1->t transformed
    by m0 (ldlv0 + rt + stlvnl).  gte_ldlv0 passes only the low 16 bits of
    each m1->t component
 */
VOID CompM(MATRIX* m0, MATRIX* m1, MATRIX* m2);

/*
    relocate the offsets of every TMD_MEM object header (7 words each) that
    follows the 2-word file header: ver_top, nor_top, prim_top, word 6
 */
VOID mapModelingData(ULONG* pHead);

/*
    nlm = transpose(lwm) * klwm, nlm.t = transpose(lwm) * (klwm.t - lwm.t)
 */
VOID MulLMatrix(MATRIX* lwm, MATRIX* klwm, MATRIX* nlm);

/*
    light-less GT3 sort: projects each polygon, skips back faces, writes Cv
    with code (D0 << 1 | 0x34) (D0 = semi-transparency on/off) as the first
    colour word and links the packet; every sorter declared here (_lno,
    Bomb and Ryu) links into G.Ot1[G.Cbuf_id]
 */
VOID SortGT3_lno(TMD_MEM* pT_head, POLY_GT3* bp, ULONG Cv, ULONG D0);

/*
    light-less GT4 sort (see SortGT3_lno), code = D0 << 1 | 0x3C
 */
VOID SortGT4_lno(TMD_MEM* pT_head, POLY_GT4* bp, ULONG Cv, ULONG D0);

/*
    exploding-part GT3 sort, no back-face culling: every polygon is pushed
    out along its first normal by Bomb_tbl[n >> 15][n & 0x7FFF]
    (n = pP_ptr->Free[4]) and drawn flat in the part's Poly_rgb; the offset
    for the next polygon is computed while the current one is being
    processed (bbm0 = original rotation/translation, bbm1.t = shifted
    translation)
 */
VOID Bomb_Parts_SortGT3(TMD_MEM* pT_head, POLY_GT3* pPacket, PARTS_W* pP_ptr);

/*
    GT4 version of Bomb_Parts_SortGT3 (bbm0 = original, bbm1.t = shifted)
 */
VOID Bomb_Parts_SortGT4(TMD_MEM* pT_head, POLY_GT4* pPacket, PARTS_W* pP_ptr);

/*
    lit (NCCT) GT3 sort for parts with a vertical stretch: all polygons are
    linked.  vertex 0 of each front-facing one is then re-projected with
    GsWSMATRIX's rotation in place of the part's, plus a Y offset of
    T (= pP_ptr->Free[0], positive = down), reduced when part Y + vertex y +
    T would exceed the current enemy's ground height.  D0 is ignored
    (overwritten by the polygon count)
 */
VOID Ryu_Parts_SortGT3(TMD_MEM* pT_head, POLY_GT3* bp, PARTS_W* pP_ptr, ULONG D0);

/*
    GT4 version of Ryu_Parts_SortGT3 (T = pP_ptr->Free[1])
 */
VOID Ryu_Parts_SortGT4(TMD_MEM* pT_head, POLY_GT4* bp, PARTS_W* pP_ptr, ULONG D0);

/*
    reverse winding of every GT3 primitive record (swap words 1 and 2)
 */
VOID mirror_TMD_GT3(ULONG* tmd_top);

/*
    swap uv1/uv2 of every GT3 packet (both buffers)
 */
VOID mirror_PACKET_GT3(ULONG* tmd_top, POLY_GT3* p_top);

/*
    reverse winding of every GT4 primitive record (swap words 1 and 2)
 */
VOID mirror_TMD_GT4(ULONG* tmd_top);

/*
    swap uv1/uv2 of every GT4 packet (both buffers, 16-bit counter)
 */
VOID mirror_PACKET_GT4(ULONG* tmd_top, POLY_GT4* p_top);

/*
    build the mirror-image copy of pEm's model at Mem: PARTS_W array, TMD
    header + primitive data (winding reversed), packets (uv swapped); for
    players (Id < 0x10), 0xD70 bytes are reserved for the weapon parts;
    returns the next free address (from PartsWork_link)
 */
ULONG Mirror_model_cp(ENEMY_WORK* pEm, ULONG Mem);

/*
    reserve the weapon mirror TMD (0x3000 bytes) and packet (0x2200 bytes)
    areas at Mem, save the mirror model's parts[11] pointers and return the
    next free address
 */
ULONG Init_mirror_weapon(ENEMY_WORK* pEm, ULONG Mem);

/*
    rebuild the mirrored weapon parts (TMD + packets) after a weapon change
    and give the mirror model's parts[11] the TMD and packet pointers of the
    first one
 */
VOID Mirror_weapon_cp(ENEMY_WORK* pEm);

/*
    copy the per-frame animation state of every part into the mirror model
 */
VOID Parts_work_cp(ENEMY_WORK* pEm);

/*
    pV1 = camera pV0 reflected on the mirror plane (flg 1: X = mxz,
    flg 0: Z = mxz, otherwise Y = mxz)
 */
VOID Mirror_view(RCUT* pV0, RCUT* pV1, UCHAR flg, SHORT mxz);

/*
    is pos visible in the mirror from camera pV0? flg & 0x7F selects the
    mirror axis (0: plane Z = Mirror_pos, 1: plane X = Mirror_pos).  pos
    and the camera must be on the same side of the plane, and the line from
    the camera to the reflection of pos must cross it in
    [Mirror_min, Mirror_max); returns 0 or 1 as a full word.  flg 2 is not
    handled: it makes the reads start before pos and pV0
 */
ULONG Mirror_in_view(RCUT* pV0, UCHAR flg, VECTOR* pos);

/*
    unless the mirror axis is X or Z and pEm is not visible in the mirror,
    copy its part state to the mirror model and, with GsWSMATRIX temporarily
    replaced by GsMWSMATRIX, run Mirror_parts_view_ck and Joint_trans2 on it
 */
VOID Mirror_trans(ENEMY_WORK* pEm);

/*
    for every mirror part with bit 0x8000 set: clear the 0x4000 (hidden) bit
    and set it again when the part's position is not visible in the mirror.
    there is no guard for axis 2, which Mirror_in_view does not handle
 */
VOID Mirror_parts_view_ck(ENEMY_WORK* pEm);

/*
    GsMWSMATRIX = (axis flip) * world/screen matrix of the reflected camera;
    GsWSMATRIX is preserved.  the flip negates X, or Y when G.Mirror_flg
    is 2
 */
VOID Mirror_matrix_set(VOID);

/*
    set the semi-transparency rate (tpage bits 5-6) of all packets of pMw
 */
VOID Late_set(MODEL_WORK* pMw, USHORT Late);


#endif // MD_SUB_H
