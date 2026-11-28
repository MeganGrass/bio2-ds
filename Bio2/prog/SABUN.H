/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SABUN.H
 */

#ifndef SABUN_H
#define SABUN_H

#include "DEF\TYPES.H"

/*
    the morph data (pSa_dat) is: [0] bitmask of parts with morph data,
    [1] byte offset of the part-position frames, [2] byte stride between
    them. from word 3 follow per-part headers: [0] byte offset of the vertex
    frames, [1] frame length in bytes, [2] block count (low half), then one
    word per block (low half = 12-bit weight, high half = position frame
    index)
 */

// not used by any code in the tree
struct tagSAB
{
    SHORT org_vx;
    SHORT org_vy;
    SHORT org_vz;
    SHORT sa_vx;
    SHORT sa_vy;
    SHORT sa_vz;
};

/*
    store pSa in pEm->pSa_dat and, if its part bitmask is nonzero, set each
    part's pSa_dat_head to its header in the data (0 for parts without one)
 */
VOID Sa_dat_set(ENEMY_WORK* pEm, ULONG* pSa);

/*
    blend two vertex frames by the first block's weight into the TMD
    vertices; frame B starts (frame length / 2) * 2 SHORTs after frame A,
    twice the spacing Sa_parts_allmv uses. then blend position frames 0 and
    1 into the positions of the parts listed in the KAN link entry for
    Parts_no. no caller found
 */
VOID Sa_parts_mod(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    copy vertex frame 0 into the TMD vertices and blend each block's frame
    (1, 2, ...) over them by its weight; then set the positions of the parts
    in the KAN link entry for Parts_no from position frame 0 and blend each
    block's position frame into them. the part pass does not reload the
    weight, so every block there uses the last block's weight. no caller
    found
 */
VOID Sa_parts_allmv2(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    copy vertex frame 0 into the TMD vertices and, when Parts_no is within
    the KAN count, position frame 0 into the parts in its KAN link entry.
    then for each block with a nonzero weight, blend its vertex frame (1, 2,
    ...) into the vertices and its position frame into those parts. the
    vertex-pass GPF12/GPL12 and the part-pass GPL12 use the project's
    cop2-only macros (Gte_gpf12_cop2 / Gte_gpl12_cop2), the part-pass GPF12
    uses gte_gpf12
 */
VOID Sa_parts_allmv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    part positions only: if Parts_no + 1 is below the KAN part count, set
    parts 1 and up from position frame 0; then blend each block's position
    frame into parts 1 and up by its weight. of pP_ptr, only pSa_dat_head
    and Parts_no are used
 */
VOID Sa_parts_offset_allmv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    vertex morph: copy vertex frame 0 into the vertex array described by
    pTmd (base, count), five vertices per pass, so the count must be a
    multiple of 5; then blend each block's frame k = 1, 2, ... with a nonzero
    weight (pSa_head[2+k]) into every vertex. pP_ptr is not read
 */
VOID Sa_morph_trans(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG* pTmd, ULONG* pSa_head);

#endif      // SABUN_H
