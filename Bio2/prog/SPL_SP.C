/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SPL_SP.C
 */
#include "DEF\TYPES.H"
#include "MAIN.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <MEMORY.H>
#include "SPL_SP.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "SABUN.H"
#include "SPL_TBL.H"

// per-part SA (morph) header found at PARTS_W.pSa_dat_head: three header words, then one word per
// morph block. Spl_sp40_00 animates the weight in Blk[1] and Spl_sp44_00 the weight in Blk[0].
typedef struct
{
    ULONG Hdr[3];       // frame data offset, frame length and block count; read by Sa_parts_allmv
    struct
    {
        SHORT Weight;   // morph blend weight, animated by these state machines
        SHORT Hi;       // frame index, read by Sa_parts_allmv; not accessed here
    } Blk[2];
} SA_HEAD;

// dispatch table for Spl_Sp_Move, indexed [Id - 0x40][Routine_1]; defined below
static VOID* Spl_sp[24][8];

VOID Spl_Sp_Move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Spl_sp[pEm->Id - 0x40][pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Spl_sp40_00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    register PARTS_W* pP_ptr;    // walking pointer to the part currently being updated
    SVECTOR Sv0;                 // offset passed to Esp_call
    UCHAR Kuchi3[33] =
    {
        0x20,    // 0 //
        0x01,    // 1 //
        0x08,    // 2 //
        0x09,    // 3 //
        0x0A,    // 4 //
        0x0C,    // 5 //
        0x0D,    // 6 //
        0x15,    // 7 //
        0x16,    // 8 //
        0x1A,    // 9 //
        0x1B,    // 10 //
        0x1C,    // 11 //
        0x1D,    // 12 //
        0x1E,    // 13 //
        0x1F,    // 14 //
        0x20,    // 15 //
        0x21,    // 16 //
        0x22,    // 17 //
        0x23,    // 18 //
        0x25,    // 19 //
        0x26,    // 20 //
        0x27,    // 21 //
        0x28,    // 22 //
        0x29,    // 23 //
        0x2A,    // 24 //
        0x2B,    // 25 //
        0x2C,    // 26 //
        0x2D,    // 27 //
        0x2E,    // 28 //
        0x2F,    // 29 //
        0x30,    // 30 //
        0x31,    // 31 //
        0x43,    // 32 //
    };
    UCHAR Kuchi4[12] =
    {
        0x0B,    // 0 //
        0x08,    // 1 //
        0x0A,    // 2 //
        0x0E,    // 3 //
        0x10,    // 4 //
        0x11,    // 5 //
        0x12,    // 6 //
        0x13,    // 7 //
        0x15,    // 8 //
        0x16,    // 9 //
        0x1E,    // 10 //
        0x25,    // 11 //
    };
    UCHAR Kubi3[14] =
    {
        0x0D,    // 0 //
        0x06,    // 1 //
        0x0B,    // 2 //
        0x0E,    // 3 //
        0x0F,    // 4 //
        0x10,    // 5 //
        0x17,    // 6 //
        0x18,    // 7 //
        0x24,    // 8 //
        0x36,    // 9 //
        0x37,    // 10 //
        0x3D,    // 11 //
        0x3E,    // 12 //
        0x42,    // 13 //
    };
    UCHAR Kubi4[5] =
    {
        0x04,    // 0 //
        0x03,    // 1 //
        0x05,    // 2 //
        0x0F,    // 3 //
        0x23,    // 4 //
    };
    ULONG Tmr;            // Timer2 before the decrement; the old value is what gets tested
    ULONG* Kan_t_ptr;     // room kan table passed to Joint_move
    ULONG* Seq_t_ptr;     // room seq table passed to Joint_move

    Kan_t_ptr = pEm->pRoom_kan_t_ptr;
    Seq_t_ptr = pEm->pRoom_seq_t_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        *(UINT*)&pEm->Move_no = 0xF0000;    // Move_no 0, Move_cnt 0, Hokan_flg 15, Mplay_flg 0
        pEm->Routine_2 = 1;
        pEm->pSin_parts_ptr[0x10].Be_flg |= 1;
        pP_ptr = pEm->pSin_parts_ptr;
        ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight = 512;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 0x10;
        ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight = 512;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr;
        Sv0.vx = 200;
        Sv0.vy = -400;
        Sv0.vz = -200;
        Esp_call(6000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        Sv0.vx = 150;
        Sv0.vy = -350;
        Sv0.vz = -200;
        Esp_call(6000, pEm->Cdir_y + 0x800, &pP_ptr->Workm, &Sv0);
        pEm->Timer0 = 0;
        pEm->Timer2 = 5;
        pEm->Timer3 = 0;
        pEm->pSin_parts_ptr[9].Be_flg |= 0x8000;
        pEm->pSin_parts_ptr[10].Be_flg |= 0x8000;
        pEm->pSin_parts_ptr[0xB].Be_flg |= 0x8000;
        // fall through
    case 1:
        if (pEm->Move_cnt < 0x2A)
        {
            if ((pEm->Move_cnt & 3) == 0)
            {
                pP_ptr = pEm->pSin_parts_ptr;
                Sv0.vx = 200;
                Sv0.vy = pEm->Timer0 * 30 - 400;
                Sv0.vz = pEm->Timer0 * 15 - 200;
                Esp_call(0x10BB8, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vx = 100;
                Sv0.vy = pEm->Timer0 * 25 - 350;
                Sv0.vz = pEm->Timer0 * 15 - 200;
                Esp_call(5000, pEm->Cdir_y + 0x800, &pP_ptr->Workm, &Sv0);
                pEm->Timer0++;
            }
            if (pEm->Move_cnt < 0x2A)
            {
                if ((SCHAR)pEm->Timer2 >= 4)    // Timer2 is read as a signed byte
                {
                    pP_ptr = pEm->pSin_parts_ptr;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight += 200;
                    Sa_parts_allmv(pEm, pP_ptr);
                    pP_ptr = pEm->pSin_parts_ptr + 0x10;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight += 200;
                    Sa_parts_allmv(pEm, pP_ptr);
                }
                else
                {
                    pP_ptr = pEm->pSin_parts_ptr;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight -= 80;
                    Sa_parts_allmv(pEm, pP_ptr);
                    pP_ptr = pEm->pSin_parts_ptr + 0x10;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight -= 80;
                    Sa_parts_allmv(pEm, pP_ptr);
                }
                // count Timer2 down, reloading 5 when the value before the decrement is 0
                Tmr = pEm->Timer2;
                pEm->Timer2 = Tmr - 1;
                if (Tmr == 0)
                {
                    pEm->Timer2 = 5;
                }
            }
        }
        if (pEm->Move_cnt == 0x28)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        }
        if (pEm->Move_cnt == 0x32)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Texture_Move_GT3((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0xC0FFFA, pEm->Clut + 0x1E2, Kuchi3);
            Texture_Move_GT4((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0xC0FFFA, pEm->Clut + 0x1E2, Kuchi4);
            Texture_Move_GT3((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x2F0000, pEm->Clut + 0x1E2, Kubi3);
            Texture_Move_GT4((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x2F0000, pEm->Clut + 0x1E2, Kubi4);
            Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
            Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[10].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
            Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
            Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xD].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        }
        if ((0x32 < pEm->Move_cnt) && (pEm->Timer3 == 0))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight += 200;
            if (4096 < ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight)
            {
                ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight = 4096;
                pEm->Timer3 = 1;
            }
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = pEm->pSin_parts_ptr + 0x10;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight += 200;
            if (4096 < ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight)
            {
                ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight = 4096;
            }
            Sa_parts_allmv(pEm, pP_ptr);
        }
        if (((UINT)(pEm->Move_cnt - 0x24) < 0x13) && ((pEm->Move_cnt & 3) == 0))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(0x21770, pEm->Cdir_y, &pP_ptr->Workm, (SVECTOR*)0);
        }
        if (pEm->Move_cnt == 70)
        {
            G.pEnemy[3]->Routine_2 = 5;
        }
        pEm->Routine_2 += (CHAR)Joint_move(pEm, (ULONG)Kan_t_ptr, (ULONG)Seq_t_ptr, 0x100);
        break;
    case 2:
        pEm->Timer0 = 150;
        pEm->Routine_2 = 3;
        // fall through
    case 3:
        if (pEm->Timer0 == 130)
        {
            G.pEnemy[3]->Routine_2++;
        }
        if ((UINT)(USHORT)pEm->Timer0 - 0x78 < 10)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight += 100;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = pEm->pSin_parts_ptr + 0x10;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight += 100;
            Sa_parts_allmv(pEm, pP_ptr);
        }
        if ((UINT)(USHORT)pEm->Timer0 - 0x72 < 5)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight -= 200;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = pEm->pSin_parts_ptr + 0x10;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight -= 200;
            Sa_parts_allmv(pEm, pP_ptr);
        }
        if ((UINT)(USHORT)pEm->Timer0 - 0x67 < 10)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight += 80;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = pEm->pSin_parts_ptr + 0x10;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight += 80;
            Sa_parts_allmv(pEm, pP_ptr);
        }
        if ((UINT)(USHORT)pEm->Timer0 - 0x61 < 5)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight -= 160;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = pEm->pSin_parts_ptr + 0x10;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[1].Weight -= 160;
            Sa_parts_allmv(pEm, pP_ptr);
        }
        if ((UINT)(USHORT)pEm->Timer0 - 0x74 < 0x18)
        {
            if ((pEm->Timer0 & 7) == 0)
            {
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call(0x20FA0, pEm->Cdir_y, &pP_ptr->Workm, (SVECTOR*)0);
            }
        }
        if (pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 4;
            G.pEnemy[3]->Routine_2++;
        }
        break;
    case 4:    // handled the same as default
    default:
        break;
    }
}

// dispatch table for Spl_Sp_Move, indexed [Id - 0x40][Routine_1]
static VOID* Spl_sp[24][8] =
{
    { (VOID*)Spl_sp40_00, 0, 0, 0, 0, 0, 0, 0 },    // 0 (Id 0x40) //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 1 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 2 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 3 //
    { (VOID*)Spl_sp44_00, 0, 0, 0, 0, 0, 0, 0 },    // 4 (Id 0x44) //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 5 //
    { (VOID*)Spl_sp44_00, 0, 0, 0, 0, 0, 0, 0 },    // 6 (Id 0x46) //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 7 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 8 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 9 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 10 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 11 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 12 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 13 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 14 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 15 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 16 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 17 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 18 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 19 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 20 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 21 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 22 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 23 //
};

static VOID Spl_sp44_00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    register PARTS_W* pP_ptr;    // walking pointer to the part currently being updated
    SVECTOR Sv0;                 // offset passed to Esp_call
    UCHAR Kuchi3[26] =
    {
        0x19,    // 0 //
        0x04,    // 1 //
        0x05,    // 2 //
        0x06,    // 3 //
        0x07,    // 4 //
        0x08,    // 5 //
        0x09,    // 6 //
        0x0A,    // 7 //
        0x0B,    // 8 //
        0x10,    // 9 //
        0x12,    // 10 //
        0x13,    // 11 //
        0x16,    // 12 //
        0x21,    // 13 //
        0x22,    // 14 //
        0x23,    // 15 //
        0x25,    // 16 //
        0x28,    // 17 //
        0x29,    // 18 //
        0x2C,    // 19 //
        0x34,    // 20 //
        0x35,    // 21 //
        0x36,    // 22 //
        0x37,    // 23 //
        0x38,    // 24 //
        0x39,    // 25 //
    };
    UCHAR Kuchi4[6] =
    {
        0x05,    // 0 //
        0x12,    // 1 //
        0x13,    // 2 //
        0x14,    // 3 //
        0x15,    // 4 //
        0x2D,    // 5 //
    };
    UCHAR Kubi3[4] =
    {
        0x03,    // 0 //
        0x0D,    // 1 //
        0x0E,    // 2 //
        0x17,    // 3 //
    };
    UCHAR Kubi4[5] =
    {
        0x04,    // 0 //
        0x08,    // 1 //
        0x19,    // 2 //
        0x24,    // 3 //
        0x32,    // 4 //
    };
    UCHAR Me3[9] =
    {
        0x08,    // 0 //
        0x11,    // 1 //
        0x14,    // 2 //
        0x1C,    // 3 //
        0x27,    // 4 //
        0x2A,    // 5 //
        0x31,    // 6 //
        0x32,    // 7 //
        0x33,    // 8 //
    };
    UCHAR Me4[14] =
    {
        0x0D,    // 0 //
        0x05,    // 1 //
        0x0C,    // 2 //
        0x0D,    // 3 //
        0x0E,    // 4 //
        0x18,    // 5 //
        0x28,    // 6 //
        0x29,    // 7 //
        0x2F,    // 8 //
        0x30,    // 9 //
        0x33,    // 10 //
        0x34,    // 11 //
        0x36,    // 12 //
        0x37,    // 13 //
    };
    ULONG Tmr;            // Timer2 before the decrement; the old value is what gets tested
    ULONG* Kan_t_ptr;     // room kan table passed to Joint_move
    ULONG* Seq_t_ptr;     // room seq table passed to Joint_move

    Kan_t_ptr = pEm->pRoom_kan_t_ptr;
    Seq_t_ptr = pEm->pRoom_seq_t_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        *(UINT*)&pEm->Move_no = 0xF0000;    // Move_no 0, Move_cnt 0, Hokan_flg 15, Mplay_flg 0
        pEm->Routine_2 = 1;
        pEm->pSin_parts_ptr[0xF].Be_flg |= 1;
        pP_ptr = pEm->pSin_parts_ptr;
        ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight = 512;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 0xF;
        ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight = 512;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr;
        Sv0.vx = 200;
        Sv0.vy = -400;
        Sv0.vz = -200;
        Esp_call(6000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        Sv0.vx = 150;
        Sv0.vy = -350;
        Sv0.vz = -200;
        Esp_call(6000, pEm->Cdir_y + 0x800, &pP_ptr->Workm, &Sv0);
        pEm->Timer0 = 0;
        pEm->Timer2 = 5;
        pEm->Timer3 = 0;
        // fall through
    case 1:
        if (pEm->Move_cnt < 0x2A)
        {
            if ((pEm->Move_cnt & 3) == 0)
            {
                pP_ptr = pEm->pSin_parts_ptr;
                Sv0.vx = 200;
                Sv0.vy = pEm->Timer0 * 30 - 400;
                Sv0.vz = pEm->Timer0 * 15 - 200;
                Esp_call(0x10BB8, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vx = 100;
                Sv0.vy = pEm->Timer0 * 25 - 350;
                Sv0.vz = pEm->Timer0 * 15 - 200;
                Esp_call(5000, pEm->Cdir_y + 0x800, &pP_ptr->Workm, &Sv0);
                pEm->Timer0++;
            }
            if (pEm->Move_cnt < 0x2A)
            {
                if ((SCHAR)pEm->Timer2 >= 4)    // Timer2 is read as a signed byte
                {
                    pP_ptr = pEm->pSin_parts_ptr;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight += 200;
                    Sa_parts_allmv(pEm, pP_ptr);
                    pP_ptr = pEm->pSin_parts_ptr + 0xF;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight += 200;
                    Sa_parts_allmv(pEm, pP_ptr);
                }
                else
                {
                    pP_ptr = pEm->pSin_parts_ptr;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight -= 80;
                    Sa_parts_allmv(pEm, pP_ptr);
                    pP_ptr = pEm->pSin_parts_ptr + 0xF;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight -= 80;
                    Sa_parts_allmv(pEm, pP_ptr);
                }
                // count Timer2 down, reloading 5 when the value before the decrement is 0
                Tmr = pEm->Timer2;
                pEm->Timer2 = Tmr - 1;
                if (Tmr == 0)
                {
                    pEm->Timer2 = 5;
                }
            }
        }
        if (pEm->Move_cnt == 0x28)
        {
            Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
            pP_ptr = pEm->pSin_parts_ptr;
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        }
        if (pEm->Move_cnt == 0x32)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Texture_Move_GT3((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x850000, pEm->Clut + 0x1E2, Kuchi3);
            Texture_Move_GT4((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x850000, pEm->Clut + 0x1E2, Kuchi4);
            Texture_Move_GT3((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x50, pEm->Clut + 0x1E2, Kubi3);
            Texture_Move_GT4((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x50, pEm->Clut + 0x1E2, Kubi4);
            Texture_Move_GT3((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x380044, pEm->Clut + 0x1E2, Me3);
            Texture_Move_GT4((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x380044, pEm->Clut + 0x1E2, Me4);
            Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        }
        if ((0x32 < pEm->Move_cnt) && (pEm->Timer3 == 0))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight += 200;
            if (4096 < ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight)
            {
                ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight = 4096;
                pEm->Timer3 = 1;
            }
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = pEm->pSin_parts_ptr + 0xF;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight += 200;
            if (4096 < ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight)
            {
                ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight = 4096;
            }
            Sa_parts_allmv(pEm, pP_ptr);
        }
        if (((UINT)(pEm->Move_cnt - 0x24) < 0x13) && ((pEm->Move_cnt & 3) == 0))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(0x21770, pEm->Cdir_y, &pP_ptr->Workm, (SVECTOR*)0);
        }
        if (pEm->Move_cnt == 70)
        {
            G.pEnemy[3]->Routine_2 = 5;
        }
        pEm->Routine_2 += (CHAR)Joint_move(pEm, (ULONG)Kan_t_ptr, (ULONG)Seq_t_ptr, 0x100);
        break;
    case 2:
        pEm->Timer0 = 150;
        pEm->Routine_2 = 3;
        break;
    case 3:    // handled the same as default
    case 4:    // handled the same as default
    default:
        break;
    }
}
