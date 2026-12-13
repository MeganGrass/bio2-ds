/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM_SET.C
 */

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGS.H>
#include <LIBSND.H>
#include <MALLOC.H>
#include "EM_SET.H"
#include "CD.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "SABUN.H"
#include "SLD.H"
#include "SUB.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_ZAPPING.H"
#include "MEM_MAP.H"
#include "FILE\FILE_EMD.H"
#include "EM\EM_ID.H"

// EMD model filename template; not referenced by any code
UCHAR Emd_name[50] = "d:/bio2/room/emd/em000.emd";

// EMD texture filename template; not referenced by any code
UCHAR Emd_tim_name[50] = "d:/bio2/room/emd/em000.tim";

#include "EM\EM_ENTRY.H"
#include "EM\EM_ROOM.H"
#include "PL\PL_ID.H"

extern UCHAR EM_BIN_0_id[];

#define EM_OV_BANK_SIZE   0xD000  // enemy overlay load area: bytes per bank
#define EM_OV_BANK        ((UCHAR (*)[EM_OV_BANK_SIZE])EM_BIN_0_id)  // the two banks, starting at EM_BIN_0_id

#define EM_BARRIER() __asm__ volatile("" : : )  // compiler barrier: each table entry computes its address again instead of reusing a register

#define EM_ID38_ENTRY_OFS 0x018  // bank offset stored for Id 0x38; the disc has no overlay for that Id (its CDEMD entries are NULL)

#define EM_OVERLAY(b, o) ({ UCHAR* a_ = &EM_OV_BANK[b][o]; __asm__("" : "=r"(a_) : "0"(a_)); (CODE_PTR)a_; })  // address at offset o in bank b, computed again at each use

VOID Enemy_work_set(VOID)
{
    ULONG Mem_top;                         // next enemy work address
    ULONG Em_num;                          // slots left to assign
    GLOBAL* pG = &G;
    ULONG Em_size = sizeof(ENEMY_WORK);    // bytes per slot
    LONG i;                                // G.pEnemy index - 2, starts at -1

    Em_num = pG->Enemy_num;
    i = -1;
    Mem_top = (ULONG)pG->pFree_work;
    pG->pFree_work = pG->pFree_work + Em_num * Em_size;

    do
    {
        pG->pEnemy[i + 2] = (ENEMY_WORK*)Mem_top;
        ((ENEMY_WORK*)Mem_top)->Be_flg = 0;
        Mem_top += Em_size;
        i++;
    } while (--Em_num != 0);

    pG->ppEnemy_end = &pG->pEnemy[i + 2];
}

VOID Em_set(VOID)
{
}

ULONG Emd_load(ULONG Id, ENEMY_WORK* pEm, ULONG Mem_top)
{
    GLOBAL* pG = &G;
    ULONG nEm;        // enemy Id after the zapping model swap
    ULONG* Head;      // loaded TMD header
    ULONG End;        // Mapping_tmd's return, rounded down to 4 and less 0xC
    ULONG Tmdmem;     // bytes loaded
    LONG Zensin;      // nEm - 0x10; times 4 is its first file table entry
    LONG Shift;       // words the later blocks move down
    LONG* Chg_id;     // offset table inside the loaded block
    LONG Tmd_size;    // bytes from the TMD to the end of the file

    nEm = pEm->Id;

    // Ids 0x50-0x5A: even Ids become EMD_58 or EMD_5A (ZAPPING_EVENT_5, ZAPPING_EVENT_15), odd Ids EMD_59 (ZAPPING_EVENT_6)
    if (nEm >= EMD_50 && nEm <= EMD_5A)
    {
        if ((nEm & 1) != 0)
        {
            if (Flg_ck(G.SaveData.Zapping_flg, ZAPPING_EVENT_6))
            {
                nEm = EMD_59;
            }
        }
        else
        {
            if (Flg_ck(G.SaveData.Zapping_flg, ZAPPING_EVENT_5))
            {
                nEm = EMD_58;
            }
            if (Flg_ck(G.SaveData.Zapping_flg, ZAPPING_EVENT_15))
            {
                nEm = EMD_5A;
            }
        }
    }
    Zensin = nEm - 0x10;

    Emd_load_file((Zensin << 2) | 2, (ULONG*)Mem_top);
    pEm->Clut = pG->Cclut;
    pEm->Tpage = pG->Ctpage;
    Mapping_tim((ULONG*)Mem_top);
    Task_sleep(1);

    // the first word of the block is the offset of Chg_id[]: byte offsets from Mem_top of the Sa data,
    // three seq/kan pairs and the TMD
    Tmdmem = Emd_load_file((Zensin << 2) | 3, (ULONG*)Mem_top);

    Chg_id = (LONG*)(Mem_top + *(LONG*)Mem_top);
    pEm->pSa_dat = (ULONG*)(Mem_top + Chg_id[0]);
    pEm->pSeq_t_ptr = (ULONG*)(Mem_top + Chg_id[1]);
    pEm->pKan_t_ptr = (ULONG*)(Mem_top + Chg_id[2]);
    pEm->pSub0_seq_t_ptr = (ULONG*)(Mem_top + Chg_id[3]);
    pEm->pSub0_kan_t_ptr = (ULONG*)(Mem_top + Chg_id[4]);
    pEm->pSub1_seq_t_ptr = (ULONG*)(Mem_top + Chg_id[5]);
    pEm->pSub1_kan_t_ptr = (ULONG*)(Mem_top + Chg_id[6]);
    pEm->pTmd = (ULONG*)(Mem_top + Chg_id[7]);
    pEm->Poly_rgb = 0x808080;

    Tmd_size = Tmdmem - Chg_id[7];

    // MODEL_TYPE_SHARE_SUB_ANIM: move the TMD down over the sub0/sub1 animation data
    if (pEm->Model_type & MODEL_TYPE_SHARE_SUB_ANIM)
    {
        memcpy16((ULONG*)(Mem_top + Chg_id[3]), (ULONG*)(Mem_top + Chg_id[7]), Tmd_size);
        pEm->pTmd = (ULONG*)(Mem_top + Chg_id[3]);
    }

    // MODEL_TYPE_SHARE_PL_ANIM: drop the own seq/kan tables and use the player's
    if (pEm->Model_type & MODEL_TYPE_SHARE_PL_ANIM)
    {
        memcpy16((ULONG*)(Mem_top + Chg_id[1]), (ULONG*)(Mem_top + Chg_id[3]), Tmdmem - Chg_id[3]);
        Shift = (Chg_id[3] - Chg_id[1]) >> 2;
        pEm->pTmd -= Shift;
        pEm->pSub0_seq_t_ptr -= Shift;
        pEm->pSub0_kan_t_ptr -= Shift;
        pEm->pSub1_seq_t_ptr -= Shift;
        pEm->pSub1_kan_t_ptr -= Shift;
        pEm->pSeq_t_ptr = pG->Player.pSeq_t_ptr;
        pEm->pKan_t_ptr = pG->Player.pKan_t_ptr;
    }

    End = Mapping_tmd(0, pEm->pTmd, pEm->Tpage, pEm->Clut);
    Head = pEm->pTmd;
    pEm->pTmd = Head + 3;
    pEm->pTmd2 = Head + 10;

    End = ((End >> 2) << 2) - 0xC;
    return (ULONG)pEm->pTmd + End;
}

ENEMY_WORK* Set_enemy_work(UCHAR Id)
{
    LONG i;               // slot scan countdown from 0x20, becomes Work_no
    LONG Flg;             // 1 when ppEnemy_end was moved up
    ENEMY_WORK* pEm;      // the work returned
    ENEMY_WORK* pMoto;    // existing work of the same Id, the clone source
    ENEMY_WORK** ppEm;    // cursor over G.pEnemy
    ENEMY_WORK** pTmp;    // ppEnemy_end before the move
    ULONG Mem_top;        // next free work address
    GLOBAL* pG = &G;

    Flg = 0;
    pMoto = NULL;

    // reuse an inactive work of this Id; remember an active one as the clone source
    ppEm = pG->pEnemy;
    do
    {
        pEm = *ppEm;
        if (pEm->Id == Id)
        {
            pMoto = pEm;
            if ((pEm->Be_flg & EM_BE_ENABLED) == 0)
            {
                *(UINT*)&pEm->Routine_0 = EM_R0_INIT;    // clears Routine_0-3
                Init_Parts_work(pEm);
                pEm->Be_flg |= EM_BE_ENABLED;
                pG->Enemy_num++;
                return pEm;
            }
        }
        ppEm++;
    } while (ppEm != pG->ppEnemy_end);

    if (pMoto == NULL)
        return NULL;

    // first inactive slot of the 32 from G.pEnemy[2]
    i = 0x20;
    pEm = NULL;
    ppEm = &pG->pEnemy[2];
    do
    {
        if (((*ppEm)->Be_flg & EM_BE_ENABLED) == 0)
        {
            pEm = *ppEm;
            break;
        }
        ppEm++;
    } while (--i);

    if (pEm == NULL)
        return NULL;

    if (ppEm >= pG->ppEnemy_end)
    {
        pTmp = pG->ppEnemy_end;
        pG->ppEnemy_end = ppEm + 1;
        Flg = 1;
    }

    Mem_top = (ULONG)pG->pFree_work;
    *ppEm = (ENEMY_WORK*)Mem_top;
    pEm = (ENEMY_WORK*)Mem_top;
    Mem_top += sizeof(ENEMY_WORK);

    if (Mem_top > EM_WORK_LIMIT - 1)
    {
        pEm->Be_flg = 0;
        if (Flg)
        {
            pG->ppEnemy_end = pTmp;
        }
        return NULL;
    }

    pG->Enemy_num++;

    // clone from pMoto
    pEm->pSa_dat = pMoto->pSa_dat;
    pEm->pSeq_t_ptr = pMoto->pSeq_t_ptr;
    pEm->pKan_t_ptr = pMoto->pKan_t_ptr;
    pEm->pSub0_seq_t_ptr = pMoto->pSub0_seq_t_ptr;
    pEm->pSub0_kan_t_ptr = pMoto->pSub0_kan_t_ptr;
    pEm->pSub1_seq_t_ptr = pMoto->pSub1_seq_t_ptr;
    pEm->pSub1_kan_t_ptr = pMoto->pSub1_kan_t_ptr;
    pEm->pRoom_seq_t_ptr = pMoto->pRoom_seq_t_ptr;
    pEm->pRoom_kan_t_ptr = pMoto->pRoom_kan_t_ptr;
    pEm->pTmd = pMoto->pTmd;
    pEm->Poly_rgb = 0x808080;
    pEm->Model_type = pMoto->Model_type;
    pEm->Clut = pMoto->Clut;
    pEm->Tpage = pMoto->Tpage;
    pEm->pTmd2 = pEm->pTmd + 7;
    pEm->Id = pMoto->Id;
    pEm->Type = pMoto->Type;
    pEm->nFloor = pMoto->nFloor;
    pEm->Ground = pMoto->Ground;
    pEm->pTbefore_func = pMoto->pTbefore_func;
    pEm->pTafter_func = pMoto->pTafter_func;
    pEm->Sc_id = pMoto->Sc_id;
    pEm->Atd[0] = pMoto->Atd[0];
    pEm->Atd[1] = pMoto->Atd[1];
    pEm->Atd[2] = pMoto->Atd[2];
    pEm->Super_matrix = pMoto->Super_matrix;
    pEm->Super_vector = pMoto->Super_vector;
    pEm->pSuper = pMoto->pSuper;
    pEm->Old_x = pMoto->Old_x;
    pEm->Old_y = pMoto->Old_y;
    pEm->Old_z = pMoto->Old_z;
    pEm->Size = pMoto->Size;
    pEm->Em_set_flg = pMoto->Em_set_flg;
    pEm->nOba = pMoto->nOba;
    pEm->Pos_x = pMoto->Pos_x;
    pEm->Pos_y = pMoto->Pos_y;
    pEm->Pos_z = pMoto->Pos_z;
    pEm->Cdir_x = 0;
    pEm->Cdir_y = 0;
    pEm->Cdir_z = 0;

    // identity matrix, stored as five words
    *(UINT*)&pEm->M[0][0] = ONE;
    *(UINT*)&pEm->M[0][2] = 0;
    *(UINT*)&pEm->M[1][1] = ONE;
    *(UINT*)&pEm->M[2][0] = 0;
    *(UINT*)&pEm->M[2][2] = ONE;
    pEm->Be_flg = EM_BE_ENABLED;
    pEm->Work_no = (UCHAR)i;

    *(UINT*)&pEm->Routine_0 = EM_R0_INIT;    // clears Routine_0-3
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;
    pEm->Status_flg = 0;
    pEm->In_screen = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Spl_flg = 0;
    pEm->Parts0_pos_y = 0x1000;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->Timer0 = 0;
    pEm->Timer1 = 0;
    pEm->Root_ck_cnt = pG->Enemy_num & 7;
    pEm->pTbefore_func = NULL;
    pEm->pTafter_func = NULL;
    pEm->pOn_om = NULL;

    // the parts work follows the enemy work
    Mem_top = PartsWork_set(pEm, Mem_top);
    if (Mem_top > EM_WORK_LIMIT - 1 || Mem_top + Mem_ck_Parts_work(pMoto) > EM_WORK_LIMIT - 1)
    {
        // out of memory: undo
        pEm->Be_flg = 0;
        if (Flg)
        {
            pG->ppEnemy_end = pTmp;
        }
        pG->Enemy_num--;
        return NULL;
    }

    Mem_top = PartsWork_link(pEm, Mem_top, pEm->pKan_t_ptr, 0);
    Sa_dat_set(pEm, pEm->pSa_dat);
    pG->pFree_work = (UCHAR*)Mem_top;
    return pEm;
}

VOID Kill_enemy_work(ENEMY_WORK* pEm)
{
    pEm->Be_flg = 0;
    *(UINT*)&pEm->Routine_0 = EM_R0_INIT;    // clears Routine_0-3
    G.Enemy_num--;
}

VOID Em_move_tbl_set(VOID)
{
    CODE_PTR p_em110;    // Em110, stored to slots 0x00-0x0F (one shared overlay)
    CODE_PTR p_em210;    // Em210, the same in bank 1
    CODE_PTR p_em12d;    // Em12d, stored to slot 0x1D
    CODE_PTR p_em22d;    // Em22d, the same in bank 1
    CODE_PTR p_em12e;    // Em12e, stored to slots 0x1E and 0x29 (Id 0x39 is a byte copy of EM2E)
    CODE_PTR p_em22e;    // Em22e, the same in bank 1

    G.Em_bin_info[0].Id = 0xFF; EM_BARRIER();
    G.Em_bin_info[1].Id = 0xFF; EM_BARRIER();
    p_em110 = (CODE_PTR)Em110;
    G.Em_ov_mtbl[0][0x00] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x01] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x02] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x03] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x04] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x05] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x06] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x07] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x08] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x09] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0A] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0B] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0C] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0D] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0E] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0F] = p_em110; EM_BARRIER();
    G.Em_ov_mtbl[0][0x10] = (CODE_PTR)Em120; EM_BARRIER();
    G.Em_ov_mtbl[0][0x11] = (CODE_PTR)Em121; EM_BARRIER();
    G.Em_ov_mtbl[0][0x12] = (CODE_PTR)Em122; EM_BARRIER();
    G.Em_ov_mtbl[0][0x13] = (CODE_PTR)Em123; EM_BARRIER();
    G.Em_ov_mtbl[0][0x14] = (CODE_PTR)Em124; EM_BARRIER();
    G.Em_ov_mtbl[0][0x15] = (CODE_PTR)Em125; EM_BARRIER();
    G.Em_ov_mtbl[0][0x16] = (CODE_PTR)Em126; EM_BARRIER();
    G.Em_ov_mtbl[0][0x17] = (CODE_PTR)Em127; EM_BARRIER();
    G.Em_ov_mtbl[0][0x18] = (CODE_PTR)Em128; EM_BARRIER();
    G.Em_ov_mtbl[0][0x19] = (CODE_PTR)Em129; EM_BARRIER();
    G.Em_ov_mtbl[0][0x1A] = (CODE_PTR)Em12a; EM_BARRIER();
    G.Em_ov_mtbl[0][0x1B] = (CODE_PTR)Em12b; EM_BARRIER();
    G.Em_ov_mtbl[0][0x1C] = (CODE_PTR)Em12c; EM_BARRIER();
    p_em12d = (CODE_PTR)Em12d;
    p_em12e = (CODE_PTR)Em12e;
    G.Em_ov_mtbl[0][0x1D] = p_em12d; EM_BARRIER();
    G.Em_ov_mtbl[0][0x1E] = p_em12e;
    G.Em_ov_mtbl[0][0x1F] = (CODE_PTR)Em12f; EM_BARRIER();
    G.Em_ov_mtbl[0][0x20] = (CODE_PTR)Em130; EM_BARRIER();
    G.Em_ov_mtbl[0][0x21] = (CODE_PTR)Em131; EM_BARRIER();
    G.Em_ov_mtbl[0][0x23] = (CODE_PTR)Em133; EM_BARRIER();
    G.Em_ov_mtbl[0][0x24] = (CODE_PTR)Em134; EM_BARRIER();
    G.Em_ov_mtbl[0][0x26] = (CODE_PTR)Em136; EM_BARRIER();
    G.Em_ov_mtbl[0][0x27] = (CODE_PTR)Em137; EM_BARRIER();
    G.Em_ov_mtbl[0][0x28] = EM_OVERLAY(0, EM_ID38_ENTRY_OFS); EM_BARRIER();
    G.Em_ov_mtbl[0][0x2A] = (CODE_PTR)Em13a; EM_BARRIER();
    G.Em_ov_mtbl[0][0x2B] = (CODE_PTR)Em13b; EM_BARRIER();
    G.Em_ov_mtbl[0][0x2E] = (CODE_PTR)Em13e; EM_BARRIER();
    G.Em_ov_mtbl[0][0x2F] = (CODE_PTR)Em13f; EM_BARRIER();
    p_em210 = (CODE_PTR)Em210;
    G.Em_ov_mtbl[1][0x00] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x01] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x02] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x03] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x04] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x05] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x06] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x07] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x08] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x09] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0A] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0B] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0C] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0D] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0E] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0F] = p_em210; EM_BARRIER();
    G.Em_ov_mtbl[1][0x10] = (CODE_PTR)Em220; EM_BARRIER();
    G.Em_ov_mtbl[1][0x11] = (CODE_PTR)Em221; EM_BARRIER();
    G.Em_ov_mtbl[1][0x12] = (CODE_PTR)Em222; EM_BARRIER();
    G.Em_ov_mtbl[1][0x13] = (CODE_PTR)Em223; EM_BARRIER();
    G.Em_ov_mtbl[1][0x14] = (CODE_PTR)Em224; EM_BARRIER();
    G.Em_ov_mtbl[0][0x29] = p_em12e;
    G.Em_ov_mtbl[1][0x15] = (CODE_PTR)Em225; EM_BARRIER();
    G.Em_ov_mtbl[1][0x16] = (CODE_PTR)Em226; EM_BARRIER();
    G.Em_ov_mtbl[1][0x17] = (CODE_PTR)Em227; EM_BARRIER();
    G.Em_ov_mtbl[1][0x18] = (CODE_PTR)Em228; EM_BARRIER();
    G.Em_ov_mtbl[1][0x19] = (CODE_PTR)Em229; EM_BARRIER();
    G.Em_ov_mtbl[1][0x1A] = (CODE_PTR)Em22a; EM_BARRIER();
    G.Em_ov_mtbl[1][0x1B] = (CODE_PTR)Em22b; EM_BARRIER();
    G.Em_ov_mtbl[1][0x1C] = (CODE_PTR)Em22c; EM_BARRIER();
    p_em22d = (CODE_PTR)Em22d;
    p_em22e = (CODE_PTR)Em22e;
    G.Em_ov_mtbl[1][0x1D] = p_em22d; EM_BARRIER();
    G.Em_ov_mtbl[1][0x1F] = (CODE_PTR)Em22f; EM_BARRIER();
    G.Em_ov_mtbl[1][0x20] = (CODE_PTR)Em230; EM_BARRIER();
    G.Em_ov_mtbl[1][0x21] = (CODE_PTR)Em231; EM_BARRIER();
    G.Em_ov_mtbl[1][0x23] = (CODE_PTR)Em233; EM_BARRIER();
    G.Em_ov_mtbl[1][0x24] = (CODE_PTR)Em234; EM_BARRIER();
    G.Em_ov_mtbl[1][0x26] = (CODE_PTR)Em236; EM_BARRIER();
    G.Em_ov_mtbl[1][0x27] = (CODE_PTR)Em237; EM_BARRIER();
    G.Em_ov_mtbl[1][0x28] = EM_OVERLAY(1, EM_ID38_ENTRY_OFS); EM_BARRIER();
    G.Em_ov_mtbl[1][0x2A] = (CODE_PTR)Em23a; EM_BARRIER();
    G.Em_ov_mtbl[1][0x2B] = (CODE_PTR)Em23b; EM_BARRIER();
    G.Em_ov_mtbl[1][0x2E] = (CODE_PTR)Em23e; EM_BARRIER();
    G.Em_ov_mtbl[1][0x1E] = p_em22e;
    G.Em_ov_mtbl[1][0x29] = p_em22e;
    G.Em_ov_mtbl[1][0x2F] = (CODE_PTR)Em23f; EM_BARRIER();
}

VOID Em_bin_load(ULONG Id)
{
    LONG i;         // chosen bank; -1 or 2 when both are in use
    ULONG Em_id;    // Id with 0x10-0x1F folded to 0x10
    ULONG nEm;      // file table entry of the overlay
    GLOBAL* pG = &G;

    if (G.Em_ov_mtbl[0][Id - PLD_COUNT] == NULL)
        return;

    Em_id = Id;
    if (Id >= EMD_10 && Id <= EMD_1F)
    {
        Em_id = EMD_10;
    }

    if (Em_id == EMD_10)
    {
        for (i = 1; i >= 0; i--)
        {
            if (pG->Em_bin_info[i].Id == Em_id)
            {
                pG->Em_bin_info[i].Use = 1;
                pG->Em_move_tbl[Id - PLD_COUNT] = pG->Em_ov_mtbl[i][Id - PLD_COUNT];
                return;
            }
        }

        if (pG->Em_bin_info[1].Use == 0)
        {
            i = 1;
        }
        else if (pG->Em_bin_info[0].Use == 0)
        {
            i = 0;
        }
        // else: i == -1
    }
    else
    {
        for (i = 0; i < 2; i++)
        {
            if (pG->Em_bin_info[i].Id == Em_id)
            {
                pG->Em_bin_info[i].Use = 1;
                return;
            }
        }

        if (pG->Em_bin_info[0].Use == 0)
        {
            i = 0;
        }
        else if (pG->Em_bin_info[1].Use == 0)
        {
            i = 1;
        }
        // else: i == 2
    }

    // file table entries of an Id (cdemd1_pos with DISC2, else cdemd0_pos): +0 bank 1 overlay,
    // +1 bank 0 overlay, +2 texture, +3 model
    pG->Em_bin_info[i].Use = 1;
    pG->Em_bin_info[i].Id = (USHORT)Em_id;
    pG->Em_move_tbl[Id - PLD_COUNT] = pG->Em_ov_mtbl[i][Id - PLD_COUNT];

    nEm = 1 - i + ((Em_id - PLD_COUNT) << 2);

#ifdef DISC2
    Cd.Fno = CDEMD1_EMS;
    Cd.Fsize = cdemd1_pos[nEm].Size;
    Cd.Fsector = cdemd1_pos[nEm].Offset;
    floc[CDEMD1_EMS].sum = cdemd1_sum[nEm];
    Cd.Fsum = cdemd1_sum[nEm];
    Cd.Fsector += DiscLBA0(floc[CDEMD1_EMS]);

    Cd_read(CDEMD1_EMS, (ULONG*)EM_OV_LOAD_BASE[i], CD_READ_PRE_TASK, (UCHAR*)"EMS");
#else
    Cd.Fno = CDEMD0_EMS;
    Cd.Fsize = cdemd0_pos[nEm].Size;
    Cd.Fsector = cdemd0_pos[nEm].Offset;
    floc[CDEMD0_EMS].sum = cdemd0_sum[nEm];
    Cd.Fsum = cdemd0_sum[nEm];
    Cd.Fsector += DiscLBA0(floc[CDEMD0_EMS]);

    Cd_read(CDEMD0_EMS, (ULONG*)EM_OV_LOAD_BASE[i], CD_READ_PRE_TASK, (UCHAR*)"EMS");
#endif
}

ULONG Emd_load_file(ULONG Em_no, ULONG* Address)
{
    switch (G.Player.Id)
    {
    case PLD_0B:
    case PLD_0D:
        goto Leon_side;
    case PLD_0E:
        goto Claire_side;
    default:
        if (G.Player.Id & PLD_CLAIRE)
        {
            goto Claire_side;
        }
        break;
    }

Leon_side:
    {
        Cd.Fno = CDEMD0_EMS;
        Cd.Fsize = cdemd0_pos[Em_no].Size;
        Cd.Fsector = cdemd0_pos[Em_no].Offset;
        floc[CDEMD0_EMS].sum = cdemd0_sum[Em_no];
        Cd.Fsum = cdemd0_sum[Em_no];
        Cd.Fsector += DiscLBA0(floc[CDEMD0_EMS]);
        return Cd_read(CDEMD0_EMS, Address, CD_READ_PRE_TASK, (UCHAR*)"EMD");
    }

Claire_side:
    {
        Cd.Fno = CDEMD1_EMS;
        Cd.Fsize = cdemd1_pos[Em_no].Size;
        Cd.Fsector = cdemd1_pos[Em_no].Offset;
        floc[CDEMD1_EMS].sum = cdemd1_sum[Em_no];
        Cd.Fsum = cdemd1_sum[Em_no];
        Cd.Fsector += DiscLBA0(floc[CDEMD1_EMS]);
        return Cd_read(CDEMD1_EMS, Address, CD_READ_PRE_TASK, (UCHAR*)"EMD");
    }
}
