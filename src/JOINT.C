/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\JOINT.C
 */

#define EM_SUB_TU_RND_ALT_DECL

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <GTEMAC.H>
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <MALLOC.H>
#include "JOINT.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "PLAYER.H"
#include "SCA.H"
#include "SUB.H"
#include "MATRIX.H"
#include "LIB\GTE_OPS.H"
#include "FLAG\FLAG_COMMON.H"
#include "FLAG\FLAG_ANIM.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_OM.H"

#define ROT_XY(p) (*(UINT*)&(p)->Rot_x)    // 32-bit view of the Rot_x/Rot_y pair of a PARTS_W (not used)
#define CDIR_XY(p) (*(UINT*)&(p)->Cdir_x)  // 32-bit view of the Cdir_x/Cdir_y pair of a PARTS_W (not used)

#define BeFlag(mask) (Be_flg & (mask))  // bits of mask set in the Be_flg argument of Joint_trans2 (EM_BE_*, DISP_OFF)

VOID Joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG Be_flg, VECTOR* pPos)
{
    VECTOR v; // uniform scale from pEm->Size
    MATRIX M; // enemy rotation composed with the super matrix
    UCHAR i;  // parts left

    if (BeFlag(EM_BE_SUPER_MATRIX) != 0)
    {
        RotMatrix((SVECTOR*)&pEm->Cdir_x, &M);
        if (BeFlag(EM_BE_SUPER_TRANS) != 0)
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
            // the other two columns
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

    if (BeFlag(EM_BE_JOINT_EXTRA) != 0)
    {
        v.vx = (LONG)pEm->Size;
        v.vy = (LONG)pEm->Size;
        v.vz = (LONG)pEm->Size;
        ScaleMatrix((MATRIX*)pEm->M, &v);
    }

    Set_light((VECTOR*)pP_ptr->Workm.t);
    SetColorMatrix((MATRIX*)&COLORMATRIX);

    i = pEm->Parts_num;
    if (Hit_ck_point4(pPos, G.Cccut) != 0 && BeFlag(DISP_OFF) == 0)
    {
        do
        {
            if ((pP_ptr->Be_flg & PARTS_BE_PRESENT) != 0)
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
        if ((be & (PARTS_BE_OWN_LIGHT | PARTS_BE_CUT_CK)) != 0)
        {
            if ((be & PARTS_BE_PRESENT) != 0)
            {
                ko_joint_trans2(pEm, pP_ptr, be, &pP_ptr->Workm);
            }
        }
        else if ((be & PARTS_BE_PRESENT) != 0)
        {
            ko_joint_trans3(pEm, pP_ptr, be, &pP_ptr->Workm);
        }
        pP_ptr++;
    } while (--i != 0);
}

VOID ko_joint_trans2(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG be_flg, MATRIX* wm)
{
    MATRIX lm;          // scratch: parent-scaled local, then light, then screen matrix
    MATRIX* pSuper;     // parent matrix
    MATRIX* pM;         // part rotation matrix
    VECTOR sv;          // scale from Size_x/y/z
    VECTOR* v1;         // pointer for the GTE vector loads/stores of translations
    ULONG Att;          // part Attribute; PARTS_ATTR_SEMI_ON is the translucency flag of the sort
    ULONG Poly_rgb;     // base polygon colour word
    UCHAR* c0;          // matrix column pointer for the GTE column load
    UCHAR* c1;          // second column of the destination
    UCHAR* c2;          // third column of the destination
    POLY_GT3* pPacket;  // GT3 packets of the current draw buffer
    POLY_GT4* pPacket2; // GT4 packets of the current draw buffer
    TMD_MEM* tmd;       // GT3 TMD
    TMD_MEM* tmd2;      // GT4 TMD

    pSuper = (MATRIX*)pP_ptr->pSuper;
    pM     = (MATRIX*)pP_ptr->M;

    if ((*pP_ptr->pOya_parts & (PARTS_BE_DOWN | PARTS_BE_PRESENT)) == PARTS_BE_DOWN)
    {
        pP_ptr->Be_flg = PARTS_BE_DOWN;
        return;
    }

    if ((be_flg & PARTS_BE_KEEP_WORKM) == 0)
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

    if ((be_flg & PARTS_BE_PARENT_SCALE) != 0)
    {
        // rotation copied as five word pairs interleaved with the Pos * parent Size products (pOya_parts is reloaded for each)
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

    if ((be_flg & PARTS_BE_DOWN) != 0)
    {
        Parts_down(pP_ptr, wm);
    }

    gte_MulMatrix0(&LIGHTMATRIX, wm, &lm);
    gte_SetLightMatrix(&lm);

    if ((be_flg & PARTS_BE_OWN_LIGHT) != 0)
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

    if ((be_flg & PARTS_BE_SCALE_SIZE) != 0)
    {
        sv.vx = pP_ptr->Size_x;
        sv.vy = pP_ptr->Size_y;
        sv.vz = pP_ptr->Size_z;
        ScaleMatrix(&lm, &sv);
    }

    if ((be_flg & PARTS_BE_WORLD_SCALE) != 0)
    {
        sv.vx = pP_ptr->Size_x;
        sv.vy = pP_ptr->Size_y;
        sv.vz = pP_ptr->Size_z;
        // identity matrix as five word stores
        ((MAT_ROT_W*)lm.m)->w[0] = ONE;
        ((MAT_ROT_W*)lm.m)->w[1] = 0;
        ((MAT_ROT_W*)lm.m)->w[2] = ONE;
        ((MAT_ROT_W*)lm.m)->w[3] = 0;
        ((MAT_ROT_W*)lm.m)->w[4] = ONE;
        ScaleMatrix(&lm, &sv);
        MulMatrix0(&lm, wm, &lm);
        // 16-byte VECTOR copy; the fourth word lands on sv, which is dead here
        *(VECTOR*)lm.t = *(VECTOR*)wm->t;
        CompM(&GsWSMATRIX, &lm, &lm);
    }

    if ((be_flg & PARTS_BE_CUT_CK) != 0)
    {
        if (Hit_ck_point4((VECTOR*)pP_ptr->Workm.t, G.Cccut) == 0)
        {
            be_flg |= PARTS_BE_NO_DRAW;
        }
    }

    gte_SetRotMatrix(&lm);
    gte_SetTransMatrix(&lm);

    if ((be_flg & PARTS_BE_NO_DRAW) == 0)
    {
        if ((be_flg & PARTS_BE_MOTION) == 0)
        {
            SortGT3_neo(tmd,  pPacket,  Poly_rgb, (Att & PARTS_ATTR_SEMI_ON) >> 1);
            SortGT4_neo(tmd2, pPacket2, Poly_rgb, (Att & PARTS_ATTR_SEMI_ON) >> 1);
            if ((be_flg & PARTS_BE_COLOR_PLUS) != 0)
            {
                Model_color_plus((MODEL_WORK*)&pP_ptr->Attribute, PartsColor(pP_ptr)->Color1, PartsColor(pP_ptr)->Color2);
            }
            return;
        }
        if ((be_flg & PARTS_BE_BOMB) != 0)
        {
            Bomb_Parts_SortGT3(tmd,  pPacket,  pP_ptr);
            Bomb_Parts_SortGT4(tmd2, pPacket2, pP_ptr);
        }
        if ((be_flg & PARTS_BE_RYU) != 0)
        {
            Ryu_Parts_SortGT3(tmd,  pPacket,  pP_ptr, (Att & PARTS_ATTR_SEMI_ON) >> 1);
            Ryu_Parts_SortGT4(tmd2, pPacket2, pP_ptr, (Att & PARTS_ATTR_SEMI_ON) >> 1);
        }
    }

    if ((be_flg & PARTS_BE_BOMB) != 0)
    {
        Parts_bomb(pP_ptr);
    }
    else if ((be_flg & PARTS_BE_RYU) != 0)
    {
        Parts_ryu(pP_ptr);
    }
}

VOID SortGT3_neo(TMD_MEM* pT_head, POLY_GT3* bp, ULONG Cv, ULONG D0)
{
    SVECTOR* ver_p; // vertex table
    SHORT* prim_p;  // primitive index stream (6 shorts per polygon)
    ULONG* nor_p;   // normal table
    ULONG n_poly;   // polygons left
    ULONG sp;       // scratch: nclip result, then the average Z
    ULONG* ot;      // ordering table of the current draw buffer
    SVECTOR* s0;    // normal pointer staged for the lighting load
    SVECTOR* s1;    // vertex/normal pointer staged for the next GTE load
    SVECTOR* s2;    // vertex/normal pointer staged for the next GTE load
    SVECTOR* s3;    // vertex pointer staged for the next transform

    ver_p = (SVECTOR*)pT_head->ver_top;
    prim_p = (SHORT*)pT_head->prim_top;
    ot = G.Ot1[G.Cbuf_id];
    // the code byte is stored into Cv's stack slot; gte_ldrgb reads the word from there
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
    ULONG n_poly;   // polygons left
    SVECTOR* ver_p; // vertex table
    SHORT* prim_p;  // primitive index stream (8 shorts per polygon)
    ULONG* ot;      // ordering table of the current draw buffer
    ULONG* pOT;     // ordering table slot the polygon is linked into
    LONG sp;        // scratch: nclip result, then the average Z
    SVECTOR* s0;    // vertex/normal pointer staged for the next GTE load
    SVECTOR* s1;    // vertex/normal pointer staged for the next GTE load
    SVECTOR* s2;    // vertex/normal pointer staged for the next GTE load
    SVECTOR* s3;    // vertex pointer staged for the next transform

    ver_p = (SVECTOR*)pT_head->ver_top;
    prim_p = (SHORT*)pT_head->prim_top;

    ot = G.Ot1[G.Cbuf_id];
    // the code byte is stored into Cv's stack slot; gte_ldrgb reads the word from there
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
    MATRIX lm;      // screen matrix; written but not used
    MATRIX* pSuper; // parent matrix
    MATRIX* pM;     // part rotation matrix
    VECTOR v;       // unused; reserves a stack slot
    VECTOR* v1;     // pointer for the GTE vector loads/stores of translations
    MATRIX* pSrc;   // column pointer staged for the next GTE column load
    MATRIX* pDst1;  // column pointer staged for the next GTE column store
    MATRIX* pDst2;  // column pointer staged for the next GTE column store
    PARTS_W* pO;    // parent part (pOya_parts)

    pSuper = (MATRIX*)pP_ptr->pSuper;
    pM = (MATRIX*)pP_ptr->M;
    pO = (PARTS_W*)pP_ptr->pOya_parts;

    if ((pO->Be_flg & (PARTS_BE_DOWN | PARTS_BE_PRESENT)) == PARTS_BE_DOWN)
    {
        pP_ptr->Be_flg = PARTS_BE_DOWN;
        return;
    }

    if (!(be_flg & PARTS_BE_KEEP_WORKM))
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

    if (be_flg & PARTS_BE_DOWN)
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

    if (be_flg & PARTS_BE_BOMB)
    {
        Parts_bomb(pP_ptr);
    }
    else if (be_flg & PARTS_BE_RYU)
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
    // reserves 120 bytes of stack; never read
    volatile INT Rsv[30];
    UINT link_cnt;    // link-table entries remaining in the kan data
    UINT part_no;     // index of the part being initialised
    PARTS_W* pTop;    // first part; child indices are relative to it
    PARTS_W* pCur;    // part being initialised
    UCHAR* pLinkBase; // start of the link table inside the kan data
    UCHAR* pChild;    // child index list of the current link entry
    ULONG* pTmd_cur;  // GT3 TMD of the current part (its GT4 TMD follows)
    ULONG* pG_packet; // packet cursor after the GT3 presets
    ULONG parts_num;  // parts left to initialise
    ULONG cnt;        // children left in the current link entry
    UINT* pLink;      // current link-table entry (child list offset in the high half, count in the low half)
    SHORT* pPos;      // kan position triples (x, y, z)

    part_no   = 0;
    pPos      = &((SHORT*)pKan_t_ptr)[4];
    parts_num = pEm->Parts_num;
    pCur      = pEm->pSin_parts_ptr;
    pTmd_cur  = pEm->pTmd;
    link_cnt  = ((KAN_HEAD*)pKan_t_ptr)->Parts_cnt;
    pLinkBase = (UCHAR*)pKan_t_ptr + (((USHORT*)pKan_t_ptr)[0] & 0xFFFC);
    pLink     = (UINT*)pLinkBase;

    // part 0 hangs off pEm; reset its super matrix and vector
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
        // identity Workm and M, written as word pairs
        *(UINT*)&pCur->Workm.m[0][0] = ONE;
        *(UINT*)&pCur->Workm.m[0][2] = 0;
        *(UINT*)&pCur->Workm.m[1][1] = ONE;
        *(UINT*)&pCur->Workm.m[2][0] = 0;
        *(UINT*)&pCur->Workm.m[2][2] = ONE;
        pCur->Workm.t[0] = 0;
        pCur->Workm.t[1] = 0;
        pCur->Workm.t[2] = 0;
        *(UINT*)&pCur->M[0][0] = ONE;
        *(UINT*)&pCur->M[0][2] = 0;
        *(UINT*)&pCur->M[1][1] = ONE;
        *(UINT*)&pCur->M[2][0] = 0;
        *(UINT*)&pCur->M[2][2] = ONE;
        pCur->Attribute = 0;
        *(UINT*)&pCur->Cdir_x = 0;
        pCur->Cdir_z = 0;
        pCur->Free[0] = 0;
        pCur->Free[1] = 0;
        pCur->Free[2] = 0;
        pCur->Free[3] = 0;
        pCur->Free[4] = 0;
        pCur->Free[5] = 0;
        pCur->Be_flg = PARTS_BE_PRESENT;
        // low half of Workm.t[0] cleared a second time
        *(SHORT*)&pCur->Workm.t[0] = 0;
        pCur->Parts_no = part_no;
        pCur->pTmd  = pTmd_cur;
        pCur->pTmd2 = (ULONG*)((TMD_MEM*)pTmd_cur + 1);

        pG_packet = (ULONG*)PresetObjectGT3_neo((MODEL_WORK*)&pCur->Attribute, (ULONG*)Packet_top, Flg);
        Packet_top = (ULONG)PresetObjectGT4_neo((MODEL_WORK*)&pCur->Attribute, pG_packet, Flg);

        // position triple from the kan data
        pCur->Pos_x = (LONG)pPos[0];
        pCur->Old_x = (SHORT)pCur->Pos_x;
        pCur->Pos_y = (LONG)pPos[1];
        pCur->Old_y = (SHORT)pCur->Pos_y;
        pCur->Pos_z = (LONG)pPos[2];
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
        pTmd_cur = (ULONG*)((TMD_MEM*)pTmd_cur + 2);
        part_no++;
    }
    return Packet_top;
}

VOID Init_Parts_work(ENEMY_WORK* pEm)
{
    // reserves 120 bytes of stack; never read
    volatile INT Rsv[30];
    USHORT* pPos;  // kan position triples (x, y, z)
    PARTS_W* pCur; // part being initialised
    ULONG n;       // parts left to initialise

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
        // identity Workm and M, written as word pairs
        *(UINT*)&pCur->Workm.m[0][0] = ONE;
        *(UINT*)&pCur->Workm.m[0][2] = 0;
        *(UINT*)&pCur->Workm.m[1][1] = ONE;
        *(UINT*)&pCur->Workm.m[2][0] = 0;
        *(UINT*)&pCur->Workm.m[2][2] = ONE;
        pCur->Workm.t[0] = 0;
        pCur->Workm.t[1] = 0;
        pCur->Workm.t[2] = 0;
        *(UINT*)&pCur->M[0][0] = ONE;
        *(UINT*)&pCur->M[0][2] = 0;
        *(UINT*)&pCur->M[1][1] = ONE;
        *(UINT*)&pCur->M[2][0] = 0;
        *(UINT*)&pCur->M[2][2] = ONE;
        pCur->Attribute  = 0;
        pCur->Poly_rgb   = 0x808080;
        *(UINT*)&pCur->Cdir_x = 0;
        pCur->Cdir_z = 0;
        pCur->Be_flg = PARTS_BE_PRESENT;
        // low half of Workm.t[0] cleared a second time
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
    // reserves 120 bytes of stack; never read
    volatile INT Rsv[30];
    UINT link_cnt;    // link-table entries remaining in the kan data
    UINT part_no;     // index of the part being initialised
    PARTS_W* pTop;    // first part; child indices are relative to it
    PARTS_W* pCur;    // part being initialised
    UCHAR* pLinkBase; // start of the link table inside the kan data
    UCHAR* pChild;    // child index list of the current link entry
    ULONG n;          // parts left to initialise
    ULONG cnt;        // children left in the current link entry
    UINT* pLink;      // current link-table entry (child list offset in the high half, count in the low half)
    USHORT* pPos;     // kan position triples (x, y, z)

    part_no   = 0;
    pPos      = &pKan[4];
    n         = pEm->Parts_num;
    pCur      = pEm->pSin_parts_ptr;
    pTop      = pCur;
    link_cnt  = ((KAN_HEAD*)pKan)->Parts_cnt;
    pLinkBase = (UCHAR*)pKan + (pKan[0] & 0xFFFC);
    pLink     = (UINT*)pLinkBase;

    // part 0 hangs off pEm; reset its super matrix and vector
    pCur->pSuper     = (ULONG*)pEm->M;
    pCur->pOya_parts = &pEm->Be_flg;
    *(UINT*)&pEm->Super_vector.vx = 0;
    pEm->Super_vector.vz = 0;
    pEm->Super_matrix = GsIDMATRIX;
    pEm->pSuper = (ULONG*)&pEm->Super_matrix;

    while (n-- != 0)
    {
        pCur->Poly_rgb = 0x808080;
        // identity Workm and M, written as word pairs
        *(UINT*)&pCur->Workm.m[0][0] = ONE;
        *(UINT*)&pCur->Workm.m[0][2] = 0;
        *(UINT*)&pCur->Workm.m[1][1] = ONE;
        *(UINT*)&pCur->Workm.m[2][0] = 0;
        *(UINT*)&pCur->Workm.m[2][2] = ONE;
        pCur->Workm.t[0] = 0;
        pCur->Workm.t[1] = 0;
        pCur->Workm.t[2] = 0;
        *(UINT*)&pCur->M[0][0] = ONE;
        *(UINT*)&pCur->M[0][2] = 0;
        *(UINT*)&pCur->M[1][1] = ONE;
        *(UINT*)&pCur->M[2][0] = 0;
        *(UINT*)&pCur->M[2][2] = ONE;
        pCur->Attribute = 0;
        *(UINT*)&pCur->Cdir_x = 0;
        pCur->Cdir_z = 0;
        pCur->Free[0] = 0;
        pCur->Free[1] = 0;
        pCur->Free[2] = 0;
        pCur->Free[3] = 0;
        pCur->Free[4] = 0;
        pCur->Free[5] = 0;
        pCur->Be_flg = PARTS_BE_PRESENT;
        // low half of Workm.t[0] cleared a second time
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
    ULONG sum = 0;                     // accumulated packet memory size in bytes
    ULONG n = pEm->Parts_num;          // parts left to size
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
    VECTOR v;        // uniform scale from pEm->Size
    UCHAR i;         // parts left

    pP_ptr = pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    if ((pEm->Be_flg & EM_BE_JOINT_EXTRA) != 0)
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
    MATRIX M;                // yaw rotation applied to the launch velocity
    SVECTOR Sv;              // scratch angles / velocity vector
    MATRIX M0[3];            // tumble target rotation (only element 0 is used)
    LONG floor_y;            // ground height under the part
    ULONG wall_hit;          // SCA wall hit mask
    LONG rnd;                // random value for the impact effect
    LONG neg_y;              // vertical velocity before the bounce
    LONG Neg_x;              // X velocity before the wall bounce
    LONG Neg_z;              // Z velocity before the wall bounce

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
        floor_y = Sca_get_ground((VECTOR*)pP_ptr->Workm.t, 100, SCA_ESP, SCA_GROUND_MAP);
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
            rnd = Rnd();
            EspCallT(0x00, (pEm->Be_flg >> EM_BE_EFF_CLUT_SHIFT) & ESP_TYPE(0, 3), 2000, rnd << 4, &pP_ptr->Workm, NULL);
            if ((pP_ptr->Be_flg & PARTS_BE_RYU) != 0)
            {
                pP_ptr->Be_flg |= PARTS_BE_WORLD_SCALE;
                pP_ptr->Size_x = 7000;
                pP_ptr->Size_z = 7000;
                pP_ptr->Size_y = 0;
                pP_ptr->Timer3 = 1;
            }
            if (pP_ptr->Timer3 == 1)
            {
                wm->t[1] = floor_y;
                pP_ptr->Be_flg &= ~PARTS_BE_PRESENT;
            }
        }

        wall_hit = Sca_ck_hit((VECTOR*)pP_ptr->Workm.t, 100, 1 << (pP_ptr->Workm.t[1] / -0x708), SCA_ESP);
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
        HMatrix(&pP_ptr->Workm, M0, &pP_ptr->Workm, ONE - (SCHAR)pP_ptr->Timer2 * 0x100);
        pP_ptr->Timer2--;
    }
}

VOID Parts_bomb(PARTS_W* pP_ptr)
{
    MATRIX M;      // rotation from the part heading
    SVECTOR Sv;    // velocity/rotation angles, then the unrotated horizontal step
    SVECTOR Sv1;   // horizontal step rotated by the part heading
    SHORT new_cnt; // updated vertical speed (V0_y plus G)
    USHORT r;      // updated horizontal speed (V0_z plus Gxz)

    if (((UINT)PartsBomb(pP_ptr)->Cnt0 & 0x7FFF) >= 0x1D)
    {
        pP_ptr->Be_flg = 0;
    }
    else
    {
        PartsBomb(pP_ptr)->Cnt0++;
    }

    new_cnt = PartsBomb(pP_ptr)->V0_y + PartsBomb(pP_ptr)->G;
    PartsBomb(pP_ptr)->V0_y = new_cnt;
    pP_ptr->Workm.t[1] += (LONG)new_cnt;
    Sv.vy = PartsBomb(pP_ptr)->V0_x;
    Sv.vz = 0;
    Sv.vx = 0;
    RotMatrix(&Sv, &M);
    r = PartsBomb(pP_ptr)->V0_z + PartsBomb(pP_ptr)->Gxz;
    PartsBomb(pP_ptr)->V0_z = r;
    if ((INT)((UINT)r << 0x10) < 0)
    {
        PartsBomb(pP_ptr)->V0_z = 0;
    }
    Sv.vx = PartsBomb(pP_ptr)->V0_z;
    Sv.vy = 0;
    ApplyMatrixSV(&M, &Sv, &Sv1);
    pP_ptr->Workm.t[0] += (LONG)Sv1.vx;
    pP_ptr->Workm.t[2] += (LONG)Sv1.vz;
}

VOID Parts_ryu(PARTS_W* pP_ptr)
{
    SHORT dx; // step added to Gt3_y: Gt3_gy sign-extended
    SHORT dy; // step added to Gt4_y: Gt4_gy sign-extended

    if ((PartsRyu(pP_ptr)->R_timer & 0x7FFF) != 0)
    {
        PartsRyu(pP_ptr)->R_timer--;
        dx = PartsRyu(pP_ptr)->Gt3_gy;
        dy = PartsRyu(pP_ptr)->Gt4_gy;
        PartsRyu(pP_ptr)->Gt3_y += dx;
        PartsRyu(pP_ptr)->Gt4_y += dy;
        if ((USHORT)PartsRyu(pP_ptr)->R_timer == 0x8000)
        {
            pP_ptr->Old_x  = 0;
            pP_ptr->Timer3 = 0;
            pP_ptr->Old_z  = 0;
            pP_ptr->Old_y  = 0;
            pP_ptr->Timer1 = 0x1E;
            pP_ptr->Old_x2 = 0;
            pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_DOWN | PARTS_BE_KEEP_WORKM | PARTS_BE_OWN_LIGHT;
            pP_ptr->Old_y2 = (G.pEm)->Cdir_y;
            pP_ptr->Old_z2 = ANGLE_90;
        }
    }
}

VOID HMatrix(MATRIX* pM0, MATRIX* pM1, MATRIX* pM2, ULONG Late)
{
    SVECTOR Sv0; // scratch for m[1][0], m[2][1], m[2][2]
    // weighted average of m[0][0..2]
    gte_LoadAverageShort12((SVECTOR*)pM0->m, (SVECTOR*)pM1->m, ONE - Late, Late, (SVECTOR*)pM2->m);

    gte_ldIR0((ONE - Late));
    gte_ldsv((SVECTOR*)&pM0->m[1][1]);
    gte_gpf12();
    gte_ldIR0(Late);
    gte_ldsv((SVECTOR*)&pM1->m[1][1]);
    gte_gpl12();
    gte_stsv((SVECTOR*)&pM2->m[1][1]);

    Sv0.vx = pM0->m[1][0];
    Sv0.vy = pM0->m[2][1];
    Sv0.vz = pM0->m[2][2];
    gte_ldIR0((ONE - Late));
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

VOID HMatrix1(MATRIX* pM0, MATRIX* pM1, MATRIX* pM2, ULONG Late)
{
    SVECTOR Sv0;  // scratch for m[1][0], m[2][1], m[2][2], then the translation
    ULONG inv;    // ONE - Late, the weight of pM0
    SVECTOR* pSv; // pointer to Sv0 for the GTE loads/stores
    inv = ONE - Late;

    // weighted average of m[0][0..2]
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

    // blend t[0..2] as signed shorts (low 16 bits of each word)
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
    register ULONG i;        // polygon countdown, also added and subtracted in the cancelling terms
    ULONG red1;              // GT4 r1 before blending
    ULONG red1_mix;          // blended GT4 r1
    ULONG green1;            // GT4 g1 before blending
    ULONG green1_mix;        // blended GT4 g1
    ULONG blue1;             // GT4 b1 before blending
    ULONG blue1_mix;         // blended GT4 b1
    ULONG red2;              // GT4 r2 before blending
    ULONG red2_mix;          // blended GT4 r2
    ULONG green2;            // GT4 g2 before blending
    ULONG green2_mix;        // blended GT4 g2
    ULONG blue2;             // GT4 b2 before blending
    ULONG blue2_mix;         // blended GT4 b2
    ULONG gt3_red;           // GT3 r2 before blending
    ULONG gt3_red_mix;       // blended GT3 r2
    ULONG gt3_green;         // GT3 g2 before blending
    ULONG gt3_green_mix;     // blended GT3 g2
    ULONG gt3_blue;          // GT3 b2 before blending
    ULONG gt3_blue_mix;      // blended GT3 b2
    ULONG gt3_left;          // GT3 polygon loop test value
    ULONG gt4_left;          // GT4 polygon loop test value
    ULONG copy_red;          // red byte of Pluscolor_1
    ULONG copy_green;        // Pluscolor_1 >> 8, low byte is its green
    ULONG copy_blue;         // Pluscolor_1 >> 16, low byte is its blue
    ULONG mix_green;         // green byte of Pluscolor_2
    ULONG mix_blue;          // blue byte of Pluscolor_2
    ULONG green2_addend;     // mix_green with i added and subtracted
    ULONG green2_sum;        // g2 plus green2_addend, before halving
    ULONG b3_addr;           // address of the GT4 b3 field, offset back to b2 at the store

    // identity expressions like this one are kept for code generation
    Pluscolor_2 = -(-((ULONG)Pluscolor_2 + 0x100UL) + 0x100UL);

    i = ((TMD_MEM*)pMw->pTmd)->n_poly;
    pGt3 = (POLY_GT3*)pMw->pPacket + G.Cbuf_id;

    if (i-- > 0)
    {
        do
        {
            do
            {
                gt3_left = i--;
                // order preserved: moving this capture after the channel reads changes register allocation here
                gt3_red = pGt3->r2;
                gt3_green = pGt3->g2;
                gt3_blue = pGt3->b2;
            } while (0);
            // order preserved: the GT3 input phase must stay before the color-copy phase
            pGt3->r1 = Pluscolor_1;
            pGt3->g1 = Pluscolor_1 >> 8;
            pGt3->b1 = Pluscolor_1 >> 16;

            do
            {
                gt3_red_mix = (gt3_red + (Pluscolor_2 & 0xFF)) >> 1;
                do
                {
                    gt3_green_mix = (gt3_green + ((Pluscolor_2 >> 8) & 0xFF)) >> 1;
                    do
                    {
                        gt3_blue_mix = (gt3_blue + ((Pluscolor_2 >> 16) & 0xFF)) >> 1;
                        pMw = (MODEL_WORK*)(-(-((ULONG)pMw + sizeof(MODEL_WORK)) + sizeof(MODEL_WORK)));
                    } while (0);
                } while (0);
            } while (0);
            // order preserved: the averaging phase must finish before the channel stores
            pGt3->r2 = gt3_red_mix;
            pGt3->g2 = gt3_green_mix;
            pGt3->b2 = gt3_blue_mix;

            pGt3 += 2;
        } while (gt3_left > 0);
    }

    i = ((TMD_MEM*)pMw->pTmd2)->n_poly;
    pGt4 = (POLY_GT4*)pMw->pPacket2 + G.Cbuf_id;

    if (i-- > 0)
    {
        copy_green = Pluscolor_1 >> 8;
        copy_blue = Pluscolor_1 >> 16;
        mix_green = (Pluscolor_2 >> 8) & 0xFF;
        mix_blue = (Pluscolor_2 >> 16) & 0xFF;
        do
        {
            do
            {
                gt4_left = i--;
            } while (0);
            // order preserved: the GT4 continuation capture must precede the five-channel read phase
            do
            {
                red1 = pGt4->r1;
                green1 = pGt4->g1;
                blue1 = pGt4->b1;

                red2 = pGt4->r2;
                green2 = pGt4->g2;
            } while (0);
            green2_addend = -(-(mix_green + i) + i);
            // order preserved: the red mask must stay after the five-channel read region
            do
            {
                copy_red = Pluscolor_1 & 0xFF;
            } while (0);

            pGt4->r3 = Pluscolor_1;
            pGt4->g3 = copy_green;
            pGt4->b3 = copy_blue;
            // order preserved: the RGB3 copy phase must precede the nested averages
            do
            {
                Pluscolor_2 = -(-((ULONG)Pluscolor_2 + 0x100UL) + 0x100UL);
                red1_mix = (ULONG)(-(-(red1 + copy_red) + 0x100UL) + 0x100UL) >> 1;
                do
                {
                    green1_mix = (ULONG)(-(-(green1 + ((-(-(copy_green + i) + i)) & 0xFFUL)) + 0x100UL) + 0x100UL) >> 1;
                    do
                    {
                        blue1_mix = (ULONG)(-(-(blue1 + ((-(-(copy_blue + i) + i)) & 0xFFUL)) + 0x100UL) + 0x100UL) >> 1;

                        do
                        {
                            red2_mix = (ULONG)(-(-(red2 + ((-(-(Pluscolor_2 + i) + i)) & 0xFFUL)) + 0x100UL) + 0x100UL) >> 1;
                            do
                            {
                                green2_sum = (ULONG)(-(-(green2 + green2_addend) + 0x100UL) + 0x100UL);
                                do
                                {
                                    blue2 = pGt4->b2;
                                } while (0);
                                // order preserved: the blue read must sit between the green sum and its shift
                                green2_mix = green2_sum >> 1;
                                Pluscolor_1 = -(-((ULONG)Pluscolor_1 + 0x100UL) + 0x100UL);
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
            // order preserved: the arithmetic regions must close before the five channel stores
            do
            {
                pGt4->r1 = red1_mix;
                pGt4->g1 = green1_mix;
                pGt4->b1 = blue1_mix;

                pGt4->r2 = red2_mix;
                pGt4->g2 = green2_mix;
            } while (0);
            do
            {
                do
                {
                    blue2_mix = (ULONG)(-(-(blue2 + mix_blue) + 0x100UL) + 0x100UL) >> 1;
                } while (0);
            } while (0);
            // i cancels out and the b3 - b2 member offset comes off b3_addr, so the store lands on pGt4->b2
            b3_addr = (ULONG)&pGt4->b3;
            *(UCHAR*)(-(-(b3_addr + i) + (i + (ULONG)&((POLY_GT4*)0)->b3 - (ULONG)&((POLY_GT4*)0)->b2))) = blue2_mix;

            pGt4 += 2;
        } while (gt4_left > 0);
    }
}

ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg)
{
    ULONG* seq_ptr; // sequence entry of the current frame
    ULONG f_num;    // frame count of the move

    seq_ptr = (ULONG*)Seq_t_ptr + pEm->Move_no;
    f_num = *seq_ptr & 0xFFFF;
    if ((Late_flg & JOINT_LATE_DIR) != 0)
    {
        pEm->pNow_seq = seq_ptr = (ULONG*)(Seq_t_ptr + (*seq_ptr >> 16)) + (LONG)(f_num - pEm->Move_cnt - 1);
    }
    else
    {
        pEm->pNow_seq = seq_ptr = (ULONG*)(Seq_t_ptr + (*seq_ptr >> 16)) + pEm->Move_cnt;
    }
    return J_seq(Kan_t_ptr, Seq_t_ptr, seq_ptr, Late_flg);
}

ULONG J_seq(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg)
{
    ULONG* data_ptr;  // cursor through the packed keyframe data
    PARTS_W* pP_ptr1; // part being filled
    ULONG i;          // part count, kept for the later passes
    ULONG j;          // parts left in the current pass
    ULONG hokan;      // interpolation frames remaining (Hokan_flg)
    VECTOR TV0;       // previous root position, the blend source
    LONG Pos_y;       // scratch: scaled root Y, later the blend weight
    ULONG ck;         // X delta between the two rotations, biased by 0x800
    ULONG ck1;        // Y delta, biased by 0x800
    ULONG ck2;        // Z delta, biased by 0x800
    ULONG f_num;      // frame count of the move
    ENEMY_WORK* pEm;  // enemy being animated (G.pEm)
    MATRIX M0;        // unused; reserves a stack slot
    MATRIX M1;        // unused; reserves a stack slot

    pEm = G.pEm;
    f_num = *(USHORT*)(Seq_t_ptr + pEm->Move_no * 4);

    pP_ptr1 = pEm->pSin_parts_ptr;

    data_ptr = (ULONG*)(Kan_t_ptr + ((USHORT*)Kan_t_ptr)[1]);

    data_ptr += (((ULONG*)Kan_t_ptr)[1] >> 18) * (*pSeq_ptr & SEQ_KEY_MASK);

    Pos_y = (LONG)*data_ptr >> 16;
    Pos_y *= pEm->Parts0_pos_y;
    pP_ptr1->Pos_x = (SHORT)*data_ptr;
    pP_ptr1->Pos_y = Pos_y >> 12;
    pP_ptr1->Pos_z = ((SHORT*)data_ptr)[2];
    j = ((USHORT*)Kan_t_ptr)[2];

    hokan = pEm->Hokan_flg;
    Seq_t_ptr = (ULONG)pP_ptr1; // reused as the part cursor of the later passes
    i = j;

    if (hokan)
    {
        TV0.vx = pP_ptr1->Old_x;
        TV0.vy = pP_ptr1->Old_y;
        TV0.vz = pP_ptr1->Old_z;
        Pos_y = (Late_flg & JOINT_LATE_RATE) * hokan;
        gte_lddp(ONE - Pos_y);
        gte_ldlvl(&pP_ptr1->Pos_x); gte_gpf12(); gte_lddp(Pos_y); gte_ldlvl(&TV0); gte_gpl12(); gte_stlvl(&pP_ptr1->Pos_x);
    }

    pP_ptr1->Old_x = pP_ptr1->Pos_x;
    pP_ptr1->Old_y = pP_ptr1->Pos_y;
    pP_ptr1->Old_z = pP_ptr1->Pos_z;

    data_ptr += 3;

    // goto loop form: keeps the masks in the body and the first step uncopied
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

    j = i; // part count again for the matrix pass
    pP_ptr1 = PartsW(Seq_t_ptr);
    if (!hokan)
    {
    Copy_loop:
            *(LONG*)&PartsW(Seq_t_ptr)->Cdir_x = *(LONG*)&PartsW(Seq_t_ptr)->Rot_x;
            PartsW(Seq_t_ptr)->Cdir_z = PartsW(Seq_t_ptr)->Rot_z;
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
        // empty barrier: keeps the loop-top LUI out of the branch delay slot
    asm("");

            *(LONG*)&PartsW(Seq_t_ptr)->Cdir_x &= 0x0FFF0FFF;
            PartsW(Seq_t_ptr)->Cdir_z &= ANGLE_MASK;

            gte_lddp(Pos_y);
            gte_ldsv(&PartsW(Seq_t_ptr)->Cdir_x);

            ck = PartsW(Seq_t_ptr)->Rot_x - PartsW(Seq_t_ptr)->Cdir_x + ANGLE_180;
            ck1 = PartsW(Seq_t_ptr)->Rot_y - PartsW(Seq_t_ptr)->Cdir_y + ANGLE_180;
            ck2 = PartsW(Seq_t_ptr)->Rot_z - PartsW(Seq_t_ptr)->Cdir_z + ANGLE_180;

            gte_gpf12_b(); // issued before the wrap fix-ups

            if (ck > ANGLE_360)
            {
                PartsW(Seq_t_ptr)->Rot_x += (ck & 0x8000) ? ANGLE_360 : -ANGLE_360;
            }

            if (ck1 > ANGLE_360)
            {
                PartsW(Seq_t_ptr)->Rot_y += (ck1 & 0x8000) ? ANGLE_360 : -ANGLE_360;
            }

            if (ck2 > ANGLE_360)
            {
                PartsW(Seq_t_ptr)->Rot_z += (ck2 & 0x8000) ? ANGLE_360 : -ANGLE_360;
            }

            gte_lddp(ONE - Pos_y);
            gte_ldsv(&PartsW(Seq_t_ptr)->Rot_x);
            ck = (ULONG)&PartsW(Seq_t_ptr)->Cdir_x; // the store address is taken before the step (ck is dead here)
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
        if (!(pP_ptr1->Be_flg & PARTS_BE_NO_ROTMATRIX))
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
    ULONG ck;  // X delta between the two rotations, biased by 0x800
    ULONG ck1; // Y delta, biased by 0x800
    ULONG ck2; // Z delta, biased by 0x800

    *(LONG*)&sv0->vx &= 0x0FFF0FFF;
    sv0->vz &= ANGLE_MASK;

    gte_ldIR0(ONE - late);
    gte_ldsv(sv0);

    ck  = sv1->vx - sv0->vx + ANGLE_180;
    ck1 = sv1->vy - sv0->vy + ANGLE_180;
    ck2 = sv1->vz - sv0->vz + ANGLE_180;

    if (ck > ANGLE_360)
    {
        sv1->vx += (ck & 0x8000) ? ANGLE_360 : -ANGLE_360;
    }

    if (ck1 > ANGLE_360)
    {
        sv1->vy += (ck1 & 0x8000) ? ANGLE_360 : -ANGLE_360;
    }

    if (ck2 > ANGLE_360)
    {
        sv1->vz += (ck2 & 0x8000) ? ANGLE_360 : -ANGLE_360;
    }

    gte_gpf12_b();

    gte_ldIR0(late);
    gte_ldsv(sv1);
    gte_gpl12();
    gte_stsv(sv2);
}

VOID Pl_set_packet(VOID)
{
    PARTS_W* pP_ptr;     // part being preset
    PARTS_W* pP_save;    // player parts array; slot 0xB is swapped temporarily
    PARTS_W* pP_restore; // player parts array, for restoring slot 0xB
    ULONG* Save_tmd;     // saved GT3 TMD of part 0xB
    ULONG* Save_tmd2;    // saved GT4 TMD of part 0xB
    ULONG* Save_pac;     // saved GT3 packet of part 0xB
    ULONG* Save_pac2;    // saved GT4 packet of part 0xB
    PLAYER_WORK* pPl;    // local alias for the player work
    ULONG Parts_num;     // parts left to preset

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
        if ((pPl->Id == PLD_00 || pPl->Id == PLD_02) && Flg_ck(G.SaveData.Common_flg, COMMON_FLG_62) != 0)
        {
            pP_ptr = pPl->pSin_parts_ptr;
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pPl->Tpage + 2, 0, pPl->Clut + 0x1E2);
        }
    }
}

ULONG Joint_move_p(JOINT_P* pJp, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg)
{
    ULONG* data_ptr;  // cursor through the packed keyframe data
    PARTS_W* pP_ptr1; // part being filled
    ULONG i;          // parts left in the unpack pass
    ULONG j;          // part count, kept for the matrix pass
    ULONG hokan;      // interpolation frames remaining (Hokan_flg)
    VECTOR TV0;       // unused; reserves a stack slot
    LONG Pos_y;       // scratch: scaled root Y, later the blend weight (Late_flg low half)
    ULONG ck;         // X delta between the two rotations, biased by 0x800
    ULONG ck1;        // Y delta, biased by 0x800
    ULONG ck2;        // Z delta, biased by 0x800
    ULONG f_num;      // frame count of the move
    ENEMY_WORK* pEm;  // enemy being animated (G.pEm)
    ULONG* pSeq_ptr;  // sequence entry of the current frame
    ULONG k;          // P0_parts_no, never counted down: P0 is captured (then k = -1) only if it is 0
    ULONG Jp_flg;     // On_parts_flg shifted per part; bit 0 set means the part is updated

    pSeq_ptr = (ULONG*)Seq_t_ptr + pJp->Move_no;
    f_num = *pSeq_ptr & 0xFFFF;

    if (Late_flg & JOINT_LATE_DIR)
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

    data_ptr += (((ULONG*)Kan_t_ptr)[1] >> 18) * (*pSeq_ptr & SEQ_KEY_MASK);

    Pos_y = ((SHORT*)data_ptr)[1];
    Pos_y *= pEm->Parts0_pos_y;

    pJp->P0_m.t[1] = Pos_y >> 12;

    j = i = ((USHORT*)Kan_t_ptr)[2];

    hokan = pJp->Hokan_flg;

    data_ptr += 3;

    k = pJp->P0_parts_no;
    Jp_flg = pJp->On_parts_flg;

    Pos_y = Late_flg & JOINT_LATE_RATE;

    for (Seq_t_ptr = (ULONG)pP_ptr1; ;)
    {
        if (Jp_flg & 1)
        {
            *(LONG*)&PartsW(Seq_t_ptr)->Rot_x = (*data_ptr & 0xFFF) | ((*data_ptr & 0xFFF000) << 4);
            PartsW(Seq_t_ptr)->Rot_z = (*data_ptr >> 24) | ((data_ptr[1] & 0xF) << 8);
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
            *(LONG*)&PartsW(Seq_t_ptr)->Rot_x = ((*data_ptr & 0xFFF0) >> 4) | (*data_ptr & 0xFFF0000);
            PartsW(Seq_t_ptr)->Rot_z = (*data_ptr >> 28) | ((data_ptr[1] & 0xFF) << 4);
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
            *(LONG*)&PartsW(Seq_t_ptr)->Rot_x = ((*data_ptr << 12) >> 20) | ((*data_ptr & 0xFFF00000) >> 4);
            PartsW(Seq_t_ptr)->Rot_z = data_ptr[1] & 0xFFF;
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
            *(LONG*)&PartsW(Seq_t_ptr)->Rot_x = ((*data_ptr & 0xFFF000) >> 12) | (((*data_ptr & 0xFF000000) >> 8) | ((data_ptr[1] & 0xF) << 24));
            PartsW(Seq_t_ptr)->Rot_z = (data_ptr[1] & 0xFFF0) >> 4;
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
            *(LONG*)&PartsW(Seq_t_ptr)->Rot_x = ((LONG)(*data_ptr & 0xFFF0000) >> 16) | (((*data_ptr & 0xF0000000) >> 12) | ((data_ptr[1] & 0xFF) << 20));
            PartsW(Seq_t_ptr)->Rot_z = (data_ptr[1] << 12) >> 20;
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
            *(LONG*)&PartsW(Seq_t_ptr)->Rot_x = (*data_ptr >> 20) | ((data_ptr[1] & 0xFFF) << 16);
            PartsW(Seq_t_ptr)->Rot_z = (data_ptr[1] & 0xFFF000) >> 12;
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
            *(LONG*)&PartsW(Seq_t_ptr)->Rot_x = (data_ptr[-1] >> 24) | ((*data_ptr & 0xF) << 8) | ((*data_ptr & 0xFFF0) << 12);
            PartsW(Seq_t_ptr)->Rot_z = (*data_ptr & 0xFFF0000) >> 16;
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
            *(LONG*)&PartsW(Seq_t_ptr)->Rot_x = (data_ptr[-1] >> 28) | ((*data_ptr & 0xFF) << 4) | ((*data_ptr & 0xFFF00) << 8);
            PartsW(Seq_t_ptr)->Rot_z = *data_ptr >> 20;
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
                pP_ptr1->Cdir_z &= ANGLE_MASK;
                gte_lddp(Pos_y);
                gte_ldsv(&pP_ptr1->Cdir_x);
                ck  = pP_ptr1->Rot_x - pP_ptr1->Cdir_x + ANGLE_180;
                ck1 = pP_ptr1->Rot_y - pP_ptr1->Cdir_y + ANGLE_180;
                ck2 = pP_ptr1->Rot_z - pP_ptr1->Cdir_z + ANGLE_180;
                if (ck > ANGLE_360)
                {
                    pP_ptr1->Rot_x += (ck & 0x8000) ? ANGLE_360 : -ANGLE_360;
                }

                if (ck1 > ANGLE_360)
                {
                    pP_ptr1->Rot_y += (ck1 & 0x8000) ? ANGLE_360 : -ANGLE_360;
                }

                if (ck2 > ANGLE_360)
                {
                    pP_ptr1->Rot_z += (ck2 & 0x8000) ? ANGLE_360 : -ANGLE_360;
                }

                gte_gpf12_b();
                gte_lddp(ONE - Pos_y);
                gte_ldsv(&pP_ptr1->Rot_x);
                gte_gpl12();
                gte_stsv(&pP_ptr1->Cdir_x);
                RotMatrix((SVECTOR*)&pP_ptr1->Cdir_x, (MATRIX*)pP_ptr1->M);
            }
            Jp_flg >>= 1;
            pP_ptr1++;

            pJp->Hokan_flg--; // inside the loop: counted down once per part, not once per frame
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
    ULONG f_num;    // frame count of the move

    seq_ptr = (ULONG*)Seq_t_ptr + pEm->Move_no;
    f_num = *seq_ptr & 0xFFFF;
    if ((Late_flg & JOINT_LATE_DIR) != 0)
    {
        pEm->pNow_seq = seq_ptr = (ULONG*)(Seq_t_ptr + (*seq_ptr >> 16)) + (LONG)(f_num - pEm->Move_cnt - 1);
    }
    else
    {
        pEm->pNow_seq = seq_ptr = (ULONG*)(Seq_t_ptr + (*seq_ptr >> 16)) + pEm->Move_cnt;
    }
    return J_seq2(Kan_t_ptr, Seq_t_ptr, seq_ptr, Late_flg);
}

ULONG J_seq2(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg)
{
    ULONG TV0_old[3]; // saved Old_x/y/z
    ULONG Pk_w;       // low rotation bits carried into the root Rot_z
    ULONG Hk_flg;     // interpolation frames remaining (Hokan_flg)
    ULONG Parts_cnt;  // part count from the kan header
    ULONG Mv_frames;  // frame count of the move
    // 12-bit field masks of the packed rotation words, live across the unpack loop
    UINT Mask_fff000;
    UINT Mask_fff00;
    UINT Mask_fff0000;
    register UINT* pRot_w;   // cursor through the packed rotation words
    ENEMY_WORK* pEm;         // enemy being animated (G.pEm)
    PARTS_W* pP_ptr;         // current part; parts are 0xAC bytes apart
    register INT Parts_left; // parts left to unpack
    register INT Ipol_w;     // scratch: scaled root Y, later the blend weight
    register INT Fr_w;       // first word of the frame (root X and Y)
    UINT Cur_w;              // word read ahead of pRot_w
    UINT Unk3_w;             // top byte (Unk_03) of the packed word
    UINT Rot_xy8;            // rotation X/Y of the last part of the pass
    UINT Pk_w_ld;            // top byte (Unk_03) of the first packed word
    UINT Rot_xy;             // rotation X/Y of the root part
    MATRIX M0;               // previous rotation, the blend source
    SHORT* pRot_s;           // pointer to Rot_z of the next part (one PARTS_W is 0x56 shorts)
    MATRIX M1;               // new rotation, the blend target
    SHORT Rz_blk3;           // Rot_z of the third part of the pass
    // reserves 128 bytes of stack above M1; never read
    volatile INT Rsv[32];

    pEm = G.pEm;
    pRot_w = (UINT*)(Kan_t_ptr + ((KAN_HEAD*)Kan_t_ptr)->Bone_ofs);
    pRot_w += (*(UINT*)&((KAN_HEAD*)Kan_t_ptr)->Parts_cnt >> 0x12) * (SEQ_KEY_MASK & *pSeq_ptr);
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
        Ipol_w = (Late_flg & JOINT_LATE_RATE) * Hk_flg;
        TV0_old[0] = (INT)pP_ptr->Old_x;
        TV0_old[1] = (INT)pP_ptr->Old_y;
        TV0_old[2] = (INT)pP_ptr->Old_z;
        gte_ldIR0(ONE - Ipol_w);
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

    // unpacks 8 parts (9 words) per pass; pRot_s steps 0x56 shorts (one PARTS_W) per part
    Parts_left = Parts_cnt - 1;
    if (Parts_left != 0)
    {
        do
        {
            UINT Nxt_w; // word read ahead of pRot_w
            // one short-lived temporary per part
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
            // M0 = previous rotation, copied as five words through one temporary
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
            // M1 = new rotation of the part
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
    ULONG f_num;    // frame count of the move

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
