/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM10_S0.C
 */

#ifndef EM10_C
#include "EM10.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBCD.H>
#include <LIBETC.H>
#include "CONFIG.H"
#include <LIBSND.H>
#include "ROOM.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "PL_WEP2.H"
#include "OMA.H"
#include "SCA.H"
#include "PLAYER.H"
#include "MD_SUB.H"
#include "SCE0.H"
#include "SCE_AT.H"
#include "SCE1.H"
#include "SPL_AUTO.H"
#include "STATUS.H"
#include "GAME.H"
#include "SUB.H"
#include "EM_SET.H"
#include "DOOR.H"
#include <KERNEL.H>
#include "MEM_CARD.H"
#include <LIBSPU.H>
#endif

static VOID Em10_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part pointer

    if (!(EF(pEm)->Etc_flg & EM10_EF_DIE_COUNTED))    // counts the death once in Zonbi_cnt
    {
        {
            G.SaveData.Zonbi_cnt++;
        }
        EF(pEm)->Etc_flg |= EM10_EF_DIE_COUNTED;
    }
    EF(pEm)->Etc_flg &= ~EM10_EF_NECK_LOCK;

    if (G.Player.Routine_0 == PL_R0_EM_DAMAGE && G.Player.pEnemy_ptr == (ULONG*)pEm)
    {
        *(LONG*)&G.Player.Routine_0 = PL_R0_MOVE;
        G.Player.Damage_cnt &= ~DAMAGE_CNT_HOLD;
        G.Player.Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);

        pEm->Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
        G.Player.Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
    }

    if (!pEm->Routine_2)
    {
        pP_ptr = &pEm->pSin_parts_ptr[3];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
        pP_ptr = &pEm->pSin_parts_ptr[7];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
    }

    if (pEm->Type & TYPE_ZON_CRAWL)
    {
        Em10_haidie[pEm->Routine_1 - ITEM_01](pEm, Kan, Seq);
        return;
    }

    if (EF(pEm)->Etc_flg & EM10_EF_GETUP)
    {
        Em10_die05(pEm, Kan, Seq);

        return;
    }

    if (EF(pEm)->Etc_flg & EM10_EF_DOWN)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        EspCall(0x00, 0, 0, 0x1F40, 0, &pP_ptr->Workm, 0);

        if (Rnd() & 1)
        {
            Snd_se_enem(13, pEm);
        }
        else
        {
            Snd_se_enem(11, pEm);
        }

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Firedm(pEm);
        }

        if (pEm->Routine_1 == ITEM_11)
        {
            Em10_Ryudm(pEm);
        }

        if ((pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17) && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Tudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, EM10_R1_DEAD_MOTION, RNO_INIT);

        return;
    }

    Em10_die[pEm->Routine_1 - ITEM_01][pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em10_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv06_mot[2] = { 1, 2 };    // motion by Timer2
    SVECTOR Sv;                           // Esp_call spawn offset
    register PARTS_W* pP_ptr;             // part pointer

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        *(SCHAR*)&pEm->Timer2 = Rnd() & 1;

        if (EF(pEm)->Etc_flg & EM10_EF_DRAIN_DEAD)
        {
            *(SCHAR*)&pEm->Timer2 = 0;
        }

        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        if (*(SCHAR*)&pEm->Timer2)
        {
            EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
        }

        SetMove(pEm, Em10_mv06_mot[(SCHAR)pEm->Timer2], (SCHAR)pEm->Timer2 * 10, 15);
        pEm->Routine_2 = EM10_DIE_PLAY;

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        if (pEm->Damage_no % 3)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = pP_ptr->Pos_x;
            Sv.vy = pP_ptr->Pos_y + 300;
            Sv.vz = pP_ptr->Pos_z;
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, 0, 0, 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
        else
        {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            Sv.vx = 0;
            Sv.vy = 800;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x17D0, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }

        if (Rnd() & 1)
        {
            Snd_se_enem(13, pEm);
        }
        else
        {
            Snd_se_enem(11, pEm);
        }

        Em_dead_flg_on(pEm);

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Firedm(pEm);
        }

        pEm->Timer3 = 0;

        if (pEm->Routine_1 == ITEM_11)
        {
            Em10_Ryudm(pEm);

            if (Rnd() & 1)
            {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                pP_ptr->Be_flg |= PARTS_BE_RYU;
                PartsRyu(pP_ptr)->Gt3_y = 0;
                PartsRyu(pP_ptr)->Gt4_y = 0;
                PartsRyu(pP_ptr)->R_timer = 0x801E;
                PartsRyu(pP_ptr)->Gt3_gy = 10;
                PartsRyu(pP_ptr)->Gt4_gy = 10;
                pP_ptr->Poly_rgb = 0x304040;
                EspCall(0x04, 7, 1, 0xFA0, pEm->Cdir_y, &pP_ptr->Workm, 0);

                pEm->Timer3 = 1;
            }
        }

        if ((pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17) && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Tudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_16)
        {
            if (!(pEm->Type & TYPE_ZON_FIRE_FLG))
            {
                Em10_Firedm(pEm);
            }
        }

        pEm->Spd_x = 11;

    case EM10_DIE_PLAY:
        if (pEm->Damage_no % 3)
        {
            if (pEm->Move_cnt >= (SCHAR)pEm->Timer2 * 10 + 4 && pEm->Move_cnt <= (SCHAR)pEm->Timer2 * 10 + 16)
            {
                if (pEm->Move_cnt & 1)
                {
                    pP_ptr = &pEm->pSin_parts_ptr[8];
                    Sv.vx = pP_ptr->Pos_x;
                    Sv.vy = pP_ptr->Pos_y + 500;
                    Sv.vz = pP_ptr->Pos_z;
                    pP_ptr = pEm->pSin_parts_ptr;
                    EspCall(0x00, 0, 0, (Rnd() << 3) + 0xFD0, Rnd() << 4, &pP_ptr->Workm, &Sv);
                }
            }
        }

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        break;

    case EM10_DIE_END:

        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
        if (!(Rnd() & 3) && !(EF(pEm)->Etc_flg & EM10_EF_POSE_B) && !pEm->Water && !pEm->Timer3 && !StatFlag(STAT_SUB_PLAYER))
        {
            pEm->Life = 1;

            pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Be_flg |= EM_BE_HIT_PART0;

            pEm->Atd[0].At_w = 200;
            pEm->Atd[0].At_d = 200;
            pEm->Atd[0].W = 200;
            pEm->Atd[0].D = 200;
            pEm->Atd[0].Ofs_y = -350;
            pEm->Atd[0].At_h = 350;
            pEm->Type = EM_TYPE_LOW_PRIO_FLG | TYPE_ZON_CRAWL;

            if (!(Rnd() & 7))
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_MOVE, RNO_INIT);
            }
            else
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_LIE, RNO_INIT);
            }

            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        }
    }
}

static VOID Em10_die01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv06_mot[2] = { 1, 2 };    // unused
    SVECTOR Sv;                           // Esp_call spawn offset
    register PARTS_W* pP_ptr;             // part pointer

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        SetMove(pEm, 7, 0, 15);
        pEm->Routine_2 = EM10_DIE_PLAY;

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 300;
        Sv.vz = 0;
        EspCall(0x00, 0, 0, 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        if (Rnd() & 1)
        {
            Snd_se_enem(13, pEm);
        }
        else
        {
            Snd_se_enem(11, pEm);
        }

        Em_dead_flg_on(pEm);

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Firedm(pEm);
        }

        if (pEm->Routine_1 == ITEM_11 && !(EF(pEm)->Etc_flg & EM10_EF_RYUDM))
        {
            Em10_Ryudm(pEm);
        }

        if ((pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17) && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Tudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

    case EM10_DIE_PLAY:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM10_DIE_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
    }
}

static VOID Em10_die02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Spd[2] = { -450, 250 };          // launch x-speed, indexed by DAMAGE_FLG_HIT_FRONT
    register PARTS_W* pP_ptr;              // part pointer
    register PARTS_W* pO;                  // root part, takes the model of part 16
    register PARTS_W* pS_ptr;              // part array, for the arm parts 9..13
    SVECTOR Sv;                            // Esp_call spawn offset
    UCHAR Em10_die02_mot[2] = { 2, 1 };    // motion by Timer3

    if (EF(pEm)->Die_r0 == 1)
    {
        Em10_die04(pEm, Kan, Seq);
        return;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:

        if ((Rnd() & 3) && !(G.Player.Be_flg & EM_BE_AIM_UP) && pEm->Routine_1 != ITEM_09 && pEm->Routine_1 != ITEM_17)
        {
            EF(pEm)->Die_r0 = 1;
            Em10_die04(pEm, Kan, Seq);
            return;
        }

        if ((pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17) && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Tudm(pEm);
        }

        if (((Rnd() >> (Rnd() & 7)) & 3) && pEm->Routine_1 == ITEM_09)
        {
            EF(pEm)->Die_r0 = 1;
            Em10_die04(pEm, Kan, Seq);
            return;
        }

        pEm->Timer3 = (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT) >> 5;
        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        if (!pEm->Timer3)
        {
            EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
        }
        SetMove(pEm, 4 - pEm->Timer3, 0, 3);
        pEm->Routine_2 = EM10_DIE02_STAGGER;
        pEm->Timer1 = 10;

        pEm->Spd_x = Spd[pEm->Timer3];
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);

        pEm->Neck_flg = NECK_FLG_DISABLE;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pP_ptr = &pEm->pSin_parts_ptr[8];

        pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
        PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y + ANGLE_180;
        PartsBomb(pP_ptr)->Cnt0 = 0;
        PartsBomb(pP_ptr)->V0_z = 400;
        PartsBomb(pP_ptr)->V0_y = -100;
        PartsBomb(pP_ptr)->G = 10;
        PartsBomb(pP_ptr)->Gxz = -50;
        pP_ptr->Poly_rgb = 0x101030;
        EspCall(0x00, 0, 0, 0xBB8, Rnd() << 4, &pP_ptr->Workm, 0);
        Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pP_ptr->Workm);

        // EM10_EF_ARM_L clear: part 9 detaches, part 10 is tinted; else parts 9..11 are switched
        // off. EM10_EF_ARM_R clear, at random: part 12 detaches, part 13 is tinted
        pS_ptr = pEm->pSin_parts_ptr;
        if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
        {
            pS_ptr[9].Be_flg |= PARTS_BE_BIT1 | PARTS_BE_DOWN | PARTS_BE_KEEP_WORKM | PARTS_BE_OWN_LIGHT;
            pS_ptr[9].Old_x = pEm->Cdir_y + ANGLE_180;
            pS_ptr[9].Timer3 = 0;
            pS_ptr[9].Old_z = 100;
            pS_ptr[9].Old_y = 0;
            pS_ptr[9].Timer1 = 30;
            pS_ptr[9].Old_x2 = 0;
            pS_ptr[9].Old_y2 = pEm->Cdir_y;
            pS_ptr[9].Old_z2 = ANGLE_90;

            pP_ptr = &pEm->pSin_parts_ptr[10];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(16, 16, 16);
        }
        else
        {
            pS_ptr[9].Be_flg = 0;
            pS_ptr[10].Be_flg = 0;
            Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pS_ptr[10].Workm);
            pS_ptr[11].Be_flg = 0;
            Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pS_ptr[11].Workm);
        }

        pS_ptr = pEm->pSin_parts_ptr;
        if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R) && !(Rnd() & 1))
        {
            pS_ptr[12].Be_flg |= PARTS_BE_BIT1 | PARTS_BE_DOWN | PARTS_BE_KEEP_WORKM | PARTS_BE_OWN_LIGHT;
            pS_ptr[12].Old_x = pEm->Cdir_y + ANGLE_180;
            pS_ptr[12].Timer3 = 0;
            pS_ptr[12].Old_z = 100;
            pS_ptr[12].Old_y = 0;
            pS_ptr[12].Timer1 = 30;
            pS_ptr[12].Old_x2 = 0;
            pS_ptr[12].Old_y2 = pEm->Cdir_y;
            pS_ptr[12].Old_z2 = ANGLE_90;

            pS_ptr[13].Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(&pS_ptr[13])->Color1 = RGB(64, 0, 0);
            PartsColor(&pS_ptr[13])->Color2 = RGB(16, 16, 16);
        }

        pP_ptr = &pEm->pSin_parts_ptr[11];
        pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
        PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(16, 16, 16);

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
        PartsColor(pP_ptr)->Color1 = RGB(32, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(32, 0, 0);

        pO = pEm->pSin_parts_ptr;

        pO->pTmd = pO[16].pTmd;
        pO->pTmd2 = pO[16].pTmd2;
        pO->pPacket = pO[16].pPacket;
        pO->pPacket2 = pO[16].pPacket2;

        pP_ptr = pEm->pSin_parts_ptr;

        Sv.vx = 0;
        Sv.vy = -500;
        Sv.vz = 0;
        EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &Sv);

        EspCall(0x08, 0, 0, (Rnd() + 0xFA0) << 2, Rnd() << 4, &pP_ptr->Workm, &Sv);

        Snd_se_enem(2, pEm);

        Em_dead_flg_on(pEm);

        pEm->Spd_x = 11;

    case EM10_DIE02_STAGGER:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        Add_speedXZ(pEm, 0);

        if (pEm->Timer1)
        {
            if (!(pEm->Timer1 & 1))
            {
                pP_ptr = pEm->pSin_parts_ptr;
                EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd_x);

                EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd_x);
            }

            pEm->Timer1--;
        }

        break;

    case EM10_DIE02_CHOOSE:
        if (Rnd() & 1)
        {
            pEm->Routine_2 = EM10_DIE02_WALK_START;
            break;
        }

        SetMove(pEm, Em10_die02_mot[pEm->Timer3], pEm->Timer3 * 15 + 10, 7);
        pEm->Routine_2 = EM10_DIE02_FALL;

    case EM10_DIE02_FALL:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        break;

    case EM10_DIE02_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
        break;

    case EM10_DIE02_WALK_START:
        SetMove(pEm, EF(pEm)->Walk_no, 0, 15);
        pEm->Routine_2 = EM10_DIE02_WALK;

        pEm->Timer0 = (Rnd() & 0x1F) + 15;

    case EM10_DIE02_WALK:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM10_DIE02_FALL;
            SetMove(pEm, 1, 0, 7);
            EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em10_die03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv06_mot[2] = { 1, 2 };    // motion by Timer2
    SVECTOR Sv;                           // Esp_call spawn offset
    register PARTS_W* pP_ptr;             // part pointer
    register SHORT Dir;                   // direction to the player

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        *(SCHAR*)&pEm->Timer2 = Rnd() & 1;

        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        if (*(SCHAR*)&pEm->Timer2)
        {
            EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
        }

        SetMove(pEm, Em10_mv06_mot[(SCHAR)pEm->Timer2], (SCHAR)pEm->Timer2 * 10, 3);
        pEm->Routine_2 = EM10_DIE03_FALL;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pP_ptr = &pEm->pSin_parts_ptr[8];
        Sv.vx = pP_ptr->Pos_x;
        Sv.vy = pP_ptr->Pos_y + 300;
        Sv.vz = pP_ptr->Pos_z;
        pP_ptr = pEm->pSin_parts_ptr;
        EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        Sv.vy -= 400;
        EspCall(0x08, 0, 0, 0x1B58, Dir, &pP_ptr->Workm, &Sv);
        EspCall(0x00, 2, 0, 0x1F40, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        pEm->Neck_flg = NECK_FLG_DISABLE;

        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
        PartsBomb(pP_ptr)->V0_x = Dir + ANGLE_180;
        PartsBomb(pP_ptr)->Cnt0 = 0;
        PartsBomb(pP_ptr)->V0_z = 400;
        PartsBomb(pP_ptr)->V0_y = -100;
        PartsBomb(pP_ptr)->G = 10;
        PartsBomb(pP_ptr)->Gxz = -50;
        pP_ptr->Poly_rgb = 0x101040;
        Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pP_ptr->Workm);

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
        PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(16, 16, 16);

        Snd_se_enem(2, pEm);

        Em_dead_flg_on(pEm);

        pEm->Spd_x = 11;

        if (Rnd() & 1)
        {
            pEm->Routine_2 = EM10_DIE03_WALK_START;
            break;
        }

    case EM10_DIE03_FALL:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        break;

    case EM10_DIE03_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
        break;

    case EM10_DIE03_WALK_START:
        SetMove(pEm, EF(pEm)->Walk_no, 0, 15);
        pEm->Routine_2 = EM10_DIE03_WALK;

        pEm->Timer0 = (Rnd() & 0x3F) + 30;

    case EM10_DIE03_WALK:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM10_DIE03_FALL;
            SetMove(pEm, 1, 0, 15);
            EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em10_die04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv06_mot[2] = { 1, 2 };    // motion by Timer2
    SVECTOR Sv;                           // Esp_call spawn offset
    register PARTS_W* pP_ptr;             // part pointer
    register ULONG i;                     // debris Esp_call burst counter

    switch (pEm->Routine_2)
    {
    case RNO_INIT:

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        i = (Rnd() & 3) + 1;

        if (pEm->Routine_1 != ITEM_12)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.vx = 0;
            Sv.vy = -300;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x1FA0, pEm->Timer0, &pP_ptr->Workm, &Sv);
            Sv.vx = 0;
            Sv.vy = -100;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x17D0, pEm->Timer0, &pP_ptr->Workm, &Sv);
            while (1)
            {
                i--;
                Sv.vx = 0x100 - (Rnd() << 1);
                Sv.vy = 0x38 - (Rnd() << 1);
                Sv.vz = 0x100 - (Rnd() << 1);
                EspCall(0x09, 2, 0, (Rnd() << 2) + 0x600, ANGLE_45 + pEm->Timer0 - (Rnd() << 2), &pP_ptr->Workm, &Sv);

                if (!i)
                {
                    break;
                }
            }
        }
        else
        {
            pP_ptr = (PARTS_W*)pEm->pDamage_work;
            pEm->Timer2 = PartsBow(pP_ptr)->Hit_no;
            pP_ptr = &pEm->pSin_parts_ptr[(SCHAR)pEm->Timer2];
            EspCall(0x00, 0, 0, 0x17D0, pEm->Timer0, &pP_ptr->Workm, 0);
        }

        pEm->Timer2 = ~Cdir_ck(pEm, (ENEMY_WORK*)&G.Player) & 1;

        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        if (*(SCHAR*)&pEm->Timer2)
        {
            EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
        }

        SetMove(pEm, Em10_mv06_mot[(SCHAR)pEm->Timer2], 15, 15);
        pEm->Routine_2 = EM10_DIE_PLAY;

        if (Rnd() & 1)
        {
            Snd_se_enem(13, pEm);
        }
        else
        {
            Snd_se_enem(11, pEm);
        }

        Em_dead_flg_on(pEm);

        pEm->Spd_x = 400;
        pEm->Spd_z = 0;

    case EM10_DIE_PLAY:
        if (pEm->Routine_1 != ITEM_12)
        {
            if (pEm->Move_cnt >= (SCHAR)pEm->Timer2 * 10 + 4 && pEm->Move_cnt <= (SCHAR)pEm->Timer2 * 10 + 16)
            {
                if (pEm->Move_cnt & 1)
                {
                    pP_ptr = &pEm->pSin_parts_ptr[8];
                    Sv.vx = pP_ptr->Pos_x;
                    Sv.vy = pP_ptr->Pos_y + 500;
                    Sv.vz = pP_ptr->Pos_z;
                    pP_ptr = pEm->pSin_parts_ptr;
                    EspCall(0x00, 0, 0, (Rnd() << 3) + 0xFD0, Rnd() << 4, &pP_ptr->Workm, &Sv);
                }
            }
        }

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        Add_speedXZ(pEm, (SCHAR)pEm->Timer2 << 11);

        pEm->Spd_x -= 50;
        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
        }

        if (!pEm->Spd_x)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        break;

    case EM10_DIE_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
    }
}

static VOID Em10_die05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    // rows by Mot_dm: { threshold frame, motion number below it, motion number from it on }
    UCHAR Em10_die05_tbl[3][3] =
    {
        { 55, 22, 1 },    // 0 //
        { 40, 23, 1 },    // 1 //
        { 0, 1, 1 }       // 2 //
    };

    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // part pointer

    switch (pEm->Routine_2)
    {
    case RNO_INIT:

        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        EF(pEm)->Etc_flg |= EM10_EF_POSE_B;

        if (EF(pEm)->Mot_dm == 1)
        {
            EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        }

        if (pEm->Move_cnt < Em10_die05_tbl[EF(pEm)->Mot_dm][0])
        {
            SetMove(pEm, Em10_die05_tbl[EF(pEm)->Mot_dm][1], 0, 31);
            pEm->Timer3 = 0;
        }
        else
        {
            EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
            SetMove(pEm, Em10_die05_tbl[EF(pEm)->Mot_dm][2], 30, 31);
            pEm->Timer3 = 1;
        }

        pEm->Routine_2 = EM10_DIE05_FIRST;

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pP_ptr = &pEm->pSin_parts_ptr[8];
        Sv.vx = pP_ptr->Pos_x;
        Sv.vy = pP_ptr->Pos_y + 300;
        Sv.vz = pP_ptr->Pos_z;
        pP_ptr = pEm->pSin_parts_ptr;
        EspCall(0x00, 0, 0, 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        if (Rnd() & 1)
        {
            Snd_se_enem(13, pEm);
        }
        else
        {
            Snd_se_enem(11, pEm);
        }

        Em_dead_flg_on(pEm);

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Firedm(pEm);
        }

        if (pEm->Routine_1 == ITEM_11)
        {
            Em10_Ryudm(pEm);
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pP_ptr->Be_flg |= PARTS_BE_RYU;
            PartsRyu(pP_ptr)->Gt3_y = 0;
            PartsRyu(pP_ptr)->Gt4_y = 0;
            PartsRyu(pP_ptr)->R_timer = 0x801E;
            PartsRyu(pP_ptr)->Gt3_gy = 10;
            PartsRyu(pP_ptr)->Gt4_gy = 10;
            pP_ptr->Poly_rgb = 0x304040;
            EspCall(0x04, 7, 1, 0xFA0, pEm->Cdir_y, &pP_ptr->Workm, 0);
        }

        if ((pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17) && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Tudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

        pEm->Spd_x = 11;

    case EM10_DIE05_FIRST:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            if (!pEm->Timer3)
            {
                pEm->Routine_2 = EM10_DIE05_SECOND;

                break;
            }
            pEm->Routine_2 = EM10_DIE05_END;
        }
        break;
    case EM10_DIE05_SECOND:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        if (!pEm->Hokan_flg)
        {
            pEm->Routine_2 = EM10_DIE05_END;
        }
        break;

    case EM10_DIE05_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
    }
}

static VOID Em10_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em10_sce[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em10_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 15);
        pEm->Routine_2 = EM10_SCE_HOLD_PLAY;
    case EM10_SCE_HOLD_PLAY:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }
    }
}

static VOID Em10_sce01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, EF(pEm)->Walk_no, 0, 15);
        pEm->Routine_2 = EM10_SCE_WALK_LOOP;
    case EM10_SCE_WALK_LOOP:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x24);
        Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em10_sce02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pAt;    // the actor to attack, G.pEnemy[Sce_free3]

    pAt = G.pEnemy[pEm->Sce_free3];

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 10, 0, 15);
        pEm->Routine_2 = EM10_SCE_LUNGE_JUMP;
        Goto00(pEm, pAt->Pos_x, pAt->Pos_z, ANGLE_90);

        pEm->Timer0 = 0;
        Snd_se_enem(10, pEm);
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
    case EM10_SCE_LUNGE_JUMP:
        if (++pEm->Timer0 & 1)
        {
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
        }
        else
        {
            pEm->Spd_x >>= 2;
        }

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
        if (pEm->Move_cnt == 17)
        {
            pEm->Routine_2 = EM10_SCE_LUNGE_GRAB_START;
        }

        break;
    case EM10_SCE_LUNGE_GRAB_START:
        SetMove(pEm, 24, 0, 15);
        pEm->Routine_2 = EM10_SCE_LUNGE_GRAB;

        Set_base_pos(pAt, Kan, Seq, JOINT_FWD);
        SplRoutine(pAt, PL_R0_SCENARIO, PL_R1_SCE_ZOMBIE_BITE, RNO_INIT);

        pAt->pEnemy_ptr = (ULONG*)pEm;

        pAt->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        pAt->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

        pEm->Be_flg |= EM_BE_GRAPPLE_OK;
        pAt->Be_flg |= EM_BE_GRAPPLE_OK;

    case EM10_SCE_LUNGE_GRAB:
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;
    case EM10_SCE_LUNGE_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM10_R0_SCENARIO, EM10_SCE_FEED, EM10_SCE_FEED_LOOP_START);
    }
}

static VOID Em10_sce03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv0a_mot[8] =
    {
        18,    // 0 //
        19,    // 1 //
        20,    // 2 //
        18,    // 3 //
        19,    // 4 //
        20,    // 5 //
        18,    // 6 //
        19     // 7 //
    };

    SVECTOR Sv;                  // Esp_call spawn offset
    register ENEMY_WORK* pAt;    // the actor to turn toward, G.pEnemy[Sce_free3]
    register PARTS_W* pP_ptr;    // part pointer

    pAt = G.pEnemy[pEm->Sce_free3];
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM10_SCE_FEED_SIT;
        SetMove(pEm, 21, Rnd() & 7, 15);
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
    case EM10_SCE_FEED_SIT:
        Goto00(pEm, pAt->Pos_x, pAt->Pos_z, 0x10);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_REV, 0x100);
        break;
    case EM10_SCE_FEED_LOOP_START:
        pEm->Routine_2 = EM10_SCE_FEED_LOOP;
        SetMove(pEm, Em10_mv0a_mot[Rnd() & 7], 0, 7);
    case EM10_SCE_FEED_LOOP:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        if (MoveFlag(pEm, EM10_SEQ_HEAD_ESP))
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = 200;
            Sv.vy = 0;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x17B8, Rnd() << 4, &pP_ptr->Workm, &Sv);
        }
        break;
    case EM10_SCE_FEED_NEXT:
        SetMove(pEm, Em10_mv0a_mot[Rnd() & 7], 3, 0);
        pEm->Routine_2 = EM10_SCE_FEED_SIT;
    }
}

static VOID Em10_sce04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv06_mot[2] = { 1, 2 };    // unused
    SVECTOR Sv;                           // Esp_call spawn offset
    register PARTS_W* pP_ptr;             // part pointer

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer2 = 1;

        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
        SetMove(pEm, 2, 10, 3);
        pEm->Routine_2 = EM10_SCE_BURST_FALL;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pP_ptr = &pEm->pSin_parts_ptr[8];
        Sv.vx = pP_ptr->Pos_x;
        Sv.vy = pP_ptr->Pos_y + 300;
        Sv.vz = pP_ptr->Pos_z;
        pP_ptr = pEm->pSin_parts_ptr;
        EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        Sv.vy -= 400;
        EspCall(0x08, 0, 0, 0x1B58, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        EspCall(0x00, 2, 0, 0x1F40, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        pEm->Neck_flg = NECK_FLG_DISABLE;

        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
        PartsBomb(pP_ptr)->V0_x = 0;
        PartsBomb(pP_ptr)->Cnt0 = 0;
        PartsBomb(pP_ptr)->V0_z = 0;
        PartsBomb(pP_ptr)->V0_y = -100;
        PartsBomb(pP_ptr)->G = 10;
        PartsBomb(pP_ptr)->Gxz = 0;
        pP_ptr->Poly_rgb = 0x101040;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
        PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(16, 16, 16);

        Snd_se_enem(2, pEm);
        Em_dead_flg_on(pEm);
    case EM10_SCE_BURST_FALL:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        break;
    case EM10_SCE_BURST_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
    }
}

static VOID Em10_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register KAGE_WORK* pKage;    // shadow work
    register PARTS_W* pP_ptr;     // part pointer
    register ULONG i;             // part loop counter, 15 parts

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (pEm->Routine_1)
    {
    case RNO_INIT:

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        SetMove(pEm, 23, 0, 7);
        if (EF(pEm)->Etc_flg & EM10_EF_POSE_B)
        {
            SetMove(pEm, 22, 0, 7);
        }

        pEm->Be_flg |= EM_BE_DYING;
        pEm->Life = -1;

        pEm->Routine_1 = EM10_DEAD_TWITCH;
        *(ULONG*)&pKage->Prim[0].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[0].r0 |= 0xBFBF10;
        *(ULONG*)&pKage->Prim[1].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[1].r0 |= 0xBFBF10;

        pEm->Timer2 = 120;
        pEm->Timer0 = 40;

        EF(pEm)->W_timer = 0;

        pEm->Spd_x = 0;

        Em_dead_flg_on(pEm);

        pP_ptr = &pEm->pSin_parts_ptr[3];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
        pP_ptr = &pEm->pSin_parts_ptr[7];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;

        if (Rnd() % 3)
        {
            pEm->Routine_1 = EM10_DEAD_SHADOW;
            return;
        }

        pEm->Timer1 = 0;

    case EM10_DEAD_TWITCH:

        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer2--;
            pKage->Half_x += 5;
            pKage->Half_z += 5;
        }

        pEm->Routine_1 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        break;

    case EM10_DEAD_TWITCH_END:
        pEm->Timer3 = (Rnd() & 0xF) + 1;
        pEm->Routine_1 = EM10_DEAD_TWITCH_WAIT;

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_1 = EM10_DEAD_SLOW_WAIT;
            pEm->Timer0 = 30;
            break;
        }

    case EM10_DEAD_TWITCH_WAIT:
        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer2--;
            pKage->Half_x += 5;
            pKage->Half_z += 5;
        }

        if ((UCHAR)pEm->Timer3-- == 0)
        {
            pEm->Routine_1 = EM10_DEAD_TWITCH;
        }

        break;

    case EM10_DEAD_SLOW_WAIT:
        if ((UCHAR)pEm->Timer3-- == 0)
        {
            pEm->Routine_1 = EM10_DEAD_SLOW_TWITCH;
        }

        break;

    case EM10_DEAD_SLOW_END:
        pEm->Timer3 = (Rnd() & 0x3F) + 60;
        pEm->Routine_1 = EM10_DEAD_SLOW_WAIT;

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_1 = EM10_DEAD_REST;

            pP_ptr = &pEm->pSin_parts_ptr[3];
            pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
            pP_ptr = &pEm->pSin_parts_ptr[4];
            pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
            pP_ptr = &pEm->pSin_parts_ptr[6];
            pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
            pP_ptr = &pEm->pSin_parts_ptr[7];
            pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
        }

        break;

    case EM10_DEAD_SHADOW:

        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer2--;
            pKage->Half_x += 5;
            pKage->Half_z += 5;
        }

        if (!*(SCHAR*)&pEm->Timer2)
        {
            pEm->Routine_1 = EM10_DEAD_REST;
        }

        break;

    case EM10_R1_DEAD_MOTION:
        SetMove(pEm, 7, 0, 7);
        if (EF(pEm)->Etc_flg & EM10_EF_POSE_B)
        {
            SetMove(pEm, 22, 0, 7);
        }

        pEm->Routine_1 = EM10_DEAD_MOTION_PLAY;

    case EM10_DEAD_SLOW_TWITCH:    case EM10_DEAD_MOTION_PLAY:
        pEm->Routine_1 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        break;

    case EM10_DEAD_RESTART:
        pEm->Routine_1 = RNO_INIT;
    }

    pEm->Timer1++;

    if (pEm->Type & TYPE_ZON_FIRE_FLG)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        i = 15;
        if (*(UCHAR*)&pP_ptr->Poly_rgb != 0x10 && !(pEm->Timer1 & 3))
        {
            do
            {
                pP_ptr->Poly_rgb -= 0x10101;
                pP_ptr++;
            } while (--i);
        }
    }

    if (pEm->Water)
    {
        if (!(EF(pEm)->W_timer & 0x80))
        {
            pEm->Pos_y -= 5;
            if (pEm->Pos_y < pEm->Water + 300)
            {
                pEm->Pos_y = pEm->Water + 300;
                EF(pEm)->W_timer = 0x80;
            }
        }
        else
        {
            if (EF(pEm)->W_timer < 0xA0)
            {
                pEm->Pos_y -= 2;
            }
            else
            {
                pEm->Pos_y += 2;
                if (EF(pEm)->W_timer == 0xBF)
                {
                    EF(pEm)->W_timer = 0x80;
                }
            }
        }
        EF(pEm)->W_timer++;
    }
}

VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // root part, for the water-depth check

    Pldamage_Em10_tbl[pEm->Routine_1](pEm, Kan, Seq);

    if (pEm->Water)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        if (pP_ptr->Workm.t[1] - 500 < pEm->Water && (pEm->Move_cnt & 0xF) == 1)
        {
            Em10_water(pEm);
        }
    }
}

static VOID Em10_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pAi;    // the biting zombie (pEm->pEnemy_ptr); pEm is the player
    register ENEMY_WORK* pT;     // enemy in contact, G.pEnemy[i]
    SVECTOR Sv;                  // Esp_call spawn offset
    register ULONG i;            // G.pEnemy scan index, from 2
    register SHORT Ck_flg;       // At_em_flg shifted left, bit 15 tested
    register PARTS_W* pP_ptr;    // blood effect part

    UCHAR Em10_pldm00_mot[2] = { 0, 3 };    // motion base by Routine_1

    SHORT Em10_pldm00_blo[2][3] =
    {
        { 0, 200, 100 },       // 0 //
        { -100, 100, -200 }    // 1 //
    };

    pAi = (ENEMY_WORK*)pEm->pEnemy_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, Em10_pldm00_mot[pEm->Routine_1], 0, 15);
        pEm->Routine_2 = EM10_PLDM_GRAB;
        pEm->Timer0 = ANGLE_180;

        pEm->Timer2 = 0;

        Goto00(pEm, pAi->Pos_x, pAi->Pos_z, ANGLE_180);
        if (pEm->Routine_1 & 1)
        {
            pEm->Cdir_y += ANGLE_180;
            pEm->Timer0 = 0;
        }

        Em10_pldm00_hajiki[0] = 0xFF;
        Em10_pldm00_hajiki[1] = 0xFF;
        Em10_pldm00_hajiki[2] = 0xFF;
        Em10_pldm00_hajiki[3] = 0xFF;
        Em10_hajiki_no = 0;

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL0 + (Rnd() & 1) * 2, SE_3D, (VECTOR*)&pEm->Pos_x);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

        pEm->Timer1 = 0;

    case EM10_PLDM_GRAB:
        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        break;

    case EM10_PLDM_HOLD_START:
        SetMove(pEm, Em10_pldm00_mot[pEm->Routine_1] + 1, 0, 0);
        pEm->Routine_2 = EM10_PLDM_HOLD;

    case EM10_PLDM_HOLD:
        if (pEm->Move_cnt == 15)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = Em10_pldm00_blo[pEm->Routine_1 & 1][0];
            Sv.vy = Em10_pldm00_blo[pEm->Routine_1 & 1][1];
            Sv.vz = Em10_pldm00_blo[pEm->Routine_1 & 1][2];
            EspCall(0x00, 0, 0, 0x17D0, -0x100 + (pEm->Cdir_y + (Rnd() << 1)) + ((pEm->Routine_1 & 1) << 11), &pP_ptr->Workm, &Sv);

            pEm->Timer2 = 0;
        }

        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        break;

    case EM10_PLDM_BREAK_START:
        SetMove(pEm, Em10_pldm00_mot[pEm->Routine_1] + 2, 0, 7);
        pEm->Routine_2 = EM10_PLDM_BREAK;

        if (*(SCHAR*)&pEm->Timer2)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = Em10_pldm00_blo[pEm->Routine_1 & 1][0];
            Sv.vy = Em10_pldm00_blo[pEm->Routine_1 & 1][1];
            Sv.vz = Em10_pldm00_blo[pEm->Routine_1 & 1][2];
            EspCall(0x00, 0, 0, 0x17D0, -0x100 + (pEm->Cdir_y + (Rnd() << 1)) + ((pEm->Routine_1 & 1) << 11), &pP_ptr->Workm, &Sv);
        }

    case EM10_PLDM_BREAK:
        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (pEm->Move_cnt >= 9 && pEm->Move_cnt <= 13)
        {
            Ck_flg = pEm->At_em_flg;
            Ck_flg <<= 2;

            i = 2;
            while (Ck_flg)
            {
                // Timer1 accumulates At_em_flg but is read at bit i, which belongs to slot 15 - i
                if ((Ck_flg & AT_EM_BIT(0)) && !((pEm->Timer1 >> i) & 1))
                {
                    pT = G.pEnemy[i];
                    if ((pT->Id & 0x10) && pT->Life >= 0 && !(pT->Type & TYPE_ZON_CRAWL) && !pT->Damage_cnt && !(EF(pT)->Etc_flg & EM10_EF_SHOVE) && !(pT->Type & EM_TYPE_LOW_PRIO_FLG))
                    {
                        *(LONG*)&pT->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_SHOVED, RNO_INIT);

                        pT->Timer3 = ~Cdir_ck2(pEm, pT) & 1;
                    }
                }
                i++;
                Ck_flg <<= 1;
            }

            pEm->Timer1 |= pEm->At_em_flg;
        }

        break;

    case EM10_PLDM_END:
        *(LONG*)&pEm->Routine_0 = PL_R0_MOVE;

        G.Player.Damage_cnt &= ~DAMAGE_CNT_HOLD;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);

        pEm->Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
        pAi->Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
    }
}

static VOID Em10_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em10_pldm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pAi;    // the biting zombie (pEm->pEnemy_ptr); pEm is the player
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // blood effect part

    UCHAR Em10_pldm02_mot[2] = { 6, 10 };    // motion base by Routine_1 - EM10_PLDM_CRAWL

    SHORT Em10_pldm02_blo[2][3] =
    {
        { -400, -100, 0 },    // 0 //
        { 200, -100, 0 }      // 1 //
    };

    pAi = (ENEMY_WORK*)pEm->pEnemy_ptr;
    pEm->Be_flg |= EM_BE_FALLING;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, Em10_pldm02_mot[pEm->Routine_1 - EM10_PLDM_CRAWL], 0, 15);
        pEm->Routine_2 = EM10_PLDM_GRAB;
        pEm->Timer0 = ANGLE_180;

        Goto00(pEm, pAi->Pos_x, pAi->Pos_z, ANGLE_180);
        if (pEm->Routine_1 & 1)
        {
            pEm->Cdir_y += ANGLE_180;
            pEm->Timer0 = 0;
        }

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL0, SE_3D, (VECTOR*)&pEm->Pos_x);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

    case EM10_PLDM_GRAB:
        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        break;

    case EM10_PLDM_HOLD_START:
        SetMove(pEm, Em10_pldm02_mot[pEm->Routine_1 - EM10_PLDM_CRAWL] + 1, 0, 0);
        pEm->Routine_2 = EM10_PLDM_HOLD;

    case EM10_PLDM_HOLD:
        if (!pEm->Move_cnt)
        {
            pP_ptr = &pEm->pSin_parts_ptr[3];
            Sv.vx = Em10_pldm02_blo[pEm->Routine_1 & 1][0];
            Sv.vy = Em10_pldm02_blo[pEm->Routine_1 & 1][1];
            Sv.vz = Em10_pldm02_blo[pEm->Routine_1 & 1][2];
            EspCall(0x00, 0, 0, 0xFD0, -0x100 + (pEm->Cdir_y + (Rnd() << 1)) + ((pEm->Routine_1 & 1) << 11), &pP_ptr->Workm, &Sv);
        }

        if (pEm->Move_cnt == 3)
        {
            pP_ptr = &pEm->pSin_parts_ptr[3];
            Sv.vx = Em10_pldm02_blo[pEm->Routine_1 & 1][0];
            Sv.vy = Em10_pldm02_blo[pEm->Routine_1 & 1][1];
            Sv.vz = Em10_pldm02_blo[pEm->Routine_1 & 1][2];
            EspCall(0x00, 0, 0, 0x17D0, -0x100 + (pEm->Cdir_y + (Rnd() << 1)) + ((pEm->Routine_1 & 1) << 11), &pP_ptr->Workm, &Sv);
        }

        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        break;

    case EM10_PLDM_BREAK_START:
        SetMove(pEm, Em10_pldm02_mot[pEm->Routine_1 - EM10_PLDM_CRAWL] + 2, 0, 7);
        pEm->Routine_2 = EM10_PLDM_BREAK;

        goto damage_continue;    // case 6 is entered only by the switch
        {
    case EM10_PLDM_FINISH_START:
        SetMove(pEm, 9, 0, 0);
        pEm->Routine_2 = EM10_PLDM_FINISH;

        if (pEm->Routine_1 & 1)
        {
            pEm->Cdir_y += ANGLE_180;
            pEm->Timer0 = ANGLE_180;
        }
        }

    case EM10_PLDM_BREAK:
    case EM10_PLDM_FINISH: damage_continue: switch (0) default: ;    // shared by cases 4, 5, 7; the empty switch is needed for matching
        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        break;

    case EM10_PLDM_CRAWL_END:
        *(LONG*)&pEm->Routine_0 = PL_R0_MOVE;

        G.Player.Damage_cnt &= ~DAMAGE_CNT_HOLD;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);

        pEm->Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
        pAi->Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
    }
}

VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // root part, for the water check

    Pldie_Em10_tbl[pEm->Routine_1](pEm, Kan, Seq);

    if (pEm->Water)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        if (pP_ptr->Workm.t[1] - 500 < pEm->Water && (pEm->Move_cnt & 0xF) == 1)
        {
            Em10_water(pEm);

            SoundEffect(SE_BANK_ROOM, 0x02, SE_3D, (VECTOR*)&pEm->Pos_x);
        }
    }
}

static VOID Em10_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // effect and tint part
    SVECTOR Sv;                  // Esp_call spawn offset
    register UCHAR Ofs;          // vibration start delay reduction

    UCHAR Em10_pldie00_mot[2] = { 13, 15 };    // motion base by Routine_1

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, Em10_pldie00_mot[pEm->Routine_1], 0, 15);
        pEm->Routine_2 = EM10_PLDIE_BITE;
        pEm->Timer0 = ANGLE_180;

        if (pEm->Routine_1 & 1)
        {
            pEm->Timer0 = 0;
        }

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL3, SE_3D, (VECTOR*)&pEm->Pos_x);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

        // vibration pattern for the bite
        Ofs = SysFlag(SYS_JAPAN_VER) ? 15 : 0;
        Pad_vib_fade_set(33, 50, 150, 0);
        Pad_vib_set1(8, 250, 33 - Ofs);
        Pad_vib_set0(50, 65 - Ofs);
        Pad_vib_set1(6, 250, 75 - Ofs);
        Pad_vib_set1(6, 250, 86 - Ofs);
        Pad_vib_set1(6, 250, 115 - Ofs);
        Pad_vib_fade_set(90, 250, 0, 121 - Ofs);

    case EM10_PLDIE_BITE:
        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (pEm->Move_cnt >= 41 && pEm->Move_cnt <= 98)
        {
            if (!(pEm->Move_cnt & 1))
            {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.vx = 0;
                Sv.vy = 0;
                Sv.vz = 0;
                EspCall(0x00, 0, 0, (Rnd() << 3) + 0xBD0, Rnd() << 4, &pP_ptr->Workm, &Sv);
            }
        }

        if (pEm->Move_cnt >= 100 && pEm->Move_cnt <= 104)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x17D0, Rnd() << 4, &pP_ptr->Workm, &Sv);

            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x1BD0, Rnd() << 4, &pP_ptr->Workm, &Sv);

            pP_ptr = &pEm->pSin_parts_ptr[8];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(48, 32, 32);

            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(128, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(48, 16, 16);
        }

        break;

    case EM10_PLDIE_LOOP_START:
        pEm->Routine_2 = EM10_PLDIE_LOOP;
        pEm->Move_no++;
        pEm->Move_cnt = 0;
        pEm->Life = -0x8000;

    case EM10_PLDIE_LOOP:
        pEm->Hokan_flg = 10;
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM10_PLDIE_PAUSE_START:
        pEm->Routine_2 = EM10_PLDIE_PAUSE;
        pEm->Timer3 = (Rnd() & 0x1F) + 3;

    case EM10_PLDIE_PAUSE:
        if ((UCHAR)pEm->Timer3-- == 0)
        {
            pEm->Routine_2 = EM10_PLDIE_LOOP;
        }

        break;

    case EM10_PLDIE_END:
        *(LONG*)&pEm->Routine_0 = PL_R0_DEAD;
    }
}

static VOID Em10_Kahannsin_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    JOINT_P Em10_Jp0 = { 0, 0, 0, 0, 0x7E };    // JointMoveP record for parts 1..6
    register SHORT Tmp;                         // Cdir_y saved around the K_dir_y rotation
    SVECTOR Spd;                                // heading angles, then the walk speed
    SVECTOR Sv;                                 // Spd in world space
    MATRIX M;                                   // K_dir_y rotation, then the CompM result
    register KAGE_WORK* pKage;                  // lower body shadow work
    register PARTS_W* pP_ptr;                   // part pointer

    if (!(EF(pEm)->Etc_flg & EM10_EF_LOWER))
    {
        return;
    }

    switch (EF(pEm)->Kahan_r0)
    {
    case 0:
        EF(pEm)->K_move_no = EF(pEm)->Walk_no;
        EF(pEm)->K_move_cnt = 0;
        EF(pEm)->K_hokan_flg = 7;

        pP_ptr = &pEm->pSin_parts_ptr[1];
        pEm->Super_matrix.t[0] = pP_ptr->Workm.t[0];
        pEm->Super_matrix.t[2] = pP_ptr->Workm.t[2];

        EF(pEm)->Kahan_r0 = 1;

        EF(pEm)->K_dir_y = pEm->Cdir_y;

        EF(pEm)->K_timer0 = (Rnd() & 0x1F) + 10;

        Kage_work_set(&EF(pEm)->pK_kage, 0, 0x2BC01F4, 0, (VECTOR*)pEm->Super_matrix.t);

    case 1:

        Em10_Jp0.Move_no = EF(pEm)->K_move_no;
        Em10_Jp0.Move_cnt = EF(pEm)->K_move_cnt;
        Em10_Jp0.Hokan_flg = EF(pEm)->K_hokan_flg;

        JointMoveP(&Em10_Jp0, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x200);

        EF(pEm)->K_move_no = Em10_Jp0.Move_no;
        EF(pEm)->K_move_cnt = Em10_Jp0.Move_cnt;
        EF(pEm)->K_hokan_flg = Em10_Jp0.Hokan_flg;

        Spd.vx = 0;
        Spd.vy = EF(pEm)->K_dir_y;
        Spd.vz = 0;
        RotMatrix(&Spd, &M);
        Spd.vx = (Rnd() & 7) + 10;
        Spd.vy = 0;
        ApplyMatrixSV(&M, &Spd, &Sv);

        pEm->Super_matrix.t[0] += Sv.vx;
        pEm->Super_matrix.t[2] += Sv.vz;

        if ((SCHAR)EF(pEm)->K_timer0-- == 0)
        {
            EF(pEm)->Kahan_r0 = 2;
        }

        break;

    case 2:
        EF(pEm)->K_move_no = 1;
        EF(pEm)->K_move_cnt = 0;
        EF(pEm)->K_hokan_flg = 7;
        EF(pEm)->Kahan_r0 = 3;

    case 3:
        Em10_Jp0.Move_no = EF(pEm)->K_move_no;
        Em10_Jp0.Move_cnt = EF(pEm)->K_move_cnt;
        Em10_Jp0.Hokan_flg = EF(pEm)->K_hokan_flg;

        EF(pEm)->Kahan_r0 += JointMoveP(&Em10_Jp0, Kan, Seq, JOINT_FWD, 0x200);

        EF(pEm)->K_move_no = Em10_Jp0.Move_no;
        EF(pEm)->K_move_cnt = Em10_Jp0.Move_cnt;
        EF(pEm)->K_hokan_flg = Em10_Jp0.Hokan_flg;

        Spd.vx = 0;
        Spd.vy = EF(pEm)->K_dir_y;
        Spd.vz = 0;
        RotMatrix(&Spd, &M);
        Spd.vx = 30;
        Spd.vy = 0;
        ApplyMatrixSV(&M, &Spd, &Sv);

        pEm->Super_matrix.t[0] += Sv.vx;
        pEm->Super_matrix.t[2] += Sv.vz;

        break;

    case 4:
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->Be_flg |= PARTS_BE_KEEP_WORKM;
        EF(pEm)->Kahan_r0 = 5;

        EF(pEm)->K_move_no = 22;
        EF(pEm)->K_move_cnt = 0;
        EF(pEm)->K_hokan_flg = 7;

        EF(pEm)->K_timer0 = (Rnd() & 0x1F) + 10;

        pKage = (KAGE_WORK*)EF(pEm)->pK_kage;
        *(ULONG*)&pKage->Prim[0].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[0].r0 |= 0xBFBF10;
        *(ULONG*)&pKage->Prim[1].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[1].r0 |= 0xBFBF10;

        if (Rnd() & 1)
        {
            EF(pEm)->Kahan_r0 = 8;
            return;
        }

    case 5:
        Em10_Jp0.Move_no = EF(pEm)->K_move_no;
        Em10_Jp0.Move_cnt = EF(pEm)->K_move_cnt;
        Em10_Jp0.Hokan_flg = EF(pEm)->K_hokan_flg;

        EF(pEm)->Kahan_r0 += JointMoveP(&Em10_Jp0, Kan, Seq, JOINT_FWD, 0x200);

        EF(pEm)->K_move_no = Em10_Jp0.Move_no;
        EF(pEm)->K_move_cnt = Em10_Jp0.Move_cnt;
        EF(pEm)->K_hokan_flg = Em10_Jp0.Hokan_flg;

        break;

    case 6:
        EF(pEm)->K_timer0 = (Rnd() & 0x1F) + 60;
        EF(pEm)->Kahan_r0 = 7;

        if (!(Rnd() & 0xF))
        {
            EF(pEm)->Kahan_r0 = 8;
            return;
        }

    case 7:

        Em10_Jp0.Move_no = EF(pEm)->K_move_no;
        Em10_Jp0.Move_cnt = 0;
        Em10_Jp0.Hokan_flg = 0;
        JointMoveP(&Em10_Jp0, Kan, Seq, JOINT_FWD, 0x200);
        if ((SCHAR)EF(pEm)->K_timer0-- == 0)
        {
            EF(pEm)->Kahan_r0 = 5;
        }

        break;

    case 8:

        Em10_Jp0.Move_no = EF(pEm)->K_move_no;
        Em10_Jp0.Move_cnt = 0;
        Em10_Jp0.Hokan_flg = 0;
        JointMoveP(&Em10_Jp0, Kan, Seq, JOINT_FWD, 0x200);
    }

    if (EF(pEm)->Kahan_r0 < 4)
    {
        ;
        Tmp = pEm->Cdir_y;
        pEm->Cdir_y = EF(pEm)->K_dir_y;
        RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
        pEm->Cdir_y = Tmp;
        CompM((MATRIX*)pEm->M, &Em10_Jp0.P0_m, &M);
        *(LONG*)&pEm->Super_matrix.m[0][0] = *(LONG*)&M.m[0][0];
        *(LONG*)&pEm->Super_matrix.m[0][2] = *(LONG*)&M.m[0][2];
        *(LONG*)&pEm->Super_matrix.m[1][1] = *(LONG*)&M.m[1][1];
        *(LONG*)&pEm->Super_matrix.m[2][0] = *(LONG*)&M.m[2][0];
        *(LONG*)&pEm->Super_matrix.m[2][2] = *(LONG*)&M.m[2][2];

        pEm->Super_matrix.t[1] = Em10_Jp0.P0_m.t[1] + EF(pEm)->Ground;
    }

    MulKage((KAGE_WORK*)EF(pEm)->pK_kage, pEm->Ground, (SHORT)EF(pEm)->K_dir_y, (pEm->Be_flg & KAGE_MASK) >> EM_BE_SHADOW_SHIFT);
}

static VOID Em10_Kubigoro(ENEMY_WORK* pEm)
{
    MATRIX M;    // yaw matrix for the launch velocity, then the per-frame spin

    SVECTOR TMP_SV = { 300, -300, 0 };    // launch velocity, rotated by Cdir_y+0x800 into Old_x/y/z
    register SHORT Ground;                // ground height under the severed head, from Sca_get_ground
    VECTOR Tv0;                           // head position before this frame's move, restored on a wall hit
    register PARTS_W* pP_ptr;             // severed head part (pSin_parts_ptr[8])
    register LONG Tmp;                    // Old_y before the bounce

    if (!(EF(pEm)->Etc_flg & (EM10_EF_HEAD_ST | EM10_EF_HEAD_FLY)))
    {
        return;
    }

    pP_ptr = &pEm->pSin_parts_ptr[8];

    if (EF(pEm)->Etc_flg & EM10_EF_HEAD_ST)
    {
        pEm->Neck_flg = NECK_FLG_DISABLE;
        pP_ptr->Be_flg |= PARTS_BE_KEEP_WORKM | PARTS_BE_CUT_CK;
        EF(pEm)->Etc_flg &= ~EM10_EF_HEAD_ST;
        EF(pEm)->Etc_flg |= EM10_EF_HEAD_FLY;

        M = GsIDMATRIX;
        RotMatrixY(pEm->Cdir_y + ANGLE_180, &M);
        ApplyMatrixSV(&M, &TMP_SV, (SVECTOR*)&pP_ptr->Old_x);
        pP_ptr->Timer1 = 2;
    }

    M = GsIDMATRIX;
    RotMatrixZ(0x80, &M);
    RotMatrixX(0x40, &M);
    CompM(&pP_ptr->Workm, &M, &pP_ptr->Workm);
    Tv0 = *(VECTOR*)pP_ptr->Workm.t;    // 16-byte copy, one word past t[]
    pP_ptr->Workm.t[0] += pP_ptr->Old_x;
    pP_ptr->Workm.t[1] += pP_ptr->Old_y;
    pP_ptr->Workm.t[2] += pP_ptr->Old_z;

    Ground = Sca_get_ground(&Tv0, 100, SCA_ESP, SCA_GROUND_MAP);

    if (Sca_ck_hit((VECTOR*)pP_ptr->Workm.t, 100, 1 << (pP_ptr->Workm.t[1] / -1800), SCA_ESP))
    {
        *(VECTOR*)pP_ptr->Workm.t = Tv0;
        Ground = Sca_get_ground((VECTOR*)pP_ptr->Workm.t, 100, SCA_ESP, SCA_GROUND_MAP);

        pP_ptr->Old_x = pP_ptr->Old_x * -1;
        pP_ptr->Old_z = pP_ptr->Old_z * -1;
        EspCall(0x00, 0, 0, 1000, Rnd() << 4, &pP_ptr->Workm, 0);

        // removed when Timer1 runs out (wall and ground hits count it down) or when still inside a wall
        if ((UCHAR)pP_ptr->Timer1-- == 0)
        {
            EF(pEm)->Etc_flg &= ~EM10_EF_HEAD_FLY;
            pP_ptr->Be_flg = 0;
            Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pP_ptr->Workm);
            return;
        }

        if (Sca_ck_hit((VECTOR*)pP_ptr->Workm.t, 100, 1 << (pP_ptr->Workm.t[1] / -1800), SCA_ESP))
        {
            EF(pEm)->Etc_flg &= ~EM10_EF_HEAD_FLY;
            pP_ptr->Be_flg = 0;
            Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pP_ptr->Workm);
            return;
        }
    }

    pP_ptr->Old_y += 50;
    if (Ground - 200 < pP_ptr->Workm.t[1])
    {
        pP_ptr->Workm.t[1] = Ground - 200;
        pP_ptr->Old_x >>= 1;
        pP_ptr->Old_z >>= 1;
        Tmp = pP_ptr->Old_y;
        pP_ptr->Old_y = -(Tmp >> 2);
        Tv0.vx = Tv0.vy = Tv0.vz = 0;    // Tv0 is not read again
        EspCall(0x00, 0, 0, 1000, Rnd() << 4, &pP_ptr->Workm, 0);

        Snd_se_enem(7, pEm);

        if ((UCHAR)pP_ptr->Timer1-- == 0)
        {
            EF(pEm)->Etc_flg &= ~EM10_EF_HEAD_FLY;
            pP_ptr->Be_flg = 0;
            Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pP_ptr->Workm);
        }
    }
}

static VOID Em10_water(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                  // splash position at the root part
    SVECTOR Sv1;                 // Sv offset by (300,0,0) rotated by pEm->M
    register PARTS_W* pP_ptr;    // root part, for the splash position
    pP_ptr = pEm->pSin_parts_ptr;
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &pP_ptr->Workm);

    Sv.vx = pP_ptr->Workm.t[0];
    Sv.vy = pEm->Water;
    Sv.vz = pP_ptr->Workm.t[2];

    Sv1.vx = 300;
    Sv1.vy = 0;
    Sv1.vz = 0;
    ApplyMatrixSV((MATRIX*)pEm->M, &Sv1, &Sv1);
    Sv1.vx += Sv.vx;
    Sv1.vy += Sv.vy;
    Sv1.vz += Sv.vz;

    EspCall(0x1A, 0, 0, (Rnd() << 2) + 0xC00, pEm->Cdir_y - (Rnd() << 2), &GsIDMATRIX, &Sv1);

    EspCall(0x1A, 0, 0, (Rnd() << 2) + 0xC00, ANGLE_90 + pEm->Cdir_y - (Rnd() << 2), &GsIDMATRIX, &Sv1);

    EspCall(0x1A, 0, 0, (Rnd() << 2) + 0xC00, ANGLE_180 + pEm->Cdir_y - (Rnd() << 2), &GsIDMATRIX, &Sv);

    EspCall(0x1A, 0, 0, (Rnd() << 2) + 0xC00, ANGLE_270 + pEm->Cdir_y - (Rnd() << 2), &GsIDMATRIX, &Sv);
}

static VOID Em10_ude_down(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                  // jitter angles, then Esp_call spawn offset
    MATRIX M;                    // arm end relative to the player's root, then the jitter rotation
    register PARTS_W* pP_ptr;    // first part of the torn arm (9 or 12, by Ude_flg bit EM10_UDE_FLG_ARM)

    pP_ptr = &pEm->pSin_parts_ptr[(EF(pEm)->Ude_flg >> 1) * 3 + 9];

    switch (EF(pEm)->Ude_down_r0)
    {
    case 1:    // the Color1/Color2 writes are repeated; PARTS_BE_COLOR_PLUS is already set by the OR below
        PartsColor(pP_ptr)->Color1 = RGB(48, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(32, 16, 16);
        PartsColor(pP_ptr)->Color1 = RGB(48, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(32, 16, 16);
        pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS | PARTS_BE_NO_ROTMATRIX | PARTS_BE_OWN_LIGHT | PARTS_BE_CUT_CK;
        pP_ptr[1].Be_flg |= PARTS_BE_NO_ROTMATRIX | PARTS_BE_OWN_LIGHT | PARTS_BE_CUT_CK;
        pP_ptr[2].Be_flg |= PARTS_BE_NO_ROTMATRIX | PARTS_BE_OWN_LIGHT | PARTS_BE_CUT_CK;
        pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
        pP_ptr->pSuper = (ULONG*)&G.Player.pSin_parts_ptr->Workm;
        pP_ptr->pOya_parts = (ULONG*)G.Player.pSin_parts_ptr;
        MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP_ptr->Workm, (MATRIX*)pP_ptr->M);
        MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP_ptr[2].Workm, &M);
        EF(pEm)->U_pos_x = M.t[0] >> 1;
        EF(pEm)->U_pos_y = M.t[1] + 200;
        EF(pEm)->U_pos_z = M.t[2] >> 1;
        EF(pEm)->Ude_down_r0 = 2;
        EF(pEm)->Ude_down = 60;
        Snd_se_enem(9, pEm);
        if (SquareRoot0(EF(pEm)->U_pos_x * EF(pEm)->U_pos_x + EF(pEm)->U_pos_z * EF(pEm)->U_pos_z) > 800)
        {
            EF(pEm)->Ude_down_r0 = 3;
            break;
        }

    case 2:
        if ((SCHAR)EF(pEm)->Ude_down-- == 0)    // the SCHAR cast tests the old value
        {
            EF(pEm)->Ude_down_r0 = 3;
        }
        MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP_ptr[2].Workm, &M);
        pP_ptr->Pos_x += EF(pEm)->U_pos_x - M.t[0];
        pP_ptr->Pos_y += EF(pEm)->U_pos_y - M.t[1];
        pP_ptr->Pos_z += EF(pEm)->U_pos_z - M.t[2];
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = (Rnd() & 0xF) * (1 - ((EF(pEm)->Ude_down & 1) << 1)) - 8;
        RotMatrix(&Sv, &M);
        MulMatrix((MATRIX*)pP_ptr->M, &M);
        if (!(EF(pEm)->Ude_down & 3))
        {
            EspCall(0x00, Rnd() & 1, 0, Rnd() + 0xC18, pEm->Cdir_y, &pP_ptr->Workm, 0);
            Sv.vx = 0;
            Sv.vy = -500;
            Sv.vz = (EF(pEm)->Ude_flg >> 1) * 500 - 250;
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, 0, 0, (Rnd() & 1) | 0xC18, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
        break;

    case 3:
        pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_DOWN | PARTS_BE_KEEP_WORKM | PARTS_BE_OWN_LIGHT;
        pP_ptr->Old_x = pEm->Cdir_y + ANGLE_180;
        pP_ptr->Timer3 = 0;
        pP_ptr->Old_z = 0;
        pP_ptr->Old_y = -20;
        pP_ptr->Timer1 = 30;
        pP_ptr->Old_x2 = 0;
        pP_ptr->Old_y2 = G.Player.Cdir_y + ((~EF(pEm)->Ude_flg & EM10_UDE_FLG_FACE) << 11);
        pP_ptr->Old_z2 = -ANGLE_90;
        EF(pEm)->Ude_down_r0 = 4;
        break;

    case 0:    case 4:    // keeps the jump table at 5 entries
        break;
    }
}
