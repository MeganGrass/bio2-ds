/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MD_SUB.H
 */

#ifndef MD_SUB_H
#define MD_SUB_H

#include "TYPES.H"

#include <LIBGTE.H>

#define PartsBomb(pParts)  ((PARTS_BOMB_FREE_WORK*)(pParts)->Free)  // the Parts_bomb motion of a part (PARTS_W.Free)
#define PartsRyu(pParts)   ((PARTS_RYU_FREE_WORK*)(pParts)->Free)   // the Parts_ryu motion of a part (PARTS_W.Free)

typedef struct BOM_WORK
{
    UCHAR wk_no; // unused
} BOM_WORK;

typedef struct PARTS_BOMB_FREE_WORK
{
    SHORT V0_x;     // heading (y rotation) of the horizontal motion
    SHORT V0_y;     // vertical speed per frame
    SHORT V0_z;     // horizontal speed per frame along the heading
    SHORT G;        // added to V0_y every frame
    USHORT Cnt0;    // bit 15: Bomb_tbl row; bits 0-14: frame count, the part is removed at 29
    SHORT Offset_y; // unused
    SHORT Gxz;      // added to V0_z every frame; a negative result is clamped to 0
} PARTS_BOMB_FREE_WORK;

typedef struct PARTS_RYU_FREE_WORK
{
    SHORT Gt3_y;    // vertical offset for the GT3 list (positive = down)
    SHORT Gt4_y;    // vertical offset for the GT4 list (positive = down)
    SCHAR Gt3_gy;   // added to Gt3_y every frame while R_timer bits 0-14 are non-zero
    SCHAR Gt4_gy;   // added to Gt4_y every frame while R_timer bits 0-14 are non-zero
    SHORT R_timer;  // countdown in bits 0-14; the part starts to fall when it reaches 0x8000
    UCHAR Down_flg; // unused
} PARTS_RYU_FREE_WORK;

typedef struct TMD_MEM
{
    ULONG* ver_top;  // vertex table
    ULONG n_ver;     // vertex count (unused)
    ULONG* nor_top;  // normal table
    ULONG n_nor;     // normal count (unused)
    ULONG* prim_top; // primitive table (vertex and normal indices)
    ULONG n_poly;    // primitive count
    ULONG scale;     // uv word table (word 6); PresetObjectGT3_neo/GT4_neo may replace it with the tagged packet address
} TMD_MEM;

typedef struct MODEL_WORK
{
    ULONG Attribute; // TMD/light attribute flags
    ULONG* pTmd;     // GT3 TMD
    ULONG* pPacket;  // GT3 packet buffer
    ULONG* pTmd2;    // GT4 TMD
    ULONG* pPacket2; // GT4 packet buffer
    SHORT M[3][3];   // local rotation matrix
    LONG Pos_x;      // world X position
    LONG Pos_y;      // world Y position
    LONG Pos_z;      // world Z position
    SHORT Old_x;     // previous frame X position
    SHORT Old_y;     // previous frame Y position
    SHORT Old_z;     // previous frame Z position
    SHORT Old_x2;    // X position two frames back
    SHORT Old_y2;    // Y position two frames back
    SHORT Old_z2;    // Z position two frames back
    USHORT dummy00;  // alignment padding
    MATRIX Workm;    // composed world matrix
    SHORT Cdir_x;    // rotation angle about X
    SHORT Cdir_y;    // rotation angle about Y
    SHORT Cdir_z;    // rotation angle about Z
    USHORT dummy01;  // alignment padding
    ULONG Poly_rgb;  // packet base colour for lit models
    ULONG* pSuper;   // parent matrix: the parent part's Workm, the actor's M, or &GsIDMATRIX
} MODEL_WORK;

// these headers use TMD_MEM and MODEL_WORK
#include "EM_SUB.H"
#include "JOINT.H"
#include "ROOM.H"

extern SHORT Bomb_tbl[2][30];

/*
    build the double-buffered POLY_GT3 packets (2 * 0x28 bytes per polygon)
    for pMw->pTmd at G_packet and set pMw->pPacket to it; transparency rate
    comes from pMw->Attribute bits 2-3

    pMw        model work; reads pTmd and Attribute, writes pPacket
    G_packet   where the packets are built
    Flg        0: cache the build (the TMD's word 6 becomes 0xFF000000 | packet
               address) so later calls only copy the image; otherwise build every time
    returns    address after the last packet
 */
ULONG PresetObjectGT3_neo(MODEL_WORK* pMw, ULONG* G_packet, ULONG Flg);

/*
    same as PresetObjectGT3_neo for the POLY_GT4 list (pTmd2 to pPacket2,
    2 * 0x34 bytes per polygon); the first colour word carries the GT3 code 0x34

    pMw        model work; reads pTmd2 and Attribute, writes pPacket2
    G_packet   where the packets are built
    Flg        0: cache the build; otherwise build every time
    returns    address after the last packet
 */
ULONG PresetObjectGT4_neo(MODEL_WORK* pMw, ULONG* G_packet, ULONG Flg);

/*
    m2 = m0 * m1 (rotation and translation), computed on the GTE column by
    column; m2->t is m1->t transformed by m0, with only the low 16 bits of
    each m1->t component used

    m0   left matrix
    m1   right matrix
    m2   result
 */
VOID CompM(MATRIX* m0, MATRIX* m1, MATRIX* m2);

/*
    relocate the pointers of every TMD_MEM object header (7 words each, after
    the 2-word file header): ver_top, nor_top, prim_top and word 6

    pHead   TMD file image; word 1 is the object count and must not be 0
 */
VOID mapModelingData(ULONG* pHead);

/*
    nlm = transpose(lwm) * klwm, nlm.t = transpose(lwm) * (klwm.t - lwm.t)

    lwm    base matrix
    klwm   matrix to express in lwm space
    nlm    result
 */
VOID MulLMatrix(MATRIX* lwm, MATRIX* klwm, MATRIX* nlm);

/*
    light-less GT3 sort: projects each polygon, skips back faces, writes the
    colour Cv and links the packet into G.Ot1[G.Cbuf_id] (as do all the
    sorters below)

    pT_head   TMD header of the part
    bp        first packet of the active buffer; each polygon advances it by 2 packets
    Cv        colour word; its code byte is set to 0x34 | (D0 << 1)
    D0        1: semi-transparent, 0: opaque
 */
VOID SortGT3_lno(TMD_MEM* pT_head, POLY_GT3* bp, ULONG Cv, ULONG D0);

/*
    light-less GT4 sort, as SortGT3_lno with the code byte 0x3C | (D0 << 1)

    pT_head   TMD header of the part
    bp        first packet of the active buffer; each polygon advances it by 2 packets
    Cv        colour word
    D0        1: semi-transparent, 0: opaque
 */
VOID SortGT4_lno(TMD_MEM* pT_head, POLY_GT4* bp, ULONG Cv, ULONG D0);

/*
    exploding-part GT3 sort, no back-face culling: each polygon is pushed out
    along its normal by Bomb_tbl[n >> 15][n & 0x7FFF] (n = PARTS_BOMB_FREE_WORK
    Cnt0) and drawn flat in the part's Poly_rgb

    pT_head   TMD header of the part
    pPacket   first packet of the active buffer; each polygon advances it by 2 packets
    pP_ptr    the exploding part
 */
VOID Bomb_Parts_SortGT3(TMD_MEM* pT_head, POLY_GT3* pPacket, PARTS_W* pP_ptr);

/*
    GT4 version of Bomb_Parts_SortGT3

    pT_head   TMD header of the part
    pPacket   first packet of the active buffer; each polygon advances it by 2 packets
    pP_ptr    the exploding part
 */
VOID Bomb_Parts_SortGT4(TMD_MEM* pT_head, POLY_GT4* pPacket, PARTS_W* pP_ptr);

/*
    lit (NCCT) GT3 sort for parts with a vertical stretch: links every
    polygon, then re-projects vertex 0 of each front-facing one with
    GsWSMATRIX's rotation in place of the part's, moved down by
    PARTS_RYU_FREE_WORK Gt3_y (reduced so the vertex stays above the current
    enemy's ground height)

    pT_head   TMD header of the part
    bp        first packet of the active buffer; each polygon advances it by 2 packets
    pP_ptr    the part; reads PartsRyu Gt3_y, Poly_rgb and Workm
    D0        ignored (overwritten by the polygon count)
 */
VOID Ryu_Parts_SortGT3(TMD_MEM* pT_head, POLY_GT3* bp, PARTS_W* pP_ptr, ULONG D0);

/*
    GT4 version of Ryu_Parts_SortGT3, using Gt4_y

    pT_head   TMD header of the part
    bp        first packet of the active buffer; each polygon advances it by 2 packets
    pP_ptr    the part; reads PartsRyu Gt4_y, Poly_rgb and Workm
    D0        ignored (overwritten by the polygon count)
 */
VOID Ryu_Parts_SortGT4(TMD_MEM* pT_head, POLY_GT4* bp, PARTS_W* pP_ptr, ULONG D0);

/*
    reverse the winding of every GT3 primitive record (swap words 1 and 2)

    tmd_top   TMD header
 */
VOID mirror_TMD_GT3(ULONG* tmd_top);

/*
    swap uv1 and uv2 of every GT3 packet (both buffers)

    tmd_top   TMD header (gives the polygon count)
    p_top     first packet
 */
VOID mirror_PACKET_GT3(ULONG* tmd_top, POLY_GT3* p_top);

/*
    reverse the winding of every GT4 primitive record (swap words 1 and 2)

    tmd_top   TMD header
 */
VOID mirror_TMD_GT4(ULONG* tmd_top);

/*
    swap uv1 and uv2 of every GT4 packet (both buffers); the packet count is
    kept in 16 bits

    tmd_top   TMD header (gives the polygon count)
    p_top     first packet
 */
VOID mirror_PACKET_GT4(ULONG* tmd_top, POLY_GT4* p_top);

/*
    build the mirror-image copy of pEm's model at Mem: PARTS_W array (set as
    pEm->pM_char_ptr), TMD headers and primitives with the winding reversed,
    packets with uv swapped, Poly_rgb 0x807878; players (Id < PLD_COUNT) get
    0xD70 bytes reserved for the weapon parts

    pEm       enemy or player work; its pSin_parts_ptr is the original model
    Mem       start address of the copy
    returns   next free address
 */
ULONG Mirror_model_cp(ENEMY_WORK* pEm, ULONG Mem);

/*
    reserve the weapon mirror TMD (0x3000 bytes) and packet (0x2200 bytes)
    areas and save the mirror model's parts[11] pointers (never read back)

    pEm       work whose mirror model exists
    Mem       start address of the areas
    returns   next free address
 */
ULONG Init_mirror_weapon(ENEMY_WORK* pEm, ULONG Mem);

/*
    build the mirrored weapon parts (TMD and packets) in the weapon areas and
    point the mirror model's parts[11] at the first one

    pEm   work whose weapon is mirrored
 */
VOID Mirror_weapon_cp(ENEMY_WORK* pEm);

/*
    copy the per-frame state of every part into the mirror model

    pEm   work whose parts are copied
 */
VOID Parts_work_cp(ENEMY_WORK* pEm);

/*
    pV1 = copy of pV0 with the camera position and target reflected on the
    mirror plane

    pV0   camera cut
    pV1   reflected cut
    flg   mirror axis: 0 = plane Z = mxz, 1 = plane X = mxz, other = plane Y = mxz
    mxz   plane coordinate
 */
VOID Mirror_view(RCUT* pV0, RCUT* pV1, UCHAR flg, SHORT mxz);

/*
    is pos visible in the mirror from camera pV0? pos and the camera must be
    on the same side of the plane, and the line from the camera to the
    reflection of pos must cross it in [G.Mirror_min, G.Mirror_max)

    pV0       camera cut
    flg       bits 0-6: mirror axis, 0 = plane Z = G.Mirror_pos, 1 = plane X;
              2 is not handled (the reads start before pos and pV0)
    pos       point to test
    returns   1 visible, 0 not (as a full word)
 */
ULONG Mirror_in_view(RCUT* pV0, UCHAR flg, VECTOR* pos);

/*
    transform pEm for the mirror: copy its part state to the mirror model and, with
    GsWSMATRIX temporarily replaced by GsMWSMATRIX, run Mirror_parts_view_ck
    and Joint_trans2 on it; nothing is done when G.Mirror_flg is not 2 and
    pEm is not visible in the mirror

    pEm   enemy or player work with a mirror model
 */
VOID Mirror_trans(ENEMY_WORK* pEm);

/*
    for every mirror part with bit 0x8000 (PARTS_BE_CUT_CK) set: clear bit
    0x4000 (PARTS_BE_NO_DRAW), then set it again when the part's position is
    not visible in the mirror; axis 2, which Mirror_in_view does not handle, is
    not guarded

    pEm   work whose mirror parts are checked
 */
VOID Mirror_parts_view_ck(ENEMY_WORK* pEm);

/*
    GsMWSMATRIX = axis flip * world/screen matrix of the reflected camera
    (the flip negates X, or Y when G.Mirror_flg is 2); GsWSMATRIX is preserved
 */
VOID Mirror_matrix_set(VOID);

/*
    set the semi-transparency rate of all packets of pMw

    pMw    model work; its GT3 and GT4 packets are changed
    Late   rate, 0-3 (written to tpage bits 5-6)
 */
VOID Late_set(MODEL_WORK* pMw, USHORT Late);

#endif      // MD_SUB_H
