/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SCA.C
 */

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <ABS.H>
#include <LIBGTE.H>
#include <STDDEF.H>
#include "SCA.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "OM.H"
#include "OMA.H"
#include "ROOM.H"
#include "SUB.H"
#include "MATRIX.H"
#include "LIB\DIV_CK.H"
#include "FLAG\FLAG_STATUS.H"
#include "SCE\SCE_OM.H"
#include "SPL\SPL_TBL.H"

// hit handler per shape, indexed by Id & SCA_SHAPE
static SCA_RTN_FN Sca_rtn_tbl[SCA_NUM] =
{
    Sca_hit_box,       // SCA_BOX
    Sca_hit_naname_a,  // SCA_NANAME_A
    Sca_hit_naname_b,  // SCA_NANAME_B
    Sca_hit_naname_c,  // SCA_NANAME_C
    Sca_hit_naname_d,  // SCA_NANAME_D
    Sca_hit_hishi,     // SCA_HISHI
    Sca_hit_circle,    // SCA_CIRCLE
    Sca_hit_koban_x,   // SCA_KOBAN_X
    Sca_hit_koban_z,   // SCA_KOBAN_Z
    Sca_hit_box,       // SCA_CLIMB
    Sca_hit_box,       // SCA_DROP
    Sca_hit_slope,     // SCA_SLOPE
    Sca_hit_box,       // SCA_STAIRS
    Sca_hit_curve,     // SCA_CURVE
};

// per Id & SCA_SHAPE, 16 rows: nonzero means Sca_ck_line skips the shape
static UCHAR Sca_no_ck_tbl[SCA_SHAPE + 1] =
{
    0x00,   // SCA_BOX
    0x01,   // SCA_NANAME_A
    0x01,   // SCA_NANAME_B
    0x01,   // SCA_NANAME_C
    0x01,   // SCA_NANAME_D
    0x01,   // SCA_HISHI
    0x00,   // SCA_CIRCLE
    0x00,   // SCA_KOBAN_X
    0x00,   // SCA_KOBAN_Z
    0x00,   // SCA_CLIMB
    0x00,   // SCA_DROP
    0x00,   // SCA_SLOPE
    0x00,   // SCA_STAIRS
    0x01,   // SCA_CURVE
    0x00,   // 14 (not a shape)
    0x00,   // 15 (not a shape)
};

static SHORT Gnd_y;         // ground Y accumulated by Sca_get_ground
static ULONG In_flg;        // Sca_ck_line: bit 0 no endpoint inside in X/Z, bit 1 none inside in Z/Y
static SCA_DATA Tmp_Scd[1]; // scratch circle built by the koban functions
LONG Ground_in_flg;         // bit 0: Y > 0 or inside a box; bit 1: above the bottom of a box holding the position or topping out at it
LONG Ground_in_pos;         // smallest (highest) top Y of the boxes that hold the position, 0 if none
LONG Ceiling;               // largest bottom Y of the entries at or above the position, from the room header's Ceiling
LONG Ceiling_in_pos;        // largest bottom Y of the boxes that set Ground_in_flg bit 1, from the room header's Ceiling
ULONG Ceiling_wk_ofs;       // not used; layout padding
UCHAR Ceiling_wk_ctr[136];  // not used; layout padding
SCA_DATA* pStairs;          // last SCA_STAIRS entry matched by Sca_ck_hit without SCA_EXCLUDE bits

ULONG Sca_get_area(LONG X, LONG Z, LONG Cx, LONG Cz)
{
    // (1 << (X < Cx)) << (2 * (Z < Cz)): one SCA_AREA_* bit
    return (1 << ((UINT)(X - Cx) >> 0x1F)) << ((UINT)(Z - Cz) >> 0x1E & 2);
}

ULONG Sca_ck_hit(VECTOR* pPos, LONG R, ULONG Floor, ULONG Flg)
{
    static SHORT Hit_flg;             // SCA_HIT_* result
    static SCA_DATA** pSca_data;      // write position in G.pSca_hit_data
    static LONG Old_x;                // enemy X saved before a shape's push-out handler
    static LONG Old_z;                // enemy Z saved before a shape's push-out handler
    ENEMY_WORK* pEm;                  // G.pEm
    SCA_DATA* pT_xz;                  // list header, then the entry being tested
    SCA_DATA* pEnd;                   // one past the last entry
    ULONG Area;                       // quadrant bit of the position (Sca_get_area)
    ULONG Id_mask;                    // Flg & 0xFFFF: the entry must share one of these Id bits
    ULONG cur_flags;                  // Hit_flg before the ck_update block
    ULONG new_flags;                  // shape test result for the ck_update block
    LONG rot_r;                       // always equal to R; separate variable kept for code generation
    LONG Pos_x;                       // pPos->vx + R, updated when R is recomputed or the body is pushed
    LONG Pos_z;                       // pPos->vz + R

    // block-local GLOBAL pointer and this load order are kept for code generation
    {
        GLOBAL* pG = &G;

        pSca_data = pG->pSca_hit_data;
        *pSca_data = 0;
        pEm = pG->pEm;
    }
    Id_mask = Flg & 0xFFFF;
    Flg >>= 16;     // from here Flg is the SCA_EXCLUDE bits only
    pT_xz = (SCA_DATA*)G.pRoom->pSca;
    pEnd = pT_xz + ((SCA_HEAD*)pT_xz)->Num;
    Pos_x = pPos->vx;
    Pos_z = pPos->vz;
    // SCA_HEAD Cx/Cz are at the offsets of an entry's X/Z, so they are read through pT_xz
    Area = Sca_get_area(Pos_x, Pos_z, pT_xz->X, pT_xz->Z);
    Pos_x += R;
    Pos_z += R;
    Hit_flg = 0;

    goto next;      // element 0 is the SCA_HEAD: skip it
check_entry:
    {    // braces and the loop-end do/while (0) are for code generation
        if ((pT_xz->Type & Area) == 0)
        {
            goto next;
        }

        if ((R & 1) != 0)
        {
            // odd R: recomputed from the enemy box (Atd[0].W, D) and the angle between its heading and the
            // entry's centre, folded into one quadrant; Ang is reused for all steps for code generation
            SHORT Ang;      // angle to the box centre, folded into one quadrant
            LONG Tmp_x;     // x delta to the box centre
            LONG Tmp_z;     // z delta to the box centre

            // deltas are from (Pos_x, Pos_z), which include R; Pos_z is reused for the z delta and assigned
            // again below. order, reuse and do/while (0) are kept for code generation
            do
            {
                do
                {
                    Tmp_x = (pT_xz->X + (pT_xz->W >> 1)) - Pos_x;
                    Pos_z = (pT_xz->Z + (pT_xz->D >> 1)) - Pos_z;
                    Tmp_z = Pos_z;
                    Ang = ratan2(Tmp_z, Tmp_x);
                } while (0);
            } while (0);
            Ang -= pEm->Cdir_y;
            Ang &= ANGLE_MASK;
            if ((Ang & 0xC00) == 0xC00)
            {
                Ang = ANGLE_360 - Ang;
            }
            else if ((Ang & ANGLE_180) != 0)
            {
                Ang -= ANGLE_180;
            }
            else if ((Ang & ANGLE_90) != 0)
            {
                Ang = ANGLE_180 - Ang;
            }
            Pos_z = pEm->Atd[0].D;
            R = pEm->Atd[0].W;
            do
            {
                if (pEm->Atd[0].D < pEm->Atd[0].W)
                {
                    R = Pos_z + (((R - Pos_z) * rcos(Ang)) >> 12);
                }
                else
                {
                    R += ((Pos_z - R) * rsin(Ang)) >> 12;
                }
                rot_r = R;
            } while (0);
            Pos_x = pPos->vx + rot_r;
            Pos_z = pPos->vz + R;
        }

        // unsigned range test: skips the entry unless X - R <= vx < X + W + R (Pos_x is vx + R); the Z test
        // is the same with Z and D
        if ((UINT)(Pos_x - pT_xz->X) >= (UINT)pT_xz->W + (UINT)(R * 2))
        {
            goto next;
        }
        if ((UINT)(Pos_z - pT_xz->Z) >= (UINT)pT_xz->D + (UINT)(R * 2))
        {
            goto next;
        }
        if ((pT_xz->Id & Id_mask) == 0)
        {
            goto next;
        }
        if ((pT_xz->Id & Flg) != 0)    // has an excluded bit
        {
            goto next;
        }
        if ((pT_xz->Floor & Floor) == 0)
        {
            goto next;
        }

        *pSca_data = pT_xz;
        pSca_data++;
        *pSca_data = NULL;

        if (Flg != 0)    // SCA_EXCLUDE bits given
        {
            // EM_BE_TERRAIN is set only when Z moved; X movement is not tested
            Old_x = pEm->Atd[0].X;
            Old_z = pEm->Atd[0].Z;
            if (Sca_rtn_tbl[pT_xz->Id & SCA_SHAPE](pEm, R, pT_xz) != 0)
            {
                LONG Dif;   // distance the shape handler moved the enemy, first on X, then reused for Z

                Hit_flg |= SCA_HIT_SOLID;

                Dif = pEm->Atd[0].X - Old_x;
                Pos_x += Dif;
                pEm->Pos_x += Dif;
                pEm->Base_pos_x += Dif;

                Dif = pEm->Atd[0].Z - Old_z;
                Pos_z += Dif;
                pEm->Pos_z += Dif;
                pEm->Base_pos_z += Dif;
                if (Dif != 0)
                {
                    pEm->Be_flg |= EM_BE_TERRAIN;
                }
            }
        }
        else
        {
            // flags only: SCA_NANAME_A to SCA_CIRCLE OR the result of the shape's Sca_ck_* test on Atd[0] (not
            // pPos) into Hit_flg at ck_update; the other shapes add their SCA_HIT_* bit (SCA_STAIRS also sets
            // pStairs), SCA_CURVE and unknown shapes none
            switch (pT_xz->Id & SCA_SHAPE)
            {
            case SCA_BOX:
            case SCA_KOBAN_X:
            case SCA_KOBAN_Z:
                Hit_flg |= SCA_HIT_SOLID;
                break;
            case SCA_NANAME_A:
                new_flags = Sca_ck_naname_a((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                // SCA_NANAME_A to SCA_CIRCLE share this block: ORs new_flags into Hit_flg. both branches of
                // if (R) are identical, kept for code generation
ck_update:
                if (R)
                {
                    cur_flags |= new_flags;
                    Hit_flg = cur_flags;
                }
                else
                {
                    cur_flags |= new_flags;
                    Hit_flg = cur_flags;
                }
                break;
            case SCA_NANAME_B:
                new_flags = Sca_ck_naname_b((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                goto ck_update;
            case SCA_NANAME_C:
                new_flags = Sca_ck_naname_c((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                goto ck_update;
            case SCA_NANAME_D:
                new_flags = Sca_ck_naname_d((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                goto ck_update;
            case SCA_HISHI:
                new_flags = Sca_ck_hishi((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                goto ck_update;
            case SCA_CIRCLE:
                new_flags = Sca_ck_circle((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                goto ck_update;
            case SCA_CLIMB:
                Hit_flg |= SCA_HIT_CLIMB;
                break;
            case SCA_DROP:
                Hit_flg |= SCA_HIT_DROP;
                break;
            case SCA_SLOPE:
                Hit_flg |= SCA_HIT_SLOPE;
                break;
            case SCA_STAIRS:
                Hit_flg |= SCA_HIT_STAIRS;
                pStairs = pT_xz;
                break;
            default:
                break;
            }
        }
    }
next:
    do
    {
        if (++pT_xz != pEnd)
        {
            goto check_entry;
        }
    } while (0);
    return Hit_flg;
}

ULONG Sca_ck_hit_om(OBJ_MODEL_WORK* pOm, ULONG Att, ULONG Exclude)
{
    static SHORT Hit_flg;           // SCA_HIT_* result
    register SCA_DATA* pT_xz;       // list header, then the entry being tested
    register SCA_DATA* pEnd;        // one past the last entry
    USHORT Area;                    // quadrant bit of the model position (Sca_get_area)
    ULONG Id;                       // Id of the entry for the two flag tests
    register ULONG Floor_bit;       // 1 << model floor, matched against each entry's Floor mask
    register LONG Pos_x;            // model centre X (Pos_x + Atw_x) plus half width W; refreshed after a box push
    register LONG Pos_z;            // model centre Z (Pos_z + Atw_z) plus half depth D; refreshed after a box push
    register LONG Rx;               // Atd[0].W, then doubled: full width of the model box
    register LONG Rz;               // Atd[0].D, then doubled: full depth of the model box

    (VOID)Att;       // not read
    if ((pOm->Be_flg & OM_NO_HIT_TEST) != 0)
    {
        return 0;
    }

    Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x;
    Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z;
    pT_xz = (SCA_DATA*)G.pRoom->pSca;
    pEnd = pT_xz + ((SCA_HEAD*)pT_xz)->Num;
    Area = Sca_get_area(Pos_x, Pos_z, ((SCA_HEAD*)pT_xz)->Cx, ((SCA_HEAD*)pT_xz)->Cz);
    Rx = pOm->Atd[0].W;
    Rz = pOm->Atd[0].D;
    Floor_bit = 1UL << pOm->nFloor;
    Hit_flg = 0;
    Pos_x += Rx;
    Pos_z += Rz;
    Rx <<= 1;
    Rz <<= 1;

    // unsigned overlap test: Pos_x is the model centre plus half width, Rx the full width, so the compare
    // passes when the boxes overlap on that axis; the Z test is the same with D and Rz. the list starts
    // after the header, so the first pass enters at next
    goto next;
check_entry:
    {
        if ((pT_xz->Type & Area) == 0)
        {
            goto next;
        }
        if ((UINT)(Pos_x - pT_xz->X) >= (UINT)pT_xz->W + (UINT)Rx)
        {
            goto next;
        }
        if ((UINT)(Pos_z - pT_xz->Z) >= (UINT)pT_xz->D + (UINT)Rz)
        {
            goto next;
        }
        Id = pT_xz->Id;
        if ((Id & SCA_OM) == 0)    // Att is not used; SCA_OM is fixed
        {
            goto next;
        }
        if ((Id & Exclude) != 0)
        {
            goto next;
        }
        if ((pT_xz->Floor & Floor_bit) == 0)
        {
            goto next;
        }

        if ((pT_xz->Id & SCA_SHAPE) != SCA_DROP)
        {
            if (Exclude != 0)
            {
                // pOm is cast to ENEMY_WORK (shared Atd and Sca_old prefix); Rz >> 1 stands in for R, used only
                // by Sca_hit_box2. Sca_hit_box writes Atd[0], but the refresh below reads Pos_x/z + Atw_x/z,
                // which the push leaves unchanged, so it restores the pre-push values
                Sca_hit_box((ENEMY_WORK*)pOm, Rz >> 1, pT_xz);
                Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x + (Rx >> 1);
                Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z + (Rz >> 1);
            }
            Hit_flg |= SCA_HIT_SOLID;
        }
        else
        {
            Hit_flg |= SCA_HIT_DROP;
        }
    }
next:
    do
    {
        if (++pT_xz != pEnd)
        {
            goto check_entry;
        }
    } while (0);
    return (ULONG)Hit_flg;
}

ULONG Sca_hit_box2(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    LONG Lim_x;    // allowed X offset: nearer of the far (+X) and near (-X) edges
    LONG Lim_z;    // allowed Z offset: nearer of the far (+Z) and near (-Z) edges
    LONG Far_x;    // offset to the far (+X) limit, expanded by the enemy's half width Atd[0].W
    LONG Near_x;   // offset to the near (-X) limit
    LONG Far_z;    // offset to the far (+Z) limit, expanded by R
    LONG Near_z;   // offset to the near (-Z) limit

    Far_x = (pT_xz->W + pT_xz->X + pEm->Atd[0].W) - pEm->Atd[0].X + 1;
    Near_x = (pT_xz->X - pEm->Atd[0].W) - pEm->Atd[0].X - 1;
    Lim_x = Far_x;
    if (-Near_x < Far_x)
    {
        Lim_x = Near_x;
    }

    Far_z = (pT_xz->D + pT_xz->Z + R) - pEm->Atd[0].Z + 1;
    Near_z = (pT_xz->Z - R) - pEm->Atd[0].Z - 1;
    Lim_z = Far_z;
    if (-Near_z < Far_z)
    {
        Lim_z = Near_z;
    }

    return Sca_hosei_box(pEm, (SVECTOR*)&pEm->Sca_old_x, Lim_x, Lim_z);
}

ULONG Sca_hit_box(ENEMY_WORK* pEm, LONG R, SCA_DATA* pScd)
{
    register LONG Gap_x;          // (Sca_old_x + Atd.W) - pScd->X: old position against box, X
    register LONG Gap_z;          // (Sca_old_z + Atd.D) - pScd->Z: old position against box, Z
    register ULONG Side;          // bit 1: push out on X, bit 0: push out on Z
    register LONG Span_x;         // Atd.W * 2 + pScd->W: separation at which the boxes touch on X
    register LONG Span_z;         // Atd.D * 2 + pScd->D: separation at which the boxes touch on Z
    register LONG Pos;            // box centre on the pushed axis (pScd->X or Z plus half the box)
    register LONG Dold;           // Atd.X (or Z) minus the saved position: sign selects the push direction

    Gap_x = pEm->Sca_old_x + pEm->Atd[0].W - pScd->X;
    Gap_z = pEm->Sca_old_z + pEm->Atd[0].D - pScd->Z;
    Span_x = pEm->Atd[0].W * 2 + pScd->W;
    Span_z = pEm->Atd[0].D * 2 + pScd->D;

    // unsigned compares: a negative gap is outside on that axis
    Side = ((ULONG)Gap_x >= Span_x) << 1;
    Side |= (ULONG)Gap_z >= Span_z;

    // a gap of -1 or Span + 1 is the 1-unit margin Sca_hit_box2 leaves: push on this axis only, overriding the
    // compare above; Z is tested next and wins
    if (Gap_x == -1 || Gap_x == Span_x + 1)
    {
        Side = 2;
    }

    if (Gap_z == -1 || Gap_z == pScd->D + pEm->Atd[0].D * 2 + 1)
    {
        Side = 1;
    }

    if (Side == 0)
    {
        return Sca_hit_box2(pEm, R, pScd);
    }

    if (Side & 2)
    {
        Dold = pEm->Atd[0].X - pEm->Sca_old_x;
        // Span_x is reused as the push extent on X
        Span_x = pEm->Atd[0].W + (pScd->W >> 1) + 1;
        Pos = pScd->X + (pScd->W >> 1);
        pEm->Atd[0].X = (Dold >= 0) ? Pos - Span_x : Pos + Span_x;
    }
    if (Side & 1)
    {
        Dold = pEm->Atd[0].Z - pEm->Sca_old_z;
        // Span_z is reused as the push extent on Z
        Span_z = pEm->Atd[0].D + (pScd->D >> 1) + 1;
        Pos = pScd->Z + (pScd->D >> 1);
        pEm->Atd[0].Z = (Dold >= 0) ? Pos - Span_z : Pos + Span_z;
    }
    return 1;
}

ULONG Sca_hosei_box(ENEMY_WORK* pEm, SVECTOR* pOld, LONG X, LONG Z)
{
    volatile INT Rsv[2]; // never read; reserves frame bytes
    LONG Ex;             // copy of Atd[0].X taken before the switch; used only by the single-axis slide in case 1
    LONG Ez;             // copy of Atd[0].Z taken before the switch; used only by the single-axis slide in case 2
    UINT Mode;           // bit 0: correction X has the opposite sign to the movement from Sca_old_x, bit 1: same on Z

    (VOID)pOld; // not read; the saved position is pEm->Sca_old_x/z
    Mode = (UINT)(X ^ (pEm->Atd[0].X - pEm->Sca_old_x)) >> 31;
    Mode |= ((UINT)(Z ^ (pEm->Atd[0].Z - pEm->Sca_old_z)) >> 30) & 2;
    Ex = pEm->Atd[0].X;
    Ez = pEm->Atd[0].Z;

    switch (Mode)
    {
    case 1:
        // X only: slide on X when the step is small
        if (abs(X) <= SCA_PUSH_MAX)
        {
            pEm->Atd[0].X = Ex + X;
            return 1;
        }
        break;
    case 2:
        // Z only: slide on Z when the step is small
        if (abs(Z) <= SCA_PUSH_MAX)
        {
            pEm->Atd[0].Z = Ez + Z;
            return 1;
        }
        break;
    case 3:
        break;
    default:
        goto Agree;
    }

    // fallback: the smaller step (Z on a tie) if it is at most 2 * SCA_PUSH_MAX, else the saved position
    if (abs(X) < abs(Z))
    {
        if (abs(X) > 2 * SCA_PUSH_MAX)
        {
            goto Revert;
        }
        pEm->Atd[0].X += X;
    }
    else
    {
        if (abs(Z) > 2 * SCA_PUSH_MAX)
        {
            goto Revert;
        }
        pEm->Atd[0].Z += Z;
    }
    return 1;

Agree:
    // neither step opposes the movement: apply only the smaller step (Z on a tie)
    if (abs(X) < abs(Z))
    {
        pEm->Atd[0].X += X;
    }
    else
    {
        pEm->Atd[0].Z += Z;
    }
    return 1;

Revert:
    pEm->Atd[0].X = pEm->Sca_old_x;
    pEm->Atd[0].Z = pEm->Sca_old_z;
    return 1;
}

ULONG Sca_hit_naname_a(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    LONG Wall_dz;   // Z offset of the R-widened wall line at Em_x relative to Z + D, then the enemy's Z distance past it
    LONG X1;        // wall end X (world / 18)
    LONG X0;        // wall start X (world / 18)
    LONG Z1;        // wall end Z (world / 18)
    LONG Z0;        // wall start Z (world / 18)
    LONG Tmp;       // side-of-wall cross product (negative: on the blocked side)
    LONG Em_x;      // enemy X before the push
    LONG Em_z;      // enemy Z before the push
    LONG Px;        // X push-out distance
    LONG Pz;        // Z push-out distance
    LONG Tx;        // wall run scaled to the enemy's Z distance

    Em_x = pEm->Atd[0].X;
    Em_z = pEm->Atd[0].Z;
    Wall_dz = (-(R * 2) - pT_xz->D) * (Em_x - (pT_xz->X - R));
    Wall_dz /= pT_xz->W + R * 2;

    // the widened line starts at (X - R, Z + D); Sca_ck_naname_a uses (X - R, Z + D + R)
    if (Wall_dz < Em_z - (pT_xz->D + pT_xz->Z))
    {
        X0 = (SHORT)(pT_xz->X / 18);
        Z0 = (pT_xz->D + pT_xz->Z) / 18;
        X1 = (pT_xz->W + pT_xz->X) / 18;
        Z1 = (SHORT)(pT_xz->Z / 18);

        Tmp = (Z1 - Z0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Z1 + X1 * Z0;

        if (Tmp < 0)
        {
            // unsigned compare: 0 <= Em_x - X < W + R and 0 <= Em_z - Z < D + R (the box grown by R on its
            // +X and +Z edges only)
            if ((ULONG)(Em_x - pT_xz->X) < pT_xz->W + R && (ULONG)(Em_z - pT_xz->Z) < pT_xz->D + R)
            {
                return Sca_hit_box(pEm, R, pT_xz);
            }

            return 1;
        }

        // Wall_dz becomes the enemy's Z distance past the line; Tx is the wall's X run for that rise, slope
        // (W + R) / (D + R) (not (W + 2R) / (D + 2R) as in the side test above). (Px, Pz) is the foot of the
        // perpendicular from the enemy onto the wall
        Wall_dz = Em_z - (pT_xz->D + pT_xz->Z) - Wall_dz;
        Tx = (pT_xz->W + R) * Wall_dz / (pT_xz->D + R);

        Px = (Tx * Wall_dz * Wall_dz) / (Tx * Tx + Wall_dz * Wall_dz);
        Pz = (Tx * Tx * Wall_dz) / (Tx * Tx + Wall_dz * Wall_dz);

        if (abs(Px) > SCA_PUSH_MAX)
        {
            goto Revert;
        }
        if (abs(Pz) > SCA_PUSH_MAX)
        {
            goto Revert;
        }

        pEm->Atd[0].X = Em_x - Px;
        pEm->Atd[0].Z -= Pz;

        // a pre-push position on the solid side of the real wall means the enemy crossed it: restore the
        // saved position
        Tmp = (Em_x / 18 - X0) * (Z1 - Z0) - (Em_z / 18 - Z0) * (X1 - X0);

        if (Tmp < 0)
        {
            goto Revert;
        }
        return 1;

Revert:
        pEm->Atd[0].X = pEm->Sca_old_x;
        pEm->Atd[0].Z = pEm->Sca_old_z;
        return 1;
    }

    return 0;
}

ULONG Sca_ck_naname_a(VECTOR* pPos, LONG R, SCA_DATA* pT_xz)
{
    LONG Dx;      // pos.x relative to the left edge moved out by R
    LONG Slope;   // -(D + 2R)
    LONG Span;    // W + 2R
    LONG Dz;      // pos.z relative to the far (+Z) edge moved out by R

    Dx = pPos->vx - (pT_xz->X - R);
    Slope = -pT_xz->D - R * 2;
    Span = pT_xz->W + R * 2;
    Dz = pPos->vz - (pT_xz->Z + pT_xz->D + R);
    {
        LONG Quot;   // edge line height at pos.x: Dx * Slope / Span
        DIV_S(Quot, Dx * Slope, Span);
        return (ULONG)(Quot < Dz);
    }
}

ULONG Sca_hit_naname_b(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    register LONG Diag_z;       // Z offset of the R-widened wall line at Em_x, then the enemy's Z distance past it
    register LONG Cx1;          // wall end X (box right, world / 18)
    register LONG Cx_near;      // wall start X (box left, world / 18)
    register LONG Cz1;          // wall start Z (box far edge Z + D, world / 18)
    register LONG Cz_near;      // wall end Z (box near edge Z, world / 18)
    register LONG Tmp;          // side-of-wall cross product (negative: on the blocked side)
    register LONG Em_x;         // enemy X before the push
    register LONG Em_z;         // enemy Z before the push
    register SHORT X1;          // box right edge: X + W
    register SHORT Z1;          // box far edge: Z + D
    register LONG Qx;           // X push-out distance
    register LONG Qz;           // Z push-out distance
    register LONG Qa;           // wall run scaled to the enemy's Z distance

    Em_x = pEm->Atd[0].X;
    Em_z = pEm->Atd[0].Z;
    X1 = pT_xz->W + pT_xz->X;
    Z1 = pT_xz->D + pT_xz->Z;

    Diag_z = (Z1 - (pT_xz->Z - R)) * (Em_x - pT_xz->X);
    Diag_z /= X1 + R - pT_xz->X;

    if (Diag_z < Em_z - (pT_xz->Z - R))
    {
        Cx_near = (SHORT)(pT_xz->X / 18);
        Cz_near = (SHORT)(pT_xz->Z / 18);
        Cx1 = (SHORT)(X1 / 18);
        Cz1 = (SHORT)(Z1 / 18);

        Tmp = (Cz1 - Cz_near) * (pEm->Sca_old_x / 18) - (Cx1 - Cx_near) * (pEm->Sca_old_z / 18) - Cx_near * Cz1 + Cx1 * Cz_near;

        if (Tmp < 0)
        {
            if ((ULONG)(Em_x - (pT_xz->X - R)) < pT_xz->W + R && (ULONG)(Em_z - pT_xz->Z) < pT_xz->D + R)
            {
                return Sca_hit_box(pEm, R, pT_xz);
            }

            return 1;
        }

        Diag_z = Em_z - (pT_xz->Z - R) - Diag_z;
        Qa = (X1 + R - pT_xz->X) * Diag_z / (Z1 - (pT_xz->Z - R));

        Qx = (Qa * Diag_z * Diag_z) / (Qa * Qa + Diag_z * Diag_z);
        Qz = (Qa * Qa * Diag_z) / (Qa * Qa + Diag_z * Diag_z);

        if (abs(Qx) > SCA_PUSH_MAX)
        {
            goto Revert;
        }
        if (abs(Qz) > SCA_PUSH_MAX)
        {
            goto Revert;
        }

        pEm->Atd[0].X = Em_x + Qx;
        pEm->Atd[0].Z -= Qz;

        // a pre-push position on the solid side of the real wall means the enemy crossed it: restore the
        // saved position (this handler tests the line from (X, Z - R) to (X + W + R, Z + D); Sca_ck_naname_b
        // uses a wider one)
        Tmp = (Em_x / 18 - Cx_near) * (Cz1 - Cz_near) - (Em_z / 18 - Cz_near) * (Cx1 - Cx_near);

        if (Tmp < 0)
        {
            goto Revert;
        }
        return 1;
Revert:
        pEm->Atd[0].X = pEm->Sca_old_x;
        pEm->Atd[0].Z = pEm->Sca_old_z;
        return 1;
    }

    return 0;
}

ULONG Sca_ck_naname_b(VECTOR* pPos, LONG R, SCA_DATA* pT_xz)
{
    LONG Dx;      // pos.x relative to the far (+X) edge moved out by R
    LONG Slope;   // -(D + 2R)
    LONG Span;    // -(W + 2R)
    LONG Dz;      // pos.z relative to the far (+Z) edge moved out by R

    Dx = pPos->vx - (pT_xz->X + pT_xz->W + R);
    Slope = -(pT_xz->D + R * 2);
    Span = -(pT_xz->W + R * 2);
    Dz = pPos->vz - (pT_xz->Z + pT_xz->D + R);
    {
        LONG Quot;   // edge line height at pos.x: Dx * Slope / Span
        DIV_S(Quot, Dx * Slope, Span);
        return (ULONG)(Quot < Dz);
    }
}

ULONG Sca_hit_naname_c(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    register LONG Wall_dz;      // Z offset of the R-widened wall line at Pos_x, then the enemy's Z distance past it
    register LONG Tmp;          // side-of-wall cross product (positive: on the blocked side)
    register LONG X1;           // wall end X (world / 18)
    register LONG X0;           // wall start X (world / 18)
    register LONG Z1;           // wall end Z (world / 18)
    register LONG Z0;           // wall start Z (world / 18)
    register LONG Pos_x;        // enemy X before the push
    register LONG Pos_z;        // enemy Z before the push
    register SHORT Right_x;     // box right edge: X + W
    register SHORT Far_z;       // box far edge: Z + D
    register LONG Px;           // X push-out distance
    register LONG Pz;           // Z push-out distance
    register LONG Tx;           // wall run scaled to the enemy's Z distance

    Pos_x = pEm->Atd[0].X;
    Pos_z = pEm->Atd[0].Z;
    Right_x = pT_xz->W + pT_xz->X;
    Far_z = pT_xz->D + pT_xz->Z;

    Wall_dz = (Far_z + R - pT_xz->Z) * (Pos_x - (pT_xz->X - R));
    Wall_dz /= Right_x - (pT_xz->X - R);

    if (Pos_z - pT_xz->Z < Wall_dz)
    {
        X0 = (SHORT)(pT_xz->X / 18);
        Z0 = (SHORT)(pT_xz->Z / 18);
        X1 = (SHORT)(Right_x / 18);
        Z1 = (SHORT)(Far_z / 18);

        Tmp = (Z1 - Z0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Z1 + X1 * Z0;

        if (Tmp > 0)
        {
            if ((ULONG)(Pos_x - pT_xz->X) < pT_xz->W + R && (ULONG)(Pos_z - (pT_xz->Z - R)) < pT_xz->D + R)
            {
                return Sca_hit_box(pEm, R, pT_xz);
            }

            return 1;
        }

        Wall_dz = Pos_z - pT_xz->Z - Wall_dz;
        Tx = (Right_x - (pT_xz->X - R)) * Wall_dz / (Far_z + R - pT_xz->Z);

        Px = (Tx * Wall_dz * Wall_dz) / (Tx * Tx + Wall_dz * Wall_dz);
        Pz = (Tx * Tx * Wall_dz) / (Tx * Tx + Wall_dz * Wall_dz);

        if (abs(Px) > SCA_PUSH_MAX)
        {
            goto Revert;
        }
        if (abs(Pz) > SCA_PUSH_MAX)
        {
            goto Revert;
        }

        pEm->Atd[0].X = Pos_x + Px;
        pEm->Atd[0].Z -= Pz;

        // a pre-push position on the solid side of the real wall means the enemy crossed it: restore the
        // saved position (this handler tests the line from (X - R, Z) to (X + W, Z + D + R); Sca_ck_naname_c
        // uses a wider one)
        Tmp = (Pos_x / 18 - X0) * (Z1 - Z0) - (Pos_z / 18 - Z0) * (X1 - X0);

        if (Tmp > 0)
        {
            goto Revert;
        }
        return 1;
Revert:
        pEm->Atd[0].X = pEm->Sca_old_x;
        pEm->Atd[0].Z = pEm->Sca_old_z;
        return 1;
    }

    return 0;
}

ULONG Sca_ck_naname_c(VECTOR* pPos, LONG R, SCA_DATA* pT_xz)
{
    LONG Dx;      // pos.x relative to the left edge moved out by R
    LONG Slope;   // D + 2R
    LONG Span;    // W + 2R
    LONG Dz;      // pos.z relative to the near (-Z) edge moved out by R

    Dx = pPos->vx - (pT_xz->X - R);
    Slope = pT_xz->D + R * 2;
    Span = pT_xz->W + R * 2;
    Dz = pPos->vz - (pT_xz->Z - R);
    {
        LONG Quot;   // edge line height at pos.x: Dx * Slope / Span
        DIV_S(Quot, Dx * Slope, Span);
        return (ULONG)(Dz < Quot);
    }
}

ULONG Sca_hit_naname_d(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    register LONG Diag_z;       // Z offset of the R-widened wall line at Em_x, then the enemy's Z distance past it
    register LONG Cx_near;      // near wall end X (world / 18)
    register LONG Cx1;          // far wall end X (world / 18)
    register LONG Cz_near;      // near wall end Z (world / 18)
    register LONG Cz_far;       // far wall end Z (world / 18)
    register LONG Tmp;          // side-of-wall cross product (negative: on the blocked side)
    register LONG Em_x;         // enemy X before the push
    register LONG Em_z;         // enemy Z before the push
    register SHORT X1;          // box right edge: X + W
    register SHORT Z1;          // box far edge: Z + D
    register LONG Qx;           // X push-out distance
    register LONG Qz;           // Z push-out distance
    register LONG Qa;           // wall run scaled to the enemy's Z distance

    Em_x = pEm->Atd[0].X;
    Em_z = pEm->Atd[0].Z;
    X1 = pT_xz->W + pT_xz->X;
    Z1 = pT_xz->D + pT_xz->Z;

    Diag_z = (pT_xz->Z - (Z1 + R)) * (Em_x - pT_xz->X);
    Diag_z /= X1 + R - pT_xz->X;

    if (Em_z - (Z1 + R) < Diag_z)
    {
        Cx_near = (SHORT)(pT_xz->X / 18);
        Cz_far = (SHORT)(Z1 / 18);
        Cx1 = (SHORT)(X1 / 18);
        Cz_near = (SHORT)(pT_xz->Z / 18);

        Tmp = (Cz_near - Cz_far) * (pEm->Sca_old_x / 18) - (Cx1 - Cx_near) * (pEm->Sca_old_z / 18) - Cx_near * Cz_near + Cx1 * Cz_far;

        if (Tmp > 0)
        {
            if ((ULONG)(Em_x - (pT_xz->X - R)) < pT_xz->W + R && (ULONG)(Em_z - (pT_xz->Z - R)) < pT_xz->D + R)
            {
                return Sca_hit_box(pEm, R, pT_xz);
            }
            return 1;
        }

        Diag_z = Em_z - (Z1 + R) - Diag_z;
        Qa = (X1 + R - pT_xz->X) * Diag_z / (Z1 + R - pT_xz->Z);

        Qx = (Qa * Diag_z * Diag_z) / (Qa * Qa + Diag_z * Diag_z);
        Qz = (Qa * Qa * Diag_z) / (Qa * Qa + Diag_z * Diag_z);

        if (abs(Qx) <= SCA_PUSH_MAX && abs(Qz) <= SCA_PUSH_MAX)
        {
            pEm->Atd[0].X = Em_x - Qx;
            pEm->Atd[0].Z -= Qz;

            // a pre-push position on the solid side of the real wall means the enemy crossed it: restore the
            // saved position (this handler tests the line from (X, Z + D + R) to (X + W + R, Z); Sca_ck_naname_d
            // uses a wider one)
            Tmp = (Em_x / 18 - Cx_near) * (Cz_near - Cz_far) - (Em_z / 18 - Cz_far) * (Cx1 - Cx_near);
            if (Tmp <= 0)
            {
                return 1;
            }
        }
        pEm->Atd[0].X = pEm->Sca_old_x;
        pEm->Atd[0].Z = pEm->Sca_old_z;
        return 1;
    }

    return 0;
}

ULONG Sca_ck_naname_d(VECTOR* pPos, LONG R, SCA_DATA* pT_xz)
{
    return (ULONG)(pPos->vz - (pT_xz->Z - R) < (pPos->vx - (pT_xz->X + pT_xz->W + R)) * (-pT_xz->D - R * 2) / (pT_xz->W + R * 2));
}

ULONG Sca_hit_hishi(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    register LONG ZZ;           // edge height at the enemy's X, then the enemy's Z distance past the edge
    register LONG XX;           // edge run scaled to the enemy's Z distance
    register LONG Tmp;          // side-of-edge cross product
    register LONG Tmp_x;        // X push-out distance
    register LONG Tmp_z;        // Z push-out distance
    register LONG X1;           // edge end X (world / 18)
    register LONG X0;           // edge start X (world / 18)
    register LONG Z1;           // edge end Z (world / 18)
    register LONG Z0;           // edge start Z (world / 18)
    register SHORT Right_x;     // box right edge: X + W
    register SHORT Far_z;       // box far edge: Z + D
    register SHORT Cx;          // diamond centre X: X + W / 2
    register SHORT Cz;          // diamond centre Z: Z + D / 2
    ULONG z_bit;                // Z-side bit (value 2) of the enemy against the diamond centre
    ULONG x_bit;                // X-side bit (value 1) of the enemy against the diamond centre

    Right_x = pT_xz->W + pT_xz->X;
    Far_z = pT_xz->D + pT_xz->Z;

    Cx = pT_xz->X + (pT_xz->W >> 1);
    Cz = pT_xz->Z + (pT_xz->D >> 1);

    // sign bits of Z - Cz and X - Cx: bit 1 set when Z < Cz, bit 0 when X < Cx (the index of Sca_get_area)
    z_bit = ((ULONG)(pEm->Atd[0].Z - Cz) >> 30) & 2;
    x_bit = (ULONG)(pEm->Atd[0].X - Cx) >> 31;

    // the quadrant uses Atd[0].X/Z alone; the edge tests add Atw_x/z although Oba_set_ofs already put it into
    // Atd[0]. in each case ZZ is the enemy's Z distance past the R-widened edge line and XX the edge's X run
    // for that rise; (Tmp_x, Tmp_z) = (XX*ZZ*ZZ, XX*XX*ZZ) / (XX*XX + ZZ*ZZ) is the foot of the perpendicular
    // onto the edge. a push over SCA_PUSH_MAX on either axis restores the saved position
    switch ((long)(z_bit | x_bit))
    {
    case 0:     // X >= Cx, Z >= Cz: edge (Cx, Far_z) to (Right_x, Cz)
        ZZ = (Cz - (Far_z + R)) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - Cx);

        ZZ /= Right_x + R - Cx;

        if (pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (Far_z + R) >= ZZ)
        {
            return 0;
        }

        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (Far_z + R) - ZZ;

        XX = (Right_x + R - Cx) * ZZ / (Far_z + R - Cz);

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > SCA_PUSH_MAX)
        {
            goto old;
        }
        if (abs(Tmp_z) > SCA_PUSH_MAX)
        {
            goto old;
        }

        pEm->Atd[0].X -= Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (SHORT)(Cx / 18);
        Z0 = (SHORT)(Far_z / 18);
        X1 = (SHORT)(Right_x / 18);
        Z1 = (SHORT)(Cz / 18);
        // after the push the enemy must still be on the outer side of the unwidened edge, else the move is undone
        // (cases 0 and 1 reject Tmp > 0, cases 2 and 3 accept Tmp >= 0; a point on the edge counts as outside)
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Z1 - Z0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Z0) * (X1 - X0);

        if (Tmp > 0)
        {
            goto old;
        }

        return 1;

    case 1:     // X < Cx, Z >= Cz: edge (X, Cz) to (Cx, Far_z)
        ZZ = (Far_z + R - Cz) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - (pT_xz->X - R));

        ZZ /= Cx - (pT_xz->X - R);

        if (pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz >= ZZ)
        {
            return 0;
        }
        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz - ZZ;
        XX = (Cx - (pT_xz->X - R)) * ZZ / (Far_z + R - Cz);

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > SCA_PUSH_MAX)
        {
            goto old;
        }
        if (abs(Tmp_z) > SCA_PUSH_MAX)
        {
            goto old;
        }

        pEm->Atd[0].X += Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (SHORT)(pT_xz->X / 18);
        Z0 = (SHORT)(Cz / 18);
        X1 = (SHORT)(Cx / 18);
        Z1 = (SHORT)(Far_z / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Z1 - Z0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Z0) * (X1 - X0);

        if (Tmp > 0)
        {
            goto old;
        }
        return 1;

    case 2:     // X >= Cx, Z < Cz: edge (Cx, Z) to (Right_x, Cz)
        ZZ = (Cz - (pT_xz->Z - R)) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - Cx);

        ZZ /= Right_x + R - Cx;

        if (ZZ >= pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z - R))
        {
            return 0;
        }
        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z - R) - ZZ;

        XX = (Right_x + R - Cx) * ZZ / (Cz - (pT_xz->Z - R));

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > SCA_PUSH_MAX)
        {
            goto old;
        }
        if (abs(Tmp_z) > SCA_PUSH_MAX)
        {
            goto old;
        }

        pEm->Atd[0].X += Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (SHORT)(Cx / 18);
        Z0 = (SHORT)(pT_xz->Z / 18);
        X1 = (SHORT)(Right_x / 18);
        Z1 = (SHORT)(Cz / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Z1 - Z0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Z0) * (X1 - X0);

        if (Tmp >= 0)
        {
            return 1;
        }
        goto old;

    case 3:     // X < Cx, Z < Cz: edge (X, Cz) to (Cx, Z)
        ZZ = (pT_xz->Z - R - Cz) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - (pT_xz->X - R));

        ZZ /= Cx - (pT_xz->X - R);

        if (ZZ >= pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz)
        {
            goto hishi_no_hit;
        }
        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz - ZZ;

        XX = (Cx - (pT_xz->X - R)) * ZZ / (Cz - (pT_xz->Z - R));

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > SCA_PUSH_MAX)
        {
            goto old;
        }
        if (abs(Tmp_z) > SCA_PUSH_MAX)
        {
            goto old;
        }

        pEm->Atd[0].X -= Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (SHORT)(pT_xz->X / 18);
        Z0 = (SHORT)(Cz / 18);
        X1 = (SHORT)(Cx / 18);
        Z1 = (SHORT)(pT_xz->Z / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Z1 - Z0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Z0) * (X1 - X0);

        if (Tmp >= 0)
        {
            return 1;
        }
    }

old:
    pEm->Atd[0].X = pEm->Sca_old_x;
    pEm->Atd[0].Z = pEm->Sca_old_z;
    return 1;

hishi_no_hit:
    switch (0)
    {
    default:
        return 0;
    }
}

ULONG Sca_ck_hishi(VECTOR* pPos, LONG R, SCA_DATA* pT_xz)
{
    SHORT Sx_end; // X + W, right edge of the box
    SHORT Sz_end; // Z + D, far edge of the box
    SHORT Cx;     // diamond centre X: X + W / 2
    SHORT Cz;     // diamond centre Z: Z + D / 2
    SHORT Quad;   // bit 0: Dx < 0, bit 1: Dz < 0
    LONG Quot;    // edge line height at pos.x for the selected diamond edge

    Sx_end = pT_xz->W + pT_xz->X;
    Sz_end = pT_xz->D + pT_xz->Z;

    Cx = pT_xz->X + (pT_xz->W >> 1);
    Cz = pT_xz->Z + (pT_xz->D >> 1);

    Quad = ((ULONG)(pPos->vz - Cz) >> 30) & 2;
    Quad |= (ULONG)(pPos->vx - Cx) >> 31;

    switch (Quad)
    {
    case 0: // Dx >= 0, Dz >= 0
        Quot = (Cz - (Sz_end + R)) * (pPos->vx - Cx);
        Quot /= Sx_end + R - Cx;

        if (pPos->vz - (Sz_end + R) < Quot)
        {
            return 1;
        }
        break;
    case 1: // Dx < 0, Dz >= 0
        Quot = (Sz_end + R - Cz) * (pPos->vx - (pT_xz->X - R));
        Quot /= Cx - (pT_xz->X - R);

        if (pPos->vz - Cz < Quot)
        {
            return 1;
        }
        break;
    case 2: // Dx >= 0, Dz < 0
        Quot = (Cz - (pT_xz->Z - R)) * (pPos->vx - Cx);
        Quot /= Sx_end + R - Cx;

        if (Quot < pPos->vz - (pT_xz->Z - R))
        {
            return 1;
        }
        break;
    case 3: // Dx < 0, Dz < 0
        Quot = (pT_xz->Z - R - Cz) * (pPos->vx - (pT_xz->X - R));
        Quot /= Cx - (pT_xz->X - R);

        if (Quot < pPos->vz - Cz)
        {
            return 1;
        }
        break;
    }
    return 0;
}

ULONG Sca_hit_circle(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    LONG Half;    // radius of the circular obstacle (W / 2)
    LONG Dx;      // enemy centre minus obstacle centre, X
    LONG Dz;      // enemy centre minus obstacle centre, Z
    LONG Dist;    // distance between the two centres (SquareRoot0)
    LONG Pen;     // Half + R before the SquareRoot0 call, then the penetration depth (Half + R) - Dist

    Half = pT_xz->W >> 1;
    Dx = pEm->Atd[0].X - (pT_xz->X + Half);
    Dz = pEm->Atd[0].Z - (pT_xz->Z + Half);
    Pen = Half + R;
    Dist = SquareRoot0(Dx * Dx + Dz * Dz);
    // touching (penetration < 1) is not a hit; coincident centres (Dist = 0) would divide by zero below (not guarded)
    Pen -= Dist;
    if (Pen < 1)
    {
        return 0;
    }
    {
        LONG Quot;   // X push-out along the radial direction
        DIV_S(Quot, (Dx + SCA_CIRCLE_PUSH_BIAS) * Pen, Dist);
        pEm->Atd[0].X += Quot;
    }
    {
        LONG Quot;   // Z push-out along the radial direction
        DIV_S(Quot, (Dz + SCA_CIRCLE_PUSH_BIAS) * Pen, Dist);
        pEm->Atd[0].Z += Quot;
    }
    return 1;
}

ULONG Sca_ck_circle(VECTOR* pPos, LONG R, SCA_DATA* pT_xz)
{
    LONG Half;    // radius of the circular obstacle (W / 2)
    LONG Dx;      // position minus obstacle centre, X
    LONG Dz;      // position minus obstacle centre, Z
    LONG Dist;    // distance between position and obstacle centre (SquareRoot0)
    LONG Lim;     // Half + R, formed before the SquareRoot0 call

    Half = pT_xz->W >> 1;
    Dx = pPos->vx - (pT_xz->X + Half);
    Dz = pPos->vz - (pT_xz->Z + Half);
    Lim = Half + R;
    Dist = SquareRoot0(Dx * Dx + Dz * Dz);
    return (ULONG)(0 < Lim - Dist);
}

ULONG Sca_hit_koban_x(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    register SHORT Tmp0;    // X where the +X rounded end begins (X + W - D / 2)
    register SHORT Tmp1;    // X where the -X rounded end ends (X + D / 2)
    register ULONG Id;      // zone selector: bit 1 / bit 0 as described below

    // bit 1: X < Tmp0, bit 0: X < Tmp1 (Atd[0].X)
    Tmp0 = pT_xz->W + pT_xz->X - (pT_xz->D >> 1);
    Tmp1 = pT_xz->X + (pT_xz->D >> 1);
    Id = ((ULONG)(pEm->Atd[0].X - Tmp0) >> 30) & 2;
    Id |= (ULONG)(pEm->Atd[0].X - Tmp1) >> 31;

    // cases laid out 0, 2, 3; zone 1 (possible only when W < D) has no case
    switch (Id)
    {
    case 0:
        // upper-X end: circle ending at X + W
        Tmp_Scd[0].W = pT_xz->D;
        Tmp_Scd[0].X = (SHORT)(pT_xz->W + pT_xz->X - pT_xz->D);
        Tmp_Scd[0].D = pT_xz->D;
        Tmp_Scd[0].Z = pT_xz->Z;
        Sca_hit_circle(pEm, R, Tmp_Scd);
        break;
    case 2:
        Sca_hit_box(pEm, R, pT_xz);
        break;
    case 3:
        // lower-X end: circle starting at X
        Tmp_Scd[0].W = pT_xz->D;
        Tmp_Scd[0].X = pT_xz->X;
        Tmp_Scd[0].D = pT_xz->D;
        Tmp_Scd[0].Z = pT_xz->Z;
        Sca_hit_circle(pEm, R, Tmp_Scd);
        break;
    }
}

ULONG Sca_ck_koban_x(VECTOR* pPos, LONG R, SCA_DATA* pT_xz)
{
    UINT Zone;   // same zone split as Sca_hit_koban_x, with D / 2 evaluated in place

    Zone = ((UINT)(pPos->vx - (SHORT)(pT_xz->W + pT_xz->X - (pT_xz->D >> 1))) >> 30) & 2;
    Zone |= (UINT)(pPos->vx - (SHORT)(pT_xz->X + (pT_xz->D >> 1))) >> 31;

    switch (Zone)
    {
    case 0:
        Tmp_Scd[0].W = pT_xz->D;
        Tmp_Scd[0].X = (SHORT)(pT_xz->W + pT_xz->X - pT_xz->D);
        Tmp_Scd[0].D = pT_xz->D;
        Tmp_Scd[0].Z = pT_xz->Z;
        return Sca_ck_circle(pPos, R, Tmp_Scd);
    case 2:
        return 1;
    case 3:
        Tmp_Scd[0].W = pT_xz->D;
        Tmp_Scd[0].X = pT_xz->X;
        Tmp_Scd[0].D = pT_xz->D;
        Tmp_Scd[0].Z = pT_xz->Z;
        return Sca_ck_circle(pPos, R, Tmp_Scd);
    }
}

ULONG Sca_hit_koban_z(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    register SHORT Tmp0;    // Z where the +Z rounded end begins (Z + D - W / 2)
    register SHORT Tmp1;    // Z where the -Z rounded end ends (Z + W / 2)
    register ULONG Id;      // zone selector, same split as Sca_hit_koban_x

    Tmp0 = pT_xz->D + pT_xz->Z - (pT_xz->W >> 1);
    Tmp1 = pT_xz->Z + (pT_xz->W >> 1);

    Id = ((ULONG)(pEm->Atd[0].Z - Tmp0) >> 30) & 2;
    Id |= (ULONG)(pEm->Atd[0].Z - Tmp1) >> 31;

    switch (Id)
    {
    case 0:
        // upper-Z end: circle ending at Z + D
        Tmp_Scd[0].D = pT_xz->W;
        Tmp_Scd[0].Z = pT_xz->D + pT_xz->Z - pT_xz->W;

        Tmp_Scd[0].W = pT_xz->W;
        Tmp_Scd[0].X = pT_xz->X;
        Sca_hit_circle(pEm, R, Tmp_Scd);
        break;
    case 2:
        Sca_hit_box(pEm, R, pT_xz);
        break;
    case 3:
        // lower-Z end: circle starting at Z
        Tmp_Scd[0].D = pT_xz->W;
        Tmp_Scd[0].Z = pT_xz->Z;

        Tmp_Scd[0].W = pT_xz->W;
        Tmp_Scd[0].X = pT_xz->X;
        Sca_hit_circle(pEm, R, Tmp_Scd);
        break;
    }
}

ULONG Sca_ck_koban_z(VECTOR* pPos, LONG R, SCA_DATA* pT_xz)
{
    UINT Zone;   // same zone split as Sca_hit_koban_z, with W / 2 evaluated in place

    Zone = ((UINT)(pPos->vz - (SHORT)(pT_xz->D + pT_xz->Z - (pT_xz->W >> 1))) >> 30) & 2;
    Zone |= (UINT)(pPos->vz - (SHORT)(pT_xz->Z + (pT_xz->W >> 1))) >> 31;

    switch (Zone)
    {
    case 0:
        Tmp_Scd[0].D = pT_xz->W;
        Tmp_Scd[0].Z = (SHORT)(pT_xz->D + pT_xz->Z - pT_xz->W);
        Tmp_Scd[0].W = pT_xz->W;
        Tmp_Scd[0].X = pT_xz->X;
        return Sca_ck_circle(pPos, R, Tmp_Scd);
    case 2:
        return 1;
    case 3:
        Tmp_Scd[0].D = pT_xz->W;
        Tmp_Scd[0].Z = pT_xz->Z;
        Tmp_Scd[0].W = pT_xz->W;
        Tmp_Scd[0].X = pT_xz->X;
        return Sca_ck_circle(pPos, R, Tmp_Scd);
    }
}

ULONG Sca_hit_slope(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    LONG entry_y;       // enemy Pos_y at entry, used by both branches' floor snap

    Sca_get_slope_high(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz);    // result not used; R fills a result-only parameter
    entry_y = pEm->Pos_y;

    // SCA_STAIRS_AXIS in Type selects the slope axis: set is Z
    if (pT_xz->Type & SCA_STAIRS_AXIS)
    {
        // slope rises along Z: the enemy must overlap the box in X first (no Atw_x offset)
        if (pEm->Sca_old_x < pT_xz->X - R || pT_xz->X + pT_xz->W + R < pEm->Sca_old_x)
        {
            return Sca_hit_box(pEm, R, pT_xz);
        }

        if (pEm->Atd[0].Z < pT_xz->Z || pT_xz->Z + pT_xz->D < pEm->Atd[0].Z)
        {
            // snap to the nearest floor level: nFloor first, then Pos_y
            pEm->nFloor = (entry_y - SCA_FLOOR_HEIGHT / 2) / -SCA_FLOOR_HEIGHT;
            pEm->Pos_y = -(pEm->nFloor * SCA_FLOOR_HEIGHT);
            return 1;
        }
    }
    else
    {
        // slope rises along X: the enemy must overlap the box in Z first; Atw_z is added to Sca_old_z, which
        // already includes it
        if (pEm->Sca_old_z + pEm->Atd[0].Atw_z < pT_xz->Z - R || pT_xz->Z + pT_xz->D + R < pEm->Sca_old_z + pEm->Atd[0].Atw_z)
        {
            return Sca_hit_box(pEm, R, pT_xz);
        }

        if (pEm->Atd[0].X < pT_xz->X || pT_xz->X + pT_xz->W < pEm->Atd[0].X)
        {
            pEm->nFloor = (entry_y - SCA_FLOOR_HEIGHT / 2) / -SCA_FLOOR_HEIGHT;
            pEm->Pos_y = -(pEm->nFloor * SCA_FLOOR_HEIGHT);
            return 1;
        }
    }

    pEm->Pos_y = Sca_get_slope_high(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz) - SCA_FLOOR(pT_xz->Type) * SCA_FLOOR_HEIGHT;    // steps (SCA_STEPS) are ignored

    pEm->nFloor = pEm->Pos_y / -SCA_FLOOR_HEIGHT;

    return 1;
}

ULONG Sca_hit_stairs(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    register ULONG Rise;  // number of floor levels between the box bottom and top
    register ULONG Flags; // Type >> SCA_STAIRS_SHIFT: bit 0 is SCA_STAIRS_SIGN, bit 1 is SCA_STAIRS_AXIS (set: Z)

    Flags = pT_xz->Type >> SCA_STAIRS_SHIFT;

    // entry window (unsigned compares are range tests): across the run X (or Z) in
    // [X + SCA_STAIRS_SIDE_MARGIN, X + W - SCA_STAIRS_SIDE_MARGIN]; along the run Z (or X) in
    // [Z - SCA_STAIRS_END_REACH, Z + D + SCA_STAIRS_END_REACH]
    if ((Flags & (SCA_STAIRS_AXIS >> SCA_STAIRS_SHIFT)) != 0)
    {
        if ((ULONG)(pEm->Atd[0].X - SCA_STAIRS_SIDE_MARGIN - pT_xz->X) > pT_xz->W - 2 * SCA_STAIRS_SIDE_MARGIN)
        {
            return 0;
        }
        if ((ULONG)(pEm->Atd[0].Z + SCA_STAIRS_END_REACH - pT_xz->Z) > pT_xz->D + 2 * SCA_STAIRS_END_REACH)
        {
            return 0;
        }
    }
    else
    {
        if ((ULONG)(pEm->Atd[0].Z - SCA_STAIRS_SIDE_MARGIN - pT_xz->Z) > pT_xz->D - 2 * SCA_STAIRS_SIDE_MARGIN)
        {
            return 0;
        }
        if ((ULONG)(pEm->Atd[0].X + SCA_STAIRS_END_REACH - pT_xz->X) > pT_xz->W + 2 * SCA_STAIRS_END_REACH)
        {
            return 0;
        }
    }

    Rise = (Sca_get_high(pT_xz) - Sca_get_low(pT_xz)) / -SCA_FLOOR_HEIGHT;

    pEm->Routine_1 = PL_R1_MV_STAIRS;

    if (pEm->Routine_0 == PL_R0_SCENARIO)
    {
        pEm->Routine_1 = PL_R1_SCE_STAIRS;
    }

    pEm->Routine_2 = RNO_INIT;
    pEm->Timer1 = Rise - 1;     // floor levels to climb - 1
    pEm->Timer2 = 0;            // set to 1 below when the end entered is the high end (descending)

    if ((Flags & (SCA_STAIRS_AXIS >> SCA_STAIRS_SHIFT)) != 0)
    {
        if (pEm->Atd[0].Z - pT_xz->Z < (pT_xz->D >> 1))
        {
            pEm->Timer0 = ANGLE_270;
            if ((Flags & (SCA_STAIRS_SIGN >> SCA_STAIRS_SHIFT)) != 0)
            {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].Z = pT_xz->Z - R;
        }
        else
        {
            pEm->Timer0 = ANGLE_90;
            if ((Flags & (SCA_STAIRS_SIGN >> SCA_STAIRS_SHIFT)) == 0)
            {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].Z = pT_xz->Z + pT_xz->D + R;
        }
    }
    else
    {
        if (pEm->Atd[0].X - pT_xz->X < (pT_xz->W >> 1))
        {
            pEm->Timer0 = 0;
            if ((Flags & (SCA_STAIRS_SIGN >> SCA_STAIRS_SHIFT)) != 0)
            {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].X = pT_xz->X - R;
        }
        else
        {
            pEm->Timer0 = ANGLE_180;
            if ((Flags & (SCA_STAIRS_SIGN >> SCA_STAIRS_SHIFT)) == 0)
            {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].X = pT_xz->X + pT_xz->W + R;
        }
    }
    pEm->Be_flg |= SC_AT;
    G.Status_flg |= STAT_PL_BUSY;
    return 1;
}

ULONG Sca_hit_curve(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    ULONG r;             // radius D / 2, then radius minus the distance to the arc centre
    LONG Pos_y_adjust;   // Pos_y correction: 0 at D / 4 off the centre line, SCA_CURVE_EDGE_RISE at the wall
    LONG z;              // enemy Z offset from the box centre (Atw_z included)
    LONG y;              // enemy Pos_y minus the arc axis Y
    LONG Z;              // box centre Z minus enemy Z, made positive; later the distance to the arc centre

    (VOID)R;      // not read
    r = pT_xz->D >> 1;

    // add to Pos_y (+Y is down) when Atd[0].Z is more than D / 4 from the box centre line
    Z = abs((pT_xz->Z + r) - pEm->Atd[0].Z);
    if ((long)(r >> 1) < Z)
    {
        Pos_y_adjust = (long)((Z * 2 - r) * SCA_CURVE_EDGE_RISE) / (long)r;
        pEm->Pos_y += Pos_y_adjust;
    }

    // Atw_z is added here although Oba_set_ofs already includes it in Atd[0].Z
    z = (pEm->Atd[0].Z + pEm->Atd[0].Atw_z) - (pT_xz->Z + r);
    y = pEm->Pos_y - (Sca_get_low(pT_xz) - r);
    Z = SquareRoot0(z * z + y * y);

    // pull the enemy onto the arc when it is more than 10 units off it
    r -= Z;
    if (abs((long)r) > 10)
    {
        Z++;
        z = z * (long)r / Z;
        y = y * (long)r / Z;
        pEm->Atd[0].Z += z;
        pEm->Pos_y += y;
    }
    return 1;
}

LONG Sca_get_slope_high(LONG Pos_x, LONG Pos_z, LONG Drop, SCA_DATA* pT_xz)
{
    LONG Pos_y;   // -(distance from one box edge * SCA_FLOOR_HEIGHT), before the divide

    // distance from one box edge along the axis * SCA_FLOOR_HEIGHT, divided by the axis extent (W or D)
    switch ((pT_xz->Type & SCA_STAIRS_MASK) >> SCA_STAIRS_SHIFT)
    {
    case SCA_STAIRS_PX:
        Pos_y = (Pos_x - (pT_xz->X + pT_xz->W)) * SCA_FLOOR_HEIGHT;
        DIV_S(Drop, -Pos_y, pT_xz->W);
        break;
    case SCA_STAIRS_NX:
        Pos_y = (pT_xz->X - Pos_x) * SCA_FLOOR_HEIGHT;
        DIV_S(Drop, -Pos_y, pT_xz->W);
        break;
    case SCA_STAIRS_PZ:
        Pos_y = (Pos_z - (pT_xz->Z + pT_xz->D)) * SCA_FLOOR_HEIGHT;
        DIV_S(Drop, -Pos_y, pT_xz->D);
        break;
    case SCA_STAIRS_NZ:
        Pos_y = (pT_xz->Z - Pos_z) * SCA_FLOOR_HEIGHT;
        DIV_S(Drop, -Pos_y, pT_xz->D);
        break;
    }
    if (Drop >= SCA_FLOOR_HEIGHT + 1)    // clamp to 0..SCA_FLOOR_HEIGHT
    {
        Drop = SCA_FLOOR_HEIGHT;
    }
    if (Drop < 0)
    {
        Drop = 0;
    }
    return Drop;
}

LONG Sca_get_stairs_high(VECTOR* pPos, LONG Low_y, LONG High_y, SCA_DATA* pT_xz)
{
    LONG Rise_y;   // height below the top level: SCA_STAIR_RISE per whole SCA_STAIR_RUN from the high-end edge

    switch ((pT_xz->Type & SCA_STAIRS_MASK) >> SCA_STAIRS_SHIFT)
    {
    case SCA_STAIRS_PX:
        Rise_y = (((pT_xz->X + pT_xz->W) - pPos->vx) / SCA_STAIR_RUN) * SCA_STAIR_RISE;
        break;
    case SCA_STAIRS_NX:
        Rise_y = ((pPos->vx - pT_xz->X) / SCA_STAIR_RUN) * SCA_STAIR_RISE;
        break;
    case SCA_STAIRS_PZ:
        Rise_y = (((pT_xz->Z + pT_xz->D) - pPos->vz) / SCA_STAIR_RUN) * SCA_STAIR_RISE;
        break;
    case SCA_STAIRS_NZ:
        Rise_y = ((pPos->vz - pT_xz->Z) / SCA_STAIR_RUN) * SCA_STAIR_RISE;
        break;
    }
    if (Low_y - High_y < Rise_y)
    {
        Rise_y = Low_y - High_y;
    }
    if (Rise_y < 0)
    {
        Rise_y = 0;
    }
    return Rise_y;
}

LONG Sca_get_curve_high(VECTOR* pPos, LONG Low_y, LONG High_y, SCA_DATA* pT_xz)
{
    LONG Half;   // radius of the curved surface: D / 2
    LONG Dz;     // box centre Z minus enemy Z

    (VOID)High_y;   // not read
    Half = pT_xz->D >> 1;
    Dz = (pT_xz->Z + Half) - pPos->vz;
    return (Low_y - Half) + SquareRoot0(Half * Half - Dz * Dz);
}

LONG Sca_get_ground(VECTOR* pPos, LONG R, ULONG Att, ULONG Mode)
{
    SCA_DATA* pT_xz;        // list header, then the entry being tested
    SCA_DATA* pEnd;         // one past the last entry
    OBJ_MODEL_WORK* pOm;    // object model being tested in the object-model pass
    ULONG Area;             // quadrant bit of the position (Sca_get_area)
    LONG Pos_x;             // pPos->vx + R for the map-entry box test (pPos->vx for the area lookup)
    LONG Pos_z;             // pPos->vz + R, as Pos_x
    LONG Low_y;             // bottom Y of the entry: -SCA_FLOOR_HEIGHT per empty floor bit below the lowest set bit
    LONG High_y;            // top level of the entry from Type, then its surface Y
    LONG Tmp_floor;         // candidate ground Y of an object model; the floor mask shifted in the Low_y loop

    // the position is copied before any call: Om_move_box passes &pOm->Atd[0] as pPos and Oma_set_ofs in the
    // object-model pass rewrites Atd[0].X/Z, so *pPos can change; the shape tests read *pPos again
    Pos_x = pPos->vx;
    Pos_z = pPos->vz;
    pT_xz = (SCA_DATA*)G.pRoom->pSca;
    pEnd = pT_xz + ((SCA_HEAD*)pT_xz)->Num;
    Area = Sca_get_area(Pos_x, Pos_z, ((SCA_HEAD*)pT_xz)->Cx, ((SCA_HEAD*)pT_xz)->Cz);
    Pos_x += R;
    Pos_z += R;
    Ceiling = ((SCA_HEAD*)pT_xz)->Ceiling;
    Ceiling_in_pos = Ceiling;
    Ground_in_flg = 0;
    Gnd_y = 0;
    Ground_in_pos = 0;
    if (pPos->vy > 0)
    {
        Ground_in_flg = 1;
    }

    // object models (Mode SCA_GROUND_OM): one whose top is at or below the position is ground; one that holds
    // it counts as ground at vy - 1
    if (Mode == SCA_GROUND_OM)
    {
        for (pOm = G.Ob_model; pOm != G.pObj_work_end; pOm++)
        {
            if ((pOm->Be_flg & OM_ENABLED) == 0)
            {
                continue;
            }
            if (pPos == (VECTOR*)&pOm->Pos_x)
            {
                continue;
            }
            Oma_set_ofs(pOm);
            if (Omd_in_check(pPos, pOm, R, 0) == 0)
            {
                continue;
            }

            if (pOm->Atd[0].Y - pOm->Atd[0].At_h >= pPos->vy)
            {
                Tmp_floor = pOm->Atd[0].Y - pOm->Atd[0].At_h;
            }
            else
            {
                if (pOm->Atd[0].Y + pOm->Atd[0].At_h < pPos->vy)
                {
                    continue;
                }
                Ground_in_flg |= 1;
                Tmp_floor = pOm->Atd[0].Y - pOm->Atd[0].At_h;
                if (Tmp_floor < Ground_in_pos)
                {
                    Ground_in_pos = Tmp_floor;
                }
                Tmp_floor = pPos->vy - 1;
            }
            if (Tmp_floor < Gnd_y)
            {
                Gnd_y = (SHORT)Tmp_floor;
            }
        }
    }

    // map entries: entry 0 is the header, so the walk starts at entry 1
    goto next;
check_entry:
    {
        if ((pT_xz->Type & Area) == 0)
        {
            goto next;
        }
        // X - R <= vx < X + W + R, done as one unsigned compare on vx + R; the entry is widened by R on each side
        if ((UINT)(Pos_x - pT_xz->X) >= (UINT)pT_xz->W + (UINT)(R * 2))
        {
            goto next;
        }
        if ((UINT)(Pos_z - pT_xz->Z) >= (UINT)pT_xz->D + (UINT)(R * 2))
        {
            goto next;
        }
        if ((pT_xz->Id & Att) == 0)
        {
            goto next;
        }
        if ((pT_xz->Id & SCA_SHAPE) == SCA_DROP)
        {
            goto next;
        }

        Low_y = 0;
        for (Tmp_floor = pT_xz->Floor; (Tmp_floor & 1) == 0; Tmp_floor >>= 1)
        {
            Low_y -= SCA_FLOOR_HEIGHT;
        }
        High_y = SCA_FLOOR(pT_xz->Type) * -SCA_FLOOR_HEIGHT;

        // surface height by shape. SCA_NANAME_A to SCA_KOBAN_Z: a passed overlap test treats the entry as a box
        // top (normal), a miss skips it. SCA_SLOPE, SCA_STAIRS and SCA_CURVE compute the surface; SCA_BOX,
        // SCA_CLIMB and other codes use the box top. case SCA_DROP is dead: SCA_DROP entries are skipped above
        switch (pT_xz->Id & SCA_SHAPE)
        {
        case SCA_NANAME_A:
            if (Sca_ck_naname_a(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case SCA_NANAME_B:
            if (Sca_ck_naname_b(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case SCA_NANAME_C:
            if (Sca_ck_naname_c(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case SCA_NANAME_D:
            if (Sca_ck_naname_d(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case SCA_HISHI:
            if (Sca_ck_hishi(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case SCA_CIRCLE:
            if (Sca_ck_circle(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case SCA_KOBAN_X:
            if (Sca_ck_koban_x(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case SCA_KOBAN_Z:
            if (Sca_ck_koban_z(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case SCA_DROP:
            goto next;
        case SCA_SLOPE:
            High_y += Sca_get_slope_high(pPos->vx, pPos->vz, R, pT_xz);    // R fills a result-only parameter
            goto ground;
        case SCA_STAIRS:
            High_y += Sca_get_stairs_high(pPos, Low_y, High_y, pT_xz);
            goto ground;
        case SCA_CURVE:
            High_y = Sca_get_curve_high(pPos, Low_y, High_y, pT_xz);
            goto ground;
        case SCA_BOX:
        default:
        normal:
            High_y -= SCA_STEPS(pT_xz->Type) * SCA_STEP_HEIGHT;
            break;
        }
ground:
        // box bottom at or below the position: the position is inside the box, or the surface is a ground
        // candidate (the ceiling test is skipped when the top is below the position)
        if (Low_y >= pPos->vy)
        {
            if (High_y < pPos->vy)
            {
                Ground_in_flg |= 1;
                if (High_y < Ground_in_pos)
                {
                    Ground_in_pos = High_y;
                }
            }
            else
            {
                if (High_y < Gnd_y)
                {
                    Gnd_y = (SHORT)High_y;
                }
                if (High_y > pPos->vy)
                {
                    goto next;
                }
            }
        }

        // position above the box bottom: raise Ceiling_in_pos, otherwise raise Ceiling
        if (pPos->vy < Low_y)
        {
            Ground_in_flg |= 2;
            if (Ceiling_in_pos < Low_y)
            {
                Ceiling_in_pos = Low_y;
            }
        }
        else if (Ceiling < Low_y)
        {
            Ceiling = Low_y;
        }
    }
next:
    do
    {
        if (++pT_xz != pEnd)
        {
            goto check_entry;
        }
    } while (0);
    return Gnd_y;
}

USHORT Sca_get_dir(VECTOR* pPos, SCA_DATA* pT_xz)
{
    LONG Slope;     // D * (pos.x - X) / W: the box's Z edge line at the enemy's X
    USHORT Dir;     // quadrant of the position against the box diagonals (0..3)

    DIV_S(Slope, pT_xz->D * (pPos->vx - pT_xz->X), pT_xz->W);
    Dir = SCA_EDGE_PX;
    if (Slope < pPos->vz - pT_xz->Z)
    {
        Dir = SCA_EDGE_NX;
        if (-Slope < pPos->vz - (pT_xz->Z + pT_xz->D))
        {
            Dir = SCA_EDGE_PZ;
        }
    }
    else if (-Slope > pPos->vz - (pT_xz->Z + pT_xz->D))
    {
        Dir = SCA_EDGE_NZ;
    }
    return Dir;
}

LONG Sca_get_dir_super(VECTOR* pPos, SCA_DATA* pSca_dat, MATRIX* pSuper, ULONG Mode)
{
    LONG Bx;      // box X
    LONG Bz;      // box Z
    LONG Bw;      // box W
    LONG Bd;      // box D
    LONG Hi;      // Sca_get_high: top of the box
    LONG Span;    // Sca_get_low - Sca_get_high: vertical extent of the box
    ULONG Axis;   // dominant axis of the super matrix (see Get_axis / Get_axis2)
    USHORT Dir;   // quadrant of the position against the box diagonals (0..3)

    Bx = pSca_dat->X;
    Hi = Sca_get_high(pSca_dat);
    Bz = pSca_dat->Z;
    Bw = pSca_dat->W;
    Span = Sca_get_low(pSca_dat) - Hi;
    Bd = pSca_dat->D;

    if (Mode != SCA_DIR_AXIS)
    {
        // Get_axis2 picks one of six orientations; SCA_AXIS2_NY, NX and NZ negate the edge code. PX/NX test the
        // Z/Y plane, PZ/NZ the Y/X plane
        Axis = Get_axis2(pSuper);
        switch (Axis)
        {
        case SCA_AXIS2_NONE:
            return Sca_get_dir_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd);
        case SCA_AXIS2_NY:
            Dir = Sca_get_dir_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd);
            return -(UINT)Dir & 3;
        case SCA_AXIS2_PX:
            return Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Bz, Hi, Bd, Span);
        case SCA_AXIS2_NX:
            Dir = Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Bz, Hi, Bd, Span);
            return -(UINT)Dir & 3;
        case SCA_AXIS2_PZ:
            return Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Hi, Bx, Span, Bw);
        case SCA_AXIS2_NZ:
            Dir = Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Hi, Bx, Span, Bw);
            return -(UINT)Dir & 3;
        }
    }
    else
    {
        Axis = Get_axis(pSuper);
        switch (Axis)
        {
        case SCA_PLANE_XZ:
            return Sca_get_dir_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd);
        case SCA_PLANE_ZY:
            return Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Bz, Hi, Bd, Span);
        case SCA_PLANE_YX:
            return Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Hi, Bx, Span, Bw);
        }
    }
}

USHORT Sca_get_dir_super_tmp(LONG X, LONG Z, LONG Sx, LONG Sz, LONG Sw, LONG Sd)
{
    LONG Slope;     // Sd * (X - Sx) / Sw
    USHORT Dir;     // quadrant of the position against the box diagonals (0..3)

    DIV_S(Slope, Sd * (X - Sx), Sw);
    Dir = SCA_EDGE_PX;
    if (Slope < Z - Sz)
    {
        Dir = SCA_EDGE_NX;
        if (-Slope < Z - (Sz + Sd))
        {
            Dir = SCA_EDGE_PZ;
        }
    }
    else if (-Slope > Z - (Sz + Sd))
    {
        Dir = SCA_EDGE_NZ;
    }
    return Dir;
}

static const SVECTOR Get_axis_vec = { 0, -SCA_AXIS_LENGTH, 0, 0 };    // -Y axis vector

ULONG Get_axis(MATRIX* pM)
{
    SVECTOR Sv;     // unit vector rotated by the matrix
    LONG Ax;        // |Sv.vx|
    LONG Az;        // |Sv.vz|
    ULONG Axis;     // SCA_PLANE_XZ when Y dominates, SCA_PLANE_ZY when X, SCA_PLANE_YX when Z (Z wins over X)

    Sv = Get_axis_vec;
    // dir 0 of Rot_vector_super: rotate by the matrix itself
    Rot_vector_super(0, pM, &Sv, &Sv);
    Ax = (Sv.vx < 0) ? -Sv.vx : Sv.vx;
    Axis = (Ax > SCA_AXIS_THRESHOLD) ? SCA_PLANE_ZY : SCA_PLANE_XZ;
    Az = (Sv.vz < 0) ? -Sv.vz : Sv.vz;
    if (Az > SCA_AXIS_THRESHOLD)
    {
        Axis = SCA_PLANE_YX;
    }
    return Axis;
}

static const SVECTOR Get_axis2_vec = { 0, SCA_AXIS_LENGTH, 0, 0 };    // +Y axis vector

ULONG Get_axis2(MATRIX* pM)
{
    SVECTOR Sv;     // unit vector rotated by the matrix
    ULONG Axis;     // dominant signed axis (0..5)

    Sv = Get_axis2_vec;
    // dir 0 of Rot_vector_super: rotate by the matrix itself
    Rot_vector_super(0, pM, &Sv, &Sv);
    Axis = (Sv.vy < -SCA_AXIS_THRESHOLD) ? SCA_AXIS2_NY : SCA_AXIS2_NONE;
    if (Sv.vx > SCA_AXIS_THRESHOLD)
    {
        Axis = SCA_AXIS2_PX;
    }
    if (Sv.vx < -SCA_AXIS_THRESHOLD)
    {
        Axis = SCA_AXIS2_NX;
    }
    if (Sv.vz > SCA_AXIS_THRESHOLD)
    {
        Axis = SCA_AXIS2_PZ;
    }
    if (Sv.vz < -SCA_AXIS_THRESHOLD)
    {
        Axis = SCA_AXIS2_NZ;
    }
    return Axis;
}

LONG Sca_get_pos(LONG Dir, SCA_DATA* pSca_dat)
{
    switch (Dir)
    {
    case SCA_EDGE_PX:
        return pSca_dat->X + pSca_dat->W;
    case SCA_EDGE_NZ:
        return pSca_dat->Z;
    case SCA_EDGE_NX:
        return pSca_dat->X;
    case SCA_EDGE_PZ:
        return pSca_dat->Z + pSca_dat->D;
    }
}

VOID Sca_get_pos_super(VECTOR* pPos, SCA_DATA* pSca_dat, MATRIX* pSuper, VECTOR* pVec)
{
    SVECTOR Unused_vec = { 0, -100, 0, 0 };  // never read; the initialiser is block-copied
    LONG Bx;      // box X
    LONG Bz;      // box Z
    LONG Bw;      // box W
    LONG Bd;      // box D
    LONG Hi;      // Sca_get_high
    LONG Span;    // Sca_get_low - Sca_get_high

    Bx = pSca_dat->X;
    Hi = Sca_get_high(pSca_dat);
    Bz = pSca_dat->Z;
    Bw = pSca_dat->W;
    Span = Sca_get_low(pSca_dat) - Hi;
    Bd = pSca_dat->D;

    // the planes are passed in the opposite coordinate order to Sca_get_dir_super: SCA_PLANE_ZY tests (Y, Z) and
    // SCA_PLANE_YX tests (X, Y); kept
    switch (Get_axis(pSuper))
    {
    case SCA_PLANE_XZ:
        Sca_get_pos_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd, &pVec->vx, &pVec->vz);
        break;
    case SCA_PLANE_ZY:
        Sca_get_pos_super_tmp(pPos->vy, pPos->vz, Hi, Bz, Span, Bd, &pVec->vy, &pVec->vz);
        break;
    case SCA_PLANE_YX:
        Sca_get_pos_super_tmp(pPos->vx, pPos->vy, Bx, Hi, Bw, Span, &pVec->vx, &pVec->vy);
        break;
    default:
        break;
    }
}

USHORT Sca_get_pos_super_tmp(LONG X, LONG Z, LONG Sx, LONG Sz, LONG Sw, LONG Sd, LONG* pX, LONG* pZ)
{
    LONG Slope;   // Sd * (X - Sx) / Sw
    LONG Dir;     // quadrant of the position against the box diagonals (0..3)

    DIV_S(Slope, Sd * (X - Sx), Sw);
    Dir = SCA_EDGE_PX;
    if (Slope < Z - Sz)
    {
        Dir = SCA_EDGE_NX;
        if (-Slope < Z - (Sz + Sd))
        {
            Dir = SCA_EDGE_PZ;
        }
    }
    else if (-Slope > Z - (Sz + Sd))
    {
        Dir = SCA_EDGE_NZ;
    }
    switch (Dir)
    {
    case SCA_EDGE_PX:
        *pX = Sx + Sw;
        break;
    case SCA_EDGE_NZ:
        *pZ = Sz;
        break;
    case SCA_EDGE_NX:
        *pX = Sx;
        break;
    case SCA_EDGE_PZ:
        *pZ = Sz + Sd;
        break;
    }
}

ULONG Sca_ck_line(VECTOR* pV1, VECTOR* pV2, ULONG Att, ULONG Mode)
{
    register SCA_DATA* pSca_dat;    // list header first, then the entry being tested
    SCA_DATA* pSca_dat_end;         // one past the last SCA_DATA entry
    // in the two height passes X, Z, X2 and Z2 hold the coordinates of that pass's plane
    register LONG X;                // first endpoint X relative to the box (or box edge minus endpoint)
    register LONG Z;                // first endpoint Z relative to the box (or box edge minus endpoint)
    register LONG X2;               // second endpoint X relative to the box (or box edge minus first endpoint)
    register LONG Z2;               // second endpoint Z relative to the box (or box edge minus first endpoint)
    register LONG Ck_work;          // sign bits of two straddle tests ANDed: negative when the segment crosses a diagonal
    LONG far_x;                     // far X edge of the box: X + W
    LONG far_z;                     // far Z edge of the box: Z + D

    pSca_dat = (SCA_DATA*)G.pRoom->pSca;
    pSca_dat_end = pSca_dat + ((SCA_HEAD*)pSca_dat)->Num;

loop:
    if (++pSca_dat == pSca_dat_end)
    {
        goto loop_end;
    }

    // attribute filter; the do/while(0) wrapper is kept for code generation
    do
    {
        if (!(pSca_dat->Id & Att))
        {
            goto loop;
        }
    } while (0);

    if (Sca_no_ck_tbl[pSca_dat->Id & SCA_SHAPE])
    {
        goto loop;
    }

    In_flg = 3;

    // unsigned range tests: an endpoint inside the box in X/Z; V1 sets In_flg to 2, V2 clears bit 0 (3 -> 2)
    if ((ULONG)(pV1->vx - pSca_dat->X) < pSca_dat->W && (ULONG)(pV1->vz - pSca_dat->Z) < pSca_dat->D)
    {
        In_flg = 2;
        goto zy_ck;
    }
    // X2 holds the endpoint Z offset and then its range result here (code generation)
    if ((ULONG)(pV2->vx - pSca_dat->X) < pSca_dat->W && (X2 = pV2->vz - pSca_dat->Z, X2 = (ULONG)X2 < pSca_dat->D))
    {
        In_flg ^= 1;
        goto zy_ck;
    }

    X = pV1->vx - pSca_dat->X;
    Z = pV1->vz - pSca_dat->Z;
    X2 = pV2->vx - pSca_dat->X;
    Z2 = pV2->vz - pSca_dat->Z;

    // segment against the diagonals by cross products. first diagonal: (X, Z) to (X + W, Z + D). the sign bit
    // survives both ANDs only when the segment ends are on opposite sides of the diagonal and the diagonal ends
    // on opposite sides of the segment
    Ck_work = (pSca_dat->W * Z - pSca_dat->D * X) ^ (pSca_dat->W * Z2 - pSca_dat->D * X2);

    X = pSca_dat->X - pV1->vx;
    Z = pSca_dat->Z - pV1->vz;
    far_x = pSca_dat->X + pSca_dat->W;
    X2 = far_x - pV1->vx;
    far_z = pSca_dat->Z + pSca_dat->D;
    Z2 = far_z - pV1->vz;

    Ck_work &= ((pV1->vx - pV2->vx) * Z - (pV1->vz - pV2->vz) * X) ^ ((pV1->vx - pV2->vx) * Z2 - (pV1->vz - pV2->vz) * X2);

    if (Ck_work < 0)
    {
        goto zy_ck;
    }

    // second diagonal, (X, Z + D) to (X + W, Z): Z is mirrored as far_z - z so the same cross-product form applies
    X = pV1->vx - pSca_dat->X;
    Z = pV1->vz;
    Z = (ULONG)Z - (ULONG)far_z;
    Z = -(ULONG)Z;
    X2 = pV2->vx - pSca_dat->X;

    Ck_work = (pSca_dat->W * Z - pSca_dat->D * X) ^ (pSca_dat->W * (far_z - pV2->vz) - pSca_dat->D * X2);

    X = pSca_dat->X - pV1->vx;
    Z = pV1->vz;
    Z = (ULONG)Z - (ULONG)far_z;
    Z = -(ULONG)Z;
    X2 = far_x - pV1->vx;
    Z2 = pSca_dat->Z - pV1->vz;

    Ck_work &= ((pV1->vx - pV2->vx) * Z - (pV1->vz - pV2->vz) * X) ^ ((pV1->vx - pV2->vx) * Z2 - (pV1->vz - pV2->vz) * X2);

    if (Ck_work >= 0)
    {
        goto loop;
    }

zy_ck:
    if (Mode == SCA_LINE_XZ)
    {
        goto hit;
    }

    {
        register LONG Low_y;       // bottom level of the box, found from its Floor mask
        register LONG High_y;      // top level of the box
        register LONG Tmp_floor;   // Floor mask shifted while searching for the lowest set bit

        for (Low_y = 0, Tmp_floor = pSca_dat->Floor; !(Tmp_floor & 1); Low_y -= SCA_FLOOR_HEIGHT)
        {
            Tmp_floor >>= 1;
        }

        High_y = -(SCA_FLOOR(pSca_dat->Type) * SCA_FLOOR_HEIGHT) + SCA_STEPS(pSca_dat->Type) * -SCA_STEP_HEIGHT;

        if ((ULONG)(pV1->vy - High_y) < Low_y - High_y && (ULONG)(pV1->vz - pSca_dat->Z) < pSca_dat->D)
        {
            In_flg ^= 2;
            goto xy_ck;
        }
        if ((ULONG)(pV2->vy - High_y) < Low_y - High_y && (ULONG)(pV2->vz - pSca_dat->Z) < pSca_dat->D)
        {
            In_flg ^= 2;
            goto xy_ck;
        }

        X = pV1->vz - pSca_dat->Z;
        Z = pV1->vy - High_y;
        X2 = pV2->vz - pSca_dat->Z;
        Z2 = pV2->vy - High_y;

        Ck_work = (pSca_dat->D * Z - (Low_y - High_y) * X) ^ (pSca_dat->D * Z2 - (Low_y - High_y) * X2);

        X = pSca_dat->Z - pV1->vz;
        Z = High_y - pV1->vy;
        X2 = pSca_dat->Z + pSca_dat->D - pV1->vz;
        Z2 = Low_y;
        Z2 -= pV1->vy;

        Ck_work &= ((pV1->vz - pV2->vz) * Z - (pV1->vy - pV2->vy) * X) ^ ((pV1->vz - pV2->vz) * Z2 - (pV1->vy - pV2->vy) * X2);

        if (Ck_work < 0)
        {
            goto xy_ck;
        }

        X = pV1->vz - pSca_dat->Z;
        Z = Low_y;
        Z -= pV1->vy;
        X2 = pV2->vz - pSca_dat->Z;

        Ck_work = (pSca_dat->D * Z - (Low_y - High_y) * X) ^ (pSca_dat->D * (Low_y - pV2->vy) - (Low_y - High_y) * X2);

        X = pSca_dat->Z - pV1->vz;
        Z = Low_y;
        Z -= pV1->vy;
        X2 = pSca_dat->Z + pSca_dat->D - pV1->vz;
        Z2 = High_y - pV1->vy;

        Ck_work &= ((pV1->vz - pV2->vz) * Z - (pV1->vy - pV2->vy) * X) ^ ((pV1->vz - pV2->vz) * Z2 - (pV1->vy - pV2->vy) * X2);

        if (Ck_work >= 0)
        {
            goto loop;
        }

xy_ck:
        if ((ULONG)(pV1->vy - High_y) < Low_y - High_y && (ULONG)(pV1->vx - pSca_dat->X) < pSca_dat->W)
        {
            // In_flg 0: an endpoint was inside in X/Z and in Z/Y and one is now inside in X/Y (not necessarily
            // the same one): the segment starts inside the box and is not counted as blocked
            if (!In_flg)
            {
                goto loop;
            }
            goto hit;
        }
        if ((ULONG)(pV2->vy - High_y) < Low_y - High_y && (ULONG)(pV2->vx - pSca_dat->X) < pSca_dat->W)
        {
            if (!In_flg)
            {
                goto loop;
            }
            goto hit;
        }

        X = pV1->vx - pSca_dat->X;
        Z = pV1->vy - High_y;
        X2 = pV2->vx - pSca_dat->X;
        Z2 = pV2->vy - High_y;

        Ck_work = (pSca_dat->W * Z - (Low_y - High_y) * X) ^ (pSca_dat->W * Z2 - (Low_y - High_y) * X2);

        X = pSca_dat->X - pV1->vx;
        Z = High_y - pV1->vy;
        X2 = pSca_dat->X + pSca_dat->W - pV1->vx;
        Z2 = Low_y;
        Z2 -= pV1->vy;

        Ck_work &= ((pV1->vx - pV2->vx) * Z - (pV1->vy - pV2->vy) * X) ^ ((pV1->vx - pV2->vx) * Z2 - (pV1->vy - pV2->vy) * X2);

        if (Ck_work < 0)
        {
            goto hit;
        }

        X = pV1->vx - pSca_dat->X;
        Z = Low_y;
        Z -= pV1->vy;
        X2 = pV2->vx - pSca_dat->X;

        Ck_work = (pSca_dat->W * Z - (Low_y - High_y) * X) ^ (pSca_dat->W * (Low_y - pV2->vy) - (Low_y - High_y) * X2);

        X = pSca_dat->X - pV1->vx;
        Z = Low_y;
        Z -= pV1->vy;
        X2 = pSca_dat->X + pSca_dat->W - pV1->vx;
        Z2 = High_y - pV1->vy;

        Ck_work &= ((pV1->vx - pV2->vx) * Z - (pV1->vy - pV2->vy) * X) ^ ((pV1->vx - pV2->vx) * Z2 - (pV1->vy - pV2->vy) * X2);

        if (Ck_work >= 0)
        {
            goto loop;
        }
    }

hit:
    return 1;
loop_end:
    return 0;
}

LONG Sca_get_high(SCA_DATA* pSca_dat)
{
    USHORT Type;  // SCA_DATA type word
    LONG Level;   // height of the floor levels: level count * SCA_FLOOR_HEIGHT

    // Level is a separate local so the level count is multiplied out first, then the step count
    Type = pSca_dat->Type;
    Level = SCA_FLOOR(Type) * SCA_FLOOR_HEIGHT;
    return SCA_STEPS(Type) * -SCA_STEP_HEIGHT - Level;
}

LONG Sca_get_low(SCA_DATA* pSca_dat)
{
    LONG Floor;   // Floor mask shifted right until its lowest set bit
    LONG Low;     // accumulated height of the empty levels below the box

    Low = 0;
    for (Floor = pSca_dat->Floor; (Floor & 1) == 0; Floor >>= 1)
    {
        Low -= SCA_FLOOR_HEIGHT;
    }
    return Low;
}

VOID Sca_search(ULONG Area, LONG Att, ULONG Floor)
{
    register SCA_DATA** pOut;   // write position in G.pSca_hit_data
    register SCA_DATA* pT_xz;   // entry being tested
    register SCA_DATA* pEnd;    // one past the last entry
    register SCA_HEAD* pHead;   // list header
    register ULONG Count;       // entries stored so far
    register GLOBAL* pG;

    Count = 0;
    pG = &G;
    pOut = pG->pSca_hit_data;
    *pOut = 0;
    pHead = (SCA_HEAD*)pG->pRoom->pSca;
    pT_xz = (SCA_DATA*)pHead;
    pEnd = pT_xz + pHead->Num;

    // entry 0 is the header, so the scan starts at entry 1 (the increment at loop_end runs first). at
    // SCA_HIT_MAX hits the terminator has already been written one past the end of G.pSca_hit_data (a bug that stays)
next_entry:
    goto loop_end;
check_entry:
    if ((pT_xz->Type & Area) == 0)
    {
        goto next_entry;
    }
    if ((pT_xz->Id & Att) == 0)
    {
        goto next_entry;
    }
    if ((pT_xz->Floor & Floor) == 0)
    {
        goto next_entry;
    }

    *pOut++ = pT_xz;
    *pOut = 0;
    Count++;
    if (Count == SCA_HIT_MAX)
    {
        return;
    }
loop_end:
    if (++pT_xz != pEnd)
    {
        goto check_entry;
    }
}
