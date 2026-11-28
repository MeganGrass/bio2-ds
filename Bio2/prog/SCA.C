/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SCA.C
 */

#include "DEF\TYPES.H"
#include "ROOM.H"
#include "DEF\DIV_CK.H"
#include <ASM.H>
#include <ABS.H>
#include <LIBCD.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include "SCA.H"
#include "EM_SUB.H"
#include "OM.H"
#include "OMA.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "SPL_TBL.H"

// Height of one floor level in world units.
#define SCA_LEVEL_H 0x708

// Hit handlers for the shape table below (defined further down).
ULONG Sca_hit_box(ENEMY_WORK* pEm, LONG R, SCA_DATA* pScd);
ULONG Sca_hit_naname_a(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);
ULONG Sca_hit_naname_b(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);
ULONG Sca_hit_naname_c(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);
ULONG Sca_hit_naname_d(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);
ULONG Sca_hit_hishi(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);
ULONG Sca_hit_circle(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);
ULONG Sca_hit_koban_x(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);
ULONG Sca_hit_koban_z(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);
ULONG Sca_hit_slope(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);
ULONG Sca_hit_curve(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);

// Hit handler per shape, indexed by Id & 0xF.
typedef ULONG (*SCA_RTN_FN)(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz);
static SCA_RTN_FN Sca_rtn_tbl[14] =
{
    Sca_hit_box,       // 0
    Sca_hit_naname_a,  // 1
    Sca_hit_naname_b,  // 2
    Sca_hit_naname_c,  // 3
    Sca_hit_naname_d,  // 4
    Sca_hit_hishi,     // 5
    Sca_hit_circle,    // 6
    Sca_hit_koban_x,   // 7
    Sca_hit_koban_z,   // 8
    Sca_hit_box,       // 9
    Sca_hit_box,       // 10
    Sca_hit_slope,     // 11
    Sca_hit_box,       // 12
    Sca_hit_curve,     // 13
};

// One byte per Id & 0xF; nonzero means Sca_ck_line skips that shape.
static UCHAR Sca_no_ck_tbl[16] =
{
    0x00,   // 0 //
    0x01,   // 1 //
    0x01,   // 2 //
    0x01,   // 3 //
    0x01,   // 4 //
    0x01,   // 5 //
    0x00,   // 6 //
    0x00,   // 7 //
    0x00,   // 8 //
    0x00,   // 9 //
    0x00,   // 10 //
    0x00,   // 11 //
    0x00,   // 12 //
    0x01,   // 13 //
    0x00,   // 14 //
    0x00,   // 15 //
};

// Module statics.
static SHORT Gnd_y;               // ground Y being accumulated and returned by Sca_get_ground
static ULONG In_flg;              // Sca_ck_line: 3, toggled by the end-inside tests in X/Z and Z/Y
static SCA_DATA Tmp_Scd[];        // scratch circle built by the koban functions; left unbounded so the compiler does not treat it as small data

LONG Ground_in_flg;    // set by Sca_get_ground: bit 0 position Y > 0 or inside a box, bit 1 see SCA.H

LONG Ground_in_pos;    // smallest (highest) top Y of the boxes that hold the position, 0 if none; set by Sca_get_ground

LONG Ceiling;          // largest bottom Y of the entries with bottom at or above the position; set by Sca_get_ground

LONG Ceiling_in_pos;   // largest bottom Y of the Ground_in_flg bit 1 boxes; set by Sca_get_ground

ULONG Ceiling_wk_ofs;      // unreferenced

UCHAR Ceiling_wk_ctr[136]; // unreferenced

ULONG Sca_get_area(LONG X, LONG Z, LONG Sx, LONG Sz)
{
    return (1 << ((UINT)(X - Sx) >> 0x1F)) << ((UINT)(Z - Sz) >> 0x1E & 2);
}

ULONG Sca_ck_hit(VECTOR* pPos, LONG R, ULONG Floor, ULONG Flg)
{
    static SHORT Hit_flg;           // hit flags accumulated here
    static SCA_DATA** pSca_data;    // write position in G's hit-data list
    static LONG Old_x;              // enemy X saved before a shape's push-out handler runs
    static LONG Old_z;              // enemy Z saved before a shape's push-out handler runs
    ENEMY_WORK* pEm;     // enemy being collided (G.pEm)
    SCA_DATA* pT_xz;     // list header first, then the entry being tested
    SCA_DATA* pEnd;      // one past the last SCA_DATA entry
    ULONG Area;          // quadrant bit of the position within the room's collision area
    ULONG Id_mask;      // Flg & 0xFFFF: entry must share at least one Id bit
    ULONG cur_flags;     // current hit flags, for the case 1..6 update block
    ULONG new_flags;     // hit flags from the shape call, for the case 1..6 update block
    LONG rot_r;          // blended radius of a rotated footprint
    LONG Pos_x;           // pPos->vx + R, updated when R is recomputed or the body is pushed
    LONG Pos_z;           // pPos->vz + R

    // Clear the hit list, then load pEm. The block-local GLOBAL pointer and this order are kept
    // for code generation.
    {
        GLOBAL* pG = &G;    // local alias for the global G state

        pSca_data = pG->pSca_hit_data;
        *pSca_data = 0;
        pEm = pG->pEm;
    }
    Id_mask = Flg & 0xFFFF;
    Flg >>= 16;
    pT_xz = (SCA_DATA*)G.pRoom->pSca;
    pEnd = pT_xz + ((SCA_HEAD*)pT_xz)->Num;
    Pos_x = pPos->vx;
    Pos_z = pPos->vz;
    // The head's Cx/Cz sit at the same offsets as the first entry's X/Z (SCA_HEAD and SCA_DATA
    // share this address), so they are read as pT_xz->X/Z through the SCA_DATA pointer already
    // in hand, instead of a second SCA_HEAD cast.
    Area = Sca_get_area(Pos_x, Pos_z, pT_xz->X, pT_xz->Z);
    Pos_x += R;
    Pos_z += R;
    Hit_flg = 0;

    goto next;
loop2:
    {
        if ((pT_xz->Type & Area) == 0)
        {
            goto next;
        }

        if ((R & 1) != 0)
        {
            // Odd radius: R is recomputed from the enemy box (Atd W and D) and the angle between its
            // heading and the entry's centre, folded into one quadrant. The one SHORT local Ang is
            // reused for all of these steps for code generation.
            SHORT Ang;      // angle to the box centre, folded into one quadrant
            LONG Tmp_x;     // x delta to the box centre
            LONG Tmp_z;     // z delta to the box centre (copy of Pos_z before the atan2 call)

            // The deltas are measured from (Pos_x, Pos_z), which already include R. The x delta is
            // formed first, and Pos_z is reused for the z delta, then copied to Tmp_z; Pos_z is
            // assigned again below before it is read. The order, the reuse and the do/while(0)
            // wrappers are kept for code generation.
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
            Ang &= 0xFFF;
            if ((Ang & 0xC00) == 0xC00)
            {
                Ang = 0x1000 - Ang;
            }
            else if ((Ang & 0x800) != 0)
            {
                Ang -= 0x800;
            }
            else if ((Ang & 0x400) != 0)
            {
                Ang = 0x800 - Ang;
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
        if ((pT_xz->Id & Flg) != 0)
        {
            goto next;
        }
        if ((pT_xz->Floor & Floor) == 0)
        {
            goto next;
        }

        *pSca_data = pT_xz;
        pSca_data++;
        *pSca_data = (SCA_DATA*)0x0;

        if (Flg != 0)
        {
            // High half of Flg nonzero: the shape handler moves the enemy out of the box. Be_flg
            // 0x4000 is set only when Z moved; the X movement is not tested.
            Old_x = pEm->Atd[0].X;
            Old_z = pEm->Atd[0].Z;
            if (Sca_rtn_tbl[pT_xz->Id & 0xF](pEm, R, pT_xz) != 0)
            {
                LONG Dif;   // X distance the shape handler moved the enemy

                Hit_flg |= 1;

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
                    pEm->Be_flg |= 0x4000;
                }
            }
        }
        else
        {
            // Flags only: classify the shape from Id & 0xF. Shapes 1..6 run a per-shape check and
            // join at ck_update to fold the result into Hit_flg; 0, 7, 8 and 9..12 set fixed flag
            // bits. Shape 13 sets none.
            switch (pT_xz->Id & 0xF)
            {
            case 0:
            case 7:
            case 8:
                Hit_flg |= 1;
                break;
            case 1:
                new_flags = Sca_ck_naname_a((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                // Shape cases 1..6 share this flag-update block: case 1 falls into it and cases
                // 2..6 jump to it. It ORs new_flags (the shape check's result) into cur_flags
                // (Hit_flg) and stores the result back to Hit_flg. Both branches of the if (R) are the
                // same; the test is kept for code generation.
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
            case 2:
                new_flags = Sca_ck_naname_b((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                goto ck_update;
            case 3:
                new_flags = Sca_ck_naname_c((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                goto ck_update;
            case 4:
                new_flags = Sca_ck_naname_d((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                goto ck_update;
            case 5:
                new_flags = Sca_ck_hishi((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                goto ck_update;
            case 6:
                new_flags = Sca_ck_circle((VECTOR*)pEm->Atd, R, pT_xz);
                cur_flags = (USHORT)Hit_flg;
                goto ck_update;
            case 9:
                Hit_flg |= 3;
                break;
            case 10:
                Hit_flg |= 4;
                break;
            case 11:
                Hit_flg |= 8;
                break;
            case 12:
                Hit_flg |= 0x10;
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
            goto loop2;
        }
    } while (0);
    return Hit_flg;
}

ULONG Sca_ck_hit_om(OBJ_MODEL_WORK* pOm, ULONG Att, ULONG Flg)
{
    static SHORT Hit_flg;           // hit flags accumulated here
    register SCA_DATA* pT_xz;   // list header first, then the entry being tested
    register SCA_DATA* pEnd;    // one past the last SCA_DATA entry: pT_xz + the header's Num
    USHORT Area;                // quadrant bit of the model position within the room's collision area
    ULONG Id;                   // Id of the entry for the two flag tests
    register ULONG Floor_bit;   // 1 << model floor: matched against each entry's Floor mask
    register LONG Pos_x;        // model centre X (Pos_x + Atd[0].Atw_x) plus half width W, refreshed after a box push
    register LONG Pos_z;        // model centre Z (Pos_z + Atd[0].Atw_z) plus half depth D, refreshed after a box push
    register LONG Rx;           // Atd[0].W, then doubled to the full width of the model box
    register LONG Rz;           // Atd[0].D, then doubled to the full depth of the model box

    (VOID)Att;       // not read by this routine
    if ((pOm->Be_flg & 8) != 0)
    {
        return 0;
    }

    Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x;
    Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z;
    pT_xz = (SCA_DATA*)G.pRoom->pSca;
    // end of the entry array: header entry count past the start, in a single expression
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

    // The list starts at the entry after the header: the first pass enters at the step.
    goto next;
loop2:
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
        if ((Id & 0x4000) == 0)
        {
            goto next;
        }
        if ((Id & Flg) != 0)
        {
            goto next;
        }
        if ((pT_xz->Floor & Floor_bit) == 0)
        {
            goto next;
        }

        if ((pT_xz->Id & 0xF) != 10)
        {
            if (Flg != 0)
            {
                Sca_hit_box((ENEMY_WORK*)pOm, Rz >> 1, pT_xz);
                Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x + (Rx >> 1);
                Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z + (Rz >> 1);
            }
            Hit_flg |= 1;
        }
        else
        {
            Hit_flg |= 4;
        }
    }
next:
    do
    {
        if (++pT_xz != pEnd)
        {
            goto loop2;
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

    // Unsigned compares: a negative gap is "outside" on that axis.
    Side = ((ULONG)Gap_x >= Span_x) << 1;
    Side |= (ULONG)Gap_z >= Span_z;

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
        // the separation is no longer needed, so Span_x holds the push extent on X
        Span_x = pEm->Atd[0].W + (pScd->W >> 1) + 1;
        Pos = pScd->X + (pScd->W >> 1);
        pEm->Atd[0].X = (Dold >= 0) ? Pos - Span_x : Pos + Span_x;
    }
    if (Side & 1)
    {
        Dold = pEm->Atd[0].Z - pEm->Sca_old_z;
        // the separation is no longer needed, so Span_z holds the push extent on Z
        Span_z = pEm->Atd[0].D + (pScd->D >> 1) + 1;
        Pos = pScd->Z + (pScd->D >> 1);
        pEm->Atd[0].Z = (Dold >= 0) ? Pos - Span_z : Pos + Span_z;
    }
    return 1;
}

ULONG Sca_hosei_box(ENEMY_WORK* pEm, SVECTOR* pOld, LONG X, LONG Z)
{
    volatile INT Rsv[2]; // reserves 8 more bytes of locals in the frame; never read
    LONG Ex;             // Atd[0].X before the correction, reused by the single-axis slides
    LONG Ez;             // Atd[0].Z before the correction
    UINT Mode;           // bit 0: correction X has the opposite sign to the movement from Sca_old_x, bit 1: same on Z

    (VOID)pOld; // not read; the saved position comes from pEm->Sca_old_x/z
    Mode = (UINT)(X ^ (pEm->Atd[0].X - pEm->Sca_old_x)) >> 31;
    Mode |= ((UINT)(Z ^ (pEm->Atd[0].Z - pEm->Sca_old_z)) >> 30) & 2;
    Ex = pEm->Atd[0].X;
    Ez = pEm->Atd[0].Z;

    switch (Mode)
    {
    case 1:
        // X only: slide on X when the X step is small.
        if (abs(X) < 0x191)
        {
            pEm->Atd[0].X = Ex + X;
            return 1;
        }
        break;
    case 2:
        // Z only: slide on Z when the Z step is small.
        if (abs(Z) < 0x191)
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

    // Fallback: slide along the smaller step (Z on a tie) if it is under 0x321, else revert to
    // the saved position.
    if (abs(X) < abs(Z))
    {
        if (abs(X) >= 0x321)
        {
            goto Revert;
        }
        pEm->Atd[0].X += X;
    }
    else
    {
        if (abs(Z) >= 0x321)
        {
            goto Revert;
        }
        pEm->Atd[0].Z += Z;
    }
    return 1;

Agree:
    // Neither step opposes the movement: apply only the smaller step (Z on a tie).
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
    LONG Diag_z;    // wall height at Em_x, then the enemy's z distance past the wall
    LONG X1;        // wall end X in 1/18 grid units
    LONG X0;        // wall start X in 1/18 grid units
    LONG Y1;        // wall end Z in 1/18 grid units
    LONG Y0;        // wall start Z in 1/18 grid units
    LONG Tmp;       // side-of-wall cross product (negative: on the blocked side)
    LONG Em_x;      // enemy X before the push
    LONG Em_z;      // enemy Z before the push
    LONG Px;        // X push-out distance (limited to 400)
    LONG Pz;        // Z push-out distance (limited to 400)
    LONG Tx;        // wall run scaled to the enemy's Z distance

    Em_x = pEm->Atd[0].X;
    Em_z = pEm->Atd[0].Z;
    Diag_z = (-(R * 2) - pT_xz->D) * (Em_x - (pT_xz->X - R));
    Diag_z /= pT_xz->W + R * 2;

    if (Diag_z < Em_z - (pT_xz->D + pT_xz->Z))
    {
        X0 = (SHORT)(pT_xz->X / 18);
        Y0 = (pT_xz->D + pT_xz->Z) / 18;
        X1 = (pT_xz->W + pT_xz->X) / 18;
        Y1 = (SHORT)(pT_xz->Z / 18);

        Tmp = (Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0;

        if (Tmp < 0)
        {
            if ((ULONG)(Em_x - pT_xz->X) < pT_xz->W + R && (ULONG)(Em_z - pT_xz->Z) < pT_xz->D + R)
            {
                return Sca_hit_box(pEm, R, pT_xz);
            }

            return 1;
        }

        // Diag_z is the wall height at Em_x until this line; here it becomes the enemy's z distance past that wall
        Diag_z = Em_z - (pT_xz->D + pT_xz->Z) - Diag_z;
        Tx = (pT_xz->W + R) * Diag_z / (pT_xz->D + R);

        Px = (Tx * Diag_z * Diag_z) / (Tx * Tx + Diag_z * Diag_z);
        Pz = (Tx * Tx * Diag_z) / (Tx * Tx + Diag_z * Diag_z);

        if (abs(Px) > 400)
        {
            goto old2;
        }
        if (abs(Pz) > 400)
        {
            goto old2;
        }

        pEm->Atd[0].X = Em_x - Px;
        pEm->Atd[0].Z -= Pz;

        // side test on the position before the push (Em_x/Em_z), not the pushed one
        Tmp = (Em_x / 18 - X0) * (Y1 - Y0) - (Em_z / 18 - Y0) * (X1 - X0);

        if (Tmp < 0)
        {
            goto old2;
        }
        return 1;

old2:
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
    register LONG Diag_z;       // wall height at Em_x, then the enemy's z distance past the wall
    register LONG Cx1;          // far wall end X in 1/18 grid units
    register LONG Cx_near;      // near wall end X in 1/18 grid units
    register LONG Cz1;          // far wall end Z in 1/18 grid units
    register LONG Cz_near;      // near wall end Z in 1/18 grid units
    register LONG Tmp;          // side-of-wall cross product (negative: on the blocked side)
    register LONG Em_x;         // enemy X before the push
    register LONG Em_z;         // enemy Z before the push
    register SHORT X1;          // box right edge: X + W
    register SHORT Z1;          // box far edge: Z + D
    register LONG Qx;           // X push-out distance (limited to 400)
    register LONG Qz;           // Z push-out distance (limited to 400)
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

        if (abs(Qx) > 400)
        {
            goto old2;
        }
        if (abs(Qz) > 400)
        {
            goto old2;
        }

        pEm->Atd[0].X = Em_x + Qx;
        pEm->Atd[0].Z -= Qz;

        // side test on the position before the push (Em_x/Em_z), not the pushed one
        Tmp = (Em_x / 18 - Cx_near) * (Cz1 - Cz_near) - (Em_z / 18 - Cz_near) * (Cx1 - Cx_near);

        if (Tmp < 0)
        {
            goto old2;
        }
        return 1;
old2:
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
    register LONG ZZ;           // wall height at Pos_x, then the enemy's z distance past the wall
    register LONG Tmp;          // side-of-wall cross product (positive: on the blocked side)
    register LONG X1;           // wall end X in 1/18 grid units
    register LONG X0;           // wall start X in 1/18 grid units
    register LONG Y1;           // wall end Z in 1/18 grid units
    register LONG Y0;           // wall start Z in 1/18 grid units
    register LONG Pos_x;        // enemy X before the push
    register LONG Pos_z;        // enemy Z before the push
    register SHORT Wx;          // box right edge: X + W
    register SHORT Dz;          // box far edge: Z + D
    register LONG Px;           // X push-out distance (limited to 400)
    register LONG Pz;           // Z push-out distance (limited to 400)
    register LONG Tx;           // wall run scaled to the enemy's Z distance

    Pos_x = pEm->Atd[0].X;
    Pos_z = pEm->Atd[0].Z;
    Wx = pT_xz->W + pT_xz->X;
    Dz = pT_xz->D + pT_xz->Z;

    ZZ = (Dz + R - pT_xz->Z) * (Pos_x - (pT_xz->X - R));
    ZZ /= Wx - (pT_xz->X - R);

    if (Pos_z - pT_xz->Z < ZZ)
    {
        X0 = (SHORT)(pT_xz->X / 18);
        Y0 = (SHORT)(pT_xz->Z / 18);
        X1 = (SHORT)(Wx / 18);
        Y1 = (SHORT)(Dz / 18);

        Tmp = (Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0; // side of the saved position

        if (Tmp > 0)
        {
            if ((ULONG)(Pos_x - pT_xz->X) < pT_xz->W + R && (ULONG)(Pos_z - (pT_xz->Z - R)) < pT_xz->D + R)
            {
                return Sca_hit_box(pEm, R, pT_xz);
            }

            return 1;
        }

        ZZ = Pos_z - pT_xz->Z - ZZ;
        Tx = (Wx - (pT_xz->X - R)) * ZZ / (Dz + R - pT_xz->Z);

        Px = (Tx * ZZ * ZZ) / (Tx * Tx + ZZ * ZZ);
        Pz = (Tx * Tx * ZZ) / (Tx * Tx + ZZ * ZZ);

        if (abs(Px) > 400)
        {
            goto old2;
        }
        if (abs(Pz) > 400)
        {
            goto old2;
        }

        pEm->Atd[0].X = Pos_x + Px;
        pEm->Atd[0].Z -= Pz;

        // side test on the position before the push (Pos_x/Pos_z), not the pushed one
        Tmp = (Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0);

        if (Tmp > 0)
        {
            goto old2;
        }
        return 1;
old2:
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
    register LONG Diag_z;       // wall height at Em_x, then the enemy's z distance past the wall
    register LONG Cx_near;      // near wall end X in 1/18 grid units
    register LONG Cx1;          // far wall end X in 1/18 grid units
    register LONG Cz_near;      // near wall end Z in 1/18 grid units
    register LONG Cz_far;       // far wall end Z in 1/18 grid units
    register LONG Tmp;          // side-of-wall cross product (negative: on the blocked side)
    register LONG Em_x;         // enemy X before the push
    register LONG Em_z;         // enemy Z before the push
    register SHORT X1;          // box right edge: X + W
    register SHORT Z1;          // box far edge: Z + D
    register LONG Qx;           // X push-out distance (limited to 400)
    register LONG Qz;           // Z push-out distance (limited to 400)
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

        if (abs(Qx) <= 400 && abs(Qz) <= 400)
        {
            pEm->Atd[0].X = Em_x - Qx;
            pEm->Atd[0].Z -= Qz;

            // side test on the position before the push (Em_x/Em_z), not the pushed one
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
    register LONG ZZ;           // edge height at the enemy's X, then the enemy's z distance past the edge
    register LONG XX;           // edge run scaled to the enemy's Z distance
    register LONG Tmp;          // side-of-edge cross product
    register LONG Tmp_x;        // X push-out distance
    register LONG Tmp_z;        // Z push-out distance
    register LONG X1;           // edge end X in 1/18 grid units
    register LONG X0;           // edge start X in 1/18 grid units
    register LONG Y1;           // edge end Z in 1/18 grid units
    register LONG Y0;           // edge start Z in 1/18 grid units
    register SHORT Wx;          // box right edge: X + W
    register SHORT Dz;          // box far edge: Z + D
    register SHORT Cx;          // diamond centre X: X + W / 2
    register SHORT Cz;          // diamond centre Z: Z + D / 2
    ULONG z_bit;                // Z-side bit (value 2) of the enemy against the diamond centre
    ULONG x_bit;                // X-side bit (value 1) of the enemy against the diamond centre

    Wx = pT_xz->W + pT_xz->X;
    Dz = pT_xz->D + pT_xz->Z;

    Cx = pT_xz->X + (pT_xz->W >> 1);
    Cz = pT_xz->Z + (pT_xz->D >> 1);

    z_bit = ((ULONG)(pEm->Atd[0].Z - Cz) >> 30) & 2;
    x_bit = (ULONG)(pEm->Atd[0].X - Cx) >> 31;

    // The quadrant uses Atd[0].X/Z alone; the edge tests below add Atw_x/z to them although
    // Oba_set_ofs already includes the offset in Atd[0].
    // The switch selects the quadrant from the Z and X side bits ORed together; the shared no-hit
    // exit is a labelled default return.
    switch ((long)(z_bit | x_bit))
    {
    case 0:
        ZZ = (Cz - (Dz + R)) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - Cx);

        ZZ /= Wx + R - Cx;

        if (pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (Dz + R) >= ZZ)
        {
            return 0;
        }

        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (Dz + R) - ZZ;

        XX = (Wx + R - Cx) * ZZ / (Dz + R - Cz);

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > 400)
        {
            goto old;
        }
        if (abs(Tmp_z) > 400)
        {
            goto old;
        }

        pEm->Atd[0].X -= Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (SHORT)(Cx / 18);
        Y0 = (SHORT)(Dz / 18);
        X1 = (SHORT)(Wx / 18);
        Y1 = (SHORT)(Cz / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

        if (Tmp > 0)
        {
            goto old;
        }

        return 1;

    case 1:
        ZZ = (Dz + R - Cz) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - (pT_xz->X - R));

        ZZ /= Cx - (pT_xz->X - R);

        if (pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz >= ZZ)
        {
            return 0;
        }
        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz - ZZ;
        XX = (Cx - (pT_xz->X - R)) * ZZ / (Dz + R - Cz);

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > 400)
        {
            goto old;
        }
        if (abs(Tmp_z) > 400)
        {
            goto old;
        }

        pEm->Atd[0].X += Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (SHORT)(pT_xz->X / 18);
        Y0 = (SHORT)(Cz / 18);
        X1 = (SHORT)(Cx / 18);
        Y1 = (SHORT)(Dz / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

        if (Tmp > 0)
        {
            goto old;
        }
        return 1;

    case 2:
        ZZ = (Cz - (pT_xz->Z - R)) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - Cx);

        ZZ /= Wx + R - Cx;

        if (ZZ >= pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z - R))
        {
            return 0;
        }
        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z - R) - ZZ;

        XX = (Wx + R - Cx) * ZZ / (Cz - (pT_xz->Z - R));

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > 400)
        {
            goto old;
        }
        if (abs(Tmp_z) > 400)
        {
            goto old;
        }

        pEm->Atd[0].X += Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (SHORT)(Cx / 18);
        Y0 = (SHORT)(pT_xz->Z / 18);
        X1 = (SHORT)(Wx / 18);
        Y1 = (SHORT)(Cz / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

        if (Tmp >= 0)
        {
            return 1;
        }
        goto old;

    case 3:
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

        if (abs(Tmp_x) > 400)
        {
            goto old;
        }
        if (abs(Tmp_z) > 400)
        {
            goto old;
        }

        pEm->Atd[0].X -= Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (SHORT)(pT_xz->X / 18);
        Y0 = (SHORT)(Cz / 18);
        X1 = (SHORT)(Cx / 18);
        Y1 = (SHORT)(pT_xz->Z / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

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
    LONG Pen;    // Half + R before the SquareRoot0 call, then the penetration depth (Half + R) - Dist

    Half = pT_xz->W >> 1;
    Dx = pEm->Atd[0].X - (pT_xz->X + Half);
    Dz = pEm->Atd[0].Z - (pT_xz->Z + Half);
    Pen = Half + R;
    Dist = SquareRoot0(Dx * Dx + Dz * Dz);
    Pen -= Dist;
    if (Pen < 1)
    {
        return 0;
    }
    {
        LONG Quot;   // X push-out along the radial direction
        DIV_S(Quot, (Dx + 8) * Pen, Dist);
        pEm->Atd[0].X += Quot;
    }
    {
        LONG Quot;   // Z push-out along the radial direction
        DIV_S(Quot, (Dz + 8) * Pen, Dist);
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
    LONG Lim;    // Half + R, formed before the SquareRoot0 call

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

    // bit 1: pEm is left of (X + W - D/2); bit 0: pEm is left of (X + D/2)
    Tmp0 = pT_xz->W + pT_xz->X - (pT_xz->D >> 1);
    Tmp1 = pT_xz->X + (pT_xz->D >> 1);
    Id = ((ULONG)(pEm->Atd[0].X - Tmp0) >> 30) & 2;
    Id |= (ULONG)(pEm->Atd[0].X - Tmp1) >> 31;

    // Cases laid out 0, 2, 3; zone 1 (possible only when W < D) has no case.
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

    Sca_get_slope_high(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz);    // result unused
    entry_y = pEm->Pos_y;

    // Bit 5 of pT_xz->Type selects the slope axis.
    if (pT_xz->Type & 0x20)
    {
        // Slope rises along Z: the enemy must overlap the box in X first (no Atw_x offset).
        if (pEm->Sca_old_x < pT_xz->X - R || pT_xz->X + pT_xz->W + R < pEm->Sca_old_x)
        {
            return Sca_hit_box(pEm, R, pT_xz);
        }

        if (pEm->Atd[0].Z < pT_xz->Z || pT_xz->Z + pT_xz->D < pEm->Atd[0].Z)
        {
            // Both floor snaps write nFloor first, then Pos_y = -(nFloor * 1800).
            pEm->nFloor = (entry_y - 900) / -1800;
            pEm->Pos_y = -(pEm->nFloor * 1800);
            return 1;
        }
    }
    else
    {
        // Slope rises along X: the enemy must overlap the box in Z first. Atw_z is added to
        // Sca_old_z, which is saved from Atd[0].Z and already includes it.
        if (pEm->Sca_old_z + pEm->Atd[0].Atw_z < pT_xz->Z - R || pT_xz->Z + pT_xz->D + R < pEm->Sca_old_z + pEm->Atd[0].Atw_z)
        {
            return Sca_hit_box(pEm, R, pT_xz);
        }

        if (pEm->Atd[0].X < pT_xz->X || pT_xz->X + pT_xz->W < pEm->Atd[0].X)
        {
            pEm->nFloor = (entry_y - 900) / -1800;
            pEm->Pos_y = -(pEm->nFloor * 1800);
            return 1;
        }
    }

    pEm->Pos_y = Sca_get_slope_high(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz) - ((pT_xz->Type >> 6) & 0x1F) * 1800;

    pEm->nFloor = pEm->Pos_y / -1800;

    return 1;
}

ULONG Sca_hit_stairs(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    register ULONG Rise;  // number of floor levels between the box bottom and top
    register ULONG Flags; // Type >> 4: bit 0 selects the entry end, bit 1 means the stairs run along Z

    Flags = pT_xz->Type >> 4;

    if ((Flags & 2) != 0)
    {
        if ((ULONG)(pEm->Atd[0].X - 250 - pT_xz->X) > pT_xz->W - 500)
        {
            return 0;
        }
        if ((ULONG)(pEm->Atd[0].Z + 650 - pT_xz->Z) > pT_xz->D + 1300)
        {
            return 0;
        }
    }
    else
    {
        if ((ULONG)(pEm->Atd[0].Z - 250 - pT_xz->Z) > pT_xz->D - 500)
        {
            return 0;
        }
        if ((ULONG)(pEm->Atd[0].X + 650 - pT_xz->X) > pT_xz->W + 1300)
        {
            return 0;
        }
    }

    // stair state: level count over the box and the stair routine number
    Rise = (Sca_get_high(pT_xz) - Sca_get_low(pT_xz)) / -SCA_LEVEL_H;

    pEm->Routine_1 = 7;

    if (pEm->Routine_0 == 4)
    {
        pEm->Routine_1 = 26;
    }

    pEm->Routine_2 = 0;
    pEm->Timer1 = Rise - 1;
    pEm->Timer2 = 0;

    if ((Flags & 2) != 0)
    {
        if (pEm->Atd[0].Z - pT_xz->Z < (pT_xz->D >> 1))
        {
            pEm->Timer0 = 0xC00;
            if ((Flags & 1) != 0)
            {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].Z = pT_xz->Z - R;
        }
        else
        {
            pEm->Timer0 = 0x400;
            if ((Flags & 1) == 0)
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
            if ((Flags & 1) != 0)
            {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].X = pT_xz->X - R;
        }
        else
        {
            pEm->Timer0 = 0x800;
            if ((Flags & 1) == 0)
            {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].X = pT_xz->X + pT_xz->W + R;
        }
    }
    pEm->Be_flg |= 8;
    G.Status_flg |= STAT_PL_BUSY;
    return 1;
}

ULONG Sca_hit_curve(ENEMY_WORK* pEm, LONG R, SCA_DATA* pT_xz)
{
    ULONG r;      // radius of the curved box: D / 2, then radius minus the distance to the arc centre (unsigned, halved with a logical shift)
    LONG r2;      // correction applied to the enemy
    LONG z;       // enemy Z offset from the box centre (Atw_z included)
    LONG y;       // enemy Pos_y minus the arc axis Y
    LONG Z;      // box centre Z minus enemy Z, made positive; later the distance to the arc centre

    (VOID)R;      // not used by this routine
    r = pT_xz->D >> 1;

    // Add to Pos_y (+Y is down) when Atd[0].Z is more than D / 4 from the box centre line.
    Z = abs((pT_xz->Z + r) - pEm->Atd[0].Z);
    if ((long)(r >> 1) < Z)
    {
        r2 = (long)((Z * 2 - r) * 0xA0) / (long)r;
        pEm->Pos_y += r2;
    }

    // Atw_z is added here although Oba_set_ofs already includes it in Atd[0].Z
    z = (pEm->Atd[0].Z + pEm->Atd[0].Atw_z) - (pT_xz->Z + r);
    y = pEm->Pos_y - (Sca_get_low(pT_xz) - r);
    Z = SquareRoot0(z * z + y * y);

    // Pull the enemy onto the arc when it is more than 10 units off it.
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

LONG Sca_get_slope_high(LONG Pos_x, LONG Pos_z, LONG R, SCA_DATA* pT_xz)
{
    LONG Pos_y;   // minus (distance from one box edge * SCA_LEVEL_H)

    // Each case takes the distance of the position from one box edge along its axis, scales it
    // by the level height and divides by that axis extent (W or D).
    switch ((pT_xz->Type & 0x30) >> 4)
    {
    case 0:
        Pos_y = (Pos_x - (pT_xz->X + pT_xz->W)) * SCA_LEVEL_H;
        DIV_S(R, -Pos_y, pT_xz->W);
        break;
    case 1:
        Pos_y = (pT_xz->X - Pos_x) * SCA_LEVEL_H;
        DIV_S(R, -Pos_y, pT_xz->W);
        break;
    case 2:
        Pos_y = (Pos_z - (pT_xz->Z + pT_xz->D)) * SCA_LEVEL_H;
        DIV_S(R, -Pos_y, pT_xz->D);
        break;
    case 3:
        Pos_y = (pT_xz->Z - Pos_z) * SCA_LEVEL_H;
        DIV_S(R, -Pos_y, pT_xz->D);
        break;
    }
    if (R >= 0x709)
    {
        R = 0x708;
    }
    if (R < 0)
    {
        R = 0;
    }
    return R;
}

LONG Sca_get_stairs_high(VECTOR* pPos, LONG Low_y, LONG High_y, SCA_DATA* pT_xz)
{
    LONG Pos_y;   // Y offset of the stairs at the position, counted in steps from one box edge

    switch ((pT_xz->Type & 0x30) >> 4)
    {
    case 0:
        Pos_y = (((pT_xz->X + pT_xz->W) - pPos->vx) / 0x21C) * 0x1C2;
        break;
    case 1:
        Pos_y = ((pPos->vx - pT_xz->X) / 0x21C) * 0x1C2;
        break;
    case 2:
        Pos_y = (((pT_xz->Z + pT_xz->D) - pPos->vz) / 0x21C) * 0x1C2;
        break;
    case 3:
        Pos_y = ((pPos->vz - pT_xz->Z) / 0x21C) * 0x1C2;
        break;
    }
    if (Low_y - High_y < Pos_y)
    {
        Pos_y = Low_y - High_y;
    }
    if (Pos_y < 0)
    {
        Pos_y = 0;
    }
    return Pos_y;
}

LONG Sca_get_curve_high(VECTOR* pPos, LONG Low_y, LONG High_y, SCA_DATA* pT_xz)
{
    LONG Half;   // radius of the curved surface: D / 2
    LONG Dz;     // box centre Z minus enemy Z

    (VOID)High_y;   // not used by this routine
    Half = pT_xz->D >> 1;
    Dz = (pT_xz->Z + Half) - pPos->vz;
    return (Low_y - Half) + SquareRoot0(Half * Half - Dz * Dz);
}

LONG Sca_get_ground(VECTOR* pPos, LONG R, ULONG Att, ULONG Flg)
{
    SCA_DATA* pT_xz;        // list header first, then the entry being tested
    SCA_DATA* pEnd;         // one past the last SCA_DATA entry
    OBJ_MODEL_WORK* pOm;    // object model being tested in the object-model pass
    ULONG Area;             // quadrant bit of the position within the room's collision area
    LONG Pos_x;       // pPos->vx read once at entry; the map-entry box test uses this copy
    LONG Pos_z;       // pPos->vz read once at entry; the map-entry box test uses this copy
    LONG Low_y;       // -SCA_LEVEL_H for each empty floor bit below the lowest set bit of Tmp_floor
    LONG High_y;      // top level of the entry from Type, then its surface Y
    LONG Tmp_floor;   // candidate ground Y of an object model; the floor bit mask shifted in the Low_y loop

    // The X/Z position is copied before any call: Om_move_box passes &pOm->Atd[0] as pPos, and
    // Oma_set_ofs in the object-model pass below rewrites Atd[0].X/Z, so *pPos can change while
    // this routine runs. Pos_x/Pos_z keep the entry values for the box test of every map entry;
    // the shape tests and Sca_get_slope_high read *pPos again.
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

    // Object models (only when Flg is 0): a model whose top is at or below the position is
    // ground; one that holds the position counts as ground at vy - 1.
    if (Flg == 0)
    {
        for (pOm = G.Ob_model; pOm != G.pObj_work_end; pOm++)
        {
            if ((pOm->Be_flg & 1) == 0)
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

    // Map entries: entry 0 is the header, so the walk starts at entry 1.
    goto next;
loop2:
    {
        if ((pT_xz->Type & Area) == 0)
        {
            goto next;
        }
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
        if ((pT_xz->Id & 0xF) == 10)
        {
            goto next;
        }

        Low_y = 0;
        for (Tmp_floor = pT_xz->Floor; (Tmp_floor & 1) == 0; Tmp_floor >>= 1)
        {
            Low_y -= SCA_LEVEL_H;
        }
        High_y = ((pT_xz->Type >> 6) & 0x1F) * -SCA_LEVEL_H;

        // Surface height by shape. Shapes 1..8 are tested first; a miss skips the entry. Case 10
        // is never reached: shape 10 was skipped above.
        switch (pT_xz->Id & 0xF)
        {
        case 1:
            if (Sca_ck_naname_a(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case 2:
            if (Sca_ck_naname_b(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case 3:
            if (Sca_ck_naname_c(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case 4:
            if (Sca_ck_naname_d(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case 5:
            if (Sca_ck_hishi(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case 6:
            if (Sca_ck_circle(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case 7:
            if (Sca_ck_koban_x(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case 8:
            if (Sca_ck_koban_z(pPos, R, pT_xz) != 0)
            {
                goto normal;
            }
            goto next;
        case 10:
            goto next;
        case 11:
            High_y += Sca_get_slope_high(pPos->vx, pPos->vz, R, pT_xz);
            goto ground;
        case 12:
            High_y += Sca_get_stairs_high(pPos, Low_y, High_y, pT_xz);
            goto ground;
        case 13:
            High_y = Sca_get_curve_high(pPos, Low_y, High_y, pT_xz);
            goto ground;
        case 0:
        default:
        normal:
            High_y -= (pT_xz->Type >> 11) * 100;
            break;
        }
ground:
        // Entry bottom at or below the position: either the position is inside the box, or the
        // surface is a ground candidate (skipping the ceiling test when strictly below).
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

        // Position above the entry bottom: raise Ceiling_in_pos; otherwise raise Ceiling.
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
            goto loop2;
        }
    } while (0);
    return Gnd_y;
}

USHORT Sca_get_dir(VECTOR* pPos, SCA_DATA* pT_xz)
{
    LONG Slope;     // D * (pos.x - X) / W: the box's Z edge line at the enemy's X
    USHORT Dir;     // quadrant of the position against the box diagonals (0..3)

    DIV_S(Slope, pT_xz->D * (pPos->vx - pT_xz->X), pT_xz->W);
    Dir = 0;
    if (Slope < pPos->vz - pT_xz->Z)
    {
        Dir = 2;
        if (-Slope < pPos->vz - (pT_xz->Z + pT_xz->D))
        {
            Dir = 3;
        }
    }
    else if (-Slope > pPos->vz - (pT_xz->Z + pT_xz->D))
    {
        Dir = 1;
    }
    return Dir;
}

LONG Sca_get_dir_super(VECTOR* pPos, SCA_DATA* pSca_dat, MATRIX* pSuper, ULONG Flg)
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

    if (Flg != 0)
    {
        // Flg != 0: Get_axis2 selects one of six orientations; odd axes negate the quadrant code,
        // even axes return it as is. Axes 2/3 test the Z/Y plane, axes 4/5 the Y/X plane.
        Axis = Get_axis2(pSuper);
        switch (Axis)
        {
        case 0:
            return Sca_get_dir_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd);
        case 1:
            Dir = Sca_get_dir_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd);
            return -(UINT)Dir & 3;
        case 2:
            return Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Bz, Hi, Bd, Span);
        case 3:
            Dir = Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Bz, Hi, Bd, Span);
            return -(UINT)Dir & 3;
        case 4:
            return Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Hi, Bx, Span, Bw);
        case 5:
            Dir = Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Hi, Bx, Span, Bw);
            return -(UINT)Dir & 3;
        }
    }
    else
    {
        Axis = Get_axis(pSuper);
        switch (Axis)
        {
        case 0:
            return Sca_get_dir_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd);
        case 1:
            return Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Bz, Hi, Bd, Span);
        case 2:
            return Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Hi, Bx, Span, Bw);
        }
    }
}

USHORT Sca_get_dir_super_tmp(LONG X, LONG Z, LONG Sx, LONG Sz, LONG Sw, LONG Sd)
{
    LONG Slope;     // Sd * (X - Sx) / Sw
    USHORT Dir;     // quadrant of the position against the box diagonals (0..3)

    DIV_S(Slope, Sd * (X - Sx), Sw);
    Dir = 0;
    if (Slope < Z - Sz)
    {
        Dir = 2;
        if (-Slope < Z - (Sz + Sd))
        {
            Dir = 3;
        }
    }
    else if (-Slope > Z - (Sz + Sd))
    {
        Dir = 1;
    }
    return Dir;
}

// Get_axis and Get_axis2 start from constant Y-axis SVECTORs of opposite sign, each defined just
// before its reader.
static const SVECTOR Get_axis_vec = { 0, -0x7FFF, 0, 0 };

ULONG Get_axis(MATRIX* pM)
{
    SVECTOR Sv;     // unit vector rotated by the matrix
    LONG Ax;        // |Sv.vx|
    LONG Az;        // |Sv.vz|
    ULONG Axis;     // 0: Y, 1: X, 2: Z dominant

    Sv = Get_axis_vec;
    Rot_vector_super(0, pM, &Sv, &Sv);
    Ax = (Sv.vx < 0) ? -Sv.vx : Sv.vx;
    Axis = (Ax > 0x4000) ? 1 : 0;
    Az = (Sv.vz < 0) ? -Sv.vz : Sv.vz;
    if (Az > 0x4000)
    {
        Axis = 2;
    }
    return Axis;
}

static const SVECTOR Get_axis2_vec = { 0, 0x7FFF, 0, 0 };    // +Y axis vector

ULONG Get_axis2(MATRIX* pM)
{
    SVECTOR Sv;     // unit vector rotated by the matrix
    ULONG Axis;     // dominant signed axis (0..5)

    Sv = Get_axis2_vec;
    Rot_vector_super(0, pM, &Sv, &Sv);
    Axis = (Sv.vy < -0x4000) ? 1 : 0;
    if (Sv.vx > 0x4000)
    {
        Axis = 2;
    }
    if (Sv.vx < -0x4000)
    {
        Axis = 3;
    }
    if (Sv.vz > 0x4000)
    {
        Axis = 4;
    }
    if (Sv.vz < -0x4000)
    {
        Axis = 5;
    }
    return Axis;
}

LONG Sca_get_pos(LONG Dir, SCA_DATA* pSca_dat)
{
    switch (Dir)
    {
    case 0:
        return pSca_dat->X + pSca_dat->W;
    case 1:
        return pSca_dat->Z;
    case 2:
        return pSca_dat->X;
    case 3:
        return pSca_dat->Z + pSca_dat->D;
    }
}

VOID Sca_get_pos_super(VECTOR* pPos, SCA_DATA* pSca_dat, MATRIX* pSuper, VECTOR* pVec)
{
    SVECTOR Unused_vec = { 0, -100, 0, 0 }; // 8-byte initialiser template, block-copied into this local but never read back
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

    switch (Get_axis(pSuper))
    {
    case 0:
        Sca_get_pos_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd, &pVec->vx, &pVec->vz);
        break;
    case 1:
        Sca_get_pos_super_tmp(pPos->vy, pPos->vz, Hi, Bz, Span, Bd, &pVec->vy, &pVec->vz);
        break;
    case 2:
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
    Dir = 0;
    if (Slope < Z - Sz)
    {
        Dir = 2;
        if (-Slope < Z - (Sz + Sd))
        {
            Dir = 3;
        }
    }
    else if (-Slope > Z - (Sz + Sd))
    {
        Dir = 1;
    }
    switch (Dir)
    {
    case 0:
        *pX = Sx + Sw;
        break;
    case 1:
        *pZ = Sz;
        break;
    case 2:
        *pX = Sx;
        break;
    case 3:
        *pZ = Sz + Sd;
        break;
    }
}

ULONG Sca_ck_line(VECTOR* pV1, VECTOR* pV2, ULONG Att, ULONG Flg)
{
    // In_flg is the file-scope static declared at the top of the file.
    register SCA_DATA* pSca_dat;    // list header first, then the entry being tested
    SCA_DATA* pSca_dat_end;         // one past the last SCA_DATA entry
    // In the two height passes X, Z, X2 and Z2 hold the coordinates of that pass's plane.
    register LONG X;                // first endpoint X relative to the box (or box edge minus endpoint)
    register LONG Z;                // first endpoint Z relative to the box (or box edge minus endpoint)
    register LONG X2;               // second endpoint X relative to the box (or box edge minus first endpoint)
    register LONG Z2;               // second endpoint Z relative to the box (or box edge minus first endpoint)
    register LONG Ck_work;          // sign bits of two straddle tests ANDed: negative when the segment crosses a box diagonal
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

    if (Sca_no_ck_tbl[pSca_dat->Id & 0xF])
    {
        goto loop;
    }

    In_flg = 3;

    if ((ULONG)(pV1->vx - pSca_dat->X) < pSca_dat->W && (ULONG)(pV1->vz - pSca_dat->Z) < pSca_dat->D)
    {
        In_flg = 2;
        goto zy_ck;
    }
    // X2 holds the endpoint Z offset and then its range result here (code generation).
    if ((ULONG)(pV2->vx - pSca_dat->X) < pSca_dat->W && (X2 = pV2->vz - pSca_dat->Z, X2 = (ULONG)X2 < pSca_dat->D))
    {
        In_flg ^= 1;
        goto zy_ck;
    }

    X = pV1->vx - pSca_dat->X;
    Z = pV1->vz - pSca_dat->Z;
    X2 = pV2->vx - pSca_dat->X;
    Z2 = pV2->vz - pSca_dat->Z;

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
    if (!Flg)
    {
        goto hit;
    }

    {
        register LONG Low_y;       // bottom level of the box, found from its Floor mask
        register LONG High_y;      // top level of the box
        register LONG Tmp_floor;   // Floor mask shifted while searching for the lowest set bit

        for (Low_y = 0, Tmp_floor = pSca_dat->Floor; !(Tmp_floor & 1); Low_y -= SCA_LEVEL_H)
        {
            Tmp_floor >>= 1;
        }

        High_y = -(((pSca_dat->Type >> 6) & 0x1F) * SCA_LEVEL_H) + (pSca_dat->Type >> 11) * -100;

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
    // Type: bits 6..10 = floor level count, bits 11..15 = extra steps (x100).
    USHORT Type;  // SCA_DATA type word
    LONG Level;  // height of the floor levels: level count * SCA_LEVEL_H

    // The level count is multiplied out first, then the step count, and the result is their
    // negated sum; holding the level height in its own local keeps that order.
    Type = pSca_dat->Type;
    Level = ((Type >> 6) & 0x1F) * SCA_LEVEL_H;
    return (Type >> 11) * -100 - Level;
}

LONG Sca_get_low(SCA_DATA* pSca_dat)
{
    LONG Floor;   // Floor mask shifted right until its lowest set bit
    LONG Low;     // accumulated height of the empty levels below the box

    Low = 0;
    for (Floor = pSca_dat->Floor; (Floor & 1) == 0; Floor >>= 1)
    {
        Low -= SCA_LEVEL_H;
    }
    return Low;
}

VOID Sca_search(ULONG Area, LONG Att, ULONG Floor)
{
    register SCA_DATA** pOut; // write position in G.pSca_hit_data; Sca_ck_hit's static pSca_data is not changed
    register SCA_DATA* pT_xz;   // entry being tested
    register SCA_DATA* pEnd;    // one past the last SCA_DATA entry
    register SCA_HEAD* pHead;   // list header
    register ULONG Count;       // number of entries stored in the hit list so far
    register GLOBAL* pG;        // local alias for global state G

    Count = 0;
    pG = &G;
    pOut = pG->pSca_hit_data;
    *pOut = 0;
    pHead = (SCA_HEAD*)pG->pRoom->pSca;
    pT_xz = (SCA_DATA*)pHead;
    pEnd = pT_xz + pHead->Num;

    // Entry 0 is the header, so the scan starts at entry 1 (the increment at loop_end runs
    // first). The list is capped at 32 hits.
next_entry:
    goto loop_end;
loop2:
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
    if (Count == 32)
    {
        return;
    }
loop_end:
    if (++pT_xz != pEnd)
    {
        goto loop2;
    }
}

// Completes the unsized Tmp_Scd declaration at the top of the file.
static SCA_DATA Tmp_Scd[1];

SCA_DATA* pStairs; // last stairs entry hit by Sca_ck_hit
