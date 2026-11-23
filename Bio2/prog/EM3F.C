/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM3F.C
 */

/*
    enemy 3F overlay. Linked into two overlays from this one source, 0x20
    and 0x3E, differing only in the overlay-specific entry name (Em13f vs
    Em23f), selected by OVL_3E.
 */
#include "EM3F.H"

// objects defined elsewhere
extern GLOBAL G;    // shared game state

// Joint_move and Kage_work_set are called through implicit declarations
// (unprototyped, implicit int return)

// objects of this file
static CODE_PTR Em3f_routine_0[4] =
{
    &Em3f_init,         // 0 //
    &Em3f_main,         // 1 //
    &Em3f_wait,         // 2 //
    &Em3f_pose_reset      // 3 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    if (!(G.Stop_flg & 0x20000000))
    {
        Em3f_routine_0[pEm->Routine_0](pEm);

        if (pEm->Sce_free0 == 1)
        {
            *(LONG*)&pEm->Routine_0 = 3;
            pEm->Sce_free0 = 0;
        }
    }
}

static VOID Em3f_init(ENEMY_WORK* pEm)
{
    *(LONG*)&pEm->Routine_0 = 2;
    *(LONG*)&pEm->Move_no = 0;

    Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);

    pEm->Neck_no = 0;

    pEm->nOba = 0;

    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->Pos_x);

    ((KAGE_WORK9*)pEm->pKage_work)->Be_flg = 0;

    pEm->Be_flg |= 10;

    pEm->Type |= 0x4000;
}

static VOID Em3f_main(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;    // base of the part array being animated by hand

    switch (pEm->Routine_1)
    {
    case 0:
        *(LONG*)&pEm->Move_no = 0;
        pEm->Routine_1++;
    case 1:
        pP_ptr = pEm->pSin_parts_ptr;

        if (pEm->Move_cnt < 10)
        {
            pP_ptr[1].Pos_y += 11;
        }

        if (pEm->Move_cnt >= 10 && pEm->Move_cnt < 23)
        {
            pP_ptr[1].Pos_y += 12;
        }

        if (pEm->Move_cnt >= 23 && pEm->Move_cnt < 30)
        {
            pP_ptr[1].Pos_y += 11;
        }

        if (pEm->Move_cnt == 40)
        {
            pP_ptr[2].Pos_y -= 12;
        }

        if (pEm->Move_cnt >= 41 && pEm->Move_cnt < 48)
        {
            pP_ptr[2].Pos_y -= 13;
        }

        if (pEm->Move_cnt >= 47 && pEm->Move_cnt < 54)
        {
            pP_ptr[4].Pos_y += 12;
            pP_ptr[6].Pos_y += 12;
            pP_ptr[8].Pos_y += 12;
            pP_ptr[10].Pos_y += 12;
        }

        if (pEm->Move_cnt >= 54 && pEm->Move_cnt < 60)
        {
            pP_ptr[4].Pos_y += 11;
            pP_ptr[6].Pos_y += 11;
            pP_ptr[8].Pos_y += 11;
            pP_ptr[10].Pos_y += 11;
        }

        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0))
        {
            *(LONG*)&pEm->Routine_0 = 2;
        }
    }
}

static VOID Em3f_wait(ENEMY_WORK* pEm)
{
}

static VOID Em3f_pose_reset(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;    // base of the part array being reset to the rest pose

    switch (pEm->Routine_1)
    {
    case 0:
        *(LONG*)&pEm->Move_no = 0x3B00;
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr[1].Pos_y = 0x5E;
        pP_ptr[2].Pos_y = -0x67;
        pP_ptr[4].Pos_y = 0x70;
        pP_ptr[6].Pos_y = 0x70;
        pP_ptr[8].Pos_y = 0x70;
        pP_ptr[10].Pos_y = 0x70;
        pEm->Routine_1++;
    case 1:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0))
        {
            *(LONG*)&pEm->Routine_0 = 2;
        }
    }
}
