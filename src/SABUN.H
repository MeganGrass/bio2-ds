/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SABUN.H
 */

#ifndef SABUN_H
#define SABUN_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"

#define SA_FILE_HEAD        3       // pSa_dat words before the first part header
#define SA_POS_OFS          1       // pSa_dat[] word: byte offset of the position frames
#define SA_POS_STRIDE       2       // pSa_dat[] word: byte stride between position frames
#define SA_VTX_OFS          0       // pSa_dat_head[] word: byte offset of the vertex frames
#define SA_FRM_LEN          1       // pSa_dat_head[] word: frame length in bytes
#define SA_BLK_NUM          2       // pSa_dat_head[] word: block count
#define SA_BLK              3       // pSa_dat_head[] word of block 0, one word per block
#define SA_WEIGHT_FULL      4095    // full blend weight

#define SaBlkWeight(w)      ((w) & 0xFFFF)  // block word: 12-bit blend weight
#define SaBlkFrame(w)       ((w) >> 16)     // block word: position frame index

typedef struct
{
    ULONG Hdr[3];       // vertex frame 0 offset, frame length in bytes, block count (low 16 bits of Hdr[2])
    struct
    {
        SHORT Weight;   // blend weight of the block, ONE = full
        SHORT Hi;       // position frame index of the block
    } Blk[2];
} SA_HEAD;

/*
    stores pSa in pEm->pSa_dat and, when its part bitmask is nonzero, sets each part's pSa_dat_head
    to that part's header (0 for parts without one)

    pEm   enemy whose parts are set up
    pSa   morph data. word 0: bitmask of parts that have data; word 1: byte offset of the position
          frames; word 2: byte stride between position frames. From word 3, one header per part:
          [0] byte offset of the vertex frames, [1] frame length in bytes, [2] block count, then
          one word per block (low half 12-bit weight, high half position frame index)
 */
VOID Sa_dat_set(ENEMY_WORK* pEm, ULONG* pSa);

/*
    blends vertex frame 0 with the frame two frames on by the first block's weight into the TMD
    vertices, then position frames 0 and 1 into the parts listed in the KAN link entry for Parts_no.
    no caller

    pEm      enemy; uses pSa_dat, pKan_t_ptr and pSin_parts_ptr
    pP_ptr   part with the vertices (pTmd) and its header (pSa_dat_head); Parts_no selects the link entry
 */
VOID Sa_parts_mod(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    copies vertex frame 0 into the TMD vertices and blends each block's vertex frame (1, 2, ...) over
    them; then sets the parts in the KAN link entry for Parts_no from position frame 0 and blends each
    block's position frame into them. the part pass does not reload the weight, so every block there
    uses the last vertex block's weight. no caller

    pEm      enemy; uses pSa_dat, pKan_t_ptr and pSin_parts_ptr
    pP_ptr   part with the vertices (pTmd) and its header (pSa_dat_head); Parts_no selects the link entry
 */
VOID Sa_parts_allmv2(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    copies vertex frame 0 into the TMD vertices and, when Parts_no is below the KAN part count, position
    frame 0 into the parts in its KAN link entry; then, for each block with a nonzero weight, blends its
    vertex frame (1, 2, ...) into the vertices and its position frame into those parts

    pEm      enemy; uses pSa_dat, pKan_t_ptr and pSin_parts_ptr
    pP_ptr   part with the vertices (pTmd) and its header (pSa_dat_head); Parts_no selects the link entry
 */
VOID Sa_parts_allmv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    part positions only: when Parts_no + 1 is below the KAN part count, sets parts 1 and up from position
    frame 0; then blends each block's position frame into parts 1 and up by its weight

    pEm      enemy; uses pSa_dat, pKan_t_ptr and pSin_parts_ptr
    pP_ptr   only pSa_dat_head and Parts_no are used
 */
VOID Sa_parts_offset_allmv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    vertex morph: copies vertex frame 0 into the vertex array of pTmd, five vertices per pass, then blends
    each block's frame k = 1, 2, ... with a nonzero weight into every vertex. the vertex count must be a
    multiple of 5

    pEm        enemy; uses pSa_dat
    pP_ptr     not used
    pTmd       word 0 vertex array address, word 1 vertex count
    pSa_head   part header: vertex frame offset, frame length and block weights, as in Sa_dat_set
 */
VOID Sa_morph_trans(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG* pTmd, ULONG* pSa_head);

#endif      // SABUN_H
