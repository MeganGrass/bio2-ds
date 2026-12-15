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
#include "LIB\GTE_OPS.H"
#include "PL\PL_ID.H"
#include "WEP\BOMB_TBL.H"
#include "MEM_MAP.H"

#define gte_DropVertex(lv, tr, tm, vert, next, sxy, saved)              \
{                                                                       \
    gte_SetRotMatrix(&GsWSMATRIX);                                      \
    gte_ldlv0(lv);                                                      \
    gte_rt();                                                           \
    gte_stlvnl(tr);                                                     \
    gte_SetTransMatrix(tm);                                             \
    gte_ldv0(vert);                                                     \
    gte_rtps();                                                         \
    vert = (next);                                                      \
    gte_stsxy(sxy);                                                     \
    gte_SetRotTransMatrix(saved);                                       \
}   // projects vert through tm with its translation set to lv in view space, stores sxy, advances vert, restores saved

#define OT_ADD(tmp, ot, z, bp, tag)         { if (z >= 0x2000) { z = 8191; } tmp = ot + (((ULONG)z >> 3) & 0x3FF); z = *tmp; *tmp = (ULONG)bp & 0xFFFFFF; *(ULONG*)bp = (z & 0xFFFFFF) | tag; }  // clamps z, links the packet at bp into the ordering table ot; tag = packet length in the top byte
#define SET_RGB_CODE(rgb, src, code)        { rgb = src; rgb &= 0xFFFFFF; rgb |= code; }  // colour of src with the polygon code byte
#define BOMB_OFS(v, s, k)                   { v->vx = (s->vx >> 10) * k; v->vy = (s->vy >> 10) * k; v->vz = (s->vz >> 10) * k; }  // v = normal s (scaled down by 1024) times k
#define LOAD_SV3(d0, d1, d2, base, p, i)    { d0 = base + p[(i)]; d1 = base + p[(i) + 2]; d2 = base + p[(i) + 4]; }  // three SVECTOR pointers from every second index, starting at p[i]
#define LOAD_PRIM3(d0, d1, d2, base, p)     { d0 = base + (p[0] >> 16); d1 = base + (p[1] >> 16); d2 = base + (p[2] >> 16); }  // three SVECTOR pointers from the indices in bits 16-31 of p[0..2]
#define GROUND_CLAMP(dy, t, y, g, s)        { dy = t; if (g < y + s->vy + t) { dy = -y - s->vy + g; } }  // dy = t, limited so that vertex s does not go below the ground g (part height y)
#define RELOC_TMD(pM, pP, byte, off)        { pM->pTmd = pP->pTmd + (byte >> 2); pM->pTmd2 = pP->pTmd2 + (byte >> 2); *(LONG*)&((TMD_MEM*)pM->pTmd)->prim_top += off; *(LONG*)&((TMD_MEM*)pM->pTmd2)->prim_top += off; }  // points pM at the copy of the TMDs of pP, byte bytes further on, and shifts prim_top by off
#define MIRROR_AXIS(pD, pS, m, n)           { pD->View_p[n] = pS->View_p[n] + (m - pS->View_p[n]) * 2; pD->View_r[n] = pS->View_r[n] + (m - pS->View_r[n]) * 2; }  // reflects camera position and target of pS on axis n at m into pD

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
            memcpy16((ULONG*)gt3, (ULONG*)(((ULONG)pPrim_ptr & 0x00FFFFFF) | KSEG0_BASE), Poly_num * 80);
            return (ULONG)G_packet;
        }
        p[6] = ((ULONG)gt3 & 0x00FFFFFF) | 0xFF000000;
    }
    Late = (pMw->Attribute & PARTS_ATTR_ABR_MASK) << 19;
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
            memcpy16((ULONG*)gt4, (ULONG*)(((ULONG)pPrim_ptr & 0x00FFFFFF) | KSEG0_BASE), Poly_num * 104);
            return (ULONG)G_packet;
        }
        p[6] = ((ULONG)gt4 & 0x00FFFFFF) | 0xFF000000;
    }
    Late = (pMw->Attribute & PARTS_ATTR_ABR_MASK) << 19;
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
    VECTOR* v;   // m1->t, then m2->t

    gte_CompMatrixStaged(m0, m1, m2, m1->t, src, dst1, dst2, v);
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

    LOAD_SV3(s3, s1, s2, sp, p_prim, 1);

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

    OT_ADD(tmp, ot, D2, bp, 0x9000000);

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

    LOAD_SV3(s3, s1, s2, sp, p_prim, 1);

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

    LOAD_SV3(s3, s1, s2, sp, p_prim, 1);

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

    OT_ADD(tmp, ot, D2, bp, 0xC000000);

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

    Tb_cnt = PartsBomb(pP_ptr)->Cnt0 & 0x7FFF;
    Tb_no = PartsBomb(pP_ptr)->Cnt0 >> 15;

    s0 = &np[*p_prim & 0xFFFF];

    gte_ReadRotMatrix(&bbm0);

    v = (VECTOR*)bbm1.t;

    D2 = Bomb_tbl[Tb_no][Tb_cnt];
    BOMB_OFS(v, s0, D2);

    gte_ldlv0(v);

    SET_RGB_CODE(rgb, pP_ptr->Poly_rgb, 0x34000000);

    gte_rt_b();

    LOAD_PRIM3(s3, s1, s2, sp, p_prim);

    while (cnt0 != 0)
    {
        gte_stlvnl(v);

        gte_SetTransMatrix(&bbm1);

        gte_ldv3(s3, s1, s2);

        p_prim += 3;
        cnt0--;

        gte_rtpt_b();

        LOAD_PRIM3(s3, s1, s2, sp, p_prim);

        s0 = &np[*p_prim & 0xFFFF];

        gte_avsz3_b();

        *(ULONG*)&bp->r0 = rgb;
        *(ULONG*)&bp->r1 = rgb;
        *(ULONG*)&bp->r2 = rgb;

        gte_stsxy3_gt3(bp);
        gte_stotz(&D2);

        gte_SetTransMatrix(&bbm0);

        bomb = Bomb_tbl[Tb_no][Tb_cnt];
        BOMB_OFS(v, s0, bomb);

        gte_ldlv0(v);
        gte_rt();

        OT_ADD(tmp, ot, D2, bp, 0x09000000);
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
    Tb_cnt = PartsBomb(pP_ptr)->Cnt0 & 0x7FFF;
    Tb_no = PartsBomb(pP_ptr)->Cnt0 >> 15;

    gte_ReadRotMatrix(&bbm0);
    v = (VECTOR*)bbm1.t;

    s0 = np + (*p_prim & 0xFFFF);

    bomb = Bomb_tbl[Tb_no][Tb_cnt];
    BOMB_OFS(v, s0, bomb);

    gte_ldlv0(v);

    SET_RGB_CODE(rgb, pP_ptr->Poly_rgb, 0x3C000000);

    gte_rt_b();

    LOAD_PRIM3(s3, s1, s2, sp, p_prim);

    while (cnt0 != 0)
    {
        gte_stlvnl(v);
        gte_SetTransMatrix(&bbm1);
        gte_ldv3(s3, s1, s2);
        cnt0--;
        p_prim += 4;
        gte_rtpt_b();
        LOAD_PRIM3(s3, s1, s2, sp, p_prim);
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
        BOMB_OFS(v, s0, bomb);
        gte_ldlv0(v);
        gte_rt();
        OT_ADD(tmp, ot, D2, bp, 0x0C000000);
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
    T = PartsRyu(pP_ptr)->Gt3_y;
    vv.vy = T;
    vv.vz = 0;
    gte_ReadRotMatrix(&bbm0);
    v = (VECTOR*)bbm1.t;

    Y = pP_ptr->Workm.t[1];

    sp = (SVECTOR*)pT_head->ver_top;
    p_prim = (SHORT*)pT_head->prim_top;

    ot = G.Ot1[G.Cbuf_id];

    D0 = pT_head->n_poly;

    SET_RGB_CODE(rgb, pP_ptr->Poly_rgb, 0x34000000);

    gte_ldrgb(&rgb);

    LOAD_SV3(s3, s1, s2, sp, p_prim, 1);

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

    LOAD_SV3(s0, s1, s2, (SVECTOR*)pT_head->nor_top, p_prim, -6);

    gte_nclip_b();

    gte_stopz(&D3);

    gte_avsz3();
    gte_stsxy3_gt3(bp);
    gte_stotz(&D2);

    gte_ldv3(s0, s1, s2);
    gte_ncct();

    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    OT_ADD(tmp, ot, D2, bp, 0x9000000);
    bp += 2;

    gte_strgb3_gt3(bp - 2);

    if (D3 < 0)
    {
        s3 = sp + p_prim[1];
        goto Loop0;
    }

    GROUND_CLAMP(vv.vy, T, Y, g, s3);

    gte_DropVertex(&vv, v, &bbm1, s3, sp + p_prim[1], &(bp - 2)->x0, &bbm0);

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
    T = PartsRyu(pP_ptr)->Gt4_y;
    vv.vy = T;
    vv.vz = 0;
    gte_ReadRotMatrix(&bbm0);
    v = (VECTOR*)bbm1.t;
    Y = pP_ptr->Workm.t[1];

    sp = (SVECTOR*)pT_head->ver_top;
    p_prim = (SHORT*)pT_head->prim_top;

    ot = G.Ot1[G.Cbuf_id];
    D0 = pT_head->n_poly;

    LOAD_SV3(s3, s1, s2, sp, p_prim, 1);

    SET_RGB_CODE(rgb, pP_ptr->Poly_rgb, 0x3C000000);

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

    LOAD_SV3(s0, s1, s2, (SVECTOR*)pT_head->nor_top, p_prim, -8);

    gte_avsz4_b();

    gte_stsxy(&bp->x3);
    gte_strgb(&bp->r3);
    gte_stotz(&D2);

    gte_ldv3(s0, s1, s2);
    gte_ncct();

    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    OT_ADD(tmp, ot, D2, bp, 0xC000000);
    bp += 2;

    gte_strgb3_gt4(bp - 2);

    if (D3 < 0)
    {
        s3 = sp + p_prim[1];
        goto Loop0;
    }

    GROUND_CLAMP(vv.vy, T, Y, g, s3);

    gte_DropVertex(&vv, v, &bbm1, s3, sp + p_prim[1], &(bp - 2)->x0, &bbm0);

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
        RELOC_TMD(pM_ptr, pP_ptr, byte, off0);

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
        RELOC_TMD(pM_ptr, pP_ptr, byte, off0);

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
        MIRROR_AXIS(pV1, pV0, mxz, 0);
    }
    else if (flg == 0)
    {
        MIRROR_AXIS(pV1, pV0, mxz, 2);
    }
    else
    {
        MIRROR_AXIS(pV1, pV0, mxz, 1);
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
        if (pM_ptr->Be_flg & PARTS_BE_CUT_CK)
        {
            pM_ptr->Be_flg &= ~PARTS_BE_NO_DRAW;
            if ((UCHAR)Mirror_in_view(pRcut, flg, (VECTOR*)pM_ptr->Workm.t) == 0)
            {
                pM_ptr->Be_flg |= PARTS_BE_NO_DRAW;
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
