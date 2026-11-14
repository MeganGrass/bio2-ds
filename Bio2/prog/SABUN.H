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

// one morph vertex: org_* is the base vertex and sa_* is its morph delta
// (the "sabun" difference applied to the model each frame)
struct tagSAB
{
    SHORT org_vx; // base vertex x
    SHORT org_vy; // base vertex y
    SHORT org_vz; // base vertex z
    SHORT sa_vx;  // delta x
    SHORT sa_vy;  // delta y
    SHORT sa_vz;  // delta z
};

/*
    build the Sa_dat_head pointer table for each part from the delta bitmask
 */
VOID Sa_dat_set(ENEMY_WORK* pEm, ULONG* pSa);

/*
    blend frame A and frame B into the TMD vertices, then into every part
    listed in the KAN table entry for Parts_no
 */
VOID Sa_parts_mod(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    copy frame A into the vertex array, blend each block over the vertices,
    then place and blend the entry's parts from the KAN table for Parts_no
 */
VOID Sa_parts_allmv2(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    copy frame A into the vertex array, then blend each morph target into
    the vertices and (when Parts_no is within the KAN count) its parts
 */
VOID Sa_parts_allmv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    offset-form block blend: copy the frame-A offset vertex into the part
    following Parts_no, then blend each block's frame into that run of parts
 */
VOID Sa_parts_offset_allmv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    GTE morph helper: copy frame 1 into the TMD vertex array, then blend
    each morph target k (weight pSa_head[3+k]) into every vertex
 */
VOID Sa_morph_trans(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG* pTmd, ULONG* pSa_head);

#endif      // SABUN_H
