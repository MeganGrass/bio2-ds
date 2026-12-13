/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PLAYER.C
 */

#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define SND_TU_ARMS_SET_ALT_DECL

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGS.H>
#include <LIBGTE.H>
#include "PLAYER.H"
#include "CD.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "GAME.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "OM.H"
#include "OMA.H"
#include "PAD.H"
#include "PL_WEP.H"
#include "PL_WEP2.H"
#include "ROOM.H"
#include "SCA.H"
#include "SND.H"
#include "SPL_SCE.H"
#include "STATUS.H"
#include "SUB.H"
#include "MATRIX.H"
#include "LIB\DIV_CK.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_COMMON.H"
#include "FLAG\FLAG_DOORDEMO.H"
#include "FLAG\FLAG_ROOM_PL.H"
#include "FLAG\FLAG_SCENARIO.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "MEM_MAP.H"
#include "INPUT\PAD_DEF.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_OM.H"
#include "SPL\SPL_TBL.H"

const UCHAR PldStr[4] = "PLD";    // Cd_read file name, in .rdata

#include "FILE\FILE_PLD.H"

UCHAR Pl_neck_timer = 0x2D;                         // calls left before Pl_neck picks a new target
UCHAR Pl_poison_tint = 0x00;                        // poison tint level (0 to 0x40)
UCHAR Pld_name[40] = "d:/bio2/pl0/pld/pl00ch.pld";  // PLD file path; unreferenced

// Routine_0 handlers; slot 8 is the constant PL_ROUTINE_8 (0x80700FB8), not a function address
PL_FUNC Pl_routine_0[9] =
{
    Pl_init,                          // PL_R0_INIT //
    Pl_move,                          // PL_R0_MOVE //
    Pl_damage,                        // PL_R0_DAMAGE //
    Pl_die,                           // PL_R0_DIE //
    Spl_Scenario,                     // PL_R0_SCENARIO //
    Pl_Em_damage,                     // PL_R0_EM_DAMAGE //
    Pl_Em_die,                        // PL_R0_EM_DIE //
    Pl_dead,                          // PL_R0_DEAD //
    (PL_FUNC)PL_ROUTINE_8             // 8 //
};

// pad handlers of the Routine_1 moves
PL_FUNC Pl_mv_pad[12] =
{
    pl_mv00_pad,    // PL_R1_MV_STAND //
    pl_mv01_pad,    // PL_R1_MV_WALK //
    pl_mv02_pad,    // PL_R1_MV_RUN //
    pl_mv03_pad,    // PL_R1_MV_BACK //
    pl_mv04_pad,    // PL_R1_MV_TURN //
    pl_mv05_pad,    // PL_R1_MV_AIM //
    pl_mv06_pad,    // PL_R1_MV_ITEM_GET //
    pl_mv07_pad,    // PL_R1_MV_STAIRS //
    pl_mv08_pad,    // PL_R1_MV_CLIMB //
    pl_mv09_pad,    // PL_R1_MV_JUMP_DOWN //
    pl_mv0a_pad,    // PL_R1_MV_PUSH //
    pl_mv0b_pad     // PL_R1_MV_QUARTER_STEP //
};

// motion handlers of the Routine_1 moves
PL_FUNC Pl_mv[12] =
{
    pl_mv00,    // PL_R1_MV_STAND //
    pl_mv01,    // PL_R1_MV_WALK //
    pl_mv02,    // PL_R1_MV_RUN //
    pl_mv03,    // PL_R1_MV_BACK //
    pl_mv04,    // PL_R1_MV_TURN //
    pl_mv05,    // PL_R1_MV_AIM //
    pl_mv06,    // PL_R1_MV_ITEM_GET //
    pl_mv07,    // PL_R1_MV_STAIRS //
    pl_mv08,    // PL_R1_MV_CLIMB //
    pl_mv09,    // PL_R1_MV_JUMP_DOWN //
    pl_mv0a,    // PL_R1_MV_PUSH //
    pl_mv0b     // PL_R1_MV_QUARTER_STEP //
};

VECTOR Pl_kage_pos = { 0 };    // shadow position
VECTOR pl_water = { 0 };       // unreferenced
VECTOR Wat_vec00 = { 0 };      // unreferenced

// hit reaction handlers, by Routine_1
PL_FUNC Pl_dm[6] =
{
    pl_dm00,    // PL_R1_DM_FLINCH_0 //
    pl_dm00,    // PL_R1_DM_FLINCH_1 //
    pl_dm01,    // PL_R1_DM_STAGGER_0 //
    pl_dm01,    // PL_R1_DM_STAGGER_1 //
    pl_dm02,    // PL_R1_DM_KNOCKBACK //
    pl_dm03     // PL_R1_DM_KNOCKDOWN //
};

// death handlers, by Routine_1
PL_FUNC Pl_die_t[1] =
{
    pl_die00     // PL_R1_DIE //
};

// Pl_view_ofs_tbl row + 1 by PlWeapon(pEm), 0 = none
UCHAR Pl_view_no_tbl[20] =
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

// camera-view records, selected through Pl_view_no_tbl
PL_VIEW_OFS Pl_view_ofs_tbl[3] =
{
    { 100, 0, 4096, 120 },     // 0 //
    { 400, 0, 4096, 150 },     // 1 //
    { 400, 3120, 5320, 0 }     // 2 //
};

CHAR Ana_mode;    // turn-input strength set by PAD.C: index into Pad_speed_scale_tbl, 0 to 10

ULONG (*gpPl_pac_ptr)[1];     // part 11's pPacket, saved by Player_set
ULONG (*gpPl_tmd_ptr)[1];     // part 11's pTmd, saved by Player_set
ULONG (*gpPl_pac2_ptr)[1];    // part 11's pPacket2, saved by Player_set
ULONG (*gpPl_tmd2_ptr)[1];    // part 11's pTmd2, saved by Player_set

ULONG Pl_model_set(ENEMY_WORK* pEm, ULONG pData, UCHAR Tpage, UCHAR Clut)
{
    ULONG* pOfs;      // offset table at the head of the PLD data
    ULONG* pTmd_top;  // TMD header; pTmd and pTmd2 are 3 and 10 words in
    ULONG  Mem;       // TIM block, base of the parts work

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

VOID Player_set(ENEMY_WORK* pEm)
{
    INT tbl_ofs;                        // PL_DATA_TBL offset in the PLD file
    INT kan_ofs;                        // Kan table offset
    INT Tim_ofs;                        // offset of the TIM block; everything before it is copied to Cd_top
    ULONG* pTmd_top;                    // TMD header; pTmd and pTmd2 are 3 and 10 words in
    PARTS_W* pParts;
    ULONG ck_res;                       // Flg_ck result
    UCHAR* Jh_top;                      // Jh work area, Ids 14 and 10 only
    UCHAR* Mem = PLD_LOAD_BUF;          // load buffer: word table, then data
    UCHAR* Cd_top = PL_MODEL_COPY_BUF;  // copy of the buffer, used as the data base
    PL_DATA_TBL* pTbl;                  // section-offset table at the head of the PLD file

    Cd_read((UINT)Pld_no[pEm->Id], (ULONG*)PLD_LOAD_BUF, CD_READ_TASK, (UCHAR*)PldStr);
    tbl_ofs = *(INT*)PLD_LOAD_BUF;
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
    // Ids 14 and 10 reserve 0x2800 bytes of Jh work ahead of the parts work
    Tim_ofs = pTbl->Tim_ofs;
    Mem = Cd_top + Tim_ofs;
    if ((pEm->Id == PLD_0E) || (pEm->Id == PLD_0A))
    {
        Jh_top = Mem;
        Mem += 0x2800;
    }
    G.pPl_emd_top = (ULONG*)PartsWork_set(pEm, (ULONG)Mem);
    Mem = (UCHAR*)PartsWork_link(pEm, PL_PACKET_BUF, pEm->pKan_t_ptr, 1);
    if (pEm->Id == PLD_0E)
    {
        Aida_Jh_init(pEm, (ULONG)Jh_top);
    }
    if (pEm->Id == PLD_0A)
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
    if (pEm->Id == PLD_0D)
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
        pEm->Type = ITEM_00;
    }
    Pl_weapon_ch(pEm);
    pEm->Sc_id = PL_SC_ID_PL;
    G.SaveData.Change_player = (SHORT)pEm->Id;
    G.Player.Water = 0;
    if (SysFlag(SYS_SPAD_STACK))
    {
        SetSpadStack2();
        Snd_sys_arms_set(PlWeapon(pEm));
        ResetSpadStack2();
    }
    else
    {
        Snd_sys_arms_set(PlWeapon(pEm));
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
    if ((pEm->Id == PLD_0E) || (pEm->Id == PLD_0A))
    {
        pEm->pSin_parts_ptr->Be_flg |= PARTS_BE_NO_DRAW;
    }
    Pl_poison_tint = 0;
    if (((pEm->Id == PLD_00) || (pEm->Id == PLD_02)) && (ck_res = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_62), ck_res != 0))
    {
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
    }
    ck_res = Tama_ck_i(PlWeapon(pEm));
    if (ck_res != 0)
    {
        pEm->Status_flg |= STATUS_FLG_TAMA_CK;
    }
    return;
}

VOID Pl_before(ENEMY_WORK* pEm)
{
    ULONG ck_res;  // Flg_ck result

    if (!StopFlag(STOP_PL) && (pEm->Id < PLD_0A) && ((pEm->Id & PLD_CLAIRE) != 0))
    {
        Op_PartsSort05(pEm);
    }
    else
    {
        if (pEm->Id == PLD_0E)
        {
            Aida_Jh_move(pEm);
        }
        if ((pEm->Id == PLD_0F) && (ck_res = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_255), ck_res != 0))
        {
            Op_PartsSort06(pEm);
        }
    }
    return;
}

VOID Pl_after(ENEMY_WORK* pEm)
{
    if (pEm->Id == PLD_0A)
    {
        Pl_jh_move(pEm);
    }
    return;
}

VOID Player_move(ENEMY_WORK* pEm)
{
    BOOL tick;           // true on the frame the poison countdown (Poison_down) expires
    INT Life;            // Life scaled by 1 << 15 for the fixed-point divide
    UINT life_col;       // life fraction, 0x80 at full life, used as the green and blue channels
    INT Max_life;
    PARTS_W* pParts;
    SVECTOR unused_vec;  // unused; reserves a stack slot

    (VOID)unused_vec;
    if (StopFlag(STOP_PL))
    {
        return;
    }
    G.Status_flg &= ~STAT_BG_HOLD;
    G.Room_player_flg &= ~(ROOM_PF_STATE_A | ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_A | ROOM_PF_WEAPON_B);
    if ((pEm->Damage_cnt & DAMAGE_CNT_MASK) != 0)
    {
        pEm->Damage_cnt--;
    }
    if (pEm->Id == PLD_0D)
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
        // poison tint rises to 0x40 while poisoned, fades otherwise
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
    PL_TBL_FN(Pl_routine_0, pEm->Routine_0)(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr);
    Pl_neck(pEm, 7000, 1500);
    Rot_neck(pEm, pEm->Cdir_y);
    if (PlWeapon(pEm) == ITEM_12)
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
    ULONG ck_res;     // Flg_ck result
    PARTS_W* pParts;  // parts array; extra part 0xF of Ids 14 and 15
    PARTS_W* pNeck;   // parts array; PartsNeck of [8] holds the neck limits
    PARTS_W* pBody;   // parts array; extra parts 0xF to 0x12
    UINT be_0f;       // Be_flg of part 0xF, read before the stores
    UINT be_10;       // Be_flg of part 0x10, read before the stores
    UINT be_flg;      // Be_flg of part 0xF, read through a volatile pointer
    INT half_z;       // half-depth of the shadow (Kage9) quad
    UINT half_x;      // half-width of the shadow (Kage9) quad

    *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
    pEm->Damage_flg = DAMAGE_FLG_NONE;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;
    pEm->pEnemy_ptr = (ULONG*)pEm;
    pEm->pEnemy_neck = &pEm->Be_flg;
    SetMove(pEm, PL_WMOT_IDLE, 0, PL_HOKAN_NONE);
    JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x100);
    half_x = 500;
    pNeck = pEm->pSin_parts_ptr;
    pEm->Neck_no = 8;
    pEm->Neck_flg = 0;
    PartsNeck(&pNeck[8])->Add_dir_y = 0x60;
    PartsNeck(&pNeck[8])->Add_dir_z = 0x60;
    PartsNeck(&pNeck[8])->L_rot_y = ANGLE_45;
    PartsNeck(&pNeck[8])->N_rot_y = 0;
    PartsNeck(&pNeck[8])->N_rot_z = 0;
    PartsNeck(&pNeck[8])->L_rot_z = 0x138;
    half_z = 600;
    if ((((pEm->Id == PLD_01) || (pEm->Id == PLD_03)) || (pEm->Id == PLD_05)) || ((pEm->Id == PLD_07 || (pEm->Id == PLD_09))))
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
    if (pEm->Id == PLD_0E)
    {
        pParts = pEm->pSin_parts_ptr;
        pEm->Atd[0].Ofs_y = -0x546;
        pEm->Atd[0].At_w = 0x15E;
        pEm->Atd[0].At_h = 0x546;
        pEm->Atd[0].At_d = 0x15E;
        pEm->Atd[0].W = 0x15E;
        pEm->Atd[0].D = 0x15E;
        pParts[0xF].Be_flg = 0;
        ck_res = Flg_ck(G.SaveData.Scenario_flg, SCENARIO_FLG_80);
        if (ck_res != 0)
        {
            pParts[0xF].Be_flg = PARTS_BE_PRESENT;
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
        PartsNeck(&pParts[0xF])->N_rot_y = 0;
        PartsNeck(&pParts[0xF])->N_rot_z = 0;
    }
    if (pEm->Id == PLD_0F)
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
        PartsNeck(&pParts[0xF])->N_rot_y = 0;
        PartsNeck(&pParts[0xF])->N_rot_z = 0;
        pParts[0xF].Be_flg = be_flg | PARTS_BE_KEEP_WORKM;
        ck_res = Flg_ck(G.SaveData.Common_flg, COMMON_FLG_255);
        half_x = 0x172;
        if (ck_res != 0)
        {
            pParts[0xF].Be_flg |= PARTS_BE_PRESENT;
        }
        half_z = 0x1CC;
    }
    if (((pEm->Id == PLD_01) || (pEm->Id == PLD_03)) || ((pEm->Id == PLD_05 || ((pEm->Id == PLD_07 || (pEm->Id == PLD_09))))))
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
        PartsNeck(&pBody[0xF])->N_rot_y = 0;
        PartsNeck(&pBody[0xF])->N_rot_z = 0;
        pBody[0xF].Cdir_y = 0;
        pBody[0x10].Pos_z = 0;
        PartsNeck(&pBody[0x10])->N_rot_y = 0;
        PartsNeck(&pBody[0x10])->N_rot_z = 0;
        pBody[0x10].Cdir_y = 0;
        pBody[0x11].Pos_z = 0;
        PartsNeck(&pBody[0x11])->N_rot_y = 0;
        PartsNeck(&pBody[0x11])->N_rot_z = 0;
        pBody[0x11].Cdir_y = 0;
        pBody[0x12].Pos_z = 0;
        PartsNeck(&pBody[0x12])->N_rot_y = 0;
        PartsNeck(&pBody[0x12])->N_rot_z = 0;
        pBody[0x12].Cdir_y = 0;
        pBody[0xF].Be_flg = be_0f | (PARTS_BE_PRESENT | PARTS_BE_KEEP_WORKM);
        pBody[0x10].Be_flg = be_10 | (PARTS_BE_PRESENT | PARTS_BE_KEEP_WORKM);
        pBody[0x11].Be_flg |= PARTS_BE_PRESENT | PARTS_BE_KEEP_WORKM;
        pBody[0x12].Be_flg |= PARTS_BE_PRESENT | PARTS_BE_KEEP_WORKM;
    }
    if ((G.Kage9[0].Be_flg & 1) == 0)
    {
        Kage_work9_set((ULONG*)&pEm->pKage_work, 0, half_x | half_z << 0x10, 0, (VECTOR*)pEm->pSin_parts_ptr->Workm.t);
    }
    if (PlWeapon(pEm) == ITEM_12)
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
    LONG prev_life_u;                 // D_life_u before it is re-evaluated
    SCHAR* pLife_u = &pEm->D_life_u;  // alias of D_life_u
    LONG life;
    ULONG ck_res;                     // Oma_pl_updown_ck result

    if ((pEm->Routine_2 == RNO_INIT) || (pEm->Move_cnt == 0))
    {
        life = pEm->Life;
        prev_life_u = *pLife_u;
        pEm->D_life_u = PL_DLIFE_FINE;
        if (life < 0x65)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (G.Player.Poison_timer != 0)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life < 0x15)
        {
            pEm->D_life_u = PL_DLIFE_DANGER;
        }
        if (prev_life_u != *pLife_u)
        {
            pEm->Routine_2 = RNO_INIT;
        }
    }
    if ((Key & (KEY_RIGHT | KEY_LEFT)) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_TURN, RNO_INIT);
    }
    if ((Key & KEY_DOWN) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_BACK, RNO_INIT);
    }
    if ((Key & KEY_FORWARD) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
        if ((Key & KEY_RUN) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
        }
    }
    if (((Key & KEY_ACTION) != 0) || ((Key_trg & KEY_ACTION) != 0))
    {
        if ((((USHORT*)&pEm->Sca_info)[1] & SCA_HIT_STAIRS) != 0)
        {
            Sca_hit_stairs(pEm, 0x1C2, (SCA_DATA*)pStairs);
            return;
        }
        ck_res = Oma_pl_updown_ck(pEm->Id + 4);
        if (ck_res != 0)
        {
            return;
        }
        if ((Key_trg & KEY_ACTION) != 0)
        {
            G.Status_flg |= STAT_INSPECT;
        }
    }
    if (((Key & KEY_AIM) != 0) && (PlWeapon(pEm) != ITEM_00))
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
    }
    return;
}

VOID pl_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT timer0_new;                   // new Timer0 value after the increment
    ULONG jnt_ret;                      // JointMove result (nonzero when the motion ended)
    USHORT u_tmp;                       // PlWeapon(pEm)
    USHORT mot_no;
    USHORT taiki_mot[3] = { PL_WMOT_IDLE, PL_WMOT_IDLE_CAUTION, PL_WMOT_IDLE_DANGER };  // idle motion numbers by life class

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        mot_no = taiki_mot[pEm->D_life_u];
        pEm->Routine_2 = PL_MV00_IDLE;
        SetMove(pEm, mot_no, 0, PL_HOKAN_NORMAL);
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        pEm->Timer0 = 0;
        // fall through
    case PL_MV00_IDLE:
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        timer0_new = pEm->Timer0 + 1;
        pEm->Timer0 = timer0_new;
        if ((300 < timer0_new) && (pEm->Id == PLD_0B))
        {
            u_tmp = PlWeapon(pEm);
            if ((u_tmp == ITEM_19) || ((u_tmp < ITEM_02 || (u_tmp == ITEM_08))))
            {
                SetMove(pEm, PL_WMOT_LONG_IDLE, 0, PL_HOKAN_NORMAL);
                pEm->Routine_2 = PL_MV00_LONG_IDLE;
            }
        }
        break;
    case PL_MV00_LONG_IDLE:
        jnt_ret = JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        if (jnt_ret == 0)
        {
            return;
        }
        SetMove(pEm, PL_WMOT_LONG_IDLE_LOOP, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV00_LONG_IDLE_LOOP;
        break;
    case PL_MV00_LONG_IDLE_LOOP:
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        break;
    }
    return;
}

VOID pl_mv01_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    LONG prev_life_u;                          // D_life_u before it is re-evaluated
    SCHAR* pLife_u = &pEm->D_life_u;           // alias of D_life_u
    LONG life;
    ULONG ck_res;                              // Oma_pl_updown_ck result
    ULONG* pStatus_flg;                        // alias of G.Status_flg
    INT i_tmp;                                 // turn amount per frame (walk speed x stick scale)
    UCHAR walk_spd[3] = { 0x28, 0x20, 0x10 };  // walking turn speed by life class

    if ((pEm->Routine_2 == RNO_INIT) || (pEm->Move_cnt == 0))
    {
        life = pEm->Life;
        prev_life_u = *pLife_u;
        pEm->D_life_u = PL_DLIFE_FINE;
        if (life < 0x65)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (G.Player.Poison_timer != 0)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life < 0x15)
        {
            pEm->D_life_u = PL_DLIFE_DANGER;
        }
        if (prev_life_u != *pLife_u)
        {
            pEm->Routine_2 = RNO_INIT;
        }
    }
    if ((Key & KEY_FORWARD) == 0)
    {
        *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
        if ((Key & (KEY_RIGHT | KEY_LEFT)) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_TURN, RNO_INIT);
        }
        if ((Key & KEY_DOWN) == 0)
        {
            return;
        }
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_BACK, RNO_INIT);
        return;
    }
    if ((Key & KEY_RIGHT) != 0)
    {
        i_tmp = (INT)walk_spd[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
        pEm->Cdir_y = ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x5A) + (SHORT)pEm->Cdir_y;
    }
    if ((Key & KEY_LEFT) != 0)
    {
        i_tmp = (INT)walk_spd[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
        pEm->Cdir_y = (SHORT)pEm->Cdir_y - ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x5A);
    }
    if ((Key & KEY_RUN) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
    }
    pStatus_flg = &G.Status_flg;
    if ((*pStatus_flg & STAT_OM_MOVE) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_PUSH, RNO_INIT);
    }
    if (((Key & KEY_ACTION) != 0) || ((Key_trg & KEY_ACTION) != 0))
    {
        if ((((USHORT*)&pEm->Sca_info)[1] & SCA_HIT_STAIRS) != 0)
        {
            Sca_hit_stairs(pEm, 0x1C2, (SCA_DATA*)pStairs);
            return;
        }
        ck_res = Oma_pl_updown_ck(pEm->Id + 4);
        if (ck_res != 0)
        {
            return;
        }
        if ((Key_trg & KEY_ACTION) != 0)
        {
            *pStatus_flg |= STAT_INSPECT;
        }
    }
    if (((Key & KEY_AIM) != 0) && (PlWeapon(pEm) != ITEM_00))
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
    }
    return;
}

VOID pl_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    INT s_tmp;
    SHORT spd_x;                      // Spd_x copy, damped while wading
    PARTS_W* pParts;
    SHORT walk_mot[3] = { PL_WMOT_WALK, PL_WMOT_WALK_CAUTION, PL_WMOT_WALK_DANGER };  // walk motion numbers by life class
    SVECTOR esp_ofs;                  // splash offset passed to EspCall

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        s_tmp = walk_mot[pEm->D_life_u];
        pEm->Routine_2 = PL_MV_LOOP;
        SetMove(pEm, s_tmp, 0, PL_HOKAN_NORMAL);
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Room_player_flg |= ROOM_PF_STATE_B;
        // fall through
    case PL_MV_LOOP:
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        if (MoveFlag(pEm, SEQ_STEP))
        {
            Snd_se_walk(STEP_WALK, PartsFootMv(pEm), pEm);
            G.Room_player_flg |= ROOM_PF_STATE_B;
        }
        if ((pEm->Water != 0) && ((pEm->Move_cnt & 1) != 0))
        {
            pParts = pEm->pSin_parts_ptr;
            esp_ofs.vx = 0;
            esp_ofs.vy = 300;
            esp_ofs.vz = 0;
            if ((INT)pEm->Water < pParts[0xB].Workm.t[1] + 300)
            {
                EspCall(0x1A, 0, 0, Rnd() * 4 + 0x60CU, pEm->Cdir_y, &pParts[0xB].Workm, &esp_ofs);
            }
            pParts = pEm->pSin_parts_ptr;
            if ((INT)pEm->Water < pParts[0xE].Workm.t[1] + 300)
            {
                EspCall(0x1A, 0, 0, Rnd() * 4 + 0x60CU, pEm->Cdir_y, &pParts[0xE].Workm, &esp_ofs);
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
    LONG prev_life_u;                             // D_life_u before it is re-evaluated
    SCHAR* pLife_u = &pEm->D_life_u;              // alias of D_life_u
    LONG life;
    INT i_tmp;                                    // turn amount per frame (run speed x stick scale)
    ULONG ck_res;                                 // Oma_pl_updown_ck result
    UCHAR run_spd_tbl[3] = { 0x38, 0x30, 0x18 };  // running turn speed by life class

    if ((pEm->Routine_2 == RNO_INIT) || (pEm->Move_cnt == 0))
    {
        life = pEm->Life;
        prev_life_u = *pLife_u;
        pEm->D_life_u = PL_DLIFE_FINE;
        if (life < 0x65)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (G.Player.Poison_timer != 0)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life < 0x15)
        {
            pEm->D_life_u = PL_DLIFE_DANGER;
        }
        if (prev_life_u != *pLife_u)
        {
            pEm->Routine_2 = RNO_INIT;
        }
    }
    if ((Key & (KEY_FORWARD | KEY_RUN)) != (KEY_FORWARD | KEY_RUN))
    {
        *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
        if ((Key & (KEY_RIGHT | KEY_LEFT)) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_TURN, RNO_INIT);
        }
        if ((Key & KEY_DOWN) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_BACK, RNO_INIT);
        }
        if ((Key & KEY_FORWARD) == 0)
        {
            return;
        }
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
        return;
    }
    if (0x32 < pEm->Spd_x)
    {
        if ((Key & KEY_RIGHT) != 0)
        {
            i_tmp = (INT)run_spd_tbl[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
            pEm->Cdir_y = ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x50) + (SHORT)pEm->Cdir_y;
        }
        if ((Key & KEY_LEFT) != 0)
        {
            i_tmp = (INT)run_spd_tbl[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
            pEm->Cdir_y = (SHORT)pEm->Cdir_y - ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x50);
        }
    }
    if (((Key & KEY_ACTION) != 0) || ((Key_trg & KEY_ACTION) != 0))
    {
        if ((((USHORT*)&pEm->Sca_info)[1] & SCA_HIT_STAIRS) != 0)
        {
            Sca_hit_stairs(pEm, 0x1C2, (SCA_DATA*)pStairs);
            return;
        }
        ck_res = Oma_pl_updown_ck(pEm->Id + 4);
        if (ck_res != 0)
        {
            return;
        }
        if ((Key_trg & KEY_ACTION) != 0)
        {
            G.Status_flg |= STAT_INSPECT;
        }
    }
    if (((Key & KEY_AIM) != 0) && (PlWeapon(pEm) != ITEM_00))
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
    }
    return;
}

VOID pl_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    LONG dir_ofs;                    // random yaw offset for the Id 13 effect
    UCHAR mot_no;
    SHORT spd_x;                     // Spd_x copy, damped while wading
    PARTS_W* pParts;
    PARTS_W* pParts2;                // parts array, source of the Id 13 effect position
    UCHAR mot_tbl[3] = { PL_WMOT_RUN, PL_WMOT_RUN_CAUTION, PL_WMOT_RUN_DANGER };  // run motion numbers by life class
    SVECTOR esp_ofs;                 // effect offset passed to EspCall

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        mot_no = mot_tbl[pEm->D_life_u];
        pEm->Routine_2 = PL_MV_LOOP;
        SetMove(pEm, mot_no, 0, PL_HOKAN_NORMAL);
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Room_player_flg |= ROOM_PF_LOUD_STEP;
        // fall through
    case PL_MV_LOOP:
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        if (MoveFlag(pEm, SEQ_STEP))
        {
            Snd_se_walk(STEP_RUN, PartsFootMv(pEm), pEm);
            G.Room_player_flg |= ROOM_PF_LOUD_STEP;
        }
        if ((pEm->Water != 0) && ((pEm->Move_cnt & 1) != 0))
        {
            pParts = pEm->pSin_parts_ptr;
            esp_ofs.vx = 0;
            esp_ofs.vy = 300;
            esp_ofs.vz = 0;
            if ((INT)pEm->Water < pParts[0xB].Workm.t[1] + 300)
            {
                EspCall(0x1A, 0, 0, Rnd() * 4 + 0x60CU, pEm->Cdir_y, &pParts[0xB].Workm, &esp_ofs);
            }
            pParts = pEm->pSin_parts_ptr;
            if ((INT)pEm->Water < pParts[0xE].Workm.t[1] + 300)
            {
                EspCall(0x1A, 0, 0, Rnd() * 4 + 0x60CU, pEm->Cdir_y, &pParts[0xE].Workm, &esp_ofs);
            }
        }
        if ((pEm->Id == PLD_0D) && ((pEm->Move_cnt & 7) == 7))
        {
            pParts2 = pEm->pSin_parts_ptr;
            esp_ofs.vx = 0x100 - Rnd() * 2;
            esp_ofs.vy = -0x2E8 - Rnd() * 2;
            esp_ofs.vz = 0x100 - Rnd() * 2;
            dir_ofs = Rnd() * 2 + -(ANGLE_180 + 256);
            EspCall(0x01, 6, 4, 0x2000, pEm->Cdir_y - dir_ofs, &pParts2->Workm, &esp_ofs);
        }
        break;
    }
    if (pEm->D_life_u < PL_DLIFE_DANGER)
    {
        pEm->Spd_x = pEm->Spd_x + -0x11;
    }
    if ((INT)pEm->Water < pEm->Ground + -500)
    {
        spd_x = pEm->Spd_x;
        pEm->Spd_x = spd_x - spd_x / 3;    // two thirds of the speed in deep water
    }
    Add_speedXZ(pEm, 0);
    return;
}

VOID pl_mv03_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    LONG prev_life_u;                        // D_life_u before it is re-evaluated
    SCHAR* pLife_u = &pEm->D_life_u;         // alias of D_life_u
    LONG life;
    INT i_tmp;                               // turn amount per frame (backwalk speed x stick scale)
    UCHAR bw_spd[3] = { 0x28, 0x10, 0x10 };  // back-walk turn speed by life class

    if ((pEm->Routine_2 == RNO_INIT) || (pEm->Move_cnt == 0))
    {
        life = pEm->Life;
        prev_life_u = *pLife_u;
        pEm->D_life_u = PL_DLIFE_FINE;
        if (life < 0x65)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (G.Player.Poison_timer != 0)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life < 0x15)
        {
            pEm->D_life_u = PL_DLIFE_DANGER;
        }
        if (prev_life_u != *pLife_u)
        {
            pEm->Routine_2 = RNO_INIT;
        }
    }
    if ((Key & KEY_DOWN) == 0)
    {
        *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
        if ((Key & (KEY_RIGHT | KEY_LEFT)) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_TURN, RNO_INIT);
        }
        if ((Key & KEY_FORWARD) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
        }
    }
    else
    {
        if ((Key & KEY_RIGHT) != 0)
        {
            i_tmp = (INT)bw_spd[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
            pEm->Cdir_y = ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x5A) + (SHORT)pEm->Cdir_y;
        }
        if ((Key & KEY_LEFT) != 0)
        {
            i_tmp = (INT)bw_spd[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
            pEm->Cdir_y = (SHORT)pEm->Cdir_y - ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x5A);
        }
        if ((Key_trg & KEY_ACTION) != 0)
        {
            G.Status_flg |= STAT_INSPECT;
        }
        if (((Key & KEY_AIM) != 0) && (PlWeapon(pEm) != ITEM_00))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
        }
    }
    return;
}

VOID pl_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UINT b_tmp;                                    // Move_cnt snapshot taken before the motion is reset
    UCHAR mot_no;
    SHORT spd_x;                                   // Spd_x copy, damped while wading
    UCHAR u_tmp;                                   // Move_cnt restored between the two Spd_get calls
    ULONG ck_res;                                  // Lim_dir_ck result (nonzero when an enemy is found)
    PARTS_W* pParts;
    UCHAR backwalk_mot[3] = { PL_MOT_BACK, PL_MOT_BACK_CAUTION, PL_MOT_BACK_CAUTION };  // back-walk motion numbers by life class
    SVECTOR esp_ofs;                               // splash offset passed to EspCall

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        mot_no = backwalk_mot[pEm->D_life_u];
        pEm->Routine_2 = PL_MV_LOOP;
        SetMove(pEm, mot_no, 0, PL_HOKAN_NORMAL);
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        pEm->Timer2 = 0;
        pEm->Timer3 = 0;
        G.Room_player_flg |= ROOM_PF_STATE_B;
        // fall through
    case PL_MV_LOOP:
        if ((pEm->Timer3 == 0) && (pEm->D_life_u == PL_DLIFE_FINE))
        {
            ck_res = Lim_dir_ck(pEm, 5000, 800);
            if (ck_res != 0)
            {
                if ((SCHAR)pEm->Timer2 == 0)
                {
                    u_tmp = pEm->Move_cnt;
                    pEm->Move_no = PL_MOT_BACK_ENEMY;
                    pEm->Timer2 = 1;
                    pEm->Hokan_flg = PL_HOKAN_NORMAL;
                    pEm->Move_cnt = 0;
                    Spd_get(pEm, Kan, Seq, JOINT_FWD);
                    pEm->Move_cnt = u_tmp;
                    Spd_get(pEm, Kan, Seq, JOINT_FWD);
                }
            }
            else if ((SCHAR)pEm->Timer2 != 0)
            {
                b_tmp = pEm->Move_cnt;
                pEm->Move_no = PL_MOT_BACK;
                pEm->Timer2 = 0;
                pEm->Hokan_flg = PL_HOKAN_NORMAL;
                pEm->Move_cnt = 0;
                u_tmp = (CHAR)(b_tmp / 7) * 7;
                Spd_get(pEm, Kan, Seq, JOINT_FWD);
                pEm->Move_cnt = u_tmp;
                Spd_get(pEm, Kan, Seq, JOINT_FWD);
            }
            pEm->Timer3 = 15;
        }
        pEm->Timer3--;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (MoveFlag(pEm, SEQ_STEP))
        {
            Snd_se_walk(STEP_WALK, PartsFootMv(pEm), pEm);
            G.Room_player_flg |= ROOM_PF_STATE_B;
        }
        if ((pEm->Water != 0) && ((pEm->Move_cnt & 1) != 0))
        {
            pParts = pEm->pSin_parts_ptr;
            esp_ofs.vx = 0;
            esp_ofs.vy = 300;
            esp_ofs.vz = 0;
            if ((INT)pEm->Water < pParts[0xB].Workm.t[1] + 300)
            {
                EspCall(0x1A, 0, 0, Rnd() * 4 + 0x60CU, pEm->Cdir_y, &pParts[0xB].Workm, &esp_ofs);
            }
            pParts = pEm->pSin_parts_ptr;
            if ((INT)pEm->Water < pParts[0xE].Workm.t[1] + 300)
            {
                EspCall(0x1A, 0, 0, Rnd() * 4 + 0x60CU, pEm->Cdir_y, &pParts[0xE].Workm, &esp_ofs);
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
    register GLOBAL* pG = &G;  // register alias for G
    LONG cdir_res;             // Cdir_ck result (nonzero when the headings are within a quarter turn)
    INT dx;
    INT dz;
    UINT dist;                 // horizontal distance to the candidate
    ULONG line_res;            // Sca_ck_line result (nonzero when a wall blocks the line of sight)
    LONG goto_res;             // Goto00_ck result (nonzero when the candidate is more than Dir off pEm's heading)
    ENEMY_WORK* pAem;          // enemy being tested
    ENEMY_WORK** ppEm;         // cursor into the enemy pointer table
    ENEMY_WORK* pNear;         // nearest valid enemy so far
    ULONG L_max;               // best (smallest) distance so far, starts at the limit

    pNear = NULL;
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
        if (!(pAem->Be_flg & EM_BE_ENABLED))
        {
            ppEm++;
            continue;
        }
        if (pAem->Type & (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG | EM_TYPE_LOW_PRIO_FLG))
        {
            ppEm++;
            continue;
        }
        dx = pEm->Pos_x - pAem->Pos_x;
        dz = pEm->Pos_z - pAem->Pos_z;
        dist = SquareRoot0(dx * dx + dz * dz);
        if ((-1 < pAem->Life) &&
           ((line_res = Sca_ck_line((VECTOR*)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t,
                                 (VECTOR*)pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t, SCA_ESP | SCA_WEP, SCA_LINE_3D
                                ), line_res == 0) &&
            (goto_res = Goto00_ck(pEm, pAem->Pos_x, pAem->Pos_z, Dir), goto_res == 0)))
        {
            cdir_res = Cdir_ck(pEm, pAem);
            if ((cdir_res == 0) && (dist < L_max))
            {
                L_max = dist;
                pNear = pAem;
            }
        }
        ppEm++;
    } while (ppEm != pG->ppEnemy_end);
    if (pNear != NULL)
    {
        pEm->pEnemy_ptr = (ULONG*)pNear;
        return 1;
    }
    pEm->pEnemy_ptr = (ULONG*)pEm;
    return 0;
}

VOID Pl_neck(ENEMY_WORK* pEm, ULONG Lim, SHORT Dir)
{
    ENEMY_WORK** ppEm;            // cursor into the enemy pointer table
    ULONG L_max;                  // best (smallest) distance so far among normal targets, starts at the limit
    ULONG cand_dist;              // distance from the player to the candidate (L_pl)
    ENEMY_WORK* pNear = 0;        // nearest normal target
    ENEMY_WORK* pCand;            // enemy being tested
    ULONG min_dist = 0x7FFFFFFF;  // best distance among secondary targets (EM_TYPE_LOW_PRIO_FLG)
    ENEMY_WORK* pSec = 0;         // nearest secondary target, used when there is no normal one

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
    if (G.Enemy_num == 0 && !StatFlag(STAT_SUB_PLAYER))
    {
        pEm->pEnemy_neck = &pEm->Be_flg;
        return;
    }

    ppEm = &G.pEnemy[1];
    do
    {
        pCand = *ppEm;

        if (!(pCand->Be_flg & EM_BE_ENABLED) || (pCand->Type & (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG)))
        {
            ppEm++;
            continue;
        }

        cand_dist = pCand->L_pl;

        if (!Sca_ck_line((VECTOR*)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t, (VECTOR*)pCand->pSin_parts_ptr[pCand->Neck_no].Workm.t, SCA_ESP | SCA_WEP, SCA_LINE_3D)
            && !Goto00_ck(pEm, pCand->Pos_x, pCand->Pos_z, Dir))
        {
            if (!(pCand->Type & EM_TYPE_LOW_PRIO_FLG))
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

VOID pl_mv04_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    LONG prev_life_u;                             // D_life_u before it is re-evaluated
    SCHAR* pLife_u = &pEm->D_life_u;              // alias of D_life_u
    LONG life;
    INT i_tmp;                                    // turn amount per frame (rotate speed x stick scale)
    ULONG ck_res;                                 // Oma_pl_updown_ck result
    UCHAR rot_spd_tbl[3] = { 0x50, 0x30, 0x20 };  // turn-in-place speed by life class

    if ((pEm->Routine_2 == RNO_INIT) || (pEm->Move_cnt == 0))
    {
        life = pEm->Life;
        prev_life_u = *pLife_u;
        pEm->D_life_u = PL_DLIFE_FINE;
        if (life < 0x65)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (G.Player.Poison_timer != 0)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life < 0x15)
        {
            pEm->D_life_u = PL_DLIFE_DANGER;
        }
        if (prev_life_u != *pLife_u)
        {
            pEm->Routine_2 = RNO_INIT;
        }
    }
    if ((Key & (KEY_RIGHT | KEY_LEFT)) == 0)
    {
        *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
    }
    if ((Key & KEY_DOWN) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_BACK, RNO_INIT);
    }
    if ((Key & KEY_FORWARD) != 0)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
        if ((Key & KEY_RUN) != 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
        }
    }
    if ((Key & KEY_RIGHT) != 0)
    {
        i_tmp = (INT)rot_spd_tbl[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
        pEm->Cdir_y = ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x64) + (SHORT)pEm->Cdir_y;
    }
    if ((Key & KEY_LEFT) != 0)
    {
        i_tmp = (INT)rot_spd_tbl[pEm->D_life_u] * (INT)Pad_speed_scale_tbl[(SCHAR)Ana_mode];
        pEm->Cdir_y = (SHORT)pEm->Cdir_y - ((*(SCHAR*)&Pl_stk_in != 0) ? i_tmp / 0x69 : i_tmp / 0x64);
    }
    if (((Key & KEY_ACTION) != 0) || ((Key_trg & KEY_ACTION) != 0))
    {
        if ((((USHORT*)&pEm->Sca_info)[1] & SCA_HIT_STAIRS) != 0)
        {
            Sca_hit_stairs(pEm, 0x1C2, (SCA_DATA*)pStairs);
            return;
        }
        ck_res = Oma_pl_updown_ck(pEm->Id + 4);
        if (ck_res != 0)
        {
            return;
        }
        if ((Key_trg & KEY_ACTION) != 0)
        {
            G.Status_flg |= STAT_INSPECT;
        }
    }
    if (((Key & KEY_AIM) != 0) && (PlWeapon(pEm) != ITEM_00))
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
    }
    return;
}

VOID pl_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    LONG mot_no;
    LONG rnd;                         // Rnd() result, scales the splash effect id
    PARTS_W* pParts;
    SHORT walk_mot[3] = { PL_WMOT_WALK, PL_WMOT_WALK_CAUTION, PL_WMOT_WALK_DANGER };  // walk motion numbers by life class
    SVECTOR esp_ofs;                  // splash offset passed to EspCall

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        mot_no = walk_mot[pEm->D_life_u];
        pEm->Routine_2 = PL_MV_LOOP;
        *(UINT*)&pEm->Spd_x = 0;
        pEm->Spd_z = 0;
        SetMove(pEm, mot_no, 0, PL_HOKAN_NORMAL);
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        // fall through
    case PL_MV_LOOP:
        break;
    default:
        return;
    }
    JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
    if (MoveFlag(pEm, SEQ_STEP))
    {
        Snd_se_walk(STEP_WALK, PartsFootMv(pEm), pEm);
        G.Room_player_flg |= ROOM_PF_STATE_B;
    }
    if ((pEm->Water != 0) && ((pEm->Move_cnt & 1) != 0))
    {
        pParts = pEm->pSin_parts_ptr;
        esp_ofs.vx = 0;
        esp_ofs.vy = 300;
        esp_ofs.vz = 0;
        if ((INT)pEm->Water < pParts[0xB].Workm.t[1] + 300)
        {
            rnd = Rnd();
            EspCall(0x1A, 0, 0, rnd * 4 + 0x60CU, pEm->Cdir_y, &pParts[0xB].Workm, &esp_ofs);
        }
        pParts = pEm->pSin_parts_ptr;
        if ((INT)pEm->Water < pParts[0xE].Workm.t[1] + 300)
        {
            rnd = Rnd();
            EspCall(0x1A, 0, 0, rnd * 4 + 0x60CU, pEm->Cdir_y, &pParts[0xE].Workm, &esp_ofs);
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
    case RNO_INIT:
        SetMove(pEm, 6, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV06_KNEEL;
        *(UINT*)&pEm->Spd_x = 0;    // one word store clears Spd_x and Spd_y
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case PL_MV06_KNEEL:
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        break;
    case PL_MV06_OPEN_STATUS:
        St.St_type = ST_TYPE_ITEM_GET;
        Game.Doordemo_flg = DOORDEMO_WAIT;
        G.Status_flg |= STAT_STATUS_SCREEN;
        Game.Stop_bak = G.Stop_flg;
        pEm->Routine_2 = PL_MV06_STATUS_WAIT;
        break;
    case PL_MV06_RISE_START:
        SetMove(pEm, 6, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV06_RISE;
        // fall through
    case PL_MV06_RISE:
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)JointMove(pEm, Kan, Seq, JOINT_REV, 0x200);
        break;
    case PL_MV06_END:
        *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
    }
    return;
}

VOID pl_mv07_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    return;
}

VOID pl_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR pl_mv07_mot[2] = { 0, 3 };  // stair motion number base indexed by Timer2 (0 = up, 1 = down)
    SVECTOR Sv = { 0, 0, 0, 0 };      // offset vector (X is the slide along the player's side), rotated by M
    register PARTS_W* pP_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, PL_WMOT_WALK, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV07_APPROACH;
        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Be_flg |= EM_BE_FALLING;
        // fall through
    case PL_MV07_APPROACH:
        Goto01(pEm, pEm->Timer0, 80);
        if (!Goto01_ck(pEm, pEm->Timer0, 40))
        {
            pEm->Routine_2 = PL_MV07_ENTER;
            Goto01(pEm, pEm->Timer0, 80);
        }
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        break;

    case PL_MV07_ENTER:
        SetMove(pEm, pl_mv07_mot[(SCHAR)pEm->Timer2], 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_MV07_FIRST_STEP;
        pEm->nFloor += pEm->Timer1;
        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->nFloor -= (UCHAR)pEm->Timer1 * 2;
        }
        ((KAGE_WORK9*)pEm->pKage_work)->pPos = &Pl_kage_pos;
        pEm->Timer0 = 0;
        // fall through
    case PL_MV07_FIRST_STEP:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD);
        if (JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400))
        {
            pEm->Routine_2 = PL_MV07_STEPS;
            SetMove(pEm, pl_mv07_mot[(SCHAR)pEm->Timer2] + 1, 0, PL_HOKAN_NONE);
            pEm->Timer1--;
            if (!pEm->Timer1)
            {
                pEm->Routine_2 = PL_MV07_LAST_STEP;
                SetMove(pEm, pl_mv07_mot[(SCHAR)pEm->Timer2] + 2, 0, PL_HOKAN_NONE);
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

    case PL_MV07_STEPS:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD);
        if (JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200))
        {
            pEm->Timer1--;
            if (!pEm->Timer1)
            {
                pEm->Routine_2 = PL_MV07_LAST_STEP;
                SetMove(pEm, pl_mv07_mot[(SCHAR)pEm->Timer2] + 2, 0, PL_HOKAN_NONE);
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

    case PL_MV07_LAST_STEP:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD);
        if (JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = PL_MV07_EXIT;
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

    case PL_MV07_EXIT:
        SetMove(pEm, PL_WMOT_WALK, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV07_EXIT_WALK;
        pEm->Timer0 = 200;
        if (!*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer0 = -200;
        }
        // fall through
    case PL_MV07_EXIT_WALK:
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
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        Add_speedXZ(pEm, 0);
        if (pEm->Move_cnt >= 10)
        {
            pEm->Be_flg &= ~SC_AT;
            *(LONG*)&pEm->Routine_0 = PL_R0_MOVE;
            G.Status_flg &= ~STAT_PL_BUSY;
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            pEm->Be_flg &= ~EM_BE_FALLING;
            ((KAGE_WORK9*)pEm->pKage_work)->pPos = (VECTOR*)&pEm->pSin_parts_ptr->Workm.t[0];
        }
    }

    if (MoveFlag(pEm, SEQ_STEP))
    {
        Snd_se_walk(STEP_WALK, PartsFootMv(pEm), pEm);
        G.Room_player_flg |= ROOM_PF_LOUD_STEP;
    }
}

VOID pl_mv08_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    VECTOR unused_vec;  // unused; reserves a stack slot

    (VOID)unused_vec;
    return;
}

VOID pl_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    USHORT cdir_y;  // Cdir_y copy used for the turn-to-face step
    UCHAR rnd;      // Rnd result; for Id 15, nonzero low two bits jump the motion to Move_cnt 86
    UINT cnt_tgt;   // Move_cnt at which DAMAGE_CNT_HOLD, EM_BE_FALLING and SC_AT are cleared
    ULONG jnt_ret;  // JointMove result (nonzero when the motion ended)
    UINT mv_cnt;

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = PL_MV08_TURN;
        // these stores are overwritten by SetMove below,
        // so the 6 / 7 choice has no effect
        pEm->Move_no = 6;
        if ((pEm->Routine_2 & PL_R2_CLIMB_DOWN) != 0)
        {
            pEm->Move_no = 7;
        }
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        pEm->Move_cnt = 0;
        SetMove(pEm, PL_WMOT_WALK, 0, PL_HOKAN_NORMAL);
        pEm->Spd_x = 0x32;
        G.Status_flg |= STAT_PL_BUSY;
        pEm->Be_flg |= EM_BE_FALLING;
        // fall through
    case PL_MV08_TURN:
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        cdir_y = pEm->Cdir_y;
        if ((cdir_y & ANGLE_45) != 0)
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
            pEm->Routine_3 = PL_MV08_CLIMB_START;
            if ((pEm->Routine_2 & PL_R2_CLIMB_DOWN) != 0)
            {
                pEm->Routine_1 = PL_R1_MV_JUMP_DOWN;
                pEm->Routine_3 = RNO_INIT;
            }
        }
        break;
    case PL_MV08_CLIMB_START:
        pEm->Routine_3 = PL_MV08_CLIMB;
        pEm->Move_no = 6;
        pEm->Hokan_flg = PL_HOKAN_SHORT;
        // fall through
    case PL_MV08_CLIMB:
        if (pEm->pOn_om != NULL)
        {
            Oma_ob_pull2((ENEMY_WORK*)&G.Player, pEm->pOn_om, SCA_GROUND(pEm->Sc_id), 4);
        }
        if (pEm->Move_cnt == 17)
        {
            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
            pEm->nFloor++;
            pEm->Be_flg |= SC_AT;
        }
        if (pEm->Id != PLD_0F)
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
                    SetMove(pEm, 6, 86, PL_HOKAN_MID);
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
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            pEm->Be_flg &= ~EM_BE_FALLING;
            pEm->Be_flg &= ~SC_AT;
        }
        jnt_ret = JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)jnt_ret;
        if (((pEm->Water < pEm->Ground) && (pEm->Move_cnt < 0xF)) && ((pEm->Move_cnt & 1) != 0))
        {
            Pl_water(pEm);
        }
        goto Walk_se;
    case PL_MV08_END:
        if (pEm->pOn_om != NULL)
        {
            Oma_ob_pull2((ENEMY_WORK*)&G.Player, pEm->pOn_om, SCA_GROUND(pEm->Sc_id), 1000);
        }
        pEm->Routine_1 = PL_R1_MV_STAND;
        pEm->Routine_2 = RNO_INIT;
        pEm->Routine_3 = RNO_INIT;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    default:
Walk_se:
        if (MoveFlag(pEm, SEQ_STEP))
        {
            Snd_se_walk(STEP_RUN, PartsFootMv(pEm), pEm);
            G.Room_player_flg |= ROOM_PF_LOUD_STEP;
        }
    }
    return;
}

VOID pl_mv09_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    VECTOR unused_vec;  // unused; reserves a stack slot

    (VOID)unused_vec;
    return;
}

VOID pl_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register OBJ_MODEL_WORK* pOm;  // object model being tested for standing support

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = PL_MV09_STEP_OFF;
        SetMove(pEm, 7, 0, PL_HOKAN_NORMAL);
        pEm->Be_flg |= EM_BE_FALLING;
        // fall through
    case PL_MV09_STEP_OFF:
        pEm->Routine_3 += JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200);
        if (pEm->Id != PLD_0F)
        {
            if (pEm->Move_cnt == 14)
            {
                pEm->Routine_3 = PL_MV09_FALL_START;
            }
        }
        else if (pEm->Move_cnt == 26)
        {
            pEm->Routine_3 = PL_MV09_FALL_START;
        }
        break;
    case PL_MV09_FALL_START:
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Routine_3 = PL_MV09_FALL;
        SetMove(pEm, 8, 0, PL_HOKAN_NONE);
        pEm->Timer0 = 0;    // redundant store, kept
        pEm->Spd_x = 1000;
        pEm->Pos_y += 550;
        pEm->Timer0 = 5;
        if (pEm->Id == PLD_0F)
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
    case PL_MV09_FALL:
        pEm->Pos_y += pEm->Timer0++ * 30;
        pEm->Ground = Sca_get_ground((VECTOR*)&pEm->Pos_x, pEm->Atd[0].At_w, SCA_PL, SCA_GROUND_OM);
        pEm->nFloor = pEm->Pos_y / -1800;
        for (pOm = G.Ob_model; pOm < (OBJ_MODEL_WORK*)G.pObj_work_end; pOm++)
        {
            if (!(pOm->Be_flg & OM_ENABLED))
            {
                continue;
            }
            if (pOm->Be_flg & OM_NO_COLLISION)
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
            Oma_ob_pull2((ENEMY_WORK*)&G.Player, pEm->pOn_om, SCA_GROUND(pEm->Sc_id), 48);
        }
        JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200);
        if (pEm->Water < pEm->Ground && (pEm->Timer3 == 0))
        {
            pEm->Timer3 = -123;    // 0x85: count of 5 in the low bits; bit 7 stays set, so this runs once
        }
        if (pEm->Timer3 & 0x7F)
        {
            pEm->Timer3--;
            Pl_water(pEm);
        }
        if (pEm->Ground - 300 < pEm->Pos_y)
        {
            pEm->Routine_3 = PL_MV09_LAND_START;
            Pad_vib_set0(1, 0);
            Pad_vib_set1(6, 150, 0);
        }
        break;
    case PL_MV09_LAND_START:
        pEm->Routine_3 = PL_MV09_LAND;
        pEm->Move_no = 9;
        if ((pEm->Routine_2 & 0xC) >= 5)    // Routine_2 bit 3 selects Move_no 7
        {
            pEm->Move_no = 7;
        }
        pEm->Move_cnt = 4;
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        pEm->Pos_y = pEm->Ground;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        pEm->Be_flg &= ~EM_BE_FALLING;
        Snd_se_walk(STEP_RUN, PARTS_FOOT_R, pEm);
        G.Room_player_flg |= ROOM_PF_LOUD_STEP;
        // fall through
    case PL_MV09_LAND:
        if (pEm->Move_cnt == 6)
        {
            Snd_se_walk(STEP_RUN, PARTS_FOOT_L, pEm);
        }
        pEm->nFloor = pEm->Pos_y / -1800;
        if (pEm->pOn_om)
        {
            Oma_ob_pull2((ENEMY_WORK*)&G.Player, pEm->pOn_om, SCA_GROUND(pEm->Sc_id), 48);
        }
        pEm->Routine_3 += JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200);
        break;
    case PL_MV09_END:
        G.Status_flg &= ~STAT_PL_BUSY;
        if (pEm->pOn_om)
        {
            Oma_ob_pull2((ENEMY_WORK*)&G.Player, pEm->pOn_om, SCA_GROUND(pEm->Sc_id), 1000);
        }
        pEm->Routine_1 = PL_R1_MV_STAND;
        pEm->Routine_2 = RNO_INIT;
        pEm->Routine_3 = RNO_INIT;
    }
    return;
}

VOID pl_mv0a_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    if ((((Key & KEY_AIM_UP) == 0) || !StatFlag(STAT_OM_MOVE)) && (pEm->Routine_2 == PL_MV0A_PUSH))
    {
        pEm->Routine_2 = PL_MV0A_RELEASE;
        pEm->Move_no = 7;
        pEm->Move_cnt = 0;
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        SoundEffect(SE_BANK_ROOM, 0x00, SE_3D, (VECTOR*)&pEm->Pos_x);
        Pad_vib_init();
    }
    return;
}

VOID pl_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    USHORT cdir_y;                    // Cdir_y copy used for the turn-to-face step
    SHORT walk_mot[3] = { PL_WMOT_WALK, PL_WMOT_WALK_CAUTION, PL_WMOT_WALK_DANGER };  // walk motion numbers by life class

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = PL_MV0A_TURN;
        SetMove(pEm, walk_mot[pEm->D_life_u], 0, PL_HOKAN_NORMAL);
        // fall through
    case PL_MV0A_TURN:
        if (MoveFlag(pEm, SEQ_STEP))
        {
            Snd_se_walk(STEP_RUN, PartsFootMv(pEm), pEm);
            G.Room_player_flg |= ROOM_PF_LOUD_STEP;
        }
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        cdir_y = pEm->Cdir_y;
        if ((cdir_y & ANGLE_45) != 0)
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
            pEm->Routine_2 = PL_MV0A_REACH_START;
        }
        break;
    case PL_MV0A_REACH_START:
        pEm->Routine_2 = PL_MV0A_REACH;
        SetMove(pEm, 7, 0, PL_HOKAN_NORMAL);
        // fall through
    case PL_MV0A_REACH:
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        break;
    case PL_MV0A_PUSH_START:
        pEm->Routine_2 = PL_MV0A_PUSH;
        SetMove(pEm, 8, 0, PL_HOKAN_NORMAL);
        // fall through
    case PL_MV0A_PUSH:
        if (pEm->Move_cnt == 1)
        {
            SoundEffect(SE_BANK_ROOM, 0x04, SE_3D, (VECTOR*)&pEm->Pos_x);
            Pad_vib_set0(2, 0);
            Pad_vib_set1(3, 150, 0);
            Pad_vib_fade_set(20, 150, 0, 3);
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (pEm->Id == PLD_0F)
        {
            pEm->Spd_x = 5;
        }
        // the foot bit alone, without SEQ_STEP, gates Foot_set_pl here
        if (MoveFlag(pEm, SEQ_STEP_FOOT))
        {
            if (pEm->Id != PLD_0F)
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
    case PL_MV0A_RELEASE:
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)JointMove(pEm, Kan, Seq, JOINT_REV, 0x200);
        break;
    case PL_MV0A_END:
        *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
    }
    return;
}

VOID pl_mv0b_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg)
{
    return;
}

VOID pl_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    USHORT cdir_y;                      // Cdir_y copy used for the turn-to-face step
    SHORT timer0_old;                   // Timer0 before the decrement
    UCHAR dummy_tbl[2] = { 0, 3 };      // unused
    SVECTOR dummy_sv = { 0, 0, 0, 0 };  // unused; shares pl_mv07's zero template

    (VOID)dummy_tbl;
    (VOID)dummy_sv;
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, PL_WMOT_WALK, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV0B_TURN;
        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        // fall through
    case PL_MV0B_TURN:
        cdir_y = pEm->Cdir_y;
        if ((cdir_y & ANGLE_45) != 0)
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
            pEm->Routine_2 = PL_MV0B_WALK;
            pEm->Timer0 = 0x2D;
        }
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        break;
    case PL_MV0B_WALK:
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        timer0_old = pEm->Timer0;
        pEm->Timer0 = timer0_old - 1;
        if (timer0_old == 0)
        {
            *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
    if (MoveFlag(pEm, SEQ_STEP))
    {
        Snd_se_walk(STEP_WALK, PartsFootMv(pEm), pEm);
        G.Room_player_flg |= ROOM_PF_STATE_B;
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
    case RNO_INIT:
        SetMove(pEm, 5, 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_DM_PLAY;
        *(ULONG*)&pEm->Spd_x = 0;    // one word store clears Spd_x and Spd_y
        pEm->Spd_z = 0;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        if (pEm->Routine_1 == PL_R1_DM_FLINCH_0)
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL0, SE_3D, (VECTOR*)&pEm->Pos_x);
        }
        else
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, (VECTOR*)&pEm->Pos_x);
        }
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        pEm->Be_flg &= ~EM_BE_FALLING;
        // fall through
    case PL_DM_PLAY:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        break;
    case PL_DM_END:
        *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        pEm->Status_flg |= STATUS_FLG_JUST_HIT;
        break;
    }
}

VOID pl_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG jnt_ret;  // JointMove result (nonzero when the motion ended)

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = PL_DM_PLAY;
        pEm->Spd_z = 0;
        SetMove(pEm, (pEm->Routine_1 & 1) + 3, 0, PL_HOKAN_SHORT);
        *(UINT*)&pEm->Spd_x = (pEm->Routine_1 & 1) * 400 + -200;    // word store: with -200, Spd_y becomes -1
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1 + (pEm->Routine_1 & 1), SE_3D, (VECTOR*)&pEm->Pos_x);
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        pEm->Be_flg &= ~EM_BE_FALLING;
        // fall through
    case PL_DM_PLAY:
        if (pEm->Hokan_flg != 0)
        {
            Add_speedXZ(pEm, 0);
        }
        jnt_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)jnt_ret;
        break;
    case PL_DM_END:
        *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        pEm->Status_flg |= STATUS_FLG_JUST_HIT;
        break;
    default:
        break;
    }
}

VOID pl_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG res;        // JointMove / Gacha_ch result
    SHORT spd_new;    // Spd_x after deceleration
    LONG timer0_new;  // Timer0 after the mash-button reduction

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 2, 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_DM02_SLIDE;
        pEm->Spd_x = -800;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, (VECTOR*)&pEm->Pos_x);
        pEm->Be_flg &= ~EM_BE_FALLING;
        // fall through
    case PL_DM02_SLIDE:
        if (pEm->Hokan_flg == 0)
        {
            pEm->Routine_2 = PL_DM02_SLIDE_END_START;
        }
        Add_speedXZ(pEm, 0);
        JointMove(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);
        pEm->Spd_x += 0x96;
        if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
        {
            pEm->Routine_2 = PL_DM02_WALL_HIT_START;
        }
        break;
    case PL_DM02_SLIDE_END_START:
        SetMove(pEm, 3, 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_DM02_SLIDE_END;
        SoundEffect(SE_BANK_ROOM, 0x2A, SE_3D, (VECTOR*)&pEm->Pos_x);
        // fall through
    case PL_DM02_SLIDE_END:
        Add_speedXZ(pEm, 0);
        res = JointMove(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        spd_new = pEm->Spd_x + 0xF;
        pEm->Spd_x = spd_new;
        if (0 < (INT)((UINT)spd_new << 0x10))
        {
            pEm->Spd_x = 0;
        }
        break;
    case PL_DM02_END:
        *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        return;
    case PL_DM02_WALL_HIT_START:
        SetMove(pEm, 0, 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_DM02_WALL_HIT;
        SoundEffect(SE_BANK_ROOM, 0x29, SE_3D, (VECTOR*)&pEm->Pos_x);
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, (VECTOR*)&pEm->Pos_x);
        Pad_vib_set0(1, 0);
        Pad_vib_set1(5, 250, 0);
        // fall through
    case PL_DM02_WALL_HIT:
        res = JointMove(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case PL_DM02_SIT_START:
        SetMove(pEm, 4, 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_DM02_SIT;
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
    case PL_DM02_SIT:
        JointMove(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_REV, 0x400);
        res = Gacha_ch();
        timer0_new = (USHORT)pEm->Timer0 - 1;
        timer0_new -= res * 5;
        pEm->Timer0 = (SHORT)timer0_new;
        if (timer0_new * 0x10000 < 0)
        {
            pEm->Routine_2 = PL_DM02_GETUP_START;
        }
        break;
    case PL_DM02_GETUP_START:
        SetMove(pEm, 1, 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_DM02_GETUP;
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        // fall through
    case PL_DM02_GETUP:
        res = JointMove(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);
        if (res == 0)
        {
            return;
        }
        pEm->Routine_2 = PL_DM02_RECOVER;
        SetMove(pEm, 6, 0, PL_HOKAN_SHORT);
        return;
    case PL_DM02_RECOVER:
        res = JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_REV, 0x400);
        if (res != 0)
        {
            pEm->Routine_2 = PL_DM02_END;
        }
        break;
    default:
        break;
    }
    return;
}

VOID pl_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG res;       // JointMove / Gacha_ch result
    INT timer0_new;  // Timer0 after the mash-button reduction

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 5, 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_DM03_SLIDE;
        pEm->Spd_x = 400;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, (VECTOR*)&pEm->Pos_x);
        pEm->Be_flg &= ~EM_BE_FALLING;
        // fall through
    case PL_DM03_SLIDE:
        // Hokan_flg is read from G.Player, not through pEm
        if ((pEm->Move_cnt == 5) && (G.Player.Hokan_flg == PL_HOKAN_SHORT))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, (VECTOR*)&pEm->Pos_x);
        }
        Add_speedXZ(pEm, 0);
        res = JointMove(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);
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
    case PL_DM03_DOWN_START:
        SetMove(pEm, 4, 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_DM03_DOWN;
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
    case PL_DM03_DOWN:
        JointMove(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_REV, 0x400);
        res = Gacha_ch();
        timer0_new = (USHORT)pEm->Timer0 - 1;
        timer0_new -= res * 3;
        pEm->Timer0 = (SHORT)timer0_new;
        if (timer0_new * 0x10000 < 0)
        {
            pEm->Routine_2 = PL_DM03_GETUP_START;
        }
        break;
    case PL_DM03_GETUP_START:
        SetMove(pEm, 1, 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_DM03_GETUP;
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        // fall through
    case PL_DM03_GETUP:
        res = JointMove(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);
        if (res == 0)
        {
            return;
        }
        pEm->Routine_2 = PL_DM03_RECOVER;
        SetMove(pEm, 6, 0, PL_HOKAN_SHORT);
        return;
    case PL_DM03_RECOVER:
        res = JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_REV, 0x400);
        if (res != 0)
        {
            *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
            pEm->Damage_cnt = DAMAGE_CNT_NONE;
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
    ULONG jnt_ret;  // JointMove result (nonzero when the motion ended)

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 2, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_DIE_FALL;
        *(ULONG*)&pEm->Spd_x = 0;    // one word store clears Spd_x and Spd_y
        pEm->Spd_z = 0;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL3, SE_3D, (VECTOR*)&pEm->Pos_x);
        pEm->Neck_flg = NECK_FLG_DISABLE;
        Pad_vib_set0(3, 0);
        Pad_vib_set1(8, 200, 0);
        Pad_vib_fade_set(90, 200, 0, 8);
        // fall through
    case PL_DIE_FALL:
        jnt_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)jnt_ret;
        break;
    case PL_DIE_END:
        *(ULONG*)&pEm->Routine_0 = PL_R0_DEAD;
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
    ENEMY_WORK* pEnemy;  // enemy that is attacking the player

    G.Status_flg |= STAT_PL_BUSY;
    pEm->Be_flg &= ~EM_BE_FALLING;
    pEnemy = (ENEMY_WORK*)pEm->pEnemy_ptr;
    PL_TBL_FN(G.pPldamage_Em, pEnemy->Id - PLD_COUNT)(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr);
    return;
}

VOID Pl_Em_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ENEMY_WORK* pEnemy;  // enemy that is killing the player

    G.Status_flg |= STAT_PL_BUSY;
    pEm->Be_flg &= ~EM_BE_FALLING;
    pEnemy = (ENEMY_WORK*)pEm->pEnemy_ptr;
    PL_TBL_FN(G.pPldie_Em, pEnemy->Id - PLD_COUNT)(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr);
    return;
}

VOID Pl_dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    LONG routine1;
    SHORT timer0_old;   // Timer0 before the decrement
    KAGE_WORK9* pKage;  // shadow (Kage9) work of the player

    routine1 = pEm->Routine_1;
    pKage = (KAGE_WORK9*)pEm->pKage_work;
    if (routine1 != PL_R1_DEAD_WIDEN)
    {
        if (PL_R1_DEAD_WIDEN < routine1)
        {
            return;
        }
        if (routine1 != PL_R1_DEAD_START)
        {
            return;
        }
        pEm->Routine_1 = PL_R1_DEAD_WIDEN;
        Kage_work9_color_set((ULONG*)pKage, 0xBFBF10);
        pEm->Timer0 = 0x3C;
    }
    pKage->Half_x += 8;
    pKage->Half_z += 8;
    timer0_old = pEm->Timer0;
    pEm->Timer0 = timer0_old - 1;
    if (timer0_old == 0)
    {
        pEm->Routine_1 = PL_R1_DEAD_DONE;
    }
    return;
}

ULONG Pl_life_down(LONG Down_life, ULONG Mode)
{
    register PLAYER_WORK* pPl = &G.Player;  // alias of G.Player

    if ((SysFlag(SYS_WESTERN_VER) || G.Player.Life > 120) && Down_life < 41)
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
            pPl->Status_flg |= STATUS_FLG_NEAR_DEATH;
            return 1;
        }
        return 0;
    }

    if (Mode == 0)
    {
        if (pPl->Life < 0)
        {
            if (pPl->Life >= -14 && !(pPl->Status_flg & STATUS_FLG_NEAR_DEATH))
            {
                pPl->Life = 0;
                pPl->Status_flg |= STATUS_FLG_NEAR_DEATH;
                return 1;
            }
            pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
            G.System_flg |= SYS_GAME_OVER;
            return 2;
        }
        return 0;
    }
}

ULONG Pl_life_up(LONG Up_life)
{
    register ENEMY_WORK* pPl = &G.Player;  // alias of G.Player

    pPl->Life += Up_life;
    pPl->Status_flg &= ~STATUS_FLG_NEAR_DEATH;
    if (pPl->Life > pPl->Max_life)
    {
        pPl->Life = pPl->Max_life;
    }
}

VOID Pl_view_esp_set(ENEMY_WORK* pEm, PARTS_W* pParts)
{
    RCUT*     pCut;              // current room camera cut
    LONG      view_no;           // Pl_view_no_tbl value (1-based, 0 = none)
    LONG      idx;               // Pl_view_ofs_tbl row
    SHORT     Dir;               // camera yaw
    SHORT     Ofs_dist;          // Ofs_dist of the row
    SHORT     Ofs_height;        // Ofs_height of the row
    INT       Dvx;               // camera look vector, X
    INT       Dvz;               // camera look vector, Z
    SVECTOR   Dist;              // side offset before rotation, then the point 512 ahead of the camera
    MATRIX    Rot;               // rotation matrix about Y
    SVECTOR   Svec;              // rotated offset, then the table's direction, then each effect position
    VECTOR    Dir_vec;           // camera look direction
    VECTOR    Left;              // vector from pParts to one test point, then its cross product with Norm
    VECTOR    Right;             // the same for the other test point
    VECTOR    Norm;              // the table's direction rotated by pParts->Workm
    ULONG     Sign;              // sign bit mask
    volatile UCHAR Reserved[8];  // stack padding, never accessed

    if (G.Enemy_num >= 3)
    {
        return;
    }
    view_no = Pl_view_no_tbl[PlWeapon(pEm)];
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
    // identity matrix by word stores; the last also clears the pad after m[2][2]
    *(LONG*)&Rot.m[0][0] = ONE;
    *(LONG*)&Rot.m[0][2] = 0;
    *(LONG*)&Rot.m[1][1] = ONE;
    *(LONG*)&Rot.m[2][0] = 0;
    *(LONG*)&Rot.m[2][2] = ONE;
    RotMatrixY(Dir + ANGLE_90, &Rot);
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

        Svec.vx = ((SHORT)(Dir_vec.vx >> 3) + (SHORT)pCut->View_p[0]) - ((ULONG)Rnd() - 0x80);
        Svec.vy = ((SHORT)(Dir_vec.vy >> 3) + (SHORT)pCut->View_p[1]) - ((ULONG)Rnd() - 0x80);
        Svec.vz = ((SHORT)(Dir_vec.vz >> 3) + (SHORT)pCut->View_p[2]) - ((ULONG)Rnd() - 0x80);
        EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);

        if (idx != 0)
        {
            Dist.vx = (SHORT)(Dir_vec.vx >> 3) + (SHORT)pCut->View_p[0];
            Dist.vy = (SHORT)(Dir_vec.vy >> 3) + (SHORT)pCut->View_p[1];
            Dist.vz = (SHORT)(Dir_vec.vz >> 3) + (SHORT)pCut->View_p[2];
            Svec.vx = Dist.vx - ((ULONG)Rnd() * 2 - 0x100);
            Svec.vy = Dist.vy - ((ULONG)Rnd() * 2 - 0x100);
            Svec.vz = Dist.vz - ((ULONG)Rnd() * 2 - 0x100);
            EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - ((ULONG)Rnd() * 2 - 0x100);
            Svec.vy = Dist.vy - ((ULONG)Rnd() * 2 - 0x100);
            Svec.vz = Dist.vz - ((ULONG)Rnd() * 2 - 0x100);
            EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - ((ULONG)Rnd() * 2 - 0x100);
            Svec.vy = Dist.vy - ((ULONG)Rnd() * 2 - 0x100);
            Svec.vz = Dist.vz - ((ULONG)Rnd() * 2 - 0x100);
            EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - ((ULONG)Rnd() * 2 - 0x100);
            Svec.vy = Dist.vy - ((ULONG)Rnd() * 2 - 0x100);
            Svec.vz = Dist.vz - ((ULONG)Rnd() * 2 - 0x100);
            EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - ((ULONG)Rnd() * 2 - 0x100);
            Svec.vy = Dist.vy - ((ULONG)Rnd() * 2 - 0x100);
            Svec.vz = Dist.vz - ((ULONG)Rnd() * 2 - 0x100);
            EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
        }
    }
}
