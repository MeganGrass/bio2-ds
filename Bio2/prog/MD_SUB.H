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

// GTE commands issued as the real cop2 words with no nop padding (INLINE_C.H gte_rtps/gte_rtpt add two nops)
#define Gte_rtps_cop2() __asm__ volatile ("cop2 0x0180001")
#define Gte_rtpt_cop2() __asm__ volatile ("cop2 0x0280030")

struct tagTMD_MEM
{
    ULONG* ver_top;  // vertex table pointer (relocated TMD data)
    ULONG n_ver;     // vertex count (unused by any caller in this tree)
    ULONG* nor_top;  // normal table pointer (relocated TMD data)
    ULONG n_nor;     // normal count (unused by any caller in this tree)
    ULONG* prim_top; // primitive/packet table pointer (relocated TMD data)
    ULONG n_poly;    // primitive count
    ULONG scale;     // TMD fixed-point scale (unused by any caller in this tree)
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
    MATRIX Workm;        // composed world/screen matrix
    SHORT Cdir_x;        // current facing direction, X component
    SHORT Cdir_y;        // current facing direction, Y component
    SHORT Cdir_z;        // current facing direction, Z component
    USHORT dummy01;      // alignment padding
    ULONG Poly_rgb;      // packet base colour for lit models
    ULONG* pSuper;       // parent part's matrix pointer, or &GsIDMATRIX at the root
};

struct tagRCUT
{
    USHORT end_flg;  // list terminator flag (unused by any caller in this tree)
    USHORT ViewR;    // view distance, passed to SetGeomScreen as (ViewR >> 7)
    LONG View_p[3];  // camera position
    LONG View_r[3];  // camera look-at point
    ULONG* pSp;      // room background sprite group pointer
};

extern ULONG* m_pl_weapon_parts;   // mirrored player weapon PARTS_W block
extern ULONG* m_pl_weapon_tmd;     // mirrored weapon TMD work area
extern ULONG* m_pl_weapon_packet;  // mirrored weapon packet area
extern ULONG* m_pl_w00_tmd;        // player parts[11] pTmd backup
extern ULONG* m_pl_w00_packet;     // player parts[11] pPacket backup
extern ULONG* m_pl_w00_tmd2;       // player parts[11] pTmd2 backup
extern ULONG* m_pl_w00_packet2;    // player parts[11] pPacket2 backup

extern SHORT Bomb_tbl[2][30]; // explode distance per frame, indexed [Free[4] >> 15][Free[4] & 0x7FFF]

// GsWSMATRIX and GsIDMATRIX are declared in LIBGS.H
extern MATRIX GsMWSMATRIX; // mirrored world/screen matrix, built by Mirror_matrix_set

/*
    build the double-buffered POLY_GT3 packets (2 * 0x28 bytes per polygon)
    for pMw->pTmd; Flg == 0 caches the first build (pTmd[6] is replaced by
    0xFF000000 | packet address so later calls only memcpy16 the image)
 */
ULONG PresetObjectGT3_neo(MODEL_WORK* pMw, ULONG* G_packet, ULONG Flg);

/*
    same as PresetObjectGT3_neo for the POLY_GT4 list (pTmd2, 2 * 0x34 bytes)
 */
ULONG PresetObjectGT4_neo(MODEL_WORK* pMw, ULONG* G_packet, ULONG Flg);

/*
    m2 = m0 * m1 (rotation and translation), done column by column on the GTE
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
    light-less GT3 sort: back-face culled, colour/code word = Cv with
    code (D0 << 1 | 0x34) (D0 = semi-transparency on/off)
 */
VOID SortGT3_lno(TMD_MEM* pT_head, POLY_GT3* bp, ULONG Cv, ULONG D0);

/*
    light-less GT4 sort (see SortGT3_lno), code = D0 << 1 | 0x3C
 */
VOID SortGT4_lno(TMD_MEM* pT_head, POLY_GT4* bp, ULONG Cv, ULONG D0);

/*
    exploding-part GT3 sort: every polygon is pushed out along its normal
    by Bomb_tbl[Tb_no >> 15][Tb_no & 0x7FFF] (Tb_no = pP_ptr->Free[4]); the
    offset for the next polygon is computed while the current one is being
    processed (bbm0 = original rotation/translation, bbm1.t = shifted
    translation)
 */
VOID Bomb_Parts_SortGT3(TMD_MEM* pT_head, POLY_GT3* pPacket, PARTS_W* pP_ptr);

/*
    GT4 version of Bomb_Parts_SortGT3 (bbm0 = original, bbm1.t = shifted)
 */
VOID Bomb_Parts_SortGT4(TMD_MEM* pT_head, POLY_GT4* pPacket, PARTS_W* pP_ptr);

/*
    lit (NCCT) GT3 sort for dripping/flowing parts: vertex 0 of every front
    facing polygon is re-projected T (= pP_ptr->Free[0]) units lower, clamped
    to the enemy's ground height g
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
    reserve the weapon mirror work areas at Mem and back up the player's
    parts[11] (weapon) pointers of the mirror model
 */
ULONG Init_mirror_weapon(ENEMY_WORK* pEm, ULONG Mem);

/*
    rebuild the mirrored weapon parts (TMD + packets) after a weapon change
    and hook them into the mirror model's parts[11]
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
    is pos visible in the mirror from camera pV0? ck = flg & 0x7F selects
    the mirror axis (0: plane Z = Mirror_pos, 1: plane X = Mirror_pos); the
    ray from the camera to pos must cross the plane between Mirror_min and
    Mirror_max; returns 0 or 1 as a full word
 */
ULONG Mirror_in_view(RCUT* pV0, UCHAR flg, VECTOR* pos);

/*
    transform the mirror model of pEm with the mirrored world/screen matrix
 */
VOID Mirror_trans(ENEMY_WORK* pEm);

/*
    for every mirror part with bit 0x8000 set: clear the 0x4000 (hidden) bit
    and set it again when the part's position is not visible in the mirror
 */
VOID Mirror_parts_view_ck(ENEMY_WORK* pEm);

/*
    GsMWSMATRIX = (axis flip) * world/screen matrix of the reflected camera;
    GsWSMATRIX is preserved; the axis flip multiplies the GsIDMATRIX element
    by -1
 */
VOID Mirror_matrix_set(VOID);

/*
    set the semi-transparency rate (tpage bits 5-6) of all packets of pMw
 */
VOID Late_set(MODEL_WORK* pMw, USHORT Late);

// defined in JOINT.C; called from Mirror_trans with 4 arguments
VOID Joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG Be_flg, VECTOR* pPos);

#endif // MD_SUB_H
