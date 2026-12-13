/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM3F.C
 */

#include "EM3F.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_STOP.H"

// Routine_0 handlers
static CODE_PTR Em3f_routine_0[4] =
{
    &Em3f_init,      // EM_R0_INIT //
    &Em3f_main,      // EM_R0_MOVE //
    &Em3f_wait,      // EM3F_R0_WAIT //
    &Em3f_pose_reset // EM3F_R0_POSE_RESET //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    if (!StopFlag(STOP_EM))
    {
        Em3f_routine_0[pEm->Routine_0](pEm);

        if (pEm->Sce_free0 == 1)
        {
            *(LONG*)&pEm->Routine_0 = EM3F_R0_POSE_RESET;
            pEm->Sce_free0 = 0;
        }
    }
}

static VOID Em3f_init(ENEMY_WORK* pEm)
{
    *(LONG*)&pEm->Routine_0 = EM3F_R0_WAIT;
    SetMove(pEm, 0, 0, 0);

    JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD, 0);

    pEm->Neck_no = 0;

    pEm->nOba = 0;

    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->Pos_x);

    ((KAGE_WORK9*)pEm->pKage_work)->Be_flg = 0;

    pEm->Be_flg |= (EM_BE_DYING | SC_AT);

    pEm->Type |= EM_TYPE_SCE_FLG;
}

static VOID Em3f_main(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;    // part array of pEm

    switch (pEm->Routine_1)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 0);
        pEm->Routine_1++;
    case EM3F_R1_PLAY:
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

        if (JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD, 0))
        {
            *(LONG*)&pEm->Routine_0 = EM3F_R0_WAIT;
        }
    }
}

static VOID Em3f_wait(ENEMY_WORK* pEm)
{
}

static VOID Em3f_pose_reset(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;    // part array of pEm

    switch (pEm->Routine_1)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 59, 0);
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr[1].Pos_y = 0x5E;
        pP_ptr[2].Pos_y = -0x67;
        pP_ptr[4].Pos_y = 0x70;
        pP_ptr[6].Pos_y = 0x70;
        pP_ptr[8].Pos_y = 0x70;
        pP_ptr[10].Pos_y = 0x70;
        pEm->Routine_1++;
    case EM3F_R1_PLAY:
        if (JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD, 0))
        {
            *(LONG*)&pEm->Routine_0 = EM3F_R0_WAIT;
        }
    }
}
