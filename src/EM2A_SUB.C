/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2A_SUB.C
 */

// head 0 blend entries: Point, Per (ONE = Parts0_no only, 0 = Parts1_no only)
static JH_TBL Ty_jh0_tbl[34] =
{
    { 0, ONE },     // 0 //
    { 1, ONE },     // 1 //
    { 2, ONE },     // 2 //
    { 3, ONE },     // 3 //
    { 4, ONE },     // 4 //
    { 5, ONE },     // 5 //
    { 6, ONE },     // 6 //
    { 7, ONE },     // 7 //
    { 8, ONE },     // 8 //
    { 9, ONE },     // 9 //
    { 10, ONE },    // 10 //
    { 11, ONE },    // 11 //
    { 12, ONE },    // 12 //
    { 13, ONE },    // 13 //
    { 28, ONE },    // 14 //
    { 29, ONE },    // 15 //
    { 36, ONE },    // 16 //
    { 37, ONE },    // 17 //
    { 40, ONE },    // 18 //
    { 41, ONE },    // 19 //
    { 46, ONE },    // 20 //
    { 47, ONE },    // 21 //
    { 50, ONE },    // 22 //
    { 55, ONE },    // 23 //
    { 84, ONE },    // 24 //
    { 85, ONE },    // 25 //
    { 86, ONE },    // 26 //
    { 87, ONE },    // 27 //
    { 88, ONE },    // 28 //
    { 89, ONE },    // 29 //
    { 90, ONE },    // 30 //
    { 91, ONE },    // 31 //
    { 24, ONE },    // 32 //
    { 42, ONE }     // 33 //
};
// head 0 blends parts 0 and 1
static JH_HEAD Ty_jh0_head[1] =
{
    {
        0,                     // Parts0_no
        1,                     // Parts1_no
        34,                    // Vn_num
        0,                     // p0Vec
        0,                     // p0Nor
        0,                     // p0Ovec
        0,                     // p0Onor
        { 0, 0, 0, 0 },        // Parts0_off
        0,                     // p1Vec
        0,                     // p1Nor
        0,                     // p1Ovec
        0,                     // p1Onor
        { 26, -42, 335, 0 },   // Parts1_off
        Ty_jh0_tbl             // pJh
    }
};
// head 1 blend entries
static JH_TBL Ty_jh1_tbl[38] =
{
    { 21, ONE },    // 0 //
    { 22, ONE },    // 1 //
    { 23, ONE },    // 2 //
    { 31, ONE },    // 3 //
    { 34, ONE },    // 4 //
    { 48, ONE },    // 5 //
    { 54, ONE },    // 6 //
    { 74, ONE },    // 7 //
    { 75, ONE },    // 8 //
    { 76, ONE },    // 9 //
    { 65, 2048 },   // 10 //
    { 66, 2048 },   // 11 //
    { 67, 2048 },   // 12 //
    { 68, 2048 },   // 13 //
    { 69, 2048 },   // 14 //
    { 70, 2048 },   // 15 //
    { 71, 2048 },   // 16 //
    { 72, 0 },      // 17 //
    { 73, 0 },      // 18 //
    { 77, 0 },      // 19 //
    { 14, 0 },      // 20 //
    { 17, 0 },      // 21 //
    { 19, 0 },      // 22 //
    { 32, 0 },      // 23 //
    { 38, 0 },      // 24 //
    { 49, 0 },      // 25 //
    { 53, 0 },      // 26 //
    { 92, 0 },      // 27 //
    { 93, 0 },      // 28 //
    { 94, 0 },      // 29 //
    { 95, 0 },      // 30 //
    { 96, 0 },      // 31 //
    { 97, 0 },      // 32 //
    { 98, 0 },      // 33 //
    { 99, 0 },      // 34 //
    { 100, 0 },     // 35 //
    { 101, 0 },     // 36 //
    { 102, 0 }      // 37 //
};
// head 1 blends parts 1 and 2
static JH_HEAD Ty_jh1_head[1] =
{
    {
        1,                      // Parts0_no
        2,                      // Parts1_no
        38,                     // Vn_num
        0,                      // p0Vec
        0,                      // p0Nor
        0,                      // p0Ovec
        0,                      // p0Onor
        { 26, -42, 335, 0 },    // Parts0_off
        0,                      // p1Vec
        0,                      // p1Nor
        0,                      // p1Ovec
        0,                      // p1Onor
        { 17, -994, 315, 0 },   // Parts1_off
        Ty_jh1_tbl              // pJh
    }
};
// head 2 blend entries
static JH_TBL Ty_jh2_tbl[38] =
{
    { 25, ONE },    // 0 //
    { 26, ONE },    // 1 //
    { 27, ONE },    // 2 //
    { 30, ONE },    // 3 //
    { 35, ONE },    // 4 //
    { 45, ONE },    // 5 //
    { 51, ONE },    // 6 //
    { 78, ONE },    // 7 //
    { 79, ONE },    // 8 //
    { 80, ONE },    // 9 //
    { 58, 2048 },   // 10 //
    { 59, 2048 },   // 11 //
    { 60, 2048 },   // 12 //
    { 61, 2048 },   // 13 //
    { 62, 2048 },   // 14 //
    { 63, 2048 },   // 15 //
    { 64, 2048 },   // 16 //
    { 16, 0 },      // 17 //
    { 18, 0 },      // 18 //
    { 20, 0 },      // 19 //
    { 33, 0 },      // 20 //
    { 39, 0 },      // 21 //
    { 44, 0 },      // 22 //
    { 52, 0 },      // 23 //
    { 81, 0 },      // 24 //
    { 82, 0 },      // 25 //
    { 83, 0 },      // 26 //
    { 103, 0 },     // 27 //
    { 104, 0 },     // 28 //
    { 105, 0 },     // 29 //
    { 106, 0 },     // 30 //
    { 107, 0 },     // 31 //
    { 108, 0 },     // 32 //
    { 109, 0 },     // 33 //
    { 110, 0 },     // 34 //
    { 111, 0 },     // 35 //
    { 112, 0 },     // 36 //
    { 113, 0 }      // 37 //
};
// head 2 blends parts 4 and 5
static JH_HEAD Ty_jh2_head[1] =
{
    {
        4,                       // Parts0_no
        5,                       // Parts1_no
        38,                      // Vn_num
        0,                       // p0Vec
        0,                       // p0Nor
        0,                       // p0Ovec
        0,                       // p0Onor
        { 26, -42, -335, 0 },    // Parts0_off
        0,                       // p1Vec
        0,                       // p1Nor
        0,                       // p1Ovec
        0,                       // p1Onor
        { 17, -994, -315, 0 },   // Parts1_off
        Ty_jh2_tbl               // pJh
    }
};
// head 3 blend entries
static JH_TBL Ty_jh3_tbl[2] =
{
    { 56, 2048 }, { 57, 2048 }
};
// head 3 blends parts 1 and 4
static JH_HEAD Ty_jh3_head[1] =
{
    {
        1,                      // Parts0_no
        4,                      // Parts1_no
        2,                      // Vn_num
        0,                      // p0Vec
        0,                      // p0Nor
        0,                      // p0Ovec
        0,                      // p0Onor
        { 26, -42, 335, 0 },    // Parts0_off
        0,                      // p1Vec
        0,                      // p1Nor
        0,                      // p1Ovec
        0,                      // p1Onor
        { 26, -42, -335, 0 },   // Parts1_off
        Ty_jh3_tbl              // pJh
    }
};
// head 4 blend entries
static JH_TBL Ty_jh4_tbl[2] =
{
    { 15, 2048 }, { 43, 2048 }
};
// head 4 blends parts 2 and 5
static JH_HEAD Ty_jh4_head[1] =
{
    {
        2,                       // Parts0_no
        5,                       // Parts1_no
        2,                       // Vn_num
        0,                       // p0Vec
        0,                       // p0Nor
        0,                       // p0Ovec
        0,                       // p0Onor
        { 17, -994, 315, 0 },    // Parts0_off
        0,                       // p1Vec
        0,                       // p1Nor
        0,                       // p1Ovec
        0,                       // p1Onor
        { 17, -994, -315, 0 },   // Parts1_off
        Ty_jh4_tbl               // pJh
    }
};
// blood effect points, 18 per facing half
static DM_ESP Blood_tbl[36] =
{
    { 200, 400, -200, 16384, 0 },      // 0 //
    { 200, 600, 300, 16384, 0 },       // 1 //
    { 200, 900, 0, 16384, 0 },         // 2 //
    { 200, 700, -100, 16384, 0 },      // 3 //
    { 200, 1100, 500, 16384, 0 },      // 4 //
    { 200, 1100, -300, 16384, 0 },     // 5 //
    { 200, 100, 200, 16384, 8 },       // 6 //
    { 200, 200, -100, 16384, 0 },      // 7 //
    { 200, 0, 100, 16384, 8 },         // 8 //
    { 200, 0, 100, 16384, 0 },         // 9 //
    { 200, -100, 400, 16000, 8 },      // 10 //
    { 300, 200, 100, 16405, 11 },      // 11 //
    { 200, -300, 200, 16384, 8 },      // 12 //
    { 200, -300, -100, 16384, 8 },     // 13 //
    { 200, -200, -300, 16384, 8 },     // 14 //
    { 200, 0, -100, 16384, 8 },        // 15 //
    { 100, 200, 200, 16000, 13 },      // 16 //
    { 300, -58, -59, 16406, 9 },       // 17 //
    { -300, 500, 200, 18500, 0 },      // 18 //
    { -300, 700, -200, 18500, 0 },     // 19 //
    { -300, 900, 0, 18500, 0 },        // 20 //
    { -300, 1100, -400, 18500, 0 },    // 21 //
    { -300, 600, -500, 18500, 0 },     // 22 //
    { -300, 1100, 400, 18500, 0 },     // 23 //
    { -300, -200, -100, 18500, 8 },    // 24 //
    { -300, 0, 200, 18500, 8 },        // 25 //
    { -300, 100, -100, 18500, 8 },     // 26 //
    { -300, -100, 100, 18500, 0 },     // 27 //
    { -300, 100, -300, 18500, 0 },     // 28 //
    { -300, 300, 0, 18500, 0 },        // 29 //
    { -200, -300, 200, 18300, 8 },     // 30 //
    { -150, -200, -100, 18300, 8 },    // 31 //
    { -200, 0, -200, 18300, 8 },       // 32 //
    { -120, -200, 300, 18500, 8 },     // 33 //
    { -100, 300, -100, 18500, 10 },    // 34 //
    { -150, -100, -100, 18300, 9 }     // 35 //
};
// flame effect points; Dir_y is passed as the effect magnitude
static DM_ESP Flame_tbl[7] =
{
    { 330, 100, 200, 6834, 8 },       // 0 //
    { 290, -300, -300, 5734, 8 },     // 1 //
    { 300, 0, 0, 6476, 2 },           // 2 //
    { -400, 0, 0, 6476, 2 },          // 3 //
    { -300, -400, 0, 6476, 6 },       // 4 //
    { 300, -100, 0, 6476, 5 },        // 5 //
    { 100, 100, 0, 5256, 13 }         // 6 //
};
// spark effect points, one per Dm_eff_spark call
static DM_ESP2 Spark_tbl[24] =
{
    { 0, 0, 0, 0, 0, 2 },             // 0 //
    { 0, 0, 0, 0, 0, 2 },             // 1 //
    { -500, 0, 0, 0, 0, 0 },          // 2 //
    { 0, 0, 0, 0, 0, 2 },             // 3 //
    { 300, 0, 0, 0, 0, 0 },           // 4 //
    { 0, 0, 0, 0, 0, 2 },             // 5 //
    { -500, 100, 0, 0, 5, 0 },        // 6 //
    { 0, 0, 0, 0, 0, 2 },             // 7 //
    { -400, -500, 100, 0, 7, 0 },     // 8 //
    { 0, 0, 0, 0, 0, 2 },             // 9 //
    { 0, 0, 0, 0, 0, 2 },             // 10 //
    { 350, -400, 100, 0, 8, 0 },      // 11 //
    { 0, 0, 0, 0, 0, 2 },             // 12 //
    { 0, 0, 0, 0, 0, 2 },             // 13 //
    { 0, 0, -100, 0, 10, 0 },         // 14 //
    { 0, 0, 0, 0, 0, 2 },             // 15 //
    { 0, 0, 0, 0, 0, 2 },             // 16 //
    { 0, 0, 0, 0, 0, 2 },             // 17 //
    { 0, 0, 0, 0, 0, 2 },             // 18 //
    { 0, 0, 0, 0, 0, 2 },             // 19 //
    { 300, -200, 0, 0, 3, 0 },        // 20 //
    { 0, 0, 0, 0, 0, 2 },             // 21 //
    { 350, 500, 100, 0, 4, 0 },       // 22 //
    { 0, 0, 0, 0, 0, 2 }              // 23 //
};

static ULONG Ty_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top)
{
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Ty_jh0_head, Mem_top);
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Ty_jh1_head, Mem_top);
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Ty_jh2_head, Mem_top);
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Ty_jh3_head, Mem_top);
    return Jh_set(pEm, pEm->pSin_parts_ptr, Ty_jh4_head, Mem_top);
}

static VOID Ty_Jh_move(ENEMY_WORK* pEm)
{
    VSync(1);
    MulJh(pEm, pEm->pSin_parts_ptr, Ty_jh0_head);
    MulJh(pEm, pEm->pSin_parts_ptr, Ty_jh1_head);
    MulJh(pEm, pEm->pSin_parts_ptr, Ty_jh2_head);
    MulJh(pEm, pEm->pSin_parts_ptr, Ty_jh3_head);
    MulJh(pEm, pEm->pSin_parts_ptr, Ty_jh4_head);
    VSync(1);

    Jh_sort(pEm, pEm->pSin_parts_ptr);
}

static ULONG Em2a_Att_ck(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register ULONG Dis;    // XZ distance from the player to the part

#ifndef LOCALE_JA_JP
    if (G.Player.Life < 0)
    {
        return 0;
    }
#endif
    Dis = SquareRoot0((G.Player.Pos_x - pParts[Parts_no].Workm.t[0]) * (G.Player.Pos_x - pParts[Parts_no].Workm.t[0]) + (G.Player.Pos_z - pParts[Parts_no].Workm.t[2]) * (G.Player.Pos_z - pParts[Parts_no].Workm.t[2]));
    EF(pEm)->Pold_x = pParts[Parts_no].Workm.t[0];
    EF(pEm)->Pold_z = pParts[Parts_no].Workm.t[2];
    if (pEm->Move_cnt >= Start && pEm->Move_cnt <= End)
    {
        if (!pEm->Timer0 && Dis <= At_dis)
        {
            pEm->Timer0 = 1;
            return 1;
        }
    }
    return 0;
}

static ULONG Att_ck2(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis, ULONG At_w)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register ULONG Dis;      // reach limit compared with L_pl
    register LONG Dir0;      // arc start direction
    register LONG Dir1;      // arc width
    register LONG Dir2;      // swap scratch, then direction to the player
    register SHORT Old_x;    // part x at the previous call
    register SHORT Old_z;    // part z at the previous call

#ifndef LOCALE_JA_JP
    if (G.Player.Life < 0)
    {
        return 0;
    }
#endif
    Old_x = EF(pEm)->Pold_x;
    Old_z = EF(pEm)->Pold_z;
    EF(pEm)->Pold_x = pParts[Parts_no].Workm.t[0];
    EF(pEm)->Pold_z = pParts[Parts_no].Workm.t[2];
    if (pEm->Move_cnt < Start || pEm->Move_cnt > End)
    {
        return 0;
    }

    Dis = SquareRoot0((pEm->Pos_x - pParts[Parts_no].Workm.t[0]) * (pEm->Pos_x - pParts[Parts_no].Workm.t[0]) + (pEm->Pos_z - pParts[Parts_no].Workm.t[2]) * (pEm->Pos_z - pParts[Parts_no].Workm.t[2]));
    Dis += SquareRoot0((pEm->Pos_x - Old_x) * (pEm->Pos_x - Old_x) + (pEm->Pos_z - Old_z) * (pEm->Pos_z - Old_z)) - -(At_w + 500);    // - -(...) keeps At_w + 500 one operand
    Dis /= 2;

    if (!pEm->Timer0 && pEm->L_pl < Dis)
    {
        Dir0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, Old_x, Old_z);
        Dir1 = Direction_ck(pEm->Pos_x, pEm->Pos_z, pParts[Parts_no].Workm.t[0], pParts[Parts_no].Workm.t[2]);

        if (Dir1 < Dir0)
        {
            Dir2 = Dir0;
            Dir0 = Dir1;
            Dir1 = Dir2;
        }

        Dir1 = (Dir1 - Dir0) & ANGLE_MASK;
        if (Dir1 >= ANGLE_180)
        {
            Dir0 = Dir1 + Dir0 - ANGLE_360;
            Dir1 = ANGLE_360 - Dir1;
        }
        Dir0 -= At_dis;
        Dir1 += At_dis * 2;

        Dir2 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
        Dir2 = (Dir2 - Dir0) & ANGLE_MASK;

        if (Dir2 > 0 && Dir2 < Dir1)
        {
            pEm->Timer0 = 1;
            return 1;
        }
    }
    return 0;
}

static VOID Em2a_add_dm(ULONG Att)
{
    register LONG Pl_life;    // Pl_life_down result; bit 1 set on a death

    Pl_life = Pl_life_down(Att, 0);

    if (Pl_life & 2)
    {
        *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_DIE, PL_R1_DIE, RNO_INIT);
    }
}

static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2)
{
    register LONG Ck;    // bit word before the shift; its sign bit is the result

    if (*pBuf > 32 || !--*pBuf)
    {
        *pBuf = N;
        *pBuf2 = 0x80000000 >> (Rnd() % N);
    }
    Ck = *pBuf2;
    *pBuf2 <<= 1;
    return Ck < 0;
}

static LONG Get_dir_pl(ENEMY_WORK* pEm)
{
    register SHORT Dir;    // to the player, relative to the facing

    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
    Dir = (Dir - pEm->Cdir_y) & ANGLE_MASK;
    if (Dir > ANGLE_180)
    {
        Dir |= 0xF000;
    }

    return Dir;
}

static LONG Pl_dm_set_normal(ENEMY_WORK* pEm)
{
    register ENEMY_WORK* pPl = (ENEMY_WORK*)&G.Player;    // player as ENEMY_WORK

    *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_DAMAGE, PL_R1_DM_FLINCH_0, RNO_INIT);

    G.Player.Routine_1 += Cdir_ck(pPl, pEm);
    G.Player.pEnemy_ptr = (ULONG*)pEm;
}

static LONG Pl_dm_set(ENEMY_WORK* pEm, SVECTOR* pSv, ULONG Parts_no)
{
    register PARTS_W* pParts = &pEm->pSin_parts_ptr[Parts_no];    // hit part
    register ENEMY_WORK* pPl = (ENEMY_WORK*)&G.Player;            // player as ENEMY_WORK
    register SHORT Dir;                                           // from the hit point to the player's old position

    *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, EM2A_PLDM_KNOCKBACK, RNO_INIT);

    Dir = Direction_ck(pSv->vx, pSv->vz, G.Player.Old_x, G.Player.Old_z);

    if (((Dir - G.Player.Cdir_y + ANGLE_90) & ANGLE_MASK) < ANGLE_180)
    {
        Goto01(pPl, pEm->Cdir_y, ANGLE_45);
        pSv->vx = G.Player.Pos_x + (pParts->Workm.t[0] - pSv->vx);

        pSv->vz = G.Player.Pos_z + (pParts->Workm.t[2] - pSv->vz);

        G.Player.Routine_1++;
    }
    else
    {
        Goto01(pPl, pEm->Cdir_y - ANGLE_180, ANGLE_45);
        pSv->vx = G.Player.Pos_x - (pParts->Workm.t[0] - pSv->vx);

        pSv->vz = G.Player.Pos_z - (pParts->Workm.t[2] - pSv->vz);
    }

    pPl->pEnemy_ptr = (ULONG*)pEm;
    pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
}

static ULONG Dm_eff(ENEMY_WORK* pEm)
{
    EF(pEm)->Dm_eff_rtn = 0;
    switch (EF(pEm)->Dm_wep)
    {
    case ITEM_01:
    case ITEM_12:
    case ITEM_17:
    case ITEM_19:
        break;

    case ITEM_02: case ITEM_03: case ITEM_04:
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), ONE, 3);
        break;
    case ITEM_05: case ITEM_06:
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x1600, 3);
        break;
    case ITEM_07:
        Dm_eff_blood(pEm, 4, 0, ESP_TYPE(6, 0), 0x1500, 3);
        Dm_eff_blood(pEm, 2, 0, ESP_TYPE(6, 0), 0x1400, 2);
        break;
    case ITEM_08:
        Dm_eff_blood(pEm, 4, 0, ESP_TYPE(6, 0), 0x1500, 3);
        Dm_eff_blood(pEm, 4, 0, ESP_TYPE(6, 0), 0x1400, 2);
        break;
    case ITEM_09:
        Dm_eff_blood(pEm, 5, 5, ESP_TYPE(4, 0), ONE, 3);
        break;
    case ITEM_10:
        Dm_eff_flame(pEm);
        break;
    case ITEM_11:
        Dm_eff_blood(pEm, 5, 4, ESP_TYPE(1, 1), 0x1500, 3);
        break;

    case ITEM_13:
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), ONE, 3);
        break;
    case ITEM_14:
        Dm_eff_spark(pEm);
        break;

    case ITEM_16:
        Dm_eff_blood(pEm, 5, 5, ESP_TYPE(4, 0), 0x1600, 3);
        break;

    case ITEM_15: case ITEM_18:
        Dm_eff_0f(pEm);
    }
}

static VOID Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Atr)
{
    register DM_ESP* pEsp;
    SVECTOR Svec;             // unused; reserves a stack slot
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register ULONG Ofs;       // first Blood_tbl index of the range
    register ULONG Mask;      // entries in the range
    register ULONG i;         // chosen Blood_tbl index
    register MATRIX* pMat;    // world matrix of the entry's part

    Ofs = 0;
    Mask = 36;

    if (Atr & 2)
    {
        if (Cdir_ck(pEm, &G.Player))
        {
            Ofs = 18;
        }
        Mask = 18;
    }

    if (Atr & 1)
    {
        Ofs += (pEm->Damage_no % 3) * 6;
        Mask = 6;
    }

    while (No-- > 0)
    {
        i = Ofs + Rnd() % Mask;

        pEsp = &Blood_tbl[i];
        pMat = &pParts[pEsp->Parts].Workm;

        EspCallT(Id, Type, Zoom, pEm->Cdir_y + pEsp->Dir_y, pMat, pEsp);
    }
}

static VOID Dm_eff_0f(ENEMY_WORK* pEm)
{
    switch (EF(pEm)->Dm_eff_rtn)
    {
    case 0:
        EF(pEm)->Damage_no = pEm->Damage_no;
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), ONE, 3);
        EF(pEm)->Dm_eff_func = Dm_eff_0f;
        EF(pEm)->Dm_eff_rtn++;
        return;

    case 4: case 7: case 10:
        EF(pEm)->Damage_old = pEm->Damage_no;
        pEm->Damage_no = EF(pEm)->Damage_no;
        if (G.Key & KEY_AIM_FIRE)
        {
            Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), ONE, 3);
        }
        pEm->Damage_no = EF(pEm)->Damage_old;
        if (EF(pEm)->Dm_eff_rtn == 10)
        {
            EF(pEm)->Dm_eff_func = 0;
        }
    }
    EF(pEm)->Dm_eff_rtn++;
}

static VOID Dm_eff_disp(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, DM_ESP* pEsp)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register MATRIX* pMat;    // world matrix of the entry's part

    while (No-- > 0)
    {
        pMat = &pParts[pEsp->Parts].Workm;
        EspCallT(Id, Type, Zoom + Rnd() * 2, pEm->Cdir_y + pEsp->Dir_y, pMat, pEsp);
        pEsp++;
    }
}

static VOID Dm_eff_flame(ENEMY_WORK* pEm)
{
    register DM_ESP* pEsp;
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register ULONG No;
    register MATRIX* pMat;    // world matrix of the entry's part

    pEsp = Flame_tbl;
    for (No = 0; No < 7; No++)
    {
        pMat = &pParts[pEsp->Parts].Workm;
        EspCall(0x05, 4, 0, pEsp->Dir_y, pEm->Cdir_y, pMat, pEsp);
        pEsp++;
    }
}

static VOID Dm_eff_spark(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register MATRIX* pMat;    // world matrix of the entry's part
    register ULONG Next;      // 1 when the entry chains to the next one

    if (!EF(pEm)->Dm_eff_rtn)
    {
        EF(pEm)->pEsp2 = Spark_tbl;
        EF(pEm)->Dm_eff_func = Dm_eff_spark;
        EF(pEm)->Dm_eff_rtn++;
    }
    else
    {
        do
        {
            if (!(EF(pEm)->pEsp2->Next_flg & 2))
            {
                pMat = &pParts[EF(pEm)->pEsp2->Parts].Workm;
                EspCall(0x06, 0, 0, ONE | Rnd() << 1, 0, pMat, EF(pEm)->pEsp2);
            }
            if (EF(pEm)->pEsp2->Next_flg & 1)
            {
                Next = 1;
            }
            else
            {
                Next = 0;
            }

            EF(pEm)->pEsp2++;
        } while (Next);
        if (EF(pEm)->Dm_eff_rtn == 0x18)
        {
            EF(pEm)->Dm_eff_func = 0;
        }
        EF(pEm)->Dm_eff_rtn++;
    }
}

static VOID Goto00_r(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir)
{
    register SHORT Dir;     // opposite of the direction to the point
    USHORT Sa;              // heading error biased by Add_dir, tested against the turn window
    ULONG shifted_step;     // Add_dir << 16
    LONG recovered_step;    // shifted_step shifted back down: the signed Add_dir

    Dir = (Direction_ck(pEm->Pos_x, pEm->Pos_z, Vec_x, Vec_z) + ANGLE_180) & ANGLE_MASK;

    shifted_step = (ULONG)Add_dir << 16;
    recovered_step = (LONG)shifted_step >> 16;
    if ((SCHAR)((WORK_LH){ shifted_step >> 16 }).hi.h < 0)
    {
        Add_dir = -recovered_step;
        Dir = (Dir + ANGLE_180) & ANGLE_MASK;
    }

    Sa = Add_dir + (Dir - pEm->Cdir_y);
    if ((Sa & ANGLE_MASK) < Add_dir * 2)
    {
        pEm->Cdir_y = Dir;
    }
    else
    {
        pEm->Cdir_y -= Add_dir;
        if ((Sa & ANGLE_MASK) < (ANGLE_180 + 1))
        {
            pEm->Cdir_y = pEm->Cdir_y + (Add_dir + Add_dir);
        }
    }
}

static LONG Sca_escape(ENEMY_WORK* pEm)
{
    register SHORT Dir;                              // to the SCA centre, relative to the facing
    register SCA_DATA* pSca = pEm->pSca_hit_data;    // collision rectangle the enemy hit

    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pSca->X + (pSca->W >> 1), pSca->Z + (pSca->D >> 1));

    Dir = (Dir - pEm->Cdir_y) & ANGLE_MASK;
    if (Dir > ANGLE_180)
    {
        Dir |= 0xF000;
    }

    if (Dir > 0)
    {
        return -1;
    }

    return 1;
}
