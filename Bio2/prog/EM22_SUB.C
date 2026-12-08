/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM22_SUB.C
 */

/*
    enemy 22 overlay: licker -- wall/ceiling turning, tongue and shadow
    animation, target search, hit-area placement, blood/spark effects. All
    of its functions are static; EM22.C includes this file ahead of its own
    functions, using EM22.C's statics, so the two files build as one
    translation unit and one data block.
 */
#ifndef EM22_C    // only without EM22.C; there is no EM22_SUB.H in the tree
#include "EM22_SUB.H"
#endif

#define EF ((EM22_FREE*)&pEm->Free[1])    // Em22 work kept in the enemy's generic Free[] area, starting 4 bytes in

// per axis (Get_axis2) and wall direction: the Add_dir step
static SHORT Axis_add_tbl[6][4][3] =
{
    { { 0, 0, -1024 }, { -1024, 0, 0 }, { 0, 0, 1024 }, { 1024, 0, 0 } },  // 0 //
    { { 0, 0, 1024 }, { 1024, 0, 0 }, { 0, 0, -1024 }, { -1024, 0, 0 } },  // 1 //
    { { 0, -1024, 0 }, { 0, 0, -1024 }, { 0, 1024, 0 }, { 0, 0, 1024 } },  // 2 //
    { { 0, 1024, 0 }, { 0, 0, 1024 }, { 0, -1024, 0 }, { 0, 0, -1024 } },  // 3 //
    { { -1024, 0, 0 }, { 0, -1024, 0 }, { 1024, 0, 0 }, { 0, 1024, 0 } },  // 4 //
    { { 1024, 0, 0 }, { 0, 1024, 0 }, { -1024, 0, 0 }, { 0, -1024, 0 } }   // 5 //
};

// hit points for the blood effect: offset from parts Parts_no (Wep_blood_tbl Ofs_f/Ofs_b select the row)
static BLOOD_DATA Blood_point_tbl[24] =
{
    { -300, 0, 0, 7 },         // 0 //
    { 0, -200, 0, 4 },         // 1 //
    { 0, 200, 200, 6 },        // 2 //
    { 0, -300, 0, 8 },         // 3 //
    { -300, 0, 0, 10 },        // 4 //
    { 300, 100, 0, 11 },       // 5 //
    { 0, 200, 200, 6 },        // 6 //
    { 0, -300, 0, 13 },        // 7 //
    { 300, -100, 0, 5 },       // 8 //
    { -200, -600, 0, 6 },      // 9 //
    { 300, 400, 0, 12 },       // 10 //
    { 0, 0, -100, 13 },        // 11 //
    { 0, 0, -400, 0 },         // 12 //
    { -400, 0, -300, 0 },      // 13 //
    { -300, 0, 200, 2 },       // 14 //
    { -300, 0, -200, 2 },      // 15 //
    { -500, -300, 200, 2 },    // 16 //
    { -200, -600, -400, 2 },   // 17 //
    { -200, 600, -200, 14 },   // 18 //
    { 0, 600, 200, 18 },       // 19 //
    { 0, 0, 0, 16 },           // 20 //
    { 0, 0, 0, 20 },           // 21 //
    { -400, 200, 0, 18 },      // 22 //
    { -100, 400, -200, 18 }    // 23 //
};

// spark points (parts + offset); Next_flg bit 0 = another point follows in this frame, bit 1 = skip
static DM_ESP2 Spark_tbl[16] =
{
    { 0, 0, 0, 0, 0, 2 },              // 0 //
    { 0, 0, 0, 0, 0, 2 },              // 1 //
    { 0, 0, 0, 0, 0, 2 },              // 2 //
    { 0, 0, 0, 0, 0, 2 },              // 3 //
    { 0, 100, 100, 0, 6, 0 },          // 4 //
    { 0, 0, 0, 0, 0, 2 },              // 5 //
    { -100, 0, -100, 0, 15, 0 },       // 6 //
    { 0, 0, 0, 0, 0, 2 },              // 7 //
    { -200, 0, 200, 0, 1, 0 },         // 8 //
    { 0, 0, 0, 0, 0, 2 },              // 9 //
    { 0, 0, 0, 0, 0, 2 },              // 10 //
    { -300, -600, -200, 0, 2, 0 },     // 11 //
    { 0, 0, 0, 0, 0, 2 },              // 12 //
    { 0, 0, 0, 0, 0, 2 },              // 13 //
    { 0, 0, 0, 0, 0, 2 },              // 14 //
    { 0, 0, 0, 0, 20, 0 }              // 15 //
};

static ULONG Wall_turn_ck(ENEMY_WORK* pEm, SVECTOR* pSv)
{
    VECTOR Vec;    // probe point in world space (enemy position + rotated offset)
    SVECTOR Svec;    // pSv rotated into the wall frame
    register SHORT Gnd;    // ground height under the probe point

    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, pSv, &Svec);
    Vec.vx = pEm->Pos_x + Svec.vx;
    Vec.vy = pEm->Pos_y + Svec.vy;
    Vec.vz = pEm->Pos_z + Svec.vz;

    if (!Get_axis((MATRIX*)pEm->pSuper))
    {
        {
            Sca_ck_hit(&Vec, 10, 1 << pEm->nFloor, 0x200);
            return G.pSca_hit_data[0] != 0;
        }
    }
    else
    {
        {
            G.pSca_hit_data[0] = 0;
            Gnd = Sca_get_ground(&Vec, 0, 0x600, 0);

            if (Ground_in_flg)
            {
                Gnd = Ground_in_pos;
            }
            if (Gnd < Vec.vy)
            {
                EF->Dest_y = Gnd;
                return 1;
            }

            if (Ceiling_in_pos > Ceiling)
            {
                Ceiling = Ceiling_in_pos;
            }
            if (Vec.vy < Ceiling)
            {
                EF->Dest_y = Ceiling;
                return 1;
            }
        }
    }
    return 0;
}

static VOID Wall_turn_init(ENEMY_WORK* pEm)
{
    register SHORT Dir;    // quarter-turn direction (0..3) of the surface met; Wall_dir_new is its opposite

    SVECTOR Add_vec = { 0x8A2, 0, 0, 0 };    // step off the hit wall, rotated to the wall's facing before use
    VECTOR Vec;    // enemy position snapped onto the hit wall; base for the turn destination

    if (G.pSca_hit_data[0])
    {
        EF->pSca_dat = G.pSca_hit_data[0];

        Vec.vx = pEm->Pos_x;
        Vec.vy = pEm->Pos_y;
        Vec.vz = pEm->Pos_z;
        Sca_get_pos_super(&pEm->Pos_x, EF->pSca_dat, pEm->pSuper, &Vec);

        Dir = Sca_get_dir_super(&pEm->Pos_x, EF->pSca_dat, pEm->pSuper, 0);
        Rot_vector(Dir << 10, &Add_vec, &Add_vec);
        EF->Dest_x = Add_vec.vx + Vec.vx;
        EF->Dest_z = Add_vec.vz + Vec.vz;
        EF->Attribute &= ~EM22_ATTR_WALL_XZ_DONE;
        EF->Attribute |= EM22_ATTR_WALL_Y_DONE;
    }
    else
    {
        {
            EF->Dest_x = pEm->Pos_x;
            EF->Dest_z = pEm->Pos_z;

            switch (Get_axis((MATRIX*)pEm->pSuper))
            {
            case 1:
                if (EF->Dest_y > pEm->Pos_y)
                {
                    Dir = 1;

                    EF->Dest_y -= 0x898;
                }
                else
                {
                    Dir = 3;
                    EF->Dest_y += 0x898;
                }
                break;

            case 2:
                if (EF->Dest_y > pEm->Pos_y)
                {
                    Dir = 2;

                    EF->Dest_y -= 0x898;
                }
                else
                {
                    Dir = 0;
                    EF->Dest_y += 0x898;
                }
            }

            EF->Attribute &= ~EM22_ATTR_WALL_Y_DONE;
            EF->Attribute |= EM22_ATTR_WALL_XZ_DONE;
        }
    }
    EF->Wall_dir_new = Dir ^ 2;
    pEm->Be_flg |= SC_AT;
}

static VOID Wall_turning(ENEMY_WORK* pEm)
{
    VECTOR Vec;    // turn destination; only vx/vz are set, for Approach on the X/Z plane

    Vec.vx = EF->Dest_x;
    Vec.vz = EF->Dest_z;

    if (!(EF->Attribute & EM22_ATTR_WALL_XZ_DONE))
    {
        {
            if (Approach(&pEm->Pos_x, &Vec, 0x30))
            {
                EF->Attribute |= EM22_ATTR_WALL_XZ_DONE;
            }
        }
    }
    if (!(EF->Attribute & EM22_ATTR_WALL_Y_DONE))
    {
        {
            if (Approach_one(&pEm->Pos_y, EF->Dest_y, 0x30))
            {
                EF->Attribute |= EM22_ATTR_WALL_XZ_DONE;
            }
        }
    }

    Goto01_super(pEm, EF->Wall_dir_new << 10, 0x20);
}

static VOID Wall_turn_end(ENEMY_WORK* pEm)
{
    SVECTOR Svec = { 0x898, 0xF963, 0, 0 };    // offset to the new resting position (x/z from the turn destination, y from Pos_y), rotated in place through the current super matrix
    LONG Axis;    // Get_axis2 of the current super matrix; selects the Axis_add_tbl row

    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Svec, &Svec);
    pEm->Pos_x = EF->Dest_x + Svec.vx;
    pEm->Pos_y += Svec.vy;
    pEm->Pos_z = EF->Dest_z + Svec.vz;

    Axis = Get_axis2((MATRIX*)pEm->pSuper);
    Add_dir.vx = Axis_add_tbl[Axis][EF->Wall_dir_new][0];
    Add_dir.vy = Axis_add_tbl[Axis][EF->Wall_dir_new][1];
    Add_dir.vz = Axis_add_tbl[Axis][EF->Wall_dir_new][2];
    pEm->Be_flg &= ~SC_AT;
}

static LONG Em22_wall_hosei(ENEMY_WORK* pEm, SVECTOR* pFront_pos)
{
    register SCA_DATA** ppSca_data;    // cursor over the null-terminated hit list in G.pSca_hit_data
    SVECTOR Ck_pos;    // pFront_pos rotated into the wall frame
    VECTOR Ck_posV;    // probe point in world space
    register UCHAR Wall_dir;    // direction of the wall being hit
    register ULONG Floor;    // floor bit mask for Sca_ck_hit (1 << floor index from Pos_y)
    register ULONG Hit_flg;    // result: 0x80000000 base, 0x20000000 if a non-wall hit was seen

    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, pFront_pos, &Ck_pos);

    pEm->Timer2 = ((Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 0x100) & 0xC00) >> 10;

    Ck_posV.vx = Ck_pos.vx + pEm->Pos_x;
    Ck_posV.vy = Ck_pos.vy;
    Ck_posV.vz = Ck_pos.vz + pEm->Pos_z;

    Floor = 1 << (pEm->Pos_y / -1800);

    Sca_ck_hit(&Ck_posV, 10, Floor, 0x200);

    ppSca_data = G.pSca_hit_data;
    Hit_flg = 0x80000000;

    if (!*ppSca_data)
    {
        return 0x40000000;
    }

    Sca_ck_hit(&Ck_posV, 10, Floor, 0x600);

    do
    {
        if ((*ppSca_data)->Id & 0x200)
        {
            {
                Wall_dir = Sca_get_dir(&Ck_posV, *ppSca_data);

                if (*ppSca_data != EF->pSca_dat)
                {
                    EF->pSca_dat = *ppSca_data;

                    if ((Wall_dir ^ (UCHAR)pEm->Timer3) & 1)
                    {
                        EF->pSca_dat = *ppSca_data;
                        return Wall_dir;
                    }
                }
                else
                {
                    if ((UCHAR)pEm->Timer3 & 1)
                    {
                        {
                            pEm->Pos_z = Sca_get_pos((UCHAR)pEm->Timer3, *ppSca_data);
                        }
                    }
                    else
                    {
                        {
                            pEm->Pos_x = Sca_get_pos((UCHAR)pEm->Timer3, *ppSca_data);
                        }
                    }
                }
            }
        }
        else
        {
            Hit_flg |= 0x20000000;
        }

        ppSca_data++;
    }
    while (*ppSca_data);

    return Hit_flg;
}

static ULONG Em22_tongue_move(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;    // tongue part (parts index 22)

    pP_ptr = &pEm->pSin_parts_ptr[22];

    switch (EF->Tongue_Rno)
    {    // 1 and 2 are a 17-frame delay, 3-5 extend the tongue, 6 retracts it
    case 0:
        break;
    case 1:
        EF->Tongue_cnt = 0;
        EF->Tongue_Rno++;
    case 2:
        if (++EF->Tongue_cnt == 0x11)
        {
            EF->Tongue_Rno++;
        }
        break;
    case 3:

        pP_ptr->Be_flg = 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 0x800;
        Sa_parts_allmv(pEm, pP_ptr);
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] >= 0x1000)
        {
            EF->Tongue_Rno++;
        }
        break;
    case 4:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += 0x400;
        Sa_parts_allmv(pEm, pP_ptr);
        if (((SHORT*)pP_ptr->pSa_dat_head)[8] >= 0x1000)
        {
            EF->Tongue_Rno++;
            EF->Tongue_cnt = 4;
        }
        break;
    case 5:
        ((SHORT*)pP_ptr->pSa_dat_head)[EF->Tongue_cnt * 2 + 2] += 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);
        if (((SHORT*)pP_ptr->pSa_dat_head)[EF->Tongue_cnt * 2 + 2] >= 0x1000)
        {
            EF->Tongue_cnt++;
            if (EF->Tongue_cnt == 11)
            {
                EF->Tongue_Rno++;
                ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[12] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[14] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[16] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[18] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[20] = 0;
            }
        }
        break;
    case 6:
        ((SHORT*)pP_ptr->pSa_dat_head)[22] -= 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);
        if (((SHORT*)pP_ptr->pSa_dat_head)[22] <= 0)
        {
            EF->Tongue_Rno = 0;
            Tongue_flg = 0;
            pP_ptr->Be_flg = 0;
        }
        break;
    }

    return 0;
}

static VOID Shadow_move(ENEMY_WORK* pEm)
{
    register LONG Kage_mag;    // shadow scale: 9000 minus the body's height above the ground, floored at 0

    register KAGE_WORK* pKage = (KAGE_WORK*)pEm->pKage_work;    // this enemy's shadow work
    register PARTS_W* pParts = pEm->pSin_parts_ptr;    // base of the parts array
    SVECTOR Svec = { 0, 0, 0, 0 };    // zero offset for the Esp_call effect
    switch (EF->Kage_Rno)
    {
    case 0:

        Kage_mag = 9000 - (pEm->Ground - pParts->Workm.t[1]);
        if (Kage_mag < 0)
        {
            Kage_mag = 0;
        }
        pKage->Half_x = EF->Kage_x * Kage_mag / 9000;
        pKage->Half_z = EF->Kage_z * Kage_mag / 9000;
        break;

    case 1:

        pKage->pPos = (VECTOR*)pParts[2].Workm.t;

        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        pEm->Timer1 = 0;
        EF->Kage_Rno++;

    case 2:
        if (pEm->Timer1 < 0x70)
        {
            pEm->Timer1++;

            if (pEm->Timer1 < 0x10)
            {
                *(ULONG*)&pKage->Prim[0].r0 += 0x40400;
                *(ULONG*)&pKage->Prim[1].r0 += 0x40400;
                *(ULONG*)&pKage->Prim[0].r0 -= 7;
                *(ULONG*)&pKage->Prim[1].r0 -= 7;
            }
            pKage->Half_x += 4;
            pKage->Half_z += 4;
        }
    }
    if (pEm->Life > 0 && !(Rnd() & 0x1F))
    {
        Esp_call(ESP_BIT(0x00, ESP_TYPE(5, 2), 0x800), 0, &pParts[9].Workm, &Svec);
    }
}

static ENEMY_WORK* Em22_search_lv0(ENEMY_WORK* pEm)
{
    if (G.Player.Life < 0)
    {
        return 0;
    }

    if (pEm->Routine_0 == 7)
    {
        EF->Sence_lv = 0;
        return 0;
    }

    if (EF->Attribute & 1)
    {
        return (ENEMY_WORK*)&G.Player;
    }

    if (pEm->At_em_no < 2)
    {
        EF->Sence_lv = 1;
        return G.pEnemy[pEm->At_em_no];
    }

    switch (Branch(pEm->L_pl, 3000, 9000, 9100))
    {
    case 0:

        if (*(ULONG*)&G.Room_enemy_flg & 0x170000)
        {
            EF->Sence_lv = 1;
            return (ENEMY_WORK*)&G.Player;
        }
        break;

    case 1:

        if (G.Room_player_flg & 5)
        {
            EF->Sence_lv = 1;
            return (ENEMY_WORK*)&G.Player;
        }
        break;

    case 2:
    case 3:

        if (G.Room_player_flg & 5)
        {
            EF->Sence_lv = 1;
            return (ENEMY_WORK*)&G.Player;
        }
        break;
    }

    return 0;
}

static ENEMY_WORK* Em22_search_lv1(ENEMY_WORK* pEm)
{
    if (G.Player.Life < 0)
    {
        return 0;
    }

    if (pEm->Routine_0 == 7)
    {
        EF->Sence_lv = 0;
        return 0;
    }

    if (EF->Attribute & 1)
    {
        EF->Sence_lv = 1;
        return (ENEMY_WORK*)&G.Player;
    }

    if (pEm->At_em_no < 2)
    {
        EF->Sence_lv = 2;
        return G.pEnemy[pEm->At_em_no];
    }

    switch (Branch(pEm->L_pl, 3000, 5000, 7000))
    {
    case 0:
        if (G.Player.Routine_1)
        {
            EF->Sence_lv = 2;
            return (ENEMY_WORK*)&G.Player;
        }
        break;

    case 1:

        if (*(ULONG*)&G.Room_enemy_flg & 0x170000)
        {
            EF->Sence_lv = 2;
            return (ENEMY_WORK*)&G.Player;
        }
        break;

    case 2:
    case 3:

        if (G.Room_player_flg & 5)
        {
            EF->Sence_lv = 2;
            return (ENEMY_WORK*)&G.Player;
        }
        break;
    }

    return 0;
}

static VOID Em22_Atd_set_1(ENEMY_WORK* pEm)
{
    pEm->nOba = 2;

    pEm->Atd[0].Ofs_x = 0x2A0;
    pEm->Eff_at_r = 0x2BC;
    pEm->Atd[0].Ofs_y = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 0x250;

    pEm->Atd[0].At_h = 0x258;
    pEm->Atd[0].At_d = 0x250;
    pEm->Atd[0].D = 1000;
    pEm->Atd[0].W = 1000;

    pEm->Atd[1].Ofs_x = -0x60;
    pEm->Atd[1].Ofs_y = -0x180;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].W = 0x180;
    pEm->Atd[1].At_w = 0x180;
    pEm->Atd[1].At_h = 0x180;
    pEm->Atd[1].D = 0x180;
    pEm->Atd[1].At_d = 0x180;
}

static VOID Em22_Atd_set_2(ENEMY_WORK* pEm)
{
    pEm->nOba = 3;

    pEm->Atd[0].Ofs_x = 0x2A0;
    pEm->Atd[0].Ofs_y = -200;
    pEm->Eff_at_r = 0x1E4;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].W = 0x180;
    pEm->Atd[0].At_w = 0x180;

    pEm->Atd[0].At_h = 0x258;
    pEm->Atd[0].D = 0x180;
    pEm->Atd[0].At_d = 0x180;

    pEm->Atd[1].Ofs_x = -0x60;
    pEm->Atd[1].Ofs_y = -0x180;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].W = 0x180;
    pEm->Atd[1].At_w = 0x180;
    pEm->Atd[1].At_h = 0x180;
    pEm->Atd[1].D = 0x180;
    pEm->Atd[1].At_d = 0x180;

    pEm->Atd[2].Ofs_x = 0x400;
    pEm->Atd[2].Ofs_y = 0x70;
    pEm->Atd[2].Ofs_z = 0;
    pEm->Atd[2].W = 0x380;
    pEm->Atd[2].At_w = 0x380;
    pEm->Atd[2].At_h = 0x180;
    pEm->Atd[2].D = 0x380;
    pEm->Atd[2].At_d = 0x380;
}

static VOID Em22_Foot_set(ENEMY_WORK* pEm, ULONG Foot_no)
{
    register PARTS_W* pP_ptr;    // base parts, then the selected foot's end part
    MATRIX M;    // accumulated body-to-foot transform

    pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &M);

    pP_ptr += Foot_no * 4 + 16;
    CompM(&M, (MATRIX*)pP_ptr[-2].M, &M);
    CompM(&M, (MATRIX*)pP_ptr[-1].M, &M);
    CompM(&M, (MATRIX*)pP_ptr->M, &M);

    pEm->Pos_x -= M.t[0] - pP_ptr->Workm.t[0];
    pEm->Pos_z -= M.t[2] - pP_ptr->Workm.t[2];
}

static INT Blood_move(ENEMY_WORK* pEm, WEP_BLOOD* pWb, ULONG Front_flg)
{
    register UCHAR Bp_no;    // random pick within the Range-sized group of blood points
    register PARTS_W* pParts = (PARTS_W*)pEm->pSin_parts_ptr;    // base of the parts array
    register BLOOD_DATA* pBd;    // chosen Blood_point_tbl entry
    register ULONG No;    // blood effects left to spawn
    register ULONG Range;    // size of the point group to pick from (power of two)
    register ULONG Ofs;    // first Blood_point_tbl row of the group (Ofs_b when Front_flg is set, else Ofs_f)

    No = pWb->Num;
    Range = pWb->Range;
    if (Front_flg)
    {
        Ofs = pWb->Ofs_b;
    }
    else
    {
        Ofs = pWb->Ofs_f;
    }

    while (No)
    {
        No--;
        Bp_no = Rnd() & (Range - 1);
        pBd = &Blood_point_tbl[Ofs + Bp_no];

        Esp_call(ESP_BIT(pWb->Id, pWb->Type, pWb->Zoom), 0, &pParts[pBd->Parts_no].Workm, pBd);
    }

    EF->Dm_eff_rtn = 0;
    switch (EF->Wep_no)
    {
    case ITEM_01:
    case ITEM_02:
    case ITEM_03:
    case ITEM_04:
    case ITEM_05:
    case ITEM_06:
    case ITEM_07:
    case ITEM_08:
    case ITEM_09:
    case ITEM_12:
    case ITEM_13:
    case ITEM_15:
    case ITEM_18:
        break;
    case ITEM_11:
        if ((UCHAR)pParts->Poly_rgb != 0x48)
        {
            Color_chg(pEm, 0x16, 0x58, 0x58, 0x58);
        }
        break;

    case ITEM_14:
        Dm_eff_spark(pEm);

    case ITEM_10: case ITEM_16: case ITEM_17: case ITEM_19:
        Color_chg(pEm, 0x16, 0x48, 0x48, 0x48);
        break;
    }
}

static VOID Dm_eff_spark(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = (PARTS_W*)pEm->pSin_parts_ptr;    // base of the parts array
    register MATRIX* pMat;    // world matrix of the spark point's part
    static DM_ESP2* pEsp2;    // cursor into Spark_tbl, kept across frames while the effect runs
    ULONG has_next;           // Next_flg bit 0 of the current spark point: another one follows

    if (EF->Dm_eff_rtn == 0)
    {
        pEsp2 = Spark_tbl;
        EF->Dm_eff_func = Dm_eff_spark;
        EF->Dm_eff_rtn++;
        return;
    }

    do
    {
        if (!(pEsp2->Next_flg & 2))
        {
            pMat = &pParts[pEsp2->Parts].Workm;
            Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), Rnd() * 2 + 0x1000), 0, pMat, pEsp2);
        }
        has_next = pEsp2->Next_flg & 1;

        pEsp2++;
    }
    while (has_next);
    if (EF->Dm_eff_rtn == 16)
    {
        EF->Dm_eff_func = 0;
    }
    EF->Dm_eff_rtn++;
}

static VOID Gunarea_chg(ENEMY_WORK* pEm, ULONG Id)
{
    switch (Id)
    {
    case 0:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | EM_BE_HIT_PART2;
        break;
    case 1:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | (EM_BE_HIT_PART1 | EM_BE_HIT_PART2);
        break;
    case 2:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | EM_BE_HIT_PART1;
        break;
    case 3:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        break;
    case 4:
        if (G.Player.Type == ITEM_07 || G.Player.Type == ITEM_08)
        {
            pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        }
        else
        {
            pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | EM_BE_HIT_PART0;
        }
        break;
    case 5:
        pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
        break;
    }
}

static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b)
{
    register PARTS_W* pParts = (PARTS_W*)pEm->pSin_parts_ptr;    // base of the parts array
    register ULONG i;    // loop index

    for (i = 0; i < Num; i++)
    {
        pParts[i].Poly_rgb = (pParts[i].Poly_rgb & 0xFF000000) | (b << 16 | g << 8 | r);
    }
}
