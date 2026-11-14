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

// GTE commands issued as the real cop2 words with no nop padding (the INLINE_C.H _b macros leave a placeholder word)
#define Gte_gpf12_cop2() __asm__ volatile ("cop2 0x198003D")
#define Gte_gpl12_cop2() __asm__ volatile ("cop2 0x1A8003E")

/*
    one 6-byte frame vector record (SHORT vx, vy, vz; SVECTOR field names)
    at idx * 6 from the SA frame base
 */
typedef struct
{
    SHORT vx; // delta x
    SHORT vy; // delta y
    SHORT vz; // delta z
} SA_VEC;

VOID Sa_dat_set(ENEMY_WORK* pEm, ULONG* pSa)
{
    ULONG* pBits;
    ULONG Bit_no;
    ULONG** ppHead;
    UINT Parts_cnt;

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

// SA_sv0 / SA_sv1 are real locals (the original aliased two consecutive stack slots through pointer arithmetic)
VOID Sa_parts_mod(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register ULONG i;
    register LONG P0;
    register LONG P1;
    register LONG Data_byte;
    register PARTS_W* pO;
    SVECTOR SA_sv0;
    SVECTOR SA_sv1;
    SVECTOR Tmp_sv;
    register SVECTOR* pOrg_sv;
    register ULONG* pT_head;
    register SHORT* S_dat0;
    register SHORT* S_dat1;
    register ULONG* ko_link_ptr;
    register ULONG* link_ptr;
    register UCHAR* kodata;
    __complex__ unsigned long part_header, table_root, offset_word, count_guard;
    __complex__ long first_stride;

    // __imag__ holds pP_ptr->pTmd (read first, gives the vertex count and vertex array base below);
    // __real__ holds pP_ptr->pSa_dat_head (read second, gives the KO link offset, the per-frame
    // weight at +0xC, and the frame stride below). Both halves are decoded from the same PARTS_W
    // entry and feed the one blend setup that follows, so they share a register pair.
    __imag__ part_header = (ULONG)pP_ptr->pTmd;
    i = ((ULONG*)__imag__ part_header)[1];
    pOrg_sv = (SVECTOR*)((ULONG*)__imag__ part_header)[0];

    __real__ part_header = (ULONG)pP_ptr->pSa_dat_head;
    ko_link_ptr = (ULONG*)((ULONG*)__real__ part_header)[0];
    S_dat0 = (SHORT*)((ULONG)ko_link_ptr + (ULONG)pEm->pSa_dat);

    P1 = *(USHORT*)((UCHAR*)__real__ part_header + 0xC);
    P0 = 0xFFF - P1;

    // __real__ first_stride is the per-frame SA data stride (pSa_dat_head[1]); __imag__ is never
    // written here, so the pair exists only to keep this value in the same register class as the
    // other __complex__ locals above rather than to pack a second value.
    __real__ first_stride = ((LONG*)__real__ part_header)[1];
    S_dat1 = S_dat0 + ((__real__ first_stride / 2) * 2);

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
        // __real__ table_root is the KAN table base (pEm->pKan_t_ptr), used immediately below to
        // get the part-entry table (ko_link_ptr); __imag__ is filled in afterward with Parts_no,
        // the index into that same table, so the pointer and its index stay in one register pair.
        __real__ table_root = (ULONG)pEm->pKan_t_ptr;

        // __real__ offset_word is the first frame's SA data offset (pT_head[1]), used here to build
        // S_dat0; __imag__ is filled in afterward with the second frame's offset (pT_head[2]) for
        // S_dat1 below -- both are read from the same pT_head record for the two-frame GTE blend.
        __real__ offset_word = (ULONG)((LONG*)pT_head)[1];
        S_dat0 = (SHORT*)(__real__ offset_word + (ULONG)pT_head);
        S_dat0 = (SHORT*)-(-((ULONG)S_dat0 + __real__ offset_word) + __real__ offset_word);

        ko_link_ptr = (ULONG*)(__real__ table_root + (*(USHORT*)__real__ table_root & 0xFFFC));
    } while (0);

    __imag__ table_root = pP_ptr->Parts_no;

    do
    {
        __imag__ offset_word = (ULONG)((LONG*)pT_head)[2];
    } while (0);
    link_ptr = ko_link_ptr + __imag__ table_root;
    // part_header's __imag__ half is reused here for the KAN part-entry word itself (high 16 bits
    // are the kodata byte offset used below, low 16 bits are the kodata count read next); the
    // earlier __imag__/pTmd use above is already consumed by this point, freeing the half.
    __imag__ part_header = *link_ptr;

    S_dat1 = (SHORT*)((ULONG)S_dat0 + __imag__ offset_word);
    kodata = (UCHAR*)ko_link_ptr + (__imag__ part_header >> 16);

    i = __imag__ part_header & 0xFFFF;
    pO = pEm->pSin_parts_ptr;

    Data_byte = i--;
    // __real__ count_guard carries the kodata loop count through a decrement-and-cancel idiom
    // (count_guard = (count_guard + i) - i, written as nested negation); __imag__ is never used --
    // the complex type just keeps this guard value in the same register class as part_header/
    // table_root/offset_word above rather than packing a second value.
    __real__ count_guard = (ULONG)Data_byte;
    __real__ count_guard = -(-(__real__ count_guard + i) + i);
    if (__real__ count_guard != 0)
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
        } while ((Data_byte = i--), (__real__ count_guard = (ULONG)Data_byte), (__real__ count_guard = -(-(__real__ count_guard + i) + i)), __real__ count_guard != 0);
    }
}

VOID Sa_parts_allmv2(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register ULONG Cnt, Vtx_cnt, Blk_left;
    register LONG Inv_w, W, Frm_len, Stride;
    register PARTS_W *pParts, *pPw;
    SVECTOR SA_sv;
    register SVECTOR *pVtx_cur, *pVtx;
    register ULONG* pT_head;
    register SHORT *pFrm_cur, *pFrm_blk, *pFrm;
    register ULONG *ko_link_ptr, *pEnt_p;
    register UCHAR* pIdx;
    register ULONG Blk_cnt, Blk_no, h_no;

    Blk_no = 0; // the block counter starts at zero before the first loop, so (Blk_no + 1) * Frm_step is a multiply inside the block loop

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

    // per block: blend the entry's parts with the block's frame (stride pSa_dat[2])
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

// gte_gpf12_b / gte_gpl12_b spots use the project's cop2-only macros (Gte_gpf12_cop2 / Gte_gpl12_cop2) as the rest of this file does
VOID Sa_parts_allmv(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register LONG i, Oi, k, j;
    register LONG P0, P1, Data_byte, Data_byte1;
    register PARTS_W *pO, *pP;
    SVECTOR SA_sv0;
    register SVECTOR *pOrg_sv, *pOrg;
    register ULONG* pT_head;
    register SHORT *S_dat0, *S_dat_or, *S_dat2, *S_dat3;
    register ULONG *ko_link_ptr, *link_ptr;
    register ULONG Max_parts;
    register UCHAR *kodata, *pKo;
    register UCHAR P_no;
    register ULONG Sabun_num, Sabun_no, h_no;
    register ULONG *pSa_dat_head, *pSa_dat;
    // record_address: __real__ first holds the KAN table base (pEm->pKan_t_ptr, used once below for
    // Max_parts), then inside the per-block loop is reused to hold a pointer to this block's header
    // word (pSa_dat_head + Sabun_no); __imag__ holds the matching byte offset into the SA frame data
    // for this block (Data_byte * Sabun_no). The header pointer and the frame offset are derived
    // from the same Sabun_no each pass, so they stay packed in one register pair.
    // record_word: __real__ holds the 16-bit field just read out of *record_address's header word --
    // first the block weight (used to build P1 via a cancel-and-recover idiom with __imag__
    // record_address), later in the same iteration the h_no block index (same idiom, shifted >>16).
    // __imag__ is never written; the complex type keeps it paired with record_address's register class.
    __complex__ unsigned long record_address, record_word;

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

    __real__ record_address = (ULONG)pEm->pKan_t_ptr;
    ko_link_ptr = (ULONG*)((UCHAR*)pEm->pKan_t_ptr + (*(USHORT*)pEm->pKan_t_ptr & 0xFFFC));

    P_no = pP_ptr->Parts_no;
    P_no = (UCHAR)-(-((ULONG)P_no + (ULONG)Data_byte) + (ULONG)Data_byte);
    link_ptr = ko_link_ptr + P_no;
    kodata = pKo = (UCHAR*)ko_link_ptr + (*link_ptr >> 16);

    S_dat2 = (SHORT*)(pSa_dat[1] + (ULONG)pSa_dat);

    Max_parts = *(USHORT*)(__real__ record_address + sizeof(ULONG));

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
        // per-block reuse: __imag__ record_address becomes the frame byte offset for this Sabun_no,
        // __real__ record_address becomes the pointer to this block's header word.
        __imag__ record_address = Data_byte * Sabun_no;
        __real__ record_address = (ULONG)(pSa_dat_head + Sabun_no);

        // __real__ record_word = the header word's weight (low 16 bits); the add/shift-then-cancel
        // below is a no-op arithmetically, it just routes the value through __real__ record_address
        // to match the retail register schedule.
        __real__ record_word = (USHORT)-(-(((ULONG*)__real__ record_address)[2] + __real__ record_address + __real__ record_address) + (__real__ record_address << 1));
        P1 = -(-(__real__ record_word + __imag__ record_address) + __imag__ record_address);
        P0 = 0xFFF - P1;

        if (P1)
        {
            S_dat0 = S_dat_or + __imag__ record_address;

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

                // __real__ record_word reused here for the header word's h_no field (high 16 bits)
                // instead of the weight; same cancel-through-record_address idiom as above.
                __real__ record_word = -(-((((ULONG*)__real__ record_address)[2] >> 16) + __real__ record_address + __real__ record_address + __real__ record_address) + __real__ record_address * 3);
                h_no = -(-(__real__ record_word + __imag__ record_address + __imag__ record_address + __imag__ record_address) + __imag__ record_address * 3);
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
    register LONG Cnt, Inv_w, W, Stride;
    register PARTS_W* pParts;
    SVECTOR SA_sv;
    register SHORT *pFrm, *pSrc;
    // header_index: only __real__ is used, holding the constant word-index (1) that skips the first
    // header entry in Hdr_addr below; __imag__ is never written.
    // next_data: only __real__ is used, as a scratch pointer that is reused across two unrelated
    // advance-by-one-record loops below (the pP_ptr/pEm pair, then pSrc); routing each pointer
    // bump through __real__ forces it back out to memory and reloaded rather than staying a plain
    // incremented register, matching the retail instruction sequence.
    // Inv_base: only __real__ is used, holding the constant 0xFFF inverse-weight base referenced in
    // the Inv_w computation below (see the comment there); none of the three ever uses __imag__, so
    // these are single scalars pinned into __complex__ locals for codegen scheduling, not value pairs.
    __complex__ unsigned long header_index, next_data, Inv_base;
    register ULONG Kan_cnt, Blk_cnt, Hdr_addr, h_no;
    register ULONG *pHead, *pSa_dat;

    pHead = pP_ptr->pSa_dat_head;

    pSa_dat = pEm->pSa_dat;

    pParts = pEm->pSin_parts_ptr;

    pFrm = (SHORT*)(pSa_dat[1] + (ULONG)pSa_dat);

    Kan_cnt = *(USHORT*)&pEm->pKan_t_ptr[1];

    __real__ header_index = 1;
    if (pP_ptr->Parts_no + 1 < Kan_cnt)
    {
        Cnt = (LONG)((Kan_cnt - 1) << 15) >> 15;

        if ((ULONG)Cnt-- > 0)
        {
            pP_ptr = (PARTS_W*)(ULONG)(pFrm + 3);
            pEm = (ENEMY_WORK*)&pParts[1].Pos_z;
            do
            {
                *(LONG*)((ULONG)pEm - 8) = ((SHORT*)pP_ptr)[0];
                *(LONG*)((ULONG)pEm - 4) = ((SHORT*)pP_ptr)[1];
                *(LONG*)pEm = ((SHORT*)pP_ptr)[2];

                __real__ next_data = (ULONG)pP_ptr;
                __real__ next_data += 6;
                pP_ptr = (PARTS_W*)__real__ next_data;
                __real__ next_data = (ULONG)pEm;
                __real__ next_data += sizeof(PARTS_W);
                pEm = (ENEMY_WORK*)__real__ next_data; // one PARTS_W
            } while ((ULONG)Cnt-- > 0);
        }
    }

    Blk_cnt = *(USHORT*)(pHead + 2);

    Stride = pSa_dat[2];

    __real__ Inv_base = 0xFFF;
    Hdr_addr = __real__ header_index * sizeof(ULONG) + (ULONG)pHead;
    do
    {
        W = ((ULONG*)Hdr_addr)[2] & 0xFFFF;
        // 0 - W + Inv_base == Inv_base - W (mod 2^32); this form keeps 0xFFF out of a callee-saved register
        Inv_w = 0 - W + __real__ Inv_base;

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
                __real__ next_data = (ULONG)pSrc;
                __real__ next_data += 6;
                pSrc = (SHORT*)__real__ next_data;
            } while ((ULONG)Cnt-- > 0);
        }

        Hdr_addr += sizeof(ULONG);
    } while (--Blk_cnt);
}

// pP_ptr is the second argument the caller in EM36.C passes; this function does not read it
VOID Sa_morph_trans(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG* pTmd, ULONG* pSa_head)
{
    SVECTOR Tmp_sv;
    SVECTOR* pVtx;
    SVECTOR* pVtx_w;
    SHORT* pFrm;
    SHORT* pSrc;
    ULONG Vtx_num;
    ULONG Vtx_left;
    ULONG Blk_left;
    ULONG Frm_step;
    ULONG Max_w;
    ULONG k;
    ULONG Weight;
    ULONG W0;

    k = 1;
    Vtx_left = Vtx_num = pTmd[1];
    pVtx_w = pVtx = (SVECTOR*)pTmd[0];
    pSrc = (SHORT*)pEm->pSa_dat;
    pSrc = pFrm = (SHORT*)(pSa_head[0] + (ULONG)pSrc);

    // frame 1 -> vertex array, five vertices per pass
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
            // the frame offset k * Frm_step is kept in a register that is advanced by Frm_step per block (mult before the loop, addu at the loop tail)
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
