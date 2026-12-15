/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\OMA.C
 */

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGS.H>
#include <LIBGTE.H>
#include <STRINGS.H>
#include "OMA.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "OBA.H"
#include "SCA.H"
#include "SUB.H"
#include "MATRIX.H"
#include "EM\EM_ID.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_SCRIPT.H"
#include "FLAG\FLAG_STATUS.H"
#include "SCE\SCE_OM.H"
#include "SCE\SCE_PLC.H"
#include "SPL\SPL_TBL.H"
#include "SPL.H"

#define OutsideExtent(ofs, half) ((ULONG)((ofs) + (half)) > (ULONG)((half) * 2))                                            // ofs outside -half..half in one unsigned compare (half >= 0)
#define InsideExtent(ofs, half)  ((ULONG)((ofs) + (half)) < (ULONG)((half) * 2))                                            // -half <= ofs < half (half >= 0)
#define BitsTurnedOn(now, old)   (((old) ^ (now)) & (now))                                                                  // bits set in now that are clear in old
#define OmClimbable(p)           (((p)->Be_flg & (OM_ENABLED | OM_MV)) == (OM_ENABLED | OM_MV))                             // live and climbable object
#define OMA_XOR_OM(p, key, tmp)  ((OBJ_MODEL_WORK*)((((tmp) = ((ULONG)(p) ^ (ULONG)(key)) + 4UL) - 4UL) ^ (ULONG)(key)))    // p again; spelled for code generation
#define UnchangedAddr(addr, x)   ((addr) | ((addr) & (ULONG)(x)))                                                           // addr again; spelled for code generation
#define IS_SHERRY_ID(id)         (((id) == PLD_0F) || ((id) == EMD_45) || ((id) == EMD_4F))                                 // one of the Ids of Sherry

// player climb-up probe distance, indexed by Id + 4
SHORT Up_add_tbl[20] =
{
    884,     // 0 //
    1251,    // 1 //
    581,     // 2 //
    971,     // 3 //
    800,     // 4 //
    800,     // 5 //
    800,     // 6 //
    800,     // 7 //
    800,     // 8 //
    800,     // 9 //
    800,     // 10 //
    800,     // 11 //
    800,     // 12 //
    800,     // 13 //
    800,     // 14 //
    800,     // 15 //
    800,     // 16 //
    800,     // 17 //
    800,     // 18 //
    600      // 19 //
};

// player jump-down probe distance, indexed by Id + 4
SHORT Down_add_tbl[20] =
{
    884,     // 0 //
    653,     // 1 //
    854,     // 2 //
    581,     // 3 //
    1000,    // 4 //
    1000,    // 5 //
    1000,    // 6 //
    1000,    // 7 //
    1000,    // 8 //
    1000,    // 9 //
    1000,    // 10 //
    1000,    // 11 //
    1000,    // 12 //
    1000,    // 13 //
    1000,    // 14 //
    1000,    // 15 //
    1000,    // 16 //
    1000,    // 17 //
    1000,    // 18 //
    600      // 19 //
};

// not used by name; Down_add_tbl[20..39] reads it
SHORT Box_sub_tbl[20] =
{
    -128,    // 0 //
    -128,    // 1 //
    -128,    // 2 //
    -128,    // 3 //
    -128,    // 4 //
    -128,    // 5 //
    -128,    // 6 //
    -128,    // 7 //
    -128,    // 8 //
    -128,    // 9 //
    -128,    // 10 //
    -128,    // 11 //
    -128,    // 12 //
    -128,    // 13 //
    -128,    // 14 //
    -128,    // 15 //
    -128,    // 16 //
    -128,    // 17 //
    -128,    // 18 //
    -180     // 19 //
};

// sub-player/enemy climb-up probe distance, entry Id + 0x10 for Id < 0x10; Up_add_tbl[Id - 4] runs on into it for Id >= 0x40
USHORT Up_add_Spl_tbl[32] =
{
    0x0320,    // 0 //
    0x0320,    // 1 //
    0x0320,    // 2 //
    0x0320,    // 3 //
    0x0320,    // 4 //
    0x0258,    // 5 //
    0x0320,    // 6 //
    0x0320,    // 7 //
    0x0320,    // 8 //
    0x0320,    // 9 //
    0x0320,    // 10 //
    0x0320,    // 11 //
    0x0320,    // 12 //
    0x0320,    // 13 //
    0x0320,    // 14 //
    0x0258,    // 15 //
    0x0320,    // 16 //
    0x0320,    // 17 //
    0x0320,    // 18 //
    0x0320,    // 19 //
    0x0320,    // 20 //
    0x0320,    // 21 //
    0x0320,    // 22 //
    0x0320,    // 23 //
    0x0320,    // 24 //
    0x0320,    // 25 //
    0x0320,    // 26 //
    0x0320,    // 27 //
    0x0320,    // 28 //
    0x0320,    // 29 //
    0x0320,    // 30 //
    0x0258     // 31 //
};

// sub-player/enemy jump-down probe distance, entry Id + 0x10 for Id < 0x10; Down_add_tbl[Id + 8] runs on into it for Id >= 0x40
SHORT Down_add_Spl_tbl[32] =
{
    1000,    // 0 //
    1000,    // 1 //
    1000,    // 2 //
    1000,    // 3 //
    1000,    // 4 //
    600,     // 5 //
    1000,    // 6 //
    1000,    // 7 //
    1000,    // 8 //
    1000,    // 9 //
    1000,    // 10 //
    1000,    // 11 //
    1000,    // 12 //
    0,       // 13 //
    0,       // 14 //
    600,     // 15 //
    1000,    // 16 //
    1000,    // 17 //
    1000,    // 18 //
    1000,    // 19 //
    1000,    // 20 //
    1000,    // 21 //
    1000,    // 22 //
    1000,    // 23 //
    1000,    // 24 //
    1000,    // 25 //
    1000,    // 26 //
    1000,    // 27 //
    1000,    // 28 //
    1000,    // 29 //
    1000,    // 30 //
    600      // 31 //
};

ULONG Oma_ck_oba(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Flg)
{
    static ULONG Y_flg_old;    // vertical overlap at the previous-frame positions

    LONG Dx;    // object box X minus enemy box X
    LONG Dy;    // object box Y minus enemy box Y
    LONG Dz;    // object box Z minus enemy box Z
    LONG Wx;    // combined half-extent of both boxes on X
    LONG Wy;    // combined half-height of both boxes
    LONG Wz;    // combined half-extent of both boxes on Z
    LONG Y_flg; // 1 while the boxes overlap vertically
    LONG Dold;  // object Y minus enemy Y at the previous-frame positions
    LONG Dd;    // enemy box coordinate minus its previous-frame value on the axis
    LONG Push;  // signed distance that moves the pushed one out of the overlap

    if (pEm->Be_flg & EM_BE_OBJ_INTERACT)
    {
        return 0;
    }
    if (pOm->Be_flg & OM_NO_COLLISION)
    {
        return 0;
    }

    Dx = pOm->Atd[0].X - pEm->Atd[0].X;
    Dz = pOm->Atd[0].Z - pEm->Atd[0].Z;
    // Wz holds the enemy At_w until the object D is added
    Wz = pEm->Atd[0].At_w;
    Wx = Wz + pOm->Atd[0].W;
    Wz += pOm->Atd[0].D;
    if (OutsideExtent(Dx, Wx))
    {
        return 0;
    }
    if (OutsideExtent(Dz, Wz))
    {
        return 0;
    }

    Dy = pOm->Atd[0].Y - pEm->Atd[0].Y;
    Wy = pEm->Atd[0].At_h + pOm->Atd[0].At_h;
    Y_flg = InsideExtent(Dy, Wy);
    if (!Y_flg)
    {
        return 0;
    }

    if (Flg == OMA_CK_HIT_ONLY)
    {
        return 1;
    }

    pEm->At_obj_no = pOm - G.Ob_model;
    pOm->At_em_no = pEm->Work_no;

    Dold = pOm->Old_y2 - pEm->Old_y2;
    Y_flg_old = InsideExtent(Dold, Wy);

    // the objects overlap vertically now but did not last frame: resolve on the Y axis
    if (BitsTurnedOn(Y_flg, Y_flg_old))
    {
        if (Flg != OMA_CK_PUSH_EM)
        {
            pOm->Pos_y = pEm->Atd[0].Y - pOm->Atd[0].Ofs_y + (Dy < 0 ? -Wy : Wy);
            pOm->Atd[0].Y = pOm->Pos_y + pOm->Atd[0].Ofs_y;
        }
        else
        {
            pEm->Pos_y = pOm->Atd[0].Y - pEm->Atd[0].Ofs_y + (Dy < 0 ? Wy + 1 : -Wy);
            pEm->Atd[0].Y = pEm->Pos_y + pEm->Atd[0].Ofs_y;
        }
    }
    else
    {
        // resolve on a horizontal axis
        if (OutsideExtent(pOm->Atd[0].X - pEm->Old_x2, Wx))
        {
            // the box was already outside the enemy's previous-frame box on X
            Wx++;
            Dd = pEm->Atd[0].X - pEm->Old_x2;
            if (Flg != OMA_CK_PUSH_EM)
            {
                Push = pEm->Atd[0].X + (Dd < 0 ? -Wx : Wx) - pOm->Atd[0].X;
                pOm->Atd[0].X += Push;
                pOm->Pos_x += Push;
            }
            else
            {
                Push = pOm->Atd[0].X + (Dd < 0 ? Wx : -Wx) - pEm->Atd[0].X;
                pEm->Atd[0].X += Push;
                pEm->Pos_x += Push;
            }
            return 1;
        }
        else if (OutsideExtent(pOm->Atd[0].Z - pEm->Old_z2, Wz))
        {
            Wz++;
            Dd = pEm->Atd[0].Z - pEm->Old_z2;
            if (Flg != OMA_CK_PUSH_EM)
            {
                Push = pEm->Atd[0].Z + (Dd < 0 ? -Wz : Wz) - pOm->Atd[0].Z;
                pOm->Atd[0].Z += Push;
                pOm->Pos_z += Push;
            }
            else
            {
                Push = pOm->Atd[0].Z + (Dd < 0 ? Wz : -Wz) - pEm->Atd[0].Z;
                pEm->Atd[0].Z += Push;
                pEm->Pos_z += Push;
            }
        }
        else
        {
            if (abs(Dx * Wz) > abs(Dz * Wx))
            {
                Wx++;
                if (Flg != OMA_CK_PUSH_EM)
                {
                    Push = pEm->Atd[0].X + (Dx < 0 ? -Wx : Wx) - pOm->Atd[0].X;
                    pOm->Atd[0].X += Push;
                    pOm->Pos_x += Push;
                }
                else
                {
                    Push = pOm->Atd[0].X + (Dx < 0 ? Wx : -Wx) - pEm->Atd[0].X;
                    pEm->Atd[0].X += Push;
                    pEm->Pos_x += Push;
                }
            }
            else
            {
                Wz++;
                if (Flg != OMA_CK_PUSH_EM)
                {
                    Push = pEm->Atd[0].Z + (Dz < 0 ? -Wz : Wz) - pOm->Atd[0].Z;
                    pOm->Atd[0].Z += Push;
                    pOm->Pos_z += Push;
                }
                else
                {
                    Push = pOm->Atd[0].Z + (Dz < 0 ? Wz : -Wz) - pEm->Atd[0].Z;
                    pEm->Atd[0].Z += Push;
                    pEm->Pos_z += Push;
                }
            }
        }
    }
    return 1;
}

ULONG Oma_ck_om(OBJ_MODEL_WORK* pOm, OBJ_MODEL_WORK* pOm2)
{
    LONG a;        // pOm2 X minus pOm X
    LONG b;        // pOm2 Z minus pOm Z
    LONG c;        // combined half-width of both objects
    LONG d;        // combined half-depth of both objects
    LONG e;        // pOm2 Y minus pOm Y
    LONG f;        // combined half-height of both objects
    LONG e2;       // same Y difference at the previous-frame heights
    ULONG Flg;     // 1 while the objects overlap vertically
    ULONG Flg_old; // 1 when the vertical overlap began this frame
    LONG Bak;      // pOm2 position before the push

    if (((pOm->Be_flg | pOm2->Be_flg) & OM_SKIP_OM_HIT) != 0)
    {
        return 0;
    }
    if ((pOm->Be_flg & pOm2->Be_flg & OM_NO_MUTUAL_HIT) != 0)
    {
        return 0;
    }

    a = pOm2->Atd[0].X - pOm->Atd[0].X;
    b = pOm2->Atd[0].Z - pOm->Atd[0].Z;
    c = pOm->Atd[0].W + pOm2->Atd[0].W;
    d = pOm->Atd[0].D + pOm2->Atd[0].D;
    if (OutsideExtent(a, c))
    {
        return 0;
    }
    if (OutsideExtent(b, d))
    {
        return 0;
    }

    e = pOm2->Atd[0].Y - pOm->Atd[0].Y;
    f = pOm->Atd[0].At_h + pOm2->Atd[0].At_h;
    Flg = !OutsideExtent(e, f);
    if (!Flg)
    {
        return 0;
    }

    e2 = (pOm2->Old_y + pOm2->Atd[0].Ofs_y) - (pOm->Old_y + pOm->Atd[0].Ofs_y);

    Flg_old = !OutsideExtent(e2, f);
    Flg_old = BitsTurnedOn(Flg, Flg_old);
    if (Flg_old != 0)
    {
        // landed on / hit from below
        pOm2->Pos_y = pOm->Pos_y + pOm->Atd[0].Ofs_y - pOm2->Atd[0].Ofs_y + (e < 0 ? -1 - f : 1 + f);
    }
    else
    {
        // push horizontally on the shallower axis
        if (abs(a * d) > abs(b * c))
        {
            Bak = pOm2->Pos_x;
            pOm2->Pos_x = pOm->Pos_x + (a < 0 ? -1 - c : 1 + c);
            pOm2->Atd[0].X += pOm2->Pos_x - Bak;
        }
        else
        {
            Bak = pOm2->Pos_z;
            pOm2->Pos_z = pOm->Pos_z + (b < 0 ? -1 - d : 1 + d);
            pOm2->Atd[0].Z += pOm2->Pos_z - Bak;
        }
    }

    return 1;
    // dead code after the return
    Oma_ck_om(pOm2, pOm);
}

ULONG Oma_ck_front(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm)
{
    SVECTOR Svec; // probe point ahead of the enemy along its facing
    LONG X;       // object Pos_x minus enemy Pos_x, then the tested X offset from the box centre
    LONG Z;       // same on Z
    LONG Ax;      // |X| between the two positions
    LONG Az;      // |Z| between the two positions
    LONG W;       // object half-width less 128
    LONG D;       // object half-depth less 128

    Svec.vx = (SHORT)((pEm->Atd[0].At_w * 120) / 100) + 128;
    Svec.vz = 0;
    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Svec.vx += pEm->Pos_x;
    Svec.vz += pEm->Pos_z;

    W = pOm->Atd[0].W - 128;
    D = pOm->Atd[0].D - 128;
    X = pOm->Pos_x - pEm->Pos_x;
    Z = pOm->Pos_z - pEm->Pos_z;
    if ((OutsideExtent(X, W)) && (OutsideExtent(Z, D)))
    {
        return 0;
    }

    Ax = abs(X);
    Az = abs(Z);
    if (Az < Ax)
    {
        X = Svec.vx - pOm->Atd[0].X;
        Z = pEm->Pos_z - pOm->Atd[0].Z;
        D += pEm->Atd[0].W;
    }
    else
    {
        X = pEm->Pos_x - pOm->Atd[0].X;
        Z = Svec.vz - pOm->Atd[0].Z;
        W += pEm->Atd[0].W;
    }
    if (!OutsideExtent(X, W))
    {
        return !OutsideExtent(Z, D);
    }
    return 0;
}

ULONG Oma_pl_updown_ck(ULONG Id)
{
    SVECTOR Sv;                      // probe offset from the player, rotated by the facing
    VECTOR Add_pos;                  // probe position
    register SHORT Cdir_y;           // player facing snapped to a quarter turn
    register OBJ_MODEL_WORK* pOm;    // object tested as a blocker of the drop
    register OBJ_MODEL_WORK* pOn_om; // climbable object in front of the player
    register ENEMY_WORK* pPl;        // the player
    SHORT Hit;                       // Sca_ck_hit result at the climb target
    SHORT Hit_dn;                    // Sca_ck_hit result at the drop target
    SHORT Bak_y;                     // probe height saved while testing at the player's height

    pPl = &G.Player;
    Cdir_y = (pPl->Cdir_y + ANGLE_45) & 0xFC00;

    // climb up
    if (pPl->nFloor < 0x1F)
    {
        Sv.vx = Up_add_tbl[Id];
        Sv.vz = 0;
        Rot_vector(Cdir_y, &Sv, &Sv);
        Add_pos.vx = Sv.vx + pPl->Pos_x;
        Add_pos.vy = pPl->Pos_y - SCA_FLOOR_HEIGHT;
        Add_pos.vz = Sv.vz + pPl->Pos_z;
        Hit = Sca_ck_hit(&Add_pos, 0, 1 << pPl->nFloor, SCA_PL);
        pOn_om = Oma_on_check(pPl);
        Hit &= SCA_HIT_CLIMB_BIT;
        // needs a hit or a climbable object in front, Sca_get_ground <= Add_pos.vy, GROUND_IN_SOLID
        // clear and no other character in the way
        if (((Hit != 0) || (pOn_om != NULL)) && ((SHORT)Sca_get_ground(&Add_pos, pPl->Atd[0].At_w, SCA_PL, SCA_GROUND_OM) <= Add_pos.vy) && ((Ground_in_flg & GROUND_IN_SOLID) == 0) && (Oma_obj_ck_all(&Add_pos, pPl) == 0))
        {
            if (pOn_om != NULL)
            {
                G.Player.pOn_om = pOn_om;
            }
            else
            {
                G.Player.pOn_om = NULL;
            }
            pPl->Routine_1 = PL_R1_MV_CLIMB;
            pPl->Routine_3 = RNO_INIT;
            pPl->Routine_2 = PL_R2_CLIMB_UP;
            return 1;
        }
    }

    // jump down
    Sv.vx = Down_add_tbl[Id];
    Sv.vz = 0;
    Rot_vector(Cdir_y, &Sv, &Sv);
    Add_pos.vx = Sv.vx + pPl->Pos_x;
    Add_pos.vz = Sv.vz + pPl->Pos_z;
    Add_pos.vy = pPl->Pos_y;
    Add_pos.vy = Sca_get_ground(&Add_pos, pPl->Atd[0].At_w, SCA_GROUND(pPl->Sc_id), SCA_GROUND_OM);
    if (Ground_in_pos < Add_pos.vy)
    {
        Add_pos.vy = Ground_in_pos;
    }
    Hit_dn = Sca_ck_hit(&Add_pos, 0, 1 << pPl->nFloor, SCA_GROUND(pPl->Sc_id));

    if (Add_pos.vy > pPl->Pos_y)
    {
        Hit_dn &= SCA_HIT_DROP;
        if (Hit_dn != 0 || pPl->pOn_om != NULL)
        {
            for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
            {
                // live, colliding objects other than the one stood on block the drop
                if ((pOm->Be_flg & OM_ENABLED) != 0)
                {
                    if ((pOm->Be_flg & OM_NO_COLLISION) == 0)
                    {
                        if (pOm != pPl->pOn_om)
                        {
                            if (Omd_in_check(&Add_pos, pOm, pPl->Atd[0].At_w, OMD_CK_HEIGHT) != 0)
                            {
                                return 0;
                            }
                            Bak_y = Add_pos.vy;
                            Add_pos.vy = pPl->Pos_y;
                            if (Omd_in_check(&Add_pos, pOm, pPl->Atd[0].At_w, OMD_CK_HEIGHT) != 0)
                            {
                                return 0;
                            }
                            Add_pos.vy = Bak_y;
                        }
                    }
                }
            }
            if (Oma_obj_ck_all(&Add_pos, pPl) == 0)
            {
                if (pPl->pOn_om != NULL)
                {
                    pPl->pOn_om = NULL;
                }
                pPl->Routine_1 = PL_R1_MV_CLIMB;
                pPl->Routine_2 = PL_R2_CLIMB_DOWN;
                pPl->Routine_3 = RNO_INIT;
                return 1;
            }
        }
    }
    return 0;
}

ULONG Oma_Spl_updown_ck(ENEMY_WORK* pEm)
{
    SVECTOR Sv;          // probe offset from the enemy, rotated by the facing
    VECTOR Add_pos;      // probe position
    SHORT Cdir_y;        // enemy facing snapped to a quarter turn
    OBJ_MODEL_WORK* pOm; // object tested as a blocker of the drop
    ULONG Hit;           // Sca_ck_hit result at the probe position
    LONG Bak_y;          // probe height saved while testing at the enemy's height

    Cdir_y = (pEm->Cdir_y + ANGLE_45) & 0xFC00;

    // climb up
    if (pEm->Id < PLD_COUNT)
    {
        Sv.vx = Up_add_Spl_tbl[pEm->Id + PLD_COUNT];
    }
    else
    {
        Sv.vx = Up_add_tbl[pEm->Id - PLD_04];
    }
    Sv.vz = 0;
    Rot_vector(Cdir_y, &Sv, &Sv);
    Add_pos.vx = Sv.vx + pEm->Pos_x;
    Add_pos.vy = pEm->Pos_y - SCA_FLOOR_HEIGHT;
    Add_pos.vz = Sv.vz + pEm->Pos_z;

    if (IS_SHERRY_ID(pEm->Id))
    {
        Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, SCA_SHERRY);
    }
    else
    {
        Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, SCA_SPL);
    }

    if (((Hit & SCA_HIT_CLIMB_BIT) != 0) && (pEm->nFloor < 0x1F) && (Add_pos.vy >= (SHORT)Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, SCA_GROUND(pEm->Sc_id), SCA_GROUND_OM)) && ((Ground_in_flg & GROUND_IN_SOLID) == 0) && (Oma_obj_ck_all(&Add_pos, pEm) == 0))
    {
        if (StatFlag(STAT_SUB_PLAYER) && (pEm == G.pEnemy[1]))
        {
            pEm->Routine_1 = PL_R1_MV_CLIMB;
        }
        else if (pEm->Routine_1 == DEST_WALK)
        {
            pEm->Routine_1 = PL_R1_SCE_CLIMB_WALK;
        }
        else
        {
            pEm->Routine_1 = PL_R1_SCE_CLIMB_RUN;
        }
        pEm->Routine_2 = PL_R2_CLIMB_UP;
        pEm->Routine_3 = RNO_INIT;
    }
    else
    {
        // jump down
        if (pEm->Id < PLD_COUNT)
        {
            Sv.vx = Down_add_Spl_tbl[pEm->Id + PLD_COUNT];
        }
        else
        {
            Sv.vx = Down_add_tbl[pEm->Id + 8];
        }
        Sv.vz = 0;
        Rot_vector(Cdir_y, &Sv, &Sv);
        Add_pos.vx = Sv.vx + pEm->Pos_x;
        Add_pos.vz = Sv.vz + pEm->Pos_z;
        Add_pos.vy = pEm->Pos_y;
        Add_pos.vy = Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, SCA_GROUND(pEm->Sc_id), SCA_GROUND_OM);

        if (IS_SHERRY_ID(pEm->Id))
        {
            Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, SCA_SHERRY);
        }
        else
        {
            Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, SCA_SPL);
        }

        if (Add_pos.vy <= pEm->Pos_y)
        {
            return 0;
        }
        if ((Hit & SCA_HIT_DROP) == 0)
        {
            return 0;
        }

        for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
        {
            if ((pOm->Be_flg & OM_ENABLED) != 0)
            {
                if ((pOm->Be_flg & OM_NO_COLLISION) == 0)
                {
                    if (pOm != pEm->pOn_om)
                    {
                        if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, OMD_CK_HEIGHT) != 0)
                        {
                            return 0;
                        }
                        Bak_y = Add_pos.vy;
                        Add_pos.vy = pEm->Pos_y;
                        if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, OMD_CK_HEIGHT) != 0)
                        {
                            return 0;
                        }
                        Add_pos.vy = (SHORT)Bak_y;
                    }
                }
            }
        }
        if (Oma_obj_ck_all(&Add_pos, pEm) != 0)
        {
            goto Fail;
        }

        if (StatFlag(STAT_SUB_PLAYER) && (pEm == G.pEnemy[1]))
        {
            pEm->Routine_1 = PL_R1_MV_CLIMB;
        }
        else if (pEm->Routine_1 == DEST_WALK)
        {
            pEm->Routine_1 = PL_R1_SCE_DROP_WALK;
        }
        else
        {
            pEm->Routine_1 = PL_R1_SCE_DROP_RUN;
        }
        pEm->Routine_2 = PL_R2_CLIMB_DOWN;
        pEm->Routine_3 = RNO_INIT;
    }
    *(SHORT*)&SplClimbDir(pEm) = pEm->Cdir_y;
    return 1;

    // another character is in the way of the jump down
Fail:
    return 0;
}

ULONG Oma_front_ck(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm)
{
    SVECTOR Svec; // probe point ahead of the enemy along its facing
    LONG X;       // object Pos_x minus enemy Pos_x, then the tested X offset from the box centre
    LONG Z;       // same on Z
    LONG Ax;      // absolute X distance between the two positions
    LONG Az;      // absolute Z distance between the two positions
    LONG W;       // object half-width, less the 128 margin
    LONG D;       // object half-depth, less the 128 margin

    Svec.vx = (SHORT)((pEm->Atd[0].At_w * 135) / 100) + 128;
    Svec.vz = 0;
    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Svec.vx += pEm->Pos_x;
    Svec.vz += pEm->Pos_z;

    X = pOm->Pos_x - pEm->Pos_x;
    Z = pOm->Pos_z - pEm->Pos_z;
    W = pOm->Atd[0].W - 128;
    D = pOm->Atd[0].D - 128;
    if ((OutsideExtent(X, W)) && (OutsideExtent(Z, D)))
    {
        return 0;
    }

    Ax = abs(X);
    Az = abs(Z);
    if (Az < Ax)
    {
        X = Svec.vx - pOm->Atd[0].X;
        Z = pEm->Pos_z - pOm->Atd[0].Z;
    }
    else
    {
        X = pEm->Pos_x - pOm->Atd[0].X;
        Z = Svec.vz - pOm->Atd[0].Z;
    }
    if (!OutsideExtent(X, W))
    {
        return !OutsideExtent(Z, D);
    }
    return 0;
}

OBJ_MODEL_WORK* Oma_on_check(ENEMY_WORK* pEm)
{
    OBJ_MODEL_WORK* pOm; // object being tested

    for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
    {
        if ((OmClimbable(pOm)) && (pEm->nFloor == pOm->nFloor) && (pEm->pOn_om != pOm) && (Oma_front_ck(pEm, pOm) != 0))
        {
            return pOm;
        }
    }
    return NULL;
}

VOID Oma_pull(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm)
{
    register LONG X;               // X offset of the object from the enemy's previous-frame box, then scratch
    register LONG Z;               // same on Z
    register LONG W;               // largest X centre distance that counts as on top: object half-width less half the enemy W
    register LONG D;               // same on Z
    register LONG X2;              // object X minus enemy box X
    register LONG Z2;              // object Z minus enemy box Z
    register LONG Now_at;          // OMA_OFF_*: axes on which the enemy is off the object top this frame
    register LONG Old_at;          // same, at the previous-frame position
    register AT_DATA* pOat;        // box of the object the enemy stands on
    register AT_DATA* pOat2;       // box of the neighbouring object under test
    register AT_DATA* pEat;        // the enemy's box
    register OBJ_MODEL_WORK* pOm2; // neighbouring object under test
    register LONG Bak;             // enemy position before a correction, then scratch
    ULONG atd_addr;                      // address of pOm2->Atd, turned into pOat2 by "x | (x & mask)"
    ULONG om_addr;                       // pOm2 as an integer, for the OR/AND and XOR address expressions
    SVECTOR Dead_vec = { 200, 0, 0, 0 }; // never read
    VECTOR Jump_pos;                     // unused; reserves a stack slot

    Dead_vec.vx += pEm->Atd[0].At_w;
    if (pEm->Be_flg & EM_BE_OBJ_INTERACT)
    {
        return;
    }
    if (pOm->Be_flg & OM_NO_COLLISION)
    {
        return;
    }

    pEat = pEm->Atd;
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
    if (pEm->pOn_om != pOm)
    {
        return;
    }

    pOat = pOm->Atd;
    X2 = pOat->X - pEm->Atd[0].X;
    Z2 = pOat->Z - pEm->Atd[0].Z;
    D = -(pEm->Atd[0].W >> 1);
    W = D + pOat->W;
    D += pOat->D;

    // OMA_OFF_X / OMA_OFF_Z, now and last frame
    Now_at = OutsideExtent(X2, W);
    if (OutsideExtent(Z2, D))
    {
        Now_at |= OMA_OFF_Z;
    }

    X = pEm->Old_x2 + pEm->Atd[0].Ofs_x;
    X = pOat->X - X;
    Z = pEm->Atd[0].Ofs_z;
    Z = pOat->Z - (pEm->Old_z2 + Z);
    Old_at = OutsideExtent(X, W);
    if (OutsideExtent(Z, D))
    {
        Old_at |= OMA_OFF_Z;
    }

    {
        LONG WW;       // combined half-width of both objects plus 200
        LONG DD1;      // Z extent of the object top, then scratch
        LONG DD2;      // Z extent of the neighbour
        LONG Flg;      // OMA_PULL_* bits; also a scratch for the sign test and address terms
        ULONG own_w;   // pOat->W
        ULONG other_w; // pOm2->Atd[0].W

        // off the top on X: look for a neighbour of the same top height
        if (Now_at & OMA_OFF_X)
        {
            for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++)
            {
                if (pOm2 == pOm)
                {
                    continue;
                }
                if (!OmClimbable(pOm2))
                {
                    continue;
                }
                if (pOm2->Be_flg & OM_NO_COLLISION)
                {
                    continue;
                }

                atd_addr = (ULONG)pOm2->Atd;
                pOat2 = (AT_DATA*)(UnchangedAddr(atd_addr, Z2));
                if (pOat->Y - pOat->At_h != pOm2->Atd[0].Y - pOm2->Atd[0].At_h)
                {
                    continue;
                }

                DD1 = pOat->D + pOm2->Atd[0].D - pEat->W;
                if (!InsideExtent(pOm2->Atd[0].Z - pOat->Z, DD1))
                {
                    continue;
                }

                DD1 = pOm2->Atd[0].D;
                if (OutsideExtent(pOm2->Atd[0].Z - pEat->Z, DD1))
                {
                    continue;
                }

                DD1 = pOat->X;
                Flg = DD1 - pOm2->Atd[0].X;

                own_w = pOat->W;
                other_w = pOm2->Atd[0].W;
                other_w |= other_w & 3;
                WW = own_w + other_w + 200;
                if (OutsideExtent(pOm2->Atd[0].X - DD1, WW) || (Flg ^= X2) <= 0)
                {
                    continue;
                }

                DD2 = -(pEat->D >> 1);
                DD1 = DD2 + pOat->D;
                DD2 += pOm2->Atd[0].D;

                Flg = InsideExtent(pOat->Z - pEat->Z, DD1);
                if (InsideExtent(pOm2->Atd[0].Z - pEat->Z, DD2))
                {
                    Flg |= OMA_PULL_OM2;
                }

                if (Flg == OMA_PULL_BOTH)
                {
                    Bak = pEm->Old_z2 + pEat->Ofs_z;
                    Flg = OutsideExtent(pOat->Z - Bak, DD1);
                    if (OutsideExtent(pOm2->Atd[0].Z - Bak, DD2))
                    {
                        Flg |= OMA_PULL_OM2;
                    }

                    if (Flg == 0)
                    {
                        return;
                    }

                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                    return;
                }

                if (Old_at == 0 && (Flg & OMA_PULL_OM))
                {
                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                    return;
                }

                Now_at = OMA_OFF_Z;

                if (Flg == OMA_PULL_OM)
                {
                    om_addr = (ULONG)pOm2;
                    Oma_pull_hosei_z(pEm, pOat2, ((OBJ_MODEL_WORK*)(UnchangedAddr(om_addr, Old_at)))->Atd[0].Z - pEat->Z, D);
                    return;
                }

                Bak = pEm->Old_z2 + pEat->Ofs_z;
                if (InsideExtent(pOat->Z - Bak, DD1) && InsideExtent(OMA_XOR_OM(pOm2, Flg, om_addr)->Atd[0].Z - Bak, DD2))
                {
                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                    return;
                }

                if ((Z2 ^ (pOat->Z - OMA_XOR_OM(pOm2, Flg, om_addr)->Atd[0].Z)) < 0)
                {
                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                }
            }
        }
    }

    {
        LONG DD;       // combined half-depth of both objects plus 200
        LONG WW1;      // X extent of the object top, then scratch
        LONG WW2;      // X extent of the neighbour, then scratch
        LONG Flg;      // OMA_PULL_* bits; also a scratch for the sign test and address terms
        ULONG own_d;   // pOat->D
        ULONG other_d; // pOm2->Atd[0].D

        // off the top on Z: look for a neighbour of the same top height
        if (Now_at & OMA_OFF_Z)
        {
            for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++)
            {
                if (pOm2 == pOm)
                {
                    continue;
                }
                if (!OmClimbable(pOm2))
                {
                    continue;
                }
                if (pOm2->Be_flg & OM_NO_COLLISION)
                {
                    continue;
                }

                atd_addr = (ULONG)pOm2->Atd;
                pOat2 = (AT_DATA*)(UnchangedAddr(atd_addr, pEat));
                if (pOat->Y - pOat->At_h != pOm2->Atd[0].Y - pOm2->Atd[0].At_h)
                {
                    continue;
                }

                WW1 = pOat->W + pOm2->Atd[0].W - pEat->W;
                if (!InsideExtent(pOm2->Atd[0].X - pOat->X, WW1))
                {
                    continue;
                }

                WW1 = pOm2->Atd[0].W;
                if (OutsideExtent(pOm2->Atd[0].X - pEat->X, WW1))
                {
                    continue;
                }

                WW2 = pOat->Z;
                Flg = WW2 - pOm2->Atd[0].Z;

                own_d = pOat->D;
                other_d = pOm2->Atd[0].D;
                other_d |= other_d & 3;
                DD = own_d + other_d + 200;
                if (OutsideExtent(pOm2->Atd[0].Z - WW2, DD) || (Flg ^= Z2) <= 0)
                {
                    continue;
                }

                WW2 = -(pEat->W >> 1);
                WW1 = WW2 + pOat->W;
                WW2 += pOm2->Atd[0].W;

                Flg = InsideExtent(pOat->X - pEat->X, WW1);
                if (InsideExtent(pOm2->Atd[0].X - pEat->X, WW2))
                {
                    Flg |= OMA_PULL_OM2;
                }

                if (Flg == OMA_PULL_BOTH)
                {
                    X = pEm->Old_x2 + pEat->Ofs_x;
                    Flg = InsideExtent(pOat->X - X, WW1);
                    if (InsideExtent(pOm2->Atd[0].X - X, WW2))
                    {
                        Flg |= OMA_PULL_OM2;
                    }

                    if (Flg == OMA_PULL_BOTH)
                    {
                        return;
                    }

                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                    return;
                }

                Now_at = OMA_OFF_X;

                if (Old_at == 0 && (Flg & OMA_PULL_OM))
                {
                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                    return;
                }

                if (Flg == OMA_PULL_OM)
                {
                    om_addr = (ULONG)pOm2;
                    Oma_pull_hosei_x(pEm, pOat2, ((OBJ_MODEL_WORK*)(UnchangedAddr(om_addr, X2)))->Atd[0].X - pEat->X, W);
                    return;
                }

                X = pEm->Old_x2 + pEat->Ofs_x;
                if (InsideExtent(pOat->X - X, WW1) && InsideExtent(OMA_XOR_OM(pOm2, Flg, om_addr)->Atd[0].X - X, WW2))
                {
                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                    return;
                }
                if ((X2 ^ (pOat->X - OMA_XOR_OM(pOm2, Flg, om_addr)->Atd[0].X)) < 0)
                {
                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                }
            }
        }
    }

    // stepped off an edge this frame: pull back onto the top
    Now_at = BitsTurnedOn(Now_at, Old_at);

    if (Now_at & OMA_OFF_X)
    {
        Bak = pEm->Pos_x;
        pEm->Pos_x = pOat->X - pEat->Ofs_x + (X2 < 0 ? W : -W);
        pEat->X += pEm->Pos_x - Bak;
    }
    if (Now_at & OMA_OFF_Z)
    {
        Bak = pEm->Pos_z;
        pEm->Pos_z = pOat->Z - pEat->Ofs_z + (Z2 < 0 ? D : -D);
        pEat->Z += pEm->Pos_z - Bak;
    }
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

VOID Oma_pull_hosei_x(ENEMY_WORK* pEm, AT_DATA* pOat, LONG X2, LONG W)
{
    LONG Bak;      // enemy Pos_x before the correction
    AT_DATA* pEat; // the enemy's box

    pEat = pEm->Atd;
    Bak = pEm->Pos_x;
    // the hit box ends up W from pOat->X: on the +X side when X2 is negative, else on the -X side
    pEm->Pos_x = (pOat->X - pEat->Ofs_x) + ((X2 < 0) ? W : -W);
    pEat->X += pEm->Pos_x - Bak;
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

VOID Oma_pull_hosei_z(ENEMY_WORK* pEm, AT_DATA* pOat, LONG Z2, LONG D)
{
    LONG Bak;      // enemy Pos_z before the correction
    LONG Z;        // object Z minus the enemy's Z offset
    AT_DATA* pEat; // the enemy's box

    pEat = pEm->Atd;
    Bak = pEm->Pos_z;
    Z = pOat->Z - pEat->Ofs_z;
    if (Z2 >= 0)
    {
        pEm->Pos_z = Z - D;
    }
    else
    {
        pEm->Pos_z = Z + D;
    }
    pEat->Z += pEm->Pos_z - Bak;
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

OBJ_MODEL_WORK* Oma_get_on_om(ENEMY_WORK* pEm, AT_DATA* pEat)
{
    OBJ_MODEL_WORK* pOm2; // object tested as a support
    LONG W;               // largest X centre distance that counts as on top: object half-width less half the enemy W
    LONG D;               // same on Z
    LONG Flg;             // OMA_OFF_*: axes on which the enemy is off the object top

    for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++)
    {
        if (OmClimbable(pOm2))
        {
            if (((pOm2->Be_flg & OM_NO_COLLISION) == 0) && (pEm->Pos_y == pOm2->Atd[0].Y - pOm2->Atd[0].At_h))
            {
                D = -(LONG)(pEat->W >> 1);
                W = D + pOm2->Atd[0].W;
                D += pOm2->Atd[0].D;
                Flg = OutsideExtent(pOm2->Atd[0].X - pEat->X, W);
                if (OutsideExtent(pOm2->Atd[0].Z - pEat->Z, D))
                {
                    Flg |= OMA_OFF_Z;
                }
                if (Flg == 0)
                {
                    return pOm2;
                }
            }
        }
    }
    return pEm->pOn_om;
}

VOID Oma_ob_pull2(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Id, ULONG Spd)
{
    LONG X;      // object X minus enemy X, then the signed push on X
    LONG Z;      // same on Z
    LONG W;      // object half-width less half the enemy W
    LONG D;      // object half-depth less half the enemy W
    LONG Flg;    // OMA_OFF_*: axes on which the enemy is outside the object
    ULONG Spd_x; // step on X, limited to the distance left
    ULONG Over;  // distance left on the axis

    if ((pEm->Be_flg & EM_BE_OBJ_INTERACT) != 0)
    {
        return;
    }
    if ((pOm->Be_flg & OM_NO_COLLISION) != 0)
    {
        return;
    }

    X = pOm->Atd[0].X - pEm->Atd[0].X;
    Z = pOm->Atd[0].Z - pEm->Atd[0].Z;
    // D holds minus half the pEm W until the object W and D are added
    D = -(LONG)(pEm->Atd[0].W >> 1);
    W = D + pOm->Atd[0].W;
    D += pOm->Atd[0].D;
    Flg = OutsideExtent(X, W);
    if (OutsideExtent(Z, D))
    {
        Flg |= OMA_OFF_Z;
    }
    if (Flg == 0)
    {
        return;
    }

    // step toward the object
    if ((Flg & OMA_OFF_X) != 0)
    {
        Spd_x = Spd;
        Over = abs(X) - W;
        if (Over < Spd)
        {
            Spd_x = Over;
        }
        X = (X < 0) ? Spd_x : -Spd_x;
        pEm->Pos_x -= X;
        pEm->Atd[0].X -= X;
    }
    if ((Flg & OMA_OFF_Z) != 0)
    {
        Over = abs(Z) - D;
        if (Over < Spd)
        {
            Spd = Over;
        }
        Z = (Z < 0) ? Spd : -Spd;
        pEm->Pos_z -= Z;
        pEm->Atd[0].Z -= Z;
    }
}

ULONG Omd_in_check(VECTOR* pVec, OBJ_MODEL_WORK* pOm, LONG R, ULONG Flg)
{
    LONG a;  // object half-width plus R
    LONG b;  // object half-depth plus R
    LONG c;  // object half-height less 1
    LONG dx; // point X minus object X
    LONG dz; // point Z minus object Z
    LONG dy; // point Y minus object Y

    dx = pVec->vx - pOm->Atd[0].X;
    dz = pVec->vz - pOm->Atd[0].Z;
    a = (ULONG)pOm->Atd[0].W + R;
    b = (ULONG)pOm->Atd[0].D + R;
    if (OutsideExtent(dx, a) || OutsideExtent(dz, b))
    {
        return 0;
    }
    if (Flg == OMD_CK_XZ)
    {
        return 1;
    }
    dy = pVec->vy - pOm->Atd[0].Y;
    c = pOm->Atd[0].At_h - 1;
    if (c < 0 || (ULONG)(dy + c) > (ULONG)(c * 2 + 1))
    {
        return 0;
    }
    return 1;
}

ULONG Oma_obj_ck_all(VECTOR* pPos, ENEMY_WORK* pEm)
{
    ENEMY_WORK* pEm2;  // enemy tested against pEm
    ENEMY_WORK** ppEm; // enemy list cursor

    if ((pEm->Be_flg & EM_BE_DYING) != 0)
    {
        return 0;
    }
    for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++)
    {
        pEm2 = *ppEm;
        if ((pEm != pEm2) && ((pEm2->Be_flg & EM_BE_ENABLED) != 0) && (Oba_ck_only(pPos, pEm, pEm2) != 0))
        {
            return 1;
        }
    }
    return 0;
}

OBJ_MODEL_WORK* Oma_hit_ck_all(VECTOR* pV, ENEMY_WORK* pEm)
{
    ULONG W;             // object half-width plus the enemy radius
    ULONG H;             // combined half-height
    ULONG D;             // object half-depth plus the enemy radius
    ULONG R;             // enemy radius
    ULONG X;             // object X
    ULONG Z;             // object Z minus point Z
    OBJ_MODEL_WORK* pOm; // object tested
    LONG dy;             // object X minus point Y
    LONG dx;             // object X minus point X
    AT_DATA* pEat;       // the enemy's box

    if ((pEm->Be_flg & EM_BE_OBJ_INTERACT) != 0)
    {
        return NULL;
    }

    pEat = pEm->Atd;
    R = pEat->W;
    for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
    {
        if ((pOm->Be_flg & OM_NO_COLLISION) != 0)
        {
            continue;
        }
        // compares the object's X, not Y, with pV->vy
        X = pOm->Atd[0].X;
        dy = X - pV->vy;
        H = (ULONG)pEat->At_h + pOm->Atd[0].At_h;
        if (!InsideExtent(dy, H))
        {
            continue;
        }
        dx = X - pV->vx;
        Z = pOm->Atd[0].Z - pV->vz;
        W = R + pOm->Atd[0].W;
        D = R + pOm->Atd[0].D;
        if ((InsideExtent(dx, W)) && (InsideExtent(Z, D)))
        {
            return pOm;
        }
    }
    return NULL;
}

VOID Om_Jump_ck(ENEMY_WORK* pEm)
{
    volatile INT Rsv_lo[4];              // frame padding, never read
    SVECTOR Jump_vec = { 200, 0, 0, 0 }; // never read
    volatile INT Rsv_hi[4];              // frame padding, never read

    (VOID)Jump_vec;
}
