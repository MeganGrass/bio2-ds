/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\OBA.C
 */

#include "DEF\TYPES.H"
#include <LIBGS.H>
#include <LIBGTE.H>
#include "OBA.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "SCA.H"
#include "LIB\DIV_CK.H"

ULONG Oba_ck_hit(ENEMY_WORK* pEm1, ENEMY_WORK* pEm2)
{
    static LONG Hit_flg;    // set to 1 as soon as any box pair collides
    static LONG nOb1;       // outer-loop box countdown
    static LONG nOb2;       // inner-loop box countdown

    LONG x;           // X distance from box 1 to box 2
    LONG z;           // Z distance from box 1 to box 2
    LONG r;           // sum of both box radii, then the penetration depth
    LONG r2;          // horizontal distance between the box centres (incremented before dividing)
    LONG h;           // sum of both box half-heights
    LONG y;           // vertical offset between the two boxes
    LONG w1;          // box 1 radius
    LONG hosei_x;     // X push-out correction applied to pEm2
    LONG hosei_z;     // Z push-out correction applied to pEm2
    AT_DATA* pAtd1;   // current box of pEm1
    AT_DATA* pAtd2;   // current box of pEm2

    if (((pEm1->Be_flg | pEm2->Be_flg) & EM_BE_DYING) != 0)
        return 0;
    if ((pEm1->Be_flg & pEm2->Be_flg & EM_BE_GRAPPLE_OK) != 0)
        return 0;
    if ((pEm2->Be_flg & EM_BE_FALLING) != 0)
        return 0;

    nOb1 = pEm1->nOba;
    pAtd1 = pEm1->Atd;
    Hit_flg = 0;

    // w1 is the first box's radius; the inner box steps through pAtd2
out_loop:
    if (--nOb1 < 0)
        goto out_end;
    pAtd2 = pEm2->Atd;
    w1 = pAtd1->At_w;
    nOb2 = pEm2->nOba;
in_loop:
    if (--nOb2 < 0)
        goto in_end;
    r = w1 + pAtd2->At_w;
    x = pAtd2->X - pAtd1->X;
    if ((ULONG)(x + r) <= (ULONG)(r * 2))
    {
        z = pAtd2->Z - pAtd1->Z;
        if ((ULONG)(z + r) <= (ULONG)(r * 2))
        {
            r2 = SquareRoot0(x * x + z * z);
            r -= r2;
            if (0 < r)
            {
                h = (ULONG)pAtd2->At_h + (ULONG)pAtd1->At_h;
                y = pAtd2->Y - pAtd1->Y;
                if ((-h < y) && (y < h))
                {
                    r2++;
                    DIV_S(hosei_x, x * r, r2);
                    y = ((LONG)pEm2->Old_y + (LONG)pAtd2->Ofs_y) - pAtd1->Y;
                    DIV_S(hosei_z, z * r, r2);

                    // pEm2 was not overlapping vertically last frame: on each axis where its
                    // position crossed pEm1's this frame, push it back toward the side it came from
                    if ((y <= -h) || (h <= y))
                    {
                        if (((pEm2->Old_x < pEm1->Pos_x) && (pEm1->Pos_x < pEm2->Pos_x)) || ((pEm1->Pos_x < pEm2->Old_x) && (pEm2->Pos_x < pEm1->Pos_x)))
                        {
                            DIV_S(hosei_x, -(x * r), r2);
                            if (hosei_x > 0)
                            {
                                hosei_x = w1 * 2 - hosei_x;
                            }
                            else
                            {
                                hosei_x = -(w1 * 2) - hosei_x;
                            }
                        }
                        if (((pEm2->Old_z < pEm1->Pos_z) && (pEm1->Pos_z < pEm2->Pos_z)) || ((pEm1->Pos_z < pEm2->Old_z) && (pEm2->Pos_z < pEm1->Pos_z)))
                        {
                            DIV_S(hosei_z, -(z * r), r2);
                            if (hosei_z > 0)
                            {
                                hosei_z = w1 * 2 - hosei_z;
                            }
                            else
                            {
                                hosei_z = -(w1 * 2) - hosei_z;
                            }
                        }
                    }

                    if ((pEm1->Be_flg & EM_BE_EM37_STATE) != 0)
                    {
                        // clamps a positive hosei_x by writing hosei_z = 100 instead
                        if (100 < ((hosei_x < 0) ? -hosei_x : hosei_x))
                        {
                            if (hosei_x < 0)
                            {
                                hosei_x = -100;
                            }
                            else
                            {
                                hosei_z = 100;
                            }
                        }
                        if (100 < ((hosei_z < 0) ? -hosei_z : hosei_z))
                        {
                            if (hosei_z < 0)
                            {
                                hosei_z = -100;
                            }
                            else
                            {
                                hosei_z = 100;
                            }
                        }
                    }

                    Hit_flg = 1;
                    pEm2->Pos_x += hosei_x;
                    pEm2->Pos_z += hosei_z;
                    pAtd2->X += hosei_x;
                    pAtd2->Z += hosei_z;
                    pEm2->At_em_no = pEm1->Work_no;
                }
            }
        }
    }
    pAtd2++;
    goto in_loop;
in_end:
    pAtd1++;
    goto out_loop;
out_end:
    return Hit_flg;
}

ULONG Oba_ck_em_at(SVECTOR* pPos, LONG R, LONG H)
{
    // unused; reserves a static slot ahead of nOb so the bss layout stays as is
    static LONG Oba_ck_em_at_pad;
    static LONG nOb;    // inner-loop box countdown

    LONG x;                // X distance from the box to pPos
    LONG z;                // Z distance from the box to pPos
    LONG r;                // sum of the radii, then the penetration depth
    LONG h;                // box half-height plus H
    LONG y;                // vertical offset between the box and pPos
    AT_DATA* pAtd;         // current box of the enemy being tested
    ENEMY_WORK* pEm;       // enemy being tested
    ENEMY_WORK** ppEm;     // cursor into the enemy pointer list
    tagGLOBAL* pG;         // local alias for global G state

    pG = &G;
    ppEm = pG->pEnemy;
    if (pG->ppEnemy_end != ppEm)
    {
        do
        {
            pEm = *ppEm;
            // only enemies that are active (EM_BE_ENABLED) and without EM_BE_DYING
            if ((pEm->Be_flg & EM_BE_ENABLED) != 0)
            {
                pAtd = pEm->Atd;
                if ((pEm->Be_flg & EM_BE_DYING) == 0)
                {
                    nOb = pEm->nOba;
nOb_test:
                    if (--nOb < 0)
                        goto nOb_end;
                    r = R + pAtd->At_w;
                    x = pAtd->X - pPos->vx;
                    if ((ULONG)(x + r) <= (ULONG)(r * 2))
                    {
                        z = pAtd->Z - pPos->vz;
                        // r becomes the radius minus the horizontal distance
                        if (((ULONG)(z + r) <= (ULONG)(r * 2)) && (0 < (r -= SquareRoot0(x * x + z * z))))
                        {
                            h = (ULONG)pAtd->At_h + H;
                            y = pAtd->Y - pPos->vy;
                            if ((-h < y) && (y < h))
                            {
                                if (pEm == (ENEMY_WORK*)&G.Player)
                                    return 2;
                                return 1;
                            }
                        }
                    }
                    pAtd++;
                    goto nOb_test;
nOb_end:
                    ;
                }
            }
            ppEm++;
        } while (ppEm != pG->ppEnemy_end);
    }
    return 0;
}

ULONG Oba_ck_only(VECTOR* pV, ENEMY_WORK* pEm1, ENEMY_WORK* pEm2)
{
    LONG x;    // X distance between the first boxes, offset by pV
    LONG z;    // Z distance between the first boxes, offset by pV
    LONG r;    // sum of both box radii
    LONG h;    // sum of both box half-heights
    LONG y;    // vertical offset between the first boxes

    if (((pEm1->Be_flg | pEm2->Be_flg) & EM_BE_DYING) != 0)
        return 0;
    if ((pEm1->Be_flg & pEm2->Be_flg & EM_BE_GRAPPLE_OK) != 0)
        return 0;

    r = (ULONG)pEm1->Atd[0].At_w + (ULONG)pEm2->Atd[0].At_w;
    x = pEm2->Atd[0].X - (pV->vx + pEm1->Atd[0].Atw_x);
    z = pEm2->Atd[0].Z - (pV->vz + pEm1->Atd[0].Atw_z);
    if ((ULONG)(x + r) > (ULONG)(r * 2))
        return 0;
    if ((ULONG)(z + r) > (ULONG)(r * 2))
        return 0;
    if (r - SquareRoot0(x * x + z * z) <= 0)
        return 0;

    h = (ULONG)pEm2->Atd[0].At_h + (ULONG)pEm1->Atd[0].At_h;
    y = pEm2->Atd[0].Y - (pV->vy + pEm1->Atd[0].Ofs_y);
    if ((y <= -h) || (h <= y))
        return 0;
    return 1;
}

VOID Oba_set_ofs(ENEMY_WORK* pEm, VECTOR* pPos)
{
    SVECTOR ATsvec;      // facing angles, then the box's local offset
    VECTOR ATvec;        // box offset rotated into world orientation
    MATRIX ATmp_m;       // rotation matrix built from the enemy's facing
    ULONG nOba;          // boxes remaining
    AT_DATA* pAtd;       // current box

    pAtd = &pEm->Atd[0];
    nOba = pEm->nOba;
    if (nOba == 0)
        return;
    do
    {
        ATsvec.vy = pEm->Cdir_y;
        ATsvec.vz = 0;
        ATsvec.vx = 0;
        RotMatrix(&ATsvec, &ATmp_m);
        if ((pEm->Be_flg & EM_BE_SUPER_MATRIX) != 0)
        {
            MulMatrix2((MATRIX*)pEm->pSuper, &ATmp_m);
        }

        ATsvec.vx = pAtd->Ofs_x;
        ATsvec.vy = pAtd->Ofs_y;
        ATsvec.vz = pAtd->Ofs_z;
        ApplyMatrix(&ATmp_m, &ATsvec, &ATvec);
        pAtd->Atw_x = (SHORT)ATvec.vx;
        pAtd->Atw_z = (SHORT)ATvec.vz;
        pAtd->X = pPos->vx + ATvec.vx;
        pAtd->Y = pPos->vy + ATvec.vy;
        pAtd->Z = pPos->vz + ATvec.vz;
        pAtd++;
        nOba--;
    } while (nOba != 0);
}

VOID Oba_ck_em(ENEMY_WORK* pEm)
{
    ENEMY_WORK* pEm2;      // other enemy being tested against pEm
    ENEMY_WORK** ppEm;     // cursor into the enemy pointer list

    Oba_set_ofs(pEm, (VECTOR*)&pEm->Pos_x);
    pEm->At_em_no = 0xFF;
    ppEm = G.pEnemy;
    if (ppEm != G.ppEnemy_end)
    {
em_loop:
        pEm2 = *ppEm;
        if ((pEm != pEm2) && ((pEm2->Be_flg & EM_BE_ENABLED) != 0))
        {
            Oba_ck_hit(pEm2, pEm);
        }
        ppEm++;
        if (ppEm != G.ppEnemy_end)
            goto em_loop;
    }
}

VOID Oba_ck_em2(ENEMY_WORK* pEm)
{
    ENEMY_WORK* pEm2;      // other enemy being tested against pEm
    ENEMY_WORK** ppEm;     // cursor into the enemy pointer list
    ULONG Set_bit;         // bit for the current enemy slot, starting at 0x8000 and shifting right
    ULONG Ck_bit;          // accumulated hit bits, stored to At_em_flg

    Oba_set_ofs(pEm, (VECTOR*)&pEm->Pos_x);
    Set_bit = 0x8000;
    pEm->At_em_no = 0xFF;
    Ck_bit = 0;
    ppEm = G.pEnemy;
    if (ppEm != G.ppEnemy_end)
    {
em2_loop:
        pEm2 = *ppEm;
        if ((pEm != pEm2) && ((pEm2->Be_flg & EM_BE_ENABLED) != 0) && (Oba_ck_hit(pEm2, pEm) != 0))
        {
            Ck_bit |= Set_bit;
        }
        Set_bit >>= 1;
        ppEm++;
        if (ppEm != G.ppEnemy_end)
            goto em2_loop;
    }
    pEm->At_em_flg = (USHORT)Ck_bit;
}

VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Sc_id)
{
    pEm->Sca_info = 0;
    if (((pEm->Be_flg & SC_AT) == 0) && (pEm->pOn_om == NULL))
    {
        pEm->Be_flg &= ~EM_BE_TERRAIN;
        pEm->Sca_info = Sca_ck_hit((VECTOR*)pEm->Atd, (ULONG)pEm->Atd[0].W, 1 << pEm->nFloor, Sc_id | 0x1000000);
        pEm->pSca_hit_data = G.pSca_hit_data[0];
    }
    pEm->Sca_old_x = (SHORT)pEm->Atd[0].X;
    pEm->Sca_old_z = (SHORT)pEm->Atd[0].Z;
}
