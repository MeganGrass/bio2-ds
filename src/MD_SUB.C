/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MD_SUB.C
 */

#include "PL\PL_BE.H"
#include "TYPES.H"
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "MD_SUB.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "ROOM.H"
#include "SLD.H"
#include "SUB.H"
#include "LIB\DIV_CK.H"
#include "PL\PL_ID.H"
#include "WEP\BOMB_TBL.H"
#include "MEM_MAP.H"

ULONG* m_pl_weapon_parts;  // mirrored weapon PARTS_W block
ULONG* m_pl_weapon_tmd;    // mirrored weapon TMD area
ULONG* m_pl_weapon_packet; // mirrored weapon packet area
ULONG* m_pl_w00_tmd;       // saved pTmd of mirror parts[11], never read
ULONG* m_pl_w00_packet;    // saved pPacket of mirror parts[11], never read
ULONG* m_pl_w00_tmd2;      // saved pTmd2 of mirror parts[11], never read
ULONG* m_pl_w00_packet2;   // saved pPacket2 of mirror parts[11], never read

ULONG PresetObjectGT3_neo(register MODEL_WORK* pMw, register ULONG* G_packet, register ULONG Flg)
{
    register ULONG* p;         // TMD header
    register ULONG Poly_num;   // polygons left to build
    register ULONG* pPrim_ptr; // uv word cursor
    register ULONG Late;       // Attribute bits 2-3 placed at the tpage rate bits of the u1 word
    POLY_GT3* gt3;             // packet cursor, two packets per polygon

    p = pMw->pTmd;
    pMw->pPacket = G_packet;
    gt3 = (POLY_GT3*)G_packet;
    Poly_num = ((TMD_MEM*)p)->n_poly;
    pPrim_ptr = (ULONG*)p[6];
    G_packet += Poly_num * 20;
    if (Flg == 0)
    {
        if (((ULONG)pPrim_ptr & 0xFF000000) == 0xFF000000)
        {
            memcpy16((ULONG*)gt3, (ULONG*)(((ULONG)pPrim_ptr & 0x00FFFFFF) | KSEG0_BASE), Poly_num * 0x50);
            return (ULONG)G_packet;
        }
        p[6] = ((ULONG)gt3 & 0x00FFFFFF) | 0xFF000000;
    }
    Late = (pMw->Attribute & 0xC) << 19;
    while (Poly_num-- != 0)
    {
        setPolyGT3(gt3);
        *(ULONG*)&gt3->r0 = 0x34808080;
        *(ULONG*)&gt3->u0 = pPrim_ptr[0];
        *(ULONG*)&gt3->r1 = 0x00808080;
        *(ULONG*)&gt3->u1 = pPrim_ptr[1] | Late;
        *(ULONG*)&gt3->r2 = 0x00808080;
        *(ULONG*)&gt3->u2 = pPrim_ptr[2];
        gt3[1] = gt3[0];
        gt3 += 2;
        do
        {
            pPrim_ptr += 3;
        } while (0);
    }
    return (ULONG)G_packet;
}

ULONG PresetObjectGT4_neo(register MODEL_WORK* pMw, register ULONG* G_packet, register ULONG Flg)
{
    register ULONG* p;         // TMD header
    register ULONG Poly_num;   // polygons left to build
    register ULONG* pPrim_ptr; // uv word cursor
    register ULONG Late;       // Attribute bits 2-3 placed at the tpage rate bits of the u1 word
    POLY_GT4* gt4;             // packet cursor, two packets per polygon

    p = pMw->pTmd2;
    pMw->pPacket2 = G_packet;
    gt4 = (POLY_GT4*)G_packet;
    Poly_num = ((TMD_MEM*)p)->n_poly;
    pPrim_ptr = (ULONG*)p[6];
    G_packet += Poly_num * 26;
    if (Flg == 0)
    {
        if (((ULONG)pPrim_ptr & 0xFF000000) == 0xFF000000)
        {
            memcpy16((ULONG*)gt4, (ULONG*)(((ULONG)pPrim_ptr & 0x00FFFFFF) | KSEG0_BASE), Poly_num * 0x68);
            return (ULONG)G_packet;
        }
        p[6] = ((ULONG)gt4 & 0x00FFFFFF) | 0xFF000000;
    }
    Late = (pMw->Attribute & 0xC) << 19;
    while (Poly_num-- != 0)
    {
        setPolyGT4(gt4);
        // the r0 word replaces the GT4 code from setPolyGT4 with the GT3 code 0x34
        *(ULONG*)&gt4->r0 = 0x34808080;
        *(ULONG*)&gt4->u0 = pPrim_ptr[0];
        *(ULONG*)&gt4->r1 = 0x00808080;
        *(ULONG*)&gt4->u1 = pPrim_ptr[1] | Late;
        *(ULONG*)&gt4->r2 = 0x00808080;
        *(ULONG*)&gt4->u2 = pPrim_ptr[2];
        *(ULONG*)&gt4->r3 = 0x00808080;
        *(ULONG*)&gt4->u3 = pPrim_ptr[3];
        gt4[1] = gt4[0];
        gt4 += 2;
        do
        {
            pPrim_ptr += 4;
        } while (0);
    }
    return (ULONG)G_packet;
}

VOID CompM(MATRIX* m0, MATRIX* m1, MATRIX* m2)
{
    SHORT* src;  // column of m1 loaded next
    SHORT* dst1; // column 1 of m2
    SHORT* dst2; // column 2 of m2
    LONG* v;     // m1->t, then m2->t

    gte_SetRotMatrix(m0);
    gte_SetTransMatrix(m0);

    gte_ldclmv(&m1->m[0][0]);
    gte_rtir();

    src = &m1->m[0][1];
    dst1 = &m2->m[0][1];

    gte_stclmv(&m2->m[0][0]);
    gte_ldclmv(src);
    gte_rtir();

    src = &m1->m[0][2];
    dst2 = &m2->m[0][2];

    gte_stclmv(dst1);
    gte_ldclmv(src);
    gte_rtir();

    v = m1->t;

    gte_stclmv(dst2);

    gte_ldlv0(v);

    gte_rt();

    v = m2->t;

    gte_stlvnl(v);
}

VOID mapModelingData(ULONG* pHead)
{
    ULONG nPoly;    // object count
    ULONG* pT_head; // object header cursor
    ULONG ad_head;  // address of the first header, added to each pointer

    nPoly = pHead[1];
    pT_head = pHead + 2;
    ad_head = (ULONG)pT_head;
    do
    {
        pT_head[0] += ad_head;
        pT_head[2] += ad_head;
        pT_head[4] += ad_head;
        pT_head[6] += ad_head;
        pT_head += 7;
    } while (--nPoly);
}

VOID MulLMatrix(MATRIX* lwm, MATRIX* klwm, MATRIX* nlm)
{
    MATRIX tmp; // transpose of lwm
    VECTOR vec; // klwm.t - lwm.t, then rotated into lwm space

    TransposeMatrix(lwm, &tmp);
    MulMatrix0(&tmp, klwm, nlm);
    vec.vx = klwm->t[0] - lwm->t[0];
    vec.vy = klwm->t[1] - lwm->t[1];
    vec.vz = klwm->t[2] - lwm->t[2];
    ApplyMatrixLV(&tmp, &vec, &vec);
    nlm->t[0] = vec.vx;
    nlm->t[1] = vec.vy;
    nlm->t[2] = vec.vz;
}

VOID SortGT3_lno(TMD_MEM* pT_head, POLY_GT3* bp, ULONG Cv, ULONG D0)
{
    SVECTOR* sp;   // vertex table
    SHORT* p_prim; // primitive cursor
    ULONG* ot;     // ordering table of the active buffer
    ULONG* tmp;    // ordering table slot
    SVECTOR* s1;   // second vertex of the next triangle
    SVECTOR* s2;   // third vertex of the next triangle
    SVECTOR* s3;   // first vertex of the next triangle
    LONG D2;       // NCLIP result, then the average Z

    sp = (SVECTOR*)pT_head->ver_top;
    p_prim = (SHORT*)pT_head->prim_top;

    ot = G.Ot1[G.Cbuf_id];
    ((UCHAR*)&Cv)[3] = 0x34 | (D0 << 1);
    D0 = pT_head->n_poly;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

Loop0:
    if (D0 == 0)
    {
        return;
    }

Loop1:
    gte_ldv3(s3, s1, s2);

    p_prim += 6;
    D0--;

    gte_rtpt_b();

    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    gte_nclip_b();

    s3 = sp + p_prim[1];

    gte_stopz(&D2);

    if (D2 < 0)
    {
        bp += 2;
        goto Loop0;
    }

    gte_avsz3_b();

    *(ULONG*)&bp->r0 = Cv;

    gte_stsxy3_gt3(bp);
    gte_stotz(&D2);

    if (D2 >= 0x2000)
    {
        D2 = 0x1FFF;
    }

    tmp = ot + (((ULONG)D2 >> 3) & 0x3FF);
    D2 = *tmp;
    *tmp = (ULONG)bp & 0xFFFFFF;
    *(ULONG*)bp = (D2 & 0xFFFFFF) | 0x9000000;

    bp += 2;
    if (D0)
    {
        goto Loop1;
    }
}

VOID SortGT4_lno(TMD_MEM* pT_head, POLY_GT4* bp, ULONG Cv, ULONG D0)
{
    SVECTOR* sp;   // vertex table
    SHORT* p_prim; // primitive cursor
    ULONG* ot;     // ordering table of the active buffer
    ULONG* tmp;    // ordering table slot
    LONG D2;       // NCLIP result, then the average Z
    SVECTOR* s0;   // fourth vertex of the quad being drawn
    SVECTOR* s1;   // second vertex of the next quad
    SVECTOR* s2;   // third vertex of the next quad
    SVECTOR* s3;   // first vertex of the next quad

    sp = (SVECTOR*)pT_head->ver_top;
    p_prim = (SHORT*)pT_head->prim_top;

    ot = G.Ot1[G.Cbuf_id];
    ((UCHAR*)&Cv)[3] = 0x3C | (D0 << 1);
    D0 = pT_head->n_poly;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

Loop0:
    if (D0 == 0)
    {
        return;
    }

Loop1:
    gte_ldv3(s3, s1, s2);

    p_prim += 8;
    D0--;

    gte_rtpt_b();

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    gte_nclip_b();

    s0 = sp + p_prim[-1];

    gte_stopz(&D2);

    if (D2 < 0)
    {
        bp += 2;
        goto Loop0;
    }

    gte_stsxy3_gt4(bp);

    gte_ldv0(s0);
    gte_rtps();

    *(ULONG*)&bp->r0 = Cv;

    gte_avsz4_b();

    gte_stsxy(&bp->x3);
    gte_stotz(&D2);

    if (D2 >= 0x2000)
    {
        D2 = 0x1FFF;
    }

    tmp = ot + (((ULONG)D2 >> 3) & 0x3FF);
    D2 = *tmp;
    *tmp = (ULONG)bp & 0xFFFFFF;
    *(ULONG*)bp = (D2 & 0xFFFFFF) | 0xC000000;

    bp += 2;
    if (D0)
    {
        goto Loop1;
    }
}

VOID Bomb_Parts_SortGT3(TMD_MEM* pT_head, POLY_GT3* pPacket, PARTS_W* pP_ptr)
{
    POLY_GT3* bp;  // packet cursor
    SVECTOR* sp;   // vertex table
    SVECTOR* np;   // normal table
    ULONG* p_prim; // primitive cursor (vertex index in bits 16-31, normal index in bits 0-15)
    ULONG* ot;     // ordering table of the active buffer
    ULONG* tmp;    // ordering table slot
    SVECTOR* s0;   // normal of the next polygon
    SVECTOR* s1;   // second vertex of the next triangle
    SVECTOR* s2;   // third vertex of the next triangle
    SVECTOR* s3;   // first vertex of the next triangle
    VECTOR* v;     // blast offset, aliases bbm1.t
    ULONG cnt0;    // polygons left
    LONG D2;       // blast distance, then the average Z
    LONG bomb;     // Bomb_tbl entry
    MATRIX bbm1;   // t = blast offset
    MATRIX bbm0;   // saved GTE rotation and translation
    ULONG Tb_cnt;  // frame count (Cnt0 bits 0-14)
    ULONG rgb;     // colour word with the GT3 code
    ULONG Tb_no;   // Bomb_tbl row (Cnt0 bit 15)

    bp = pPacket;
    sp = (SVECTOR*)pT_head->ver_top;
    np = (SVECTOR*)pT_head->nor_top;
    p_prim = pT_head->prim_top;
    cnt0 = pT_head->n_poly;
    ot = G.Ot1[G.Cbuf_id];

    Tb_cnt = ((PARTS_BOMB_FREE_WORK*)pP_ptr->Free)->Cnt0 & 0x7FFF;
    Tb_no = ((PARTS_BOMB_FREE_WORK*)pP_ptr->Free)->Cnt0 >> 15;

    s0 = &np[*p_prim & 0xFFFF];

    gte_ReadRotMatrix(&bbm0);

    v = (VECTOR*)bbm1.t;

    D2 = Bomb_tbl[Tb_no][Tb_cnt];
    v->vx = (s0->vx >> 10) * D2;
    v->vy = (s0->vy >> 10) * D2;
    v->vz = (s0->vz >> 10) * D2;

    gte_ldlv0(v);

    rgb = pP_ptr->Poly_rgb;
    rgb &= 0xFFFFFF;
    rgb |= 0x34000000;

    gte_rt_b();

    s3 = &sp[p_prim[0] >> 16];
    s1 = &sp[p_prim[1] >> 16];
    s2 = &sp[p_prim[2] >> 16];

    while (cnt0 != 0)
    {
        gte_stlvnl(v);

        gte_SetTransMatrix(&bbm1);

        gte_ldv3(s3, s1, s2);

        p_prim += 3;
        cnt0--;

        gte_rtpt_b();

        s3 = &sp[p_prim[0] >> 16];
        s1 = &sp[p_prim[1] >> 16];
        s2 = &sp[p_prim[2] >> 16];

        s0 = &np[*p_prim & 0xFFFF];

        gte_avsz3_b();

        *(ULONG*)&bp->r0 = rgb;
        *(ULONG*)&bp->r1 = rgb;
        *(ULONG*)&bp->r2 = rgb;

        gte_stsxy3_gt3(bp);
        gte_stotz(&D2);

        gte_SetTransMatrix(&bbm0);

        bomb = Bomb_tbl[Tb_no][Tb_cnt];
        v->vx = (s0->vx >> 10) * bomb;
        v->vy = (s0->vy >> 10) * bomb;
        v->vz = (s0->vz >> 10) * bomb;

        gte_ldlv0(v);
        gte_rt();

        if (D2 > 0x1FFF)
        {
            D2 = 0x1FFF;
        }

        tmp = ot + (((ULONG)D2 >> 3) & 0x3FF);
        D2 = *tmp;
        *tmp = (ULONG)bp & 0x00FFFFFF;
        bp->tag = (D2 & 0x00FFFFFF) | 0x09000000;
        bp += 2;
    }
}

VOID Bomb_Parts_SortGT4(TMD_MEM* pT_head, POLY_GT4* pPacket, PARTS_W* pP_ptr)
{
    POLY_GT4* bp;  // packet cursor
    SVECTOR* sp;   // vertex table
    SVECTOR* np;   // normal table
    ULONG* p_prim; // primitive cursor (vertex index in bits 16-31, normal index in bits 0-15)
    ULONG* ot;     // ordering table of the active buffer
    ULONG* tmp;    // ordering table slot
    ULONG cnt0;    // polygons left
    LONG D2;       // average Z
    LONG bomb;     // Bomb_tbl entry
    SVECTOR* s0;   // normal of the next polygon, then the fourth vertex
    SVECTOR* s1;   // second vertex of the next quad
    SVECTOR* s2;   // third vertex of the next quad
    SVECTOR* s3;   // first vertex of the next quad
    VECTOR* v;     // blast offset, aliases bbm1.t
    MATRIX bbm0;   // saved GTE rotation and translation
    MATRIX bbm1;   // t = blast offset
    LONG Tb_cnt;   // frame count (Cnt0 bits 0-14)
    ULONG rgb;     // colour word with the GT4 code
    ULONG Tb_no;   // Bomb_tbl row (Cnt0 bit 15)

    bp = pPacket;
    sp = (SVECTOR*)pT_head->ver_top;
    np = (SVECTOR*)pT_head->nor_top;
    p_prim = pT_head->prim_top;
    cnt0 = pT_head->n_poly;
    ot = G.Ot1[G.Cbuf_id];
    Tb_cnt = ((PARTS_BOMB_FREE_WORK*)pP_ptr->Free)->Cnt0 & 0x7FFF;
    Tb_no = ((PARTS_BOMB_FREE_WORK*)pP_ptr->Free)->Cnt0 >> 15;

    gte_ReadRotMatrix(&bbm0);
    v = (VECTOR*)bbm1.t;

    s0 = np + (*p_prim & 0xFFFF);

    bomb = Bomb_tbl[Tb_no][Tb_cnt];
    v->vx = (s0->vx >> 10) * bomb;
    v->vy = (s0->vy >> 10) * bomb;
    v->vz = (s0->vz >> 10) * bomb;

    gte_ldlv0(v);

    rgb = pP_ptr->Poly_rgb;
    rgb &= 0x00FFFFFF;
    rgb |= 0x3C000000;

    gte_rt_b();

    s3 = sp + (p_prim[0] >> 16);
    s1 = sp + (p_prim[1] >> 16);
    s2 = sp + (p_prim[2] >> 16);

    while (cnt0 != 0)
    {
        gte_stlvnl(v);
        gte_SetTransMatrix(&bbm1);
        gte_ldv3(s3, s1, s2);
        cnt0--;
        p_prim += 4;
        gte_rtpt_b();
        s3 = sp + (p_prim[0] >> 16);
        s1 = sp + (p_prim[1] >> 16);
        s2 = sp + (p_prim[2] >> 16);
        s0 = sp + (p_prim[-1] >> 16);
        gte_stsxy3_gt4(bp);
        gte_ldv0(s0);
        gte_rtps();
        *(ULONG*)&bp->r0 = rgb;
        *(ULONG*)&bp->r1 = rgb;
        *(ULONG*)&bp->r2 = rgb;
        *(ULONG*)&bp->r3 = rgb;
        gte_avsz4_b();
        gte_stsxy(&bp->x3);
        gte_stotz(&D2);
        s0 = np + (*p_prim & 0xFFFF);
        gte_SetTransMatrix(&bbm0);
        bomb = Bomb_tbl[Tb_no][Tb_cnt];
        v->vx = (s0->vx >> 10) * bomb;
        v->vy = (s0->vy >> 10) * bomb;
        v->vz = (s0->vz >> 10) * bomb;
        gte_ldlv0(v);
        gte_rt();
        if (D2 > 0x1FFF)
        {
            D2 = 0x1FFF;
        }
        tmp = ot + (((ULONG)D2 >> 3) & 0x3FF);
        D2 = *tmp;
        *tmp = (ULONG)bp & 0x00FFFFFF;
        bp->tag = (D2 & 0x00FFFFFF) | 0x0C000000;
        bp += 2;
    }
}

VOID Ryu_Parts_SortGT3(TMD_MEM* pT_head, POLY_GT3* bp, PARTS_W* pP_ptr, ULONG D0)
{
    SVECTOR* sp;   // vertex table
    SHORT* p_prim; // primitive cursor (vertex and normal indices)
    ULONG* ot;     // ordering table of the active buffer
    ULONG* tmp;    // ordering table slot
    SVECTOR* s0;   // first normal
    SVECTOR* s1;   // second normal, then second vertex
    SVECTOR* s2;   // third normal, then third vertex
    SVECTOR* s3;   // first vertex
    LONG D2;       // average Z
    LONG D3;       // NCLIP result, negative = back-facing
    ULONG rgb;     // colour word with the GT3 code
    VECTOR vv;     // vertical offset of vertex 0
    VECTOR* v;     // aliases bbm1.t
    MATRIX bbm0;   // saved GTE rotation and translation
    MATRIX bbm1;   // t = transformed vv
    LONG Y;        // part world Y
    LONG T;        // Gt3_y
    LONG g;        // ground height of the current enemy

    g = G.pEm->Ground;

    vv.vx = 0;
    T = ((PARTS_RYU_FREE_WORK*)pP_ptr->Free)->Gt3_y;
    vv.vy = T;
    vv.vz = 0;
    gte_ReadRotMatrix(&bbm0);
    v = (VECTOR*)bbm1.t;

    Y = pP_ptr->Workm.t[1];

    sp = (SVECTOR*)pT_head->ver_top;
    p_prim = (SHORT*)pT_head->prim_top;

    ot = G.Ot1[G.Cbuf_id];

    D0 = pT_head->n_poly;

    rgb = pP_ptr->Poly_rgb;
    rgb &= 0xFFFFFF;
    rgb |= 0x34000000;

    gte_ldrgb(&rgb);

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

Loop0:
    if (D0 == 0)
    {
        return;
    }

Loop1:
    gte_ldv3(s3, s1, s2);

    p_prim += 6;
    D0--;

    gte_rtpt_b();

    s0 = (SVECTOR*)pT_head->nor_top + p_prim[-6];
    s1 = (SVECTOR*)pT_head->nor_top + p_prim[-4];
    s2 = (SVECTOR*)pT_head->nor_top + p_prim[-2];

    gte_nclip_b();

    gte_stopz(&D3);

    gte_avsz3();
    gte_stsxy3_gt3(bp);
    gte_stotz(&D2);

    gte_ldv3(s0, s1, s2);
    gte_ncct();

    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    if (D2 >= 0x2000)
    {
        D2 = 0x1FFF;
    }

    tmp = ot + (((ULONG)D2 >> 3) & 0x3FF);
    D2 = *tmp;
    *tmp = (ULONG)bp & 0xFFFFFF;
    *(ULONG*)bp = (D2 & 0xFFFFFF) | 0x9000000;
    bp += 2;

    gte_strgb3_gt3(bp - 2);

    if (D3 < 0)
    {
        s3 = sp + p_prim[1];
        goto Loop0;
    }

    vv.vy = T;
    if (g < Y + s3->vy + T)
    {
        vv.vy = -Y - s3->vy + g;
    }

    gte_SetRotMatrix(&GsWSMATRIX);
    gte_ldlv0(&vv);
    gte_rt();
    gte_stlvnl(v);
    gte_SetTransMatrix(&bbm1);
    gte_ldv0(s3);
    gte_rtps();
    s3 = sp + p_prim[1];
    gte_stsxy(&(bp - 2)->x0);
    gte_SetRotMatrix(&bbm0);
    gte_SetTransMatrix(&bbm0);

    if (D0)
    {
        goto Loop1;
    }
}

VOID Ryu_Parts_SortGT4(TMD_MEM* pT_head, POLY_GT4* bp, PARTS_W* pP_ptr, ULONG D0)
{
    SVECTOR* sp;   // vertex table
    SHORT* p_prim; // primitive cursor (vertex and normal indices)
    ULONG* ot;     // ordering table of the active buffer
    ULONG* tmp;    // ordering table slot
    LONG D2;       // average Z
    LONG D3;       // NCLIP result, negative = back-facing
    SVECTOR* s0;   // fourth vertex, then the fourth and first normals
    SVECTOR* s1;   // second normal, then second vertex
    SVECTOR* s2;   // third normal, then third vertex
    SVECTOR* s3;   // first vertex
    ULONG rgb;     // colour word with the GT4 code
    VECTOR vv;     // vertical offset of vertex 0
    VECTOR* v;     // aliases bbm1.t
    MATRIX bbm0;   // saved GTE rotation and translation
    MATRIX bbm1;   // t = transformed vv
    LONG Y;        // part world Y
    LONG T;        // Gt4_y
    LONG g;        // ground height of the current enemy

    g = G.pEm->Ground;

    vv.vx = 0;
    T = ((PARTS_RYU_FREE_WORK*)pP_ptr->Free)->Gt4_y;
    vv.vy = T;
    vv.vz = 0;
    gte_ReadRotMatrix(&bbm0);
    v = (VECTOR*)bbm1.t;
    Y = pP_ptr->Workm.t[1];

    sp = (SVECTOR*)pT_head->ver_top;
    p_prim = (SHORT*)pT_head->prim_top;

    ot = G.Ot1[G.Cbuf_id];
    D0 = pT_head->n_poly;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    rgb = pP_ptr->Poly_rgb;
    rgb &= 0xFFFFFF;
    rgb |= 0x3C000000;

    gte_ldrgb(&rgb);

Loop0:
    if (D0 == 0)
    {
        return;
    }

Loop1:
    gte_ldv3(s3, s1, s2);

    p_prim += 8;
    D0--;

    gte_rtpt_b();

    s0 = sp + p_prim[-1];

    gte_nclip_b();

    gte_stopz(&D3);

    gte_stsxy3_gt4(bp);

    gte_ldv0(s0);
    gte_rtps();

    s0 = (SVECTOR*)pT_head->nor_top + p_prim[-2];

    gte_ldv0(s0);
    gte_nccs();

    s0 = (SVECTOR*)pT_head->nor_top + p_prim[-8];
    s1 = (SVECTOR*)pT_head->nor_top + p_prim[-6];
    s2 = (SVECTOR*)pT_head->nor_top + p_prim[-4];

    gte_avsz4_b();

    gte_stsxy(&bp->x3);
    gte_strgb(&bp->r3);
    gte_stotz(&D2);

    gte_ldv3(s0, s1, s2);
    gte_ncct();

    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    if (D2 >= 0x2000)
    {
        D2 = 0x1FFF;
    }

    tmp = ot + (((ULONG)D2 >> 3) & 0x3FF);
    D2 = *tmp;
    *tmp = (ULONG)bp & 0xFFFFFF;
    *(ULONG*)bp = (D2 & 0xFFFFFF) | 0xC000000;
    bp += 2;

    gte_strgb3_gt4(bp - 2);

    if (D3 < 0)
    {
        s3 = sp + p_prim[1];
        goto Loop0;
    }

    vv.vy = T;
    if (g < Y + s3->vy + T)
    {
        vv.vy = -Y - s3->vy + g;
    }

    gte_SetRotMatrix(&GsWSMATRIX);
    gte_ldlv0(&vv);
    gte_rt();
    gte_stlvnl(v);
    gte_SetTransMatrix(&bbm1);
    gte_ldv0(s3);
    gte_rtps();
    s3 = sp + p_prim[1];
    gte_stsxy(&(bp - 2)->x0);
    gte_SetRotMatrix(&bbm0);
    gte_SetTransMatrix(&bbm0);

    if (D0)
    {
        goto Loop1;
    }
}

VOID mirror_TMD_GT3(ULONG* tmd_top)
{
    ULONG n;    // polygons left
    ULONG tmp;  // swap temporary
    ULONG* p_v; // first swapped word of each record

    p_v = ((TMD_MEM*)tmd_top)->prim_top;
    p_v += 1;
    n = ((TMD_MEM*)tmd_top)->n_poly;
    while (n-- != 0)
    {
        tmp = p_v[0];
        p_v[0] = p_v[1];
        p_v[1] = tmp;
        p_v += 3;
    }
}

VOID mirror_PACKET_GT3(ULONG* tmd_top, POLY_GT3* p_top)
{
    ULONG n;       // packets left (two per polygon)
    ULONG tmp;     // swap temporary
    POLY_GT3* gt3; // packet cursor

    n = ((TMD_MEM*)tmd_top)->n_poly * 2;
    gt3 = p_top;
    while (n-- != 0)
    {
        tmp = *(USHORT*)&gt3->u1;
        *(USHORT*)&gt3->u1 = *(USHORT*)&gt3->u2;
        *(USHORT*)&gt3->u2 = (USHORT)tmp;
        gt3++;
    }
}

VOID mirror_TMD_GT4(ULONG* tmd_top)
{
    ULONG n;    // polygons left
    ULONG tmp;  // swap temporary
    ULONG* p_v; // first swapped word of each record

    p_v = ((TMD_MEM*)tmd_top)->prim_top;
    p_v += 1;
    n = ((TMD_MEM*)tmd_top)->n_poly;
    while (n-- != 0)
    {
        tmp = p_v[0];
        p_v[0] = p_v[1];
        p_v[1] = tmp;
        p_v += 4;
    }
}

VOID mirror_PACKET_GT4(ULONG* tmd_top, POLY_GT4* p_top)
{
    ULONG n;       // packet count (two per polygon)
    ULONG cnt;     // 16-bit down-counter, one behind n
    ULONG old;     // cnt before the decrement
    USHORT tmp;    // swap temporary
    POLY_GT4* gt4; // packet cursor

    n = ((TMD_MEM*)tmd_top)->n_poly * 2;
    cnt = n - 1;
    // n is even: 0xFFFE tests the 16-bit count
    if ((n & 0xFFFE) != 0)
    {
        gt4 = p_top;
        do
        {
            old = cnt;
            cnt += 0xFFFF;
            tmp = *(USHORT*)&gt4->u1;
            *(USHORT*)&gt4->u1 = *(USHORT*)&gt4->u2;
            *(USHORT*)&gt4->u2 = tmp;
            gt4++;
        } while ((USHORT)old != 0);
    }
}

ULONG Mirror_model_cp(ENEMY_WORK* pEm, ULONG Mem)
{
    PARTS_W* pP_ptr; // original part array
    PARTS_W* pM_ptr; // mirrored part array
    PARTS_W* pTmp;   // saved pEm->pSin_parts_ptr
    LONG parts_num;  // part countdown, relocation pass
    LONG i;          // part countdown, packet pass
    LONG byte;       // bytes copied, then the pointer shift from original to copy
    LONG off0;       // shift applied to the copied prim_top pointers
    ULONG prim_end;  // end of the original TMD header block

    pEm->pM_char_ptr = (ULONG*)Mem;
    pM_ptr = (PARTS_W*)Mem;
    pP_ptr = pEm->pSin_parts_ptr;

    parts_num = i = pEm->Parts_num;

    Mem += parts_num * sizeof(PARTS_W);

    if (pEm->Id < PLD_COUNT)
    {
        m_pl_weapon_parts = (ULONG*)Mem;
        Mem += 0xD70;
    }

    Memcpy(pM_ptr, pP_ptr, parts_num * sizeof(PARTS_W));

    // copy the TMD header block, then the primitive data
    byte = (LONG)((TMD_MEM*)pP_ptr->pTmd)->ver_top - (LONG)pP_ptr->pTmd;

    pM_ptr->pTmd = (ULONG*)Mem;
    Memcpy((VOID*)Mem, pP_ptr->pTmd, byte);
    Mem += byte;

    prim_end = 0xC + (ULONG)((TMD_MEM*)pP_ptr->pTmd)->prim_top;
    byte = pEm->pTmd[-3] - (prim_end - (ULONG)pEm->pTmd);

    Memcpy((VOID*)Mem, ((TMD_MEM*)pP_ptr->pTmd)->prim_top, byte);
    Mem += byte;

    // relocate every part's TMD pointers into the copy
    byte = (LONG)pM_ptr->pTmd - (LONG)pP_ptr->pTmd;

    off0 = byte - ((LONG)((TMD_MEM*)pP_ptr->pTmd)->prim_top - (LONG)((TMD_MEM*)pP_ptr->pTmd)->ver_top);

    do
    {
        pM_ptr->pTmd = pP_ptr->pTmd + (byte >> 2);
        pM_ptr->pTmd2 = pP_ptr->pTmd2 + (byte >> 2);

        *(LONG*)&((TMD_MEM*)pM_ptr->pTmd)->prim_top += off0;
        *(LONG*)&((TMD_MEM*)pM_ptr->pTmd2)->prim_top += off0;

        mirror_TMD_GT3(pM_ptr->pTmd);
        mirror_TMD_GT4(pM_ptr->pTmd2);

        pP_ptr++;
        pM_ptr++;
    } while (--parts_num);

    // build the copy's packets, then restore the original model
    pM_ptr = (PARTS_W*)pEm->pM_char_ptr;
    pP_ptr = pEm->pSin_parts_ptr;

    pEm->pTmd = pM_ptr->pTmd;
    pTmp = pEm->pSin_parts_ptr;
    pEm->pSin_parts_ptr = (PARTS_W*)pEm->pM_char_ptr;

    Mem = PartsWork_link(pEm, Mem, pEm->pKan_t_ptr, 0);

    pEm->pSin_parts_ptr = pTmp;
    pEm->pTmd = pP_ptr->pTmd;

    do
    {
        mirror_PACKET_GT3(pM_ptr->pTmd, (POLY_GT3*)pM_ptr->pPacket);
        mirror_PACKET_GT4(pM_ptr->pTmd2, (POLY_GT4*)pM_ptr->pPacket2);

        pM_ptr->Poly_rgb = 0x807878;

        pM_ptr++;
    } while (--i);

    return Mem;
}

ULONG Init_mirror_weapon(ENEMY_WORK* pEm, ULONG Mem)
{
    PARTS_W* pM_ptr; // mirrored part array

    pM_ptr = (PARTS_W*)pEm->pM_char_ptr;
    m_pl_weapon_tmd = (ULONG*)Mem;
    Mem += 0x3000;
    m_pl_weapon_packet = (ULONG*)Mem;
    m_pl_w00_tmd = pM_ptr[11].pTmd;
    m_pl_w00_packet = pM_ptr[11].pPacket;
    m_pl_w00_tmd2 = pM_ptr[11].pTmd2;
    m_pl_w00_packet2 = pM_ptr[11].pPacket2;
    return Mem + 0x2200;
}

VOID Mirror_weapon_cp(ENEMY_WORK* pEm)
{
    LONG parts_num;  // weapon part countdown, relocation pass
    LONG i;          // weapon part countdown, packet pass
    LONG Weapon_num; // index of the first weapon part
    ULONG byte;      // bytes copied, then the pointer shift from original to copy
    ULONG off0;      // shift applied to the copied prim_top pointers
    ULONG Mem;       // allocation cursor in the weapon areas
    PARTS_W* pP_ptr; // original weapon part
    PARTS_W* pM_ptr; // mirrored weapon part

    pM_ptr = (PARTS_W*)m_pl_weapon_parts;
    pP_ptr = pEm->pSin_parts_ptr + 11;

    Mem = (ULONG)m_pl_weapon_tmd;

    byte = (LONG)((TMD_MEM*)pP_ptr->pTmd)->ver_top - (LONG)pP_ptr->pTmd;

    pM_ptr->pTmd = (ULONG*)Mem;
    Memcpy((VOID*)Mem, pP_ptr->pTmd, byte);
    Mem += byte;

    byte = pP_ptr->pTmd[-3] - ((LONG)((TMD_MEM*)pP_ptr->pTmd)->prim_top - (LONG)&pP_ptr->pTmd[-3]);
    Memcpy((VOID*)Mem, ((TMD_MEM*)pP_ptr->pTmd)->prim_top, byte);

    byte = (LONG)pM_ptr->pTmd - (LONG)pP_ptr->pTmd;
    off0 = byte - ((LONG)((TMD_MEM*)pP_ptr->pTmd)->prim_top - (LONG)((TMD_MEM*)pP_ptr->pTmd)->ver_top);

    parts_num = i = pP_ptr->pTmd[-1] >> 1;

    Weapon_num = pEm->Parts_num - i;

    pM_ptr = (PARTS_W*)m_pl_weapon_parts;
    pP_ptr = pEm->pSin_parts_ptr + Weapon_num;

    do
    {
        pM_ptr->pTmd = pP_ptr->pTmd + (byte >> 2);
        pM_ptr->pTmd2 = pP_ptr->pTmd2 + (byte >> 2);

        *(LONG*)&((TMD_MEM*)pM_ptr->pTmd)->prim_top += off0;
        *(LONG*)&((TMD_MEM*)pM_ptr->pTmd2)->prim_top += off0;

        pM_ptr->pSuper = pP_ptr->pSuper;
        pM_ptr->pOya_parts = pP_ptr->pOya_parts;

        mirror_TMD_GT3(pM_ptr->pTmd);
        mirror_TMD_GT4(pM_ptr->pTmd2);

        pP_ptr++;
        pM_ptr++;
    } while (--parts_num);

    pM_ptr = (PARTS_W*)m_pl_weapon_parts;

    Mem = (ULONG)m_pl_weapon_packet;

    do
    {
        Mem = PresetObjectGT3_neo((MODEL_WORK*)&pM_ptr->Attribute, (ULONG*)Mem, 0);

        Mem = PresetObjectGT4_neo((MODEL_WORK*)&pM_ptr->Attribute, (ULONG*)Mem, 0);

        mirror_PACKET_GT3(pM_ptr->pTmd, (POLY_GT3*)pM_ptr->pPacket);
        mirror_PACKET_GT4(pM_ptr->pTmd2, (POLY_GT4*)pM_ptr->pPacket2);

        pM_ptr->Poly_rgb = 0xF0A0A0;

        pM_ptr++;
    } while (--i);

    pM_ptr = (PARTS_W*)pEm->pM_char_ptr + 11;
    pP_ptr = (PARTS_W*)m_pl_weapon_parts;

    pM_ptr->pTmd = pP_ptr->pTmd;
    pM_ptr->pTmd2 = pP_ptr->pTmd2;
    pM_ptr->pPacket = pP_ptr->pPacket;
    pM_ptr->pPacket2 = pP_ptr->pPacket2;
}

VOID Parts_work_cp(ENEMY_WORK* pEm)
{
    ULONG p_num;     // parts left
    PARTS_W* pP_ptr; // original part
    PARTS_W* pM_ptr; // mirrored part

    pP_ptr = pEm->pSin_parts_ptr;
    pM_ptr = (PARTS_W*)pEm->pM_char_ptr;
    p_num = pEm->Parts_num;
    do
    {
        pM_ptr->Be_flg = pP_ptr->Be_flg;
        *(MATRIX*)&pM_ptr->M[0][0] = *(MATRIX*)&pP_ptr->M[0][0]; // M, pad and Pos_x/y/z as one MATRIX
        pM_ptr->Workm = pP_ptr->Workm;
        pM_ptr->pSuper = pP_ptr->pSuper;
        pM_ptr->pOya_parts = pP_ptr->pOya_parts;
        pM_ptr->Timer0 = pP_ptr->Timer0;
        pM_ptr->Timer1 = pP_ptr->Timer1;
        pM_ptr->Timer2 = pP_ptr->Timer2;
        pM_ptr->Timer3 = pP_ptr->Timer3;
        *(SVECTOR*)&pM_ptr->Size_x = *(SVECTOR*)&pP_ptr->Size_x; // Size_x/y/z and dummy03 as one SVECTOR
        *(SVECTOR*)&pM_ptr->Rot_x = *(SVECTOR*)&pP_ptr->Rot_x;   // Rot_x/y/z and Sabun_cnt0 as one SVECTOR
        *(SVECTOR*)&pM_ptr->Cdir_x = *(SVECTOR*)&pP_ptr->Cdir_x; // Cdir_x/y/z and dummy01 as one SVECTOR
        *(SVECTOR*)&pM_ptr->Old_x = *(SVECTOR*)&pP_ptr->Old_x;   // Old_x/y/z and Old_x2 as one SVECTOR
        ((ULONG*)pM_ptr->Free)[0] = ((ULONG*)pP_ptr->Free)[0];   // Free[0..9] as five words
        ((ULONG*)pM_ptr->Free)[1] = ((ULONG*)pP_ptr->Free)[1];
        ((ULONG*)pM_ptr->Free)[2] = ((ULONG*)pP_ptr->Free)[2];
        ((ULONG*)pM_ptr->Free)[3] = ((ULONG*)pP_ptr->Free)[3];
        ((ULONG*)pM_ptr->Free)[4] = ((ULONG*)pP_ptr->Free)[4];
        pP_ptr++;
        p_num--;
        pM_ptr++;
    } while (p_num != 0);
}

VOID Mirror_view(RCUT* pV0, RCUT* pV1, UCHAR flg, SHORT mxz)
{
    *pV1 = *pV0;
    if (flg == 1)
    {
        pV1->View_p[0] = pV0->View_p[0] + (mxz - pV0->View_p[0]) * 2;
        pV1->View_r[0] = pV0->View_r[0] + (mxz - pV0->View_r[0]) * 2;
    }
    else if (flg == 0)
    {
        pV1->View_p[2] = pV0->View_p[2] + (mxz - pV0->View_p[2]) * 2;
        pV1->View_r[2] = pV0->View_r[2] + (mxz - pV0->View_r[2]) * 2;
    }
    else
    {
        pV1->View_p[1] = pV0->View_p[1] + (mxz - pV0->View_p[1]) * 2;
        pV1->View_r[1] = pV0->View_r[1] + (mxz - pV0->View_r[1]) * 2;
    }
}

ULONG Mirror_in_view(RCUT* pV0, UCHAR flg, VECTOR* pos)
{
    ULONG ck;  // (flg & 0x7F) * 8, byte offset of the axis coordinates
    ULONG ret; // 1 if visible
    LONG D5;   // coordinate where the sight line crosses the mirror plane
    LONG Dp;   // signed distance of the point from the plane
    LONG Dv;   // signed distance of the camera from the plane

    ck = (flg << 3) & 0x3F8;
    Dp = *(LONG*)((UCHAR*)pos - ck + 8) - G.Mirror_pos;
    Dv = *(LONG*)((UCHAR*)pV0 - ck + 12) - G.Mirror_pos;
    if ((Dp ^ Dv) < 0)
    {
        ret = 0;
    }
    else
    {
        DIV_S(D5, ((&pos->vx)[ck >> 2] - *(LONG*)((UCHAR*)pV0->View_p + ck)) * Dv, Dp + Dv);
        D5 += *(LONG*)((UCHAR*)pV0->View_p + ck);
        ret = (ULONG)(D5 - G.Mirror_min) < (ULONG)(G.Mirror_max - G.Mirror_min);
    }
    return ret;
}

VOID Mirror_trans(ENEMY_WORK* pEm)
{
    MATRIX m;             // unused; reserves a stack slot
    MATRIX T_Wsmatrix;    // saved GsWSMATRIX
    PARTS_W* pTmp;        // saved pEm->pSin_parts_ptr
    RCUT M_cut;           // unused; reserves a stack slot
    register ULONG* pMch; // mirrored part array
    register MATRIX* pWs; // alias for GsWSMATRIX

    if (G.Mirror_flg != 2 && (UCHAR)Mirror_in_view(&G.pRoom->pRcut[G.SaveData.Cut_no], G.Mirror_flg, (VECTOR*)&pEm->Pos_x) == 0)
    {
        return;
    }
    Parts_work_cp(pEm);
    pTmp = pEm->pSin_parts_ptr;
    pMch = pEm->pM_char_ptr;
    pEm->pSin_parts_ptr = (PARTS_W*)pMch;
    pWs = &GsWSMATRIX;
    T_Wsmatrix = *pWs;
    *pWs = GsMWSMATRIX;
    Mirror_parts_view_ck(pEm);
    Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, (VECTOR*)&pEm->Pos_x);
    *pWs = T_Wsmatrix;
    pEm->pSin_parts_ptr = pTmp;
}

VOID Mirror_parts_view_ck(ENEMY_WORK* pEm)
{
    PARTS_W* pM_ptr; // mirrored part
    ULONG p_num;     // parts left
    UCHAR flg;       // mirror axis
    RCUT* pRcut;     // current camera cut

    pM_ptr = (PARTS_W*)pEm->pM_char_ptr;
    p_num = pEm->Parts_num;
    flg = G.Mirror_flg;
    pRcut = &G.pRoom->pRcut[G.SaveData.Cut_no];
    do
    {
        if (pM_ptr->Be_flg & 0x8000)
        {
            pM_ptr->Be_flg &= ~0x4000;
            if ((UCHAR)Mirror_in_view(pRcut, flg, (VECTOR*)pM_ptr->Workm.t) == 0)
            {
                pM_ptr->Be_flg |= 0x4000;
            }
        }
        p_num--;
        pM_ptr++;
    } while (p_num != 0);
}

VOID Mirror_matrix_set(VOID)
{
    MATRIX m;          // axis flip
    MATRIX T_Wsmatrix; // saved GsWSMATRIX
    RCUT M_cut;        // camera cut reflected on the mirror plane

    Mirror_view(&G.pRoom->pRcut[G.SaveData.Cut_no], &M_cut, G.Mirror_flg, G.Mirror_pos);
    T_Wsmatrix = GsWSMATRIX;
    Set_view(M_cut.View_p, M_cut.View_r);
    m = GsIDMATRIX;
    if (G.Mirror_flg != 2)
    {
        m.m[0][0] *= -1;
    }
    else
    {
        m.m[1][1] *= -1;
    }
    CompM(&m, &GsWSMATRIX, &GsMWSMATRIX);
    GsWSMATRIX = T_Wsmatrix;
}

VOID Late_set(MODEL_WORK* pMw, USHORT Late)
{
    POLY_GT3* gt3; // triangle packet cursor
    POLY_GT4* gt4; // quad packet cursor
    ULONG i;

    gt3 = (POLY_GT3*)pMw->pPacket;
    gt4 = (POLY_GT4*)pMw->pPacket2;
    i = ((TMD_MEM*)pMw->pTmd)->n_poly * 2;
    while (i-- != 0)
    {
        gt3->tpage = (gt3->tpage & 0xFF9F) | Late << 5;
        gt3++;
    }
    i = ((TMD_MEM*)pMw->pTmd2)->n_poly * 2;
    while (i-- != 0)
    {
        gt4->tpage = (gt4->tpage & 0xFF9F) | Late << 5;
        gt4++;
    }
}
