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

/*
    enemy 3E overlay. Built into two overlays from the same source, EM3E01
    and EM3E00 (OVL_3D), differing only in the overlay entry name
    (Em13e/Em23e). Routine_0..3 and Move_no..Mplay_flg are written together
    as one word (*(ULONG*)&...).
 */
#include "EM3E.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "DEF\FLAG.H"

// objects of this file
static CODE_PTR Em3e_routine_0[4] =
{
    &Em3e_init,    // 0 //
    &Em3e_move,    // 1 //
    &Em3e_wait,    // 2 //
    &Em3e_sce      // 3 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    if (G.Stop_flg & STOP_ENEMY_MOVE)
    {
        return;
    }

    Em3e_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
}

static VOID Em3e_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(ULONG*)&pEm->Routine_0 = 2;
    SET_MOVE(pEm, 0, 0, 0);

    Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0));

    pEm->Neck_no = 0;
    pEm->nOba = 0;

    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->Pos_x);

    ((KAGE_WORK*)pEm->pKage_work)->Be_flg = 0;

    pEm->Be_flg |= (EM_BE_DYING | SC_AT);
    pEm->Type |= EM_TYPE_SCE_FLG;

    ENEMY_FREE(pEm)[0] = JOINT_FWD;
    ENEMY_FREE(pEm)[1] = 0;
    ENEMY_FREE(pEm)[2] = 0;
    ENEMY_FREE(pEm)[3] = 0;
    ENEMY_FREE(pEm)[4] = 0;
    ENEMY_FREE(pEm)[5] = 0;
    ENEMY_FREE(pEm)[6] = 0;
    ENEMY_FREE(pEm)[7] = 0;
    ENEMY_FREE(pEm)[8] = 0;
    ENEMY_FREE(pEm)[9] = 0;
}

static VOID Em3e_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    // ENEMY_FREE words: [0] = playback direction (JOINT_FWD / JOINT_REV), [1] = motion played second
    switch (pEm->Routine_1)
    {
    case 10:
        ENEMY_FREE(pEm)[0] = JOINT_FWD;
        ENEMY_FREE(pEm)[1] = 1;
        SET_MOVE(pEm, 0, 0, 7);
        pEm->Routine_1 = 12;
        goto move2;

    case 11:
        ENEMY_FREE(pEm)[0] = JOINT_REV;
        ENEMY_FREE(pEm)[1] = 0;
        SET_MOVE(pEm, 1, 0, 7);
        pEm->Routine_1 = 12;

    case 12:
    move2:

        if (!Joint_move(pEm, Kan, Seq, JOINT_LATE(ENEMY_FREE(pEm)[0], 0x200)))
        {
            break;
        }
        SET_MOVE(pEm, ENEMY_FREE(pEm)[1], 0, 7);
        pEm->Routine_1 = 13;

    case 13:
    move:

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(ENEMY_FREE(pEm)[0], 0x200)))
        {
            pEm->Routine_0 = 2;
        }
        break;

    default:
        ENEMY_FREE(pEm)[0] = pEm->Routine_1 & 1;
        SET_MOVE(pEm, pEm->Routine_1 >> 1, 0, 7);
        pEm->Routine_1 = 13;
        goto move;
    }
}

static VOID Em3e_wait(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em3e_sce(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}
