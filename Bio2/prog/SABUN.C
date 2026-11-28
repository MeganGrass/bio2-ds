/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SABUN.C
 */

#include "DEF\TYPES.H"
#include <INLINE_C.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "DEF\GTE_OPS.H"
#include "SABUN.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "TITLE.H"

// 6-byte vector record, the layout of one frame entry; the code below does not use this type
typedef struct
{
    SHORT vx; // x
    SHORT vy; // y
    SHORT vz; // z
} SA_VEC;

VOID Sa_dat_set(ENEMY_WORK* pEm, ULONG* pSa)
{
    ULONG* pBits;     // bitmask of the parts that have SA data
    ULONG Bit_no;     // part number being tested against pBits
    ULONG** ppHead;   // pSa_dat_head slot of the part being filled, stepped one PARTS_W per part
    UINT Parts_cnt;   // number of parts in the model

    pEm->pSa_dat = pSa;
    pBits = pSa;
    if (*pBits != 0)
    {
        Bit_no = 0;
        pSa = pSa + 3;
        ppHead = &pEm->pSin_parts_ptr->pSa_dat_head;
        Parts_cnt = pEm->pTmd[-1] >> 1;
        do
        {
            *ppHead = (ULONG*)0;
            if ((*pBits & 1 << Bit_no) != 0)
            {
                *ppHead = pSa;
                pSa += pSa[2] + 3;
            }
            ppHead = ppHead + sizeof(PARTS_W) / sizeof(ULONG*); // one PARTS_W
            Parts_cnt--;
            Bit_no++;
        } while (Parts_cnt != 0);
    }
}

VOID Sa_parts_mod(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register ULONG i;               // vertex count, then the number of KO parts to blend
    register LONG P0;               // blend weight of frame A (0xFFF - P1)
    register LONG P1;               // blend weight of frame B, 12-bit
    register LONG Data_byte;        // KO part count, counted down in the blend loop
    register PARTS_W* pO;           // part work array of the model
    SVECTOR SA_sv0;                 // frame A vector fed to the GTE
    SVECTOR SA_sv1;                 // frame B vector fed to the GTE
    SVECTOR Tmp_sv;                 // unused; reserves this stack slot
    register SVECTOR* pOrg_sv;      // vertex being blended
    register ULONG* pT_head;        // the enemy's SA data header
    register SHORT* S_dat0;         // frame A data, later position frame 0
    register SHORT* S_dat1;         // frame B data, later position frame 1
    register ULONG* ko_link_ptr;    // first the frame data offset from the part header, then the KAN KO link table
    register ULONG* link_ptr;       // KO link entry of this part
    register UCHAR* kodata;         // list of part indices to blend
    ULONG part_info;           // TMD vertex header address, later this part's KO link entry word
    ULONG sa_head;              // the part's SA header
    ULONG kan_table;            // KAN table base
    ULONG part_slot;            // the part's index into the KO link table
    ULONG frame0_ofs;           // first frame's offset from pT_head
    ULONG frame1_ofs;           // second frame's offset from the first frame
    ULONG ko_left;              // KO part loop test value

    part_info = (ULONG)pP_ptr->pTmd;
    i = ((ULONG*)part_info)[1];
    pOrg_sv = (SVECTOR*)((ULONG*)part_info)[0];

    sa_head = (ULONG)pP_ptr->pSa_dat_head;
    ko_link_ptr = (ULONG*)((ULONG*)sa_head)[0];
    S_dat0 = (SHORT*)((ULONG)ko_link_ptr + (ULONG)pEm->pSa_dat);

    P1 = *(USHORT*)((UCHAR*)sa_head + 0xC);
    P0 = 0xFFF - P1;

    // advances (frame length / 2) * 2 SHORTs, i.e. two frames of frame length bytes
    S_dat1 = S_dat0 + ((((LONG*)sa_head)[1] / 2) * 2);

    SA_sv0.vx = *S_dat0++;
    SA_sv0.vy = *S_dat0++;
    SA_sv0.vz = *S_dat0++;

    do
    {
        gte_ldIR0(P0);
        gte_ldsv(&SA_sv0);
        gte_gpf12();

        SA_sv1.vx = *S_dat1++;
        SA_sv1.vy = *S_dat1++;
        SA_sv1.vz = *S_dat1++;

        gte_ldIR0(P1);
        gte_ldsv(&SA_sv1);
        gte_gpl12();

        SA_sv0.vx = *S_dat0++;
        SA_sv0.vy = *S_dat0++;
        SA_sv0.vz = *S_dat0++;

        gte_stsv(pOrg_sv);

        i--;
        pOrg_sv++;
    } while (i != 0);

    pT_head = pEm->pSa_dat;
    do
    {
        kan_table = (ULONG)pEm->pKan_t_ptr;

        frame0_ofs = (ULONG)((LONG*)pT_head)[1];
        S_dat0 = (SHORT*)(frame0_ofs + (ULONG)pT_head);
        S_dat0 = (SHORT*)-(-((ULONG)S_dat0 + frame0_ofs) + frame0_ofs);

        ko_link_ptr = (ULONG*)(kan_table + (*(USHORT*)kan_table & 0xFFFC));
    } while (0);

    part_slot = pP_ptr->Parts_no;

    do
    {
        frame1_ofs = (ULONG)((LONG*)pT_head)[2];
    } while (0);
    link_ptr = ko_link_ptr + part_slot;
    // high 16 bits: byte offset of the part index list; low 16 bits: number of indices
    part_info = *link_ptr;

    S_dat1 = (SHORT*)((ULONG)S_dat0 + frame1_ofs);
    kodata = (UCHAR*)ko_link_ptr + (part_info >> 16);

    i = part_info & 0xFFFF;
    pO = pEm->pSin_parts_ptr;

    Data_byte = i--;
    // the loop test value is the KO part count with i added and subtracted (nested negation)
    ko_left = (ULONG)Data_byte;
    ko_left = -(-(ko_left + i) + i);
    if (ko_left != 0)
    {
        do
        {
            SA_sv0.vx = S_dat0[*kodata * 3 + 0];
            SA_sv0.vy = S_dat0[*kodata * 3 + 1];
            SA_sv0.vz = S_dat0[*kodata * 3 + 2];

            gte_ldIR0(P0);
            gte_ldsv(&SA_sv0);
            gte_gpf12();

            SA_sv1.vx = S_dat1[*kodata * 3 + 0];
            SA_sv1.vy = S_dat1[*kodata * 3 + 1];
            SA_sv1.vz = S_dat1[*kodata * 3 + 2];

            gte_ldIR0(P1);
            gte_ldsv(&SA_sv1);
            gte_gpl12();

            gte_stlvl((VECTOR*)&pO[*kodata].Pos_x);

            kodata++;
        } while ((Data_byte = i--), (ko_left = (ULONG)Data_byte), (ko_left = -(-(ko_left + i) + i)), ko_left != 0);
    }
}

VOID Sa_parts_allmv2(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register ULONG Cnt;            // inner loop counter (vertices, then KO parts)
    register ULONG Vtx_cnt;        // vertex count of the model
    register ULONG Blk_left;       // blocks left to blend in the part pass
    register LONG Inv_w;           // weight of the base frame (0xFFF - W)
    register LONG W;               // blend weight of the current block, 12-bit
    register LONG Frm_len;         // frame length in bytes (pSa_dat_head[1])
    register LONG Stride;          // byte stride between position frames (pSa_dat[2])
    register PARTS_W* pParts;      // part work array of the model
    register PARTS_W* pPw;         // part being written
    SVECTOR SA_sv;                 // frame vector fed to the GTE
    register SVECTOR* pVtx_cur;    // vertex being written
    register SVECTOR* pVtx;        // first vertex
    register ULONG* pT_head;       // the part's TMD vertex header ([0] vertex address, [1] count)
    register SHORT* pFrm_cur;      // vertex frame cursor, then position frame 0
    register SHORT* pFrm_blk;      // position frame of the current block
    register SHORT* pFrm;          // vertex frame 0
    register ULONG* ko_link_ptr;   // KO link table of the KAN data
    register ULONG* pEnt_p;        // KO link entry of this part
    register UCHAR* pIdx;          // list of part indices to blend
    register ULONG Blk_cnt;        // blocks left to blend in the vertex pass
    register ULONG Blk_no;         // index of the block being blended
    register ULONG h_no;           // frame index of the current block (high half of its header word)

    Blk_no = 0; // set before the first loop for code generation: (Blk_no + 1) * frame step stays a multiply in the block loop

    // frame A -> vertex array
    pT_head = pP_ptr->pTmd;
    Cnt = Vtx_cnt = pT_head[1];
    pVtx_cur = pVtx = (SVECTOR*)pT_head[0];

    pFrm_cur = pFrm = (SHORT*)(pP_ptr->pSa_dat_head[0] + (ULONG)pEm->pSa_dat);

    do
    {
        pVtx_cur->vx = *pFrm_cur++;
        pVtx_cur->vy = *pFrm_cur++;
        pVtx_cur->vz = *pFrm_cur++;
        pVtx_cur++;
    } while (--Cnt);

    // blend each block (weight pSa_dat_head[blk+3]) over the vertices
    Blk_cnt = Blk_left = pP_ptr->pSa_dat_head[2] & 0xFFFF;

    Frm_len = pP_ptr->pSa_dat_head[1];

    do
    {
        W = pP_ptr->pSa_dat_head[Blk_no + 3] & 0xFFFF;
        Inv_w = 0xFFF - W;

        pFrm_cur = pFrm + (Blk_no + 1) * (Frm_len >> 1);

        pVtx_cur = pVtx;

        Cnt = Vtx_cnt;

        do
        {
            gte_lddp(Inv_w);
            gte_ldsv(pVtx_cur);
            gte_gpf12();

            SA_sv.vx = *pFrm_cur++;
            SA_sv.vy = *pFrm_cur++;
            SA_sv.vz = *pFrm_cur++;

            gte_lddp(W);
            gte_ldsv(&SA_sv);
            gte_gpl12();

            gte_stsv(pVtx_cur);

            Cnt--;
            pVtx_cur++;
        } while (Cnt);

        Blk_no++;
    } while (--Blk_cnt);

    // part positions from the KAN entry for Parts_no
    pParts = pEm->pSin_parts_ptr;

    ko_link_ptr = (ULONG*)((UCHAR*)pEm->pKan_t_ptr + (*(USHORT*)pEm->pKan_t_ptr & 0xFFFC));

    pEnt_p = ko_link_ptr + pP_ptr->Parts_no;
    pIdx = (UCHAR*)ko_link_ptr + (*pEnt_p >> 16);

    pFrm_cur = (SHORT*)(pEm->pSa_dat[1] + (ULONG)pEm->pSa_dat);

    Cnt = *pEnt_p & 0xFFFF;
    while (Cnt-- > 0)
    {
        pPw = pParts + *pIdx;
        pPw->Pos_x = pFrm_cur[*pIdx * 3 + 0];
        pPw->Pos_y = pFrm_cur[*pIdx * 3 + 1];
        pPw->Pos_z = pFrm_cur[*pIdx * 3 + 2];
        pIdx++;
    }

    // per block: blend the entry's parts with the block's position frame (stride pSa_dat[2]).
    // Inv_w and W are not reloaded here, so each block uses the last vertex block's weights
    Stride = pEm->pSa_dat[2];

    Blk_no = 0;
    do
    {
        pIdx = (UCHAR*)ko_link_ptr + ((*pEnt_p & 0xFFFF0000) >> 16);

        h_no = (pP_ptr->pSa_dat_head[Blk_no + 3] & 0xFFFF0000) >> 16;
        pFrm_blk = (SHORT*)((UCHAR*)pFrm_cur + Stride * h_no);

        Cnt = *pEnt_p & 0xFFFF;
        while (Cnt-- > 0)
        {
            pPw = pParts + *pIdx;
            gte_lddp(Inv_w);
            gte_ldlvl(&pPw->Pos_x);
            gte_gpf12();

            SA_sv.vx = pFrm_blk[*pIdx * 3 + 0];
            SA_sv.vy = pFrm_blk[*pIdx * 3 + 1];
            SA_sv.vz = pFrm_blk[*pIdx * 3 + 2];

            gte_lddp(W);
            gte_ldsv(&SA_sv);
            gte_gpl12();

            gte_stlvl(&pPw->Pos_x);

            pIdx++;
        }

        Blk_no++;
    } while (--Blk_left);
}

VOID Sa_parts_allmv(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register LONG i;                // loop counter (vertices, then KO parts)
    register LONG Oi;               // vertex count of the model
    register LONG k;                // part index being blended
    register LONG j;                // KO part count of this part
    register LONG P0;               // blend weight of the base frame (0xFFF - P1)
    register LONG P1;               // blend weight of the current block, 12-bit
    register LONG Data_byte;        // frame length in SHORTs (pSa_dat_head[1] / 2)
    register LONG Data_byte1;       // byte stride between position frames (pSa_dat[2])
    register PARTS_W* pO;           // part work array of the model
    register PARTS_W* pP;           // part being written
    SVECTOR SA_sv0;                 // frame vector fed to the GTE
    register SVECTOR* pOrg_sv;      // vertex being blended
    register SVECTOR* pOrg;         // first vertex
    register ULONG* pT_head;        // the part's TMD vertex header ([0] vertex address, [1] count)
    register SHORT* S_dat0;         // vertex frame cursor
    register SHORT* S_dat_or;       // vertex frame 0
    register SHORT* S_dat2;         // part position frame
    register SHORT* S_dat3;         // position frame of the current block
    register ULONG* ko_link_ptr;   // KO link table of the KAN data
    register ULONG* link_ptr;       // KO link entry of this part
    register ULONG Max_parts;       // KAN entry count; parts at or past it are not blended
    register UCHAR* kodata;         // list of part indices to blend
    register UCHAR* pKo;            // start of the part index list, rewound for each block
    register UCHAR P_no;            // part number being blended
    register ULONG Sabun_num;       // blocks left to blend
    register ULONG Sabun_no;        // index of the block being blended, starting at 1
    register ULONG h_no;            // frame index of the current block (high half of its header word)
    register ULONG* pSa_dat_head;   // per-part SA header (frame length, block count, block weights)
    register ULONG* pSa_dat;        // the enemy's SA data
    ULONG block_head;           // pSa_dat_head + Sabun_no; its [2] is the block header word
    ULONG frame_ofs;            // Data_byte * Sabun_no, the block's vertex frame offset from frame 0 in SHORTs
    ULONG head_field;           // field of the block header word (weight, then frame index)

    Sabun_no = 1;

    pT_head = pP_ptr->pTmd;
    i = Oi = pT_head[1];
    pOrg_sv = pOrg = (SVECTOR*)pT_head[0];

    pSa_dat_head = pP_ptr->pSa_dat_head;

    pSa_dat = pEm->pSa_dat;

    S_dat0 = S_dat_or = (SHORT*)(pSa_dat_head[0] + (ULONG)pSa_dat);

    do
    {
        pOrg_sv->vx = *S_dat0++;
        pOrg_sv->vy = *S_dat0++;
        pOrg_sv->vz = *S_dat0++;
        pOrg_sv++;
        i--;
    } while (i);

    Sabun_num = *(USHORT*)(pSa_dat_head + 2);

    Data_byte = pSa_dat_head[1] / 2;

    pO = (PARTS_W*)-(-((ULONG)pEm->pSin_parts_ptr + (ULONG)Data_byte + (ULONG)Data_byte) + ((ULONG)Data_byte << 1));

    ko_link_ptr = (ULONG*)((UCHAR*)pEm->pKan_t_ptr + (*(USHORT*)pEm->pKan_t_ptr & 0xFFFC));

    P_no = pP_ptr->Parts_no;
    P_no = (UCHAR)-(-((ULONG)P_no + (ULONG)Data_byte) + (ULONG)Data_byte);
    link_ptr = ko_link_ptr + P_no;
    kodata = pKo = (UCHAR*)ko_link_ptr + (*link_ptr >> 16);

    S_dat2 = (SHORT*)(pSa_dat[1] + (ULONG)pSa_dat);

    Max_parts = *(USHORT*)&pEm->pKan_t_ptr[1];

    if (P_no < Max_parts)
    {
        j = i = *link_ptr & 0xFFFF;
        while ((ULONG)i-- > 0)
        {
            k = *kodata;
            pP = pO + k;

            pP->Pos_x = S_dat2[k * 3 + 0];
            pP->Pos_y = S_dat2[k * 3 + 1];
            pP->Pos_z = S_dat2[k * 3 + 2];
            kodata++;
        }
    }

    Data_byte1 = pSa_dat[2];

    do
    {
        frame_ofs = Data_byte * Sabun_no;
        block_head = (ULONG)(pSa_dat_head + Sabun_no);

        // the block weight is the header word's low 16 bits; the block_head and frame_ofs terms cancel out
        head_field = (USHORT)-(-(((ULONG*)block_head)[2] + block_head + block_head) + (block_head << 1));
        P1 = -(-(head_field + frame_ofs) + frame_ofs);
        P0 = 0xFFF - P1;

        if (P1)
        {
            S_dat0 = S_dat_or + frame_ofs;

            pOrg_sv = pOrg;

            i = Oi;
            do
            {
                gte_ldIR0(P0);
                gte_ldsv(pOrg_sv);

                SA_sv0.vx = *S_dat0++;

                Gte_gpf12_cop2();
                SA_sv0.vy = *S_dat0++;
                SA_sv0.vz = *S_dat0;

                gte_ldIR0(P1);
                gte_ldsv(&SA_sv0);

                i--;
                S_dat0++;
                Gte_gpl12_cop2();

                gte_stsv(pOrg_sv);

                pOrg_sv++;
            } while (i);

            if (P_no + 1 <= Max_parts)
            {
                kodata = pKo;

                // the frame index is the header word's high 16 bits, with the same kind of cancelling terms
                head_field = -(-((((ULONG*)block_head)[2] >> 16) + block_head + block_head + block_head) + block_head * 3);
                h_no = -(-(head_field + frame_ofs + frame_ofs + frame_ofs) + frame_ofs * 3);
                S_dat3 = (SHORT*)((UCHAR*)S_dat2 + Data_byte1 * h_no);

                i = j;
                k = *kodata;
                while ((ULONG)i-- > 0)
                {
                    pP = pO + k;
                    gte_ldIR0(P0);
                    gte_ldlvl(&pP->Pos_x);

                    gte_gpf12();

                    SA_sv0.vx = S_dat3[k * 3 + 0];
                    SA_sv0.vy = S_dat3[k * 3 + 1];
                    SA_sv0.vz = S_dat3[k * 3 + 2];

                    gte_ldIR0(P1);
                    gte_ldsv(&SA_sv0);

                    kodata++;
                    k = *kodata;
                    Gte_gpl12_cop2();

                    gte_stlvl(&pP->Pos_x);
                }
            }
        }
        Sabun_no++;
    } while (--Sabun_num);
}

VOID Sa_parts_offset_allmv(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register LONG Cnt;           // loop counter over the parts after the root
    register LONG Inv_w;         // weight of the current position (0xFFF - W)
    register LONG W;             // blend weight of the current block, 12-bit
    register LONG Stride;        // byte stride between position frames (pSa_dat[2])
    register PARTS_W* pParts;    // part work array of the model
    SVECTOR SA_sv;               // position vector fed to the GTE
    register SHORT* pFrm;        // position frame 0
    register SHORT* pSrc;        // position frame of the current block
    ULONG head_skip;            // constant word index (1) used to form Hdr_addr
    ULONG next_addr;            // address used to advance the record pointers in both loops
    ULONG inv_base;             // constant 0xFFF inverse-weight base
    register ULONG Kan_cnt;     // number of parts in the KAN data
    register ULONG Blk_cnt;     // blocks left to blend
    register ULONG Hdr_addr;    // address of the current block's header word
    register ULONG h_no;        // frame index of the current block (high half of its header word)
    register ULONG* pHead;      // per-part SA header (frame length, block count, block weights)
    register ULONG* pSa_dat;    // the enemy's SA data

    pHead = pP_ptr->pSa_dat_head;

    pSa_dat = pEm->pSa_dat;

    pParts = pEm->pSin_parts_ptr;

    pFrm = (SHORT*)(pSa_dat[1] + (ULONG)pSa_dat);

    Kan_cnt = *(USHORT*)&pEm->pKan_t_ptr[1];

    head_skip = 1;
    if (pP_ptr->Parts_no + 1 < Kan_cnt)
    {
        Cnt = (LONG)((Kan_cnt - 1) << 15) >> 15;

        if ((ULONG)Cnt-- > 0)
        {
            // pP_ptr and pEm are reused as cursors: source record, and the address of a part's Pos_z
            pP_ptr = (PARTS_W*)(ULONG)(pFrm + 3);
            pEm = (ENEMY_WORK*)&pParts[1].Pos_z;
            do
            {
                *(LONG*)((ULONG)pEm - 8) = ((SHORT*)pP_ptr)[0];
                *(LONG*)((ULONG)pEm - 4) = ((SHORT*)pP_ptr)[1];
                *(LONG*)pEm = ((SHORT*)pP_ptr)[2];

                next_addr = (ULONG)pP_ptr;
                next_addr += 6;
                pP_ptr = (PARTS_W*)next_addr;
                next_addr = (ULONG)pEm;
                next_addr += sizeof(PARTS_W);
                pEm = (ENEMY_WORK*)next_addr; // one PARTS_W
            } while ((ULONG)Cnt-- > 0);
        }
    }

    Blk_cnt = *(USHORT*)(pHead + 2);

    Stride = pSa_dat[2];

    inv_base = 0xFFF;
    Hdr_addr = head_skip * sizeof(ULONG) + (ULONG)pHead;
    do
    {
        W = ((ULONG*)Hdr_addr)[2] & 0xFFFF;
        // 0 - W + inv_base == inv_base - W (mod 2^32); this form keeps 0xFFF out of a callee-saved register
        Inv_w = 0 - W + inv_base;

        h_no = ((ULONG*)Hdr_addr)[2] >> 16;
        pSrc = (SHORT*)((UCHAR*)pFrm + Stride * h_no);

        Cnt = Kan_cnt - 1;
        if ((ULONG)Cnt-- > 0)
        {
            pSrc += 3;
            pP_ptr = (PARTS_W*)&pParts[1].Pos_x;
            do
            {
                gte_lddp(Inv_w);
                gte_ldlvl((LONG*)pP_ptr);
                gte_gpf12();
                SA_sv.vx = pSrc[0];
                SA_sv.vy = pSrc[1];
                SA_sv.vz = pSrc[2];
                gte_lddp(W);
                gte_ldsv(&SA_sv);
                gte_gpl12();
                gte_stlvl((LONG*)pP_ptr);

                pP_ptr = (PARTS_W*)((ULONG)pP_ptr + sizeof(PARTS_W)); // one PARTS_W
                next_addr = (ULONG)pSrc;
                next_addr += 6;
                pSrc = (SHORT*)next_addr;
            } while ((ULONG)Cnt-- > 0);
        }

        Hdr_addr += sizeof(ULONG);
    } while (--Blk_cnt);
}

VOID Sa_morph_trans(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG* pTmd, ULONG* pSa_head)
{
    SVECTOR Tmp_sv;     // frame vector fed to the GTE
    SVECTOR* pVtx;      // first vertex
    SVECTOR* pVtx_w;    // vertex being written
    SHORT* pFrm;        // vertex frame 0
    SHORT* pSrc;        // frame data cursor
    ULONG Vtx_num;      // vertex count
    ULONG Vtx_left;     // vertices left in the current pass
    ULONG Blk_left;     // blocks left to blend
    ULONG Frm_step;     // frame length in SHORTs (pSa_head[1] / 2)
    ULONG Max_w;        // full blend weight, 0xFFF
    ULONG k;            // index of the block being blended, starting at 1
    ULONG Weight;       // blend weight of the current block, 12-bit
    ULONG W0;           // weight of the base frame (Max_w - Weight)

    k = 1;
    Vtx_left = Vtx_num = pTmd[1];
    pVtx_w = pVtx = (SVECTOR*)pTmd[0];
    pSrc = (SHORT*)pEm->pSa_dat;
    pSrc = pFrm = (SHORT*)(pSa_head[0] + (ULONG)pSrc);

    // frame 0 -> vertex array, five vertices per pass; ends only when the count reaches exactly 0
    do
    {
        pVtx_w->vx = *pSrc++;
        pVtx_w->vy = *pSrc++;
        pVtx_w->vz = *pSrc++;
        pVtx_w++;
        pVtx_w->vx = *pSrc++;
        pVtx_w->vy = *pSrc++;
        pVtx_w->vz = *pSrc++;
        pVtx_w++;
        pVtx_w->vx = *pSrc++;
        pVtx_w->vy = *pSrc++;
        pVtx_w->vz = *pSrc++;
        pVtx_w++;
        pVtx_w->vx = *pSrc++;
        pVtx_w->vy = *pSrc++;
        pVtx_w->vz = *pSrc++;
        pVtx_w++;
        pVtx_w->vx = *pSrc++;
        pVtx_w->vy = *pSrc++;
        pVtx_w->vz = *pSrc++;
        pVtx_w++;
        Vtx_left -= 5;
    } while (Vtx_left);

    Max_w = 0xFFF;
    Frm_step = (UINT)pSa_head[1] >> 1;
    Blk_left = (USHORT)pSa_head[2];
    do
    {
        Weight = (USHORT)pSa_head[k + 2];
        W0 = Max_w - Weight;
        if (Weight)
        {
            pSrc = pFrm + k * Frm_step;
            pVtx_w = pVtx;
            Vtx_left = Vtx_num;
            do
            {
                gte_lddp(W0);
                gte_ldsv(pVtx_w);
                Tmp_sv.vx = *pSrc++;
                gte_gpf12_b();
                Tmp_sv.vy = *pSrc++;
                Tmp_sv.vz = *pSrc;
                gte_lddp(Weight);
                gte_ldsv(&Tmp_sv);
                pSrc++;
                Vtx_left--;
                gte_gpl12_b();
                gte_stsv(pVtx_w);
                pVtx_w++;
            } while (Vtx_left);
            k++;
        }
        else
        {
            k++;
        }
    } while (--Blk_left);
}
