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
#include "DEF\FLAG.H"
#include "DEF\TYPES.H"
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
#include "OMA.H"
#include "SCA.H"
#include "PLAYER.H"
#include "MD_SUB.H"
#include "SCE0.H"
#include "SCE_AT.H"
#include "SCE1.H"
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
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per section below

    if (!(FREE_US(2) & 0x4000))    // counts each zombie death once in G.SaveData.Zonbi_cnt
    {
    {
        G.SaveData.Zonbi_cnt++;
    }
        FREE_US(2) |= 0x4000;
    }
    FREE_US(2) &= 0xFDFF;

    if (G.Player.Routine_0 == 5 && G.Player.pEnemy_ptr == (ULONG*)pEm)
    {
        *(LONG*)&G.Player.Routine_0 = 1;
        G.Player.Damage_cnt &= 0x7F;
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

    if (pEm->Type & 1)
    {
        Em10_haidie[pEm->Routine_1 - 1](pEm, Kan, Seq);
        return;
    }

    if (FREE_US(2) & 0x10)
    {
        Em10_die05(pEm, Kan, Seq);

        return;
    }

    if (FREE_US(2) & 2)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1F40), 0, &pP_ptr->Workm, 0);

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

        if ((pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17) && !(pEm->Type & TYPE_ZON_FIRE_FLG))    // damage type 17 also
        {
            Em10_Tudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

        *(LONG*)&pEm->Routine_0 = 0x907;

        return;
    }

    Em10_die[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em10_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv06_mot[2] = { 1, 2 };    // motion id offset, indexed by Timer2
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below

    switch (pEm->Routine_2)
    {
    case 0:
        *(SCHAR*)&pEm->Timer2 = Rnd() & 1;

        if (FREE_US(2) & 0x2000)
        {
            *(SCHAR*)&pEm->Timer2 = 0;
        }

        FREE_US(2) &= 0xFFFB;
        if (*(SCHAR*)&pEm->Timer2)
        {
            FREE_US(2) |= 4;
        }

        SET_MOVE(pEm, Em10_mv06_mot[(SCHAR)pEm->Timer2], (SCHAR)pEm->Timer2 * 10, 15);
        pEm->Routine_2 = 1;

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        pEm->Damage_cnt |= 0x80;

        if (pEm->Damage_no % 3)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = pP_ptr->Pos_x;
            Sv.vy = pP_ptr->Pos_y + 300;
            Sv.vz = pP_ptr->Pos_z;
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
        else
        {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            Sv.vx = 0;
            Sv.vy = 800;
            Sv.vz = 0;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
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
                pP_ptr->Be_flg |= 0x10;
                pP_ptr->Free[0] = 0;
                pP_ptr->Free[1] = 0;
                pP_ptr->Free[3] = 0x801E;
                ((UCHAR*)pP_ptr->Free)[4] = 10;
                ((UCHAR*)pP_ptr->Free)[5] = 10;
                pP_ptr->Poly_rgb = 0x304040;
                Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), 0xFA0), pEm->Cdir_y, &pP_ptr->Workm, 0);

                pEm->Timer3 = 1;
            }
        }

        if ((pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17) && !(pEm->Type & TYPE_ZON_FIRE_FLG))    // damage type 17 also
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

    case 1:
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
                    Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), (Rnd() << 3) + 0xFD0), Rnd() << 4, &pP_ptr->Workm, &Sv);
                }
            }
        }

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        break;

    case 2:

        *(LONG*)&pEm->Routine_0 = 7;
        if (!(Rnd() & 3) && !(FREE_US(2) & 4) && !pEm->Water && !pEm->Timer3 && !(G.Status_flg & STAT_SUB_PLAYER))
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
            pEm->Type = 0x2001;

            if (!(Rnd() & 7))
            {
                *(LONG*)&pEm->Routine_0 = 1;
            }
            else
            {
                *(LONG*)&pEm->Routine_0 = 0x201;
            }

            pEm->Damage_cnt &= 0x7F;
        }
    }
}

static VOID Em10_die01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv06_mot[2] = { 1, 2 };    // not read in this function
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below

    switch (pEm->Routine_2)
    {
    case 0:
        FREE_US(2) &= 0xFFFB;
        SET_MOVE(pEm, 7, 0, 15);
        pEm->Routine_2 = 1;

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        pEm->Damage_cnt |= 0x80;

        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 300;
        Sv.vz = 0;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);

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

        if (pEm->Routine_1 == ITEM_11 && !(FREE_US(2) & 0x1000))
        {
            Em10_Ryudm(pEm);
        }

        if ((pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17) && !(pEm->Type & TYPE_ZON_FIRE_FLG))    // damage type 17 also
        {
            Em10_Tudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 7;
    }
}

static VOID Em10_die02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Spd[2] = { -450, 250 };    // launch x-speed, indexed by DAMAGE_FLG_HIT_FRONT
    register PARTS_W* pP_ptr;        // walking enemy-part pointer, reused per section below
    register PARTS_W* pO;            // root part, for the TMD/packet swap from part 16
    register PARTS_W* pS_ptr;    // parts base for the arm parts 9..13
    SVECTOR Sv;                      // Esp_call spawn offset
    UCHAR Em10_die02_mot[2] = { 2, 1 };    // motion id offset, indexed by Timer3

    if (FREE_UB(0x19) == 1)
    {
        Em10_die04(pEm, Kan, Seq);
        return;
    }

    switch (pEm->Routine_2)
    {
    case 0:

        if ((Rnd() & 3) && !(G.Player.Be_flg & EM_BE_AIM_UP) && pEm->Routine_1 != ITEM_09 && pEm->Routine_1 != ITEM_17)
        {
            FREE_UB(0x19) = 1;
            Em10_die04(pEm, Kan, Seq);
            return;
        }

        if ((pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17) && !(pEm->Type & TYPE_ZON_FIRE_FLG))    // damage type 17 also
        {
            Em10_Tudm(pEm);
        }

        if (((Rnd() >> (Rnd() & 7)) & 3) && pEm->Routine_1 == ITEM_09)
        {
            FREE_UB(0x19) = 1;
            Em10_die04(pEm, Kan, Seq);
            return;
        }

        pEm->Timer3 = (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT) >> 5;
        FREE_US(2) &= 0xFFFB;
        if (!pEm->Timer3)
        {
            FREE_US(2) |= 4;
        }
        SET_MOVE(pEm, 4 - pEm->Timer3, 0, 3);
        pEm->Routine_2 = 1;
        pEm->Timer1 = 10;

        pEm->Spd_x = Spd[pEm->Timer3];
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);

        pEm->Neck_flg = NECK_FLG_DISABLE;

        pEm->Damage_cnt |= 0x80;

        pP_ptr = &pEm->pSin_parts_ptr[8];

        pP_ptr->Be_flg |= 0x4A;
        pP_ptr->Free[0] = pEm->Cdir_y + 0x800;
        pP_ptr->Free[4] = 0;
        pP_ptr->Free[2] = 400;
        pP_ptr->Free[1] = -100;
        pP_ptr->Free[3] = 10;
        pP_ptr->Free[6] = -50;
        pP_ptr->Poly_rgb = 0x101030;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0xBB8), Rnd() << 4, &pP_ptr->Workm, 0);
        Esp_kill(5, ESP_TYPE(3, 0), &pP_ptr->Workm);

        /* while Free flag 0x20 is clear, part 9 is detached and part 10 tinted; otherwise
           parts 9-11 are switched off and the effects on 10 and 11 killed. at random, unless
           Free flag 0x40 is set, part 12 is detached and part 13 tinted. part 11 is tinted
           in either case */
        pS_ptr = pEm->pSin_parts_ptr;
        if (!(FREE_US(2) & 0x20))
        {
            pS_ptr[9].Be_flg |= 0x1062;
            pS_ptr[9].Old_x = pEm->Cdir_y + 0x800;
            pS_ptr[9].Timer3 = 0;
            pS_ptr[9].Old_z = 100;
            pS_ptr[9].Old_y = 0;
            pS_ptr[9].Timer1 = 30;
            pS_ptr[9].Old_x2 = 0;
            pS_ptr[9].Old_y2 = pEm->Cdir_y;
            pS_ptr[9].Old_z2 = 0x400;

            pP_ptr = &pEm->pSin_parts_ptr[10];
            pP_ptr->Be_flg |= 0x80;
            *(LONG*)&pP_ptr->Free[0] = 0x40;
            *(LONG*)&pP_ptr->Free[2] = 0x101010;
        }
        else
        {
            pS_ptr[9].Be_flg = 0;
            pS_ptr[10].Be_flg = 0;
            Esp_kill(5, ESP_TYPE(3, 0), &pS_ptr[10].Workm);
            pS_ptr[11].Be_flg = 0;
            Esp_kill(5, ESP_TYPE(3, 0), &pS_ptr[11].Workm);
        }

        pS_ptr = pEm->pSin_parts_ptr;
        if (!(FREE_US(2) & 0x40) && !(Rnd() & 1))
        {
            pS_ptr[12].Be_flg |= 0x1062;
            pS_ptr[12].Old_x = pEm->Cdir_y + 0x800;
            pS_ptr[12].Timer3 = 0;
            pS_ptr[12].Old_z = 100;
            pS_ptr[12].Old_y = 0;
            pS_ptr[12].Timer1 = 30;
            pS_ptr[12].Old_x2 = 0;
            pS_ptr[12].Old_y2 = pEm->Cdir_y;
            pS_ptr[12].Old_z2 = 0x400;

            pS_ptr[13].Be_flg |= 0x80;
            *(LONG*)&pS_ptr[13].Free[0] = 0x40;
            *(LONG*)&pS_ptr[13].Free[2] = 0x101010;
        }

        pP_ptr = &pEm->pSin_parts_ptr[11];
        pP_ptr->Be_flg |= 0x80;
        *(LONG*)&pP_ptr->Free[0] = 0x40;
        *(LONG*)&pP_ptr->Free[2] = 0x101010;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 0x80;
        *(LONG*)&pP_ptr->Free[0] = 0x20;
        *(LONG*)&pP_ptr->Free[2] = 0x20;

        pO = pEm->pSin_parts_ptr;

        pO->pTmd = pO[16].pTmd;
        pO->pTmd2 = pO[16].pTmd2;
        pO->pPacket = pO[16].pPacket;
        pO->pPacket2 = pO[16].pPacket2;

        pP_ptr = pEm->pSin_parts_ptr;

        Sv.vx = 0;
        Sv.vy = -500;
        Sv.vz = 0;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1F40), pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &Sv);

        Esp_call(ESP_BIT(0x08, ESP_TYPE(0, 0), (Rnd() + 0xFA0) << 2), Rnd() << 4, &pP_ptr->Workm, &Sv);

        Snd_se_enem(2, pEm);

        Em_dead_flg_on(pEm);

        pEm->Spd_x = 11;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        Add_speedXZ(pEm, 0);

        if (pEm->Timer1)
        {
            if (!(pEm->Timer1 & 1))
            {
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1F40), pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd_x);

                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1F40), pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd_x);
            }

            pEm->Timer1--;
        }

        break;

    case 2:
        if (Rnd() & 1)
        {
            pEm->Routine_2 = 5;
            break;
        }

        SET_MOVE(pEm, Em10_die02_mot[pEm->Timer3], pEm->Timer3 * 15 + 10, 7);
        pEm->Routine_2 = 3;

    case 3:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        break;

    case 4:
        *(LONG*)&pEm->Routine_0 = 7;
        break;

    case 5:
        SET_MOVE(pEm, FREE_UB(0), 0, 15);
        pEm->Routine_2 = 6;

        pEm->Timer0 = (Rnd() & 0x1F) + 15;

    case 6:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 3;
            SET_MOVE(pEm, 1, 0, 7);
            FREE_US(2) &= 0xFFFB;
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD);
        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em10_die03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv06_mot[2] = { 1, 2 };    // motion id offset, indexed by Timer2
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below
    register SHORT Dir;          // direction to the player, used for one effect and the head's flight

    switch (pEm->Routine_2)
    {
    case 0:
        *(SCHAR*)&pEm->Timer2 = Rnd() & 1;

        FREE_US(2) &= 0xFFFB;
        if (*(SCHAR*)&pEm->Timer2)
        {
            FREE_US(2) |= 4;
        }

        SET_MOVE(pEm, Em10_mv06_mot[(SCHAR)pEm->Timer2], (SCHAR)pEm->Timer2 * 10, 3);
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= 0x80;

        pP_ptr = &pEm->pSin_parts_ptr[8];
        Sv.vx = pP_ptr->Pos_x;
        Sv.vy = pP_ptr->Pos_y + 300;
        Sv.vz = pP_ptr->Pos_z;
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1F40), pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        Sv.vy -= 400;
        Esp_call(ESP_BIT(0x08, ESP_TYPE(0, 0), 0x1B58), Dir, &pP_ptr->Workm, &Sv);
        Esp_call(ESP_BIT(0x00, ESP_TYPE(2, 0), 0x1F40), pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        pEm->Neck_flg = NECK_FLG_DISABLE;

        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg |= 0x4A;
        pP_ptr->Free[0] = Dir + 0x800;
        pP_ptr->Free[4] = 0;
        pP_ptr->Free[2] = 400;
        pP_ptr->Free[1] = -100;
        pP_ptr->Free[3] = 10;
        pP_ptr->Free[6] = -50;
        pP_ptr->Poly_rgb = 0x101040;
        Esp_kill(5, ESP_TYPE(3, 0), &pP_ptr->Workm);

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 0x80;
        *(LONG*)&pP_ptr->Free[0] = 0x40;
        *(LONG*)&pP_ptr->Free[2] = 0x101010;

        Snd_se_enem(2, pEm);

        Em_dead_flg_on(pEm);

        pEm->Spd_x = 11;

        if (Rnd() & 1)
        {
            pEm->Routine_2 = 3;
            break;
        }

    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 7;
        break;

    case 3:
        SET_MOVE(pEm, FREE_UB(0), 0, 15);
        pEm->Routine_2 = 4;

        pEm->Timer0 = (Rnd() & 0x3F) + 30;

    case 4:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 1;
            SET_MOVE(pEm, 1, 0, 15);
            FREE_US(2) &= 0xFFFB;
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD);
        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em10_die04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv06_mot[2] = { 1, 2 };    // motion id offset, indexed by Timer2
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below
    register ULONG i;            // debris Esp_call burst counter

    switch (pEm->Routine_2)
    {
    case 0:

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        pEm->Damage_cnt |= 0x80;

        pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        i = (Rnd() & 3) + 1;

        if (pEm->Routine_1 != ITEM_12)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.vx = 0;
            Sv.vy = -300;
            Sv.vz = 0;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1FA0), pEm->Timer0, &pP_ptr->Workm, &Sv);
            Sv.vx = 0;
            Sv.vy = -100;
            Sv.vz = 0;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), pEm->Timer0, &pP_ptr->Workm, &Sv);
            while (1)
            {
                i--;
                Sv.vx = 0x100 - (Rnd() << 1);
                Sv.vy = 0x38 - (Rnd() << 1);
                Sv.vz = 0x100 - (Rnd() << 1);
                Esp_call(ESP_BIT(0x09, ESP_TYPE(2, 0), (Rnd() << 2) + 0x600), 0x200 + pEm->Timer0 - (Rnd() << 2), &pP_ptr->Workm, &Sv);

                if (!i)
                {
                    break;
                }
            }
        }
        else
        {
            pP_ptr = (PARTS_W*)pEm->pDamage_work;
            pEm->Timer2 = ((UCHAR*)pP_ptr->Free)[1];
            pP_ptr = &pEm->pSin_parts_ptr[(SCHAR)pEm->Timer2];
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), pEm->Timer0, &pP_ptr->Workm, 0);
        }

        pEm->Timer2 = ~Cdir_ck(pEm, (ENEMY_WORK*)&G.Player) & 1;

        FREE_US(2) &= 0xFFFB;
        if (*(SCHAR*)&pEm->Timer2)
        {
            FREE_US(2) |= 4;
        }

        SET_MOVE(pEm, Em10_mv06_mot[(SCHAR)pEm->Timer2], 15, 15);
        pEm->Routine_2 = 1;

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

    case 1:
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
                    Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), (Rnd() << 3) + 0xFD0), Rnd() << 4, &pP_ptr->Workm, &Sv);
                }
            }
        }

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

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

    case 2:
        *(LONG*)&pEm->Routine_0 = 7;
    }
}

static VOID Em10_die05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    // rows by Free[0x1C]: { threshold frame, motion number below it, motion number from it on }
    UCHAR Em10_die05_tbl[3][3] =
    {
        { 55, 22, 1 },    // 0 //
        { 40, 23, 1 },    // 1 //
        { 0, 1, 1 }       // 2 //
    };

    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below

    switch (pEm->Routine_2)
    {
    case 0:

        FREE_US(2) &= 0xFFFB;
        FREE_US(2) |= 4;

        if (FREE_UB(0x1C) == 1)
        {
            FREE_US(2) &= 0xFFFB;
        }

        if (pEm->Move_cnt < Em10_die05_tbl[FREE_UB(0x1C)][0])
        {
            SET_MOVE(pEm, Em10_die05_tbl[FREE_UB(0x1C)][1], 0, 31);
            pEm->Timer3 = 0;
        }
        else
        {
            FREE_US(2) &= 0xFFFB;
            SET_MOVE(pEm, Em10_die05_tbl[FREE_UB(0x1C)][2], 30, 31);
            pEm->Timer3 = 1;
        }

        pEm->Routine_2 = 1;

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        pEm->Damage_cnt |= 0x80;

        pP_ptr = &pEm->pSin_parts_ptr[8];
        Sv.vx = pP_ptr->Pos_x;
        Sv.vy = pP_ptr->Pos_y + 300;
        Sv.vz = pP_ptr->Pos_z;
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);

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
            pP_ptr->Be_flg |= 0x10;
            pP_ptr->Free[0] = 0;
            pP_ptr->Free[1] = 0;
            pP_ptr->Free[3] = 0x801E;
            ((UCHAR*)pP_ptr->Free)[4] = 10;
            ((UCHAR*)pP_ptr->Free)[5] = 10;
            pP_ptr->Poly_rgb = 0x304040;
            Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), 0xFA0), pEm->Cdir_y, &pP_ptr->Workm, 0);
        }

        if ((pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17) && !(pEm->Type & TYPE_ZON_FIRE_FLG))    // damage type 17 also
        {
            Em10_Tudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

        pEm->Spd_x = 11;

    case 1:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            if (!pEm->Timer3)
            {
                pEm->Routine_2 = 2;

                break;
            }
            pEm->Routine_2 = 3;
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        if (!pEm->Hokan_flg)
        {
            pEm->Routine_2 = 3;
        }
        break;

    case 3:
        *(LONG*)&pEm->Routine_0 = 7;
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
    case 0:
        SET_MOVE(pEm, 0, 0, 15);
        pEm->Routine_2 = 1;
    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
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
    case 0:
        SET_MOVE(pEm, FREE_UB(0), 0, 15);
        pEm->Routine_2 = 1;
    case 1:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x24);
        Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD);
        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em10_sce02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pAt;    // the actor to attack, G.pEnemy[Sce_free3]

    pAt = G.pEnemy[pEm->Sce_free3];

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 10, 0, 15);
        pEm->Routine_2 = 1;
        Goto00(pEm, pAt->Pos_x, pAt->Pos_z, 0x400);

        pEm->Timer0 = 0;
        Snd_se_enem(10, pEm);
        pEm->Damage_cnt |= 0x80;
    case 1:
        if (++pEm->Timer0 & 1)
        {
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
        }
        else
        {
            pEm->Spd_x >>= 2;
        }

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXZ(pEm, 0);
        if (pEm->Move_cnt == 17)
        {
            pEm->Routine_2 = 2;
        }

        break;
    case 2:
        SET_MOVE(pEm, 24, 0, 15);
        pEm->Routine_2 = 3;

        Set_base_pos(pAt, Kan, Seq, JOINT_FWD);
        *(LONG*)&pAt->Routine_0 = 0x2004;

        pAt->pEnemy_ptr = (ULONG*)pEm;

        pAt->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        pAt->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

        pEm->Be_flg |= EM_BE_GRAPPLE_OK;
        pAt->Be_flg |= EM_BE_GRAPPLE_OK;

    case 3:
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;
    case 4:
        *(LONG*)&pEm->Routine_0 = 0x20308;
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
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below

    pAt = G.pEnemy[pEm->Sce_free3];
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 21, Rnd() & 7, 15);
        pEm->Damage_cnt |= 0x80;
    case 1:
        Goto00(pEm, pAt->Pos_x, pAt->Pos_z, 0x10);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x100));
        break;
    case 2:
        pEm->Routine_2 = 3;
        SET_MOVE(pEm, Em10_mv0a_mot[Rnd() & 7], 0, 7);
    case 3:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        if (*pEm->pNow_seq & 0x10000)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = 200;
            Sv.vy = 0;
            Sv.vz = 0;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17B8), Rnd() << 4, &pP_ptr->Workm, &Sv);
        }
        break;
    case 4:
        SET_MOVE(pEm, Em10_mv0a_mot[Rnd() & 7], 3, 0);
        pEm->Routine_2 = 1;
    }
}

static VOID Em10_sce04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv06_mot[2] = { 1, 2 };    // not read in this function
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Timer2 = 1;

        FREE_US(2) &= 0xFFFB;
        FREE_US(2) |= 4;
        SET_MOVE(pEm, 2, 10, 3);
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= 0x80;

        pP_ptr = &pEm->pSin_parts_ptr[8];
        Sv.vx = pP_ptr->Pos_x;
        Sv.vy = pP_ptr->Pos_y + 300;
        Sv.vz = pP_ptr->Pos_z;
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1F40), pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        Sv.vy -= 400;
        Esp_call(ESP_BIT(0x08, ESP_TYPE(0, 0), 0x1B58), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        Esp_call(ESP_BIT(0x00, ESP_TYPE(2, 0), 0x1F40), pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        pEm->Neck_flg = NECK_FLG_DISABLE;

        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg |= 0x4A;
        pP_ptr->Free[0] = 0;
        pP_ptr->Free[4] = 0;
        pP_ptr->Free[2] = 0;
        pP_ptr->Free[1] = -100;
        pP_ptr->Free[3] = 10;
        pP_ptr->Free[6] = 0;
        pP_ptr->Poly_rgb = 0x101040;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 0x80;
        *(LONG*)&pP_ptr->Free[0] = 0x40;
        *(LONG*)&pP_ptr->Free[2] = 0x101010;

        Snd_se_enem(2, pEm);
        Em_dead_flg_on(pEm);
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        break;
    case 2:
        *(LONG*)&pEm->Routine_0 = 7;
    }
}

static VOID Em10_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register KAGE_WORK* pKage;   // this enemy's shadow work (pEm->pKage_work)
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below
    register ULONG i;            // darkening loop counter, 15 parts (0..14)

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (pEm->Routine_1)
    {
    case 0:

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        SET_MOVE(pEm, 23, 0, 7);
        if (FREE_US(2) & 4)
        {
            SET_MOVE(pEm, 22, 0, 7);
        }

        pEm->Be_flg |= EM_BE_DYING;
        pEm->Life = -1;

        pEm->Routine_1 = 1;
        *(ULONG*)&pKage->Prim[0].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[0].r0 |= 0xBFBF10;
        *(ULONG*)&pKage->Prim[1].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[1].r0 |= 0xBFBF10;

        pEm->Timer2 = 120;
        pEm->Timer0 = 40;

        FREE_UB(0x20) = 0;

        pEm->Spd_x = 0;

        Em_dead_flg_on(pEm);
        // enables cut culling on parts 3, 4, 6, 7 and 8, as Em10_Die does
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
            pEm->Routine_1 = 8;
            return;
        }

        pEm->Timer1 = 0;

    case 1:

        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer2--;
            pKage->Half_x += 5;
            pKage->Half_z += 5;
        }

        pEm->Routine_1 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

        break;

    case 2:
        pEm->Timer3 = (Rnd() & 0xF) + 1;
        pEm->Routine_1 = 3;

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_1 = 4;
            pEm->Timer0 = 30;
            break;
        }

    case 3:
        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer2--;
            pKage->Half_x += 5;
            pKage->Half_z += 5;
        }

        if ((UCHAR)pEm->Timer3-- == 0)
        {
            pEm->Routine_1 = 1;
        }

        break;

    case 4:
        if ((UCHAR)pEm->Timer3-- == 0)
        {
            pEm->Routine_1 = 5;
        }

        break;

    case 6:
        pEm->Timer3 = (Rnd() & 0x3F) + 60;
        pEm->Routine_1 = 4;

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_1 = 7;

            // sets the cut-culling flag on parts 3, 4, 6, 7 and 8 again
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

    case 8:

        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer2--;
            pKage->Half_x += 5;
            pKage->Half_z += 5;
        }

        if (!*(SCHAR*)&pEm->Timer2)
        {
            pEm->Routine_1 = 7;
        }

        break;

    case 9:
        SET_MOVE(pEm, 7, 0, 7);
        if (FREE_US(2) & 4)
        {
            SET_MOVE(pEm, 22, 0, 7);
        }

        pEm->Routine_1 = 10;

    case 5:    case 10:
        pEm->Routine_1 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        break;

    case 11:
        pEm->Routine_1 = 0;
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
        if (!(FREE_UB(0x20) & 0x80))
        {
            pEm->Pos_y -= 5;
            if (pEm->Pos_y < pEm->Water + 300)
            {
                pEm->Pos_y = pEm->Water + 300;
                FREE_UB(0x20) = 0x80;
            }
        }
        else
        {
            if (FREE_UB(0x20) < 0xA0)
            {
                pEm->Pos_y -= 2;
            }
            else
            {
                pEm->Pos_y += 2;
                if (FREE_UB(0x20) == 0xBF)
                {
                    FREE_UB(0x20) = 0x80;
                }
            }
        }
        FREE_UB(0x20)++;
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
    register ENEMY_WORK* pT;     // another enemy in contact, G.pEnemy[i], to be shoved
    SVECTOR Sv;                  // Esp_call spawn offset (bite/blood effect)
    register ULONG i;            // G.pEnemy scan index while testing At_em_flg bits (starts at 2)
    register SHORT Ck_flg;       // At_em_flg, shifted left each iteration for the bit-15 test
    register PARTS_W* pP_ptr;    // part the blood effect is attached to

    UCHAR Em10_pldm00_mot[2] = { 0, 3 };    // motion id offset, indexed by Routine_1

    SHORT Em10_pldm00_blo[2][3] =
    {
        { 0, 200, 100 },       // 0 //
        { -100, 100, -200 }    // 1 //
    };

    pAi = (ENEMY_WORK*)pEm->pEnemy_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, Em10_pldm00_mot[pEm->Routine_1], 0, 15);
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0x800;

        pEm->Timer2 = 0;

        Goto00(pEm, pAi->Pos_x, pAi->Pos_z, 0x800);
        if (pEm->Routine_1 & 1)
        {
            pEm->Cdir_y += 0x800;
            pEm->Timer0 = 0;
        }

        Em10_pldm00_hajiki[0] = 0xFF;
        Em10_pldm00_hajiki[1] = 0xFF;
        Em10_pldm00_hajiki[2] = 0xFF;
        Em10_pldm00_hajiki[3] = 0xFF;
        Em10_hajiki_no = 0;

        Snd_se_stad(((Rnd() & 1) << (SE_NO_SFT + 1)) | SOUND_CORE_PL0, (VECTOR*)&pEm->Pos_x);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

        pEm->Timer1 = 0;

    case 1:
        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        break;

    case 2:
        SET_MOVE(pEm, Em10_pldm00_mot[pEm->Routine_1] + 1, 0, 0);
        pEm->Routine_2 = 3;

    case 3:
        if (pEm->Move_cnt == 15)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = Em10_pldm00_blo[pEm->Routine_1 & 1][0];
            Sv.vy = Em10_pldm00_blo[pEm->Routine_1 & 1][1];
            Sv.vz = Em10_pldm00_blo[pEm->Routine_1 & 1][2];
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), -0x100 + (pEm->Cdir_y + (Rnd() << 1)) + ((pEm->Routine_1 & 1) << 11), &pP_ptr->Workm, &Sv);

            pEm->Timer2 = 0;
        }

        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        break;

    case 4:
        SET_MOVE(pEm, Em10_pldm00_mot[pEm->Routine_1] + 2, 0, 7);
        pEm->Routine_2 = 5;

        if (*(SCHAR*)&pEm->Timer2)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = Em10_pldm00_blo[pEm->Routine_1 & 1][0];
            Sv.vy = Em10_pldm00_blo[pEm->Routine_1 & 1][1];
            Sv.vz = Em10_pldm00_blo[pEm->Routine_1 & 1][2];
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), -0x100 + (pEm->Cdir_y + (Rnd() << 1)) + ((pEm->Routine_1 & 1) << 11), &pP_ptr->Workm, &Sv);
        }

    case 5:
        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

        if (pEm->Move_cnt >= 9 && pEm->Move_cnt <= 13)
        {
            Ck_flg = pEm->At_em_flg;
            Ck_flg <<= 2;

            i = 2;
            while (Ck_flg)
            {
                // Timer1 collects raw At_em_flg values (slot 0 in bit 15) but is tested at bit i,
                // so the "already shoved" test reads the bit belonging to slot 15 - i
                if ((Ck_flg & 0x8000) && !((pEm->Timer1 >> i) & 1))
                {
                    pT = G.pEnemy[i];
                    if ((pT->Id & 0x10) && pT->Life >= 0 && !(pT->Type & 1) && !pT->Damage_cnt && !(FREE_US_P(pT,2) & 8) && !(pT->Type & 0x2000))
                    {
                        *(LONG*)&pT->Routine_0 = 0x901;

                        pT->Timer3 = ~Cdir_ck2(pEm, pT) & 1;
                    }
                }
                i++;
                Ck_flg <<= 1;
            }

            pEm->Timer1 |= pEm->At_em_flg;
        }

        break;

    case 6:
        *(LONG*)&pEm->Routine_0 = 1;

        G.Player.Damage_cnt &= 0x7F;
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
    SVECTOR Sv;                  // Esp_call spawn offset (bite/blood effect)
    register PARTS_W* pP_ptr;    // bitten part the blood effect is attached to

    UCHAR Em10_pldm02_mot[2] = { 6, 10 };    // motion id offset, indexed by Routine_1 - 2

    SHORT Em10_pldm02_blo[2][3] =
    {
        { -400, -100, 0 },    // 0 //
        { 200, -100, 0 }      // 1 //
    };

    pAi = (ENEMY_WORK*)pEm->pEnemy_ptr;
    pEm->Be_flg |= EM_BE_FALLING;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, Em10_pldm02_mot[pEm->Routine_1 - 2], 0, 15);
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0x800;

        Goto00(pEm, pAi->Pos_x, pAi->Pos_z, 0x800);
        if (pEm->Routine_1 & 1)
        {
            pEm->Cdir_y += 0x800;
            pEm->Timer0 = 0;
        }

        Snd_se_stad(SOUND_CORE_PL0, (VECTOR*)&pEm->Pos_x);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

    case 1:
        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        break;

    case 2:
        SET_MOVE(pEm, Em10_pldm02_mot[pEm->Routine_1 - 2] + 1, 0, 0);
        pEm->Routine_2 = 3;

    case 3:
        if (!pEm->Move_cnt)
        {
            pP_ptr = &pEm->pSin_parts_ptr[3];
            Sv.vx = Em10_pldm02_blo[pEm->Routine_1 & 1][0];
            Sv.vy = Em10_pldm02_blo[pEm->Routine_1 & 1][1];
            Sv.vz = Em10_pldm02_blo[pEm->Routine_1 & 1][2];
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0xFD0), -0x100 + (pEm->Cdir_y + (Rnd() << 1)) + ((pEm->Routine_1 & 1) << 11), &pP_ptr->Workm, &Sv);
        }

        if (pEm->Move_cnt == 3)
        {
            pP_ptr = &pEm->pSin_parts_ptr[3];
            Sv.vx = Em10_pldm02_blo[pEm->Routine_1 & 1][0];
            Sv.vy = Em10_pldm02_blo[pEm->Routine_1 & 1][1];
            Sv.vz = Em10_pldm02_blo[pEm->Routine_1 & 1][2];
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), -0x100 + (pEm->Cdir_y + (Rnd() << 1)) + ((pEm->Routine_1 & 1) << 11), &pP_ptr->Workm, &Sv);
        }

        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        break;

    case 4:
        SET_MOVE(pEm, Em10_pldm02_mot[pEm->Routine_1 - 2] + 2, 0, 7);
        pEm->Routine_2 = 5;

        goto damage_continue;    // skips case 6's setup below; the switch still enters case 6 directly
        {
    case 6:
        SET_MOVE(pEm, 9, 0, 0);
        pEm->Routine_2 = 7;

        if (pEm->Routine_1 & 1)
        {
            pEm->Cdir_y += 0x800;
            pEm->Timer0 = 0x800;
        }
        }

    case 5:
    case 7: damage_continue: switch (0) default: ;    // shared by cases 4, 5 and 7; the empty switch is part of the code shape needed to match
        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

        break;

    case 8:
        *(LONG*)&pEm->Routine_0 = 1;

        G.Player.Damage_cnt &= 0x7F;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);

        pEm->Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
        pAi->Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
    }
}

VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // root part, for the water-surface check

    Pldie_Em10_tbl[pEm->Routine_1](pEm, Kan, Seq);

    if (pEm->Water)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        if (pP_ptr->Workm.t[1] - 500 < pEm->Water && (pEm->Move_cnt & 0xF) == 1)
        {
            Em10_water(pEm);

            Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x02, SE_3D), (VECTOR*)&pEm->Pos_x);
        }
    }
}

static VOID Em10_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part the effects and colour tint are applied to
    SVECTOR Sv;                   // Esp_call spawn offset
    register UCHAR Ofs;    // taken off the vibration start delays

    UCHAR Em10_pldie00_mot[2] = { 13, 15 };    // motion id offset, indexed by Routine_1

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, Em10_pldie00_mot[pEm->Routine_1], 0, 15);
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0x800;

        if (pEm->Routine_1 & 1)
        {
            pEm->Timer0 = 0;
        }

        pEm->Neck_flg |= NECK_FLG_DISABLE;

        Snd_se_stad(SOUND_CORE_PL3, (VECTOR*)&pEm->Pos_x);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

        // vibration pattern for the bite
        Ofs = (G.System_flg & SYS_ALT_DEATH_FX) ? 15 : 0;
        Pad_vib_fade_set(0x21, 0x32, 0x96, 0);
        Pad_vib_set1(8, 0xFA, 0x21 - Ofs);
        Pad_vib_set0(0x32, 0x41 - Ofs);
        Pad_vib_set1(6, 0xFA, 0x4B - Ofs);
        Pad_vib_set1(6, 0xFA, 0x56 - Ofs);
        Pad_vib_set1(6, 0xFA, 0x73 - Ofs);
        Pad_vib_fade_set(0x5A, 0xFA, 0, 0x79 - Ofs);

    case 1:
        pEm->Cdir_y += pEm->Timer0;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Cdir_y -= pEm->Timer0;

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        if (pEm->Move_cnt >= 41 && pEm->Move_cnt <= 98)
        {
            if (!(pEm->Move_cnt & 1))
            {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.vx = 0;
                Sv.vy = 0;
                Sv.vz = 0;
                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), (Rnd() << 3) + 0xBD0), Rnd() << 4, &pP_ptr->Workm, &Sv);
            }
        }

        if (pEm->Move_cnt >= 100 && pEm->Move_cnt <= 104)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), Rnd() << 4, &pP_ptr->Workm, &Sv);

            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1BD0), Rnd() << 4, &pP_ptr->Workm, &Sv);

            pP_ptr = &pEm->pSin_parts_ptr[8];
            pP_ptr->Be_flg |= 0x80;
            *(LONG*)&pP_ptr->Free[0] = 0x40;
            *(LONG*)&pP_ptr->Free[2] = 0x202030;

            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Be_flg |= 0x80;
            *(LONG*)&pP_ptr->Free[0] = 0x80;
            *(LONG*)&pP_ptr->Free[2] = 0x101030;
        }

        break;

    case 2:
        pEm->Routine_2 = 3;
        pEm->Move_no++;
        pEm->Move_cnt = 0;
        pEm->Life = -0x8000;

    case 3:
        pEm->Hokan_flg = 10;
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 4:
        pEm->Routine_2 = 5;
        pEm->Timer3 = (Rnd() & 0x1F) + 3;

    case 5:
        if ((UCHAR)pEm->Timer3-- == 0)
        {
            pEm->Routine_2 = 3;
        }

        break;

    case 6:
        *(LONG*)&pEm->Routine_0 = 7;
    }
}

static VOID Em10_Kahannsin_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    JOINT_P Em10_Jp0 = { 0, 0, 0, 0, 0x7E };    // Joint_move_p record for parts 1..6 with part 0 as root; motion state kept in Free[4..6]
    register SHORT Tmp;          // saved Cdir_y, restored after building the fixed-facing rotation below
    SVECTOR Spd;                 // reused: heading angles, then the walk speed before rotation
    SVECTOR Sv;                  // Spd rotated into world space, added onto Super_matrix.t
    MATRIX M;                    // reused: heading (FREE_US(8)) rotation, then the CompM result copied to Super_matrix
    register KAGE_WORK* pKage;   // the lower body's own shadow work (ENEMY_FREE(pEm)[3])
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below

    if (!(FREE_US(2) & 1))
    {
        return;
    }

    switch (FREE_UB(1))
    {
    case 0:
        FREE_UB(4) = FREE_UB(0);
        FREE_UB(5) = 0;
        FREE_UB(6) = 7;

        pP_ptr = &pEm->pSin_parts_ptr[1];
        pEm->Super_matrix.t[0] = pP_ptr->Workm.t[0];
        pEm->Super_matrix.t[2] = pP_ptr->Workm.t[2];

        FREE_UB(1) = 1;

        FREE_US(8) = pEm->Cdir_y;

        FREE_UB(7) = (Rnd() & 0x1F) + 10;

        Kage_work_set(&ENEMY_FREE(pEm)[3], 0, 0x2BC01F4, 0, (VECTOR*)pEm->Super_matrix.t);

    case 1:

        Em10_Jp0.Move_no = FREE_UB(4);
        Em10_Jp0.Move_cnt = FREE_UB(5);
        Em10_Jp0.Hokan_flg = FREE_UB(6);

        Joint_move_p(&Em10_Jp0, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x200));

        FREE_UB(4) = Em10_Jp0.Move_no;
        FREE_UB(5) = Em10_Jp0.Move_cnt;
        FREE_UB(6) = Em10_Jp0.Hokan_flg;

        Spd.vx = 0;
        Spd.vy = FREE_US(8);
        Spd.vz = 0;
        RotMatrix(&Spd, &M);
        Spd.vx = (Rnd() & 7) + 10;
        Spd.vy = 0;
        ApplyMatrixSV(&M, &Spd, &Sv);

        pEm->Super_matrix.t[0] += Sv.vx;
        pEm->Super_matrix.t[2] += Sv.vz;

        if ((SCHAR)FREE_UB(7)-- == 0)
        {
            FREE_UB(1) = 2;
        }

        break;

    case 2:
        FREE_UB(4) = 1;
        FREE_UB(5) = 0;
        FREE_UB(6) = 7;
        FREE_UB(1) = 3;

    case 3:
        Em10_Jp0.Move_no = FREE_UB(4);
        Em10_Jp0.Move_cnt = FREE_UB(5);
        Em10_Jp0.Hokan_flg = FREE_UB(6);

        FREE_UB(1) += Joint_move_p(&Em10_Jp0, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

        FREE_UB(4) = Em10_Jp0.Move_no;
        FREE_UB(5) = Em10_Jp0.Move_cnt;
        FREE_UB(6) = Em10_Jp0.Hokan_flg;

        Spd.vx = 0;
        Spd.vy = FREE_US(8);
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
        pP_ptr->Be_flg |= 0x40;
        FREE_UB(1) = 5;

        FREE_UB(4) = 22;
        FREE_UB(5) = 0;
        FREE_UB(6) = 7;

        FREE_UB(7) = (Rnd() & 0x1F) + 10;

        pKage = (KAGE_WORK*)ENEMY_FREE(pEm)[3];
        *(ULONG*)&pKage->Prim[0].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[0].r0 |= 0xBFBF10;
        *(ULONG*)&pKage->Prim[1].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[1].r0 |= 0xBFBF10;

        if (Rnd() & 1)
        {
            FREE_UB(1) = 8;
            return;
        }

    case 5:
        Em10_Jp0.Move_no = FREE_UB(4);
        Em10_Jp0.Move_cnt = FREE_UB(5);
        Em10_Jp0.Hokan_flg = FREE_UB(6);

        FREE_UB(1) += Joint_move_p(&Em10_Jp0, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

        FREE_UB(4) = Em10_Jp0.Move_no;
        FREE_UB(5) = Em10_Jp0.Move_cnt;
        FREE_UB(6) = Em10_Jp0.Hokan_flg;

        break;

    case 6:
        FREE_UB(7) = (Rnd() & 0x1F) + 60;
        FREE_UB(1) = 7;

        if (!(Rnd() & 0xF))
        {
            FREE_UB(1) = 8;
            return;
        }

    case 7:

        Em10_Jp0.Move_no = FREE_UB(4);
        Em10_Jp0.Move_cnt = 0;
        Em10_Jp0.Hokan_flg = 0;
        Joint_move_p(&Em10_Jp0, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        if ((SCHAR)FREE_UB(7)-- == 0)
        {
            FREE_UB(1) = 5;
        }

        break;

    case 8:

        Em10_Jp0.Move_no = FREE_UB(4);
        Em10_Jp0.Move_cnt = 0;
        Em10_Jp0.Hokan_flg = 0;
        Joint_move_p(&Em10_Jp0, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
    }

    if (FREE_UB(1) < 4)
    {
        ;
        Tmp = pEm->Cdir_y;
        pEm->Cdir_y = FREE_US(8);
        RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
        pEm->Cdir_y = Tmp;
        CompM((MATRIX*)pEm->M, &Em10_Jp0.P0_m, &M);
        *(LONG*)&pEm->Super_matrix.m[0][0] = *(LONG*)&M.m[0][0];
        *(LONG*)&pEm->Super_matrix.m[0][2] = *(LONG*)&M.m[0][2];
        *(LONG*)&pEm->Super_matrix.m[1][1] = *(LONG*)&M.m[1][1];
        *(LONG*)&pEm->Super_matrix.m[2][0] = *(LONG*)&M.m[2][0];
        *(LONG*)&pEm->Super_matrix.m[2][2] = *(LONG*)&M.m[2][2];

        pEm->Super_matrix.t[1] = Em10_Jp0.P0_m.t[1] + FREE_SS(0x1A);
    }

    MulKage((KAGE_WORK*)ENEMY_FREE(pEm)[3], pEm->Ground, FREE_SS(8), (pEm->Be_flg & KAGE_MASK) >> EM_BE_SHADOW_SHIFT);
}

static VOID Em10_Kubigoro(ENEMY_WORK* pEm)
{
    MATRIX M;                        // yaw matrix for the launch velocity, then the per-frame spin

    SVECTOR TMP_SV = { 300, -300, 0 };    // launch velocity, rotated by Cdir_y+0x800 into Old_x/y/z
    register SHORT Ground;           // ground height under the severed head, from Sca_get_ground
    VECTOR Tv0;                       // head position before this frame's move, restored on a wall hit
    register PARTS_W* pP_ptr;         // severed head part (pSin_parts_ptr[8])
    register LONG Tmp;                 // Old_y snapshot, negated/shifted for the ground-bounce dampen

    if (!(FREE_US(2) & 0x180))
    {
        return;
    }

    pP_ptr = &pEm->pSin_parts_ptr[8];

    if (FREE_US(2) & 0x80)
    {
        pEm->Neck_flg = NECK_FLG_DISABLE;
        pP_ptr->Be_flg |= 0x8040;
        FREE_US(2) &= 0xFF7F;
        FREE_US(2) |= 0x100;

        M = GsIDMATRIX;
        RotMatrixY(pEm->Cdir_y + 0x800, &M);
        ApplyMatrixSV(&M, &TMP_SV, (SVECTOR*)&pP_ptr->Old_x);
        pP_ptr->Timer1 = 2;
    }

    M = GsIDMATRIX;
    RotMatrixZ(0x80, &M);
    RotMatrixX(0x40, &M);
    CompM(&pP_ptr->Workm, &M, &pP_ptr->Workm);
    Tv0 = *(VECTOR*)pP_ptr->Workm.t;    // 16-byte copy: one word more than the three-word t[]
    pP_ptr->Workm.t[0] += pP_ptr->Old_x;
    pP_ptr->Workm.t[1] += pP_ptr->Old_y;
    pP_ptr->Workm.t[2] += pP_ptr->Old_z;

    Ground = Sca_get_ground(&Tv0, 100, 0x2000, 1);

    if (Sca_ck_hit((VECTOR*)pP_ptr->Workm.t, 100, 1 << (pP_ptr->Workm.t[1] / -1800), 0x2000))
    {
        *(VECTOR*)pP_ptr->Workm.t = Tv0;
        Ground = Sca_get_ground((VECTOR*)pP_ptr->Workm.t, 100, 0x2000, 1);

        pP_ptr->Old_x = pP_ptr->Old_x * -1;
        pP_ptr->Old_z = pP_ptr->Old_z * -1;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 1000), Rnd() << 4, &pP_ptr->Workm, 0);

        // the head is removed once Timer1 runs out (wall and ground hits both count it down)
        // or when it is still inside a wall
        if ((UCHAR)pP_ptr->Timer1-- == 0)
        {
            FREE_US(2) &= 0xFEFF;
            pP_ptr->Be_flg = 0;
            Esp_kill(5, ESP_TYPE(3, 0), &pP_ptr->Workm);
            return;
        }

        if (Sca_ck_hit((VECTOR*)pP_ptr->Workm.t, 100, 1 << (pP_ptr->Workm.t[1] / -1800), 0x2000))
        {
            FREE_US(2) &= 0xFEFF;
            pP_ptr->Be_flg = 0;
            Esp_kill(5, ESP_TYPE(3, 0), &pP_ptr->Workm);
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
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 1000), Rnd() << 4, &pP_ptr->Workm, 0);

        Snd_se_enem(7, pEm);

        if ((UCHAR)pP_ptr->Timer1-- == 0)
        {
            FREE_US(2) &= 0xFEFF;
            pP_ptr->Be_flg = 0;
            Esp_kill(5, ESP_TYPE(3, 0), &pP_ptr->Workm);
        }
    }
}

static VOID Em10_water(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                  // splash position at the root part
    SVECTOR Sv1;                 // (300,0,0) rotated by pEm->M, then added to Sv for the offset splash position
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

    Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), (Rnd() << 2) + 0xC00), pEm->Cdir_y - (Rnd() << 2), &GsIDMATRIX, &Sv1);

    Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), (Rnd() << 2) + 0xC00), 0x400 + pEm->Cdir_y - (Rnd() << 2), &GsIDMATRIX, &Sv1);

    Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), (Rnd() << 2) + 0xC00), 0x800 + pEm->Cdir_y - (Rnd() << 2), &GsIDMATRIX, &Sv);

    Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), (Rnd() << 2) + 0xC00), 0xC00 + pEm->Cdir_y - (Rnd() << 2), &GsIDMATRIX, &Sv);
}

static VOID Em10_ude_down(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                  // reused: jitter rotation, then an Esp_call spawn offset
    MATRIX M;                    // arm end part relative to the player's root, then the jitter rotation
    register PARTS_W* pP_ptr;    // first part of the torn arm (9 or 12, by FREE_UB(0x25) bit 1)

    pP_ptr = &pEm->pSin_parts_ptr[(FREE_UB(0x25) >> 1) * 3 + 9];

    switch (FREE_UB(0x24))
    {
    case 1:    // the two Free writes are repeated, and the later Be_flg |= 0x80 adds nothing
        *(LONG*)&pP_ptr->Free[0] = 0x30;
        *(LONG*)&pP_ptr->Free[2] = 0x101020;
        *(LONG*)&pP_ptr->Free[0] = 0x30;
        *(LONG*)&pP_ptr->Free[2] = 0x101020;
        pP_ptr->Be_flg |= 0x9280;
        pP_ptr[1].Be_flg |= 0x9200;
        pP_ptr[2].Be_flg |= 0x9200;
        pP_ptr->Be_flg |= 0x80;
        pP_ptr->pSuper = (ULONG*)&G.Player.pSin_parts_ptr->Workm;
        pP_ptr->pOya_parts = (ULONG*)G.Player.pSin_parts_ptr;
        MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP_ptr->Workm, (MATRIX*)pP_ptr->M);
        MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP_ptr[2].Workm, &M);
        FREE_SS(0x28) = M.t[0] >> 1;
        FREE_SS(0x2A) = M.t[1] + 200;
        FREE_SS(0x2C) = M.t[2] >> 1;
        FREE_UB(0x24) = 2;
        FREE_UB(0x23) = 60;
        Snd_se_enem(9, pEm);
        if (SquareRoot0(FREE_SS(0x28) * FREE_SS(0x28) + FREE_SS(0x2C) * FREE_SS(0x2C)) > 800)
        {
            FREE_UB(0x24) = 3;
            break;
        }

    case 2:
        if ((SCHAR)FREE_UB(0x23)-- == 0)    // cast form: decrements by +255 and tests the old byte
        {
            FREE_UB(0x24) = 3;
        }
        MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP_ptr[2].Workm, &M);
        pP_ptr->Pos_x += FREE_SS(0x28) - M.t[0];
        pP_ptr->Pos_y += FREE_SS(0x2A) - M.t[1];
        pP_ptr->Pos_z += FREE_SS(0x2C) - M.t[2];
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = (Rnd() & 0xF) * (1 - ((FREE_UB(0x23) & 1) << 1)) - 8;
        RotMatrix(&Sv, &M);
        MulMatrix((MATRIX*)pP_ptr->M, &M);
        if (!(FREE_UB(0x23) & 3))
        {
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), Rnd() + 0xC18), pEm->Cdir_y, &pP_ptr->Workm, 0);
            Sv.vx = 0;
            Sv.vy = -500;
            Sv.vz = (FREE_UB(0x25) >> 1) * 500 - 250;
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), (Rnd() & 1) | 0xC18), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
        break;

    case 3:
        pP_ptr->Be_flg |= 0x1062;
        pP_ptr->Old_x = pEm->Cdir_y + 0x800;
        pP_ptr->Timer3 = 0;
        pP_ptr->Old_z = 0;
        pP_ptr->Old_y = -20;
        pP_ptr->Timer1 = 30;
        pP_ptr->Old_x2 = 0;
        pP_ptr->Old_y2 = G.Player.Cdir_y + ((~FREE_UB(0x25) & 1) << 11);
        pP_ptr->Old_z2 = -0x400;
        FREE_UB(0x24) = 4;
        break;

    case 0:    case 4:    // jump table has 5 entries (0..4)
        break;
    }
}

