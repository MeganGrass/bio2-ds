/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ESP_R.C
 */

#define EM_SUB_TU_RND_ALT_DECL
#define SND_TU_ALT_DECL

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <STRINGS.H>
#include "ESP_R.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "GAME.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "PLAYER.H"
#include "PL_WEP.H"
#include "PL_WEP2.H"
#include "SCA.H"
#include "SCE_AT.H"
#include "SND.H"
#include "SUB.H"
#include "MATRIX.H"
#include "LIB\DIV_CK.H"
#include "FLAG\FLAG_COMMON.H"
#include "ITEM\ITEM.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_FADE.H"

const ATTACK_WORK Esp_aw_0e = { -200, 0, 100, 50 };    // Esp_0e attack box

VOID Esp_00(VOID)
{
    return;
}

VOID Esp_01(VOID)
{
    SSEQUENCE* pAnm; // step of Anm_cnt; its Time reloads Anm_time

    pESP->Be_flg = pESP->Free3;
    pESP->Tpage |= pESP->Free4;
    pESP->Anm_cnt = pESP->Free0;
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    pESP->Mov_cnt += pESP->Free2;
    *(MSEQUENCE*)pESP = pESP->pMoveseq[pESP->Mov_cnt];
}

VOID Esp_02(VOID)
{
    LONG Anm_off;   // random offset 0..Free5 added to Free0
    UCHAR* pTime;   // Time of the chosen animation step

    pESP->Be_flg = pESP->Free3;
    pESP->Tpage |= pESP->Free4;
    // signed remainder: animation frame from Free0 to Free0 + Free5
    MOD_S(Anm_off, Rnd(), (LONG)pESP->Free5 + 1);
    pESP->Anm_cnt = (UCHAR)(pESP->Free0 + (CHAR)Anm_off);
    pTime = &pESP->pAnmseq[pESP->Anm_cnt].Time;
    pESP->Anm_time = *pTime;
    pESP->Mov_cnt += pESP->Free2;
    *(MSEQUENCE*)pESP = pESP->pMoveseq[pESP->Mov_cnt];
}

VOID Esp_03(VOID)
{
    if (pESP->Free1 != 0)
    {
        pESP->Free1--;
    }
    else
    {
        pESP->Mov_cnt += pESP->Free2;
        *(MSEQUENCE*)pESP = pESP->pMoveseq[pESP->Mov_cnt];
    }
}

VOID Esp_04(VOID)
{
    if (pESP->Free1 != 0)
    {
        pESP->Free1--;
    }
    else
    {
        Esp_01();
    }
}

VOID Esp_05(VOID)
{
    LONG water;    // water height, 0 = no water
    LONG ground;   // ground height
    UCHAR idx;     // routine index: Free0 when the ground height changed, else Free1
    VECTOR tvec;   // copy of Pos
    ESP_WORK* pEsp;

    water = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (water != 0 && water < pESP->Pos_y)
    {
        EspCall3(0x1A, 1, 0, pESP->Mag, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        pEsp = pESP;
        pEsp->Routine1 = ESP_RTN_NONE;
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
        if (pESP->Id == ESP_ID_SPIT)
        {
            EspTable(pESP->Free0);
        }
    }
    else
    {
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
        if (ground < tvec.vy)
        {
            EspTable(pESP->Free0);
        }
        else if (Ground_in_flg != 0)
        {
            idx = (ground != ESP_GROUND_Y(pESP)) ? pESP->Free0 : pESP->Free1;
            EspTable(idx);
        }
        else
        {
            ESP_GROUND_Y(pESP) = ground;
        }
    }
}

VOID Esp_06(VOID)
{
    ESP_WORK* p = pESP;

    if (p->Free0 != 0)
    {
        p->Free0--;
    }
    else
    {
        p->Routine1 = ESP_RTN_NONE;
        p->Routine0 = ESP_RTN_NONE;
        p->Be_flg = ESP_BE_FREE;
    }
}

VOID Esp_07(VOID)
{
    ULONG bits;   // sound code: Free5 in the high half, SE_3D in the low
    VECTOR vec;   // copy of Pos

    pESP->Type += pESP->Free1;
    // Free5 is read before the position copy, shifted after it
    bits = pESP->Free5;
    vec.vx = pESP->Pos_x;
    vec.vy = pESP->Pos_y;
    vec.vz = pESP->Pos_z;
    bits = (bits << SE_NO_SFT) + SE_3D;
    if ((SCHAR)pESP->Padd0 != 0)
    {
        SoundEffect(SE_BANK_ENEMY, 0x1F, SE_3D, &vec);
    }
    else
    {
        Snd_se_stad(bits, &vec);
        Game.Plight_flg = 1;
    }
    Esp_01();
}

VOID Esp_08(VOID)
{
    SSEQUENCE* pAnm; // step of Anm_cnt; its Time reloads Anm_time

    Esp_01();
    pESP->Transx = (USHORT)(pESP->Transx + (Rnd() % 5) * 0x200);
    pESP->Anm_cnt = (UCHAR)(pESP->Anm_cnt + (Rnd() % 2));
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    pESP->Hot_x += (SCHAR)pESP->Free0;
    pESP->Hot_y += (SCHAR)pESP->Free1;
    pESP->Hot_z += (SCHAR)pESP->Free2;
    pESP->Cdir_x = (SHORT)(pESP->Free3 + (Rnd() % 5) * 3);
    pESP->Cdir_y = (SHORT)(pESP->Free4 + (Rnd() % 5) * 3);
}

VOID Esp_09(VOID)
{
    pESP->Transx += 0x100;
    Esp_14();
}

VOID Esp_0a(VOID)
{
    SSEQUENCE* pAnm; // step of Anm_cnt; its Time reloads Anm_time

    pESP->Be_flg = ESP_BE_ACTIVE | ESP_BE_RUN;
    pESP->Anm_cnt = (UCHAR)pESP->Free3;
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    if (pESP->Type != ESP_TYPE(6, 0))
    {
        pESP->Speed_z = (SHORT)((Rnd() % 4) * 5);
        pESP->Speed_y = (SHORT)(pESP->Speed_y + (Rnd() % 3) * -10);
    }
}

VOID Esp_0b(VOID)
{
    Esp_01();
    pESP->Add_x = (CHAR)((LONG)(SCHAR)pESP->Add_x * pESP->Mag / 3000);
    pESP->Add_y = (CHAR)((LONG)(SCHAR)pESP->Add_y * pESP->Mag / 3000);
    pESP->Add_z = (CHAR)((LONG)(SCHAR)pESP->Add_z * pESP->Mag / 3000);
    pESP->Speed_x = (SHORT)((LONG)pESP->Speed_x * pESP->Mag / 3000);
    pESP->Speed_y = (SHORT)((LONG)pESP->Speed_y * pESP->Mag / 3000);
    pESP->Speed_z = (SHORT)((LONG)pESP->Speed_z * pESP->Mag / 3000);
}

VOID Esp_0c(VOID)
{
    ULONG uRet;       // spawned slot, 0xFF = pool full
    ESP_WORK* pNew;   // slot of the copy just spawned
    ESP_WORK* pEsp;

    if (pESP->Free2 != ESP_COPY_ONCE)
    {
        if ((SCHAR)pESP->Padd0 < 10 && pESP->Anm_cnt == pESP->Free0)
        {
            pESP->Padd0++;
            if ((SCHAR)pESP->Padd0 > 5)
            {
                uRet = EspCall3T((ULONG)pESP->Id, (ULONG)pESP->Type, (pESP->Mag * 800) / 1000, pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
            }
            else
            {
                uRet = EspCall3T((ULONG)pESP->Id, (ULONG)pESP->Type, pESP->Mag, pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
            }
            if (uRet < 0xFF)
            {
                pNew = &Esp[uRet];
                pNew->Id2 = pESP->Id2;
                pNew->Padd0 = pESP->Padd0;
            }
        }
        pEsp = pESP;
        if (pEsp->Anm_cnt > 0x12)
        {
            pEsp->Add_y = 0;
            pEsp->Mag = (USHORT)((pEsp->Mag * 0x3D4) / 1000);
        }
        if (pESP->Anm_cnt > 0x14)
        {
            pESP->Speed_y = 0;
        }
    }
    else
    {
        if (pESP->Anm_cnt == pESP->Free0)
        {
            uRet = EspCall3T((ULONG)pESP->Id, (ULONG)pESP->Type, pESP->Mag, pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
            if (uRet < 0xFF)
            {
                pNew = &Esp[uRet];
                pNew->Id2 = pESP->Id2;
                pNew->Padd0 = pESP->Padd0;
            }
        }
    }
}

VOID Esp_0d(VOID)
{
    pESP->Be_flg = ESP_BE_SPAWN;
    pESP->Routine0 = ESP_RTN_NONE;
}

VOID Esp_0e(VOID)
{
    SVECTOR svec;       // spark spawn position (Hot_*); per spark y += 0x1B0 and x -= step_x
    VECTOR tvec;        // effect position, then absolute offsets to the target
    ATTACK_WORK Aw;     // attack box copy
    ENEMY_WORK* pHit;   // enemy pointer held in PL_Hit_em(&G.Player); the sparks aim at it
    ESP_WORK* pEsp;     // spark slot just spawned
    ESP_WORK* pDone;
    LONG dist;          // distance from the effect to the target
    ULONG extra_z;      // height difference to the target / 5, added to the spark Cdir_z
    LONG dir;           // direction from the effect to the target relative to DirY
    SHORT cdir_z;       // random Cdir_z base for the spark
    ULONG count;        // sparks left to spawn (dist / 0x1B0, at least 1)
    ULONG step_x;       // per-spark x step: target y - Pos_y divided by count as unsigned, even when negative
    ULONG bRet;         // spawned slot, 0xFF = pool full

    Aw = Esp_aw_0e;
    switch (pESP->Free0)
    {
    case ESP_FLASH_START:
        pESP->Be_flg = pESP->Free3;
        Game.Plight_flg = 1;
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        SoundEffect(SE_BANK_ARMS, 0x10, SE_3D, &tvec);
        pHit = PL_Hit_em(&G.Player);
        Pos_em_at_ck((VECTOR*)&pHit->Atd[0], pESP->DirY, &Aw, 0x30000 | ITEM_14);
        extra_z = 0;
        if (pHit->Atd[0].Y > tvec.vy)
        {
            extra_z = (pHit->Atd[0].Y - tvec.vy) / 5;
        }
        else if (tvec.vy > pHit->Atd[0].Y)
        {
            extra_z = (tvec.vy - pHit->Atd[0].Y) / 5;
        }
        tvec.vx = __builtin_abs(pHit->Atd[0].X - pESP->Pos_x);
        tvec.vy = __builtin_abs(pHit->Atd[0].Y - pESP->Pos_y);
        tvec.vz = __builtin_abs(pHit->Atd[0].Z - pESP->Pos_z);
        dist = SquareRoot0(tvec.vy * tvec.vy + SquareRoot0(tvec.vx * tvec.vx + tvec.vz * tvec.vz) * SquareRoot0(tvec.vx * tvec.vx + tvec.vz * tvec.vz));
        dir = Snd_se_dir_ck(pESP->Pos_x, pESP->Pos_z, pHit->Atd[0].X, pHit->Atd[0].Z) - pESP->DirY;
        count = (ULONG)dist / 0x1B0;
        svec.vx = pESP->Hot_x;
        svec.vy = pESP->Hot_y;
        svec.vz = pESP->Hot_z;
        if (count == 0)
        {
            count = 1;
        }
        DIV_U(step_x, (ULONG)(pHit->Atd[0].Y - pESP->Pos_y), count);
        do
        {
            count--;
            bRet = EspCall3(0x06, 1, 0, 0x2600, (SHORT)dir, (MATRIX*)pESP->m, &svec);
            if (bRet < 0xFF)
            {
                pEsp = &Esp[bRet];
                pEsp->Cdir_x = (SHORT)((Rnd() % 30) * 10 - 150);
                pEsp->Cdir_y = (SHORT)((Rnd() % 50) * 40 - 1000);
                cdir_z = (Rnd() % 20) * 30 + 0x338;
                pEsp->Cdir_z = (Rnd() & 2) ? (SHORT)(cdir_z + (extra_z + ANGLE_180)) : (SHORT)(cdir_z + extra_z);
            }
            else
            {
                count = 0;
            }
            svec.vy += 0x1B0;
            svec.vx -= (SHORT)step_x;
        } while (count != 0);
        FadeSet(0, FADE_BLEND_ADD, 0, FADE_MASK_RGB, 1);
        FadeAdjust(0, 0x2000, 128, 128, 128, NULL);
        break;
    case ESP_FLASH_STEP1:
        FadeAdjust(0, 0x1800, 128, 128, 128, NULL);
        break;
    case ESP_FLASH_STEP2:
        FadeAdjust(0, 0x1600, 128, 128, 128, NULL);
        break;
    case ESP_FLASH_OFF:
        Fade_off(0);
        goto next;
    case ESP_FLASH_RESTART:
        FadeSet(0, FADE_BLEND_ADD, 0, FADE_MASK_RGB, 1);
        FadeAdjust(0, 0x1400, 128, 128, 128, NULL);
        break;
    case ESP_FLASH_STEP5:
        FadeAdjust(0, 0x1200, 128, 128, 128, NULL);
        break;
    case ESP_FLASH_END:
        Fade_off(0);
        pDone = pESP;
        pDone->Routine1 = ESP_RTN_NONE;
        pDone->Routine0 = ESP_RTN_NONE;
        pDone->Be_flg = ESP_BE_FREE;
    case ESP_FLASH_DONE:
    default:
        goto next;
    }
next:
    pESP->Free0++;
}

const ATTACK_WORK Esp_aw_0f = { -1400, 0, 350, 250 };    // Esp_0f attack box

VOID Esp_0f(VOID)
{
    VECTOR tvec;      // copy of Pos
    ATTACK_WORK Aw;   // attack box copy
    LONG ground;      // water height first, then the ground height under the effect
    LONG attack;      // sum of the two Pos_em_at_ck results

    Aw = Esp_aw_0f;
    ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (ground != 0 && ground < pESP->Pos_y)
    {
        pESP->Pos_y += 500;
        EspCall3(0x1A, 5, 0, 0x1C00, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);

        EspTable(pESP->Free0 + (SCHAR)pESP->Padd0);
        return;
    }
    pESP->Free2--;
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
    ESP_GROUND_Y(pESP) = ground - 10;
    tvec.vy += 1000;
    attack = Pos_em_at_ck(&tvec, pESP->DirY, &Aw, (LONG)(SCHAR)pESP->Padd0 + (0x30000 | ITEM_09));
    tvec.vy -= 2000;
    attack += Pos_em_at_ck(&tvec, pESP->DirY, &Aw, (LONG)(SCHAR)pESP->Padd0 + (0x30000 | ITEM_09));
    if (attack != 0 || pESP->Free2 == 0)
    {
        pESP->Be_flg |= ESP_BE_HIT;
        G.Wep_hit_pos.vx = pESP->Pos_x;
        G.Wep_hit_pos.vy = pESP->Pos_y;
        G.Wep_hit_pos.vz = pESP->Pos_z;
        EspTable(pESP->Free0 + (SCHAR)pESP->Padd0);
        return;
    }
    if (Ground_in_flg == 0)
    {
        return;
    }
    // two velocity steps around the position update
    pESP->Speed_x -= (SCHAR)pESP->Add_x;
    pESP->Speed_y -= (SCHAR)pESP->Add_y;
    pESP->Speed_z -= (SCHAR)pESP->Add_z;
    pESP->Mov_x -= pESP->Speed_x;
    pESP->Mov_y -= pESP->Speed_y;
    pESP->Mov_z -= pESP->Speed_z;
    pESP->Speed_x -= (SCHAR)pESP->Add_x;
    pESP->Speed_y -= (SCHAR)pESP->Add_y;
    pESP->Speed_z -= (SCHAR)pESP->Add_z;
    pESP->Mov_x -= pESP->Speed_x / 3;
    pESP->Mov_y -= pESP->Speed_y / 3;
    pESP->Mov_z -= pESP->Speed_z / 3;
    Esp_pos_matrix();
    EspTable(pESP->Free1 + (SCHAR)pESP->Padd0);
}

VOID Esp_10(VOID)
{
    VECTOR tvec;   // copy of Pos
    LONG ground;   // ground height under the effect, stored as ESP_GROUND_Y

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
    ESP_GROUND_Y(pESP) = ground;
    pESP->Routine0 = pESP->Free2;
    pESP->Routine1 = ESP_RTN_05;
}

VOID Esp_11(VOID)
{
    volatile INT Rsv[6];   // unused; reserves stack frame space
    SSEQUENCE* pAnm;       // step of Anm_cnt; its Time reloads Anm_time
    LONG r;                // random draw for the Free2 timer (10..12)

    pESP->Padd0 = (CHAR)(G.Player.Type - ITEM_09);
    pESP->Routine0 = ESP_RTN_16;
    pESP->Routine1 = ESP_RTN_0F;
    pESP->Be_flg = ESP_BE_SPAWN | ESP_BE_SEMI | ESP_BE_LOCAL;
    pESP->Tpage |= 0x20;
    pESP->Anm_cnt = 0x12;
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    if ((G.Player.Type & PL_TYPE_WEP_ID_MASK) == ITEM_09)
    {
        r = Rnd();
        pESP->Free2 = (UCHAR)(r % 3 + 10);
    }
    else
    {
        pESP->Free2 = 15;
    }
    Esp_0f();
}

VOID Esp_12(VOID)
{
    pESP->Transx += 0x100;
}

VOID Esp_13(VOID)
{
    ESP_WORK* pEsp;
    SHORT padd1; // Padd1 before the decrement

    if (pESP->Padd2 != 0)
    {
        if (pESP->Free5 > 0xF && pESP->Transx > ONE)
        {
            Esp_28();
        }
        pESP->Free5++;
    }
    pEsp = pESP;
    switch ((SCHAR)pEsp->Padd0)
    {
    case 0:
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
        break;
    case 1:
        if (pEsp->Padd1 != 0)
        {
            padd1 = pEsp->Padd1;
            pEsp->Padd1 = padd1 - 1;
            pEsp->Transx = (LONG)pEsp->Transx * 0x3DE / 1000;
            pEsp->Transy = (LONG)pEsp->Transy * 0x3D4 / 1000;
        }
        else
        {
            pEsp->Padd0 = 0;
        }
        break;
    case 2:
        if (pEsp->Padd1 != 0)
        {
            padd1 = pEsp->Padd1;
            pEsp->Padd1 = padd1 - 1;
            pEsp->Transx = (LONG)pEsp->Transx * 0x3F1 / 1000;
            pEsp->Transy = (LONG)pEsp->Transy * 0x3EA / 1000;
        }
        else
        {
            pEsp->Padd0 = 1;
            pESP->Padd1 = Rnd() % 11 + 0x5A;
        }
        break;
    case 3:
        if (pEsp->Padd1 != 0)
        {
            padd1 = pEsp->Padd1;
            pEsp->Padd1 = padd1 - 1;
        }
        else
        {
            pEsp->Padd0 = 2;
            pESP->Padd1 = Rnd() % 8 + 0x1E;
        }
        break;
    }
}

VOID Esp_14(VOID)
{
    VECTOR tvec; // copy of Pos

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
    if (Ground_in_flg != 0)
    {
        ESP_WORK* pEsp = pESP; // loads pESP once for both stores

        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
    }
}

VOID Esp_15(VOID)
{
    if (pESP->Free0 != 0)
    {
        if ((pESP->Free0 & 1) == 0 && (pESP->Pos_x + pESP->Pos_y + pESP->Pos_z) != 0)
        {
            EspCall3(0x03, 1, 1, (ULONG)pESP->Mag + 0xB00, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        }
        pESP->Free0--;
    }
}

VOID Esp_16(VOID)
{
    // Mag is widened to LONG before the 150 / 100 scale
    EspCall3(0x03, 3, 1, ((LONG)pESP->Mag * 150) / 100, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
}

VOID Esp_17(VOID)
{
    EspCall3(0x03, 2, 1, 0x1800, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
}

const ATTACK_WORK Esp_aw_18 = { -800, 0, 400, 200 };    // Esp_18 attack box

VOID Esp_18(VOID)
{
    VECTOR tvec;      // copy of Pos
    ATTACK_WORK Aw;   // attack box copy
    ULONG hit;        // Pos_em_at_ck result (nonzero = an enemy was struck)
    ESP_WORK* pEsp;
    ESP_WORK* pEsp2;

    Aw = Esp_aw_18;
    pEsp = pESP;
    if (pEsp->Pos_x > 32000 || pEsp->Pos_z > 32000)
    {
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
    }
    pEsp2 = pESP;
    if (pEsp2->Pos_x < -32000 || pEsp2->Pos_z < -32000)
    {
        pEsp2->Routine0 = ESP_RTN_NONE;
        pEsp2->Be_flg = ESP_BE_FREE;
    }
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    // a slot cleared by the bounds checks above still goes through the tests below
    hit = Pos_em_at_ck(&tvec, pESP->DirY, &Aw, 0x30000 | ITEM_17);
    if (hit != 0)
    {
        G.Wep_hit_pos.vx = pESP->Pos_x;
        G.Wep_hit_pos.vy = pESP->Pos_y;
        G.Wep_hit_pos.vz = pESP->Pos_z;
        EspTable(pESP->Free0);
    }
    else
    {
        tvec.vy = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
        ESP_GROUND_Y(pESP) = tvec.vy - 10;
        hit = Pos_em_at_ck(&tvec, pESP->DirY, &Aw, 0x20000 | ITEM_17);
        if (hit != 0)
        {
            EspTable(pESP->Free0);
        }
        else
        {
            if (Ground_in_flg == 0)
            {
                return;
            }
            // two velocity steps around the position update
            pESP->Speed_x -= (SCHAR)pESP->Add_x;
            pESP->Speed_y -= (SCHAR)pESP->Add_y;
            pESP->Speed_z -= (SCHAR)pESP->Add_z;
            pESP->Mov_x -= pESP->Speed_x;
            pESP->Mov_y -= pESP->Speed_y;
            pESP->Mov_z -= pESP->Speed_z;
            pESP->Speed_x -= (SCHAR)pESP->Add_x;
            pESP->Speed_y -= (SCHAR)pESP->Add_y;
            pESP->Speed_z -= (SCHAR)pESP->Add_z;
            pESP->Mov_x -= pESP->Speed_x / 3;
            pESP->Mov_y -= pESP->Speed_y / 3;
            pESP->Mov_z -= pESP->Speed_z / 3;
            Esp_pos_matrix();
            EspTable(pESP->Free1);
        }
    }
}

VOID Esp_19(VOID)
{
    ESP_WORK* pE;
    LONG water; // water height, 0 = no water

    water = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (water != 0)
    {
        pE = pESP;
        if (water < pE->Pos_y)
        {
            pE->Routine0 = ESP_RTN_NONE;
            pE->Be_flg = ESP_BE_FREE;
        }
    }
}

VOID Esp_1a(VOID)
{
    pESP->Transx = (USHORT)(pESP->Transx + pESP->Free3);
    pESP->Transy = (USHORT)(pESP->Transy + pESP->Free4);
}

VOID Esp_1b(VOID)
{
    VECTOR tvec;       // copy of Pos
    LONG ground;       // ground height
    SSEQUENCE* pAnm;   // step of Anm_cnt; its Time reloads Anm_time
    ESP_WORK* pEsp;
    ESP_WORK* pEsp2;

    pEsp = pESP;
    pEsp->Be_flg = ESP_BE_SPAWN | ESP_BE_SEMI;
    pEsp->Tpage |= 0x20;
    pESP->Anm_cnt = (UCHAR)(Rnd() % 3);
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
    pEsp2 = pESP;
    ESP_GROUND_Y(pEsp2) = ground;
    pEsp2->Routine0 = ESP_RTN_3A;
    pESP->Routine1 = ESP_RTN_1C;
    pESP->Padd0 = 2;
    pESP->Padd1 = (SHORT)(Rnd() % 3 + 8);
}

VOID Esp_1c(VOID)
{
    VECTOR tvec;   // copy of Pos
    LONG ground;   // water height first, then the ground height
    UCHAR idx;     // routine index: Free0 when the ground height changed, else Free1
    ESP_WORK* pEsp;

    ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (ground != 0 && ground < pESP->Pos_y)
    {
        pEsp = pESP;
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
    }
    pEsp = pESP;
    if (pEsp->Speed_x < 0)
    {
        pEsp->Add_x = 0;
        pEsp->Speed_x = 0;
    }
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y - 900;
    tvec.vz = pESP->Pos_z;
    ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
    tvec.vy += 900;
    if (ground < tvec.vy)
    {
        EspTable(pESP->Free0);
    }
    else
    {
        if (Ground_in_flg != 0)
        {
            idx = (ground != ESP_GROUND_Y(pESP)) ? pESP->Free0 : pESP->Free1;
            EspTable(idx);
        }
        ESP_GROUND_Y(pESP) = ground;
    }
}

VOID Esp_1d(VOID)
{
    VECTOR tvec;   // copy of Pos
    UCHAR bRet;    // spawned slot, 0xFF = pool full

    if (pESP->Speed_x < 1)
    {
        ESP_WORK* pW = pESP;

        pW->Add_x = 0;
        pW->Speed_x = 0;
    }
    else if (pESP->Speed_x > 0x3C && pESP->Free0 % 0xF == 0)
    {
        // Mag is widened to LONG before the << 2 / 5 scale
        bRet = EspCall3(0x05, 4, 0, ((LONG)pESP->Mag << 2) / 5, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        if (bRet < 0xFF)
        {
            Esp[bRet].Padd2 = 1;
        }
    }
    pESP->Free0++;
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y - 100;
    tvec.vz = pESP->Pos_z;
    Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
    if (Ground_in_flg != 0)
    {
        EspTable(pESP->Free1);
    }
}

VOID Esp_1e(VOID)
{
    Esp_02();
    if (pESP->Type == ESP_TYPE(4, 0))
    {
        pESP->Padd0 = 2;
        pESP->Padd1 = (SHORT)(Rnd() % 8 + 2);
    }
    else
    {
        pESP->Padd0 = 3;
        pESP->Padd1 = (SHORT)((Rnd() % 6) * 50 + 700);
    }
}

VOID Esp_1f(VOID)
{
    UCHAR bRet; // spawned slot, 0xFF = pool full

    if (pESP->Padd1 >= 4)
    {
        if ((SCHAR)pESP->Padd0 != 0)
        {
            if ((SCHAR)pESP->Padd0 < 3)
            {
                bRet = EspCall3(0x0A, 0, 0, pESP->Mag, pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
                if (bRet < 0xFF)
                {
                    Esp[bRet].Padd0 = pESP->Padd0 + 1;
                }
            }
        }
        else
        {
            bRet = EspCall3(0x0A, 0, 0, pESP->Mag, pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
            if (bRet < 0xFF)
            {
                Esp[bRet].Padd0 = 1;
                Esp[bRet].Padd1 = 1;
            }
        }
        Esp_10();
        pESP->Routine1 = ESP_RTN_35;
    }
    else
    {
        pESP->Padd1++;
    }
}

VOID Esp_20(VOID)
{
    VECTOR tvec;        // copy of Pos
    ENEMY_WORK* pAem;   // player or sub-player hit, 0 = none
    USHORT tx;          // Transx as USHORT
    USHORT ty;          // Transy as USHORT
    LONG iy;            // ty widened to LONG for the signed divide

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    pAem = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 800, 0x14);
    if (pAem != 0)
    {
        if (pAem->Id < PLD_COUNT)
        {
            if ((pESP->Type & ESP_TYPE_POISON) != 0)
            {
                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                G.Player.Poison_timer = 0x1518;
                G.Player.Poison_down = 0x1E;
            }
            Pad_vib_set0(8, 0);
            Pad_vib_fade_set(14, 180, 60, 0);
        }
        else if ((pESP->Type & ESP_TYPE_POISON) != 0)
        {
            G.SaveData.Spl_poison |= 1;
        }
        EspTable(pESP->Free0);
    }
    else
    {
        if ((SCHAR)pESP->Padd0 < 0x14)
        {
            tx = pESP->Transx;
            pESP->Transx = tx + (LONG)tx * 0x26 / 1000;
            pESP->Padd0++;
        }
        else
        {
            pESP->Transx = pESP->Transx;
        }
        ty = pESP->Transy;
        iy = ty;
        pESP->Transy = ty + iy / 200;
    }
}

VOID Esp_21(VOID)
{
    SSEQUENCE* pAnm; // step of Anm_cnt; its Time reloads Anm_time
    ESP_WORK* pEsp;

    if (pESP->Free1 != 0)
    {
        pESP->Free1--;
        pEsp = pESP;
        if (pEsp->Anm_cnt == 0x12)
        {
            pEsp->Anm_cnt = 0x0B;
            pEsp->Be_flg = ESP_BE_ACTIVE;
            pAnm = pESP->pAnmseq + pESP->Anm_cnt;
            pESP->Anm_time = pAnm->Time;
        }
    }
    else
    {
        pESP->Be_flg = ESP_BE_SPAWN | ESP_BE_SEMI | ESP_BE_FOLLOW;
        pESP->Free1 = (UCHAR)(Rnd() % 30 + 60);
    }
}

VOID Esp_22(VOID)
{
    LONG spd;     // new random upward speed of the bounce
    LONG padd1;   // Padd1 as a signed value, negated after the bounce

    if (pESP->Free3 != ESP_BOUNCE_WAIT)
    {
        if (pESP->Speed_y < pESP->Padd2)
        {
            pESP->Speed_x = (SHORT)((SCHAR)pESP->Padd1 * (Rnd() % 70 + 50));
            pESP->Speed_z = (SHORT)((SCHAR)pESP->Padd1 * (Rnd() % 50));
            spd = Rnd() % 20 + 40;
            pESP->Free3 = ESP_BOUNCE_WAIT;
            pESP->Speed_y = (SHORT)spd;
            padd1 = (SCHAR)pESP->Padd1;
            pESP->Padd1 = (SCHAR)(-padd1);
            pESP->Padd2 = (SHORT)(((SHORT)spd * -3) / 10);
        }
    }
    else if (pESP->Speed_y < 1)
    {
        pESP->Free3 = ESP_BOUNCE_ARMED;
    }
}

VOID Esp_23(VOID)
{
    pESP->Be_flg = pESP->Routine0 = ESP_BE_FREE;   // the same 0 is ESP_RTN_NONE for Routine0
}

VOID Esp_24(VOID)
{
    LONG spd;     // new random upward speed of the bounce
    LONG padd1;   // Padd1 as a signed value, negated after the bounce

    pESP->Speed_x = (SHORT)((SCHAR)pESP->Padd1 * (Rnd() % 70 + 50));
    pESP->Speed_z = (SHORT)((SCHAR)pESP->Padd1 * (Rnd() % 50));
    spd = Rnd() % 20 + 40;
    pESP->Speed_y = (SHORT)spd;
    padd1 = (SCHAR)pESP->Padd1;
    pESP->Padd1 = (SCHAR)(-padd1);
    *(ULONG*)&pESP->Pos_x = *(ULONG*)&pESP->Old_x;
    pESP->Pos_z = pESP->Old_z;
    pESP->Padd2 = (SHORT)(((SHORT)spd * -3) / 10);
}

VOID Esp_25(VOID)
{
    SSEQUENCE* pAnm; // step of Anm_cnt; its Time reloads Anm_time

    ESP_RTN_WORD(pESP) = ESP_RTN_NONE;
    {
        ESP_WORK* pEsp = pESP;

        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK* pEsp = pESP;

        pEsp->Anm_cnt = 6;
        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
    }
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    pESP->Be_flg &= ESP_BE_DRAW | ESP_BE_ANIM;
}

VOID Esp_26(VOID)
{
    pESP->Free1 = (pESP->Speed_x = (pESP->Add_x = 0));   // Free1 = 0 is ESP_RTN_NONE
}

VOID Esp_27(VOID)
{
    pESP->Routine0 = ESP_RTN_54;
    pESP->Routine1 = ESP_RTN_NONE;
    EspCall3(0x14, 0, 0, (ULONG)pESP->Mag, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
}

const ATTACK_WORK Esp_aw_28 = { -600, 0, 300, 150 };    // Esp_28 attack box

VOID Esp_28(VOID)
{
    VECTOR tvec;      // copy of Pos
    ATTACK_WORK Aw;   // attack box copy

    Aw = Esp_aw_28;
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y - 100;
    tvec.vz = pESP->Pos_z;
    if (Pos_em_at_ck(&tvec, pESP->DirY, &Aw, 0x20020000 | ITEM_10) != 0)
    {
        Esp_32();
    }
}

VOID Esp_29(VOID)
{
    // directions are 0..4080 in steps of 16: Rnd() << 4
    EspCall3T(0x09, (ULONG)pESP->Free0, 0x800, (SHORT)(Rnd() << 4), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    EspCall3T(0x09, (ULONG)pESP->Free0 + ESP_TYPE(1, 0), ONE, (SHORT)(Rnd() << 4), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    EspCall3T(0x09, (ULONG)pESP->Free0 + ESP_TYPE(2, 0), 0xC00, (SHORT)(Rnd() << 4), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    pESP->Routine0 = ESP_RTN_2A;
}

VOID Esp_2a(VOID)
{
    EspCall3T(0x09, (ULONG)pESP->Free0 + ESP_TYPE(3, 0), 0xC00, (SHORT)(Rnd() << 4), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    EspCall3T(0x09, (ULONG)pESP->Free0 + ESP_TYPE(4, 0), 0xA00, (SHORT)(Rnd() << 4), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    pESP->Routine0 = ESP_RTN_NONE;
}

VOID Esp_2b(VOID)
{
    SSEQUENCE* pAnm; // step of Anm_cnt; its Time reloads Anm_time

    pESP->Routine0 = ESP_RTN_NONE;
    pESP->Routine1 = ESP_RTN_NONE;
    pESP->Pos_y = (SHORT)ESP_GROUND_Y(pESP);
    pESP->Anm_cnt = 0x1E;
    pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
    pESP->Anm_time = pAnm->Time;
    pESP->Be_flg &= ~ESP_BE_MOVE;
}

VOID Esp_2c(VOID)
{
    VECTOR vec;   // copy of Pos
    ULONG code;   // sound code: Free3 in the high half, SE_3D in the low

    pESP->Free0 = ESP_RTN_23;
    pESP->Speed_x = (SHORT)((pESP->Speed_x * 0x3C) / 100);
    pESP->Speed_y = (SHORT)((pESP->Speed_y * -0x28) / 100);
    pESP->Speed_z = (SHORT)((Rnd() % 4) * 3);
    code = ((ULONG)pESP->Free3 << SE_NO_SFT) | SE_3D;
    vec.vx = pESP->Pos_x;
    vec.vy = pESP->Pos_y;
    vec.vz = pESP->Pos_z;
    Snd_se_stad(code, &vec);
}

VOID Esp_2d(VOID)
{
    VECTOR vec;   // copy of Pos
    ULONG code;   // sound code: Free3 in the high half, SE_3D in the low
    LONG spd;     // Speed_x before it is negated

    pESP->Free1 = ESP_RTN_23;
    spd = pESP->Speed_x;
    pESP->Speed_x = -spd;
    pESP->Speed_z = (SHORT)((Rnd() % 4) * 3);
    code = ((ULONG)pESP->Free3 << SE_NO_SFT) | SE_3D;
    vec.vx = pESP->Pos_x;
    vec.vy = pESP->Pos_y;
    vec.vz = pESP->Pos_z;
    Snd_se_stad(code, &vec);
}

VOID Esp_2e(VOID)
{
    ESP_WORK* pEsp;

    pEsp = pESP;
    pEsp->Add_y = 0;
    pEsp->Free0 = ESP_RTN_NONE;
    pEsp->Speed_y = 0;
    pESP->Routine0 = ESP_RTN_13;
    pESP->Routine1 = ESP_RTN_1D;
    pESP->Speed_x = 0xB4;
    pESP->Add_x = (CHAR)(-10 - (Rnd() % 11));
    pESP->Padd1 = (SHORT)((Rnd() % 8) + 0x26);
    // clears Free3 bit 0 (ESP_BOUNCE_WAIT for Esp_22)
    pESP->Free3 &= 0xFFFE;
}

// Esp_2f attack boxes, copied to the stack because Pos_em_at_ck changes them; only [0] is used
const ATTACK_WORK Esp_aw_2f[2] =
{
    { -2000, 0, 1000, 500 },   // 0 //
    { -1000, 0, 500, 250 }     // 1 //
};

VOID Esp_2f(VOID)
{
    VECTOR tvec;           // copy of Pos for the sound and attack tests
    LONG type_raw;         // (Type - ESP_TYPE(4, 1)) * 0xA00, the per-type offset of the spawn codes
    ESP_WORK* pEsp;
    ULONG type_off;        // type_raw masked to 16 bits
    ULONG call_base;       // type_off + 0x1700, base of the first and third spawn codes
    ATTACK_WORK_PAIR Aw;   // both boxes, copied to the stack

    Aw = *(ATTACK_WORK_PAIR*)Esp_aw_2f;
    switch (pESP->Free3)
    {
    case ESP_STEP_START:
        type_raw = (LONG)(pESP->Type - ESP_TYPE(4, 1)) * 0xA00;
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        pESP->Be_flg = ESP_BE_ACTIVE | ESP_BE_LOCAL;
        pESP->Routine0 = ESP_RTN_NONE;
        pESP->Routine1 = ESP_RTN_2F;
        if (pESP->Type == ESP_TYPE(4, 1))
        {
            SoundEffect(SE_BANK_ARMS, 0x11, SE_3D, &tvec);
            Pos_em_at_ck(&tvec, pESP->DirY, &Aw.Tbl[pESP->Type - ESP_TYPE(4, 1)], 0x10020000 | ITEM_09);
            tvec.vy += 900;
            Pos_em_at_ck(&tvec, pESP->DirY, &Aw.Tbl[pESP->Type - ESP_TYPE(4, 1)], 0x10020000 | ITEM_09);
        }
        else
        {
            SoundEffect(SE_BANK_ARMS, 0x14, SE_3D, &tvec);
        }
        if (pESP->Free2 == ESP_BLAST_RAISED)
        {
            pESP->Pos_y += -0x1D6;
        }
        type_off = (ULONG)type_raw & 0xFFFF;
        call_base = type_off + 0x1700;
        EspCall3(0x03, 7, 3, call_base, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        EspCall3(0x04, 4, 1, type_off + 0x1F00, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        EspCall3(0x04, 5, 3, call_base, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        pESP->Free3 = ESP_STEP_1;
        break;
    case ESP_STEP_1:
        pESP->Free3 = ESP_STEP_2;
        break;
    case ESP_STEP_2:
        pESP->Free3 = ESP_STEP_3;
        break;
    case ESP_STEP_3:
        pESP->Free3 = ESP_STEP_END;
        break;
    case ESP_STEP_END:
        if (pESP->Free2 == ESP_BLAST_RAISED)
        {
            pESP->Pos_y += -600;
        }
        EspCall3(0x04, 5, 2, 0x2700, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        pEsp = pESP;
        pEsp->Routine1 = ESP_RTN_NONE;
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
        break;
    }
}

// Esp_30/Esp_31 attack boxes
const ATTACK_WORK Esp_aw_30[2] =
{
    { -1200, 0, 600, 300 },   // 0 //
    { -600, 0, 300, 150 }     // 1 //
};

VOID Esp_30(VOID)
{
    VECTOR tvec;           // saved t[] translation, written back at the end after its y is adjusted
    ATTACK_WORK_PAIR Aw;   // both boxes, copied to the stack
    ESP_WORK* pEsp;

    Aw = *(ATTACK_WORK_PAIR*)Esp_aw_30;
    pEsp = pESP;
    switch (pEsp->Free3)
    {
    case ESP_STEP_START:
        // t[] is saved in tvec and written back at the end. the vy adjustments below change this saved copy,
        // not the position passed to Pos_em_at_ck
        tvec.vx = pEsp->t[0];
        tvec.vy = pEsp->t[1];
        tvec.vz = pEsp->t[2];
        pEsp->t[0] = pEsp->Pos_x;
        pEsp->t[1] = pEsp->Pos_y;
        pEsp->t[2] = pEsp->Pos_z;
        pEsp->Free3 = ESP_STEP_1;
        pEsp->Be_flg = ESP_BE_ACTIVE;
        pEsp->Routine0 = ESP_RTN_NONE;
        pESP->Routine1 = ESP_RTN_30;
        SoundEffect(SE_BANK_ARMS, 0x12, SE_3D, (VECTOR*)pESP->t);
        if ((pESP->Be_flg & ESP_BE_HIT) == 0)
        {
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &Aw.Tbl[0], 0x20000 | ITEM_10);
            tvec.vy += 1800;
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &Aw.Tbl[0], 0x20000 | ITEM_10);
            tvec.vy += 1800;
            EspCall3(0x04, 4, 1, 0x2800, 0, (MATRIX*)pESP->m, NULL);
            EspCall3(0x04, 5, 3, 0x2700, 0, (MATRIX*)pESP->m, NULL);

            {
                UCHAR ret; // spawned slot, 0xFF = pool full

                ret = EspCall3(0x05, 5, 0, ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00, (SHORT)(pESP->DirY + Rnd() % 40), (MATRIX*)pESP->m, NULL);
                if (ret < 0xFF)
                {
                    Esp[ret].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[ret].Add_y += (CHAR)(Rnd() % 8);
                    Esp[ret].Padd2 = 1;
                }
            }
            {
                UCHAR ret; // spawned slot, 0xFF = pool full

                ret = EspCall3(0x05, 5, 0, ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00, (SHORT)(pESP->DirY + Rnd() % 80 + 400), (MATRIX*)pESP->m, NULL);
                if (ret < 0xFF)
                {
                    Esp[ret].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[ret].Add_y += (CHAR)(Rnd() % 8);
                    Esp[ret].Padd2 = 1;
                }
            }
            {
                UCHAR ret; // spawned slot, 0xFF = pool full

                ret = EspCall3(0x05, 5, 0, ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00, (SHORT)(pESP->DirY + Rnd() % 80 - 400), (MATRIX*)pESP->m, NULL);
                if (ret < 0xFF)
                {
                    Esp[ret].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[ret].Add_y += (CHAR)(Rnd() % 8);
                    Esp[ret].Padd2 = 1;
                }
            }
        }
        else
        {
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &Aw.Tbl[1], 0x20000 | ITEM_10);
            tvec.vy -= 1800;
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &Aw.Tbl[1], 0x20000 | ITEM_10);
            tvec.vy += 1800;
            EspCall3(0x04, 4, 1, 0x2800, 0, (MATRIX*)pESP->m, NULL);
            EspCall3(0x04, 5, 3, 0x2700, 0, (MATRIX*)pESP->m, NULL);
        }
        pESP->t[0] = tvec.vx;
        pESP->t[1] = tvec.vy;
        pESP->t[2] = tvec.vz;
        break;
    case ESP_STEP_1:
        pEsp->Routine1 = ESP_RTN_NONE;
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
        break;
    }
}

VOID Esp_31(VOID)
{
    VECTOR tvec;           // copy of Pos for the sound and attack tests
    ATTACK_WORK_PAIR Aw;   // both boxes, copied to the stack

    Aw = *(ATTACK_WORK_PAIR*)Esp_aw_30;
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    switch (pESP->Free3)
    {
    case ESP_STEP_START:
        pESP->Free3 = ESP_STEP_1;
        pESP->Be_flg = ESP_BE_ACTIVE | ESP_BE_LOCAL | ESP_BE_RUN;
        pESP->Routine0 = ESP_RTN_NONE;
        pESP->Routine1 = ESP_RTN_31;
        SoundEffect(SE_BANK_ARMS, 0x13, SE_3D, &tvec);
        if (!(pESP->Be_flg & ESP_BE_HIT))
        {
            Pos_em_at_ck(&tvec, pESP->DirY, &Aw.Tbl[0], 0x10020000 | ITEM_11);
            tvec.vy += 1800;
            Pos_em_at_ck(&tvec, pESP->DirY, &Aw.Tbl[0], 0x10020000 | ITEM_11);
        }
        else
        {
            Pos_em_at_ck(&tvec, pESP->DirY, &Aw.Tbl[1], 0x10020000 | ITEM_11);
            tvec.vy += 1800;
            Pos_em_at_ck(&tvec, pESP->DirY, &Aw.Tbl[1], 0x10020000 | ITEM_11);
        }
        if (pESP->Free2 == ESP_BLAST_RAISED)
        {
            pESP->Pos_y -= 470;
            pESP->Speed_x = 0;
            pESP->Speed_y = 240;
            pESP->Add_x = 0;
            pESP->Add_y = 0;
        }
        else
        {
            pESP->Speed_x = 0;
            pESP->Speed_y = 240;
            pESP->Add_x = -23;
            pESP->Add_y = 0;
        }
        EspCall3(0x03, 7, 1, 0x2000, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        EspCall3(0x04, 4, 1, 0x2000, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        EspCall3(0x04, 5, 3, 0x1800, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        break;
    case ESP_STEP_1:
        pESP->Free3 = ESP_STEP_2;
        if (pESP->Free2 == ESP_BLAST_RAISED)
        {
            pESP->Pos_y -= 600;
        }
        EspCall3(0x03, 7, 3, 0x2000, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        if (pESP->Free2 == ESP_BLAST_RAISED)
        {
            pESP->Pos_y -= 470;
        }
        break;
    case ESP_STEP_2:
        pESP->Free3 = ESP_STEP_3;
        if (pESP->Free2 == ESP_BLAST_RAISED)
        {
            pESP->Pos_y -= 600;
        }
        EspCall3(0x03, 4, 2, 0x2000, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        break;
    case ESP_STEP_3:
        pESP->Free3 = ESP_STEP_END;
        if (pESP->Free2 == ESP_BLAST_RAISED)
        {
            pESP->Pos_y -= 600;
        }
        EspCall3(0x04, 5, 1, 0x2800, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        break;
    case ESP_STEP_END:
        if (pESP->Free2 == ESP_BLAST_RAISED)
        {
            pESP->Pos_y -= 600;
        }
        EspCall3(0x03, 7, 1, 0x2000, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        pESP->Be_flg = (pESP->Routine0 = (pESP->Routine1 = ESP_BE_FREE));   // the same 0 is ESP_RTN_NONE for Routine0/1
        break;
    }
}

VOID Esp_32(VOID)
{
    ESP_WORK* pEsp;

    pESP->Free0 = ESP_RTN_40;
    pEsp = pESP;
    pEsp->Add_x = 0;
    pEsp->Free1 = ESP_RTN_NONE;
    pEsp->Speed_x = 0;
    // clears Free3 bit 1 (ESP_BE_MOVE when Free3 is loaded into Be_flg)
    pESP->Free3 &= 0xFFFD;
}

VOID Esp_33(VOID)
{
    VECTOR tvec; // copy of Pos

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    SoundEffect(SE_BANK_ENEMY, 0x06, SE_3D, &tvec);
    EspCall3(0x03, 7, 1, 0x1400, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
    {
        ESP_WORK* pEsp = pESP;

        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK* pEsp = pESP;

        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
        ESP_RTN_WORD(pEsp) = ESP_RTN_NONE; // Routine0, Routine1, Free0 and Free1 are one word
    }
}

VOID Esp_34(VOID)
{
    VECTOR tvec; // copy of Pos

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    SoundEffect(SE_BANK_ENEMY, 0x04, SE_3D, &tvec);
    pESP->Anm_cnt = 0x0D;
    pESP->Anm_time = 2;
    EspCall3(0x03, 7, 1, 0x2800, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
    {
        ESP_WORK* pEsp = pESP;

        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK* pEsp = pESP;

        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
        pEsp->Be_flg = ESP_BE_DRAW | ESP_BE_SEMI | ESP_BE_ANIM;
        ESP_RTN_WORD(pEsp) = ESP_RTN_NONE; // Routine0, Routine1, Free0 and Free1 are one word
    }
}

VOID Esp_35(VOID)
{
    VECTOR tvec;      // copy of Pos
    LONG ground;      // water height first, then the ground height
    ENEMY_WORK* pl;   // player or sub-player hit, 0 = none
    UCHAR idx;        // routine index: Free0 when the ground height changed, else Free1

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (ground != 0 && ground < pESP->Pos_y)
    {
        EspTable(pESP->Free0);
    }
    else
    {
        ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
        pl = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 500, 5);
        if (pl != 0)
        {
            if (pl->Be_flg & EM_BE_SND_RELATED)
            {
                SoundEffect(SE_BANK_ENEMY, 0x16, SE_3D, &tvec);
            }
            else
            {
                SoundEffect(SE_BANK_ENEMY, 0x06, SE_3D, &tvec);
            }
            if (pl->Id <= PLD_0F)
            {
                Pad_vib_set0(8, 0);
                Pad_vib_fade_set(14, 180, 60, 0);
            }
        }
        else if (tvec.vy > ground)
        {
            EspTable(pESP->Free0);
        }
        else
        {
            if (Ground_in_flg != 0)
            {
                idx = (ground != ESP_GROUND_Y(pESP)) ? pESP->Free0 : pESP->Free1;
                EspTable(idx);
            }
            ESP_GROUND_Y(pESP) = ground;
        }
    }
}

VOID Esp_36(VOID)
{
    Esp_10();
    pESP->Routine1 = ESP_RTN_38;
    pESP->Cdir_y = (SHORT)pESP->Free3;
}

VOID Esp_37(VOID)
{
    if ((SCHAR)pESP->Padd0 < 0x14)
    {
        USHORT tx;   // Transx as USHORT
        USHORT ty;   // Transy as USHORT
        LONG qx;     // tx widened to LONG for the signed divide

        tx = pESP->Transx;
        qx = tx;
        pESP->Transx = (USHORT)(tx - qx / 0x14);
        ty = pESP->Transy;
        pESP->Transy = (USHORT)(ty + ty * 0x5A / 1000);
        pESP->Padd0++;
    }
    else
    {
        USHORT tx;   // Transx as USHORT
        USHORT ty;   // Transy as USHORT
        LONG qx;     // tx widened to LONG for the signed divide
        LONG qy;     // ty widened to LONG for the signed divide

        tx = pESP->Transx;
        qx = tx;
        pESP->Transx = (USHORT)(tx - qx / 200);
        ty = pESP->Transy;
        qy = ty;
        pESP->Transy = (USHORT)(ty + qy / 100);
    }
}

VOID Esp_38(VOID)
{
    VECTOR tvec;      // copy of Pos
    LONG ground;      // water height first, then the ground height
    ENEMY_WORK* pl;   // player or sub-player hit, 0 = none
    UCHAR idx;        // routine index: Free0 when the ground height changed, else Free1

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    pl = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 600, 0x14);
    if (pl != 0)
    {
        if (pl->Id < PLD_COUNT)
        {
            if ((pESP->Type & ESP_TYPE_POISON) != 0)
            {
                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                G.Player.Poison_timer = 0x1518;
                G.Player.Poison_down = 0x1E;
            }
            Pad_vib_set0(8, 0);
            Pad_vib_fade_set(14, 180, 60, 0);
        }
        else if ((pESP->Type & ESP_TYPE_POISON) != 0)
        {
            G.SaveData.Spl_poison |= 1;
        }
        EspTable(pESP->Free0);
    }
    else
    {
        ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
        if (ground != 0 && ground < pESP->Pos_y)
        {
            EspCall3(0x03, 7, 1, 0x2800, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
            EspTable(pESP->Free0);
        }
        else
        {
            tvec.vx = pESP->Pos_x;
            tvec.vy = pESP->Pos_y + 700;
            tvec.vz = pESP->Pos_z;
            ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
            if (tvec.vy > ground)
            {
                EspCall3(0x03, 7, 1, 0x2800, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
                EspTable(pESP->Free0);
            }
            else
            {
                if (Ground_in_flg != 0)
                {
                    idx = (ground != ESP_GROUND_Y(pESP)) ? pESP->Free0 : pESP->Free1;
                    EspTable(idx);
                }
                ESP_GROUND_Y(pESP) = ground;
            }
        }
    }
}

VOID Esp_39(VOID)
{
    VECTOR tvec;            // copy of Pos
    USHORT mag;             // Mag before the 30% growth
    register LONG ground;   // ground height
    register LONG water;    // water height, 0 = no water
    LONG trans_x;           // Transx as LONG for the signed / 10

    water = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (water != 0 && water < pESP->Pos_y)
    {
        pESP->Add_y = 0;
        pESP->Speed_y = 0;
        pESP->Pos_y = (SHORT)water;
    }
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
    if (ground < tvec.vy)
    {
        pESP->Add_y = 0;
        pESP->Speed_y = 0;
    }
    if (pESP->Transy > ONE)
    {
        pESP->Routine0 = ESP_RTN_NONE;
        pESP->Routine1 = ESP_RTN_39;
        trans_x = pESP->Transx & 0xFFFF;
        pESP->Transx = (USHORT)(pESP->Transx + trans_x / 10);
        pESP->Transy = (USHORT)(pESP->Transy - (pESP->Transy * 300) / 1000);
    }
    else
    {
        mag = pESP->Mag;
        pESP->Transx = 0x1100;
        pESP->Transy = 0xA00;
        pESP->Mag = (USHORT)(mag + (mag * 0x1E) / 100);
        Esp_34();
    }
}

VOID Esp_3a(VOID)
{
    LONG r; // random draw for the Padd1 timer
    ESP_WORK* pEsp;

    pEsp = pESP;
    switch ((SCHAR)pESP->Padd0)
    {
    case 0:
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
        break;
    case 1:
        if (pESP->Padd1 != 0)
        {
            pESP->Padd1--;
            pESP->Transx = (USHORT)(((LONG)pESP->Transx * 0x370) / 1000);
            pESP->Transy = (USHORT)(((LONG)pESP->Transy * 800) / 1000);
        }
        else
        {
            pESP->Padd0 = 0;
        }
        break;
    case 2:
        if (pESP->Padd1 != 0)
        {
            pESP->Padd1--;
            pESP->Transx = (USHORT)(((LONG)pESP->Transx * 0x3F2) / 1000);
            pESP->Transy = (USHORT)(((LONG)pESP->Transy * 0x3EF) / 1000);
        }
        else
        {
            pESP->Padd0 = 1;
            r = Rnd();
            pESP->Padd1 = (SHORT)((r % 2) + 2);
        }
        break;
    }
}

VOID Esp_3b(VOID)
{
    LONG r; // random draw for the Padd1 timer

    Esp_02();
    pESP->Padd0 = 2;
    r = Rnd();
    pESP->Padd1 = (SHORT)((r % 4) + 10);
}

VOID Esp_3c(VOID)
{
    pESP->Mag = (USHORT)(pESP->Mag + 0x87);
}

VOID Esp_3d(VOID)
{
    VECTOR tvec;      // copy of Pos
    ATTACK_WORK Aw;   // unused copy of Esp_aw_18
    ENEMY_WORK* pl;   // player or sub-player hit, 0 = none

    Aw = Esp_aw_18;
    if (pESP->Anm_cnt > 5)
    {
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        pl = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 500, 5);
        if (pl != 0)
        {
            SoundEffect(SE_BANK_ENEMY, 0x1D, SE_3D, &tvec);
            EspCall3(0x03, 7, 1, 0x2000, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
            if (pl->Id < PLD_COUNT)
            {
                Pad_vib_set0(8, 0);
                Pad_vib_fade_set(14, 180, 60, 0);
            }
        }
    }
}

VOID Esp_3e(VOID)
{
    SVECTOR svec[3];   // only [0] is used
    LONG count;        // sparks left to spawn (starts at ESP_3E_SPARKS)
    UCHAR ret;         // spawned slot, 0xFF = pool full
    ESP_WORK* pNew;    // spark slot just spawned
    ESP_WORK* self;

    Game.Plight_flg = 1;
    svec[0].vx = pESP->Hot_x;
    svec[0].vy = pESP->Hot_y;
    svec[0].vz = pESP->Hot_z;
    count = ESP_3E_SPARKS;
    do
    {
        count--;
        ret = EspCall3(0x06, 4, 0, 0x2000, pESP->DirY, (MATRIX*)pESP->m, &svec[0]);
        if (ret < 0xFF)
        {
            pNew = &Esp[ret];
            pNew->Cdir_y = (SHORT)((Rnd() % 50) * 40 - 1000);
            pNew->Cdir_z = (SHORT)((Rnd() & 2) != 0 ? ANGLE_90 : ANGLE_270);
        }
        else
        {
            count = 0;
        }
        svec[0].vy += 0x1B0;
    } while (count != 0);
    self = pESP;
    self->Routine1 = ESP_RTN_NONE;
    self->Routine0 = ESP_RTN_NONE;
    self->Be_flg = ESP_BE_FREE;
}

VOID Esp_3f(VOID)
{
    VECTOR tvec; // copy of Pos

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    Sca_get_ground(&tvec, 2, SCA_WEP, SCA_GROUND_MAP);
    if (Ground_in_flg != 0)
    {
        pESP->Be_flg &= ~ESP_BE_DISP;
    }
}

VOID Esp_40(VOID)
{
    ESP_WORK* p = pESP;

    p->Add_y = 0;
    p->Free0 = ESP_RTN_NONE;
    p->Speed_y = 0;
    p->Pos_y = (SHORT)ESP_GROUND_Y(p);
    pESP->Routine1 = ESP_RTN_NONE;
    pESP->Free3 &= 0xFFFE;
}

VOID Esp_41(VOID)
{
    SHORT v;           // new random size (Mag minus 0..90)
    SSEQUENCE* pAnm;   // step of Anm_cnt; its Time reloads Anm_time

    if (pESP->Free1 != 0)
    {
        pESP->Free1--;
        if (pESP->Free1 == 0)
        {
            pESP->Be_flg |= ESP_BE_DISP | ESP_BE_RUN;
            v = (SHORT)(pESP->Mag - (Rnd() % 10) * 10);
            pESP->Transy = (USHORT)v;
            pESP->Transx = (USHORT)v;
        }
    }
    else if (pESP->Anm_cnt == pESP->Free0)
    {
        pESP->Anm_cnt = pESP->Free2;
        pAnm = pESP->pAnmseq + pESP->Anm_cnt;
        pESP->Anm_time = pAnm->Time;
        pESP->Be_flg &= ~(ESP_BE_DISP | ESP_BE_RUN);
        pESP->Free1 = (UCHAR)(Rnd() % 50 + 50);
    }
}

VOID Esp_42(VOID)
{
    USHORT tx;   // Transx as USHORT
    USHORT ty;   // Transy as USHORT
    LONG iy;     // ty widened to LONG for the signed divide

    if ((LONG)G.Player.Pos_y + G.Player.Atd[0].Ofs_y - 1000 < (LONG)pESP->Pos_y)
    {
        EspTable(pESP->Free0);
    }
    else
    {
        if ((SCHAR)pESP->Padd0 < 0x14)
        {
            tx = pESP->Transx;
            pESP->Transx = tx + (LONG)tx * 0x26 / 1000;
            pESP->Padd0++;
        }
        else
        {
            pESP->Transx = pESP->Transx;
        }
        ty = pESP->Transy;
        iy = ty;
        pESP->Transy = ty + iy / 200;
    }
}

VOID Esp_43(VOID)
{
    LONG water;   // water height, 0 = no water
    LONG ret;     // spawned slot, 0xFF = pool full
    ESP_WORK* pEsp;

    water = Water_ck(pESP->Pos_x, pESP->Pos_z);
    pEsp = pESP;
    if (pEsp->Pos_y < water)
    {
        pEsp->Routine1 = ESP_RTN_NONE;
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
        ret = EspCall3(0x0F, 1, 0, (LONG)pESP->Mag * 0x8C / 100, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        if (ret < 0xFF)
        {
            Esp[ret].Free0 = 3;
        }
    }
}

VOID Esp_44(VOID)
{
    VECTOR tvec;            // copy of Pos
    register LONG ground;   // Oba_ck_em_at hit, Water_ck level and Sca_get_ground result
    SSEQUENCE* pAnm;        // step of Anm_cnt; its Time reloads Anm_time
    LONG py;                // Pos_y copy; 1 << floor number is the H argument of Oba_ck_em_at

    if (pESP->Anm_cnt == 10)
    {
        pESP->Anm_cnt = 6;
        pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
        pESP->Anm_time = pAnm->Time;
    }
    py = pESP->Pos_y;
    ground = Oba_ck_em_at((SVECTOR*)&pESP->Pos_x, 0x96, 1 << (py / -0x708));
    if (ground != 0)
    {
        if (ground == 2)
        {
            Pad_vib_fade_set(4, 120, 20, 0);
        }
        pESP->Anm_cnt = 0xB;
        pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
        pESP->Anm_time = pAnm->Time;
        {
            ESP_WORK* pEsp = pESP;
            ESP_WORK* pEsp2;

            pEsp->Routine1 = ESP_RTN_NONE;
            pEsp->Routine0 = ESP_RTN_NONE;
            pEsp->Transy = ONE;
            pEsp2 = pESP;
            pEsp2->Speed_y = 0;
            pEsp2->Add_y = 0;
        }

        // two sparks at random offsets around DirY; the (SHORT) cast keeps the constant from being folded into DirY
        EspCall3(0x1A, 0, 0, pESP->Mag + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY - (SHORT)((Rnd() % 10) * 12 - 624)), (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        EspCall3(0x1A, 0, 0, pESP->Mag + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY + (SHORT)((Rnd() % 10) * 12 + (ANGLE_360 - 624))), (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
    }
    else
    {
        pESP->Transy = (USHORT)(pESP->Transy + 0x78);
        ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
        if (ground != 0 && ground < pESP->Pos_y)
        {
            pESP->Anm_cnt = 0xB;
            pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
            pESP->Anm_time = pAnm->Time;
            {
                ESP_WORK* pEsp = pESP;
                ESP_WORK* pEsp2;

                pEsp->Routine1 = ESP_RTN_NONE;
                pEsp->Routine0 = ESP_RTN_NONE;
                pEsp->Transy = ONE;
                pEsp2 = pESP;
                pEsp2->Speed_y = 0;
                pEsp2->Add_y = 0;
            }
        }
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_MAP);
        if (ground < pESP->Pos_y)
        {
            pESP->Anm_cnt = 8;
            pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
            pESP->Anm_time = pAnm->Time;
            {
                ESP_WORK* pEsp = pESP;
                ESP_WORK* pEsp2;

                pEsp->Routine1 = ESP_RTN_NONE;
                pEsp->Routine0 = ESP_RTN_NONE;
                pEsp2 = pESP;
                pEsp2->Add_y = 0;
                pEsp2->Speed_y = 0;
            }
            pESP->Pos_y = (SHORT)ground;
        }
    }
}

VOID Esp_45(VOID)
{
    UCHAR type; // Type with the low 3 bits cleared (spark variant base)
    ESP_WORK* self;

    type = pESP->Type & ESP_TYPE_CLUT;
    if (pESP->Free0 != ESP_SPRAY_INIT)
    {
        if (pESP->Free0 != ESP_SPRAY_RUN)
        {
            return;
        }
    }
    else
    {
        pESP->Be_flg = ESP_BE_ACTIVE | ESP_BE_MOVE;
        pESP->Free0 = ESP_SPRAY_RUN;
        pESP->Free1 = 0x5A;
    }
    if (pESP->Free1 != 0)
    {
        // three sparks, each drawing its type random first, then its direction random
        EspCall3T(0x26, Rnd() % 3 + type, pESP->Mag, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        EspCall3T(0x26, Rnd() % 3 + type, pESP->Mag, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        EspCall3T(0x26, Rnd() % 3 + type, pESP->Mag, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        if (pESP->Free1 < 0x41)
        {
            pESP->Mag = (USHORT)((pESP->Mag * 0x3BB) / 1000);
        }
        pESP->Free1--;
    }
    else
    {
        self = pESP;
        self->Routine1 = ESP_RTN_NONE;
        self->Routine0 = ESP_RTN_NONE;
        self->Be_flg = ESP_BE_FREE;
    }
}

const ATTACK_WORK Esp_aw_46 = { -1400, 0, 400, 200 };    // Esp_46 attack box

VOID Esp_46(VOID)
{
    VECTOR tvec;       // copy of Pos
    ATTACK_WORK Aw;    // attack box copy
    LONG water;        // water height, 0 = no water
    LONG ground;       // ground height
    ULONG hit;         // Pos_em_at_ck result (nonzero = an enemy was struck)
    LONG kind;         // landing outcome: 0 none, 1 ground, 2 enemy hit, 3 water
    SSEQUENCE* pAnm;   // step of Anm_cnt; its Time reloads Anm_time
    ESP_WORK* pEsp;
    MATRIX* id_mtx;    // identity matrix for the spawned effects

    Aw = Esp_aw_46;
    pESP->Free0--;
    if (pESP->Free0 == 0)
    {
        pESP->Add_y = (CHAR)-10;
    }
    if (pESP->Free1 != ESP_SHOT_FLYING)
    {
        if (pESP->Free0 == 3)
        {
            // kind is left unset on this path; the later read sees an uninitialized value
            id_mtx = (MATRIX*)&GsIDMATRIX;
            EspCall3(0x04, 4, 1, 0x2000, 0, id_mtx, (SVECTOR*)&pESP->Pos_x);
            if (kind == 2)
            {
                EspCall3(0x05, 6, 0, (ULONG)((Rnd() % 5) * 100 + 0x2100), 0, id_mtx, (SVECTOR*)&pESP->Pos_x);
            }
        }
    }
    else
    {
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        kind = 0;
        water = Water_ck(pESP->Pos_x, pESP->Pos_x);   // Pos_x is passed for both x and z
        if (water != 0 && water < pESP->Pos_y)
        {
            pESP->Mag = (USHORT)(pESP->Mag * 0x41 / 100);
            EspCall3(0x03, 7, 1, 0x2000, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
            kind = 3;
        }
        hit = Pos_em_at_ck(&tvec, pESP->DirY, &Aw, 0x20000 | ITEM_16);
        if (hit != 0)
        {
            G.Wep_hit_pos.vx = pESP->Pos_x;
            G.Wep_hit_pos.vy = pESP->Pos_y;
            G.Wep_hit_pos.vz = pESP->Pos_z;
            kind = 2;
        }
        ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_OM);
        if (ground < tvec.vy)
        {
            kind = 1;
        }
        if (Ground_in_flg != 0)
        {
            kind = 1;
            pESP->Mag = (USHORT)(pESP->Mag * 0x46 / 100);
        }
        if (kind != 0)
        {
            pEsp = pESP;
            pEsp->Add_x = 0;
            pEsp->Speed_x = 0;
            pESP->Add_y = 0;
            pESP->Anm_cnt = 0x0C;
            pAnm = pESP->pAnmseq + pESP->Anm_cnt;
            pESP->Anm_time = pAnm->Time;
            pESP->Speed_y = 0x14;
            pESP->Free0 = 6;
            pESP->Free1 = ESP_SHOT_HIT;
        }
    }
}

VOID Esp_47(VOID)
{
    ESP_WORK* pSelf;   // the emitting effect; restored to pESP at the end
    LONG below;        // nonzero when the spawned effect is under the water or ground surface
    ESP_WORK* pCur;    // spawned effect used for the surface comparison
    ESP_WORK* pNew;    // spawned effect that is zeroed on landing
    VECTOR tvec;       // copy of Pos
    LONG water;        // water height, 0 = no water
    LONG ground;       // ground height
    UCHAR ret;         // spawned slot, 0xFF = pool full
    ULONG flg;         // fast-forward step counter (spawns every 4th step; 0 ends the loop)
    ULONG cnt0;        // number of Esp_pos steps used to age the spawned effect
    UCHAR stop_anm;    // animation frame the landed effect stops on

    Esp_01();
    flg = 1;
    stop_anm = 10;
    pSelf = pESP;
    do
    {
        flg++;
        if ((flg & 3) == 0)
        {
            ret = EspCall3(0x1C, 2, 0, (ULONG)pSelf->Mag, pSelf->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pSelf->Hot_x);
            if (ret < 0xFF)
            {
                pESP = &Esp[ret];
                cnt0 = flg;
                do
                {
                    Esp_pos(1);
                    pESP->Free3 = 0;
                } while (--cnt0 != 0);
                pESP->Be_flg = ESP_BE_SPAWN | ESP_BE_SEMI;
                pESP->Free3 = 6;
                pESP->Routine0 = ESP_RTN_NONE;
                pESP->Routine1 = ESP_RTN_44;
                tvec.vx = pESP->Pos_x;
                tvec.vy = pESP->Pos_y;
                tvec.vz = pESP->Pos_z;
                water = Water_ck(pESP->Pos_x, pESP->Pos_z);
                ground = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_MAP);
                if (water != 0)
                {
                    pCur = pESP;
                    below = water < pCur->Pos_y;
                }
                else
                {
                    pCur = pESP;
                    below = ground < pCur->Pos_y;
                }
                if (below)
                {
                    pCur->Anm_cnt = stop_anm;
                    flg = 0;
                    pNew = pESP;
                    pNew->Routine1 = ESP_RTN_NONE;
                    pNew->Routine0 = ESP_RTN_NONE;
                    pNew->Transy = ONE;
                    pESP->Speed_y = 0;
                    pESP->Add_y = 0;
                }
            }
            else
            {
                flg = 0;
            }
        }
    } while (flg != 0);
    pESP = pSelf;
    pSelf->Routine0 = ESP_RTN_55;
    pSelf->Be_flg = ESP_BE_ACTIVE;
    pESP->Routine1 = ESP_RTN_NONE;
}

VOID Esp_48(VOID)
{
    SSEQUENCE* pAnm; // step of Anm_cnt; its Time reloads Anm_time

    Esp_01();
    pESP->Transx = (USHORT)(pESP->Transx + (Rnd() % 5) * 0x200);
    pESP->Anm_cnt = (UCHAR)(pESP->Anm_cnt + Rnd() % 2);
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    pESP->Cdir_x = (SHORT)(pESP->Free3 + (Rnd() % 5) * 3);
    pESP->Cdir_y = (SHORT)(pESP->Free4 + (Rnd() % 5) * 3);
    pESP->Free0 = 4;
}

VOID Esp_49(VOID)
{
    if (pESP->Anm_cnt == pESP->Free0)
    {
        pESP->Add_y = -1;
        pESP->Add_x = -3;
        pESP->Speed_x = (SHORT)(pESP->Speed_x / 2);
        pESP->Routine0 = ESP_RTN_NONE;
    }
}

VOID Esp_4a(VOID)
{
    UCHAR type;   // Type; its CLUT bits become the spawn type
    LONG n;       // sparks left to spawn
    LONG dir;     // random direction of the spark being spawned
    ESP_WORK* pEsp;

    type = pESP->Type;
    n = 10;
    do
    {
        n--;
        dir = (SHORT)(pESP->DirY + (Rnd() % 30) * 400);
        EspCall3T(0x1A, (ULONG)type & ESP_TYPE_CLUT, pESP->Mag, dir, (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    } while (n != 0);
    pEsp = pESP;
    pEsp->Routine1 = ESP_RTN_NONE;
    pEsp->Routine0 = ESP_RTN_NONE;
    pEsp->Be_flg = ESP_BE_FREE;
}

VOID Esp_4b(VOID)
{
    register UCHAR ret;        // spawned slot, 0xFF = pool full
    register ESP_WORK* pNew;   // copy slot; the Esp_call3 result is cast to a pointer first

    if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_118))
    {
        // Free4 counts up; the slot is killed when it reaches 0x5B
        if (++pESP->Free4 >= 0x5B)
        {
            pESP->Be_flg = (pESP->Routine0 = (pESP->Routine1 = ESP_BE_FREE));   // the same 0 is ESP_RTN_NONE for Routine0/1
        }
        else if (!(pESP->Free3 % 5))
        {
            // Transx decays to 80%
            pESP->Transx = (pESP->Transx * 80) / 100;
            pNew = (ESP_WORK*)EspCall3(pESP->Id, 1, 0, pESP->Mag, pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
            if (((ULONG)pNew & 0xFF) < 0xFF)
            {
                pNew = &Esp[(ULONG)pNew & 0xFF];
                pNew->Be_flg = ESP_BE_SPAWN | ESP_BE_SEMI | ESP_BE_FOLLOW;
                pNew->Transx = pESP->Transx;
            }
        }
    }
    else
    {
        pESP->Be_flg = ESP_BE_ACTIVE;
        if (!(pESP->Free3 % 5))
        {
            ret = EspCall3(pESP->Id, 1, 0, pESP->Mag, pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
            if (ret < 0xFF)
            {
                Esp[ret].Be_flg = ESP_BE_SPAWN | ESP_BE_SEMI | ESP_BE_FOLLOW;
            }
        }
    }
    pESP->Free3++;
}

VOID Esp_4c(VOID)
{
    VECTOR tvec;      // copy of Pos
    ENEMY_WORK* pl;   // player or sub-player hit, 0 = none

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    pl = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 300, 5);
    if (pl != 0)
    {
        if (pl->Id < PLD_COUNT)
        {
            G.Player.Poison_timer = 0x1518;
            G.Player.Poison_down = 0x1E;
            Pad_vib_set0(8, 0);
            Pad_vib_fade_set(14, 180, 60, 0);
        }
        else
        {
            G.SaveData.Spl_poison |= 1;
        }
        EspCall3(0x03, 7, 1, 0x2000, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
    }
}

VOID Esp_4d(VOID)
{
    SVECTOR svec;   // spawn position (Hot_*); y is stepped by Mag/15 after each pair of sparks
    UCHAR type;     // Type with the low 3 bits cleared (spark variant base)
    LONG m15;       // Mag as LONG for the /15 y step between spark pairs
    ESP_WORK* self;

    type = (ULONG)pESP->Type & ESP_TYPE_CLUT;
    svec.vx = pESP->Hot_x;
    svec.vy = pESP->Hot_y;
    svec.vz = pESP->Hot_z;

    // the (SHORT) cast on each direction offset keeps its constant from being folded into DirY
    EspCall3T(0x1A, type, (LONG)(pESP->Mag * 0x3C) / 100 + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY - (SHORT)((Rnd() % 10) * 12 - 624)), (MATRIX*)pESP->pMat, &svec);
    EspCall3T(0x1A, type, (LONG)(pESP->Mag * 0x3C) / 100 + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY + (SHORT)((Rnd() % 10) * 12 + (ANGLE_360 - 624))), (MATRIX*)pESP->pMat, &svec);
    m15 = pESP->Mag;
    svec.vy += (SHORT)(m15 / 15);

    EspCall3T(0x1A, type, (LONG)(pESP->Mag * 0x50) / 100 + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY - (SHORT)((Rnd() % 10) * 12 - 624)), (MATRIX*)pESP->pMat, &svec);
    EspCall3T(0x1A, type, (LONG)(pESP->Mag * 0x50) / 100 + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY + (SHORT)((Rnd() % 10) * 12 + (ANGLE_360 - 624))), (MATRIX*)pESP->pMat, &svec);
    m15 = pESP->Mag;
    svec.vy += (SHORT)(m15 / 15);

    EspCall3T(0x1A, type, (LONG)pESP->Mag + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY - (SHORT)((Rnd() % 10) * 12 - 624)), (MATRIX*)pESP->pMat, &svec);
    EspCall3T(0x1A, type, (LONG)pESP->Mag + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY + (SHORT)((Rnd() % 10) * 12 + (ANGLE_360 - 624))), (MATRIX*)pESP->pMat, &svec);

    self = pESP;
    self->Routine1 = ESP_RTN_NONE;
    self->Routine0 = ESP_RTN_NONE;
    self->Be_flg = ESP_BE_FREE;
}

VOID Esp_4e(VOID)
{
    Esp_02();
    pESP->Add_x = (CHAR)((LONG)(SCHAR)pESP->Add_x * pESP->Mag / 3000);
    pESP->Add_y = (CHAR)((LONG)(SCHAR)pESP->Add_y * pESP->Mag / 3000);
    pESP->Add_z = (CHAR)((LONG)(SCHAR)pESP->Add_z * pESP->Mag / 3000);
    pESP->Speed_x = (SHORT)((LONG)pESP->Speed_x * pESP->Mag / 3000);
    pESP->Speed_y = (SHORT)((LONG)pESP->Speed_y * pESP->Mag / 3000);
    pESP->Speed_z = (SHORT)((LONG)pESP->Speed_z * pESP->Mag / 3000);
}

VOID Esp_4f(VOID)
{
    VECTOR tvec;      // probe position (Old_*), then the current Pos
    SVECTOR tsvec;    // offset of the effect from the hit target's position
    ENEMY_WORK* pl;   // player or sub-player hit, 0 = none
    ESP_WORK* pEsp;

    if ((SCHAR)pESP->Padd0 == 3)
    {
        pESP->Transx = (USHORT)((pESP->Transx * 0x5D) / 100);
        pESP->Transy = (USHORT)((pESP->Transy * 0x62) / 100);
    }
    else
    {
        pESP->Transx = (USHORT)((pESP->Transx * 0x67) / 100);
        tvec.vx = pESP->Old_x;
        tvec.vy = pESP->Old_y;
        tvec.vz = pESP->Old_z;
        pl = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 600, 5);
        if (pl != 0)
        {
            if ((SCHAR)pESP->Padd0 == 0)
            {
                pESP->Padd0 |= 0x80;
                tvec.vx = pESP->Pos_x;
                tvec.vy = pESP->Pos_y;
                tvec.vz = pESP->Pos_z;
                SoundEffect(SE_BANK_ENEMY, 0x1D, SE_3D, &tvec);
                tsvec.vx = (SHORT)((SHORT)tvec.vx - (SHORT)pl->Pos_x);
                tsvec.vy = (SHORT)((SHORT)tvec.vy - (SHORT)pl->Pos_y);
                tsvec.vz = (SHORT)((SHORT)tvec.vz - (SHORT)pl->Pos_z);
                EspCall3(0x03, 7, 1, ONE, 0, (MATRIX*)&pl->M, &tsvec);
            }
            pEsp = pESP;
            pEsp->Routine1 = ESP_RTN_NONE;
            pEsp->Routine0 = ESP_RTN_NONE;
            pEsp->Be_flg = ESP_BE_FREE;
            if (pl->Id < PLD_COUNT)
            {
                Pad_vib_set0(8, 0);
                Pad_vib_fade_set(14, 180, 60, 0);
            }
        }
    }
}

VOID Esp_50(VOID)
{
    VECTOR tvec;       // copy of Pos
    VECTOR mov;        // copy of Mov_*, never read
    SSEQUENCE* pAnm;   // step of Anm_cnt; its Time reloads Anm_time

    pESP->Transx = ONE;
    pESP->Transy = ONE;
    pESP->Anm_cnt = 10;
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    pESP->Speed_x = 0;
    pESP->Add_x = 0;
    pESP->Speed_y = 0;
    pESP->Add_y = 0;
    pESP->Routine1 = ESP_RTN_NONE;

    switch (pESP->Padd0 & 0x7F)
    {
    case 0:
        pESP->Padd0 = 3;
        pESP->Cdir_z = 0;
        // Padd0 was just set to 3, so this test is never true
        if ((SCHAR)pESP->Padd0 & 0x80)
        {
            return;
        }
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        mov.vx = pESP->Mov_x;
        mov.vy = pESP->Mov_y;
        mov.vz = pESP->Mov_z;
        SoundEffect(SE_BANK_ENEMY, 0x1D, SE_3D, &tvec);
        EspCall3(0x04, 1, 1, 0x1800, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        return;
    case 1:
        pESP->Padd0 = 3;
        pESP->Cdir_x = ANGLE_90;
        pESP->Cdir_y = ANGLE_180;
        pESP->Cdir_z = 0;
        break;
    case 2:
        pESP->Padd0 = 3;
        pESP->Cdir_x = ANGLE_270;
        pESP->Cdir_y = ANGLE_180;
        pESP->Cdir_z = 0;
        break;
    default:
        return;
    }
}

VOID Esp_51(VOID)
{
    UCHAR ret;        // spawned slot, 0xFF = pool full
    ESP_WORK* pNew;   // slot of the effect just spawned

    Esp_01();
    pESP->Cdir_y = ANGLE_180;
    pESP->Cdir_z = 0x82;
    ret = EspCall3T((ULONG)pESP->Id, (ULONG)pESP->Type, pESP->Mag, pESP->DirY, (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    if (ret < 0xFF)
    {
        pNew = &Esp[ret];
        pNew->Routine0 = ESP_RTN_01;
        pNew->Padd0 = 1;
        pNew->Cdir_x = ANGLE_90;
        pNew->Cdir_y = (ANGLE_180 - 152);
        pNew->Cdir_z = (ANGLE_360 - 60);
    }
    ret = EspCall3T((ULONG)pESP->Id, (ULONG)pESP->Type, pESP->Mag, pESP->DirY, (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    if (ret < 0xFF)
    {
        pNew = &Esp[ret];
        pNew->Routine0 = ESP_RTN_01;
        pNew->Padd0 = 2;
        pNew->Cdir_x = ANGLE_270;
        pNew->Cdir_y = (ANGLE_180 + 152);
        pNew->Cdir_z = (ANGLE_360 - 60);
    }
}

VOID Esp_52(VOID)
{
    ULONG tp; // Type with the low 3 bits cleared (variant base for the spawn codes)
    ESP_WORK* self;
    ESP_WORK* pEsp0;

    tp = (ULONG)pESP->Type & ESP_TYPE_CLUT;
    switch (pESP->Free0)
    {
    case ESP_STEP_START:
        pEsp0 = pESP;
        pEsp0->Free0 = ESP_STEP_1;
        pEsp0->Be_flg = ESP_BE_ACTIVE | ESP_BE_MOVE;
        pESP->Free3 = pESP->Hot_y;   // not read by this routine
        EspCall3T(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0xB4) / 100, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y - (SHORT)(((LONG)pESP->Mag * 300) / ONE));
        EspCall3T(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x96) / 100, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y - (SHORT)(((LONG)pESP->Mag * 0x122) / ONE));
        EspCall3T(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x78) / 100, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case ESP_STEP_1:
        pESP->Free0 = ESP_STEP_2;
        pESP->Hot_y = (SHORT)(pESP->Hot_y - (SHORT)(((LONG)pESP->Mag * 0x104) / ONE));
        EspCall3T(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x73) / 100, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y - (SHORT)(((LONG)pESP->Mag * 0xE6) / ONE));
        EspCall3T(0x1A, tp | ESP_TYPE(1, 0), (ULONG)pESP->Mag, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case ESP_STEP_2:
        pESP->Free0 = ESP_STEP_3;
        pESP->Hot_y = (SHORT)(pESP->Hot_y - (SHORT)(((LONG)pESP->Mag * 0xBE) / ONE));
        EspCall3T(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x5A) / 100, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case ESP_STEP_3:
        pESP->Free0 = ESP_STEP_END;
        pESP->Hot_y = (SHORT)(pESP->Hot_y + (SHORT)(((LONG)pESP->Mag * 0xBE) / ONE));
        EspCall3T(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x5A) / 100, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y + (SHORT)(((LONG)pESP->Mag * 0xE6) / ONE));
        EspCall3T(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x69) / 100, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case ESP_STEP_END:
        pESP->Hot_y = (SHORT)(pESP->Hot_y + (SHORT)(((LONG)pESP->Mag * 0x104) / ONE));
        EspCall3T(0x1A, (UCHAR)tp + ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x6E) / 100, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y + (SHORT)(((LONG)pESP->Mag * 0x122) / ONE));
        EspCall3T(0x1A, (UCHAR)tp + ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x8C) / 100, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y + (SHORT)(((LONG)pESP->Mag * 300) / ONE));
        EspCall3T(0x1A, (UCHAR)tp + ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0xAA) / 100, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        EspCall3T(0x1A, (UCHAR)tp + ESP_TYPE(4, 0), (ULONG)pESP->Mag, pESP->DirY, (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        self = pESP;
        self->Routine1 = ESP_RTN_NONE;
        self->Routine0 = ESP_RTN_NONE;
        self->Be_flg = ESP_BE_FREE;
        break;
    }
}

VOID Esp_53(VOID)
{
    ESP_WORK* self;
    LONG water; // water height, 0 = no water

    water = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (water != 0 && water < pESP->Pos_y)
    {
        EspCall3(0x1A, 5, 0, (ULONG)pESP->Mag, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
    }
    self = pESP;
    self->Routine1 = ESP_RTN_NONE;
    self->Routine0 = ESP_RTN_NONE;
    self->Be_flg = ESP_BE_FREE;
}

VOID Esp_54(VOID)
{
    ESP_WORK* self;

    self = pESP;
    self->Routine1 = ESP_RTN_NONE;
    self->Routine0 = ESP_RTN_NONE;
    self->Be_flg = ESP_BE_FREE;
    EspCall3(0x14, 0, 0, (ULONG)pESP->Mag, 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
}

VOID Esp_55(VOID)
{
    if ((pESP->Free3 & 3) == 0)
    {
        EspCall3(0x1C, 2, 0, (ULONG)pESP->Mag, pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Hot_x);
    }
    pESP->Free3++;
}

VOID Esp_56(VOID)
{
    ESP_WORK* pEsp;

    switch (pESP->Free0)
    {
    case 0:
        EspCall3(0x02, 6, 0, (ULONG)pESP->Mag, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case 1:
    case 3:
        EspCall3(0x02, 6, 0, (ULONG)pESP->Mag, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        EspCall3(0x02, 6, 0, (ULONG)pESP->Mag, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case 6:
        EspCall3(0x02, 6, 0, (ULONG)pESP->Mag, (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pEsp = pESP;
        pEsp->Routine1 = ESP_RTN_NONE;
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
        break;
    case 2:
    case 4:
    case 5:
    default:
        break;
    }
    pESP->Free0++;
}

VOID Esp_57(VOID)
{
    VECTOR tvec;       // copy of Pos
    LONG level;        // water height first, then the ground height
    SSEQUENCE* pAnm;   // step of Anm_cnt; its Time reloads Anm_time

    level = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (level != 0 && level < pESP->Pos_y)
    {
        pESP->Anm_cnt = 8;
        pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
        pESP->Anm_time = pAnm->Time;
        pESP->Routine0 = pESP->Routine1 = ESP_RTN_NONE;
        pESP->Speed_y = pESP->Add_y = 0;
        pESP->Pos_y = level;
    }
    else
    {
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        level = Sca_get_ground(&tvec, 2, SCA_ESP, SCA_GROUND_MAP);
        if (level < pESP->Pos_y)
        {
            pESP->Anm_cnt = 8;
            pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
            pESP->Anm_time = pAnm->Time;
            pESP->Routine0 = pESP->Routine1 = ESP_RTN_NONE;
            pESP->Speed_y = pESP->Add_y = 0;
            pESP->Pos_y = level;
        }
    }
}

VOID Esp_58(VOID)
{
}

VOID Esp_59(VOID)
{
}

VOID Esp_5a(VOID)
{
}

VOID Esp_5b(VOID)
{
}

VOID Esp_5c(VOID)
{
}

VOID Esp_5d(VOID)
{
}

VOID Esp_5e(VOID)
{
}

VOID Esp_5f(VOID)
{
}
