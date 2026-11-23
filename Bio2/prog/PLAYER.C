/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PLAYER.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "PLAYER.H"
#include "CD.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "DEF\RND.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "OM.H"
#include "OMA.H"
#include "PAD.H"
#include "PL_WEP.H"
#include "PL_WEP2.H"
#include "SCA.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "STATUS.H"
#include "ST_SUB00.H"
#include "SUB.H"
#include "GAME.H"
#include "ROOM.H"
#include "SCE2.H"
#include "SPL.H"
#include "SPL_SCE.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\DIV_CK.H"
#include "SPL_TBL.H"

const UCHAR s_PLD_80010ec8[4] = "PLD";    // Cd_read file name (.rdata)

ULONG Pl_model_set(ENEMY_WORK* pEm, ULONG pData, UCHAR Tpage, UCHAR Clut)
{
    ULONG* pOfs;    // offset table at the head of the PLD data
    ULONG* pTmd_top;    // TMD header base before the +3 / +10 word skips
    ULONG  Mem;    // end of the TIM block, where the PartsWork area starts

    pOfs = (ULONG*)(pData + *(ULONG*)pData);
    pEm->pSeq_t_ptr = (ULONG*)(pData + pOfs[0]);
    pEm->pKan_t_ptr = (ULONG*)(pData + pOfs[1]);
    pEm->Clut = Clut;
    pEm->Tpage = Tpage;
    pEm->pTmd = (ULONG*)(pData + pOfs[2]);
    G.Cclut = Clut;
    G.Ctpage = Tpage;
    Mapping_tim((ULONG*)(pData + pOfs[3]));
    DrawSync(0);
    Mapping_tmd(1, pEm->pTmd, Tpage, Clut);
    pTmd_top = pEm->pTmd;
    pEm->pTmd = pTmd_top + 3;
    pEm->pTmd2 = pTmd_top + 10;
    Mem = pData + pOfs[3];
    pData = -(-(Mem + 4) + 4);
    PartsWork_link(pEm, PartsWork_set(pEm, Mem), pEm->pKan_t_ptr, 1);
    pEm->Parts0_pos_y = 0x1000;
    return pData;
}

USHORT Pld_no[16] =    // PLxx_PLD names (FILECODE.H), by enemy Id
{
    PL00_PLD,    // 0 //
    PL01_PLD,    // 1 //
    PL02_PLD,    // 2 //
    PL03_PLD,    // 3 //
    PL04_PLD,    // 4 //
    PL05_PLD,    // 5 //
    PL06_PLD,    // 6 //
    PL07_PLD,    // 7 //
    PL08_PLD,    // 8 //
    PL09_PLD,    // 9 //
    PL0A_PLD,    // 10 //
    PL0B_PLD,    // 11 //
    PL0C_PLD,    // 12 //
    PL0D_PLD,    // 13 //
    PL0E_PLD,    // 14 //
    PL0F_PLD     // 15 //
};

UCHAR Pl_neck_timer = 0x2D;    // neck-animation retrigger countdown

UCHAR Pl_poison_tint = 0x00;   // poison tint level (0..0x40)

UCHAR Pld_name[40] = "d:/bio2/pl0/pld/pl00ch.pld";    // player model file path buffer

// Routine_0 dispatch table. Slot 8 holds the word 0x80700FB8, not a function address (it lies
// beyond the 2 MB of RAM); no code ever sets Routine_0 to 8, so the slot is never read.
PL_FUNC Pl_routine[9] =
{
    Pl_init,                // 0 //
    Pl_move,                // 1 //
    Pl_damage,              // 2 //
    Pl_die,                 // 3 //
    Spl_Scenario,           // 4 //
    Pl_Em_damage,           // 5 //
    Pl_Em_die,              // 6 //
    Pl_dead,                // 7 //
    (PL_FUNC)0x80700FB8     // 8 //
};

PL_FUNC Pl_mv_pad[12] =    // pad-input move dispatch table
{
    pl_mv00_pad,    // 0 //
    pl_mv01_pad,    // 1 //
    pl_mv02_pad,    // 2 //
    pl_mv03_pad,    // 3 //
    pl_mv04_pad,    // 4 //
    pl_mv05_pad,    // 5 //
    pl_mv06_pad,    // 6 //
    pl_mv07_pad,    // 7 //
    pl_mv08_pad,    // 8 //
    pl_mv09_pad,    // 9 //
    pl_mv0a_pad,    // 10 //
    pl_mv0b_pad     // 11 //
};

VOID Player_set(ENEMY_WORK* pEm)
{
    INT tbl_ofs;    // byte offset of the PL_DATA_TBL inside the PLD file
    INT kan_ofs;    // offset of the joint (Kan) table from Cd_top
    INT Tim_ofs;    // offset of the TIM block; everything before it is copied to Cd_top
    ULONG* pTmd_top;    // TMD header base before the +3 / +10 word skips
    PARTS_W* pParts;    // player parts array
    ULONG ck_res;    // Flg_ck result
    UCHAR* Jh_top;    // work area of the Jh sub-model, carved out of Mem for Id 14 and 10 only
    UCHAR* Mem = (UCHAR*)PLDFile;    // load buffer: word table, then data
    UCHAR* Cd_top = (UCHAR*)(PLDFile + 0xDA00);    // copy of the buffer, used as the data base
    PL_DATA_TBL* pTbl;    // section-offset table at the head of the PLD file

    Cd_read((UINT)Pld_no[pEm->Id], (ULONG*)PLDFile, 1, (UCHAR*)s_PLD_80010ec8);
    tbl_ofs = *(INT*)PLDFile;
    pTbl = (PL_DATA_TBL*)(Mem + tbl_ofs);
    pEm->pSeq_t_ptr = (ULONG*)(Cd_top + pTbl->Seq_ofs);
    kan_ofs = pTbl->Kan_ofs;
    pEm->Clut = 1;
    pEm->Tpage = 0x17;
    pEm->pKan_t_ptr = (ULONG*)(Cd_top + kan_ofs);
    pEm->pTmd = (ULONG*)(Cd_top + pTbl->Tmd_ofs);
    G.Cclut = 1;
    G.Ctpage = 0x17;
    Mapping_tim((ULONG*)(Mem + pTbl->Tim_ofs));
    DrawSync(0);
    Memcpy(Cd_top, Mem, pTbl->Tim_ofs);
    Mapping_tmd(1, pEm->pTmd, 0x17, 1);
    pTmd_top = pEm->pTmd;
    pEm->pTmd = pTmd_top + 3;
    pEm->pTmd2 = pTmd_top + 10;
    // Player 0x0E (Aida) and 0x0A (Jh) get their work area carved out of Mem, ahead of the shared PartsWork area.
    Tim_ofs = pTbl->Tim_ofs;
    Mem = Cd_top + Tim_ofs;
    if ((pEm->Id == 14) || (pEm->Id == 10))
    {
        Jh_top = Mem;
        Mem += 0x2800;
    }
    G.pPl_emd_top = (ULONG*)PartsWork_set(pEm, (ULONG)Mem);
    Mem = (UCHAR*)PartsWork_link(pEm, PLDFile, pEm->pKan_t_ptr, 1);
    if (pEm->Id == 14)
    {
        Aida_Jh_init(pEm, (ULONG)Jh_top);
    }
    if (pEm->Id == 10)
    {
        Pl_jh_init(pEm, (ULONG)Jh_top);
    }
    G.pPl_pac_top = (ULONG*)Mem;
    G.Random = 0xD2706CA4;
    pParts = pEm->pSin_parts_ptr;
    gpPl_tmd_ptr = (ULONG (*)[1])pParts[0xB].pTmd;
    gpPl_tmd2_ptr = (ULONG (*)[1])pParts[0xB].pTmd2;
    gpPl_pac_ptr = (ULONG (*)[1])pParts[0xB].pPacket;
    gpPl_pac2_ptr = (ULONG (*)[1])pParts[0xB].pPacket2;
    pEm->Max_life = 200;
    if (pEm->Id == 13)
    {
        pEm->Max_life = 400;
    }
    pEm->Status_flg = 0;
    pEm->Parts0_pos_y = 0x1000;
    if (St.Equip_item_no != 0x80)
    {
        pEm->Type = (USHORT)St.Equip_item_id;
    }
    else
    {
        pEm->Type = 0;
    }
    Pl_weapon_ch(pEm);
    pEm->Sc_id = 0x80;
    G.SaveData.Change_player = (SHORT)pEm->Id;
    G.Player.Water = 0;
    if ((G.System_flg & SYS_SPAD_STACK) != 0)
    {
        SetSpadStack2();
        ((VOID (*)(UINT))Snd_sys_arms_set)(pEm->Type & 0xFFF);
        ResetSpadStack2();
    }
    else
    {
        ((VOID (*)(UINT))Snd_sys_arms_set)(pEm->Type & 0xFFF);
    }
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -0x5FA;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 0x1C2;
    pEm->Atd[0].At_h = 0x5FA;
    pEm->Atd[0].At_d = 0x1C2;
    pEm->Atd[0].W = 0x1C2;
    pEm->Atd[0].D = 0x1C2;
    pEm->pTbefore_func = Pl_before;
    pEm->pTafter_func = Pl_after;
    if ((pEm->Id == 14) || (pEm->Id == 10))
    {
        pEm->pSin_parts_ptr->Be_flg |= 0x4000;
    }
    Pl_poison_tint = 0;
    if (((pEm->Id == 0) || (pEm->Id == 2)) && (ck_res = Flg_ck(G.SaveData.Common_flg, 0x3E), ck_res != 0))
    {
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
    }
    ck_res = Tama_ck_i(pEm->Type & 0xFFF);
    if (ck_res != 0)
    {
        pEm->Status_flg |= 1;
    }
    return;
}

VOID Pl_before(ENEMY_WORK* pEm)
{
    ULONG ck_res;    // Flg_ck result

    if (((INT)G.Stop_flg >= 0) && (pEm->Id < 10) && ((pEm->Id & 1) != 0))
    {
        Op_PartsSort05(pEm);
    }
    else
    {
        if (pEm->Id == 14)
        {
            Aida_Jh_move(pEm);
        }
        if ((pEm->Id == 15) && (ck_res = Flg_ck(G.SaveData.Common_flg, 0xFF), ck_res != 0))
        {
            Op_PartsSort06(pEm);
        }
    }
    return;
}

VOID Pl_after(ENEMY_WORK* pEm)
{
    if (pEm->Id == 10)
    {
        Pl_jh_move(pEm);
    }
    return;
}

VOID Player_move(ENEMY_WORK* pEm)
{
    BOOL tick;    // true on the frame the poison countdown (Poison_down) expires
    INT Life;    // Life scaled by 1 << 15 for the fixed-point divide
    UINT life_col;    // life fraction 0..255, used as the colour channel
    INT Max_life;    // Max_life widened for the divide
    PARTS_W* pParts;    // player parts array
    SVECTOR unused_vec;    // unused; reserves this stack slot

    (VOID)unused_vec;
    if ((INT)G.Stop_flg < 0)
    {
        return;
    }
    G.Status_flg &= ~STAT_BG_HOLD;
    G.Room_player_flg &= 0xFFE0;
    if ((pEm->Damage_cnt & 0x7F) != 0)
    {
        pEm->Damage_cnt--;
    }
    if (pEm->Id == 13)
    {
        Max_life = (INT)pEm->Max_life;
        Life = (INT)pEm->Life << 0xF;
        pParts = pEm->pSin_parts_ptr;
        {
            INT q;    // quotient of the DIV_S life ratio
            DIV_S(q, Life, Max_life);
            life_col = (UINT)q >> 8;
        }
        pParts->Poly_rgb = (life_col << 0x10 | life_col << 8) + 0x80;
        if (pEm->Life < 0)
        {
            pParts->Poly_rgb = 0x80;
        }
        // Poison tint: rises while poisoned (capped at 0x40), fades otherwise.
        if (G.Player.Poison_timer != 0)
        {
            if ((pEm->Move_cnt & 1) == 0)
            {
                Pl_poison_tint++;
            }
            if (0x40 < Pl_poison_tint)
            {
                Pl_poison_tint = 0x40;
            }
        }
        else if ((Pl_poison_tint != 0) && ((pEm->Move_cnt & 1) == 0))
        {
            Pl_poison_tint--;
        }
        pParts->Poly_rgb = pParts->Poly_rgb + (UINT)Pl_poison_tint * 0x10000;
    }
    if (G.Player.Poison_timer != 0)
    {
        tick = (G.Player.Poison_down == 0);
        G.Player.Poison_down = G.Player.Poison_down + -1;
        if (tick)
        {
            G.Player.Poison_down = 30;
            if (1 < pEm->Life)
            {
                pEm->Life--;
            }
        }
    }
    PL_TBL_FN(Pl_routine, pEm->Routine_0)(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr);
    Pl_neck(pEm, 7000, 1500);
    Rot_neck(pEm, pEm->Cdir_y);
    if ((pEm->Type & 0xFFF) == 0xC)
    {
        pl_bow(pEm);
    }
    G_rot(pEm);
    Gat_rot(pEm);
    Mag_down(pEm);
    return;
}

VOID Pl_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG ck_res;    // Flg_ck result
    PARTS_W* pParts;    // player parts array of the Id 14 / Id 15 extra parts
    PARTS_W* pNeck;    // player parts array, base of the neck parameter block
    PARTS_W* pBody;    // player parts array, base of the extra body parts 0xF..0x12
    UINT be_0f;    // Be_flg of part 0xF, read before the stores
    UINT be_10;    // Be_flg of part 0x10, read before the stores
    UINT be_flg;    // Be_flg of part 0xF, read through a volatile pointer
    INT half_z;    // half-depth of the shadow (Kage9) quad
    UINT half_x;    // half-width of the shadow (Kage9) quad

    *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->pEnemy_ptr = (ULONG*)pEm;
    pEm->pEnemy_neck = &pEm->Be_flg;
    *(UINT*)&pEm->Move_no = 0x2;    // Move_no 2, Move_cnt 0, Hokan_flg 0, Mplay_flg 0, packed as one word
    Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x100);
    half_x = 500;
    pNeck = pEm->pSin_parts_ptr;
    pEm->Neck_no = 8;
    pEm->Neck_flg = 0;
    pNeck[8].Free[2] = 0x60;
    pNeck[8].Free[3] = 0x60;
    pNeck[8].Free[4] = 0x200;
    pNeck[8].Free[0] = 0;
    pNeck[8].Free[1] = 0;
    pNeck[8].Free[5] = 0x138;
    half_z = 600;
    if ((((pEm->Id == 1) || (pEm->Id == 3)) || (pEm->Id == 5)) || ((pEm->Id == 7 || (pEm->Id == 9))))
    {
        half_x = 0x1A4;
        half_z = 0x208;
        pEm->Atd[0].Ofs_y = -0x546;
        pEm->Atd[0].At_w = 0x15E;
        pEm->Atd[0].At_h = 0x546;
        pEm->Atd[0].At_d = 0x15E;
        pEm->Atd[0].W = 0x15E;
        pEm->Atd[0].D = 0x15E;
    }
    if (pEm->Id == 14)
    {
        pParts = pEm->pSin_parts_ptr;
        pEm->Atd[0].Ofs_y = -0x546;
        pEm->Atd[0].At_w = 0x15E;
        pEm->Atd[0].At_h = 0x546;
        pEm->Atd[0].At_d = 0x15E;
        pEm->Atd[0].W = 0x15E;
        pEm->Atd[0].D = 0x15E;
        pParts[0xF].Be_flg = 0;
        ck_res = Flg_ck(G.SaveData.Scenario_flg, 0x50);
        if (ck_res != 0)
        {
            pParts[0xF].Be_flg = 1;
        }
        half_x = 0x1A4;
        half_z = 0x208;
        pParts[0xF].pSuper = (ULONG*)&pParts->Workm;
        pParts[0xF].Pos_x = 0x42;
        pParts[0xF].pOya_parts = &pParts->Be_flg;
        pParts[0xF].Pos_y = -0x28E;
        pParts[0xF].Pos_z = 0;
        pParts[0xF].Cdir_x = 0;
        pParts[0xF].Cdir_y = 0;
        pParts[0xF].Cdir_z = 0;
        pParts[0xF].Free[0] = 0;
        pParts[0xF].Free[1] = 0;
    }
    if (pEm->Id == 15)
    {
        pParts = pEm->pSin_parts_ptr;
        pEm->Atd[0].Ofs_y = -0x32A;
        pEm->Atd[0].At_w = 0xFA;
        pEm->Atd[0].At_h = 0x32A;
        pEm->Atd[0].At_d = 0xFA;
        pEm->Atd[0].W = 0xFA;
        pEm->Atd[0].D = 0xFA;
        pParts[0xF].Be_flg = 0;
        be_flg = *(volatile ULONG*)&pParts[0xF].Be_flg;
        pParts[0xF].pSuper = (ULONG*)&pParts->Workm;
        pParts[0xF].Pos_x = 8;
        pParts[0xF].pOya_parts = &pParts->Be_flg;
        pParts[0xF].Pos_y = -0x1AD;
        pParts[0xF].Pos_z = 0;
        pParts[0xF].Cdir_x = 0;
        pParts[0xF].Cdir_y = 0;
        pParts[0xF].Cdir_z = 0;
        pParts[0xF].Free[0] = 0;
        pParts[0xF].Free[1] = 0;
        pParts[0xF].Be_flg = be_flg | 0x40;
        ck_res = Flg_ck(G.SaveData.Common_flg, 0xFF);
        half_x = 0x172;
        if (ck_res != 0)
        {
            pParts[0xF].Be_flg |= 1;
        }
        half_z = 0x1CC;
    }
    if (((pEm->Id == 1) || (pEm->Id == 3)) || ((pEm->Id == 5 || ((pEm->Id == 7 || (pEm->Id == 9))))))
    {
        pBody = pEm->pSin_parts_ptr;
        pBody[0xF].Pos_x = -0x28;
        pBody[0xF].Pos_y = -0x170;
        pBody[0x10].Pos_x = -0x30;
        pBody[0x10].Pos_y = -0x20;
        pBody[0x11].Pos_x = -0x5B;
        pBody[0x11].Pos_y = 0x61;
        pBody[0x12].Pos_x = -1;
        pBody[0x12].Pos_y = 0x7F;
        be_0f = pBody[0xF].Be_flg;
        be_10 = pBody[0x10].Be_flg;
        pBody[0xF].Pos_z = 0;
        pBody[0xF].Free[0] = 0;
        pBody[0xF].Free[1] = 0;
        pBody[0xF].Cdir_y = 0;
        pBody[0x10].Pos_z = 0;
        pBody[0x10].Free[0] = 0;
        pBody[0x10].Free[1] = 0;
        pBody[0x10].Cdir_y = 0;
        pBody[0x11].Pos_z = 0;
        pBody[0x11].Free[0] = 0;
        pBody[0x11].Free[1] = 0;
        pBody[0x11].Cdir_y = 0;
        pBody[0x12].Pos_z = 0;
        pBody[0x12].Free[0] = 0;
        pBody[0x12].Free[1] = 0;
        pBody[0x12].Cdir_y = 0;
        pBody[0xF].Be_flg = be_0f | 0x41;
        pBody[0x10].Be_flg = be_10 | 0x41;
        pBody[0x11].Be_flg |= 0x41;
        pBody[0x12].Be_flg |= 0x41;
    }
    if ((G.Kage9[0].Be_flg & 1) == 0)
    {
        Kage_work9_set((ULONG*)&pEm->pKage_work, 0, half_x | half_z << 0x10, 0, (VECTOR*)pEm->pSin_parts_ptr->Workm.t);
    }
    if ((pEm->Type & 0xFFF) == 0xC)
    {
        pl_bow_clr(pEm);
    }
    return;
}

VOID Pl_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PL_TBL_FN(Pl_mv_pad, pEm->Routine_1)(pEm, G.Key, G.Key_trg);
    PL_TBL_FN(Pl_mv, pEm->Routine_1)(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr);
    return;
}

VOID pl_mv00_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    LONG prev_life_u;    // D_life_u before it is re-evaluated
    SCHAR* pLife_u = &pEm->D_life_u;    // alias for D_life_u (life class: 0 fine, 1 caution, 2 danger)
    LONG life;    // current Life
    ULONG ck_res;    // Oma_pl_updown_ck result

    if ((pEm->Routine_2 == 0) || (pEm->Move_cnt == 0))
    {
        life = pEm->Life;
        prev_life_u = *pLife_u;
        pEm->D_life_u = 0;
        if (life < 0x65)
        {
            pEm->D_life_u = 1;
        }
        if (G.Player.Poison_timer != 0)
        {
            pEm->D_life_u = 1;
        }
        if (life < 0x15)
        {
            pEm->D_life_u = 2;
        }
        if (prev_life_u != *pLife_u)
        {
            pEm->Routine_2 = 0;
        }
    }
    if ((Key & 10) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0x401;    // Routine_0..Routine_3 packed as one word
    }
    if ((Key & 4) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0x301;    // Routine_0..Routine_3 packed as one word
    }
    if ((Key & 1) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0x101;    // Routine_0..Routine_3 packed as one word
        if ((Key & 0x200) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = 0x201;    // Routine_0..Routine_3 packed as one word
        }
    }
    if (((Key & 0x80) != 0) || ((Key_trg & 0x80) != 0))
    {
        if ((((USHORT*)&pEm->Sca_info)[1] & 0x10) != 0)
        {
            Sca_hit_stairs(pEm, 0x1C2, (SCA_DATA*)pStairs);
            return;
        }
        ck_res = Oma_pl_updown_ck(pEm->Id + 4);
        if (ck_res != 0)
        {
            return;
        }
        if ((Key_trg & 0x80) != 0)
        {
            G.Status_flg |= STAT_INSPECT;
        }
    }
    if (((Key & 0x100) != 0) && ((pEm->Type & 0xFFF) != 0))
    {
        *(ULONG*)&pEm->Routine_0 = 0x501;    // Routine_0..Routine_3 packed as one word
    }
    return;
}

VOID pl_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT timer0_new;    // new Timer0 value after the increment
    ULONG jnt_ret;    // Joint_move return value (nonzero when the motion finished)
    USHORT u_tmp;    // weapon id (Type & 0xFFF)
    USHORT mot_no;    // motion number picked from taiki_mot by life class
    USHORT taiki_mot[3] = { 2, 5, 8 };    // local copy of Pl_taiki_mot

    switch (pEm->Routine_2)
    {
    case 0:
        mot_no = taiki_mot[pEm->D_life_u];
        pEm->Routine_2 = 1;
        *(UINT*)&pEm->Move_no = mot_no + 0x70000;    // Move_no, Move_cnt, Hokan_flg, Mplay_flg
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        pEm->Timer0 = 0;
        // falls through: the first call runs the waiting code as well
    case 1:
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        timer0_new = pEm->Timer0 + 1;
        pEm->Timer0 = timer0_new;
        if ((300 < timer0_new) && (pEm->Id == 11))
        {
            u_tmp = pEm->Type & 0xFFF;
            if ((u_tmp == 0x13) || ((u_tmp < 2 || (u_tmp == 8))))
            {
                *(UINT*)&pEm->Move_no = 0x70011;    // Move_no 17, Move_cnt 0, Hokan_flg 7, Mplay_flg 0, packed as one word
                pEm->Routine_2 = 2;
            }
        }
        break;
    case 2:
        jnt_ret = Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        if (jnt_ret == 0)
        {
            return;
        }
        *(UINT*)&pEm->Move_no = 0x70012;    // Move_no 18, Move_cnt 0, Hokan_flg 7, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 3;
        break;
    case 3:
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        break;
    }
    return;
}

VOID pl_mv01_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    LONG prev_life_u;    // D_life_u before it is re-evaluated
    SCHAR* pLife_u = &pEm->D_life_u;    // alias for D_life_u (life class: 0 fine, 1 caution, 2 danger)
    LONG life;    // current Life
    ULONG ck_res;    // Oma_pl_updown_ck result
    ULONG* pStatus_flg;    // alias for G.Status_flg
    INT i_tmp;    // turn amount per frame (walk speed x stick scale)
    UCHAR walk_spd[3] = { 0x28, 0x20, 0x10 };    // local copy of Pl_walk_spd

    if ((pEm->Routine_2 == 0) || (pEm->Move_cnt == 0))
    {
        life = pEm->Life;
        prev_life_u = *pLife_u;
        pEm->D_life_u = 0;
        if (life < 0x65)
        {
            pEm->D_life_u = 1;
        }
        if (G.Player.Poison_timer != 0)
        {
            pEm->D_life_u = 1;
        }
        if (life < 0x15)
        {
            pEm->D_life_u = 2;
        }
        if (prev_life_u != *pLife_u)
        {
            pEm->Routine_2 = 0;
        }
    }
    if ((Key & 1) == 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
        if ((Key & 10) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = 0x401;    // Routine_0..Routine_3 packed as one word
        }
        if ((Key & 4) == 0)
        {
            return;
        }
        *(ULONG*)&pEm->Routine_0 = 0x301;    // Routine_0..Routine_3 packed as one word
        return;
    }
    if ((Key & 2) != 0)
    {
        i_tmp = (INT)walk_spd[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
        pEm->Cdir_y = ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x5A) + (SHORT)pEm->Cdir_y;
    }
    if ((Key & 8) != 0)
    {
        i_tmp = (INT)walk_spd[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
        pEm->Cdir_y = (SHORT)pEm->Cdir_y - ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x5A);
    }
    if ((Key & 0x200) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0x201;    // Routine_0..Routine_3 packed as one word
    }
    pStatus_flg = &G.Status_flg;
    if ((*pStatus_flg & STAT_PUSH_OBJ) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0xA01;    // Routine_0..Routine_3 packed as one word
    }
    if (((Key & 0x80) != 0) || ((Key_trg & 0x80) != 0))
    {
        if ((((USHORT*)&pEm->Sca_info)[1] & 0x10) != 0)
        {
            Sca_hit_stairs(pEm, 0x1C2, (SCA_DATA*)pStairs);
            return;
        }
        ck_res = Oma_pl_updown_ck(pEm->Id + 4);
        if (ck_res != 0)
        {
            return;
        }
        if ((Key_trg & 0x80) != 0)
        {
            *pStatus_flg |= STAT_INSPECT;
        }
    }
    if (((Key & 0x100) != 0) && ((pEm->Type & 0xFFF) != 0))
    {
        *(ULONG*)&pEm->Routine_0 = 0x501;    // Routine_0..Routine_3 packed as one word
    }
    return;
}

VOID pl_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    INT s_tmp;    // walk motion number
    SHORT spd_x;    // Spd_x copy, damped while wading
    PARTS_W* pParts;    // player parts array
    SHORT walk_mot[3] = { 0, 3, 6 };    // local copy of Pl_walk_mot
    SVECTOR esp_ofs;    // splash offset passed to Esp_call

    switch (pEm->Routine_2)
    {
    case 0:
        s_tmp = walk_mot[pEm->D_life_u];
        pEm->Routine_2 = 1;
        *(INT*)&pEm->Move_no = s_tmp + 0x70000;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Room_player_flg |= 2;
        // falls through: the first call runs the walking code as well
    case 1:
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0);
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            Snd_se_walk(0, (SHORT)((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4, pEm);
            G.Room_player_flg |= 2;
        }
        if ((pEm->Water != 0) && ((pEm->Move_cnt & 1) != 0))
        {
            pParts = pEm->pSin_parts_ptr;
            esp_ofs.vx = 0;
            esp_ofs.vy = 300;
            esp_ofs.vz = 0;
            if ((INT)pEm->Water < pParts[0xB].Workm.t[1] + 300)
            {
                Esp_call((Rnd_s32() * 4 + 0x60CU) | 0x1A000000, pEm->Cdir_y, &pParts[0xB].Workm, &esp_ofs);
            }
            pParts = pEm->pSin_parts_ptr;
            if ((INT)pEm->Water < pParts[0xE].Workm.t[1] + 300)
            {
                Esp_call((Rnd_s32() * 4 + 0x60CU) | 0x1A000000, pEm->Cdir_y, &pParts[0xE].Workm, &esp_ofs);
            }
        }
        break;
    }
    if ((INT)pEm->Water < pEm->Ground + -500)
    {
        spd_x = pEm->Spd_x;
        pEm->Spd_x = spd_x - spd_x / 3;
    }
    Add_speedXZ(pEm, 0);
    return;
}

VOID pl_mv02_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    LONG prev_life_u;    // D_life_u before it is re-evaluated
    SCHAR* pLife_u = &pEm->D_life_u;    // alias for D_life_u (life class: 0 fine, 1 caution, 2 danger)
    LONG life;    // current Life
    INT i_tmp;    // turn amount per frame (run speed x stick scale)
    ULONG ck_res;    // Oma_pl_updown_ck result
    UCHAR run_spd_tbl[3] = { 0x38, 0x30, 0x18 };    // local copy of Pl_run_spd

    if ((pEm->Routine_2 == 0) || (pEm->Move_cnt == 0))
    {
        life = pEm->Life;
        prev_life_u = *pLife_u;
        pEm->D_life_u = 0;
        if (life < 0x65)
        {
            pEm->D_life_u = 1;
        }
        if (G.Player.Poison_timer != 0)
        {
            pEm->D_life_u = 1;
        }
        if (life < 0x15)
        {
            pEm->D_life_u = 2;
        }
        if (prev_life_u != *pLife_u)
        {
            pEm->Routine_2 = 0;
        }
    }
    if ((Key & 0x201) != 0x201)
    {
        *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
        if ((Key & 10) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = 0x401;    // Routine_0..Routine_3 packed as one word
        }
        if ((Key & 4) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = 0x301;    // Routine_0..Routine_3 packed as one word
        }
        if ((Key & 1) == 0)
        {
            return;
        }
        *(ULONG*)&pEm->Routine_0 = 0x101;    // Routine_0..Routine_3 packed as one word
        return;
    }
    if (0x32 < pEm->Spd_x)
    {
        if ((Key & 2) != 0)
        {
            // mult-high divide by 0x50 / 0x69 without the sign fix-up; the dividend is a product of two
            // unsigned bytes, so the compiler knows it is non-negative and drops the fix-up itself
            i_tmp = (INT)run_spd_tbl[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
            pEm->Cdir_y = ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x50) + (SHORT)pEm->Cdir_y;
        }
        if ((Key & 8) != 0)
        {
            // mult-high divide by 0x50 / 0x69 without the sign fix-up; the dividend is a product of two
            // unsigned bytes, so the compiler knows it is non-negative and drops the fix-up itself
            i_tmp = (INT)run_spd_tbl[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
            pEm->Cdir_y = (SHORT)pEm->Cdir_y - ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x50);
        }
    }
    if (((Key & 0x80) != 0) || ((Key_trg & 0x80) != 0))
    {
        if ((((USHORT*)&pEm->Sca_info)[1] & 0x10) != 0)
        {
            Sca_hit_stairs(pEm, 0x1C2, (SCA_DATA*)pStairs);
            return;
        }
        ck_res = Oma_pl_updown_ck(pEm->Id + 4);
        if (ck_res != 0)
        {
            return;
        }
        if ((Key_trg & 0x80) != 0)
        {
            G.Status_flg |= STAT_INSPECT;
        }
    }
    if (((Key & 0x100) != 0) && ((pEm->Type & 0xFFF) != 0))
    {
        *(ULONG*)&pEm->Routine_0 = 0x501;    // Routine_0..Routine_3 packed as one word
    }
    return;
}

VOID pl_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    LONG dir_ofs;    // random yaw offset for the Id 13 effect
    UCHAR mot_no;    // run motion number
    SHORT spd_x;    // Spd_x copy, damped while wading
    PARTS_W* pParts;    // player parts array
    PARTS_W* pParts2;    // player parts array, source of the Id 13 effect position
    UCHAR mot_tbl[3] = { 1, 4, 7 };    // local copy of Pl_run_mot
    SVECTOR esp_ofs;    // effect offset passed to Esp_call

    switch (pEm->Routine_2)
    {
    case 0:
        mot_no = mot_tbl[pEm->D_life_u];
        pEm->Routine_2 = 1;
        *(UINT*)&pEm->Move_no = mot_no + 0x70000;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Room_player_flg |= 4;
        // falls through: the first call runs the walking code as well
    case 1:
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0);
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            Snd_se_walk(1, (SHORT)((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4, pEm);
            G.Room_player_flg |= 4;
        }
        if ((pEm->Water != 0) && ((pEm->Move_cnt & 1) != 0))
        {
            pParts = pEm->pSin_parts_ptr;
            esp_ofs.vx = 0;
            esp_ofs.vy = 300;
            esp_ofs.vz = 0;
            if ((INT)pEm->Water < pParts[0xB].Workm.t[1] + 300)
            {
                Esp_call((Rnd_s32() * 4 + 0x60CU) | 0x1A000000, pEm->Cdir_y, &pParts[0xB].Workm, &esp_ofs);
            }
            pParts = pEm->pSin_parts_ptr;
            if ((INT)pEm->Water < pParts[0xE].Workm.t[1] + 300)
            {
                Esp_call((Rnd_s32() * 4 + 0x60CU) | 0x1A000000, pEm->Cdir_y, &pParts[0xE].Workm, &esp_ofs);
            }
        }
        if ((pEm->Id == 13) && ((pEm->Move_cnt & 7) == 7))
        {
            pParts2 = pEm->pSin_parts_ptr;
            esp_ofs.vx = 0x100 - Rnd_s32() * 2;
            esp_ofs.vy = -0x2E8 - Rnd_s32() * 2;
            esp_ofs.vz = 0x100 - Rnd_s32() * 2;
            dir_ofs = Rnd_s32() * 2 + -0x900;
            Esp_call(0x1262000, pEm->Cdir_y - dir_ofs, &pParts2->Workm, &esp_ofs);
        }
        break;
    }
    if (pEm->D_life_u < 2)
    {
        pEm->Spd_x = pEm->Spd_x + -0x11;
    }
    if ((INT)pEm->Water < pEm->Ground + -500)
    {
        spd_x = pEm->Spd_x;
        pEm->Spd_x = spd_x - spd_x / 3;    // mult-high divide by 3 with the sign fix-up taken from bit 15 of the 16-bit value
    }
    Add_speedXZ(pEm, 0);
    return;
}

VOID pl_mv03_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    LONG prev_life_u;    // D_life_u before it is re-evaluated
    SCHAR* pLife_u = &pEm->D_life_u;    // alias for D_life_u (life class: 0 fine, 1 caution, 2 danger)
    LONG life;    // current Life
    INT i_tmp;    // turn amount per frame (backwalk speed x stick scale)
    UCHAR bw_spd[3] = { 0x28, 0x10, 0x10 };    // local copy of Pl_backwalk_spd

    if ((pEm->Routine_2 == 0) || (pEm->Move_cnt == 0))
    {
        life = pEm->Life;
        prev_life_u = *pLife_u;
        pEm->D_life_u = 0;
        if (life < 0x65)
        {
            pEm->D_life_u = 1;
        }
        if (G.Player.Poison_timer != 0)
        {
            pEm->D_life_u = 1;
        }
        if (life < 0x15)
        {
            pEm->D_life_u = 2;
        }
        if (prev_life_u != *pLife_u)
        {
            pEm->Routine_2 = 0;
        }
    }
    if ((Key & 4) == 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
        if ((Key & 10) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = 0x401;    // Routine_0..Routine_3 packed as one word
        }
        if ((Key & 1) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = 0x101;    // Routine_0..Routine_3 packed as one word
        }
    }
    else
    {
        if ((Key & 2) != 0)
        {
            i_tmp = (INT)bw_spd[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
            pEm->Cdir_y = ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x5A) + (SHORT)pEm->Cdir_y;
        }
        if ((Key & 8) != 0)
        {
            i_tmp = (INT)bw_spd[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
            pEm->Cdir_y = (SHORT)pEm->Cdir_y - ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x5A);
        }
        if ((Key_trg & 0x80) != 0)
        {
            G.Status_flg |= STAT_INSPECT;
        }
        if (((Key & 0x100) != 0) && ((pEm->Type & 0xFFF) != 0))
        {
            *(ULONG*)&pEm->Routine_0 = 0x501;    // Routine_0..Routine_3 packed as one word
        }
    }
    return;
}

PL_FUNC Pl_mv[12] =
{
    pl_mv00,    // 0 //
    pl_mv01,    // 1 //
    pl_mv02,    // 2 //
    pl_mv03,    // 3 //
    pl_mv04,    // 4 //
    pl_mv05,    // 5 //
    pl_mv06,    // 6 //
    pl_mv07,    // 7 //
    pl_mv08,    // 8 //
    pl_mv09,    // 9 //
    pl_mv0a,    // 10 //
    pl_mv0b     // 11 //
};

VOID pl_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UINT b_tmp;    // Move_cnt snapshot taken before the motion is reset
    UCHAR mot_no;    // backwalk motion number
    SHORT spd_x;    // Spd_x copy, damped while wading
    UCHAR u_tmp;    // Move_cnt value restored after the Spd_get priming call
    ULONG ck_res;    // Lim_dir_ck result (nonzero when an enemy is in the limit cone)
    PARTS_W* pParts;    // player parts array
    UCHAR backwalk_mot[3] = { 0x00, 0x09, 0x09 };    // local copy, indexed by D_life_u
    SVECTOR esp_ofs;    // splash offset passed to Esp_call

    switch (pEm->Routine_2)
    {
    case 0:
        mot_no = backwalk_mot[pEm->D_life_u];
        pEm->Routine_2 = 1;
        *(UINT*)&pEm->Move_no = mot_no + 0x70000;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        pEm->Timer2 = 0;
        pEm->Timer3 = 0;
        G.Room_player_flg |= 2;
        // falls through: the first call runs the walking code as well
    case 1:
        if ((pEm->Timer3 == 0) && (pEm->D_life_u == 0))
        {
            ck_res = Lim_dir_ck(pEm, 5000, 800);
            if (ck_res != 0)
            {
                if ((SCHAR)pEm->Timer2 == 0)
                {
                    u_tmp = pEm->Move_cnt;
                    pEm->Move_no = 1;
                    pEm->Timer2 = 1;
                    pEm->Hokan_flg = 7;
                    pEm->Move_cnt = 0;
                    Spd_get(pEm, Kan, Seq, 0);
                    pEm->Move_cnt = u_tmp;
                    Spd_get(pEm, Kan, Seq, 0);
                }
            }
            else if ((SCHAR)pEm->Timer2 != 0)
            {
                b_tmp = pEm->Move_cnt;
                pEm->Move_no = 0;
                pEm->Timer2 = 0;
                pEm->Hokan_flg = 7;
                pEm->Move_cnt = 0;
                u_tmp = (CHAR)(b_tmp / 7) * 7;
                Spd_get(pEm, Kan, Seq, 0);
                pEm->Move_cnt = u_tmp;
                Spd_get(pEm, Kan, Seq, 0);
            }
            pEm->Timer3 = 15;
        }
        pEm->Timer3--;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x200);
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            Snd_se_walk(0, (SHORT)((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4, pEm);
            G.Room_player_flg |= 2;
        }
        if ((pEm->Water != 0) && ((pEm->Move_cnt & 1) != 0))
        {
            pParts = pEm->pSin_parts_ptr;
            esp_ofs.vx = 0;
            esp_ofs.vy = 300;
            esp_ofs.vz = 0;
            if ((INT)pEm->Water < pParts[0xB].Workm.t[1] + 300)
            {
                Esp_call((Rnd_s32() * 4 + 0x60CU) | 0x1A000000, pEm->Cdir_y, &pParts[0xB].Workm, &esp_ofs);
            }
            pParts = pEm->pSin_parts_ptr;
            if ((INT)pEm->Water < pParts[0xE].Workm.t[1] + 300)
            {
                Esp_call((Rnd_s32() * 4 + 0x60CU) | 0x1A000000, pEm->Cdir_y, &pParts[0xE].Workm, &esp_ofs);
            }
        }
        break;
    }
    if ((INT)pEm->Water < pEm->Ground + -500)
    {
        spd_x = pEm->Spd_x;
        pEm->Spd_x = spd_x - spd_x / 3;
    }
    Add_speedXZ(pEm, 0);
    return;
}

ULONG Lim_dir_ck(ENEMY_WORK* pEm, ULONG Lim, SHORT Dir)
{
    register GLOBAL* pG = &G;    // register alias for G
    LONG cdir_res;    // Cdir_ck result (nonzero when the candidate is outside the facing cone)
    INT dx;    // X distance to the candidate
    INT dz;    // Z distance to the candidate
    UINT dist;    // horizontal distance to the candidate
    ULONG line_res;    // Sca_ck_line result (nonzero when a wall blocks the line of sight)
    LONG goto_res;    // Goto00_ck result
    ENEMY_WORK* pAem;    // enemy being tested
    ENEMY_WORK** ppEm;    // cursor into the enemy pointer table
    ENEMY_WORK* pNear;    // nearest valid enemy so far
    ULONG L_max;    // best (smallest) distance so far, starts at the limit

    pNear = (ENEMY_WORK*)0x0;
    if (G.Enemy_num == 0)
    {
        pEm->pEnemy_ptr = (ULONG*)pEm;
        return 0;
    }
    L_max = Lim;
    ppEm = pG->pEnemy + 2;
    do
    {
        pAem = *ppEm;
        if (!(pAem->Be_flg & 1))
        {
            ppEm++;
            continue;
        }
        if (pAem->Type & 0xE000)
        {
            ppEm++;
            continue;
        }
        dx = pEm->Pos_x - pAem->Pos_x;
        dz = pEm->Pos_z - pAem->Pos_z;
        dist = SquareRoot0(dx * dx + dz * dz);
        if ((-1 < pAem->Life) &&
           ((line_res = Sca_ck_line((VECTOR*)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t,
                                 (VECTOR*)pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t, 0x2080, 1
                                ), line_res == 0) &&
            (goto_res = Goto00_ck(pEm, pAem->Pos_x, pAem->Pos_z, Dir), goto_res == 0)))
        {
            cdir_res = ((LONG (*)(ENEMY_WORK*, ENEMY_WORK*))Cdir_ck)(pEm, pAem);    // the result is tested without masking
            if ((cdir_res == 0) && (dist < L_max))
            {
                L_max = dist;
                pNear = pAem;
            }
        }
        ppEm++;
    } while (ppEm != pG->ppEnemy_end);
    if (pNear != (ENEMY_WORK*)0x0)
    {
        pEm->pEnemy_ptr = (ULONG*)pNear;
        return 1;
    }
    pEm->pEnemy_ptr = (ULONG*)pEm;
    return 0;
}

VOID Pl_neck(ENEMY_WORK* pEm, ULONG Lim, SHORT Dir)
{
    ENEMY_WORK** ppEm;    // cursor into the enemy pointer table
    ULONG L_max;    // best (smallest) distance so far among normal targets, starts at the limit
    ULONG cand_dist;    // distance from the player to the candidate (L_pl)
    ENEMY_WORK* pNear = 0;    // nearest normal target
    ENEMY_WORK* pCand;    // enemy being tested
    ULONG min_dist = 0x7FFFFFFF;    // best distance among secondary targets (Type 0x2000)
    ENEMY_WORK* pSec = 0;    // nearest secondary target, used when there is no normal one

    if (pEm->Neck_flg & NECK_FLG_DISABLE)
    {
        return;
    }

    if (Pl_neck_timer-- != 0)
    {
        return;
    }

    Pl_neck_timer = 0x2D;

    L_max = Lim;
    if (G.Enemy_num == 0 && !(G.Status_flg & STAT_SUB_PLAYER))
    {
        pEm->pEnemy_neck = &pEm->Be_flg;
        return;
    }

    ppEm = &G.pEnemy[1];
    do
    {
        pCand = *ppEm;

        if (!(pCand->Be_flg & 1) || (pCand->Type & 0xC000))
        {
            ppEm++;
            continue;
        }

        cand_dist = pCand->L_pl;

        if (!Sca_ck_line((VECTOR*)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t, (VECTOR*)pCand->pSin_parts_ptr[pCand->Neck_no].Workm.t, 0x2080, 1)
            && !Goto00_ck(pEm, pCand->Pos_x, pCand->Pos_z, Dir))
        {
            if (!(pCand->Type & 0x2000))
            {
                if (cand_dist < L_max)
                {
                    L_max = cand_dist;
                    pNear = pCand;
                }
            }
            else if (cand_dist < min_dist)
            {
                min_dist = cand_dist;
                pSec = pCand;
            }
        }

        ppEm++;
    } while (ppEm != G.ppEnemy_end);

    if (pNear)
    {
        pEm->pEnemy_neck = &pNear->Be_flg;
        return;
    }
    if (pSec)
    {
        pEm->pEnemy_neck = &pSec->Be_flg;
        return;
    }

    pEm->pEnemy_neck = &pEm->Be_flg;
}

VECTOR Pl_kage_pos = { 0 };    // shadow position

VOID pl_mv04_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    LONG prev_life_u;    // D_life_u before it is re-evaluated
    SCHAR* pLife_u = &pEm->D_life_u;    // alias for D_life_u (life class: 0 fine, 1 caution, 2 danger)
    LONG life;    // current Life
    INT i_tmp;    // turn amount per frame (rotate speed x stick scale)
    ULONG ck_res;    // Oma_pl_updown_ck result
    UCHAR rot_spd_tbl[3] = { 0x50, 0x30, 0x20 };    // local copy of Pl_rot_spd

    if ((pEm->Routine_2 == 0) || (pEm->Move_cnt == 0))
    {
        life = pEm->Life;
        prev_life_u = *pLife_u;
        pEm->D_life_u = 0;
        if (life < 0x65)
        {
            pEm->D_life_u = 1;
        }
        if (G.Player.Poison_timer != 0)
        {
            pEm->D_life_u = 1;
        }
        if (life < 0x15)
        {
            pEm->D_life_u = 2;
        }
        if (prev_life_u != *pLife_u)
        {
            pEm->Routine_2 = 0;
        }
    }
    if ((Key & 10) == 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
    }
    if ((Key & 4) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0x301;    // Routine_0..Routine_3 packed as one word
    }
    if ((Key & 1) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0x101;    // Routine_0..Routine_3 packed as one word
        if ((Key & 0x200) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = 0x201;    // Routine_0..Routine_3 packed as one word
        }
    }
    if ((Key & 2) != 0)
    {
        // mult-high divide by 100 / 0x69 without the sign fix-up; the dividend is a product of two
        // unsigned bytes, so the compiler knows it is non-negative and drops the fix-up itself
        i_tmp = (INT)rot_spd_tbl[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
        pEm->Cdir_y = ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x64) + (SHORT)pEm->Cdir_y;
    }
    if ((Key & 8) != 0)
    {
        // mult-high divide by 100 / 0x69 without the sign fix-up; the dividend is a product of two
        // unsigned bytes, so the compiler knows it is non-negative and drops the fix-up itself
        i_tmp = (INT)rot_spd_tbl[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
        pEm->Cdir_y = (SHORT)pEm->Cdir_y - ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x64);
    }
    if (((Key & 0x80) != 0) || ((Key_trg & 0x80) != 0))
    {
        if ((((USHORT*)&pEm->Sca_info)[1] & 0x10) != 0)
        {
            Sca_hit_stairs(pEm, 0x1C2, (SCA_DATA*)pStairs);
            return;
        }
        ck_res = Oma_pl_updown_ck(pEm->Id + 4);
        if (ck_res != 0)
        {
            return;
        }
        if ((Key_trg & 0x80) != 0)
        {
            G.Status_flg |= STAT_INSPECT;
        }
    }
    if (((Key & 0x100) != 0) && ((pEm->Type & 0xFFF) != 0))
    {
        *(ULONG*)&pEm->Routine_0 = 0x501;    // Routine_0..Routine_3 packed as one word
    }
    return;
}

VOID pl_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    LONG mot_no;    // walk motion number
    LONG rnd;    // Rnd_s32 result, scales the splash effect id
    PARTS_W* pParts;    // player parts array
    SHORT walk_mot[3] = { 0, 3, 6 };    // local copy of Pl_walk_mot
    SVECTOR esp_ofs;    // splash offset passed to Esp_call

    switch (pEm->Routine_2)
    {
    case 0:
        mot_no = walk_mot[pEm->D_life_u];
        pEm->Routine_2 = 1;
        *(UINT*)&pEm->Spd_x = 0;
        pEm->Spd_z = 0;
        *(INT*)&pEm->Move_no = mot_no + 0x70000;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        // fall through
    case 1:
        break;
    default:
        return;
    }
    Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
    if ((*pEm->pNow_seq & 0x4000) != 0)
    {
        Snd_se_walk(0, (SHORT)((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4, pEm);
        G.Room_player_flg |= 2;
    }
    if ((pEm->Water != 0) && ((pEm->Move_cnt & 1) != 0))
    {
        pParts = pEm->pSin_parts_ptr;
        esp_ofs.vx = 0;
        esp_ofs.vy = 300;
        esp_ofs.vz = 0;
        if ((INT)pEm->Water < pParts[0xB].Workm.t[1] + 300)
        {
            rnd = Rnd_s32();
            Esp_call((rnd * 4 + 0x60CU) | 0x1A000000, pEm->Cdir_y, &pParts[0xB].Workm, &esp_ofs);
        }
        pParts = pEm->pSin_parts_ptr;
        if ((INT)pEm->Water < pParts[0xE].Workm.t[1] + 300)
        {
            rnd = Rnd_s32();
            Esp_call((rnd * 4 + 0x60CU) | 0x1A000000, pEm->Cdir_y, &pParts[0xE].Workm, &esp_ofs);
        }
    }
    return;
}

VOID pl_mv06_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    return;
}

VOID pl_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        *(UINT*)&pEm->Move_no = 0x70006;    // Move_no 6, Move_cnt 0, Hokan_flg 7, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 1;
        *(UINT*)&pEm->Spd_x = 0;    // Spd_x and Spd_y, two adjacent halfwords, cleared by one word store
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)Joint_move(pEm, Kan, Seq, 0x200);
        break;
    case 2:
        St.St_type = 2;
        Game.Doordemo_flg = DOORDEMO_FADE_OUT;
        G.Status_flg |= STAT_STATUS_SCREEN;
        Game.Stop_bak = G.Stop_flg;
        pEm->Routine_2 = 3;
        break;
    case 4:
        *(UINT*)&pEm->Move_no = 0x70006;    // Move_no 6, Move_cnt 0, Hokan_flg 7, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 5;
        // fall through
    case 5:
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)Joint_move(pEm, Kan, Seq, 0x10200);
        break;
    case 6:
        *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
    }
    return;
}

VOID pl_mv07_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    return;
}

/*
    Timer2 is declared plain CHAR, which is unsigned on this toolchain. The six zero-test reads below
    use an explicit *(SCHAR*)&pEm->Timer2 pointer cast to force a signed byte read. Timer2 itself must
    stay unsigned: SPL_SP.C's Spl_sp40_00 and Spl_sp44_00 rely on its bare read for their own Tmr/-1 idiom.
*/
VOID pl_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR pl_mv07_mot[2] = { 0, 3 };    // motion number base indexed by the side in Timer2
    SVECTOR Sv = { 0, 0, 0, 0 };    // offset vector (X is the slide along the player's side), rotated by M
    register PARTS_W* pP_ptr;    // player parts array

    switch (pEm->Routine_2)
    {
    case 0:
        *(LONG*)&pEm->Move_no = 0x70000;
        pEm->Routine_2 = 1;
        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= 0x80;
        pEm->Be_flg |= 4;
        // fall through
    case 1:
        Goto01(pEm, pEm->Timer0, 80);
        if (!Goto01_ck(pEm, pEm->Timer0, 40))
        {
            pEm->Routine_2 = 2;
            Goto01(pEm, pEm->Timer0, 80);
        }
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        break;

    case 2:
        *(LONG*)&pEm->Move_no = pl_mv07_mot[(SCHAR)pEm->Timer2] + 0x30000;
        pEm->Routine_2 = 3;
        pEm->nFloor += pEm->Timer1;
        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->nFloor -= (UCHAR)pEm->Timer1 * 2;
        }
        ((KAGE_WORK9*)pEm->pKage_work)->pPos = &Pl_kage_pos;
        pEm->Timer0 = 0;
        // fall through
    case 3:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x400))
        {
            pEm->Routine_2 = 4;
            *(LONG*)&pEm->Move_no = pl_mv07_mot[(SCHAR)pEm->Timer2] + 1;
            pEm->Timer1--;
            if (!pEm->Timer1)
            {
                pEm->Routine_2 = 5;
                *(LONG*)&pEm->Move_no = pl_mv07_mot[(SCHAR)pEm->Timer2] + 2;
            }
        }
        Add_speedXYZ(pEm, 0, 0);
        if (!*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer0 -= 20;
            pEm->Kage_ofs += 20;
            if (pEm->Timer0 < -200)
            {
                pEm->Timer0 = -200;
                pEm->Kage_ofs = 200;
            }
            Sv.vx = pEm->Timer0;
        }
        else
        {
            pEm->Timer0 += 20;
            pEm->Kage_ofs += 20;
            if (pEm->Timer0 > 200)
            {
                pEm->Timer0 = 200;
                pEm->Kage_ofs = 200;
            }
            Sv.vx = pEm->Timer0;
        }
        ApplyMatrixSV((MATRIX*)pEm->M, &Sv, &Sv);
        pP_ptr = pEm->pSin_parts_ptr;
        Pl_kage_pos.vx = Sv.vx + pP_ptr->Workm.t[0];
        Pl_kage_pos.vy = Sv.vy + pP_ptr->Workm.t[1];
        Pl_kage_pos.vz = Sv.vz + pP_ptr->Workm.t[2];
        break;

    case 4:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x200))
        {
            pEm->Timer1--;
            if (!pEm->Timer1)
            {
                pEm->Routine_2 = 5;
                *(LONG*)&pEm->Move_no = pl_mv07_mot[(SCHAR)pEm->Timer2] + 2;
            }
        }
        Add_speedXYZ(pEm, 0, 0);
        Sv.vx = 200;
        if (!*(SCHAR*)&pEm->Timer2)
        {
            Sv.vx = -200;
        }
        ApplyMatrixSV((MATRIX*)pEm->M, &Sv, &Sv);
        pP_ptr = pEm->pSin_parts_ptr;
        Pl_kage_pos.vx = Sv.vx + pP_ptr->Workm.t[0];
        Pl_kage_pos.vy = Sv.vy + pP_ptr->Workm.t[1];
        Pl_kage_pos.vz = Sv.vz + pP_ptr->Workm.t[2];
        break;

    case 5:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x200))
        {
            pEm->Routine_2 = 6;
        }
        Add_speedXYZ(pEm, 0, 0);
        Sv.vx = 200;
        if (!*(SCHAR*)&pEm->Timer2)
        {
            Sv.vx = -200;
        }
        ApplyMatrixSV((MATRIX*)pEm->M, &Sv, &Sv);
        pP_ptr = pEm->pSin_parts_ptr;
        Pl_kage_pos.vx = Sv.vx + pP_ptr->Workm.t[0];
        Pl_kage_pos.vy = Sv.vy + pP_ptr->Workm.t[1];
        Pl_kage_pos.vz = Sv.vz + pP_ptr->Workm.t[2];
        break;

    case 6:
        *(LONG*)&pEm->Move_no = 0x70000;
        pEm->Routine_2 = 7;
        pEm->Timer0 = 200;
        if (!*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer0 = -200;
        }
        // fall through
    case 7:
        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer0 -= 50;
            pEm->Kage_ofs -= 50;
            if (pEm->Timer0 < 0)
            {
                pEm->Timer0 = 0;
                pEm->Kage_ofs = 0;
            }
        }
        else
        {
            pEm->Timer0 += 50;
            pEm->Kage_ofs -= 50;
            if (pEm->Timer0 > 0)
            {
                pEm->Timer0 = 0;
                pEm->Kage_ofs = 0;
            }
        }
        Sv.vx = pEm->Timer0;
        ApplyMatrixSV((MATRIX*)pEm->M, &Sv, &Sv);
        pP_ptr = pEm->pSin_parts_ptr;
        Pl_kage_pos.vx = Sv.vx + pP_ptr->Workm.t[0];
        Pl_kage_pos.vy = Sv.vy + pP_ptr->Workm.t[1];
        Pl_kage_pos.vz = Sv.vz + pP_ptr->Workm.t[2];
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0);
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        Add_speedXZ(pEm, 0);
        if (pEm->Move_cnt >= 10)
        {
            pEm->Be_flg &= ~8;
            *(LONG*)&pEm->Routine_0 = 1;
            G.Status_flg &= ~STAT_PL_BUSY;
            pEm->Damage_cnt &= 0x7F;
            pEm->Be_flg &= ~4;
            ((KAGE_WORK9*)pEm->pKage_work)->pPos = (VECTOR*)&pEm->pSin_parts_ptr->Workm.t[0];
        }
    }

    if (*pEm->pNow_seq & 0x4000)
    {
        Snd_se_walk(0, ((*pEm->pNow_seq & 0x2000) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= 4;
    }
}

VOID pl_mv08_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    VECTOR unused_vec;    // unused; reserves this stack slot

    (VOID)unused_vec;
    return;
}

VOID pl_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    USHORT cdir_y;    // Cdir_y copy used for the turn-to-face step
    UCHAR rnd;    // Rnd result; a nonzero low two bits pick the alternate Id 15 motion
    UINT cnt_tgt;    // Move_cnt at which the jump sequence ends
    ULONG jnt_ret;    // Joint_move return value (nonzero when the motion finished)
    UINT mv_cnt;    // Move_cnt snapshot

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Move_no = 6;
        if ((pEm->Routine_2 & 2) != 0)
        {
            pEm->Move_no = 7;
        }
        pEm->Hokan_flg = 7;
        pEm->Move_cnt = 0;
        *(UINT*)&pEm->Move_no = 0x70000;    // Move_no 0, Move_cnt 0, Hokan_flg 7, Mplay_flg 0, packed as one word
        pEm->Spd_x = 0x32;
        G.Status_flg |= STAT_PL_BUSY;
        pEm->Be_flg |= 4;
        // fall through
    case 1:
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        cdir_y = pEm->Cdir_y;
        if ((cdir_y & 0x200) != 0)
        {
            pEm->Cdir_y = cdir_y + (cdir_y >> 2 & 0xFF);
        }
        else
        {
            pEm->Cdir_y = cdir_y - (cdir_y >> 2 & 0xFF);
        }
        if ((pEm->Cdir_y & 0x3E0U) == 0)
        {
            pEm->Cdir_y &= 0xFF00;
            pEm->Routine_3 = 2;
            if ((pEm->Routine_2 & 2) != 0)
            {
                pEm->Routine_1 = 9;
                pEm->Routine_3 = 0;
            }
        }
        break;
    case 2:
        pEm->Routine_3 = 3;
        pEm->Move_no = 6;
        pEm->Hokan_flg = 3;
        // fall through
    case 3:
        if (pEm->pOn_om != (OBJ_MODEL_WORK*)0x0)
        {
            Oma_ob_pull2((ENEMY_WORK*)&G.Player, pEm->pOn_om, (UINT)pEm->Sc_id << 8, 4);
        }
        if (pEm->Move_cnt == 17)
        {
            pEm->Damage_cnt |= 0x80;
            pEm->nFloor++;
            pEm->Be_flg |= 8;
        }
        if (pEm->Id != 15)
        {
            mv_cnt = pEm->Move_cnt;
            if (mv_cnt == 29)
            {
                pEm->Spd_x = 1000;
                Add_speedXZ(pEm, 0);
                pEm->Pos_y = pEm->Pos_y + -0x708;
                pEm->Ground = pEm->Ground + -0x708;
                do { mv_cnt = pEm->Move_cnt; } while (0);
            }
            cnt_tgt = 49;
        }
        else
        {
            mv_cnt = pEm->Move_cnt;
            if (mv_cnt == 57)
            {
                rnd = Rnd();
                if ((rnd & 3) != 0)
                {
                    *(UINT*)&pEm->Move_no = 0x55606;    // Move_no 6, Move_cnt 86, Hokan_flg 5, Mplay_flg 0, packed as one word
                }
                mv_cnt = pEm->Move_cnt;
            }
            if (mv_cnt == 99)
            {
                pEm->Spd_x = 0x224;
                Add_speedXZ(pEm, 0);
                pEm->Pos_y = pEm->Pos_y + -0x708;
                pEm->Ground = pEm->Ground + -0x708;
            }
            mv_cnt = pEm->Move_cnt;
            cnt_tgt = 119;
        }
        if (mv_cnt == cnt_tgt)
        {
            pEm->Damage_cnt &= 0x7F;
            pEm->Be_flg &= ~0x4;
            pEm->Be_flg &= ~0x8;
        }
        jnt_ret = Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x400);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)jnt_ret;
        if (((pEm->Water < pEm->Ground) && (pEm->Move_cnt < 0xF)) && ((pEm->Move_cnt & 1) != 0))
        {
            Pl_water(pEm);
        }
        goto Walk_se;
    case 4:
        if (pEm->pOn_om != (OBJ_MODEL_WORK*)0x0)
        {
            Oma_ob_pull2((ENEMY_WORK*)&G.Player, pEm->pOn_om, (UINT)pEm->Sc_id << 8, 1000);
        }
        pEm->Routine_1 = 0;
        pEm->Routine_2 = 0;
        pEm->Routine_3 = 0;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    default:
Walk_se:
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            Snd_se_walk(1, (SHORT)((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4, pEm);
            G.Room_player_flg |= 4;
        }
    }
    return;
}

VOID pl_mv09_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    VECTOR unused_vec;    // unused; reserves this stack slot

    (VOID)unused_vec;
    return;
}

VOID pl_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register OBJ_MODEL_WORK* pOm;    // object model being tested for standing support

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        *(UINT*)&pEm->Move_no = 0x70007;    // Move_no 7, Move_cnt 0, Hokan_flg 7, Mplay_flg 0, packed as one word
        pEm->Be_flg |= 4;    // Be_flg 0x4 is set when the fall starts and cleared on landing in case 4
        // fall through
    case 1:
        pEm->Routine_3 += Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x200);
        if (pEm->Id != 15)
        {
            if (pEm->Move_cnt == 14)
            {
                pEm->Routine_3 = 2;
            }
        }
        else if (pEm->Move_cnt == 26)
        {
            pEm->Routine_3 = 2;
        }
        break;
    case 2:
        pEm->Damage_cnt |= 0x80;    // Damage_cnt 0x80 is set here and cleared on landing in case 4
        pEm->Routine_3 = 3;
        *(UINT*)&pEm->Move_no = 0x8;    // Move_no 8, Move_cnt 0, Hokan_flg 0, Mplay_flg 0, packed as one word
        pEm->Timer0 = 0;    // cleared here and set again after the Pos_y step; both stores are kept
        pEm->Spd_x = 1000;
        pEm->Pos_y += 550;
        pEm->Timer0 = 5;
        if (pEm->Id == 15)
        {
            pEm->Spd_x = 600;
            pEm->Pos_y -= 400;
            pEm->Timer0 = 3;
        }
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);
        pEm->nFloor--;
        pEm->Sca_old_x = (SHORT)pEm->Pos_x;
        pEm->Sca_old_z = (SHORT)pEm->Pos_z;
        pEm->Timer3 = 0;
        // fall through
    case 3:
        pEm->Pos_y += pEm->Timer0++ * 30;
        pEm->Ground = Sca_get_ground((VECTOR*)&pEm->Pos_x, pEm->Atd[0].At_w, 0x8000, 0);
        pEm->nFloor = pEm->Pos_y / -1800;
        for (pOm = G.Ob_model; pOm < (OBJ_MODEL_WORK*)G.pObj_work_end; pOm++)
        {
            if (!(pOm->Be_flg & 1))    // skip objects whose Be_flg 0x1 is clear
            {
                continue;
            }
            if (pOm->Be_flg & 2)    // skip objects whose Be_flg 0x2 is set
            {
                continue;
            }
            Oma_set_ofs(pOm);
            if (Omd_in_check((VECTOR*)&pEm->Pos_x, pOm, pEm->Atd[0].At_w, 0) && pEm->Ground == pOm->Atd[0].Y - pOm->Atd[0].At_h)
            {
                pEm->pOn_om = pOm;
                break;
            }
        }
        if (pEm->pOn_om)
        {
            Oma_ob_pull2((ENEMY_WORK*)&G.Player, pEm->pOn_om, (UINT)pEm->Sc_id << 8, 48);
        }
        Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x200);
        if (pEm->Water < pEm->Ground && (pEm->Timer3 == 0))
        {
            pEm->Timer3 = -123;    // stored as signed char so the value is -123
        }
        if (pEm->Timer3 & 0x7F)    // while the low seven bits of Timer3 are set: count down and call Pl_water
        {
            pEm->Timer3--;
            Pl_water(pEm);
        }
        if (pEm->Ground - 300 < pEm->Pos_y)
        {
            pEm->Routine_3 = 4;
            Pad_vib_set0(1, 0);
            Pad_vib_set1(6, 0x96, 0);
        }
        break;
    case 4:
        pEm->Routine_3 = 5;
        pEm->Move_no = 9;
        if ((pEm->Routine_2 & 0xC) >= 5)    // Routine_2 bit 0x8 selects Move_no 7
        {
            pEm->Move_no = 7;
        }
        pEm->Move_cnt = 4;
        pEm->Hokan_flg = 7;
        pEm->Pos_y = pEm->Ground;
        pEm->Damage_cnt &= 0x7F;    // clears the 0x80 bit that case 2 sets
        pEm->Be_flg &= ~4;    // clears the 0x4 bit that case 0 sets
        Snd_se_walk(1, 4, pEm);
        G.Room_player_flg |= 4;    // Room_player_flg 0x4 is raised on landing
        // fall through
    case 5:
        if (pEm->Move_cnt == 6)
        {
            Snd_se_walk(1, 7, pEm);
        }
        pEm->nFloor = pEm->Pos_y / -1800;
        if (pEm->pOn_om)
        {
            Oma_ob_pull2((ENEMY_WORK*)&G.Player, pEm->pOn_om, (UINT)pEm->Sc_id << 8, 48);
        }
        pEm->Routine_3 += Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x200);
        break;
    case 6:
        G.Status_flg &= ~STAT_PL_BUSY;
        if (pEm->pOn_om)
        {
            Oma_ob_pull2((ENEMY_WORK*)&G.Player, pEm->pOn_om, (UINT)pEm->Sc_id << 8, 1000);
        }
        pEm->Routine_1 = 0;
        pEm->Routine_2 = 0;
        pEm->Routine_3 = 0;
    }
    return;
}

VOID pl_mv0a_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    if ((((Key & 0x10) == 0) || ((G.Status_flg & STAT_PUSH_OBJ) == 0)) && (pEm->Routine_2 == 5))
    {
        pEm->Routine_2 = 6;
        pEm->Move_no = 7;
        pEm->Move_cnt = 0;
        pEm->Hokan_flg = 7;
        Snd_se_stad(0x2000001, (VECTOR*)&pEm->Pos_x);
        Pad_vib_init();
    }
    return;
}

VOID pl_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    USHORT cdir_y;    // Cdir_y copy used for the turn-to-face step
    SHORT walk_mot[3] = { 0, 3, 6 };    // local copy of Pl_walk_mot

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        *(INT*)&pEm->Move_no = walk_mot[pEm->D_life_u] + 0x70000;
        // fall through
    case 1:
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            Snd_se_walk(1, (SHORT)((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4, pEm);
            G.Room_player_flg |= 4;
        }
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        cdir_y = pEm->Cdir_y;
        if ((cdir_y & 0x200) != 0)
        {
            pEm->Cdir_y = cdir_y + (cdir_y >> 2 & 0xFF);
        }
        else
        {
            pEm->Cdir_y = cdir_y - (cdir_y >> 2 & 0xFF);
        }
        if ((pEm->Cdir_y & 0x3E0U) == 0)
        {
            pEm->Cdir_y &= 0xFF00;
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        pEm->Routine_2 = 3;
        *(UINT*)&pEm->Move_no = 0x70007;    // Move_no 7, Move_cnt 0, Hokan_flg 7, Mplay_flg 0, packed as one word
        // fall through
    case 3:
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)Joint_move(pEm, Kan, Seq, 0x200);
        break;
    case 4:
        pEm->Routine_2 = 5;
        *(UINT*)&pEm->Move_no = 0x70008;    // Move_no 8, Move_cnt 0, Hokan_flg 7, Mplay_flg 0, packed as one word
        // fall through
    case 5:
        if (pEm->Move_cnt == 1)
        {
            Snd_se_stad(0x2040001, (VECTOR*)&pEm->Pos_x);
            Pad_vib_set0(2, 0);
            Pad_vib_set1(3, 0x96, 0);
            Pad_vib_fade_set(0x14, 0x96, 0, 3);
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        if (pEm->Id == 15)
        {
            pEm->Spd_x = 5;
        }
        if ((*pEm->pNow_seq & 0x2000) != 0)
        {
            if (pEm->Id != 15)
            {
                Foot_set_pl(pEm, 1, 0);
            }
            else
            {
                Foot_set_pl(pEm, 1, 1);
            }
        }
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);
        break;
    case 6:
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)Joint_move(pEm, Kan, Seq, 0x10200);
        break;
    case 7:
        *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
    }
    return;
}

VOID pl_mv0b_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    return;
}

VOID pl_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    USHORT cdir_y;    // Cdir_y copy used for the turn-to-face step
    SHORT timer0_old;    // Timer0 before the decrement
    UCHAR dummy_tbl[2] = { 0, 3 };    // dead local, never read
    SVECTOR dummy_sv = { 0, 0, 0, 0 };    // dead local, shares pl_mv07's zero-initialized Sv template, never read

    (VOID)dummy_tbl;
    (VOID)dummy_sv;
    switch (pEm->Routine_2)
    {
    case 0:
        *(UINT*)&pEm->Move_no = 0x70000;    // Move_no 0, Move_cnt 0, Hokan_flg 7, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 1;
        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= 0x80;
        // fall through
    case 1:
        cdir_y = pEm->Cdir_y;
        if ((cdir_y & 0x200) != 0)
        {
            pEm->Cdir_y = cdir_y + (cdir_y >> 2 & 0xFF);
        }
        else
        {
            pEm->Cdir_y = cdir_y - (cdir_y >> 2 & 0xFF);
        }
        if ((pEm->Cdir_y & 0x3E0U) == 0)
        {
            pEm->Cdir_y &= 0xFF00;
            pEm->Routine_2 = 2;
            pEm->Timer0 = 0x2D;
        }
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        break;
    case 2:
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0);
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        timer0_old = pEm->Timer0;
        pEm->Timer0 = timer0_old - 1;
        if (timer0_old == 0)
        {
            *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
        }
        Add_speedXZ(pEm, 0);
        break;
    }
    if ((*pEm->pNow_seq & 0x4000) != 0)
    {
        Snd_se_walk(0, (SHORT)((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4, pEm);
        G.Room_player_flg |= 2;
    }
    return;
}

VOID Pl_damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    G.Status_flg |= STAT_PL_BUSY;
    PL_TBL_FN(Pl_dm, pEm->Routine_1)(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr);
    return;
}

VOID pl_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        *(UINT*)&pEm->Move_no = 0x30005;    // Move_no 5, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 1;
        *(ULONG*)&pEm->Spd_x = 0;    // Spd_x and Spd_y, two adjacent halfwords, cleared by one word store
        pEm->Spd_z = 0;
        pEm->Damage_cnt |= 0x80;
        if (pEm->Routine_1 == 0)
        {
            Snd_se_stad(0x4000001, (VECTOR*)&pEm->Pos_x);
        }
        else
        {
            Snd_se_stad(0x4010001, (VECTOR*)&pEm->Pos_x);
        }
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        pEm->Be_flg &= ~4;
        // falls through: the first call runs Joint_move as well
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 2:
        *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        pEm->Status_flg |= 2;
        break;
    }
}

VOID pl_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG jnt_ret;    // Joint_move return value (nonzero when the motion finished)

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Spd_z = 0;
        *(UINT*)&pEm->Move_no = (pEm->Routine_1 & 1) + 0x30003;
        *(UINT*)&pEm->Spd_x = (pEm->Routine_1 & 1) * 400 + -200;
        pEm->Damage_cnt |= 0x80;
        Snd_se_stad(((pEm->Routine_1 & 1) + 1) * 0x10000 | 0x4000001, (VECTOR*)&pEm->Pos_x);
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        pEm->Be_flg &= 0xFFFFFFFB;
        // fall through
    case 1:
        if (pEm->Hokan_flg != 0)
        {
            Add_speedXZ(pEm, 0);
        }
        jnt_ret = Joint_move(pEm, Kan, Seq, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)jnt_ret;
        break;
    case 2:
        *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        pEm->Status_flg |= 2;
        break;
    default:
        break;
    }
}

VOID pl_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG res;    // Joint_move / Gacha_ch result
    SHORT spd_new;    // Spd_x after deceleration
    LONG timer0_new;    // Timer0 after the mash-button reduction

    switch (pEm->Routine_2)
    {
    case 0:
        *(UINT*)&pEm->Move_no = 0x30002;    // Move_no 2, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 1;
        pEm->Spd_x = -800;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        Snd_se_stad(0x4010001, (VECTOR*)&pEm->Pos_x);
        pEm->Be_flg &= 0xFFFFFFFB;
        // fall through
    case 1:
        if (pEm->Hokan_flg == 0)
        {
            pEm->Routine_2 = 2;
        }
        Add_speedXZ(pEm, 0);
        Joint_move(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, 0x400);
        pEm->Spd_x += 0x96;
        if ((pEm->Sca_info & 1) != 0)
        {
            pEm->Routine_2 = 5;
        }
        break;
    case 2:
        *(UINT*)&pEm->Move_no = 0x30003;    // Move_no 3, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 3;
        Snd_se_stad(0x22A0001, (VECTOR*)&pEm->Pos_x);
        // fall through
    case 3:
        Add_speedXZ(pEm, 0);
        res = Joint_move(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        spd_new = pEm->Spd_x + 0xF;
        pEm->Spd_x = spd_new;
        if (0 < (INT)((UINT)spd_new << 0x10))
        {
            pEm->Spd_x = 0;
        }
        break;
    case 4:
        *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        return;
    case 5:
        *(UINT*)&pEm->Move_no = 0x30000;    // Move_no 0, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 6;
        Snd_se_stad(0x2290001, (VECTOR*)&pEm->Pos_x);
        Snd_se_stad(0x4020001, (VECTOR*)&pEm->Pos_x);
        Pad_vib_set0(1, 0);
        Pad_vib_set1(5, 0xFA, 0);
        // fall through
    case 6:
        res = Joint_move(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case 7:
        *(UINT*)&pEm->Move_no = 0x30004;    // Move_no 4, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 8;
        pEm->Timer0 = 0x1E;
        if (pEm->Life < 0x96)
        {
            pEm->Timer0 = 0x3C;
        }
        if (pEm->Life < 0x46)
        {
            pEm->Timer0 += 0x32;
        }
        if (pEm->Life < 0x1E)
        {
            pEm->Timer0 += 0x32;
        }
        if (pEm->Life == 0)
        {
            pEm->Timer0 += 100;
        }
        // fall through
    case 8:
        Joint_move(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, 0x10400);
        res = Gacha_ch();
        timer0_new = (USHORT)pEm->Timer0 - 1;
        timer0_new -= res * 5;
        pEm->Timer0 = (SHORT)timer0_new;
        if (timer0_new * 0x10000 < 0)
        {
            pEm->Routine_2 = 9;
        }
        break;
    case 9:
        *(UINT*)&pEm->Move_no = 0x30001;    // Move_no 1, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 10;
        pEm->Damage_cnt = 0;
        // fall through
    case 10:
        res = Joint_move(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, 0x400);
        if (res == 0)
        {
            return;
        }
        pEm->Routine_2 = 11;
        *(UINT*)&pEm->Move_no = 0x30006;    // Move_no 6, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        return;
    case 11:
        res = Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x10400);
        if (res != 0)
        {
            pEm->Routine_2 = 4;
        }
        break;
    default:
        break;
    }
    return;
}

VOID pl_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG res;    // Joint_move / Gacha_ch result
    INT timer0_new;    // Timer0 after the mash-button reduction

    switch (pEm->Routine_2)
    {
    case 0:
        *(UINT*)&pEm->Move_no = 0x30005;    // Move_no 5, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 1;
        pEm->Spd_x = 400;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        Snd_se_stad(0x4020001, (VECTOR*)&pEm->Pos_x);
        pEm->Be_flg &= 0xFFFFFFFB;
        // fall through
    case 1:
        if ((pEm->Move_cnt == 5) && (G.Player.Hokan_flg == 3))
        {
            Snd_se_stad(0x4020001, (VECTOR*)&pEm->Pos_x);
        }
        Add_speedXZ(pEm, 0);
        res = Joint_move(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        if (pEm->Hokan_flg != 0)
        {
            pEm->Spd_x += -0x14;
        }
        else
        {
            pEm->Spd_x += -0x32;
        }
        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
        }
        break;
    case 2:
        *(UINT*)&pEm->Move_no = 0x30004;    // Move_no 4, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 3;
        pEm->Timer0 = 0x1E;
        if (pEm->Life < 0x96)
        {
            pEm->Timer0 = 0x3C;
        }
        if (pEm->Life < 0x46)
        {
            pEm->Timer0 += 0x32;
        }
        if (pEm->Life < 0x1E)
        {
            pEm->Timer0 += 0x32;
        }
        if (pEm->Life == 0)
        {
            pEm->Timer0 += 100;
        }
        // fall through
    case 3:
        Joint_move(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, 0x10400);
        res = Gacha_ch();
        timer0_new = (USHORT)pEm->Timer0 - 1;
        timer0_new -= res * 3;
        pEm->Timer0 = (SHORT)timer0_new;
        if (timer0_new * 0x10000 < 0)
        {
            pEm->Routine_2 = 4;
        }
        break;
    case 4:
        *(UINT*)&pEm->Move_no = 0x30001;    // Move_no 1, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 5;
        pEm->Damage_cnt = 0;
        // fall through
    case 5:
        res = Joint_move(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, 0x400);
        if (res == 0)
        {
            return;
        }
        pEm->Routine_2 = 6;
        *(UINT*)&pEm->Move_no = 0x30006;    // Move_no 6, Move_cnt 0, Hokan_flg 3, Mplay_flg 0, packed as one word
        return;
    case 6:
        res = Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0x10400);
        if (res != 0)
        {
            *(ULONG*)&pEm->Routine_0 = 0x1;    // Routine_0..Routine_3 packed as one word
            pEm->Damage_cnt = 0;
            pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        }
        break;
    default:
        break;
    }
    return;
}

VOID Pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    G.Status_flg |= STAT_PL_BUSY;
    PL_TBL_FN(Pl_die_t, pEm->Routine_1)(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr);
    return;
}

VOID pl_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG jnt_ret;    // Joint_move return value (nonzero when the motion finished)

    switch (pEm->Routine_2)
    {
    case 0:
        *(UINT*)&pEm->Move_no = 0x70002;    // Move_no 2, Move_cnt 0, Hokan_flg 7, Mplay_flg 0, packed as one word
        pEm->Routine_2 = 1;
        *(ULONG*)&pEm->Spd_x = 0;    // Spd_x and Spd_y, two adjacent halfwords, cleared by one word store
        pEm->Spd_z = 0;
        pEm->Damage_cnt |= 0x80;
        Snd_se_stad(0x4030001, (VECTOR*)&pEm->Pos_x);
        pEm->Neck_flg = NECK_FLG_DISABLE;
        Pad_vib_set0(3, 0);
        Pad_vib_set1(8, 200, 0);
        Pad_vib_fade_set(0x5A, 200, 0, 8);
        // falls through: the first call runs Joint_move as well
    case 1:
        jnt_ret = Joint_move(pEm, Kan, Seq, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)jnt_ret;
        break;
    case 2:
        *(ULONG*)&pEm->Routine_0 = 0x7;    // Routine_0..Routine_3 packed as one word
        break;
    }
    if (pEm->Hokan_flg == 0)
    {
        Foot_set_pl(pEm, 0, 1);
    }
    return;
}

VOID Pl_Em_damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ENEMY_WORK* pEnemy;    // enemy that is attacking the player

    G.Status_flg |= STAT_PL_BUSY;
    pEm->Be_flg &= 0xFFFFFFFB;
    pEnemy = (ENEMY_WORK*)pEm->pEnemy_ptr;
    PL_TBL_FN(G.pPldamage_Em, pEnemy->Id - 0x10)(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr);
    return;
}

VOID Pl_Em_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ENEMY_WORK* pEnemy;    // enemy that is killing the player

    G.Status_flg |= STAT_PL_BUSY;
    pEm->Be_flg &= 0xFFFFFFFB;
    pEnemy = (ENEMY_WORK*)pEm->pEnemy_ptr;
    PL_TBL_FN(G.pPldie_Em, pEnemy->Id - 0x10)(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr);
    return;
}

VOID Pl_dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    LONG routine1;    // Routine_1 snapshot
    SHORT timer0_old;    // Timer0 before the decrement
    KAGE_WORK9* pKage;    // shadow (Kage9) work of the player

    routine1 = pEm->Routine_1;
    pKage = (KAGE_WORK9*)pEm->pKage_work;
    if (routine1 != 1)
    {
        if (1 < routine1)
        {
            return;
        }
        if (routine1 != 0)
        {
            return;
        }
        pEm->Routine_1 = 1;
        Kage_work9_color_set((ULONG*)pKage, 0xBFBF10);
        pEm->Timer0 = 0x3C;
    }
    pKage->Half_x += 8;
    pKage->Half_z += 8;
    timer0_old = pEm->Timer0;
    pEm->Timer0 = timer0_old - 1;
    if (timer0_old == 0)
    {
        pEm->Routine_1 = 2;
    }
    return;
}

ULONG Pl_life_down(LONG Down_life, ULONG Mode)
{
    register PLAYER_WORK* pPl = &G.Player;    // local alias for the global player work

    // Small hits are scaled by 1.5 while SYS_ALT_DATA_SET is set or life is above 120, and Sce_timer 3 multiplies them again.
    if (((G.System_flg & SYS_ALT_DATA_SET) || G.Player.Life > 120) && Down_life < 41)
    {
        Down_life += Down_life >> 1;
    }
    if (G.SaveData.Sce_timer == 3)
    {
        if (Down_life < 30)
        {
            Down_life *= 5;
        }
        else if (Down_life < 60)
        {
            Down_life <<= 1;
        }
    }
    pPl->Life -= Down_life;

    if (Mode == 1)
    {
        if (pPl->Life < 0)
        {
            pPl->Life = 0;
            pPl->Status_flg |= 0x1000;
            return 1;
        }
        return 0;
    }

    if (Mode == 0)
    {
        if (pPl->Life < 0)
        {
            if (pPl->Life >= -14 && !(pPl->Status_flg & 0x1000))
            {
                pPl->Life = 0;
                pPl->Status_flg |= 0x1000;
                return 1;
            }
            pPl->Damage_cnt |= 0x80;
            G.System_flg |= SYS_GAME_OVER;
            return 2;
        }
        return 0;
    }
}

ULONG Pl_life_up(LONG Up_life)
{
    register ENEMY_WORK* pPl = &G.Player;    // local alias for the global player work

    pPl->Life += Up_life;
    pPl->Status_flg &= 0xEFFF;
    if (pPl->Life > pPl->Max_life)
    {
        pPl->Life = pPl->Max_life;
    }
}

VECTOR pl_water = { 0 };    // unreferenced water vector

VECTOR Wat_vec00 = { 0 };    // unreferenced water vector

VOID Pl_view_esp_set(ENEMY_WORK* pEm, PARTS_W* pParts)
{
    RCUT*     pCut;    // current room camera cut
    LONG      view_no;    // camera-view table number (1-based; 0 means none)
    LONG      idx;    // index into Pl_view_ofs_tbl
    SHORT     Dir;    // camera yaw
    SHORT     Ofs_dist;    // Ofs_dist column of Pl_view_ofs_tbl (view-edge distance)
    SHORT     Ofs_height;    // Ofs_height column of Pl_view_ofs_tbl (view-edge height)
    INT       Dvx;    // camera X look vector component
    INT       Dvz;    // camera Z look vector component
    SVECTOR   Dist;    // side offset before rotation
    MATRIX    Rot;    // rotation matrix about Y
    SVECTOR   Svec;    // rotated offset, then reused as the effect position
    VECTOR    Dir_vec;    // camera look direction
    VECTOR    Left;    // left frustum edge relative to the player
    VECTOR    Right;    // right frustum edge relative to the player
    VECTOR    Norm;    // view plane normal
    ULONG     Sign;    // sign bit mask
    volatile UCHAR Reserved[8];    // padding to extend the stack frame; never read or written

    if (G.Enemy_num >= 3)
    {
        return;
    }
    view_no = Pl_view_no_tbl[pEm->Type & 0xFFF];
    if (view_no == 0)
    {
        return;
    }
    idx = view_no - 1;
    Ofs_dist = Pl_view_ofs_tbl[idx].Ofs_dist;
    Ofs_height = Pl_view_ofs_tbl[idx].Ofs_height;
    pCut = &G.pRoom->pRcut[G.SaveData.Cut_no];
    Dvx = pCut->View_r[0] - pCut->View_p[0];
    Dvz = pCut->View_r[2] - pCut->View_p[2];
    Dir = Direction_ck(pCut->View_p[0], pCut->View_p[2], pCut->View_r[0], pCut->View_r[2]);

    Dist.vx = Ofs_dist;
    Dist.vy = 0;
    Dist.vz = 0;
    // Clears the identity matrix with five word stores (the last also clears the pad halfword after m[2][2])
    *(LONG*)&Rot.m[0][0] = 0x1000;
    *(LONG*)&Rot.m[0][2] = 0;
    *(LONG*)&Rot.m[1][1] = 0x1000;
    *(LONG*)&Rot.m[2][0] = 0;
    *(LONG*)&Rot.m[2][2] = 0x1000;
    RotMatrixY(Dir + 0x400, &Rot);
    ApplyMatrixSV(&Rot, &Dist, &Svec);

    Left.vx = (pCut->View_p[0] + Svec.vx - pParts->Workm.t[0]) >> 4;
    Left.vy = ((pCut->View_p[1] + Ofs_dist) - pParts->Workm.t[1] - Ofs_height) >> 4;
    Left.vz = (pCut->View_p[2] + Svec.vz - pParts->Workm.t[2]) >> 4;
    Right.vx = (pCut->View_p[0] - Svec.vx - pParts->Workm.t[0]) >> 4;
    Right.vy = ((pCut->View_p[1] - Ofs_dist) - pParts->Workm.t[1] - Ofs_height) >> 4;
    Right.vz = (pCut->View_p[2] - Svec.vz - pParts->Workm.t[2]) >> 4;

    Svec.vx = Pl_view_ofs_tbl[idx].Dir_vx;
    Svec.vy = Pl_view_ofs_tbl[idx].Dir_vy;
    Svec.vz = 0;
    ApplyMatrix(&pParts->Workm, &Svec, &Norm);
    OuterProduct0(&Norm, &Left, &Left);
    OuterProduct0(&Norm, &Right, &Right);

    Sign = 0x80000000;
    if ((Left.vy < 0) && !(Right.vy & Sign) && ((Left.vx ^ Right.vx) & Sign) && ((Left.vz ^ Right.vz) & Sign))
    {
        Dir_vec.vx = Dvx;
        Dir_vec.vy = pCut->View_r[1] - pCut->View_p[1];
        Dir_vec.vz = Dvz;
        VectorNormal(&Dir_vec, &Dir_vec);

        Svec.vx = ((SHORT)(Dir_vec.vx >> 3) + (SHORT)pCut->View_p[0]) - (Rnd_u32() - 0x80);
        Svec.vy = ((SHORT)(Dir_vec.vy >> 3) + (SHORT)pCut->View_p[1]) - (Rnd_u32() - 0x80);
        Svec.vz = ((SHORT)(Dir_vec.vz >> 3) + (SHORT)pCut->View_p[2]) - (Rnd_u32() - 0x80);
        Esp_call(0x70002C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);

        if (idx != 0)
        {
            Dist.vx = (SHORT)(Dir_vec.vx >> 3) + (SHORT)pCut->View_p[0];
            Dist.vy = (SHORT)(Dir_vec.vy >> 3) + (SHORT)pCut->View_p[1];
            Dist.vz = (SHORT)(Dir_vec.vz >> 3) + (SHORT)pCut->View_p[2];
            Svec.vx = Dist.vx - (Rnd_u32() * 2 - 0x100);
            Svec.vy = Dist.vy - (Rnd_u32() * 2 - 0x100);
            Svec.vz = Dist.vz - (Rnd_u32() * 2 - 0x100);
            Esp_call(0x70002C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - (Rnd_u32() * 2 - 0x100);
            Svec.vy = Dist.vy - (Rnd_u32() * 2 - 0x100);
            Svec.vz = Dist.vz - (Rnd_u32() * 2 - 0x100);
            Esp_call(0x70002C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - (Rnd_u32() * 2 - 0x100);
            Svec.vy = Dist.vy - (Rnd_u32() * 2 - 0x100);
            Svec.vz = Dist.vz - (Rnd_u32() * 2 - 0x100);
            Esp_call(0x70002C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - (Rnd_u32() * 2 - 0x100);
            Svec.vy = Dist.vy - (Rnd_u32() * 2 - 0x100);
            Svec.vz = Dist.vz - (Rnd_u32() * 2 - 0x100);
            Esp_call(0x70002C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - (Rnd_u32() * 2 - 0x100);
            Svec.vy = Dist.vy - (Rnd_u32() * 2 - 0x100);
            Svec.vz = Dist.vz - (Rnd_u32() * 2 - 0x100);
            Esp_call(0x70002C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
        }
    }
}

PL_FUNC Pl_dm[6] =
{
    pl_dm00,    // 0 //
    pl_dm00,    // 1 //
    pl_dm01,    // 2 //
    pl_dm01,    // 3 //
    pl_dm02,    // 4 //
    pl_dm03     // 5 //
};

PL_FUNC Pl_die_t[1] =
{
    pl_die00     // 0 //
};

UCHAR Pl_view_no_tbl[20] =    // indexed by Type & 0xFFF
{
    0x00,    // 0 //
    0x00,    // 1 //
    0x01,    // 2 //
    0x01,    // 3 //
    0x01,    // 4 //
    0x01,    // 5 //
    0x01,    // 6 //
    0x02,    // 7 //
    0x03,    // 8 //
    0x00,    // 9 //
    0x00,    // 10 //
    0x00,    // 11 //
    0x00,    // 12 //
    0x01,    // 13 //
    0x00,    // 14 //
    0x00,    // 15 //
    0x00,    // 16 //
    0x00,    // 17 //
    0x00,    // 18 //
    0x01     // 19 //
};

PL_VIEW_OFS Pl_view_ofs_tbl[3] =    // camera-view table, indexed in step with Pl_view_no_tbl
{
    { 100, 0, 4096, 120 },     // 0 //
    { 400, 0, 4096, 150 },     // 1 //
    { 400, 3120, 5320, 0 }     // 2 //
};

// Analog-stick deflection class, the index into the pad speed scale Pad_speed_scale_tbl: 0 with the analog
// stick centred, deflection / 8 (1..10) while it is tilted, 10 at full tilt, for the digital pad and
// while Pl_stk_in is set.
CHAR Ana_mode;

ULONG (*gpPl_pac_ptr)[1];     // player TMD packet pointer

ULONG (*gpPl_tmd_ptr)[1];     // player TMD pointer

ULONG (*gpPl_pac2_ptr)[1];    // sub-model TMD packet pointer

ULONG (*gpPl_tmd2_ptr)[1];    // sub-model TMD pointer
