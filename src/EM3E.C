/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM3E.C
 */

#include "EM3E.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_STOP.H"

// Routine_0 handlers
static CODE_PTR Em3e_routine_0[4] =
{
    &Em3e_init,    // EM_R0_INIT //
    &Em3e_move,    // EM_R0_MOVE //
    &Em3e_wait,    // EM3E_R0_WAIT //
    &Em3e_sce      // EM3E_R0_SCE //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    if (StopFlag(STOP_EM))
    {
        return;
    }

    Em3e_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
}

static VOID Em3e_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(ULONG*)&pEm->Routine_0 = EM3E_R0_WAIT;
    SetMove(pEm, 0, 0, 0);

    JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD, 0);

    pEm->Neck_no = 0;
    pEm->nOba = 0;

    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->Pos_x);

    ((KAGE_WORK*)pEm->pKage_work)->Be_flg = 0;

    pEm->Be_flg |= (EM_BE_DYING | SC_AT);
    pEm->Type |= EM_TYPE_SCE_FLG;

    EmFree(pEm)[0] = JOINT_FWD;
    EmFree(pEm)[1] = 0;
    EmFree(pEm)[2] = 0;
    EmFree(pEm)[3] = 0;
    EmFree(pEm)[4] = 0;
    EmFree(pEm)[5] = 0;
    EmFree(pEm)[6] = 0;
    EmFree(pEm)[7] = 0;
    EmFree(pEm)[8] = 0;
    EmFree(pEm)[9] = 0;
}

static VOID Em3e_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    // EmFree words: [0] playback direction (JOINT_FWD / JOINT_REV), [1] motion played second
    switch (pEm->Routine_1)
    {
    case EM3E_R1_PLAY_PAIR:
        EmFree(pEm)[0] = JOINT_FWD;
        EmFree(pEm)[1] = 1;
        SetMove(pEm, 0, 0, 7);
        pEm->Routine_1 = EM3E_R1_PLAY_FIRST;
        goto move2;

    case EM3E_R1_PLAY_PAIR_REV:
        EmFree(pEm)[0] = JOINT_REV;
        EmFree(pEm)[1] = 0;
        SetMove(pEm, 1, 0, 7);
        pEm->Routine_1 = EM3E_R1_PLAY_FIRST;

    case EM3E_R1_PLAY_FIRST:
    move2:

        if (!JointMove(pEm, Kan, Seq, EmFree(pEm)[0], 0x200))
        {
            break;
        }
        SetMove(pEm, EmFree(pEm)[1], 0, 7);
        pEm->Routine_1 = EM3E_R1_PLAY_LAST;

    case EM3E_R1_PLAY_LAST:
    move:

        if (JointMove(pEm, Kan, Seq, EmFree(pEm)[0], 0x200))
        {
            pEm->Routine_0 = EM3E_R0_WAIT;
        }
        break;

    default:
        EmFree(pEm)[0] = pEm->Routine_1 & 1;
        SetMove(pEm, pEm->Routine_1 >> 1, 0, 7);
        pEm->Routine_1 = EM3E_R1_PLAY_LAST;
        goto move;
    }
}

static VOID Em3e_wait(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em3e_sce(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}
