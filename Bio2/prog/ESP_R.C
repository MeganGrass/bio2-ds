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

#include "DEF\TYPES.H"
#include <ASM.H>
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
#include "LIB\DIV_CK.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"

const ATTACK_WORK Esp_aw_0e = { -200, 0, 100, 50 };    // Esp_0e attack box

VOID Esp_00(VOID)
{
    return;
}

VOID Esp_01(VOID)
{
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)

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
    LONG Anm_off;   // random offset 0..Free5 added to Free0 to pick the animation frame
    UCHAR* pTime;   // Time byte of the chosen animation step

    pESP->Be_flg = pESP->Free3;
    pESP->Tpage |= pESP->Free4;
    // signed remainder of the random draw; the animation frame is picked from Free0 .. Free0 + Free5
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
    LONG water;       // water surface height at the effect (0 = no water)
    LONG ground;      // ground height under the effect (Sca_get_ground)
    UCHAR idx;        // routine index: Free0 when the ground height changed, else Free1
    VECTOR tvec;      // probe position copied from the effect's Pos
    ESP_WORK* pEsp;   // local alias of pESP

    water = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (water != 0 && water < pESP->Pos_y)
    {
        Esp_call3(ESP_BIT(0x1A, ESP_TYPE(1, 0), pESP->Mag), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        pEsp = pESP;
        pEsp->Routine1 = 0;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
        if (pESP->Id == 0x1D)
        {
            ESP_TBLJ_CALL(pESP->Free0);
        }
    }
    else
    {
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        ground = Sca_get_ground(&tvec, 2, 0x2000, 0);
        if (ground < tvec.vy)
        {
            ESP_TBLJ_CALL(pESP->Free0);
        }
        else if (Ground_in_flg != 0)
        {
            idx = (ground != ESP_GROUND_Y(pESP)) ? pESP->Free0 : pESP->Free1;
            ESP_TBLJ_CALL(idx);
        }
        else
        {
            ESP_GROUND_Y(pESP) = ground;
        }
    }
}

VOID Esp_06(VOID)
{
    ESP_WORK* p = pESP;   // local alias of pESP

    if (p->Free0 != 0)
    {
        p->Free0--;
    }
    else
    {
        p->Routine1 = 0;
        p->Routine0 = 0;
        p->Be_flg = 0;
    }
}

VOID Esp_07(VOID)
{
    ULONG bits;   // sound code: Free5 in the high half, 1 in the low half
    VECTOR vec;   // sound position copied from the effect's Pos

    pESP->Type += pESP->Free1;
    // Free5 is read before the position copy and shifted into the sound bits after it
    bits = pESP->Free5;
    vec.vx = pESP->Pos_x;
    vec.vy = pESP->Pos_y;
    vec.vz = pESP->Pos_z;
    bits = (bits << SE_NO_SFT) + SE_3D;
    if ((SCHAR)pESP->Padd0 != 0)
    {
        Snd_se_stad(SE_STAD(SE_BANK_ENEMY, 0x1F, SE_3D), &vec);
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
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)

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
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)

    pESP->Be_flg = 0x8003;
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
    ULONG uRet;       // slot returned by Esp_call3 (0xFF = pool full)
    ESP_WORK* pNew;   // slot of the copy just spawned
    ESP_WORK* pEsp;   // local alias of pESP

    if (pESP->Free2 != 0)
    {
        if ((SCHAR)pESP->Padd0 < 10 && pESP->Anm_cnt == pESP->Free0)
        {
            pESP->Padd0++;
            if ((SCHAR)pESP->Padd0 > 5)
            {
                uRet = Esp_call3(ESP_BIT((ULONG)pESP->Id, (ULONG)pESP->Type, (pESP->Mag * 800) / 1000), pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
            }
            else
            {
                uRet = Esp_call3(ESP_BIT((ULONG)pESP->Id, (ULONG)pESP->Type, pESP->Mag), pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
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
            uRet = Esp_call3(ESP_BIT((ULONG)pESP->Id, (ULONG)pESP->Type, pESP->Mag), pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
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
    pESP->Be_flg = 0xA003;
    pESP->Routine0 = 0;
}

VOID Esp_0e(VOID)
{
    SVECTOR svec;       // spark spawn position (Hot_*); per spark y += 0x1B0 and x -= step_x
    VECTOR tvec;        // effect position, then absolute offsets to the target
    ATTACK_WORK Aw;     // attack volume copied from Esp_aw_0e
    ENEMY_WORK* pHit;   // enemy pointer held in PL_Hit_em(&G.Player); the sparks aim at it
    ESP_WORK* pEsp;     // spark slot just spawned
    ESP_WORK* pDone;    // local alias of pESP
    LONG dist;          // distance from the effect to the target
    ULONG extra_z;      // height difference to the target / 5, added to the spark Cdir_z
    LONG dir;           // direction from the effect to the target relative to DirY
    SHORT cdir_z;       // random Cdir_z base for the spark
    ULONG count;        // sparks left to spawn (dist / 0x1B0, at least 1)
    ULONG step_x;       // per-spark x step: target y - Pos_y divided by count as unsigned, even when negative
    ULONG bRet;         // slot returned by Esp_call3 (0xFF = pool full)

    Aw = Esp_aw_0e;
    switch (pESP->Free0)
    {
    case 0:
        pESP->Be_flg = pESP->Free3;
        Game.Plight_flg = 1;
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x10, SE_3D), &tvec);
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
            bRet = Esp_call3(ESP_BIT(0x06, ESP_TYPE(1, 0), 0x2600), (SHORT)dir, (MATRIX*)pESP->m, &svec);
            if (bRet < 0xFF)
            {
                pEsp = &Esp[bRet];
                pEsp->Cdir_x = (SHORT)((Rnd() % 30) * 10 - 150);
                pEsp->Cdir_y = (SHORT)((Rnd() % 50) * 40 - 1000);
                cdir_z = (Rnd() % 20) * 30 + 0x338;
                pEsp->Cdir_z = (Rnd() & 2) ? (SHORT)(cdir_z + (extra_z + 0x800)) : (SHORT)(cdir_z + extra_z);
            }
            else
            {
                count = 0;
            }
            svec.vy += 0x1B0;
            svec.vx -= (SHORT)step_x;
        } while (count != 0);
        Fade_set(FADE_ATTR(0, FADE_BLEND_ADD), 0, FADE_MASK_RGB, 1);
        Fade_adjust(0, 0x2000, RGB(128, 128, 128), NULL);
        break;
    case 1:
        Fade_adjust(0, 0x1800, RGB(128, 128, 128), NULL);
        break;
    case 2:
        Fade_adjust(0, 0x1600, RGB(128, 128, 128), NULL);
        break;
    case 3:
        Fade_off(0);
        goto next;
    case 4:
        Fade_set(FADE_ATTR(0, FADE_BLEND_ADD), 0, FADE_MASK_RGB, 1);
        Fade_adjust(0, 0x1400, RGB(128, 128, 128), NULL);
        break;
    case 5:
        Fade_adjust(0, 0x1200, RGB(128, 128, 128), NULL);
        break;
    case 6:
        Fade_off(0);
        pDone = pESP;
        pDone->Routine1 = 0;
        pDone->Routine0 = 0;
        pDone->Be_flg = 0;
    case 7:
    default:
        goto next;
    }
next:
    pESP->Free0++;
}

const ATTACK_WORK Esp_aw_0f = { -1400, 0, 350, 250 };    // Esp_0f attack box

VOID Esp_0f(VOID)
{
    VECTOR tvec;      // probe position copied from the effect's Pos
    ATTACK_WORK Aw;   // attack volume copied from Esp_aw_0f
    LONG ground; // water height first, then the ground height under the effect
    LONG attack; // sum of the two Pos_em_at_ck results

    Aw = Esp_aw_0f;
    ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (ground != 0 && ground < pESP->Pos_y)
    {
        pESP->Pos_y += 500;
        Esp_call3(ESP_BIT(0x1A, ESP_TYPE(5, 0), 0x1C00), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);

        ESP_TBLJ_CALL(pESP->Free0 + (SCHAR)pESP->Padd0);
        return;
    }
    pESP->Free2--;
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Sca_get_ground(&tvec, 2, 0x2000, 0);
    ESP_GROUND_Y(pESP) = ground - 10;
    tvec.vy += 1000;
    attack = Pos_em_at_ck(&tvec, pESP->DirY, &Aw, (LONG)(SCHAR)pESP->Padd0 + (0x30000 | ITEM_09));
    tvec.vy -= 2000;
    attack += Pos_em_at_ck(&tvec, pESP->DirY, &Aw, (LONG)(SCHAR)pESP->Padd0 + (0x30000 | ITEM_09));
    if (attack != 0 || pESP->Free2 == 0)
    {
        pESP->Be_flg |= 0x80;
        G.Wep_hit_pos.vx = pESP->Pos_x;
        G.Wep_hit_pos.vy = pESP->Pos_y;
        G.Wep_hit_pos.vz = pESP->Pos_z;
        ESP_TBLJ_CALL(pESP->Free0 + (SCHAR)pESP->Padd0);
        return;
    }
    if (Ground_in_flg == 0)
    {
        return;
    }
    // two velocity steps around the position update: Speed -= Add, Mov -= Speed, Speed -= Add, then Mov -= Speed / 3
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
    ESP_TBLJ_CALL(pESP->Free1 + (SCHAR)pESP->Padd0);
}

VOID Esp_10(VOID)
{
    VECTOR tvec;   // probe position copied from the effect's Pos
    LONG ground;   // ground height under the effect, stored as ESP_GROUND_Y

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Sca_get_ground(&tvec, 2, 0x2000, 0);
    ESP_GROUND_Y(pESP) = ground;
    pESP->Routine0 = pESP->Free2;
    pESP->Routine1 = 5;
}

VOID Esp_11(VOID)
{
    volatile INT Rsv[6]; // unused stack reservation to match the frame size
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)
    LONG r;            // random draw for the Free2 timer (10..12)

    pESP->Padd0 = (CHAR)(G.Player.Type - ITEM_09);
    pESP->Routine0 = 0x16;
    pESP->Routine1 = 0x0F;
    pESP->Be_flg = 0xB403;
    pESP->Tpage |= 0x20;
    pESP->Anm_cnt = 0x12;
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    if ((G.Player.Type & 0x1F) == ITEM_09)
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
    ESP_WORK* pEsp;   // local alias of pESP
    SHORT padd1;      // Padd1 read before the decrement

    if (pESP->Padd2 != 0)
    {
        if (pESP->Free5 > 0xF && pESP->Transx > 0x1000)
        {
            Esp_28();
        }
        pESP->Free5++;
    }
    pEsp = pESP;
    switch ((SCHAR)pEsp->Padd0)
    {
    case 0:
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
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
    VECTOR tvec;   // probe position copied from the effect's Pos

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    Sca_get_ground(&tvec, 2, 0x2000, 0);
    if (Ground_in_flg != 0)
    {
        ESP_WORK* pEsp = pESP; // pESP is loaded once for both stores below

        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
    }
}

VOID Esp_15(VOID)
{
    if (pESP->Free0 != 0)
    {
        if ((pESP->Free0 & 1) == 0 && (pESP->Pos_x + pESP->Pos_y + pESP->Pos_z) != 0)
        {
            Esp_call3(ESP_BIT(0x03, ESP_TYPE(1, 1), (ULONG)pESP->Mag + 0xB00), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        }
        pESP->Free0--;
    }
}

VOID Esp_16(VOID)
{
    // Mag is widened to LONG before the *150/100 scale
    Esp_call3(ESP_BIT(0x03, ESP_TYPE(3, 1), ((LONG)pESP->Mag * 150) / 100), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
}

VOID Esp_17(VOID)
{
    Esp_call3(ESP_BIT(0x03, ESP_TYPE(2, 1), 0x1800), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
}

const ATTACK_WORK Esp_aw_18 = { -800, 0, 400, 200 };    // Esp_18 attack box

VOID Esp_18(VOID)
{
    VECTOR tvec;      // probe position copied from the effect's Pos
    ATTACK_WORK Aw;   // attack volume copied from Esp_aw_18
    ULONG hit;        // Pos_em_at_ck result (nonzero = an enemy was struck)
    ESP_WORK* pEsp; // first bound check
    ESP_WORK* pEsp2; // second bound check

    Aw = Esp_aw_18;
    pEsp = pESP;
    if (pEsp->Pos_x > 32000 || pEsp->Pos_z > 32000)
    {
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
    }
    pEsp2 = pESP;
    if (pEsp2->Pos_x < -32000 || pEsp2->Pos_z < -32000)
    {
        pEsp2->Routine0 = 0;
        pEsp2->Be_flg = 0;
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
        ESP_TBLJ_CALL(pESP->Free0);
    }
    else
    {
        tvec.vy = Sca_get_ground(&tvec, 2, 0x2000, 0);
        ESP_GROUND_Y(pESP) = tvec.vy - 10;
        hit = Pos_em_at_ck(&tvec, pESP->DirY, &Aw, 0x20000 | ITEM_17);
        if (hit != 0)
        {
            ESP_TBLJ_CALL(pESP->Free0);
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
            ESP_TBLJ_CALL(pESP->Free1);
        }
    }
}

VOID Esp_19(VOID)
{
    ESP_WORK* pE;   // local alias of pESP
    LONG water;     // water surface height at the effect (0 = no water)

    water = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (water != 0)
    {
        pE = pESP;
        if (water < pE->Pos_y)
        {
            pE->Routine0 = 0;
            pE->Be_flg = 0;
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
    VECTOR tvec;       // probe position copied from the effect's Pos
    LONG ground;       // ground height under the effect (Sca_get_ground)
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)
    ESP_WORK* pEsp;    // local alias of pESP
    ESP_WORK* pEsp2;   // second local alias of pESP

    pEsp = pESP;
    pEsp->Be_flg = 0xB003;
    pEsp->Tpage |= 0x20;
    pESP->Anm_cnt = (UCHAR)(Rnd() % 3);
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Sca_get_ground(&tvec, 2, 0x2000, 0);
    pEsp2 = pESP;
    ESP_GROUND_Y(pEsp2) = ground;
    pEsp2->Routine0 = 0x3A;
    pESP->Routine1 = 0x1C;
    pESP->Padd0 = 2;
    pESP->Padd1 = (SHORT)(Rnd() % 3 + 8);
}

VOID Esp_1c(VOID)
{
    VECTOR tvec;      // probe position copied from the effect's Pos
    LONG ground;      // water height first, then the ground height
    UCHAR idx;        // routine index: Free0 when the ground height changed, else Free1
    ESP_WORK* pEsp;   // local alias of pESP

    ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (ground != 0 && ground < pESP->Pos_y)
    {
        pEsp = pESP;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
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
    ground = Sca_get_ground(&tvec, 2, 0x2000, 0);
    tvec.vy += 900;
    if (ground < tvec.vy)
    {
        ESP_TBLJ_CALL(pESP->Free0);
    }
    else
    {
        if (Ground_in_flg != 0)
        {
            idx = (ground != ESP_GROUND_Y(pESP)) ? pESP->Free0 : pESP->Free1;
            ESP_TBLJ_CALL(idx);
        }
        ESP_GROUND_Y(pESP) = ground;
    }
}

VOID Esp_1d(VOID)
{
    VECTOR tvec;   // probe position copied from the effect's Pos
    UCHAR bRet;    // slot returned by Esp_call3 (0xFF = pool full)

    if (pESP->Speed_x < 1)
    {
        ESP_WORK* pW = pESP;   // local alias of pESP

        pW->Add_x = 0;
        pW->Speed_x = 0;
    }
    else if (pESP->Speed_x > 0x3C && pESP->Free0 % 0xF == 0)
    {
        // Mag is a USHORT, widened to LONG before the <<2/5 scale
        bRet = Esp_call3(ESP_BIT(0x05, ESP_TYPE(4, 0), ((LONG)pESP->Mag << 2) / 5), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        if (bRet < 0xFF)
        {
            Esp[bRet].Padd2 = 1;
        }
    }
    pESP->Free0++;
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y - 100;
    tvec.vz = pESP->Pos_z;
    Sca_get_ground(&tvec, 2, 0x2000, 0);
    if (Ground_in_flg != 0)
    {
        ESP_TBLJ_CALL(pESP->Free1);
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
    UCHAR bRet;   // slot returned by Esp_call3 (0xFF = pool full)

    if (pESP->Padd1 >= 4)
    {
        if ((SCHAR)pESP->Padd0 != 0)
        {
            if ((SCHAR)pESP->Padd0 < 3)
            {
                bRet = Esp_call3(ESP_BIT(0x0A, ESP_TYPE(0, 0), pESP->Mag), pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
                if (bRet < 0xFF)
                {
                    Esp[bRet].Padd0 = pESP->Padd0 + 1;
                }
            }
        }
        else
        {
            bRet = Esp_call3(ESP_BIT(0x0A, ESP_TYPE(0, 0), pESP->Mag), pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
            if (bRet < 0xFF)
            {
                Esp[bRet].Padd0 = 1;
                Esp[bRet].Padd1 = 1;
            }
        }
        Esp_10();
        pESP->Routine1 = 0x35;
    }
    else
    {
        pESP->Padd1++;
    }
}

VOID Esp_20(VOID)
{
    VECTOR tvec;        // probe position copied from the effect's Pos
    ENEMY_WORK* pAem;   // player or sub-player hit by Pos_pl_at_ck (0 = none)
    USHORT tx;          // Transx read as a USHORT
    USHORT ty;          // Transy read as a USHORT
    LONG iy;            // ty widened to LONG for the signed divide

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    pAem = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 800, 0x14);
    if (pAem != 0)
    {
        if (pAem->Id < 0x10)
        {
            if ((pESP->Type & ESP_TYPE(0, 1)) != 0)
            {
                G.Player.Damage_cnt |= 0x80;
                G.Player.Poison_timer = 0x1518;
                G.Player.Poison_down = 0x1E;
            }
            Pad_vib_set0(8, 0);
            Pad_vib_fade_set(0xE, 0xB4, 0x3C, 0);
        }
        else if ((pESP->Type & ESP_TYPE(0, 1)) != 0)
        {
            G.SaveData.Dummy1[1] |= 1;
        }
        ESP_TBLJ_CALL(pESP->Free0);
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
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)
    ESP_WORK* pEsp;    // local alias of pESP

    if (pESP->Free1 != 0)
    {
        pESP->Free1--;
        pEsp = pESP;
        if (pEsp->Anm_cnt == 0x12)
        {
            pEsp->Anm_cnt = 0x0B;
            pEsp->Be_flg = 0x8000;
            pAnm = pESP->pAnmseq + pESP->Anm_cnt;
            pESP->Anm_time = pAnm->Time;
        }
    }
    else
    {
        pESP->Be_flg = 0xB803;
        pESP->Free1 = (UCHAR)(Rnd() % 30 + 60);
    }
}

VOID Esp_22(VOID)
{
    LONG spd;     // new random upward speed of the bounce
    LONG padd1;   // Padd1 as a signed value, negated after the bounce

    if (pESP->Free3 != 0)
    {
        if (pESP->Speed_y < pESP->Padd2)
        {
            pESP->Speed_x = (SHORT)((SCHAR)pESP->Padd1 * (Rnd() % 70 + 50));
            pESP->Speed_z = (SHORT)((SCHAR)pESP->Padd1 * (Rnd() % 50));
            spd = Rnd() % 20 + 40;
            pESP->Free3 = 0;
            pESP->Speed_y = (SHORT)spd;
            padd1 = (SCHAR)pESP->Padd1;
            pESP->Padd1 = (SCHAR)(-padd1);
            pESP->Padd2 = (SHORT)(((SHORT)spd * -3) / 10);
        }
    }
    else if (pESP->Speed_y < 1)
    {
        pESP->Free3 = 1;
    }
}

VOID Esp_23(VOID)
{
    pESP->Be_flg = pESP->Routine0 = 0;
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
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)

    *(ULONG*)&pESP->Routine0 = 0;
    {
        ESP_WORK* pEsp = pESP;   // local alias of pESP

        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK* pEsp = pESP;   // local alias of pESP

        pEsp->Anm_cnt = 6;
        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
    }
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    pESP->Be_flg &= 0xA001;
}

VOID Esp_26(VOID)
{
    pESP->Free1 = (pESP->Speed_x = (pESP->Add_x = 0));
}

VOID Esp_27(VOID)
{
    pESP->Routine0 = 0x54;
    pESP->Routine1 = 0;
    Esp_call3(ESP_BIT(0x14, ESP_TYPE(0, 0), (ULONG)pESP->Mag), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
}

const ATTACK_WORK Esp_aw_28 = { -600, 0, 300, 150 };    // Esp_28 attack box

VOID Esp_28(VOID)
{
    VECTOR tvec;      // probe position copied from the effect's Pos
    ATTACK_WORK Aw;   // attack volume copied from Esp_aw_28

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
    Esp_call3(ESP_BIT(0x09, (ULONG)pESP->Free0, 0x800), (SHORT)(Rnd() << 4), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    Esp_call3(ESP_BIT(0x09, (ULONG)pESP->Free0 + ESP_TYPE(1, 0), 0x1000), (SHORT)(Rnd() << 4), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    Esp_call3(ESP_BIT(0x09, (ULONG)pESP->Free0 + ESP_TYPE(2, 0), 0xC00), (SHORT)(Rnd() << 4), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    pESP->Routine0 = 0x2A;
}

VOID Esp_2a(VOID)
{
    Esp_call3(ESP_BIT(0x09, (ULONG)pESP->Free0 + ESP_TYPE(3, 0), 0xC00), (SHORT)(Rnd() << 4), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    Esp_call3(ESP_BIT(0x09, (ULONG)pESP->Free0 + ESP_TYPE(4, 0), 0xA00), (SHORT)(Rnd() << 4), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    pESP->Routine0 = 0;
}

VOID Esp_2b(VOID)
{
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)

    pESP->Routine0 = 0;
    pESP->Routine1 = 0;
    pESP->Pos_y = (SHORT)ESP_GROUND_Y(pESP);
    pESP->Anm_cnt = 0x1E;
    pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
    pESP->Anm_time = pAnm->Time;
    pESP->Be_flg &= 0xFFFD;
}

VOID Esp_2c(VOID)
{
    VECTOR vec;   // sound position copied from the effect's Pos
    ULONG code;   // sound code: Free3 in the high half, 1 in the low half

    pESP->Free0 = 0x23;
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
    VECTOR vec;   // sound position copied from the effect's Pos
    ULONG code;   // sound code: Free3 in the high half, 1 in the low half
    LONG spd;     // Speed_x before it is negated

    pESP->Free1 = 0x23;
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
    ESP_WORK* pEsp;   // local alias of pESP

    pEsp = pESP;
    pEsp->Add_y = 0;
    pEsp->Free0 = 0;
    pEsp->Speed_y = 0;
    pESP->Routine0 = 0x13;
    pESP->Routine1 = 0x1D;
    pESP->Speed_x = 0xB4;
    pESP->Add_x = (CHAR)(-10 - (Rnd() % 11));
    pESP->Padd1 = (SHORT)((Rnd() % 8) + 0x26);
    pESP->Free3 &= 0xFFFE;
}

// Esp_2f attack boxes, copied to the stack since Pos_em_at_ck changes R_x/Half_R_z; only [0] is used
const ATTACK_WORK Esp_aw_2f[2] =
{
    { -2000, 0, 1000, 500 },   // 0 //
    { -1000, 0, 500, 250 }     // 1 //
};

VOID Esp_2f(VOID)
{
    VECTOR tvec;       // effect position for the sound and attack probes
    LONG type_raw;     // (Type - ESP_TYPE(4, 1)) * 0xA00, the per-type offset of the spawn codes
    ESP_WORK* pEsp;    // local alias of pESP
    ULONG type_off;    // type_raw masked to 16 bits
    ULONG call_base;   // type_off + 0x1700, base of the first and third spawn codes
    ATTACK_WORK_PAIR Aw; // the whole table is copied to the stack at entry

    Aw = *(ATTACK_WORK_PAIR*)Esp_aw_2f;
    switch (pESP->Free3)
    {
    case 0:
        type_raw = (LONG)(pESP->Type - ESP_TYPE(4, 1)) * 0xA00;
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        pESP->Be_flg = 0x8400;
        pESP->Routine0 = 0;
        pESP->Routine1 = 0x2F;
        if (pESP->Type == ESP_TYPE(4, 1))
        {
            Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x11, SE_3D), &tvec);
            Pos_em_at_ck(&tvec, pESP->DirY, &Aw.Tbl[pESP->Type - ESP_TYPE(4, 1)], 0x10020000 | ITEM_09);
            tvec.vy += 900;
            Pos_em_at_ck(&tvec, pESP->DirY, &Aw.Tbl[pESP->Type - ESP_TYPE(4, 1)], 0x10020000 | ITEM_09);
        }
        else
        {
            Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x14, SE_3D), &tvec);
        }
        if (pESP->Free2 == 0xFF)
        {
            pESP->Pos_y += -0x1D6;
        }
        type_off = (ULONG)type_raw & 0xFFFF;
        call_base = type_off + 0x1700;
        Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 3), call_base), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        Esp_call3(ESP_BIT(0x04, ESP_TYPE(4, 1), type_off + 0x1F00), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        Esp_call3(ESP_BIT(0x04, ESP_TYPE(5, 3), call_base), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        pESP->Free3 = 1;
        break;
    case 1:
        pESP->Free3 = 2;
        break;
    case 2:
        pESP->Free3 = 3;
        break;
    case 3:
        pESP->Free3 = 4;
        break;
    case 4:
        if (pESP->Free2 == 0xFF)
        {
            pESP->Pos_y += -600;
        }
        Esp_call3(ESP_BIT(0x04, ESP_TYPE(5, 2), 0x2700), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        pEsp = pESP;
        pEsp->Routine1 = 0;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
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
    VECTOR tvec;   // saved t[] translation, written back at the end after its y is adjusted
    ATTACK_WORK_PAIR Aw; // the whole table is copied to the stack at entry
    ESP_WORK* pEsp;   // local alias of pESP

    Aw = *(ATTACK_WORK_PAIR*)Esp_aw_30;
    pEsp = pESP;
    switch (pEsp->Free3)
    {
    case 0:
        // t[] is saved in tvec and written back at the end. the vy adjustments below change this saved copy,
        // not the position passed to Pos_em_at_ck
        tvec.vx = pEsp->t[0];
        tvec.vy = pEsp->t[1];
        tvec.vz = pEsp->t[2];
        pEsp->t[0] = pEsp->Pos_x;
        pEsp->t[1] = pEsp->Pos_y;
        pEsp->t[2] = pEsp->Pos_z;
        pEsp->Free3 = 1;
        pEsp->Be_flg = 0x8000;
        pEsp->Routine0 = 0;
        pESP->Routine1 = 0x30;
        Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x12, SE_3D), (VECTOR*)pESP->t);
        if ((pESP->Be_flg & 0x80) == 0)
        {
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &Aw.Tbl[0], 0x20000 | ITEM_10);
            tvec.vy += 1800;
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &Aw.Tbl[0], 0x20000 | ITEM_10);
            tvec.vy += 1800;
            Esp_call3(ESP_BIT(0x04, ESP_TYPE(4, 1), 0x2800), 0, (MATRIX*)pESP->m, NULL);
            Esp_call3(ESP_BIT(0x04, ESP_TYPE(5, 3), 0x2700), 0, (MATRIX*)pESP->m, NULL);

            {
                UCHAR ret;   // slot of the spark just spawned (0xFF = pool full)

                ret = Esp_call3(ESP_BIT(0x05, ESP_TYPE(5, 0), ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00), (SHORT)(pESP->DirY + Rnd() % 40), (MATRIX*)pESP->m, NULL);
                if (ret < 0xFF)
                {
                    Esp[ret].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[ret].Add_y += (CHAR)(Rnd() % 8);
                    Esp[ret].Padd2 = 1;
                }
            }
            {
                UCHAR ret;   // slot of the spark just spawned (0xFF = pool full)

                ret = Esp_call3(ESP_BIT(0x05, ESP_TYPE(5, 0), ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00), (SHORT)(pESP->DirY + Rnd() % 80 + 400), (MATRIX*)pESP->m, NULL);
                if (ret < 0xFF)
                {
                    Esp[ret].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[ret].Add_y += (CHAR)(Rnd() % 8);
                    Esp[ret].Padd2 = 1;
                }
            }
            {
                UCHAR ret;   // slot of the spark just spawned (0xFF = pool full)

                ret = Esp_call3(ESP_BIT(0x05, ESP_TYPE(5, 0), ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00), (SHORT)(pESP->DirY + Rnd() % 80 - 400), (MATRIX*)pESP->m, NULL);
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
            Esp_call3(ESP_BIT(0x04, ESP_TYPE(4, 1), 0x2800), 0, (MATRIX*)pESP->m, NULL);
            Esp_call3(ESP_BIT(0x04, ESP_TYPE(5, 3), 0x2700), 0, (MATRIX*)pESP->m, NULL);
        }
        pESP->t[0] = tvec.vx;
        pESP->t[1] = tvec.vy;
        pESP->t[2] = tvec.vz;
        break;
    case 1:
        pEsp->Routine1 = 0;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
        break;
    }
}

VOID Esp_31(VOID)
{
    VECTOR tvec;   // effect position for the sound and attack probes
    ATTACK_WORK_PAIR Aw; // the whole table is copied to the stack at entry, as in Esp_30

    Aw = *(ATTACK_WORK_PAIR*)Esp_aw_30;
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    switch (pESP->Free3)
    {
    case 0:
        pESP->Free3 = 1;
        pESP->Be_flg = 0x8403;
        pESP->Routine0 = 0;
        pESP->Routine1 = 0x31;
        Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x13, SE_3D), &tvec);
        if (!(pESP->Be_flg & 0x80))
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
        if (pESP->Free2 == 0xFF)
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
        Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 1), 0x2000), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        Esp_call3(ESP_BIT(0x04, ESP_TYPE(4, 1), 0x2000), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        Esp_call3(ESP_BIT(0x04, ESP_TYPE(5, 3), 0x1800), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        break;
    case 1:
        pESP->Free3 = 2;
        if (pESP->Free2 == 0xFF)
        {
            pESP->Pos_y -= 600;
        }
        Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 3), 0x2000), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        if (pESP->Free2 == 0xFF)
        {
            pESP->Pos_y -= 470;
        }
        break;
    case 2:
        pESP->Free3 = 3;
        if (pESP->Free2 == 0xFF)
        {
            pESP->Pos_y -= 600;
        }
        Esp_call3(ESP_BIT(0x03, ESP_TYPE(4, 2), 0x2000), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        break;
    case 3:
        pESP->Free3 = 4;
        if (pESP->Free2 == 0xFF)
        {
            pESP->Pos_y -= 600;
        }
        Esp_call3(ESP_BIT(0x04, ESP_TYPE(5, 1), 0x2800), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        break;
    case 4:
        if (pESP->Free2 == 0xFF)
        {
            pESP->Pos_y -= 600;
        }
        Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 1), 0x2000), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        pESP->Be_flg = (pESP->Routine0 = (pESP->Routine1 = 0));
        break;
    }
}

VOID Esp_32(VOID)
{
    ESP_WORK* pEsp;   // local alias of pESP

    pESP->Free0 = 0x40;
    pEsp = pESP;
    pEsp->Add_x = 0;
    pEsp->Free1 = 0;
    pEsp->Speed_x = 0;
    pESP->Free3 &= 0xFFFD;
}

VOID Esp_33(VOID)
{
    VECTOR tvec;   // probe position copied from the effect's Pos

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    Snd_se_stad(SE_STAD(SE_BANK_ENEMY, 0x06, SE_3D), &tvec);
    Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 1), 0x1400), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
    {
        ESP_WORK* pEsp = pESP;   // local alias of pESP

        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK* pEsp = pESP;   // local alias of pESP

        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
        *(ULONG*)&pEsp->Routine0 = 0; // Routine0, Routine1, Free0 and Free1 are one word
    }
}

VOID Esp_34(VOID)
{
    VECTOR tvec;   // probe position copied from the effect's Pos

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    Snd_se_stad(SE_STAD(SE_BANK_ENEMY, 0x04, SE_3D), &tvec);
    pESP->Anm_cnt = 0x0D;
    pESP->Anm_time = 2;
    Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 1), 0x2800), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
    {
        ESP_WORK* pEsp = pESP;   // local alias of pESP

        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK* pEsp = pESP;   // local alias of pESP

        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
        pEsp->Be_flg = 0xB001;
        *(ULONG*)&pEsp->Routine0 = 0; // Routine0, Routine1, Free0 and Free1 are one word
    }
}

VOID Esp_35(VOID)
{
    VECTOR tvec;      // probe position copied from the effect's Pos
    LONG ground;      // water height first, then the ground height
    ENEMY_WORK* pl;   // player or sub-player hit by Pos_pl_at_ck (0 = none)
    ULONG code;       // SE code (enemy bank sound 0x06 or 0x16), or-ed with SE_3D
    UCHAR idx;        // routine index: Free0 when the ground height changed, else Free1

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (ground != 0 && ground < pESP->Pos_y)
    {
        ESP_TBLJ_CALL(pESP->Free0);
    }
    else
    {
        ground = Sca_get_ground(&tvec, 2, 0x2000, 0);
        pl = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 500, 5);
        if (pl != 0)
        {
            code = SE_STAD(SE_BANK_ENEMY, 0x06, SE_2D);
            if (pl->Be_flg & EM_BE_SND_RELATED)
            {
                code = SE_STAD(SE_BANK_ENEMY, 0x16, SE_2D);
            }
            Snd_se_stad(code | SE_3D, &tvec);
            if (pl->Id <= 0xF)
            {
                Pad_vib_set0(8, 0);
                Pad_vib_fade_set(0xE, 0xB4, 0x3C, 0);
            }
        }
        else if (tvec.vy > ground)
        {
            ESP_TBLJ_CALL(pESP->Free0);
        }
        else
        {
            if (Ground_in_flg != 0)
            {
                idx = (ground != ESP_GROUND_Y(pESP)) ? pESP->Free0 : pESP->Free1;
                ESP_TBLJ_CALL(idx);
            }
            ESP_GROUND_Y(pESP) = ground;
        }
    }
}

VOID Esp_36(VOID)
{
    Esp_10();
    pESP->Routine1 = 0x38;
    pESP->Cdir_y = (SHORT)pESP->Free3;
}

VOID Esp_37(VOID)
{
    if ((SCHAR)pESP->Padd0 < 0x14)
    {
        USHORT tx;   // Transx read as a USHORT
        USHORT ty;   // Transy read as a USHORT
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
        USHORT tx;   // Transx read as a USHORT
        USHORT ty;   // Transy read as a USHORT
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
    VECTOR tvec;      // probe position copied from the effect's Pos
    LONG ground;      // water height first, then the ground height
    ENEMY_WORK* pl;   // player or sub-player hit by Pos_pl_at_ck (0 = none)
    UCHAR idx;        // routine index: Free0 when the ground height changed, else Free1

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    pl = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 600, 0x14);
    if (pl != 0)
    {
        if (pl->Id < 0x10)
        {
            if ((pESP->Type & ESP_TYPE(0, 1)) != 0)
            {
                G.Player.Damage_cnt |= 0x80;
                G.Player.Poison_timer = 0x1518;
                G.Player.Poison_down = 0x1E;
            }
            Pad_vib_set0(8, 0);
            Pad_vib_fade_set(0xE, 0xB4, 0x3C, 0);
        }
        else if ((pESP->Type & ESP_TYPE(0, 1)) != 0)
        {
            G.SaveData.Dummy1[1] |= 1;
        }
        ESP_TBLJ_CALL(pESP->Free0);
    }
    else
    {
        // ground holds the water height first, then the ground probe result
        ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
        if (ground != 0 && ground < pESP->Pos_y)
        {
            Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 1), 0x2800), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
            ESP_TBLJ_CALL(pESP->Free0);
        }
        else
        {
            tvec.vx = pESP->Pos_x;
            tvec.vy = pESP->Pos_y + 700;
            tvec.vz = pESP->Pos_z;
            ground = Sca_get_ground(&tvec, 2, 0x2000, 0);
            if (tvec.vy > ground)
            {
                Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 1), 0x2800), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
                ESP_TBLJ_CALL(pESP->Free0);
            }
            else
            {
                if (Ground_in_flg != 0)
                {
                    idx = (ground != ESP_GROUND_Y(pESP)) ? pESP->Free0 : pESP->Free1;
                    ESP_TBLJ_CALL(idx);
                }
                ESP_GROUND_Y(pESP) = ground;
            }
        }
    }
}

VOID Esp_39(VOID)
{
    VECTOR tvec;            // probe position copied from the effect's Pos
    USHORT mag;             // Mag before the 30% growth
    register LONG ground;   // ground height under the effect (Sca_get_ground)
    register LONG water;    // water surface height at the effect (0 = no water)
    LONG trans_x; // Transx widened to int for the signed "/ 10" below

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
    ground = Sca_get_ground(&tvec, 2, 0x2000, 0);
    if (ground < tvec.vy)
    {
        pESP->Add_y = 0;
        pESP->Speed_y = 0;
    }
    if (pESP->Transy > 0x1000)
    {
        pESP->Routine0 = 0;
        pESP->Routine1 = 0x39;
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
    LONG r;           // random draw for the Padd1 timer
    ESP_WORK* pEsp;   // local alias of pESP

    pEsp = pESP;
    switch ((SCHAR)pESP->Padd0)
    {
    case 0:
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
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
    LONG r;   // random draw for the Padd1 timer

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
    VECTOR tvec;   // probe position copied from the effect's Pos
    ATTACK_WORK Aw; // copied from Esp_aw_18 but not read in this routine
    ENEMY_WORK* pl;   // player or sub-player hit by Pos_pl_at_ck (0 = none)

    Aw = Esp_aw_18;
    if (pESP->Anm_cnt > 5)
    {
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        pl = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 500, 5);
        if (pl != 0)
        {
            Snd_se_stad(SE_STAD(SE_BANK_ENEMY, 0x1D, SE_3D), &tvec);
            Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 1), 0x2000), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
            if (pl->Id < 0x10)
            {
                Pad_vib_set0(8, 0);
                Pad_vib_fade_set(0xE, 0xB4, 0x3C, 0);
            }
        }
    }
}

VOID Esp_3e(VOID)
{
    SVECTOR svec[3]; // only [0] is used
    LONG count;       // sparks left to spawn (starts at ESP_3E_SPARKS)
    UCHAR ret;        // slot returned by Esp_call3 (0xFF = pool full)
    ESP_WORK* pNew;   // spark slot just spawned
    ESP_WORK* self;   // local alias of pESP

    Game.Plight_flg = 1;
    svec[0].vx = pESP->Hot_x;
    svec[0].vy = pESP->Hot_y;
    svec[0].vz = pESP->Hot_z;
    count = ESP_3E_SPARKS;
    do
    {
        count--;
        ret = Esp_call3(ESP_BIT(0x06, ESP_TYPE(4, 0), 0x2000), pESP->DirY, (MATRIX*)pESP->m, &svec[0]);
        if (ret < 0xFF)
        {
            pNew = &Esp[ret];
            pNew->Cdir_y = (SHORT)((Rnd() % 50) * 40 - 1000);
            pNew->Cdir_z = (SHORT)((Rnd() & 2) != 0 ? 0x400 : 0xC00);
        }
        else
        {
            count = 0;
        }
        svec[0].vy += 0x1B0;
    } while (count != 0);
    self = pESP;
    self->Routine1 = 0;
    self->Routine0 = 0;
    self->Be_flg = 0;
}

VOID Esp_3f(VOID)
{
    VECTOR tvec;   // probe position copied from the effect's Pos

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    Sca_get_ground(&tvec, 2, 0x80, 1);
    if (Ground_in_flg != 0)
    {
        pESP->Be_flg &= 0xDFFF;
    }
}

VOID Esp_40(VOID)
{
    ESP_WORK* p = pESP;   // local alias of pESP

    p->Add_y = 0;
    p->Free0 = 0;
    p->Speed_y = 0;
    p->Pos_y = (SHORT)ESP_GROUND_Y(p);
    pESP->Routine1 = 0;
    pESP->Free3 &= 0xFFFE;
}

VOID Esp_41(VOID)
{
    SHORT v;           // new random size (Mag minus 0..90)
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)

    if (pESP->Free1 != 0)
    {
        pESP->Free1--;
        if (pESP->Free1 == 0)
        {
            pESP->Be_flg |= 0x2003;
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
        pESP->Be_flg &= 0xDFFC;
        pESP->Free1 = (UCHAR)(Rnd() % 50 + 50);
    }
}

VOID Esp_42(VOID)
{
    USHORT tx;   // Transx read as a USHORT
    USHORT ty;   // Transy read as a USHORT
    LONG iy;     // ty widened to LONG for the signed divide

    if ((LONG)G.Player.Pos_y + G.Player.Atd[0].Ofs_y - 1000 < (LONG)pESP->Pos_y)
    {
        ESP_TBLJ_CALL(pESP->Free0);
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
    LONG water;       // water surface height at the effect (0 = no water)
    LONG ret;         // slot of the effect just spawned (0xFF = pool full)
    ESP_WORK* pEsp;   // local alias of pESP

    water = Water_ck(pESP->Pos_x, pESP->Pos_z);
    pEsp = pESP;
    if (pEsp->Pos_y < water)
    {
        pEsp->Routine1 = 0;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
        ret = Esp_call3(ESP_BIT(0x0F, ESP_TYPE(1, 0), (LONG)pESP->Mag * 0x8C / 100), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        if (ret < 0xFF)
        {
            Esp[ret].Free0 = 3;
        }
    }
}

VOID Esp_44(VOID)
{
    VECTOR tvec;   // probe position copied from the effect's Pos
    register LONG ground; // Oba_ck_em_at hit, Water_ck level and Sca_get_ground result
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)
    LONG py;           // Pos_y copy; 1 << floor number is passed as Oba_ck_em_at's half-height H
    LONG rnd_a;        // random draw for the first spark's size
    LONG rnd_b;        // random draw for the first spark's direction
    LONG rnd_c;        // random draw for the second spark's size
    LONG rnd_d;        // random draw for the second spark's direction
    LONG dir_a;        // direction offset of the first spark
    LONG dir_b;        // direction offset of the second spark
    ULONG code_a;      // spawn code of the first spark
    ULONG code_b;      // spawn code of the second spark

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
            Pad_vib_fade_set(4, 0x78, 0x14, 0);
        }
        pESP->Anm_cnt = 0xB;
        pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
        pESP->Anm_time = pAnm->Time;
        {
            ESP_WORK* pEsp = pESP;   // local alias of pESP
            ESP_WORK* pEsp2;         // second local alias of pESP

            pEsp->Routine1 = 0;
            pEsp->Routine0 = 0;
            pEsp->Transy = 0x1000;
            pEsp2 = pESP;
            pEsp2->Speed_y = 0;
            pEsp2->Add_y = 0;
        }

        // two sparks at random offsets around DirY
        rnd_a = Rnd();
        code_a = ESP_BIT(0x1A, ESP_TYPE(0, 0), pESP->Mag + (rnd_a % 8) * 0x80);
        rnd_b = Rnd();
        dir_a = (rnd_b % 10) * 12 - 624;
        Esp_call3(code_a, (SHORT)(pESP->DirY - dir_a), (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);

        rnd_c = Rnd();
        code_b = ESP_BIT(0x1A, ESP_TYPE(0, 0), pESP->Mag + (rnd_c % 8) * 0x80);
        rnd_d = Rnd();
        dir_b = (rnd_d % 10) * 12 + 0xD90;
        Esp_call3(code_b, (SHORT)(pESP->DirY + dir_b), (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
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
                ESP_WORK* pEsp = pESP;   // local alias of pESP
                ESP_WORK* pEsp2;         // second local alias of pESP

                pEsp->Routine1 = 0;
                pEsp->Routine0 = 0;
                pEsp->Transy = 0x1000;
                pEsp2 = pESP;
                pEsp2->Speed_y = 0;
                pEsp2->Add_y = 0;
            }
        }
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        ground = Sca_get_ground(&tvec, 2, 0x2000, 1);
        if (ground < pESP->Pos_y)
        {
            pESP->Anm_cnt = 8;
            pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
            pESP->Anm_time = pAnm->Time;
            {
                ESP_WORK* pEsp = pESP;   // local alias of pESP
                ESP_WORK* pEsp2;         // second local alias of pESP

                pEsp->Routine1 = 0;
                pEsp->Routine0 = 0;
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
    UCHAR type;       // Type with the low 3 bits cleared (spark variant base)
    ULONG code1;      // spawn code of the first spark
    ULONG code2;      // spawn code of the second spark
    ULONG code3;      // spawn code of the third spark
    SHORT dir;        // random direction of the spark being spawned
    ESP_WORK* self;   // local alias of pESP

    type = pESP->Type & ESP_TYPE_CLUT;
    if (pESP->Free0 != 0)
    {
        if (pESP->Free0 != 1)
        {
            return;
        }
    }
    else
    {
        pESP->Be_flg = 0x8002;
        pESP->Free0 = 1;
        pESP->Free1 = 0x5A;
    }
    if (pESP->Free1 != 0)
    {
        // three sparks, each drawing its type random first, then its direction random
        code1 = ESP_BIT(0x26, Rnd() % 3 + type, pESP->Mag);
        dir = (SHORT)(pESP->DirY + (Rnd() % 30) * 400);
        Esp_call3(code1, dir, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        code2 = ESP_BIT(0x26, Rnd() % 3 + type, pESP->Mag);
        dir = (SHORT)(pESP->DirY + (Rnd() % 30) * 400);
        Esp_call3(code2, dir, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        code3 = ESP_BIT(0x26, Rnd() % 3 + type, pESP->Mag);
        dir = (SHORT)(pESP->DirY + (Rnd() % 30) * 400);
        Esp_call3(code3, dir, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        if (pESP->Free1 < 0x41)
        {
            pESP->Mag = (USHORT)((pESP->Mag * 0x3BB) / 1000);
        }
        pESP->Free1--;
    }
    else
    {
        self = pESP;
        self->Routine1 = 0;
        self->Routine0 = 0;
        self->Be_flg = 0;
    }
}

const ATTACK_WORK Esp_aw_46 = { -1400, 0, 400, 200 };    // Esp_46 attack box

VOID Esp_46(VOID)
{
    VECTOR tvec;       // probe position copied from the effect's Pos
    ATTACK_WORK Aw;    // attack volume copied from Esp_aw_46
    LONG water;        // water surface height at the effect (0 = no water)
    LONG ground;       // ground height under the effect (Sca_get_ground)
    ULONG hit;         // Pos_em_at_ck result (nonzero = an enemy was struck)
    LONG kind;         // landing outcome: 0 none, 1 ground, 2 enemy hit, 3 water
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)
    ESP_WORK* pEsp;    // local alias of pESP
    MATRIX* id_mtx;    // identity matrix for the spawned effects

    Aw = Esp_aw_46;
    pESP->Free0--;
    if (pESP->Free0 == 0)
    {
        pESP->Add_y = (CHAR)-10;
    }
    if (pESP->Free1 != 0)
    {
        if (pESP->Free0 == 3)
        {
            // kind is left unset on this path; the later read sees an uninitialized value
            id_mtx = (MATRIX*)&GsIDMATRIX;
            Esp_call3(ESP_BIT(0x04, ESP_TYPE(4, 1), 0x2000), 0, id_mtx, (SVECTOR*)&pESP->Pos_x);
            if (kind == 2)
            {
                Esp_call3(ESP_BIT(0x05, ESP_TYPE(6, 0), (ULONG)((Rnd() % 5) * 100 + 0x2100)), 0, id_mtx, (SVECTOR*)&pESP->Pos_x);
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
            Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 1), 0x2000), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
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
        ground = Sca_get_ground(&tvec, 2, 0x2000, 0);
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
            pESP->Free1 = 1;
        }
    }
}

VOID Esp_47(VOID)
{
    ESP_WORK* pSelf;   // the emitting effect; restored to pESP at the end
    LONG below;        // nonzero when the spawned effect is under the water or ground surface
    ESP_WORK* pCur;    // spawned effect used for the surface comparison
    ESP_WORK* pNew;    // spawned effect that is zeroed on landing
    VECTOR tvec;       // probe position copied from the effect's Pos
    LONG water;        // water surface height at the effect (0 = no water)
    LONG ground;       // ground height under the effect (Sca_get_ground)
    UCHAR ret;         // slot of the spawned effect (0xFF = pool full)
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
            ret = Esp_call3(ESP_BIT(0x1C, ESP_TYPE(2, 0), (ULONG)pSelf->Mag), pSelf->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pSelf->Hot_x);
            if (ret < 0xFF)
            {
                pESP = &Esp[ret];
                cnt0 = flg;
                do
                {
                    Esp_pos(1);
                    pESP->Free3 = 0;
                } while (--cnt0 != 0);
                pESP->Be_flg = 0xB003;
                pESP->Free3 = 6;
                pESP->Routine0 = 0;
                pESP->Routine1 = 0x44;
                tvec.vx = pESP->Pos_x;
                tvec.vy = pESP->Pos_y;
                tvec.vz = pESP->Pos_z;
                water = Water_ck(pESP->Pos_x, pESP->Pos_z);
                ground = Sca_get_ground(&tvec, 2, 0x2000, 1);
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
                    pNew->Routine1 = 0;
                    pNew->Routine0 = 0;
                    pNew->Transy = 0x1000;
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
    pSelf->Routine0 = 0x55;
    pSelf->Be_flg = 0x8000;
    pESP->Routine1 = 0;
}

VOID Esp_48(VOID)
{
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)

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
        pESP->Routine0 = 0;
    }
}

VOID Esp_4a(VOID)
{
    UCHAR type;       // Type of the effect; its high bits become the spawn type
    LONG n;           // sparks left to spawn
    LONG dir;         // random direction of the spark being spawned
    ULONG code;       // spawn code: Mag with effect id 0x1A
    ESP_WORK* pEsp;   // local alias of pESP

    type = pESP->Type;
    n = 10;
    do
    {
        n--;
        dir = (SHORT)(pESP->DirY + (Rnd() % 30) * 400);
        code = ESP_BIT(0x1A, ESP_TYPE(0, 0), pESP->Mag);
        Esp_call3(ESP_BIT(0x00, (ULONG)type & ESP_TYPE_CLUT, 0) | code, dir, (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    } while (n != 0);
    pEsp = pESP;
    pEsp->Routine1 = 0;
    pEsp->Routine0 = 0;
    pEsp->Be_flg = 0;
}

VOID Esp_4b(VOID)
{
    register UCHAR ret;        // slot of the copy just spawned (0xFF = pool full)
    register ESP_WORK* pNew;   // slot of the copy just spawned (the Esp_call3 result is also cast to a pointer)

    if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_ESP4B_END))
    {
        // Free4 counts up; the slot is killed when it reaches 0x5B
        if (++pESP->Free4 >= 0x5B)
        {
            pESP->Be_flg = (pESP->Routine0 = (pESP->Routine1 = 0));
        }
        else if (!(pESP->Free3 % 5))
        {
            // Transx decays to 80%
            pESP->Transx = (pESP->Transx * 80) / 100;
            pNew = (ESP_WORK*)Esp_call3(ESP_BIT(pESP->Id, ESP_TYPE(1, 0), pESP->Mag), pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
            if (((ULONG)pNew & 0xFF) < 0xFF)
            {
                pNew = &Esp[(ULONG)pNew & 0xFF];
                pNew->Be_flg = 0xB803;
                pNew->Transx = pESP->Transx;
            }
        }
    }
    else
    {
        pESP->Be_flg = 0x8000;
        if (!(pESP->Free3 % 5))
        {
            ret = Esp_call3(ESP_BIT(pESP->Id, ESP_TYPE(1, 0), pESP->Mag), pESP->DirY, pESP->pMat, (SVECTOR*)&pESP->Hot_x);
            if (ret < 0xFF)
            {
                Esp[ret].Be_flg = 0xB803;
            }
        }
    }
    pESP->Free3++;
}

VOID Esp_4c(VOID)
{
    VECTOR tvec;      // probe position copied from the effect's Pos
    ENEMY_WORK* pl;   // player or sub-player hit by Pos_pl_at_ck (0 = none)

    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    pl = (ENEMY_WORK*)Pos_pl_at_ck(&tvec, 300, 5);
    if (pl != 0)
    {
        if (pl->Id < 0x10)
        {
            G.Player.Poison_timer = 0x1518;
            G.Player.Poison_down = 0x1E;
            Pad_vib_set0(8, 0);
            Pad_vib_fade_set(0xE, 0xB4, 0x3C, 0);
        }
        else
        {
            G.SaveData.Dummy1[1] |= 1;
        }
        Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 1), 0x2000), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
    }
}

VOID Esp_4d(VOID)
{
    SVECTOR svec;     // spawn position (Hot_*); y is stepped by Mag/15 after each pair of sparks
    UCHAR type;       // Type with the low 3 bits cleared (spark variant base)
    ULONG code1;      // spawn code of spark 1
    ULONG code2;      // spawn code of spark 2
    ULONG code3;      // spawn code of spark 3
    ULONG code4;      // spawn code of spark 4
    ULONG code5;      // spawn code of spark 5
    ULONG code6;      // spawn code of spark 6
    LONG a1;          // random draw for the size jitter of spark 1
    LONG a2;          // random draw for the size jitter of spark 2
    LONG a3;          // random draw for the size jitter of spark 3
    LONG a4;          // random draw for the size jitter of spark 4
    LONG a5;          // random draw for the size jitter of spark 5
    LONG a6;          // random draw for the size jitter of spark 6
    SHORT dir;        // spark direction (DirY plus or minus a random step)
    USHORT mag;       // Mag reread for each spark
    LONG m15;         // Mag as LONG for the /15 y step between spark pairs
    LONG step;        // random direction step of the spark being spawned
    ESP_WORK* self;   // local alias of pESP

    type = (ULONG)pESP->Type & ESP_TYPE_CLUT;
    svec.vx = pESP->Hot_x;
    svec.vy = pESP->Hot_y;
    svec.vz = pESP->Hot_z;

    a1 = Rnd();
    mag = pESP->Mag;
    code1 = ESP_BIT(0x1A, type, (ULONG)((LONG)(mag * 0x3C) / 100 + (a1 % 8) * 0x80));
    step = (Rnd() % 10) * 12 - 624;
    dir = (SHORT)(pESP->DirY - step);
    Esp_call3(code1, dir, (MATRIX*)pESP->pMat, &svec);
    a2 = Rnd();
    mag = pESP->Mag;
    code2 = ESP_BIT(0x1A, type, (ULONG)((LONG)(mag * 0x3C) / 100 + (a2 % 8) * 0x80));
    step = (Rnd() % 10) * 12 + 0xD90;
    dir = (SHORT)(pESP->DirY + step);
    Esp_call3(code2, dir, (MATRIX*)pESP->pMat, &svec);
    m15 = pESP->Mag;
    svec.vy += (SHORT)(m15 / 15);

    a3 = Rnd();
    mag = pESP->Mag;
    code3 = ESP_BIT(0x1A, type, (ULONG)((LONG)(mag * 0x50) / 100 + (a3 % 8) * 0x80));
    step = (Rnd() % 10) * 12 - 624;
    dir = (SHORT)(pESP->DirY - step);
    Esp_call3(code3, dir, (MATRIX*)pESP->pMat, &svec);
    a4 = Rnd();
    mag = pESP->Mag;
    code4 = ESP_BIT(0x1A, type, (ULONG)((LONG)(mag * 0x50) / 100 + (a4 % 8) * 0x80));
    step = (Rnd() % 10) * 12 + 0xD90;
    dir = (SHORT)(pESP->DirY + step);
    Esp_call3(code4, dir, (MATRIX*)pESP->pMat, &svec);
    m15 = pESP->Mag;
    svec.vy += (SHORT)(m15 / 15);

    a5 = Rnd();
    mag = pESP->Mag;
    code5 = ESP_BIT(0x1A, type, (ULONG)((LONG)mag + (a5 % 8) * 0x80));
    step = (Rnd() % 10) * 12 - 624;
    dir = (SHORT)(pESP->DirY - step);
    Esp_call3(code5, dir, (MATRIX*)pESP->pMat, &svec);
    a6 = Rnd();
    mag = pESP->Mag;
    code6 = ESP_BIT(0x1A, type, (ULONG)((LONG)mag + (a6 % 8) * 0x80));
    step = (Rnd() % 10) * 12 + 0xD90;
    dir = (SHORT)(pESP->DirY + step);
    Esp_call3(code6, dir, (MATRIX*)pESP->pMat, &svec);

    self = pESP;
    self->Routine1 = 0;
    self->Routine0 = 0;
    self->Be_flg = 0;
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
    ENEMY_WORK* pl;   // player or sub-player hit by Pos_pl_at_ck (0 = none)
    ESP_WORK* pEsp;   // local alias of pESP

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
                Snd_se_stad(SE_STAD(SE_BANK_ENEMY, 0x1D, SE_3D), &tvec);
                tsvec.vx = (SHORT)((SHORT)tvec.vx - (SHORT)pl->Pos_x);
                tsvec.vy = (SHORT)((SHORT)tvec.vy - (SHORT)pl->Pos_y);
                tsvec.vz = (SHORT)((SHORT)tvec.vz - (SHORT)pl->Pos_z);
                Esp_call3(ESP_BIT(0x03, ESP_TYPE(7, 1), 0x1000), 0, (MATRIX*)&pl->M, &tsvec);
            }
            pEsp = pESP;
            pEsp->Routine1 = 0;
            pEsp->Routine0 = 0;
            pEsp->Be_flg = 0;
            if (pl->Id < 0x10)
            {
                Pad_vib_set0(8, 0);
                Pad_vib_fade_set(0xE, 0xB4, 0x3C, 0);
            }
        }
    }
}

VOID Esp_50(VOID)
{
    VECTOR tvec;       // probe position copied from the effect's Pos
    VECTOR mov;        // copied from Mov_* but never read (unused stack slot)
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)

    pESP->Transx = 0x1000;
    pESP->Transy = 0x1000;
    pESP->Anm_cnt = 10;
    pAnm = pESP->pAnmseq + pESP->Anm_cnt;
    pESP->Anm_time = pAnm->Time;
    pESP->Speed_x = 0;
    pESP->Add_x = 0;
    pESP->Speed_y = 0;
    pESP->Add_y = 0;
    pESP->Routine1 = 0;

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
        mov.vx = pESP->Mov_x; // copied but never read
        mov.vy = pESP->Mov_y;
        mov.vz = pESP->Mov_z;
        Snd_se_stad(SE_STAD(SE_BANK_ENEMY, 0x1D, SE_3D), &tvec);
        Esp_call3(ESP_BIT(0x04, ESP_TYPE(1, 1), 0x1800), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
        return;
    case 1:
        pESP->Padd0 = 3;
        pESP->Cdir_x = 0x400;
        pESP->Cdir_y = 0x800;
        pESP->Cdir_z = 0;
        break;
    case 2:
        pESP->Padd0 = 3;
        pESP->Cdir_x = 0xC00;
        pESP->Cdir_y = 0x800;
        pESP->Cdir_z = 0;
        break;
    default:
        return;
    }
}

VOID Esp_51(VOID)
{
    UCHAR ret;        // slot returned by Esp_call3 (0xFF = pool full)
    ESP_WORK* pNew;   // slot of the effect just spawned

    Esp_01();
    pESP->Cdir_y = 0x800;
    pESP->Cdir_z = 0x82;
    ret = Esp_call3(ESP_BIT((ULONG)pESP->Id, (ULONG)pESP->Type, pESP->Mag), pESP->DirY, (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    if (ret < 0xFF)
    {
        pNew = &Esp[ret];
        pNew->Routine0 = 1;
        pNew->Padd0 = 1;
        pNew->Cdir_x = 0x400;
        pNew->Cdir_y = 0x768;
        pNew->Cdir_z = 0xFC4;
    }
    ret = Esp_call3(ESP_BIT((ULONG)pESP->Id, (ULONG)pESP->Type, pESP->Mag), pESP->DirY, (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
    if (ret < 0xFF)
    {
        pNew = &Esp[ret];
        pNew->Routine0 = 1;
        pNew->Padd0 = 2;
        pNew->Cdir_x = 0xC00;
        pNew->Cdir_y = 0x898;
        pNew->Cdir_z = 0xFC4;
    }
}

VOID Esp_52(VOID)
{
    ULONG tp;          // Type with the low 3 bits cleared (variant base for the spawn codes)
    ESP_WORK* self;    // local alias of pESP
    ESP_WORK* pEsp0;   // local alias of pESP

    tp = (ULONG)pESP->Type & ESP_TYPE_CLUT;
    switch (pESP->Free0)
    {
    case 0:
        pEsp0 = pESP;
        pEsp0->Free0 = 1;
        pEsp0->Be_flg = 0x8002;
        pESP->Free3 = pESP->Hot_y;   // not read by this routine
        Esp_call3(ESP_BIT(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0xB4) / 100), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y - (SHORT)(((LONG)pESP->Mag * 300) / 0x1000));
        Esp_call3(ESP_BIT(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x96) / 100), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y - (SHORT)(((LONG)pESP->Mag * 0x122) / 0x1000));
        Esp_call3(ESP_BIT(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x78) / 100), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case 1:
        pESP->Free0 = 2;
        pESP->Hot_y = (SHORT)(pESP->Hot_y - (SHORT)(((LONG)pESP->Mag * 0x104) / 0x1000));
        Esp_call3(ESP_BIT(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x73) / 100), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y - (SHORT)(((LONG)pESP->Mag * 0xE6) / 0x1000));
        Esp_call3(ESP_BIT(0x1A, tp | ESP_TYPE(1, 0), (ULONG)pESP->Mag), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case 2:
        pESP->Free0 = 3;
        pESP->Hot_y = (SHORT)(pESP->Hot_y - (SHORT)(((LONG)pESP->Mag * 0xBE) / 0x1000));
        Esp_call3(ESP_BIT(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x5A) / 100), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case 3:
        pESP->Free0 = 4;
        pESP->Hot_y = (SHORT)(pESP->Hot_y + (SHORT)(((LONG)pESP->Mag * 0xBE) / 0x1000));
        Esp_call3(ESP_BIT(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x5A) / 100), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y + (SHORT)(((LONG)pESP->Mag * 0xE6) / 0x1000));
        Esp_call3(ESP_BIT(0x1A, tp | ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x69) / 100), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case 4:
        pESP->Hot_y = (SHORT)(pESP->Hot_y + (SHORT)(((LONG)pESP->Mag * 0x104) / 0x1000));
        Esp_call3(ESP_BIT(0x1A, (UCHAR)tp + ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x6E) / 100), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y + (SHORT)(((LONG)pESP->Mag * 0x122) / 0x1000));
        Esp_call3(ESP_BIT(0x1A, (UCHAR)tp + ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0x8C) / 100), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pESP->Hot_y = (SHORT)(pESP->Hot_y + (SHORT)(((LONG)pESP->Mag * 300) / 0x1000));
        Esp_call3(ESP_BIT(0x1A, (UCHAR)tp + ESP_TYPE(1, 0), ((LONG)pESP->Mag * 0xAA) / 100), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        Esp_call3(ESP_BIT(0x1A, (UCHAR)tp + ESP_TYPE(4, 0), (ULONG)pESP->Mag), pESP->DirY, (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        self = pESP;
        self->Routine1 = 0;
        self->Routine0 = 0;
        self->Be_flg = 0;
        break;
    }
}

VOID Esp_53(VOID)
{
    ESP_WORK* self;   // local alias of pESP
    LONG water;       // water surface height at the effect (0 = no water)

    water = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (water != 0 && water < pESP->Pos_y)
    {
        Esp_call3(ESP_BIT(0x1A, ESP_TYPE(5, 0), (ULONG)pESP->Mag), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
    }
    self = pESP;
    self->Routine1 = 0;
    self->Routine0 = 0;
    self->Be_flg = 0;
}

VOID Esp_54(VOID)
{
    ESP_WORK* self;   // local alias of pESP

    self = pESP;
    self->Routine1 = 0;
    self->Routine0 = 0;
    self->Be_flg = 0;
    Esp_call3(ESP_BIT(0x14, ESP_TYPE(0, 0), (ULONG)pESP->Mag), 0, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Pos_x);
}

VOID Esp_55(VOID)
{
    if ((pESP->Free3 & 3) == 0)
    {
        Esp_call3(ESP_BIT(0x1C, ESP_TYPE(2, 0), (ULONG)pESP->Mag), pESP->DirY, (MATRIX*)&GsIDMATRIX, (SVECTOR*)&pESP->Hot_x);
    }
    pESP->Free3++;
}

VOID Esp_56(VOID)
{
    ESP_WORK* pEsp;   // local alias of pESP

    switch (pESP->Free0)
    {
    case 0:
        Esp_call3(ESP_BIT(0x02, ESP_TYPE(6, 0), (ULONG)pESP->Mag), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case 1:
    case 3:
        Esp_call3(ESP_BIT(0x02, ESP_TYPE(6, 0), (ULONG)pESP->Mag), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        Esp_call3(ESP_BIT(0x02, ESP_TYPE(6, 0), (ULONG)pESP->Mag), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        break;
    case 6:
        Esp_call3(ESP_BIT(0x02, ESP_TYPE(6, 0), (ULONG)pESP->Mag), (SHORT)(pESP->DirY + (Rnd() % 30) * 400), (MATRIX*)pESP->pMat, (SVECTOR*)&pESP->Hot_x);
        pEsp = pESP;
        pEsp->Routine1 = 0;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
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
    VECTOR tvec;       // probe position copied from the effect's Pos
    LONG level;        // water height first, then the ground height
    SSEQUENCE* pAnm;   // animation step selected by Anm_cnt (its Time reloads Anm_time)

    level = Water_ck(pESP->Pos_x, pESP->Pos_z);
    if (level != 0 && level < pESP->Pos_y)
    {
        pESP->Anm_cnt = 8;
        pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
        pESP->Anm_time = pAnm->Time;
        pESP->Routine0 = pESP->Routine1 = 0;
        pESP->Speed_y = pESP->Add_y = 0;
        pESP->Pos_y = level;
    }
    else
    {
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        level = Sca_get_ground(&tvec, 2, 0x2000, 1);
        if (level < pESP->Pos_y)
        {
            pESP->Anm_cnt = 8;
            pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
            pESP->Anm_time = pAnm->Time;
            pESP->Routine0 = pESP->Routine1 = 0;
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

