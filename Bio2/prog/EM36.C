/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM36.C
 */
/*
    this overlay links into two retail slots from the same source, 0x19 and
    0x37; only the enemy-number-specific entry names differ (Em136/Em236,
    Pldamege_Em136/Pldamege_Em236, Pldie_Em136/Pldie_Em236), selected by
    OVL_37. several byte fields are written together as one word
*/
#include "EM36.H"

// Em36 work variables kept in the enemy's generic Free[] area
#define EF ((EM36_FREE*)ENEMY_FREE(pEm))
// T1 is read as a signed byte
#define EF_T1S (*(SCHAR*)&EF->T1)

// ---- objects defined in other translation units ----
extern GLOBAL G;
extern MATRIX GsIDMATRIX;

// ---- functions of this translation unit ----

// ---- data ----
static SHORT Em36_pos_y;
static USHORT Em23_life = 300;
static USHORT Em23_life_easy = 300;
static USHORT Em2a_life[10] =
{
    250, 450, 300, 300, 220, 300, 400, 300, 400, 350
};
static USHORT Em2a_life_easy[10] =
{
    180, 340, 220, 240, 175, 240, 310, 240, 310, 300
};
// a second complete life-value set follows (selected by G.System_flg & SYS_ALT_DATA_SET);
// second-set names are unverified; none is referenced by this unit
static USHORT Em2b_life = 0xFA;
static USHORT Em2b_life_easy = 0xC8;
static USHORT Em23_life_flg40 = 0xF0;
static USHORT Em23_life_easy_flg40 = 0xF0;
static USHORT Em2a_life_flg40[10] = { 0xFA, 0x1C2, 0x12C, 0x12C, 0xDC, 0x12C, 0x190, 0x12C, 0x190, 0x15E };
static USHORT Em2a_life_easy_flg40[10] = { 0xB4, 0x154, 0xDC, 0xF0, 0xAF, 0xF0, 0x136, 0xF0, 0x136, 0x12C };
static USHORT Em2b_life_flg40 = 0xFA;
static USHORT Em2b_life_easy_flg40 = 0xC8;
static CODE_PTR Em36_routine_0[8] = { &Em36_Init, &Em36_Move, &Em36_Damage, &Em36_Die, &Em36_Scenario, 0, 0, &Em36_Dead };
static UCHAR Em36_Me3_0[10] =
{
    9, 3, 4, 122, 123, 133, 150, 194, 201, 205
};
static UCHAR Em36_Me4_0[3] =
{
    2, 218, 219
};
static UCHAR Em36_Me3_1[9] =
{
    8, 0, 1, 2, 59, 60, 97, 189, 190
};
static UCHAR Em36_Me4_1[5] =
{
    4, 39, 53, 91, 92
};
static MEDAMA Em36_Me[2] =
{
    { 0, 0, 0, 0, 0, 0, 0, 0, Em36_Me3_0, Em36_Me4_0, 2, 15, -15, 15, -15 },
    { 0, 0, 0, 0, 0, 0, 0, 0, Em36_Me3_1, Em36_Me4_1, 2, 15, -15, 15, -15 }
};
static CODE_PTR Em36_Move_type[1] = { &Em36_Move_type00 };
static CODE_PTR Em36_mv_br_type00[5] = { &Em36_mv00_br, &Em36_mv01_br, &Em36_mv02_br, &Em36_mv03_br, &Em36_mv04_br };
static CODE_PTR Em36_mv_type00[5] = { &Em36_mv00, &Em36_mv01, &Em36_mv02, &Em36_mv03, &Em36_mv04 };
// Em36_set_em37_1set mode per Timer3 row and random column
static ULONG Em36_mv03_set_tbl[8][2] =
{
    { 0x301, 0x301 }, { 0xD01, 0xD01 }, { 0x301, 0x301 }, { 0xD01, 0x301 },
    { 0xD01, 0x301 }, { 0xD01, 0xD01 }, { 0xD01, 0xD01 }, { 0x301, 0xD01 }
};
static UCHAR Em36_Dm_cnt[18] =
{
    5, 5, 5, 5, 14, 20, 14, 20, 14, 14, 14, 5, 5, 20, 1, 1,
    20, 1
};
// Em36_die00 effect spline points (x, y, z, pad)
static SHORT Em36_die_pos_tbl[4][4] =
{
    { 1903, -1046, -2310, 0 }, { 1703, -2646, -750, 0 }, { 2393, -546, 1410, 0 }, { 1443, -2266, 1410, 0 }
};
static CODE_PTR Em36_sce[] = { };
static CODE_PTR Pldamage_Em36_tbl[1] = { &Em36_pldm00 };
static CODE_PTR Pldie_Em36_tbl[1] = { &Em36_pldie00 };
static JH_TBL G5a_jh0_tbl[186] =
{
    { 43, 4096 }, { 44, 4096 }, { 161, 4096 }, { 183, 4096 }, { 157, 4096 }, { 158, 4096 },
    { 159, 4096 }, { 180, 4096 }, { 178, 4096 }, { 179, 4096 }, { 177, 4096 }, { 176, 4096 },
    { 175, 4096 }, { 122, 4096 }, { 123, 4096 }, { 124, 4096 }, { 181, 4096 }, { 125, 4096 },
    { 182, 4096 }, { 142, 4096 }, { 141, 4096 }, { 140, 4096 }, { 191, 4096 }, { 187, 4096 },
    { 186, 4096 }, { 189, 4096 }, { 190, 4096 }, { 188, 4096 }, { 184, 4096 }, { 185, 4096 },
    { 121, 3414 }, { 156, 3414 }, { 42, 3414 }, { 174, 3414 }, { 139, 3414 }, { 120, 2730 },
    { 155, 2730 }, { 41, 2730 }, { 173, 2730 }, { 138, 2730 }, { 85, 2048 }, { 119, 2048 },
    { 154, 2048 }, { 40, 2048 }, { 172, 2048 }, { 137, 2048 }, { 103, 2048 }, { 84, 1366 },
    { 118, 1366 }, { 153, 1366 }, { 39, 1366 }, { 171, 1366 }, { 136, 1366 }, { 102, 1366 },
    { 196, 1026 }, { 195, 1026 }, { 194, 1026 }, { 83, 682 }, { 117, 682 }, { 152, 682 },
    { 38, 682 }, { 170, 682 }, { 135, 682 }, { 101, 682 }, { 0, 0 }, { 1, 0 },
    { 2, 0 }, { 3, 0 }, { 4, 0 }, { 5, 0 }, { 6, 0 }, { 7, 0 },
    { 8, 0 }, { 9, 0 }, { 10, 0 }, { 11, 0 }, { 12, 0 }, { 13, 0 },
    { 14, 0 }, { 15, 0 }, { 16, 0 }, { 17, 0 }, { 18, 0 }, { 19, 0 },
    { 20, 0 }, { 21, 0 }, { 22, 0 }, { 23, 0 }, { 24, 0 }, { 25, 0 },
    { 26, 0 }, { 27, 0 }, { 28, 0 }, { 29, 0 }, { 30, 0 }, { 31, 0 },
    { 32, 0 }, { 33, 0 }, { 34, 0 }, { 35, 0 }, { 36, 0 }, { 37, 0 },
    { 45, 0 }, { 46, 0 }, { 47, 0 }, { 48, 0 }, { 49, 0 }, { 50, 0 },
    { 51, 0 }, { 52, 0 }, { 53, 0 }, { 54, 0 }, { 55, 0 }, { 56, 0 },
    { 57, 0 }, { 58, 0 }, { 59, 0 }, { 60, 0 }, { 61, 0 }, { 62, 0 },
    { 63, 0 }, { 64, 0 }, { 65, 0 }, { 66, 0 }, { 67, 0 }, { 68, 0 },
    { 69, 0 }, { 70, 0 }, { 71, 0 }, { 72, 0 }, { 73, 0 }, { 74, 0 },
    { 75, 0 }, { 76, 0 }, { 77, 0 }, { 78, 0 }, { 79, 0 }, { 80, 0 },
    { 81, 0 }, { 82, 0 }, { 92, 0 }, { 93, 0 }, { 94, 0 }, { 95, 0 },
    { 96, 0 }, { 97, 0 }, { 98, 0 }, { 99, 0 }, { 100, 0 }, { 109, 0 },
    { 110, 0 }, { 111, 0 }, { 112, 0 }, { 113, 0 }, { 114, 0 }, { 115, 0 },
    { 116, 0 }, { 126, 0 }, { 127, 0 }, { 128, 0 }, { 129, 0 }, { 130, 0 },
    { 131, 0 }, { 132, 0 }, { 133, 0 }, { 134, 0 }, { 143, 0 }, { 144, 0 },
    { 145, 0 }, { 146, 0 }, { 147, 0 }, { 148, 0 }, { 149, 0 }, { 150, 0 },
    { 151, 0 }, { 160, 0 }, { 162, 0 }, { 163, 0 }, { 164, 0 }, { 165, 0 },
    { 166, 0 }, { 167, 0 }, { 168, 0 }, { 169, 0 }, { 197, 0 }, { 198, 0 }
};
static JH_HEAD G5a_jh0_head[1] =
{
    { 1, 0, 186, 0, 0, 0, 0, { -2146, -807, 0, 0 }, 0, 0, 0, 0, { 0, 0, 0, 0 }, G5a_jh0_tbl }
};
static JH_TBL G5a_jh1_tbl[13] =
{
    { 86, 0 }, { 87, 0 }, { 88, 0 }, { 89, 0 }, { 90, 0 }, { 91, 0 },
    { 104, 0 }, { 105, 0 }, { 106, 0 }, { 107, 0 }, { 108, 0 }, { 193, 0 },
    { 192, 0 }
};
static JH_HEAD G5a_jh1_head[1] =
{
    { 1, 3, 13, 0, 0, 0, 0, { -2146, -807, 0, 0 }, 0, 0, 0, 0, { -800, -500, 0, 0 }, G5a_jh1_tbl }
};
static CHAR Em36_iki[64] =
{
    12, 23, 35, 43, 51, 60, 66, 71, 75, 79, 82, 86, 89, 92, 94, 96,
    97, 98, 99, 100, 99, 98, 97, 96, 94, 92, 89, 87, 85, 83, 80, 78,
    75, 72, 68, 65, 62, 58, 54, 49, 44, 39, 34, 29, 24, 19, 13, 7,
    0, -6, -15, -11, -26, -30, -32, -34, -35, -35, -34, -31, -25, -20, -10, 0
};
static CODE_PTR Em37_K_tbl[6] = { &Em37_K_mv00, &Em37_K_mv01, &Em37_K_mv02, &Em37_K_mv03, &Em37_K_mv04, &func_80104B94 };    // sixth state
static SHORT Em37_K_mv03_tbl[110] =
{
    -15, -30, -50, -70, -60, -30, 0, 31, 64, 99, 136, 175,
    215, 257, 301, 341, 384, 414, 440, 460, 467, 473, 478, 482,
    478, 490, 483, 497, 488, 503, 492, 506, 493, 508, 493, 509,
    494, 511, 496, 512, 497, 511, 497, 511, 496, 510, 495, 510,
    495, 509, 494, 508, 493, 507, 492, 506, 491, 505, 490, 504,
    489, 503, 488, 502, 487, 500, 485, 473, 461, 449, 437, 425,
    410, 400, 390, 380, 370, 358, 344, 330, 315, 300, 285, 270,
    256, 240, 222, 202, 183, 168, 150, 135, 110, 95, 80, 65,
    50, 38, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    SHORT Dir;
    SVECTOR Sv;
    PARTS_W* pP_ptr;    // folded away: no distinct instruction touches this pointer

    if (!(G.Stop_flg & 0x20000000))
    {
        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (EF->Etc_flg & EM36_ETC_DM_TIMER)
        {
            if (EF->Dm_timer0-- <= 0)    // tests the pre-decrement value (== 0 for this unsigned byte)
            {
                if (EF->Dm_cnt)
                {
                    EF->Dm_cnt--;
                }
                EF->Dm_timer0 = 15;
                if (!EF->Dm_cnt)
                {
                    EF->Etc_flg &= ~EM36_ETC_DM_TIMER;
                }
            }
        }

        Em36_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        if (EF->Kuchi_at_timer)
        {
            EF->Kuchi_at_timer--;
        }

        if (!(EF->Etc_flg & EM36_ETC_CORE_FIXED))
        {
            if (!(pEm->Move_cnt & 0xF))
            {
                Em36_core_set_dest(0, 15 - Rnd() % 30, 15 - Rnd() % 30);
            }

            if ((pEm->Move_cnt & 0xF) == 7)
            {
                Em36_core_set_dest(1, 15 - Rnd() % 30, 15 - Rnd() % 30);
            }
        }

        Em36_core_me_mv(pEm, 0);
        Em36_core_me_mv(pEm, 1);

        Em36_mv_quake(pEm);

        Em36_die_wait(pEm);

        Em_seq_sound(pEm);

        Em37_K(pEm, &pEm->pSin_parts_ptr[2]);

        Dir = 0;
        pEm->pEnemy_ptr = (ULONG*)&G.Player;
        Rot_neck_em_n(pEm, pEm->Cdir_y, &Dir);
        Dir &= 0xFFF;
        if (Dir > 0x800)
        {
            Dir -= 0xFFF;
        }
        pP_ptr = pEm->pSin_parts_ptr + 1;
        pP_ptr->Cdir_y += Dir;
        RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);
        pP_ptr->Cdir_y -= Dir;

        Oba_set_ofs(pEm, &pEm->Pos_x);

        pEm->At_em_no = 0xFF;

        Oba_ck_hit(G.pEnemy[0], pEm);
    }
}

static VOID Em36_after(ENEMY_WORK* pEm)
{
    G5a_Jh_move(pEm);
}

static VOID Em36_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr, *pO_ptr;
    SVECTOR Sv;
    MATRIX M;    // folded away: no distinct instruction touches this pointer
    *(LONG*)&pEm->Routine_0 = 1;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;

    // 600, 400 in easy mode, inside the System_flg & SYS_ALT_DATA_SET second life set with identical arms;
    // the two-armed if/else ends the CSE path so no G-relative base register survives into the body
    if (G.System_flg & SYS_ALT_DATA_SET)
    {
        pEm->Life = 600;
        if (G.System_flg & SYS_EASY_MODE)
        {
            pEm->Life = 400;
        }
    }
    else
    {
        pEm->Life = 600;
        if (G.System_flg & SYS_EASY_MODE)
        {
            pEm->Life = 400;
        }
    }
    pEm->D_life_u = -126;
    pEm->D_life_c = -126;
    pEm->D_life_d = -126;

    pEm->Cdir_y = 0;

    pP_ptr = pEm->pSin_parts_ptr + 1;
    pEm->Neck_flg = NECK_FLG_DISABLE;
    pEm->Neck_no = 1;
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 8;
    pP_ptr->Free[3] = 8;
    pP_ptr->Free[4] = 0xD4;
    pP_ptr->Free[5] = 0xD4;

    EF->_R0 = 0;
    EF->_R1 = 0;
    EF->_R2 = 0;
    EF->T0 = 0;
    EF->T1 = 0;
    EF->Q0_t = 0;
    EF->Q1_t = 0;
    EF->Q_timer = 0;
    EF->Syoku_flg = 0;
    EF->Kuchi_at_timer = 0;
    pEm->L_pl = 30000;

    Em36_Me[0].Tate = 0;
    Em36_Me[0].Yoko = 0;
    Em36_Me[0].Tate_d = 0;
    Em36_Me[0].Yoko_d = 0;
    Em36_Me[0].Tate_mv = 0;
    Em36_Me[0].Yoko_mv = 0;
    Em36_Me[0].Tate_a = 0;
    Em36_Me[0].Yoko_a = 0;

    Em36_Me[1].Tate = 0;
    Em36_Me[1].Yoko = 0;
    Em36_Me[1].Tate_d = 0;
    Em36_Me[1].Yoko_d = 0;
    Em36_Me[1].Tate_mv = 0;
    Em36_Me[1].Yoko_mv = 0;
    Em36_Me[1].Tate_a = 0;
    Em36_Me[1].Yoko_a = 0;

    pEm->Be_flg |= 8;

    pEm->nOba = 2;
    pEm->Atd[0].Ofs_x = -2000;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 6000;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].At_d = 6000;
    pEm->Atd[0].W = 6000;
    pEm->Atd[0].D = 6000;

    pEm->Atd[1].Ofs_x = 2200;
    pEm->Atd[1].Ofs_y = -1500;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].At_w = 1300;
    pEm->Atd[1].At_h = 1500;
    pEm->Atd[1].At_d = 1300;
    pEm->Atd[1].W = 1300;
    pEm->Atd[1].D = 1300;

    pEm->Be_flg |= 2;

    pEm->Eff_at_r = 0x1644;

    pEm->Be_flg |= 0xC000000;

    *(LONG*)&pEm->Move_no = 0;
    Joint_move(pEm, Kan, Seq, 0x100);

    G.pPldamage_Em[pEm->Id - 0x10] = EM_PLDM;
    G.pPldie_Em[pEm->Id - 0x10] = EM_PLDIE;

    pEm->Be_flg |= 4;

    Kage_work_set(&pEm->pKage_work, 0, 0xFA00FA0, 0, &pEm->pSin_parts_ptr->Workm.t[0]);

    pEm->pSin_parts_ptr->Be_flg |= 0x4000;
    if (!G.pEnemy[3]->Pos_y)
    {
        G.pFree_work = (UCHAR*)G5a_Jh_init(pEm, (ULONG)G.pFree_work);
    }

    pEm->pTafter_func = Em36_after;

    pP_ptr = pEm->pSin_parts_ptr + 2;
    pO_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg = 1;

    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = (ULONG*)pO_ptr;
    pP_ptr->Pos_x = 1800;
    pP_ptr->Pos_y = 4500;
    pP_ptr->Pos_z = 0;

    pP_ptr = pEm->pSin_parts_ptr + 3;
    pO_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg = 1;
    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = (ULONG*)pO_ptr;
    pP_ptr->Pos_x = 800;
    pP_ptr->Pos_y = 500;
    pP_ptr->Pos_z = 0;

    pP_ptr = pEm->pSin_parts_ptr + 4;
    pO_ptr = pEm->pSin_parts_ptr + 2;
    pP_ptr->Be_flg = 1;
    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = (ULONG*)pO_ptr;
    pP_ptr->Pos_x = 1698;
    pP_ptr->Pos_y = -1398;
    pP_ptr->Pos_z = 0;

    pP_ptr = pEm->pSin_parts_ptr + 5;
    pP_ptr->Be_flg = 1;
    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = (ULONG*)pO_ptr;
    pP_ptr->Pos_x = 1432;
    pP_ptr->Pos_y = -2691;
    pP_ptr->Pos_z = 1023;

    pP_ptr = pEm->pSin_parts_ptr + 6;
    pP_ptr->Be_flg = 1;
    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = (ULONG*)pO_ptr;
    pP_ptr->Pos_x = 1430;
    pP_ptr->Pos_y = -2284;
    pP_ptr->Pos_z = -2078;

    pP_ptr = pEm->pSin_parts_ptr + 2;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
    ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
    Sa_parts_allmv(pEm, pP_ptr);

    pEm->Routine_1 = 2;
}

static VOID Em36_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em36_Move_type[pEm->Type & 0x3F](pEm, Kan, Seq);
}

static VOID Em36_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if ((EF->Etc_flg & (EM36_ETC_ROUTINE_BUSY | EM36_ETC_DYING)) == EM36_ETC_DYING)
    {
        *(LONG*)&pEm->Routine_0 = 3;
        return;
    }

    Em36_mv_br_type00[pEm->Routine_1](pEm);

    Em36_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em36_mv00_br(ENEMY_WORK* pEm)
{
    ULONG LL;
    SHORT Ck;    // folded away: no distinct instruction touches this value
    LL = pEm->L_pl;

    Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);

    if (pEm->Pos_x > 9000 && LL < 6000 && !Ck && !G.Player.Damage_cnt && G.Player.Life <= 0 && !(EF->Etc_flg & EM36_ETC_DYING))
    {
        *(LONG*)&pEm->Routine_0 = 0x401;
        Pl_life_down(500, 0);
        G.Player.Damage_cnt |= 0x80;
        EF->_R0 = 4;
        EF->_R1 = 0;
        G.System_flg |= SYS_DIE_BLOOD;
    }
}

static VOID Em36_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG i, j;
    UCHAR Ok_no[4];
    UCHAR Ok_num;
    switch (pEm->Routine_2)
    {
    case 0:
        *(LONG*)&pEm->Move_no = 0x1F0000;
        pEm->Routine_2 = 1;

        pEm->Timer0 = (Rnd() & 0x1F) + 120;
        pEm->Timer3 = 0;

        if (pEm->Pos_x < 8000 || pEm->L_pl > 11000)    // also when far away
        {
            i = 4;
            j = 0;
            Ok_num = 0;
            do
            {
                if (!((EF->Syoku_flg >> j) & 1))
                {
                    if (!((EF->Syoku_flg >> (j + 4)) & 1))
                    {
                        Ok_no[Ok_num] = j;
                        Ok_num++;
                    }
                }

                j++;
            } while (--i);

            if (Ok_num == 4)
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                break;
            }
            pEm->Timer3 = 1;
            pEm->Timer0 = 10;
        }

        pEm->Timer2 = (Rnd() >> (Rnd() & 3)) & 7;    // picks the row
        if (pEm->L_pl < 7000)
        {
            pEm->Timer2 = 0;
        }

    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x80))
        {
            if (Rnd() & 3)
            {
                Snd_se_enem(9, pEm);
            }
        }

        if (!(pEm->Timer0 & 0xF) && !(pEm->Timer3 & 1))
        {
            i = 4;
            j = 0;
            Ok_num = 0;
            do
            {
                if (!((EF->Syoku_flg >> j) & 1))
                {
                    if (!((EF->Syoku_flg >> (j + 4)) & 1))
                    {
                        Ok_no[Ok_num] = j;
                        Ok_num++;
                    }
                }

                j++;
            } while (--i);

            if (Ok_num)
            {
                if (pEm->L_pl < 7000)
                {
                    pEm->Timer2 = 0;
                }
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], Em36_mv03_set_tbl[(SCHAR)pEm->Timer2][(Rnd() >> (Rnd() & 3)) & 1]);
            }
        }

        if (pEm->Timer0)
        {
            pEm->Timer0--;

            if (pEm->Timer0)
            {
                break;
            }
        }
        pEm->Timer3 |= 1;

        i = 4;
        j = 0;
        Ok_num = 0;
        do
        {
            if (!((EF->Syoku_flg >> j) & 1))
            {
                if ((EF->Syoku_flg >> (j + 4)) & 1)
                {
                    Ok_num++;
                }
            }

            j++;
        } while (--i);

        if (!Ok_num)
        {
            *(LONG*)&pEm->Routine_0 = 0x301;

            if ((Rnd() & 3) && pEm->Pos_x < 10000)
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
            }

            if (pEm->L_pl > 10000)
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
            }

            if (pEm->Pos_x > 9000 && !(Rnd() & 1))
            {
                *(LONG*)&pEm->Routine_0 = 0x301;
            }

            if (pEm->Pos_x < 7000 && !(Rnd() & 1))
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
            }
        }
    }
}

static VOID Em36_mv01_br(ENEMY_WORK* pEm)
{
    // empty; no branch/transition logic
}

static VOID Em36_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em36_mv01[4][4] = { { 0, 2, 1, 3 }, { 1, 2, 3, 0 }, { 3, 0, 2, 1 }, { 3, 1, 2, 0 } };

    EF->Etc_flg |= EM36_ETC_ROUTINE_BUSY;

    switch (pEm->Routine_2)
    {
    case 0:
        *(LONG*)&pEm->Move_no = 0x1F0005;
        pEm->Routine_2 = 1;

        Em36_set_em37_all(0xB01);

        Snd_se_enem(10, pEm);

        pEm->Timer3 = (Rnd() >> (Rnd() & 3)) & 3;

    case 1:
        if (!pEm->Move_cnt)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][0], 0xB01);
        }

        if (pEm->Move_cnt == 7)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][1], 0xB01);
        }

        if (pEm->Move_cnt == 10)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][2], 0xB01);
        }

        if (pEm->Move_cnt == 15)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][3], 0xB01);
        }

        if (pEm->Move_cnt == 55)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][0], 0x70B01);

            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][2], 0x70B01);

            Snd_se_enem(9, pEm);
        }

        if (pEm->Move_cnt == 61)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][1], 0x70B01);

            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][3], 0x70B01);
        }

        if (pEm->Move_cnt == 90)
        {
            Snd_se_enem(11, pEm);
        }

        Spd_get(pEm, Kan, Seq, 0);
        pEm->Spd_x += pEm->Spd_x >> 1;
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);

        if (pEm->Pos_x < 12000)
        {
            Add_speedXZ(pEm, 0);
        }

        break;

    case 2:
        *(LONG*)&pEm->Move_no = 0x1F0002;
        pEm->Routine_2 = 3;

        Snd_se_enem(10, pEm);

    case 3:
        Joint_move(pEm, Kan, Seq, 0x80);
        if (pEm->Move_cnt == 85)    // ends on frame 85, not on the Joint_move result
        {
            *(LONG*)&pEm->Routine_0 = 1;

            EF->Etc_flg &= ~EM36_ETC_ROUTINE_BUSY;
        }

        if (pEm->Move_cnt == 25)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][0], 0x90B01);

            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][2], 0x90B01);

            Snd_se_enem(9, pEm);
        }
        if (pEm->Move_cnt == 15)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][1], 0x90B01);

            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][3], 0x90B01);
        }
    }
}

static VOID Em36_mv02_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;
    ENEMY_WORK* pKem;
    GLOBAL* pG;
    LONG Ck;
    pG = &G;

    switch (pEm->Routine_2)
    {
    case 0:
        *(LONG*)&pEm->Move_no = 0x1F0001;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        pP_ptr = pEm->pSin_parts_ptr + 2;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[12] = 0;

        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = 1;
            pEm->Be_flg &= ~2;

            pEm->Pos_x = -9000;
            pEm->Pos_z = -23400;
            pEm->Timer0 = 0;

            pP_ptr = pEm->pSin_parts_ptr;
            Em36_pos_y = pP_ptr->Pos_y;

            EF->_R0 = 3;
            EF->_R1 = 0;

            Snd_se_enem(10, pEm);
        }

        break;

    case 1:
        pEm->Timer0++;

        if (pEm->Timer0 == 10)
        {
            pKem = pG->pEnemy[3];
            pKem->Routine_2 = 1;
            pP_ptr = pKem->pSin_parts_ptr;
            pP_ptr->Size_x = 0;
        }
        if (pEm->Timer0 == 30)
        {
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = 1;
            pP_ptr = pKem->pSin_parts_ptr;
            pP_ptr->Size_x = 0;
        }
        if (pEm->Timer0 == 40)
        {
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = 1;
            pP_ptr = pKem->pSin_parts_ptr;
            pP_ptr->Size_x = 0;

            Snd_se_enem(9, pEm);
        }

        if (pEm->Timer0 == 90)
        {
            pEm->Routine_2 = 2;

            pKem = pG->pEnemy[3];
            pKem->Routine_2 = 6;
            pKem = pG->pEnemy[4];
            pKem->Routine_2 = 6;
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = 6;
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = 6;

            Snd_se_enem(11, pEm);

            Snd_se_enem(10, pEm);
        }
        break;

    case 2:
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);

        pP_ptr = pEm->pSin_parts_ptr;
        Ck = pP_ptr->Pos_y - Em36_pos_y;

        Ck = (ULONG)(Ck * 8830) >> 12;    // unsigned shift (srl); case 6 uses a signed shift (sra)

        ((SHORT*)pP_ptr[2].pSa_dat_head)[8] = Ck;

        break;

    case 3:
        pEm->Timer0 = 0;
        pEm->Routine_2 = 4;
        *(LONG*)&pEm->Move_no = 0x1F0003;

        Snd_se_enem(9, pEm);

    case 4:
        Joint_move(pEm, Kan, Seq, 0x80);

        if (pEm->Timer0 == 30)
        {
            pKem = pG->pEnemy[3];
            pKem->Routine_2 = 8;
            pKem = pG->pEnemy[4];
            pKem->Routine_2 = 8;
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = 8;
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = 8;

            Snd_se_enem(0, pEm);
        }

        pEm->Timer0++;

        if (pEm->Timer0 == 90)
        {
            pEm->Routine_2 = 5;
            pEm->Timer0 = 0;

            Snd_se_enem(10, pEm);
        }
        break;

    case 5:
        Joint_move(pEm, Kan, Seq, 0x80);

        if (pEm->Timer0 == 20)
        {
            pKem = pG->pEnemy[3];
            *(LONG*)&pKem->Routine_0 = 0x901;

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 40)
        {
            pKem = pG->pEnemy[4];
            *(LONG*)&pKem->Routine_0 = 0x901;

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 45)
        {
            pKem = pG->pEnemy[5];
            *(LONG*)&pKem->Routine_0 = 0x901;

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 56)
        {
            pKem = pG->pEnemy[6];
            *(LONG*)&pKem->Routine_0 = 0x901;

            Snd_se_enem(0, pEm);
        }

        pEm->Timer0++;

        if (pEm->Timer0 == 110)
        {
            pEm->Routine_2 = 6;
            pEm->Timer0 = 0;
            *(LONG*)&pEm->Move_no = 0x1F0004;

            pKem = pG->pEnemy[3];
            pKem->Routine_2 = 7;
            pKem = pG->pEnemy[4];
            pKem->Routine_2 = 7;
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = 7;
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = 7;

            Snd_se_enem(11, pEm);
        }

        break;

    case 6:
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);

        pP_ptr = pEm->pSin_parts_ptr;
        Ck = pP_ptr->Pos_y - Em36_pos_y;

        if (Ck)
        {
            Ck = (Ck * 8830) >> 12;
        }

        ((SHORT*)pP_ptr[2].pSa_dat_head)[8] = Ck;

        break;

    case 7:
        pP_ptr = pEm->pSin_parts_ptr + 2;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;

        *(LONG*)&pEm->Move_no = 0x1F0002;
        pEm->Routine_2 = 8;

        pKem = pG->pEnemy[3];
        pKem->Routine_2 = 9;
        pKem = pG->pEnemy[4];
        pKem->Routine_2 = 9;
        pKem = pG->pEnemy[5];
        pKem->Routine_2 = 9;
        pKem = pG->pEnemy[6];
        pKem->Routine_2 = 9;

        Snd_se_enem(10, pEm);

    case 8:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        break;

    case 9:
        *(LONG*)&pEm->Move_no = 0x1F0000;
        pEm->Routine_2 = 10;
        pEm->Timer0 = 0;

        Snd_se_enem(9, pEm);

    case 10:
        Joint_move(pEm, Kan, Seq, 0x80);

        if (pEm->Timer0 == 20)
        {
            pKem = pG->pEnemy[3];
            *(LONG*)&pKem->Routine_0 = 0xA01;

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 35)
        {
            pKem = pG->pEnemy[5];
            *(LONG*)&pKem->Routine_0 = 0xA01;

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 40)
        {
            pKem = pG->pEnemy[4];
            *(LONG*)&pKem->Routine_0 = 0xA01;

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 50)
        {
            pKem = pG->pEnemy[6];
            *(LONG*)&pKem->Routine_0 = 0xA01;

            Snd_se_enem(0, pEm);
        }

        pEm->Timer0++;

        if (pEm->Timer0 == 110)
        {
            pEm->Routine_2 = 11;
        }
        break;

    case 11:
        *(LONG*)&pEm->Move_no = 0x1F0002;
        pEm->Routine_2 = 12;

        pKem = pG->pEnemy[3];
        *(LONG*)&pKem->Routine_0 = 0x40A01;

        pKem = pG->pEnemy[5];
        *(LONG*)&pKem->Routine_0 = 0x40A01;

        Snd_se_enem(10, pEm);

    case 12:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        break;

    case 13:
        *(LONG*)&pEm->Move_no = 0x1F0000;
        pEm->Routine_2 = 14;

        EF->_R0 = 0;
        EF->_R1 = 0;

        pEm->Timer0 = 60;

        Snd_se_enem(9, pEm);

        Em36_set_em37_all(0x601);

    case 14:
        Joint_move(pEm, Kan, Seq, 0x80);

        if ((USHORT)pEm->Timer0-- != 0)    // tests the pre-decrement value
        {
            break;
        }

        *(LONG*)&pEm->Routine_0 = 0x101;

        pEm->Neck_flg = 0;

        Snd_se_enem(10, pEm);

        Snd_se_enem(9, pEm);
    }
}

static VOID Em36_mv03_br(ENEMY_WORK* pEm)
{
    // empty; no branch/transition logic
}

static VOID Em36_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG i, j;
    UCHAR Ok_no[4];
    UCHAR Ok_num;
    EF->Etc_flg |= EM36_ETC_ROUTINE_BUSY;

    switch (pEm->Routine_2)
    {
    case 0:
        *(LONG*)&pEm->Move_no = 0x1F0002;
        pEm->Routine_2 = 1;

        pEm->Timer0 = 0;
        pEm->Timer2 = 0;

        Snd_se_enem(11, pEm);

        pEm->Timer1 = 0;
        pEm->Timer3 = (Rnd() >> (Rnd() & 3)) & 7;

    case 1:
        if (!*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer0++;
            if (pEm->Timer0 == 50)
            {
                pEm->Timer2 |= 1;
                Snd_se_enem(11, pEm);
            }
        }
        if ((SCHAR)pEm->Timer2 == 1)
        {
            pEm->Timer0--;
            if (!pEm->Timer0)
            {
                pEm->Timer2 = 2;
                Snd_se_enem(10, pEm);
            }
        }

        pEm->Spd_x = pEm->Timer0;

        if (pEm->Pos_x > 4000)
        {
            pEm->Pos_x -= pEm->Timer0;
        }

        if (Joint_move(pEm, Kan, Seq, 0x80))
        {
            *(LONG*)&pEm->Routine_0 = 1;

            EF->Etc_flg &= ~EM36_ETC_ROUTINE_BUSY;
        }

        if (!(pEm->Timer1 & 0x1F))
        {
            i = 4;
            j = 0;
            Ok_num = 0;
            do
            {
                if (!((EF->Syoku_flg >> j) & 1))
                {
                    if (!((EF->Syoku_flg >> (j + 4)) & 1))
                    {
                        Ok_no[Ok_num] = j;
                        Ok_num++;
                    }
                }

                j++;
            } while (--i);

            if (Ok_num)
            {
                if (pEm->L_pl < 7000)
                {
                    pEm->Timer3 = 0;
                }
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], Em36_mv03_set_tbl[pEm->Timer3][(Rnd() >> (Rnd() & 3)) & 1]);
            }
        }

        pEm->Timer1++;
    }
}

static VOID Em36_mv04_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;
    PARTS_W* pP_ptr;    // folded away: no distinct instruction touches this pointer
    switch (pEm->Routine_2)
    {
    case 0:
        *(LONG*)&pEm->Move_no = 0x70009;
        pEm->Routine_2 = 1;

        // no Goto00 turn toward the player here

        G.Player.pEnemy_ptr = (ULONG*)pEm;
        Set_base_pos(&G.Player, Kan, Seq, 0);

        *(LONG*)&G.Player.Routine_0 = 6;
        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

        G.Player.Damage_cnt |= 0x80;
        pEm->Damage_cnt |= 0x80;

        pEm->Be_flg |= 0x1000;
        G.Player.Be_flg |= 0x1002;

        G.Player.Timer1 = pEm->Cdir_y + 0x800;

        Snd_se_enem(6, pEm);

    case 1:
        if (pEm->Move_cnt == 10)
        {
            Snd_se_enem(7, pEm);
        }

        if (pEm->Move_cnt >= 16 && pEm->Move_cnt < 30)
        {
            pP_ptr = pEm->pSin_parts_ptr + 4;
            Sv0.vx = 0x100 - (Rnd() << 1);
            Sv0.vy = 0x100 - (Rnd() << 1);
            Sv0.vz = 0x100 - (Rnd() << 1);
            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 3) + 0x17D0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }

        Null_pos_set(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x200))
        {
            pEm->Routine_2 = 2;
        }
        break;

    case 2:
        *(LONG*)&pEm->Move_no = 0x70002;
        pEm->Routine_2 = 3;

        Snd_se_enem(10, pEm);

        pEm->Timer1 = 150;

    case 3:
        Joint_move(pEm, Kan, Seq, 0x200);

        if (pEm->Timer1)
        {
            pEm->Timer1--;
        }

        pP_ptr = pEm->pSin_parts_ptr + 2;
        if (!pEm->Timer1 && ((SHORT*)pP_ptr->pSa_dat_head)[6] < 6000)
        {
            EF->_R0 = 0;
            EF->_R1 = 0;
        }
    }
}

static VOID Em36_mv05_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_mv08_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_mv09_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_firedm(ENEMY_WORK* pEm)
{
    SVECTOR Sv0;
    PARTS_W* pP_ptr;    // folded away: no distinct instruction touches this pointer
    pP_ptr = pEm->pSin_parts_ptr + 2;
    Sv0.vx = G.Wep_hit_pos.vx - pP_ptr->Workm.t[0];
    Sv0.vy = G.Wep_hit_pos.vy - pP_ptr->Workm.t[1];
    Sv0.vz = G.Wep_hit_pos.vz - pP_ptr->Workm.t[2];
    Esp_call(0x5042710, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
    Esp_call(0x40F1000 | (Rnd() << 2), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vx += 800;
    Esp_call(0x5042710, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vx -= 800;
    Esp_call(((Rnd() << 2) + 8000) | 0x5040000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vz -= 812;
    Sv0.vy += 0x100 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 8000) | 0x5040000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vz -= 412;
    Sv0.vy += 0x100 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 4000) | 0x5040000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vz += 2036;
    Sv0.vy += 0x100 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 8000) | 0x5040000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vz += 412;
    Sv0.vy += 0x100 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 4000) | 0x5040000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
}

static VOID Em36_ryudm(ENEMY_WORK* pEm)
{
    SVECTOR Sv0;
    PARTS_W* pP_ptr;    // folded away: no distinct instruction touches this pointer
    pP_ptr = pEm->pSin_parts_ptr + 2;
    Sv0.vx = G.Wep_hit_pos.vx - pP_ptr->Workm.t[0];
    Sv0.vy = G.Wep_hit_pos.vy - pP_ptr->Workm.t[1];
    Sv0.vz = G.Wep_hit_pos.vz - pP_ptr->Workm.t[2];
    Esp_call(((Rnd() << 2) + 10096) | 0x40F0000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
    Sv0.vx += 800;
    Esp_call(((Rnd() << 2) + 10000) | 0x40F0000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vx -= 800;
    Sv0.vz -= 612;
    Esp_call(((Rnd() << 2) + 8000) | 0x40F0000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
    Sv0.vz += 1224;
    Sv0.vy += 0x100 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 8000) | 0x40F0000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vz += (Rnd() << 1) - 868;
    Sv0.vy += 0x100 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 6000) | 0x40F0000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
    Sv0.vz += 0x100 - (Rnd() << 1);
    Sv0.vy += 0x100 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 6000) | 0x40F0000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
}

static VOID Em36_bomdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv0;
    PARTS_W* pP_ptr;    // folded away: no distinct instruction touches this pointer
    pP_ptr = pEm->pSin_parts_ptr + 2;
    Sv0.vx = G.Wep_hit_pos.vx - pP_ptr->Workm.t[0];
    Sv0.vy = G.Wep_hit_pos.vy - pP_ptr->Workm.t[1];
    Sv0.vz = G.Wep_hit_pos.vz - pP_ptr->Workm.t[2];
    Esp_call(0x5042710, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
    Esp_call(((Rnd() << 2) + 0x1000) | 0x40F0000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
}

static VOID Em36_spdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv;
    PARTS_W* pP_ptr;
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x1091 - (Rnd() << 1);
    Sv.vy = 0x934 - (Rnd() << 1);
    Sv.vz = 0x100 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 0x2838) | 0x6000000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    Esp_call(((Rnd() << 2) + 6000) | 0x40F0000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    Sv.vx = 0x1091 - (Rnd() << 1);
    Sv.vy = 0xEAC - (Rnd() << 1);
    Sv.vz = 0x510 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 0x2838) | 0x6000000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    Sv.vx = 0xD71 - (Rnd() << 1);
    Sv.vy = 0xB28 - (Rnd() << 1);
    Sv.vz = -0x450 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 0x2838) | 0x6000000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    Esp_call(((Rnd() << 2) + 6000) | 0x40F0000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    Sv.vx = 0x6CD - (Rnd() << 1);
    Sv.vy = 0x2F4 - (Rnd() << 1);
    Sv.vz = 0xC4 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 0x2838) | 0x6000000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr + 1;
    Sv.vx = 0x6B8 - (Rnd() << 1);
    Sv.vy = 0x2F4 - (Rnd() << 1);
    Sv.vz = 0xC4 - (Rnd() << 1);
    Esp_call(((Rnd() << 2) + 0x1A28) | 0x6000000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    Esp_call(((Rnd() << 2) + 4000) | 0x40F0000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
}

static VOID Em36_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv, Sv0;
    SHORT Ck;
    MATRIX M;
    ULONG Hit;    // hit-in-mouth flag
    // the hit point is projected along the player's facing onto the creature's front,
    // and the bomb damage does not require Damage_no < 3
    if (!pEm->Routine_2)
    {
        Hit = 0;    // hit-in-mouth flag

        Sv.vx = 0;
        Sv.vy = G.Player.Cdir_y;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 0x1000;
        Sv.vy = 0;
        ApplyMatrixSV(&M, &Sv, &Sv);

        if (Sv.vx < -64 && pEm->Routine_1 != 16 && (pEm->Routine_1 < 9 || pEm->Routine_1 > 12))
        {
            Sv0.vz = (Sv.vz * (pEm->Pos_x - -(-G.Player.Pos_x + 3183))) / Sv.vx;
            Sv0.vx = pEm->Pos_x + 3183;
            Sv0.vy = -1400;
            if (!(pEm->Damage_no % 3))
            {
                Sv.vy = -700;
            }
            if (pEm->Damage_no % 3 == 2)
            {
                Sv.vy = -2000;
            }

            Sv0.vz += G.Player.Pos_z;
            if (Sv0.vz > -20500)
            {
                Sv0.vz = -20500;
            }
            if (Sv0.vz < -26000)
            {
                Sv0.vz = -26000;
            }

            if (pEm->Routine_1 == 1)
            {
                Sv0.vz = G.Player.pSin_parts_ptr[11].Workm.t[2];
            }

            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 3) + 0x1FA0), 0, &GsIDMATRIX, &Sv0);
            Sv0.vx += 500;
            Sv0.vz -= Rnd() - 0x80;
            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x1FA0), 0, &GsIDMATRIX, &Sv0);

            if (Sv0.vz > -24000 && Sv0.vz < -22500)
            {
                Hit = 1;
            }
        }

        Ck = Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)G.Player.Pos_x, (SHORT)G.Player.Pos_z);

        if (Hit == 1)
        {
            Sv0.vx = pEm->Atd[1].X + 500;
            Sv0.vy = pEm->Atd[1].Y;
            Sv0.vz = pEm->Atd[1].Z;
            Esp_call((Rnd() << 3) + 0x1FA0, Ck, &GsIDMATRIX, &Sv0);
            Sv.vx += 500;
            Esp_call(((Rnd() << 3) + 0x1FA0) | 0x10000, Ck, &GsIDMATRIX, &Sv0);

            if (pEm->Routine_1 != Hit)
            {
                Snd_se_enem(8, pEm);
            }
        }

        if (pEm->Routine_1 == 9 || pEm->Routine_1 == 17)
        {
            Em36_bomdm(pEm);
        }

        if (pEm->Routine_1 == 10)
        {
            Em36_firedm(pEm);
        }

        if (pEm->Routine_1 == 11)
        {
            Em36_ryudm(pEm);
        }

        if (pEm->Routine_1 == 14)
        {
            Em36_spdm(pEm);
        }

        if (Em36_Dm_cnt[pEm->Routine_1 - 1] >= 11)
        {
            EF->Q_timer = 7;
        }

        if (EF->Etc_flg & EM36_ETC_ROUTINE_BUSY)
        {
            *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;

            if (pEm->Routine_0 == 1)
            {
                Em36_Move(pEm, Kan, Seq);
                return;
            }
        }
        else
        {
            EF->Dm_cnt += Em36_Dm_cnt[pEm->Routine_1 - 1];

            if (!(EF->Etc_flg & EM36_ETC_DM_TIMER))
            {
                EF->Etc_flg |= EM36_ETC_DM_TIMER;
                EF->Dm_timer0 = 15;
            }

            if (EF->Dm_cnt < 15)
            {
                *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;
                Em36_Move(pEm, Kan, Seq);
                return;
            }
            EF->Dm_cnt = 0;
            EF->Dm_timer0 = 0;
            EF->Etc_flg &= ~EM36_ETC_DM_TIMER;
        }
    }

    Em36_dm00(pEm, Kan, Seq);
}

static VOID Em36_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    EF->Etc_flg |= EM36_ETC_ROUTINE_BUSY;

    switch (pEm->Routine_2)
    {
    case 0:
        *(LONG*)&pEm->Move_no = 0x1F0008;
        pEm->Routine_2 = 1;
        Snd_se_enem(12, pEm);

    case 1:
        if (pEm->Move_cnt == 15)
        {
            Snd_se_enem(9, pEm);
        }

        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x80))
        {
            *(LONG*)&pEm->Routine_0 = 1;

            EF->Etc_flg &= ~EM36_ETC_ROUTINE_BUSY;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em36_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em36_die00(pEm, Kan, Seq);
}

static VOID Em36_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;
    SVECTOR Sv0, Sv;
    SHORT Ck;
    MATRIX M;
    ULONG i, j;
    UCHAR Ok_no[4];
    UCHAR Ok_num;
    ULONG Hit;    // hit-in-mouth flag (as Em36_Damage)
    LONG k;    // spline segment
    PARTS_W* pQ_ptr, *pR_ptr;

    // the hit block of Em36_Damage, then a six-state death: 1 effects along a
    // 4-point spline (Em36_die_pos_tbl), 2 struggle for 250 frames, 3/4 sink while the body
    // darkens and the mouth closes, 5 done
    switch (pEm->Routine_2)
    {
    case 0:
        Hit = 0;

        Sv.vx = 0;
        Sv.vy = G.Player.Cdir_y;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 0x1000;
        Sv.vy = 0;
        ApplyMatrixSV(&M, &Sv, &Sv);

        if (Sv.vx < -64 && pEm->Routine_1 != 16 && (pEm->Routine_1 < 9 || pEm->Routine_1 > 12))
        {
            Sv0.vz = (Sv.vz * (pEm->Pos_x - -(-G.Player.Pos_x + 3183))) / Sv.vx;
            Sv0.vx = pEm->Pos_x + 3183;
            Sv0.vy = -1400;

            if (!(pEm->Damage_no % 3))
            {
                Sv.vy = -700;
            }
            if (pEm->Damage_no % 3 == 2)
            {
                Sv.vy = -2000;
            }

            Sv0.vz += G.Player.Pos_z;
            if (Sv0.vz > -20500)
            {
                Sv0.vz = -20500;
            }
            if (Sv0.vz < -26000)
            {
                Sv0.vz = -26000;
            }

            if (pEm->Routine_1 == 1)
            {
                Sv0.vz = G.Player.pSin_parts_ptr[11].Workm.t[2];
            }

            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 3) + 0x1FA0), 0, &GsIDMATRIX, &Sv0);
            Sv0.vx += 500;
            Sv0.vz -= Rnd() - 0x80;
            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x1FA0), 0, &GsIDMATRIX, &Sv0);

            if (Sv0.vz > -24000 && Sv0.vz < -22500)
            {
                Hit = 1;
            }
        }

        Ck = Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)G.Player.Pos_x, (SHORT)G.Player.Pos_z);

        if (Hit == 1)
        {
            Sv0.vx = pEm->Atd[1].X + 500;
            Sv0.vy = pEm->Atd[1].Y;
            Sv0.vz = pEm->Atd[1].Z;
            Esp_call((Rnd() << 3) + 0x1FA0, Ck, &GsIDMATRIX, &Sv0);
            Sv.vx += 500;
            Esp_call(((Rnd() << 3) + 0x1FA0) | 0x10000, Ck, &GsIDMATRIX, &Sv0);

            if (pEm->Routine_1 != Hit)
            {
                Snd_se_enem(8, pEm);
            }
        }

        if (pEm->Routine_1 == 9 || pEm->Routine_1 == 17)
        {
            Em36_bomdm(pEm);
        }

        if (pEm->Routine_1 == 10)
        {
            Em36_firedm(pEm);
        }

        if (pEm->Routine_1 == 11)
        {
            Em36_ryudm(pEm);
        }

        if (pEm->Routine_1 == 14)
        {
            Em36_spdm(pEm);
        }

        EF->Q_timer = 240;

        if (EF->Etc_flg & EM36_ETC_ROUTINE_BUSY)
        {
            *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            EF->Etc_flg |= EM36_ETC_DYING;
            pEm->Life = 0;

            if (pEm->Routine_0 == 1)
            {
                Em36_Move(pEm, Kan, Seq);
            }
            else
            {
                Em36_dm00(pEm, Kan, Seq);
            }
            break;
        }

        pEm->Life = -1;
        pEm->Sce_free0 |= 2;

        *(LONG*)&pEm->Move_no = 0x1F0006;
        pEm->Routine_2 = 1;

        Snd_se_enem(10, pEm);

        pEm->Damage_cnt |= 0x80;

        pP_ptr = pEm->pSin_parts_ptr;
        i = 7;
        do
        {
            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, 0);
            pP_ptr++;
        } while (--i);

        EF->_R0 = 5;
        EF->_R1 = 0;
        pEm->Timer3 = 0;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        Snd_se_enem(13, pEm);
        Pad_vib_set1(250, 180, 0);        // Dual Shock vibration
        Pad_vib_fade_set(150, 180, 0, 250);
        Pad_vib_fade_set(10, 180, 220, 20);
        Pad_vib_fade_set(10, 220, 180, 30);
        Pad_vib_fade_set(10, 180, 220, 40);
        Pad_vib_fade_set(10, 220, 180, 50);
        Pad_vib_fade_set(10, 180, 220, 65);
        Pad_vib_fade_set(10, 220, 180, 75);
        Pad_vib_fade_set(10, 180, 220, 230);
        Pad_vib_fade_set(10, 220, 180, 240);

    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x80))
        {
            pEm->Routine_2 = 2;
            *(LONG*)&pEm->Move_no = 0x1F0007;
            pEm->Timer0 = 250;
        }

        k = pEm->Timer3 >> 4;
        if (k < 3)
        {
            Sv0.vx = Em36_die_pos_tbl[k][0];
            Sv0.vy = Em36_die_pos_tbl[k][1];
            Sv0.vz = Em36_die_pos_tbl[k][2];
            Sv.vx = Em36_die_pos_tbl[k + 1][0] - Em36_die_pos_tbl[k][0];
            Sv.vy = Em36_die_pos_tbl[k + 1][1] - Em36_die_pos_tbl[k][1];
            Sv.vz = Em36_die_pos_tbl[k + 1][2] - Em36_die_pos_tbl[k][2];
            Sv.vx = (Sv.vx / 16) * (pEm->Timer3 & 0xF);
            Sv.vy = (Sv.vy / 16) * (pEm->Timer3 & 0xF);
            Sv.vz = (Sv.vz / 16) * (pEm->Timer3 & 0xF);
            Sv0.vx += Sv.vx;
            Sv0.vy += Sv.vy;
            Sv0.vz += Sv.vz;

            pP_ptr = pEm->pSin_parts_ptr + 2;
            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 3) + 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            pEm->Timer3++;
        }

        if (pEm->Move_cnt == 60)
        {
            pEm->Timer3 = 0;
        }

        if (!(pEm->Move_cnt & 3))
        {
            i = 4;
            j = 0;
            Ok_num = 0;
            do
            {
                if (!((EF->Syoku_flg >> j) & 1))
                {
                    if (!((EF->Syoku_flg >> (j + 4)) & 1))
                    {
                        Ok_no[Ok_num] = j;
                        Ok_num++;
                    }
                }

                j++;
            } while (--i);

            if (Ok_num)
            {
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], 0xE01);
                Pad_vib_set0(3, 0);        // Dual Shock vibration
                Pad_vib_set1(15, 250, 0);
            }
        }
        break;

    case 2:
        if (Joint_move(pEm, Kan, Seq, 0x80))
        {
            *(LONG*)&pEm->Move_no = 0x1F0006;
            if (!(Rnd() & 3))
            {
                *(LONG*)&pEm->Move_no = 0x1F0008;
            }
        }

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 3;
            EF->Etc_flg |= EM36_ETC_CORE_FIXED;
            Em36_core_set_dest(0, 0, 0);
            Em36_core_set_dest(1, 0, 0);
            pQ_ptr = pEm->pSin_parts_ptr;
            pQ_ptr[2].Size_x = 0x1000;
            pQ_ptr[2].Size_y = 0x1000;
            pQ_ptr[2].Size_z = 0x1000;
            pQ_ptr[2].Be_flg |= 0x400;
            *(LONG*)&pEm->Move_no = 0x1F000A;
            Pad_vib_set1(5, 200, 0);        // Dual Shock vibration
            Pad_vib_fade_set(200, 200, 0, 5);
            Pad_vib_set0(3, 0);
            Pad_vib_set0(3, 5);
            Pad_vib_set0(2, 15);
            Pad_vib_set0(3, 60);
            Pad_vib_set0(3, 65);
            Pad_vib_set0(2, 75);
            Pad_vib_set0(3, 90);
            Pad_vib_set0(3, 95);
            Pad_vib_set0(2, 105);
            Pad_vib_set0(2, 110);
            Pad_vib_set0(2, 115);
            Pad_vib_set0(1, 120);
        }

        if (!(pEm->Move_cnt & 3))
        {
            i = 4;
            j = 0;
            Ok_num = 0;
            do
            {
                if (!((EF->Syoku_flg >> j) & 1))
                {
                    if (!((EF->Syoku_flg >> (j + 4)) & 1))
                    {
                        Ok_no[Ok_num] = j;
                        Ok_num++;
                    }
                }

                j++;
            } while (--i);

            if (Ok_num)
            {
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], 0xE01);
                Pad_vib_set0(3, 0);        // Dual Shock vibration
                Pad_vib_set1(15, 250, 0);
            }
        }
        break;

    case 3:
        if (!(pEm->Timer0 & 1))
        {
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        }

    case 4:
        if (++pEm->Timer0 & 1)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            if ((pP_ptr->Poly_rgb & 0xFF) != 0x30)
            {
                pP_ptr->Poly_rgb--;
            }
            if ((pP_ptr->Poly_rgb & 0xFF00) != 0x3000)
            {
                pP_ptr->Poly_rgb -= 0x100;
            }
            if ((pP_ptr->Poly_rgb & 0xFF0000) != 0x400000)
            {
                pP_ptr->Poly_rgb -= 0x10000;
            }

            pR_ptr = pEm->pSin_parts_ptr;
            if ((pR_ptr[2].Poly_rgb & 0xFF) != 0x30)
            {
                pR_ptr[2].Poly_rgb--;
            }
            if ((pR_ptr[2].Poly_rgb & 0xFF00) != 0x3000)
            {
                pR_ptr[2].Poly_rgb -= 0x100;
            }
            if ((pR_ptr[2].Poly_rgb & 0xFF0000) != 0x400000)
            {
                pR_ptr[2].Poly_rgb -= 0x10000;
            }
        }

        pP_ptr = pEm->pSin_parts_ptr + 2;
        Ck = 16;    // Ck (dead here) reused as the morph step
        if (((SHORT*)pP_ptr->pSa_dat_head)[10] > 0xC00)
        {
            Ck = 4;
        }
        else if (((SHORT*)pP_ptr->pSa_dat_head)[10] > 0x800)
        {
            Ck = 8;
        }
        else if (((SHORT*)pP_ptr->pSa_dat_head)[10] > 0x400)
        {
            Ck = 12;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[10] += Ck;
        if (((SHORT*)pP_ptr->pSa_dat_head)[10] > 0x1000)
        {
            pEm->Routine_2 = 5;
        }

        pP_ptr->Pos_y = 4500 - (((SHORT*)pP_ptr->pSa_dat_head)[10] * 2950) / 4096;
        pEm->Pos_y = 4500 - pP_ptr->Pos_y;
        break;

    case 5:
        break;
    }
}

static VOID Em36_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em36_sce[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em36_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em36_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em36_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // unused declaration; opens the empty block
}

VOID EM_PLDIE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldie_Em36_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em36_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;
    switch (pEm->Routine_2)
    {
    case 0:
        *(LONG*)&pEm->Move_no = 0x70000;
        pEm->Routine_2 = 1;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        Snd_se_stad(0x4010001, &pEm->Pos_x);

    case 1:
        pEm->Pos_x += (pEm->Base_pos_x - pEm->Pos_x) >> 1;
        pEm->Pos_z += (pEm->Base_pos_z - pEm->Pos_z) >> 1;

        Goto01(pEm, pEm->Timer1, 0x100);

        Joint_move(pEm, Kan, Seq, 0x200);
        if (pEm->Move_cnt == 8)
        {
            pEm->Routine_2 = 2;
            pEm->Cdir_y = pEm->Timer1;
            Snd_se_stad(0x4010001, &pEm->Pos_x);
        }
        break;

    case 2:
        G.Player.Cdir_y += 0x800;
        Null_pos_set(pEm, Kan, Seq, 0);
        G.Player.Cdir_y -= 0x800;

        if (Joint_move(pEm, Kan, Seq, 0x200))
        {
            pEm->Routine_2 = 3;
        }
    }
}

static ULONG G5a_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top)
{
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, G5a_jh0_head, Mem_top);
    return Jh_set(pEm, pEm->pSin_parts_ptr, G5a_jh1_head, Mem_top);
}

static VOID G5a_Jh_move(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;
    MATRIX Wm;    // unused: no instruction touches these bytes
    pP_ptr = pEm->pSin_parts_ptr;
    // the body and first-row part matrices are rebuilt here
    RotMatrix(&pEm->Cdir_x, pEm->M);
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &pP_ptr->Workm);
    CompM(&pP_ptr->Workm, (MATRIX*)pP_ptr[1].M, &pP_ptr[1].Workm);
    CompM(&pP_ptr->Workm, (MATRIX*)pP_ptr[2].M, &pP_ptr[2].Workm);
    CompM(&pP_ptr->Workm, (MATRIX*)pP_ptr[3].M, &pP_ptr[3].Workm);
    MulJh(pEm, pP_ptr, G5a_jh0_head);
    MulJh(pEm, pP_ptr, G5a_jh1_head);
    Jh_sort(pEm, pP_ptr);
}

static VOID Em37_K(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    Em37_K_tbl[EF->_R0](pEm, pP_ptr);

    Sa_morph_trans(pEm, pP_ptr, pP_ptr->pTmd, pP_ptr->pSa_dat_head);
}

static VOID Em37_K_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    switch (EF->_R1)
    {
    case 0:
        EF->_R1 = 1;
        EF->T0 = (Rnd() & 0x1F) + 180;
        EF->T2 = 6;
        EF->T1 = 0;

    case 1:
        if (((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] += EF->T2;

        if (EF->T2 < 162 && !EF_T1S)
        {
            EF->T2 += 6;
            if (EF->T2 >= 162)
            {
                EF->T1 = 1;
                EF->T2 = 162;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 8000)
        {
            EF->T2 -= 6;
            if (EF->T2 < 0)
            {
                EF->_R1 = 2;

                EF->T2 = 8;
                EF->T1 = 0;
            }
        }

        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T2;

        if (EF->T2 < 192 && !EF_T1S)
        {
            EF->T2 += 8;
            if (EF->T2 >= 192)
            {
                EF->T1 = 1;
                EF->T2 = 192;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -548)
        {
            EF->T2 -= 8;
            if (EF->T2 < 0)
            {
                EF->_R1 = 1;

                EF->T2 = 6;
                EF->T1 = 0;
            }
        }
        break;

    default:
        return;
    }

    // the bite check runs after both swim phases, with a facing test and the
    // EM36_ETC_DYING guard, and does not drain life first
    if (pEm->L_pl < 6000 && !EF->Kuchi_at_timer && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80)
     && !G.Player.Damage_cnt && !(EF->Etc_flg & EM36_ETC_DYING))
    {
        EF->_R0 = 1;
        EF->_R1 = 0;

        if (G.Player.Life <= 0 && pEm->Life >= 0)
        {
            *(LONG*)&pEm->Routine_0 = 0x401;
            Pl_life_down(500, 0);
            G.Player.Damage_cnt |= 0x80;
            EF->_R0 = 4;
            EF->_R1 = 0;
            G.System_flg |= SYS_DIE_BLOOD;
        }
    }
}

static VOID Em37_K_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    SVECTOR Sv0;
    // faster pull-back, a grab check that also catches a player already being
    // bitten (Routine 5/<2), a shaking state 3 and a release as state 4
    switch (EF->_R1)
    {
    case 0:
        EF->_R1 = 1;
        EF->T0 = 0;

        EF->T2 = 0;

        EF->T1 = 0;

    case 1:
        if (((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -4048)
        {
            EF->_R1 = 2;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[12] += EF->T0 >> 1;

        EF->T0 += 32;
        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[12] += EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[12] > 5572)
        {
            EF->_R1 = 3;
            EF->T2 = 15;

            Snd_se_enem(6, pEm);
        }

        pEm->Pos_x += EF->T0 >> 3;
        if (pEm->Pos_x > 12000)
        {
            pEm->Pos_x -= EF->T0 >> 3;
        }

        if ((EF->T0 >> 3) > 10)
        {
            EF->Q_timer = 4;
        }

        pEm->Atd[1].Ofs_x += 500;
        if (pEm->Atd[1].Ofs_x > 3700)
        {
            pEm->Atd[1].Ofs_x = 3700;
        }

        pEm->Atd[1].X += 900;

        if (L_pos_ckXZ(&pEm->Atd[1], &G.Player.Pos_x, 1500)
         && (!G.Player.Damage_cnt
           || (!EF_T1S && G.Player.Life >= 0 && G.Player.Routine_0 == 5 && G.Player.Routine_1 < 2)))
        {
            Pl_life_down(40, 1);
            *(LONG*)&G.Player.Routine_0 = 0x202;
            G.Player.Damage_cnt |= 0x80;
            G.Player.pEnemy_ptr = (ULONG*)pEm;

            EF->T1 = 10;
            Snd_se_enem(14, pEm);
            Pad_vib_set0(8, 0);        // Dual Shock vibration
            Pad_vib_set1(10, 250, 4);
        }

        pEm->Atd[1].X -= 900;

        EF->T0 += 0x100;

        break;

    case 3:
        if ((USHORT)EF->T2-- == 0)
        {
            EF->_R1 = 4;
        }
        ((SHORT*)pP_ptr->pSa_dat_head)[12] += 0x40 - ((EF->T2 & 1) << 8);
        break;

    case 4:
        ((SHORT*)pP_ptr->pSa_dat_head)[12] -= 64;
        pEm->Atd[1].X += 900;
        if (L_pos_ckXZ(&pEm->Atd[1], &G.Player.Pos_x, 3000))
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] -= 32;
        }
        pEm->Atd[1].X -= 900;

        if (((SHORT*)pP_ptr->pSa_dat_head)[12] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] = 0;
            EF->_R0 = 0;
            EF->_R1 = 0;

            EF->Kuchi_at_timer = 5;
        }

        pEm->Atd[1].Ofs_x -= 15;
        if (pEm->Atd[1].Ofs_x < 2200)
        {
            pEm->Atd[1].Ofs_x = 2200;
        }
    }

    if (EF_T1S)
    {
        EF_T1S--;

        pP_ptr = pEm->pSin_parts_ptr + 4;
        Sv0.vx = 1200;
        Sv0.vy = (Rnd() << 1) + 0x38;
        Sv0.vz = Rnd() + 0x80;
        Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x2770), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

        Sv0.vx = 1400;
        Sv0.vy = (Rnd() << 1) + 0x38;
        Sv0.vz = Rnd() + 0x80;
        Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x2770), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 0x100 - (Rnd() << 1);
        Sv0.vy = 0;
        Sv0.vz = 0x100 - (Rnd() << 1);
        Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x17D0), 0, &pP_ptr->Workm, &Sv0);
    }
}

static VOID Em37_K_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register EM36_FREE* pFp;    // gcc folds it into every use
    switch ((pFp = EF)->_R1)
    {
    case 0:
        EF->_R1 = 1;
        EF->T0 = 36;

        EF->T1 = 10;
        EF->T3 = 10;

        EF->T2 = 1;

    case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += EF->T0;

        EF->T0 -= EF->T2 * 4;    // multiply (not shift) keeps the sign-extending lh of T2

        { CHAR _t1 = EF->T1; EF->T1 = _t1 - 1; if ((UCHAR)_t1 != 0) { break; } }    // temp decouples read from decrement: GCC 2.7.2 mis-encodes the fused form's -1 as +255 on this CHAR field
        EF->T1 = EF->T3;
        EF->T3--;
        EF->T2 *= -1;    // *= -1 (not unary minus) keeps the lh of T2

        if (!EF_T1S)
        {
            EF->_R0 = 0;
            EF->_R1 = 0;
        }
    }
}

static VOID Em37_K_mv03(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    switch (EF->_R1)
    {
    case 0:
        EF->_R1 = 1;
        EF->T0 = (Rnd() & 0x1F) + 30;

        EF->T2 = 6;
        EF->T1 = 0;

    case 1:
        if (((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] += EF->T2;

        if (EF->T2 < 162 && !EF_T1S)
        {
            EF->T2 += 6;
            if (EF->T2 >= 162)
            {
                EF->T1 = 1;
                EF->T2 = 162;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 8500)
        {
            EF->T2 -= 6;
            if (EF->T2 < 0)
            {
                EF->_R1 = 2;

                EF->T2 = 8;
                EF->T1 = 0;
            }
        }

        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T2;

        if (EF->T2 < 192 && !EF_T1S)
        {
            EF->T2 += 8;
            if (EF->T2 >= 192)
            {
                EF->T1 = 1;
                EF->T2 = 192;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -1048)
        {
            EF->T2 -= 8;
            if (EF->T2 < 0)
            {
                EF->_R1 = 1;

                EF->T2 = 6;
                EF->T1 = 0;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 0 && ((SHORT*)pP_ptr->pSa_dat_head)[6] < 2048)
        {
            EF->_R1 = 6;
        }

        if (EF->T0)
        {
            EF->T0--;
        }

        break;

    case 3:
        EF->T1 = (Rnd() & 3) + 7;
        EF->_R1 = 4;

        EF->T2 = 0;

    case 4:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= 2136;

        if ((USHORT)EF->T2-- != 0)    // pre-decrement test
        {
            break;
        }
        EF->T2 = 2;

        EF->_R1 = 5;
        break;

    case 5:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 712;

        if ((USHORT)EF->T2-- != 0)
        {
            break;
        }
        EF->_R1 = 4;
        EF->T2 = 0;

        { CHAR _t1 = EF->T1; EF->T1 = _t1 - 1; if ((UCHAR)_t1 != 0) { break; } }    // temp decouples read from decrement: GCC 2.7.2 mis-encodes the fused form's -1 as +255 on this CHAR field

        EF->_R1 = 0;
        break;

    case 6:
        EF->T3 = 0;
        EF->_R1 = 7;

    case 7:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 8000 - Em37_K_mv03_tbl[*(SCHAR*)&EF->T3] * 24;

        EF->T3++;
        if ((SCHAR)EF->T3 == 110)
        {
            EF->_R1 = 6;
        }
    }
}

static VOID Em37_K_mv04(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    SVECTOR Sv0;
    switch (EF->_R1)
    {
    case 0:
        EF->_R1 = 1;
        EF->T0 = 0;

        EF->T2 = 0;

        EF->T1 = 0;
        Pad_vib_set0(30, 0);        // Dual Shock vibration
        Pad_vib_set1(35, 250, 15);

    case 1:
        if (((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;
            EF->T0 = 0x400;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -4048)
        {
            EF->_R1 = 2;
        }

        EF->T0 += 32;

        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 10000)
        {
            EF->_R1 = 3;
            EF->T1 = (Rnd() & 0x3F) + 64;

            EF->T0 = 0;
            EF->T2 = Rnd() + (Rnd() << 1) + (Rnd() << 2) + (Rnd() << 3) + (Rnd() << 4);

            Snd_se_enem((Rnd() & 1) ? 6 : 14, pEm);    // random cry

            pP_ptr = pEm->pSin_parts_ptr + 4;
            Sv0.vx = 0;
            Sv0.vy = 0x100 - (Rnd() << 1);
            Sv0.vz = 0x100 - (Rnd() << 1);
            Esp_call((Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            Sv0.vx = 0;
            Sv0.vy = 0x100 - (Rnd() << 1);
            Sv0.vz = 0x100 - (Rnd() << 1);
            Esp_call(((Rnd() << 2) + 0x1FA0) | 0x10000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            Pad_vib_set0((Rnd() & 3) + 2, Rnd() & 3);        // Dual Shock vibration
            Pad_vib_set1((Rnd() & 3) + 3, 250, Rnd() & 3);
        }

        break;

    case 3:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < EF->T2)
        {
            EF->_R1 = 2;
            EF->T0 = (Rnd() << 2) + 0x800;
        }
        EF->T0 += EF_T1S;
    }
}

// name unknown: Em37_K_tbl[5], a jaw sequence (retract, shake with
// effects, open, close)
static VOID func_80104B94(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register ULONG Ef;    // effect id base
    PARTS_W* pQ_ptr;
    SVECTOR Sv0;

    switch (EF->_R1)
    {
    case 0:
        EF->_R1 = 1;
        EF->T0 = 0;
        EF->T2 = 0;
        EF->T1 = 0;

    case 1:
        if (((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -4048)
        {
            EF->_R1 = 2;
        }
        EF->T0 += 32;
        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 32 + (Rnd() << 2) * (1 - ((EF->T2 & 1) << 1));
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 8000)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 8000;
        }
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -5000)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = -5000;
        }

        if (++EF->T2 > 300)
        {
            EF->_R1 = 3;
        }

        Ef = 0x1FA0;
        if (EF->T2 > 150)
        {
            Ef = 0x17D0;
        }
        if (EF->T2 > 250)
        {
            Ef = 0xFD0;
        }

        if (EF->T2 & 1)
        {
            pQ_ptr = pEm->pSin_parts_ptr;
            Sv0.vx = 0x80 - Rnd();
            Sv0.vy = 0x80 - Rnd();
            Sv0.vz = 0x80 - Rnd();
            Esp_call((((Rnd() & 1) + (Rnd() & 0x10)) << 16) | (Ef + (Rnd() << 2)), pEm->Cdir_y, &pQ_ptr[4].Workm, &Sv0);
        }
        break;

    case 3:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 64;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 12000)
        {
            EF->_R1 = 4;
        }
        break;

    case 4:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= 128;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < 0)
        {
            EF->_R1 = 5;
        }
        break;

    case 5:
        break;
    }
}

static VOID Em36_set_em37_all(ULONG R)
{
    ENEMY_WORK* pKem;
    pKem = G.pEnemy[3];
    *(LONG*)&pKem->Routine_0 = R;
    pKem = G.pEnemy[4];
    *(LONG*)&pKem->Routine_0 = R;
    pKem = G.pEnemy[5];
    *(LONG*)&pKem->Routine_0 = R;
    pKem = G.pEnemy[6];
    *(LONG*)&pKem->Routine_0 = R;
}

static VOID Em36_set_em37_1set(ULONG No, ULONG R)
{
    ENEMY_WORK* pKem;
    pKem = G.pEnemy[No + 3];
    *(LONG*)&pKem->Routine_0 = R;
}

static INT Em36_mv_quake(ENEMY_WORK* pEm)
{
    EF->Q0_t &= 0xFE;
    EF->Q1_t &= 0xFE;

    if (EF->Q_timer)
    {
        EF->Q_timer--;
        EF->Q0_t |= 1;
        Pad_vib_set1(3, 100, 0);    // Dual Shock vibration
        Pad_vib_fade_set(20, 100, 0, 3);
    }

    if (pEm->Spd_x > 120)
    {
        EF->Q1_t |= 1;
        Pad_vib_set1(3, 150, 0);
        Pad_vib_fade_set(30, 150, 0, 3);
    }

    if (pEm->Spd_x > 20)
    {
        EF->Q0_t |= 1;
        Pad_vib_set1(3, 100, 0);
        Pad_vib_fade_set(20, 100, 0, 3);
    }

    if (!EF->Q0_t)
    {
        G.Status_flg &= ~STAT_QUAKE_SMALL;
    }
    else
    {
        G.Status_flg |= STAT_QUAKE_SMALL;
    }

    if (!EF->Q1_t)
    {
        G.Status_flg &= ~STAT_QUAKE_LARGE;
    }
    else
    {
        G.Status_flg |= STAT_QUAKE_LARGE;
    }
}

static VOID Em36_core_set_dest(UCHAR No, SHORT D_x, SHORT D_y)
{
    MEDAMA* pMe;
    pMe = &Em36_Me[No];

    pMe->Tate_d = D_x;
    pMe->Yoko_d = D_y;
}

static VOID Em36_core_me_mv(ENEMY_WORK* pEm, UCHAR No)
{
    PARTS_W* pP_ptr;
    SHORT Tmp_t, Tmp_y;
    MEDAMA* pMe;
    pMe = &Em36_Me[No];

    pP_ptr = pEm->pSin_parts_ptr + pMe->Parts_no;

    Tmp_t = pMe->Tate_a;
    Tmp_y = pMe->Yoko_a;

    if ((SCHAR)pMe->Tate > (SCHAR)pMe->Tate_d)
    {
        pMe->Tate_a = -1;
    }

    if ((SCHAR)pMe->Tate < (SCHAR)pMe->Tate_d)
    {
        pMe->Tate_a = 1;
    }

    if ((SCHAR)pMe->Yoko > (SCHAR)pMe->Yoko_d)
    {
        pMe->Yoko_a = -1;
    }

    if ((SCHAR)pMe->Yoko < (SCHAR)pMe->Yoko_d)
    {
        pMe->Yoko_a = 1;
    }

    if (-pMe->Tate_a == Tmp_t)
    {
        pMe->Tate_mv = pMe->Tate_mv * 2 / 3;
    }

    if (-pMe->Yoko_a == Tmp_y)
    {
        pMe->Yoko_mv = pMe->Yoko_mv * 2 / 3;
    }

    if ((SCHAR)pMe->Tate == (SCHAR)pMe->Tate_d && __builtin_abs(pMe->Tate_mv) < 3)
    {
        pMe->Tate = pMe->Tate_d;
        pMe->Tate_a = 0;
        pMe->Tate_mv = 0;
    }
    if ((SCHAR)pMe->Yoko == (SCHAR)pMe->Yoko_d && __builtin_abs(pMe->Yoko_mv) < 3)
    {
        pMe->Yoko = pMe->Yoko_d;
        pMe->Yoko_a = 0;
        pMe->Yoko_mv = 0;
    }

    pMe->Tate_mv += pMe->Tate_a;
    pMe->Yoko_mv += pMe->Yoko_a;

    Tmp_t = (SCHAR)pMe->Tate;
    Tmp_y = (SCHAR)pMe->Yoko;

    pMe->Tate += pMe->Tate_mv;
    pMe->Yoko += pMe->Yoko_mv;

    if ((SCHAR)pMe->T_max < (SCHAR)pMe->Tate)
    {
        pMe->Tate = pMe->T_max;
    }

    if ((SCHAR)pMe->Tate < (SCHAR)pMe->T_min)
    {
        pMe->Tate = pMe->T_min;
    }

    if ((SCHAR)pMe->Y_max < (SCHAR)pMe->Yoko)
    {
        pMe->Yoko = pMe->Y_max;
    }

    if ((SCHAR)pMe->Yoko < (SCHAR)pMe->Y_min)
    {
        pMe->Yoko = pMe->Y_min;
    }

    Tmp_t = (SCHAR)pMe->Tate - Tmp_t;
    Tmp_y = (SCHAR)pMe->Yoko - Tmp_y;

    Texture_Move_GT3(&pP_ptr->Attribute, pEm->Tpage + 3, (Tmp_t << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, pMe->pMe3);    // packed offset and first-argument spelling; the (USHORT) cast reproduces the Tmp_t/Tmp_y register homes

    Texture_Move_GT4(&pP_ptr->Attribute, pEm->Tpage + 3, (Tmp_t << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, pMe->pMe4);
}

static VOID Em36_die_wait(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;
    SVECTOR Sv0;
    // one random offset per frame; fixed parts 0/4/5 update every 8th frame, 6/1 update on frame 4
    if ((EF->Etc_flg & (EM36_ETC_ROUTINE_BUSY | EM36_ETC_DYING)) == (EM36_ETC_ROUTINE_BUSY | EM36_ETC_DYING))
    {
        Sv0.vx = 0x80 - Rnd();
        Sv0.vy = 0x80 - Rnd();
        Sv0.vz = 0x80 - Rnd();

        if (!(pEm->Move_cnt & 7))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x1FA0), pEm->Cdir_y, &pP_ptr[0].Workm, &Sv0);
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x1FA0), pEm->Cdir_y, &pP_ptr[4].Workm, &Sv0);
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x1FA0), pEm->Cdir_y, &pP_ptr[5].Workm, &Sv0);
        }

        if ((pEm->Move_cnt & 7) == 4)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x1FA0), pEm->Cdir_y, &pP_ptr[6].Workm, &Sv0);
            pP_ptr = pEm->pSin_parts_ptr;
            Sv0.vx += 1200;
            Sv0.vy += 400;
            Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 2) + 0x1FA0), pEm->Cdir_y, &pP_ptr[1].Workm, &Sv0);
        }
    }
}
