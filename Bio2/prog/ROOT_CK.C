/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ROOT_CK.C
 */

#include "DEF\TYPES.H"
#include "ROOM.H"
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include "ROOT_CK.H"
#include "EM_SUB.H"
#include "SCA.H"
#include "ESP_R.H"
#include "DEF\DIV_CK.H"

/*
    room block layout per area (6 SHORTs): [0] area count (first SHORT
    only), [2] x0, [3] z0, [4] x1, [5] z1, [7] neighbour bit mask
*/

UCHAR Root_ck(ENEMY_WORK* pEm, VECTOR* Dest, UCHAR Dest_area, UCHAR Mode)
{
    UINT from_area;     // area the enemy stands in (0xFF if none)
    UCHAR to_area;      // area containing Dest (0xFF if none)
    UINT area;          // area to route to: to_area, or Dest_area when Mode is set
    ULONG line_hit;     // result of the line-of-sight test to the player (0 = clear)
    UCHAR cnt;          // line-of-sight recheck counter, decremented every call
    SHORT* pBlock;      // block entry of the target area
    LONG target_x;      // x the enemy heads for
    LONG target_z;      // z the enemy heads for

    if ((pEm->Root_ck_cnt & 0x7F) == 0)
    {
        pEm->Root_ck_cnt |= 7;
    }
    cnt = pEm->Root_ck_cnt - 1;
    pEm->Root_ck_cnt = cnt;
    if ((cnt & 0x80) == 0)
    {
        pEm->Status_flg &= 0xF7FF;
        line_hit = Sca_ck_line((VECTOR*)((INT)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t), (VECTOR*)((INT)G.Player.pSin_parts_ptr[G.Player.Neck_no].Workm.t), 0x2000, 1);
        if (line_hit == 0)
        {
            pEm->Status_flg |= 0x800;
        }
    }

    if ((pEm->Type & 0x1000) != 0)
    {
        pEm->Dest_x = (SHORT)Dest->vx;
        pEm->Dest_z = (SHORT)Dest->vz;
        return 2;
    }
    if (((pEm->Type & 0x4000) != 0) || ((pEm->Root_ck_cnt & 0x80) != 0))
    {
        return 2;
    }
    from_area = (UCHAR)Guide_check((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z);
    target_x = Dest->vx;
    target_z = Dest->vz;
    to_area = (UCHAR)Guide_check((SHORT)Dest->vx, (SHORT)Dest->vz);
    area = to_area;
    if (((from_area != 0xFF) && (area != 0xFF)) || (Mode != 0))
    {
        if (Mode != 0)
        {
            area = Dest_area;
            pBlock = (G.pRoom)->pBlock + area * 6;
            target_x = (pBlock[2] + pBlock[4]) >> 1;
            target_z = (pBlock[3] + pBlock[5]) >> 1;
        }
        if (from_area == area)
        {
            pEm->Dest_x = (SHORT)target_x;
            pEm->Dest_z = (SHORT)target_z;
            return 1;
        }
        if ((G.pEm)->Root_ck_cnt != 0)
        {
            return 2;
        }
        kara_rootck2(from_area, (UCHAR)area, (SHORT)target_x, (SHORT)target_z);
        return 1;
    }
    // Mode == 0 with no area match falls through here with no explicit
    // return, using the result of the area/mode test above
}

UCHAR Rnd_area(VOID)
{
    UINT atari_ctr;  // number of areas in the room block

    atari_ctr = (UINT)(USHORT)*(G.pRoom)->pBlock;
    if (atari_ctr == 0)
    {
        return 0xFF;
    }
    // divides Rnd()'s return value as a full UINT, not masked, before the modulo
    return (UCHAR)(((UINT (*)(VOID))Rnd)() % atari_ctr);
}

UCHAR Guide_check(SHORT target_x, SHORT target_z)
{
    register USHORT atari_ctr;    // areas left to test, counting down to the matching area number
    register USHORT atari_size;   // extent of the area on the axis being tested
    register USHORT* atari_ptr;   // walks the area entries backwards, 6 SHORTs each

    atari_ctr = *(USHORT*)(G.pRoom)->pBlock;
    atari_ptr = (USHORT*)(G.pRoom)->pBlock + atari_ctr * 6 + 2;
    do
    {
        atari_ptr -= 6;
        atari_size = atari_ptr[2] - atari_ptr[0];
        atari_ctr--;
        if ((USHORT)(target_x - atari_ptr[0]) < atari_size)
        {
            atari_size = atari_ptr[3] - atari_ptr[1];
            if ((USHORT)(target_z - atari_ptr[1]) < atari_size)
            {
                return atari_ctr;
            }
        }
    } while (atari_ctr);
    return 0xFF;
}

// radius carries the consumed edge radius (real part, 800); edge_check
// carries the shared edge test and neighbour-mask value (real and
// imaginary parts); pA and pB are the consumed edge-base views
VOID kara_rootck2(UCHAR hontai_area, UCHAR target_area, SHORT target_x, SHORT target_z)
{
    USHORT tnari_st[16];    // per-depth stack of neighbour-area masks still to try
    USHORT* tnari_pt;       // top of tnari_st
    USHORT tuuka_st[16];    // per-depth stack of masks of the areas already on the path
    USHORT* tuuka_pt;       // top of tuuka_st
    USHORT target_bit;      // mask bit of the target area
    USHORT ll_st[16];       // per-depth cumulative path length
    USHORT* ll_pt;          // top of ll_st
    SHORT poxz_st[34];      // per-depth waypoint x/z pairs (plus the target pair past the top)
    SHORT* poxz_pt;         // top of poxz_st
    UCHAR area_no;          // area at the current search depth
    LONG D6;                // shortest complete path length found so far
    LONG D7;                // length of the candidate path, or the previous area while descending
    SHORT D0;               // x of the waypoint on the edge between two areas
    SHORT D1;               // z of the waypoint on the edge between two areas
    UCHAR root[16];         // area numbers along the current path, one per depth
    UCHAR deep;             // current search depth
    SHORT* pBlock;          // the room's area block table
    SHORT* pA;              // x0 of the area being left (base of its edge fields)
    SHORT* pB;              // x0 of the area being entered (base of its edge fields)
    VECTOR Tv;              // vector from the enemy to the next waypoint
    VECTOR Tv0;             // best edge's min corner, then its cross product with Tv
    VECTOR Tv1;             // best edge's max corner, then its cross product with Tv
    LONG Min_x;             // min x of the shared edge between two areas
    LONG Min_z;             // min z of the shared edge between two areas
    LONG Max_x;             // max x of the shared edge between two areas
    LONG Max_z;             // max z of the shared edge between two areas
    UCHAR Sflg[16];         // per-depth edge orientation flag (0 = edge runs along x, 1 = along z)
    UCHAR flg;              // orientation flag of the edge being evaluated
    UCHAR* pSf;             // top of Sflg
    UCHAR CkSf;             // orientation flag of the first edge of the best path
    SHORT MinMax[64];       // per-depth min/max corners of each edge (4 SHORTs per depth)
    SHORT* pMM;             // top of MinMax
    LONG dest_x;            // x of the first waypoint of the best path
    LONG dest_z;            // z of the first waypoint of the best path
    LONG next_x;            // x of the second waypoint of the best path
    LONG next_z;            // z of the second waypoint of the best path
    ENEMY_WORK* pEm;        // the enemy being routed (G.pEm)
    LONG Ck;                // slope of the path to dest as a 4.12 ratio, absolute value
    LONG Em_r_x;            // delta used for the slope, then the x half-extent of the edge ends
    LONG Em_r_z;            // z half-extent of the edge ends
    // radius is __real__ only, holding the fixed 800 edge radius used to undo the dest_x/dest_z
    // pull-back below; no __imag__ use. edge_check's __real__ holds the pA[3]-pB[1] edge-side
    // test shared by both branches of the area-walk loop; its __imag__ is reused, earlier in the
    // loop's neighbouring-area branch, for the unrelated ~(1 << area_no) neighbour-bit mask that
    // clears *tnari_pt. The two halves hold unrelated, non-overlapping short-lived values packed
    // into one register pair instead of two.
    __complex__ long radius;    // fixed 800 edge radius (see above)
    __complex__ long edge_check;    // pA[3] - pB[1] edge-side test, __imag__ also the neighbour-bit mask

    __real__ radius = 800;

    pBlock = G.pRoom->pBlock;

    pEm = G.pEm;

    target_bit = 1 << target_area;

    tnari_pt = tnari_st;
    tuuka_pt = tuuka_st;

    ll_pt = ll_st;
    poxz_pt = poxz_st;
    pMM = MinMax;
    pSf = Sflg;

    *tuuka_pt = 1 << hontai_area;

    *tnari_pt = pBlock[hontai_area * 6 + 7];
    poxz_pt[0] = pEm->Pos_x;
    poxz_pt[1] = pEm->Pos_z;
    area_no = hontai_area;
    *ll_pt = 0;
    D6 = 0x7FFFFFFF;
    root[0] = area_no;
    deep = 0;

    while (*tnari_st || tnari_pt != tnari_st)
    {
        if (!*tnari_pt)
        {
            tuuka_pt--;
            tnari_pt--;
            ll_pt--;
            poxz_pt -= 2;
            deep--;
            pMM -= 4;

            area_no = root[deep];
            pSf--;
            continue;
        }

        if (target_bit & *tnari_pt)
        {
            *tnari_pt &= ~target_bit;

            pA = pBlock + area_no * 6 + 2;
            pB = pBlock + target_area * 6 + 2;

            __real__ edge_check = pA[3] - pB[1];
            Min_z = pA[1];
            if (Min_z == pB[3] || !__real__ edge_check)
            {
                do
                {
                    D1 = pA[1];
                    if (!__real__ edge_check)
                    {
                        do
                        {
                            D1 = pA[3];
                        } while (0);
                    }
                } while (0);

                Max_z = Min_z = D1;

                Min_x = pA[0];
                if (Min_x < pB[0])
                {
                    Min_x = pB[0];
                }
                Max_x = pA[2];
                if (pB[2] < Max_x)
                {
                    Max_x = pB[2];
                }
                D0 = (ULONG)(Min_x + Max_x) >> 1;

                flg = 0;
            }
            else
            {
                D0 = pA[0];
                if (pA[2] == pB[0])
                {
                    D0 = pB[0];
                }

                Max_x = Min_x = D0;

                if (Min_z < pB[1])
                {
                    Min_z = pB[1];
                }
                Min_z |= Min_z & 3;
                Max_z = pA[3];
                if (pB[3] < Max_z)
                {
                    Max_z = pB[3];
                }
                D1 = (ULONG)(Min_z + Max_z) >> 1;
                flg = 1;
            }

            pMM[4] = Min_x;
            pMM[5] = Min_z;
            pMM[6] = Max_x;
            pMM[7] = Max_z;
            pSf[1] = flg;

            poxz_pt[2] = D0;
            poxz_pt[3] = D1;
            poxz_pt[4] = target_x;
            poxz_pt[5] = target_z;

            D7 = *ll_pt + SquareRoot0(((poxz_pt[0] - D0) >> 3) * ((poxz_pt[0] - D0) >> 3) + ((poxz_pt[1] - D1) >> 3) * ((poxz_pt[1] - D1) >> 3)) + SquareRoot0(((target_x - D0) >> 3) * ((target_x - D0) >> 3) + ((target_z - D1) >> 3) * ((target_z - D1) >> 3));

            root[deep + 1] = target_area;

            if (D7 < D6)
            {
                D6 = D7;

                area_no = root[1];
                dest_x = poxz_st[2];
                dest_z = poxz_st[3];
                Tv0.vx = MinMax[4];
                Tv0.vz = MinMax[5];
                Tv1.vx = MinMax[6];
                Tv1.vz = MinMax[7];
                CkSf = Sflg[1];
                next_x = poxz_st[4];
                next_z = poxz_st[5];
            }
        }
        else
        {
            D7 = area_no;

            for (area_no = 0; !((*tnari_pt >> area_no) & 1); area_no++)
            {
            }

            ll_pt++;
            poxz_pt += 2;
            pMM += 4;
            do
            {
                __imag__ edge_check = 1 << area_no;
                __imag__ edge_check = ~__imag__ edge_check;
            } while (0);
            *tnari_pt &= __imag__ edge_check;
            pSf++;

            pA = pBlock + D7 * 6 + 2;
            pB = pBlock + area_no * 6 + 2;

            __real__ edge_check = pA[3] - pB[1];
            Min_z = pA[1];
            if (Min_z == pB[3] || !__real__ edge_check)
            {
                do
                {
                    D1 = pA[1];
                    if (!__real__ edge_check)
                    {
                        do
                        {
                            D1 = pA[3];
                        } while (0);
                    }
                } while (0);

                Max_z = Min_z = D1;

                Min_x = pA[0];
                if (Min_x < pB[0])
                {
                    Min_x = pB[0];
                }
                Max_x = pA[2];
                if (pB[2] < Max_x)
                {
                    Max_x = pB[2];
                }
                D0 = (ULONG)(Min_x + Max_x) >> 1;

                flg = 0;
            }
            else
            {
                D0 = pA[0];
                if (pA[2] == pB[0])
                {
                    D0 = pB[0];
                }

                Max_x = Min_x = D0;

                if (Min_z < pB[1])
                {
                    Min_z = pB[1];
                }
                Max_z = pA[3];
                if (pB[3] < Max_z)
                {
                    Max_z = pB[3];
                }
                D1 = (ULONG)(Min_z + Max_z) >> 1;
                flg = 1;
            }

            pMM[0] = Min_x;
            pMM[1] = Min_z;
            pMM[2] = Max_x;
            pMM[3] = Max_z;
            *pSf = flg;

            *ll_pt = ll_pt[-1] + __builtin_abs(poxz_pt[-2] - D0) + __builtin_abs(poxz_pt[-1] - D1);

            poxz_pt[0] = D0;
            poxz_pt[1] = D1;
            deep++;
            root[deep] = area_no;

            tnari_pt++;
            tuuka_pt++;
            *tuuka_pt = tuuka_pt[-1] | (1 << area_no);
            *tnari_pt = pBlock[area_no * 6 + 7] & ~*tuuka_pt;
        }
    }

    if (!CkSf)
    {
        Em_r_x = dest_z - pEm->Pos_z;
        if (Em_r_x)
        {
            Ck = ((dest_x - pEm->Pos_x) << 12) / Em_r_x;
        }
        else
        {
            Ck = 0x7FFFFFFF;
        }
        if (Ck < 0)
        {
            Ck = -Ck;
        }

        if (Ck > 10000)
        {
            dest_z -= 800;
            if (Em_r_x < 0)
            {
                dest_z += __real__ radius * 2;
            }
        }

        Em_r_x = 800;

        Em_r_z = 0;
    }
    else
    {
        Em_r_x = dest_x - pEm->Pos_x;
        if (Em_r_x)
        {
            Ck = ((dest_z - pEm->Pos_z) << 12) / Em_r_x;
        }
        else
        {
            Ck = 0x7FFFFFFF;
        }
        if (Ck < 0)
        {
            Ck = -Ck;
        }

        if (Ck > 10000)
        {
            dest_x -= 800;
            if (Em_r_x < 0)
            {
                dest_x += __real__ radius * 2;
            }
        }

        Em_r_x = 0;
        Em_r_z = 800;
    }

    Tv.vx = next_x - pEm->Pos_x;
    Tv.vy = 0;
    Tv.vz = next_z - pEm->Pos_z;
    Tv0.vx -= pEm->Pos_x - Em_r_x;
    Tv0.vy = 0;
    Tv0.vz -= pEm->Pos_z - Em_r_z;
    Tv1.vx -= pEm->Pos_x + Em_r_x;
    Tv1.vy = 0;
    Tv1.vz -= pEm->Pos_z + Em_r_z;

    OuterProduct0(&Tv0, &Tv, &Tv0);
    OuterProduct0(&Tv1, &Tv, &Tv1);

    if ((Tv0.vy & 0x80000000) != (Tv1.vy & 0x80000000))
    {
        dest_x = next_x;
        dest_z = next_z;
    }

    pEm->Dest_x = dest_x;
    pEm->Dest_z = dest_z;
}
