/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PL_WEP.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "PL_WEP.H"
#include "CD.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "PAD.H"
#include "PLAYER.H"
#include "PL_WEP2.H"
#include "SCA.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\PAD_DEF.H"

// Cd_read file name WEP DATA, padded to 16 bytes (used by Pl_weapon_ch)
const CHAR WepDataStr[16] = "WEP DATA\0\0\0\0\0\0\0";

#include "DEF\ATTACK.H"

#include "DEF\BOW_PARTS.H"

#include "DEF\FILE_PLW.H"

// 20 entries, indexed by Type & 0xFFF
PL_WEP_FN Pl_weapon_init[20] =
{
    Non_init,      // 0 //
    Non_init,      // 1 //
    Plw02_init,    // 2 //
    Plw02_init,    // 3 //
    Plw02_init,    // 4 //
    Plw02_init,    // 5 //
    Plw02_init,    // 6 //
    Non_init,      // 7 //
    Non_init,      // 8 //
    Plw09_init,    // 9 //
    Plw09_init,    // 10 //
    Plw09_init,    // 11 //
    Plw0c_init,    // 12 //
    Non_init,      // 13 //
    Non_init,      // 14 //
    Plw0f_init,    // 15 //
    Plw0f_init,    // 16 //
    Non_init,      // 17 //
    Plw12_init,    // 18 //
    Non_init       // 19 //
};

// row weapon - 1. [0]/[1] low 7 bits: Move_cnt after which raising can be cut to aim down/up;
// [Id & 1] bit 7: pl_mv05 foot number; [2] low 7 bits: Move_cnt after which releasing aim ends an attack
UCHAR Pl_weapon_kyan[19][3] =
{
    { 0x85, 0x85, 0x32 },    // 0 //
    { 0x85, 0x87, 0x08 },    // 1 //
    { 0x85, 0x87, 0x08 },    // 2 //
    { 0x85, 0x87, 0x0F },    // 3 //
    { 0x85, 0x87, 0x19 },    // 4 //
    { 0x85, 0x87, 0x23 },    // 5 //
    { 0x07, 0x0A, 0x1C },    // 6 //
    { 0x88, 0x8A, 0x23 },    // 7 //
    { 0x8A, 0x8C, 0x1A },    // 8 //
    { 0x8A, 0x8C, 0x1A },    // 9 //
    { 0x8A, 0x8C, 0x1A },    // 10 //
    { 0x86, 0x87, 0x0A },    // 11 //
    { 0x85, 0x86, 0x05 },    // 12 //
    { 0x9E, 0x9E, 0x1E },    // 13 //
    { 0x87, 0x88, 0x00 },    // 14 //
    { 0x87, 0x88, 0x00 },    // 15 //
    { 0x9E, 0x9E, 0x5A },    // 16 //
    { 0x5A, 0x5A, 0x5A },    // 17 //
    { 0x85, 0x87, 0x08 }     // 18 //
};

// Weapon_at_ck target part bits: row 1 if the box's Ck bit 3 is set, else 0;
// three priority-ordered entries per height third
UCHAR W_at_ck[3][9] =
{
    { 0x04, 0x02, 0x01, 0x02, 0x01, 0x04, 0x01, 0x02, 0x04 },    // 0 //
    { 0x04, 0x02, 0x00, 0x02, 0x00, 0x00, 0x01, 0x02, 0x00 },    // 1 //
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }     // 2 //
};

// Hand_ck, index (Type & 0xFFF) - 1: [0]/[1] window top/bottom offsets,
// [2]/[3] hand height chosen by Mw_ck
SHORT Ghand_len[19][4] =
{
    { -200, 0x012C, 0x0000, 0x0000 },    // 0 //
    { -200, 0x012C, -2427, -2120 },      // 1 //
    { -200, 0x012C, -2427, -2120 },      // 2 //
    { -200, 0x012C, -2427, -2120 },      // 3 //
    { -200, 0x012C, -2427, 0x0000 },     // 4 //
    { -200, 0x012C, -2427, 0x0000 },     // 5 //
    { -500, 0x0096, -1813, 0x0000 },     // 6 //
    { -500, 0x00C8, -1813, 0x0000 },     // 7 //
    { -200, 0x012C, 0x0000, 0x0000 },    // 8 //
    { -200, 0x012C, 0x0000, 0x0000 },    // 9 //
    { -200, 0x012C, 0x0000, 0x0000 },    // 10 //
    { -200, 0x012C, 0x0000, 0x0000 },    // 11 //
    { -400, 0x001E, -1850, -1890 },      // 12 //
    { -600, 0x0258, -1894, -1809 },      // 13 //
    { -400, 0x00C8, -1894, -1809 },      // 14 //
    { -200, 0x012C, 0x0000, 0x0000 },    // 15 //
    { -200, 0x012C, 0x0000, 0x0000 },    // 16 //
    { -200, 0x012C, -2427, -2120 },      // 17 //
    { -200, 0x012C, -2427, -2120 }       // 18 //
};

#include "DEF\WEP_MAG.H"

// G_rot Cdir_z angle per frame, ended by -32768
SHORT G_rot_data_z[20] =
{
    0x0000,    // 0 //
    0x0043,    // 1 //
    0x0086,    // 2 //
    0x00C9,    // 3 //
    0x010C,    // 4 //
    0x010C,    // 5 //
    0x010C,    // 6 //
    0x010C,    // 7 //
    0x010C,    // 8 //
    0x010C,    // 9 //
    0x010C,    // 10 //
    0x010C,    // 11 //
    0x010C,    // 12 //
    0x010C,    // 13 //
    0x010C,    // 14 //
    0x00C9,    // 15 //
    0x0086,    // 16 //
    0x0043,    // 17 //
    0x0000,    // 18 //
    -32768     // 19 //
};

// pad-vibration table, 18 rows of 6 bytes; row k is Type k+2
UCHAR Pl_vib_tbl[18][6] =
{
    { 0x03, 0x05, 0xFA, 0x00, 0x00, 0x00 },    // 0 //
    { 0x03, 0x05, 0xFA, 0x00, 0x00, 0x00 },    // 1 //
    { 0x02, 0x01, 0xFA, 0xB4, 0x00, 0x0F },    // 2 //
    { 0x05, 0x07, 0xFA, 0xFA, 0x00, 0x0B },    // 3 //
    { 0x08, 0x08, 0xFA, 0xC8, 0x00, 0x10 },    // 4 //
    { 0x04, 0x09, 0xE6, 0xE6, 0x00, 0x08 },    // 5 //
    { 0x0A, 0x08, 0xE6, 0xB4, 0x00, 0x14 },    // 6 //
    { 0x05, 0x07, 0xE6, 0xC8, 0x00, 0x07 },    // 7 //
    { 0x05, 0x07, 0xE6, 0xC8, 0x00, 0x07 },    // 8 //
    { 0x05, 0x07, 0xE6, 0xC8, 0x00, 0x07 },    // 9 //
    { 0x02, 0x04, 0xE6, 0x00, 0x00, 0x00 },    // 10 //
    { 0x03, 0x06, 0xC8, 0x00, 0x00, 0x00 },    // 11 //
    { 0x0A, 0x08, 0xFA, 0xC8, 0x00, 0x0F },    // 12 //
    { 0x02, 0x01, 0xC8, 0x96, 0x00, 0x14 },    // 13 //
    { 0x01, 0x05, 0xC8, 0xC8, 0x64, 0x14 },    // 14 //
    { 0x0F, 0x0F, 0xFA, 0xFA, 0x00, 0x14 },    // 15 //
    { 0x02, 0x01, 0xFA, 0xC8, 0x00, 0x28 },    // 16 //
    { 0x03, 0x05, 0xFA, 0x00, 0x00, 0x00 }     // 17 //
};

// mv05 routine per weapon, index (Type & 0xFFF) - 1
PL_MV05_FN pl_mv05_w_tbl[20] =
{
    pl_mv05_w0,    // 0 //
    pl_mv05_w1,    // 1 //
    pl_mv05_w1,    // 2 //
    pl_mv05_w4,    // 3 //
    pl_mv05_w1,    // 4 //
    pl_mv05_w1,    // 5 //
    pl_mv05_w1,    // 6 //
    pl_mv05_w1,    // 7 //
    pl_mv05_w1,    // 8 //
    pl_mv05_w1,    // 9 //
    pl_mv05_w1,    // 10 //
    pl_mv05_w1,    // 11 //
    pl_mv05_w1,    // 12 //
    pl_mv05_w3,    // 13 //
    pl_mv05_w2,    // 14 //
    pl_mv05_w2,    // 15 //
    pl_mv05_w1,    // 16 //
    pl_mv05_w5,    // 17 //
    pl_mv05_w1,    // 18 //
    pl_mv05_w1     // 19 //
};

UCHAR Gun_jtg_bit[5] =
{
    0xFF,    // 0 //
    0x00,    // 1 //
    0x01,    // 2 //
    0xFF,    // 3 //
    0x02     // 4 //
};

// mv05 t2 set-up routine per weapon, index (Type & 0xFFF) - 1
PL_WEP_FN pl_mv05_t2_init[19] =
{
    pl_w01_t2_init, // 0 //
    pl_w02_t2_init, // 1 //
    pl_w03_t2_init, // 2 //
    pl_w04_t2_init, // 3 //
    pl_w05_t2_init, // 4 //
    pl_w06_t2_init, // 5 //
    pl_w07_t2_init, // 6 //
    pl_w08_t2_init, // 7 //
    pl_w09_t2_init, // 8 //
    pl_w0a_t2_init, // 9 //
    pl_w0b_t2_init, // 10 //
    pl_w0c_t2_init, // 11 //
    pl_w0d_t2_init, // 12 //
    pl_w0e_t2_init, // 13 //
    pl_w0f_t2_init, // 14 //
    pl_w10_t2_init, // 15 //
    pl_w11_t2_init, // 16 //
    pl_w12_t2_init, // 17 //
    pl_w02_t2_init  // 18 //
};

// mv05 t2 per-frame routine per weapon, index (Type & 0xFFF) - 1
PL_WEP_FN pl_mv05_t2_spr[19] =
{
    pl_w01_t2_move, // 0 //
    pl_w02_t2_move, // 1 //
    pl_w03_t2_move, // 2 //
    pl_w04_t2_move, // 3 //
    pl_w05_t2_move, // 4 //
    pl_w06_t2_move, // 5 //
    pl_w07_t2_move, // 6 //
    pl_w08_t2_move, // 7 //
    pl_w09_t2_move, // 8 //
    pl_w0a_t2_move, // 9 //
    pl_w0b_t2_move, // 10 //
    pl_w0c_t2_move, // 11 //
    pl_w0d_t2_move, // 12 //
    pl_w0e_t2_move, // 13 //
    pl_w0f_t2_move, // 14 //
    pl_w10_t2_move, // 15 //
    pl_w11_t2_move, // 16 //
    pl_w12_t2_move, // 17 //
    pl_w02_t2_move  // 18 //
};

// index Routine_2
PL_MV05_FN pl_mv05_w0_tbl[7] =
{
    pl_mv05_w1_t0,    // 0 //
    pl_mv05_w1_t1,    // 1 //
    pl_mv05_w0_t2,    // 2 //
    pl_mv05_w1_t3,    // 3 //
    pl_mv05_w1_t4,    // 4 //
    pl_mv05_w1_t5,    // 5 //
    pl_mv05_w0_t6     // 6 //
};

// index Routine_2
PL_MV05_FN pl_mv05_w1_tbl[6] =
{
    pl_mv05_w1_t0,    // 0 //
    pl_mv05_w1_t1,    // 1 //
    pl_mv05_w1_t2,    // 2 //
    pl_mv05_w1_t3,    // 3 //
    pl_mv05_w1_t4,    // 4 //
    pl_mv05_w1_t5     // 5 //
};

// Hani_ck box: while Stage_no/Room_no word is 0x90004, a wobbling arrow outside it has 180
// subtracted from its y each frame
SHORT Bow_Room509[4] =
{
    -8800,     // 0 //
    -29000,    // 1 //
    0x67E8,    // 2 //
    0x64C8     // 3 //
};

// index Routine_2
PL_MV05_FN pl_mv05_w2_tbl[6] =
{
    pl_mv05_w1_t0,    // 0 //
    pl_mv05_w2_t1,    // 1 //
    pl_mv05_w2_t2,    // 2 //
    pl_mv05_w1_t3,    // 3 //
    pl_mv05_w2_t4,    // 4 //
    pl_mv05_w1_t5     // 5 //
};

// index Routine_2
PL_MV05_FN pl_mv05_w3_tbl[6] =
{
    pl_mv05_w1_t0,    // 0 //
    pl_mv05_w2_t1,    // 1 //
    pl_mv05_w3_t2,    // 2 //
    pl_mv05_w1_t3,    // 3 //
    pl_mv05_w1_t4,    // 4 //
    pl_mv05_w1_t5     // 5 //
};

// index Routine_2
PL_MV05_FN pl_mv05_w4_tbl[6] =
{
    pl_mv05_w1_t0,    // 0 //
    pl_mv05_w1_t1,    // 1 //
    pl_mv05_w4_t2,    // 2 //
    pl_mv05_w1_t3,    // 3 //
    pl_mv05_w1_t4,    // 4 //
    pl_mv05_w1_t5     // 5 //
};

// index Routine_2
PL_MV05_FN pl_mv05_w5_tbl[6] =
{
    pl_mv05_w1_t0,    // 0 //
    pl_mv05_w2_t1,    // 1 //
    pl_mv05_w5_t2,    // 2 //
    pl_mv05_w1_t3,    // 3 //
    pl_mv05_w1_t4,    // 4 //
    pl_mv05_w1_t5     // 5 //
};

VOID Pl_weapon_ch(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;      // walking pointer over the weapon's new PARTS_W entries
    PARTS_W* pO_ptr;                // saved copy of pP_ptr before the init loop advances it
    register ULONG Mem;             // Cd_read destination for the weapon model data (= Emd_top)
    register ULONG Pac;             // current write position in the shared GT3/GT4 packet pool
    register ULONG* Head;           // weapon model header: seq/kan/TMD/TIM offset table
    TIM_IMAGE Tim_image;    // storage for the weapon TIM image info
    register TIM_IMAGE* pTim;       // loaded weapon TIM's image info
    register ULONG* pT_head;        // weapon TMD object entry, advanced two entries (14 words) per part
    register ULONG Emd_top;         // base load address of the weapon model data
    register ULONG Wparts_num;      // number of weapon parts to initialize: half the TMD object count
    register ULONG Parts_no;        // running Parts_no assigned to each new weapon part
    register PARTS_W* pO;           // body part 11, given the first weapon part's model and packet pointers
    register ULONG No_ofs;          // Id 15 only: 0/1 added to Plw_no[15] (1 when the weapon number is nonzero)

    pP_ptr = (PARTS_W*)G.pPl_emd_top;

    pO_ptr = pP_ptr;
    Emd_top = (ULONG)(pP_ptr + 20);

    Mem = Emd_top;
    if (pEm->Id != 15)
    {
#ifdef DISC2
        Cd_read(Plw_no[pEm->Id] + (pEm->Type & 0xFFF), (ULONG*)Mem, 0, (UCHAR*)WepDataStr);
#else
        if ((pEm->Id == 8 || pEm->Id == 10) && (pEm->Type & 0xFFF) == ITEM_02)
        {
            Cd_read(PL08W02_PLW, (ULONG*)Emd_top, 0, (UCHAR*)WepDataStr);
        }
        else
        {
            Cd_read(Plw_no[pEm->Id] + (pEm->Type & 0xFFF), (ULONG*)Mem, 0, (UCHAR*)WepDataStr);
        }
#endif
    }
    else
    {
        No_ofs = (pEm->Type & 0xFFF) != ITEM_00;

        Cd_read(Plw_no[pEm->Id] + No_ofs, (ULONG*)Emd_top, 0, (UCHAR*)WepDataStr);
    }

    Head = (ULONG*)(Mem + *(ULONG*)Mem);

    Wparts_num = *(ULONG*)(Emd_top + Head[2] + 8) >> 1;
    Parts_no = pEm->Parts_num;
    pEm->Parts_num += Wparts_num;

    pEm->pSub0_seq_t_ptr = (ULONG*)(Emd_top + Head[0]);
    pEm->pSub0_kan_t_ptr = (ULONG*)(Emd_top + Head[1]);

    OpenTIM((ULONG*)(Emd_top + Head[3]));
    pTim = ReadTIM(&Tim_image);

    pTim->prect->x = (pEm->Tpage << 6) - 0x39C;
    pTim->prect->y = 0x1E0;
    pTim->prect->w = 0x1C;
    pTim->prect->h = 0x20;

    LoadImage(pTim->prect, pTim->paddr);
    DrawSync(0);

    pTim->crect->x = 0xF0;
    pTim->crect->y = pEm->Clut + 0x1E1;
    pTim->crect->w = 0x10;

    LoadImage(pTim->crect, pTim->caddr);
    DrawSync(0);

    Mapping_tmd(2, (ULONG*)(Emd_top + Head[2]), pEm->Tpage, pEm->Clut);

    pT_head = (ULONG*)(Emd_top + Head[2]) + 3;
    Pac = (ULONG)G.pPl_pac_top;

    do
    {
        pP_ptr->pSuper = (ULONG*)&GsIDMATRIX;
        pP_ptr->pOya_parts = 0;
        pP_ptr->Pos_x = pP_ptr->Old_x = 0;
        pP_ptr->Pos_y = pP_ptr->Old_y = 0;
        pP_ptr->Pos_z = pP_ptr->Old_z = 0;
        pP_ptr->pTmd = pT_head;
        pP_ptr->pTmd2 = pT_head + 7;
        *(LONG*)&pP_ptr->Workm.m[0][0] = 0x1000;
        *(LONG*)&pP_ptr->Workm.m[0][2] = 0;
        *(LONG*)&pP_ptr->Workm.m[1][1] = 0x1000;
        *(LONG*)&pP_ptr->Workm.m[2][0] = 0;
        *(LONG*)&pP_ptr->Workm.m[2][2] = 0x1000;
        pP_ptr->Workm.t[0] = 0;
        pP_ptr->Workm.t[1] = 0;
        pP_ptr->Workm.t[2] = 0;
        *(LONG*)&pP_ptr->M[0][0] = 0x1000;
        *(LONG*)&pP_ptr->M[0][2] = 0;
        *(LONG*)&pP_ptr->M[1][1] = 0x1000;
        *(LONG*)&pP_ptr->M[2][0] = 0;
        *(LONG*)&pP_ptr->M[2][2] = 0x1000;

        pP_ptr->Attribute = 0;
        pP_ptr->Poly_rgb = 0x808080;
        *(LONG*)&pP_ptr->Cdir_x = 0;
        pP_ptr->Cdir_z = 0;
        pP_ptr->Be_flg = 0;
        *(SHORT*)&pP_ptr->Workm.t[0] = 0;
        pP_ptr->Parts_no = Parts_no;

        pP_ptr->pPacket = (ULONG*)Pac;
        Pac = PresetObjectGT3_neo((MODEL_WORK*)&pP_ptr->Attribute, (ULONG*)Pac, 1);

        pP_ptr->pPacket2 = (ULONG*)Pac;
        Pac = PresetObjectGT4_neo((MODEL_WORK*)&pP_ptr->Attribute, (ULONG*)Pac, 1);

        Parts_no++;
        pP_ptr++;
        pT_head += 14;
    } while (--Wparts_num);

    pP_ptr = pO_ptr;
    pO = pEm->pSin_parts_ptr + 11;
    pO->pTmd = pP_ptr->pTmd;
    pO->pTmd2 = pP_ptr->pTmd2;
    pO->pPacket = pP_ptr->pPacket;
    pO->pPacket2 = pP_ptr->pPacket2;

    Pl_weapon_init[pEm->Type & 0xFFF](pEm);
}

VOID Non_init(ENEMY_WORK* pEm)
{
    return;
}

VOID Plw02_init(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;    // part 0xB of the body, the part the weapon hangs from
    PARTS_W* pO;    // weapon part being initialized

    // pP_ptr is part 0xB of the body, the part the weapon hangs from; the weapon part (part 0x10,
    // part 0x14 for odd Id below 10, or part 0x11 for Id 14) and the pSuper/pOya_parts links derive from it
    pP_ptr = pEm->pSin_parts_ptr + 0xB;
    pO = pP_ptr + 5;
    if (((pEm->Id & 1) != 0) && (pEm->Id < 10))
    {
        pO = pP_ptr + 9;
    }
    if (pEm->Id == 14)
    {
        pO++;
    }
    pO->pSuper = (ULONG*)&pP_ptr->Workm;
    pO->Be_flg = 0;
    pO->pOya_parts = &pP_ptr->Be_flg;
    pO->Pos_x = 0;
    pO->Pos_y = 0x96;
    pO->Pos_z = 0;
    if ((pEm->Type & 0xFFF) == ITEM_02)
    {
        Pl_weapon_kyan[ITEM_02 - 1][0] |= 0x80;
        if ((pEm->Id == 8) || (pEm->Id == 10))
        {
            Pl_weapon_kyan[ITEM_02 - 1][0] = 3;
        }
    }
}

VOID Plw09_init(ENEMY_WORK *pEm)
{
    PARTS_W* pO;    // weapon part being initialized (from part 0x14, or 0x11 for Id 14)
    PARTS_W* pP_ptr;    // base of this enemy's parts array
    PARTS_W* pO2;   // parent part (0xB) the two weapon parts hang off

    pP_ptr = pEm->pSin_parts_ptr;
    pO2 = pP_ptr + 0xB;
    pO = pP_ptr + 0x14;
    if (pEm->Id == 14)
    {
        pO = pP_ptr + 0x11;
    }
    pO->Be_flg = 1;
    pO->pSuper = (ULONG*)&pO2->Workm;
    pO->Pos_x = 0x40;
    pO->Pos_y = 0x3C0;
    pO->pOya_parts = &pO2->Be_flg;
    pO->Pos_z = 0;
    pO->Timer3 = 0xFF;
    pO++;
    pO->Pos_x = 0x87;
    pO->Be_flg = 0;
    pO->pSuper = (ULONG*)&pO2->Workm;
    pO->pOya_parts = &pO2->Be_flg;
    pO->Pos_y = 0x1C3;
    pO->Pos_z = 0;
}

VOID Plw0c_init(ENEMY_WORK *pEm)
{
    PARTS_W* pP_ptr;    // base of this enemy's parts array
    MATRIX* pMat;       // part 0xB's Workm, pSuper of the first part of each pair
    PARTS_W* pO;        // first part of the pair being set up (pairs start at part 0x14, or 0x11 for Id 14)
    PARTS_W* pO2;       // parent part (0xB) of each pair's first part

    pP_ptr = pEm->pSin_parts_ptr;
    pO = pP_ptr + 0x14;
    pO2 = pP_ptr + 0xB;
    if (pEm->Id == 14)
    {
        pO = pP_ptr + 0x11;
    }
    pMat = &pP_ptr[0xB].Workm;
    pO->Be_flg = 0;
    pO->pSuper = (ULONG*)pMat;
    pO->pOya_parts = &pO2->Be_flg;
    pO->Pos_x = 200;
    pO->Pos_y = 0x390;
    pO->Pos_z = 0;
    *(UCHAR*)pO->Free = 0xFF;
    pO[1].Be_flg = 0;
    pO[1].pSuper = (ULONG*)&pO->Workm;
    pO[1].pOya_parts = &pO->Be_flg;
    pO[1].Pos_x = 0;
    pO[1].Pos_y = 0x1BB;
    pO[1].Pos_z = 0;
    pO += 2;
    pO->pSuper = (ULONG*)pMat;
    pO->pOya_parts = &pO2->Be_flg;
    pO->Pos_x = 200;
    pO->Pos_y = 0x390;
    pO->Pos_z = -200;
    *(UCHAR*)pO->Free = 0xFF;
    pO[1].pSuper = (ULONG*)&pO->Workm;
    pO[1].pOya_parts = &pO->Be_flg;
    pO[1].Pos_x = 0;
    pO[1].Pos_y = 0x1BB;
    pO[1].Pos_z = 0;
    pO += 2;
    pO->pSuper = (ULONG*)pMat;
    pO->pOya_parts = &pO2->Be_flg;
    pO->Pos_x = 200;
    pO->Pos_y = 0x390;
    pO->Pos_z = 200;
    *(UCHAR*)pO->Free = 0xFF;
    pO[1].pSuper = (ULONG*)&pO->Workm;
    pO[1].pOya_parts = &pO->Be_flg;
    pO[1].Pos_x = 0;
    pO[1].Pos_y = 0x1BB;
    pO[1].Pos_z = 0;
    pO += 2;
    pO->pSuper = (ULONG*)pMat;
    pO->pOya_parts = &pO2->Be_flg;
    pO->Pos_x = 200;
    pO->Pos_y = 0x390;
    pO->Pos_z = 0;
    *(UCHAR*)pO->Free = 0xFF;
    pO[1].pSuper = (ULONG*)&pO->Workm;
    pO[1].pOya_parts = &pO->Be_flg;
    pO[1].Pos_x = 0;
    pO[1].Pos_y = 0x1BB;
    pO[1].Pos_z = 0;
    pO += 2;
    pO->pSuper = (ULONG*)pMat;
    pO->pOya_parts = &pO2->Be_flg;
    pO->Pos_x = 200;
    pO->Pos_y = 0x390;
    pO->Pos_z = -200;
    *(UCHAR*)pO->Free = 0xFF;
    pO[1].pSuper = (ULONG*)&pO->Workm;
    pO[1].pOya_parts = &pO->Be_flg;
    pO[1].Pos_x = 0;
    pO[1].Pos_y = 0x1BB;
    pO[1].Pos_z = 0;
    pO += 2;
    pO->pSuper = (ULONG*)pMat;
    pO->pOya_parts = &pO2->Be_flg;
    pO->Pos_x = 200;
    pO->Pos_y = 0x390;
    pO->Pos_z = 200;
    *(UCHAR*)pO->Free = 0xFF;
    pO[1].pSuper = (ULONG*)&pO->Workm;
    pO[1].pOya_parts = &pO->Be_flg;
    pO[1].Pos_x = 0;
    pO[1].Pos_y = 0x1BB;
    pO[1].Pos_z = 0;
}

VOID Plw0f_init(ENEMY_WORK *pEm)
{
    PARTS_W* pP_ptr;    // part 0xB of the body, the part the weapon hangs from
    PARTS_W* pO;    // weapon part being initialized

    // pP_ptr is parts 11, the parent of the weapon part; the weapon part is parts 16 (pP_ptr + 5), parts 20
    // (pP_ptr + 9) for odd Id below 10, or parts 17 for Id 14
    pP_ptr = pEm->pSin_parts_ptr + 0xB;
    pO = pP_ptr + 5;
    if (((pEm->Id & 1) != 0) && (pEm->Id < 10))
    {
        pO = pP_ptr + 9;
    }
    if (pEm->Id == 14)
    {
        pO++;
    }
    pO->pSuper = (ULONG*)&pP_ptr->Workm;
    pO->Be_flg = 0;
    pO->pOya_parts = &pP_ptr->Be_flg;
    pO->Pos_x = 0;
    pO->Pos_y = 0x96;
    pO->Pos_z = 0;
    if ((pEm->Type & 0xFFF) == ITEM_16)
    {
        pO->Pos_y = 400;
        pO->Pos_x = -200;
    }
}

VOID Plw12_init(ENEMY_WORK *pEm)
{
    PARTS_W* pO;        // weapon part being initialized (part 0x10; 0x14 for odd Id below 10; 0x11 for Id 14)
    PARTS_W* pOya;      // parent part (0xB) the weapon part hangs off
    PARTS_W* pP_ptr;    // base of this enemy's parts array

    pP_ptr = pEm->pSin_parts_ptr;
    pO = pP_ptr + 0x10;
    *(MATRIX*)pO->M = GsIDMATRIX;
    pOya = pP_ptr + 0xB;
    if (((pEm->Id & 1) != 0) && (pEm->Id < 10))
    {
        pO = pP_ptr + 0x14;
        pP_ptr[0x14].Pos_x = -0xD6;
        pP_ptr[0x14].Pos_y = 0x188;
        pP_ptr[0x14].Pos_z = 0;
    }
    else if (pEm->Id == 14)
    {
        pO++;
        pO->Pos_x = -0xD6;
        pO->Pos_y = 0x188;
        pO->Pos_z = 0;
    }
    else
    {
        pO->Pos_x = -0xC5;
        pO->Pos_y = 0x18B;
        pO->Pos_z = -1;
    }
    pO->Be_flg = 1;
    pO->Timer0 = 0;
    pO->Timer1 = 0;
    pO->Timer2 = 0;
    pO->Timer3 = 0;
    pO->pSuper = (ULONG*)&pOya->Workm;
    pO->pOya_parts = &pOya->Be_flg;
    pO->Cdir_x = 0;
    pO->Cdir_y = 0;
    pO->Cdir_z = 0;
}

VOID Weapon_cls(ENEMY_WORK *pEm)
{
    pEm->Parts_num = pEm->Parts_num - (CHAR)(pEm->pSin_parts_ptr[0xB].pTmd[-1] >> 1);
}

VOID Init_W_Tool(VOID)
{
    return;
}

VOID W_Tool(VOID)
{
    return;
}

VOID init_Weapon_at(ENEMY_WORK *pEm, ATTACK_WEAPON_TBL *At_tbl_top)
{
    if (G.Enemy_num != 0)
    {
        pEm->Attw_seq_no = 0;
        pEm->Attw_timer = At_tbl_top->At_seq_top->Timer;
    }
}

ULONG Weapon_at_ck(ENEMY_WORK *pEm, ULONG W_no, ATTACK_WEAPON_TBL *At_tbl_top)
{
    register UINT Enemy_num;    // snapshot of G.Enemy_num; zero means skip the whole check
    register UINT seq_tbl;      // At_seq_top[].Tbl_no, then reused post-scan as a Damage_cnt temp
    register UINT hit_flg;      // this target's hit code: (part << 3) + box bit (1, 2 or 4); 0 = no hit
    UINT best_flg = 0;          // hit_flg of the closest target hit so far
    register ATTACK_WORK3* pAt_work;   // this attack sequence's hit-box/offset entry (At_work_top[seq_tbl])
    ENEMY_WORK** ppTgt;         // walking cursor over G.pEnemy, from slot 2 to G.ppEnemy_end
    register LONG ang_dif;      // direction from pEm to the best target minus its facing, used to pick the hit side
    register LONG dist_x;       // planar x distance from pEm to the current target
    register LONG dist_z;       // planar z distance from pEm to the current target
    ATTACK_WEAPON_EM* pAwe;         // current target's damage-table row
    ATTACK_WEAPON_EM* pBest_awe;    // closest hit target's damage-table row
    UINT best_dist = 0x7FFFFFFF;    // closest hit distance seen so far
    register UINT dist;             // current target's distance
    register UINT tbl_no;           // damage-table column: which attack box hit (0, 1 or 2)
    register ENEMY_WORK* pBest_em = NULL;  // closest hit target
    register ENEMY_WORK* pTgt;      // target currently being tested
    register UINT Hit_parts;    // part code of the latest part match on any target; the return value is this + 1
    UINT best_part;              // Hit_parts of the closest hit target
    register UINT mm_rng; // height-band size (ck_min - ck_max), computed before the range test
    LONG ck_min;                // Set_MinMax's *pMin: bottom (larger y) of the band
    LONG ck_max;                // Set_MinMax's *pMax: top (smaller y) of the band
    register LONG step;         // Set_MinMax's return: negative third of the band
    register UINT ck_idx;       // W_at_ck[][] row, 1 when the box's Ck bit 3 is set
    register UINT ck_off;       // W_at_ck[][] column base for the target's height within the band
    register UINT part_mask;    // target's hit-part bits
    register INT diff_y;        // target minus attacker height
    UINT at_w;      // target's Atd[0].At_w; a quarter widens the three boxes' Half_R_z for this check
    VECTOR* pNeck_pos;      // attacker's neck position
    VECTOR tgt_pt;          // target's line-of-sight test point
    VECTOR save_pos;        // target's x/z, restored after the Atd-based swap
    SHORT rz_delta;     // a quarter of at_w, added then subtracted around the hit-box test
    INT dl_tmp; // D_life_* update after the scan; kept apart from diff_y, which is referenced only inside the scan loop

    Enemy_num = G.Enemy_num;
    if (Enemy_num == 0)
    {
        return 0;
    }
    if (pEm->Attw_timer == 0)
    {
        pEm->Attw_seq_no++;
        pEm->Attw_timer = At_tbl_top->At_seq_top[pEm->Attw_seq_no].Timer;
    }
    seq_tbl = At_tbl_top->At_seq_top[pEm->Attw_seq_no].Tbl_no;
    if (seq_tbl == 0xFF)
    {
        pEm->Attw_timer -= 1;
        return 0;
    }
    if (seq_tbl == 0xFE)
    {
        pEm->Attw_seq_no = 0;
        pEm->Attw_timer = At_tbl_top->At_seq_top->Timer;
        seq_tbl = At_tbl_top->At_seq_top[pEm->Attw_seq_no].Tbl_no;
        if (seq_tbl == 0xFF)
        {
            return 0;
        }
    }
    if (pEm->Attw_timer == 0xFF)
    {
        return 0;
    }
    ppTgt = &G.pEnemy[2];
    pAt_work = &At_tbl_top->At_work_top[seq_tbl];
    pNeck_pos = (VECTOR*)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t;
    do
    {
        pTgt = *ppTgt;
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
        tgt_pt.vx = pTgt->Atd[0].X;
        tgt_pt.vy = pTgt->pSin_parts_ptr[pTgt->Neck_no].Workm.t[1];
        tgt_pt.vz = pTgt->Atd[0].Z;
        if (Sca_ck_line(pNeck_pos, &tgt_pt, 0x80, 1))
        {
            ppTgt++;
            continue;
        }
        hit_flg = 0;
        at_w = pTgt->Atd[0].At_w;
        rz_delta = (SHORT)((INT)at_w >> 2);
        pAt_work->Half0_R_z += rz_delta;
        pAt_work->Half1_R_z += rz_delta;
        pAt_work->Half2_R_z += rz_delta;
        pAt_work->R0_x += pTgt->Eff_at_r >> 2;
        save_pos.vx = pTgt->Pos_x;
        save_pos.vz = pTgt->Pos_z;
        pTgt->Pos_x = pTgt->Atd[0].X;
        pTgt->Pos_z = pTgt->Atd[0].Z;
        pTgt->Damage_flg &= DAMAGE_FLG_FIXED_CLEAR_MASK;
        diff_y = pTgt->Pos_y - pEm->Pos_y;
        pAwe = pEnemy_damage_tbl[pTgt->Id - 0x10];
        pAwe += W_no >> 0x10;
        part_mask = pTgt->Be_flg >> EM_BE_HIT_PART_SHIFT & (EM_BE_HIT_PART_MASK >> EM_BE_HIT_PART_SHIFT);
        if (part_mask)
        {
            if (pAt_work->Ck_kin)
            {
                step = Set_MinMax(pAwe, pAt_work->Ck_kin, &ck_max, &ck_min);
                mm_rng = ck_min - ck_max;
                if (diff_y - ck_max <= mm_rng)
                {
                    if (pAt_work->Ck_kin & 8)
                    {
                        ck_idx = 1;
                    }
                    else
                    {
                        ck_idx = 0;
                    }
                    ck_off = 6;
                    if (diff_y >= ck_min + step * 2)
                    {
                        ck_off = 3;
                    }
                    if (diff_y >= ck_min + step)
                    {
                        ck_off = 0;
                    }
                    if (Attack_r_ck0((MODEL_WORK*)&pEm->Attribute, (MODEL_WORK*)&pTgt->Attribute, (ATTACK_WORK*)&pAt_work->Off0_x))
                    {
                        if (W_at_ck[ck_idx][ck_off + 2] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 2] >> 1;
                            hit_flg = (Hit_parts << 3) + 1;
                        }
                        if (W_at_ck[ck_idx][ck_off + 1] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 1] >> 1;
                            hit_flg = (Hit_parts << 3) + 1;
                        }
                        if (W_at_ck[ck_idx][ck_off + 0] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 0] >> 1;
                            hit_flg = (Hit_parts << 3) + 1;
                        }
                    }
                }
            }
            if (pAt_work->Ck_tyu)
            {
                step = Set_MinMax(pAwe, pAt_work->Ck_tyu, &ck_max, &ck_min);
                mm_rng = ck_min - ck_max;
                if (diff_y - ck_max <= mm_rng)
                {
                    if (pAt_work->Ck_tyu & 8)
                    {
                        ck_idx = 1;
                    }
                    else
                    {
                        ck_idx = 0;
                    }
                    ck_off = 6;
                    if (diff_y >= ck_min + step * 2)
                    {
                        ck_off = 3;
                    }
                    if (diff_y >= ck_min + step)
                    {
                        ck_off = 0;
                    }
                    if (Attack_r_ck0((MODEL_WORK*)&pEm->Attribute, (MODEL_WORK*)&pTgt->Attribute, (ATTACK_WORK*)&pAt_work->Off1_x))
                    {
                        hit_flg = 0;
                        if (W_at_ck[ck_idx][ck_off + 2] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 2] >> 1;
                            hit_flg = (Hit_parts << 3) + 2;
                        }
                        if (W_at_ck[ck_idx][ck_off + 1] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 1] >> 1;
                            hit_flg = (Hit_parts << 3) + 2;
                        }
                        if (W_at_ck[ck_idx][ck_off + 0] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 0] >> 1;
                            hit_flg = (Hit_parts << 3) + 2;
                        }
                    }
                }
            }
            if (pAt_work->Ck_en)
            {
                step = Set_MinMax(pAwe, pAt_work->Ck_en, &ck_max, &ck_min);
                mm_rng = ck_min - ck_max;
                if (diff_y - ck_max <= mm_rng)
                {
                    if (pAt_work->Ck_en & 8)
                    {
                        ck_idx = 1;
                    }
                    else
                    {
                        ck_idx = 0;
                    }
                    ck_off = 6;
                    if (diff_y >= ck_min + step * 2)
                    {
                        ck_off = 3;
                    }
                    if (diff_y >= ck_min + step)
                    {
                        ck_off = 0;
                    }
                    if (Attack_r_ck0((MODEL_WORK*)&pEm->Attribute, (MODEL_WORK*)&pTgt->Attribute, (ATTACK_WORK*)&pAt_work->Off2_x))
                    {
                        hit_flg = 0;
                        if (W_at_ck[ck_idx][ck_off + 2] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 2] >> 1;
                            hit_flg = (Hit_parts << 3) + 4;
                        }
                        if (W_at_ck[ck_idx][ck_off + 1] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 1] >> 1;
                            hit_flg = (Hit_parts << 3) + 4;
                        }
                        if (W_at_ck[ck_idx][ck_off + 0] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 0] >> 1;
                            hit_flg = (Hit_parts << 3) + 4;
                        }
                    }
                }
            }
            pTgt->Damage_flg |= hit_flg;
            if (hit_flg)
            {
                dist_x = pEm->Pos_x - pTgt->Pos_x;
                dist_z = pEm->Pos_z - pTgt->Pos_z;
                dist = SquareRoot0(dist_x * dist_x + dist_z * dist_z);
                if (dist < best_dist)
                {
                    best_dist = dist;
                    pBest_em = pTgt;
                    best_flg = hit_flg;
                    pBest_awe = pAwe;
                    best_part = Hit_parts;
                }
            }
        }
        rz_delta = (SHORT)((INT)at_w >> 2);
        pAt_work->Half0_R_z -= rz_delta;
        pAt_work->Half1_R_z -= rz_delta;
        pAt_work->Half2_R_z -= rz_delta;
        pAt_work->R0_x -= pTgt->Eff_at_r >> 2;
        pTgt->Pos_x = save_pos.vx;
        pTgt->Pos_z = save_pos.vz;
        ppTgt++;
    } while (ppTgt != G.ppEnemy_end);
    pEm->Attw_timer -= 1;
    if (W_no & 0x8000)
    {
        return (ULONG)pBest_em;
    }
    if (!pBest_em)
    {
        return 0xFF;
    }
    if (best_flg & 2)
    {
        tbl_no = 1;
    }
    else
    {
        tbl_no = 0;
    }
    if (best_flg & 4)
    {
        tbl_no = 2;
    }
    if ((W_no >> 0x10) == ITEM_19 - 1)
    {
        if (!((Rnd() >> (Rnd() & 3)) & 0xF))
        {
            pBest_awe -= ITEM_19 - ITEM_05;
            W_no = (ITEM_06 - 1) << 16;
        }
        else
        {
            pBest_awe -= ITEM_19 - ITEM_02;
            W_no = (ITEM_03 - 1) << 16;
        }
    }
    pBest_em->Life -= (pBest_awe->Damage >> (tbl_no * 10)) & 0x3FF;
    pBest_em->Tmp_routine = *(ULONG*)&pBest_em->Routine_0;
    *(ULONG*)&pBest_em->Routine_0 = 0x2; // Routine_0 2, Routine_1 0, Routine_2 0, Routine_3 0
    if (pBest_em->Life < 0)
    {
        *(ULONG*)&pBest_em->Routine_0 = 0x3; // Routine_0 3, Routine_1 0, Routine_2 0, Routine_3 0
    }
    // part damage: the D_life of the hit part is reduced and held at -1 once negative. each
    // subtraction-and-clamp tests the sign of the low byte through dl_tmp * 0x1000000 < 0, and the
    // (UINT)(UCHAR) casts widen the field to unsigned before each subtraction.
    if ((best_part == 0) && (dl_tmp = (UINT)(UCHAR)pBest_em->D_life_d - (pBest_awe->SubDamage >> tbl_no * 3 & 7), pBest_em->D_life_d = (CHAR)dl_tmp, dl_tmp * 0x1000000 < 0))
    {
        pBest_em->D_life_d = -1;
    }
    if ((best_part == 1) && (dl_tmp = (UINT)(UCHAR)pBest_em->D_life_c - (pBest_awe->SubDamage >> tbl_no * 3 & 7), pBest_em->D_life_c = (CHAR)dl_tmp, dl_tmp * 0x1000000 < 0))
    {
        pBest_em->D_life_c = -1;
    }
    if ((best_part == 2) && (dl_tmp = (UINT)(UCHAR)pBest_em->D_life_u - (pBest_awe->SubDamage >> tbl_no * 3 & 7), pBest_em->D_life_u = (CHAR)dl_tmp, dl_tmp * 0x1000000 < 0))
    {
        pBest_em->D_life_u = -1;
    }
    ang_dif = Direction_ck(pEm->Pos_x, pEm->Pos_z, pBest_em->Pos_x, pBest_em->Pos_z);
    ang_dif -= pBest_em->Cdir_y;
    if (((ang_dif + 0x400) & 0xFFF) < 0x800)
    {
        pBest_em->Damage_flg |= DAMAGE_FLG_HIT_FRONT;
    }
    if (((ang_dif + 0x600) & 0xFFF) < 0x400)
    {
        pBest_em->Damage_flg |= DAMAGE_FLG_HIT_LEFT;
    }
    if (((ang_dif - 0x200) & 0xFFF) < 0x400)
    {
        pBest_em->Damage_flg |= DAMAGE_FLG_HIT_RIGHT;
    }
    pBest_em->Damage_no = tbl_no * 3 + best_part;
    pBest_em->Routine_1 = (W_no >> 0x10) + 1;
    pBest_em->Damage_cnt &= 0x80;
    seq_tbl = pBest_em->Damage_cnt | ((pBest_awe->SubDamage >> (tbl_no * 7 + 9)) & 0x7F); // seq_tbl, dead after the scan, is reused as the temp
    pBest_em->Damage_cnt = seq_tbl;
    return Hit_parts + 1;
}

LONG Set_MinMax(ATTACK_WEAPON_EM* pAwe, UCHAR Ck_flg, LONG* pMax, LONG* pMin)
{
    register ULONG Mode_no;     // bit index of Ck_flg's lowest set bit; selects the height band
    register LONG Sa;           // (top - bottom) / 3 of the base band (negative); also the per-band step

    Mode_no = 0;
    while (!(Ck_flg & 1))
    {
        Ck_flg >>= 1;
        Mode_no++;
    }

    switch (Mode_no)
    {
    case 0:
        Sa = (pAwe->Ge_ue - pAwe->Ge_ge) / 3;
        *pMax = pAwe->Ge_ue - Sa * 2;
        *pMin = pAwe->Ge_ge - Sa * 2;
        break;

    case 1:
        Sa = (pAwe->Ge_ue - pAwe->Ge_ge) / 3;
        *pMax = pAwe->Ge_ue - Sa;
        *pMin = pAwe->Ge_ge - Sa;
        break;

    case 2:
        Sa = (pAwe->Ge_ue - pAwe->Ge_ge) / 3;
        *pMax = pAwe->Ge_ue;
        *pMin = pAwe->Ge_ge;
        break;

    case 3:
        Sa = (pAwe->Tyu_ue - pAwe->Tyu_ge) / 3;
        *pMax = pAwe->Tyu_ue;
        *pMin = pAwe->Tyu_ge;
        break;

    case 4:
        Sa = (pAwe->Jyo_ue - pAwe->Jyo_ge) / 3;
        *pMax = pAwe->Jyo_ue;
        *pMin = pAwe->Jyo_ge;
        break;

    case 5:
        Sa = (pAwe->Jyo_ue - pAwe->Jyo_ge) / 3;
        *pMax = pAwe->Jyo_ue + Sa;
        *pMin = pAwe->Jyo_ge + Sa;
        break;

    case 6:
        Sa = (pAwe->Jyo_ue - pAwe->Jyo_ge) / 3;
        *pMax = pAwe->Jyo_ue + Sa * 2;
        *pMin = pAwe->Jyo_ge + Sa * 2;
        break;
    }

    return Sa;
}

ULONG Attack_r_ck0(MODEL_WORK* pOm, MODEL_WORK* pPm, ATTACK_WORK* pAt)
{
    SVECTOR Tsvm;       // scratch input vector for ApplyMatrixSV
    SVECTOR Tsvck0;     // hit-box corner offset along its R_x axis, rotated into world space
    SVECTOR Tsvck1;     // hit-box corner offset along its Half_R_z*2 axis, rotated into world space
    SVECTOR Tsvp0;      // box base corner (quarter scale), then the target's position minus that corner
    SVECTOR Tsvp1;      // corner at the end of the R_x edge, then the target minus it
    SVECTOR Tsvp2;      // corner at the end of the Z edge, then the target minus it
    MATRIX Tm1;         // scratch: attack offset transform, then the edge matrix for the dot-product test
    MATRIX Tm2;         // scratch: composed offset transform, then the target-minus-corner matrix

    *(LONG*)&Tm1.m[0][0] = 0x1000;
    *(LONG*)&Tm1.m[0][2] = 0;
    *(LONG*)&Tm1.m[1][1] = 0x1000;
    *(LONG*)&Tm1.m[2][0] = 0;
    *(LONG*)&Tm1.m[2][2] = 0x1000;
    Tm1.t[0] = pAt->Off_x;
    Tm1.t[1] = 0;
    Tm1.t[2] = -pAt->Off_z - pAt->Half_R_z * 4;
    CompM((MATRIX*)pOm->M, &Tm1, &Tm2);
    Tsvp0.vx = Tm2.t[0] >> 2;
    Tsvp0.vy = 0;
    Tsvp0.vz = Tm2.t[2] >> 2;

    *(LONG*)&Tsvm.vx = pAt->R_x;
    *(LONG*)&Tsvm.vz = 0;
    ApplyMatrixSV((MATRIX*)pOm->M, &Tsvm, &Tsvck0);

    *(LONG*)&Tsvm.vx = 0;
    *(LONG*)&Tsvm.vz = pAt->Half_R_z * 2;
    ApplyMatrixSV((MATRIX*)pOm->M, &Tsvm, &Tsvck1);

    *(LONG*)&Tsvp1.vx = Tsvp0.vx + Tsvck0.vx;
    Tsvp1.vz = Tsvp0.vz + Tsvck0.vz;

    *(LONG*)&Tsvp2.vx = Tsvp0.vx + Tsvck1.vx;
    Tsvp2.vz = Tsvp0.vz + Tsvck1.vz;

    *(LONG*)&Tsvp0.vx = (pPm->Pos_x >> 2) - Tsvp0.vx;
    Tsvp0.vz = (pPm->Pos_z >> 2) - Tsvp0.vz;
    *(LONG*)&Tsvp1.vx = (pPm->Pos_x >> 2) - Tsvp1.vx;
    Tsvp1.vz = (pPm->Pos_z >> 2) - Tsvp1.vz;
    *(LONG*)&Tsvp2.vx = (pPm->Pos_x >> 2) - Tsvp2.vx;
    Tsvp2.vz = (pPm->Pos_z >> 2) - Tsvp2.vz;

    *(LONG*)&Tm1.m[0][0] = Tsvck0.vx;
    Tm1.m[0][2] = Tsvck0.vz;
    Tm1.m[1][0] = Tsvck1.vx;
    *(LONG*)&Tm1.m[1][1] = Tsvck1.vz << 16;

    Tm2.m[0][0] = Tsvp0.vx;
    Tm2.m[0][1] = Tsvp1.vx;
    *(LONG*)&Tm2.m[0][2] = Tsvp2.vx;
    *(LONG*)&Tm2.m[1][1] = 0;
    Tm2.m[2][0] = Tsvp0.vz;
    Tm2.m[2][1] = Tsvp1.vz;
    Tm2.m[2][2] = Tsvp2.vz;
    MulMatrix0(&Tm1, &Tm2, &Tm1);

    if ((Tm1.m[0][0] & 0x8000) != (Tm1.m[0][1] & 0x8000) && (Tm1.m[1][0] & 0x8000) != (Tm1.m[1][2] & 0x8000))
    {
        return 1;
    }
    return 0;
}

ULONG Attack_r_ck1(VECTOR* pH, SHORT Cdir_y, VECTOR* pT, ATTACK_WORK* pAt)
{
    SVECTOR Tsvm;       // scratch input vector for ApplyMatrixSV
    SVECTOR Tsvck0;     // hit-box corner offset along its R_x axis, rotated into world space
    SVECTOR Tsvck1;     // hit-box corner offset along its Half_R_z*2 axis, rotated into world space
    SVECTOR Tsvp0;      // box base corner (quarter scale), then pT minus that corner
    SVECTOR Tsvp1;      // corner at the end of the R_x edge, then pT minus it
    SVECTOR Tsvp2;      // corner at the end of the Z edge, then pT minus it
    MATRIX Tm1;         // scratch: attack offset transform, then the edge matrix for the dot-product test
    MATRIX Tm2;         // scratch: composed offset transform, then the target-minus-corner matrix
    MATRIX M;           // attacker-facing rotation (from Cdir_y), positioned at pH
    SVECTOR Sv;         // Euler angle (0, Cdir_y, 0) fed to RotMatrix to build M

    *(LONG*)&Tm1.m[0][0] = 0x1000;
    *(LONG*)&Tm1.m[0][2] = 0;
    *(LONG*)&Tm1.m[1][1] = 0x1000;
    *(LONG*)&Tm1.m[2][0] = 0;
    *(LONG*)&Tm1.m[2][2] = 0x1000;
    Tm1.t[0] = pAt->Off_x;
    Tm1.t[1] = 0;
    Tm1.t[2] = -pAt->Off_z - pAt->Half_R_z * 4;
    Sv.vx = 0;
    Sv.vy = Cdir_y;
    Sv.vz = 0;
    RotMatrix(&Sv, &M);
    M.t[0] = pH->vx;
    M.t[1] = 0;
    M.t[2] = pH->vz;
    CompM(&M, &Tm1, &Tm2);
    Tsvp0.vx = Tm2.t[0] >> 2;
    Tsvp0.vy = 0;
    Tsvp0.vz = Tm2.t[2] >> 2;

    *(LONG*)&Tsvm.vx = pAt->R_x;
    *(LONG*)&Tsvm.vz = 0;
    ApplyMatrixSV(&M, &Tsvm, &Tsvck0);

    *(LONG*)&Tsvm.vx = 0;
    *(LONG*)&Tsvm.vz = pAt->Half_R_z * 2;
    ApplyMatrixSV(&M, &Tsvm, &Tsvck1);

    *(LONG*)&Tsvp1.vx = Tsvp0.vx + Tsvck0.vx;
    Tsvp1.vz = Tsvp0.vz + Tsvck0.vz;

    *(LONG*)&Tsvp2.vx = Tsvp0.vx + Tsvck1.vx;
    Tsvp2.vz = Tsvp0.vz + Tsvck1.vz;

    *(LONG*)&Tsvp0.vx = (pT->vx >> 2) - Tsvp0.vx;
    Tsvp0.vz = (pT->vz >> 2) - Tsvp0.vz;
    *(LONG*)&Tsvp1.vx = (pT->vx >> 2) - Tsvp1.vx;
    Tsvp1.vz = (pT->vz >> 2) - Tsvp1.vz;
    *(LONG*)&Tsvp2.vx = (pT->vx >> 2) - Tsvp2.vx;
    Tsvp2.vz = (pT->vz >> 2) - Tsvp2.vz;

    *(LONG*)&Tm1.m[0][0] = Tsvck0.vx;
    Tm1.m[0][2] = Tsvck0.vz;
    Tm1.m[1][0] = Tsvck1.vx;
    *(LONG*)&Tm1.m[1][1] = Tsvck1.vz << 16;

    Tm2.m[0][0] = Tsvp0.vx;
    Tm2.m[0][1] = Tsvp1.vx;
    *(LONG*)&Tm2.m[0][2] = Tsvp2.vx;
    *(LONG*)&Tm2.m[1][1] = 0;
    Tm2.m[2][0] = Tsvp0.vz;
    Tm2.m[2][1] = Tsvp1.vz;
    Tm2.m[2][2] = Tsvp2.vz;
    MulMatrix0(&Tm1, &Tm2, &Tm1);

    if ((Tm1.m[0][0] & 0x8000) != (Tm1.m[0][1] & 0x8000) && (Tm1.m[1][0] & 0x8000) != (Tm1.m[1][2] & 0x8000))
    {
        return 1;
    }
    return 0;
}

ULONG Em_ck(ENEMY_WORK *pEm, ULONG LL)
{
    INT dx;    // X distance to the target
    INT dz;    // Z distance to the target
    UINT dist;    // ground distance to the target
    ULONG ret;    // Sca_ck_line result (0 = clear line to the target)
    ENEMY_WORK* pTgt;    // target being tested
    ENEMY_WORK** ppTgt;
    UINT min_dist;    // closest ordinary target distance
    UINT min_dist_sp;    // closest distance among targets with Type bit 0x2000
    ENEMY_WORK* pNear_sp;    // closest target with Type bit 0x2000
    ENEMY_WORK* pNear;    // closest ordinary target
    VECTOR tgt_pt;    // target neck position for the line-of-sight test
    tagGLOBAL* pG = &G;    // local alias for the global G state

    min_dist = 0x7FFFFFFF;
    pNear = NULL;
    min_dist_sp = 0x7FFFFFFF;
    pNear_sp = NULL;
    if (G.Enemy_num == 0)
    {
        goto self_set;
    }
    {
        ppTgt = pG->pEnemy + 2;
        if (LL != 0)
        {
            min_dist = LL;
        }
        do
        {
            pTgt = *ppTgt;
            if (((pTgt->Be_flg & EM_BE_ENABLED) == 0) || ((pTgt->Type & (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG)) != 0))
            {
                ppTgt++;
                continue;
            }
            dx = pEm->Pos_x - pTgt->Pos_x;
            dz = pEm->Pos_z - pTgt->Pos_z;
            dist = SquareRoot0(dx * dx + dz * dz);
            tgt_pt.vx = pTgt->Atd[0].X;
            tgt_pt.vy = pTgt->pSin_parts_ptr[pTgt->Neck_no].Workm.t[1];
            tgt_pt.vz = pTgt->Atd[0].Z;
            if ((pTgt->Life < 0) || (ret = Sca_ck_line((VECTOR*)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t, &tgt_pt, 0x80, 1), ret != 0))
            {
                ppTgt++;
                continue;
            }
            if ((pTgt->Type & 0x2000) == 0)
            {
                if (dist < min_dist)
                {
                    min_dist = dist;
                    pNear = pTgt;
                }
            }
            else if (dist < min_dist_sp)
            {
                min_dist_sp = dist;
                pNear_sp = pTgt;
            }
            ppTgt++;
        } while (ppTgt != pG->ppEnemy_end);
        if (pNear != NULL)
        {
            pEm->pEnemy_ptr = (ULONG*)pNear;
            return 1;
        }
        if (pNear_sp == NULL)
        {
self_set:
            pEm->pEnemy_ptr = (ULONG*)pEm;
            return 0;
        }
        pEm->pEnemy_ptr = (ULONG*)pNear_sp;
        return 1;
    }
}

VOID Hand_ck(ENEMY_WORK *pEm, LONG Ck_pos_y, SHORT Type)
{
    INT Base_pos_y;    // hand height: Ghand_len entry plus the work's Y, then scaled by Parts0_pos_y

    pEm->Be_flg &= ~EM_BE_AIM_MASK;
    Base_pos_y = (INT)Ghand_len[Type - 1][(SCHAR)Mw_ck[pEm->Id] + 2] + pEm->Pos_y;
    if ((Type == ITEM_13) && (pEm->Id == 0xE))
    {
        Base_pos_y = (INT)Ghand_len[ITEM_13 - 1][2] + pEm->Pos_y;
    }
    Base_pos_y *= pEm->Parts0_pos_y;
    Base_pos_y >>= 12;
    if (Ck_pos_y < Base_pos_y + Ghand_len[Type - 1][0])
    {
        pEm->Be_flg |= EM_BE_AIM_UP;
    }
    else if (Base_pos_y + Ghand_len[Type - 1][1] < Ck_pos_y)
    {
        pEm->Be_flg |= EM_BE_AIM_DOWN;
    }
    else
    {
        pEm->Be_flg |= EM_BE_AIM_LEVEL;
    }
}

VOID Mag_set(ENEMY_WORK *pEm)
{
    SCHAR spd_y;      // ejected magazine's vertical speed, from Pl_mag[Type].V_y
    UCHAR mag_flg;          // Pl_mag[Type].Flg bounce/placement flags, stored into Timer3
    register ULONG Type;    // weapon number, then decremented to a Pl_mag[]/Pl_wep_mag_type[] row index
    PARTS_W* pP_ptr;        // magazine part being set up
    PARTS_W* pP_base;       // base of this enemy's parts array (for part 0xB's Workm)
    MATRIX Tm;              // rotation matrix built from the magazine's ejection direction
    SVECTOR Ts;             // scratch: ejection Euler angle, then ejection speed vector
    SVECTOR Ts0;            // resulting ejection velocity (x/z) after rotation

    Type = pEm->Type & 0xFFF;
    if (!Type) return;
    Type = Pl_wep_mag_type[Type - 1];
    if (!Type) return;

    Type--;
    pP_ptr = pEm->pSin_parts_ptr + Pl_mag[Type].Parts_no;
    if (((pEm->Id & 1) != 0) && (pEm->Id < 10))
    {
        pP_ptr += 4;
    }
    if ((pEm->Id == 14) || (pEm->Id == 65))
    {
        pP_ptr++;
    }
    pP_base = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg |= 0x41;
    spd_y = Pl_mag[Type].V_y;
    pP_ptr->Timer1 = 1;
    pP_ptr->Timer2 = 0;
    pP_ptr->Timer0 = (SHORT)spd_y;
    mag_flg = Pl_mag[Type].Flg;
    pP_ptr->Cdir_x = 0;
    pP_ptr->Cdir_y = 0;
    pP_ptr->Cdir_z = 0;
    pP_ptr->Timer3 = (USHORT)mag_flg;
    RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);
    CompM(&pP_base[0xB].Workm, (MATRIX*)pP_ptr->M, &pP_ptr->Workm);
    pP_ptr->Old_x = pEm->Ground;
    Ts.vx = 0;
    Ts.vy = Pl_mag[Type].Dir + pEm->Cdir_y;
    Ts.vz = 0;
    RotMatrix(&Ts, &Tm);
    Ts.vx = Pl_mag[Type].V_xz;
    Ts.vy = 0;
    ApplyMatrixSV(&Tm, &Ts, &Ts0);
    pP_ptr->Old_y = Ts0.vx;
    pP_ptr->Old_z = Ts0.vz;
}

VOID Mag_down(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;    // magazine part being animated
    register ULONG Type;    // weapon number, then its Pl_wep_mag_type entry, then the Pl_mag row index

    // Type & 0xFFF is the weapon number; Pl_wep_mag_type is indexed by it minus one
    Type = pEm->Type & 0xFFF;
    if (!Type)
    {
        return;
    }
    Type = Pl_wep_mag_type[Type - 1];
    if (Type)
    {
        Type--;
        pP_ptr = pEm->pSin_parts_ptr + Pl_mag[Type].Parts_no;

        // odd Id below 10 uses the part four entries on; Id 14 and 65 use the next entry
        if ((pEm->Id & 1) && pEm->Id < 10)
        {
            pP_ptr += 4;
        }
        if (pEm->Id == 14 || pEm->Id == 65)
        {
            pP_ptr++;
        }

        // Be_flg bit 0 (0x1) gates this update; the bounce below clears it once Timer1 has run out
        if (pP_ptr->Be_flg & 1)
        {
            pP_ptr->Timer0 += 20;
            pP_ptr->Workm.t[1] += pP_ptr->Timer0;
            if (pP_ptr->Old_x < pP_ptr->Workm.t[1])
            {
                // Timer1 is the number of bounces left
                if (pP_ptr->Timer1 != 0)
                {
                    pP_ptr->Workm.t[1] = pP_ptr->Old_x;
                    pP_ptr->Timer1--;
                    pP_ptr->Timer0 /= -2;
                    // Timer3 bit 1 (0x2) enables a coin flip, Rnd() & 1, that negates Old_y and Old_z
                    if ((pP_ptr->Timer3 & 2) && (Rnd() & 1))
                    {
                        pP_ptr->Old_y *= -1;
                        pP_ptr->Old_z *= -1;
                    }
                    Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x0E, SE_3D), (VECTOR*)&pP_ptr->Workm.t[0]);
                }
                else
                {
                    pP_ptr->Be_flg &= ~1;
                }
            }

            // tumble and drift: before the bounce only when Timer3 bit 0 (0x1) is set, after it always
            if (pP_ptr->Timer1 != 0 && (pP_ptr->Timer3 & 1))
            {
                pP_ptr->Cdir_x = 0x100;
                RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);
                MulMatrix2((MATRIX*)pP_ptr->M, &pP_ptr->Workm);
                pP_ptr->Workm.t[0] += pP_ptr->Old_y;
                pP_ptr->Workm.t[2] += pP_ptr->Old_z;
            }
            if (pP_ptr->Timer1 == 0)
            {
                pP_ptr->Cdir_x = 0x100;
                RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);
                MulMatrix2((MATRIX*)pP_ptr->M, &pP_ptr->Workm);
                pP_ptr->Workm.t[0] += pP_ptr->Old_y;
                pP_ptr->Workm.t[2] += pP_ptr->Old_z;
            }
        }
    }
}

VOID G_rot_st(ENEMY_WORK *pEm)
{
    PARTS_W* pP_ptr;    // rotating weapon part (0x14, or 0x11 for Id 14)

    pP_ptr = pEm->pSin_parts_ptr + 0x14;
    if (pEm->Id == 14)
    {
        pP_ptr = pEm->pSin_parts_ptr + 0x11;
    }
    pP_ptr->Timer0 = 0;
    pP_ptr->Timer2 = 0;
    pP_ptr->Timer3 = 0;
}

VOID G_rot(ENEMY_WORK *pEm)
{
    USHORT rot_z;       // this frame's part angle, from G_rot_data_z[Timer2]; 0x8000 ends the rotation
    PARTS_W* pP_ptr;    // rotating weapon part (0x14, or 0x11 for Id 14)

    if ((pEm->Type & 0xFFF) >= ITEM_09 && (pEm->Type & 0xFFF) <= ITEM_11)
    {
        pP_ptr = pEm->pSin_parts_ptr + 0x14;
        if (pEm->Id == 14)
        {
            pP_ptr = pEm->pSin_parts_ptr + 0x11;
        }
        if (pP_ptr->Timer3 != 0xFF)
        {
            rot_z = G_rot_data_z[(SCHAR)pP_ptr->Timer2];
            pP_ptr->Cdir_z = rot_z;
            if (rot_z == 0x8000)
            {
                pP_ptr->Cdir_z = 0;
                pP_ptr->Timer3 = 0xFF;
            }
            else
            {
                pP_ptr->Timer2++;
                RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);
            }
        }
    }
}

VOID Gat_lp_st(ENEMY_WORK *pEm)
{
    PARTS_W* pP_ptr;    // gatling part (0x10; 0x14 for odd Id below 10; 0x11 for Id 14)

    pP_ptr = pEm->pSin_parts_ptr + 0x10;
    if (((pEm->Id & 1) != 0) && (pEm->Id < 10))
    {
        pP_ptr = pEm->pSin_parts_ptr + 0x14;
    }
    if (pEm->Id == 14)
    {
        pP_ptr++;
    }
    pP_ptr->Timer2 = 1;
}

VOID Gat_rot(ENEMY_WORK *pEm)
{
    USHORT dec_timer;    // Timer3 after the 8-step slow-down
    SHORT inc_timer;    // Timer3 after the 0x20-step spin-up
    PARTS_W* pP_ptr;    // gatling part; Timer2 = spin-up request, Timer3 = spin speed

    if ((pEm->Type & 0xFFF) == ITEM_18)
    {
        pP_ptr = pEm->pSin_parts_ptr + 0x10;
        if (((pEm->Id & 1) != 0) && (pEm->Id < 10))
        {
            pP_ptr = pEm->pSin_parts_ptr + 0x14;
        }
        if (pEm->Id == 14)
        {
            pP_ptr++;
        }
        if ((SCHAR)pP_ptr->Timer2 == 0)
        {
            dec_timer = pP_ptr->Timer3 - 8;
            pP_ptr->Timer3 = dec_timer;
            if ((INT)((UINT)dec_timer << 0x10) < 0)
            {
                pP_ptr->Timer3 = 0;
            }
        }
        else
        {
            inc_timer = pP_ptr->Timer3 + 0x20;
            pP_ptr->Timer3 = inc_timer;
            if (0x200 < inc_timer)
            {
                pP_ptr->Timer3 = 0x200;
            }
        }
        pP_ptr->Cdir_y += pP_ptr->Timer3;
        RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);
        pP_ptr->Timer2 = 0;
    }
}

VOID Pl_water(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;        // this work's root part (part 0), whose x/z place the effects
    SVECTOR Sv;             // ripple spawn position, in world space
    MATRIX* pId_mtx;        // identity orientation passed to each Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &pP_ptr->Workm);
    Sv.vx = (SHORT)pP_ptr->Workm.t[0];
    Sv.vy = pEm->Water;
    Sv.vz = (SHORT)pP_ptr->Workm.t[2];
    pId_mtx = (MATRIX*)&GsIDMATRIX;
    Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), Rnd() * 4 + 0x818U), (SHORT)((UINT)(USHORT)pEm->Cdir_y - Rnd() * 4), pId_mtx, &Sv);
    // Calls 2 to 4 subtract (Rnd() * 4 - offset) from Cdir_y. The offset stays on the Rnd term; added to Cdir_y first, the compiler orders the instructions differently.
    Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), Rnd() * 4 + 0x818U), (SHORT)((UINT)(USHORT)pEm->Cdir_y - (Rnd() * 4 - 0x400)), pId_mtx, &Sv);
    Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), Rnd() * 4 + 0xC00U), (SHORT)((UINT)(USHORT)pEm->Cdir_y - (Rnd() * 4 - 0x800)), pId_mtx, &Sv);
    Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), Rnd() * 4 + 0xC00U), (SHORT)((UINT)(USHORT)pEm->Cdir_y - (Rnd() * 4 - 0xC00)), pId_mtx, &Sv);
}

VOID pl_mv05_pad(ENEMY_WORK *pEm, ULONG Key, ULONG Key_trg)
{
    return;
}

VOID pl_mv05_w0(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    pl_mv05_w0_tbl[pEm->Routine_2](pEm, Kan, Seq, Key);
}

VOID pl_mv05_w0_t2(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    ULONG rnd_r;        // random value fed into the Esp_call splash-effect id
    ULONG ck_ret;       // Joint_move / Pos_em_at_ck return code, reused across both calls
    ULONG hit_no;       // Pos_em_at_ck W_no: weapon 1 with height-based Damage_no, plus bit 0x40000 when aiming down
    LONG dir_off;       // random heading offset for the Id 13 effect
    UINT be_masked;     // Be_flg with the EM_BE_AIM_MASK field cleared, before OR-ing the Status_flg aim bits back in
    SHORT (*m0)[3];     // this enemy's world rotation matrix (pEm->M)
    PARTS_W* pP_ptr;    // this enemy's parts array
    USHORT mv_tbl[5] =    // motion number per aim state
    {
        0,    // 0 //
        14,    // 1 //
        10,    // 2 //
        0,    // 3 //
        12    // 4 //
    };
    MATRIX mtx_acc;     // world matrix chained through parts 0, 9, 10 and 11; its translation is the attack point
    SVECTOR spd_vec;    // movement/ejection velocity vector, reused for several effects
    ATTACK_WORK atk_wk = { -200, 0, 250, 125 };    // attack box passed to Pos_em_at_ck

    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, ((SHORT*)mv_tbl)[(UINT)(pEm->Status_flg >> STATUS_FLG_AIM_SHIFT)], 0, 7);
        pl_mv05_t2_init[(pEm->Type & 0xFFF) - 1](pEm);
        pEm->Timer3 = 0;
        pEm->Timer2 = 0;
        pEm->Timer1 = 0;
        be_masked = pEm->Be_flg & ~EM_BE_AIM_MASK;
        pEm->Be_flg = be_masked;
        pEm->Be_flg = be_masked | (pEm->Status_flg & STATUS_FLG_AIM_MASK) << (EM_BE_AIM_SHIFT - STATUS_FLG_AIM_SHIFT);
    }
    if (((Key & KEY_AIM) == 0) && ((Pl_weapon_kyan[(pEm->Type & 0xFFF) - 1][2] & 0x7F) < pEm->Move_cnt))
    {
        *(USHORT*)&pEm->Routine_2 = 0x0001; // Routine_2 1, Routine_3 0
    }
    else
    {
        ck_ret = Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        if (ck_ret != 0)
        {
            *(USHORT*)&pEm->Routine_2 = 0x0001; // Routine_2 1, Routine_3 0
        }
        if (((Key & KEY_AIM) == 0) && (0x14 < pEm->Move_cnt))
        {
            *(USHORT*)&pEm->Routine_2 = 0x0001; // Routine_2 1, Routine_3 0
            *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
            pEm->Spd_z = 0;
        }
        else
        {
            m0 = pEm->M;
            pP_ptr = pEm->pSin_parts_ptr;
            RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)m0);
            spd_vec.vx = 0;
            spd_vec.vz = 300 - (pEm->Move_cnt - 5) * 15;
            spd_vec.vy = 0;
            ApplyMatrixSV((MATRIX*)m0, &spd_vec, &spd_vec);
            CompM((MATRIX*)m0,   (MATRIX*)pP_ptr->M,       (MATRIX*)&mtx_acc);
            CompM((MATRIX*)&mtx_acc, (MATRIX*)pP_ptr[9].M,  (MATRIX*)&mtx_acc);
            CompM((MATRIX*)&mtx_acc, (MATRIX*)pP_ptr[10].M, (MATRIX*)&mtx_acc);
            CompM((MATRIX*)&mtx_acc, (MATRIX*)pP_ptr[0xB].M,(MATRIX*)&mtx_acc);
            if (pEm->Water != 0)
            {
                if (((pEm->Water < pEm->Ground) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0))
                {
                    Pl_water(pEm);
                }
                if (pEm->Water < mtx_acc.t[1])
                {
                    rnd_r = Rnd();
                    Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), ((UINT)rnd_r) * 4 + 0x60CU), pEm->Cdir_y, (MATRIX*)&mtx_acc, NULL);
                    if ((SCHAR)pEm->Timer2 == 0)
                    {
                        pEm->Timer2 = 1;
                        Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x07, SE_3D), (VECTOR*)&pEm->Pos_x);
                    }
                }
            }
            ck_ret = 0;
            if (pEm->Move_cnt >= 7 && pEm->Move_cnt <= 11)
            {
                mtx_acc.t[1] += 200;
                hit_no = 0x20000 | ITEM_01;
                if ((pEm->Status_flg & STATUS_FLG_AIM_DOWN) != 0)
                {
                    hit_no = 0x60000 | ITEM_01;
                }
                ck_ret = Pos_em_at_ck((VECTOR*)mtx_acc.t, pEm->Cdir_y, &atk_wk, hit_no);
                if (ck_ret != 0)
                {
                    *(UINT*)&pEm->Sce_free2 = ck_ret;
                }
                mtx_acc.t[1] = mtx_acc.t[1] + -200;
            }
            mtx_acc.t[0] = mtx_acc.t[0] + (INT)spd_vec.vx;
            mtx_acc.t[2] += spd_vec.vz;
            Sca_get_ground((VECTOR*)mtx_acc.t, 10, 0x2080, 0);
            if (pEm->Move_cnt >= 7 && pEm->Move_cnt <= 12 && (Ground_in_flg != 0))
            {
                *(USHORT*)&pEm->Routine_2 = 0x0006; // Routine_2 6, Routine_3 0
                SET_MOVE(pEm, 16, 0, 3);
                Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
                Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x00, SE_3D), (VECTOR*)&pEm->Pos_x);
                Pad_vib_set0(6, 0);
                Pad_vib_set1(3, 200, 0);
            }
            else
            {
                if ((ck_ret != 0) && (ck_ret != 0xFF))
                {
                    Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x06, SE_3D), (VECTOR*)&pEm->Pos_x);
                    pEm->Timer3 = 2;
                    Pad_vib_set1(8, 0xA0, 0);
                }
                if ((pEm->Timer3 != 0) && ((**(UINT**)&pP_ptr->Free[2] & 0x10000) == 0))
                {
                    PARTS_W* pParts_b;    // this enemy's parts array

                    pParts_b = pEm->pSin_parts_ptr;
                    spd_vec.vx = 200;
                    spd_vec.vy = 200;
                    spd_vec.vz = 0;
                    Esp_call(ESP_BIT(0x00, (**(UINT**)&pEm->Sce_free2 >> EM_BE_EFF_CLUT_SHIFT) & ESP_TYPE(0, 3), 0xF38), pEm->Cdir_y, &pParts_b[0xB].Workm, (SVECTOR*)&spd_vec);
                    pEm->Timer3 = pEm->Timer3 - 1;
                }
                if ((pEm->Id == 13) && ((pEm->Move_cnt & 7) == 0))
                {
                    pP_ptr = pEm->pSin_parts_ptr;
                    spd_vec.vx = 256 - Rnd() * 2;
                    spd_vec.vy = -744 - Rnd() * 2;
                    spd_vec.vz = 256 - Rnd() * 2;
                    dir_off = Rnd() * 2 - 0x900;
                    Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 4), 0x2000), (SHORT)(((UINT)(USHORT)pEm->Cdir_y - dir_off) * 0x10000 >> 0x10), &pP_ptr->Workm, (SVECTOR*)&spd_vec);
                }
                pl_mv05_t2_spr[(pEm->Type & 0xFFF) - 1](pEm);
            }
        }
    }
}

VOID pl_mv05_w0_t6(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    ULONG ck_ret;    // Joint_move return code

    ck_ret = Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
    if (ck_ret != 0)
    {
        *(USHORT*)&pEm->Routine_2 = 0x0001; // Routine_2 1, Routine_3 0
    }
}

VOID pl_mv05_w1(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    pl_mv05_w1_tbl[pEm->Routine_2](pEm, Kan, Seq, Key);
}

VOID pl_mv05_w1_t0(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    ULONG rnd_r;        // random value fed into the Esp_call splash-effect id
    UINT wep_type;      // pEm->Type & 0xFFF, indexes Pl_weapon_kyan
    ULONG lim;          // Joint_move return code, added onto Routine_3
    ENEMY_WORK* pTgt;   // tracked enemy from pEm->pEnemy_ptr, for the Goto00 aim-turn
    PARTS_W* pP_ptr;    // this enemy's parts array (parts 0xB and 0xE for the splash check)
    SVECTOR esp_vec;    // splash-effect spawn offset (fixed, reused per call)

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 9, 0, 7);
        pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_LEVEL;
        if ((pEm->Type & 0xFFF) == ITEM_01)
        {
            if ((*(INT*)&G.SaveData.Stage_no == 0xA0003) || (*(INT*)&G.SaveData.Stage_no == 0x40006))
            {
                Em_ck(pEm, 30000);
            }
            else
            {
                Em_ck(pEm, 5000);
            }
        }
        else
        {
            Em_ck(pEm, 0);
        }
        pEm->Timer3 = 0;
        pEm->Spd_x = 0;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    case 1:
        if (pEm->Water != 0)
        {
            if (((pEm->Water < pEm->Ground) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0))
            {
                Pl_water(pEm);
            }
            pP_ptr = pEm->pSin_parts_ptr;
            esp_vec.vx = 0;
            esp_vec.vy = 300;
            esp_vec.vz = 0;
            if ((INT)pEm->Water < pP_ptr[0xB].Workm.t[1] + 300)
            {
                rnd_r = Rnd();
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), ((UINT)rnd_r) * 4 + 0x60CU), pEm->Cdir_y, &pP_ptr[0xB].Workm, &esp_vec);
            }
            pP_ptr = pEm->pSin_parts_ptr;
            if ((INT)pEm->Water < pP_ptr[0xE].Workm.t[1] + 300)
            {
                rnd_r = Rnd();
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), ((UINT)rnd_r) * 4 + 0x60CU), pEm->Cdir_y, &pP_ptr[0xE].Workm, &esp_vec);
            }
        }
        if ((((G.SaveData.Weapon_mugen & MUGEN_MANUAL_AIM) == 0) && ((G.System_flg & (SYS_ALT_DATA_SET | SYS_ALT_DEATH_FX)) != (SYS_ALT_DATA_SET | SYS_ALT_DEATH_FX))) && (pTgt = (ENEMY_WORK*)pEm->pEnemy_ptr, pTgt != pEm))
        {
            if ((pEm->Type & 0xFFF) != ITEM_13)
            {
                Goto00(pEm, pTgt->Atd[0].X, pTgt->Atd[0].Z, 216);
            }
            else
            {
                Goto00(pEm, pTgt->Atd[0].X, pTgt->Atd[0].Z, 288);
            }
        }
        if (((G.Key_trg & KEY_AIM_DOWN) != 0) && (pEm->Timer3 == 0))
        {
            Em_ck(pEm, 3000);
            pEm->Timer3 = 1;
        }
        if ((Key & KEY_LEFT) != 0)
        {
            pEm->Cdir_y = pEm->Cdir_y + -0x20;
        }
        if ((Key & KEY_RIGHT) != 0)
        {
            pEm->Cdir_y = pEm->Cdir_y + 0x20;
        }
        lim = Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)lim;
        wep_type = pEm->Type & 0xFFF;
        if ((wep_type != ITEM_14) && (wep_type != ITEM_17))
        {
            if (((Pl_weapon_kyan[wep_type - 1][0] & 0x7F) < pEm->Move_cnt) && ((Key & KEY_AIM_DOWN) != 0))
            {
                *(USHORT*)&pEm->Routine_2 = 0x1; // Routine_2 1, Routine_3 0
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_DOWN;
            }
            else if (((Pl_weapon_kyan[(pEm->Type & 0xFFF) - 1][1] & 0x7F) < pEm->Move_cnt) && ((Key & KEY_AIM_UP) != 0))
            {
                *(USHORT*)&pEm->Routine_2 = 0x1; // Routine_2 1, Routine_3 0
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_UP;
            }
        }
        return;
    case 2:
        *(USHORT*)&pEm->Routine_2 = 0x0001; // Routine_2 1, Routine_3 0
        return;
    default:
        return;
    }
}

VOID pl_mv05_w1_t1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    register USHORT Jtg_no;     // aim-angle index from Status_flg's STATUS_FLG_AIM_MASK bits (up/level/down)
    register USHORT Keep_flg;   // Status_flg with the aim bits masked off, before OR-ing in the new aim state
    SHORT Gun_taiki_mot[5] =    // idle motion number per Jtg_no
    {
        0,    // 0 //
        15,    // 1 //
        11,    // 2 //
        0,    // 3 //
        13    // 4 //
    };

    Jtg_no = pEm->Status_flg >> STATUS_FLG_AIM_SHIFT;

    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, Gun_taiki_mot[Jtg_no], 0, 7);
        G.Room_player_flg |= 0x18;
        if ((pEm->Type & 0xFFF) == ITEM_01)
        {
            G.Room_player_flg &= ~0x10;
        }
    }

    if (!(Key & KEY_AIM))
    {
        *(USHORT*)&pEm->Routine_2 = 3; // Routine_2 3, Routine_3 0
        return;
    }

    if ((pEm->Type & 0xFFF) != ITEM_17)
    {
        if ((Key & KEY_AIM_UP) && !(pEm->Status_flg & STATUS_FLG_AIM_UP))
        {
            pEm->Routine_3 = 0;
            Keep_flg = pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK;
            pEm->Status_flg = Keep_flg | STATUS_FLG_AIM_UP;
            return;
        }
        if ((Key & KEY_AIM_DOWN) && !(pEm->Status_flg & STATUS_FLG_AIM_DOWN))
        {
            pEm->Routine_3 = 0;
            Keep_flg = pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK;
            pEm->Status_flg = Keep_flg | STATUS_FLG_AIM_DOWN;
            return;
        }
        if (!(Key & (KEY_AIM_UP | KEY_AIM_DOWN)) && !(pEm->Status_flg & STATUS_FLG_AIM_LEVEL))
        {
            pEm->Routine_3 = 0;
            Keep_flg = pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK;
            pEm->Status_flg = Keep_flg | STATUS_FLG_AIM_LEVEL;
            return;
        }
    }
    else
    {
        G.Status_flg |= STAT_TAMA_PENDING; // EM2B.C clears it when Tama_ck_i passes for the player's weapon
    }

    if (!(G.SaveData.Weapon_mugen & MUGEN_MANUAL_AIM) && (G.System_flg & (SYS_ALT_DATA_SET | SYS_ALT_DEATH_FX)) != (SYS_ALT_DATA_SET | SYS_ALT_DEATH_FX))
    {
        if (G.Padd1_trg & PAD_L1)
        {
            *(USHORT*)&pEm->Routine_2 = 5; // Routine_2 5, Routine_3 0
        }
    }

    if (Key & KEY_AIM_FIRE)
    {
        if (Tama_ck_i(pEm->Type & 0xFFF))
        {
            *(USHORT*)&pEm->Routine_2 = 2; // Routine_2 2, Routine_3 0
            return;
        }
        if (G.Key_trg & KEY_AIM_FIRE)
        {
            if (Tama_reload_ck())
            {
                if ((pEm->Type & 0xFFF) < ITEM_09 || (pEm->Type & 0xFFF) > ITEM_11)
                {
                    *(USHORT*)&pEm->Routine_2 = 4; // Routine_2 4, Routine_3 0
                }
                else
                {
                    Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x01, SE_3D), (VECTOR*)&pEm->Pos_x);
                }
            }
            else
            {
                Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x01, SE_3D), (VECTOR*)&pEm->Pos_x);
            }
        }
    }

    if (Key & KEY_LEFT)
    {
        pEm->Cdir_y -= 0x40;
    }
    if (Key & KEY_RIGHT)
    {
        pEm->Cdir_y += 0x40;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
}

VOID pl_mv05_w1_t2(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    register PARTS_W* pP_ptr;    // this work's parts array, for the water splash checks
    register USHORT Jtg_no;    // EM_BE_AIM_* field as set by Hand_ck (1 below, 2 inside, 4 above), indexes Gun_jtg_bit
    ULONG rnd_r;        // random value fed into the Esp_call splash-effect id
    ULONG ck_ret;       // Joint_move return code
    USHORT hand_tp;     // pEm->Type & 0xFFF, gates the Spd_get call
    SHORT mv_tbl[5] =    // motion number per Status_flg state
    {
        0,    // 0 //
        14,    // 1 //
        10,    // 2 //
        0,    // 3 //
        12    // 4 //
    };
    SVECTOR esp_vec;    // splash-effect spawn offset (fixed, reused per call)

    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, (SHORT)mv_tbl[(UINT)(pEm->Status_flg >> STATUS_FLG_AIM_SHIFT)], 0, 7);
        G.Room_player_flg |= 1;
        pl_mv05_t2_init[(pEm->Type & 0xFFF) - 1](pEm);
        if (((pEm->Id == 8) || (pEm->Id == 10)) && ((pEm->Type & 0xFFF) == ITEM_02))
        {
            Hand_ck(pEm, pEm->pSin_parts_ptr[0xB].Workm.t[1], pEm->Type & 0xFFF);
        }
        else
        {
            Hand_ck(pEm, pEm->pSin_parts_ptr[0xE].Workm.t[1], pEm->Type & 0xFFF);
        }
        init_Weapon_at(pEm, &Pl_weapon_tbl[(pEm->Type & 0xFFF) - 1][Gun_jtg_bit[pEm->Be_flg >> EM_BE_AIM_SHIFT]]);
        *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
        pEm->Spd_z = 0;
        Pl_view_esp_set(pEm, pEm->pSin_parts_ptr + 0xB);
        Pl_weapon_vib(pEm);
    }
    if ((pEm->Type & 0xFFF) < ITEM_09 || (pEm->Type & 0xFFF) > ITEM_12)
    {
        Jtg_no = pEm->Be_flg >> EM_BE_AIM_SHIFT;
        Weapon_at_ck(pEm, ((pEm->Type & 0xFFF) - 1) << 16 | Jtg_no, &Pl_weapon_tbl[(pEm->Type & 0xFFF) - 1][Gun_jtg_bit[Jtg_no]]);
    }
    if ((Key & KEY_LEFT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + -8;
    }
    if ((Key & KEY_RIGHT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + 8;
    }
    if (((Key & KEY_AIM) == 0) && ((Pl_weapon_kyan[(pEm->Type & 0xFFF) - 1][2] & 0x7F) < pEm->Move_cnt))
    {
        *(USHORT*)&pEm->Routine_2 = 0x1; // Routine_2 1, Routine_3 0
        *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
        pEm->Spd_z = 0;
    }
    else
    {
        hand_tp = pEm->Type & 0xFFF;
        if (((hand_tp == ITEM_08) || (hand_tp == ITEM_06)) && (pEm->Id != 11))
        {
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
        }
        ck_ret = Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        if (ck_ret != 0)
        {
            *(USHORT*)&pEm->Routine_2 = 0x1; // Routine_2 1, Routine_3 0
            *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
            pEm->Spd_z = 0;
        }
        if (pEm->Water != 0)
        {
            if (((pEm->Water < pEm->Ground) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0))
            {
                Pl_water(pEm);
            }
            pP_ptr = pEm->pSin_parts_ptr;
            esp_vec.vx = 0;
            esp_vec.vy = 300;
            esp_vec.vz = 0;
            if ((INT)pEm->Water < pP_ptr[0xB].Workm.t[1] + 300)
            {
                rnd_r = Rnd();
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), ((UINT)rnd_r) * 4 + 0x60CU), pEm->Cdir_y, &pP_ptr[0xB].Workm, &esp_vec);
            }
            pP_ptr = pEm->pSin_parts_ptr;
            if ((INT)pEm->Water < pP_ptr[0xE].Workm.t[1] + 200)
            {
                rnd_r = Rnd();
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), ((UINT)rnd_r) * 4 + 0x60CU), pEm->Cdir_y, &pP_ptr[0xE].Workm, &esp_vec);
            }
        }
        Add_speedXZ(pEm, 0);
        pl_mv05_t2_spr[(pEm->Type & 0xFFF) - 1](pEm);
    }
}

VOID Pl_weapon_vib(ENEMY_WORK *pEm)
{
    UINT row;   // byte offset of this weapon type's row from Pl_vib_tbl[0]

    // The type's Pl_vib_tbl row is addressed as Pl_vib_tbl[0][row + n], except byte 2, which is read as
    // Pl_vib_tbl[pEm->Type - 2][2].
    row = (UCHAR)(pEm->Type - ITEM_02) * 6;
    Pad_vib_set0(Pl_vib_tbl[0][row], 0);
    Pad_vib_set1(Pl_vib_tbl[0][row + 1], Pl_vib_tbl[pEm->Type - ITEM_02][2], 0);
    Pad_vib_fade_set(Pl_vib_tbl[0][row + 5], Pl_vib_tbl[0][row + 3], Pl_vib_tbl[0][row + 4], Pl_vib_tbl[0][row + 1]);
}
