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

#include "DEF\TYPES.H"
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
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\MEM_MAP.H"
#include "DEF\CD_EMD.H"

// EMD model filename template; not referenced by any code
UCHAR Emd_name[50] = "d:/bio2/room/emd/em000.emd";

// EMD texture filename template; not referenced by any code
UCHAR Emd_tim_name[50] = "d:/bio2/room/emd/em000.tim";

#include "DEF\EM_ROOM.H"

// Size of one ENEMY_WORK
#define EM_WORK_SIZE 0x248

// Enemy overlay bank size (two banks at EM_OV_LOAD_BASE)
#define EM_OV_BANK_SIZE 0xD000

// Forces a fresh address computation for each table entry, instead of
// letting the compiler reuse one already held in a register.
#define EM_BARRIER() __asm__ volatile("" : : )
// Address inside an overlay bank, recomputed fresh rather than shared
// between equal expressions.
#define EM_OVA(b, o) ({ UCHAR* a_ = &Em_ov_bank[b][o]; __asm__("" : "=r"(a_) : "0"(a_)); (CODE_PTR)a_; })

// offset in the Em2a overlay of the routine Em_move_tbl_set stores for Id 0x2A
#ifdef LOCALE_JA_JP
#define EM2A_ENTRY_OFS 0x1178
#else
#define EM2A_ENTRY_OFS 0x1194
#endif

VOID Enemy_work_set(VOID)
{
    ULONG Mem_top;          // bump pointer through the enemy-work region
    ULONG Em_num;           // remaining enemy-work slots to assign
    tagGLOBAL* pG = &G;     // local alias for &G
    ULONG Em_size = EM_WORK_SIZE;    // size of one ENEMY_WORK slot
    LONG i;                 // slot index, starts at -1; ends at G.Enemy_num - 1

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
    tagGLOBAL* pG = &G;     // local alias for &G
    ULONG nEm;              // enemy Id remapped for zapping-dependent alternate models
    ULONG* Head;            // loaded TMD's base address
    ULONG End;              // Mapping_tmd's return (the TMD block's first word), rounded down to 4, less 0xC
    ULONG Tmdmem;           // size in bytes of the loaded model/animation file
    LONG Zensin;            // nEm - 0x10, the enemy's group of four file table entries
    LONG Shift;             // word distance the later blocks move down
    LONG* Chg_id;           // offset table inside the loaded block
    LONG Tmd_size;          // bytes from the TMD offset to the end of the loaded file

    nEm = pEm->Id;

    // Ids 0x50..0x5A: zapping-dependent alternate models. Even Ids switch to 0x58 or 0x5A from
    // ZAPPING_EVENT_5 and ZAPPING_EVENT_15; odd Ids switch to 0x59 from ZAPPING_EVENT_6.
    if (nEm >= 0x50 && nEm <= 0x5A)
    {
        if ((nEm & 1) != 0)
        {
            if (Flg_ck(G.SaveData.Zapping_flg, ZAPPING_EVENT_6))
            {
                nEm = 0x59;
            }
        }
        else
        {
            if (Flg_ck(G.SaveData.Zapping_flg, ZAPPING_EVENT_5))
            {
                nEm = 0x58;
            }
            if (Flg_ck(G.SaveData.Zapping_flg, ZAPPING_EVENT_15))
            {
                nEm = 0x5A;
            }
        }
    }
    Zensin = nEm - 0x10;

    // Texture
    Emd_load_file((Zensin << 2) | 2, (ULONG*)Mem_top);
    pEm->Clut = pG->Cclut;
    pEm->Tpage = pG->Ctpage;
    Mapping_tim((ULONG*)Mem_top);
    Task_sleep(1);

    // Model / animation data. The first word of the block is the offset of the table Chg_id[]; its
    // entries 0..7 are byte offsets from Mem_top of the Sa data, three seq/kan pairs and the TMD.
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

    // Read once before the Model_type tests.
    Tmd_size = Tmdmem - Chg_id[7];

    // Model_type 0x80: move the TMD down over the sub0 animation data
    if (pEm->Model_type & 0x80)
    {
        memcpy16((ULONG*)(Mem_top + Chg_id[3]), (ULONG*)(Mem_top + Chg_id[7]), Tmd_size);
        pEm->pTmd = (ULONG*)(Mem_top + Chg_id[3]);
    }

    // Model_type 0x40: drop own base animations, share the player's
    if (pEm->Model_type & 0x40)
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
    LONG i;             // free-slot scan countdown (starts at 0x20); its remainder becomes Work_no
    LONG Flg;           // 1 if ppEnemy_end was advanced to grow the live-enemy range
    ENEMY_WORK* pEm;    // the new (or reused) enemy work
    ENEMY_WORK* pMoto;  // existing enemy of the same Id, source for the model/animation clone
    ENEMY_WORK** ppEm;  // walking cursor over G.pEnemy
    ENEMY_WORK** pTmp; // G.ppEnemy_end before a grow; only read when Flg is set
    ULONG Mem_top;      // bump pointer through free work memory
    tagGLOBAL* pG = &G;    // local alias for &G

    Flg = 0;
    pMoto = NULL;

    // Pass 1: reuse an idle work of the same type, remember a prototype
    ppEm = pG->pEnemy;
    do
    {
        pEm = *ppEm;
        if (pEm->Id == Id)
        {
            pMoto = pEm;
            if ((pEm->Be_flg & EM_BE_ENABLED) == 0)
            {
                *(UINT*)&pEm->Routine_0 = 0x0; // Routine_0 0, Routine_1 0, Routine_2 0, Routine_3 0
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

    // Pass 2: first of the 32 slots from G.pEnemy[2] whose work is inactive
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
    Mem_top += EM_WORK_SIZE;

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

    // Clone model / animation data from the prototype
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

    // Identity rotation (written as words: M[0][0..1], M[0][2] with M[1][0], M[1][1..2], M[2][0] with M[2][1], M[2][2]+pad)
    *(UINT*)&pEm->M[0][0] = 0x1000; // M[0][0] 0x1000, M[0][1] 0
    *(UINT*)&pEm->M[0][2] = 0; // M[0][2] 0, M[1][0] 0
    *(UINT*)&pEm->M[1][1] = 0x1000; // M[1][1] 0x1000, M[1][2] 0
    *(UINT*)&pEm->M[2][0] = 0; // M[2][0] 0, M[2][1] 0
    *(UINT*)&pEm->M[2][2] = 0x1000; // M[2][2] 0x1000, pad 0
    pEm->Be_flg = EM_BE_ENABLED;
    pEm->Work_no = (UCHAR)i;

    *(UINT*)&pEm->Routine_0 = 0x0; // Routine_0 0, Routine_1 0, Routine_2 0, Routine_3 0
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = 0;
    pEm->Status_flg = 0;
    pEm->In_screen = 0;
    pEm->Sce_flg = 0;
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

    // Link the parts work behind the enemy work
    Mem_top = PartsWork_set(pEm, Mem_top);
    if (Mem_top > EM_WORK_LIMIT - 1 || Mem_top + Mem_ck_Parts_work(pMoto) > EM_WORK_LIMIT - 1)
    {
        // Out of memory: roll back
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
    *(UINT*)&pEm->Routine_0 = 0x0; // Routine_0 0, Routine_1 0, Routine_2 0, Routine_3 0
    G.Enemy_num--;
}

VOID Em_move_tbl_set(VOID)
{
    CODE_PTR p_b0_2c0;  // bank-0 offset 0x2C0 dispatch address, shared by slots 0x00-0x0F
    CODE_PTR p_b0_4;    // bank-0 offset 0x004 dispatch address, shared by several mtbl slots
    CODE_PTR p_b1_2c0;  // bank-1 offset 0x2C0 dispatch address, shared by several mtbl slots
    CODE_PTR p_b1_4;    // bank-1 offset 0x004 dispatch address, shared by several mtbl slots
    CODE_PTR p_b0_18;   // bank-0 offset 0x018 dispatch address, stored to slot 0x1D
    CODE_PTR p_b1_18;   // bank-1 offset 0x018 dispatch address, stored to slot 0x1D

    G.Em_bin_info[0].Id = 0xFF; EM_BARRIER();
    G.Em_bin_info[1].Id = 0xFF; EM_BARRIER();
    p_b0_2c0 = EM_OVA(0, 0x2C0);
    G.Em_ov_mtbl[0][0x00] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x01] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x02] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x03] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x04] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x05] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x06] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x07] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x08] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x09] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0A] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0B] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0C] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0D] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0E] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x0F] = p_b0_2c0; EM_BARRIER();
    G.Em_ov_mtbl[0][0x10] = EM_OVA(0, 0x004); EM_BARRIER();
    G.Em_ov_mtbl[0][0x11] = EM_OVA(0, 0x13C); EM_BARRIER();
    G.Em_ov_mtbl[0][0x12] = EM_OVA(0, 0x2EB0); EM_BARRIER();
    G.Em_ov_mtbl[0][0x13] = EM_OVA(0, 0x190); EM_BARRIER();
    G.Em_ov_mtbl[0][0x14] = EM_OVA(0, 0x2D80); EM_BARRIER();
    G.Em_ov_mtbl[0][0x15] = EM_OVA(0, 0x0C8); EM_BARRIER();
    G.Em_ov_mtbl[0][0x16] = EM_OVA(0, 0x01C); EM_BARRIER();
    G.Em_ov_mtbl[0][0x17] = EM_OVA(0, 0x0E0); EM_BARRIER();
    G.Em_ov_mtbl[0][0x18] = EM_OVA(0, 0x0FC); EM_BARRIER();
    G.Em_ov_mtbl[0][0x19] = EM_OVA(0, 0x078); EM_BARRIER();
    G.Em_ov_mtbl[0][0x1A] = EM_OVA(0, EM2A_ENTRY_OFS); EM_BARRIER();
    G.Em_ov_mtbl[0][0x1B] = EM_OVA(0, 0x187C); EM_BARRIER();
    G.Em_ov_mtbl[0][0x1C] = EM_OVA(0, 0x004); EM_BARRIER();
    p_b0_18 = EM_OVA(0, 0x018);
    p_b0_4 = EM_OVA(0, 0x004);
    G.Em_ov_mtbl[0][0x1D] = p_b0_18; EM_BARRIER();
    G.Em_ov_mtbl[0][0x1E] = p_b0_4;
    G.Em_ov_mtbl[0][0x1F] = EM_OVA(0, 0x034); EM_BARRIER();
    G.Em_ov_mtbl[0][0x20] = EM_OVA(0, 0x13C); EM_BARRIER();
    G.Em_ov_mtbl[0][0x21] = EM_OVA(0, 0x0CC); EM_BARRIER();
    G.Em_ov_mtbl[0][0x23] = EM_OVA(0, 0x098); EM_BARRIER();
    G.Em_ov_mtbl[0][0x24] = EM_OVA(0, 0x134); EM_BARRIER();
    G.Em_ov_mtbl[0][0x26] = EM_OVA(0, 0x0BC); EM_BARRIER();
    G.Em_ov_mtbl[0][0x27] = EM_OVA(0, 0x178); EM_BARRIER();
    G.Em_ov_mtbl[0][0x28] = EM_OVA(0, 0x018); EM_BARRIER();
    G.Em_ov_mtbl[0][0x2A] = EM_OVA(0, 0x030); EM_BARRIER();
    G.Em_ov_mtbl[0][0x2B] = EM_OVA(0, 0x004); EM_BARRIER();
    G.Em_ov_mtbl[0][0x2E] = EM_OVA(0, 0x004); EM_BARRIER();
    G.Em_ov_mtbl[0][0x2F] = EM_OVA(0, 0x004); EM_BARRIER();
    p_b1_2c0 = EM_OVA(1, 0x2C0);
    G.Em_ov_mtbl[1][0x00] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x01] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x02] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x03] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x04] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x05] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x06] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x07] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x08] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x09] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0A] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0B] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0C] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0D] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0E] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x0F] = p_b1_2c0; EM_BARRIER();
    G.Em_ov_mtbl[1][0x10] = EM_OVA(1, 0x004); EM_BARRIER();
    G.Em_ov_mtbl[1][0x11] = EM_OVA(1, 0x13C); EM_BARRIER();
    G.Em_ov_mtbl[1][0x12] = EM_OVA(1, 0x2EB0); EM_BARRIER();
    G.Em_ov_mtbl[1][0x13] = EM_OVA(1, 0x190); EM_BARRIER();
    G.Em_ov_mtbl[1][0x14] = EM_OVA(1, 0x2D80); EM_BARRIER();
    G.Em_ov_mtbl[0][0x29] = p_b0_4;
    G.Em_ov_mtbl[1][0x15] = EM_OVA(1, 0x0C8); EM_BARRIER();
    G.Em_ov_mtbl[1][0x16] = EM_OVA(1, 0x01C); EM_BARRIER();
    G.Em_ov_mtbl[1][0x17] = EM_OVA(1, 0x0E0); EM_BARRIER();
    G.Em_ov_mtbl[1][0x18] = EM_OVA(1, 0x0FC); EM_BARRIER();
    G.Em_ov_mtbl[1][0x19] = EM_OVA(1, 0x078); EM_BARRIER();
    G.Em_ov_mtbl[1][0x1A] = EM_OVA(1, EM2A_ENTRY_OFS); EM_BARRIER();
    G.Em_ov_mtbl[1][0x1B] = EM_OVA(1, 0x187C); EM_BARRIER();
    G.Em_ov_mtbl[1][0x1C] = EM_OVA(1, 0x004); EM_BARRIER();
    p_b1_18 = EM_OVA(1, 0x018);
    p_b1_4 = EM_OVA(1, 0x004);
    G.Em_ov_mtbl[1][0x1D] = p_b1_18; EM_BARRIER();
    G.Em_ov_mtbl[1][0x1F] = EM_OVA(1, 0x034); EM_BARRIER();
    G.Em_ov_mtbl[1][0x20] = EM_OVA(1, 0x13C); EM_BARRIER();
    G.Em_ov_mtbl[1][0x21] = EM_OVA(1, 0x0CC); EM_BARRIER();
    G.Em_ov_mtbl[1][0x23] = EM_OVA(1, 0x098); EM_BARRIER();
    G.Em_ov_mtbl[1][0x24] = EM_OVA(1, 0x134); EM_BARRIER();
    G.Em_ov_mtbl[1][0x26] = EM_OVA(1, 0x0BC); EM_BARRIER();
    G.Em_ov_mtbl[1][0x27] = EM_OVA(1, 0x178); EM_BARRIER();
    G.Em_ov_mtbl[1][0x28] = EM_OVA(1, 0x018); EM_BARRIER();
    G.Em_ov_mtbl[1][0x2A] = EM_OVA(1, 0x030); EM_BARRIER();
    G.Em_ov_mtbl[1][0x2B] = EM_OVA(1, 0x004); EM_BARRIER();
    G.Em_ov_mtbl[1][0x2E] = EM_OVA(1, 0x004); EM_BARRIER();
    G.Em_ov_mtbl[1][0x1E] = p_b1_4;
    G.Em_ov_mtbl[1][0x29] = p_b1_4;
    G.Em_ov_mtbl[1][0x2F] = EM_OVA(1, 0x004); EM_BARRIER();
}

VOID Em_bin_load(ULONG Id)
{
    LONG i;             // chosen overlay bank index (0 or 1), or -1/2 for "none free"
    ULONG Em_id;        // Id normalized: groups 0x10-0x1F collapse to 0x10
    ULONG nEm;          // overlay file table entry index for the chosen bank
    tagGLOBAL* pG = &G;    // local alias for &G

    if (G.Em_ov_mtbl[0][Id - 0x10] == NULL)
        return;

    Em_id = Id;
    if (Id >= 0x10 && Id <= 0x1F)
    {
        Em_id = 0x10;
    }

    if (Em_id == 0x10)
    {
        for (i = 1; i >= 0; i--)
        {
            if (pG->Em_bin_info[i].Id == Em_id)
            {
                pG->Em_bin_info[i].Use = 1;
                pG->Em_move_tbl[Id - 0x10] = pG->Em_ov_mtbl[i][Id - 0x10];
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

    // Load the overlay for the chosen bank. nEm indexes the file table (cdemd1_pos with DISC2):
    // each Id has four entries, +0 the bank-1 overlay, +1 the bank-0 overlay, +2 texture, +3 model.
    pG->Em_bin_info[i].Use = 1;
    pG->Em_bin_info[i].Id = (USHORT)Em_id;
    pG->Em_move_tbl[Id - 0x10] = pG->Em_ov_mtbl[i][Id - 0x10];

    nEm = 1 - i + ((Em_id - 0x10) << 2);

#ifdef DISC2
    Cd.Fno = CDEMD1_EMS;
    Cd.Fsize = cdemd1_pos[nEm].Size;
    Cd.Fsector = cdemd1_pos[nEm].Offset;
    floc[CDEMD1_EMS].sum = cdemd1_sum[nEm];
    Cd.Fsum = cdemd1_sum[nEm];
    Cd.Fsector += CD_LBA(floc[CDEMD1_EMS]);

    Cd_read(CDEMD1_EMS, (ULONG*)EM_OV_LOAD_BASE[i], 3, (UCHAR*)"EMS");
#else
    Cd.Fno = CDEMD0_EMS;
    Cd.Fsize = cdemd0_pos[nEm].Size;
    Cd.Fsector = cdemd0_pos[nEm].Offset;
    floc[CDEMD0_EMS].sum = cdemd0_sum[nEm];
    Cd.Fsum = cdemd0_sum[nEm];
    Cd.Fsector += CD_LBA(floc[CDEMD0_EMS]);

    Cd_read(CDEMD0_EMS, (ULONG*)EM_OV_LOAD_BASE[i], 3, (UCHAR*)"EMS");
#endif
}

ULONG Emd_load_file(ULONG Em_no, ULONG* Address)
{
    switch (G.Player.Id)
    {
    case 0xB:
    case 0xD:
        goto Leon_side;
    case 0xE:
        goto Claire_side;
    default:
        if (G.Player.Id & 1)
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
        Cd.Fsector += CD_LBA(floc[CDEMD0_EMS]);
        return Cd_read(CDEMD0_EMS, Address, 3, (UCHAR*)"EMD");
    }

Claire_side:
    {
        Cd.Fno = CDEMD1_EMS;
        Cd.Fsize = cdemd1_pos[Em_no].Size;
        Cd.Fsector = cdemd1_pos[Em_no].Offset;
        floc[CDEMD1_EMS].sum = cdemd1_sum[Em_no];
        Cd.Fsum = cdemd1_sum[Em_no];
        Cd.Fsector += CD_LBA(floc[CDEMD1_EMS]);
        return Cd_read(CDEMD1_EMS, Address, 3, (UCHAR*)"EMD");
    }
}
