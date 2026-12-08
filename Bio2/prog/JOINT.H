/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\JOINT.H
 */

#ifndef JOINT_H
#define JOINT_H

#include "DEF\TYPES.H"
#include <LIBGTE.H>

// last argument (Late_flg) of Joint_move, Joint_move2 and Joint_move_p: playback direction in the high half,
// blend rate (4096 = 1.0) in the low half. any non-zero high half plays the sequence from its end
#define JOINT_FWD           0
#define JOINT_REV           1
#define JOINT_LATE_DIR      0xFFFF0000
#define JOINT_LATE_RATE     0xFFFF
#define JOINT_LATE(dir, rate)   ((rate) | ((dir) << 16))

// A MATRIX rotation part (3x3 shorts plus pad) viewed as five words.
typedef struct { ULONG w[5]; } MAT_ROT_W;

// Animation table header at Kan.
typedef struct tagKAN_HEAD
{
    USHORT dummy00;     // +0x00 link table byte offset (low 2 bits ignored), read as a USHORT by PartsWork_link and Parts_work_kan_init
    USHORT Bone_ofs;    // +0x02 frame data offset (frame n = Kan + Bone_ofs + n * (Rec_hi >> 2) * 4)
    USHORT Parts_cnt;   // +0x04 part count, also used as the link table entry count
    USHORT Rec_hi;      // +0x06 frame record size; the code uses Rec_hi >> 2 words
} KAN_HEAD;

// Head of a frame record.
typedef struct tagKAN_FRAME
{
    SHORT Pos_x;    // +0x00 root position x
    SHORT Pos_y;    // +0x02 root position y, scaled by Parts0_pos_y / 0x1000 when read
    SHORT Pos_z;    // +0x04 root position z
    SHORT Unk_06;   // +0x06 not read
    UINT  Unk_08;   // +0x08 not read
    UINT  Unk_0c;   // +0x0C first packed rotation word
} KAN_FRAME;

// Byte lanes of one packed rotation word. A group of 9 words holds 8 parts of
// 12-bit x, y, z fields. The bytes are Unk_xx (byte offset in the word).
typedef struct tagKAN_ROT_LANES
{
    UCHAR Unk_00;   // +0 bits 0-7 of the word
    UCHAR Unk_01;   // +1 bits 8-15
    UCHAR Unk_02;   // +2 bits 16-23
    UCHAR Unk_03;   // +3 bits 24-31; J_seq2 reads it as the low 8 bits of a 12-bit field
} KAN_ROT_LANES;

// Per-part joint/parts work block, linked into a parent/child tree by
// pOya_parts/pSuper.
struct tagPARTS_W
{
    ULONG Be_flg;           // part flag bits, see the list and PARTS_BE_* below; overlay files also use this word
    ULONG Attribute;        // model-work attribute bits, shared with Model_color_plus
    ULONG* pTmd;            // GT3 TMD_MEM header
    ULONG* pPacket;         // GT3 primitive packet buffer
    ULONG* pTmd2;           // GT4 TMD_MEM header
    ULONG* pPacket2;        // GT4 primitive packet buffer
    SHORT M[3][3];          // current-frame rotation matrix
    LONG Pos_x;              // position x, relative to the parent
    LONG Pos_y;              // position y, relative to the parent
    LONG Pos_z;              // position z, relative to the parent
    SHORT Old_x;             // root: previous position x (motion blend); detached part: velocity x (Parts_down)
    SHORT Old_y;             // root: previous position y; detached part: velocity y
    SHORT Old_z;             // root: previous position z; detached part: velocity z
    SHORT Old_x2;            // detached part: angle x of the rotation Workm is blended toward (Parts_down)
    SHORT Old_y2;            // detached part: angle y of that rotation
    SHORT Old_z2;            // detached part: angle z of that rotation
    USHORT dummy00;          // padding
    MATRIX Workm;            // working (world) transform matrix
    SHORT Cdir_x;            // current rotation x, fed to RotMatrix
    SHORT Cdir_y;            // current rotation y, fed to RotMatrix
    SHORT Cdir_z;            // current rotation z, fed to RotMatrix
    USHORT dummy01;          // padding
    ULONG Poly_rgb;          // base packet colour (default 0x808080)
    ULONG* pSuper;           // parent part's world matrix
    UCHAR Parts_no;          // part index
    SCHAR Timer1;            // detached-part fall acceleration, added to velocity y each frame (Parts_down)
    CHAR Timer2;             // detached-part rotation blend countdown, from 15 (Parts_down)
    UCHAR Sabun_flg;         // no use found by this name
    SHORT Rot_x;             // unpacked current-frame rotation x
    SHORT Rot_y;             // unpacked current-frame rotation y
    SHORT Rot_z;             // unpacked current-frame rotation z
    SHORT Sabun_cnt0;        // copied with Rot_x/y/z as one SVECTOR in MD_SUB.C
    SHORT Timer0;            // scratch in Em28_ude (EM28.C): a vertical speed in one motion, a frame counter in others
    SHORT Timer3;            // detached-part state: 0 not started, 3 and 2 bouncing, 1 no longer moving (Parts_down)
    ULONG* pSa_dat_head;     // morph/blend data head (SABUN.C and several enemy overlays)
    SHORT Size_x;            // scale x
    SHORT Size_y;            // scale y
    SHORT Size_z;            // scale z
    SHORT dummy03;           // padding
    ULONG* pOya_parts;       // parent PARTS_W, addressed as &parent->Be_flg
    SHORT Free[10];          // scratch fields: motion data in Parts_bomb/Parts_ryu, two colour words for Model_color_plus
};

// Motion state for Joint_move_p, which animates a subset of the parts of G.pEm
// independently of the enemy's own motion fields (used by EM10_S0.C).
struct tagJOINT_P
{
    UCHAR   Move_no;        // +0x00 index into the sequence table (x4)
    UCHAR   Move_cnt;       // +0x01 current frame within the move
    UCHAR   Hokan_flg;      // +0x02 non-zero: blend with the previous rotation; counted down
    UCHAR   P0_parts_no;    // +0x03 P0 is captured only when this is 0, from the first part's rotation
    UINT    On_parts_flg;   // +0x04 bit per part: decode and apply this part's rotation
    MATRIX  P0_m;           // +0x08 P0 rotation matrix; t[1] receives the scaled root y
    SVECTOR P0_sv;          // +0x28 P0 rotation angles
};

// Be_flg bits as JOINT.C reads them (enemy overlay files also use this word):
//   0x1 present; 0x8 Parts_bomb motion; 0x10 Parts_ryu motion; 0x20 Parts_down fall;
//   0x40 keep Workm (no recompose); 0x80 Model_color_plus after sorting; 0x200 J_seq skips RotMatrix;
//   0x400 scale the part by Size; 0x800 scale the offset by the parent Size; 0x1000 own light;
//   0x2000 world-axis scale by Size; 0x4000 do not draw; 0x8000 cut visibility check
//   0x8 and 0x10 also replace the normal sort in ko_joint_trans2
#define PARTS_BE_PRESENT  (1UL << 0)  // part-present/active guard

// bit 15 gates the cut visibility check: when a part with this bit is out of view, ko_joint_trans2()
// (Hit_ck_point4) sets 0x4000 in its local copy of the flags, and Mirror_parts_view_ck() in MD_SUB.C
// (Mirror_in_view) sets it in the mirrored part's Be_flg after clearing it; a part without this bit
// skips that test
#define PARTS_BE_CUT_CK  (1UL << 15)  // apply cut visibility culling to this part

/*
    builds pEm's root matrix (rotation, optional super matrix and Size scale),
    sets up lighting and processes its present parts. if pPos is inside the
    current cut area and DISP_OFF is clear, all go through
    ko_joint_trans2; otherwise only parts with Be_flg 0x9000 do and the rest
    are only transformed (ko_joint_trans3)
 */
VOID Joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG Be_flg, VECTOR* pPos);

/*
    composes a part's world matrix (with parent scaling or Parts_down per
    be_flg), sets its light and screen matrices and sorts its polygons or runs
    the bomb/ryu variants. a part whose parent has bit 5 set and bit 0 clear
    only gets Be_flg = 0x20. the variable reuse, pointer arithmetic and
    word-by-word matrix stores are needed for code generation
 */
VOID ko_joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG be_flg, MATRIX* wm);

/*
    transforms the TMD's triangles with the current GTE matrices, rejects
    those failing the clip test or with OTZ below 8, lights the rest into the
    packets bp (every second one) and links them into G.Ot1; Cv is the base
    colour and D0 sets the semi-transparency bit
 */
VOID SortGT3_neo(TMD_MEM* pT_head, POLY_GT3* bp, ULONG Cv, ULONG D0);

/*
    as SortGT3_neo, for quads
 */
VOID SortGT4_neo(TMD_MEM* pT_head, POLY_GT4* bp, ULONG Cv, ULONG D0);

/*
    like ko_joint_trans2 without lighting, scaling or drawing: composes the
    world matrix, applies Parts_down and advances Parts_bomb / Parts_ryu. a
    screen matrix is also computed but not used
 */
VOID ko_joint_trans3(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG be_flg, MATRIX* wm);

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
    like PartsWork_link without the packet preset and the link table: ties
    part 0 to pEm and sets identity matrices, defaults, Be_flg 1 and the kan
    position triples on every part; TMD pointers and part numbers are not set
 */
VOID Init_Parts_work(ENEMY_WORK* pEm);

/*
    like PartsWork_link for the kan data pKan, without setting the TMD
    pointers or presetting packets: per-part defaults, part numbers, position
    triples and parent/child links
 */
VOID Parts_work_kan_init(ENEMY_WORK* pEm, USHORT* pKan);

/*
    returns the sum over all parts of 12 + 20 * GT3 polygon count + 26 * GT4
    polygon count
 */
ULONG Mem_ck_Parts_work(ENEMY_WORK* pEm);

/*
    rebuilds the root rotation of pEm (with the Size scale when Be_flg &
    0x800) and runs ko_joint_trans3 on every part
 */
VOID Joint_pos_trans(ENEMY_WORK* pEm);

/*
    moves a detached part: while Timer3 is 0, turns its launch values into a
    velocity (on entry Old_x is the launch yaw, Old_y the vertical speed and
    Old_z the speed turned by that yaw). while Timer3 > 1 applies gravity,
    bounces off the floor with damping and an effect, and reverses off walls
    at a quarter speed. while Timer2 is not negative blends its rotation
    toward the Old_*2 angles. it clears the present bit at the second bounce,
    or at the first for parts with Be_flg 0x10, which are also given a
    flattened scale
 */
VOID Parts_down(PARTS_W* pP_ptr, MATRIX* wm);

/*
    one frame of a blown-off part: counts Free[4] up, or clears Be_flg when
    its low 15 bits are already 29 or more; either way then applies vertical
    speed Free[1] (changed by Free[3]) and forward speed Free[2] (changed by
    Free[6], floored at 0) along heading Free[0]
 */
VOID Parts_bomb(PARTS_W* pP_ptr);

/*
    while Free[3] & 0x7FFF is non-zero, counts it down and adds the two signed
    bytes of Free[2] to Free[0] and Free[1]; when Free[3] reaches 0x8000, sets
    the part up to fall through Parts_down
 */
VOID Parts_ryu(PARTS_W* pP_ptr);

/*
    blends the rotation of pM0 and pM1 into pM2 with weights 0x1000 - Late and
    Late, then normalises it (MatrixNormal_0); translation is not written
 */
VOID HMatrix(MATRIX* pM0, MATRIX* pM1, MATRIX* pM2, ULONG Late);

/*
    as HMatrix but normalises with MatrixNormal_2 and also blends the
    translation, using the low 16 bits of each t[]; no caller found
 */
VOID HMatrix1(MATRIX* pM0, MATRIX* pM1, MATRIX* pM2, ULONG Late);

/*
    recolours the current buffer's packets of a model. GT3: vertex 1 takes
    Pluscolor_1, vertex 2 is averaged with Pluscolor_2. GT4: vertex 1 is
    averaged with Pluscolor_1, vertex 2 with Pluscolor_2, and vertex 3 takes
    Pluscolor_1
 */
VOID Model_color_plus(MODEL_WORK* pMw, ULONG Pluscolor_1, ULONG Pluscolor_2);

/*
    sets pEm->pNow_seq to the entry for Move_no / Move_cnt (counted from the
    end for JOINT_REV, see JOINT_LATE()) and returns J_seq's result.
    J_seq works on G.pEm
 */
ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);

/*
    poses G.pEm from one frame: unpacks the root position and 12-bit part
    rotations, blends them with the previous values while Hokan_flg is non-zero
    (old-value weight Late_flg's low half times Hokan_flg, which is counted
    down once per call), builds the part matrices (unless Be_flg 0x200) and
    advances Move_cnt. returns 1 when the move wraps
 */
ULONG J_seq(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg);

/*
    interpolates angle vectors into sv2 with weights 0x1000 - late for sv0 and
    late for sv1. first reduces sv0 to 12 bits and shifts sv1 by 0x1000 where
    needed so each difference is within half a turn; both inputs are modified
 */
VOID hokan_svec(SVECTOR* sv0, SVECTOR* sv1, SVECTOR* sv2, ULONG late);

/*
    re-presets all the player's part packets, if the player has a TMD. part 11
    is pointed at the gpPl_* TMDs and packets meanwhile and then restored.
    for player Id 0 or 2 with COMMON_FLG_PL_TEX set, also runs Texture_Move
    on part 0
 */
VOID Pl_set_packet(VOID);

/*
    J_seq variant driven by a JOINT_P, on the parts of G.pEm selected by
    On_parts_flg; no root position is applied: it only stores the scaled root
    y in P0_m.t[1] and, when P0_parts_no is 0, the first part's rotation in
    P0_sv / P0_m. while Hokan_flg is non-zero it blends with weight Late_flg's
    low half (not scaled by Hokan_flg) and decrements Hokan_flg once per part,
    selected or not. does not set pNow_seq. returns 1 when the move wraps
 */
ULONG Joint_move_p(JOINT_P* pJp, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);

/*
    same as Joint_move but calls J_seq2
 */
ULONG Joint_move2(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);

/*
    J_seq variant: unpacks rotations into PARTS_W.Rot fields and builds the
    matrices with MatrixNormal_2; while Hokan_flg is non-zero, blends each
    previous and new matrix with HMatrix instead (Late 0xFFF minus the
    position blend weight). does not write Cdir or test Be_flg 0x200.
    returns 1 when the move wraps
 */
ULONG J_seq2(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg);

/*
    advances the motion by one frame without posing the parts: the same
    forward-only frame lookup as Joint_move (sets pNow_seq), then the
    Move_cnt step that ends J_seq and J_seq2; returns 1 when the move wraps.
    Em10_mv01 and Em10_mv02 call it to skip a frame when Move_cnt % 3 == 2,
    for Type bit 7 or Free flag 0x8000
 */
ULONG Joint_move_skip(ENEMY_WORK* pEm, ULONG Seq_t_ptr);

#endif      // JOINT_H
