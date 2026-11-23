/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\JOINT.C
 */

#include "DEF\TYPES.H"
#include "DEF\GTE_OPS.H"
#include <ASM.H>
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <GTEMAC.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include <MALLOC.H>
#include <STDIO.H>
#include <TYPES.H>
#include "JOINT.H"
#include "DOOR.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "DEF\RND.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "SCA.H"
#include "ST_SUB00.H"
#include "SUB.H"

VOID Joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG Be_flg, VECTOR* pPos)
{
    VECTOR v; // uniform scale vector built from pEm->Size
    MATRIX M; // rotation of the enemy composed with its super matrix
    UCHAR i;    // parts remaining, counts down from Parts_num

    if ((Be_flg & 0x2000000) != 0)
    {
        RotMatrix((SVECTOR*)&pEm->Cdir_x, &M);
        if ((Be_flg & 0x1000000) != 0)
        {
            M.t[0] = pEm->Pos_x;
            M.t[1] = pEm->Pos_y;
            M.t[2] = pEm->Pos_z;
            CompM((MATRIX*)pEm->pSuper, &M, (MATRIX*)pEm->M);
        }
        else
        {
            gte_SetRotMatrix((MATRIX*)pEm->pSuper);
            gte_ldclmv(&M);
            gte_rtir();
            gte_stclmv((MATRIX*)pEm->M);
            // columns 2 and 3
            gte_ldclmv((MATRIX*)&M.m[0][1]);
            gte_rtir();
            gte_stclmv((MATRIX*)&pEm->M[0][1]);
            gte_ldclmv((MATRIX*)&M.m[0][2]);
            gte_rtir();
            gte_stclmv((MATRIX*)&pEm->M[0][2]);
        }
    }
    else
    {
        RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    }

    if ((Be_flg & 0x800) != 0)
    {
        v.vx = (LONG)pEm->Size;
        v.vy = (LONG)pEm->Size;
        v.vz = (LONG)pEm->Size;
        ScaleMatrix((MATRIX*)pEm->M, &v);
    }

    Set_light((VECTOR*)pP_ptr->Workm.t);
    SetColorMatrix((MATRIX*)&COLORMATRIX);

    i = pEm->Parts_num;
    if (Hit_ck_point4(pPos, G.Cccut) != 0 && (Be_flg & 0x80000) == 0)
    {
        do
        {
            if ((pP_ptr->Be_flg & 1) != 0)
            {
                ko_joint_trans2(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
            }
            pP_ptr++;
        } while (--i != 0);
        return;
    }

    do
    {
        ULONG be = pP_ptr->Be_flg; // Be_flg of the current part
        if ((be & 0x9000) != 0)
        {
            if ((be & 1) != 0)
            {
                ko_joint_trans2(pEm, pP_ptr, be, &pP_ptr->Workm);
            }
        }
        else if ((be & 1) != 0)
        {
            ko_joint_trans3(pEm, pP_ptr, be, &pP_ptr->Workm);
        }
        pP_ptr++;
    } while (--i != 0);
}

// A MATRIX rotation part (3x3 shorts plus pad) viewed as five words.
typedef struct { ULONG w[5]; } MAT_ROT_W;

/*
    keeps the variable reuse needed for the GTE ldclmv/stclmv sequences,
    gte_MulMatrix0() for the lighting block, pointer-arithmetic packet
    indexing, and five separate word stores (not one struct copy) for the
    be_flg&0x800 parent-scale MAT_ROT_W fill
 */
VOID ko_joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG be_flg, MATRIX* wm)
{
    MATRIX lm; // scratch matrix: parent-scaled local, then lighting, then the screen-space matrix
    MATRIX* pSuper; // parent matrix of this part
    MATRIX* pM; // rotation matrix of this part
    VECTOR sv; // scale vector from the part Size_x/y/z
    VECTOR* v1; // reused pointer for the GTE vector loads/stores of translations
    ULONG Att; // part Attribute; bit 1 is passed to the sort as the translucency flag
    ULONG Poly_rgb; // base polygon colour word of the part
    UCHAR* c0; // byte pointer to a matrix column for the GTE column load
    UCHAR* c1; // byte pointer to column 2 of the destination
    UCHAR* c2; // byte pointer to column 3 of the destination
    POLY_GT3* pPacket; // GT3 packet buffer of the current draw buffer
    POLY_GT4* pPacket2; // GT4 packet buffer of the current draw buffer
    TMD_MEM* tmd; // GT3 TMD of the part
    TMD_MEM* tmd2; // GT4 TMD of the part

    pSuper = (MATRIX*)pP_ptr->pSuper;
    pM     = (MATRIX*)pP_ptr->M;

    if ((*pP_ptr->pOya_parts & 0x21) == 0x20)
    {
        pP_ptr->Be_flg = 0x20;
        return;
    }

    if ((be_flg & 0x40) == 0)
    {
        gte_SetRotMatrix(pSuper);
        gte_SetTransMatrix(pSuper);
        gte_ldclmv(pM);
        gte_rtir();
        c0 = (UCHAR*)pM + 2;
        c1 = (UCHAR*)wm + 2;
        gte_stclmv(wm);
        gte_ldclmv(c0);
        gte_rtir();
        c0 = (UCHAR*)pM + 4;
        c2 = (UCHAR*)wm + 4;
        gte_stclmv(c1);
        gte_ldclmv(c0);
        gte_rtir();
        v1 = (VECTOR*)&pP_ptr->Pos_x;
        gte_stclmv(c2);
        gte_ldlv0(v1);
        gte_rt();
        v1 = (VECTOR*)wm->t;
        gte_stlvnl(v1);
    }

    if ((be_flg & 0x800) != 0)
    {
        // parent scale: Size_x, Size_y, Size_z of the parent part; pOya_parts is reloaded for each product
        /*
            the part rotation (3x3 shorts plus pad) is copied as five separate word-pair assignments,
            interleaved with the Pos*Size products below rather than as one block copy
        */
        *(LONG*)&lm.m[0][0] = *(LONG*)&pP_ptr->M[0][0];
        *(LONG*)&lm.m[0][2] = *(LONG*)&pP_ptr->M[0][2];
        *(LONG*)&lm.m[1][1] = *(LONG*)&pP_ptr->M[1][1];
        *(LONG*)&lm.m[2][0] = *(LONG*)&pP_ptr->M[2][0];
        *(LONG*)&lm.m[2][2] = *(LONG*)&pP_ptr->M[2][2];
        lm.t[0] = (pP_ptr->Pos_x * ((PARTS_W*)pP_ptr->pOya_parts)->Size_x) >> 12;
        lm.t[1] = (pP_ptr->Pos_y * ((PARTS_W*)pP_ptr->pOya_parts)->Size_y) >> 12;
        lm.t[2] = (pP_ptr->Pos_z * ((PARTS_W*)pP_ptr->pOya_parts)->Size_z) >> 12;
        CompM(pSuper, &lm, wm);
    }

    if ((be_flg & 0x20) != 0)
    {
        Parts_down(pP_ptr, wm);
    }

    // lighting
    gte_MulMatrix0(&LIGHTMATRIX, wm, &lm);
    gte_SetLightMatrix(&lm);

    if ((be_flg & 0x1000) != 0)
    {
        Set_light((VECTOR*)wm->t);
        MulMatrix0(&LIGHTMATRIX, wm, &lm);
        SetLightMatrix(&lm);
        Set_light((VECTOR*)pEm->pSin_parts_ptr->Workm.t);
    }

    gte_SetRotMatrix(&GsWSMATRIX);
    gte_SetTransMatrix(&GsWSMATRIX);
    gte_ldclmv(wm);
    gte_rtir();
    c0 = (UCHAR*)wm + 2;
    c1 = (UCHAR*)&lm + 2;
    tmd = (TMD_MEM*)pP_ptr->pTmd;
    gte_stclmv(&lm);
    gte_ldclmv(c0);
    gte_rtir();
    c0 = (UCHAR*)wm + 4;
    c2 = (UCHAR*)&lm + 4;
    tmd2 = (TMD_MEM*)pP_ptr->pTmd2;
    gte_stclmv(c1);
    gte_ldclmv(c0);
    gte_rtir();
    v1 = (VECTOR*)wm->t;
    Poly_rgb = pP_ptr->Poly_rgb;
    Att = pP_ptr->Attribute;
    gte_stclmv(c2);
    gte_ldlv0(v1);
    gte_rt();
    v1 = (VECTOR*)lm.t;
    pPacket  = (POLY_GT3*)pP_ptr->pPacket  + G.Cbuf_id;
    pPacket2 = (POLY_GT4*)pP_ptr->pPacket2 + G.Cbuf_id;
    gte_stlvnl(v1);

    if ((be_flg & 0x400) != 0)
    {
        sv.vx = pP_ptr->Size_x;
        sv.vy = pP_ptr->Size_y;
        sv.vz = pP_ptr->Size_z;
        ScaleMatrix(&lm, &sv);
    }

    if ((be_flg & 0x2000) != 0)
    {
        sv.vx = pP_ptr->Size_x;
        sv.vy = pP_ptr->Size_y;
        sv.vz = pP_ptr->Size_z;
        // identity, stored as five words (m00|m01, m02|m10, m11|m12, m20|m21, m22|pad)
        ((MAT_ROT_W*)lm.m)->w[0] = 0x1000;
        ((MAT_ROT_W*)lm.m)->w[1] = 0;
        ((MAT_ROT_W*)lm.m)->w[2] = 0x1000;
        ((MAT_ROT_W*)lm.m)->w[3] = 0;
        ((MAT_ROT_W*)lm.m)->w[4] = 0x1000;
        ScaleMatrix(&lm, &sv);
        MulMatrix0(&lm, wm, &lm);
        // the translation is copied as a 16-byte VECTOR (the fourth word lands on the dead sv)
        *(VECTOR*)lm.t = *(VECTOR*)wm->t;
        CompM(&GsWSMATRIX, &lm, &lm);
    }

    if ((be_flg & 0x8000) != 0)
    {
        if (Hit_ck_point4((VECTOR*)pP_ptr->Workm.t, G.Cccut) == 0)
        {
            be_flg |= 0x4000;
        }
    }

    gte_SetRotMatrix(&lm);
    gte_SetTransMatrix(&lm);

    if ((be_flg & 0x4000) == 0)
    {
        if ((be_flg & 0x18) == 0)
        {
            SortGT3_neo(tmd,  pPacket,  Poly_rgb, (Att & 2) >> 1);
            SortGT4_neo(tmd2, pPacket2, Poly_rgb, (Att & 2) >> 1);
            if ((be_flg & 0x80) != 0)
            {
                Model_color_plus((MODEL_WORK*)&pP_ptr->Attribute, *(ULONG*)pP_ptr->Free, *(ULONG*)&pP_ptr->Free[2]);
            }
            return;
        }
        if ((be_flg & 8) != 0)
        {
            Bomb_Parts_SortGT3(tmd,  pPacket,  pP_ptr);
            Bomb_Parts_SortGT4(tmd2, pPacket2, pP_ptr);
        }
        if ((be_flg & 0x10) != 0)
        {
            Ryu_Parts_SortGT3(tmd,  pPacket,  pP_ptr, (Att & 2) >> 1);
            Ryu_Parts_SortGT4(tmd2, pPacket2, pP_ptr, (Att & 2) >> 1);
        }
    }

    if ((be_flg & 8) != 0)
    {
        Parts_bomb(pP_ptr);
    }
    else if ((be_flg & 0x10) != 0)
    {
        Parts_ryu(pP_ptr);
    }
}

VOID SortGT3_neo(TMD_MEM* pT_head, POLY_GT3* bp, ULONG Cv, ULONG D0)
{
    SVECTOR* ver_p; // vertex table of the TMD
    SHORT* prim_p; // primitive index stream (6 shorts per polygon)
    ULONG* nor_p; // normal table of the TMD
    ULONG n_poly; // polygons left to sort
    ULONG sp; // scratch: nclip result, then the average Z
    ULONG* ot; // ordering table of the current draw buffer
    SVECTOR* s0; // normal pointer staged for the lighting load
    SVECTOR* s1; // vertex pointer staged for the next transform
    SVECTOR* s2; // vertex pointer staged for the next transform
    SVECTOR* s3; // vertex pointer staged for the next transform

    ver_p = (SVECTOR*)pT_head->ver_top;
    prim_p = (SHORT*)pT_head->prim_top;
    ot = G.Ot1[G.Cbuf_id];
    // The top byte of the colour word is written into the stack slot of Cv; gte_ldrgb reads the word from there.
    ((UCHAR*)&Cv)[3] = 0x34 | (D0 << 1);
    n_poly = pT_head->n_poly;

    gte_ldrgb((CVECTOR*)&Cv);

    s3 = ver_p + prim_p[1];
    s1 = ver_p + prim_p[3];
    s2 = ver_p + prim_p[5];

Loop0:
    if (n_poly == 0)
    {
        return;
    }
Loop1:
    gte_ldv3(s3, s1, s2);
    prim_p += 6;
    n_poly--;
    gte_rtpt_b();
    nor_p = pT_head->nor_top;
    s0 = (SVECTOR*)nor_p + prim_p[-6];
    s1 = (SVECTOR*)nor_p + prim_p[-4];
    s2 = (SVECTOR*)nor_p + prim_p[-2];
    gte_nclip_b();
    s3 = ver_p + prim_p[1];
    gte_stopz((LONG*)&sp);
    if ((INT)sp < 1)
    {
        bp += 2;
        s1 = ver_p + prim_p[3];
        s2 = ver_p + prim_p[5];
        goto Loop0;
    }
    gte_avsz3_b();
    gte_stsxy3_gt3(&bp->tag);
    gte_stotz((LONG*)&sp);
    gte_ldv3(s0, s1, s2);
    gte_ncct();
    s1 = ver_p + prim_p[3];
    s2 = ver_p + prim_p[5];
    if ((INT)sp < 8)
    {
        bp += 2;
        goto Loop0;
    }
    if ((INT)sp >= 0x2000)
    {
        sp = 0x1FFF;
    }
    {
        ULONG* pOT = ot + ((sp >> 3) & 0x3FF);
        sp = *pOT;
        *pOT = (ULONG)bp & 0xFFFFFF;
        bp->tag = (sp & 0xFFFFFF) | 0x9000000;
        bp += 2;
        gte_strgb3_gt3(bp - 2);
    }
    if (n_poly != 0)
    {
        goto Loop1;
    }
}

VOID SortGT4_neo(TMD_MEM* pT_head, POLY_GT4* bp, ULONG Cv, ULONG D0)
{
    ULONG n_poly; // polygons left to sort
    SVECTOR* ver_p; // vertex table of the TMD
    SHORT* prim_p; // primitive index stream (8 shorts per polygon)
    ULONG* ot; // ordering table of the current draw buffer
    ULONG* pOT; // ordering table slot the polygon is linked into
    LONG sp; // scratch: nclip result, then the average Z
    SVECTOR* s0; // vertex/normal pointer staged for the next GTE load
    SVECTOR* s1; // vertex/normal pointer staged for the next GTE load
    SVECTOR* s2; // vertex/normal pointer staged for the next GTE load
    SVECTOR* s3; // vertex pointer staged for the next transform

    ver_p = (SVECTOR*)pT_head->ver_top;
    prim_p = (SHORT*)pT_head->prim_top;

    ot = G.Ot1[G.Cbuf_id];
    // The top byte of the colour word is written into the stack slot of Cv; gte_ldrgb reads the word from there.
    ((UCHAR*)&Cv)[3] = (UCHAR)((D0 << 1) | 0x3C);
    n_poly = pT_head->n_poly;

    s3 = ver_p + prim_p[1];
    s1 = ver_p + prim_p[3];
    s2 = ver_p + prim_p[5];

    gte_ldrgb(&Cv);

Loop0:
    if (n_poly == 0)
    {
        return;
    }

Loop1:
    gte_ldv3(s3, s1, s2);

    prim_p += 8;
    n_poly--;

    gte_rtpt_b();

    s3 = ver_p + prim_p[1];

    gte_nclip_b();

    s0 = ver_p + prim_p[-1];

    gte_stopz(&sp);

    if (sp < 0)
    {
        bp += 2;

        s1 = ver_p + prim_p[3];
        s2 = ver_p + prim_p[5];

        goto Loop0;
    }

    gte_stsxy3_gt4(bp);

    gte_ldv0(s0);
    gte_rtps();

    s0 = (SVECTOR*)pT_head->nor_top + prim_p[-2];

    gte_ldv0(s0);
    gte_nccs();

    s0 = (SVECTOR*)pT_head->nor_top + prim_p[-8];
    s1 = (SVECTOR*)pT_head->nor_top + prim_p[-6];
    s2 = (SVECTOR*)pT_head->nor_top + prim_p[-4];

    gte_avsz4_b();

    gte_stsxy(&bp->x3);
    gte_strgb(&bp->r3);
    gte_stotz(&sp);

    gte_ldv3(s0, s1, s2);
    gte_ncct();

    s1 = ver_p + prim_p[3];
    s2 = ver_p + prim_p[5];

    if (sp < 8)
    {
        bp += 2;
        goto Loop0;
    }

    if (sp >= 0x2000)
    {
        sp = 0x1FFF;
    }

    pOT = ot + (((ULONG)sp >> 3) & 0x3FF);
    sp = *pOT;
    *pOT = (ULONG)bp & 0xFFFFFF;
    bp->tag = (sp & 0xFFFFFF) | 0xC000000;
    bp += 2;

    gte_strgb3_gt4(bp - 2);

    if (n_poly)
    {
        goto Loop1;
    }
}

VOID ko_joint_trans3(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG be_flg, MATRIX* wm)
{
    MATRIX lm; // screen-space matrix of the part
    MATRIX* pSuper; // parent matrix of this part
    MATRIX* pM; // rotation matrix of this part
    VECTOR v; // unused; reserves a stack slot
    VECTOR* v1; // reused pointer for the GTE vector loads/stores of translations
    MATRIX* pSrc; // matrix column pointer staged for the next GTE column load
    MATRIX* pDst1; // matrix column pointer staged for the next GTE column store
    MATRIX* pDst2; // matrix column pointer staged for the next GTE column store
    PARTS_W* pO; // parent part (pOya_parts)

    pSuper = (MATRIX*)pP_ptr->pSuper;
    pM = (MATRIX*)pP_ptr->M;
    pO = (PARTS_W*)pP_ptr->pOya_parts;

    if ((pO->Be_flg & 0x21) == 0x20)
    {
        pP_ptr->Be_flg = 0x20;
        return;
    }

    if (!(be_flg & 0x40))
    {
        gte_SetRotMatrix(pSuper);
        gte_SetTransMatrix(pSuper);
        gte_ldclmv(pM);
        gte_rtir();
        pSrc = (MATRIX*)&pM->m[0][1];
        pDst1 = (MATRIX*)&wm->m[0][1];
        gte_stclmv(wm);
        gte_ldclmv(pSrc);
        gte_rtir();
        pSrc = (MATRIX*)&pM->m[0][2];
        pDst2 = (MATRIX*)&wm->m[0][2];
        gte_stclmv(pDst1);
        gte_ldclmv(pSrc);
        gte_rtir();
        v1 = (VECTOR*)&pP_ptr->Pos_x;
        gte_stclmv(pDst2);
        gte_ldlv0(v1);
        gte_rt();
        v1 = (VECTOR*)wm->t;
        gte_stlvnl(v1);
    }

    if (be_flg & 0x20)
    {
        Parts_down(pP_ptr, wm);
    }

    gte_SetRotMatrix(&GsWSMATRIX);
    gte_SetTransMatrix(&GsWSMATRIX);
    gte_ldclmv(wm);
    gte_rtir();
    pSrc = (MATRIX*)&wm->m[0][1];
    pDst1 = (MATRIX*)&lm.m[0][1];
    gte_stclmv(&lm);
    gte_ldclmv(pSrc);
    gte_rtir();
    pSrc = (MATRIX*)&wm->m[0][2];
    pDst2 = (MATRIX*)&lm.m[0][2];
    gte_stclmv(pDst1);
    gte_ldclmv(pSrc);
    gte_rtir();
    v1 = (VECTOR*)wm->t;
    gte_stclmv(pDst2);
    gte_ldlv0(v1);
    gte_rt();
    v1 = (VECTOR*)lm.t;
    gte_stlvnl(v1);

    if (be_flg & 8)
    {
        Parts_bomb(pP_ptr);
    }
    else if (be_flg & 0x10)
    {
        Parts_ryu(pP_ptr);
    }
}

ULONG PartsWork_set(ENEMY_WORK* pEm, ULONG work_top)
{
    pEm->Parts_num = (UCHAR)(pEm->pTmd[-1] >> 1);
    pEm->pSin_parts_ptr = (PARTS_W*)work_top;
    return work_top + (UINT)pEm->Parts_num * 0xAC;
}

ULONG PartsWork_link(ENEMY_WORK* pEm, ULONG Packet_top, ULONG* pKan_t_ptr, ULONG Flg)
{
    // the frame reserves 120 more bytes of locals here; never read
    volatile INT Rsv[30];
    UINT link_cnt; // link-table entries remaining in the kan data
    UINT part_no; // index of the part being initialised
    PARTS_W* pTop; // first part; child indices are relative to it
    PARTS_W* pCur; // part being initialised
    UCHAR* pLinkBase; // start of the link table inside the kan data
    UCHAR* pChild; // child index list of the current link entry
    ULONG* pTmd_cur; // GT3 TMD of the current part (its GT4 TMD follows)
    ULONG* pG_packet; // packet cursor after the GT3 presets
    ULONG parts_num; // parts left to initialise
    ULONG cnt; // children left in the current link entry
    UINT* pLink; // current link-table entry (child list offset in the high half, count in the low half)
    SHORT* pPos; // kan position triples (x, y, z)

    part_no   = 0;
    pPos      = &((SHORT*)pKan_t_ptr)[4];
    parts_num = pEm->Parts_num;
    pCur      = pEm->pSin_parts_ptr;
    pTmd_cur  = pEm->pTmd;
    link_cnt  = ((KAN_HEAD*)pKan_t_ptr)->Parts_cnt;
    pLinkBase = (UCHAR*)pKan_t_ptr + (((USHORT*)pKan_t_ptr)[0] & 0xFFFC);
    pLink     = (UINT*)pLinkBase;

    // part 0 hangs off pEm (M, Be_flg); the ENEMY_WORK super-matrix/vector are reset
    pCur->pSuper     = (ULONG*)pEm->M;
    pCur->pOya_parts = &pEm->Be_flg;
    *(UINT*)&pEm->Super_vector.vx = 0;
    pEm->Super_vector.vz = 0;
    pEm->Super_matrix = GsIDMATRIX;
    pEm->pSuper = (ULONG*)&pEm->Super_matrix;

    pTop = pCur;
    while (parts_num-- != 0)
    {
        pCur->Poly_rgb = 0x808080;
        // identity working matrix (Workm) and identity rotation (M); the 16-bit entries are written as paired word stores
        *(UINT*)&pCur->Workm.m[0][0] = 0x1000;
        *(UINT*)&pCur->Workm.m[0][2] = 0;
        *(UINT*)&pCur->Workm.m[1][1] = 0x1000;
        *(UINT*)&pCur->Workm.m[2][0] = 0;
        *(UINT*)&pCur->Workm.m[2][2] = 0x1000;
        pCur->Workm.t[0] = 0;
        pCur->Workm.t[1] = 0;
        pCur->Workm.t[2] = 0;
        *(UINT*)&pCur->M[0][0] = 0x1000;
        *(UINT*)&pCur->M[0][2] = 0;
        *(UINT*)&pCur->M[1][1] = 0x1000;
        *(UINT*)&pCur->M[2][0] = 0;
        *(UINT*)&pCur->M[2][2] = 0x1000;
        pCur->Attribute = 0;
        *(UINT*)&pCur->Cdir_x = 0;
        pCur->Cdir_z = 0;
        pCur->Free[0] = 0;
        pCur->Free[1] = 0;
        pCur->Free[2] = 0;
        pCur->Free[3] = 0;
        pCur->Free[4] = 0;
        pCur->Free[5] = 0;
        pCur->Be_flg = 1;
        // low half of Workm.t[0] is cleared a second time here
        *(SHORT*)&pCur->Workm.t[0] = 0;
        pCur->Parts_no = part_no;
        pCur->pTmd  = pTmd_cur;
        pCur->pTmd2 = (ULONG*)((TMD_MEM*)pTmd_cur + 1);

        pG_packet = (ULONG*)PresetObjectGT3_neo((MODEL_WORK*)&pCur->Attribute, (ULONG*)Packet_top, Flg);
        Packet_top = (ULONG)PresetObjectGT4_neo((MODEL_WORK*)&pCur->Attribute, pG_packet, Flg);

        // position triple (x,y,z) from kan data
        pCur->Pos_x = (LONG)pPos[0];
        pCur->Old_x = (SHORT)pCur->Pos_x;
        pCur->Pos_y = (LONG)pPos[1];
        pCur->Old_y = (SHORT)pCur->Pos_y;
        pCur->Pos_z = (LONG)pPos[2];
        pCur->Old_z = (SHORT)pCur->Pos_z;
        pPos += 3;

        if (link_cnt != 0)
        {
            /*
                parent link: list of child indices for this part.
                The child offset is relative to the start of the link table.
            */
            pChild = pLinkBase + (*pLink >> 16);
            cnt = *pLink & 0xFFFF;
            while (cnt-- != 0)
            {
                pTop[*pChild].pSuper     = (ULONG*)&pCur->Workm;
                pTop[*pChild].pOya_parts = &pCur->Be_flg;
                pChild++;
            }
            pLink++;
            link_cnt--;
        }
        else
        {
            pCur->pSuper     = (ULONG*)&GsIDMATRIX;
            pCur->pOya_parts = NULL;
        }
        pCur++;
        pTmd_cur = (ULONG*)((TMD_MEM*)pTmd_cur + 2);
        part_no++;
    }
    return Packet_top;
}

VOID Init_Parts_work(ENEMY_WORK* pEm)
{
    // the frame reserves 120 more bytes of locals here; never read
    volatile INT Rsv[30];
    USHORT* pPos; // kan position triples (x, y, z)
    PARTS_W* pCur; // part being initialised
    ULONG n; // parts left to initialise

    n      = pEm->Parts_num;
    pPos   = &((USHORT*)pEm->pKan_t_ptr)[4];
    pCur   = pEm->pSin_parts_ptr;

    pCur->pSuper     = (ULONG*)pEm->M;
    pCur->pOya_parts = &pEm->Be_flg;
    *(UINT*)&pEm->Super_vector.vx = 0;
    pEm->Super_vector.vz = 0;
    pEm->Super_matrix = GsIDMATRIX;
    pEm->pSuper = (ULONG*)&pEm->Super_matrix;

    while (n-- != 0)
    {
        // identity rotation in Workm and M; the 16-bit entries are written as paired word stores
        *(UINT*)&pCur->Workm.m[0][0] = 0x1000;
        *(UINT*)&pCur->Workm.m[0][2] = 0;
        *(UINT*)&pCur->Workm.m[1][1] = 0x1000;
        *(UINT*)&pCur->Workm.m[2][0] = 0;
        *(UINT*)&pCur->Workm.m[2][2] = 0x1000;
        pCur->Workm.t[0] = 0;
        pCur->Workm.t[1] = 0;
        pCur->Workm.t[2] = 0;
        *(UINT*)&pCur->M[0][0] = 0x1000;
        *(UINT*)&pCur->M[0][2] = 0;
        *(UINT*)&pCur->M[1][1] = 0x1000;
        *(UINT*)&pCur->M[2][0] = 0;
        *(UINT*)&pCur->M[2][2] = 0x1000;
        pCur->Attribute  = 0;
        pCur->Poly_rgb   = 0x808080;
        *(UINT*)&pCur->Cdir_x = 0;
        pCur->Cdir_z = 0;
        pCur->Be_flg = 1;
        // low half of Workm.t[0] is cleared a second time here
        *(SHORT*)&pCur->Workm.t[0] = 0;
        pCur->Free[0] = 0;
        pCur->Free[1] = 0;
        pCur->Free[2] = 0;
        pCur->Free[3] = 0;
        pCur->Free[4] = 0;
        pCur->Free[5] = 0;

        pCur->Pos_x = (LONG)(SHORT)pPos[0];
        pCur->Old_x = (SHORT)pCur->Pos_x;
        pCur->Pos_y = (LONG)(SHORT)pPos[1];
        pCur->Old_y = (SHORT)pCur->Pos_y;
        pCur->Pos_z = (LONG)(SHORT)pPos[2];
        pCur->Old_z = (SHORT)pCur->Pos_z;
        pPos += 3;
        pCur++;
    }
}

VOID Parts_work_kan_init(ENEMY_WORK* pEm, USHORT* pKan)
{
    // the frame reserves 120 more bytes of locals here; never read
    volatile INT Rsv[30];
    UINT link_cnt; // link-table entries remaining in the kan data
    UINT part_no; // index of the part being initialised
    PARTS_W* pTop; // first part; child indices are relative to it
    PARTS_W* pCur; // part being initialised
    UCHAR* pLinkBase; // start of the link table inside the kan data
    UCHAR* pChild; // child index list of the current link entry
    ULONG n; // parts left to initialise
    ULONG cnt; // children left in the current link entry
    UINT* pLink; // current link-table entry (child list offset in the high half, count in the low half)
    USHORT* pPos; // kan position triples (x, y, z)

    part_no   = 0;
    pPos      = &pKan[4];
    n         = pEm->Parts_num;
    pCur      = pEm->pSin_parts_ptr;
    pTop      = pCur;
    link_cnt  = ((KAN_HEAD*)pKan)->Parts_cnt;
    pLinkBase = (UCHAR*)pKan + (pKan[0] & 0xFFFC);
    pLink     = (UINT*)pLinkBase;

    // part 0 hangs off pEm (M, Be_flg); the ENEMY_WORK super-matrix/vector are reset
    pCur->pSuper     = (ULONG*)pEm->M;
    pCur->pOya_parts = &pEm->Be_flg;
    *(UINT*)&pEm->Super_vector.vx = 0;
    pEm->Super_vector.vz = 0;
    pEm->Super_matrix = GsIDMATRIX;
    pEm->pSuper = (ULONG*)&pEm->Super_matrix;

    while (n-- != 0)
    {
        pCur->Poly_rgb = 0x808080;
        // identity working matrix (Workm) and identity rotation (M); the 16-bit entries are written as paired word stores
        *(UINT*)&pCur->Workm.m[0][0] = 0x1000;
        *(UINT*)&pCur->Workm.m[0][2] = 0;
        *(UINT*)&pCur->Workm.m[1][1] = 0x1000;
        *(UINT*)&pCur->Workm.m[2][0] = 0;
        *(UINT*)&pCur->Workm.m[2][2] = 0x1000;
        pCur->Workm.t[0] = 0;
        pCur->Workm.t[1] = 0;
        pCur->Workm.t[2] = 0;
        *(UINT*)&pCur->M[0][0] = 0x1000;
        *(UINT*)&pCur->M[0][2] = 0;
        *(UINT*)&pCur->M[1][1] = 0x1000;
        *(UINT*)&pCur->M[2][0] = 0;
        *(UINT*)&pCur->M[2][2] = 0x1000;
        pCur->Attribute = 0;
        *(UINT*)&pCur->Cdir_x = 0;
        pCur->Cdir_z = 0;
        pCur->Free[0] = 0;
        pCur->Free[1] = 0;
        pCur->Free[2] = 0;
        pCur->Free[3] = 0;
        pCur->Free[4] = 0;
        pCur->Free[5] = 0;
        pCur->Be_flg = 1;
        // low half of Workm.t[0] is cleared a second time here
        *(SHORT*)&pCur->Workm.t[0] = 0;
        pCur->Parts_no = part_no;
        pCur->Pos_x = (LONG)(SHORT)pPos[0];
        pCur->Old_x = (SHORT)pCur->Pos_x;
        pCur->Pos_y = (LONG)(SHORT)pPos[1];
        pCur->Old_y = (SHORT)pCur->Pos_y;
        pCur->Pos_z = (LONG)(SHORT)pPos[2];
        pCur->Old_z = (SHORT)pCur->Pos_z;
        pPos += 3;

        if (link_cnt != 0)
        {
            // children point their pSuper at this part's Workm and pOya_parts at this part
            pChild = pLinkBase + (*pLink >> 16);
            cnt = *pLink & 0xFFFF;
            while (cnt-- != 0)
            {
                pTop[*pChild].pSuper     = (ULONG*)&pCur->Workm;
                pTop[*pChild].pOya_parts = &pCur->Be_flg;
                pChild++;
            }
            pLink++;
            link_cnt--;
        }
        else
        {
            pCur->pSuper     = (ULONG*)&GsIDMATRIX;
            pCur->pOya_parts = NULL;
        }
        pCur++;
        part_no++;
    }
}

ULONG Mem_ck_Parts_work(ENEMY_WORK* pEm)
{
    ULONG sum = 0; // accumulated packet memory size in bytes
    ULONG n = pEm->Parts_num; // parts left to size
    PARTS_W* pP = pEm->pSin_parts_ptr; // part being sized

    while (n-- != 0)
    {
        sum += 0xC;
        sum += ((TMD_MEM*)pP->pTmd)->n_poly * 0x14;
        sum += ((TMD_MEM*)pP->pTmd2)->n_poly * 0x1A;
        pP++;
    }
    return sum;
}

VOID Joint_pos_trans(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr; // part being transformed
    VECTOR v; // uniform scale vector built from pEm->Size
    UCHAR i;    // parts remaining, counts down from Parts_num

    pP_ptr = pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    if ((pEm->Be_flg & 0x800) != 0)
    {
        v.vx = (LONG)pEm->Size;
        v.vy = (LONG)pEm->Size;
        v.vz = (LONG)pEm->Size;
        ScaleMatrix((MATRIX*)pEm->M, &v);
    }
    i = pEm->Parts_num;
    do
    {
        ko_joint_trans3(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
        pP_ptr++;
    } while (--i != 0);
}

VOID Parts_down(PARTS_W* pP_ptr, MATRIX* wm)
{
    ENEMY_WORK* pEm = G.pEm; // enemy that owns the falling part
    MATRIX M; // rotation from the initial velocity angles
    SVECTOR Sv; // scratch angles / velocity vector
    MATRIX M0[3]; // tumble target rotation (only element 0 is used)
    LONG floor_y; // ground height under the part
    ULONG wall_hit; // SCA wall hit mask
    LONG rnd; // random value for the impact effect
    LONG neg_y; // vertical velocity before the bounce
    LONG Neg_x; // X velocity before the wall bounce
    LONG Neg_z; // Z velocity before the wall bounce

    if (pP_ptr->Timer3 == 0)
    {
        Sv.vy = pP_ptr->Old_x;
        Sv.vz = 0;
        Sv.vx = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = pP_ptr->Old_z;
        Sv.vy = pP_ptr->Old_y;
        ApplyMatrixSV(&M, &Sv, (SVECTOR*)&pP_ptr->Old_x);
        pP_ptr->Timer3 = 3;
        pP_ptr->Timer2 = 0x0F;
    }

    if (pP_ptr->Timer3 > 1)
    {
        floor_y = Sca_get_ground((VECTOR*)pP_ptr->Workm.t, 100, 0x2000, 1);
        wm->t[0] += (LONG)pP_ptr->Old_x;
        pP_ptr->Old_y = pP_ptr->Old_y + (SHORT)pP_ptr->Timer1;
        wm->t[1] += (LONG)pP_ptr->Old_y;
        wm->t[2] += (LONG)pP_ptr->Old_z;

        if (floor_y < wm->t[1])
        {
            pP_ptr->Timer3--;
            wm->t[1] = floor_y;
            neg_y = pP_ptr->Old_y;
            pP_ptr->Old_y = (SHORT)(-neg_y) >> 2;
            pP_ptr->Old_x >>= 2;
            pP_ptr->Old_z >>= 2;
            rnd = Rnd_s32();
            Esp_call((pEm->Be_flg >> 0x13 & 0x18) << 0x10 | 2000, rnd << 4, &pP_ptr->Workm, NULL);
            if ((pP_ptr->Be_flg & 0x10) != 0)
            {
                pP_ptr->Be_flg |= 0x2000;
                pP_ptr->Size_x = 7000;
                pP_ptr->Size_z = 7000;
                pP_ptr->Size_y = 0;
                pP_ptr->Timer3 = 1;
            }
            if (pP_ptr->Timer3 == 1)
            {
                wm->t[1] = floor_y;
                pP_ptr->Be_flg &= 0xFFFFFFFE;
            }
        }

        wall_hit = Sca_ck_hit((VECTOR*)pP_ptr->Workm.t, 100, 1 << (pP_ptr->Workm.t[1] / -0x708), 0x2000);
        if (wall_hit != 0)
        {
            pP_ptr->Old_x >>= 2;
            pP_ptr->Old_z >>= 2;
            Neg_x = pP_ptr->Old_x;
            pP_ptr->Old_x = -Neg_x;
            Neg_z = pP_ptr->Old_z;
            pP_ptr->Old_z = -Neg_z;
        }
    }

    if ((SCHAR)pP_ptr->Timer2 >= 0)
    {
        Sv.vx = pP_ptr->Old_x2;
        Sv.vy = pP_ptr->Old_y2;
        Sv.vz = pP_ptr->Old_z2;
        RotMatrix(&Sv, M0);
        HMatrix(&pP_ptr->Workm, M0, &pP_ptr->Workm, 0x1000 - (SCHAR)pP_ptr->Timer2 * 0x100);
        pP_ptr->Timer2--;
    }
}

VOID Parts_bomb(PARTS_W* pP_ptr)
{
    MATRIX M; // rotation from the part heading
    SVECTOR Sv; // velocity/rotation angles, then the unrotated horizontal step
    SVECTOR Sv1; // horizontal step rotated by the part heading
    SHORT new_cnt; // updated Y offset (Free[1] plus the Free[3] step)
    USHORT r; // updated horizontal speed (Free[2] plus Free[6])

    if (((UINT)pP_ptr->Free[4] & 0x7FFF) >= 0x1D)
    {
        pP_ptr->Be_flg = 0;
    }
    else
    {
        pP_ptr->Free[4]++;
    }

    new_cnt = pP_ptr->Free[1] + pP_ptr->Free[3];
    pP_ptr->Free[1] = new_cnt;
    pP_ptr->Workm.t[1] += (LONG)new_cnt;
    Sv.vy = pP_ptr->Free[0];
    Sv.vz = 0;
    Sv.vx = 0;
    RotMatrix(&Sv, &M);
    r = pP_ptr->Free[2] + pP_ptr->Free[6];
    pP_ptr->Free[2] = r;
    if ((INT)((UINT)r << 0x10) < 0)
    {
        pP_ptr->Free[2] = 0;
    }
    Sv.vx = pP_ptr->Free[2];
    Sv.vy = 0;
    ApplyMatrixSV(&M, &Sv, &Sv1);
    pP_ptr->Workm.t[0] += (LONG)Sv1.vx;
    pP_ptr->Workm.t[2] += (LONG)Sv1.vz;
}

VOID Parts_ryu(PARTS_W* pP_ptr)
{
    SHORT dx; // X step from the signed byte at Free+4
    SHORT dy; // Y step from the signed byte at Free+5

    if ((pP_ptr->Free[3] & 0x7FFF) != 0)
    {
        pP_ptr->Free[3]--;
        dx = *(SCHAR*)((INT)pP_ptr->Free + 4);
        dy = *(SCHAR*)((INT)pP_ptr->Free + 5);
        pP_ptr->Free[0] += dx;
        pP_ptr->Free[1] += dy;
        if ((USHORT)pP_ptr->Free[3] == 0x8000)
        {
            pP_ptr->Old_x  = 0;
            pP_ptr->Timer3 = 0;
            pP_ptr->Old_z  = 0;
            pP_ptr->Old_y  = 0;
            pP_ptr->Timer1 = 0x1E;
            pP_ptr->Old_x2 = 0;
            pP_ptr->Be_flg |= 0x1062;
            pP_ptr->Old_y2 = (G.pEm)->Cdir_y;
            pP_ptr->Old_z2 = 0x400;
        }
    }
}

VOID HMatrix(MATRIX* pM0, MATRIX* pM1, MATRIX* pM2, ULONG Late)
{
    SVECTOR Sv0; // scratch row triple for the GPF/GPL blend
    // LoadAverageShort12 on m[0][0..2] (GPF12/GPL12 weighted average, writes only those three shorts)
    gte_LoadAverageShort12((SVECTOR*)pM0->m, (SVECTOR*)pM1->m, 0x1000 - Late, Late, (SVECTOR*)pM2->m);

    gte_ldIR0((0x1000 - Late));
    gte_ldsv((SVECTOR*)&pM0->m[1][1]);
    gte_gpf12();
    gte_ldIR0(Late);
    gte_ldsv((SVECTOR*)&pM1->m[1][1]);
    gte_gpl12();
    gte_stsv((SVECTOR*)&pM2->m[1][1]);

    Sv0.vx = pM0->m[1][0];
    Sv0.vy = pM0->m[2][1];
    Sv0.vz = pM0->m[2][2];
    gte_ldIR0((0x1000 - Late));
    gte_ldsv(&Sv0);
    gte_gpf12();
    Sv0.vx = pM1->m[1][0];
    Sv0.vy = pM1->m[2][1];
    Sv0.vz = pM1->m[2][2];
    gte_ldIR0(Late);
    gte_ldsv(&Sv0);
    gte_gpl12();
    gte_stsv(&Sv0);
    pM2->m[1][0] = Sv0.vx;
    pM2->m[2][1] = Sv0.vy;
    pM2->m[2][2] = Sv0.vz;
    MatrixNormal_0(pM2, pM2);
}

// Translation is t[0..2] (offset 0x14), each lerped as a signed short.
VOID HMatrix1(MATRIX* pM0, MATRIX* pM1, MATRIX* pM2, ULONG Late)
{
    SVECTOR Sv0; // scratch row/translation triple for the GPF/GPL blend
    ULONG inv; // 0x1000 - Late, the weight of pM0
    SVECTOR* pSv; // pointer to Sv0 for the GTE loads/stores
    inv = 0x1000 - Late;

    // LoadAverageShort12 on m[0][0..2] (GPF12/GPL12 weighted average, writes only those three shorts)
    gte_LoadAverageShort12((SVECTOR*)pM0->m, (SVECTOR*)pM1->m, inv, Late, (SVECTOR*)pM2->m);

    gte_ldIR0((inv));
    gte_ldsv((SVECTOR*)&pM0->m[1][1]);
    gte_gpf12();
    gte_ldIR0(Late);
    gte_ldsv((SVECTOR*)&pM1->m[1][1]);
    gte_gpl12();
    gte_stsv((SVECTOR*)&pM2->m[1][1]);

    Sv0.vx = pM0->m[1][0];
    Sv0.vy = pM0->m[2][1];
    Sv0.vz = pM0->m[2][2];
    gte_ldIR0((inv));
    // &Sv0 is formed after the first IR0 load, not before it
    pSv = &Sv0;
    gte_ldsv(pSv);
    gte_gpf12();
    Sv0.vx = pM1->m[1][0];
    Sv0.vy = pM1->m[2][1];
    Sv0.vz = pM1->m[2][2];
    gte_ldIR0(Late);
    gte_ldsv(pSv);
    gte_gpl12();
    gte_stsv(pSv);
    pM2->m[1][0] = Sv0.vx;
    pM2->m[2][1] = Sv0.vy;
    pM2->m[2][2] = Sv0.vz;
    MatrixNormal_2(pM2, pM2);

    // lerp translation (low 16 bits of each t[] word)
    Sv0.vx = (SHORT)pM0->t[0];
    Sv0.vy = (SHORT)pM0->t[1];
    Sv0.vz = (SHORT)pM0->t[2];
    gte_ldIR0((inv));
    gte_ldsv(pSv);
    gte_gpf12();
    Sv0.vx = (SHORT)pM1->t[0];
    Sv0.vy = (SHORT)pM1->t[1];
    Sv0.vz = (SHORT)pM1->t[2];
    gte_ldIR0(Late);
    gte_ldsv(pSv);
    gte_gpl12();
    gte_stsv(pSv);
    pM2->t[0] = (LONG)Sv0.vx;
    pM2->t[1] = (LONG)Sv0.vy;
    pM2->t[2] = (LONG)Sv0.vz;
}

VOID Model_color_plus(MODEL_WORK* pMw, ULONG Pluscolor_1, ULONG Pluscolor_2)
{
    register POLY_GT3* pGt3; // GT3 packet cursor
    register POLY_GT4* pGt4; // GT4 packet cursor
    register ULONG i;  // polygon countdown, also added and subtracted in the cancelling terms
    __complex__ unsigned long red1;             // GT4 r1 before / after blending
    __complex__ unsigned long green1;           // GT4 g1 before / after blending
    __complex__ unsigned long blue1;            // GT4 b1 before / after blending
    __complex__ unsigned long red2;             // GT4 r2 before / after blending
    __complex__ unsigned long green2;           // GT4 g2 before / after blending
    __complex__ unsigned long blue2;            // GT3 b2 before / after blending
    __complex__ unsigned long gt3_red;          // GT3 r2 before / after blending
    __complex__ unsigned long gt3_green;        // GT3 g2 before / after blending
    __complex__ unsigned long count3;           // GT3 polygon loop counter
    __complex__ unsigned long count4;           // GT4 polygon loop counter
    __complex__ unsigned long gt4_blue;         // GT4 b2 before / after blending
    __complex__ unsigned long gt4_copy_green;   // green byte of Pluscolor_1
    __complex__ unsigned long gt4_copy_blue;    // blue byte of Pluscolor_1
    __complex__ unsigned long gt4_mask_green;   // green byte of Pluscolor_2
    __complex__ unsigned long gt4_mask_blue;    // blue byte of Pluscolor_2
    __complex__ unsigned long gt4_green_work;   // gt4_mask_green re-derived through the cancelling term
    __complex__ unsigned long gt4_green_sum;    // clamped sum of green2 and gt4_green_work
    __complex__ unsigned long gt4_red_work;     // red byte of Pluscolor_1
    __complex__ unsigned long gt4_destination;  // address of the GT4 b3 field, offset back to b2 at the store

    // consumed unsigned recovery of the input color word.
    Pluscolor_2 = -(-((ULONG)Pluscolor_2 + 0x100UL) + 0x100UL);

    i = ((TMD_MEM*)pMw->pTmd)->n_poly;
    pGt3 = (POLY_GT3*)pMw->pPacket + G.Cbuf_id;

    if (i-- > 0)
    {
        do
        {
            // count3: __real__ holds the live descending GT3 polygon-loop counter, consumed only by the
            // trailing while(__real__ count3 > 0); __imag__ half is never assigned.
            do
            {
                __real__ count3 = i--;
                // order preserved: moving this capture after the channel reads changes register allocation here
                // gt3_red: __real__ holds GT3's existing r2 (red) value before blending; __imag__ receives
                // the blended result written back to pGt3->r2 below.
                // gt3_green: __real__ holds GT3's existing g2 (green) value; __imag__ receives the blended
                // result written back to pGt3->g2 below.
                // blue2: __real__ holds GT3's existing b2 (blue) value; __imag__ receives the blended result
                // written back to pGt3->b2 below (named blue2, not gt3_blue, so it doesn't clash with the
                // GT4 loop's own blue variables further down).
                __real__ gt3_red = pGt3->r2;
                __real__ gt3_green = pGt3->g2;
                __real__ blue2 = pGt3->b2;
            } while (0);
            // order preserved: the GT3 input phase must stay before the color-copy phase
            pGt3->r1 = Pluscolor_1;
            pGt3->g1 = Pluscolor_1 >> 8;
            pGt3->b1 = Pluscolor_1 >> 16;

            do
            {
                __imag__ gt3_red = (__real__ gt3_red + (Pluscolor_2 & 0xFF)) >> 1;
                do
                {
                    __imag__ gt3_green = (__real__ gt3_green + ((Pluscolor_2 >> 8) & 0xFF)) >> 1;
                    do
                    {
                        __imag__ blue2 = (__real__ blue2 + ((Pluscolor_2 >> 16) & 0xFF)) >> 1;
                        pMw = (MODEL_WORK*)(-(-((ULONG)pMw + sizeof(MODEL_WORK)) + sizeof(MODEL_WORK)));
                    } while (0);
                } while (0);
            } while (0);
            // order preserved: the averaging phase must finish before the channel stores
            pGt3->r2 = __imag__ gt3_red;
            pGt3->g2 = __imag__ gt3_green;
            pGt3->b2 = __imag__ blue2;

            pGt3 += 2;
        } while (__real__ count3 > 0);
    }

    i = ((TMD_MEM*)pMw->pTmd2)->n_poly;
    pGt4 = (POLY_GT4*)pMw->pPacket2 + G.Cbuf_id;

    // gt4_copy_green: __real__ holds Pluscolor_1's green byte (>>8), reused both as the pGt4->g3
    // copy value below and inside the green1 averaging further down; __imag__ is never assigned.
    // gt4_copy_blue: __real__ holds Pluscolor_1's blue byte (>>16), reused as the pGt4->b3 copy
    // value below and inside the blue1 averaging further down; __imag__ is never assigned.
    // gt4_mask_green: __real__ holds Pluscolor_2's green byte (>>8 & 0xFF), consumed only to build
    // gt4_green_work further down; __imag__ is never assigned.
    // gt4_mask_blue: __real__ holds Pluscolor_2's blue byte (>>16 & 0xFF), consumed only in the
    // gt4_blue averaging near the end of the loop; __imag__ is never assigned.
    if (i-- > 0)
    {
        __real__ gt4_copy_green = Pluscolor_1 >> 8;
        __real__ gt4_copy_blue = Pluscolor_1 >> 16;
        __real__ gt4_mask_green = (Pluscolor_2 >> 8) & 0xFF;
        __real__ gt4_mask_blue = (Pluscolor_2 >> 16) & 0xFF;
        do
        {
            // count4: __real__ holds the live descending GT4 polygon-loop counter, consumed only by the
            // trailing while(__real__ count4 > 0); __imag__ half is never assigned.
            do
            {
                __real__ count4 = i--;
            } while (0);
            // order preserved: the GT4 continuation capture must precede the five-channel read phase
            // red1: __real__ holds GT4's existing r1 value before blending; __imag__ receives the
            // blended result written back to pGt4->r1 further down.
            // green1: __real__ holds GT4's existing g1 value; __imag__ receives the blended result
            // written back to pGt4->g1 further down.
            // blue1: __real__ holds GT4's existing b1 value; __imag__ receives the blended result
            // written back to pGt4->b1 further down.
            // red2: __real__ holds GT4's existing r2 value; __imag__ receives the blended result
            // written back to pGt4->r2 further down.
            // green2: __real__ holds GT4's existing g2 value; __imag__ receives gt4_green_sum's real
            // half shifted down, written back to pGt4->g2 further down.
            do
            {
                __real__ red1 = pGt4->r1;
                __real__ green1 = pGt4->g1;
                __real__ blue1 = pGt4->b1;

                __real__ red2 = pGt4->r2;
                __real__ green2 = pGt4->g2;
            } while (0);
            __real__ gt4_green_work = -(-(__real__ gt4_mask_green + i) + i);
            // order preserved: the red mask must stay after the five-channel read region
            // gt4_green_work: __real__ holds the unsigned-recovery identity of gt4_mask_green (value
            // unchanged, the +i/-i cancel), consumed only inside the gt4_green_sum computation below;
            // __imag__ is never assigned.
            // gt4_red_work: __real__ holds Pluscolor_1's red byte (& 0xFF), consumed only in the red1
            // averaging below; __imag__ is never assigned.
            do
            {
                __real__ gt4_red_work = Pluscolor_1 & 0xFF;
            } while (0);

            pGt4->r3 = Pluscolor_1;
            pGt4->g3 = __real__ gt4_copy_green;
            pGt4->b3 = __real__ gt4_copy_blue;
            // order preserved: the RGB3 copy phase must precede the nested averages
            do
            {
                Pluscolor_2 = -(-((ULONG)Pluscolor_2 + 0x100UL) + 0x100UL);
                __imag__ red1 = (ULONG)(-(-(__real__ red1 + __real__ gt4_red_work) + 0x100UL) + 0x100UL) >> 1;
                do
                {
                    __imag__ green1 = (ULONG)(-(-(__real__ green1 + ((-(-(__real__ gt4_copy_green + i) + i)) & 0xFFUL)) + 0x100UL) + 0x100UL) >> 1;
                    do
                    {
                        __imag__ blue1 = (ULONG)(-(-(__real__ blue1 + ((-(-(__real__ gt4_copy_blue + i) + i)) & 0xFFUL)) + 0x100UL) + 0x100UL) >> 1;

                        do
                        {
                            __imag__ red2 = (ULONG)(-(-(__real__ red2 + ((-(-(Pluscolor_2 + i) + i)) & 0xFFUL)) + 0x100UL) + 0x100UL) >> 1;
                            // gt4_green_sum: __real__ holds the clamped sum of green2's real half and gt4_green_work,
                            // consumed only to produce green2's __imag__ half (shifted right below); gt4_green_sum
                            // itself has no __imag__ use.
                            do
                            {
                                __real__ gt4_green_sum = (ULONG)(-(-(__real__ green2 + __real__ gt4_green_work) + 0x100UL) + 0x100UL);
                                // gt4_blue: __real__ holds GT4's existing b2 (blue) value; __imag__ receives the blended
                                // result, which is stored to pGt4->b2 below through a pointer computed from &pGt4->b3 (see
                                // gt4_destination).
                                do
                                {
                                    __real__ gt4_blue = pGt4->b2;
                                } while (0);
                                // order preserved: the blue read must sit between the green sum and its shift
                                __imag__ green2 = __real__ gt4_green_sum >> 1;
                                Pluscolor_1 = -(-((ULONG)Pluscolor_1 + 0x100UL) + 0x100UL);
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
            // order preserved: the arithmetic regions must close before the five channel stores
            do
            {
                pGt4->r1 = __imag__ red1;
                pGt4->g1 = __imag__ green1;
                pGt4->b1 = __imag__ blue1;

                pGt4->r2 = __imag__ red2;
                pGt4->g2 = __imag__ green2;
            } while (0);
            // gt4_destination: __real__ holds the address of pGt4->b3; the pointer arithmetic below
            // cancels the b3/b2 member offset against it, so the store below actually lands on
            // pGt4->b2 (the blended gt4_blue value); __imag__ is never assigned.
            do
            {
                do
                {
                    __imag__ gt4_blue = (ULONG)(-(-(__real__ gt4_blue + __real__ gt4_mask_blue) + 0x100UL) + 0x100UL) >> 1;
                } while (0);
            } while (0);
            __real__ gt4_destination = (ULONG)&pGt4->b3;
            *(UCHAR*)(-(-(__real__ gt4_destination + i) + (i + (ULONG)&((POLY_GT4*)0)->b3 - (ULONG)&((POLY_GT4*)0)->b2))) = __imag__ gt4_blue;

            pGt4 += 2;
        } while (__real__ count4 > 0);
    }
}

ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg)
{
    ULONG* seq_ptr; // sequence entry of the current frame
    ULONG f_num; // frame count of the move

    seq_ptr = (ULONG*)Seq_t_ptr + pEm->Move_no;
    f_num = *seq_ptr & 0xFFFF;
    if ((Late_flg & 0xFFFF0000) != 0)
    {
        pEm->pNow_seq = seq_ptr = (ULONG*)(Seq_t_ptr + (*seq_ptr >> 16)) + (LONG)(f_num - pEm->Move_cnt - 1);
    }
    else
    {
        pEm->pNow_seq = seq_ptr = (ULONG*)(Seq_t_ptr + (*seq_ptr >> 16)) + pEm->Move_cnt;
    }
    return J_seq(Kan_t_ptr, Seq_t_ptr, seq_ptr, Late_flg);
}

// Rot_x and Rot_y are written together as one 32-bit word.
#define ROT_XY(p) (*(UINT*)&(p)->Rot_x)
#define CDIR_XY(p) (*(UINT*)&(p)->Cdir_x)

ULONG J_seq(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg)
{
    ULONG* data_ptr; // cursor through the packed keyframe data
    PARTS_W* pP_ptr1; // part being filled
    ULONG i; // part count, kept for the later passes
    ULONG j; // parts left in the current pass
    ULONG hokan; // interpolation frames remaining (Hokan_flg)
    VECTOR TV0; // previous root position, the blend source
    LONG Pos_y; // scratch: scaled root Y, later the blend weight
    ULONG ck; // X delta between the two rotations, biased by 0x800
    ULONG ck1; // Y delta, biased by 0x800
    ULONG ck2; // Z delta, biased by 0x800
    ULONG f_num; // frame count of the move
    ENEMY_WORK* pEm; // enemy being animated (G.pEm)
    MATRIX M0; // unused; reserves a stack slot
    MATRIX M1; // unused; reserves a stack slot

    pEm = G.pEm;
    f_num = *(USHORT*)(Seq_t_ptr + pEm->Move_no * 4);

    pP_ptr1 = pEm->pSin_parts_ptr;

    data_ptr = (ULONG*)(Kan_t_ptr + ((USHORT*)Kan_t_ptr)[1]);

    data_ptr += (((ULONG*)Kan_t_ptr)[1] >> 18) * (*pSeq_ptr & 0xFFF);

    Pos_y = (LONG)*data_ptr >> 16;
    Pos_y *= pEm->Parts0_pos_y;
    pP_ptr1->Pos_x = (SHORT)*data_ptr;
    pP_ptr1->Pos_y = Pos_y >> 12;
    pP_ptr1->Pos_z = ((SHORT*)data_ptr)[2];
    j = ((USHORT*)Kan_t_ptr)[2];

    hokan = pEm->Hokan_flg;
    Seq_t_ptr = (ULONG)pP_ptr1; // walk copies for the interpolation pass
    i = j;

    if (hokan)
    {
        TV0.vx = pP_ptr1->Old_x;
        TV0.vy = pP_ptr1->Old_y;
        TV0.vz = pP_ptr1->Old_z;
        Pos_y = (Late_flg & 0xFFFF) * hokan;
        gte_lddp(0x1000 - Pos_y);
        gte_ldlvl(&pP_ptr1->Pos_x); gte_gpf12(); gte_lddp(Pos_y); gte_ldlvl(&TV0); gte_gpl12(); gte_stlvl(&pP_ptr1->Pos_x);
    }

    pP_ptr1->Old_x = pP_ptr1->Pos_x;
    pP_ptr1->Old_y = pP_ptr1->Pos_y;
    pP_ptr1->Old_z = pP_ptr1->Pos_z;

    data_ptr += 3;

    // a goto loop: gcc keeps the masks in the body and does not copy the first step
Rot_loop:

        *(LONG*)&pP_ptr1->Rot_x = (*data_ptr & 0xFFF) | ((*data_ptr & 0xFFF000) << 4);

        pP_ptr1->Rot_z = (*data_ptr >> 24) | ((*++data_ptr & 0xF) << 8);
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = ((*data_ptr & 0xFFF0) >> 4) | (*data_ptr & 0xFFF0000);

        pP_ptr1->Rot_z = (*data_ptr >> 28) | ((*++data_ptr & 0xFF) << 4);
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = ((*data_ptr & 0xFFF00) >> 8) | ((*data_ptr & 0xFFF00000) >> 4);

        pP_ptr1->Rot_z = *++data_ptr & 0xFFF;
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = ((*data_ptr & 0xFFF000) >> 12) | (((*data_ptr & 0xFF000000) >> 8) | ((*++data_ptr & 0xF) << 24));

        pP_ptr1->Rot_z = (*data_ptr & 0xFFF0) >> 4;
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = ((LONG)(*data_ptr & 0xFFF0000) >> 16) | (((*data_ptr & 0xF0000000) >> 12) | ((*++data_ptr & 0xFF) << 20));

        pP_ptr1->Rot_z = (*data_ptr & 0xFFF00) >> 8;
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = (*data_ptr >> 20) | ((*++data_ptr & 0xFFF) << 16);

        pP_ptr1->Rot_z = (*data_ptr & 0xFFF000) >> 12;
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = (*data_ptr >> 24) | ((*++data_ptr & 0xF) << 8) | ((*data_ptr & 0xFFF0) << 12);
        pP_ptr1->Rot_z = (*data_ptr & 0xFFF0000) >> 16;
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = (*data_ptr >> 28) | ((*++data_ptr & 0xFF) << 4) | ((*data_ptr & 0xFFF00) << 8);
        pP_ptr1->Rot_z = *data_ptr >> 20;
        data_ptr++;
        pP_ptr1++;

        if (--j)
        {
            goto Rot_loop;
        }
Rot_end:

    j = i; // the matrices are built in a separate pass below
    pP_ptr1 = (PARTS_W*)Seq_t_ptr;
    if (!hokan)
    {
    Copy_loop:
            *(LONG*)&((PARTS_W*)Seq_t_ptr)->Cdir_x = *(LONG*)&((PARTS_W*)Seq_t_ptr)->Rot_x;
            ((PARTS_W*)Seq_t_ptr)->Cdir_z = ((PARTS_W*)Seq_t_ptr)->Rot_z;
            Seq_t_ptr += sizeof(PARTS_W);
        if (--i)
        {
            goto Copy_loop;
        }
    }
    else
    {
        pEm->Hokan_flg--;

    Hokan_loop:
        // empty compiler barrier: keeps the loop-top LUI out of the backedge slot. Emits no instruction.
    asm("");

            *(LONG*)&((PARTS_W*)Seq_t_ptr)->Cdir_x &= 0x0FFF0FFF;
            ((PARTS_W*)Seq_t_ptr)->Cdir_z &= 0xFFF;

            gte_lddp(Pos_y);
            gte_ldsv(&((PARTS_W*)Seq_t_ptr)->Cdir_x);

            ck = ((PARTS_W*)Seq_t_ptr)->Rot_x - ((PARTS_W*)Seq_t_ptr)->Cdir_x + 0x800;
            ck1 = ((PARTS_W*)Seq_t_ptr)->Rot_y - ((PARTS_W*)Seq_t_ptr)->Cdir_y + 0x800;
            ck2 = ((PARTS_W*)Seq_t_ptr)->Rot_z - ((PARTS_W*)Seq_t_ptr)->Cdir_z + 0x800;

            gte_gpf12_b(); // issued before the wrap fix-ups

            if (ck > 0x1000)
            {
                ((PARTS_W*)Seq_t_ptr)->Rot_x += (ck & 0x8000) ? 0x1000 : -0x1000;
            }

            if (ck1 > 0x1000)
            {
                ((PARTS_W*)Seq_t_ptr)->Rot_y += (ck1 & 0x8000) ? 0x1000 : -0x1000;
            }

            if (ck2 > 0x1000)
            {
                ((PARTS_W*)Seq_t_ptr)->Rot_z += (ck2 & 0x8000) ? 0x1000 : -0x1000;
            }

            gte_lddp(0x1000 - Pos_y);
            gte_ldsv(&((PARTS_W*)Seq_t_ptr)->Rot_x);
            ck = (ULONG)&((PARTS_W*)Seq_t_ptr)->Cdir_x; // the store address is taken before the step (ck is dead here)
            i--;
            gte_gpl12_b();
            Seq_t_ptr += sizeof(PARTS_W);
            gte_stsv(ck);
        if (i)
        {
            goto Hokan_loop;
        }
    }

    do
    {
        if (!(pP_ptr1->Be_flg & 0x200))
        {
            RotMatrix((SVECTOR*)&pP_ptr1->Cdir_x, (MATRIX*)pP_ptr1->M);
        }
        pP_ptr1++;
    }while (--j);

    if (++pEm->Move_cnt >= f_num)
    {
        pEm->Move_cnt = 0;
        return 1;
    }

    return 0;
}

VOID hokan_svec(SVECTOR* sv0, SVECTOR* sv1, SVECTOR* sv2, ULONG late)
{
    ULONG ck; // X delta between the two rotations, biased by 0x800
    ULONG ck1; // Y delta, biased by 0x800
    ULONG ck2; // Z delta, biased by 0x800

    *(LONG*)&sv0->vx &= 0x0FFF0FFF;
    sv0->vz &= 0xFFF;

    gte_ldIR0(0x1000 - late);
    gte_ldsv(sv0);

    ck  = sv1->vx - sv0->vx + 0x800;
    ck1 = sv1->vy - sv0->vy + 0x800;
    ck2 = sv1->vz - sv0->vz + 0x800;

    if (ck > 0x1000)
    {
        sv1->vx += (ck & 0x8000) ? 0x1000 : -0x1000;
    }

    if (ck1 > 0x1000)
    {
        sv1->vy += (ck1 & 0x8000) ? 0x1000 : -0x1000;
    }

    if (ck2 > 0x1000)
    {
        sv1->vz += (ck2 & 0x8000) ? 0x1000 : -0x1000;
    }

    gte_gpf12_b();

    gte_ldIR0(late);
    gte_ldsv(sv1);
    gte_gpl12();
    gte_stsv(sv2);
}

VOID Pl_set_packet(VOID)
{
    PARTS_W* pP_ptr; // part being preset
    PARTS_W* pP_save; // player parts array; slot 0xB is swapped temporarily
    PARTS_W* pP_restore; // player parts array, for restoring slot 0xB
    ULONG* Save_tmd; // saved GT3 TMD of part 0xB
    ULONG* Save_tmd2; // saved GT4 TMD of part 0xB
    ULONG* Save_pac; // saved GT3 packet of part 0xB
    ULONG* Save_pac2; // saved GT4 packet of part 0xB
    PLAYER_WORK* pPl; // local alias for the player work
    ULONG Parts_num; // parts left to preset

    // the player work address is kept live across the block, and Parts_num is read before the pTmd test
    pPl = &G.Player;
    Parts_num = G.Player.Parts_num;
    if (G.Player.pTmd != NULL)
    {
        pP_save = G.Player.pSin_parts_ptr;
        Save_tmd  = pP_save[0xB].pTmd;
        Save_tmd2  = pP_save[0xB].pTmd2;
        Save_pac = pP_save[0xB].pPacket;
        Save_pac2 = pP_save[0xB].pPacket2;
        pP_save[0xB].pTmd     = (ULONG*)gpPl_tmd_ptr;
        pP_save[0xB].pTmd2    = (ULONG*)gpPl_tmd2_ptr;
        pP_save[0xB].pPacket  = (ULONG*)gpPl_pac_ptr;
        pP_save[0xB].pPacket2 = (ULONG*)gpPl_pac2_ptr;
        pP_ptr = G.Player.pSin_parts_ptr;
        while (Parts_num-- != 0)
        {
            PresetObjectGT3_neo((MODEL_WORK*)&pP_ptr->Attribute, pP_ptr->pPacket, 1);
            PresetObjectGT4_neo((MODEL_WORK*)&pP_ptr->Attribute, pP_ptr->pPacket2, 1);
            pP_ptr++;
        }
        pP_restore = G.Player.pSin_parts_ptr;
        pP_restore[0xB].pTmd     = Save_tmd;
        pP_restore[0xB].pTmd2    = Save_tmd2;
        pP_restore[0xB].pPacket  = Save_pac;
        pP_restore[0xB].pPacket2 = Save_pac2;
        if ((pPl->Id == 0 || pPl->Id == 2) && Flg_ck(G.SaveData.Common_flg, 0x3E) != 0)
        {
            pP_ptr = pPl->pSin_parts_ptr;
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pPl->Tpage + 2, 0, pPl->Clut + 0x1E2);
        }
    }
}

ULONG Joint_move_p(JOINT_P* pJp, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg)
{
    ULONG* data_ptr; // cursor through the packed keyframe data
    PARTS_W* pP_ptr1; // part being filled
    ULONG i; // parts left in the unpack pass
    ULONG j; // part count, kept for the matrix pass
    ULONG hokan; // interpolation frames remaining (Hokan_flg)
    VECTOR TV0; // unused; reserves a stack slot
    LONG Pos_y; // blend weight (Late_flg low half)
    ULONG ck; // X delta between the two rotations, biased by 0x800
    ULONG ck1; // Y delta, biased by 0x800
    ULONG ck2; // Z delta, biased by 0x800
    ULONG f_num; // frame count of the move
    ENEMY_WORK* pEm; // enemy being animated (G.pEm)
    ULONG* pSeq_ptr; // sequence entry of the current frame
    ULONG k; // parts left before the P0 part; -1 once it has been captured
    ULONG Jp_flg; // On_parts_flg shifted per part; bit 0 set means the part is updated

    pSeq_ptr = (ULONG*)Seq_t_ptr + pJp->Move_no;
    f_num = *pSeq_ptr & 0xFFFF;

    if (Late_flg & 0xFFFF0000)
    {
        pSeq_ptr = (ULONG*)(Seq_t_ptr + (*pSeq_ptr >> 16)) + (LONG)(f_num - pJp->Move_cnt - 1);
    }
    else
    {
        pSeq_ptr = (ULONG*)(Seq_t_ptr + (*pSeq_ptr >> 16)) + pJp->Move_cnt;
    }

    pEm = G.pEm;
    f_num = *(USHORT*)(Seq_t_ptr + pJp->Move_no * 4);

    pP_ptr1 = pEm->pSin_parts_ptr;

    data_ptr = (ULONG*)(Kan_t_ptr + ((USHORT*)Kan_t_ptr)[1]);

    data_ptr += (((ULONG*)Kan_t_ptr)[1] >> 18) * (*pSeq_ptr & 0xFFF);

    Pos_y = ((SHORT*)data_ptr)[1];
    Pos_y *= pEm->Parts0_pos_y;

    pJp->P0_m.t[1] = Pos_y >> 12;

    j = i = ((USHORT*)Kan_t_ptr)[2];

    hokan = pJp->Hokan_flg;

    data_ptr += 3;

    k = pJp->P0_parts_no;
    Jp_flg = pJp->On_parts_flg;

    Pos_y = Late_flg & 0xFFFF;

    for (Seq_t_ptr = (ULONG)pP_ptr1; ;)
    {
        if (Jp_flg & 1)
        {
            *(LONG*)&((PARTS_W*)Seq_t_ptr)->Rot_x = (*data_ptr & 0xFFF) | ((*data_ptr & 0xFFF000) << 4);
            ((PARTS_W*)Seq_t_ptr)->Rot_z = (*data_ptr >> 24) | ((data_ptr[1] & 0xF) << 8);
        }
        if (k == 0)
        {
            k = -1;
            *(LONG*)&pJp->P0_sv.vx = (*data_ptr & 0xFFF) | ((*data_ptr & 0xFFF000) << 4);
            pJp->P0_sv.vz = (*data_ptr >> 24) | ((data_ptr[1] & 0xF) << 8);
            RotMatrix(&pJp->P0_sv, &pJp->P0_m);
        }

        Jp_flg >>= 1;
        Seq_t_ptr += sizeof(PARTS_W);
        data_ptr++;
        if (--i == 0)
        {
            break;
        }

        if (Jp_flg & 1)
        {
            *(LONG*)&((PARTS_W*)Seq_t_ptr)->Rot_x = ((*data_ptr & 0xFFF0) >> 4) | (*data_ptr & 0xFFF0000);
            ((PARTS_W*)Seq_t_ptr)->Rot_z = (*data_ptr >> 28) | ((data_ptr[1] & 0xFF) << 4);
        }
        Jp_flg >>= 1;
        data_ptr++;
        Seq_t_ptr += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        if (Jp_flg & 1)
        {
            *(LONG*)&((PARTS_W*)Seq_t_ptr)->Rot_x = ((*data_ptr << 12) >> 20) | ((*data_ptr & 0xFFF00000) >> 4);
            ((PARTS_W*)Seq_t_ptr)->Rot_z = data_ptr[1] & 0xFFF;
        }
        Jp_flg >>= 1;
        data_ptr++;
        Seq_t_ptr += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        if (Jp_flg & 1)
        {
            *(LONG*)&((PARTS_W*)Seq_t_ptr)->Rot_x = ((*data_ptr & 0xFFF000) >> 12) | (((*data_ptr & 0xFF000000) >> 8) | ((data_ptr[1] & 0xF) << 24));
            ((PARTS_W*)Seq_t_ptr)->Rot_z = (data_ptr[1] & 0xFFF0) >> 4;
        }
        Jp_flg >>= 1;
        data_ptr++;
        Seq_t_ptr += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        if (Jp_flg & 1)
        {
            *(LONG*)&((PARTS_W*)Seq_t_ptr)->Rot_x = ((LONG)(*data_ptr & 0xFFF0000) >> 16) | (((*data_ptr & 0xF0000000) >> 12) | ((data_ptr[1] & 0xFF) << 20));
            ((PARTS_W*)Seq_t_ptr)->Rot_z = (data_ptr[1] << 12) >> 20;
        }
        Jp_flg >>= 1;
        data_ptr++;
        Seq_t_ptr += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        if (Jp_flg & 1)
        {
            *(LONG*)&((PARTS_W*)Seq_t_ptr)->Rot_x = (*data_ptr >> 20) | ((data_ptr[1] & 0xFFF) << 16);
            ((PARTS_W*)Seq_t_ptr)->Rot_z = (data_ptr[1] & 0xFFF000) >> 12;
        }
        Jp_flg >>= 1;
        data_ptr++;
        Seq_t_ptr += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        data_ptr++;
        if (Jp_flg & 1)
        {
            *(LONG*)&((PARTS_W*)Seq_t_ptr)->Rot_x = (data_ptr[-1] >> 24) | ((*data_ptr & 0xF) << 8) | ((*data_ptr & 0xFFF0) << 12);
            ((PARTS_W*)Seq_t_ptr)->Rot_z = (*data_ptr & 0xFFF0000) >> 16;
        }
        Jp_flg >>= 1;
        Seq_t_ptr += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        data_ptr++;
        if (Jp_flg & 1)
        {
            *(LONG*)&((PARTS_W*)Seq_t_ptr)->Rot_x = (data_ptr[-1] >> 28) | ((*data_ptr & 0xFF) << 4) | ((*data_ptr & 0xFFF00) << 8);
            ((PARTS_W*)Seq_t_ptr)->Rot_z = *data_ptr >> 20;
        }
        Jp_flg >>= 1;
        data_ptr++;

        Seq_t_ptr += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }
    }

    Jp_flg = pJp->On_parts_flg;
    if (!hokan)
    {
        do
        {
            if (Jp_flg & 1)
            {
                *(LONG*)&pP_ptr1->Cdir_x = *(LONG*)&pP_ptr1->Rot_x;
                pP_ptr1->Cdir_z = pP_ptr1->Rot_z;
                RotMatrix((SVECTOR*)&pP_ptr1->Rot_x, (MATRIX*)pP_ptr1->M);
            }
            Jp_flg >>= 1;
            pP_ptr1++;
        } while (--j);
    }
    else
    {
        do
        {
            if (Jp_flg & 1)
            {
                *(LONG*)&pP_ptr1->Cdir_x &= 0x0FFF0FFF;
                pP_ptr1->Cdir_z &= 0xFFF;
                gte_lddp(Pos_y);
                gte_ldsv(&pP_ptr1->Cdir_x);
                ck  = pP_ptr1->Rot_x - pP_ptr1->Cdir_x + 0x800;
                ck1 = pP_ptr1->Rot_y - pP_ptr1->Cdir_y + 0x800;
                ck2 = pP_ptr1->Rot_z - pP_ptr1->Cdir_z + 0x800;
                if (ck > 0x1000)
                {
                    pP_ptr1->Rot_x += (ck & 0x8000) ? 0x1000 : -0x1000;
                }

                if (ck1 > 0x1000)
                {
                    pP_ptr1->Rot_y += (ck1 & 0x8000) ? 0x1000 : -0x1000;
                }

                if (ck2 > 0x1000)
                {
                    pP_ptr1->Rot_z += (ck2 & 0x8000) ? 0x1000 : -0x1000;
                }

                gte_gpf12_b();
                gte_lddp(0x1000 - Pos_y);
                gte_ldsv(&pP_ptr1->Rot_x);
                gte_gpl12();
                gte_stsv(&pP_ptr1->Cdir_x);
                RotMatrix((SVECTOR*)&pP_ptr1->Cdir_x, (MATRIX*)pP_ptr1->M);
            }
            Jp_flg >>= 1;
            pP_ptr1++;

            pJp->Hokan_flg--;
        } while (--j);
    }

    if (++pJp->Move_cnt >= f_num)
    {
        pJp->Move_cnt = 0;
        return 1;
    }

    return 0;
}

ULONG Joint_move2(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg)
{
    ULONG* seq_ptr; // sequence entry of the current frame
    ULONG f_num; // frame count of the move

    seq_ptr = (ULONG*)Seq_t_ptr + pEm->Move_no;
    f_num = *seq_ptr & 0xFFFF;
    if ((Late_flg & 0xFFFF0000) != 0)
    {
        pEm->pNow_seq = seq_ptr = (ULONG*)(Seq_t_ptr + (*seq_ptr >> 16)) + (LONG)(f_num - pEm->Move_cnt - 1);
    }
    else
    {
        pEm->pNow_seq = seq_ptr = (ULONG*)(Seq_t_ptr + (*seq_ptr >> 16)) + pEm->Move_cnt;
    }
    return J_seq2(Kan_t_ptr, Seq_t_ptr, seq_ptr, Late_flg);
}

// Parts are 0xAC bytes apart, so M advances with pP_ptr.
ULONG J_seq2(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg)
{
    ULONG TV0_old[3];    // Old_x/y/z save
    ULONG Pk_w; // low rotation bits carried into the root Rot_z
    ULONG Hk_flg; // interpolation frames remaining (Hokan_flg)
    ULONG Parts_cnt; // part count from the kan header
    ULONG Mv_frames; // frame count of the move
    // 12-bit field masks of the packed rotation words, kept live across the unpack loop
    UINT Mask_fff000;
    UINT Mask_fff00;
    UINT Mask_fff0000;
    register UINT* pRot_w; // cursor through the packed rotation words
    ENEMY_WORK* pEm; // enemy being animated (G.pEm)
    PARTS_W* pP_ptr;    // part whose matrix is blended; advances with pP_ptr
    register INT Parts_left; // parts left to unpack
    register INT Ipol_w; // scratch: scaled root Y, later the blend weight
    register INT Fr_w; // first word of the frame (root X and Y)
    UINT Cur_w; // word read ahead of pRot_w
    UINT Unk3_w; // top byte (Unk_03) of the packed word
    UINT Rot_xy8; // rotation X/Y of the last part of the pass
    UINT Pk_w_ld; // top byte (Unk_03) of the first packed word
    UINT Rot_xy; // rotation X/Y of the root part
    MATRIX M0; // previous rotation, the blend source
    SHORT* pRot_s; // pointer to Rot_z of the next part (one PARTS_W is 0x56 shorts)
    MATRIX M1; // new rotation, the blend target
    SHORT Rz_blk3; // Rot_z of the third part of the pass
    // the frame reserves 128 more bytes of locals above M1 here; never read
    volatile INT Rsv[32];

    pEm = G.pEm;
    pRot_w = (UINT*)(Kan_t_ptr + ((KAN_HEAD*)Kan_t_ptr)->Bone_ofs);
    pRot_w += (*(UINT*)&((KAN_HEAD*)Kan_t_ptr)->Parts_cnt >> 0x12) * (0xFFF & *pSeq_ptr);
    Fr_w = *(INT*)pRot_w;
    Ipol_w = Fr_w >> 0x10;
    Ipol_w *= (INT)pEm->Parts0_pos_y;
    pP_ptr = pEm->pSin_parts_ptr;
    Mv_frames = (UINT)*(USHORT*)((UINT)pEm->Move_no * 4 + Seq_t_ptr);
    pP_ptr->Pos_x = (SHORT)Fr_w;
    pP_ptr->Pos_y = Ipol_w >> 0xC;
    pP_ptr->Pos_z = (INT)((KAN_FRAME*)pRot_w)->Pos_z;
    Hk_flg = (UINT)pEm->Hokan_flg;
    Parts_cnt = (UINT)((KAN_HEAD*)Kan_t_ptr)->Parts_cnt;

    if (Hk_flg != 0)
    {
        Ipol_w = (Late_flg & 0xFFFF) * Hk_flg;
        TV0_old[0] = (INT)pP_ptr->Old_x;
        TV0_old[1] = (INT)pP_ptr->Old_y;
        TV0_old[2] = (INT)pP_ptr->Old_z;
        gte_ldIR0(0x1000 - Ipol_w);
        gte_ldlvl((VECTOR*)&pP_ptr->Pos_x);
        gte_gpf12();
        gte_ldIR0(Ipol_w);
        gte_ldlvl((VECTOR*)TV0_old);
        gte_gpl12();
        gte_stlvl((VECTOR*)&pP_ptr->Pos_x);
    }

    pP_ptr->Old_x = (SHORT)pP_ptr->Pos_x;
    pP_ptr->Old_y = (SHORT)pP_ptr->Pos_y;
    pP_ptr->Old_z = (SHORT)pP_ptr->Pos_z;

    // first part rotation from the KAN_FRAME Unk_0c word
    pRot_w += 3;
    Mask_fff000 = 0xFFF000;
    Mask_fff00 = 0xFFF00;
    Mask_fff0000 = 0xFFF0000;
    pRot_s = &pP_ptr[1].Rot_z;
    Rot_xy = (*pRot_w & 0xFFF) | (*pRot_w & Mask_fff000) << 4;
    *(UINT*)&pP_ptr->Rot_x = Rot_xy;
    Pk_w_ld = (UINT)((KAN_ROT_LANES*)pRot_w)->Unk_03;
    pRot_w = pRot_w + 1;
    Pk_w = Pk_w_ld;
    pP_ptr->Rot_z = (USHORT)(Pk_w | (*pRot_w & 0xF) << 8);

    /*
        unpacks 8 parts (9 words) per pass: pRot_w advances word by word and pRot_s by 0x56 shorts per part;
        Parts_left is counted down after every part.
    */
    Parts_left = Parts_cnt - 1;
    if (Parts_left != 0)
    {
        do
        {
            UINT Nxt_w; // word read ahead of pRot_w
            // the packed word of each part is a short-lived temporary of its own block (scratch registers are reused, not one variable)
            UINT Wd1; // packed word of part 1 in this pass
            UINT Wd2; // packed word of part 2 in this pass
            UINT Wd3; // packed word of part 3 in this pass
            UINT Wd4; // packed word of part 4 in this pass
            UINT Wd5; // packed word of part 5 in this pass
            UINT Wd6; // packed word of part 6 in this pass
            UINT Wd7; // packed word of part 7 in this pass
            UINT Wd8; // packed word of part 8 in this pass
            *(UINT*)(pRot_s - 2) = (*pRot_w & 0xFFF0) >> 4 | (*pRot_w & Mask_fff0000);
            Wd1 = *pRot_w++;
            *pRot_s = (USHORT)(Wd1 >> 0x1C) | (USHORT)(UCHAR)*pRot_w << 4;
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd2 = *pRot_w++;
            *(UINT*)(pRot_s - 2) = (Wd2 & Mask_fff00) >> 8 | (Wd2 & 0xFFF00000) >> 4;
            *pRot_s = (USHORT)*pRot_w & 0xFFF;
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd3 = *pRot_w++;
            *(UINT*)(pRot_s - 2) = (Wd3 & Mask_fff000) >> 0xC | ((0xFF000000 & Wd3) >> 8 | (*pRot_w & 0xF) << 0x18);
            Rz_blk3 = (SHORT)((*pRot_w & 0xFFF0) >> 4);
            *pRot_s = Rz_blk3;
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd4 = *pRot_w++;
            Cur_w = *pRot_w;
            *(UINT*)(pRot_s - 2) = (INT)(Wd4 & Mask_fff0000) >> 0x10 | ((Wd4 & 0xF0000000) >> 0xC |
                                    (UINT)(UCHAR)Cur_w << 0x14);
            *pRot_s = (USHORT)((*pRot_w & Mask_fff00) >> 8);
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd5 = *pRot_w++;
            *(UINT*)(pRot_s - 2) = Wd5 >> 0x14 | (0xFFF & *pRot_w) << 0x10;
            *pRot_s = (SHORT)((*pRot_w & Mask_fff000) >> 0xC);
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd6 = (UINT)((KAN_ROT_LANES*)pRot_w)->Unk_03;
            ++pRot_w;
            *(UINT*)(pRot_s - 2) = Wd6 | (*pRot_w & 0xF) << 8 | (*pRot_w & 0xFFF0) << 0xC;
            *pRot_s = (USHORT)((*pRot_w & Mask_fff0000) >> 0x10);
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd7 = *pRot_w++;
            *(UINT*)(pRot_s - 2) = Wd7 >> 0x1C | (*pRot_w & 0xFF) << 4 | (*pRot_w & Mask_fff00) << 8;
            *pRot_s = (USHORT)(*pRot_w++ >> 0x14);
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Rot_xy8 = (*pRot_w & 0xFFF) | (*pRot_w & Mask_fff000) << 4;
            *(UINT*)(pRot_s - 2) = Rot_xy8;
            Unk3_w = (UINT)((KAN_ROT_LANES*)pRot_w)->Unk_03;
            pRot_w++;
            Wd8 = Unk3_w;
            Nxt_w = *pRot_w;
            *pRot_s = (USHORT)(Wd8 | (0xF & Nxt_w) << 8);
            Parts_left -= 1;
            pRot_s = pRot_s + 0x56;
        } while (Parts_left != 0);
    }

    if (Hk_flg == 0)
    {
        do
        {
            RotMatrix((SVECTOR*)&pP_ptr->Rot_x, (MATRIX*)pP_ptr->M);
            MatrixNormal_2((MATRIX*)pP_ptr->M, (MATRIX*)pP_ptr->M);
            Parts_cnt--;
            pP_ptr++;
        } while (Parts_cnt != 0);
    }
    else
    {
        LONG Cp; // temporary for the word-by-word matrix copy
        pEm->Hokan_flg -= 1;
        do
        {
            // M0 = previous rotation: the 3x3 shorts plus pad are copied as five words through one temporary, not a MATRIX copy
            Cp = ((LONG*)pP_ptr->M)[0];
            ((LONG*)&M0)[0] = Cp;
            Cp = ((LONG*)pP_ptr->M)[1];
            ((LONG*)&M0)[1] = Cp;
            Cp = ((LONG*)pP_ptr->M)[2];
            ((LONG*)&M0)[2] = Cp;
            Cp = ((LONG*)pP_ptr->M)[3];
            ((LONG*)&M0)[3] = Cp;
            Cp = ((LONG*)pP_ptr->M)[4];
            ((LONG*)&M0)[4] = Cp;
            // M1 = new rotation for the same part
            RotMatrix((SVECTOR*)&pP_ptr->Rot_x, &M1);
            HMatrix(&M0, &M1, (MATRIX*)pP_ptr->M, 0xFFF - Ipol_w);
            pP_ptr++;
        } while (--Parts_cnt != 0);
    }

    {
        UCHAR cnt = pEm->Move_cnt + 1; // Move_cnt after the increment
        pEm->Move_cnt = cnt;
        if (Mv_frames <= cnt)
        {
            pEm->Move_cnt = 0;
            return 1;
        }
        return 0;
    }
}

ULONG Joint_move_skip(ENEMY_WORK* pEm, ULONG Seq_t_ptr)
{
    ULONG* seq_ptr; // sequence entry of the current frame
    ULONG f_num; // frame count of the move

    seq_ptr = (ULONG*)Seq_t_ptr + pEm->Move_no;
    f_num = *seq_ptr & 0xFFFF;
    pEm->pNow_seq = seq_ptr = (ULONG*)(Seq_t_ptr + (*seq_ptr >> 16)) + pEm->Move_cnt;

    if (++pEm->Move_cnt >= f_num)
    {
        pEm->Move_cnt = 0;
        return 1;
    }

    return 0;
}
