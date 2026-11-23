/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\JOINT.H
 */

#ifndef JOINT_H
#define JOINT_H

#include <LIBGTE.H>
#include "DEF\TYPES.H"

// Animation table header at Kan.
typedef struct tagKAN_HEAD
{
    USHORT dummy00;     // +0x00 not read in this file
    USHORT Bone_ofs;    // +0x02 frame data offset (frame = Kan + Bone_ofs + n * Rec_sz * 4)
    USHORT Parts_cnt;   // +0x04 low half of the UINT at +0x04
    USHORT Rec_hi;      // +0x06 high half of the UINT at +0x04 (Rec_sz << 2)
} KAN_HEAD;

// Frame record head at a frame address, scaled by Parts0_pos_y in Joint_move_p.
typedef struct tagKAN_FRAME
{
    SHORT Pos_x;    // +0x00 low half of the first frame word (J_seq, J_seq2: Pos_x)
    SHORT Pos_y;    // +0x02 high half of the first frame word
    SHORT Pos_z;    // +0x04 low half of the second frame word (J_seq, J_seq2: Pos_z)
    SHORT Unk_06;   // +0x06 high half of the second frame word (not read)
    UINT  Unk_08;   // +0x08 third frame word; pRot_a = Fr+8 in Joint_move_p
    UINT  Unk_0c;   // +0x0C first packed rotation word, pRot_w
} KAN_FRAME;

// Byte lanes of one packed rotation word. The group is 9 words holding 8 parts
// of 12-bit x, y, z fields. The field meanings have no known names, so the
// bytes are Unk_xx (byte offset in the word).
typedef struct tagKAN_ROT_LANES
{
    UCHAR Unk_00;   // +0 bits 0-7 of the word
    UCHAR Unk_01;   // +1 bits 8-15
    UCHAR Unk_02;   // +2 bits 16-23
    UCHAR Unk_03;   // +3 bits 24-31, low 8 bits of a 12-bit Z field (J_seq)
} KAN_ROT_LANES;

// Per-part joint/parts work block, linked into a parent/child tree by
// pOya_parts/pSuper.
struct tagPARTS_W
{
    ULONG Be_flg;           // part flag bits, see PARTS_BE_* below; reused across ~25 overlay files with per-file meaning
    ULONG Attribute;        // model-work attribute bits, shared with Model_color_plus
    ULONG* pTmd;            // GT3 TMD_MEM header
    ULONG* pPacket;         // GT3 primitive packet buffer
    ULONG* pTmd2;           // GT4 TMD_MEM header
    ULONG* pPacket2;        // GT4 primitive packet buffer
    SHORT M[3][3];          // current-frame rotation matrix
    LONG Pos_x;              // position x
    LONG Pos_y;              // position y
    LONG Pos_z;              // position z
    SHORT Old_x;             // previous-frame position x
    SHORT Old_y;             // previous-frame position y
    SHORT Old_z;             // previous-frame position z
    SHORT Old_x2;            // detached-part rotation speed x (Parts_down)
    SHORT Old_y2;            // detached-part rotation speed y (Parts_down)
    SHORT Old_z2;            // detached-part rotation speed z (Parts_down)
    USHORT dummy00;          // padding
    MATRIX Workm;            // working (world) transform matrix
    SHORT Cdir_x;            // current rotation x, fed to RotMatrix
    SHORT Cdir_y;            // current rotation y, fed to RotMatrix
    SHORT Cdir_z;            // current rotation z, fed to RotMatrix
    USHORT dummy01;          // padding
    ULONG Poly_rgb;          // base packet colour (default 0x808080)
    ULONG* pSuper;           // parent part's world matrix
    UCHAR Parts_no;          // part index
    SCHAR Timer1;            // detached-part fall speed (Parts_down)
    CHAR Timer2;             // detached-part landing-interpolation countdown (Parts_down)
    UCHAR Sabun_flg;         // difference flag; no reader found
    SHORT Rot_x;             // unpacked current-frame rotation x
    SHORT Rot_y;             // unpacked current-frame rotation y
    SHORT Rot_z;             // unpacked current-frame rotation z
    SHORT Sabun_cnt0;        // difference count; no reader found
    SHORT Timer0;            // general-purpose timer; no reader found
    SHORT Timer3;            // detached-part floor-bounce state (Parts_down)
    ULONG* pSa_dat_head;     // morph/blend data head (used by EM22_SUB.C)
    SHORT Size_x;            // scale x
    SHORT Size_y;            // scale y
    SHORT Size_z;            // scale z
    SHORT dummy03;           // padding
    ULONG* pOya_parts;       // parent PARTS_W, addressed as &parent->Be_flg
    SHORT Free[10];          // scratch fields, reused with different widths by Parts_bomb/Parts_ryu
};

// tagPARTS_W.Be_flg is reused across ~25 enemy-overlay files, each with its own joint/animation
// logic. Bits 1,3 (0x2,0x8) only ever appear inside composite literals (0x4A/0x4B) tested as "part
// present AND none of these set", never isolated alone.
#define PARTS_BE_PRESENT  (1UL << 0)  // part-present/active guard; set/cleared as a whole-field init in several overlays, also independently toggled

// bit 15 (0x8000) gates the room/mirror-cut visibility check for the part -- ko_joint_trans2() in
// JOINT.C and Mirror_parts_view_ck() in MD_SUB.C both test it before running
// Hit_ck_point4()/Mirror_in_view() and setting the per-frame 0x4000 cull bit, so a part without it
// is drawn unconditionally, skipping that cut test. It is set on normal/intact parts at enemy init
// and at death-sequence entry (EM10.C, EM10_S0.C, EM2E.C, EM2F.C, EM22.C, EM24.C, EM33.C).
// EM2E.C's Break_parts() and EM2F.C's Em2f_dmg_cut() clear it (alongside Be_flg |= 0x4A) exactly
// when a part is converted into a detached death/gore piece that should no longer be cut-culled.
#define PARTS_BE_CUT_CK  (1UL << 15)  // gate: apply room/mirror-cut visibility culling to this part (cleared when the part becomes a detached death/gore piece)

// Player-side joint motion state used by Joint_move_p. No other file uses
// JOINT_P.
struct tagJOINT_P
{
    UCHAR   Move_no;        // +0x00 index into the sequence table (x4)
    UCHAR   Move_cnt;       // +0x01 current frame within the move
    UCHAR   Hokan_flg;      // +0x02 hokan (interpolation) strength
    UCHAR   P0_parts_no;    // +0x03 part 0 (root) selector
    UINT    On_parts_flg;   // +0x04 bit per part: decode this part's rotation
    MATRIX  P0_m;           // +0x08 root rotation matrix
    SVECTOR P0_sv;          // +0x28 root rotation as short vector
};

/*
    records the part count and the parts-work pointer, and returns the end
    of the parts work area (one 0xAC-byte PARTS_W per part)
 */
ULONG PartsWork_set(ENEMY_WORK* pEm, ULONG work_top);

/*
    initialises every part of pEm from the kan data (position triples and
    parent/child link table), presets the GT3/GT4 packets and returns the
    next free packet address; pKan_t_ptr[0] low half = link-table offset
    (& ~3), [1] low half = link entry count, position triples start at
    kan+8
 */
ULONG PartsWork_link(ENEMY_WORK* pEm, ULONG Packet_top, ULONG* pKan_t_ptr, ULONG Flg);

/*
    same initialisation as PartsWork_link without the packet preset and link
    table: sets identity matrices, zero rotation and the kan position triples
 */
VOID Init_Parts_work(ENEMY_WORK* pEm);

/*
    PARTS_W setup from kan data: per-part defaults, position triples and the
    parent/child pointer links; the pointer-slot writes at part-array words
    0x1D/0x25 are PARTS_W.pSuper (byte 0x74) and PARTS_W.pOya_parts (byte
    0x94)
 */
VOID Parts_work_kan_init(ENEMY_WORK* pEm, USHORT* pKan);

/*
    returns the memory needed for the parts' TMD-derived packet buffers
 */
ULONG Mem_ck_Parts_work(ENEMY_WORK* pEm);

/*
    transforms enemy object parts using rotation/scale matrices; handles
    super-matrix composition, light setup, and dispatches per-part
    rendering (ko_joint_trans2 / ko_joint_trans3)
 */
VOID Joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG Be_flg, VECTOR* pPos);

/*
    per-part transform with lighting, optional scaling, attribute-driven
    sort-dispatch (SortGT3_neo / SortGT4_neo / Bomb / Ryu variants)
 */
VOID ko_joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG be_flg, MATRIX* wm);

/*
    sorts textured gouraud-shaded triangle primitives into the OT
 */
VOID SortGT3_neo(TMD_MEM* pT_head, POLY_GT3* bp, ULONG Cv, ULONG D0);

/*
    sorts textured gouraud-shaded quad primitives into the OT
 */
VOID SortGT4_neo(TMD_MEM* pT_head, POLY_GT4* bp, ULONG Cv, ULONG D0);

/*
    simplified per-part transform (no lighting/scaling path); handles
    parts_bomb / parts_ryu dispatch only
 */
VOID ko_joint_trans3(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG be_flg, MATRIX* wm);

/*
    rebuilds the root rotation of pEm and runs ko_joint_trans3 on every part
 */
VOID Joint_pos_trans(ENEMY_WORK* pEm);

/*
    physics: bounces a detached part off the floor, applies friction
 */
VOID Parts_down(PARTS_W* pP_ptr, MATRIX* wm);

/*
    advances bomb-flying part physics each frame
 */
VOID Parts_bomb(PARTS_W* pP_ptr);

/*
    counts down a flowing part timer and triggers its fall sequence
 */
VOID Parts_ryu(PARTS_W* pP_ptr);

/*
    interpolates between two rotation matrices pM0 and pM1 into pM2 using
    GTE fixed-point lerp (Late = 0..0x1000)
 */
VOID HMatrix(MATRIX* pM0, MATRIX* pM1, MATRIX* pM2, ULONG Late);

/*
    variant of HMatrix that also lerps the translation vector; used by
    J_seq2 for smooth matrix interpolation
 */
VOID HMatrix1(MATRIX* pM0, MATRIX* pM1, MATRIX* pM2, ULONG Late);

/*
    adds tinted highlight colour to GT3/GT4 primitive packets in-place;
    pMw = model work block, Pluscolor_1 = base colour, Pluscolor_2 = blend
    colour
 */
VOID Model_color_plus(MODEL_WORK* pMw, ULONG Pluscolor_1, ULONG Pluscolor_2);

/*
    advances the motion sequencer by one frame and dispatches to J_seq
 */
ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);

/*
    core joint animation sequencer: unpacks 12-bit packed rotation data
    into PARTS_W rotation fields, optionally lerps with the previous frame
    (hokan interpolation), builds rotation matrices, advances Move_cnt
 */
ULONG J_seq(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg);

/*
    GTE-assisted short-vector interpolation: lerps sv0 toward sv1, writes
    the result into sv2, with a clamped max step of 0x1000
 */
VOID hokan_svec(SVECTOR* sv0, SVECTOR* sv1, SVECTOR* sv2, ULONG late);

/*
    re-presets the player's part packets; part 11 is borrowed to point at
    the gpPl_* buffers while every part is re-presetted, then restored;
    Player Id 0/2 also gets a Texture_Move when Common_flg bits 0x3E are
    set. Globals used (gpPl_tmd_ptr, gpPl_tmd2_ptr, gpPl_pac_ptr,
    gpPl_pac2_ptr) are owned by the player module and are not declared here
 */
VOID Pl_set_packet(VOID);

/*
    player-side motion sequencer (JOINT_P variant); decodes the frame's
    rotation data for the parts selected by On_parts_flg, plus the root
    position into P0_m / P0_sv, interpolating against the previous frame
    when Hokan_flg is set
 */
ULONG Joint_move_p(JOINT_P* pJp, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);

/*
    same as Joint_move but calls J_seq2 (uses the MatrixNormal_2 branch)
 */
ULONG Joint_move2(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);

/*
    variant of J_seq for player-type models: unpacks 12-bit rotations
    directly into PARTS_W.Rot fields and calls MatrixNormal_2; when hokan
    is active, uses HMatrix for matrix-space interpolation
 */
ULONG J_seq2(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg);

/*
    advances the motion by one frame without posing the parts: the same
    forward-only frame lookup as Joint_move, then the Move_cnt step that
    ends J_seq and J_seq2; Em10_mv01 and Em10_mv02 call it on every third
    frame (Move_cnt % 3 == 2) to skip a frame
 */
ULONG Joint_move_skip(ENEMY_WORK* pEm, ULONG Seq_t_ptr);

#endif      // JOINT_H
