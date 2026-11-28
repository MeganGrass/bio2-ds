/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SPL.C
 */
#include "SPL.H"
#include "DEF\TYPES.H"
#include "MAIN.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include <MEMORY.H>
#include "SPL_AUTO.H"
#include "SPL_SCE.H"
#include "SPL_SP.H"
#include "EM_SUB.H"
#include "ESP_R.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "OBA.H"
#include "SABUN.H"
#include "PLAYER.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "SPL_TBL.H"

// VRAM copy primitive used only by Spl_kizu00, which has no caller
static DR_MOVE EM40_Prim;

VOID* Spl_routine_0[9] =
{
    (VOID*)Spl_Init,       // 0 //
    (VOID*)Spl_Auto,       // 1 //
    (VOID*)Spl_Damage,     // 2 //
    (VOID*)Spl_Die,        // 3 //
    (VOID*)Spl_Scenario,   // 4 //
    0,                     // 5 (unused) //
    0,                     // 6 (unused) //
    (VOID*)Spl_Dead,       // 7 //
    (VOID*)Spl_Sp_Move,    // 8 //
};

// indexed by Id - 0x40
VOID* Spl_mv[28] =
{
    (VOID*)Spl_mv40,    // 0 //
    (VOID*)Spl_mv41,    // 1 //
    (VOID*)Spl_mv42,    // 2 //
    (VOID*)Spl_mv41,    // 3 //
    (VOID*)Spl_mv44,    // 4 //
    (VOID*)Spl_mv45,    // 5 //
    (VOID*)Spl_mv44,    // 6 //
    (VOID*)Spl_mv47,    // 7 //
    (VOID*)Spl_mv48,    // 8 //
    (VOID*)Spl_mv49,    // 9 //
    (VOID*)Spl_mv4a,    // 10 //
    (VOID*)Spl_mv4b,    // 11 //
    (VOID*)Spl_mv00,    // 12 //
    (VOID*)Spl_mv00,    // 13 //
    (VOID*)Spl_mv00,    // 14 //
    (VOID*)Spl_mv45,    // 15 //
    (VOID*)Spl_mv50,    // 16 //
    (VOID*)Spl_mv51,    // 17 //
    (VOID*)Spl_mv50,    // 18 //
    (VOID*)Spl_mv51,    // 19 //
    (VOID*)Spl_mv50,    // 20 //
    (VOID*)Spl_mv51,    // 21 //
    (VOID*)Spl_mv50,    // 22 //
    (VOID*)Spl_mv51,    // 23 //
    (VOID*)Spl_mv50,    // 24 //
    (VOID*)Spl_mv51,    // 25 //
    (VOID*)Spl_mv50,    // 26 //
    (VOID*)Spl_mv51,    // 27 //
};

// indexed by Id - 0x40
VOID* Spl_in[28] =
{
    (VOID*)Spl_in40,            // 0 //
    (VOID*)Spl_in41,            // 1 //
    (VOID*)Spl_in42,            // 2 //
    (VOID*)Spl_in41,            // 3 //
    (VOID*)Spl_in44,            // 4 //
    (VOID*)Spl_in45,            // 5 //
    (VOID*)Spl_in44,            // 6 //
    (VOID*)Spl_in47,            // 7 //
    (VOID*)Spl_in48,            // 8 //
    (VOID*)Spl_in47,            // 9 //
    (VOID*)Spl_in4a,            // 10 //
    (VOID*)Spl_in4b,            // 11 //
    (VOID*)Spl_in00,            // 12 //
    (VOID*)Spl_in00,            // 13 //
    (VOID*)Spl_in00,            // 14 //
    (VOID*)Spl_in45,            // 15 //
    (VOID*)Spl_in50,            // 16 //
    (VOID*)Spl_in51,            // 17 //
    (VOID*)Spl_in50,            // 18 //
    (VOID*)Spl_in51,            // 19 //
    (VOID*)Spl_in50,            // 20 //
    (VOID*)Spl_in51,            // 21 //
    (VOID*)Spl_in50,            // 22 //
    (VOID*)Spl_in51,            // 23 //
    (VOID*)Spl_in50,            // 24 //
    (VOID*)Spl_in51,            // 25 //
    (VOID*)Spl_in_jelly_hair,   // 26 //
    (VOID*)Spl_in51,            // 27 //
};

CODE_PTR Spl_dm[4] =
{
    Spl_dm00,   // 0 //
    Spl_dm00,   // 1 //
    Spl_dm01,   // 2 //
    Spl_dm01    // 3 //
};
CODE_PTR Spl_die[1] = { Spl_die00 };

VOID* Spl_dead[1] =
{
    (VOID*)Spl_dead00,
};

VOID Spl(register ENEMY_WORK* pEm)
{
    ULONG stop_mask;    // G.Stop_flg bit that freezes this enemy slot (0x40000000 for slot 1, else 0x20000000)
    ULONG flg;          // snapshot of G.Stop_flg
    ULONG Tv0[4];       // unused; reserves stack space
    SVECTOR Sv0;        // unused; reserves stack space

    (VOID)Tv0;
    (VOID)Sv0;
    Spl_Root_ck_sys(pEm);
    if (pEm == G.pEnemy[1])
    {
        flg = G.Stop_flg;
        stop_mask = 0x40000000;
    }
    else
    {
        flg = G.Stop_flg;
        stop_mask = 0x20000000;
    }
    if ((flg & stop_mask) == 0)
    {
        ((CODE_PTR)(Spl_routine_0[pEm->Routine_0]))(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Rot_neck(pEm, pEm->Cdir_y);
        ((CODE_PTR)(Spl_mv[pEm->Id - 0x40]))(pEm);
        Oba_ck_em(pEm);
        if ((pEm->Id == 0x45) || (pEm->Id == 0x4F))
        {
            Sca_ck_em(pEm, 0x800);
        }
        else
        {
            Sca_ck_em(pEm, 0x1000);
        }
    }
}

static VOID Spl_mv40(register ENEMY_WORK* pEm)
{
    PARTS_W* pParts;    // this enemy's parts array

    pParts = pEm->pSin_parts_ptr;
    // M and Pos_x..Pos_z form one contiguous 32-byte MATRIX block in PARTS_W (M at +0x18, Pos_x at +0x2C)
    *(MATRIX*)pParts[0x10].M = *(MATRIX*)pParts->M;
}

static VOID Spl_mv42(register ENEMY_WORK* pEm)
{
    Spl_chenge04(pEm);
}

static VOID Spl_mv41(register ENEMY_WORK* pEm)
{
    PARTS_W* pParts;        // this enemy's parts array
    ULONG* pPacket2Save;    // part 0xF's original pPacket2, moved to part 0xB
    ULONG* pPacketSave;     // part 0xF's original pPacket, moved to part 0xB
    ULONG* pTmd2Save;       // part 0xF's original pTmd2, moved to part 0xB
    ULONG* pTmdSave;        // part 0xF's original pTmd, moved to part 0xB
    ULONG* pCopy;           // temporary for moving part 0xB's model pointers into part 0xF

    if ((pEm->Type & 0x800) != 0)
    {
        pParts = pEm->pSin_parts_ptr;
        pEm->Type &= 0xF7FF;
        pTmdSave = pParts[0xF].pTmd;
        pTmd2Save = pParts[0xF].pTmd2;
        pPacketSave = pParts[0xF].pPacket;
        pPacket2Save = pParts[0xF].pPacket2;
        // entry 0xB's pTmd, pTmd2, pPacket and pPacket2 are moved through one temporary (pCopy)
        pCopy = pParts[0xB].pTmd;
        pParts[0xF].pTmd = pCopy;
        pCopy = pParts[0xB].pTmd2;
        pParts[0xF].pTmd2 = pCopy;
        pCopy = pParts[0xB].pPacket;
        pParts[0xF].pPacket = pCopy;
        pCopy = pParts[0xB].pPacket2;
        pParts[0xB].Be_flg = 1;
        pParts[0xF].Be_flg = 0;
        pParts[0xB].pTmd = pTmdSave;
        pParts[0xB].pTmd2 = pTmd2Save;
        pParts[0xB].pPacket = pPacketSave;
        pParts[0xB].pPacket2 = pPacket2Save;
        pParts[0xF].pPacket2 = pCopy;
    }
    Spl_chenge09(pEm);
    Spl_chenge10(pEm);
}

static VOID Spl_mv44(register ENEMY_WORK* pEm)
{
    PARTS_W* pParts;    // this enemy's parts array

    pParts = pEm->pSin_parts_ptr;
    // M and Pos_x..Pos_z form one contiguous 32-byte MATRIX block in PARTS_W (M at +0x18, Pos_x at +0x2C)
    *(MATRIX*)pParts[0xF].M = *(MATRIX*)pParts->M;
    Spl_chenge05(pEm);
}

static VOID Spl_mv45(register ENEMY_WORK* pEm)
{
    if (Flg_ck(G.SaveData.Common_flg, 0xFF) != 0)
    {
        Op_PartsSort06(pEm);
    }
}

static VOID Spl_mv47(register ENEMY_WORK* pEm)
{
    Spl_chenge06(pEm);
}

static VOID Spl_mv49(register ENEMY_WORK* pEm)
{
    Spl_chenge07(pEm);
}

static VOID Spl_mv48(register ENEMY_WORK* pEm)
{
    Spl_chenge02(pEm);
}

static VOID Spl_mv4a(register ENEMY_WORK* pEm)
{
    Spl_chenge00(pEm);
    Spl_chenge01(pEm);
}

static VOID Spl_mv4b(register ENEMY_WORK* pEm)
{
}

static VOID Spl_mv50(register ENEMY_WORK* pEm)
{
    if ((Flg_ck(G.SaveData.Zapping_flg, 5) == 0) && (Flg_ck(G.SaveData.Zapping_flg, 0xF) == 0) && ((pEm->Type & 0x100) != 0))
    {
        pEm->Type &= 0xFEFF;
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
    }
}

static VOID Spl_mv51(register ENEMY_WORK* pEm)
{
    Op_PartsSort05(pEm);
}

static VOID Spl_mv00(register ENEMY_WORK* pEm)
{
}

static VOID Spl_Init(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    PARTS_W* pParts;        // this enemy's parts array
    USHORT parts0_pos_y;    // Parts0_pos_y value for this Id, taken from parts0_y_tbl
    ULONG id_a;             // copy of pEm->Id compared against 0x41, 0x43, 0x45 and 0x4F
    USHORT parts0_y_tbl[28] =    // Parts0_pos_y (4.12 scale of the motion's root y), indexed by Id - 0x40
    {
        4219,   // 0 //
        4178,   // 1 //
        4219,   // 2 //
        4178,   // 3 //
        4506,   // 4 //
        4096,   // 5 //
        4506,   // 6 //
        4096,   // 7 //
        4342,   // 8 //
        4096,   // 9 //
        3927,   // 10 //
        4096,   // 11 //
        0,      // 12 //
        0,      // 13 //
        0,      // 14 //
        4096,   // 15 //
        4096,   // 16 //
        4096,   // 17 //
        4096,   // 18 //
        4096,   // 19 //
        4096,   // 20 //
        4096,   // 21 //
        4096,   // 22 //
        4096,   // 23 //
        4096,   // 24 //
        4096,   // 25 //
        4096,   // 26 //
        4096    // 27 //
    };
    struct    // collision-box (Atd[0]) tables, indexed by Id - 0x40
    {
        USHORT ofs_y[28];    // Atd Ofs_y/At_h basis
        USHORT at[28];       // Atd At_w/At_d/W/D size
    } atd_tbl =
    {
        {
            85,   // 0 //
            75,   // 1 //
            85,   // 2 //
            75,   // 3 //
            86,   // 4 //
            45,   // 5 //
            86,   // 6 //
            75,   // 7 //
            85,   // 8 //
            75,   // 9 //
            85,   // 10 //
            75,   // 11 //
            0,    // 12 //
            75,   // 13 //
            0,    // 14 //
            45,   // 15 //
            85,   // 16 //
            75,   // 17 //
            85,   // 18 //
            75,   // 19 //
            85,   // 20 //
            75,   // 21 //
            85,   // 22 //
            75,   // 23 //
            85,   // 24 //
            75,   // 25 //
            85,   // 26 //
            85    // 27 //
        },
        {
            500,   // 0 //
            350,   // 1 //
            500,   // 2 //
            350,   // 3 //
            86,    // 4 //
            250,   // 5 //
            86,    // 6 //
            350,   // 7 //
            450,   // 8 //
            350,   // 9 //
            450,   // 10 //
            350,   // 11 //
            0,     // 12 //
            0,     // 13 //
            0,     // 14 //
            250,   // 15 //
            450,   // 16 //
            350,   // 17 //
            450,   // 18 //
            350,   // 19 //
            450,   // 20 //
            350,   // 21 //
            450,   // 22 //
            350,   // 23 //
            450,   // 24 //
            350,   // 25 //
            450,   // 26 //
            450    // 27 //
        }
    };
    struct    // shadow size tables, indexed by Id - 0x40
    {
        SHORT lo[28];    // low half of the Kage_work_set size argument
        SHORT hi[28];    // high half of the Kage_work_set size argument
    } kage_tbl =
    {
        {
            500,   // 0 //
            420,   // 1 //
            500,   // 2 //
            420,   // 3 //
            500,   // 4 //
            370,   // 5 //
            500,   // 6 //
            420,   // 7 //
            500,   // 8 //
            420,   // 9 //
            500,   // 10 //
            420,   // 11 //
            500,   // 12 //
            500,   // 13 //
            500,   // 14 //
            370,   // 15 //
            500,   // 16 //
            420,   // 17 //
            500,   // 18 //
            420,   // 19 //
            500,   // 20 //
            420,   // 21 //
            500,   // 22 //
            420,   // 23 //
            500,   // 24 //
            420,   // 25 //
            500,   // 26 //
            420    // 27 //
        },
        {
            600,   // 0 //
            520,   // 1 //
            600,   // 2 //
            520,   // 3 //
            600,   // 4 //
            460,   // 5 //
            600,   // 6 //
            520,   // 7 //
            600,   // 8 //
            520,   // 9 //
            600,   // 10 //
            520,   // 11 //
            600,   // 12 //
            600,   // 13 //
            600,   // 14 //
            460,   // 15 //
            600,   // 16 //
            520,   // 17 //
            600,   // 18 //
            520,   // 19 //
            600,   // 20 //
            520,   // 21 //
            600,   // 22 //
            520,   // 23 //
            600,   // 24 //
            520,   // 25 //
            600,   // 26 //
            520    // 27 //
        }
    };

    *(UINT*)&pEm->Routine_0 = 0x1;        // sets Routine_0 1, Routine_1 0, Routine_2 0, Routine_3 0 as one word store
    parts0_pos_y = (parts0_y_tbl - 0x40)[pEm->Id];
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Spl_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->pEnemy_ptr = (ULONG*)pEm;
    pEm->pEnemy_neck = &pEm->Be_flg;
    *(UINT*)&pEm->Move_no = 0x0;        // sets Move_no 0, Move_cnt 0, Hokan_flg 0, Mplay_flg 0 as one word store
    pEm->Parts0_pos_y = parts0_pos_y;
    Joint_move(pEm, Kan, Seq, 0x100);
    if (pEm->Id != 0x4B)
    {
        pParts = pEm->pSin_parts_ptr;
        pEm->Neck_no = 8;
        pEm->Neck_flg = 0;
        pParts[8].Free[2] = 0x60;
        pParts[8].Free[3] = 0x60;
        pParts[8].Free[4] = 0x200;
        pParts[8].Free[0] = 0;
        pParts[8].Free[1] = 0;
        pParts[8].Free[5] = 0x138;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH | NECK_FLG_SCE_SPEED;
    }
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    // Ofs_y is the negated table value scaled by 18 (0x12)
    pEm->Atd[0].Ofs_y = -(atd_tbl.ofs_y - 0x40)[pEm->Id] * 0x12;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = (atd_tbl.at - 0x40)[pEm->Id];
    pEm->Atd[0].At_h = (atd_tbl.ofs_y - 0x40)[pEm->Id] * 0x12;
    pEm->Atd[0].At_d = (atd_tbl.at - 0x40)[pEm->Id];
    pEm->Atd[0].W = (atd_tbl.at - 0x40)[pEm->Id];
    pEm->Atd[0].D = (atd_tbl.at - 0x40)[pEm->Id];
    Kage_work_set((ULONG*)&pEm->pKage_work, 0, (INT)(kage_tbl.lo - 0x40)[pEm->Id] | ((INT)(kage_tbl.hi - 0x40)[pEm->Id] << 16), 0, (VECTOR*)pEm->pSin_parts_ptr->Workm.t);
    pEm->Type |= 0x1000;
    if ((pEm->Type & 0x400) != 0)
    {
        G.Status_flg |= STAT_SUB_PLAYER;
        pEm->Type &= 0xEFFF;
    }
    else
    {
        id_a = pEm->Id;
        pEm->Type |= 0x4000;
        pEm->Life = -1;
        pEm->Max_life = -1;
        if ((id_a == 65) || (id_a == 67) || (id_a == 69) || (id_a == 79))
        {
            G.Status_flg &= ~STAT_SUB_PLAYER;
        }
    }
    if ((pEm->Type & 0x4000) != 0)
    {
        pEm->Routine_0 = 4;
        pEm->Routine_1 = 6;
    }
    ((CODE_PTR)(Spl_in[pEm->Id - 0x40]))(pEm);
}

static VOID Spl_in40(register ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;    // walking pointer to the part currently being set up

    pEm->pSin_parts_ptr[15].Be_flg = 0;
    if (pEm->Type & 0x800)
    {
        pP_ptr = pEm->pSin_parts_ptr + 11;
        pP_ptr->pTmd = pP_ptr[4].pTmd;
        pP_ptr->pTmd2 = pP_ptr[4].pTmd2;
        pP_ptr->pPacket = pP_ptr[4].pPacket;
        pP_ptr->pPacket2 = pP_ptr[4].pPacket2;
        pP_ptr[4].Be_flg = 0;
        pP_ptr->Be_flg = 1;
    }
    pP_ptr = pEm->pSin_parts_ptr + 16;
    pP_ptr->Be_flg = 0;
    pP_ptr->pSuper = pP_ptr[-16].pSuper;
    pP_ptr->pOya_parts = pP_ptr[-16].pOya_parts;
    pP_ptr->Pos_x = pP_ptr[-16].Pos_x;
    pP_ptr->Pos_y = pP_ptr[-16].Pos_y;
    pP_ptr->Pos_z = pP_ptr[-16].Pos_z;
    pP_ptr->Cdir_x = 0;
    pP_ptr->Cdir_y = 0;
    pP_ptr->Cdir_z = 0;
    RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);
    pP_ptr = pEm->pSin_parts_ptr;
    Texture_Move(&pP_ptr->Attribute, pEm->Tpage, 0, pEm->Clut + 0x1E0);
    pP_ptr = pEm->pSin_parts_ptr + 9;
    Texture_Move(&pP_ptr->Attribute, pEm->Tpage, 0, pEm->Clut + 0x1E0);
    pP_ptr = pEm->pSin_parts_ptr + 10;
    Texture_Move(&pP_ptr->Attribute, pEm->Tpage, 0, pEm->Clut + 0x1E0);
    pP_ptr = pEm->pSin_parts_ptr + 12;
    Texture_Move(&pP_ptr->Attribute, pEm->Tpage, 0, pEm->Clut + 0x1E0);
    pP_ptr = pEm->pSin_parts_ptr + 13;
    Texture_Move(&pP_ptr->Attribute, pEm->Tpage, 0, pEm->Clut + 0x1E0);
    pP_ptr = pEm->pSin_parts_ptr;
    ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = pEm->pSin_parts_ptr + 16;
    ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    if (pEm->Type & 0x200)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 16;
        pP_ptr->Be_flg |= 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);
        Spl_chenge08(pEm);
    }
}

static VOID Spl_in42(register ENEMY_WORK* pEm)
{
    PARTS_W* pParts;        // this enemy's parts array
    ULONG* pTmdSave;        // part 0xF's pTmd, handed to part 0xB
    ULONG* pTmd2Save;       // part 0xF's pTmd2, handed to part 0xB
    ULONG* pPacketSave;     // part 0xF's pPacket, handed to part 0xB
    ULONG* pPacket2Save;    // part 0xF's pPacket2, handed to part 0xB

    pEm->pSin_parts_ptr[0xF].Be_flg = 0;
    if ((pEm->Type & 0x800) != 0)
    {
        pParts = pEm->pSin_parts_ptr;
        pTmdSave = pParts[0xF].pTmd;
        pTmd2Save = pParts[0xF].pTmd2;
        pPacketSave = pParts[0xF].pPacket;
        pPacket2Save = pParts[0xF].pPacket2;
        pParts[0xF].Be_flg = 0;
        pParts[0xB].Be_flg = 1;
        pParts[0xB].pTmd = pTmdSave;
        pParts[0xB].pTmd2 = pTmd2Save;
        pParts[0xB].pPacket = pPacketSave;
        pParts[0xB].pPacket2 = pPacket2Save;
    }
}

static VOID Spl_in41(register ENEMY_WORK* pEm)
{
    PARTS_W* pParts;        // this enemy's parts array, used for the part 0x10 setup
    PARTS_W* pSwapParts;    // parts array pointer used only for the model pointer swap block
    ULONG flg;              // Scenario_flg test result gating part 0x10
    ULONG* pPacket2Save;    // part 0xF's original pPacket2
    ULONG* pPacketSave;     // part 0xF's original pPacket
    ULONG* pTmd2Save;       // part 0xF's original pTmd2
    ULONG* pTmdSave;        // part 0xF's original pTmd
    ULONG* pCopy;           // temporary for moving part 0xB's model pointers into part 0xF
    USHORT life;            // saved sub-player life (SaveData.Dummy[0]), loaded while STAT_SUB_PLAYER is on

    if ((pEm->Type & 0x400) != 0)
    {
        pEm->Type |= 0x800;
    }
    pEm->pSin_parts_ptr[0xF].Be_flg = 0;
    // entry 0xB's pTmd, pTmd2, pPacket and pPacket2 are moved through one temporary (pCopy), using a
    // separate pointer for this block
    if ((pEm->Type & 0x800) != 0)
    {
        pSwapParts = pEm->pSin_parts_ptr;
        pEm->Type &= 0xF7FF;
        pTmdSave = pSwapParts[0xF].pTmd;
        pTmd2Save = pSwapParts[0xF].pTmd2;
        pPacketSave = pSwapParts[0xF].pPacket;
        pPacket2Save = pSwapParts[0xF].pPacket2;
        pCopy = pSwapParts[0xB].pTmd;
        pSwapParts[0xF].pTmd = pCopy;
        pCopy = pSwapParts[0xB].pTmd2;
        pSwapParts[0xF].pTmd2 = pCopy;
        pCopy = pSwapParts[0xB].pPacket;
        pSwapParts[0xF].pPacket = pCopy;
        pCopy = pSwapParts[0xB].pPacket2;
        pSwapParts[0xB].Be_flg = 1;
        pSwapParts[0xF].Be_flg = 0;
        pSwapParts[0xB].pTmd = pTmdSave;
        pSwapParts[0xB].pTmd2 = pTmd2Save;
        pSwapParts[0xB].pPacket = pPacketSave;
        pSwapParts[0xB].pPacket2 = pPacket2Save;
        pSwapParts[0xF].pPacket2 = pCopy;
    }
    pParts = pEm->pSin_parts_ptr;
    pParts[0x10].pSuper = (ULONG*)&pParts->Workm;
    pParts[0x10].Pos_x = 0x42;
    pParts[0x10].Be_flg = 0;
    pParts[0x10].pOya_parts = &pParts->Be_flg;
    pParts[0x10].Pos_y = -0x28E;
    pParts[0x10].Pos_z = 0;
    pParts[0x10].Cdir_x = 0;
    pParts[0x10].Cdir_y = 0;
    pParts[0x10].Cdir_z = 0;
    pParts[0x10].Free[0] = 0;
    pParts[0x10].Free[1] = 0;
    flg = Flg_ck(G.SaveData.Scenario_flg, 0x50);
    if (flg != 0)
    {
        pParts[0x10].Be_flg = 1;
    }
    pEm->pSin_parts_ptr->Be_flg |= 0x4000;
    pEm->pTbefore_func = Aida_before;
    pEm->pTafter_func = Aida_after;
    if ((pEm->Type & 0x80) == 0)
    {
        G.pFree_work = (UCHAR*)Aida_Jh_init(pEm, (ULONG)G.pFree_work);
    }
    pEm->Type |= 0x80;
    if ((G.Status_flg & STAT_SUB_PLAYER) != 0)
    {
        pEm->pEnemy_neck = &G.Player.Be_flg;
        pEm->Neck_flg = 0;
        pEm->Routine_0 = 1;
        pEm->Routine_1 = 0;
        life = G.SaveData.Dummy[0];
        pEm->Max_life = 200;
        pEm->Life = life;
    }
    SPL_FREE(pEm)->Flg = 0;
    SPL_FREE(pEm)->Timer4 = 0;
    SPL_FREE(pEm)->Turn_dir = 0;
    SPL_FREE(pEm)->Blink = 0;
    SPL_FREE(pEm)->Cool = 0;
    pEm->D_life_u = 0;
}

static VOID Spl_in44(register ENEMY_WORK* pEm)
{
    PARTS_W* pBase;         // part 0 of this enemy's parts array
    PARTS_W* pParts;        // parts array pointer reloaded for the texture and Sa calls
    ULONG* pSuperSave;      // part 0's pSuper, copied to part 0xF
    ULONG* pOyaSave;        // part 0's pOya_parts, copied to part 0xF
    LONG pos_x;             // part 0 position copied to part 0xF
    LONG pos_y;             // part 0 position copied to part 0xF
    LONG pos_z;             // part 0 position copied to part 0xF
    PARTS_W* pNext;         // intermediate copy of the parts array pointer

    pBase = pEm->pSin_parts_ptr;
    pSuperSave = pBase->pSuper;
    pOyaSave = pBase->pOya_parts;
    pos_x = pBase->Pos_x;
    pos_y = pBase->Pos_y;
    pos_z = pBase->Pos_z;
    pBase[0xF].Be_flg = 0;
    pBase[0xF].Cdir_x = 0;
    pBase[0xF].Cdir_y = 0;
    pBase[0xF].Cdir_z = 0;
    pBase[0xF].pSuper = pSuperSave;
    pBase[0xF].pOya_parts = pOyaSave;
    pBase[0xF].Pos_x = pos_x;
    pBase[0xF].Pos_y = pos_y;
    pBase[0xF].Pos_z = pos_z;
    RotMatrix((SVECTOR*)&pBase[0xF].Cdir_x, (MATRIX*)pBase[0xF].M);
    pParts = pEm->pSin_parts_ptr;
    Texture_Move((MODEL_WORK*)&pParts->Attribute, pEm->Tpage + 1, 0, pEm->Clut + 0x1E1);
    Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 1, 0, pEm->Clut + 0x1E1);
    Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 1, 0, pEm->Clut + 0x1E1);
    pParts = pEm->pSin_parts_ptr;
    *(SHORT*)&pParts->pSa_dat_head[3] = 0;
    Sa_parts_allmv(pEm, pParts);
    pParts = pEm->pSin_parts_ptr;
    *(SHORT*)&pParts[0xF].pSa_dat_head[3] = 0;
    Sa_parts_allmv(pEm, &pParts[0xF]);
    if ((pEm->Type & 0x200) != 0)
    {
        pParts = pEm->pSin_parts_ptr;
        *(SHORT*)&pParts->pSa_dat_head[3] = 0x1000;
        Sa_parts_allmv(pEm, pParts);
        pNext = pEm->pSin_parts_ptr;
        pParts = pNext;
        pParts[0xF].Be_flg |= 1;
        *(SHORT*)&pParts[0xF].pSa_dat_head[3] = 0x1000;
        Sa_parts_allmv(pEm, &pParts[0xF]);
        pEm->Type |= 0x100;
    }
}

static VOID Spl_in45(register ENEMY_WORK* pEm)
{
    USHORT life;            // saved sub-player life (SaveData.Dummy[0]), loaded while STAT_SUB_PLAYER is on
    ULONG be_flg;           // part 0xF's Be_flg before the 0x40 bit is added
    ULONG flg;              // Common_flg test result gating part 0xF's visibility
    PARTS_W* pParts;        // this enemy's parts array

    if ((G.Status_flg & STAT_SUB_PLAYER) != 0)
    {
        pEm->pEnemy_neck = &G.Player.Be_flg;
        pEm->Neck_flg = 0;
        pEm->Routine_0 = 1;
        pEm->Routine_1 = 0;
        life = G.SaveData.Dummy[0];
        pEm->Max_life = 200;
        pEm->Life = life;
    }
    pParts = pEm->pSin_parts_ptr;
    SPL_FREE(pEm)->Flg = 0;
    SPL_FREE(pEm)->Timer4 = 0;
    SPL_FREE(pEm)->Turn_dir = 0;
    SPL_FREE(pEm)->Blink = 0;
    SPL_FREE(pEm)->Cool = 0;
    pEm->D_life_u = 0;
    pParts[0xF].pSuper = (ULONG*)&pParts->Workm;
    pParts[0xF].Pos_x = 8;
    pParts[0xF].Be_flg = 0;
    pParts[0xF].pOya_parts = &pParts->Be_flg;
    pParts[0xF].Pos_y = -0x1AD;
    pParts[0xF].Pos_z = 0;
    pParts[0xF].Cdir_x = 0;
    pParts[0xF].Cdir_y = 0;
    pParts[0xF].Cdir_z = 0;
    RotMatrix((SVECTOR*)&pParts[0xF].Cdir_x, (MATRIX*)pParts[0xF].M);
    be_flg = pParts[0xF].Be_flg;
    pParts[0xF].Free[0] = 0;
    pParts[0xF].Free[1] = 0;
    pParts[0xF].Be_flg = be_flg | 0x40;
    flg = Flg_ck(G.SaveData.Common_flg, 0xFF);
    if (flg != 0)
    {
        pParts[0xF].Be_flg |= 1;
    }
}

static VOID Spl_in47(register ENEMY_WORK* pEm)
{
    PARTS_W* pParts;        // this enemy's parts array
    ULONG* pTmdSave;        // part 0xF's pTmd, handed to part 0xB
    ULONG* pTmd2Save;       // part 0xF's pTmd2, handed to part 0xB
    ULONG* pPacketSave;     // part 0xF's pPacket, handed to part 0xB
    ULONG* pPacket2Save;    // part 0xF's pPacket2, handed to part 0xB

    pEm->pSin_parts_ptr[0xF].Be_flg = 0;
    if ((pEm->Type & 0x800) != 0)
    {
        pParts = pEm->pSin_parts_ptr;
        pTmdSave = pParts[0xF].pTmd;
        pTmd2Save = pParts[0xF].pTmd2;
        pPacketSave = pParts[0xF].pPacket;
        pPacket2Save = pParts[0xF].pPacket2;
        pParts[0xF].Be_flg = 0;
        pParts[0xB].Be_flg = 1;
        pParts[0xB].pTmd = pTmdSave;
        pParts[0xB].pTmd2 = pTmd2Save;
        pParts[0xB].pPacket = pPacketSave;
        pParts[0xB].pPacket2 = pPacket2Save;
    }
}

static VOID Spl_in48(register ENEMY_WORK* pEm)
{
}

static VOID Spl_in4a(ENEMY_WORK* pEm)
{
    PARTS_W* pPartA;        // first part of the current Em4a_zobiparts_tbl pair (also part 0xB in the first block)
    PARTS_W* pPartner;      // second part of the current Em4a_zobiparts_tbl pair
    ULONG* pSwap;           // temporary for swapping model pointers between the pair
    ULONG idx;              // 1-based Em4a_zobiparts_tbl row, counting 7 down to 1

    ((KAGE_WORK*)pEm->pKage_work)->Be_flg = 0;
    pEm->pSin_parts_ptr[0x17].Be_flg = 0;
    if ((pEm->Type & 0x800) != 0)
    {
        pPartA = pEm->pSin_parts_ptr + 0xB;
        pPartA->pTmd = pPartA[12].pTmd;
        pPartA->pTmd2 = pPartA[12].pTmd2;
        pPartA->pPacket = pPartA[12].pPacket;
        pPartA->pPacket2 = pPartA[12].pPacket2;
        pPartA[12].Be_flg = 0;
        pPartA->Be_flg = 1;
    }
    idx = 7;
    // when either form bit (0x100 or 0x200) is set, each table entry's first part takes the partner's
    // model pointers without swapping, and the Type form bits are then cleared
    if ((pEm->Type & 0x100) || (pEm->Type & 0x200))
    {
        do
        {
            pPartA = &pEm->pSin_parts_ptr[Em4a_zobiparts_tbl[idx - 1][0]];
            pPartner = &pEm->pSin_parts_ptr[Em4a_zobiparts_tbl[idx - 1][1]];
            pPartA->pTmd = pPartner->pTmd;
            pPartA->pTmd2 = pPartner->pTmd2;
            pPartA->pPacket = pPartner->pPacket;
            pPartA->pPacket2 = pPartner->pPacket2;
            pPartner->Be_flg = 0;
        } while (--idx != 0);
        pEm->Type &= 0xFCFF;
        return;
    }
    do
    {
        pPartA = &pEm->pSin_parts_ptr[Em4a_zobiparts_tbl[idx - 1][0]];
        pPartner = &pEm->pSin_parts_ptr[Em4a_zobiparts_tbl[idx - 1][1]];
        Late_set((MODEL_WORK*)&pPartA->Attribute, 1);
        Late_set((MODEL_WORK*)&pPartner->Attribute, 1);
        pSwap = pPartA->pTmd;
        pPartA->pTmd = pPartner->pTmd;
        pPartner->pTmd = pSwap;
        pSwap = pPartA->pTmd2;
        pPartA->pTmd2 = pPartner->pTmd2;
        pPartner->pTmd2 = pSwap;
        pSwap = pPartA->pPacket;
        pPartA->pPacket = pPartner->pPacket;
        pPartner->pPacket = pSwap;
        pSwap = pPartA->pPacket2;
        pPartA->pPacket2 = pPartner->pPacket2;
        pPartner->pPacket2 = pSwap;
        pPartner->pSuper = pPartA->pSuper;
        pPartner->pOya_parts = pPartA->pOya_parts;
        *(MATRIX*)pPartner->M = *(MATRIX*)pPartA->M;
        pPartA->Timer0 = 0;
        pPartA->Attribute |= 2;
        pPartA->Poly_rgb = 0;
    } while (--idx != 0);
}

static VOID Spl_in4b(register ENEMY_WORK* pEm)
{
    pEm->pSin_parts_ptr->Pos_y = 0;
    pEm->Neck_flg = NECK_FLG_DISABLE;
    pEm->Routine_0 = 4;
    pEm->Neck_no = 0;
    pEm->Routine_1 = 0x14;
    pEm->Be_flg |= 10;
}

static VOID Spl_in50(register ENEMY_WORK* pEm)
{
}

static VOID Spl_in_jelly_hair(register ENEMY_WORK* pEm)
{
    pEm->pSin_parts_ptr->Be_flg |= 0x4000;
    pEm->pTbefore_func = Pl_jh_move;
    pEm->pTafter_func = Aida_after;
    if ((pEm->Type & 0x80) == 0)
    {
        G.pFree_work = (UCHAR*)Pl_jh_init(pEm, (ULONG)G.pFree_work);
    }
    SPL_FREE(pEm)->Flg = 0;
    SPL_FREE(pEm)->Timer4 = 0;
    SPL_FREE(pEm)->Turn_dir = 0;
    SPL_FREE(pEm)->Blink = 0;
    pEm->D_life_u = 0;
    pEm->Type |= 0x80;
}

static VOID Spl_in51(register ENEMY_WORK* pEm)
{
    PARTS_W* pParts;        // this enemy's parts array
    ULONG be_flg15;         // part 0xF's Be_flg, read before the position setup
    ULONG be_flg16;         // part 0x10's Be_flg, read before the position setup

    pParts = pEm->pSin_parts_ptr;
    pParts[0xF].Pos_x = -0x28;
    pParts[0xF].Pos_y = -0x170;
    pParts[0x10].Pos_x = -0x30;
    pParts[0x10].Pos_y = -0x20;
    pParts[0x11].Pos_x = -0x5B;
    pParts[0x11].Pos_y = 0x61;
    pParts[0x12].Pos_x = -1;
    pParts[0x12].Pos_y = 0x7F;
    be_flg15 = pParts[0xF].Be_flg;
    be_flg16 = pParts[0x10].Be_flg;
    pParts[0xF].Pos_z = 0;
    pParts[0xF].Free[0] = 0;
    pParts[0xF].Free[1] = 0;
    pParts[0xF].Cdir_y = 0;
    pParts[0x10].Pos_z = 0;
    pParts[0x10].Free[0] = 0;
    pParts[0x10].Free[1] = 0;
    pParts[0x10].Cdir_y = 0;
    pParts[0x11].Pos_z = 0;
    pParts[0x11].Free[0] = 0;
    pParts[0x11].Free[1] = 0;
    pParts[0x11].Cdir_y = 0;
    pParts[0x12].Pos_z = 0;
    pParts[0x12].Free[0] = 0;
    pParts[0x12].Free[1] = 0;
    pParts[0x12].Cdir_y = 0;
    pParts[0xF].Be_flg = be_flg15 | 0x41;
    pParts[0x10].Be_flg = be_flg16 | 0x41;
    pParts[0x11].Be_flg |= 0x41;
    pParts[0x12].Be_flg |= 0x41;
}

static VOID Spl_in00(register ENEMY_WORK* pEm)
{
}

static VOID Spl_Damage(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Spl_dm[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Spl_Die(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Spl_die[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Spl_Dead(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Spl_dead[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Spl_dead00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
}

VOID Spl_set(VOID)
{
    G.Em_move_tbl[0x30] = Spl;
    G.Em_move_tbl[0x31] = Spl;
    G.Em_move_tbl[0x32] = Spl;
    G.Em_move_tbl[0x33] = Spl;
    G.Em_move_tbl[0x34] = Spl;
    G.Em_move_tbl[0x35] = Spl;
    G.Em_move_tbl[0x36] = Spl;
    G.Em_move_tbl[0x37] = Spl;
    G.Em_move_tbl[0x38] = Spl;
    G.Em_move_tbl[0x39] = Spl;
    G.Em_move_tbl[0x3A] = Spl;
    G.Em_move_tbl[0x3B] = Spl;
    G.Em_move_tbl[0x3C] = Spl;
    G.Em_move_tbl[0x3D] = Spl;
    G.Em_move_tbl[0x3E] = Spl;
    G.Em_move_tbl[0x3F] = Spl;
    G.Em_move_tbl[0x40] = Spl;
    G.Em_move_tbl[0x41] = Spl;
    G.Em_move_tbl[0x42] = Spl;
    G.Em_move_tbl[0x43] = Spl;
    G.Em_move_tbl[0x44] = Spl;
    G.Em_move_tbl[0x45] = Spl;
    G.Em_move_tbl[0x46] = Spl;
    G.Em_move_tbl[0x47] = Spl;
    G.Em_move_tbl[0x48] = Spl;
    G.Em_move_tbl[0x49] = Spl;
    G.Em_move_tbl[0x4A] = Spl;
    G.Em_move_tbl[0x4B] = Spl;
}

static VOID Spl_chenge00(ENEMY_WORK* pEm)
{
    PARTS_W* pPart;         // first part of the current Em4a_zobiparts_tbl pair
    ULONG* pSwap;           // temporary for swapping model pointers between the pair
    ULONG poly_rgb;         // first part's Poly_rgb, swapped with the partner's at the end of the fade
    PARTS_W* pParts;        // this enemy's parts array
    PARTS_W* pPartner;      // second part of the current Em4a_zobiparts_tbl pair
    INT k;                  // 1-based Em4a_zobiparts_tbl row, counting 7 down to 1

    if ((pEm->Type & 0x200) != 0)
    {
        for (k = 7; k != 0; k--)
        {
            pParts = pEm->pSin_parts_ptr;
            pPart = pParts + Em4a_zobiparts_tbl[k - 1][0];
            pPartner = pParts + Em4a_zobiparts_tbl[k - 1][1];
            if ((*pPart).Timer0 == 0)
            {
                (*pPart).Poly_rgb += 0x10101;
                pPartner->Poly_rgb -= 0x10101;
                if (((*pPart).Poly_rgb & 0xFFFFFF) == 0x404040)
                {
                    (*pPart).Timer0 = 1;
                    pSwap = (*pPart).pTmd;
                    (*pPart).pTmd = pPartner->pTmd;
                    pPartner->pTmd = pSwap;
                    pSwap = (*pPart).pTmd2;
                    (*pPart).pTmd2 = pPartner->pTmd2;
                    pPartner->pTmd2 = pSwap;
                    pSwap = (*pPart).pPacket;
                    (*pPart).pPacket = pPartner->pPacket;
                    pPartner->pPacket = pSwap;
                    pSwap = (*pPart).pPacket2;
                    (*pPart).pPacket2 = pPartner->pPacket2;
                    pPartner->pPacket2 = pSwap;
                }
            }
            if ((*pPart).Timer0 == 1)
            {
                (*pPart).Poly_rgb -= 0x10101;
                pPartner->Poly_rgb += 0x10101;
                if (((*pPart).Poly_rgb & 0xFFFFFF) == 0)
                {
                    (*pPart).Timer0 = 2;
                    pEm->Type &= 0xFDFF;
                    pSwap = (*pPart).pTmd;
                    (*pPart).pTmd = pPartner->pTmd;
                    pPartner->pTmd = pSwap;
                    pSwap = (*pPart).pTmd2;
                    (*pPart).pTmd2 = pPartner->pTmd2;
                    pPartner->pTmd2 = pSwap;
                    pSwap = (*pPart).pPacket;
                    (*pPart).pPacket = pPartner->pPacket;
                    pPartner->pPacket = pSwap;
                    pSwap = (*pPart).pPacket2;
                    (*pPart).pPacket2 = pPartner->pPacket2;
                    pPartner->pPacket2 = pSwap;
                    poly_rgb = (*pPart).Poly_rgb;
                    (*pPart).Poly_rgb = pPartner->Poly_rgb;
                    pPartner->Poly_rgb = poly_rgb;
                    (*pPart).Attribute &= 0xFFFFFFFD;
                    pPartner->Be_flg = 0;
                }
            }
        }
    }
}

static VOID Spl_chenge01(ENEMY_WORK* pEm)
{
    *(MATRIX*)pEm->pSin_parts_ptr[0x11].M = *(MATRIX*)pEm->pSin_parts_ptr[8].M;
    *(MATRIX*)pEm->pSin_parts_ptr[0x12].M = *(MATRIX*)pEm->pSin_parts_ptr[0xC].M;
    *(MATRIX*)pEm->pSin_parts_ptr[0xF].M = *(MATRIX*)pEm->pSin_parts_ptr[0xD].M;
    *(MATRIX*)pEm->pSin_parts_ptr[0x13].M = *(MATRIX*)pEm->pSin_parts_ptr[0xE].M;
    *(MATRIX*)pEm->pSin_parts_ptr[0x14].M = *(MATRIX*)pEm->pSin_parts_ptr[9].M;
    *(MATRIX*)pEm->pSin_parts_ptr[0x15].M = *(MATRIX*)pEm->pSin_parts_ptr[10].M;
    *(MATRIX*)pEm->pSin_parts_ptr[0x16].M = *(MATRIX*)pEm->pSin_parts_ptr[0xB].M;
}

static VOID Spl_chenge03(ENEMY_WORK* pEm)
{
    PARTS_W* pPart;         // first part of the current Em4a_zobiparts_tbl pair
    ULONG* pSwap;           // temporary for swapping model pointers between the pair
    ULONG poly_rgb;         // first part's Poly_rgb, swapped with the partner's at the end of the fade
    PARTS_W* pParts;        // this enemy's parts array
    PARTS_W* pPartner;      // second part of the current Em4a_zobiparts_tbl pair
    INT k;                  // 1-based Em4a_zobiparts_tbl row, counting 7 down to 1

    if ((pEm->Type & 0x100) != 0)
    {
        pEm->Type &= 0xFEFF;
        for (k = 7; k != 0; k--)
        {
            pParts = pEm->pSin_parts_ptr;
            pPart = pParts + Em4a_zobiparts_tbl[k - 1][0];
            pPartner = pParts + Em4a_zobiparts_tbl[k - 1][1];
            if ((*pPart).Timer0 == 0)
            {
                (*pPart).Poly_rgb = 0x404040;
                pPartner->Poly_rgb = 0x404040;
                if (((*pPart).Poly_rgb & 0xFFFFFF) == 0x404040)
                {
                    (*pPart).Timer0 = 1;
                    pSwap = (*pPart).pTmd;
                    (*pPart).pTmd = pPartner->pTmd;
                    pPartner->pTmd = pSwap;
                    pSwap = (*pPart).pTmd2;
                    (*pPart).pTmd2 = pPartner->pTmd2;
                    pPartner->pTmd2 = pSwap;
                    pSwap = (*pPart).pPacket;
                    (*pPart).pPacket = pPartner->pPacket;
                    pPartner->pPacket = pSwap;
                    pSwap = (*pPart).pPacket2;
                    (*pPart).pPacket2 = pPartner->pPacket2;
                    pPartner->pPacket2 = pSwap;
                }
            }
            if ((*pPart).Timer0 == 1)
            {
                (*pPart).Poly_rgb = 0;
                pPartner->Poly_rgb = 0x808080;
                if (((*pPart).Poly_rgb & 0xFFFFFF) == 0)
                {
                    (*pPart).Timer0 = 2;
                    pEm->Type &= 0xFEFF;
                    pSwap = (*pPart).pTmd;
                    (*pPart).pTmd = pPartner->pTmd;
                    pPartner->pTmd = pSwap;
                    pSwap = (*pPart).pTmd2;
                    (*pPart).pTmd2 = pPartner->pTmd2;
                    pPartner->pTmd2 = pSwap;
                    pSwap = (*pPart).pPacket;
                    (*pPart).pPacket = pPartner->pPacket;
                    pPartner->pPacket = pSwap;
                    pSwap = (*pPart).pPacket2;
                    (*pPart).pPacket2 = pPartner->pPacket2;
                    pPartner->pPacket2 = pSwap;
                    poly_rgb = (*pPart).Poly_rgb;
                    (*pPart).Poly_rgb = pPartner->Poly_rgb;
                    pPartner->Poly_rgb = poly_rgb;
                    (*pPart).Attribute &= 0xFFFFFFFD;
                    pPartner->Be_flg = 0;
                }
            }
        }
    }
}

static VOID Spl_kizu00(ENEMY_WORK* pEm)
{
    DR_MOVE* Prim;      // alias for the static VRAM copy primitive EM40_Prim
    RECT Rect;          // source VRAM rectangle of the copy
    ULONG Tpage;        // enemy texture page, reduced to 0-15 within its half of VRAM
    ULONG Off_v;        // VRAM V offset of the texture page half (0 or 0x100)

    Prim = &EM40_Prim;
    if (pEm->Type & 0x100)
    {
        pEm->Type &= ~0x100;
        Tpage = pEm->Tpage;
        Off_v = 0;
        if (Tpage >= 0x10)
        {
            Tpage -= 0x10;
            Off_v = 0x100;
        }
        Rect.x = (Tpage << 6) + 0x80;
        Rect.y = Off_v;
        Rect.w = 0x40;
        Rect.h = 0x100;
        SetDrawMove(Prim, &Rect, (Tpage << 6) + 0x40, Off_v);
        addPrim(G.Ot2[G.Cbuf_id], Prim);
    }
}

static VOID Spl_chenge02(register ENEMY_WORK* pEm)
{
    if ((pEm->Type & 0x100) != 0)
    {
        pEm->Type &= 0xFEFF;
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[1].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[2].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[3].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[5].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[6].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[10].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xD].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
    }
}

static VOID Spl_chenge04(register ENEMY_WORK* pEm)
{
    PARTS_W* pParts;        // this enemy's parts array
    ULONG* pTmd2Save;       // part 0x10's pTmd2, handed to part 1
    ULONG* pPacketSave;     // part 0x10's pPacket, handed to part 1
    ULONG* pPacket2Save;    // part 0x10's pPacket2, handed to part 1
    ULONG* pTmdSave;        // part 0x10's pTmd, handed to part 1
    ULONG* pMw;             // part 8's model-work base (Attribute) for the Texture_Move_GT3/GT4 calls
    // poly-id lists for Spl_chenge04/05/06/07/08/09/10 (Texture_Move_GT3/GT4 pPoly_no: byte 0 is the
    // poly count, followed by that many poly ids)
    UCHAR kuchi3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x20,   // 0 //
        0x01,   // 1 //
        0x08,   // 2 //
        0x09,   // 3 //
        0x0A,   // 4 //
        0x0C,   // 5 //
        0x0D,   // 6 //
        0x15,   // 7 //
        0x16,   // 8 //
        0x1A,   // 9 //
        0x1B,   // 10 //
        0x1C,   // 11 //
        0x1D,   // 12 //
        0x1E,   // 13 //
        0x1F,   // 14 //
        0x20,   // 15 //
        0x21,   // 16 //
        0x22,   // 17 //
        0x23,   // 18 //
        0x25,   // 19 //
        0x26,   // 20 //
        0x27,   // 21 //
        0x28,   // 22 //
        0x29,   // 23 //
        0x2A,   // 24 //
        0x2B,   // 25 //
        0x2C,   // 26 //
        0x2D,   // 27 //
        0x2E,   // 28 //
        0x2F,   // 29 //
        0x30,   // 30 //
        0x31,   // 31 //
        0x43    // 32 //
    };
    UCHAR kuchi4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x0B,   // 0 //
        0x08,   // 1 //
        0x0A,   // 2 //
        0x0E,   // 3 //
        0x10,   // 4 //
        0x11,   // 5 //
        0x12,   // 6 //
        0x13,   // 7 //
        0x15,   // 8 //
        0x16,   // 9 //
        0x1E,   // 10 //
        0x25    // 11 //
    };
    UCHAR kubi3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x0B,   // 0 //
        0x0B,   // 1 //
        0x0E,   // 2 //
        0x0F,   // 3 //
        0x10,   // 4 //
        0x17,   // 5 //
        0x18,   // 6 //
        0x24,   // 7 //
        0x36,   // 8 //
        0x37,   // 9 //
        0x3D,   // 10 //
        0x3E    // 11 //
    };
    UCHAR kubi4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x04,   // 0 //
        0x03,   // 1 //
        0x05,   // 2 //
        0x0F,   // 3 //
        0x23    // 4 //
    };

    if ((pEm->Type & 0x100) != 0)
    {
        pParts = pEm->pSin_parts_ptr;
        pEm->Type &= 0xFEFF;
        pTmdSave = pParts[0x10].pTmd;
        pTmd2Save = pParts[0x10].pTmd2;
        pPacketSave = pParts[0x10].pPacket;
        pPacket2Save = pParts[0x10].pPacket2;
        pParts[0x10].Be_flg = 0;
        pParts[1].pTmd = pTmdSave;
        pParts[1].pTmd2 = pTmd2Save;
        pParts[1].pPacket = pPacketSave;
        pParts[1].pPacket2 = pPacket2Save;
        pEm->pSin_parts_ptr[2].Be_flg = 0;
        pEm->pSin_parts_ptr[3].Be_flg = 0;
        pEm->pSin_parts_ptr[4].Be_flg = 0;
        pEm->pSin_parts_ptr[5].Be_flg = 0;
        pEm->pSin_parts_ptr[6].Be_flg = 0;
        pEm->pSin_parts_ptr[7].Be_flg = 0;
        pMw = &pEm->pSin_parts_ptr[8].Attribute;
        Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0xC0FFFA, pEm->Clut + 0x1E2, kuchi3);
        Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0xC0FFFA, pEm->Clut + 0x1E2, kuchi4);
        Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0xAD0034, pEm->Clut + 0x1E2, kubi3);
        Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0xAD0034, pEm->Clut + 0x1E2, kubi4);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[10].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xD].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
    }
}

static VOID Spl_chenge05(register ENEMY_WORK* pEm)
{
    ULONG* pMw;    // part 8's model-work base (Attribute) for the Texture_Move_GT3/GT4 calls
    UCHAR kuchi3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x19,   // 0 //
        0x04,   // 1 //
        0x05,   // 2 //
        0x06,   // 3 //
        0x07,   // 4 //
        0x08,   // 5 //
        0x09,   // 6 //
        0x0A,   // 7 //
        0x0B,   // 8 //
        0x10,   // 9 //
        0x12,   // 10 //
        0x13,   // 11 //
        0x16,   // 12 //
        0x21,   // 13 //
        0x22,   // 14 //
        0x23,   // 15 //
        0x25,   // 16 //
        0x28,   // 17 //
        0x29,   // 18 //
        0x2C,   // 19 //
        0x34,   // 20 //
        0x35,   // 21 //
        0x36,   // 22 //
        0x37,   // 23 //
        0x38,   // 24 //
        0x39    // 25 //
    };
    UCHAR kuchi4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x05,   // 0 //
        0x12,   // 1 //
        0x13,   // 2 //
        0x14,   // 3 //
        0x15,   // 4 //
        0x2D    // 5 //
    };
    UCHAR kubi3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x03,   // 0 //
        0x0D,   // 1 //
        0x0E,   // 2 //
        0x17    // 3 //
    };
    UCHAR kubi4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x04,   // 0 //
        0x08,   // 1 //
        0x19,   // 2 //
        0x24,   // 3 //
        0x32    // 4 //
    };
    UCHAR me3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x08,   // 0 //
        0x11,   // 1 //
        0x14,   // 2 //
        0x1C,   // 3 //
        0x27,   // 4 //
        0x2A,   // 5 //
        0x31,   // 6 //
        0x32,   // 7 //
        0x33    // 8 //
    };
    UCHAR me4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x0D,   // 0 //
        0x05,   // 1 //
        0x0C,   // 2 //
        0x0D,   // 3 //
        0x0E,   // 4 //
        0x18,   // 5 //
        0x28,   // 6 //
        0x29,   // 7 //
        0x2F,   // 8 //
        0x30,   // 9 //
        0x33,   // 10 //
        0x34,   // 11 //
        0x36,   // 12 //
        0x37    // 13 //
    };

    if ((pEm->Type & 0x100) != 0)
    {
        pEm->Type &= 0xFEFF;
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        pMw = &pEm->pSin_parts_ptr[8].Attribute;
        Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0x850000, pEm->Clut + 0x1E2, kuchi3);
        Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0x850000, pEm->Clut + 0x1E2, kuchi4);
        Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0x50, pEm->Clut + 0x1E2, kubi3);
        Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0x50, pEm->Clut + 0x1E2, kubi4);
        Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0x380044, pEm->Clut + 0x1E2, me3);
        Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0x380044, pEm->Clut + 0x1E2, me4);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
    }
}

static VOID Spl_chenge06(register ENEMY_WORK* pEm)
{
    ULONG* pMwBody;    // model-work base (Attribute) of part 0 for the body polys
    ULONG* pMwKao;     // model-work base (Attribute) of part 8 for the face polys
    UCHAR body3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x1F,   // 0 //
        0x00,   // 1 //
        0x04,   // 2 //
        0x08,   // 3 //
        0x09,   // 4 //
        0x0D,   // 5 //
        0x0F,   // 6 //
        0x10,   // 7 //
        0x15,   // 8 //
        0x17,   // 9 //
        0x19,   // 10 //
        0x1A,   // 11 //
        0x1B,   // 12 //
        0x24,   // 13 //
        0x28,   // 14 //
        0x2D,   // 15 //
        0x2E,   // 16 //
        0x2F,   // 17 //
        0x30,   // 18 //
        0x33,   // 19 //
        0x34,   // 20 //
        0x39,   // 21 //
        0x3A,   // 22 //
        0x3B,   // 23 //
        0x3C,   // 24 //
        0x3D,   // 25 //
        0x3E,   // 26 //
        0x3F,   // 27 //
        0x40,   // 28 //
        0x41,   // 29 //
        0x42,   // 30 //
        0x43    // 31 //
    };
    UCHAR body4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x0D,   // 0 //
        0x00,   // 1 //
        0x02,   // 2 //
        0x05,   // 3 //
        0x0A,   // 4 //
        0x0B,   // 5 //
        0x0C,   // 6 //
        0x0D,   // 7 //
        0x11,   // 8 //
        0x1E,   // 9 //
        0x1F,   // 10 //
        0x20,   // 11 //
        0x21,   // 12 //
        0x22    // 13 //
    };
    UCHAR kao3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x0B,   // 0 //
        0x06,   // 1 //
        0x08,   // 2 //
        0x0B,   // 3 //
        0x32,   // 4 //
        0x3E,   // 5 //
        0x3F,   // 6 //
        0x40,   // 7 //
        0x41,   // 8 //
        0x44,   // 9 //
        0x45,   // 10 //
        0x46    // 11 //
    };
    UCHAR kao4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x04,   // 0 //
        0x1F,   // 1 //
        0x20,   // 2 //
        0x22,   // 3 //
        0x25    // 4 //
    };
    UCHAR atama4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x09,   // 0 //
        0x02,   // 1 //
        0x03,   // 2 //
        0x08,   // 3 //
        0x09,   // 4 //
        0x0C,   // 5 //
        0x12,   // 6 //
        0x13,   // 7 //
        0x14,   // 8 //
        0x1C    // 9 //
    };

    if ((pEm->Type & 0x100) != 0)
    {
        pEm->Type &= 0xFEFF;
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        // Attribute's offset (4) is added in place to each loaded pointer, with a separate pointer per entry
        pMwBody = (ULONG*)pEm->pSin_parts_ptr;
        pMwBody++;
        Texture_Move_GT3((MODEL_WORK*)pMwBody, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, body3);
        Texture_Move_GT4((MODEL_WORK*)pMwBody, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, body4);
        pMwKao = (ULONG*)&pEm->pSin_parts_ptr[8];
        pMwKao++;
        Texture_Move_GT3((MODEL_WORK*)pMwKao, pEm->Tpage + 2, 0xAC0046, pEm->Clut + 0x1E2, kao3);
        Texture_Move_GT4((MODEL_WORK*)pMwKao, pEm->Tpage + 2, 0xAC0046, pEm->Clut + 0x1E2, kao4);
        Texture_Move_GT4((MODEL_WORK*)pMwKao, pEm->Tpage + 2, 0xFFDA0004, pEm->Clut + 0x1E2, atama4);
    }
}

static VOID Spl_chenge07(register ENEMY_WORK* pEm)
{
    ULONG* pMw;    // model-work base (Attribute) of the part being retextured
    UCHAR body3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x42,   // 0 //
        0x00,   // 1 //
        0x01,   // 2 //
        0x02,   // 3 //
        0x03,   // 4 //
        0x04,   // 5 //
        0x05,   // 6 //
        0x06,   // 7 //
        0x07,   // 8 //
        0x08,   // 9 //
        0x09,   // 10 //
        0x0A,   // 11 //
        0x0B,   // 12 //
        0x0C,   // 13 //
        0x0D,   // 14 //
        0x0E,   // 15 //
        0x0F,   // 16 //
        0x11,   // 17 //
        0x12,   // 18 //
        0x13,   // 19 //
        0x14,   // 20 //
        0x15,   // 21 //
        0x16,   // 22 //
        0x17,   // 23 //
        0x18,   // 24 //
        0x1A,   // 25 //
        0x1B,   // 26 //
        0x1C,   // 27 //
        0x1D,   // 28 //
        0x1E,   // 29 //
        0x1F,   // 30 //
        0x20,   // 31 //
        0x21,   // 32 //
        0x22,   // 33 //
        0x23,   // 34 //
        0x24,   // 35 //
        0x25,   // 36 //
        0x26,   // 37 //
        0x27,   // 38 //
        0x28,   // 39 //
        0x29,   // 40 //
        0x2A,   // 41 //
        0x2B,   // 42 //
        0x2C,   // 43 //
        0x2D,   // 44 //
        0x2E,   // 45 //
        0x2F,   // 46 //
        0x30,   // 47 //
        0x31,   // 48 //
        0x32,   // 49 //
        0x34,   // 50 //
        0x35,   // 51 //
        0x36,   // 52 //
        0x37,   // 53 //
        0x38,   // 54 //
        0x39,   // 55 //
        0x3A,   // 56 //
        0x3B,   // 57 //
        0x3C,   // 58 //
        0x3D,   // 59 //
        0x3E,   // 60 //
        0x3F,   // 61 //
        0x40,   // 62 //
        0x41,   // 63 //
        0x42,   // 64 //
        0x43,   // 65 //
        0x44    // 66 //
    };
    UCHAR body4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x23,   // 0 //
        0x00,   // 1 //
        0x01,   // 2 //
        0x02,   // 3 //
        0x03,   // 4 //
        0x04,   // 5 //
        0x05,   // 6 //
        0x06,   // 7 //
        0x07,   // 8 //
        0x08,   // 9 //
        0x09,   // 10 //
        0x0A,   // 11 //
        0x0B,   // 12 //
        0x0C,   // 13 //
        0x0D,   // 14 //
        0x0E,   // 15 //
        0x0F,   // 16 //
        0x10,   // 17 //
        0x12,   // 18 //
        0x13,   // 19 //
        0x14,   // 20 //
        0x15,   // 21 //
        0x16,   // 22 //
        0x17,   // 23 //
        0x18,   // 24 //
        0x19,   // 25 //
        0x1A,   // 26 //
        0x1B,   // 27 //
        0x1C,   // 28 //
        0x1D,   // 29 //
        0x1E,   // 30 //
        0x1F,   // 31 //
        0x20,   // 32 //
        0x21,   // 33 //
        0x22,   // 34 //
        0x23    // 35 //
    };
    UCHAR kao3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x1F,   // 0 //
        0x06,   // 1 //
        0x0D,   // 2 //
        0x0E,   // 3 //
        0x10,   // 4 //
        0x11,   // 5 //
        0x12,   // 6 //
        0x20,   // 7 //
        0x21,   // 8 //
        0x22,   // 9 //
        0x23,   // 10 //
        0x28,   // 11 //
        0x2B,   // 12 //
        0x2C,   // 13 //
        0x2D,   // 14 //
        0x2E,   // 15 //
        0x2F,   // 16 //
        0x30,   // 17 //
        0x31,   // 18 //
        0x32,   // 19 //
        0x3E,   // 20 //
        0x3F,   // 21 //
        0x44,   // 22 //
        0x45,   // 23 //
        0x46,   // 24 //
        0x47,   // 25 //
        0x4A,   // 26 //
        0x4B,   // 27 //
        0x4C,   // 28 //
        0x4D,   // 29 //
        0x4E,   // 30 //
        0x4F    // 31 //
    };
    UCHAR kao4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x08,   // 0 //
        0x0A,   // 1 //
        0x0E,   // 2 //
        0x0F,   // 3 //
        0x10,   // 4 //
        0x22,   // 5 //
        0x23,   // 6 //
        0x24,   // 7 //
        0x25    // 8 //
    };
    UCHAR sub3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x0B,   // 0 //
        0x0A,   // 1 //
        0x0C,   // 2 //
        0x1C,   // 3 //
        0x1E,   // 4 //
        0x29,   // 5 //
        0x2A,   // 6 //
        0x2B,   // 7 //
        0x31,   // 8 //
        0x32,   // 9 //
        0x35,   // 10 //
        0x36    // 11 //
    };
    UCHAR sub4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x06,   // 0 //
        0x08,   // 1 //
        0x13,   // 2 //
        0x14,   // 3 //
        0x18,   // 4 //
        0x1B,   // 5 //
        0x1C    // 6 //
    };
    UCHAR mune3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x05,   // 0 //
        0x00,   // 1 //
        0x01,   // 2 //
        0x02,   // 3 //
        0x03,   // 4 //
        0x04    // 5 //
    };
    UCHAR mune4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x05,   // 0 //
        0x00,   // 1 //
        0x04,   // 2 //
        0x06,   // 3 //
        0x08,   // 4 //
        0x09    // 5 //
    };

    if ((pEm->Type & 0x100) != 0)
    {
        pEm->Type &= 0xFEFF;
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        /*
         * Each model pointer is set in two steps: the parts base goes into pMw, then pMw
         * is moved to the part's Attribute field, rather than one combined
         * &pEm->pSin_parts_ptr[n].Attribute expression.
         */
        pMw = (ULONG*)pEm->pSin_parts_ptr;
        pMw = &((PARTS_W*)pMw)->Attribute;
        Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, body3);
        Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, body4);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[1].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        pMw = (ULONG*)pEm->pSin_parts_ptr;
        pMw = &((PARTS_W*)pMw)[2].Attribute;
        Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, mune3);
        Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, mune4);
        pMw = (ULONG*)pEm->pSin_parts_ptr;
        pMw = &((PARTS_W*)pMw)[5].Attribute;
        Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, mune3);
        Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, mune4);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[10].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xD].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        pMw = (ULONG*)pEm->pSin_parts_ptr;
        pMw = &((PARTS_W*)pMw)[8].Attribute;
        Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0xAC0046, pEm->Clut + 0x1E2, kao3);
        Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0xAC0046, pEm->Clut + 0x1E2, kao4);
        pMw = (ULONG*)pEm->pSin_parts_ptr;
        pMw = &((PARTS_W*)pMw)->Attribute;
        Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, sub3);
        Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, sub4);
    }
}

static VOID Spl_chenge08(register ENEMY_WORK* pEm)
{
    ULONG* pMw;    // part 8's model-work base (Attribute) for the Texture_Move_GT3/GT4 calls
    UCHAR kuchi3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x20,   // 0 //
        0x01,   // 1 //
        0x08,   // 2 //
        0x09,   // 3 //
        0x0A,   // 4 //
        0x0C,   // 5 //
        0x0D,   // 6 //
        0x15,   // 7 //
        0x16,   // 8 //
        0x1A,   // 9 //
        0x1B,   // 10 //
        0x1C,   // 11 //
        0x1D,   // 12 //
        0x1E,   // 13 //
        0x1F,   // 14 //
        0x20,   // 15 //
        0x21,   // 16 //
        0x22,   // 17 //
        0x23,   // 18 //
        0x25,   // 19 //
        0x26,   // 20 //
        0x27,   // 21 //
        0x28,   // 22 //
        0x29,   // 23 //
        0x2A,   // 24 //
        0x2B,   // 25 //
        0x2C,   // 26 //
        0x2D,   // 27 //
        0x2E,   // 28 //
        0x2F,   // 29 //
        0x30,   // 30 //
        0x31,   // 31 //
        0x43    // 32 //
    };
    UCHAR kuchi4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x0B,   // 0 //
        0x08,   // 1 //
        0x0A,   // 2 //
        0x0E,   // 3 //
        0x10,   // 4 //
        0x11,   // 5 //
        0x12,   // 6 //
        0x13,   // 7 //
        0x15,   // 8 //
        0x16,   // 9 //
        0x1E,   // 10 //
        0x25    // 11 //
    };
    UCHAR kubi3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x0D,   // 0 //
        0x06,   // 1 //
        0x0B,   // 2 //
        0x0E,   // 3 //
        0x0F,   // 4 //
        0x10,   // 5 //
        0x17,   // 6 //
        0x18,   // 7 //
        0x24,   // 8 //
        0x36,   // 9 //
        0x37,   // 10 //
        0x3D,   // 11 //
        0x3E,   // 12 //
        0x42    // 13 //
    };
    UCHAR kubi4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x04,   // 0 //
        0x03,   // 1 //
        0x05,   // 2 //
        0x0F,   // 3 //
        0x23    // 4 //
    };

    Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
    pMw = &pEm->pSin_parts_ptr[8].Attribute;
    Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0xC0FFFA, pEm->Clut + 0x1E2, kuchi3);
    Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0xC0FFFA, pEm->Clut + 0x1E2, kuchi4);
    Texture_Move_GT3((MODEL_WORK*)pMw, pEm->Tpage + 2, 0x2F0000, pEm->Clut + 0x1E2, kubi3);
    Texture_Move_GT4((MODEL_WORK*)pMw, pEm->Tpage + 2, 0x2F0000, pEm->Clut + 0x1E2, kubi4);
    Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
    Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[10].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
    Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
    Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xD].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
}

static VOID Spl_chenge09(register ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;    // part (0 or 8) whose Attribute is the Texture_Move_GT3/GT4 model-work base
    UCHAR body3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x12,   // 0 //
        0x01,   // 1 //
        0x02,   // 2 //
        0x03,   // 3 //
        0x06,   // 4 //
        0x08,   // 5 //
        0x09,   // 6 //
        0x0F,   // 7 //
        0x10,   // 8 //
        0x14,   // 9 //
        0x16,   // 10 //
        0x17,   // 11 //
        0x18,   // 12 //
        0x1A,   // 13 //
        0x31,   // 14 //
        0x42,   // 15 //
        0x4F,   // 16 //
        0x51,   // 17 //
        0x54    // 18 //
    };
    UCHAR body4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x06,   // 0 //
        0x09,   // 1 //
        0x0E,   // 2 //
        0x12,   // 3 //
        0x1A,   // 4 //
        0x45,   // 5 //
        0x4B    // 6 //
    };
    UCHAR kao3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x18,   // 0 //
        0x00,   // 1 //
        0x04,   // 2 //
        0x06,   // 3 //
        0x07,   // 4 //
        0x09,   // 5 //
        0x0A,   // 6 //
        0x0E,   // 7 //
        0x0F,   // 8 //
        0x10,   // 9 //
        0x11,   // 10 //
        0x16,   // 11 //
        0x17,   // 12 //
        0x20,   // 13 //
        0x21,   // 14 //
        0x22,   // 15 //
        0x23,   // 16 //
        0x26,   // 17 //
        0x27,   // 18 //
        0x28,   // 19 //
        0x2C,   // 20 //
        0x30,   // 21 //
        0x35,   // 22 //
        0x3A,   // 23 //
        0x3C    // 24 //
    };
    UCHAR kao4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x09,   // 0 //
        0x04,   // 1 //
        0x05,   // 2 //
        0x08,   // 3 //
        0x09,   // 4 //
        0x0A,   // 5 //
        0x0E,   // 6 //
        0x17,   // 7 //
        0x2A,   // 8 //
        0x2B    // 9 //
    };

    if ((pEm->Type & 0x100) != 0)
    {
        pEm->Type &= 0xFEFF;
        pP_ptr = pEm->pSin_parts_ptr;
        Texture_Move_GT3((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, body3);
        Texture_Move_GT4((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2, body4);
        pP_ptr = &pEm->pSin_parts_ptr[8];
        Texture_Move_GT3((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0x34004E, pEm->Clut + 0x1E2, kao3);
        Texture_Move_GT4((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0x34004E, pEm->Clut + 0x1E2, kao4);
    }
}

static VOID Spl_chenge10(register ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;    // part (0 or 8) whose Attribute is the Texture_Move_GT3/GT4 model-work base
    UCHAR body3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x21,   // 0 //
        0x01,   // 1 //
        0x02,   // 2 //
        0x03,   // 3 //
        0x05,   // 4 //
        0x06,   // 5 //
        0x07,   // 6 //
        0x08,   // 7 //
        0x09,   // 8 //
        0x0A,   // 9 //
        0x0D,   // 10 //
        0x0F,   // 11 //
        0x10,   // 12 //
        0x12,   // 13 //
        0x14,   // 14 //
        0x15,   // 15 //
        0x16,   // 16 //
        0x17,   // 17 //
        0x18,   // 18 //
        0x1A,   // 19 //
        0x21,   // 20 //
        0x22,   // 21 //
        0x2D,   // 22 //
        0x2E,   // 23 //
        0x2F,   // 24 //
        0x31,   // 25 //
        0x42,   // 26 //
        0x43,   // 27 //
        0x4F,   // 28 //
        0x51,   // 29 //
        0x61,   // 30 //
        0x62,   // 31 //
        0x6E,   // 32 //
        0x70    // 33 //
    };
    UCHAR body4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x10,   // 0 //
        0x07,   // 1 //
        0x08,   // 2 //
        0x09,   // 3 //
        0x0A,   // 4 //
        0x0E,   // 5 //
        0x10,   // 6 //
        0x12,   // 7 //
        0x13,   // 8 //
        0x18,   // 9 //
        0x1A,   // 10 //
        0x1E,   // 11 //
        0x1F,   // 12 //
        0x23,   // 13 //
        0x45,   // 14 //
        0x48,   // 15 //
        0x4B    // 16 //
    };
    UCHAR kao3[] =    // GT3 (triangle) polygon indices retextured by Texture_Move_GT3
    {
        0x18,   // 0 //
        0x00,   // 1 //
        0x04,   // 2 //
        0x06,   // 3 //
        0x07,   // 4 //
        0x09,   // 5 //
        0x0A,   // 6 //
        0x0E,   // 7 //
        0x0F,   // 8 //
        0x10,   // 9 //
        0x11,   // 10 //
        0x16,   // 11 //
        0x17,   // 12 //
        0x20,   // 13 //
        0x21,   // 14 //
        0x22,   // 15 //
        0x23,   // 16 //
        0x26,   // 17 //
        0x27,   // 18 //
        0x28,   // 19 //
        0x2C,   // 20 //
        0x30,   // 21 //
        0x35,   // 22 //
        0x3A,   // 23 //
        0x3C    // 24 //
    };
    UCHAR kao4[] =    // GT4 (quad) polygon indices retextured by Texture_Move_GT4
    {
        0x09,   // 0 //
        0x04,   // 1 //
        0x05,   // 2 //
        0x08,   // 3 //
        0x09,   // 4 //
        0x0A,   // 5 //
        0x0E,   // 6 //
        0x17,   // 7 //
        0x2A,   // 8 //
        0x2B    // 9 //
    };

    if ((pEm->Type & 0x200) != 0)
    {
        pEm->Type &= 0xFDFF;
        pP_ptr = pEm->pSin_parts_ptr;
        Texture_Move_GT3((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0x800000, pEm->Clut + 0x1E2, body3);
        Texture_Move_GT4((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0x800000, pEm->Clut + 0x1E2, body4);
        pP_ptr = &pEm->pSin_parts_ptr[8];
        Texture_Move_GT3((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0x34004E, pEm->Clut + 0x1E2, kao3);
        Texture_Move_GT4((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0x34004E, pEm->Clut + 0x1E2, kao4);
    }
}

static VOID Spl_chenge_null(ENEMY_WORK* pEm)
{
}
