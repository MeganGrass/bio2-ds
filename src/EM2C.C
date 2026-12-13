/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2C.C
 */
#include "EM2C.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "EM\EM_BE.H"

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    switch (pEm->Routine_0)
    {
    case EM_R0_INIT:
        Em2c_Init(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        break;

    case EM_R0_MOVE:
        Em2c_Move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    }
}

static VOID Em2c_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2C_R1_WAIT, RNO_INIT);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x1000);

    pEm->Damage_cnt = DAMAGE_CNT_HOLD;
    pEm->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_OBJ_INTERACT | KAGE_MASK);

    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->Pos_x);
    Em2c_esp_set(pEm);
}

static VOID Em2c_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_1)
    {
    case EM2C_R1_WAIT:
        if (!pEm->Sce_free0)
        {
            break;
        }

        pEm->Routine_1++;
        SetMove(pEm, 0, 0, 0);

    case EM2C_R1_PLAY:
        pEm->Routine_1 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x1000);

    case EM2C_R1_DONE:
        break;
    }
}

static VOID Em2c_esp_set(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;    // parts array
    SVECTOR Sv;         // effect offset from the part's matrix

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0;
    Sv.vy = 0;
    Sv.vz = 0;
    EspCall(0x05, 1, 0, 0x1600, 0, &pP_ptr[0].Workm, &Sv);
    Sv.vx = 0;
    Sv.vy = 500;
    Sv.vz = 0;
    Sv.vx = 0;
    Sv.vy = 200;
    Sv.vz = 0;
    EspCall(0x05, 1, 0, 0x1600, 0, &pP_ptr[1].Workm, &Sv);
    Sv.vx = 0;
    Sv.vy = 0;
    Sv.vz = -100;
    EspCall(0x05, 1, 0, 0x1200, 0, &pP_ptr[2].Workm, &Sv);
}
