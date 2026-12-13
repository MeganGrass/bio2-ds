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

#include "TYPES.H"

#include <LIBGTE.H>

#define JOINT_FWD               0                         // Late_flg direction: play forward
#define JOINT_REV               1                         // Late_flg direction: play from the end (any non-zero high half does)
#define JOINT_LATE_DIR          0xFFFF0000                // Late_flg direction half
#define JOINT_LATE_RATE         0xFFFF                    // Late_flg blend rate half (ONE = 1.0)
#define JOINT_LATE(dir, rate)   ((rate) | ((dir) << 16))  // Late_flg word from direction and rate

#define JointMove(pEm, Kan_t_ptr, Seq_t_ptr, dir, rate)    Joint_move(pEm, Kan_t_ptr, Seq_t_ptr, JOINT_LATE(dir, rate))    // Joint_move with direction and rate given separately
#define JointMove2(pEm, Kan_t_ptr, Seq_t_ptr, dir, rate)   Joint_move2(pEm, Kan_t_ptr, Seq_t_ptr, JOINT_LATE(dir, rate))   // Joint_move2 with direction and rate given separately
#define JointMoveP(pJp, Kan_t_ptr, Seq_t_ptr, dir, rate)   Joint_move_p(pJp, Kan_t_ptr, Seq_t_ptr, JOINT_LATE(dir, rate))  // Joint_move_p with direction and rate given separately

#define PartsColor(pParts)  ((PARTS_COLOR_CH_FREE_WORK*)(pParts)->Free)  // the colour words of a part (PARTS_W.Free)
#define PartsW(Addr)        ((PARTS_W*)(Addr))                           // part address held in a ULONG, as a PARTS_W pointer

#define PARTS_BE_PRESENT      (1UL << 0)                      // PARTS_W.Be_flg: part is present; Joint_trans2 transforms only these
#define PARTS_BE_BIT1         (1UL << 1)                      // set when a part comes off; read only by the blood picks of EM20.C and EM25_S0.C
#define PARTS_BE_BOMB         (1UL << 3)                      // Parts_bomb motion; sorted with Bomb_Parts_SortGT3/GT4
#define PARTS_BE_RYU          (1UL << 4)                      // Parts_ryu motion; sorted with Ryu_Parts_SortGT3/GT4
#define PARTS_BE_MOTION       (PARTS_BE_BOMB | PARTS_BE_RYU)  // either motion replaces the normal sort
#define PARTS_BE_DOWN         (1UL << 5)                      // detached part falling and bouncing (Parts_down)
#define PARTS_BE_KEEP_WORKM   (1UL << 6)                      // keep Workm; do not recompose it from the part rotation and parent matrix
#define PARTS_BE_COLOR_PLUS   (1UL << 7)                      // Model_color_plus runs after the normal sort
#define PARTS_BE_NO_ROTMATRIX (1UL << 9)                      // J_seq does not build the part's rotation matrix
#define PARTS_BE_SCALE_SIZE   (1UL << 10)                     // scale the screen matrix by the part's Size_x/y/z
#define PARTS_BE_PARENT_SCALE (1UL << 11)                     // scale the part offset by the parent's Size_x/y/z when rebuilding Workm
#define PARTS_BE_OWN_LIGHT    (1UL << 12)                     // light the part at its own position, then restore the root's light
#define PARTS_BE_WORLD_SCALE  (1UL << 13)                     // scale by Size_x/y/z along the world axes
#define PARTS_BE_NO_DRAW      (1UL << 14)                     // do not sort the part; Parts_bomb/Parts_ryu still advance
#define PARTS_BE_CUT_CK       (1UL << 15)                     // set PARTS_BE_NO_DRAW when the part is out of the camera view

#define PARTS_ATTR_SEMI_ON    (1UL << 1)                      // PARTS_W.Attribute: semi-transparent polygons (SEMI_ON of an object model)
#define PARTS_ATTR_ABR_MASK   (3UL << 2)                      // semi-transparency rate, added to the tpage of the packets (ABR_1, ABR_2)

typedef struct { ULONG w[5]; } MAT_ROT_W;   // w: the rotation part of a MATRIX (3x3 shorts plus pad) as five words

typedef struct KAN_HEAD
{
    USHORT dummy00;     // +0x00 link table byte offset (low 2 bits ignored)
    USHORT Bone_ofs;    // +0x02 frame data offset (frame n = Kan + Bone_ofs + n * (Rec_hi >> 2) * 4)
    USHORT Parts_cnt;   // +0x04 part count, also the link table entry count
    USHORT Rec_hi;      // +0x06 frame record size; the code uses Rec_hi >> 2 words
} KAN_HEAD;

typedef struct KO_TBL
{
    USHORT ko_num;      // +0x00 number of part indices in the list
    USHORT ko_t_off;    // +0x02 byte offset of the list from the start of the link table
} KO_TBL;

typedef struct KAN_FRAME
{
    SHORT Pos_x;    // +0x00 root position x
    SHORT Pos_y;    // +0x02 root position y, scaled by Parts0_pos_y / ONE when read
    SHORT Pos_z;    // +0x04 root position z
    SHORT Unk_06;   // +0x06 not read
    UINT  Unk_08;   // +0x08 not read
    UINT  Unk_0c;   // +0x0C first packed rotation word
} KAN_FRAME;

typedef struct KAN_ROT_LANES
{
    UCHAR Unk_00;   // +0 bits 0-7 of the word
    UCHAR Unk_01;   // +1 bits 8-15
    UCHAR Unk_02;   // +2 bits 16-23
    UCHAR Unk_03;   // +3 bits 24-31; J_seq2 reads it as the low 8 bits of a 12-bit field
} KAN_ROT_LANES;

typedef struct PARTS_W
{
    ULONG Be_flg;        // PARTS_BE_* bits; enemy overlays also use this word
    ULONG Attribute;     // model-work attribute bits, shared with Model_color_plus
    ULONG* pTmd;         // GT3 TMD_MEM header
    ULONG* pPacket;      // GT3 primitive packet buffer
    ULONG* pTmd2;        // GT4 TMD_MEM header
    ULONG* pPacket2;     // GT4 primitive packet buffer
    SHORT M[3][3];       // current-frame rotation matrix
    LONG Pos_x;          // position x, relative to the parent
    LONG Pos_y;          // position y, relative to the parent
    LONG Pos_z;          // position z, relative to the parent
    SHORT Old_x;         // root: previous position x (motion blend); detached part: velocity x (Parts_down)
    SHORT Old_y;         // root: previous position y; detached part: velocity y
    SHORT Old_z;         // root: previous position z; detached part: velocity z
    SHORT Old_x2;        // detached part: angle x of the rotation Workm is blended toward (Parts_down)
    SHORT Old_y2;        // detached part: angle y of that rotation
    SHORT Old_z2;        // detached part: angle z of that rotation
    USHORT dummy00;      // padding
    MATRIX Workm;        // working (world) transform matrix
    SHORT Cdir_x;        // current rotation x, fed to RotMatrix
    SHORT Cdir_y;        // current rotation y, fed to RotMatrix
    SHORT Cdir_z;        // current rotation z, fed to RotMatrix
    USHORT dummy01;      // padding
    ULONG Poly_rgb;      // base packet colour (default 0x808080)
    ULONG* pSuper;       // parent part's world matrix
    UCHAR Parts_no;      // part index
    SCHAR Timer1;        // detached part: fall acceleration, added to velocity y each frame (Parts_down)
    CHAR Timer2;         // detached part: rotation blend countdown, from 15 (Parts_down)
    UCHAR Sabun_flg;     // not used
    SHORT Rot_x;         // unpacked current-frame rotation x
    SHORT Rot_y;         // unpacked current-frame rotation y
    SHORT Rot_z;         // unpacked current-frame rotation z
    SHORT Sabun_cnt0;    // copied with Rot_x/y/z as one SVECTOR in MD_SUB.C
    SHORT Timer0;        // enemy scratch value; EM28.C sets it on part 9
    SHORT Timer3;        // detached part state: 0 not started, 3 and 2 bouncing, 1 no longer moving (Parts_down)
    ULONG* pSa_dat_head; // morph/blend data head (SABUN.C and several enemy overlays)
    SHORT Size_x;        // scale x
    SHORT Size_y;        // scale y
    SHORT Size_z;        // scale z
    SHORT dummy03;       // padding
    ULONG* pOya_parts;   // parent part, addressed as &parent->Be_flg
    SHORT Free[10];      // scratch, read through PartsColor, PartsNeck, PartsBomb, PartsRyu, PartsBow or an overlay struct
} PARTS_W;

typedef struct PARTS_COLOR_CH_FREE_WORK
{
    ULONG Color1;   // +0x00 Pluscolor_1 of Model_color_plus (0x00BBGGRR)
    ULONG Color2;   // +0x04 Pluscolor_2 of Model_color_plus (0x00BBGGRR)
} PARTS_COLOR_CH_FREE_WORK;

typedef struct JOINT_P
{
    UCHAR   Move_no;        // +0x00 index into the sequence table (x4)
    UCHAR   Move_cnt;       // +0x01 current frame within the move
    UCHAR   Hokan_flg;      // +0x02 non-zero: blend with the previous rotation; counted down
    UCHAR   P0_parts_no;    // +0x03 P0 is captured only when this is 0, from the first part's rotation
    UINT    On_parts_flg;   // +0x04 bit per part: decode and apply this part's rotation
    MATRIX  P0_m;           // +0x08 P0 rotation matrix; t[1] receives the scaled root y
    SVECTOR P0_sv;          // +0x28 P0 rotation angles
} JOINT_P;

// after the structs: OMA.H, reached through these two, has a PARTS_W member
#include "EM_SUB.H"
#include "MD_SUB.H"

/*
    builds pEm's root rotation (with the super matrix and the Size scale when
    the Be_flg bits ask for them), lights the model and transforms its present
    parts. if pPos is inside the current cut area and DISP_OFF is clear, every
    part goes through ko_joint_trans2; otherwise only parts with
    PARTS_BE_OWN_LIGHT or PARTS_BE_CUT_CK do, the rest through ko_joint_trans3

    pEm       enemy being drawn
    pP_ptr    first part of its parts work (Parts_num parts)
    Be_flg    enemy Be_flg: EM_BE_SUPER_MATRIX, EM_BE_SUPER_TRANS, EM_BE_JOINT_EXTRA, DISP_OFF
    pPos      position tested against the current cut area
 */
VOID Joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG Be_flg, VECTOR* pPos);

/*
    draws one part: composes its world matrix, sets the light and screen
    matrices and sorts its polygons into G.Ot1 (the bomb/ryu motions use their
    own sort and then advance). a part whose parent has PARTS_BE_DOWN set and
    PARTS_BE_PRESENT clear only gets Be_flg = PARTS_BE_DOWN. the variable
    reuse and word-wise matrix stores are needed for code generation

    pEm       enemy that owns the part
    pP_ptr    part to draw
    be_flg    the part's Be_flg (PARTS_BE_*), which selects the steps
    wm        world matrix of the part (its Workm), written
 */
VOID ko_joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG be_flg, MATRIX* wm);

/*
    sorts the TMD's triangles with the current GTE matrices: drops those failing
    the clip test or with OTZ below 8, lights the rest into every second packet
    from bp and links them into G.Ot1

    pT_head   TMD to draw
    bp        first packet of the current buffer
    Cv        base colour, 0x00BBGGRR
    D0        semi-transparency bit, 0 or 1
 */
VOID SortGT3_neo(TMD_MEM* pT_head, POLY_GT3* bp, ULONG Cv, ULONG D0);

/*
    as SortGT3_neo, for quads

    pT_head   TMD to draw
    bp        first packet of the current buffer
    Cv        base colour, 0x00BBGGRR
    D0        semi-transparency bit, 0 or 1
 */
VOID SortGT4_neo(TMD_MEM* pT_head, POLY_GT4* bp, ULONG Cv, ULONG D0);

/*
    like ko_joint_trans2 without lighting, scaling or drawing: composes the
    world matrix, applies Parts_down and advances Parts_bomb / Parts_ryu. a
    screen matrix is also computed but not used

    pEm       enemy that owns the part
    pP_ptr    part to update
    be_flg    the part's Be_flg; PARTS_BE_KEEP_WORKM, PARTS_BE_DOWN, PARTS_BE_BOMB and PARTS_BE_RYU are used
    wm        world matrix of the part (its Workm), written
 */
VOID ko_joint_trans3(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG be_flg, MATRIX* wm);

/*
    records the part count and the parts work pointer in pEm

    pEm       enemy
    work_top  address of the parts work area
    returns   end of the parts work area (one 0xAC-byte PARTS_W per part)
 */
ULONG PartsWork_set(ENEMY_WORK* pEm, ULONG work_top);

/*
    initialises every part of pEm from the kan data (position triples and
    parent/child link table) and presets the GT3/GT4 packets

    pEm         enemy
    Packet_top  address of the first free packet
    pKan_t_ptr  kan data (KAN_HEAD)
    Flg         preset flag passed to PresetObjectGT3_neo / PresetObjectGT4_neo
    returns     next free packet address
 */
ULONG PartsWork_link(ENEMY_WORK* pEm, ULONG Packet_top, ULONG* pKan_t_ptr, ULONG Flg);

/*
    like PartsWork_link without the packet preset and the link table: ties
    part 0 to pEm and sets identity matrices, defaults, PARTS_BE_PRESENT and the kan
    position triples on every part; TMD pointers and part numbers are not set

    pEm       enemy; the kan data is pEm->pKan_t_ptr
 */
VOID Init_Parts_work(ENEMY_WORK* pEm);

/*
    like PartsWork_link without setting the TMD pointers or presetting
    packets: per-part defaults, part numbers, position triples and
    parent/child links

    pEm       enemy
    pKan      kan data
 */
VOID Parts_work_kan_init(ENEMY_WORK* pEm, USHORT* pKan);

/*
    sums the packet memory the parts of pEm need

    pEm       enemy
    returns   sum over all parts of 12 + 20 * GT3 polygon count + 26 * GT4 polygon count
 */
ULONG Mem_ck_Parts_work(ENEMY_WORK* pEm);

/*
    rebuilds the root rotation of pEm (with the Size scale when
    EM_BE_JOINT_EXTRA is set) and runs ko_joint_trans3 on every part

    pEm       enemy
 */
VOID Joint_pos_trans(ENEMY_WORK* pEm);

/*
    moves a detached part: while Timer3 is 0, turns its launch values into a
    velocity (on entry Old_x is the launch yaw, Old_y the vertical speed and
    Old_z the speed turned by that yaw). while Timer3 > 1 applies gravity,
    bounces off the floor with damping and an effect, and reverses off walls
    at a quarter speed. while Timer2 is not negative blends its rotation
    toward the Old_*2 angles. clears the present bit at the second bounce, or
    at the first for parts with PARTS_BE_RYU, which also get a flattened scale

    pP_ptr    detached part
    wm        world matrix of the part; its translation is moved
 */
VOID Parts_down(PARTS_W* pP_ptr, MATRIX* wm);

/*
    one frame of a blown-off part: counts PartsBomb Cnt0 up, or clears Be_flg when
    its low 15 bits are already 29 or more; either way then applies vertical
    speed V0_y (changed by G) and forward speed V0_z (changed by Gxz, floored
    at 0) along heading V0_x

    pP_ptr    part
 */
VOID Parts_bomb(PARTS_W* pP_ptr);

/*
    while PartsRyu R_timer & 0x7FFF is non-zero, counts it down and adds Gt3_gy
    and Gt4_gy to Gt3_y and Gt4_y; when R_timer reaches 0x8000, sets
    the part up to fall through Parts_down

    pP_ptr    part
 */
VOID Parts_ryu(PARTS_W* pP_ptr);

/*
    blends the rotation of pM0 and pM1 into pM2 with weights ONE - Late and
    Late, then normalises it (MatrixNormal_0); translation is not written

    pM0       first matrix, weight ONE - Late
    pM1       second matrix, weight Late
    pM2       result; may be the same matrix as pM0 or pM1
    Late      weight of pM1, 0..ONE
 */
VOID HMatrix(MATRIX* pM0, MATRIX* pM1, MATRIX* pM2, ULONG Late);

/*
    as HMatrix but normalises with MatrixNormal_2 and also blends the
    translation, using the low 16 bits of each t[]; not called

    pM0       first matrix, weight ONE - Late
    pM1       second matrix, weight Late
    pM2       result
    Late      weight of pM1, 0..ONE
 */
VOID HMatrix1(MATRIX* pM0, MATRIX* pM1, MATRIX* pM2, ULONG Late);

/*
    recolours the current buffer's packets of a model. GT3: vertex 1 takes
    Pluscolor_1, vertex 2 is averaged with Pluscolor_2. GT4: vertex 1 is
    averaged with Pluscolor_1, vertex 2 with Pluscolor_2, and vertex 3 takes
    Pluscolor_1

    pMw           model work (a part's Attribute) whose packets are recoloured
    Pluscolor_1   colour, 0x00BBGGRR
    Pluscolor_2   colour, 0x00BBGGRR
 */
VOID Model_color_plus(MODEL_WORK* pMw, ULONG Pluscolor_1, ULONG Pluscolor_2);

/*
    sets pEm->pNow_seq to the entry for Move_no / Move_cnt (counted from the
    end for JOINT_REV) and runs J_seq, which works on G.pEm

    pEm         enemy
    Kan_t_ptr   kan data
    Seq_t_ptr   sequence table
    Late_flg    direction and blend rate, see JOINT_LATE
    returns     1 when the move wraps, else 0
 */
ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);

/*
    poses G.pEm from one frame: unpacks the root position and part rotations,
    blends them with the previous values while Hokan_flg is non-zero (old-value
    weight Late_flg's low half times Hokan_flg, which counts down once per
    call), builds the part matrices (unless PARTS_BE_NO_ROTMATRIX), advances Move_cnt

    Kan_t_ptr   kan data
    Seq_t_ptr   sequence table
    pSeq_ptr    sequence entry of the frame; its SEQ_KEY_MASK bits are the frame number
    Late_flg    blend rate in the low half, see JOINT_LATE
    returns     1 when the move wraps, else 0
 */
ULONG J_seq(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg);

/*
    interpolates angle vectors into sv2 with weights ONE - late for sv0 and
    late for sv1. first reduces sv0 to 12 bits and shifts sv1 by 0x1000 where
    needed so each difference is within half a turn; both inputs are modified

    sv0       first angles, weight ONE - late
    sv1       second angles, weight late
    sv2       result
    late      weight of sv1, 0..ONE
 */
VOID hokan_svec(SVECTOR* sv0, SVECTOR* sv1, SVECTOR* sv2, ULONG late);

/*
    re-presets all the player's part packets, if the player has a TMD. part 11
    is pointed at the gpPl_* TMDs and packets meanwhile and then restored.
    for player Id PLD_00 or PLD_02 with COMMON_FLG_62 set, also runs
    Texture_Move on part 0
 */
VOID Pl_set_packet(VOID);

/*
    J_seq variant for the parts of G.pEm selected by pJp->On_parts_flg, with no
    root position: stores the scaled root y in P0_m.t[1] and, when P0_parts_no
    is 0, the first part's rotation in P0_sv / P0_m. blends with Late_flg's low
    half while Hokan_flg is non-zero, decrementing it once per part. no pNow_seq

    pJp         motion state
    Kan_t_ptr   kan data
    Seq_t_ptr   sequence table
    Late_flg    direction and blend rate, see JOINT_LATE
    returns     1 when the move wraps, else 0
 */
ULONG Joint_move_p(JOINT_P* pJp, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);

/*
    same as Joint_move but runs J_seq2

    pEm         enemy
    Kan_t_ptr   kan data
    Seq_t_ptr   sequence table
    Late_flg    direction and blend rate, see JOINT_LATE
    returns     1 when the move wraps, else 0
 */
ULONG Joint_move2(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);

/*
    J_seq variant: unpacks rotations into PARTS_W.Rot fields and builds the
    matrices with MatrixNormal_2; while Hokan_flg is non-zero, blends each
    previous and new matrix with HMatrix instead (Late 0xFFF minus the
    position blend weight). does not write Cdir or test PARTS_BE_NO_ROTMATRIX

    Kan_t_ptr   kan data
    Seq_t_ptr   sequence table
    pSeq_ptr    sequence entry of the frame; its SEQ_KEY_MASK bits are the frame number
    Late_flg    blend rate in the low half, see JOINT_LATE
    returns     1 when the move wraps, else 0
 */
ULONG J_seq2(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg);

/*
    advances the motion by one frame without posing the parts: the same
    forward-only frame lookup as Joint_move (sets pNow_seq), then the
    Move_cnt step that ends J_seq and J_seq2. EM10.C calls it for an extra
    frame when Move_cnt % 3 == 2 on fast movers

    pEm         enemy
    Seq_t_ptr   sequence table
    returns     1 when the move wraps, else 0
 */
ULONG Joint_move_skip(ENEMY_WORK* pEm, ULONG Seq_t_ptr);

#endif      // JOINT_H
