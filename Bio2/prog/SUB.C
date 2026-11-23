/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SUB.C
 */

#include "DEF\TYPES.H"
#include "MONITOR.H"
#include "ROOM.H"
#include "SLD.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include "SUB.H"
#include "EM_SUB.H"
#include "ESP_R.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "SELECT.H"
#include "DEF\FLAG.H"
#include "DEF\DIV_CK.H"

MEMORY_MANAGE Mem_man[8];           // free-work allocation table, filled by Get_work and searched by Free_work
MEMORY_MANAGE* pCmem_man = Mem_man; // next free slot in Mem_man

VOID Vram_clr(USHORT x, USHORT y, USHORT w, USHORT h)
{
    auto RECT Rect; // VRAM rectangle to clear

    Rect.x = x;
    Rect.y = y;
    Rect.w = w;
    Rect.h = h;
    ClearImage(&Rect, 0, 0, 0);
}

VOID Memcpy(VOID* p, VOID* q, LONG r)
{
    register ULONG end_adr; // address one past the last destination byte

    end_adr = (ULONG)((INT)p + r);
    do
    {
        *(UCHAR*)p = *(UCHAR*)q;
        p = (VOID*)((INT)p + 1);
        q = (VOID*)((INT)q + 1);
    } while ((ULONG)p < end_adr);
}

VOID Memclr(VOID* p, LONG r)
{
    do
    {
        *(ULONG*)p = 0;
        r--;
        p = (VOID*)((INT)p + 4);
    } while (r > 0);
}

VOID Mapping_tim(ULONG* pTim_Adr)
{
    auto TIM_IMAGE Tim_image; // TIM header parsed by ReadTIM
    register TIM_IMAGE* pTim; // parsed TIM (points at Tim_image)
    INT tp_cnt;               // texture pages spanned by the image width (64-halfword columns, rounded up)
    INT vram_base;            // VRAM X of the current texture page column
    RECT* pRect;              // VRAM destination rect of the image data
    SHORT vram_x;             // destination X, wrapped into the second page row when Ctpage >= 16

    OpenTIM(pTim_Adr);
    pTim = ReadTIM(&Tim_image);
    pRect = pTim->prect;
    vram_base = G.Ctpage * 0x40;
    if (G.Ctpage >= 0x10)
    {
        vram_x = vram_base - 0x400;
    }
    else
    {
        vram_x = vram_base;
    }
    pRect->x = vram_x;
    pTim->prect->y = (SHORT)((G.Ctpage >= 0x10) << 8);
    LoadImage(pTim->prect, pTim->paddr);
    tp_cnt = (INT)pTim->prect->w + 0x3F;
    if (tp_cnt < 0)
    {
        tp_cnt = (INT)pTim->prect->w + 0x7E;
    }
    G.Ctpage += (CHAR)(tp_cnt >> 6);
    if (pTim->caddr != (ULONG*)0)
    {
        pTim->crect->y = G.Cclut + 0x1E0;
        LoadImage(pTim->crect, pTim->caddr);
        G.Cclut += (CHAR)pTim->crect->h;
    }
    DrawSync(0);
}

ULONG Mapping_tmd(ULONG Mode, ULONG* pTmd_adr, ULONG Ctp, ULONG Ccl)
{
    register ULONG* pPrim;  // primitive cursor for the object being walked
    register ULONG* pPrim2; // start of the TMD primitive area (source of the relocation copy)
    register ULONG* pTmd;   // TMD object table
    register ULONG i;  // object index within the TMD
    register ULONG nObj;    // object count
    register ULONG nPoly;   // remaining primitives in the current object
    register ULONG Length;  // words per primitive of this object (3 or 4, alternating by object index)
    register ULONG Psize;   // total primitive data size in bytes
    register ULONG* pNp;    // object table entries: primitive count and primitive pointer, 7 words per object
    ULONG tmd_id;           // TMD id word, returned

    tmd_id = *pTmd_adr;

    mapModelingData(pTmd_adr + 1);

    nObj = pTmd_adr[2];
    pTmd_adr += 3;
    pTmd = pTmd_adr;

    pPrim2 = (ULONG*)pTmd[6];
    Psize = 0;

    Ctp <<= 16;
    Ccl <<= 22;

    for (i = 0; i < nObj; i++)
    {
        pNp = pTmd + 5;

        pPrim = (ULONG*)pNp[i * 7 + 1];
        nPoly = pNp[i * 7];
        Length = (i & 1) + 3;

        Psize += Length * nPoly * 4;

        while (nPoly)
        {
            pPrim[1] += Ctp;
            pPrim[0] += Ccl;

            pPrim += Length;
            nPoly--;
        }
    }

    if (Mode == 0)
    {
        // relocate the primitive data into the Prim_work_buf scratch area (top at 0x8018FFF0)
        pPrim = (ULONG*)(0x8018FFF0 - Psize);
        memcpy16(pPrim, pPrim2, Psize);

        for (i = 0; i < nObj; i++)
        {
            pNp = pTmd + 5;
            pNp[i * 7 + 1] = (ULONG)pPrim;
            nPoly = pNp[i * 7];
            Length = (i & 1) + 3;

            pPrim += Length * nPoly;
        }
    }
    return tmd_id;
}

VOID Set_view(LONG* pVp, LONG* pVr)
{
    auto MATRIX Mat;   // axis rotation built per step and multiplied into GsWSMATRIX
    register SHORT Sx; // sine of the current rotation angle
    register SHORT Cx; // cosine of the current rotation angle
    register LONG F1;  // distance from view point to reference point
    register LONG F2;  // distance in the xz plane
    register LONG Dx;  // reference minus view point, X
    register LONG Dy;  // reference minus view point, Y
    register LONG Dz;  // reference minus view point, Z
    auto VECTOR V;     // negated view point, rotated into the translation of GsWSMATRIX

    GsWSMATRIX = GsIDMATRIX;

    Dx = pVr[0] - pVp[0];
    Dy = pVr[1] - pVp[1];
    Dz = pVr[2] - pVp[2];

    // pitch: sine/cosine of the angle to the view point in the y/xz plane
    F1 = SquareRoot0(Dx * Dx + Dy * Dy + Dz * Dz);
    DIV_S(Sx, Dy << 12, F1);
    F2 = SquareRoot0(Dx * Dx + Dz * Dz);
    DIV_S(Cx, F2 << 12, F1);

    Mat = GsIDMATRIX;
    Mat.m[1][1] = Cx;
    Mat.m[2][2] = Cx;
    Mat.m[1][2] = -Sx;
    Mat.m[2][1] = Sx;
    MulMatrix(&GsWSMATRIX, &Mat);

    if (F2 != 0)
    {
        // yaw: sine/cosine of the angle to the view point in the xz plane
        DIV_S(Sx, Dx << 12, F2);
        DIV_S(Cx, Dz << 12, F2);
        Mat = GsIDMATRIX;
        Mat.m[0][0] = Cx;
        Mat.m[2][2] = Cx;
        Mat.m[0][2] = -Sx;
        Mat.m[2][0] = Sx;
        MulMatrix(&GsWSMATRIX, &Mat);
    }

    V.vx = -pVp[0];
    V.vy = -pVp[1];
    V.vz = -pVp[2];
    ApplyMatrixLV(&GsWSMATRIX, &V, (VECTOR*)&GsWSMATRIX.t);
}

VOID Set_light(VECTOR* pV)
{
    register LONG i;  // light index
    register LONG Dis;               // xz distance to the light, then the remaining attenuation range
    auto VECTOR Vec;                 // light position relative to pV (mode 0) or the light direction
    auto UCHAR Col[4];               // attenuated RGBA of the light
    register LIGHT_CUT_DATA* pLight; // light data of the current cut

    pLight = (G.pRoom)->pLight + G.SaveData.Cut_no;
    for (i = 0; i < 3; i++)
    {
        if (pLight->Mode[i] == 0)
        {
            Vec.vx = (pV->vx - (INT)pLight->Pos[i][0]) >> 4;
            Vec.vy = (pV->vy - (INT)pLight->Pos[i][1]) >> 4;
            Vec.vz = (pV->vz - (INT)pLight->Pos[i][2]) >> 4;
            Dis = SquareRoot0(Vec.vx * Vec.vx + Vec.vz * Vec.vz);
            Dis = (INT)(pLight->L[i] >> 4) - Dis;
            if (Dis < 0)
            {
                Dis = 0;
            }
            if (pLight->L[i] != 0)
            {
                Col[0] = pLight->Col[i][0] * Dis / (pLight->L[i] >> 4);
                Col[1] = pLight->Col[i][1] * Dis / (pLight->L[i] >> 4);
                Col[2] = pLight->Col[i][2] * Dis / (pLight->L[i] >> 4);
            }
            else
            {
                *(ULONG*)Col = 0;
            }
            Set_Light_data(i, &Vec, Col);
        }
        else
        {
            Vec.vx = (LONG)pLight->Pos[i][0];
            Vec.vy = (LONG)pLight->Pos[i][1];
            Vec.vz = (LONG)pLight->Pos[i][2];
            Set_Light_data(i, &Vec, pLight->Col[i]);
        }
    }
    SetBackColor((UINT)pLight->Ambient[0], (UINT)pLight->Ambient[1], (UINT)pLight->Ambient[2]);
}

VOID Set_Light_data(ULONG No, VECTOR* pLig, UCHAR* pRgb)
{
    auto VECTOR normVec;    // normalised light direction
    LIGHT_CUT_DATA* pLight; // light data of the current cut
    SHORT* pLm;             // row of LIGHTMATRIX for light No
    SHORT* pCm;             // column of COLORMATRIX for light No

    pLight = (G.pRoom)->pLight + G.SaveData.Cut_no;
    pLm = &LIGHTMATRIX.m[No][0];
    pCm = &COLORMATRIX.m[0][No];
    VectorNormal(pLig, &normVec);
    pLm[0] = normVec.vx * -(USHORT)pLight->Mag;
    pLm[1] = normVec.vy * -(USHORT)pLight->Mag;
    pLm[2] = normVec.vz * -(USHORT)pLight->Mag;
    pCm[0] = (USHORT)*pRgb << 4;
    pCm[3] = (USHORT)pRgb[1] << 4;
    pCm[6] = (USHORT)pRgb[2] << 4;
}

VOID Flg_on(ULONG* p, ULONG x)
{
    p[x >> 5] |= 0x80000000U >> (x & 0x1F);
}

VOID Flg_off(ULONG* p, ULONG x)
{
    p[x >> 5] &= ~(0x80000000U >> (x & 0x1F));
}

ULONG Flg_ck(ULONG* p, ULONG x)
{
    return p[x >> 5] & (0x80000000U >> (x & 0x1F));
}

VOID Rot_vector(SHORT dir, SVECTOR* p, SVECTOR* q)
{
    static SVECTOR Svec = { 0, 0, 0, 0 }; // scratch rotation angles; only vy is set
    static MATRIX Tmp_matrix;             // scratch rotation matrix
    register SHORT* pVy;                  // points at Svec.vy
    register MATRIX* pMat;                // alias for Tmp_matrix

    // set the direction into Svec.vy, then rotate using &Svec (one SHORT before pVy)
    pVy = &Svec.vy;
    *pVy = dir;
    pMat = &Tmp_matrix;
    RotMatrix((SVECTOR*)(pVy - 1), pMat);
    ApplyMatrixSV(pMat, p, q);
}

VOID Rot_vector_super(SHORT dir, MATRIX* pM, SVECTOR* p, SVECTOR* q)
{
    static SVECTOR Svec = { 0, 0, 0, 0 }; // scratch rotation angles; only vy is set
    static MATRIX Tmp_matrix;             // scratch rotation matrix
    register SHORT* pVy;                  // points at Svec.vy
    register MATRIX* pMat;                // alias for Tmp_matrix

    // set the direction into Svec.vy, then rotate using &Svec (one SHORT before pVy)
    pVy = &Svec.vy;
    *pVy = dir;
    pMat = &Tmp_matrix;
    RotMatrix((SVECTOR*)(pVy - 1), pMat);
    MulMatrix2(pM, pMat);
    ApplyMatrixSV(pMat, p, q);
}

VOID Rot_add_matrix(LONG* pPos, SHORT* pDir, MATRIX* pM, SVECTOR* Add_dir)
{
    auto MATRIX Mat;   // rotation built from Add_dir, then from the recovered pDir
    auto MATRIX Mat2;  // transpose of Mat
    auto SVECTOR Svec; // first column of pM
    auto VECTOR Vec;   // Svec rotated into the recovered frame, used to derive the Z rotation
    LONG ang;          // angle returned by ratan2
    INT m02;           // pM element [0][2]
    INT m12;           // pM element [1][2]
    INT ySq;           // square of the pitch sine
    INT x;             // pM element [2][2]
    INT sv_y;          // squared length, then the pitch sine

    Mat.t[0] = pPos[0];
    Mat.t[1] = pPos[1];
    Mat.t[2] = pPos[2];
    RotMatrix((SVECTOR*)Add_dir, &Mat);
    MulMatrix2(&Mat, (MATRIX*)pM);
    MatrixNormal((MATRIX*)pM, (MATRIX*)pM);

    m02 = (INT)pM->m[0][2];
    m12 = (INT)pM->m[1][2];
    x = (INT)pM->m[2][2];
    // sv_y holds the squared length first, then the quotient used as the pitch sine below
    sv_y = m02 * m02;
    sv_y += m12 * m12;
    sv_y += x * x;
    DIV_S(sv_y, m02 << 0xC, sv_y / 0x1000);

    ang = ratan2(-m12, x);
    *pDir = (SHORT)ang;

    ySq = sv_y * sv_y;
    if (ySq < 0)
    {
        ySq += 0xFFF;
    }
    ang = SquareRoot12(0x1000 - (ySq >> 0xC));
    ang = ratan2(sv_y, ang);
    pDir[1] = (SHORT)ang;
    pDir[2] = 0;

    Mat.t[0] = 0;
    Mat.t[1] = 0;
    Mat.t[2] = 0;
    RotMatrix((SVECTOR*)pDir, &Mat);
    TransposeMatrix(&Mat, &Mat2);

    Svec.vx = pM->m[0][0];
    Svec.vy = pM->m[1][0];
    Svec.vz = pM->m[2][0];
    ApplyMatrix(&Mat2, &Svec, &Vec);
    ang = ratan2(Vec.vy, Vec.vx);
    pDir[2] = (SHORT)ang;
}

VOID Set_front_pos(ENEMY_WORK* pEm)
{
    static SVECTOR Svec;     // scratch front offset vector
    register SVECTOR* pSvec; // alias for Svec
    INT Tmp;                 // front offset length in world units (Atd[0].W scaled)

    pSvec = &Svec;
    Tmp = (INT)((UINT)pEm->Atd[0].W * 0xB3) >> 7;
    Svec.vz = 0;
    pSvec->vx = (SHORT)Tmp;
    Rot_vector(pEm->Cdir_y, pSvec, pSvec);
    pEm->Fpos_x = pSvec->vx + (SHORT)pEm->Pos_x;
    pEm->Fpos_z = Svec.vz + (SHORT)pEm->Pos_z;
}

// these four functions switch the stack pointer between the main stack and the scratchpad; moving $sp
// itself can't be expressed in C, so each function stays inline asm with no C locals and no calls, so the
// epilogue never reloads sp from a frame built on the old stack

// saved main stack pointer; set by SetSpadStack, restored by ResetSpadStack
static ULONG* pStack_bak;

VOID SetSpadStack(VOID)
{
    G.System_flg |= SYS_SPAD_STACK;
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
    __asm__ volatile ("move $8, %0\n\tsw $29, 0($8)" : : "r"(&pStack_bak) : "$8", "memory");
    __asm__ volatile ("move $29, %0" : : "r"(0x1F8003FC));
#endif
}

VOID ResetSpadStack(VOID)
{
    G.System_flg &= ~SYS_SPAD_STACK;
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
    __asm__ volatile ("move $29, %0" : : "r"(pStack_bak));
#endif
}

VOID SetSpadStack2(VOID)
{
    G.System_flg &= ~SYS_SPAD_STACK;
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
    __asm__ volatile ("move $8, %0\n\tsw $29, 0($8)" : : "r"(&G.Sp_bak) : "$8", "memory");
    __asm__ volatile ("move $8, %0\n\tlw $29, 0($8)" : : "r"(&pStack_bak) : "$8");
#endif
}

VOID ResetSpadStack2(VOID)
{
    G.System_flg |= SYS_SPAD_STACK;
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
    __asm__ volatile ("move $8, %0\n\tlw $29, 0($8)" : : "r"(&G.Sp_bak) : "$8");
#endif
}

ULONG Get_work(VOID** p, ULONG Size)
{
    VOID* pFree;         // start of the block handed out
    MEMORY_MANAGE* pMem; // free Mem_man slot receiving the block

    pFree = G.pFree;
    if ((UCHAR*)G.pFree + Size < (UCHAR*)TASK2_STACK_TOP)
    {
        pMem = pCmem_man;
        *p = pFree;
        pMem->pAddress = pFree;
        G.pFree = (UCHAR*)G.pFree + Size;
        pCmem_man->Size = Size;
        do
        {
            pCmem_man++;
        } while (pCmem_man->pAddress != (VOID*)0);
        return (ULONG)pCmem_man;
    }
    return 1;
}

ULONG Free_work(VOID** p)
{
    register MEMORY_MANAGE* pMem; // Mem_man slot owning *p
    BOOL isBefore;                // slot lies before the next-free cursor pCmem_man
    ULONG Ret;                    // 0 on success, 1 if *p is not an allocated block

    pMem = Mem_man;
    while ((pMem->pAddress != *p) && (pMem != &Mem_man[8]))
    {
        pMem++;
    }
    if (pMem == &Mem_man[8])
    {
        Ret = 1;
    }
    else
    {
        *p = (VOID*)0;
        isBefore = (pMem < pCmem_man);
        pMem->pAddress = (VOID*)0;
        if (isBefore)
        {
            pCmem_man = pMem;
        }
        Ret = 0;
    }
    return Ret;
}
