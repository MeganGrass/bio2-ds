/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM_SUB.C
 */

#include "DEF\TYPES.H"
#include "CD.H"
#include "DEF\GTE_OPS.H"
#include "ROOM.H"
#include <ASM.H>
#include <INLINE_C.H>
#include <LIBCD.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <MALLOC.H>
#include <STDIO.H>
#include <STRINGS.H>
#include <TYPES.H>
#include "EM_SUB.H"
#include "JOINT.H"
#include "LINE_SCR.H"
#include "MAIN.H"
#include "DEF\DIV_CK.H"
#include "MD_SUB.H"
#include "SCE1.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "SUB.H"
#include "ESP_R.H"
#include "PLAYER.H"
#include "SPL.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"

// Frame record at Bone_adr: null-position vector at +0x06 (vx at +0x06, vy at +0x08, vz at +0x0A)
typedef struct tagKAN_BONE_REC
{
    USHORT dummy00[3];  // +0x00 .. +0x05 not read in this file
    SVECTOR Null_pos;   // +0x06 vx, +0x08 vy, +0x0A vz
} KAN_BONE_REC;

// byte access into packed primitive words (UV / CLUT / tpage fields)
#define PKT_GET8(p)     (*(CHAR*)(p))
#define PKT_SET8(p, v)  (*(CHAR*)(p) = (CHAR)(v))

// copy one SVECTOR as two 32-bit words (lw/sw pairs, not lwl/lwr)
#define COPY_SV8(d, s)  (((ULONG*)(d))[0] = ((ULONG*)(s))[0], ((ULONG*)(d))[1] = ((ULONG*)(s))[1])

// VECTOR.pad packs two 16-bit words: low = x, high = y
#define PAD_XY(x, y)        ((LONG)((ULONG)(USHORT)(x) | ((ULONG)(USHORT)(y) << 16)))

// 32-bit field of a MATRIX at byte offset ofs (MATRIX fields are addressed this way)
#define MTX_L(m, ofs)       (*(LONG*)((UCHAR*)(m) + (ofs)))

ULONG Hani_ck(VECTOR* pV, SHORT* pPxzhw)
{
    // pPxzhw is four SHORTs: x origin, z origin, x extent, z extent. Each axis is one unsigned compare:
    // (ULONG)(pos - origin) > (ULONG)extent is true when pos lies below the origin (the difference wraps to a
    // large unsigned value) or beyond origin + extent. Both axes are tested in one || condition with no result
    // local: any out-of-range test returns 0 and only the in-range fall-through returns 1.
    if ((ULONG)(pV->vx - pPxzhw[0]) > (ULONG)pPxzhw[2] || (ULONG)(pV->vz - pPxzhw[1]) > (ULONG)pPxzhw[3])
    {
        return 0;
    }
    return 1;
}

VOID Add_speedXZ(ENEMY_WORK* pEm, LONG muki)
{
    SVECTOR Sv;     // reused: facing Euler angle, then the rotated speed delta
    MATRIX M;       // facing rotation matrix (Cdir_y + muki)

    Sv.vx = 0;
    Sv.vy = pEm->Cdir_y + (SHORT)muki;
    Sv.vz = 0;
    RotMatrix(&Sv, &M);
    ApplyMatrixSV(&M, (SVECTOR*)&pEm->Spd_x, &Sv);
    pEm->Pos_x = pEm->Pos_x + (INT)Sv.vx;
    pEm->Pos_z = pEm->Pos_z + (INT)Sv.vz;
}

VOID Add_speedXYZ(ENEMY_WORK* pEm, LONG muki_y, LONG muki_z)
{
    SVECTOR Sv;     // reused: facing Euler angle, then the rotated speed delta
    MATRIX M;       // facing rotation matrix (Cdir_y/Cdir_z + muki_y/muki_z)

    Sv.vx = 0;
    Sv.vy = pEm->Cdir_y + (SHORT)muki_y;
    Sv.vz = pEm->Cdir_z + (SHORT)muki_z;
    RotMatrix(&Sv, &M);
    ApplyMatrixSV(&M, (SVECTOR*)&pEm->Spd_x, &Sv);
    pEm->Pos_x = pEm->Pos_x + (INT)Sv.vx;
    pEm->Pos_y = pEm->Pos_y + (INT)Sv.vy;
    pEm->Pos_z = pEm->Pos_z + (INT)Sv.vz;
}

VOID Add_speedXYZsuper(ENEMY_WORK* pEm, LONG muki_y, LONG muki_z)
{
    SVECTOR Sv;     // reused: facing Euler angle, then the rotated speed delta
    MATRIX M;       // facing rotation matrix (Cdir_y/Cdir_z + muki_y/muki_z)
    MATRIX Tm;      // M composed with the parent (pSuper) matrix

    Sv.vx = 0;
    Sv.vy = pEm->Cdir_y + (SHORT)muki_y;
    Sv.vz = pEm->Cdir_z + (SHORT)muki_z;
    RotMatrix(&Sv, (MATRIX*)&M);
    CompM((MATRIX*)pEm->pSuper, &M, &Tm);
    ApplyMatrixSV((MATRIX*)&Tm, (SVECTOR*)&pEm->Spd_x, &Sv);
    pEm->Pos_x = pEm->Pos_x + (INT)Sv.vx;
    pEm->Pos_y = pEm->Pos_y + (INT)Sv.vy;
    pEm->Pos_z = pEm->Pos_z + (INT)Sv.vz;
}

// Returns long: callers that keep the result in a long use it directly; callers that store it
// in a short narrow it themselves. This signature is relied on by call sites throughout the
// file and must not be changed.
LONG Direction_ck(LONG Hontai_x, LONG Hontai_z, LONG Target_x, LONG Target_z)
{
    SHORT Kakudo;   // computed direction (atan2 of ZZ/XX, in 0-0xFFF units)
    LONG XX;        // target x minus origin x
    LONG ZZ;        // target z minus origin z

    XX = (SHORT)Target_x - (SHORT)Hontai_x;
    ZZ = (SHORT)Target_z - (SHORT)Hontai_z;

    Kakudo = (0 < ZZ) ? 0xC00 : 0x400;

    if (XX)
    {
        // signed divide (catan takes the 4.12 ratio, then the quadrant offset and mask)
        Kakudo = catan((ZZ << 12) / XX);
        Kakudo = (((XX < 0) ? 0x800 : 0x1000) - Kakudo) & 0xFFF;
    }

    return Kakudo;
}

// Local calls in this file use the short-argument form of Direction_ck; the shared header
// keeps the long prototype for other callers, so this file re-exposes the short signature
// through a function-pointer cast.
#define Direction_ck ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck)

void Goto00(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir)
{
    register SHORT Dir;    // direction from pEm toward the target point
    USHORT Sa;             // heading error biased by Add_dir, tested against the turn window
    __complex__ unsigned long shifted_step;  // Add_dir << 16
    __complex__ long recovered_step;      // shifted_step arithmetic-shifted back down by 16
    // shifted_step holds Add_dir << 16 so its sign byte can be read back through the WORK_LH .hi.h
    // cast below; recovered_step holds that same value arithmetic-shifted back down by 16, recovering
    // the original signed Add_dir for the negation. Only __real__ of each is ever used -- declaring
    // them as __complex__ rather than plain scalars pins each one to its own dedicated register pair
    // for this shift/sign-test sequence.

    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, Vec_x, Vec_z);

    __real__ shifted_step = (ULONG)Add_dir << 16;
    __real__ recovered_step = (LONG)__real__ shifted_step >> 16;
    if ((SCHAR)((WORK_LH){ __real__ shifted_step >> 16 }).hi.h < 0)
    {
        Add_dir = -__real__ recovered_step;
        Dir = (Dir + 0x800) & 0xFFF;
    }

    Sa = Add_dir + (Dir - pEm->Cdir_y);
    if ((Sa & 0xFFF) < Add_dir * 2)
    {
        pEm->Cdir_y = Dir;
    }
    else
    {
        pEm->Cdir_y -= Add_dir;
        if ((Sa & 0xFFF) < 0x801)
        {
            pEm->Cdir_y = (__complex__ unsigned short)pEm->Cdir_y + ((__complex__ unsigned short)Add_dir + (__complex__ unsigned short)Add_dir);
        }
    }
}

LONG Goto00_ck(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir)
{
    SHORT Tgt_dir;    // direction from pEm to the target point
    ULONG Ang_err;    // heading error to the target, wrapped to 0..0xFFF

    Tgt_dir = Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)Vec_x, (SHORT)Vec_z);
    // Angle from the current heading to the target, biased by Add_dir and wrapped to 0..0xFFF.
    Ang_err = (USHORT)(Add_dir + (Tgt_dir - pEm->Cdir_y)) & 0xFFF;
    // Within twice the turn step of the target: no turn needed.
    if ((LONG)Ang_err < Add_dir * 2)
    {
        return 0;
    }
    // Past half a circle the target is on the other side: turn the other way.
    if (Ang_err > 0x800)
    {
        return -Add_dir;
    }
    return Add_dir;
}

void Goto01(ENEMY_WORK* pEm, SHORT Dir, SHORT Add_dir)
{
    USHORT Sa;    // heading error biased by Add_dir, tested against the turn window
    __complex__ unsigned long shifted_step;    // Add_dir << 16
    __complex__ long recovered_step;         // shifted_step arithmetic-shifted back down by 16
    // Same packing as Goto00 above: shifted_step holds Add_dir << 16 for the WORK_LH .hi.h sign test,
    // recovered_step holds it shifted back down to recover signed Add_dir for the negation. Only
    // __real__ of each is used; the __complex__ declaration pins each to its own register pair.

    __real__ shifted_step = (ULONG)Add_dir << 16;
    __real__ recovered_step = (LONG)__real__ shifted_step >> 16;
    if ((SCHAR)((WORK_LH){ __real__ shifted_step >> 16 }).hi.h < 0)
    {
        Add_dir = -__real__ recovered_step;
        Dir = (Dir + 0x800) & 0xFFF;
    }

    Sa = Add_dir + (Dir - pEm->Cdir_y);
    if ((Sa & 0xFFF) < Add_dir * 2)
    {
        pEm->Cdir_y = Dir;
    }
    else
    {
        pEm->Cdir_y -= Add_dir;
        if ((Sa & 0xFFF) < 0x801)
        {
            pEm->Cdir_y = (__complex__ unsigned short)pEm->Cdir_y + ((__complex__ unsigned short)Add_dir + (__complex__ unsigned short)Add_dir);
        }
    }
}

LONG Goto01_ck(ENEMY_WORK* pEm, LONG Dir, LONG Add_dir)
{
    ULONG Rot;    // heading error to Dir, wrapped to 0..0xFFF

    // Angle from the current heading to Dir, offset by Add_dir and wrapped to 0..0xFFF.
    // Only the low 12 bits of the sum are kept.
    Rot = (Add_dir + (Dir - (USHORT)pEm->Cdir_y)) & 0xFFF;
    // Within Add_dir of Dir on the positive side: no turn needed.
    if ((LONG)Rot < (SHORT)Add_dir * 2)
    {
        return 0;
    }
    // Past the half turn: turn the other way.
    if (Rot > 0x800)
    {
        return -(SHORT)Add_dir;
    }
    return (SHORT)Add_dir;
}

LONG Dir_pos_ck(VECTOR* pV, VECTOR* pP, SHORT Hed_dir, SHORT Hani_dir)
{
    SHORT Dir;    // direction from pV to pP

    Dir = Direction_ck((SHORT)pV->vx, (SHORT)pV->vz, (SHORT)pP->vx, (SHORT)pP->vz);
    return (((((INT)Dir - (INT)Hed_dir) + (INT)Hani_dir) & 0xFFFU) < (UINT)((INT)Hani_dir << 1)) ^ 1;
}

LONG L_pos_ckXZ(VECTOR* pV, VECTOR* pP, ULONG Ll)
{
    INT Dx;       // x distance between the two points
    INT Dz;       // z distance between the two points
    UINT Dist;    // planar distance between the two points

    Dx = pV->vx - pP->vx;
    Dz = pV->vz - pP->vz;
    Dist = SquareRoot0(Dx * Dx + Dz * Dz);
    return (UINT)(Dist < Ll);
}

LONG L_pos_ckXZM(MATRIX* pM, VECTOR* pP, ULONG Ll, SVECTOR* pSv)
{
    INT Dz;         // world-space z distance to pP
    UINT Dist;      // planar distance to pP
    INT Dx;         // world-space x distance to pP
    SVECTOR Sv;     // local copy of pSv's offset (zeroed if pSv is NULL)
    VECTOR V;       // Sv transformed by pM and translated, i.e. the tested world point

    // vx and vy are copied together as one word, vz separately.
    if (pSv == (SVECTOR*)0x0)
    {
        *(ULONG*)&Sv.vx = 0;
        Sv.vz = 0;
    }
    else
    {
        *(ULONG*)&Sv.vx = *(ULONG*)&pSv->vx;
        Sv.vz = pSv->vz;
    }
    ApplyMatrix((MATRIX*)pM, &Sv, &V);
    V.vx += pM->t[0];
    V.vy += pM->t[1];
    V.vz += pM->t[2];
    Dx = V.vx - pP->vx;
    Dz = V.vz - pP->vz;
    Dist = SquareRoot0(Dx * Dx + Dz * Dz);
    return (UINT)(Dist < Ll);
}

UCHAR Cdir_ck(ENEMY_WORK* pEm, ENEMY_WORK* pT)
{
    return ((((INT)pT->Cdir_y - (INT)pEm->Cdir_y) + 0x400) & 0xFFF) < 0x800;
}

UCHAR Cdir_ck2(ENEMY_WORK* pEm, ENEMY_WORK* pT)
{
    SHORT Dir;    // direction from pEm to pT

    Dir = Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)pT->Pos_x, (SHORT)pT->Pos_z);
    return ((((INT)pT->Cdir_y - (INT)Dir) + 0x400) & 0xFFF) < 0x800;
}

ULONG Gacha_ch(VOID)
{
    return (UINT)((G.Key_trg & (KEY_AIM | KEY_RUN | KEY_AIM_FIRE | KEY_UP | KEY_RIGHT | KEY_DOWN | KEY_LEFT)) != 0);
}

ULONG Sikai_ck(ENEMY_WORK* pEm, VECTOR* pTa, LONG Han, VECTOR* pAi)
{
    LONG Dir;           // facing direction from pEm toward pAi
    ULONG x;            // x distance from pEm to pAi
    ULONG z;            // z distance from pEm to pAi
    ULONG L;            // planar distance from pEm to pAi
    SVECTOR Sv;         // scratch rotation-input vector
    MATRIX M;           // reused: sight rotation matrix, then the corner cross-product matrix
    MATRIX M1;          // target-corner matrix for the cross-product containment test
    SVECTOR Sck0;       // sight hitbox's far-edge offset (L rotated along facing)
    SVECTOR Sck1;       // sight hitbox's half-width offset (Han rotated along facing)
    SVECTOR Tp0;        // target position relative to hitbox corner 0
    SVECTOR Tp1;        // target position relative to hitbox corner 1
    SVECTOR Tp2;        // target position relative to hitbox corner 2

    Dir = (SHORT)Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)pAi->vx, (SHORT)pAi->vz);
    x = pEm->Pos_x - pAi->vx;
    z = pEm->Pos_z - pAi->vz;
    L = SquareRoot0(x * x + z * z);

    // rotation for the sight direction; Sck0 = (L,0,0) rotated, Sck1 = (0,0,Han) rotated
    *(LONG*)&Sv = Dir << 16;
    Sv.vz = 0;
    RotMatrix(&Sv, &M);
    *(LONG*)&Sv = L;
    ApplyMatrixSV(&M, &Sv, &Sck0);
    *(LONG*)&Sv = 0;
    Sv.vz = Han;
    ApplyMatrixSV(&M, &Sv, &Sck1);

    *(LONG*)&Tp0 = pTa->vx - (pEm->Pos_x + Sck1.vx);
    Tp0.vz = pTa->vz - (Sck1.vz + pEm->Pos_z);
    *(LONG*)&Tp1 = pTa->vx - (pEm->Pos_x - Sck1.vx);
    Tp1.vz = pTa->vz - (pEm->Pos_z - Sck1.vz);
    *(LONG*)&Tp2 = pTa->vx - (Tp0.vx + Sck0.vx);
    Tp2.vz = pTa->vz - (Tp0.vz + Sck0.vz);

    *(LONG*)&M.m[0][0] = Sck0.vx;
    M.m[0][2] = Sck0.vz;
    M.m[1][0] = Sck1.vx;
    *(LONG*)&M.m[1][1] = (USHORT)Sck1.vz << 16;

    M1.m[0][0] = Tp0.vx;
    M1.m[0][1] = Tp2.vx;
    *(LONG*)&M1.m[0][2] = Tp1.vx;
    *(LONG*)&M1.m[1][1] = 0;
    M1.m[2][0] = Tp0.vz;
    M1.m[2][1] = Tp2.vz;
    M1.m[2][2] = Tp1.vz;

    MulMatrix0(&M, &M1, &M);

    if ((M.m[0][0] & 0x8000) != (M.m[0][1] & 0x8000)
     && (M.m[1][0] & 0x8000) != (M.m[1][2] & 0x8000))
    {
        return 1;
    }
    return 0;
}

VOID Set_base_pos(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg)
{
    MATRIX m;           // facing (Cdir_y) rotation matrix for pPm
    SVECTOR sv;         // null-point offset, rotated in place into world space
    SVECTOR* pSv;       // alias for &sv
    MATRIX* pM;         // alias for &m
    ENEMY_WORK* pPm;    // grabbing enemy (G.pEm), whose base position is being set

    pPm = G.pEm;
    pSv = &sv;
    pM = &m;
    get_null_pos(pSv, R_flg, Kan, Seq);
    m = GsIDMATRIX;
    RotMatrixY((INT)pPm->Cdir_y, pM);
    ApplyMatrixSV(pM, pSv, pSv);
    pPm->Base_pos_x = (SHORT)pPm->Pos_x - pSv->vx;
    pPm->Base_pos_y = (SHORT)pPm->Pos_y - pSv->vy;
    pPm->Base_pos_z = (SHORT)pPm->Pos_z - pSv->vz;
    pEm->Base_pos_x = pPm->Base_pos_x;
    pEm->Base_pos_y = pPm->Base_pos_y;
    pEm->Base_pos_z = pPm->Base_pos_z;
}

VOID Null_pos_set(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg)
{
    MATRIX m;        // facing (Cdir_y) rotation matrix for pEm
    SVECTOR sv;      // null-point offset, rotated in place into world space
    SVECTOR* pSv;    // alias for &sv
    MATRIX* pM;      // alias for &m

    pSv = &sv;
    pM = &m;
    get_null_pos(pSv, R_flg, Kan, Seq);
    m = GsIDMATRIX;
    RotMatrixY((INT)pEm->Cdir_y, pM);
    ApplyMatrixSV(pM, pSv, pSv);
    pEm->Pos_x = (INT)pEm->Base_pos_x + (INT)sv.vx;
    pEm->Pos_y = (INT)pEm->Base_pos_y + (INT)sv.vy;
    pEm->Pos_z = (INT)pEm->Base_pos_z + (INT)sv.vz;
}

VOID get_null_pos(SVECTOR* pSv, ULONG R_flg, ULONG Kan, ULONG Seq)
{
    ENEMY_WORK* pEm;    // grabbing enemy (G.pEm)
    ULONG* pSeq_ptr;    // current/next frame's sequence record
    ULONG no;           // unused; reserves a register
    ULONG f_num;        // this sequence's frame count
    UINT Rec_hi;        // bone-record stride (words), from the Kan header
    INT Bone_adr;       // this frame's bone record address, for its Null_pos field

    pEm = G.pEm;
    pSeq_ptr = (ULONG*)Seq + pEm->Move_no;
    f_num = *pSeq_ptr & 0xFFFF;
    if (R_flg != 0)
    {
        pSeq_ptr = (ULONG*)(Seq + (*pSeq_ptr >> 0x10)) + (LONG)(f_num - (UINT)pEm->Move_cnt - 1);
    }
    else
    {
        pSeq_ptr = (ULONG*)(Seq + (*pSeq_ptr >> 0x10)) + (UINT)pEm->Move_cnt;
    }
    Bone_adr = Kan + ((KAN_HEAD*)Kan)->Bone_ofs;
    Rec_hi = ((KAN_HEAD*)Kan)->Rec_hi;
    while ((*pSeq_ptr & 0x8000) != 0)
    {
        pSeq_ptr++;
    }
    Bone_adr += (Rec_hi >> 2) * (*pSeq_ptr & 0xFFF) * 4;
    pSv->vx = ((KAN_BONE_REC*)Bone_adr)->Null_pos.vx;
    pSv->vy = (SHORT)*(INT*)&((KAN_BONE_REC*)Bone_adr)->Null_pos.vy;
    pSv->vz = ((KAN_BONE_REC*)Bone_adr)->Null_pos.vz;
}

VOID Spd_get(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg)
{
    ULONG* pSeq_t_ptr;      // this motion's sequence table base
    ULONG* pSeq_ptr;        // current/next frame's sequence record
    ULONG f_num;            // this sequence's frame count
    SHORT Spd_x;            // this frame's raw x speed, from the keyframe data
    SHORT Spd_y;            // this frame's raw y speed, from the keyframe data
    SHORT Spd_z;            // this frame's raw z speed, from the keyframe data
    ULONG Ws;               // keyframe record stride (words), from the Kan header
    ULONG* pData_ptr;       // keyframe data pointer for this sequence's frame

    pSeq_t_ptr = (ULONG*)Seq;
    pSeq_ptr = pSeq_t_ptr + pEm->Move_no;
    f_num = *pSeq_ptr & 0xFFFF;
    if (R_flg != 0)
    {
        pSeq_ptr = (ULONG*)((ULONG)pSeq_t_ptr + (*pSeq_ptr >> 0x10)) + (LONG)(f_num - (UINT)pEm->Move_cnt - 1);
    }
    else
    {
        pSeq_ptr = (ULONG*)((ULONG)pSeq_t_ptr + (*pSeq_ptr >> 0x10)) + (UINT)pEm->Move_cnt;
    }
    pData_ptr = (ULONG*)(Kan + ((USHORT*)Kan)[1]);
    Ws = ((const ULONG*)Kan)[1] >> 0x12;
    pData_ptr += Ws * (*pSeq_ptr & 0xFFF);
    Spd_x = ((SHORT*)pData_ptr)[3];
    Spd_y = pData_ptr[2];
    Spd_z = pData_ptr[2] >> 0x10;
    if (pEm->Move_cnt == 0)
    {
        *(LONG*)&pEm->Spd_base_x = 0;
        pEm->Spd_base_z = 0;
        if (R_flg != 0)
        {
            pEm->Spd_base_x = Spd_x;
            pEm->Spd_base_y = Spd_y;
            pEm->Spd_base_z = Spd_z;
            pSeq_ptr = pSeq_t_ptr + pEm->Move_no;
            pSeq_ptr = (ULONG*)((ULONG)pSeq_t_ptr + (*pSeq_ptr >> 0x10));
            pData_ptr = (ULONG*)(Kan + ((USHORT*)Kan)[1]);
            pData_ptr += Ws * (*pSeq_ptr & 0xFFF);
            pEm->Spd_base_x += pData_ptr[1] >> 0x10;
            pEm->Spd_base_y += pData_ptr[2];
            pEm->Spd_base_z += pData_ptr[2] >> 0x10;
        }
    }
    pEm->Spd_x = Spd_x - pEm->Spd_base_x;
    pEm->Spd_y = Spd_y - pEm->Spd_base_y;
    pEm->Spd_z = Spd_z - pEm->Spd_base_z;
    *(LONG*)&pEm->Spd_base_x = Spd_x | (Spd_y << 0x10);
    pEm->Spd_base_z = Spd_z;
}

UCHAR Rnd(VOID)
{
    WORK_LH Work0;    // random word viewed as low/high halves
    USHORT c;         // byte taken from the random word, added into the low half and stored to the high half
    Work0.l = G.Random;

    Work0.hi.low += (c = (G.Random >> 7) & 0xFF);
    Work0.hi.h = c;
    G.Random = Work0.l;

    return Work0.hi.low;
}

VOID Em_seq_sound(ENEMY_WORK* pEm)
{
    if ((*pEm->pNow_seq & 0x8000000) != 0)
    {
        Snd_se_enem((UCHAR)(*pEm->pNow_seq >> 0x1C), pEm);
    }
}

VOID Tex_Ani_move(TEX_MOVE_DATA* T_data, TEX_MOVE_SEQ* T_seq, DR_MOVE* Prim, UCHAR* Set_timer, UCHAR* Set_seq_no)
{
    UCHAR Timer_val;        // frame delay counter until the next texture-move step
    TEX_MOVE_DATA* Td;      // this step's texture-move data row (T_data[T_seq[...].Tbl_no])
    UINT Tpage;             // reused: base texture page, then widened with the Saki offset
    UINT Off_v;             // v-coordinate/CLUT offset for the alternate (0x10+) page range
    RECT Rect;              // source rect for the SetDrawMove upload

    Timer_val = *Set_timer;
    if (Timer_val == 0)
    {
        Timer_val = *Set_seq_no;
        *Set_seq_no = Timer_val + 1;
        if (T_seq[(UCHAR)(Timer_val + 1)].Tbl_no == 0xFF)
        {
            *Set_seq_no = 0;
        }
        *Set_timer = T_seq[*Set_seq_no].Timer;
        Tpage = (UINT)(G.pEm)->Tpage;
        Td = T_data + T_seq[*Set_seq_no].Tbl_no;
        Off_v = 0;
        if (0xF < Tpage)
        {
            Tpage -= 0x10;
            Off_v = 0x100;
        }
        Tpage <<= 6;
        Rect.x = (USHORT)Td->Mo_u + (SHORT)(Tpage + (USHORT)Td->Moto_tpage * 0x40);
        Rect.y = (USHORT)Td->Mo_v + (SHORT)Off_v;
        Rect.w = (SHORT)Td->Mo_w;
        Rect.h = (SHORT)Td->Mo_h;
        // Tpage is not read after this point, so the Saki page offset is added into it first
        Tpage += Td->Saki_tpage * 0x40;
        SetDrawMove((DR_MOVE*)Prim, &Rect, Tpage + (UINT)Td->Sa_u, Td->Sa_v | Off_v);
        addPrim(G.Ot2[G.Cbuf_id], Prim);
        do
        {
            Timer_val = *Set_timer;
        } while (0);
    }
    *Set_timer = Timer_val - 1;
}

VOID Foot_set_pl(ENEMY_WORK* pEm, ULONG Mode, ULONG Foot_no)
{
    PARTS_W* pP_ptr;    // walking enemy-part pointer, through the chosen foot's chain
    MATRIX Mat;         // accumulated world matrix down to the chosen foot part
    LONG x;             // world x offset between Mat and the foot's actual Workm
    LONG z;             // world z offset between Mat and the foot's actual Workm

    pP_ptr = pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &Mat);
    CompM(&Mat, (MATRIX*)pP_ptr[1].M, &Mat);
    pP_ptr += Foot_no * 3 + 4;
    CompM(&Mat, (MATRIX*)pP_ptr[-2].M, &Mat);
    CompM(&Mat, (MATRIX*)pP_ptr[-1].M, &Mat);
    CompM(&Mat, (MATRIX*)pP_ptr->M, &Mat);
    if (Mode == 0)
    {
        pEm->Pos_x = pEm->Pos_x - (Mat.t[0] - pP_ptr->Workm.t[0]);
        pEm->Pos_z = pEm->Pos_z - (Mat.t[2] - pP_ptr->Workm.t[2]);
    }
    else
    {
        x = Mat.t[0] - pP_ptr->Workm.t[0];
        z = Mat.t[2] - pP_ptr->Workm.t[2];
        pEm->Spd_x = (SHORT)SquareRoot0(x * x + z * z);
    }
}

VOID Kage_work_init(VOID)
{
    KAGE_WORK* pK;          // walking shadow-work pointer
    UCHAR* pTpage;          // &G.Player.Tpage (Tpage at [0], Clut at [1])
    ULONG       i;          // shadow-slot countdown (50 slots)
    POLY_FT4* p;            // this slot's template primitive (Prim[0])
    USHORT      Vram_id;    // GetTPage/GetClut result for the primitive

    // One KAGE_WORK per shadow: Prim[0] is the template, Prim[1] gets a copy.
    pK = G.Kage;
    i = 0x32;
    // Tpage is at [0], Clut at [1].
    pTpage = &G.Player.Tpage;
    do
    {
        p = &pK->Prim[0];
        pK->Be_flg = 0;
        *(ULONG*)&p->r0 = 0x808080;        // r0,g0,b0
        SetPolyFT4(p);
        SetSemiTrans(p, 1);
        Vram_id = GetTPage(1, 2, (pTpage[0] - 0xE) * 0x40, 0x100);
        p->tpage = Vram_id;
        Vram_id = GetClut(0, pTpage[1] + 0x1E2);
        p->clut = Vram_id;
        p->u0 = 0x62;  p->v0 = 0xE1;            // u0,v0
        p->u1 = 0x7E;  p->v1 = 0xE1;            // u1,v1
        p->u2 = 0x62;  p->v2 = 0xFF;            // u2,v2
        p->u3 = 0x7E;  p->v3 = 0xFF;            // u3,v3
        Memcpy(&pK->Prim[1], p, 0x28);
        pK++;
        i--;
    } while (i != 0);
}

VOID Kage_work9_init(VOID)
{
    KAGE_WORK9* pK;         // walking 9-tile shadow-work pointer
    ULONG       i;          // shadow-slot countdown (5 slots)

    pK = G.Kage9;
    i = 5;
    do
    {
        pK->Be_flg = 0;
        i--;
        pK++;
    } while (i != 0);
}

VOID Kage_work_set(ULONG* pK, ULONG Off, ULONG Half, ULONG Color, VECTOR* pPos)
{
    KAGE_WORK* pKw;     // walking shadow-slot scan pointer, then the claimed slot
    INT Left_cnt;       // free-slot scan countdown (50 slots), 0 means none free

    // first free slot: scan up to 50 entries, Left_cnt reaches 0 when all are in use
    pKw = G.Kage;
    Left_cnt = 0x32;
    while (pKw->Be_flg != 0)
    {
        Left_cnt--;
        if (Left_cnt == 0)
        {
            break;
        }
        pKw++;
    }
    if (Left_cnt == 0)
    {
        *pK = 0;
    }
    else
    {
        *pK = (ULONG)pKw;
        pKw->Be_flg = 5;
        pKw->pPos = pPos;
        if (Color != 0)
        {
            *(UINT*)&pKw->Prim[0].r0 = (*(UINT*)&pKw->Prim[0].r0 & 0xFF000000) | Color;
            *(UINT*)&pKw->Prim[1].r0 = (*(UINT*)&pKw->Prim[1].r0 & 0xFF000000) | Color;
        }
        else
        {
            *(UINT*)&pKw->Prim[0].r0 = (*(UINT*)&pKw->Prim[0].r0 & 0xFF000000) | 0x808080;
            *(UINT*)&pKw->Prim[1].r0 = (*(UINT*)&pKw->Prim[1].r0 & 0xFF000000) | 0x808080;
        }
        // Off_x and Off_z, Half_x and Half_z are each written as one 32-bit word.
        *(ULONG*)&pKw->Off_x = Off;
        *(ULONG*)&pKw->Half_x = Half;
    }
}

// Each KAGE_WORK element receives the same 4 (u,v) pairs on Prim[0] and on Prim[1].
#define KAGE_UV_PRIM(w, p, A, B, C, D, E, F, G, H) (w).Prim[p].u0 = (A); (w).Prim[p].v0 = (B); (w).Prim[p].u1 = (C); (w).Prim[p].v1 = (D); (w).Prim[p].u2 = (E); (w).Prim[p].v2 = (F); (w).Prim[p].u3 = (G); (w).Prim[p].v3 = (H)
#define KAGE_UV(w, A, B, C, D, E, F, G, H) KAGE_UV_PRIM(w, 0, A, B, C, D, E, F, G, H); KAGE_UV_PRIM(w, 1, A, B, C, D, E, F, G, H)

VOID Kage_work9_set(ULONG* pK, ULONG Off, ULONG Half, ULONG Color, VECTOR* pPos)
{
    KAGE_WORK9* pK9;    // claimed 9-tile shadow slot
    KAGE_WORK* pKw;     // walking tile scan/init pointer
    INT i;              // reused free-slot scan countdown, then the 9-tile init loop counter

    // first free KAGE_WORK9 entry (0..4)
    pK9 = G.Kage9;
    i = 5;
    while (pK9->Be_flg != 0)
    {
        if (--i == 0)
        {
            break;
        }
        pK9++;
    }
    if (i == 0)
    {
        return;
    }
    pK9->Be_flg = 7;

    // first free KAGE_WORK entry (0..40); on failure release the KAGE_WORK9 entry
    i = 41;
    pKw = G.Kage;
    while (pKw->Be_flg != 0)
    {
        if (--i == 0)
        {
            break;
        }
        pKw++;
    }
    if (i == 0)
    {
        pK9->Be_flg = 0;
        *pK = 0;
        return;
    }
    *pK = (ULONG)pK9;
    pK9->pKw_top = pKw;
    // the packed (x,z) pairs are stored as 32-bit words
    *(ULONG*)&pK9->Off_x = Off;
    *(ULONG*)&pK9->Half_x = Half;
    pK9->pPos = pPos;

    // the 9 consecutive KAGE_WORK elements that make up the shadow
    i = 9;
    do
    {
        pKw->Be_flg = 2;
        if (Color != 0)
        {
            *(UINT*)&pKw->Prim[0].r0 = (*(UINT*)&pKw->Prim[0].r0 & 0xFF000000) | Color;
            *(UINT*)&pKw->Prim[1].r0 = (*(UINT*)&pKw->Prim[1].r0 & 0xFF000000) | Color;
        }
        i--;
        pKw++;
    }
    while (i != 0);

    pKw -= 9;   // back to the first of the 9 elements

    KAGE_UV(*pKw, 0x62,0xE1, 0x6B,0xE1, 0x62,0xEB, 0x6B,0xEB);
    pKw++;
    KAGE_UV(*pKw, 0x6B,0xE1, 0x74,0xE1, 0x6B,0xEB, 0x74,0xEB);
    pKw++;
    KAGE_UV(*pKw, 0x74,0xE1, 0x7E,0xE1, 0x74,0xEB, 0x7E,0xEB);
    pKw++;
    KAGE_UV(*pKw, 0x62,0xEB, 0x6B,0xEB, 0x62,0xF5, 0x6B,0xF5);
    pKw++;
    KAGE_UV(*pKw, 0x6B,0xEB, 0x74,0xEB, 0x6B,0xF5, 0x74,0xF5);
    pKw++;
    KAGE_UV(*pKw, 0x74,0xEB, 0x7E,0xEB, 0x74,0xF5, 0x7E,0xF5);
    pKw++;
    KAGE_UV(*pKw, 0x62,0xF5, 0x6B,0xF5, 0x62,0xFF, 0x6B,0xFF);
    pKw++;
    KAGE_UV(*pKw, 0x6B,0xF5, 0x74,0xF5, 0x6B,0xFF, 0x74,0xFF);
    pKw++;
    KAGE_UV(*pKw, 0x74,0xF5, 0x7E,0xF5, 0x74,0xFF, 0x7E,0xFF);
    pKw++;
}

VOID MulKage(KAGE_WORK* pKw, SHORT Grand, SHORT Dir_y, ULONG Flg)
{
    MATRIX Rot_m;       // facing (Dir_y) rotation matrix
    SVECTOR Off_sv;     // shadow's local offset (Off_x/Off_z), before rotation
    SVECTOR Rot_sv;     // shadow's offset rotated into world space

    if ((pKw == 0) || (pKw->Be_flg == 0))
    {
        return;
    }

    // identity matrix, stored as five 32-bit words
    *(INT*)&Rot_m.m[0][0] = 0x1000;
    *(INT*)&Rot_m.m[0][2] = 0;
    *(INT*)&Rot_m.m[1][1] = 0x1000;
    *(INT*)&Rot_m.m[2][0] = 0;
    *(INT*)&Rot_m.m[2][2] = 0x1000;
    RotMatrixY(Dir_y, &Rot_m);

    // Off_x is stored as a 32-bit word (vx = Off_x, vy = its sign)
    *(INT*)&Off_sv.vx = pKw->Off_x;
    Off_sv.vz = pKw->Off_z;
    ApplyMatrixSV(&Rot_m, &Off_sv, &Rot_sv);

    pKw->Dir_y = Dir_y;
    pKw->Pos_x = Rot_sv.vx + pKw->pPos->vx;
    pKw->Pos_y = Grand;
    pKw->Pos_z = Rot_sv.vz + pKw->pPos->vz;

    pKw->Be_flg |= 4;
    if (Flg)
    {
        pKw->Be_flg &= ~4;
    }
}

VOID Kage_work_sort(VOID)
{
    MATRIX Mx;              // shadow's local matrix: RotY(Dir_y) with its position as translation
    MATRIX M2;              // shadow's world-space matrix (GsWSMATRIX composed with Mx)
    SVECTOR P0;             // shadow quad corner 0
    SVECTOR P1;             // shadow quad corner 1
    SVECTOR P2;             // shadow quad corner 2
    SVECTOR P3;             // shadow quad corner 3
    ULONG Otz;              // this shadow's ordering-table depth entry
    ULONG* Ot_base;         // current display buffer's ordering table base (G.Ot1[Cbuf_id])
    ULONG i;                // shadow-slot countdown (50 slots)
    ULONG* x0;              // scratch pointer to the primitive's x0 field
    ULONG* x1;              // scratch pointer to the primitive's x1 field
    ULONG* x2;              // scratch pointer to the primitive's x2 field
    KAGE_WORK* pKw;         // walking shadow-work pointer
    VECTOR Pos;             // shadow position (Mx.t), for the Hit_ck_point4 clip test
    POLY_FT4* pFt4;         // this shadow's primitive (double-buffered)
    VCUT* Cccut;            // current view-cut clip data (G.Cccut)
    LONG Hx;                // pKw->Half_x snapshot, used to build the quad's x corners

    i = 50;

    pKw = G.Kage;
    Ot_base = G.Ot1[G.Cbuf_id];
    Cccut = G.Cccut;

    for (;;)
    {
        if ((pKw->Be_flg & 4) != 0)
        {
            if (!(pKw->Be_flg & 8))
            {
                // local matrix: RotY(Dir_y) with the shadow position as translation; 0x1000 is the matrix unit (held in s6)
                *(LONG*)&Mx.m[0][0] = 0x1000;
                *(LONG*)&Mx.m[0][2] = 0;
                *(LONG*)&Mx.m[1][1] = 0x1000;
                *(LONG*)&Mx.m[2][0] = 0;
                *(LONG*)&Mx.m[2][2] = 0x1000;
                RotMatrixY(pKw->Dir_y, &Mx);
                Mx.t[0] = pKw->Pos_x;
                Mx.t[1] = pKw->Pos_y;
                Mx.t[2] = pKw->Pos_z;
                CompM(&GsWSMATRIX, &Mx, &M2);
                SetRotMatrix(&M2);
                SetTransMatrix(&M2);

                // quad corners; the x corners are stored as 32-bit words (vy = sign of vx)
                Hx = pKw->Half_x;
                *(LONG*)&P0.vx = ~Hx - 1;
                P0.vz = pKw->Half_z;
                *(LONG*)&P1.vx = Hx;
                P1.vz = pKw->Half_z;
                *(LONG*)&P2.vx = *(LONG*)&P0.vx;
                P2.vz = ~pKw->Half_z - 1;
                *(LONG*)&P3.vx = *(LONG*)&P1.vx;
                P3.vz = P2.vz;

                Pos = *(VECTOR*)Mx.t;
                pFt4 = &pKw->Prim[G.Cbuf_id];

                if (Hit_ck_point4(&Pos, Cccut))
                {
                    // project the 4 corners into this shadow's primitive
                    gte_ldv3(&P0, &P1, &P2);
                    x0 = (ULONG*)&pFt4->x0;
                    x1 = (ULONG*)&pFt4->x1;
                    gte_rtpt_b();
                    x2 = (ULONG*)&pFt4->x2;
                    gte_stsxy3(x0, x1, x2);
                    gte_ldv0(&P3);
                    gte_rtps();
                    x0 = (ULONG*)&pFt4->x3;
                    gte_stsxy(x0);
                    gte_avsz4();
                    gte_stotz(&Otz);

                    // clamp the depth to the 0x1FFF table limit
                    if ((ULONG)(-(-Otz + 0x2000UL) + 0x2000UL) >= 0x2000)
                    {
                        Otz = 0x1FFF;
                    }

                    // link the primitive into ordering table of the current buffer (G.Ot1[Cbuf_id])
                    addPrim(Ot_base + (Otz >> 3), pFt4);
                }
            }
        }
        pKw++;
        if (!--i)
        {
            break;
        }
    }
}

VOID Kage_work9_sort(VOID)
{
    MATRIX Tm;                   // shadow's local matrix: RotY(Dir_y) with its position as translation
    MATRIX Tm1;                  // shadow's world-space matrix (GsWSMATRIX composed with Tm)
    SVECTOR P0;                  // current sub-tile quad corner 0, reassigned per j
    SVECTOR P1;                  // current sub-tile quad corner 1, reassigned per j
    SVECTOR P2;                  // current sub-tile quad corner 2, reassigned per j
    SVECTOR P3;                  // current sub-tile quad corner 3, reassigned per j
    register SHORT Half_x;       // pKw->Half_x snapshot
    register LONG x0;            // outer shadow quad's left x
    register LONG x1;            // one-third interpolated x, dividing the shadow into 3x3 sub-tiles
    register LONG x2;            // two-thirds interpolated x
    register LONG x3;            // outer shadow quad's right x
    register LONG z0;            // outer shadow quad's near z
    register LONG z1;            // one-third interpolated z
    register LONG z2;            // two-thirds interpolated z
    register LONG z3;            // outer shadow quad's far z
    register ULONG otz;          // this sub-tile's ordering-table depth entry
    ULONG p;                     // unused RotAverage4 output slot (passed twice as a dummy)
    ULONG* ot;                   // current display buffer's ordering table base (G.Ot1[Cbuf_id])
    ULONG i;                     // shadow-slot countdown (5 slots)
    register ULONG j;            // sub-tile index, counts down from 9
    register KAGE_WORK9* pKw;    // walking 9-tile shadow-work pointer
    VECTOR Tv0;                  // shadow position (Tm.t), for the Hit_ck_point4 clip test
    register KAGE_WORK* pK;      // walking sub-tile primitive-work pointer (pKw->pKw_top)
    register POLY_FT4* pFt4;     // this sub-tile's primitive

    i = 5;
    pKw = G.Kage9;
    ot = (ULONG*)G.Ot1[G.Cbuf_id];

    for (;;)
    {
        if (pKw->Be_flg & 4)
        {
            *(LONG*)&Tm.m[0][0] = 0x1000;
            *(LONG*)&Tm.m[0][2] = 0;
            *(LONG*)&Tm.m[1][1] = 0x1000;
            *(LONG*)&Tm.m[2][0] = 0;
            *(LONG*)&Tm.m[2][2] = 0x1000;
            RotMatrixY(pKw->Dir_y, &Tm);
            Tm.t[0] = pKw->Pos_x;
            Tm.t[1] = pKw->Pos_y;
            Tm.t[2] = pKw->Pos_z;
            CompM(&GsWSMATRIX, &Tm, &Tm1);
            SetRotMatrix(&Tm1);
            SetTransMatrix(&Tm1);

            Half_x = pKw->Half_x;

            *(LONG*)&P0.vx = (USHORT)~Half_x - 1;
            P0.vz = pKw->Half_z;
            *(LONG*)&P1.vx = Half_x;
            P1.vz = pKw->Half_z;
            *(LONG*)&P2.vx = (USHORT)~Half_x - 1;
            P2.vz = ~pKw->Half_z - 1;
            *(LONG*)&P3.vx = Half_x;
            P3.vz = P2.vz;

            x0 = P0.vx;
            z0 = P0.vz;
            x3 = P3.vx;
            z3 = P3.vz;
            x1 = (x3 - x0) / 3 + x0;
            z1 = (z3 - z0) / 3 + z0;
            x2 = (x3 - x0) / 3 * 2 + x0;
            z2 = (z3 - z0) / 3 * 2 + z0;

            Tv0 = *(VECTOR*)Tm.t;
            pK = pKw->pKw_top;

            if (Hit_ck_point4(&Tv0, G.Cccut))
            {
                j = 9;
                do
                {
                    switch (j)
                    {
                    case 3:
                        P0.vx = x0; P0.vz = z2; P1.vx = x1; P1.vz = z2;
                        P3.vx = x1; P3.vz = z3; P2.vx = x0; P2.vz = z3;
                        break;
                    case 6:
                        P0.vx = x0; P0.vz = z1; P1.vx = x1; P1.vz = z1;
                        P3.vx = x1; P3.vz = z2; P2.vx = x0; P2.vz = z2;
                        break;
                    case 1: P0.vx = x2; P1.vx = x3; P3.vx = x3; P2.vx = x2; break;
                    case 4: P0.vx = x2; P1.vx = x3; P3.vx = x3; P2.vx = x2; break;
                    case 7: P0.vx = x2; P1.vx = x3; P3.vx = x3; P2.vx = x2;
                        break;
                    case 2: P0.vx = x1; P1.vx = x2; P3.vx = x2; P2.vx = x1; break;
                    case 5: P0.vx = x1; P1.vx = x2; P3.vx = x2; P2.vx = x1; break;
                    case 8: P0.vx = x1; P1.vx = x2; P3.vx = x2; P2.vx = x1;
                        break;
                    case 9:
                        P0.vx = x0; P0.vz = z0; P1.vx = x1; P1.vz = z0;
                        P3.vx = x1; P3.vz = z1; P2.vx = x0; P2.vz = z1;
                    }

                    pFt4 = &pK->Prim[G.Cbuf_id];
                    otz = RotAverage4(&P0, &P1, &P2, &P3, (LONG*)&pFt4->x0, (LONG*)&pFt4->x1,
                        (LONG*)&pFt4->x2, (LONG*)&pFt4->x3, (LONG*)&p, (LONG*)&p);

                    if (otz >= 0x20)
                    {
                        otz -= 0x20;
                    }
                    if (otz >= 0x2000)
                    {
                        otz = 0x1FFF;
                    }

                    addPrim(ot + (otz >> 3), pFt4);

                    pK++;
                } while (--j);
            }
            pKw++;
        }
        else
        {
            pKw++;
        }
        if (!--i)
        {
            break;
        }
    }
}

VOID Kage_work_color_set(ULONG* pK, ULONG Color)
{
    *(UINT*)&((KAGE_WORK*)pK)->Prim[0].r0 = (*(UINT*)&((KAGE_WORK*)pK)->Prim[0].r0 & 0xFF000000) | Color;
    *(UINT*)&((KAGE_WORK*)pK)->Prim[1].r0 = (*(UINT*)&((KAGE_WORK*)pK)->Prim[1].r0 & 0xFF000000) | Color;
}

VOID Kage_work9_color_set(ULONG* pK, ULONG Color)
{
    KAGE_WORK* pPrim;    // shadow slot being colored
    CHAR cnt;            // slots remaining, counts down from 9

    cnt = 9;
    pPrim = (KAGE_WORK*)pK[6];
    do
    {
        cnt = cnt + -1;
        *(UINT*)&pPrim->Prim[0].r0 = (*(UINT*)&pPrim->Prim[0].r0 & 0xFF000000) | Color;
        *(UINT*)&pPrim->Prim[1].r0 = (*(UINT*)&pPrim->Prim[1].r0 & 0xFF000000) | Color;
        pPrim++;
    } while (cnt != 0);
}

VOID Texture_Move(MODEL_WORK* pMw, USHORT tex_page, ULONG mvmu, SHORT clut_plus)
{
    POLY_GT3* pGt3;     // walking GT3 (triangle) primitive pointer
    POLY_GT4* pGt4;     // walking GT4 (quad) primitive pointer
    UINT Poly_cnt;      // remaining primitive count, counts down
    UINT Prev_cnt;      // GT3 loop continuation flag: count before this iteration's decrement
    UINT Poly_n;        // total primitive count, used only for the initial zero check
    UINT Prev_cnt2;     // GT4 loop continuation flag: count before this iteration's decrement

    pGt3 = (POLY_GT3*)pMw->pPacket;
    pGt4 = (POLY_GT4*)pMw->pPacket2;
    Poly_cnt = pMw->pTmd[5] * 2;
    Poly_n = Poly_cnt;
    Poly_cnt--;
    if (Poly_n != 0)
    {
        do
        {
            pGt3->u0 += mvmu;
            pGt3->v0 += mvmu >> 16;
            pGt3->u1 += mvmu;
            pGt3->v1 += mvmu >> 16;
            pGt3->u2 += mvmu;
            pGt3->v2 += mvmu >> 16;
            pGt3->tpage = (pGt3->tpage & 0xFFE0) | (tex_page & 0x1F);
            pGt3->clut = (pGt3->clut & 0x803F) | clut_plus << 6;
            pGt3++;
            Prev_cnt = Poly_cnt;
            Poly_cnt--;
        } while (Prev_cnt != 0);
    }
    Poly_cnt = pMw->pTmd2[5] * 2;
    Poly_n = Poly_cnt;
    Poly_cnt--;
    if (Poly_n != 0)
    {
        do
        {
            pGt4->u0 += mvmu;
            pGt4->v0 += mvmu >> 16;
            pGt4->u1 += mvmu;
            pGt4->v1 += mvmu >> 16;
            pGt4->u2 += mvmu;
            pGt4->v2 += mvmu >> 16;
            pGt4->u3 += mvmu;
            pGt4->v3 += mvmu >> 16;
            pGt4->tpage = (pGt4->tpage & 0xFFE0) | (tex_page & 0x1F);
            pGt4->clut = (pGt4->clut & 0x803F) | clut_plus << 6;
            pGt4++;
            Prev_cnt2 = Poly_cnt;
            Poly_cnt--;
        } while (Prev_cnt2 != 0);
    }
}

VOID Texture_Move_GT3(MODEL_WORK* pMw, USHORT tex_page, ULONG mvmu, SHORT clut_plus, UCHAR* pPoly_no)
{
    POLY_GT3* gt3;      // this index's GT3 primitive (double-buffered pair)
    ULONG* pPkt;        // packet base (pMw->pPacket)
    UINT Poly_cnt;      // remaining index-list entries, counts down
    UINT Prev_cnt;      // loop continuation flag: count before this iteration's decrement
    UINT Poly_n;        // total index-list entry count, used only for the initial zero check

    pPkt = pMw->pPacket;
    Poly_cnt = *pPoly_no++;
    Poly_n = Poly_cnt;
    Poly_cnt--;
    if (Poly_n != 0)
    {
        do
        {
            // two GT3 primitives (0x28 bytes each) per index in the list
            gt3 = (POLY_GT3*)((INT)pPkt + (UINT)*pPoly_no * 0x50);
            pPoly_no++;
            gt3->u0 += mvmu;
            gt3->v0 += mvmu >> 16;
            gt3->u1 += mvmu;
            gt3->v1 += mvmu >> 16;
            gt3->u2 += mvmu;
            gt3->v2 += mvmu >> 16;
            gt3->tpage = (gt3->tpage & 0xFFE0) | (tex_page & 0x1F);
            gt3->clut = (gt3->clut & 0x803F) | clut_plus << 6;
            gt3++;
            gt3->u0 += mvmu;
            gt3->v0 += mvmu >> 16;
            gt3->u1 += mvmu;
            gt3->v1 += mvmu >> 16;
            gt3->u2 += mvmu;
            gt3->v2 += mvmu >> 16;
            gt3->tpage = (gt3->tpage & 0xFFE0) | (tex_page & 0x1F);
            gt3->clut = (gt3->clut & 0x803F) | clut_plus << 6;
            Prev_cnt = Poly_cnt;
            Poly_cnt--;
        } while (Prev_cnt != 0);
    }
}

VOID Texture_Move_GT4(MODEL_WORK* pMw, USHORT tex_page, ULONG mvmu, SHORT clut_plus, UCHAR* pPoly_no)
{
    CHAR Du;            // this call's u delta, narrowed to signed byte
    CHAR Dv;            // this call's v delta, narrowed to signed byte
    UINT Poly_cnt;      // remaining index-list entries, counts down
    UINT Prev_cnt;      // loop continuation flag: count before this iteration's decrement
    POLY_GT4* pGt4;     // this index's GT4 primitive (double-buffered pair)
    ULONG* pPkt;        // packet base (pMw->pPacket2)

    Poly_cnt = (UINT)*pPoly_no;
    pPkt = pMw->pPacket2;
    if (Poly_cnt != 0)
    {
        pPoly_no++;
        Poly_cnt--;
        do
        {
            // Each model polygon owns two consecutive GT4 packets (double buffer)
            pGt4 = (POLY_GT4*)((INT)pPkt + (UINT)*pPoly_no * 0x68);
            pPoly_no++;
            Prev_cnt = Poly_cnt;
            Poly_cnt--;
            Du = (CHAR)mvmu;
            Dv = (CHAR)(mvmu >> 0x10);
            PKT_SET8(&pGt4->u0, (CHAR)pGt4->u0 + Du);
            PKT_SET8(&pGt4->v0, PKT_GET8(&pGt4->v0) + Dv);
            PKT_SET8(&pGt4->u1, (CHAR)pGt4->u1 + Du);
            PKT_SET8(&pGt4->v1, PKT_GET8(&pGt4->v1) + Dv);
            PKT_SET8(&pGt4->u2, (CHAR)pGt4->u2 + Du);
            PKT_SET8(&pGt4->v2, PKT_GET8(&pGt4->v2) + Dv);
            PKT_SET8(&pGt4->u3, (CHAR)pGt4->u3 + Du);
            PKT_SET8(&pGt4->v3, PKT_GET8(&pGt4->v3) + Dv);
            pGt4->tpage = (pGt4->tpage & 0xFFE0) | (tex_page & 0x1F);
            pGt4->clut = (pGt4->clut & 0x803F) | clut_plus << 6;
            pGt4++;
            PKT_SET8(&pGt4->u0, (CHAR)pGt4->u0 + Du);
            PKT_SET8(&pGt4->v0, PKT_GET8(&pGt4->v0) + Dv);
            PKT_SET8(&pGt4->u1, (CHAR)pGt4->u1 + Du);
            PKT_SET8(&pGt4->v1, PKT_GET8(&pGt4->v1) + Dv);
            PKT_SET8(&pGt4->u2, (CHAR)pGt4->u2 + Du);
            PKT_SET8(&pGt4->v2, PKT_GET8(&pGt4->v2) + Dv);
            PKT_SET8(&pGt4->u3, (CHAR)pGt4->u3 + Du);
            PKT_SET8(&pGt4->v3, PKT_GET8(&pGt4->v3) + Dv);
            pGt4->tpage = (pGt4->tpage & 0xFFE0) | (tex_page & 0x1F);
            pGt4->clut = (pGt4->clut & 0x803F) | clut_plus << 6;
        } while (Prev_cnt != 0);
    }
}

// Scale the UV coords of selected GT4 polys (by index list pPoly_no) by 1/Late around the
// offset Ouv (u in the low half, v in the high).
VOID Texture_Move_GT4_up(MODEL_WORK* pMw, ULONG Late, ULONG Ouv, UCHAR* pPoly_no)
{
    ULONG Ov;           // Ouv's v component (high 16 bits)
    ULONG Ovm;          // Ov scaled by 1/Late (12-bit fixed point)
    ULONG Ou;           // Ouv's u component (low 16 bits)
    ULONG Oum;          // Ou scaled by 1/Late (12-bit fixed point)
    ULONG Du;           // rounding remainder added back to each scaled u
    ULONG Dv;           // rounding remainder added back to each scaled v
    UINT Poly_cnt;      // remaining index-list entries, counts down
    UINT Poly_n;        // total index-list entry count, used only for the initial zero check
    UINT Prev_cnt;      // loop continuation flag: count before this iteration's decrement
    POLY_GT4* gt4;      // this index's GT4 primitive (double-buffered pair)
    ULONG* pPkt;        // packet base (pMw->pPacket2)

    // Du/Dv: rounding remainder of the original UV after the 1/Late scale (12-bit fixed point)
    Ov = Ouv >> 16;
    Ovm = (Ov << 12) / Late;
    Ou = Ouv & 0xFFFF;
    Oum = (Ou << 12) / Late;
    Poly_cnt = *pPoly_no++;
    pPkt = pMw->pPacket2;
    Dv = Ovm >> 12;
    Dv = Ov - Dv;
    Du = Oum >> 12;
    Du = Ou - Du;
    Poly_n = Poly_cnt;
    Poly_cnt--;
    if (Poly_n != 0)
    {
        do
        {
            // two GT4 primitives (0x34 bytes each) per index in the list
            gt4 = (POLY_GT4*)((INT)pPkt + (UINT)*pPoly_no * 0x68);
            pPoly_no++;
            gt4->u0 = ((gt4->u0 << 12) / Late >> 12) + Du;
            gt4->v0 = ((gt4->v0 << 12) / Late >> 12) + Dv;
            gt4->u1 = ((gt4->u1 << 12) / Late >> 12) + Du;
            gt4->v1 = ((gt4->v1 << 12) / Late >> 12) + Dv;
            gt4->u2 = ((gt4->u2 << 12) / Late >> 12) + Du;
            gt4->v2 = ((gt4->v2 << 12) / Late >> 12) + Dv;
            gt4->u3 = ((gt4->u3 << 12) / Late >> 12) + Du;
            gt4->v3 = ((gt4->v3 << 12) / Late >> 12) + Dv;
            gt4++;
            gt4->u0 = ((gt4->u0 << 12) / Late >> 12) + Du;
            gt4->v0 = ((gt4->v0 << 12) / Late >> 12) + Dv;
            gt4->u1 = ((gt4->u1 << 12) / Late >> 12) + Du;
            gt4->v1 = ((gt4->v1 << 12) / Late >> 12) + Dv;
            gt4->u2 = ((gt4->u2 << 12) / Late >> 12) + Du;
            gt4->v2 = ((gt4->v2 << 12) / Late >> 12) + Dv;
            gt4->u3 = ((gt4->u3 << 12) / Late >> 12) + Du;
            gt4->v3 = ((gt4->v3 << 12) / Late >> 12) + Dv;
            Prev_cnt = Poly_cnt;
            Poly_cnt--;
        } while (Prev_cnt != 0);
    }
}

void Rot_neck(ENEMY_WORK* pPm, SHORT Cdir_y)
{
    PARTS_W* pP_ptr;                   // this enemy's neck part (pPm->pSin_parts_ptr[Neck_no])
    PARTS_W* pEm_p_ptr;                // look-at target's neck part
    SVECTOR Rot;                       // look-at rotation toward V_point, clamped per axis below
    SHORT Add_dir;                     // per-axis max turn step, from the neck's Free data
    SHORT Hani;                        // reused: per-axis turn-range limit, then the clamped turn-step test value
    SHORT* pNow_rot;                   // per-axis accumulated neck rotation (PARTS_NECK_FREE_WORK N_rot_*)
    SHORT Sin_y;                       // this enemy's own root Cdir_y (pPm->pSin_parts_ptr->Cdir_y)
    ENEMY_WORK* pEm;                   // look-at target enemy (pPm->pEnemy_neck)
    VECTOR V_point;                    // look-at target point (target's neck, or a custom point)
    __complex__ long signed_values;    // __real__ is reused in sequence as a scratch term (first
    // Cdir_y+0x80, then Sin_y); __imag__ latches Neck_point_y minus the real term computed at that
    // point, held for reuse later in the same expression (line ~1371) -- packing both into one
    // register pair carries the two scratch values through the chain of reassignments without a
    // second local

    if (pPm->Neck_flg & NECK_FLG_DISABLE)
    {
        return;
    }

    pEm = (ENEMY_WORK*)pPm->pEnemy_neck;

    pP_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
    pEm_p_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
    Sin_y = pPm->pSin_parts_ptr->Cdir_y;

    V_point = *(VECTOR*)pEm_p_ptr->Workm.t;

    if (pPm->Neck_flg & NECK_FLG_CUSTOM_TARGET)
    {
        V_point.vy = pPm->Neck_point_y;
        V_point.vx = pPm->Neck_point_x;
        V_point.vz = pPm->Neck_point_z;

        if ((USHORT)V_point.vy == 0x8000)
        {
            pEm_p_ptr = &G.pEnemy[V_point.vx]->pSin_parts_ptr[G.pEnemy[V_point.vx]->Neck_no];

            if (V_point.vx == 0x15)
            {
                pEm_p_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
            }

            V_point = *(VECTOR*)pEm_p_ptr->Workm.t;
        }
    }

    Neck_Dir_ZY((VECTOR*)pP_ptr->Workm.t, &V_point, &Rot, Cdir_y + Sin_y);

    if (pPm->Neck_flg & NECK_FLG_FIXED_ANGLE)
    {
        Rot.vx = 0;
        Rot.vy = Sin_y + (pPm->Neck_point_y + Cdir_y);
        Rot.vz = pPm->Neck_point_z;
    }

    if (pPm->Neck_flg & NECK_FLG_YAW_TURN_AWAY)
    {
        if (pPm->Neck_point_z == 0)
        {
            pPm->Neck_point_z = 1;
            pPm->Neck_point_y = Sin_y + (((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->L_rot_y + (SHORT)(Cdir_y - 0x80));
        }
        Rot.vy = pPm->Neck_point_y;
    }

    if (pPm->Neck_flg & NECK_FLG_LOCK_BODY_YAW)
    {
        Rot.vy = Sin_y + (Cdir_y + pP_ptr->Cdir_y);
    }

    if (pPm->Neck_flg & NECK_FLG_FREEZE_PITCH)
    {
        Rot.vz = pP_ptr->Cdir_z;
    }

    if (pPm == pEm && !(pPm->Neck_flg & NECK_FLG_SCE_SPEED))
    {
        Rot.vy = Sin_y + (Cdir_y + pP_ptr->Cdir_y);
        Rot.vz = pP_ptr->Cdir_z;
    }

    Add_dir = ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->Add_dir_y;
    Hani = ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->L_rot_y;

    if (pPm->Neck_flg & NECK_FLG_SCE_SPEED)
    {
        Add_dir = ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->Sce_add_dir_y;
    }

    if (((Rot.vy - Cdir_y - Sin_y + Hani) & 0xFFF) > Hani * 2)
    {
        if ((Rot.vy - Cdir_y - Sin_y) & 0x800)
        {
            Rot.vy = (Cdir_y + Sin_y) - Hani;
        }
        else
        {
            Rot.vy = Hani + (Cdir_y + Sin_y);
        }
    }

    pNow_rot = &((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_y;
    Hani = (Add_dir + (Rot.vy - (*pNow_rot + (Sin_y + (Cdir_y + pP_ptr->Cdir_y))))) & 0xFFF;

    *pNow_rot -= Add_dir;
    if (!(Hani & 0x800))
    {
        *pNow_rot += Add_dir << 1;
    }

    if (Hani < Add_dir * 2)
    {
        *pNow_rot = Rot.vy - (Sin_y + (Cdir_y + pP_ptr->Cdir_y));

        if (pPm->Neck_flg & NECK_FLG_YAW_TURN_AWAY)
        {
            if (--pPm->Neck_point_x == 0)
            {
                pPm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
            }

            do { __real__ signed_values = Cdir_y; } while (0); do { __imag__ signed_values = pPm->Neck_point_y; __real__ signed_values += 0x80; __imag__ signed_values -= __real__ signed_values; } while (0); do { __real__ signed_values = Sin_y; } while (0); __real__ signed_values -= __imag__ signed_values; pPm->Neck_point_y = Sin_y + (Cdir_y + __real__ signed_values);
        }
    }

    pP_ptr->Cdir_y += *pNow_rot;

    if (pPm->Neck_flg & NECK_FLG_PITCH_TURN_AWAY)
    {
        if (pPm->Neck_point_z == 0)
        {
            pPm->Neck_point_z = 1;
            pPm->Neck_point_y = ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->L_rot_z;
        }
        Rot.vz = pPm->Neck_point_y;
    }

    Add_dir = ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->Add_dir_z;
    Hani = ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->L_rot_z;

    if (pPm->Neck_flg & NECK_FLG_SCE_SPEED)
    {
        Add_dir = ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->Sce_add_dir_z;
    }

    if (((Rot.vz + Hani) & 0xFFF) > Hani * 2)
    {
        if (Rot.vz & 0x800)
        {
            Rot.vz = -Hani;
        }
        else
        {
            Rot.vz = Hani;
        }
    }

    pNow_rot = &((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_z;
    Hani = (Add_dir + (Rot.vz - (pP_ptr->Cdir_z + *pNow_rot))) & 0xFFF;

    *pNow_rot -= Add_dir;
    if (!(Hani & 0x800))
    {
        *pNow_rot += Add_dir << 1;
    }

    if (Hani < Add_dir * 2)
    {
        *pNow_rot = Rot.vz - pP_ptr->Cdir_z;

        if (pPm->Neck_flg & NECK_FLG_PITCH_TURN_AWAY)
        {
            if (Rot.vz)
            {
                if (--pPm->Neck_point_x == 0)
                {
                    pPm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
                }

                pPm->Neck_point_y = 0;
            }

            if ((pPm->Neck_flg & NECK_FLG_PITCH_TURN_AWAY) && Rot.vz == 0)
            {
                pPm->Neck_point_y = ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->L_rot_z;
            }
        }
    }

    pP_ptr->Cdir_z += *pNow_rot;

    RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);

    pP_ptr->Cdir_y -= ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_y;
    pP_ptr->Cdir_z -= *pNow_rot;
}

VOID Rot_neck_em(ENEMY_WORK* pPm, SHORT Cdir_y)
{
    UINT Own_neck_no;           // pPm's neck part index
    UINT Enemy_neck_no;         // look-at target's neck part index
    USHORT Body_dir_y;          // pPm's root body facing (pOwn_parts->Cdir_y)
    PARTS_W* pEn_parts;         // look-at target's parts array
    PARTS_W* pEn_p;             // look-at target's neck part
    SHORT Vel;                  // reused: Free[4] turn velocity, then the Free[0]-Spd_lim scratch
    PARTS_W* pOwn_parts;        // pPm's parts array
    PARTS_W* pOwn_p;            // pPm's neck part
    UINT Ang_dif;               // look-at yaw turn needed, relative to the current facing
    SHORT Free_dif;             // turn-step-vs-limit test value (wrapped to 12 bits below)
    UINT Free_dif12;            // Free_dif masked to 12 bits
    UINT Spd_lim;               // neck turn-speed limit (Free[2], or Free[6] under NECK_FLG_SCE_SPEED)
    ENEMY_WORK* pNeck_enemy;    // look-at target enemy (pPm->pEnemy_ptr)
    SHORT Dir_sum;              // Cdir_y + Body_dir_y, the combined world facing offset
    SVECTOR Neck_rot;           // computed look-at rotation (yaw/pitch), clamped per axis below
    VECTOR Neck_tgt;            // look-at target world position (target's neck part)

    if ((pPm->Neck_flg & NECK_FLG_DISABLE) == 0)
    {
        Own_neck_no = pPm->Neck_no;
        pOwn_parts = pPm->pSin_parts_ptr;
        pOwn_p = &pOwn_parts[Own_neck_no];
        pNeck_enemy = (ENEMY_WORK*)pPm->pEnemy_ptr;
        Enemy_neck_no = pNeck_enemy->Neck_no;
        Body_dir_y = pOwn_parts->Cdir_y;
        pEn_parts = pNeck_enemy->pSin_parts_ptr;
        pEn_p = &pEn_parts[Enemy_neck_no];
        Neck_tgt = *(VECTOR*)pEn_p->Workm.t;
        Dir_sum = Cdir_y + Body_dir_y;
        Neck_Dir_ZY((VECTOR*)pOwn_p->Workm.t, &Neck_tgt, &Neck_rot, Dir_sum);
        if ((pPm->Neck_flg & NECK_FLG_LOCK_BODY_YAW) != 0)
        {
            Neck_rot.vy = Cdir_y + pOwn_p->Cdir_y + Body_dir_y;
        }
        if (pPm == pNeck_enemy)
        {
            Neck_rot.vy = Cdir_y + pOwn_p->Cdir_y + Body_dir_y;
            Neck_rot.vz = 0;
        }
        Spd_lim = (USHORT)pOwn_p->Free[2];
        Vel = pOwn_p->Free[4];
        if ((pPm->Neck_flg & NECK_FLG_SCE_SPEED) != 0)
        {
            Spd_lim = (UCHAR)pOwn_p->Free[6];
        }
        Ang_dif = (Neck_rot.vy - Cdir_y) - (SHORT)Body_dir_y;
        if ((INT)((Ang_dif + Vel) & 0xFFF) > Vel * 2)
        {
            if ((Ang_dif & 0x800) == 0)
            {
                Neck_rot.vy = Vel + Dir_sum;
            }
            else
            {
                Neck_rot.vy = Dir_sum - Vel;
            }
        }
        Free_dif = Spd_lim + ((USHORT)Neck_rot.vy - ((Cdir_y + (USHORT)pOwn_p->Cdir_y + Body_dir_y) + (USHORT)pOwn_p->Free[0]));
        Vel = pOwn_p->Free[0] - Spd_lim;
        Free_dif12 = Free_dif & 0xFFF;
        pOwn_p->Free[0] = Vel;
        if ((Free_dif & 0x800) == 0)
        {
            pOwn_p->Free[0] = Vel + Spd_lim * 2;
        }
        if ((INT)Free_dif12 < (INT)(Spd_lim << 0x10) >> 0xF)
        {
            pOwn_p->Free[0] = Neck_rot.vy - (Cdir_y + pOwn_p->Cdir_y + Body_dir_y);
        }
        pOwn_p->Cdir_y += pOwn_p->Free[0];
        RotMatrix((SVECTOR*)&pOwn_p->Cdir_x, (MATRIX*)pOwn_p->M);
        pOwn_p->Cdir_y = pOwn_p->Cdir_y - pOwn_p->Free[0];
    }
}

VOID Rot_neck_em_n(ENEMY_WORK* pPm, SHORT Cdir_y, SHORT* pDir)
{
    UINT Own_neck_no;           // pPm's neck part index
    UINT Enemy_neck_no;         // look-at target's neck part index
    USHORT Body_dir_y;          // pPm's root body facing (pOwn_parts->Cdir_y)
    PARTS_W* pEn_parts;         // look-at target's parts array
    PARTS_W* pEn_p;             // look-at target's neck part
    SHORT Vel;                  // reused: Free[4] turn velocity, then the Free[0]-Spd_lim scratch
    PARTS_W* pOwn_parts;        // pPm's parts array
    PARTS_W* pOwn_p;            // pPm's neck part
    UINT Ang_dif;               // look-at yaw turn needed, relative to the current facing
    SHORT Free_dif;             // turn-step-vs-limit test value (wrapped to 12 bits below)
    UINT Free_dif12;            // Free_dif masked to 12 bits
    UINT Spd_lim;               // neck turn-speed limit (Free[2], or Free[6] under NECK_FLG_SCE_SPEED)
    ENEMY_WORK* pNeck_enemy;    // look-at target enemy (pPm->pEnemy_ptr)
    SHORT Dir_sum;              // Cdir_y + Body_dir_y, the combined world facing offset
    SVECTOR Neck_rot;           // computed look-at rotation (yaw/pitch), clamped per axis below
    VECTOR Neck_tgt;            // look-at target world position (target's neck part)

    if ((pPm->Neck_flg & NECK_FLG_DISABLE) == 0)
    {
        Own_neck_no = pPm->Neck_no;
        pOwn_parts = pPm->pSin_parts_ptr;
        pOwn_p = &pOwn_parts[Own_neck_no];
        pNeck_enemy = (ENEMY_WORK*)pPm->pEnemy_ptr;
        Enemy_neck_no = pNeck_enemy->Neck_no;
        Body_dir_y = pOwn_parts->Cdir_y;
        pEn_parts = pNeck_enemy->pSin_parts_ptr;
        pEn_p = &pEn_parts[Enemy_neck_no];
        Neck_tgt = *(VECTOR*)pEn_p->Workm.t;
        Dir_sum = Cdir_y + Body_dir_y;
        Neck_Dir_ZY((VECTOR*)pOwn_p->Workm.t, &Neck_tgt, &Neck_rot, Dir_sum);
        if ((pPm->Neck_flg & NECK_FLG_LOCK_BODY_YAW) != 0)
        {
            Neck_rot.vy = Cdir_y + pOwn_p->Cdir_y + Body_dir_y;
        }
        if (pPm == pNeck_enemy)
        {
            Neck_rot.vy = Cdir_y + pOwn_p->Cdir_y + Body_dir_y;
            Neck_rot.vz = 0;
        }
        Spd_lim = (USHORT)pOwn_p->Free[2];
        Vel = pOwn_p->Free[4];
        if ((pPm->Neck_flg & NECK_FLG_SCE_SPEED) != 0)
        {
            Spd_lim = (UCHAR)pOwn_p->Free[6];
        }
        Ang_dif = (Neck_rot.vy - Cdir_y) - (SHORT)Body_dir_y;
        if ((INT)((Ang_dif + Vel) & 0xFFF) > Vel * 2)
        {
            if ((Ang_dif & 0x800) == 0)
            {
                Neck_rot.vy = Vel + Dir_sum;
            }
            else
            {
                Neck_rot.vy = Dir_sum - Vel;
            }
        }
        Free_dif = Spd_lim + ((USHORT)Neck_rot.vy - ((USHORT)pOwn_p->Free[0] + (Cdir_y + (USHORT)pOwn_p->Cdir_y + Body_dir_y)));
        Vel = pOwn_p->Free[0] - Spd_lim;
        Free_dif12 = Free_dif & 0xFFF;
        pOwn_p->Free[0] = Vel;
        if ((Free_dif & 0x800) == 0)
        {
            pOwn_p->Free[0] = Vel + Spd_lim * 2;
        }
        if ((INT)Free_dif12 < (INT)(Spd_lim << 0x10) >> 0xF)
        {
            pOwn_p->Free[0] = Neck_rot.vy - (Cdir_y + pOwn_p->Cdir_y + Body_dir_y);
        }
        *pDir = pOwn_p->Free[0];
    }
}

// Compute Z/Y rotation angles to face pSv0 toward pSv1.
ULONG Neck_Dir_ZY(VECTOR* pSv0, VECTOR* pSv1, SVECTOR* pRot, SHORT Front_dir_y)
{
    LONG Dist;      // planar distance from pSv0 to pSv1
    INT Ang_y;      // computed yaw (pRot->vy), via catan of Dz/x
    ULONG Ang_z;    // computed pitch (pRot->vz), via catan of Dy/Dist
    UINT Dz;        // z distance from pSv0 to pSv1
    UINT Dy;        // y distance from pSv0 to pSv1 (pSv0 above pSv1 when positive)
    UINT Side;      // 0/1 sign pick for the axis-aligned (x==0 or Dist==0) fallback angle
    LONG x;         // x distance from pSv0 to pSv1

    x = pSv1->vx - pSv0->vx;
    Dz = pSv1->vz - pSv0->vz;
    Dy = pSv0->vy - pSv1->vy;
    Dist = SquareRoot0(x * x + Dz * Dz);
    if (Dz != 0)
    {
        if ((Dz & 0x80000000) != 0)
        {
            Side = 0;
        }
        else
        {
            Side = 1;
        }
        pRot->vy = Side * 0x800 + 0x400;
    }
    if (x != 0)
    {
        DIV_S(Ang_y, (INT)(Dz * 0x1000), x);
        Ang_y = catan(Ang_y);
        // Ang_y is reused for the Y term: subtract the angle from 0x1000 before subtracting the x term.
        Ang_y = 0x1000 - Ang_y;
        Ang_y -= (USHORT)((UINT)x >> 0x14) & 0x800;
        Ang_y &= 0xFFF;
        pRot->vy = Ang_y;
    }
    if (Dy != 0)
    {
        if ((Dy & 0x80000000) != 0)
        {
            Side = 0;
        }
        else
        {
            Side = 1;
        }
        Ang_z = Side * 0x800 + 0xC00;
        pRot->vz = (SHORT)Ang_z;
    }
    if (Dist != 0)
    {
        DIV_S(Ang_z, (INT)(Dy * 0x1000), Dist);
        Ang_z = catan((INT)Ang_z);
        pRot->vz = (0x1000U - Ang_z) & 0xFFF;
    }
    // no return value is set; the callers ignore it.
}

VOID Op_PartsSort00(ENEMY_WORK* pEm)
{
    // 32-byte reservation; filled by pTmp_m below but never read
    volatile INT Rsv[8];
    SHORT rot_y;             // world Y rotation of the hair part
    PARTS_W* pP_ptr;         // first (root) part of the chain
    PARTS_W* pKami_parts;    // first hair part of the chain
    MATRIX tmp_m[3];         // composed matrices for the hair chain
    MATRIX* pTmp_m;          // cursor into tmp_m

    pKami_parts = pEm->pSin_parts_ptr;
    pP_ptr = pKami_parts;
    pKami_parts = pKami_parts + 9;
    pTmp_m = tmp_m;
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, pTmp_m);
    rot_y = pEm->Cdir_y + pP_ptr->Cdir_y;
    pP_ptr->Cdir_z &= 0xFFF;
    Kami_rot05(pKami_parts, pTmp_m, 400, 0, 0x28, 4, 0, 400, 0, 0x18, 4, 0, rot_y);
}

VOID Op_PartsSort05(ENEMY_WORK* pEm)
{
    // 32-byte reservation; never read
    volatile INT Rsv[8];
    SHORT rot_y;             // world Y rotation of the hair part
    INT now_y;               // rot_y widened for the Kami_rot05 calls
    PARTS_W* pP_ptr;         // first (root) part of the chain
    PARTS_W* pP_ptr8;        // ninth part of the chain, parent of the hair parts
    PARTS_W* pKami_parts;    // first hair part of the chain
    MATRIX tmp_m[3];         // composed matrices for the hair chain

    pKami_parts = pEm->pSin_parts_ptr;
    pP_ptr = pKami_parts;
    pP_ptr8 = pKami_parts + 8;
    pKami_parts = pKami_parts + 0xF;
    if ((pEm->Be_flg & 0x40000) == 0)
    {
        RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    }
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, tmp_m);
    CompM(tmp_m, (MATRIX*)pP_ptr8->M, &pP_ptr8->Workm);
    rot_y = pP_ptr8->Cdir_y + (pEm->Cdir_y + pP_ptr->Cdir_y);
    pP_ptr->Cdir_z &= 0xFFF;
    if ((pEm->Neck_flg & NECK_FLG_DISABLE) == 0)
    {
        rot_y = pP_ptr8->Free[0] + rot_y;
    }
    now_y = (INT)rot_y;
    Kami_rot05(pKami_parts, &pP_ptr8->Workm, 400, 100, 0x28, 2, 0, 400, 100, 0x18, 4, 0, now_y);
    Kami_rot05(pKami_parts + 1, &pKami_parts->Workm, 0x15E, 0, 0x30, 4, 0x96, 0x96, 0, 0x18, 6, 0, now_y);
    Kami_rot05(pKami_parts + 2, &pKami_parts[1].Workm, 300, 0, 0x30, 4, 0, 0x96, 0, 0x18, 6, 0, now_y);
    Kami_rot05(pKami_parts + 3, &pKami_parts[2].Workm, 0xFA, 0, 0x30, 4, 0, 100, 0, 0x18, 6, 0, now_y);
}

VOID Op_PartsSort06(ENEMY_WORK* pEm)
{
    // 128-byte reservation; never read
    volatile INT Rsv[32];
    SHORT rot_y;             // world Y rotation of the hair part
    PARTS_W* pKami_parts;    // first hair part of the chain
    PARTS_W* pP_ptr;         // first (root) part of the chain

    pKami_parts = pEm->pSin_parts_ptr;
    pP_ptr = pKami_parts;
    pKami_parts = pKami_parts + 0xF;   // computed unconditionally, before the Be_flg check below
    if ((pEm->Be_flg & 0x40000) == 0)
    {
        RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    }
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &pP_ptr->Workm);
    rot_y = pEm->Cdir_y + pP_ptr->Cdir_y;
    pP_ptr->Cdir_z &= 0xFFF;
    Kami_rot05(pKami_parts, &pP_ptr->Workm, 400, 100, 0x30, 4, 0, 0x32, 0, 0x30, 6, 0, rot_y);
}

// Hair/cloth spring physics rotation for parts type 5. The exact forms below are all load-bearing:
// (1) the three packed-word stores use the address-of-member cast form, not a (VECTOR*) struct-lvalue
// cast, because the two forms produce different alias dependencies even though both write the same
// 4 bytes; (2) parts_address is a __complex__ unsigned long, recomputed mid-expression to
// &pSin_parts_ptr[8].Workm for the MulLMatrix call, not a plain PARTS_W pointer local; (3)
// restoring_term is a __complex__ long (__real__ for the N_rot_y block, __imag__ for N_rot_z), not
// two separate ints; (4) the N_rot_y/N_rot_z divide-assign uses the DIV_S macro with a separate output
// temp, not a plain compound divide-assign. The 13 scalar parameters must stay SHORT -- widening them
// to int would change the generated code.
void Kami_rot05(PARTS_W* pP_ptr, MATRIX* opw, SHORT jyu, SHORT mg, SHORT ow, SHORT air_u, SHORT z_under, SHORT jyu_x, SHORT mg_x, SHORT ow_x, SHORT air_u_x, SHORT x_under, SHORT now_y)
{
    MATRIX* Wm;                                 // this part's world matrix (&pP_ptr->Workm), rebuilt at the end
    MATRIX M1;                                  // scratch rotation matrix, reused across the joint/angle calculations
    SVECTOR Sv;                                 // scratch GTE input vector, reused per section below
    VECTOR Pa;                                  // upper joint's world position
    VECTOR Pb;                                  // lower joint's world position
    VECTOR Vc;                                  // scratch GTE/ApplyMatrix output, reused per section below
    SHORT Rz;                                   // new Z-axis joint angle, from the upper joint's lag
    SHORT Rx;                                   // new X-axis joint angle, from the lower joint's lag
    MATRIX Mtmp;                                // scratch: player-relative part-8 matrix, then the translated identity for MulLMatrix
    MATRIX Mchk;                                // dead result, never read
    __complex__ unsigned long parts_address;    // holds pSin_parts_ptr, then is recomputed to
    // &pSin_parts_ptr[8].Workm for MulLMatrix below; __real__ only, no __imag__ use
    __complex__ long restoring_term;   // __real__ holds the Y-block restoring term, __imag__ the Z-block one

    // upper joint offset: (0, jyu, 0) through RotY(Cdir_y)
    ((VECTOR*)&Sv)->vx = (USHORT)(pP_ptr->Cdir_x + ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_z);
    Sv.vz = pP_ptr->Cdir_z + ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_y;
    RotMatrixYXZ(&Sv, &M1);
    RotMatrixY(pP_ptr->Cdir_y, &M1);
    Wm = &pP_ptr->Workm;
    *(LONG*)&Sv.vx = (ULONG)(USHORT)jyu << 16;
    Sv.vz = 0;
    gte_SetRotMatrix(&M1);
    gte_ldv0(&Sv);
    gte_rtv0();
    gte_stlvnl(&Pa);

    // lower joint offset: (0, jyu_x, 0) through the same rotation
    Sv.vy = jyu_x;
    gte_ldv0(&Sv);
    gte_rtv0();
    Pa.vx += pP_ptr->Workm.t[0];
    Pa.vy += pP_ptr->Workm.t[1] + mg;
    Pa.vz += pP_ptr->Workm.t[2];
    gte_stlvnl(&Pb);

    // pSin_parts_ptr[8].Workm = (Player.M * pSin.M) * pSin[8].M; Mchk is a dead result, never read.
    __real__ parts_address = (ULONG)G.Player.pSin_parts_ptr;
    CompM((MATRIX*)G.Player.M, (MATRIX*)((PARTS_W*)__real__ parts_address)->M, &Mtmp);
    CompM(&Mtmp, (MATRIX*)((PARTS_W*)__real__ parts_address)[8].M, &((PARTS_W*)__real__ parts_address)[8].Workm);
    __real__ parts_address = (ULONG)&((PARTS_W*)__real__ parts_address)[8].Workm;
    Mtmp = GsIDMATRIX;
    Mtmp.t[0] = Pa.vx;
    Mtmp.t[1] = Pa.vy;
    Mtmp.t[2] = Pa.vz;
    MulLMatrix((MATRIX*)__real__ parts_address, &Mtmp, &Mchk);
    Pb.vx += pP_ptr->Workm.t[0];
    Pb.vy += pP_ptr->Workm.t[1] + mg_x;
    Pb.vz += pP_ptr->Workm.t[2];

    // translation of this part: parent translation + (opw * position) / 16
    *(LONG*)&Sv.vx = ((USHORT)pP_ptr->Pos_x << 4) | ((USHORT)pP_ptr->Pos_y << 20);
    Sv.vz = pP_ptr->Pos_z << 4;
    ApplyMatrix(opw, &Sv, &Vc);
    pP_ptr->Workm.t[0] = (Vc.vx >> 4) + opw->t[0];
    pP_ptr->Workm.t[1] = (Vc.vy >> 4) + opw->t[1];
    pP_ptr->Workm.t[2] = (Vc.vz >> 4) + opw->t[2];

    // Z angle from the upper joint lag
    M1 = GsIDMATRIX;
    RotMatrixY(-pP_ptr->Cdir_y, &M1);
    ((VECTOR*)&Sv)->vx = ((pP_ptr->Workm.t[1] - Pa.vy) << 18) | (((pP_ptr->Workm.t[0] - Pa.vx) & 0xFFFF) << 2);
    Sv.vz = (pP_ptr->Workm.t[2] - Pa.vz) << 2;
    ApplyMatrix(&M1, &Sv, &Vc);
    Rz = W_rot((SHORT)Vc.vx, (SHORT)Vc.vy);

    // X angle from the lower joint lag
    ((VECTOR*)&Sv)->vx = ((pP_ptr->Workm.t[1] - Pb.vy) << 18) | (((pP_ptr->Workm.t[0] - Pb.vx) & 0xFFFF) << 2);
    Sv.vz = (pP_ptr->Workm.t[2] - Pb.vz) << 2;
    RotMatrixZ(-(pP_ptr->Cdir_z + ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_y), &M1);
    ApplyMatrix(&M1, &Sv, &Vc);
    Rx = W_rot_x((SHORT)-Vc.vz, (SHORT)Vc.vy);

    // spring the free angles (damped toward zero, driven by the sin of the lag)
    __real__ restoring_term = (ow * rsin(Rz - z_under)) >> 12;
    ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_y -= ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_y / air_u;
    ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_y = (((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_y - __real__ restoring_term) & 0xFFF;
    if (((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_y & 0x800)
    {
        ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_y -= 0x1000;
    }

    __imag__ restoring_term = (ow_x * rsin(Rx - x_under)) >> 12;
    ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_z -= ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_z / air_u_x;
    ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_z = (((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_z - __imag__ restoring_term) & 0xFFF;
    if (((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_z & 0x800)
    {
        ((PARTS_NECK_FREE_WORK*)pP_ptr->Free)->N_rot_z -= 0x1000;
    }

    // write back the new angles and rebuild the part matrix
    pP_ptr->Cdir_z = Rz;
    *(LONG*)&pP_ptr->Cdir_x = (USHORT)Rx;
    RotMatrixYXZ((SVECTOR*)&pP_ptr->Cdir_x, Wm);
    pP_ptr->Cdir_y = now_y;
    RotMatrixY(now_y, Wm);
}

SHORT W_rot(SHORT rxz, SHORT ry)
{
    UINT Pos_side;      // 0/1 sign pick for the ry==0 fallback angle
    LONG x;             // rxz scaled to 4.12 fixed point
    LONG y;             // -ry
    LONG z;             // x/y ratio, then its catan result
    SHORT rot;          // computed angle, returned

    if (((INT)rxz & 0x80000000U) != 0)
    {
        Pos_side = 0;
    }
    else
    {
        Pos_side = 1;
    }
    rot = Pos_side * 0x800 + 0xC00;
    y = -(INT)ry;
    if (y != 0)
    {
        x = (INT)rxz << 0xC;
        DIV_S(z, (INT)x, y);    // signed divide with the zero and overflow checks
        z = catan(z);
        rot = (SHORT)z;
        if (y < 0)
        {
            rot += 0x800;
        }
    }
    return rot;
}

SHORT W_rot_x(SHORT rxz, SHORT ry)
{
    UINT Pos_side;      // 0/1 sign pick for the ry==0 fallback angle
    LONG x;             // rxz scaled to 4.12 fixed point
    LONG y;             // -ry
    LONG z;             // x/y ratio, then its catan result
    SHORT rot;          // computed angle, returned

    ULONG Neg_rot;      // negated rot, for the y<0 case

    if (((INT)rxz & 0x80000000U) != 0)
    {
        Pos_side = 0;
    }
    else
    {
        Pos_side = 1;
    }
    rot = Pos_side << 0xB | 0x400;
    y = -(INT)ry;
    if (y != 0)
    {
        x = (INT)rxz << 0xC;
        DIV_S(z, (INT)x, y);    // signed divide with the zero and overflow checks
        z = catan(z);
        rot = (SHORT)z;
        if (y < 0)
        {
            Neg_rot = -rot;
            rot = Neg_rot;
        }
    }
    return rot;
}

VOID Rbj_set(VOID)
{
    ULONG* pRbj_rec;    // current room-bind-joint record (flag word + kan offset)
    ENEMY_WORK* pEm;    // enemy slot being bound, from G.pEnemy[Em_no+1]
    UINT Flg_bits;      // this record's target mask, shifted right as each bit is consumed
    ULONG* pRbj;        // room-bind-joint table base (pRoom->pRbj)
    INT* pSeq_ofs;      // this record's seq-table offset slot
    UINT Em_no;         // target index within the record's mask (player slot, then enemy slots)
    INT* pKan_ofs;      // this record's kan-table offset slot
    CHAR Rec_cnt;       // remaining records to process

    pRbj = (G.pRoom)->pRbj;
    Em_no = 0;
    if (pRbj != (ULONG*)0x0)
    {
        Rec_cnt = (CHAR)pRbj[1];
        pKan_ofs = (INT*)((INT)pRbj + *pRbj);
        pSeq_ofs = pKan_ofs + 1;
        do
        {
            pRbj_rec = (ULONG*)((INT)pRbj + *pKan_ofs);
            Flg_bits = (UINT)*pRbj_rec;
            if ((G.System_flg & SYS_EX_BATTLE) != 0)
            {
                // life 0 and 3 take the first record bit, life 1 and 2 the second
                switch (G.SaveData.Player_life)
                {
                case 0:
                case 3:
                    if ((Flg_bits & 1) != 0)
                    {
                                                G.Player.pRoom_kan_t_ptr = pRbj_rec + 1;
                        G.Player.pRoom_seq_t_ptr = (ULONG*)((INT)pRbj + *pSeq_ofs);
                    }
                    break;
                case 1:
                case 2:
                    if ((Flg_bits & 2) != 0)
                    {
                                                G.Player.pRoom_kan_t_ptr = pRbj_rec + 1;
                        G.Player.pRoom_seq_t_ptr = (ULONG*)((INT)pRbj + *pSeq_ofs);
                    }
                    break;
                }
                Em_no++;
                Flg_bits >>= 1;
            }
            else if ((G.Status_flg & STAT_SPECIAL_RUN) != 0)
            {
                if ((INT)Flg_bits < 0)
                {
                    G.Player.pRoom_kan_t_ptr = pRbj_rec + 1;
                    G.Player.pRoom_seq_t_ptr = (ULONG*)((INT)pRbj + *pSeq_ofs);
                }
            }
            else if ((Flg_bits & 1) != 0)
            {
                G.Player.pRoom_kan_t_ptr = pRbj_rec + 1;
                G.Player.pRoom_seq_t_ptr = (ULONG*)((INT)pRbj + *pSeq_ofs);
            }
            Flg_bits >>= 1;
            if (Flg_bits != 0)
            {
                do
                {
                    if ((Flg_bits & 1) != 0)
                    {
                        pEm = G.pEnemy[(Em_no & 0xFF) + 1];
                        if ((pEm->Be_flg & 1) != 0)
                        {
                            pEm->pRoom_kan_t_ptr = pRbj_rec + 1;
                            G.pEnemy[(Em_no & 0xFF) + 1]->pRoom_seq_t_ptr = (ULONG*)((INT)pRbj + *pSeq_ofs);
                        }
                    }
                    Flg_bits >>= 1;
                    Em_no++;
                } while (Flg_bits != 0);
            }
            pSeq_ofs += 2;
            pKan_ofs += 2;
            Em_no = 0;
        } while (--Rec_cnt != 0);
    }
}

VOID Em_dead_flg_on(ENEMY_WORK* pEm)
{
    // Stage_no 3 and above, or a run with STAT_SPECIAL_RUN set, records the kill in Enemy_flg2;
    // otherwise the kill goes to Enemy_flg. The bit number is the enemy's Em_set_flg.
    if (G.SaveData.Stage_no >= 3)
    {
        Flg_on(G.SaveData.Enemy_flg2, pEm->Em_set_flg);
    }
    else if ((G.Status_flg & STAT_SPECIAL_RUN) != 0)
    {
        Flg_on(G.SaveData.Enemy_flg2, pEm->Em_set_flg);
    }
    else
    {
        Flg_on(G.SaveData.Enemy_flg, pEm->Em_set_flg);
    }
}

ULONG Aida_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top)
{
    ULONG Mem_nxt;    // next free work-buffer address after each head is set

    Mem_nxt = Jh_set(pEm, pEm->pSin_parts_ptr, &Aida_jh0_head, Mem_top);
    Mem_nxt = Jh_set(pEm, pEm->pSin_parts_ptr, &Aida_jh1_head, Mem_nxt);
    Mem_nxt = Jh_set(pEm, pEm->pSin_parts_ptr, &Aida_jh2_head, Mem_nxt);
    Mem_nxt = Jh_set(pEm, pEm->pSin_parts_ptr, &Aida_jh4_head, Mem_nxt);
    Mem_nxt = Jh_set(pEm, pEm->pSin_parts_ptr, &Aida_jh5_head, Mem_nxt);
    return Mem_nxt;
}

VOID Aida_Jh_move(ENEMY_WORK* pEm)
{
    MATRIX* m2;         // part 1's world matrix, composed from m2_00
    MATRIX* m2_00;      // part 0's world matrix (&pP_ptr->Workm)
    PARTS_W* pTmp;      // saved original pSin_parts_ptr, for the mirror-view restore
    PARTS_W* pP_ptr;    // this enemy's parts array
    MATRIX Save_ws;     // saved GsWSMATRIX, restored after the mirrored-view sort

    pP_ptr = pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    m2_00 = &pP_ptr->Workm;
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, m2_00);
    m2 = &pP_ptr[1].Workm;
    CompM(m2_00, (MATRIX*)pP_ptr[1].M, m2);
    CompM(m2, (MATRIX*)pP_ptr[2].M, &pP_ptr[2].Workm);
    CompM(m2, (MATRIX*)pP_ptr[5].M, &pP_ptr[5].Workm);
    CompM(m2_00, (MATRIX*)pP_ptr[9].M, &pP_ptr[9].Workm);
    CompM(m2_00, (MATRIX*)pP_ptr[0xC].M, &pP_ptr[0xC].Workm);
    VSync(1);
    MulJh(pEm, pP_ptr, &Aida_jh0_head);
    MulJh(pEm, pP_ptr, &Aida_jh1_head);
    MulJh(pEm, pP_ptr, &Aida_jh2_head);
    MulJh(pEm, pP_ptr, &Aida_jh4_head);
    MulJh(pEm, pP_ptr, &Aida_jh5_head);
    VSync(1);
    Aida_Jh_sort(pEm);
    if (((G.Status_flg & STAT_MIRROR_MATRIX) != 0) && ((G.Mirror_flg == 2 || (Mirror_in_view((G.pRoom)->pRcut + G.SaveData.Cut_no, G.Mirror_flg, (VECTOR*)&pEm->Pos_x) != 0))))
    {
        Parts_work_cp(pEm);
        pTmp = pEm->pSin_parts_ptr;
        pEm->pSin_parts_ptr = (PARTS_W*)pEm->pM_char_ptr;
        MulJh(pEm, pP_ptr, &Aida_jh0_head);
        MulJh(pEm, pP_ptr, &Aida_jh1_head);
        MulJh(pEm, pP_ptr, &Aida_jh2_head);
        MulJh(pEm, pP_ptr, &Aida_jh4_head);
        MulJh(pEm, pP_ptr, &Aida_jh5_head);
        Save_ws = GsWSMATRIX;
        GsWSMATRIX = GsMWSMATRIX;
        Aida_Jh_sort(pEm);
        GsWSMATRIX = Save_ws;
        pEm->pSin_parts_ptr = pTmp;
    }
}

ULONG Kg_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top)
{
    ULONG Mem_nxt;    // next free work-buffer address after the head is set

    Mem_nxt = Jh_set(pEm, pEm->pSin_parts_ptr + 2, &Kg_jh0_head, Mem_top);
    return Mem_nxt;
}

VOID Kg_Jh_move(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;    // part chain of the enemy

    pP_ptr = pEm->pSin_parts_ptr;
    MulJh(pEm, pP_ptr + 2, &Kg_jh0_head);
    Jh_sort(pEm, pP_ptr + 2);
}

JH_TBL Aida_jh0_tbl[73] =
{
    { 0x0019, 0x1000 },   // 0 //
    { 0x001A, 0x1000 },   // 1 //
    { 0x0011, 0x1000 },   // 2 //
    { 0x001C, 0x1000 },   // 3 //
    { 0x0025, 0x1000 },   // 4 //
    { 0x0024, 0x1000 },   // 5 //
    { 0x0026, 0x1000 },   // 6 //
    { 0x0003, 0x1000 },   // 7 //
    { 0x0008, 0x1000 },   // 8 //
    { 0x0009, 0x1000 },   // 9 //
    { 0x0006, 0x1000 },   // 10 //
    { 0x0007, 0x1000 },   // 11 //
    { 0x0016, 0x1000 },   // 12 //
    { 0x000A, 0x1000 },   // 13 //
    { 0x0022, 0x1000 },   // 14 //
    { 0x0067, 0x1000 },   // 15 //
    { 0x0023, 0x1000 },   // 16 //
    { 0x000D, 0x1000 },   // 17 //
    { 0x0004, 0x1000 },   // 18 //
    { 0x001D, 0x1000 },   // 19 //
    { 0x0021, 0x1000 },   // 20 //
    { 0x0012, 0x1000 },   // 21 //
    { 0x001F, 0x1000 },   // 22 //
    { 0x0000, 0x1000 },   // 23 //
    { 0x000E, 0x1000 },   // 24 //
    { 0x0005, 0x1000 },   // 25 //
    { 0x0001, 0x1000 },   // 26 //
    { 0x001B, 0x1000 },   // 27 //
    { 0x000C, 0x1000 },   // 28 //
    { 0x001E, 0x1000 },   // 29 //
    { 0x0018, 0x1000 },   // 30 //
    { 0x0014, 0x1000 },   // 31 //
    { 0x0017, 0x1000 },   // 32 //
    { 0x0068, 0x1000 },   // 33 //
    { 0x0028, 0x1000 },   // 34 //
    { 0x0029, 0x1000 },   // 35 //
    { 0x000B, 0x1000 },   // 36 //
    { 0x0013, 0x1000 },   // 37 //
    { 0x0027, 0x1000 },   // 38 //
    { 0x000F, 0x1000 },   // 39 //
    { 0x002F, 0x0C00 },   // 40 //
    { 0x0036, 0x0C00 },   // 41 //
    { 0x0031, 0x0C00 },   // 42 //
    { 0x0069, 0x0C00 },   // 43 //
    { 0x0037, 0x0C00 },   // 44 //
    { 0x0035, 0x0C00 },   // 45 //
    { 0x0030, 0x0C00 },   // 46 //
    { 0x0041, 0x0800 },   // 47 //
    { 0x0044, 0x0800 },   // 48 //
    { 0x0045, 0x0800 },   // 49 //
    { 0x006A, 0x0800 },   // 50 //
    { 0x0046, 0x0800 },   // 51 //
    { 0x0042, 0x0800 },   // 52 //
    { 0x0043, 0x0800 },   // 53 //
    { 0x004D, 0x0400 },   // 54 //
    { 0x004F, 0x0400 },   // 55 //
    { 0x0040, 0x0400 },   // 56 //
    { 0x003B, 0x0400 },   // 57 //
    { 0x004B, 0x0400 },   // 58 //
    { 0x004C, 0x0400 },   // 59 //
    { 0x004E, 0x0400 },   // 60 //
    { 0x004A, 0x0400 },   // 61 //
    { 0x003F, 0x0400 },   // 62 //
    { 0x003A, 0x0000 },   // 63 //
    { 0x0053, 0x0000 },   // 64 //
    { 0x0052, 0x0000 },   // 65 //
    { 0x003E, 0x0000 },   // 66 //
    { 0x006E, 0x0000 },   // 67 //
    { 0x0075, 0x0000 },   // 68 //
    { 0x0057, 0x0000 },   // 69 //
    { 0x003D, 0x0000 },   // 70 //
    { 0x0055, 0x0000 },   // 71 //
    { 0x0056, 0x0000 }    // 72 //
};

JH_HEAD Aida_jh0_head =
{
    0x00,                                 // Parts0_no
    0x01,                                 // Parts1_no
    0x0049,                               // Vn_num
    0,                                    // p0Vec
    0,                                    // p0Nor
    0,                                    // p0Ovec
    0,                                    // p0Onor
    { 0x0000, 0x0000, 0x0000, 0x0000 },   // Parts0_off
    0,                                    // p1Vec
    0,                                    // p1Nor
    0,                                    // p1Ovec
    0,                                    // p1Onor
    { 0x0000, 0x0000, 0x0000, 0x0000 },   // Parts1_off
    Aida_jh0_tbl                          // pJh
};

ULONG Pl_jh_init(ENEMY_WORK* pEm, ULONG Mode)
{
    return Jh_set(pEm, pEm->pSin_parts_ptr, &Pl_jh_head, Mode);
}

VOID Pl_jh_move(ENEMY_WORK* pEm)
{
    PARTS_W* pH_parts;    // head part of the player
    PARTS_W* pPl;         // saved part chain while the mirror image is drawn
    MATRIX Save_ws;       // saved world-screen matrix

    pH_parts = pEm->pSin_parts_ptr;
    MulJh(pEm, pH_parts, &Pl_jh_head);
    Jh_sort(pEm, pH_parts);
    if ((G.Status_flg & STAT_MIRROR_MATRIX) != 0)
    {
        if ((G.Mirror_flg == 2) || (Mirror_in_view((G.pRoom)->pRcut + G.SaveData.Cut_no, G.Mirror_flg, (VECTOR*)&pEm->Pos_x) != 0))
        {
            Parts_work_cp(pEm);
            pPl = pEm->pSin_parts_ptr;
            pEm->pSin_parts_ptr = (PARTS_W*)pEm->pM_char_ptr;
            MulJh(pEm, pH_parts, &Pl_jh_head);
            Save_ws = GsWSMATRIX;
            GsWSMATRIX = GsMWSMATRIX;
            Jh_sort(pEm, pEm->pSin_parts_ptr);
            GsWSMATRIX = Save_ws;
            pEm->pSin_parts_ptr = pPl;
        }
    }
}

ULONG Jh_set(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh, ULONG Mem_top)
{
    ULONG* pTmd;      // TMD header words of the head part: [0] vertex table, [2] normal table
    ULONG i;          // loop counter, counts down to zero
    ULONG Num;        // vertex count of the jelly-hair table
    SVECTOR* pSv0;    // write pointer of the array being filled
    SVECTOR* pSv1;    // next free SVECTOR of the work buffer
    SVECTOR* pOff;    // part offset added to the copied vertices
    JH_TBL* pJt;      // jelly-hair table entry (Point = vertex index)
    SVECTOR* pVtx;    // TMD vertex or normal table indexed by Point

    pJt = pJhh->pJh;
    pTmd = pH_parts->pTmd;
    Num = pJhh->Vn_num;
    pOff = &pJhh->Parts0_off;

    // the work buffer holds seven arrays of Num SVECTORs
    pSv1 = (SVECTOR*)Mem_top;
    pJhh->p0Vec = pSv1;
    pSv1 += Num;
    pJhh->p0Nor = pSv1;
    pSv1 += Num;
    pJhh->p1Vec = pSv1;
    pSv1 += Num;
    pJhh->p1Nor = pSv1;
    pSv1 += Num;

    // original vertices of part 0 plus its offset
    i = Num;
    pSv0 = pSv1;
    pJhh->p0Ovec = pSv0;
    pSv1 += Num;
    pVtx = (SVECTOR*)*pTmd;
    do
    {
        i--;
        pSv0->vx = pVtx[pJt->Point].vx + pOff->vx;
        pSv0->vy = pVtx[pJt->Point].vy + pOff->vy;
        pSv0->vz = pVtx[pJt->Point].vz + pOff->vz;
        pSv0++;
        pJt++;
    } while (i != 0);

    // original vertices of part 1 plus its offset
    i = Num;
    pSv0 = pSv1;
    pOff = &pJhh->Parts1_off;
    pJhh->p1Ovec = pSv0;
    pSv1 += Num;
    pVtx = (SVECTOR*)*pTmd;
    pJt = pJhh->pJh;
    do
    {
        i--;
        pSv0->vx = pVtx[pJt->Point].vx + pOff->vx;
        pSv0->vy = pVtx[pJt->Point].vy + pOff->vy;
        pSv0->vz = pVtx[pJt->Point].vz + pOff->vz;
        pSv0++;
        pJt++;
    } while (i != 0);

    // original normals of part 0
    i = Num;
    pSv0 = pSv1;
    pJhh->p0Onor = pSv0;
    pSv1 += Num;
    pVtx = (SVECTOR*)pTmd[2];
    pJt = pJhh->pJh;
    do
    {
        i--;
        pSv0->vx = pVtx[pJt->Point].vx;
        pSv0->vy = pVtx[pJt->Point].vy;
        pSv0->vz = pVtx[pJt->Point].vz;
        pSv0++;
        pJt++;
    } while (i != 0);
    return (ULONG)pSv1;
}

VOID MulJh(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh)
{
    MATRIX* pWm;      // current pass's part world matrix (pP->Workm)
    ULONG i;          // vertex-count loop counter, counts down
    ULONG j;          // saved Vn_num, reloaded into i between passes/loops
    ULONG no;         // blend target vertex index (pJt->Point)
    ULONG* pTmd;      // target parts' TMD data
    ULONG Per2;       // complementary blend weight (0x1000 - Pass)
    SVECTOR* pSv0;    // pass's source vertex, walking
    SVECTOR* pSv1;    // pass's transformed vertex output
    SVECTOR* pSv2;    // pass's original-normal source, then the blended-vertex destination
    SVECTOR* pSv3;    // pass's transformed-normal output, then pass-0's blend-normal source
    SVECTOR* pSv4;    // pass-1's transformed normal, used as the second blend-normal source
    SVECTOR* pSv5;    // blended-normal destination (target TMD normal table)
    SVECTOR* pTmp;    // scratch destination pointer for the blended GTE result
    JH_TBL* pJt;      // walking joint-head blend table entry
    PARTS_W* pP;      // current pass's part (Parts0_no or Parts1_no)
    LONG vx;          // current pass's part world x, added to each transformed vertex
    LONG vy;          // current pass's part world y, added to each transformed vertex
    LONG vz;          // current pass's part world z, added to each transformed vertex
    SVECTOR Tmp;      // never read; reserves 8 bytes of stack
    ULONG Pass;       // reused: pass index (0/1), then the blend-weight scratch

    pSv0 = pJhh->p0Ovec;
    pSv1 = pJhh->p0Vec;
    pSv2 = pJhh->p0Onor;
    j = i = pJhh->Vn_num;
    pTmd = pH_parts->pTmd;
    pP = &pEm->pSin_parts_ptr[pJhh->Parts0_no];
    pWm = &pP->Workm;
    pSv3 = pJhh->p0Nor - 1;
    gte_SetRotMatrix(pWm);
    Pass = 0;
    goto pass_top;
pass_1:
    pSv0 = pJhh->p1Ovec;
    pSv1 = pJhh->p1Vec;
    pP = &pEm->pSin_parts_ptr[pJhh->Parts1_no];
    pWm = &pP->Workm;
    pSv2 = pJhh->p0Onor;
    pSv3 = pJhh->p1Nor - 1;
    gte_SetRotMatrix(pWm);
    Pass = 1;
pass_top:
    vx = pP->Workm.t[0];
    vy = pP->Workm.t[1];
    vz = pP->Workm.t[2];
vtx_loop:
        gte_ldv0(pSv0);
        pSv3++;
        pSv0++;
        gte_rtv0_b();
        gte_stsv(pSv1);
        gte_ldv0(pSv2);
        pSv1->vx += vx;
        gte_rtv0_b();
        pSv2++;
        pSv1->vy += vy;
        pSv1->vz += vz;
        pSv1++;
        gte_stsv(pSv3);
    if (--i)
    {
        goto vtx_loop;
    }
    if (!Pass)
    {
        i = j;
        goto pass_1;
    }
    i = j;
    pSv0 = pJhh->p0Vec;
    pSv1 = pJhh->p1Vec;
    pSv2 = (SVECTOR*)pTmd[0];
    pSv3 = pJhh->p0Nor;
    pSv4 = pJhh->p1Nor;
    pSv5 = (SVECTOR*)pTmd[2];
    pJt = pJhh->pJh;
blend_loop:
        no = pJt->Point;
        Pass = pJt->Per;
        if (Pass == 0x1000)
        {
            *(LONG*)&pSv2[no].vx = *(LONG*)&pSv0->vx;
            *(LONG*)&pSv2[no].vz = *(LONG*)&pSv0->vz;
            *(LONG*)&pSv5[no].vx = *(LONG*)&pSv3->vx;
            *(LONG*)&pSv5[no].vz = *(LONG*)&pSv3->vz;
        }
        else
        {
            if (Pass != 0)
            {
                goto blend_gte;
            }
            *(LONG*)&pSv2[no].vx = *(LONG*)&pSv1->vx;
            *(LONG*)&pSv2[no].vz = *(LONG*)&pSv1->vz;
            *(LONG*)&pSv5[no].vx = *(LONG*)&pSv4->vx;
            *(LONG*)&pSv5[no].vz = *(LONG*)&pSv4->vz;
        }
        pJt++;
        pSv0++;
        pSv1++;
        pSv3++;
        pSv4++;
        i--;
        goto blend_next;
blend_gte:
        gte_lddp(Pass);
        gte_ldsv(pSv0);
        pTmp = &pSv2[no];
        gte_gpf12_b();
        Per2 = 0x1000 - Pass;
        gte_lddp(Per2);
        gte_ldsv(pSv1);
        pJt++;
        i--;
        gte_gpl12_b();
        gte_stsv(pTmp);
        gte_lddp(Pass);
        gte_ldsv(pSv3);
        pSv0++;
        pSv1++;
        gte_gpf12_b();
        pTmp = &pSv5[no];
        gte_lddp(Per2);
        gte_ldsv(pSv4);
        pSv3++;
        pSv4++;
        gte_gpl12_b();
        gte_stsv(pTmp);
blend_next:
        if (i)
        {
            goto blend_loop;
        }
}

VOID Aida_Jh_sort(ENEMY_WORK* pEm)
{
    POLY_GT4* p4;           // this buffer's GT4 packet area (pPacket2 + Cbuf_id's slot)
    ULONG Hit_flg;          // Hit_ck_point4's clip-test result
    MATRIX* r0;             // unused; reserves a register
    PARTS_W* pP_ptr;        // this enemy's root part
    MATRIX* m2;             // &M1, the light transform matrix (LIGHTMATRIX composed with identity)
    ULONG* tmd2;            // this part's GT4 packet base (pPacket2)
    TMD_MEM* pT_head;       // this part's GT4 TMD header (pTmd2)
    ULONG rgb;              // this part's base colour (Poly_rgb)
    ULONG Att;              // this part's semi-transparency bit (Attribute bit 1)
    MATRIX M;               // world transform matrix (GsWSMATRIX composed with identity)
    MATRIX M1;              // storage for m2

    pP_ptr = pEm->pSin_parts_ptr;
    Set_light((VECTOR*)pP_ptr->Workm.t);
    SetColorMatrix((MATRIX*)&COLORMATRIX);
    CompM(&GsWSMATRIX, (MATRIX*)&GsIDMATRIX, &M);
    m2 = &M1;
    CompM(&LIGHTMATRIX, (MATRIX*)&GsIDMATRIX, m2);
    Hit_flg = Hit_ck_point4((VECTOR*)&pEm->Pos_x, G.Cccut);
    if ((Hit_flg != 0) && (pEm->Be_flg & 0x80000) == 0)
    {
        gte_SetRotMatrix((MATRIX*)&M);
        gte_SetTransMatrix((MATRIX*)&M);
        gte_SetLightMatrix((MATRIX*)m2);
        pP_ptr = pEm->pSin_parts_ptr;
        rgb   = pP_ptr->Poly_rgb;
        Att = (pP_ptr->Attribute & 2) >> 1;
        tmd2  = pP_ptr->pPacket2;
        pT_head = (TMD_MEM*)pP_ptr->pTmd2;
        p4 = (POLY_GT4*)(tmd2 + (UINT)G.Cbuf_id * 0xD);
        SortGT3_neo((TMD_MEM*)pP_ptr->pTmd, (POLY_GT3*)(pP_ptr->pPacket + (UINT)G.Cbuf_id * 10), rgb, Att);
        SortGT4_neo(pT_head, p4, rgb, Att);
    }
}

VOID Jh_sort(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    ULONG Hit_flg;       // Hit_ck_point4's clip-test result
    POLY_GT4* p4;        // this buffer's GT4 packet area (pPacket2 + Cbuf_id's slot)
    MATRIX* r0;          // unused; reserves a register
    UINT Cbuf_no;        // unused; reserves a register
    ULONG* tmd2;         // this part's GT4 packet base (pPacket2)
    TMD_MEM* pT_head;    // this part's GT4 TMD header (pTmd2)
    ULONG rgb;           // this part's base colour (Poly_rgb)
    ULONG Att;           // this part's semi-transparency bit (Attribute bit 1)
    MATRIX* m2;          // &M1, the light transform matrix (LIGHTMATRIX composed with identity)
    MATRIX M;            // world transform matrix, rebuilt per Be_flg scale/billboard case below
    MATRIX M1;           // storage for m2
    MATRIX M2;           // scratch: scaled copy of Workm, or the billboard's translated identity
    MATRIX M3;           // scratch: de-rotated/negated-translation matrix for the scale compose
    MATRIX M4;           // scratch: negated-translation identity for the scale compose
    MATRIX M5;           // unused, kept for stack layout
    MATRIX M6;           // unused, kept for stack layout
    VECTOR V;            // part scale (Size_x/y/z), passed to ScaleMatrix
    (VOID)M5;       // unused, kept for stack layout
    (VOID)M6;

    if ((pP_ptr->Be_flg & 1) != 0)
    {
        Set_light((VECTOR*)(pEm->pSin_parts_ptr->Workm).t);
        SetColorMatrix((MATRIX*)&COLORMATRIX);
        CompM(&GsWSMATRIX, (MATRIX*)&GsIDMATRIX, &M);
        m2 = &M1;
        CompM(&LIGHTMATRIX, (MATRIX*)&GsIDMATRIX, m2);
        if ((pP_ptr->Be_flg & 0x400) != 0)
        {
            // M2 = copy of Workm (the translation words come with the matrix)
            M2 = pP_ptr->Workm;
            V.vx = (LONG)pP_ptr->Size_x;
            V.vy = (LONG)pP_ptr->Size_y;
            V.vz = (LONG)pP_ptr->Size_z;
            ScaleMatrix((MATRIX*)&M2, &V);
            TransposeMatrix((MATRIX*)&pP_ptr->Workm, (MATRIX*)&M3);
            M3.t[0] = 0;
            M3.t[1] = 0;
            M3.t[2] = 0;
            M4 = GsIDMATRIX;
            M4.t[0] = -M2.t[0];
            M4.t[1] = -M2.t[1];
            M4.t[2] = -M2.t[2];
            CompM(&M3, &M4, &M3);
            CompM(&M2, &M3, &M2);
            CompM(&GsWSMATRIX, &M2, &M);
        }
        if ((pP_ptr->Be_flg & 0x2000) != 0)
        {
            M2 = GsIDMATRIX;
            M2.t[0] = pP_ptr->Workm.t[0];
            M2.t[1] = pP_ptr->Workm.t[1];
            M2.t[2] = pP_ptr->Workm.t[2];
            V.vx = (LONG)pP_ptr->Size_x;
            V.vy = (LONG)pP_ptr->Size_y;
            V.vz = (LONG)pP_ptr->Size_z;
            ScaleMatrix((MATRIX*)&M2, &V);
            M3 = GsIDMATRIX;
            M3.t[0] = -M2.t[0];
            M3.t[1] = -M2.t[1];
            M3.t[2] = -M2.t[2];
            CompM(&M2, &M3, &M2);
            CompM(&GsWSMATRIX, &M2, &M);
        }
        Hit_flg = Hit_ck_point4((VECTOR*)&pEm->Pos_x, G.Cccut);
        if ((Hit_flg != 0) && (pEm->Be_flg & 0x80000) == 0)
        {
            gte_SetRotMatrix((MATRIX*)&M);
            gte_SetTransMatrix((MATRIX*)&M);
            gte_SetLightMatrix((MATRIX*)m2);
            rgb = pP_ptr->Poly_rgb;
            tmd2 = pP_ptr->pPacket2;
            pT_head = (TMD_MEM*)pP_ptr->pTmd2;
            Att = (pP_ptr->Attribute & 2) >> 1;
            p4 = (POLY_GT4*)(tmd2 + (UINT)G.Cbuf_id * 0xD);
            SortGT3_neo((TMD_MEM*)pP_ptr->pTmd, (POLY_GT3*)(pP_ptr->pPacket + (UINT)G.Cbuf_id * 10), rgb, Att);
            SortGT4_neo(pT_head, p4, rgb, Att);
        }
    }
}

JH_TBL Aida_jh1_tbl[23] =
{
    { 0x0061, 0x0000 },   // 0 //
    { 0x0064, 0x0000 },   // 1 //
    { 0x0049, 0x0000 },   // 2 //
    { 0x0063, 0x0000 },   // 3 //
    { 0x0078, 0x0000 },   // 4 //
    { 0x006D, 0x0000 },   // 5 //
    { 0x0076, 0x0000 },   // 6 //
    { 0x007A, 0x0000 },   // 7 //
    { 0x006C, 0x0000 },   // 8 //
    { 0x0070, 0x0000 },   // 9 //
    { 0x005B, 0x0000 },   // 10 //
    { 0x005A, 0x0000 },   // 11 //
    { 0x0058, 0x0000 },   // 12 //
    { 0x005C, 0x0000 },   // 13 //
    { 0x005E, 0x0000 },   // 14 //
    { 0x0054, 0x0000 },   // 15 //
    { 0x0062, 0x0000 },   // 16 //
    { 0x0060, 0x0000 },   // 17 //
    { 0x005D, 0x0000 },   // 18 //
    { 0x005F, 0x0000 },   // 19 //
    { 0x0051, 0x0000 },   // 20 //
    { 0x0066, 0x0000 },   // 21 //
    { 0x0065, 0x0000 }    // 22 //
};

JH_HEAD Aida_jh1_head =
{
    0x01,                                 // Parts0_no
    0x02,                                 // Parts1_no
    0x0017,                               // Vn_num
    0,                                    // p0Vec
    0,                                    // p0Nor
    0,                                    // p0Ovec
    0,                                    // p0Onor
    { 0x0000, 0x0000, 0x0000, 0x0000 },   // Parts0_off
    0,                                    // p1Vec
    0,                                    // p1Nor
    0,                                    // p1Ovec
    0,                                    // p1Onor
    { 0x0019, -199, 0x008C, 0x0000 },     // Parts1_off
    Aida_jh1_tbl                          // pJh
};

JH_TBL Aida_jh2_tbl[23] =
{
    { 0x0034, 0x0000 },   // 0 //
    { 0x0032, 0x0000 },   // 1 //
    { 0x0020, 0x0000 },   // 2 //
    { 0x0010, 0x0000 },   // 3 //
    { 0x0079, 0x0000 },   // 4 //
    { 0x0073, 0x0000 },   // 5 //
    { 0x0077, 0x0000 },   // 6 //
    { 0x007B, 0x0000 },   // 7 //
    { 0x006B, 0x0000 },   // 8 //
    { 0x006F, 0x0000 },   // 9 //
    { 0x0048, 0x0000 },   // 10 //
    { 0x0050, 0x0000 },   // 11 //
    { 0x0047, 0x0000 },   // 12 //
    { 0x0059, 0x0000 },   // 13 //
    { 0x002A, 0x0000 },   // 14 //
    { 0x0002, 0x0000 },   // 15 //
    { 0x0039, 0x0000 },   // 16 //
    { 0x002C, 0x0000 },   // 17 //
    { 0x0015, 0x0000 },   // 18 //
    { 0x002E, 0x0000 },   // 19 //
    { 0x002B, 0x0000 },   // 20 //
    { 0x0033, 0x0000 },   // 21 //
    { 0x002D, 0x0000 }    // 22 //
};

JH_HEAD Aida_jh2_head =
{
    0x01,                                 // Parts0_no
    0x05,                                 // Parts1_no
    0x0017,                               // Vn_num
    0,                                    // p0Vec
    0,                                    // p0Nor
    0,                                    // p0Ovec
    0,                                    // p0Onor
    { 0x0000, 0x0000, 0x0000, 0x0000 },   // Parts0_off
    0,                                    // p1Vec
    0,                                    // p1Nor
    0,                                    // p1Ovec
    0,                                    // p1Onor
    { 0x0019, -199, -139, 0x0000 },       // Parts1_off
    Aida_jh2_tbl                          // pJh
};

JH_TBL Aida_jh3_tbl[4] =
{
    { 0x003C, 0x0800 },   // 0 //
    { 0x0075, 0x0800 },   // 1 //
    { 0x003C, 0x0800 },   // 2 //
    { 0x0075, 0x0800 }    // 3 //
};

JH_HEAD Aida_jh3_head =
{
    0x02,                               // Parts0_no
    0x05,                               // Parts1_no
    0x0002,                             // Vn_num
    0,                                  // p0Vec
    0,                                  // p0Nor
    0,                                  // p0Ovec
    0,                                  // p0Onor
    { 0x0019, -199, 0x008C, 0x0000 },   // Parts0_off
    0,                                  // p1Vec
    0,                                  // p1Nor
    0,                                  // p1Ovec
    0,                                  // p1Onor
    { 0x0019, -199, -139, 0x0000 },     // Parts1_off
    Aida_jh3_tbl                        // pJh
};

JH_TBL Aida_jh4_tbl[18] =
{
    { 0x0009, 0x0DF4 },   // 0 //
    { 0x0008, 0x0DF4 },   // 1 //
    { 0x008C, 0x0800 },   // 2 //
    { 0x0086, 0x0800 },   // 3 //
    { 0x007D, 0x0800 },   // 4 //
    { 0x007C, 0x0800 },   // 5 //
    { 0x008B, 0x0000 },   // 6 //
    { 0x0085, 0x0000 },   // 7 //
    { 0x0094, 0x0000 },   // 8 //
    { 0x0093, 0x0000 },   // 9 //
    { 0x0084, 0x0000 },   // 10 //
    { 0x008D, 0x0000 },   // 11 //
    { 0x0087, 0x0000 },   // 12 //
    { 0x008A, 0x0000 },   // 13 //
    { 0x0081, 0x0000 },   // 14 //
    { 0x0080, 0x0000 },   // 15 //
    { 0x0082, 0x0000 },   // 16 //
    { 0x0083, 0x0000 }    // 17 //
};

JH_HEAD Aida_jh4_head =
{
    0x00,                                 // Parts0_no
    0x09,                                 // Parts1_no
    0x0012,                               // Vn_num
    0,                                    // p0Vec
    0,                                    // p0Nor
    0,                                    // p0Ovec
    0,                                    // p0Onor
    { 0x0000, 0x0000, 0x0000, 0x0000 },   // Parts0_off
    0,                                    // p1Vec
    0,                                    // p1Nor
    0,                                    // p1Ovec
    0,                                    // p1Onor
    { 0x0028, 0x023B, 0x011D, 0x0000 },   // Parts1_off
    Aida_jh4_tbl                          // pJh
};

JH_TBL Aida_jh5_tbl[18] =
{
    { 0x0006, 0x0DF4 },   // 0 //
    { 0x0007, 0x0DF4 },   // 1 //
    { 0x0038, 0x0800 },   // 2 //
    { 0x0092, 0x0800 },   // 3 //
    { 0x007E, 0x0800 },   // 4 //
    { 0x007F, 0x0800 },   // 5 //
    { 0x0088, 0x0000 },   // 6 //
    { 0x0074, 0x0000 },   // 7 //
    { 0x0095, 0x0000 },   // 8 //
    { 0x0096, 0x0000 },   // 9 //
    { 0x0071, 0x0000 },   // 10 //
    { 0x0072, 0x0000 },   // 11 //
    { 0x0089, 0x0000 },   // 12 //
    { 0x003C, 0x0000 },   // 13 //
    { 0x0090, 0x0000 },   // 14 //
    { 0x0091, 0x0000 },   // 15 //
    { 0x008F, 0x0000 },   // 16 //
    { 0x008E, 0x0000 }    // 17 //
};

JH_HEAD Aida_jh5_head =
{
    0x00,                                 // Parts0_no
    0x0C,                                 // Parts1_no
    0x0012,                               // Vn_num
    0,                                    // p0Vec
    0,                                    // p0Nor
    0,                                    // p0Ovec
    0,                                    // p0Onor
    { 0x0000, 0x0000, 0x0000, 0x0000 },   // Parts0_off
    0,                                    // p1Vec
    0,                                    // p1Nor
    0,                                    // p1Ovec
    0,                                    // p1Onor
    { 0x0028, 0x023B, -285, 0x0000 },     // Parts1_off
    Aida_jh5_tbl                          // pJh
};

JH_TBL Kg_jh0_tbl[52] =
{
    { 0x0002, 0x1000 },   // 0 //
    { 0x0004, 0x1000 },   // 1 //
    { 0x0005, 0x1000 },   // 2 //
    { 0x000C, 0x1000 },   // 3 //
    { 0x000F, 0x1000 },   // 4 //
    { 0x0000, 0x0C00 },   // 5 //
    { 0x0001, 0x0C00 },   // 6 //
    { 0x0003, 0x0C00 },   // 7 //
    { 0x0006, 0x0C00 },   // 8 //
    { 0x0007, 0x0C00 },   // 9 //
    { 0x000D, 0x0C00 },   // 10 //
    { 0x001A, 0x0C00 },   // 11 //
    { 0x0016, 0x0800 },   // 12 //
    { 0x001F, 0x0800 },   // 13 //
    { 0x0017, 0x0800 },   // 14 //
    { 0x0008, 0x0800 },   // 15 //
    { 0x0018, 0x0800 },   // 16 //
    { 0x001B, 0x0800 },   // 17 //
    { 0x0019, 0x0800 },   // 18 //
    { 0x0020, 0x0400 },   // 19 //
    { 0x0021, 0x0400 },   // 20 //
    { 0x001E, 0x0400 },   // 21 //
    { 0x0009, 0x0400 },   // 22 //
    { 0x001C, 0x0400 },   // 23 //
    { 0x001D, 0x0400 },   // 24 //
    { 0x000B, 0x0400 },   // 25 //
    { 0x0013, 0x0000 },   // 26 //
    { 0x0015, 0x0000 },   // 27 //
    { 0x0012, 0x0000 },   // 28 //
    { 0x000E, 0x0000 },   // 29 //
    { 0x0010, 0x0000 },   // 30 //
    { 0x0011, 0x0000 },   // 31 //
    { 0x000A, 0x0000 },   // 32 //
    { 0x0014, 0x0000 },   // 33 //
    { 0x002B, 0x0E00 },   // 34 //
    { 0x002E, 0x0E00 },   // 35 //
    { 0x0028, 0x0E00 },   // 36 //
    { 0x0031, 0x0E00 },   // 37 //
    { 0x0025, 0x0E00 },   // 38 //
    { 0x0022, 0x0E00 },   // 39 //
    { 0x002C, 0x0800 },   // 40 //
    { 0x002F, 0x0800 },   // 41 //
    { 0x0029, 0x0800 },   // 42 //
    { 0x0032, 0x0800 },   // 43 //
    { 0x0026, 0x0800 },   // 44 //
    { 0x0023, 0x0800 },   // 45 //
    { 0x002D, 0x0000 },   // 46 //
    { 0x0030, 0x0000 },   // 47 //
    { 0x002A, 0x0000 },   // 48 //
    { 0x0033, 0x0000 },   // 49 //
    { 0x0027, 0x0000 },   // 50 //
    { 0x0024, 0x0000 }    // 51 //
};

JH_HEAD Kg_jh0_head =
{
    0x02,                                 // Parts0_no
    0x03,                                 // Parts1_no
    0x0034,                               // Vn_num
    0,                                    // p0Vec
    0,                                    // p0Nor
    0,                                    // p0Ovec
    0,                                    // p0Onor
    { 0x0000, 0x0000, 0x0000, 0x0000 },   // Parts0_off
    0,                                    // p1Vec
    0,                                    // p1Nor
    0,                                    // p1Ovec
    0,                                    // p1Onor
    { -504, 0x0000, 0x0000, 0x0000 },     // Parts1_off
    Kg_jh0_tbl                            // pJh
};

// Player jelly-hair data; Jh_set fills the pointer fields of Pl_jh_head at run time.
JH_TBL Pl_jh_tbl[73] =
{
    { 5, 0x1000 },    // 0 //
    { 7, 0x1000 },    // 1 //
    { 9, 0x1000 },    // 2 //
    { 6, 0x1000 },    // 3 //
    { 4, 0x1000 },    // 4 //
    { 8, 0x1000 },    // 5 //
    { 11, 0x1000 },   // 6 //
    { 14, 0x1000 },   // 7 //
    { 13, 0x1000 },   // 8 //
    { 28, 0x1000 },   // 9 //
    { 21, 0x1000 },   // 10 //
    { 22, 0x1000 },   // 11 //
    { 23, 0x1000 },   // 12 //
    { 20, 0x1000 },   // 13 //
    { 39, 0x1000 },   // 14 //
    { 38, 0x1000 },   // 15 //
    { 34, 0x1000 },   // 16 //
    { 43, 0x1000 },   // 17 //
    { 44, 0x1000 },   // 18 //
    { 46, 0x1000 },   // 19 //
    { 42, 0x1000 },   // 20 //
    { 41, 0x1000 },   // 21 //
    { 45, 0x1000 },   // 22 //
    { 40, 0x1000 },   // 23 //
    { 65, 0x1000 },   // 24 //
    { 69, 0x1000 },   // 25 //
    { 66, 0x1000 },   // 26 //
    { 67, 0x1000 },   // 27 //
    { 68, 0x1000 },   // 28 //
    { 70, 0x1000 },   // 29 //
    { 71, 0x1000 },   // 30 //
    { 72, 0x1000 },   // 31 //
    { 16, 0x0E00 },   // 32 //
    { 10, 0x0E00 },   // 33 //
    { 17, 0x0E00 },   // 34 //
    { 3, 0x0C00 },    // 35 //
    { 36, 0x0C00 },   // 36 //
    { 33, 0x0C00 },   // 37 //
    { 24, 0x0C00 },   // 38 //
    { 26, 0x0C00 },   // 39 //
    { 32, 0x0C00 },   // 40 //
    { 35, 0x0C00 },   // 41 //
    { 31, 0x0800 },   // 42 //
    { 12, 0x0800 },   // 43 //
    { 30, 0x0800 },   // 44 //
    { 18, 0x0800 },   // 45 //
    { 37, 0x0800 },   // 46 //
    { 15, 0x0800 },   // 47 //
    { 19, 0x0800 },   // 48 //
    { 0, 0x0400 },    // 49 //
    { 1, 0x0400 },    // 50 //
    { 25, 0x0400 },   // 51 //
    { 2, 0x0400 },    // 52 //
    { 27, 0x0400 },   // 53 //
    { 29, 0x0400 },   // 54 //
    { 56, 0x0400 },   // 55 //
    { 49, 0x0400 },   // 56 //
    { 48, 0x0400 },   // 57 //
    { 50, 0x0400 },   // 58 //
    { 57, 0x0400 },   // 59 //
    { 47, 0x0400 },   // 60 //
    { 51, 0x0200 },   // 61 //
    { 58, 0x0200 },   // 62 //
    { 53, 0x0000 },   // 63 //
    { 61, 0x0000 },   // 64 //
    { 62, 0x0000 },   // 65 //
    { 54, 0x0000 },   // 66 //
    { 55, 0x0000 },   // 67 //
    { 60, 0x0000 },   // 68 //
    { 59, 0x0000 },   // 69 //
    { 52, 0x0000 },   // 70 //
    { 64, 0x0000 },   // 71 //
    { 63, 0x0000 }    // 72 //
};

JH_HEAD Pl_jh_head =
{
    0,                 // Parts0_no
    1,                 // Parts1_no
    73,                // Vn_num
    0,                 // p0Vec
    0,                 // p0Nor
    0,                 // p0Ovec
    0,                 // p0Onor
    { 0, 0, 0 },       // Parts0_off
    0,                 // p1Vec
    0,                 // p1Nor
    0,                 // p1Ovec
    0,                 // p1Onor
    { 29, 19, 0 },     // Parts1_off
    Pl_jh_tbl          // pJh
};
