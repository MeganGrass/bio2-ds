/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\OMA.C
 */

#include "DEF\TYPES.H"
#include <ASM.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include <STRINGS.H>
#include "MAIN.H"
#include "OBA.H"
#include "OMA.H"
#include "EM_SUB.H"
#include "SCA.H"
#include "SPL_AUTO.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "SPL_TBL.H"

ULONG Oma_ck_oba(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Flg)
{
    static ULONG Y_flg_old;    // overlap state from the previous call

    LONG Dx;    // object box X minus enemy box X
    LONG Dy;    // object box Y minus enemy box Y
    LONG Dz;    // object box Z minus enemy box Z
    LONG Wx;    // combined half-extent of both boxes on X
    LONG Wy;    // combined half-height of both boxes
    LONG Wz;    // combined half-extent of both boxes on Z
    LONG Y_flg;    // 1 while the boxes overlap vertically this frame
    LONG Dold;    // object Y minus enemy Y at the previous-frame positions
    LONG Dd;    // enemy box coordinate minus its previous-frame value on the axis
    LONG Push;    // signed distance that moves the pushed party out of the overlap

    if (pEm->Be_flg & 0x40)
    {
        return 0;
    }
    if (pOm->Be_flg & 2)
    {
        return 0;
    }

    Dx = pOm->Atd[0].X - pEm->Atd[0].X;
    Dz = pOm->Atd[0].Z - pEm->Atd[0].Z;
    // Wz is reused as a scratch value while both box sizes are added onto At_w in place
    Wz = pEm->Atd[0].At_w;
    Wx = Wz + pOm->Atd[0].W;
    Wz += pOm->Atd[0].D;
    if ((ULONG)(Dx + Wx) > (ULONG)(Wx << 1))
    {
        return 0;
    }
    if ((ULONG)(Dz + Wz) > (ULONG)(Wz << 1))
    {
        return 0;
    }

    Dy = pOm->Atd[0].Y - pEm->Atd[0].Y;
    Wy = pEm->Atd[0].At_h + pOm->Atd[0].At_h;
    Y_flg = (ULONG)(Dy + Wy) < (ULONG)(Wy << 1);
    if (!Y_flg)
    {
        return 0;
    }

    if (Flg == 2)
    {
        return 1;
    }

    pEm->At_obj_no = pOm - G.Ob_model;
    pOm->At_em_no = pEm->Work_no;

    Dold = pOm->Old_y2 - pEm->Old_y2;
    Y_flg_old = (ULONG)(Dold + Wy) < (ULONG)(Wy << 1);

    // the objects overlap vertically now but did not last frame: resolve on the Y axis
    if ((Y_flg_old ^ Y_flg) & Y_flg)
    {
        if (Flg)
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
        // choose the horizontal axis to resolve on
        if ((ULONG)(pOm->Atd[0].X - pEm->Old_x2 + Wx) > (ULONG)(Wx << 1))
        {
            // was outside on X last frame
            Wx++;
            Dd = pEm->Atd[0].X - pEm->Old_x2;
            if (Flg)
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
        else if ((ULONG)(pOm->Atd[0].Z - pEm->Old_z2 + Wz) > (ULONG)(Wz << 1))
        {
            Wz++;
            Dd = pEm->Atd[0].Z - pEm->Old_z2;
            if (Flg)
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
                if (Flg)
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
                if (Flg)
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
    LONG a;    // pOm2 X minus pOm X
    LONG b;    // pOm2 Z minus pOm Z
    LONG c;    // combined half-width of both objects
    LONG d;    // combined half-depth of both objects
    LONG e;    // pOm2 Y minus pOm Y
    LONG f;    // combined half-height of both objects
    LONG e2;    // same Y difference at the previous-frame heights
    ULONG Flg;    // 1 while the objects overlap vertically this frame
    ULONG Flg_old;    // 1 when the vertical overlap began this frame
    LONG Bak;    // pOm2 position before the horizontal push

    if (((pOm->Be_flg | pOm2->Be_flg) & 0x40) != 0)
    {
        return 0;
    }
    if ((pOm->Be_flg & pOm2->Be_flg & 0x200000) != 0)
    {
        return 0;
    }

    a = pOm2->Atd[0].X - pOm->Atd[0].X;
    b = pOm2->Atd[0].Z - pOm->Atd[0].Z;
    c = pOm->Atd[0].W + pOm2->Atd[0].W;
    d = pOm->Atd[0].D + pOm2->Atd[0].D;
    if ((ULONG)(a + c) > (ULONG)(c * 2))
    {
        return 0;
    }
    if ((ULONG)(b + d) > (ULONG)(d * 2))
    {
        return 0;
    }

    e = pOm2->Atd[0].Y - pOm->Atd[0].Y;
    f = pOm->Atd[0].At_h + pOm2->Atd[0].At_h;
    Flg = (ULONG)(e + f) <= (ULONG)(f * 2);
    if (!Flg)
    {
        return 0;
    }

    e2 = (pOm2->Old_y + pOm2->Atd[0].Ofs_y) - (pOm->Old_y + pOm->Atd[0].Ofs_y);

    Flg_old = (ULONG)(e2 + f) <= (ULONG)(f * 2);
    Flg_old = (Flg_old ^ Flg) & Flg;
    if (Flg_old != 0)
    {
        // landed on / hit from below
        pOm2->Pos_y = pOm->Pos_y + pOm->Atd[0].Ofs_y - pOm2->Atd[0].Ofs_y + (e < 0 ? -1 - f : 1 + f);
    }
    else
    {
        // already overlapping vertically: push horizontally on the shallower axis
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
    Oma_ck_om(pOm2, pOm);
}

ULONG Oma_ck_front(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm)
{
    SVECTOR Svec;    // probe point ahead of the enemy along its facing
    LONG X;    // object centre minus enemy position on X, then probe offset
    LONG Z;    // same on Z
    LONG Ax;    // absolute X distance between the centres
    LONG Az;    // absolute Z distance between the centres
    LONG W;    // object half-width, less the 0x80 margin
    LONG D;    // object half-depth, less the 0x80 margin

    Svec.vx = (SHORT)((pEm->Atd[0].At_w * 0x78) / 100) + 0x80;
    Svec.vz = 0;
    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Svec.vx += pEm->Pos_x;
    Svec.vz += pEm->Pos_z;

    W = pOm->Atd[0].W - 0x80;
    D = pOm->Atd[0].D - 0x80;
    X = pOm->Pos_x - pEm->Pos_x;
    Z = pOm->Pos_z - pEm->Pos_z;
    if (((ULONG)(X + W) > (ULONG)(W * 2)) && ((ULONG)(Z + D) > (ULONG)(D * 2)))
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
    if ((ULONG)(X + W) <= (ULONG)(W << 1))
    {
        return (ULONG)(Z + D) <= (ULONG)(D << 1);
    }
    return 0;
}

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

// read past the end of Down_add_tbl when Id+8 reaches index 24 and above (Id >= 0x18)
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

ULONG Oma_pl_updown_ck(ULONG Id)
{
    SVECTOR Sv;    // step offset from the player, rotated by the facing
    VECTOR Add_pos;    // probe position the step leads to
    register SHORT Cdir_y;    // player facing snapped to the nearest quarter turn
    register OBJ_MODEL_WORK* pOm;    // object being checked as a blocker of the drop
    register OBJ_MODEL_WORK* pOn_om;    // object found under the climb target
    register ENEMY_WORK* pPl;    // the player
    SHORT Hit;    // Sca_ck_hit result at the climb target
    SHORT Hit_dn;    // Sca_ck_hit result at the drop target
    SHORT Bak_y;    // probe height saved while testing at the player's height

    pPl = &G.Player;
    Cdir_y = (pPl->Cdir_y + 0x200) & 0xFC00;

    // climb up
    if (pPl->nFloor < 0x1F)
    {
        Sv.vx = Up_add_tbl[Id];
        Sv.vz = 0;
        Rot_vector(Cdir_y, &Sv, &Sv);
        Add_pos.vx = Sv.vx + pPl->Pos_x;
        Add_pos.vy = pPl->Pos_y - 0x708;
        Add_pos.vz = Sv.vz + pPl->Pos_z;
        Hit = Sca_ck_hit(&Add_pos, 0, 1 << pPl->nFloor, 0x8000);
        pOn_om = Oma_on_check(pPl);
        Hit &= 2;    // keep only bit 1 of the Sca_ck_hit result
        // climb when there is a hit or an object under the player, Sca_get_ground returns a value at or
        // below Add_pos.vy, Ground_in_flg bit 0 is clear and Oma_obj_ck_all finds no object in the way
        if (((Hit != 0) || (pOn_om != NULL)) && ((SHORT)Sca_get_ground(&Add_pos, pPl->Atd[0].At_w, 0x8000, 0) <= Add_pos.vy) && ((Ground_in_flg & 1) == 0) && (Oma_obj_ck_all(&Add_pos, pPl) == 0))
        {
            if (pOn_om != NULL)
            {
                G.Player.pOn_om = pOn_om;
            }
            else
            {
                G.Player.pOn_om = NULL;
            }
            pPl->Routine_1 = 8;
            pPl->Routine_3 = 0;
            pPl->Routine_2 = 0;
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
    Add_pos.vy = Sca_get_ground(&Add_pos, pPl->Atd[0].At_w, (ULONG)pPl->Sc_id << 8, 0);
    if (Ground_in_pos < Add_pos.vy)
    {
        Add_pos.vy = Ground_in_pos;
    }
    Hit_dn = Sca_ck_hit(&Add_pos, 0, 1 << pPl->nFloor, (ULONG)pPl->Sc_id << 8);

    if (Add_pos.vy > pPl->Pos_y)
    {
        Hit_dn &= 4;    // keep only bit 2 of the downward Sca_ck_hit result
        if (Hit_dn != 0 || pPl->pOn_om != NULL)
        {
            for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
            {
                // Be_flg bit 0 must be set and bit 1 clear for the object to block the drop;
                // the object the player stands on is skipped
                if ((pOm->Be_flg & 1) != 0)
                {
                    if ((pOm->Be_flg & 2) == 0)
                    {
                        if (pOm != pPl->pOn_om)
                        {
                            if (Omd_in_check(&Add_pos, pOm, pPl->Atd[0].At_w, 1) != 0)
                            {
                                return 0;
                            }
                            Bak_y = Add_pos.vy;
                            Add_pos.vy = pPl->Pos_y;
                            if (Omd_in_check(&Add_pos, pOm, pPl->Atd[0].At_w, 1) != 0)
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
                pPl->Routine_1 = 8;
                pPl->Routine_2 = 2;
                pPl->Routine_3 = 0;
                return 1;
            }
        }
    }
    return 0;
}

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

ULONG Oma_Spl_updown_ck(ENEMY_WORK* pEm)
{
    SVECTOR Sv;    // step offset from the enemy, rotated by the facing
    VECTOR Add_pos;    // probe position the step leads to
    SHORT Cdir_y;    // enemy facing snapped to the nearest quarter turn
    OBJ_MODEL_WORK* pOm;    // object being checked as a blocker of the drop
    ULONG Hit;    // Sca_ck_hit result at the probe position
    LONG Bak_y;    // probe height saved while testing at the enemy's height

    Cdir_y = (pEm->Cdir_y + 0x200) & 0xFC00;

    // climb up (ids >= 0x10 index Up_add_tbl[Id - 4] instead)
    if (pEm->Id < 0x10)
    {
        Sv.vx = Up_add_Spl_tbl[pEm->Id + 0x10];
    }
    else
    {
        Sv.vx = Up_add_tbl[pEm->Id - 4];
    }
    Sv.vz = 0;
    Rot_vector(Cdir_y, &Sv, &Sv);
    Add_pos.vx = Sv.vx + pEm->Pos_x;
    Add_pos.vy = pEm->Pos_y - 0x708;
    Add_pos.vz = Sv.vz + pEm->Pos_z;

    if ((pEm->Id == 0x0F) || (pEm->Id == 0x45) || (pEm->Id == 0x4F))
    {
        Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 0x800);
    }
    else
    {
        Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 0x1000);
    }

    if (((Hit & 2) != 0) && (pEm->nFloor < 0x1F) && (Add_pos.vy >= (SHORT)Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, (ULONG)pEm->Sc_id << 8, 0)) && ((Ground_in_flg & 1) == 0) && (Oma_obj_ck_all(&Add_pos, pEm) == 0))
    {
        if (((G.Status_flg & STAT_SUB_PLAYER) != 0) && (pEm == G.pEnemy[1]))
        {
            pEm->Routine_1 = 8;
        }
        else if (pEm->Routine_1 == 4)
        {
            pEm->Routine_1 = 0x16;
        }
        else
        {
            pEm->Routine_1 = 0x18;
        }
        pEm->Routine_2 = 0;
        pEm->Routine_3 = 0;
    }
    else
    {
        // jump down (ids >= 0x10 index Down_add_tbl[Id + 8] instead)
        if (pEm->Id < 0x10)
        {
            Sv.vx = Down_add_Spl_tbl[pEm->Id + 0x10];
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
        Add_pos.vy = Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, (ULONG)pEm->Sc_id << 8, 0);

        if ((pEm->Id == 0x0F) || (pEm->Id == 0x45) || (pEm->Id == 0x4F))
        {
            Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 0x800);
        }
        else
        {
            Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 0x1000);
        }

        if (Add_pos.vy <= pEm->Pos_y)
        {
            return 0;
        }
        if ((Hit & 4) == 0)
        {
            return 0;
        }

        for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
        {
            if ((pOm->Be_flg & 1) != 0)
            {
                if ((pOm->Be_flg & 2) == 0)
                {
                    if (pOm != pEm->pOn_om)
                    {
                        if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1) != 0)
                        {
                            return 0;
                        }
                        Bak_y = Add_pos.vy;
                        Add_pos.vy = pEm->Pos_y;
                        if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1) != 0)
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

        if (((G.Status_flg & STAT_SUB_PLAYER) != 0) && (pEm == G.pEnemy[1]))
        {
            pEm->Routine_1 = 8;
        }
        else if (pEm->Routine_1 == 4)
        {
            pEm->Routine_1 = 0x17;
        }
        else
        {
            pEm->Routine_1 = 0x19;
        }
        pEm->Routine_2 = 2;
        pEm->Routine_3 = 0;
    }
    *(SHORT*)pEm->Free = pEm->Cdir_y;
    return 1;

    // every failed check leaves through this single return
Fail:
    return 0;
}

ULONG Oma_front_ck(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm)
{
    SVECTOR Svec;    // probe point ahead of the enemy along its facing
    LONG X;    // object centre minus enemy position on X, then probe offset
    LONG Z;    // same on Z
    LONG Ax;    // absolute X distance between the centres
    LONG Az;    // absolute Z distance between the centres
    LONG W;    // object half-width, less the 0x80 margin
    LONG D;    // object half-depth, less the 0x80 margin

    Svec.vx = (SHORT)((pEm->Atd[0].At_w * 0x87) / 100) + 0x80;
    Svec.vz = 0;
    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Svec.vx += pEm->Pos_x;
    Svec.vz += pEm->Pos_z;

    X = pOm->Pos_x - pEm->Pos_x;
    Z = pOm->Pos_z - pEm->Pos_z;
    W = pOm->Atd[0].W - 0x80;
    D = pOm->Atd[0].D - 0x80;
    if (((ULONG)(X + W) > (ULONG)(W * 2)) && ((ULONG)(Z + D) > (ULONG)(D * 2)))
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
    if ((ULONG)(X + W) <= (ULONG)(W * 2))
    {
        return (ULONG)(Z + D) <= (ULONG)(D * 2);
    }
    return 0;
}

OBJ_MODEL_WORK* Oma_on_check(ENEMY_WORK* pEm)
{
    OBJ_MODEL_WORK* pOm;    // object being tested

    // Be_flg 0x101 means the object is live (bit 0) and climbable (bit 8); the match also needs the
    // same floor, pEm not already standing on it, and the enemy in front of it
    for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
    {
        if (((pOm->Be_flg & 0x101) == 0x101) && (pEm->nFloor == pOm->nFloor) && (pEm->pOn_om != pOm) && (Oma_front_ck(pEm, pOm) != 0))
        {
            return pOm;
        }
    }
    return NULL;
}

VOID Oma_pull(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm)
{
    register LONG X;    // X offset of the object from the enemy's previous-frame box, later reused as scratch
    register LONG Z;    // same on Z
    register LONG W;    // half-width the enemy may overhang the object top by
    register LONG D;    // same on Z
    register LONG X2;    // object X minus enemy box X
    register LONG Z2;    // object Z minus enemy box Z
    register LONG Now_at;    // bit 0 / bit 1: enemy is off the object top on X / Z this frame
    register LONG Old_at;    // same, at the previous-frame position
    register AT_DATA* pOat;    // box of the object the enemy stands on
    register AT_DATA* pOat2;    // box of the neighbouring object under test
    register AT_DATA* pEat;    // the enemy's box
    register OBJ_MODEL_WORK* pOm2;    // neighbouring object under test
    register LONG Bak;    // enemy position saved before a correction, then a scratch coordinate
    __complex__ unsigned long bounds_address;    // __real__ carries a scratch AT_DATA* cast through the
    // identity "x | (x & mask)" no-op idiom used to build pOat2 (e.g. line ~802); __imag__ carries a
    // separate scratch OBJ_MODEL_WORK* cast through the XOR/AND no-op idioms further down in the same
    // loop (e.g. lines ~863-876) -- packing both into one register pair keeps these short-lived,
    // loop-local pointer scratch values live without spilling, instead of allocating two separate locals
    SVECTOR Dead_vec = { 200, 0, 0, 0 };    // never read
    VECTOR Jump_pos;    // unused; reserves this stack slot

    Dead_vec.vx += pEm->Atd[0].At_w;
    if (pEm->Be_flg & 0x40)
    {
        return;
    }
    if (pOm->Be_flg & 2)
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

    // bit0: off the top on X, bit1: off the top on Z (now / last frame)
    Now_at = (ULONG)(X2 + W) > (ULONG)(W << 1);
    if ((ULONG)(Z2 + D) > (ULONG)(D << 1))
    {
        Now_at |= 2;
    }

    X = pEm->Old_x2 + pEm->Atd[0].Ofs_x;
    X = pOat->X - X;
    Z = pEm->Atd[0].Ofs_z;
    Z = pOat->Z - (pEm->Old_z2 + Z);
    Old_at = (ULONG)(X + W) > (ULONG)(W << 1);
    if ((ULONG)(Z + D) > (ULONG)(D << 1))
    {
        Old_at |= 2;
    }

    {
        LONG WW;    // combined half-width of the two objects plus 200
        LONG DD1;    // Z extent of the object top, then scratch
        LONG DD2;    // Z extent of the neighbour
        LONG Flg;    // overlap bits: bit 0 object, bit 1 neighbour
        __complex__ unsigned long width_pair;    // __real__ holds this object's own half-width
        // (pOat->W), __imag__ holds the neighbour's half-width (pOm2->Atd[0].W); both are needed
        // together to form the combined threshold WW a few lines down, so packing them into one
        // register pair keeps them live across the no-op __imag__ |= __imag__ & 3 step without a
        // second scalar temp

        // walked off on X: look for a neighbouring object of the same top height along X
        if (Now_at & 1)
        {
            for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++)
            {
                if (pOm2 == pOm)
                {
                    continue;
                }
                if ((pOm2->Be_flg & 0x101) != 0x101)
                {
                    continue;
                }
                if (pOm2->Be_flg & 2)
                {
                    continue;
                }

                __real__ bounds_address = (ULONG)pOm2->Atd;
                pOat2 = (AT_DATA*)(__real__ bounds_address | (__real__ bounds_address & (ULONG)Z2));
                if (pOat->Y - pOat->At_h != pOm2->Atd[0].Y - pOm2->Atd[0].At_h)
                {
                    continue;
                }

                DD1 = pOat->D + pOm2->Atd[0].D - pEat->W;
                if ((ULONG)(pOm2->Atd[0].Z - pOat->Z + DD1) >= (ULONG)(DD1 << 1))
                {
                    continue;
                }

                DD1 = pOm2->Atd[0].D;
                if ((ULONG)(pOm2->Atd[0].Z - pEat->Z + DD1) > (ULONG)(DD1 << 1))
                {
                    continue;
                }

                DD1 = pOat->X;
                Flg = DD1 - pOm2->Atd[0].X;

                __real__ width_pair = pOat->W;
                __imag__ width_pair = pOm2->Atd[0].W;
                __imag__ width_pair |= __imag__ width_pair & 3;
                WW = __real__ width_pair + __imag__ width_pair + 200;
                if ((ULONG)(pOm2->Atd[0].X - DD1 + WW) > (ULONG)(WW << 1) || (Flg ^= X2) <= 0)
                {
                    continue;
                }

                DD2 = -(pEat->D >> 1);
                DD1 = DD2 + pOat->D;
                DD2 += pOm2->Atd[0].D;

                Flg = (ULONG)(pOat->Z - pEat->Z + DD1) < (ULONG)(DD1 << 1);
                if ((ULONG)(pOm2->Atd[0].Z - pEat->Z + DD2) < (ULONG)(DD2 << 1))
                {
                    Flg |= 2;
                }

                if (Flg == 3)
                {
                    Bak = pEm->Old_z2 + pEat->Ofs_z;
                    Flg = (ULONG)(pOat->Z - Bak + DD1) > (ULONG)(DD1 << 1);
                    if ((ULONG)(pOm2->Atd[0].Z - Bak + DD2) > (ULONG)(DD2 << 1))
                    {
                        Flg |= 2;
                    }

                    if (Flg == 0)
                    {
                        return;
                    }

                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                    return;
                }

                if (Old_at == 0 && (Flg & 1))
                {
                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                    return;
                }

                Now_at = 2;

                if (Flg == 1)
                {
                    __imag__ bounds_address = (ULONG)pOm2;
                    __real__ bounds_address = ((OBJ_MODEL_WORK*)(__imag__ bounds_address | (__imag__ bounds_address & (ULONG)Old_at)))->Atd[0].Z - pEat->Z;
                    Oma_pull_hosei_z(pEm, pOat2, (LONG)__real__ bounds_address, D);
                    return;
                }

                Bak = pEm->Old_z2 + pEat->Ofs_z;
                if ((ULONG)(pOat->Z - Bak + DD1) < (ULONG)(DD1 << 1) && (ULONG)(((OBJ_MODEL_WORK*)(((__imag__ bounds_address = ((ULONG)pOm2 ^ (ULONG)Flg) + 4UL) - 4UL) ^ (ULONG)Flg))->Atd[0].Z - Bak + DD2) < (ULONG)(DD2 << 1))
                {
                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                    return;
                }

                if ((Z2 ^ (pOat->Z - ((OBJ_MODEL_WORK*)(((__imag__ bounds_address = ((ULONG)pOm2 ^ (ULONG)Flg) + 4UL) - 4UL) ^ (ULONG)Flg))->Atd[0].Z)) < 0)
                {
                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                }
            }
        }
    }

    {
        LONG DD;    // combined half-depth of the two objects plus 200
        LONG WW1;    // X extent of the object top, then scratch
        LONG WW2;    // X extent of the neighbour, then scratch
        LONG Flg;    // overlap bits: bit 0 object, bit 1 neighbour
        __complex__ unsigned long width_pair;    // same packing as the X-axis block above: __real__
        // holds this object's own half-depth (pOat->D), __imag__ holds the neighbour's half-depth
        // (pOm2->Atd[0].D); both are combined into DD a few lines down

        // walked off on Z: look for a neighbouring object of the same top height along Z
        if (Now_at & 2)
        {
            for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++)
            {
                if (pOm2 == pOm)
                {
                    continue;
                }
                if ((pOm2->Be_flg & 0x101) != 0x101)
                {
                    continue;
                }
                if (pOm2->Be_flg & 2)
                {
                    continue;
                }

                __real__ bounds_address = (ULONG)pOm2->Atd;
                pOat2 = (AT_DATA*)(__real__ bounds_address | (__real__ bounds_address & (ULONG)pEat));
                if (pOat->Y - pOat->At_h != pOm2->Atd[0].Y - pOm2->Atd[0].At_h)
                {
                    continue;
                }

                WW1 = pOat->W + pOm2->Atd[0].W - pEat->W;
                if ((ULONG)(pOm2->Atd[0].X - pOat->X + WW1) >= (ULONG)(WW1 << 1))
                {
                    continue;
                }

                WW1 = pOm2->Atd[0].W;
                if ((ULONG)(pOm2->Atd[0].X - pEat->X + WW1) > (ULONG)(WW1 << 1))
                {
                    continue;
                }

                WW2 = pOat->Z;
                Flg = WW2 - pOm2->Atd[0].Z;

                __real__ width_pair = pOat->D;
                __imag__ width_pair = pOm2->Atd[0].D;
                __imag__ width_pair |= __imag__ width_pair & 3;
                DD = __real__ width_pair + __imag__ width_pair + 200;
                if ((ULONG)(pOm2->Atd[0].Z - WW2 + DD) > (ULONG)(DD << 1) || (Flg ^= Z2) <= 0)
                {
                    continue;
                }

                WW2 = -(pEat->W >> 1);
                WW1 = WW2 + pOat->W;
                WW2 += pOm2->Atd[0].W;

                Flg = (ULONG)(pOat->X - pEat->X + WW1) < (ULONG)(WW1 << 1);
                if ((ULONG)(pOm2->Atd[0].X - pEat->X + WW2) < (ULONG)(WW2 << 1))
                {
                    Flg |= 2;
                }

                if (Flg == 3)
                {
                    X = pEm->Old_x2 + pEat->Ofs_x;
                    Flg = (ULONG)(pOat->X - X + WW1) < (ULONG)(WW1 << 1);
                    if ((ULONG)(pOm2->Atd[0].X - X + WW2) < (ULONG)(WW2 << 1))
                    {
                        Flg |= 2;
                    }

                    if (Flg == 3)
                    {
                        return;
                    }

                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                    return;
                }

                Now_at = 1;

                if (Old_at == 0 && (Flg & 1))
                {
                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                    return;
                }

                if (Flg == 1)
                {
                    __imag__ bounds_address = (ULONG)pOm2;
                    Oma_pull_hosei_x(pEm, pOat2, ((OBJ_MODEL_WORK*)(__imag__ bounds_address | (__imag__ bounds_address & (ULONG)X2)))->Atd[0].X - pEat->X, W);
                    return;
                }

                X = pEm->Old_x2 + pEat->Ofs_x;
                if ((ULONG)(pOat->X - X + WW1) < (ULONG)(WW1 << 1) && (ULONG)(((OBJ_MODEL_WORK*)(((__imag__ bounds_address = ((ULONG)pOm2 ^ (ULONG)Flg) + 4UL) - 4UL) ^ (ULONG)Flg))->Atd[0].X - X + WW2) < (ULONG)(WW2 << 1))
                {
                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                    return;
                }
                if ((X2 ^ (pOat->X - ((OBJ_MODEL_WORK*)(((__imag__ bounds_address = ((ULONG)pOm2 ^ (ULONG)Flg) + 4UL) - 4UL) ^ (ULONG)Flg))->Atd[0].X)) < 0)
                {
                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                }
            }
        }
    }

    // just stepped off an edge: pull back onto the top
    Now_at &= Old_at ^ Now_at;

    if (Now_at & 1)
    {
        Bak = pEm->Pos_x;
        pEm->Pos_x = pOat->X - pEat->Ofs_x + (X2 < 0 ? W : -W);
        pEat->X += pEm->Pos_x - Bak;
    }
    if (Now_at & 2)
    {
        Bak = pEm->Pos_z;
        pEm->Pos_z = pOat->Z - pEat->Ofs_z + (Z2 < 0 ? D : -D);
        pEat->Z += pEm->Pos_z - Bak;
    }
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

VOID Oma_pull_hosei_x(ENEMY_WORK* pEm, AT_DATA* pOat, LONG X2, LONG W)
{
    LONG Bak;    // enemy Pos_x before the correction
    AT_DATA* pEat;    // the enemy's box

    pEat = pEm->Atd;
    Bak = pEm->Pos_x;
    // Pos_x is set so that Pos_x + Ofs_x lies W from pOat->X: on the +X side when X2 (pOat->X minus
    // the hit-box X) is negative, otherwise on the -X side
    pEm->Pos_x = (pOat->X - pEat->Ofs_x) + ((X2 < 0) ? W : -W);
    pEat->X += pEm->Pos_x - Bak;
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

VOID Oma_pull_hosei_z(ENEMY_WORK* pEm, AT_DATA* pOat, LONG Z2, LONG D)
{
    LONG Bak;    // enemy Pos_z before the correction
    LONG Z;    // object Z minus the enemy's Z offset
    AT_DATA* pEat;    // the enemy's box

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
    OBJ_MODEL_WORK* pOm2;    // object being tested as a support
    LONG W;    // half-width the enemy may overhang by
    LONG D;    // same on Z
    LONG Flg;    // bit 0 / bit 1: enemy is off the object top on X / Z

    for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++)
    {
        if ((pOm2->Be_flg & 0x101) == 0x101)
        {
            if (((pOm2->Be_flg & 2) == 0) && (pEm->Pos_y == pOm2->Atd[0].Y - pOm2->Atd[0].At_h))
            {
                D = -(LONG)(pEat->W >> 1);
                W = D + pOm2->Atd[0].W;
                D += pOm2->Atd[0].D;
                Flg = (ULONG)((pOm2->Atd[0].X - pEat->X) + W) > (ULONG)(W * 2);
                if ((ULONG)((pOm2->Atd[0].Z - pEat->Z) + D) > (ULONG)(D * 2))
                {
                    Flg |= 2;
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
    LONG X;    // object X minus enemy X, then the signed push on X
    LONG Z;    // same on Z
    LONG W;    // combined half-width on X
    LONG D;    // combined half-depth on Z
    LONG Flg;    // bit 0 / bit 1: enemy is outside the object on X / Z
    ULONG Spd_x;    // push distance on X, limited to the remaining overlap
    ULONG Over;    // how far the enemy still overlaps the object on the axis

    if ((pEm->Be_flg & 0x40) != 0)
    {
        return;
    }
    if ((pOm->Be_flg & 2) != 0)
    {
        return;
    }

    X = pOm->Atd[0].X - pEm->Atd[0].X;
    Z = pOm->Atd[0].Z - pEm->Atd[0].Z;
    // D keeps the half width of pEm, then the W and D box sizes of pOm are added onto it in place
    D = -(LONG)(pEm->Atd[0].W >> 1);
    W = D + pOm->Atd[0].W;
    D += pOm->Atd[0].D;
    Flg = (ULONG)(X + W) > (ULONG)(W * 2);
    if ((ULONG)(Z + D) > (ULONG)(D * 2))
    {
        Flg |= 2;
    }
    if (Flg == 0)
    {
        return;
    }

    // the signed step goes back into X (Z)
    if ((Flg & 1) != 0)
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
    if ((Flg & 2) != 0)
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
    LONG a;    // object half-width plus R
    LONG b;    // object half-depth plus R
    LONG c;    // object half-height less 1
    LONG dx;    // point X minus object X
    LONG dz;    // point Z minus object Z
    LONG dy;    // point Y minus object Y

    dx = pVec->vx - pOm->Atd[0].X;
    dz = pVec->vz - pOm->Atd[0].Z;
    a = (ULONG)pOm->Atd[0].W + R;
    b = (ULONG)pOm->Atd[0].D + R;
    if ((ULONG)(dx + a) > (ULONG)(a * 2) || (ULONG)(dz + b) > (ULONG)(b * 2))
    {
        return 0;
    }
    if (Flg == 0)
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
    ENEMY_WORK* pEm2;    // enemy being tested against pEm
    ENEMY_WORK** ppEm;    // cursor over the enemy pointer list

    if ((pEm->Be_flg & 2) != 0)
    {
        return 0;
    }
    // walk the live enemy pointer list G.pEnemy up to G.ppEnemy_end
    for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++)
    {
        pEm2 = *ppEm;
        if ((pEm != pEm2) && ((pEm2->Be_flg & 1) != 0) && (Oba_ck_only(pPos, pEm, pEm2) != 0))
        {
            return 1;
        }
    }
    return 0;
}

OBJ_MODEL_WORK* Oma_hit_ck_all(VECTOR* pV, ENEMY_WORK* pEm)
{
    ULONG W;    // object half-width plus the enemy radius
    ULONG H;    // combined half-height
    ULONG D;    // object half-depth plus the enemy radius
    ULONG R;    // enemy radius
    ULONG X;    // object X
    ULONG Z;    // object Z minus point Z
    OBJ_MODEL_WORK* pOm;    // object being tested
    LONG dy;    // object X minus point Y (see below)
    LONG dx;    // object X minus point X
    AT_DATA* pEat;    // the enemy's box

    if ((pEm->Be_flg & 0x40) != 0)
    {
        return NULL;
    }

    pEat = pEm->Atd;
    R = pEat->W;
    for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
    {
        if ((pOm->Be_flg & 2) != 0)
        {
            continue;
        }
        // compares the object's X (not Y) against pV->vy
        X = pOm->Atd[0].X;
        dy = X - pV->vy;
        H = (ULONG)pEat->At_h + pOm->Atd[0].At_h;
        if ((dy + H) >= (ULONG)(H * 2))
        {
            continue;
        }
        dx = X - pV->vx;
        Z = pOm->Atd[0].Z - pV->vz;
        W = R + pOm->Atd[0].W;
        D = R + pOm->Atd[0].D;
        if (((ULONG)(dx + W) < (ULONG)(W * 2)) && ((ULONG)(Z + D) < (ULONG)(D * 2)))
        {
            return pOm;
        }
    }
    return NULL;
}

VOID Om_Jump_ck(ENEMY_WORK* pEm)
{
    volatile INT Rsv_lo[4];    // unused frame padding; never read
    SVECTOR Jump_vec = { 200, 0, 0, 0 };    // computed but never read
    volatile INT Rsv_hi[4];    // unused frame padding; never read

    (VOID)Jump_vec;
}
