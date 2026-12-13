/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2B_SUB.C
 */

// flying parts of the death blast: Parts_no, Dir_y, Spd, Add, Spd_y, Timer, Cdirspd, Cdiradd, Cflg, Smoke_flg
static PARTS_FLY Parts_fly[15] =
{
    { 1, 90, 200, 0, -200, 0, 0, 0, 0, 1 },  // 0 //
    { 2, 90, 200, 0, -200, 0, 0, 0, 0, 1 },  // 1 //
    { 4, 90, 200, 0, -200, 0, 0, 0, 0, 1 },  // 2 //
    { 6, 90, 200, 0, -200, 0, 0, 0, 0, 1 },  // 3 //
    { 8, 90, 200, 0, -200, 0, 0, 0, 0, 0 },  // 4 //
    { 9, 90, 200, 0, -200, 0, 0, 0, 0, 0 },  // 5 //
    { 10, 90, 200, 0, -200, 0, 0, 0, 0, 0 }, // 6 //
    { 11, 90, 200, 0, -200, 0, 0, 0, 0, 0 }, // 7 //
    { 12, 90, 200, 0, -200, 0, 0, 0, 0, 1 }, // 8 //
    { 14, 80, 200, 0, -200, 0, 0, 0, 0, 1 }, // 9 //
    { 15, 80, 200, 0, -200, 0, 0, 0, 0, 0 }, // 10 //
    { 16, 80, 200, 0, -200, 0, 0, 0, 0, 0 }, // 11 //
    { 17, 80, 200, 0, -200, 0, 0, 0, 0, 0 }, // 12 //
    { 18, 80, 200, 0, -200, 0, 0, 0, 0, 0 }, // 13 //
    { 19, 80, 200, 0, -200, 0, 0, 0, 0, 0 }  // 14 //
};

static VOID Em2b_parts_fly_init(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts;
    register PARTS_FLY* pP_fly;
    SVECTOR Svec;                   // zero rotation offset for Rot_add_matrix
    register ULONG i;

    G.Random = 0x2DE4;

    for (i = 0; i < 15; i++)
    {
        pP_fly = &Parts_fly[i];
        pParts = pEm->pSin_parts_ptr + pP_fly->Parts_no;

        pParts->Be_flg |= PARTS_BE_KEEP_WORKM;

        pP_fly->Dir_y = Rnd() << 4;
        pP_fly->Spd += (SCHAR)Rnd() / 2;
        pP_fly->Spd_y += (SCHAR)Rnd();
        pP_fly->Cdirspd = (SCHAR)Rnd() * 2;
        pP_fly->Cdiradd = 0;

        Svec.vx = Svec.vy = Svec.vz = 0;
        Rot_add_matrix(&pParts->Pos_x, &pParts->Cdir_x, &pParts->Workm, &Svec);

        pParts->Cdir_z &= ANGLE_MASK;
        pP_fly->Cflg = pParts->Cdir_z >= ANGLE_90 && pParts->Cdir_z < ANGLE_270;
        pP_fly->Timer = 0;
    }
}

static VOID Em2b_parts_fly_move(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts;
    register PARTS_FLY* pP_fly;
    SVECTOR Svec;                   // horizontal speed rotated into world space
    register ULONG i;
    SCHAR Ck;                       // 1 while the spin angle is in 0x400..0xBFF, compared with Cflg
    for (i = 0; i < 15; i++)
    {
        pP_fly = &Parts_fly[i];
        pParts = pEm->pSin_parts_ptr + pP_fly->Parts_no;

        pP_fly->Timer++;

        pP_fly->Spd_y += 98 * pP_fly->Timer * pP_fly->Timer / 20 - 98 * (pP_fly->Timer - 1) * (pP_fly->Timer - 1) / 20;

        if (pParts->Workm.t[1] >= 0)
        {
            pP_fly->Spd /= 20;
            pP_fly->Spd_y /= -28;
            pParts->Workm.t[1] = 0;
            pP_fly->Timer = 0;
            pParts->Cdir_z &= ANGLE_MASK;
            if (pParts->Cdir_z < ANGLE_90 || pParts->Cdir_z >= ANGLE_270)
            {
                if (pParts->Cdir_z < ANGLE_90)
                {
                    pP_fly->Cdiradd = 10;
                }
                else
                {
                    pP_fly->Cdiradd = -10;
                }
            }
            else
            {
                if (pParts->Cdir_z > ANGLE_180)
                {
                    pP_fly->Cdiradd = 10;
                }
                else
                {
                    pP_fly->Cdiradd = -10;
                }
            }
        }

        pParts->Cdir_z += pP_fly->Cdirspd;
        pP_fly->Cdirspd += pP_fly->Cdiradd;
        pParts->Cdir_z &= ANGLE_MASK;
        Ck = pParts->Cdir_z >= ANGLE_90 && pParts->Cdir_z < ANGLE_270;

        if (pP_fly->Cdiradd)
        {
            if (Ck != pP_fly->Cflg)
            {
                pP_fly->Cdirspd /= -20;
            }
        }
        else
        {
            pP_fly->Cflg = Ck;
        }

        if (pP_fly->Cdirspd < 10 && pParts->Cdir_z > ANGLE_90 - 10 && pParts->Cdir_z < ANGLE_90 + 10)
        {
            pP_fly->Cdirspd = 0;
            pP_fly->Cdiradd = 0;
        }
        if (pP_fly->Cdirspd < 10 && pParts->Cdir_z > ANGLE_270 - 10 && pParts->Cdir_z < ANGLE_270 + 10)
        {
            pP_fly->Cdirspd = 0;
            pP_fly->Cdiradd = 0;
        }

        Svec.vx = pP_fly->Spd;
        Svec.vz = 0;
        Rot_vector(pEm->Cdir_y + pP_fly->Dir_y, &Svec, &Svec);
        pParts->Workm.t[0] += Svec.vx;
        pParts->Workm.t[1] += pP_fly->Spd_y;
        pParts->Workm.t[2] += Svec.vz;
        RotMatrix((SVECTOR*)&pParts->Cdir_x, &pParts->Workm);

        pP_fly->Spd += pP_fly->Add;
    }
}

static VOID Em2b_parts_smoke(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts;
    register PARTS_FLY* pP_fly;
    SVECTOR Svec;                   // zero effect offset
    register ULONG i;

    for (i = 0; i < 15; i++)
    {
        pP_fly = &Parts_fly[i];
        pParts = pEm->pSin_parts_ptr + pP_fly->Parts_no;

        if (pP_fly->Smoke_flg)
        {
            Svec.vx = Svec.vy = Svec.vz = 0;
            EspCall(0x04, 6, 1, 0x2000, Rnd() << 4, &pParts->Workm, &Svec);
        }
    }
}

static VOID Em2b_parts_fly_end(ENEMY_WORK* pEm, SHORT x, SHORT z)
{
    register PARTS_W* pParts;
    register PARTS_FLY* pP_fly;
    SVECTOR Svec;                   // not used; reserves a stack slot
    VECTOR Vec;                     // part position tested against the collision map
    register ULONG i;

    for (i = 0; i < 15; i++)
    {
        pP_fly = &Parts_fly[i];
        pParts = pEm->pSin_parts_ptr + pP_fly->Parts_no;

        // shifts the part from around (-0x38D3, -0x392C), the death-scene spot, to around (x, z)
        pParts->Workm.t[0] = x + (pParts->Workm.t[0] + 0x38D3);
        pParts->Workm.t[2] = z + (pParts->Workm.t[2] + 0x392C);
        Vec.vx = pParts->Workm.t[0];
        Vec.vy = 0;
        Vec.vz = pParts->Workm.t[2];

        if (Sca_ck_hit(&Vec, 0, 1 << pEm->nFloor, SCA_EM))
        {
            pParts->Be_flg = 0;
        }
        Color_chg(pEm, pP_fly->Parts_no, 0x40, 0x40, 0x40);
    }
}

static ULONG Em2b_att_ck2(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis, ULONG At_w)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register ULONG Dis;     // reach: half of the current and previous part distances plus 500 + At_w
    register LONG Dir0;     // start of the swept arc
    register LONG Dir1;     // far edge of the arc, then its width
    register LONG Dir2;     // swap scratch, then the player's bearing from the arc start
    register SHORT Old_x;   // part's previous x
    register SHORT Old_z;   // part's previous z
    SVECTOR Svec;           // hit effect position: player x/z at the part's height

    Old_x = EF(pEm)->Pold_x;
    Old_z = EF(pEm)->Pold_z;
    EF(pEm)->Pold_x = pParts[Parts_no].Workm.t[0];
    EF(pEm)->Pold_z = pParts[Parts_no].Workm.t[2];
    if (pEm->Move_cnt < Start || pEm->Move_cnt > End)
    {
        return 0;
    }

    Dis = SquareRoot0((pEm->Pos_x - pParts[Parts_no].Workm.t[0]) * (pEm->Pos_x - pParts[Parts_no].Workm.t[0]) + (pEm->Pos_z - pParts[Parts_no].Workm.t[2]) * (pEm->Pos_z - pParts[Parts_no].Workm.t[2]));
    Dis += SquareRoot0((pEm->Pos_x - Old_x) * (pEm->Pos_x - Old_x) + (pEm->Pos_z - Old_z) * (pEm->Pos_z - Old_z));
    Dis += 500 + At_w;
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

        // the player is read as ENEMY_WORK so its address is not shared with the Direction_ck call above
        Dir2 = Direction_ck(pEm->Pos_x, pEm->Pos_z, ((ENEMY_WORK*)&G.Player)->Pos_x, G.Player.Pos_z);
        Dir2 = (Dir2 - Dir0) & ANGLE_MASK;

        if (Dir2 > 0 && Dir2 < Dir1)
        {
            Svec.vx = G.Player.Pos_x;
            Svec.vy = pParts[Parts_no].Workm.t[1];
            Svec.vz = G.Player.Pos_z;
            EspCall(0x00, 6, 0, 0x2800, pEm->Cdir_y, &GsIDMATRIX, &Svec);
            pEm->Timer0 = 1;
            return 1;
        }
    }
    return 0;
}

static LONG Get_dir_pl(ENEMY_WORK* pEm)
{
    register SHORT Dir;     // bearing to the player relative to the facing

    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
    Dir = (Dir - pEm->Cdir_y) & ANGLE_MASK;
    if (Dir > ANGLE_180)
    {
        Dir |= 0xF000;
    }

    return Dir;
}

static VOID Set_tri(SVECTOR* pP1, SVECTOR* pP2, SVECTOR* pP3)
{
    static POLY_F3 Tri[2] =
    {
        { 0, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0 }, // 0 //
        { 0, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0 }  // 1 //
    };
    register POLY_F3* pTri;     // primitive of the current draw buffer
    LONG p;                     // RotAverage3 output; not used
    LONG flg;                   // RotAverage3 output; not used

    pTri = &Tri[G.Cbuf_id];
    SetPolyF3(pTri);

    RotAverage3(pP1, pP2, pP3, (LONG*)&pTri->x0, (LONG*)&pTri->x1, (LONG*)&pTri->x2, &p, &flg);

    AddPrim(G.pOt1, pTri);
}

// blood effect offsets: x, y, z, Dir_y, Parts
static DM_ESP Blood_tbl[36] =
{
    { 200, 600, 100, 0, 1 },                       // 0 //
    { 100, 400, 0, 300, 2 },                       // 1 //
    { 200, 600, 200, -100, 18 },                   // 2 //
    { 200, 200, 0, 400, 19 },                      // 3 //
    { 100, 700, 100, -100, 19 },                   // 4 //
    { 100, 700, 100, -100, 2 },                    // 5 //
    { 200, 0, 300, -200, 0 },                      // 6 //
    { 200, 100, 0, 200, 18 },                      // 7 //
    { 400, -200, 100, 0, 4 },                      // 8 //
    { 500, -400, -100, 200, 4 },                   // 9 //
    { 300, 600, 100, -400, 1 },                    // 10 //
    { 300, 400, 200, 100, 18 },                    // 11 //
    { 500, -100, 300, 0, 1 },                      // 12 //
    { 100, 0, 100, -400, 7 },                      // 13 //
    { 300, -200, 50, 400, 13 },                    // 14 //
    { 300, -300, 150, -200, 4 },                   // 15 //
    { 500, -200, -250, 300, 5 },                   // 16 //
    { 200, 100, 0, -400, 6 },                      // 17 //
    { -200, 500, -150, 1901, 2 },                  // 18 //
    { -200, 100, 50, 2601, 2 },                    // 19 //
    { -200, 500, -200, 2000, 1 },                  // 20 //
    { -300, 300, 0, 1601, 18 },                    // 21 //
    { -200, 100, -100, 1601, 18 },                 // 22 //
    { -200, 600, 0, 2301, 19 },                    // 23 //
    { -300, 400, -300, 2001, 1 },                  // 24 //
    { -400, 100, -400, 1901, 0 },                  // 25 //
    { -300, -200, 200, 2501, 4 },                  // 26 //
    { -300, 100, -300, 1701, 5 },                  // 27 //
    { -200, 400, 100, -1499, 7 },                  // 28 //
    { -200, 500, -200, -2099, 13 },                // 29 //
    { -200, 100, -100, -2299, 5 },                 // 30 //
    { -200, -100, 100, -1799, 5 },                 // 31 //
    { -300, -400, -400, -2399, 5 },                // 32 //
    { -300, -400, 400, -1699, 5 },                 // 33 //
    { -200, -200, -100, -1999, 7 },                // 34 //
    { -100, -200, -100, -2199, 13 }                // 35 //
};

// spark effect offsets: x, y, z, Dir_y, Parts, Next_flg (bit 0 continues the chain, bit 1 skips the entry)
static DM_ESP2 Spark_tbl[24] =
{
    { 0, 0, 0, 0, 0, 2 },           // 0 //
    { 0, 0, 0, 0, 0, 2 },           // 1 //
    { 600, -500, -400, 0, 5, 0 },   // 2 //
    { 0, 0, 0, 0, 0, 2 },           // 3 //
    { 100, -200, 0, 0, 13, 0 },     // 4 //
    { 0, 0, 0, 0, 0, 2 },           // 5 //
    { 100, -300, 0, 0, 2, 0 },      // 6 //
    { 0, 0, 0, 0, 0, 2 },           // 7 //
    { 0, 0, 0, 0, 0, 2 },           // 8 //
    { -400, 0, -200, 0, 5, 0 },     // 9 //
    { 0, 0, 0, 0, 0, 2 },           // 10 //
    { 0, 500, 0, 0, 19, 0 },        // 11 //
    { 0, 0, 0, 0, 0, 2 },           // 12 //
    { 0, 0, 0, 0, 0, 2 },           // 13 //
    { 0, 0, 0, 0, 0, 2 },           // 14 //
    { 0, 0, 300, 0, 6, 0 },         // 15 //
    { 0, 0, 0, 0, 0, 2 },           // 16 //
    { -100, -100, -200, 0, 14, 0 }, // 17 //
    { 0, 0, 0, 0, 0, 2 },           // 18 //
    { 0, 0, 0, 0, 0, 2 },           // 19 //
    { 300, -300, 200, 0, 4, 0 },    // 20 //
    { 0, 0, 0, 0, 0, 2 },           // 21 //
    { -400, -200, 100, 0, 8, 0 },   // 22 //
    { 0, 0, 0, 0, 0, 2 }            // 23 //
};

// flame effect offsets: x, y, z, Dir_y (zoom), Parts
static DM_ESP Flame_tbl[14] =
{
    { 0, -100, 0, 12288, 5 },      // 0 //
    { -350, -300, 0, 7297, 4 },    // 1 //
    { 390, -200, 400, 5097, 5 },   // 2 //
    { 300, -100, -70, 7197, 4 },   // 3 //
    { 100, 0, 0, 5545, 13 },       // 4 //
    { 600, -200, -250, 9661, 5 },  // 5 //
    { -300, -200, -200, 7515, 5 }, // 6 //
    { -300, -100, 330, 5346, 5 },  // 7 //
    { -150, 300, 280, 5946, 6 },   // 8 //
    { 0, 300, -300, 5946, 12 },    // 9 //
    { 300, 600, 0, 6246, 13 },     // 10 //
    { -70, 800, -200, 6346, 13 },  // 11 //
    { 0, 0, 0, 6137, 8 },          // 12 //
    { -400, -300, 0, 6137, 8 }     // 13 //
};

static VOID Foot_set(ENEMY_WORK* pEm, ULONG Foot_no)
{
    register PARTS_W* pP_ptr;   // walks down the leg's part chain
    MATRIX M;                   // root-to-foot transform

    pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &M);

    pP_ptr += Foot_no * 17 + 3;

    CompM(&M, (MATRIX*)pP_ptr[-2].M, &M);
    CompM(&M, (MATRIX*)pP_ptr[-1].M, &M);
    CompM(&M, (MATRIX*)pP_ptr->M, &M);

    pEm->Pos_x -= M.t[0] - pP_ptr->Workm.t[0];
    pEm->Pos_z -= M.t[2] - pP_ptr->Workm.t[2];
}

static ULONG Em2b_add_dm(ULONG Att)
{
    register LONG Pl_life;  // Pl_life_down result; bit 1 set when the player dies

    Pl_life = Pl_life_down(Att, 0);

    if (Pl_life & 2)
    {
        *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_DIE, PL_R1_DIE, RNO_INIT);
    }
}

static VOID Breast_move(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr + 5;     // chest part
    static ULONG Time;      // frame counter of the current ramp

    switch (*(SCHAR*)&EF(pEm)->Breast_Rno)
    {
    case 0:
        Time = 0;
        EF(pEm)->Breast_Rno++;
    case 1:
        ((SHORT*)pParts->pSa_dat_head)[6] = 0x800 * Time * Time / 100;

        Sa_parts_allmv(pEm, pParts);

        Time++;
        if (Time == 10)
        {
            EF(pEm)->Breast_Rno++;
        }
        break;
    case 2:
        Time--;
        if (!Time)
        {
            EF(pEm)->Breast_Rno++;
        }
        ((SHORT*)pParts->pSa_dat_head)[6] = 0x1000 - 0x800 * Time * Time / 100;

        Sa_parts_allmv(pEm, pParts);
        break;
    case 3:
        ((SHORT*)pParts->pSa_dat_head)[6] = 0x1000 - 0x800 * Time * Time / 100;

        Sa_parts_allmv(pEm, pParts);

        Time++;
        if (Time == 10)
        {
            EF(pEm)->Breast_Rno++;
        }
        break;
    case 4:
        Time--;
        if (!Time)
        {
            EF(pEm)->Breast_Rno = 1;
        }
        ((SHORT*)pParts->pSa_dat_head)[6] = 0x800 * Time * Time / 100;

        Sa_parts_allmv(pEm, pParts);
    }
}

static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2)
{
    register LONG Ck;   // bit mask, tested for its top bit before it is shifted

    if (*pBuf > 32 || !--*pBuf)
    {
        *pBuf = N;
        *pBuf2 = 0x80000000 >> (Rnd() % N);
    }
    Ck = *pBuf2;
    *pBuf2 <<= 1;
    return Ck < 0;
}

static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;           // effect position in world space

    ApplyMatrixSV(&pParts[Parts_no].Workm, pSvec, &Svec);
    Svec.vx += pParts[Parts_no].Workm.t[0];
    Svec.vy += pParts[Parts_no].Workm.t[1];
    Svec.vz += pParts[Parts_no].Workm.t[2];
    EspCallT(Id, Type, Zoom, Cdir_y, &GsIDMATRIX, &Svec);
}

static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;

    EspCallT(Id, Type, Zoom, Cdir_y, &pParts[Parts_no].Workm, pSvec);
}

static VOID Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Atr)
{
    register DM_ESP* pEsp;      // chosen Blood_tbl row
    register ULONG Ofs;         // first row of the selected group
    register ULONG Mask;        // number of rows to pick from
    register ULONG i;           // chosen row index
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

        if (Atr & 4)
        {
            Set_esp_s(pEm, Id, Type, Zoom, pEm->Cdir_y + pEsp->Dir_y, pEsp->Parts, (SVECTOR*)pEsp);
        }
        else
        {
            Set_esp_w(pEm, Id, Type, Zoom, pEm->Cdir_y + pEsp->Dir_y, pEsp->Parts, (SVECTOR*)pEsp);
        }
    }
}

static VOID Dm_eff_0f(ENEMY_WORK* pEm)
{
    static INT Damage_no;   // Damage_no when the effect started
    static INT Damage_old;  // current Damage_no, held while the saved one is substituted

    switch (EF(pEm)->Dm_eff_rtn)
    {
    case 0:
        Damage_no = pEm->Damage_no;
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x2000, 3);
        EF(pEm)->Dm_eff_func = Dm_eff_0f;
        EF(pEm)->Dm_eff_rtn++;
        return;

    case 4: case 7: case 10:
        Damage_old = pEm->Damage_no;
        pEm->Damage_no = Damage_no;
        if (G.Key & KEY_AIM_FIRE)
        {
            Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x1800, 3);
        }
        pEm->Damage_no = Damage_old;
        if (EF(pEm)->Dm_eff_rtn == 10)
        {
            EF(pEm)->Dm_eff_func = 0;
        }
    }
    EF(pEm)->Dm_eff_rtn++;
}

static VOID Pl_dm_set(ENEMY_WORK* pEm)
{
    register ENEMY_WORK* pPl = (ENEMY_WORK*)&G.Player; // player as ENEMY_WORK

    G.Player.pEnemy_ptr = (ULONG*)pEm;

    *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_DAMAGE, PL_R1_DM_FLINCH_0, RNO_INIT);
    G.Player.Routine_1 += Cdir_ck(pEm, pPl);
}

static LONG Pl_dm_set_push(ENEMY_WORK* pEm, SHORT Old_x, SHORT Old_z, ULONG Parts_no)
{
    register ENEMY_WORK* pPl;   // player as ENEMY_WORK

    pPl = (ENEMY_WORK*)&G.Player;

    *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, EM2B_PLDM_KNOCK, RNO_INIT);

    if (Cdir_ck(pEm, pPl))
    {
        Goto01(pPl, pEm->Cdir_y, ANGLE_45);
        G.Player.Routine_1++;
    }
    else
    {
        Goto01(pPl, pEm->Cdir_y - ANGLE_180, ANGLE_45);
    }

    pPl->pEnemy_ptr = (ULONG*)pEm;
    pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
}

static VOID Dm_eff_spark(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register MATRIX* pMat;      // matrix of the part the spark attaches to
    static DM_ESP2* pEsp2;      // current Spark_tbl entry, kept across frames
    register ULONG Next;        // the chain continues with the next entry

    if (!EF(pEm)->Dm_eff_rtn)
    {
        pEsp2 = Spark_tbl;
        EF(pEm)->Dm_eff_func = Dm_eff_spark;
        EF(pEm)->Dm_eff_rtn++;
    }
    else
    {
        do
        {
            if (!(pEsp2->Next_flg & 2))
            {
                pMat = &pParts[pEsp2->Parts].Workm;
                EspCall(0x06, 0, 0, 0x1400 | Rnd() << 1, 0, pMat, (SVECTOR*)pEsp2);
            }
            if (pEsp2->Next_flg & 1)
            {
                Next = 1;
            }
            else
            {
                Next = 0;
            }

            pEsp2++;
        } while (Next);
        if (EF(pEm)->Dm_eff_rtn == 21)    // stops after 21 calls
        {
            EF(pEm)->Dm_eff_func = 0;
        }
        EF(pEm)->Dm_eff_rtn++;
    }
}

static VOID Set_flame(ENEMY_WORK* pEm)
{
    register ULONG i;
    register DM_ESP* pEsp;      // Flame_tbl row
    register PARTS_W* pParts;
    pParts = pEm->pSin_parts_ptr;

    for (i = 0; i < 14; i++)
    {
        pEsp = &Flame_tbl[i];
        EspCall2(0x05, 3, 0, pEsp->Dir_y, ESP_DIR_ID2(pEm->Cdir_y, i + ESP_ID2_EM2B_FLAME), &pParts[pEsp->Parts].Workm, pEsp);
    }
}

static VOID Em_explosion_set(ENEMY_WORK* pEm, ULONG Parts_no)
{
    register PARTS_W* pP_ptr = &pEm->pSin_parts_ptr[Parts_no];  // the exploding part

    pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
    PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y + ANGLE_180;
    PartsBomb(pP_ptr)->Cnt0 = 0x8000;    // Bomb_tbl row 1 from frame 0
    PartsBomb(pP_ptr)->V0_z = 0;
    PartsBomb(pP_ptr)->V0_y = -10;
    PartsBomb(pP_ptr)->G = 0;
    PartsBomb(pP_ptr)->Gxz = 0;
    pP_ptr->Poly_rgb = 0x202038;
}

static VOID Bomb_tbl_set(VOID)
{
    register ULONG i;

    for (i = 0; i < 30; i++)
    {
        Bomb_tbl[0][i] *= 6;
    }
}

static VOID Bomb_tbl_reset(VOID)
{
    register ULONG i;

    for (i = 0; i < 30; i++)
    {
        Bomb_tbl[0][i] /= 6;
    }
}

static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;

    pParts[Num].Poly_rgb = (pParts[Num].Poly_rgb & 0xFF000000) | (b << 16 | g << 8 | r);
}

static VOID Pl_launcher_set(ENEMY_WORK* pEm, ULONG Dis)
{
    SVECTOR Svec;   // Dis ahead of the enemy, rotated by the facing

    Svec.vx = Dis;
    Svec.vy = 0;
    Svec.vz = 0;
    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Svec.vx += pEm->Pos_x;
    Svec.vz += pEm->Pos_z;

    G.Player.Pos_x = Svec.vx;
    G.Player.Pos_z = Svec.vz;
    G.Player.Cdir_y = Direction_ck(Svec.vx, Svec.vz, pEm->Pos_x, pEm->Pos_z) - 50;
}

static VOID Add_spdXZ(ENEMY_WORK* pEm, LONG Dir)
{
    SVECTOR Sv;     // yaw for the matrix, then the rotated speed
    MATRIX M;       // yaw rotation

    Sv.vx = 0;
    Sv.vy = Dir;
    Sv.vz = 0;
    RotMatrix(&Sv, &M);
    ApplyMatrixSV(&M, (SVECTOR*)&pEm->Spd_x, &Sv);
    pEm->Pos_x += Sv.vx;
    pEm->Pos_z += Sv.vz;
}
