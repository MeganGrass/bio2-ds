/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PL_WEP2.C
 */

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGS.H>
#include <LIBGTE.H>
#include "PL_WEP2.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "GAME.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "PAD.H"
#include "PLAYER.H"
#include "PL_WEP.H"
#include "SCA.H"
#include "SCE1.H"
#include "SCE_AT.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "MATRIX.H"
#include "FLAG\FLAG_COMMON.H"
#include "FLAG\FLAG_ROOM_PL.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "INPUT\PAD_DEF.H"
#include "EM\EM_ID.H"
#include "PL\PL_ID.H"

#define BowParts PartsBow(pP_ptr)   // arrow state of the slot pP_ptr (its Free area)

VOID pl_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
    pl_mv05_w_tbl[PlWeapon(pEm) - 1](pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, G.Key);
    if ((pEm->Spd_x == 0) && ((pEm->Routine_2 != PL_AIM_RAISE || (pEm->Hokan_flg == 0))))
    {
        Foot_set_pl(pEm, 0, (ULONG)(Pl_weapon_kyan[PlWeapon(pEm) - 1][pEm->Id & PLD_CLAIRE] >> 7));
    }
    return;
}

VOID pl_w01_t2_init(ENEMY_WORK* pEm)
{
    return;
}

VOID pl_w02_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w03_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w04_t2_init(ENEMY_WORK* pEm)
{
    return;
}

VOID pl_w05_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w06_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w07_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w08_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w09_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w0a_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w0b_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w0c_t2_init(ENEMY_WORK* pEm)
{
    G.Room_player_flg &= ~ROOM_PF_STATE_A;
    pl_bow_init(pEm, 0);
    pl_bow_init(pEm, 1);
    pl_bow_init(pEm, 2);
    Tama_decrease_i(PlWeapon(pEm), 0);
    Tama_decrease_i(PlWeapon(pEm), 0);
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w0d_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w0e_t2_init(ENEMY_WORK* pEm)
{
    return;
}

VOID pl_w0f_t2_init(ENEMY_WORK* pEm)
{
    return;
}

VOID pl_w10_t2_init(ENEMY_WORK* pEm)
{
    return;
}

VOID pl_w11_t2_init(ENEMY_WORK* pEm)
{
    Tama_decrease_i(PlWeapon(pEm), 0);
    return;
}

VOID pl_w12_t2_init(ENEMY_WORK* pEm)
{
    return;
}

VOID pl_w01_t2_move(ENEMY_WORK* pEm)
{
    if (MoveFlag(pEm, SEQ_WEP_SE))
    {
        SoundEffect(SE_BANK_ARMS, MoveWepSeNo(pEm), SE_3D, (VECTOR*)&pEm->Pos_x);
    }
    return;
}

VOID pl_w02_t2_move(ENEMY_WORK* pEm)
{
    PARTS_W* pParts;    // parts array, then part 0xB's Workm
    SVECTOR esp_vec;    // effect offset

    if (pEm->Move_cnt == 1)
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0x8A;
        esp_vec.vy = 0x267;
        esp_vec.vz = 8;
        EspCall(0x03, 2, 1, 0xE00, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 0, 0, 0xE00, 0, (MATRIX*)pParts, &esp_vec);
    }
    if (pEm->Move_cnt == 3)
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0x15E;
        esp_vec.vy = 0x28;
        esp_vec.vz = -0xF;
        EspCall(0x03, 0, 1, 0x900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x03, 0, 1, 0x900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x02, 0, 0, 0x700, (SHORT)((USHORT)G.Player.Cdir_y + 1300), (MATRIX*)pParts, &esp_vec);
    }
    return;
}

VOID pl_w03_t2_move(ENEMY_WORK* pEm)
{
    PARTS_W* pParts;    // parts array, then part 0xB's Workm
    SVECTOR esp_vec;    // effect offset

    if (pEm->Move_cnt == 1)
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0x8A;
        esp_vec.vy = 0x267;
        esp_vec.vz = 8;
        EspCall(0x03, 2, 1, 0xE00, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 0, 0, 0xE00, 0, (MATRIX*)pParts, &esp_vec);
    }
    if (pEm->Move_cnt == 3)
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0xA0;
        esp_vec.vy = 200;
        esp_vec.vz = 0x3C;
        EspCall(0x03, 0, 1, 0x900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x03, 0, 1, 0x900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x02, 0, 0, 0x700, (SHORT)((USHORT)G.Player.Cdir_y + 1300), (MATRIX*)pParts, &esp_vec);
    }
    return;
}

VOID pl_w04_t2_move(ENEMY_WORK* pEm)
{
    PARTS_W* pParts;    // parts array, then part 0xB's Workm
    SVECTOR esp_vec;    // effect offset

    if (((pEm->Move_cnt == 1) || (pEm->Move_cnt == 4)) || (pEm->Move_cnt == 7))
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0x78;
        esp_vec.vy = 600;
        esp_vec.vz = -0x8A;
        EspCall(0x03, 2, 1, 0xD00, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 0, 0, 0xD00, 0, (MATRIX*)pParts, &esp_vec);
    }
    if (((pEm->Move_cnt == 3) || (pEm->Move_cnt == 6)) || (pEm->Move_cnt == 10))
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0xA0;
        esp_vec.vy = 200;
        esp_vec.vz = 0x3C;
        EspCall(0x03, 0, 1, 0x900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x03, 0, 1, 0x900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x02, 0, 0, 0x700, (SHORT)((USHORT)G.Player.Cdir_y + 1300), (MATRIX*)pParts, &esp_vec);
    }
    return;
}

VOID pl_w05_t2_move(ENEMY_WORK* pEm)
{
    PARTS_W* pParts;    // parts array, then part 0xB's Workm
    SVECTOR esp_vec;    // effect offset

    if (pEm->Move_cnt == 1)
    {
        pParts = pEm->pSin_parts_ptr;
        esp_vec.vx = 0x6E;
        esp_vec.vy = 0x29E;
        esp_vec.vz = -10;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        EspCall(0x03, 2, 1, 0x1400, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 0, 0, 0x1D00, 0, (MATRIX*)pParts, &esp_vec);
    }
    if (pEm->Move_cnt == 4)
    {
        pParts = pEm->pSin_parts_ptr;
        esp_vec.vx = 0x14A;
        esp_vec.vy = 0x32;
        esp_vec.vz = 0;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        EspCall(0x03, 0, 1, 0x900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x03, 0, 1, 0x900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x02, 0, 0, 0x900, (SHORT)((USHORT)G.Player.Cdir_y + 1684), (MATRIX*)pParts, &esp_vec);
    }
    return;
}

VOID pl_w06_t2_move(ENEMY_WORK* pEm)
{
    PARTS_W* pParts;    // parts array, then part 0xB's Workm
    SVECTOR esp_vec;    // effect offset

    if (pEm->Move_cnt == 1)
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0x82;
        esp_vec.vy = 900;
        esp_vec.vz = -10;
        EspCall(0x03, 2, 1, 0x1800, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 0, 0, 0x2000, 0, (MATRIX*)pParts, &esp_vec);
        esp_vec.vy = 0x44C;
        EspCall(0x01, 2, 0, 0x3000, 0, (MATRIX*)pParts, &esp_vec);
    }
    if (pEm->Move_cnt == 4)
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0x14A;
        esp_vec.vy = 0x32;
        esp_vec.vz = 0;
        EspCall(0x03, 0, 1, 0x900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x03, 0, 1, 0x900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x02, 0, 0, 0x900, (SHORT)((USHORT)G.Player.Cdir_y + 1684), (MATRIX*)pParts, &esp_vec);
    }
    G.Status_flg &= ~STAT_BG_HOLD;
    return;
}

VOID pl_w07_t2_move(ENEMY_WORK* pEm)
{
    PARTS_W* pParts;    // parts array, then part 0xB's Workm
    SVECTOR esp_vec;    // effect offset

    if (pEm->Move_cnt == 1)
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0x96;
        esp_vec.vy = 0x514;
        esp_vec.vz = 0;
        EspCall(0x01, 0, 0, 0x1D00, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 4, 0, ONE, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x03, 4, 1, 0x1800, 0, (MATRIX*)pParts, &esp_vec);
        esp_vec.vy = 0x708;
        EspCall(0x03, 6, 1, ONE, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 2, 0, 0x5000, 0, (MATRIX*)pParts, &esp_vec);
        esp_vec.vy = 0x8FC;
        EspCall(0x03, 6, 1, 0x1D00, 0, (MATRIX*)pParts, &esp_vec);
    }
    if (pEm->Move_cnt == 26)
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0xB8;
        esp_vec.vy = 0x22E;
        esp_vec.vz = -0x50;
        EspCall(0x03, 0, 1, 0xD00, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x02, 2, 0, 0x900, (SHORT)((USHORT)G.Player.Cdir_y + 1300), (MATRIX*)pParts, &esp_vec);
    }
    if (pEm->Move_cnt == 27)
    {
        PARTS_W* pParts_b;    // parts array

        pParts_b = pEm->pSin_parts_ptr;
        esp_vec.vx = 0xB8;
        esp_vec.vy = 0x21A;
        esp_vec.vz = -0x50;
        EspCall(0x03, 0, 1, 0xD00, 0, &pParts_b[0xB].Workm, &esp_vec);
    }
    if (MoveFlag(pEm, SEQ_WEP_SE))
    {
        SoundEffect(SE_BANK_ARMS, MoveWepSeNo(pEm), SE_3D, (VECTOR*)&pEm->Pos_x);
    }
    return;
}

VOID pl_w08_t2_move(ENEMY_WORK* pEm)
{
    PARTS_W* pParts;    // parts array, then part 0xB's Workm
    SVECTOR esp_vec;    // effect offset

    if (pEm->Move_cnt == 1)
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0x30C;
        esp_vec.vy = 0x532;
        esp_vec.vz = 0;
        EspCall(0x01, 0, 0, 0x2900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 4, 0, 0x1600, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 5, 0, 0x4000, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x03, 4, 1, 0x1600, 0, (MATRIX*)pParts, &esp_vec);
        esp_vec.vx = 0x3BF;
        esp_vec.vy = 0x65E;
        EspCall(0x03, 6, 1, 0xE00, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 4, 0, 0x1800, 0, (MATRIX*)pParts, &esp_vec);
        esp_vec.vx = 0x4E5;
        esp_vec.vy = 0x852;
        EspCall(0x03, 6, 1, 0x1600, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 3, 0, 0x5900, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x01, 4, 0, 0x1A00, 0, (MATRIX*)pParts, &esp_vec);
        esp_vec.vx = 0x646;
        esp_vec.vy = 0xAAA;
        EspCall(0x03, 6, 1, 0x2000, 0, (MATRIX*)pParts, &esp_vec);
    }
    if (pEm->Move_cnt == 5)
    {
        pParts = pEm->pSin_parts_ptr;
        pParts = (PARTS_W*)&pParts[0xB].Workm;
        esp_vec.vx = 0xB8;
        esp_vec.vy = 0x22E;
        esp_vec.vz = -0x50;
        EspCall(0x03, 0, 1, 0xD00, 0, (MATRIX*)pParts, &esp_vec);
        EspCall(0x02, 2, 0, 0x900, (SHORT)((USHORT)G.Player.Cdir_y + 1300), (MATRIX*)pParts, &esp_vec);
    }
    if (pEm->Move_cnt == 6)
    {
        PARTS_W* pParts_b;    // parts array

        pParts_b = pEm->pSin_parts_ptr;
        esp_vec.vx = 0xB8;
        esp_vec.vy = 0x21A;
        esp_vec.vz = -0x50;
        EspCall(0x03, 0, 1, 0xD00, 0, &pParts_b[0xB].Workm, &esp_vec);
    }
    G.Status_flg &= ~STAT_BG_HOLD;
    return;
}

VOID pl_w09_t2_move(ENEMY_WORK* pEm)
{
    SHORT spd_x;        // x speed of the current effect, from mv_tbl
    UCHAR esp_idx;      // EspCall result: effect slot, 0xFF if none
    ULONG tama_ck;      // Tama_ck_i result: nonzero while ammo remains
    UINT trg_cnt;       // Move_cnt of the G_rot_st and vibration step (10, or 9 for Move_no 12)
    MATRIX* pMtx;       // part 0xB's Workm
    ULONG esp_no;       // esp_idx widened for the 0xFF test
    UCHAR Pl_idx;       // aim-up bit of G.Player.Status_flg, row of mv_tbl
    SVECTOR esp_vec;    // effect offset
    // the initialiser is block-copied from .rdata (lwl/lwr)
    SHORT mv_tbl[2][3] =    // effect x speed: row Pl_idx, column by effect (first; 2nd and 3rd; 4th and 5th)
    {
        { 0, -120, -240 },    // 0 //
        { 250, 200, 150 }    // 1 //
    };

    if (pEm->Move_cnt == 1)
    {
        Pl_idx = (ULONG)(G.Player.Status_flg >> STATUS_FLG_AIM_UP_NO);
        pMtx = &pEm->pSin_parts_ptr[0xB].Workm;
        esp_vec.vx = 120;
        esp_vec.vy = 1200;
        esp_vec.vz = 0;
        EspCall(0x01, 0, 0, 0x2000, 0, pMtx, &esp_vec);
        esp_idx = EspCall(0x02, 4, 1, 0xA00, pEm->Cdir_y, pMtx, &esp_vec);
        esp_no = (ULONG)esp_idx;
        if (esp_no < 0xFF)
        {
            Esp[esp_no].Add_x = -10;
            spd_x = mv_tbl[Pl_idx][0];
            Esp[esp_no].Speed_y = 600;
            Esp[esp_no].Speed_z = 0;
            Esp[esp_no].Speed_x = spd_x;
        }
        esp_idx = EspCall(0x02, 4, 1, 0xA00, pEm->Cdir_y, pMtx, &esp_vec);
        esp_no = (ULONG)esp_idx;
        if (esp_no < 0xFF)
        {
            Esp[esp_no].Add_x = -20;
            spd_x = mv_tbl[Pl_idx][1];
            Esp[esp_no].Speed_y = 400;
            Esp[esp_no].Speed_z = 100;
            Esp[esp_no].Speed_x = spd_x;
        }
        esp_idx = EspCall(0x02, 4, 1, 0xA00, pEm->Cdir_y, pMtx, &esp_vec);
        esp_no = (ULONG)esp_idx;
        if (esp_no < 0xFF)
        {
            Esp[esp_no].Add_x = -20;
            spd_x = mv_tbl[Pl_idx][1];
            Esp[esp_no].Speed_y = 400;
            Esp[esp_no].Speed_z = -100;
            Esp[esp_no].Speed_x = spd_x;
        }
        esp_idx = EspCall(0x02, 4, 1, 0xA00, pEm->Cdir_y, pMtx, &esp_vec);
        esp_no = (ULONG)esp_idx;
        if (esp_no < 0xFF)
        {
            Esp[esp_no].Add_x = -40;
            spd_x = mv_tbl[Pl_idx][2];
            Esp[esp_no].Speed_y = 250;
            Esp[esp_no].Speed_z = 50;
            Esp[esp_no].Speed_x = spd_x;
        }
        esp_idx = EspCall(0x02, 4, 1, 0xA00, pEm->Cdir_y, pMtx, &esp_vec);
        esp_no = (ULONG)esp_idx;
        if (esp_no < 0xFF)
        {
            Esp[esp_no].Add_x = -40;
            spd_x = mv_tbl[Pl_idx][2];
            Esp[esp_no].Speed_y = 250;
            Esp[esp_no].Speed_z = -50;
            Esp[esp_no].Speed_x = spd_x;
        }
    }
    if (pEm->Move_cnt == 8)
    {
        tama_ck = Tama_ck_i(PlWeapon(pEm));
        if (tama_ck == 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
            *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
            pEm->Spd_z = 0;
        }
    }
    trg_cnt = 10;
    if (pEm->Move_no == PL_WMOT_FIRE_UP)
    {
        trg_cnt = 9;
    }
    if (pEm->Move_cnt == trg_cnt)
    {
        G_rot_st(pEm);
        Pad_vib_set0(3, 0);
        Pad_vib_set1(5, 150, 17);
    }
    if (MoveFlag(pEm, SEQ_WEP_SE))
    {
        SoundEffect(SE_BANK_ARMS, MoveWepSeNo(pEm), SE_3D, (VECTOR*)&pEm->Pos_x);
    }
    return;
}

VOID pl_w0a_t2_move(ENEMY_WORK* pEm)
{
    UCHAR mv_cnt;       // Move_cnt of the G_rot_st and vibration step (10, or 9 for Move_no 12)
    MATRIX* pMtx;       // part 0xB's Workm
    SVECTOR esp_vec;    // effect offset

    if (pEm->Move_cnt == 1)
    {
        pMtx = &pEm->pSin_parts_ptr[0xB].Workm;
        esp_vec.vx = 0x78;
        esp_vec.vy = 0x4B0;
        esp_vec.vz = 0;
        EspCall(0x01, 0, 0, 0x2000, 0, pMtx, &esp_vec);
        EspCall(0x02, 4, 1, ONE, pEm->Cdir_y, pMtx, &esp_vec);
        EspCall(0x03, 0, 1, 0x1200, 0, pMtx, &esp_vec);
    }
    if ((pEm->Move_cnt == 8) && Tama_ck_i(PlWeapon(pEm)) == 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
        *(ULONG*)&pEm->Spd_x = 0; // Spd_x and Spd_y, one word store
        pEm->Spd_z = 0;
    }
    mv_cnt = 10;
    if (pEm->Move_no == PL_WMOT_FIRE_UP)
    {
        mv_cnt = 9;
    }
    if (pEm->Move_cnt == mv_cnt)
    {
        G_rot_st(pEm);
        Pad_vib_set0(3, 0);
        Pad_vib_set1(5, 150, 17);
    }
    if (MoveFlag(pEm, SEQ_WEP_SE))
    {
        SoundEffect(SE_BANK_ARMS, MoveWepSeNo(pEm), SE_3D, (VECTOR*)&pEm->Pos_x);
    }
    return;
}

VOID pl_w0b_t2_move(ENEMY_WORK* pEm)
{
    UCHAR mv_cnt;       // Move_cnt of the G_rot_st and vibration step (10, or 9 for Move_no 12)
    MATRIX* pMtx;       // part 0xB's Workm
    SVECTOR esp_vec;    // effect offset

    if (pEm->Move_cnt == 1)
    {
        pMtx = &pEm->pSin_parts_ptr[0xB].Workm;
        esp_vec.vx = 0x78;
        esp_vec.vy = 0x4B0;
        esp_vec.vz = 0;
        EspCall(0x01, 0, 0, 0x2000, 0, pMtx, &esp_vec);
        EspCall(0x02, 4, 1, ONE, pEm->Cdir_y, pMtx, &esp_vec);
        EspCall(0x03, 0, 1, 0x1200, 0, pMtx, &esp_vec);
    }
    if ((pEm->Move_cnt == 8) && (Tama_ck_i(PlWeapon(pEm)) == 0))
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
        *(ULONG*)&pEm->Spd_x = 0; // Spd_x and Spd_y, one word store
        pEm->Spd_z = 0;
    }
    mv_cnt = 10;
    if (pEm->Move_no == PL_WMOT_FIRE_UP)
    {
        mv_cnt = 9;
    }
    if (pEm->Move_cnt == mv_cnt)
    {
        G_rot_st(pEm);
        Pad_vib_set0(3, 0);
        Pad_vib_set1(5, 150, 17);
    }
    if (MoveFlag(pEm, SEQ_WEP_SE))
    {
        SoundEffect(SE_BANK_ARMS, MoveWepSeNo(pEm), SE_3D, (VECTOR*)&pEm->Pos_x);
    }
    return;
}

VOID pl_w0c_t2_move(ENEMY_WORK* pEm)
{
    if (MoveFlag(pEm, SEQ_WEP_SE))
    {
        SoundEffect(SE_BANK_ARMS, MoveWepSeNo(pEm), SE_3D, (VECTOR*)&pEm->Pos_x);
    }
    return;
}

VOID pl_w0d_t2_move(ENEMY_WORK* pEm)
{
    MATRIX* pMtx;       // part 0xB's Workm
    SVECTOR esp_vec;    // effect offset
    SVECTOR esp_rot;    // EspCall3D rotation

    if (pEm->Move_cnt == 2)
    {
        pMtx = &pEm->pSin_parts_ptr[0xB].Workm;
        esp_vec.vx = 0x82;
        esp_vec.vy = 0x2DA;
        esp_vec.vz = 0;
        EspCall(0x01, 0, 0, ONE, 0, pMtx, &esp_vec);
        esp_vec.vy = 0x118;
        EspCall(0x01, 4, 0, ONE, 0, pMtx, &esp_vec);
        // direction narrowed to 16 bits at the call
        EspCall(0x01, 6, 0, ONE, (SHORT)(pEm->Cdir_y + ANGLE_180), pMtx, &esp_vec);
        EspCall(0x03, 2, 1, 0xC00, 0, pMtx, &esp_vec);
        esp_vec.vy = 0x33E;
        EspCall(0x03, 4, 1, ONE, 0, pMtx, &esp_vec);
        esp_vec.vy = 0x38E;
        esp_rot.vz = ANGLE_90;
        esp_rot.vx = 0;
        esp_rot.vy = 0;
        EspCall3D(0x01, 7, 0, 0x3000, 0, pMtx, &esp_vec, &esp_rot);
    }
    return;
}

VOID pl_w0e_t2_move(ENEMY_WORK* pEm)
{
    return;
}

VOID pl_w0f_t2_move(ENEMY_WORK* pEm)
{
    MATRIX* pMat;       // part 0xB's Workm
    PARTS_W* pParts;    // part 0xB
    SVECTOR svec;       // effect offset

    if ((ULONG)pEm->Move_cnt % 3 == 1)
    {
        pParts = pEm->pSin_parts_ptr + 0xB;
        svec.vx = 0x46;
        svec.vy = 1000;
        if (G.Player.Id >= PLD_04)
        {
            svec.vz = -100;
        }
        else
        {
            svec.vz = -0x3C;
        }
        pMat = &pParts->Workm;
        EspCall(0x01, 1, 0, ONE, 0, pMat, &svec);
        EspCall(0x03, 4, 1, ONE, 0, pMat, &svec);
        Pl_weapon_vib(pEm);
    }
    if ((ULONG)pEm->Move_cnt % 6 == 1)
    {
        PARTS_W* pParts_b;    // parts array

        pParts_b = pEm->pSin_parts_ptr;
        svec.vx = 0xAA;
        svec.vy = 0x118;
        svec.vz = 0x50;
        EspCall(0x02, 1, 0, 0x900, (SHORT)((USHORT)G.Player.Cdir_y + 1200), &pParts_b[0xB].Workm, &svec);
    }
    return;
}

VOID pl_w10_t2_move(ENEMY_WORK* pEm)
{
    SVECTOR esp_vec;    // effect offset

    if ((ULONG)pEm->Move_cnt % 3 == 1)
    {
        MATRIX* pMtx;    // part 0xB's Workm

        pMtx = &pEm->pSin_parts_ptr[0xB].Workm;
        esp_vec.vx = 0x96;
        esp_vec.vy = 0x4B0;
        esp_vec.vz = 0;
        EspCall(0x03, 5, 3, 0x1200, G.Player.Cdir_y, pMtx, &esp_vec);
        Game.Plight_flg = 1;
    }
    if (pEm->Move_cnt == 1)
    {
        SoundEffect(SE_BANK_ARMS, 0x00, SE_3D, (VECTOR*)&pEm->pSin_parts_ptr[0xB].Pos_x);
        Pl_weapon_vib(pEm);
    }
    if (pEm->Move_cnt == 11)
    {
        SoundEffect(SE_BANK_ARMS, 0x0B, SE_3D, (VECTOR*)&pEm->pSin_parts_ptr[0xB].Pos_x);
    }
    return;
}

VOID pl_w11_t2_move(ENEMY_WORK* pEm)
{
    MATRIX* pMtx;       // part 0xB's Workm
    SVECTOR esp_vec;    // effect offset

    if (pEm->Move_cnt == 1)
    {
        pMtx = &pEm->pSin_parts_ptr[0xB].Workm;
        esp_vec.vx = 0;
        esp_vec.vy = 0x44C;
        esp_vec.vz = 0;
        EspCall(0x01, 0, 0, 0x2000, 0, pMtx, &esp_vec);
        EspCall(0x02, 5, 1, ONE, pEm->Cdir_y, pMtx, &esp_vec);
        EspCall(0x03, 2, 1, 0x1A00, 0, pMtx, &esp_vec);
        esp_vec.vx = 300;
        esp_vec.vy = -900;
        EspCall(0x03, 2, 1, 0x1500, 0, pMtx, &esp_vec);
    }
    return;
}

VOID pl_w12_t2_move(ENEMY_WORK* pEm)
{
    LONG rnd_r;         // Rnd() result; (rnd_r % 10) * 20 is added to the effect heading
    MATRIX* pMtx;       // part 0xB's Workm
    PARTS_W* pP_ptr;    // parts array
    SVECTOR esp_vec;    // effect offset
    SVECTOR esp_rot;    // EspCall3D rotation

    if ((ULONG)pEm->Move_cnt % 3 == 1)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        pMtx = &pP_ptr[0xB].Workm;
        esp_vec.vx = -200;
        esp_vec.vy = 0x4CE;
        esp_vec.vz = 0;
        esp_rot.vx = 0;
        esp_rot.vy = -200;
        esp_rot.vz = ANGLE_90;
        EspCall(0x01, 0, 0, ONE, 0, pMtx, &esp_vec);
        EspCall(0x03, 4, 1, 0xA00, 0, pMtx, &esp_vec);
        esp_vec.vx = -0x96;
        esp_vec.vy = 0x5D2;
        EspCall3D(0x01, 7, 0, 0x5000, 0, pMtx, &esp_vec, &esp_rot);
        Pl_weapon_vib(pEm);
    }
    if ((ULONG)pEm->Move_cnt % 6 == 1)
    {
        pMtx = &pEm->pSin_parts_ptr[0xB].Workm;
        esp_vec.vx = -200;
        esp_vec.vy = 400;
        esp_vec.vz = 0;
        EspCall(0x03, 4, 1, 0x1200, 0, pMtx, &esp_vec);
        if ((ULONG)pEm->Move_cnt % 6 == 1)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            esp_vec.vy = 0x82;
            esp_vec.vx = -200;
            esp_vec.vz = 0x14;
            // Rnd() is declared int in this object: not masked, and % 10 is a signed divide
            rnd_r = Rnd();
            // only the low 16 bits of the direction reach EspCall, sign-extended by the (SHORT) cast
            EspCall(0x02, 1, 0, 0xA00, (SHORT)(G.Player.Cdir_y + (ANGLE_180 + ANGLE_45) + (rnd_r % 10) * 20), &pP_ptr[0xB].Workm, &esp_vec);
        }
    }
    return;
}

VOID pl_mv05_w1_t3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    LONG rnd_r;         // Rnd() result, used in the splash effect parameter
    ULONG ck_ret;       // JointMove result: nonzero when the motion has ended
    PARTS_W* pP_ptr;    // parts array (parts 0xB and 0xE are tested against the water)
    SVECTOR esp_vec;    // splash offset

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, PL_WMOT_AIM_RAISE, 1, PL_HOKAN_LONG);
    }
    if (pEm->Water != 0)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        esp_vec.vx = 0;
        esp_vec.vy = 200;
        esp_vec.vz = 0;
        if ((INT)pEm->Water < pP_ptr[0xB].Workm.t[1] + 300)
        {
            // Rnd() is declared int in this object: the result is not masked
            rnd_r = Rnd();
            EspCall(0x1A, 0, 0, rnd_r * 4 + 0x60C, pEm->Cdir_y, &pP_ptr[0xB].Workm, &esp_vec);
        }
        pP_ptr = pEm->pSin_parts_ptr;
        if ((INT)pEm->Water < pP_ptr[0xE].Workm.t[1] + 300)
        {
            rnd_r = Rnd();
            EspCall(0x1A, 0, 0, rnd_r * 4 + 0x60C, pEm->Cdir_y, &pP_ptr[0xE].Workm, &esp_vec);
        }
    }
    if ((Key & KEY_LEFT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + -0x40;
    }
    if ((Key & KEY_RIGHT) != 0)
    {
        pEm->Cdir_y += 0x40;
    }
    ck_ret = JointMove(pEm, Kan, Seq, JOINT_REV, 0x100);
    if (ck_ret != 0)
    {
        *(UINT*)&pEm->Routine_0 = PL_R0_MOVE;    // Routine_1..3 cleared
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        G.Status_flg &= ~STAT_BG_HOLD;
    }
    return;
}

VOID pl_mv05_w1_t4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    ULONG ck_ret;       // JointMove result: nonzero when the motion has ended
    PARTS_W* pP_ptr;    // parts array (part 0xB for the weapon 13 effect)
    SVECTOR esp_vec;    // effect offset

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, PL_WMOT_RELOAD, 0, PL_HOKAN_NORMAL);
    }
    ck_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    if (ck_ret != 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
    }
    if (MoveFlag(pEm, SEQ_WEP_SE))
    {
        SoundEffect(SE_BANK_ARMS, MoveWepSeNo(pEm), SE_3D, (VECTOR*)&pEm->Pos_x);
    }
    if (MoveFlag(pEm, SEQ_WEP_EJECT) && ((pEm->Status_flg & STATUS_FLG_TAMA_CK) != 0))
    {
        if (PlWeapon(pEm) == ITEM_13)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            esp_vec.vx = 100;
            esp_vec.vy = 0xDC;
            esp_vec.vz = 0;
            EspCall(0x02, 7, 0, 0x800, pEm->Cdir_y, &pP_ptr[0xB].Workm, &esp_vec);
        }
        else
        {
            Mag_set(pEm);
        }
        pEm->Status_flg &= ~STATUS_FLG_TAMA_CK;
    }
    if (MoveFlag(pEm, SEQ_WEP_RELOAD))
    {
        Tama_reload();
        pEm->Status_flg |= STATUS_FLG_TAMA_CK;
    }
    return;
}

VOID pl_mv05_w1_t5(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    CHAR tmr_old;       // Timer3 before this frame's decrement
    LONG ck_ret;        // Goto00_ck result (0 = already facing the target)
    ENEMY_WORK* pTgt;   // tracked enemy (pEm->pEnemy_ptr)

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = PL_AIM_RUN;
        pl_mv05_sub(pEm);
        pTgt = (ENEMY_WORK*)pEm->pEnemy_ptr;
        if (pTgt == pEm) goto end_state;
        SetMove(pEm, PL_WMOT_AIM_RAISE, 3, PL_HOKAN_LONG);
        pEm->Timer3 = 12;
    case PL_AIM_RUN:
        pTgt = (ENEMY_WORK*)pEm->pEnemy_ptr;
        if (pTgt != pEm)
        {
            Goto00(pEm, pTgt->Pos_x, pTgt->Pos_z, 0xD8);
        }
        ck_ret = Goto00_ck(pEm, pTgt->Pos_x, pTgt->Pos_z, 0x10);
        if (ck_ret == 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
        }
        tmr_old = pEm->Timer3;
        pEm->Timer3 = tmr_old - 1;
        if (tmr_old != 0)
        {
            return;
        }
    end_state:
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
    default:
        return;
    }
}

VOID pl_mv05_sub(ENEMY_WORK* pEm)
{
    register ULONG Num;         // enemies left to scan in this pass
    register ULONG Max;         // G.Enemy_num, Num's seed for the second pass
    register ULONG i = 2;       // index into G.pEnemy
    register ULONG Ok = 0;      // enemies counted by the first pass
    register ULONG No = 0;      // G.pEnemy index of the chosen target, 0 = none yet
    register ULONG Mok = 0;     // previous No, fallback when the chosen target is the current one
    register ULONG W_num;       // index where the first pass stopped (the current target)
    register ENEMY_WORK* pE;    // enemy being tested
    VECTOR V;                   // sight line end: candidate's Atd[0] x/z, y of its part Neck_no

    Num = G.Enemy_num;

    Max = Num;
    if (Num == 0)
    {
        pEm->pEnemy_ptr = (ULONG*)pEm;
        return;
    }
    do
    {
        pE = G.pEnemy[i];
        if (pE->Be_flg & EM_BE_ENABLED)
        {
            Ok++;
            Num--;
            if ((ENEMY_WORK*)pEm->pEnemy_ptr == pE)
            {
                break;
            }
        }
        i++;
    } while (Num != 0);

    W_num = i;

    i = W_num + 1;
    if (Max == Ok)
    {
        i = 2;
    }

    Num = Max;
    do
    {
        pE = G.pEnemy[i];
        if (pE->Be_flg & EM_BE_ENABLED)
        {
            V.vx = pE->Atd[0].X;
            V.vy = pE->pSin_parts_ptr[pEm->Neck_no].Workm.t[1];
            V.vz = pE->Atd[0].Z;

            Num--;
            if (pE->Life >= 0 && Goto00_ck(pEm, pE->Pos_x, pE->Pos_z, ANGLE_90) == 0
                && Sca_ck_line((VECTOR*)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t, &V, SCA_WEP, SCA_LINE_3D) == 0
                && (pE->Type & (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG)) == 0)
            {
                Mok = No;
                No = i;
            }
        }

        if (&G.pEnemy[i] == G.ppEnemy_end)
        {
            i = 2;
        }
        else
        {
            i++;
        }
    } while (Num != 0);

    if (No == 0)
    {
        pEm->pEnemy_ptr = (ULONG*)pEm;
        return;
    }

    if (W_num == No && Mok != 0)
    {
        No = Mok;
    }

    pEm->pEnemy_ptr = (ULONG*)G.pEnemy[No];
}

UCHAR pl_bow_init(ENEMY_WORK* pEm, ULONG No)
{
    PARTS_W* pO;            // arrow part searched, then claimed
    PARTS_W* pOya;          // part 0xB, parent of the claimed arrow
    PARTS_W* pHand;         // part 0xB; Timer0 is the last slot used (round robin over 0-2 when none is free)
    ULONG loop_cnt = 6;     // arrow slots left to search
    ULONG bow_idx;          // slot index, stored in pHand->Timer0 on success

    pO = pEm->pSin_parts_ptr + 0x14;
    if (pEm->Id == PLD_0E)
    {
        pO = pEm->pSin_parts_ptr + 0x11;
    }
    pHand = pEm->pSin_parts_ptr + 0xB;

    bow_idx = 0;
    do
    {
        if (PartsBow(pO)->R_0 == 0xFF)
        {
            PartsBow(pO)->R_0 = 0;
            pO->Be_flg = PARTS_BE_PRESENT;
            pO->Pos_x = 200;
            pO[1].Be_flg = PARTS_BE_PRESENT;
            pO->Pos_y = 0x390;
            pO->Pos_z = 0;
            if (No == 1)
            {
                pO->Pos_z = 100;
            }
            if (No == 2)
            {
                pO->Pos_z = -100;
            }
            *(ULONG*)&pO->M[0][0] = ONE;
            *(ULONG*)&pO->M[0][2] = 0;
            *(ULONG*)&pO->M[1][1] = ONE;
            *(ULONG*)&pO->M[2][0] = 0;
            *(ULONG*)&pO->M[2][2] = ONE;
            CompM((MATRIX*)pO->pSuper, (MATRIX*)pO->M, &pO->Workm);
            pO->Rot_y = pEm->Cdir_y;
            pOya = pEm->pSin_parts_ptr + 0xB;
            pO->Be_flg = PARTS_BE_PRESENT;
            pO->pSuper = (ULONG*)&pOya->Workm;
            pO->pOya_parts = (ULONG*)pOya;
            pHand->Timer0 = bow_idx;
            return 1;
        }
        pO += 2;
        bow_idx++;
    } while (--loop_cnt);

    pHand->Timer0++;
    if ((SHORT)pHand->Timer0 > 2)
    {
        pHand->Timer0 = 0;
    }
    pO = pEm->pSin_parts_ptr + 0x14 + (SHORT)pHand->Timer0 * 2;
    if (pEm->Id == PLD_0E)
    {
        pO -= 3;
    }
    PartsBow(pO)->R_0 = 0;
    pO->Be_flg = PARTS_BE_PRESENT;
    pO[1].Be_flg = PARTS_BE_PRESENT;
    pO->Rot_y = pEm->Cdir_y;
    pOya = pEm->pSin_parts_ptr + 0xB;
    pO->Be_flg = PARTS_BE_PRESENT;
    pO->pSuper = (ULONG*)&pOya->Workm;
    pO->pOya_parts = (ULONG*)pOya;
    pO->Be_flg |= PARTS_BE_KEEP_WORKM;
    *(ULONG*)&pO->M[0][0] = ONE;
    *(ULONG*)&pO->M[0][2] = 0;
    *(ULONG*)&pO->M[1][1] = ONE;
    *(ULONG*)&pO->M[2][0] = 0;
    *(ULONG*)&pO->M[2][2] = ONE;
    pO->Pos_x = 200;
    pO->Pos_y = 0x390;
    pO->Pos_z = 0;
    if (No == 1)
    {
        pO->Pos_z = 100;
    }
    if (No == 2)
    {
        pO->Pos_z = -100;
    }
    CompM((MATRIX*)pO->pSuper, (MATRIX*)pO->M, &pO->Workm);
    return 0;
}

UCHAR pl_bow_clr(ENEMY_WORK* pEm)
{
    PARTS_W* pP_base;   // parts array, then part 0xB
    MATRIX* m0;         // the arrow part's old pSuper, used for the CompM below
    PARTS_W* pP_ptr;    // arrow part being cleared
    INT loop_cnt;       // arrow slots left

    loop_cnt = 6;
    pP_ptr = pEm->pSin_parts_ptr + 0x14;
    if (pEm->Id == PLD_0E)
    {
        pP_ptr = pEm->pSin_parts_ptr + 0x11;
    }
    do
    {
        PartsBow(pP_ptr)->R_0 = 0xFF;
        pP_ptr->Be_flg = 0;
        m0 = (MATRIX*)pP_ptr->pSuper;
        pP_ptr[1].Be_flg = 0;
        *(ULONG*)&pP_ptr->M[0][0] = ONE;
        *(ULONG*)&pP_ptr->M[0][2] = 0;
        *(ULONG*)&pP_ptr->M[1][1] = ONE;
        *(ULONG*)&pP_ptr->M[2][0] = 0;
        *(ULONG*)&pP_ptr->M[2][2] = ONE;
        CompM(m0, (MATRIX*)pP_ptr->M, &pP_ptr->Workm);
        pP_ptr->Rot_y = pEm->Cdir_y;
        // pSuper and pOya_parts come from the same base pointer and are stored in that order, with
        // pP_base advanced by 0xB in between
        pP_base = pEm->pSin_parts_ptr;
        pP_ptr->pSuper = (ULONG*)&pP_base[0xB].Workm;
        pP_base += 0xB;
        pP_ptr->pOya_parts = (ULONG*)pP_base;
        pP_ptr += 2;
        loop_cnt = loop_cnt + -1;
    } while (loop_cnt != 0);
    pP_base = pEm->pSin_parts_ptr;
    pP_base[0xB].Timer0 = 0;
    return 0;
}

ENEMY_WORK* Bow_Lim_dir_ck(VECTOR* pV, SHORT Cdir_y, ULONG Lim, SHORT Dir)
{
    SHORT Tdir;             // direction from pV to the target
    INT dx;                 // x distance to the target
    ULONG best_dist;        // distance of the nearest qualifying target, starts at Lim
    INT dz;                 // z distance to the target
    ULONG dist;             // ground distance to the target
    LONG ret;               // Goto_pro result (0 = within Dir of Tdir)
    ENEMY_WORK* pTgt;       // target being tested
    ENEMY_WORK** ppTgt;     // cursor over G.pEnemy, from slot 2 to G.ppEnemy_end
    ENEMY_WORK* pBest;      // nearest qualifying target
    INT dif_xz[2];          // dif_xz[0] = dx, passed to Goto_pro as its SHORT* output
    GLOBAL* pG = &G;

    pBest = NULL;
    if (G.Enemy_num != 0)
    {
        best_dist = Lim;
        ppTgt = pG->pEnemy + 2;
        do
        {
            pTgt = *ppTgt;
            if (((pTgt->Be_flg & EM_BE_ENABLED) == 0) || ((pTgt->Type & (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG | EM_TYPE_LOW_PRIO_FLG)) != 0))
            {
                ppTgt++;
                continue;
            }
            dx = pV->vx - pTgt->Pos_x;
            dz = pV->vz - pTgt->Pos_z;
            dif_xz[0] = dx;
            dist = SquareRoot0(dx * dx + dz * dz);
            Tdir = Direction_ck(pV->vx, pV->vz, pTgt->Pos_x, pTgt->Pos_z);
            if (pTgt->Life < 0)
            {
                ppTgt++;
                continue;
            }
            ret = Goto_pro(Tdir, Cdir_y, Dir, (SHORT*)dif_xz);
            if ((ret == 0) && (dist < best_dist))
            {
                best_dist = dist;
                pBest = pTgt;
            }
            ppTgt++;
        } while (ppTgt != pG->ppEnemy_end);
        if (pBest != NULL)
        {
            return pBest;
        }
    }
    return G.pEm;
}

VOID pl_bow(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;       // arrow part being updated
    register PARTS_W* pP_tgt;       // homing target's hit part
    register PARTS_W* pO;           // part 0xB on removal (case 4), the hit enemy's part in cases 5-6
    register ULONG loop_cnt = 6;    // arrow slots left
    SVECTOR spd_vec;                // scratch: launch and wobble angles, velocities, effect offsets
    SVECTOR dpos_vec;               // this frame's position delta, added to the arrow's Workm translation
    MATRIX mtx_rot;                 // launch rotation
    UCHAR add_flg = 1;              // 0 undoes the flight step on a launch frame; never reset, so later slots do not move either
    SVECTOR dir_vec;                // vector toward the target's hit part (divided by 8 in flight)
    SVECTOR dead_vec;               // unused, keeps the stack layout
    SVECTOR ang_tgt;                // Bow_3D: angle toward the homing target
    SVECTOR ang_cur;                // Bow_3D: arrow's current angle (from dpos_vec)
    SHORT goto_out;                 // Goto_pro's new direction
    register SHORT water_h;         // Water_ck height, for the splash check
    register ULONG rng_no;          // hit-part index (Bow_goto_parts_no), a distance scratch in case 5
    register ENEMY_WORK* pTgt;      // homing target enemy

    // the initialiser is block-copied from .rdata
    ATTACK_WORK atk_wk = { -500, 0, 375, 25 };    // attack box passed to Pos_em_at_ck

    pP_ptr = pEm->pSin_parts_ptr + 0x14;
    if (pEm->Id == PLD_0E)
    {
        pP_ptr = pEm->pSin_parts_ptr + 0x11;
    }

    do
    {
        if (BowParts->R_0 != 0xFF)
        {
            switch (BowParts->R_0)
            {
            case 0:
                pP_ptr->Be_flg |= PARTS_BE_KEEP_WORKM | PARTS_BE_CUT_CK;
                BowParts->R_0 = 1;
                pP_ptr[1].Be_flg |= PARTS_BE_CUT_CK;

                pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;
                pP_ptr->Size_x = ONE;
                pP_ptr->Size_y = 0x2000;
                pP_ptr->Size_z = ONE;
                pP_ptr[1].Be_flg |= PARTS_BE_SCALE_SIZE;
                pP_ptr[1].Size_x = ONE;
                pP_ptr[1].Size_y = 0x2000;
                pP_ptr[1].Size_z = ONE;

                pP_ptr->Timer0 = 10;
                pP_ptr->Timer1 = 0;
                pP_ptr->Timer2 = 0;

                spd_vec.vx = 0;
                spd_vec.vz = 20 - (Rnd() & 1) * 40;
                if (pP_ptr->Pos_z == -100)
                {
                    spd_vec.vx = 100;
                    spd_vec.vz = 30 - (Rnd() & 1) * 60;
                }
                if (pP_ptr->Pos_z == 100)
                {
                    spd_vec.vx = -100;
                    spd_vec.vz = 30 - (Rnd() & 1) * 60;
                }

                spd_vec.vy = 0;
                RotMatrix(&spd_vec, &mtx_rot);
                MulMatrix(&pP_ptr->Workm, &mtx_rot);

                Sca_get_ground((VECTOR*)pP_ptr->Workm.t, 200, SCA_ESP, SCA_GROUND_OM);

                if (Ground_in_flg)
                {
                    BowParts->R_0 = 2;
                    return;
                }

                add_flg = 0;

            case 1:
                spd_vec.vx = 0;
                spd_vec.vy = 800;
                spd_vec.vz = 0;
                ApplyMatrixSV(&pP_ptr->Workm, &spd_vec, &dpos_vec);
                pP_ptr->Workm.t[0] += dpos_vec.vx;
                pP_ptr->Workm.t[1] += dpos_vec.vy;
                pP_ptr->Workm.t[2] += dpos_vec.vz;

                if (!add_flg)
                {
                    pP_ptr->Workm.t[0] -= dpos_vec.vx;
                    pP_ptr->Workm.t[1] -= dpos_vec.vy;
                    pP_ptr->Workm.t[2] -= dpos_vec.vz;
                }

                Bow_3D(&dpos_vec, &ang_cur);

                BowParts->Dir_y = ang_cur.vy;

                if (!pP_ptr->Pos_z)
                {
                    pTgt = Bow_Lim_dir_ck((VECTOR*)pP_ptr->Workm.t, ang_cur.vy, 10000, 800);
                }
                else
                {
                    pTgt = Bow_Lim_dir_ck((VECTOR*)pP_ptr->Workm.t, ang_cur.vy, 5000, 800);
                }

                rng_no = (USHORT)Bow_goto_parts_no(pTgt, &pP_ptr->Workm, Pl_bow_hit_parts);

                pP_tgt = pTgt->pSin_parts_ptr + rng_no;
                dir_vec.vx = (pP_tgt->Workm.t[0] - pP_ptr->Workm.t[0]) >> 3;
                dir_vec.vy = (pP_tgt->Workm.t[1] - pP_ptr->Workm.t[1]) >> 3;
                dir_vec.vz = (pP_tgt->Workm.t[2] - pP_ptr->Workm.t[2]) >> 3;
                Bow_3D(&dir_vec, &ang_tgt);

                if (pTgt != pEm && pP_ptr->Timer0)
                {
                    Goto_pro(ang_tgt.vy, ang_cur.vy, 0x20, &goto_out);
                    ang_cur.vy = goto_out;
                    Goto_pro(ang_tgt.vz, ang_cur.vz, 0x58, &goto_out);
                    ang_cur.vz = goto_out;
                    RotMatrix(&ang_cur, &pP_ptr->Workm);

                    pP_ptr->Timer0 -= 1;
                }

                Sca_get_ground((VECTOR*)pP_ptr->Workm.t, 100, SCA_ESP, SCA_GROUND_OM);

                if (Ground_in_flg)
                {
                    BowParts->R_0 = 2;
                }

                if (pP_ptr->Workm.t[1] < Ceiling)
                {
                    BowParts->R_0 = 2;
                }

                if (pP_ptr->Workm.t[0] < -30000 || pP_ptr->Workm.t[0] > 30000)
                {
                    BowParts->R_0 = 2;
                    pP_ptr->Timer1 = 1;
                }
                if (pP_ptr->Workm.t[1] < -30000 || pP_ptr->Workm.t[1] > 30000)
                {
                    BowParts->R_0 = 2;
                    pP_ptr->Timer1 = 1;
                }
                if (pP_ptr->Workm.t[2] < -30000 || pP_ptr->Workm.t[2] > 30000)
                {
                    BowParts->R_0 = 2;
                    pP_ptr->Timer1 = 1;
                }

                BowParts->pAe = (ENEMY_WORK*)Pos_em_at_ck((VECTOR*)pP_ptr->Workm.t, pP_ptr->Rot_y, &atk_wk, ITEM_12);

                if (BowParts->pAe)
                {
                    rng_no = Bow_goto_parts_no(BowParts->pAe, &pP_ptr->Workm, Pl_bow_hit_parts);
                    rng_no &= 0xFFFF;
                }

                water_h = Water_ck(pP_ptr->Workm.t[0], pP_ptr->Workm.t[2]);
                if (water_h)
                {
                    if (water_h < pP_ptr->Workm.t[1])
                    {
                        // ang_cur.vy is re-read and narrowed as (SHORT)((USHORT)ang_cur.vy + 0x800) for each call;
                        // Rnd() is declared int in this object, so its result is not masked
                        EspCall(0x1A, 0, 0, Rnd() * 2 + 0x418, (SHORT)((USHORT)ang_cur.vy + ANGLE_180), &pP_ptr->Workm, 0);

                        spd_vec.vy = 200;
                        EspCall(0x1A, 0, 0, Rnd() * 2 + 0x418, (SHORT)((USHORT)ang_cur.vy + ANGLE_180), &pP_ptr->Workm, &spd_vec);

                        spd_vec.vy = 400;
                        EspCall(0x1A, 0, 0, Rnd() * 2 + 0x418, (SHORT)((USHORT)ang_cur.vy + ANGLE_180), &pP_ptr->Workm, &spd_vec);

                        spd_vec.vy = 600;
                        EspCall(0x1A, 0, 0, Rnd() * 2 + 0x418, (SHORT)((USHORT)ang_cur.vy + ANGLE_180), &pP_ptr->Workm, &spd_vec);
                    }

                    // PARTS_W.Timer2 is plain CHAR (unsigned), so a signed read needs the SCHAR lvalue form
                    if (!*(SCHAR*)&pP_ptr->Timer2 && water_h < pP_ptr->Workm.t[1])
                    {
                        pP_ptr->Timer2 = 1;
                        spd_vec.vx = pP_ptr->Workm.t[0];
                        spd_vec.vy = water_h;
                        spd_vec.vz = pP_ptr->Workm.t[2];
                        EspCall(0x1A, 5, 0, Rnd() * 2 + 0x418, 0, &GsIDMATRIX, &spd_vec);
                    }
                }

                if (BowParts->pAe)
                {
                    BowParts->R_0 = 5;
                    BowParts->Hit_no = rng_no;

                    BowParts->pAe->pDamage_work = pP_ptr;
                    if (BowParts->pAe->Id == EMD_21)
                    {
                        BowParts->pAe->Spd_x = dpos_vec.vx;
                        BowParts->pAe->Spd_y = dpos_vec.vy;
                        BowParts->pAe->Spd_z = dpos_vec.vz;
                    }
                }

                break;

            case 2:
                pP_ptr->Be_flg &= ~PARTS_BE_SCALE_SIZE;
                pP_ptr[1].Be_flg &= ~PARTS_BE_SCALE_SIZE;

                if (!pP_ptr->Timer1)
                {
                    SoundEffect(SE_BANK_ARMS, 0x0A, SE_3D, (VECTOR*)pP_ptr->Workm.t);
                }

                pP_ptr->Timer0 = 20;
                BowParts->R_0 = 3;

                pP_ptr[1].Be_flg = 0;

                pP_ptr->Timer3 = pP_ptr->Workm.t[1];
                // Timer1 nonzero (left the +/-30000 bounds) muted the sound above; from here it is the
                // wobble sign, flipped every frame
                pP_ptr->Timer1 = -1;

                spd_vec.vx = 0;
                spd_vec.vy = 400;
                spd_vec.vz = 0;
                ApplyMatrixSV(&pP_ptr->Workm, &spd_vec, &dpos_vec);
                spd_vec.vx = pP_ptr->Workm.t[0] += dpos_vec.vx;
                spd_vec.vy = pP_ptr->Workm.t[1] += dpos_vec.vy;
                spd_vec.vz = pP_ptr->Workm.t[2] += dpos_vec.vz;

            case 3:
                spd_vec.vx = 0;
                spd_vec.vy = pP_ptr->Timer0 * (pP_ptr->Timer1 << 3);
                spd_vec.vz = pP_ptr->Timer0 * (pP_ptr->Timer1 << 3);
                RotMatrix(&spd_vec, &mtx_rot);
                MulMatrix0(&pP_ptr->Workm, &mtx_rot, &pP_ptr->Workm);
                pP_ptr->Timer1 *= -1;

                if ((USHORT)pP_ptr->Timer0-- == 0)
                {
                    BowParts->R_0 = 4;
                }

                if (*(INT*)&G.SaveData.Stage_no == 0x90004)
                {
                    if (!Hani_ck((VECTOR*)pP_ptr->Workm.t, Bow_Room509))
                    {
                        pP_ptr->Workm.t[1] -= 180;
                    }
                }

                break;

            case 4:
                pP_ptr->Be_flg = 0;
                pP_ptr[1].Be_flg = 0;
                BowParts->R_0 = 0xFF;

                pO = pEm->pSin_parts_ptr + 0xB;
                pP_ptr->pSuper = (ULONG*)&pO->Workm;
                pP_ptr->pOya_parts = (ULONG*)pO;
                pP_ptr->Be_flg |= PARTS_BE_KEEP_WORKM;
                pP_ptr->Pos_x = 200;
                pP_ptr->Pos_y = 0x390;
                pP_ptr->Pos_z = 0;

                break;

            case 5:
                pP_ptr->Be_flg &= ~PARTS_BE_SCALE_SIZE;
                pP_ptr->Timer0 = 75;
                pP_ptr[1].Be_flg &= ~PARTS_BE_SCALE_SIZE;
                if (BowParts->pAe->Id == EMD_36 || BowParts->pAe->Id == EMD_23)
                {
                    pP_ptr->Timer0 = 10;
                }
                if (BowParts->pAe->Id == EMD_26)
                {
                    pP_ptr->Timer0 = 0;
                }
                BowParts->R_0 = 6;

                pP_ptr->Timer3 = pP_ptr->Workm.t[1];
                pP_ptr->Timer1 = -1;

                pP_tgt = BowParts->pAe->pSin_parts_ptr + BowParts->Hit_no;
                dir_vec.vx = pP_tgt->Workm.t[0] - pP_ptr->Workm.t[0];
                dir_vec.vy = pP_tgt->Workm.t[1] - pP_ptr->Workm.t[1];
                dir_vec.vz = pP_tgt->Workm.t[2] - pP_ptr->Workm.t[2];
                Bow_3D(&dir_vec, &ang_tgt);
                RotMatrix(&ang_tgt, &pP_ptr->Workm);

                rng_no = SquareRoot0(dir_vec.vx * dir_vec.vx + dir_vec.vz * dir_vec.vz);
                rng_no = SquareRoot0(rng_no * rng_no + dir_vec.vy * dir_vec.vy);

                spd_vec.vx = 0;
                spd_vec.vy = (rng_no >> 2) * 3;
                spd_vec.vz = 0;
                ApplyMatrixSV(&pP_ptr->Workm, &spd_vec, &dpos_vec);
                pP_ptr->Workm.t[0] += dpos_vec.vx;
                pP_ptr->Workm.t[1] += dpos_vec.vy;
                pP_ptr->Workm.t[2] += dpos_vec.vz;

                SoundEffect(SE_BANK_ARMS, 0x0F, SE_3D, (VECTOR*)pP_ptr->Workm.t);

                pO = BowParts->pAe->pSin_parts_ptr + BowParts->Hit_no;
                MulLMatrix(&pO->Workm, &pP_ptr->Workm, (MATRIX*)pP_ptr->M);
                pP_ptr->pSuper = (ULONG*)&pO->Workm;
                pP_ptr->pOya_parts = (ULONG*)pO;
                pP_ptr->Be_flg &= ~PARTS_BE_KEEP_WORKM;
                if (!(BowParts->pAe->Be_flg & EM_BE_NO_STUCK_EFFECT))
                {
                    pO = BowParts->pAe->pSin_parts_ptr + BowParts->Hit_no;
                    spd_vec.vx = pP_ptr->Pos_x;
                    spd_vec.vy = pP_ptr->Pos_y;
                    spd_vec.vz = pP_ptr->Pos_z;
                    // direction narrowed as (SHORT)((USHORT)BowParts->Dir_y - 0x800)
                    EspCallT(0x00, (BowParts->pAe->Be_flg >> EM_BE_EFF_CLUT_SHIFT) & ESP_TYPE(0, 3), 0x1BB8, (SHORT)((USHORT)BowParts->Dir_y - ANGLE_180), &pO->Workm, &spd_vec);
                }

            case 6:
                if ((USHORT)pP_ptr->Timer0-- == 0)
                {
                    BowParts->R_0 = 4;
                }

                if (!(pP_ptr->Timer0 & 3) && !(BowParts->pAe->Be_flg & EM_BE_NO_STUCK_EFFECT))
                {
                    pO = BowParts->pAe->pSin_parts_ptr + BowParts->Hit_no;
                    spd_vec.vx = pP_ptr->Pos_x;
                    spd_vec.vy = pP_ptr->Pos_y;
                    spd_vec.vz = pP_ptr->Pos_z;
                    // direction narrowed as in case 5; Rnd() is int and not masked
                    EspCallT(0x00, (BowParts->pAe->Be_flg >> EM_BE_EFF_CLUT_SHIFT) & ESP_TYPE(0, 3), (Rnd() + 0x200) * 2, (SHORT)((USHORT)BowParts->Dir_y - ANGLE_180), &pO->Workm, &spd_vec);
                }
            }
        }
        pP_ptr++;
        pP_ptr++;
        do
        {
        } while (0);
    } while (--loop_cnt);
}

LONG Goto_pro(LONG Tdir, LONG Pdir, LONG Add_dir, SHORT* pDir)
{
    LONG ang_diff;    // Tdir - Pdir offset by Add_dir, wrapped to 12 bits
    SHORT new_dir;    // direction stored through pDir

    new_dir = Tdir;
    ang_diff = (Add_dir + (Tdir - Pdir)) & ANGLE_MASK;
    if (ang_diff < ((SHORT)Add_dir << 1))
    {
        *pDir = new_dir;
        return 0;
    }
    // step toward Tdir: Pdir - Add_dir, or Pdir + Add_dir (as Pdir - Add_dir + Add_dir * 2) when ang_diff <= 0x800
    Pdir = Pdir - Add_dir;
    new_dir = Pdir;
    if ((ULONG)ang_diff < (ANGLE_180 + 1))
    {
        new_dir = Pdir + Add_dir * 2;
    }
    *pDir = new_dir;
    return 1;
}

VOID Bow_3D(SVECTOR* pTs, SVECTOR* pRot)
{
    SHORT rot_y;    // heading of pTs
    SHORT rot_x;    // elevation of pTs
    LONG Vx;        // horizontal length of pTs

    rot_y = Rot_3D((INT)pTs->vx, (INT)pTs->vz);
    Vx = SquareRoot0((INT)pTs->vx * (INT)pTs->vx + (INT)pTs->vz * (INT)pTs->vz);
    rot_x = Rot_3D(Vx, -(INT)pTs->vy);
    pRot->vx = 0;
    pRot->vy = rot_y;
    pRot->vz = (rot_x - (UINT)ANGLE_90) & ANGLE_MASK;
    return;
}

SHORT Rot_3D(LONG Vx, LONG Vz)
{
    LONG Kakudo;    // angle, 12-bit

    Kakudo = ANGLE_90;
    if (0 < Vz)
    {
        Kakudo = ANGLE_270;
    }
    if (Vx != 0)
    {
        Kakudo = catan((Vz << 0xC) / Vx);
        // base 0x1000 or 0x800, masked to 12 bits; 0x1000 & 0xFFF is 0, so a non-negative Vx gives -atan
        return (((Vx < 0) ? ANGLE_180 : ANGLE_360) - Kakudo) & ANGLE_MASK;
    }
    return Kakudo;
}

ULONG Pos_em_at_ck(VECTOR* pP, SHORT Cdir_y, ATTACK_WORK* pAtw, ULONG W_no)
{
    GLOBAL* pG = &G;
    ENEMY_WORK** ppTgt;         // cursor over G.pEnemy, from slot 2 to G.ppEnemy_end
    ULONG dmg_lv;               // damage level, W_no bits 28-31
    ENEMY_WORK* pHit = 0;       // target hit: the first in slot order, or the latest with W_no bit 16
    ENEMY_WORK* pTgt;           // target being tested
    ULONG Ck;                   // offset of pP into the target's padded height span
    LONG ang_dif;               // half the target's Ofs_y, then hit direction minus its facing
    ATTACK_WEAPON_EM* pAwe;     // damage table row of the hit target

    if (G.Enemy_num)
    {
        dmg_lv = W_no >> 0x1C;
        ppTgt = &pG->pEnemy[2];
        do
        {
            pTgt = *ppTgt;
            // four separate skip tests
            if (!(pTgt->Be_flg & EM_BE_ENABLED))
            {
                ppTgt++;
                continue;
            }
            if (pTgt->Damage_cnt)
            {
                ppTgt++;
                continue;
            }
            if (pTgt->Life < 0)
            {
                ppTgt++;
                continue;
            }
            if (pTgt->Type & (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG))
            {
                ppTgt++;
                continue;
            }
            pTgt->Damage_flg &= DAMAGE_FLG_FIXED_CLEAR_MASK;
            Ck = pTgt->Pos_y + pTgt->Atd[0].Ofs_y + (100 + pTgt->Atd[0].At_h) - pP->vy;
            if (Ck < (pTgt->Atd[0].At_h + 100) * 2)
            {
                pAtw->Half_R_z += pTgt->Eff_at_r >> 2;
                pAtw->R_x += pTgt->Eff_at_r >> 2;
                if (Attack_r_ck1(pP, Cdir_y, (VECTOR*)pTgt->Atd, pAtw))
                {
                    pTgt->Damage_flg |= 1;
                    pHit = pTgt;
                    if (W_no & 0x10000)
                    {
                        pAwe = pEnemy_damage_tbl[pHit->Id - PLD_COUNT];
                        pAwe += (W_no & 0xFFFF) - 1;
                        pHit->Life -= (pAwe->Damage >> (dmg_lv * 10)) & 0x3FF;
                        if (*(LONG*)&pHit->Routine_0 != (SetActorState(EM_R0_DAMAGE, ITEM_12, RNO_INIT)))
                        {
                            pHit->Tmp_routine = *(LONG*)&pHit->Routine_0;
                        }
                        *(LONG*)&pHit->Routine_0 = EM_R0_DAMAGE;
                        if (pHit->Life < 0)
                        {
                            *(LONG*)&pHit->Routine_0 = EM_R0_DIE;
                        }
                        pHit->Damage_no = 1;
                        if (W_no & 0x20000)
                        {
                            ang_dif = pHit->Atd[0].Ofs_y >> 1;
                            if (pHit->Pos_y + ang_dif < pP->vy)
                            {
                                pHit->Damage_no = 0;
                            }
                            if (pHit->Be_flg & EM_BE_HIT_PART2)
                            {
                                if (pP->vy < pHit->Pos_y + ang_dif * 2 + ang_dif)
                                {
                                    pHit->Damage_no = 2;
                                }
                            }
                        }
                        pHit->Damage_no += dmg_lv * 3;
                        pHit->Routine_1 = W_no;
                        pHit->Damage_cnt &= DAMAGE_CNT_HOLD;
                        pHit->Damage_cnt |= (pAwe->SubDamage >> 9) & DAMAGE_CNT_MASK;
                        ang_dif = Direction_ck(pP->vx, pP->vz, pHit->Pos_x, pHit->Pos_z);
                        ang_dif -= pHit->Cdir_y;
                        if (((ang_dif + ANGLE_90) & ANGLE_MASK) < ANGLE_180)
                        {
                            pHit->Damage_flg |= DAMAGE_FLG_HIT_FRONT;
                        }
                        if (((ang_dif + (ANGLE_90 + ANGLE_45)) & ANGLE_MASK) < ANGLE_90)
                        {
                            pHit->Damage_flg |= DAMAGE_FLG_HIT_LEFT;
                        }
                        if (((ang_dif - ANGLE_45) & ANGLE_MASK) < ANGLE_90)
                        {
                            pHit->Damage_flg |= DAMAGE_FLG_HIT_RIGHT;
                        }
                        ppTgt++;
                        continue;
                    }
                    break;
                }
                else
                {
                    pAtw->Half_R_z -= pTgt->Eff_at_r >> 2;
                    pAtw->R_x -= pTgt->Eff_at_r >> 2;
                }
            }
            ppTgt++;
        } while (ppTgt != pG->ppEnemy_end);

        if (W_no & 0x10000)
            return (ULONG)pHit;

        if (pHit)
        {
            pAwe = pEnemy_damage_tbl[pHit->Id - PLD_COUNT];
            pAwe += (W_no & 0xFFFF) - 1;
            pHit->Life -= (pAwe->Damage >> (dmg_lv * 10)) & 0x3FF;
            if (*(LONG*)&pHit->Routine_0 != (SetActorState(EM_R0_DAMAGE, ITEM_12, RNO_INIT)) && *(LONG*)&pHit->Routine_0 != (SetActorState(EM_R0_DIE, ITEM_12, RNO_INIT)))
            {
                pHit->Tmp_routine = *(LONG*)&pHit->Routine_0;
            }
            *(LONG*)&pHit->Routine_0 = EM_R0_DAMAGE;
            if (pHit->Life < 0)
            {
                *(LONG*)&pHit->Routine_0 = EM_R0_DIE;
            }
            pHit->Damage_no = 1;
            if (W_no & 0x20000)
            {
                ang_dif = pHit->Atd[0].Ofs_y >> 1;
                if (pHit->Pos_y + ang_dif < pP->vy)
                {
                    pHit->Damage_no = 0;
                }
                if (pHit->Be_flg & EM_BE_HIT_PART2)
                {
                    if (pP->vy < pHit->Pos_y + ang_dif * 2 + ang_dif)
                    {
                        pHit->Damage_no = 2;
                    }
                }
            }
            if ((W_no & 0x40000) && pHit->nFloor == G.pEm->nFloor)
            {
                pHit->Damage_no = 0;
            }
            pHit->Damage_no += dmg_lv * 3;
            pHit->Routine_1 = W_no;
            pHit->Damage_cnt &= DAMAGE_CNT_HOLD;
            pHit->Damage_cnt |= (pAwe->SubDamage >> 9) & DAMAGE_CNT_MASK;
            ang_dif = Direction_ck(pP->vx, pP->vz, pHit->Pos_x, pHit->Pos_z);
            ang_dif -= pHit->Cdir_y;
            if (((ang_dif + ANGLE_90) & ANGLE_MASK) < ANGLE_180)
            {
                pHit->Damage_flg |= DAMAGE_FLG_HIT_FRONT;
            }
            if (((ang_dif + (ANGLE_90 + ANGLE_45)) & ANGLE_MASK) < ANGLE_90)
            {
                pHit->Damage_flg |= DAMAGE_FLG_HIT_LEFT;
            }
            if (((ang_dif - ANGLE_45) & ANGLE_MASK) < ANGLE_90)
            {
                pHit->Damage_flg |= DAMAGE_FLG_HIT_RIGHT;
            }
            return (ULONG)pHit;
        }
    }
    return 0;
}

ULONG Pos_pl_at_ck(VECTOR* pP, ULONG Len, LONG Down_life)
{
    INT dx;                 // x distance from pP to the target
    SHORT ofs_y;            // target's Atd[0].Ofs_y
    INT dz;                 // z distance from pP to the target
    ULONG life_ret;         // Pl_life_down result (2 = death)
    ENEMY_WORK** ppTgt;     // cursor over G.pEnemy
    ULONG at_h;             // target's Atd[0].At_h, then the ground distance
    LONG idx_zero;          // 1 for the main player (idx 0), 0 for the sub-player
    ULONG at_h_raw;         // target's Atd[0].At_h
    ENEMY_WORK* pHit;       // target hit, 0 if none
    ENEMY_WORK* pTgt;       // target being tested
    INT Pl_num;             // players left to scan (1, or 2 with a sub-player)
    INT idx;                // G.pEnemy index of the target (0 = main player)

    pHit = NULL;
    idx = 0;
    Pl_num = 1;
    if (StatFlag(STAT_SUB_PLAYER))
    {
        Pl_num = 2;
    }
    ppTgt = G.pEnemy;
    do
    {
        pTgt = *ppTgt;
        if ((pTgt->Be_flg & EM_BE_ENABLED) == 0)
        {
            ppTgt++;
            idx++;
            continue;
        }
        if (pTgt->Damage_cnt != DAMAGE_CNT_NONE)
        {
            ppTgt++;
            idx++;
            continue;
        }
        if (pTgt->Life < 0)
        {
            ppTgt++;
            idx++;
            continue;
        }
        if ((pTgt->Type & (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG)) != 0)
        {
            ppTgt++;
            idx++;
            continue;
        }
        pTgt->Damage_flg = pTgt->Damage_flg & DAMAGE_FLG_FIXED_CLEAR_MASK;
        at_h_raw = (ULONG)pTgt->Atd[0].At_h;
        at_h = at_h_raw;
        ofs_y = pTgt->Atd[0].Ofs_y;
        if (((pTgt->Pos_y + (INT)ofs_y + at_h) - pP->vy < at_h << 1) &&
            (dx = pP->vx - pTgt->Pos_x, dz = pP->vz - pTgt->Pos_z,
             at_h = SquareRoot0(dx * dx + dz * dz), at_h < Len))
        {
            pHit = pTgt;
            *(UINT*)&pHit->Routine_0 = PL_R0_DAMAGE;    // Routine_1..3 cleared
            idx_zero = 0 == idx;
            if (!idx_zero)
            {
                pHit->Life = pHit->Life - (SHORT)Down_life;
                G.SaveData.Spl_life = G.SaveData.Spl_life - (SHORT)Down_life;
                if (pHit->Life < 0)
                {
                    *(UINT*)&pHit->Routine_0 = PL_R0_DIE;    // Routine_1..3 cleared
                }
            }
            else
            {
                life_ret = Pl_life_down(Down_life, 0);
                if (life_ret == 2)
                {
                    *(UINT*)&pHit->Routine_0 = PL_R0_DIE;    // Routine_1..3 cleared
                }
            }
        }
        idx++;
        ppTgt++;
    } while (--Pl_num != 0);
    return (ULONG)pHit;
}

ULONG Bow_goto_parts_no(ENEMY_WORK* pTa, MATRIX* pM, BOW_HIT_PARTS* pBow_t)
{
    register ULONG dy;                        // |dy| plus ground distance of the candidate part
    register ULONG loop_cnt;                  // candidates left
    register ULONG hit_idx;                   // candidate number (0-3)
    register BOW_HIT_PARTS* pBow_hit;         // current table position, stepped 2 bytes (to the next HitN_parts)
    register PARTS_W* pP_tgt;                 // candidate part of the target
    register ULONG Hit_no;                    // best part index, candidate number in bits 16+
    register ULONG best_dist = 0x7FFFFFFF;    // smallest distance so far
    LONG dx;                                  // x distance from pM to the part
    LONG dz;                                  // z distance from pM to the part
    LONG dist;                                // squared ground distance

    if (pTa->Id < PLD_COUNT)
    {
        return 0;
    }

    pBow_hit = pBow_t + (pTa->Id - PLD_COUNT);

    loop_cnt = 4;
    hit_idx = 0;
    do
    {
        pP_tgt = &pTa->pSin_parts_ptr[pBow_hit->Hit0_parts];

        dx = pP_tgt->Workm.t[0] - pM->t[0];
        dz = pP_tgt->Workm.t[2] - pM->t[2];
        dist = dx * dx + dz * dz;

        dy = abs(pP_tgt->Workm.t[1] - pM->t[1]);
        dy += SquareRoot0(dist);

        if (dy < best_dist)
        {
            best_dist = dy;
            Hit_no = pBow_hit->Hit0_parts | (hit_idx << 16);
        }

        pBow_hit = (BOW_HIT_PARTS*)&pBow_hit->Hit1_parts;

        hit_idx++;
    } while (--loop_cnt);

    return Hit_no;
}

VOID pl_mv05_w2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    pl_mv05_w2_tbl[pEm->Routine_2](pEm, Kan, Seq, Key);
    return;
}

VOID pl_mv05_w2_t1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    register USHORT mv_idx;     // aim angle index from the STATUS_FLG_AIM_MASK bits
    // the initialiser is block-copied from .rdata
    USHORT Gun_taiki_mot[5] =    // idle motion per aim angle index
    {
        0,    // 0 //
        18,    // 1 //
        12,    // 2 //
        0,    // 3 //
        15    // 4 //
    };
    USHORT wep_type;    // PlWeapon(pEm)
    ULONG tama_ck;      // Tama_ck_i result: nonzero while ammo remains
    ULONG reload_ck;    // Tama_reload_ck result: nonzero if a reload is possible

    mv_idx = pEm->Status_flg >> STATUS_FLG_AIM_SHIFT;
    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, (SHORT)Gun_taiki_mot[mv_idx], 0, PL_HOKAN_NORMAL);
        G.Room_player_flg |= (ROOM_PF_WEAPON_A | ROOM_PF_WEAPON_B);
    }
    if ((Key & KEY_AIM) == 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_LOWER, RNO_INIT);
        return;
    }
    wep_type = PlWeapon(pEm);
    if ((wep_type != ITEM_14) && (wep_type != ITEM_18))
    {
        if (((Key & KEY_AIM_UP) != 0) && ((pEm->Status_flg & STATUS_FLG_AIM_UP) == 0))
        {
            pEm->Routine_3 = RNO_INIT;
            pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_UP;
            return;
        }
        if (((Key & KEY_AIM_DOWN) != 0) && ((pEm->Status_flg & STATUS_FLG_AIM_DOWN) == 0))
        {
            pEm->Routine_3 = RNO_INIT;
            pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_DOWN;
            return;
        }
        if (((Key & (KEY_AIM_UP | KEY_AIM_DOWN)) == 0) && ((pEm->Status_flg & STATUS_FLG_AIM_LEVEL) == 0))
        {
            pEm->Routine_3 = RNO_INIT;
            pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_LEVEL;
            return;
        }
    }
    if ((((G.SaveData.Weapon_mugen & MUGEN_MANUAL_AIM) == 0) && (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) != (SYS_WESTERN_VER | SYS_JAPAN_VER))) && KeyTrgPad1(PAD_L1))
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_TURN, RNO_INIT);
    }
    if ((Key & KEY_AIM_FIRE) != 0)
    {
        tama_ck = Tama_ck_i(PlWeapon(pEm));
        if (tama_ck != 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_FIRE, RNO_INIT);
            return;
        }
        if (KeyPress(KEY_AIM_FIRE))
        {
            reload_ck = Tama_reload_ck();
            if (reload_ck != 0)
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_RELOAD, RNO_INIT);
            }
            else
            {
                SoundEffect(SE_BANK_ARMS, 0x01, SE_3D, (VECTOR*)&pEm->Pos_x);
            }
        }
    }
    if ((Key & KEY_LEFT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + -0x40;
    }
    if ((Key & KEY_RIGHT) != 0)
    {
        pEm->Cdir_y += 0x40;
    }
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    return;
}

VOID pl_mv05_w2_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    USHORT mv_no_tp;    // Move_no from mv_tbl
    ULONG reload_ck;    // Tama_reload_ck result: nonzero if a reload is possible
    ULONG ck_ret;       // Tama_decrease_i (0 = out of ammo), JointMove and Tama_ck_i results
    ULONG wep_type;     // PlWeapon(pEm)
    ULONG wep_no;       // PlWeapon(pEm), indexes Pl_weapon_tbl and Gun_jtg_bit
    UCHAR jtg_idx;      // aim angle index from the EM_BE_AIM field
    // the initialisers are block-copied from .rdata
    USHORT mv_tbl[5] =    // motion per aim angle index
    {
        0,    // 0 //
        16,    // 1 //
        10,    // 2 //
        0,    // 3 //
        13    // 4 //
    };
    SHORT mv_tbl2[5] =    // ending motion per aim angle index
    {
        0,    // 0 //
        17,    // 1 //
        11,    // 2 //
        0,    // 3 //
        14    // 4 //
    };

    Hand_ck(pEm, *(LONG*)&pEm->pSin_parts_ptr[0xE].Workm.t[1], PlWeapon(pEm));
    jtg_idx = pEm->Be_flg >> EM_BE_AIM_SHIFT;
    switch(pEm->Routine_3)
    {
    case RNO_INIT:
        SetMove(pEm, (SHORT)mv_tbl[(ULONG)(pEm->Status_flg >> STATUS_FLG_AIM_SHIFT)], 0, PL_HOKAN_NORMAL);
        pl_mv05_t2_init[PlWeapon(pEm) - 1](pEm);
        Pad_vib_fade_set(10, 0, Pl_vib_tbl[PlWeapon(pEm) - ITEM_02][2], 0);
    case PL_AUTO_AIM:
        mv_no_tp = mv_tbl[(ULONG)(pEm->Status_flg >> STATUS_FLG_AIM_SHIFT)];
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        pEm->Move_no = (UCHAR)mv_no_tp;
        // weapon table row of the current weapon, column from the aim angle
        init_Weapon_at(pEm, &Pl_weapon_tbl[PlWeapon(pEm) - 1][Gun_jtg_bit[jtg_idx]]);
        pEm->Routine_3 = PL_AUTO_FIRE;
        pEm->Timer3 = 9;
    case PL_AUTO_FIRE:
        wep_type = PlWeapon(pEm);
        if (wep_type == ITEM_15)
        {
            if ((ULONG)pEm->Move_cnt % 3 == 0)
            {
                ck_ret = Tama_decrease_i(ITEM_15, 0);
                if (ck_ret == 0)
                {
                    pEm->Routine_3 = PL_AUTO_STOP;
                    return;
                }
            }
        }
        else
        {
            ck_ret = Tama_decrease_i(wep_type, 0);
            if (ck_ret == 0)
            {
                pEm->Routine_3 = PL_AUTO_STOP;
                return;
            }
        }
        G.Room_player_flg |= ROOM_PF_STATE_A;
        wep_no = PlWeapon(pEm);
        Weapon_at_ck(pEm, WEP_AT(wep_no, jtg_idx), &Pl_weapon_tbl[wep_no - 1][Gun_jtg_bit[jtg_idx]]);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pl_mv05_t2_spr[PlWeapon(pEm) - 1](pEm);
        if ((Key & KEY_AIM) == 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_LOWER, RNO_INIT);
            return;
        }
        if (((Key & KEY_AIM_UP) != 0) && ((pEm->Status_flg & STATUS_FLG_AIM_UP) == 0))
        {
            pEm->Routine_3 = PL_AUTO_AIM;
            pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_UP;
            if (PlWeapon(pEm) == ITEM_16)
            {
                SoundEffect(SE_BANK_ARMS, 0x0D, SE_3D, (VECTOR*)&pEm->Pos_x);
                Pad_vib_set0(4, 0);
                Pad_vib_set1(5, 250, 0);
            }
        }
        else if (((Key & KEY_AIM_DOWN) != 0) && ((pEm->Status_flg & STATUS_FLG_AIM_DOWN) == 0))
        {
            pEm->Routine_3 = PL_AUTO_AIM;
            pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_DOWN;
            if (PlWeapon(pEm) == ITEM_16)
            {
                SoundEffect(SE_BANK_ARMS, 0x0D, SE_3D, (VECTOR*)&pEm->Pos_x);
                Pad_vib_set0(4, 0);
                Pad_vib_set1(5, 250, 0);
            }
        }
        else
        {
            if (((Key & (KEY_AIM_UP | KEY_AIM_DOWN)) == 0) && ((pEm->Status_flg & STATUS_FLG_AIM_LEVEL) == 0))
            {
                pEm->Routine_3 = PL_AUTO_AIM;
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_LEVEL;
                if (PlWeapon(pEm) == ITEM_16)
                {
                    SoundEffect(SE_BANK_ARMS, 0x0D, SE_3D, (VECTOR*)&pEm->Pos_x);
                }
                return;
            }
            if ((Key & KEY_AIM_FIRE) == 0)
            {
                pEm->Routine_3 = PL_AUTO_STOP;
                return;
            }
            if (((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && ((pEm->Move_cnt & 3) == 0))
            {
                Pl_water(pEm);
            }
            break;
        }
        return;
    case PL_AUTO_STOP:
        SetMove(pEm, mv_tbl2[(ULONG)(pEm->Status_flg >> STATUS_FLG_AIM_SHIFT)], 0, PL_HOKAN_NORMAL);
        pEm->Routine_3 = PL_AUTO_RECOVER;
    case PL_AUTO_RECOVER:
        ck_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)ck_ret;
        if ((Key & KEY_AIM_FIRE) != 0)
        {
            ck_ret = Tama_ck_i(PlWeapon(pEm));
            if (ck_ret != 0)
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_FIRE, PL_AUTO_AIM);
                return;
            }
            if (KeyPress(KEY_AIM_FIRE))
            {
                reload_ck = Tama_reload_ck();
                if (reload_ck == 0)
                {
                    SoundEffect(SE_BANK_ARMS, 0x01, SE_3D, (VECTOR*)&pEm->Pos_x);
                }
                else
                {
                    *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_RELOAD, RNO_INIT);
                }
            }
        }
        break;
    case PL_AUTO_DONE:
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
        break;
    }
    if ((Key & KEY_LEFT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + -0x20;
    }
    if ((Key & KEY_RIGHT) == 0)
    {
        return;
    }
    pEm->Cdir_y += 0x20;
    return;
}

VOID pl_mv05_w2_t4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    ULONG ck_ret;    // JointMove result: nonzero when the motion has ended

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, 19, 0, PL_HOKAN_NORMAL);
    }
    ck_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    if (ck_ret != 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
    }
    if (MoveFlag(pEm, SEQ_WEP_SE))
    {
        SoundEffect(SE_BANK_ARMS, MoveWepSeNo(pEm), SE_3D, (VECTOR*)&pEm->Pos_x);
    }
    if (MoveFlag(pEm, SEQ_WEP_EJECT) && ((pEm->Status_flg & STATUS_FLG_TAMA_CK) != 0))
    {
        Mag_set(pEm);
        pEm->Status_flg &= ~STATUS_FLG_TAMA_CK;
    }
    if (MoveFlag(pEm, SEQ_WEP_RELOAD))
    {
        Tama_reload();
        pEm->Status_flg |= STATUS_FLG_TAMA_CK;
    }
    return;
}

VOID pl_mv05_w3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    pl_mv05_w3_tbl[pEm->Routine_2](pEm, Kan, Seq, Key);
    return;
}

VOID pl_mv05_w3_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    UCHAR sub_st;                     // jtg_tbl index, 2 then 1 (entry 0 is never read)
    ULONG ck_ret;                     // Weapon_at_ck and JointMove results
    INT hit_res;                      // Sce_free2 (target found by Weapon_at_ck, 0 = none), read at Move_cnt 4
    INT hit_res2;                     // Sce_free2, read at Move_cnt 1
    ATTACK_WEAPON_TBL* At_tbl_top;    // weapon table entry of the aim angle being tried
    SVECTOR esp_vec;                  // effect offset
    // the initialiser is byte-copied (lb/sb) from .rdata
    UCHAR jtg_tbl[3] = { 4, 1, 2 };    // aim angle index per sub_st
    UCHAR jtg_sel;                     // jtg_tbl[sub_st]

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = PL_AIM3_SHOT;
        SetMove(pEm, 10, 0, PL_HOKAN_NORMAL);
        G.Room_player_flg |= ROOM_PF_STATE_A;
        pl_mv05_t2_init[PlWeapon(pEm) - 1](pEm);
        sub_st = 2; // stored after the call (a local the callee cannot reach)
        do
        {
            jtg_sel = jtg_tbl[sub_st];
            At_tbl_top = &Pl_weapon_tbl[PlWeapon(pEm) - 1][Gun_jtg_bit[jtg_sel]];
            init_Weapon_at(pEm, At_tbl_top);
            ck_ret = Weapon_at_ck(pEm, WEP_AT(PlWeapon(pEm), (ULONG)jtg_sel) | WEP_AT_NO_DAMAGE, At_tbl_top);
            *(ULONG*)&pEm->Sce_free2 = ck_ret;
            if (ck_ret != 0)
            {
                break;
            }
        } while (--sub_st != 0);
        Tama_decrease_i(PlWeapon(pEm), 0);
        Pad_vib_set0(3, 0);
        Pad_vib_set1(5, 150, 0);
    case PL_AIM3_SHOT:
        ck_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (ck_ret != 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
        }
        if ((pEm->Move_cnt == 4) && (hit_res = *(INT*)&pEm->Sce_free2, hit_res != 0))
        {
            pEm->Routine_3 = PL_AIM3_FOLLOW_UP;
            SetMove(pEm, 11, 0, PL_HOKAN_NONE);
            Tama_decrease_i(PlWeapon(pEm), 1);
            Pl_weapon_vib(pEm);
        }
        if (pEm->Move_cnt == 1)
        {
            PARTS_W* pParts;    // parts array

            pParts = pEm->pSin_parts_ptr;
            esp_vec.vx = 0x82;
            esp_vec.vy = 0x514;
            esp_vec.vz = 0;
            EspCall(0x01, 0, 5, 0x1800, 0, &pParts[0xB].Workm, &esp_vec);
            if ((pEm->Move_cnt == 1) && (hit_res2 = *(INT*)&pEm->Sce_free2, hit_res2 == 0))
            {
                PARTS_W* pParts_b;    // parts array

                pParts_b = pEm->pSin_parts_ptr;
                esp_vec.vx = 0x82;
                esp_vec.vy = 0x6B8;
                esp_vec.vz = 0;
                EspCall(0x06, 3, 0, ONE, pEm->Cdir_y, &pParts_b[0xB].Workm, &esp_vec);
            }
        }
        if ((((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0))
        {
            Pl_water(pEm);
        }
        break;
    case PL_AIM3_FOLLOW_UP:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        ck_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (ck_ret != 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
            *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
            pEm->Spd_z = 0;
        }
        Add_speedXZ(pEm, 0);
        if ((0x14 < pEm->Move_cnt) && ((Key & KEY_AIM) == 0))
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
            *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
            pEm->Spd_z = 0;
            return;
        }
        if ((((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0))
        {
            Pl_water(pEm);
        }
        if (pEm->Move_cnt == 1)
        {
            PARTS_W* pParts_c;    // parts array

            pParts_c = pEm->pSin_parts_ptr;
            esp_vec.vx = 0x82;
            esp_vec.vy = 0x6B8;
            esp_vec.vz = 0;
            EspCall(0x06, 2, 0, ONE, pEm->Cdir_y, &pParts_c[0xB].Workm, &esp_vec);
        }
        G.Status_flg &= ~STAT_BG_HOLD;
        break;
    }
    if ((Key & KEY_LEFT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + -8;
    }
    if ((Key & KEY_RIGHT) != 0)
    {
        pEm->Cdir_y += 8;
    }
    if (((Key & KEY_AIM) == 0) && ((Pl_weapon_kyan[PlWeapon(pEm) - 1][2] & 0x7F) < pEm->Move_cnt))
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
    }
    return;
}

VOID pl_mv05_w4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    pl_mv05_w4_tbl[pEm->Routine_2](pEm, Kan, Seq, Key);
    return;
}

VOID pl_mv05_w4_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    ULONG ck_ret;       // Tama_ck_i and JointMove results
    ULONG wep_type;     // PlWeapon(pEm)
    UCHAR mv_cnt;       // Move_cnt
    UCHAR jtg_idx;      // aim angle index from the EM_BE_AIM field
    // the initialiser is block-copied from .rdata
    USHORT Gun_at_mot[5] =    // attack motion per aim angle index
    {
        0,                  // 0 //
        PL_WMOT_FIRE_DOWN,  // 1 //
        PL_WMOT_FIRE_LEVEL, // 2 //
        0,                  // 3 //
        PL_WMOT_FIRE_UP     // 4 //
    };

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, *(SHORT*)((INT)Gun_at_mot + (ULONG)(pEm->Status_flg >> STATUS_FLG_AIM_SHIFT) * 2), 0, PL_HOKAN_NORMAL);
        G.Room_player_flg |= ROOM_PF_STATE_A;
        pl_mv05_t2_init[PlWeapon(pEm) - 1](pEm);
        *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
        pEm->Spd_z = 0;
    }
    Hand_ck(pEm, pEm->pSin_parts_ptr[0xE].Workm.t[1], PlWeapon(pEm));
    jtg_idx = pEm->Be_flg >> EM_BE_AIM_SHIFT;
    if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_126) != 0 && pEm->Move_cnt == 3)
    {
        pEm->Move_cnt = 10;
        pEm->Hokan_flg = PL_HOKAN_SHORT;
    }
    mv_cnt = pEm->Move_cnt;
    if (mv_cnt != 0)
    {
        if ((mv_cnt != 3) && (mv_cnt != 6)) goto skip_shot_init;
        if (((Key & KEY_AIM_FIRE) == 0) || (ck_ret = Tama_ck_i(PlWeapon(pEm)), ck_ret == 0))
        {
            pEm->Move_cnt = 10;
            pEm->Hokan_flg = PL_HOKAN_SHORT;
            goto skip_shot_init;
        }
    }
    do
    {
        init_Weapon_at(pEm, &Pl_weapon_tbl[PlWeapon(pEm) - 1][Gun_jtg_bit[jtg_idx]]);
    } while (0);
    Tama_decrease_i(PlWeapon(pEm), 0);
    Pl_view_esp_set(pEm, pEm->pSin_parts_ptr + 0xB);
    Pl_weapon_vib(pEm);
skip_shot_init:
    wep_type = PlWeapon(pEm);
    Weapon_at_ck(pEm, WEP_AT(wep_type, jtg_idx), &Pl_weapon_tbl[wep_type - 1][Gun_jtg_bit[jtg_idx]]);
    if ((Key & KEY_LEFT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + -8;
    }
    if ((Key & KEY_RIGHT) != 0)
    {
        pEm->Cdir_y += 8;
    }
    if (((Key & KEY_AIM) == 0) && ((Pl_weapon_kyan[PlWeapon(pEm) - 1][2] & 0x7F) < pEm->Move_cnt))
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
        *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
        pEm->Spd_z = 0;
    }
    else
    {
        ck_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (ck_ret != 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
            *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
            pEm->Spd_z = 0;
        }
        if ((((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0))
        {
            Pl_water(pEm);
        }
        pl_mv05_t2_spr[PlWeapon(pEm) - 1](pEm);
    }
    return;
}

VOID pl_mv05_w5(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    pl_mv05_w5_tbl[pEm->Routine_2](pEm, Kan, Seq, Key);
    return;
}

VOID pl_mv05_w5_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    ULONG reload_ck;    // Tama_reload_ck result: nonzero if a reload is possible
    ULONG wep_type;     // PlWeapon(pEm)
    ULONG ck_ret;       // JointMove and Tama_ck_i results
    UCHAR jtg_idx;      // aim angle index, always 2 (level)

    jtg_idx = 2;
    switch(pEm->Routine_3)
    {
    case RNO_INIT:
        SetMove(pEm, 10, 0, PL_HOKAN_NORMAL);
        pEm->Status_flg |= STATUS_FLG_AIM_LEVEL;
        pl_mv05_t2_init[PlWeapon(pEm) - 1](pEm);
        init_Weapon_at(pEm, &Pl_weapon_tbl[PlWeapon(pEm) - 1][Gun_jtg_bit[jtg_idx]]);
        pEm->Routine_3 = PL_AUTO_AIM;
        SoundEffect(SE_BANK_ARMS, 0x0B, SE_3D, (VECTOR*)&pEm->Pos_x);
        Pad_vib_fade_set(15, 0, Pl_vib_tbl[PlWeapon(pEm) - ITEM_02][2], 0);
    case PL_AUTO_AIM:
        Gat_lp_st(pEm);
        ck_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (ck_ret != 0)
        {
            SetMove(pEm, 11, 0, PL_HOKAN_NORMAL);
            pEm->Routine_3 = PL_AUTO_FIRE;
        }
        break;
    case PL_AUTO_FIRE:
        Gat_lp_st(pEm);
        G.Room_player_flg |= ROOM_PF_STATE_A;
        wep_type = PlWeapon(pEm);
        Weapon_at_ck(pEm, WEP_AT(wep_type, jtg_idx), &Pl_weapon_tbl[wep_type - 1][Gun_jtg_bit[jtg_idx]]);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pl_mv05_t2_spr[PlWeapon(pEm) - 1](pEm);
        if ((Key & KEY_AIM) == 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_LOWER, RNO_INIT);
            SoundEffect(SE_BANK_ARMS, 0x0C, SE_3D, (VECTOR*)&pEm->Pos_x);
            return;
        }
        if ((Key & KEY_AIM_FIRE) == 0)
        {
            pEm->Routine_3 = PL_AUTO_STOP;
            return;
        }
        if (((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && ((pEm->Move_cnt & 3) == 0))
        {
            Pl_water(pEm);
        }
        break;
    case PL_AUTO_STOP:
        SetMove(pEm, 13, 0, PL_HOKAN_NORMAL);
        pEm->Routine_3 = PL_AUTO_RECOVER;
        pEm->Spd_x = 0;
        SoundEffect(SE_BANK_ARMS, 0x0C, SE_3D, (VECTOR*)&pEm->Pos_x);
    case PL_AUTO_RECOVER:
        ck_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)ck_ret;
        if ((Key & KEY_AIM_FIRE) != 0)
        {
            ck_ret = Tama_ck_i(PlWeapon(pEm));
            if (ck_ret != 0)
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_FIRE, PL_AUTO_AIM);
                return;
            }
            if (KeyPress(KEY_AIM_FIRE))
            {
                reload_ck = Tama_reload_ck();
                if (reload_ck == 0)
                {
                    SoundEffect(SE_BANK_ARMS, 0x01, SE_3D, (VECTOR*)&pEm->Pos_x);
                }
                else
                {
                    *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_RELOAD, RNO_INIT);
                    break;
                }
            }
        }
        break;
    case PL_AUTO_DONE:
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
        break;
    }
    if ((Key & KEY_LEFT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + -8;
    }
    if ((Key & KEY_RIGHT) != 0)
    {
        pEm->Cdir_y += 8;
    }
    return;
}
