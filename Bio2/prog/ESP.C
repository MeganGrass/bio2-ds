/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ESP.C
 */

#include "ESP.H"
#include "DEF\TYPES.H"
#include <GTEMAC.H>
#include <INLINE_C.H>
#include <LIBCD.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <STRINGS.H>
#include "GAME.H"
#include "CD.H"
#include "DIEDEMO.H"
#include "DOOR.H"
#include "ESP_R.H"
#include "ROOM.H"
#include "SCE1.H"
#include "SELECT.H"
#include "SCE2.H"
#include "DEF\FILECODE.H"

// per-routine-index dispatch table for the ESP routine fields
VOID* Esp_tblj[96] =
{
    (VOID*)Esp_00,    // 0 //
    (VOID*)Esp_01,    // 1 //
    (VOID*)Esp_02,    // 2 //
    (VOID*)Esp_03,    // 3 //
    (VOID*)Esp_04,    // 4 //
    (VOID*)Esp_05,    // 5 //
    (VOID*)Esp_06,    // 6 //
    (VOID*)Esp_07,    // 7 //
    (VOID*)Esp_08,    // 8 //
    (VOID*)Esp_09,    // 9 //
    (VOID*)Esp_0a,    // 10 //
    (VOID*)Esp_0b,    // 11 //
    (VOID*)Esp_0c,    // 12 //
    (VOID*)Esp_0d,    // 13 //
    (VOID*)Esp_0e,    // 14 //
    (VOID*)Esp_0f,    // 15 //
    (VOID*)Esp_10,    // 16 //
    (VOID*)Esp_11,    // 17 //
    (VOID*)Esp_12,    // 18 //
    (VOID*)Esp_13,    // 19 //
    (VOID*)Esp_14,    // 20 //
    (VOID*)Esp_15,    // 21 //
    (VOID*)Esp_16,    // 22 //
    (VOID*)Esp_17,    // 23 //
    (VOID*)Esp_18,    // 24 //
    (VOID*)Esp_19,    // 25 //
    (VOID*)Esp_1a,    // 26 //
    (VOID*)Esp_1b,    // 27 //
    (VOID*)Esp_1c,    // 28 //
    (VOID*)Esp_1d,    // 29 //
    (VOID*)Esp_1e,    // 30 //
    (VOID*)Esp_1f,    // 31 //
    (VOID*)Esp_20,    // 32 //
    (VOID*)Esp_21,    // 33 //
    (VOID*)Esp_22,    // 34 //
    (VOID*)Esp_23,    // 35 //
    (VOID*)Esp_24,    // 36 //
    (VOID*)Esp_25,    // 37 //
    (VOID*)Esp_26,    // 38 //
    (VOID*)Esp_27,    // 39 //
    (VOID*)Esp_28,    // 40 //
    (VOID*)Esp_29,    // 41 //
    (VOID*)Esp_2a,    // 42 //
    (VOID*)Esp_2b,    // 43 //
    (VOID*)Esp_2c,    // 44 //
    (VOID*)Esp_2d,    // 45 //
    (VOID*)Esp_2e,    // 46 //
    (VOID*)Esp_2f,    // 47 //
    (VOID*)Esp_30,    // 48 //
    (VOID*)Esp_31,    // 49 //
    (VOID*)Esp_32,    // 50 //
    (VOID*)Esp_33,    // 51 //
    (VOID*)Esp_34,    // 52 //
    (VOID*)Esp_35,    // 53 //
    (VOID*)Esp_36,    // 54 //
    (VOID*)Esp_37,    // 55 //
    (VOID*)Esp_38,    // 56 //
    (VOID*)Esp_39,    // 57 //
    (VOID*)Esp_3a,    // 58 //
    (VOID*)Esp_3b,    // 59 //
    (VOID*)Esp_3c,    // 60 //
    (VOID*)Esp_3d,    // 61 //
    (VOID*)Esp_3e,    // 62 //
    (VOID*)Esp_3f,    // 63 //
    (VOID*)Esp_40,    // 64 //
    (VOID*)Esp_41,    // 65 //
    (VOID*)Esp_42,    // 66 //
    (VOID*)Esp_43,    // 67 //
    (VOID*)Esp_44,    // 68 //
    (VOID*)Esp_45,    // 69 //
    (VOID*)Esp_46,    // 70 //
    (VOID*)Esp_47,    // 71 //
    (VOID*)Esp_48,    // 72 //
    (VOID*)Esp_49,    // 73 //
    (VOID*)Esp_4a,    // 74 //
    (VOID*)Esp_4b,    // 75 //
    (VOID*)Esp_4c,    // 76 //
    (VOID*)Esp_4d,    // 77 //
    (VOID*)Esp_4e,    // 78 //
    (VOID*)Esp_4f,    // 79 //
    (VOID*)Esp_50,    // 80 //
    (VOID*)Esp_51,    // 81 //
    (VOID*)Esp_52,    // 82 //
    (VOID*)Esp_53,    // 83 //
    (VOID*)Esp_54,    // 84 //
    (VOID*)Esp_55,    // 85 //
    (VOID*)Esp_56,    // 86 //
    (VOID*)Esp_57,    // 87 //
    (VOID*)Esp_58,    // 88 //
    (VOID*)Esp_59,    // 89 //
    (VOID*)Esp_5a,    // 90 //
    (VOID*)Esp_5b,    // 91 //
    (VOID*)Esp_5c,    // 92 //
    (VOID*)Esp_5d,    // 93 //
    (VOID*)Esp_5e,    // 94 //
    (VOID*)Esp_5f,    // 95 //
};

// pEspdt / pEspmv: 64 entries each; Esp_init_C clears both tables to -1
ULONG* pEspdt[64];
ULONG* pEspmv[64];

ESP_WORK Esp[96];     // effect pool, 96 slots
ESP_WORK* pESP;       // currently dispatched effect slot
UCHAR Espid[16];      // loaded effect-data IDs (0xFF = unused)

UCHAR Esp_init_C(VOID)
{
    ULONG D0;            // loop counter, then the CORE00.ESP byte count returned by Cd_read
    ULONG* pCore_end;    // one word past the end of the loaded CORE00.ESP image

    D0 = 96;
    while (D0)
    {
        D0--;
        Esp[D0].Be_flg = 0;
    }

    D0 = 16;
    while (D0)
    {
        D0--;
        Espid[D0] = 0xFF;
    }

    D0 = 64;
    while (D0)
    {
        D0--;
        pEspdt[D0] = (ULONG*)-1;
        pEspmv[D0] = (ULONG*)-1;
    }

    D0 = Cd_read(CORE00_ESP, (ULONG*)ESP_CORE_BUF, 1, (UCHAR*)"CORE00.ESP");

    pCore_end = (ULONG*)ESP_CORE_BUF;
    pCore_end += D0 >> 2;
    if (D0 & 3)
    {
        pCore_end++;
    }

    Esp_data_set0(ESP_CORE_BUF, pCore_end - 1, (ULONG)ESP_CORE_BUF, 0);
}

UCHAR Esp_init_R(VOID)
{
    UCHAR cnt0;      // Espid entry read at cnt1 (0xFF = end of the used list)
    UINT cnt1;       // pool index while clearing, then the Espid scan index (starts at the room half, 8)
    UCHAR Ret;       // loop-continue flag: scan index still below 0x10
    ULONG* ptr8;     // room ESP table head (pEsp_hed)

    // clears Be_flg of all 96 Esp entries from the last one down
    for (cnt1 = 96; cnt1 != 0; )
    {
        cnt1--;
        Esp[cnt1].Be_flg = 0;
    }

    cnt1 = 8;
    do
    {
        cnt0 = (UINT)Espid[cnt1];
        if (cnt0 == 0xFF)
        {
            cnt1 = 0x10;
        }
        else
        {
            pEspdt[cnt0] = (ULONG*)0xFFFFFFFF;
            pEspmv[cnt0] = (ULONG*)0xFFFFFFFF;
            Espid[cnt1] = 0xFF;
            cnt1++;
        }
        Ret = cnt1 < 0x10;
    } while ((BOOL)Ret);

    // load the room ESP tables only when the room has a head and its first word is not the end mark
    ptr8 = (G.pRoom)->pEsp_hed;
    if (ptr8 != (ULONG*)0x0 && *ptr8 != 0xFFFFFFFF)
    {
        Esp_data_set0((UCHAR*)ptr8, (G.pRoom)->pEsp_end, (ULONG)ptr8, 8);
        Esp_data_set1((G.pRoom)->pEsp_tim_end, (G.pRoom)->pEsp_tim);
    }
}

UCHAR Esp_data_set0(UCHAR* ptr8, ULONG* ptr32, ULONG addr, ULONG type)
{
    ULONG D0;       // first word of the data block, then its low half (animation frame count)
    ULONG D1;       // high half of that word (sprite group count)
    ULONG id;       // effect id read from the table
    ULONG cnt0;     // table entry index
    ULONG addres;   // absolute address of the entry's data block, then of its move table

    cnt0 = 0;
    while (cnt0 < 8)
    {
        id = Espid[cnt0 + type] = ptr8[cnt0];

        if (id == 0xFF)
        {
            break;
        }

        addres = *(ptr32 - cnt0);
        cnt0++;

        addres += addr;

        pEspdt[id] = (ULONG*)addres;
        D0 = *(ULONG*)addres;
        D1 = D0 >> 16;
        D0 &= 0xFFFF;
        addres += (D0 * 2 + D1 + 2) * 4;
        pEspmv[id] = (ULONG*)addres;
    }

    return cnt0;
}

// ESP data block header: the first words of a pEspdt[] entry, read as ULONG words so the struct starts at the
// entry address. Clut (+4) and Tpage (+6) are the values Esp_call* copy into ESP_WORK.Clut/Tpage. Anmseq[0] starts
// at +8, so its Time byte is at +10, which Esp_call* copies into ESP_WORK.Anm_time. Ndat 8-byte animation entries
// are followed by Unk_02 4-byte SPRITEGp entries, and then by the move table.
typedef struct
{
    USHORT Ndat;           // number of animation entries
    USHORT Unk_02;         // number of sprite group (SPRITEGp) entries after them
    USHORT Clut;           // copied into ESP_WORK.Clut
    USHORT Tpage;          // copied into ESP_WORK.Tpage
    SSEQUENCE Anmseq[1];   // Anmseq[0].Time copied into ESP_WORK.Anm_time
} ESP_DATA_HDR;

static VOID Esp_data_set1(ULONG* plong, ULONG* ptr)
{
    ULONG D0;               // TIM index
    ULONG D1;               // TIM address, then the sprite-group count of the entry
    ULONG colSlot;          // VRAM column slot (64-pixel units) the current TIM is placed in
    ULONG vramy;            // next free y inside the current column
    ULONG cluty;            // CLUT row in VRAM for the current TIM
    ULONG* pU32;            // data block (pEspdt entry) of the effect owning this TIM
    SPRITEGp* pSpgp;        // walks the entry's sprite groups to rebase their V
    TIM_IMAGE Tim;          // parsed TIM image of the current texture
    ULONG* pTimadr[8];      // TIM addresses of the 8 room effects

    // pTimadr[i] = ptr + plong[-(i+1)] (the 8 TIM offsets, read backwards)
    D0 = 0;
    do
    {
        plong--;
        D1 = (ULONG)ptr + *plong;
        pTimadr[D0] = (ULONG*)D1;
        D0++;
    } while (D0 < 8);

    // colSlot (column slot, starts at 15, decremented on wrap) is separate from
    // cluty (CLUT rect y, starts at 0x1E0, advanced by crect->h)
    colSlot = 15;
    vramy = 0;
    cluty = 0x1E0;
    D0 = 0;
    while (D0 < 8)
    {
        if (Espid[D0 + 8] == 0xFF)
        {
            break;
        }

        OpenTIM(pTimadr[D0]);
        ReadTIM(&Tim);

        // when this TIM would run past the 256-line column, start the next column to the left
        if (vramy + Tim.prect->h > 0x100)
        {
            colSlot--;
            vramy = 0;
        }

        *(LONG*)&Tim.prect->x = (vramy << 16) + (colSlot << 6);
        LoadImage(Tim.prect, Tim.paddr);
        DrawSync(0);

        if (Tim.caddr)
        {
            *(LONG*)&Tim.crect->x = (cluty << 16) + 0x120;
            LoadImage(Tim.crect, Tim.caddr);
            DrawSync(0);
        }

        pU32 = pEspdt[Espid[D0 + 8]];

        ((ESP_DATA_HDR*)pU32)->Clut = GetClut(0x120, cluty);

        *(CHAR*)&((ESP_DATA_HDR*)pU32)->Tpage = (CHAR)GetTPage(0, 0, Tim.prect->x, Tim.prect->y);

        pSpgp = (SPRITEGp*)((((ESP_DATA_HDR*)pU32)->Ndat << 3) + (ULONG)pU32);

        D1 = ((ESP_DATA_HDR*)pU32)->Unk_02;
        pSpgp += 2;
        do
        {
            D1--;
            pSpgp->V += vramy;
            pSpgp++;
        } while (D1);

        vramy += Tim.prect->h;
        cluty += Tim.crect->h;
        D0++;
    }
}

// ESP_WORK is written with word stores and word copies; ESP_WORD() views the 4 bytes starting at the named
// member as one ULONG (Id/Id2/Type/Mov_cnt, Mov_x/Mov_y, Hot_x/Hot_y ... are each stored as a single word). ESP_BODY_W is
// the part of ESP_WORK after the MSEQUENCE (from Be_flg on); assigning it copies the 0x64 bytes as one block,
// which is how a child slot is made from its parent. The MATRIX at ESP_WORK+0x4C (m and t) is likewise copied
// by structure assignment.
#define ESP_WORD(m) (*(ULONG*)&(m))
typedef struct
{
    ULONG w[(sizeof(ESP_WORK) - sizeof(MSEQUENCE)) / 4];   // raw words of the body
} ESP_BODY_W;

// copies the 24-byte move entry at pMoveseq into the slot word by word
#define ESP_MSEQ_COPY(e) do { ((ULONG*)(e))[0] = ((ULONG*)(e)->pMoveseq)[0]; ((ULONG*)(e))[1] = ((ULONG*)(e)->pMoveseq)[1]; ((ULONG*)(e))[2] = ((ULONG*)(e)->pMoveseq)[2]; ((ULONG*)(e))[3] = ((ULONG*)(e)->pMoveseq)[3]; ((ULONG*)(e))[4] = ((ULONG*)(e)->pMoveseq)[4]; ((ULONG*)(e))[5] = ((ULONG*)(e)->pMoveseq)[5]; } while (0)

UCHAR Esp_call(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec)
{
    ULONG id = bit >> 24;   // effect id (top byte of bit)
    ULONG tp = (UCHAR)(bit >> 16);   // type byte: & 7 selects the move table, >> 3 offsets the CLUT
    ULONG* pData;      // effect data block (pEspdt[id])
    ULONG* pMove;      // move table of the selected type, then its first group
    ULONG nseq;        // number of move groups (one slot each)
    ULONG sprg_ofs;    // sprite group list offset in halfwords from pData
    ESP_WORK* pEsp;    // slot being filled (parent, then each child)
    ULONG* pGrp;       // walks the move groups to the child's group
    LONG slot;         // parent slot index
    LONG n;            // free-slot search index
    ULONG j;           // group skip counter
    ESP_BODY_W* pSrc;   // parent body (Be_flg on), recomputed for each child before its slot search
    UCHAR* pBody0;      // address of Esp[0].Be_flg; the parent body is at this plus slot * sizeof(ESP_WORK)

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & 7))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // step past the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;    // the sprite group list follows the header at pData + sprg_ofs halfwords

    // free-slot search from the top: n counts down from 96 and the first slot with Be_flg 0 is taken (0xFF when none)
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == 0)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = 0xA003;
    pEsp->Wk_no = 0;
    pEsp->Padd0 = 0;
    ESP_WORD(pEsp->Id) = (tp << 16) + id;    // Id, Id2 = 0, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = ((ESP_DATA_HDR*)pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y;
    ESP_WORD(pEsp->Mov_x) = 0;
    ESP_WORD(pEsp->Mov_z) = (ULONG)((ESP_DATA_HDR*)pData)->Tpage << 16;
    if (svec != NULL)
    {
        ESP_WORD(pEsp->Hot_x) = ((ULONG*)svec)[0];
        ESP_WORD(pEsp->Hot_z) = ((ULONG*)svec)[1];
    }
    else
    {
        ESP_WORD(pEsp->Hot_x) = 0;
        ESP_WORD(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(((ESP_DATA_HDR*)pData)->Clut + (tp >> 3) * 0x40);
    ESP_WORD(pEsp->Pos_x) = 0;
    ESP_WORD(pEsp->Pos_z) = bit << 16;    // Pos_z = 0, Mag = low half of bit
    ESP_WORD(pEsp->Old_x) = 0;
    ESP_WORD(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    ESP_WORD(pEsp->Cdir_x) = 0;
    ESP_WORD(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE*)((ESP_DATA_HDR*)pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    ESP_MSEQ_COPY(pEsp);

    // pEsp is reused for the child slots. One child per remaining move group; the free-slot search continues
    // downward from the parent's slot (0xFE when the pool runs out). Be_flg and Padd0 are stored first and
    // overwritten by the body copy below.
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == 0)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = 0xA003;
        pEsp->Padd0 = 0;
        *(ESP_BODY_W*)&pEsp->Be_flg = *pSrc;
        pEsp->Wk_no = (UCHAR)slot;
        pGrp = pMove;
        j = nseq;
        do
        {
            j--;
            pGrp += (*pGrp & 0xFFFF) * 6 + 1;
        } while (j != 0);
        pGrp++;
        pEsp->pMoveseq = (MSEQUENCE*)pGrp;
        ESP_MSEQ_COPY(pEsp);
    }
    return (UCHAR)slot;
}

UCHAR Esp_call3D(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec, SVECTOR* dsv)
{
    ULONG id = bit >> 24;   // effect id (top byte of bit)
    ULONG tp = (UCHAR)(bit >> 16);   // type byte: & 7 selects the move table, >> 3 offsets the CLUT
    ULONG* pData;      // effect data block (pEspdt[id])
    ULONG* pMove;      // move table of the selected type, then its first group
    ULONG nseq;        // number of move groups (one slot each)
    ULONG sprg_ofs;    // sprite group list offset in halfwords from pData
    ESP_WORK* pEsp;    // slot being filled (parent, then each child)
    ULONG* pGrp;       // walks the move groups to the child's group
    LONG slot;         // parent slot index
    LONG n;            // free-slot search index
    ULONG j;           // group skip counter
    ESP_BODY_W* pSrc;   // parent body (Be_flg on), recomputed for each child before its slot search
    UCHAR* pBody0;      // address of Esp[0].Be_flg; the parent body is at this plus slot * sizeof(ESP_WORK)

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & 7))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // step past the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;    // the sprite group list follows the header at pData + sprg_ofs halfwords

    // free-slot search from the top: n counts down from 96 and the first slot with Be_flg 0 is taken (0xFF when none)
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == 0)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = 0xA003;
    pEsp->Wk_no = 0;
    pEsp->Padd0 = 0;
    ESP_WORD(pEsp->Id) = (tp << 16) + id;    // Id, Id2 = 0, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = ((ESP_DATA_HDR*)pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y;
    ESP_WORD(pEsp->Mov_x) = 0;
    ESP_WORD(pEsp->Mov_z) = (ULONG)((ESP_DATA_HDR*)pData)->Tpage << 16;
    if (svec != NULL)
    {
        ESP_WORD(pEsp->Hot_x) = ((ULONG*)svec)[0];
        ESP_WORD(pEsp->Hot_z) = ((ULONG*)svec)[1];
    }
    else
    {
        ESP_WORD(pEsp->Hot_x) = 0;
        ESP_WORD(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(((ESP_DATA_HDR*)pData)->Clut + (tp >> 3) * 0x40);
    ESP_WORD(pEsp->Pos_x) = 0;
    ESP_WORD(pEsp->Pos_z) = bit << 16;    // Pos_z = 0, Mag = low half of bit
    ESP_WORD(pEsp->Old_x) = 0;
    ESP_WORD(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    ESP_WORD(pEsp->Cdir_x) = 0;
    ESP_WORD(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE*)((ESP_DATA_HDR*)pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    ESP_MSEQ_COPY(pEsp);
    ESP_WORD(pEsp->Cdir_x) = *(ULONG*)dsv;
    pEsp->Cdir_z = ((USHORT*)dsv)[2];

    // pEsp is reused for the child slots. One child per remaining move group; the free-slot search continues
    // downward from the parent's slot (0xFE when the pool runs out). Be_flg and Padd0 are stored first and
    // overwritten by the body copy below.
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == 0)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = 0xA003;
        pEsp->Padd0 = 0;
        *(ESP_BODY_W*)&pEsp->Be_flg = *pSrc;
        pEsp->Wk_no = (UCHAR)slot;
        pGrp = pMove;
        j = nseq;
        do
        {
            j--;
            pGrp += (*pGrp & 0xFFFF) * 6 + 1;
        } while (j != 0);
        pGrp++;
        pEsp->pMoveseq = (MSEQUENCE*)pGrp;
        ESP_MSEQ_COPY(pEsp);
        ESP_WORD(pEsp->Cdir_x) = *(ULONG*)dsv;
        pEsp->Cdir_z = ((USHORT*)dsv)[2];
    }
    return (UCHAR)slot;
}

UCHAR Esp_call3D2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec, SVECTOR* dsv)
{
    ULONG id = bit >> 24;   // effect id (top byte of bit)
    ULONG tp = (UCHAR)(bit >> 16);   // type byte: & 7 selects the move table, >> 3 offsets the CLUT
    ULONG* pData;      // effect data block (pEspdt[id])
    ULONG* pMove;      // move table of the selected type, then its first group
    ULONG nseq;        // number of move groups (one slot each)
    ULONG sprg_ofs;    // sprite group list offset in halfwords from pData
    ESP_WORK* pEsp;    // slot being filled (parent, then each child)
    ULONG* pGrp;       // walks the move groups to the child's group
    LONG slot;         // parent slot index
    LONG n;            // free-slot search index
    ULONG j;           // group skip counter
    ESP_BODY_W* pSrc;   // parent body (Be_flg on), recomputed for each child before its slot search
    UCHAR* pBody0;      // address of Esp[0].Be_flg; the parent body is at this plus slot * sizeof(ESP_WORK)

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & 7))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // step past the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;    // the sprite group list follows the header at pData + sprg_ofs halfwords

    // free-slot search from the top: n counts down from 96 and the first slot with Be_flg 0 is taken (0xFF when none)
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == 0)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = 0xA003;
    pEsp->Wk_no = 0;
    pEsp->Padd0 = 0;
    ESP_WORD(pEsp->Id) = id + ((dir_y_id2 << 8) & 0xFFFF) + (tp << 16);    // Id, Id2 = low byte of dir_y_id2, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = ((ESP_DATA_HDR*)pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y_id2 >> 16;
    ESP_WORD(pEsp->Mov_x) = 0;
    ESP_WORD(pEsp->Mov_z) = (ULONG)((ESP_DATA_HDR*)pData)->Tpage << 16;
    if (svec != NULL)
    {
        ESP_WORD(pEsp->Hot_x) = ((ULONG*)svec)[0];
        ESP_WORD(pEsp->Hot_z) = ((ULONG*)svec)[1];
    }
    else
    {
        ESP_WORD(pEsp->Hot_x) = 0;
        ESP_WORD(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(((ESP_DATA_HDR*)pData)->Clut + (tp >> 3) * 0x40);
    ESP_WORD(pEsp->Pos_x) = 0;
    ESP_WORD(pEsp->Pos_z) = bit << 16;    // Pos_z = 0, Mag = low half of bit
    ESP_WORD(pEsp->Old_x) = 0;
    ESP_WORD(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    ESP_WORD(pEsp->Cdir_x) = 0;
    ESP_WORD(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE*)((ESP_DATA_HDR*)pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    ESP_MSEQ_COPY(pEsp);
    ESP_WORD(pEsp->Cdir_x) = *(ULONG*)dsv;
    pEsp->Cdir_z = ((USHORT*)dsv)[2];

    // pEsp is reused for the child slots. One child per remaining move group; the free-slot search continues
    // downward from the parent's slot (0xFE when the pool runs out). Be_flg and Padd0 are stored first and
    // overwritten by the body copy below.
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == 0)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = 0xA003;
        pEsp->Padd0 = 0;
        *(ESP_BODY_W*)&pEsp->Be_flg = *pSrc;
        pEsp->Wk_no = (UCHAR)slot;
        pGrp = pMove;
        j = nseq;
        do
        {
            j--;
            pGrp += (*pGrp & 0xFFFF) * 6 + 1;
        } while (j != 0);
        pGrp++;
        pEsp->pMoveseq = (MSEQUENCE*)pGrp;
        ESP_MSEQ_COPY(pEsp);
        ESP_WORD(pEsp->Cdir_x) = *(ULONG*)dsv;
        pEsp->Cdir_z = ((USHORT*)dsv)[2];
    }
    return (UCHAR)slot;
}

UCHAR Esp_call2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec)
{
    ULONG id = bit >> 24;   // effect id (top byte of bit)
    ULONG tp = (UCHAR)(bit >> 16);   // type byte: & 7 selects the move table, >> 3 offsets the CLUT
    ULONG* pData;      // effect data block (pEspdt[id])
    ULONG* pMove;      // move table of the selected type, then its first group
    ULONG nseq;        // number of move groups (one slot each)
    ULONG sprg_ofs;    // sprite group list offset in halfwords from pData
    ESP_WORK* pEsp;    // slot being filled (parent, then each child)
    ULONG* pGrp;       // walks the move groups to the child's group
    LONG slot;         // parent slot index
    LONG n;            // free-slot search index
    ULONG j;           // group skip counter
    ESP_BODY_W* pSrc;   // parent body (Be_flg on), recomputed for each child before its slot search
    UCHAR* pBody0;      // address of Esp[0].Be_flg; the parent body is at this plus slot * sizeof(ESP_WORK)

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & 7))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // step past the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;    // the sprite group list follows the header at pData + sprg_ofs halfwords

    // free-slot search from the top: n counts down from 96 and the first slot with Be_flg 0 is taken (0xFF when none)
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == 0)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = 0xA003;
    pEsp->Wk_no = 0;
    pEsp->Padd0 = 0;
    ESP_WORD(pEsp->Id) = id + ((dir_y_id2 << 8) & 0xFFFF) + (tp << 16);    // Id, Id2 = low byte of dir_y_id2, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = ((ESP_DATA_HDR*)pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y_id2 >> 16;
    ESP_WORD(pEsp->Mov_x) = 0;
    ESP_WORD(pEsp->Mov_z) = (ULONG)((ESP_DATA_HDR*)pData)->Tpage << 16;
    if (svec != NULL)
    {
        ESP_WORD(pEsp->Hot_x) = ((ULONG*)svec)[0];
        ESP_WORD(pEsp->Hot_z) = ((ULONG*)svec)[1];
    }
    else
    {
        ESP_WORD(pEsp->Hot_x) = 0;
        ESP_WORD(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(((ESP_DATA_HDR*)pData)->Clut + (tp >> 3) * 0x40);
    ESP_WORD(pEsp->Pos_x) = 0;
    ESP_WORD(pEsp->Pos_z) = bit << 16;    // Pos_z = 0, Mag = low half of bit
    ESP_WORD(pEsp->Old_x) = 0;
    ESP_WORD(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    ESP_WORD(pEsp->Cdir_x) = 0;
    ESP_WORD(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE*)((ESP_DATA_HDR*)pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    ESP_MSEQ_COPY(pEsp);

    // pEsp is reused for the child slots. One child per remaining move group; the free-slot search continues
    // downward from the parent's slot (0xFE when the pool runs out). Be_flg and Padd0 are stored first and
    // overwritten by the body copy below.
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == 0)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = 0xA003;
        pEsp->Padd0 = 0;
        *(ESP_BODY_W*)&pEsp->Be_flg = *pSrc;
        pEsp->Wk_no = (UCHAR)slot;
        pGrp = pMove;
        j = nseq;
        do
        {
            j--;
            pGrp += (*pGrp & 0xFFFF) * 6 + 1;
        } while (j != 0);
        pGrp++;
        pEsp->pMoveseq = (MSEQUENCE*)pGrp;
        ESP_MSEQ_COPY(pEsp);
    }
    return (UCHAR)slot;
}

UCHAR Esp_call3(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec)
{
    ULONG id = bit >> 24;   // effect id (top byte of bit)
    ULONG tp = (UCHAR)(bit >> 16);   // type byte: & 7 selects the move table, >> 3 offsets the CLUT
    ULONG* pData;      // effect data block (pEspdt[id])
    ULONG* pMove;      // move table of the selected type, then its first group
    ULONG nseq;        // number of move groups (one slot each)
    ULONG sprg_ofs;    // sprite group list offset in halfwords from pData
    ESP_WORK* pEsp;    // slot being filled (parent, then each child)
    ULONG* pGrp;       // walks the move groups to the child's group
    LONG slot;         // parent slot index
    LONG n;            // free-slot search index
    ULONG j;           // group skip counter
    ESP_BODY_W* pSrc;   // parent body (Be_flg on), recomputed for each child before its slot search
    UCHAR* pBody0;      // address of Esp[0].Be_flg; the parent body is at this plus slot * sizeof(ESP_WORK)

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & 7))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // step past the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;    // the sprite group list follows the header at pData + sprg_ofs halfwords

    // free-slot search from the top: n counts down from 96 and the first slot with Be_flg 0 is taken (0xFF when none)
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == 0)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = 0x4000;
    pEsp->Wk_no = 0;
    pEsp->Padd0 = 0;
    ESP_WORD(pEsp->Id) = (tp << 16) + id;    // Id, Id2 = 0, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = ((ESP_DATA_HDR*)pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y;
    ESP_WORD(pEsp->Mov_x) = 0;
    ESP_WORD(pEsp->Mov_z) = (ULONG)((ESP_DATA_HDR*)pData)->Tpage << 16;
    if (svec != NULL)
    {
        ESP_WORD(pEsp->Hot_x) = ((ULONG*)svec)[0];
        ESP_WORD(pEsp->Hot_z) = ((ULONG*)svec)[1];
    }
    else
    {
        ESP_WORD(pEsp->Hot_x) = 0;
        ESP_WORD(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(((ESP_DATA_HDR*)pData)->Clut + (tp >> 3) * 0x40);
    ESP_WORD(pEsp->Pos_x) = 0;
    ESP_WORD(pEsp->Pos_z) = bit << 16;    // Pos_z = 0, Mag = low half of bit
    ESP_WORD(pEsp->Old_x) = 0;
    ESP_WORD(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    ESP_WORD(pEsp->Cdir_x) = 0;
    ESP_WORD(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE*)((ESP_DATA_HDR*)pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    ESP_MSEQ_COPY(pEsp);

    // pEsp is reused for the child slots. One child per remaining move group; the free-slot search continues
    // downward from the parent's slot (0xFE when the pool runs out). Be_flg and Padd0 are stored first and
    // overwritten by the body copy below.
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == 0)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = 0x4000;
        pEsp->Padd0 = 0;
        *(ESP_BODY_W*)&pEsp->Be_flg = *pSrc;
        pEsp->Wk_no = (UCHAR)slot;
        pGrp = pMove;
        j = nseq;
        do
        {
            j--;
            pGrp += (*pGrp & 0xFFFF) * 6 + 1;
        } while (j != 0);
        pGrp++;
        pEsp->pMoveseq = (MSEQUENCE*)pGrp;
        ESP_MSEQ_COPY(pEsp);
    }
    return (UCHAR)slot;
}

UCHAR Esp_kill(UCHAR id, UCHAR tp, MATRIX* pmat)
{
    ULONG wk_no;    // pool index being scanned
    ESP_WORK* pEsp;   // pool slot being examined or cleared

    if (pmat != NULL)
    {
        for (wk_no = 0; wk_no < 96; wk_no++)
        {
            pEsp = &Esp[wk_no];
            if (pEsp->Id == id && pEsp->Type == tp && pEsp->pMat == pmat)
            {
                pEsp->Routine1 = 0;
                pEsp->Routine0 = 0;
                pEsp->Be_flg = 0;
            }
        }
    }
    else
    {
        for (wk_no = 0; wk_no < 96; wk_no++)
        {
            pEsp = &Esp[wk_no];
            if (pEsp->Id == id && pEsp->Type == tp)
            {
                pEsp->Routine1 = 0;
                pEsp->Routine0 = 0;
                pEsp->Be_flg = 0;
            }
        }
    }
}

UCHAR Esp_kill2(ULONG id2)
{
    ESP_WORK* pEsp;   // pool slot being examined or cleared
    ESP_WORK* pEsp_end;   // last pool slot (Esp[95]); loop terminator

    pEsp_end = &Esp[95];

    pEsp = Esp - 1;
    do
    {
        pEsp++;
        if (pEsp->Id2 == id2)
        {
            pEsp->Be_flg = pEsp->Routine0 = pEsp->Routine1 = 0;
        }
    } while (pEsp != pEsp_end);
}

VOID Esp_die(VOID)
{
    ULONG flg;            // 1 = kill this slot, 0 = keep it
    ESP_WORK* pEsp;   // pool slot being examined or cleared
    ESP_WORK* pEsp_end;   // last pool slot (Esp[95]); loop terminator

    pEsp_end = &Esp[95];

    pEsp = Esp - 1;
    do
    {
        pEsp++;
        flg = 1;
        if (pEsp->Id == 0)
        {
            flg = 0;
        }
        else if (pEsp->Id == 5)
        {
            if (pEsp->Type == 2)
            {
                flg = 0;
            }

            if (pEsp->Type == 3)
            {
                flg = 0;
            }
        }

        if (flg)
        {
            pEsp->Be_flg = pEsp->Routine0 = pEsp->Routine1 = 0;
        }
    } while (pEsp != pEsp_end);
}

VOID Esp_kill_all(VOID)
{
    ESP_WORK* pEsp;   // pool slot being examined or cleared
    ESP_WORK* pEsp_end;   // last pool slot (Esp[95]); loop terminator

    pEsp_end = &Esp[95];

    pEsp = Esp - 1;
    do
    {
        pEsp++;
        pEsp->Routine1 = 0;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
    } while (pEsp != pEsp_end);
}

UCHAR Esp_ctrl(UCHAR id, UCHAR tp, USHORT rtn, MATRIX* pmat)
{
    ULONG i;    // pool index being scanned
    ESP_WORK* pEsp;   // pool slot being examined or cleared

    if (pmat != NULL)
    {
        for (i = 0; i < 96; i++)
        {
            pEsp = &Esp[i];
            if (pEsp->Id == id && pEsp->Type == tp && pEsp->pMat == pmat)
            {
                pEsp->Routine0 = (UCHAR)rtn;
            }
        }
    }
    else
    {
        for (i = 0; i < 96; i++)
        {
            pEsp = &Esp[i];
            if (pEsp->Id == id && pEsp->Type == tp)
            {
                pEsp->Routine0 = (UCHAR)rtn;
            }
        }
    }
}

ULONG Esp_ctrl2(USHORT wk_no, USHORT rtn)
{
    Esp[wk_no].Routine0 = (UCHAR)rtn;
    return wk_no * sizeof(ESP_WORK);
}

UCHAR Esp_ctrl3(UCHAR id, UCHAR tp, USHORT magx, USHORT sinx, MATRIX* pmat)
{
    BOOL moreSlots;   // loop-continue flag (index still below 0x60); also the return value
    ULONG wk_no;    // pool index being scanned

    if (pmat != (MATRIX*)0x0)
    {
        wk_no = 0;
        do
        {
            if ((Esp + wk_no)->Id == id)
            {
                if ((Esp + wk_no)->Type == tp)
                {
                    if ((Esp + wk_no)->pMat == pmat)
                    {
                        (Esp + wk_no)->Transx = magx;
                        (Esp + wk_no)->Free2 = (UCHAR)sinx;
                    }
                }
            }
            wk_no++;
            moreSlots = wk_no < 0x60;
        } while (moreSlots);
    }
    else
    {
        wk_no = 0;
        do
        {
            if ((Esp + wk_no)->Id == id)
            {
                if ((Esp + wk_no)->Type == tp)
                {
                    (Esp + wk_no)->Transx = magx;
                    (Esp + wk_no)->Free2 = (UCHAR)sinx;
                }
            }
            wk_no++;
            moreSlots = wk_no < 0x60;
        } while (moreSlots);
    }
    return moreSlots;
}

UCHAR Esp_ctrl4(UCHAR id, UCHAR tp, USHORT magy, USHORT siny, MATRIX* pmat)
{
    BOOL moreSlots;   // loop-continue flag (index still below 0x60); also the return value
    ULONG wk_no;    // pool index being scanned

    if (pmat != (MATRIX*)0x0)
    {
        wk_no = 0;
        do
        {
            if ((Esp + wk_no)->Id == id)
            {
                if ((Esp + wk_no)->Type == tp)
                {
                    if ((Esp + wk_no)->pMat == pmat)
                    {
                        (Esp + wk_no)->Transy = magy;
                        (Esp + wk_no)->Free3 = siny;
                    }
                }
            }
            wk_no++;
            moreSlots = wk_no < 0x60;
        } while (moreSlots);
    }
    else
    {
        wk_no = 0;
        do
        {
            if ((Esp + wk_no)->Id == id)
            {
                if ((Esp + wk_no)->Type == tp)
                {
                    (Esp + wk_no)->Transy = magy;
                    (Esp + wk_no)->Free3 = siny;
                }
            }
            wk_no++;
            moreSlots = wk_no < 0x60;
        } while (moreSlots);
    }
    return moreSlots;
}

VOID Esp_move(VOID)
{
    ESP_WORK* pEsp;   // pool slot being examined or cleared
    ESP_WORK* pBeg = Esp;          // first pool slot
    ESP_WORK* pEnd = &Esp[96];     // one past the last pool slot

    if (G.Stop_flg & 0x10000000)
    {
        // Stop_flg bit 28: only Ids 0x1A, 0x1C, 0x28, 0x15, 0x16 (and 1 in pass 1) run
        pESP = pBeg;
        do
        {
            if (pESP->Id == 0x1A || pESP->Id == 0x1C || pESP->Id == 0x28 || pESP->Id == 0x15 || pESP->Id == 0x16 || pESP->Id == 1)
            {
                pEsp = pESP;
                if ((pEsp->Be_flg & 0x8000) != 0)
                {
                    if (pEsp->Wk_no != 0 && Esp[pEsp->Wk_no].Be_flg == 0)
                    {
                        pEsp->Routine1 = 0;
                        pEsp->Routine0 = 0;
                        pEsp->Be_flg = 0;
                    }
                    ESP_TBLJ_CALL(pESP->Routine0);
                }
            }
        } while (++pESP < pEnd);
        pESP = pBeg;
        do
        {
            if (pESP->Id == 0x1A || pESP->Id == 0x1C || pESP->Id == 0x28 || pESP->Id == 0x15 || pESP->Id == 0x16)
            {
                pEsp = pESP;
                if ((pEsp->Be_flg & 0x4000) != 0)
                {
                    pEsp->Be_flg = 0xA003;
                    ESP_TBLJ_CALL(pEsp->Routine0);
                }
                if ((pESP->Be_flg & 0x8000) != 0)
                {
                    Esp_pos(0);
                }
            }
        } while (++pESP < pEnd);
    }
    else
    {
        // pass 1: slots with Be_flg bit 15 run Routine0 (clear if the parent is dead)
        pESP = pBeg;
        do
        {
            pEsp = pESP;
            if ((pEsp->Be_flg & 0x8000) != 0)
            {
                if (pEsp->Wk_no != 0 && Esp[pEsp->Wk_no].Be_flg == 0)
                {
                    pEsp->Routine1 = 0;
                    pEsp->Routine0 = 0;
                    pEsp->Be_flg = 0;
                }
                ESP_TBLJ_CALL(pESP->Routine0);
            }
        } while (++pESP < pEnd);
        // pass 2: bit 14 runs Routine0 with Be_flg = 0xA003; bit 15 runs Esp_pos
        pESP = pBeg;
        do
        {
            if ((pESP->Be_flg & 0x4000) != 0)
            {
                pESP->Be_flg = 0xA003;
                ESP_TBLJ_CALL(pESP->Routine0);
            }
            if ((pESP->Be_flg & 0x8000) != 0)
            {
                Esp_pos(0);
            }
        } while (++pESP < pEnd);
    }
}

VOID Esp_pos(LONG Run_rtn0)
{
    SSEQUENCE* pAnm;   // animation step being entered

    if (Run_rtn0 != 0)
    {
        ESP_TBLJ_CALL(pESP->Routine0);
    }

    Esp_pos_matrix();

    ESP_TBLJ_CALL(pESP->Routine1);
    if ((pESP->Be_flg & 2) != 0)
    {
        pESP->Mov_x = (SHORT)(pESP->Mov_x + pESP->Speed_x);
        pESP->Mov_y = (SHORT)(pESP->Mov_y + pESP->Speed_y);
        pESP->Mov_z = (SHORT)(pESP->Mov_z + pESP->Speed_z);

        pESP->Speed_x = (SHORT)(pESP->Speed_x + (SCHAR)pESP->Add_x);
        pESP->Speed_y = (SHORT)(pESP->Speed_y + (SCHAR)pESP->Add_y);
        pESP->Speed_z = (SHORT)(pESP->Speed_z + (SCHAR)pESP->Add_z);
    }

    if ((pESP->Be_flg & 1) != 0)
    {
        if (pESP->Anm_time == 0)
        {
            pESP->Anm_cnt = (UCHAR)(pESP->Anm_cnt + (pESP->Be_flg & 1));
            pAnm = &pESP->pAnmseq[pESP->Anm_cnt];

            if (pAnm->Time == 0)
            {
                if (pAnm->pGp == 0)
                {
                    pESP->Be_flg = pESP->Routine0 = pESP->Routine1 = 0;
                }
            }
            else if (pAnm->Time == 0xFF)
            {
                pESP->Anm_cnt = pAnm->pGp;
                pAnm = pESP->pAnmseq;
                pAnm += pESP->Anm_cnt;
            }

            pESP->Anm_time = pAnm->Time;
        }
        pESP->Anm_time = (UCHAR)(pESP->Anm_time - 1);
    }
}

VOID Esp_pos_matrix(VOID)
{
    if ((pESP->Be_flg & 0x800) != 0)
    {
        *(MATRIX*)pESP->m = *pESP->pMat;
    }

    *ESP_PM_MATW = GsIDMATRIX;

    ESP_WORD(pESP->Old_x) = ESP_WORD(pESP->Pos_x);
    pESP->Old_z = pESP->Pos_z;

    if (pESP->Be_flg & 0x400)
    {
        gte_SetRotMatrix(ESP_PM_MATW);
        gte_ldv0((SVECTOR*)&pESP->Mov_x);
        gte_rtv0();
        gte_stlvnl(ESP_PM_VRES);
        ESP_PM_TMP->vx = (SHORT)(pESP->Hot_x + ESP_PM_VRES->vx);
        ESP_PM_TMP->vy = (SHORT)(pESP->Hot_y + ESP_PM_VRES->vy);
        ESP_PM_TMP->vz = (SHORT)(pESP->Hot_z + ESP_PM_VRES->vz);

        gte_SetRotMatrix((MATRIX*)pESP->m);
        gte_ldv0(ESP_PM_TMP);
        gte_rtv0();
        gte_stlvnl(ESP_PM_VRES);
        pESP->Pos_x = (SHORT)(pESP->t[0] + ESP_PM_VRES->vx);
        pESP->Pos_y = (SHORT)(pESP->t[1] + ESP_PM_VRES->vy);
        pESP->Pos_z = (SHORT)(pESP->t[2] + ESP_PM_VRES->vz);
    }
    else
    {
        RotMatrixY(pESP->DirY, ESP_PM_MATW);
        gte_SetRotMatrix(ESP_PM_MATW);
        gte_ldv0((SVECTOR*)&pESP->Mov_x);
        gte_rtv0();
        gte_stlvnl(ESP_PM_VRES);
        pESP->Pos_x = (SHORT)ESP_PM_VRES->vx;
        pESP->Pos_y = (SHORT)ESP_PM_VRES->vy;
        pESP->Pos_z = (SHORT)ESP_PM_VRES->vz;

        gte_SetRotMatrix((MATRIX*)pESP->m);
        gte_ApplyRotMatrix((SVECTOR*)&pESP->Hot_x, ESP_PM_VRES);
        pESP->Pos_x = (SHORT)(pESP->Pos_x + (pESP->t[0] + ESP_PM_VRES->vx));
        pESP->Pos_y = (SHORT)(pESP->Pos_y + (pESP->t[1] + ESP_PM_VRES->vy));
        pESP->Pos_z = (SHORT)(pESP->Pos_z + (pESP->t[2] + ESP_PM_VRES->vz));
    }
}
