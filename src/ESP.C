/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ESP.C
 */

#define _ESP_C_

#include "TYPES.H"
#include <GTEMAC.H>
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <STRINGS.H>
#include "ESP.H"
#include "CD.H"
#include "ESP_R.H"
#include "MAIN.H"
#include "ROOM.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_STOP.H"

// routine table, indexed by ESP_RTN_*
CODE_PTR Esp_tblj[96] =
{
    Esp_00,    // 0 //
    Esp_01,    // 1 //
    Esp_02,    // 2 //
    Esp_03,    // 3 //
    Esp_04,    // 4 //
    Esp_05,    // 5 //
    Esp_06,    // 6 //
    Esp_07,    // 7 //
    Esp_08,    // 8 //
    Esp_09,    // 9 //
    Esp_0a,    // 10 //
    Esp_0b,    // 11 //
    Esp_0c,    // 12 //
    Esp_0d,    // 13 //
    Esp_0e,    // 14 //
    Esp_0f,    // 15 //
    Esp_10,    // 16 //
    Esp_11,    // 17 //
    Esp_12,    // 18 //
    Esp_13,    // 19 //
    Esp_14,    // 20 //
    Esp_15,    // 21 //
    Esp_16,    // 22 //
    Esp_17,    // 23 //
    Esp_18,    // 24 //
    Esp_19,    // 25 //
    Esp_1a,    // 26 //
    Esp_1b,    // 27 //
    Esp_1c,    // 28 //
    Esp_1d,    // 29 //
    Esp_1e,    // 30 //
    Esp_1f,    // 31 //
    Esp_20,    // 32 //
    Esp_21,    // 33 //
    Esp_22,    // 34 //
    Esp_23,    // 35 //
    Esp_24,    // 36 //
    Esp_25,    // 37 //
    Esp_26,    // 38 //
    Esp_27,    // 39 //
    Esp_28,    // 40 //
    Esp_29,    // 41 //
    Esp_2a,    // 42 //
    Esp_2b,    // 43 //
    Esp_2c,    // 44 //
    Esp_2d,    // 45 //
    Esp_2e,    // 46 //
    Esp_2f,    // 47 //
    Esp_30,    // 48 //
    Esp_31,    // 49 //
    Esp_32,    // 50 //
    Esp_33,    // 51 //
    Esp_34,    // 52 //
    Esp_35,    // 53 //
    Esp_36,    // 54 //
    Esp_37,    // 55 //
    Esp_38,    // 56 //
    Esp_39,    // 57 //
    Esp_3a,    // 58 //
    Esp_3b,    // 59 //
    Esp_3c,    // 60 //
    Esp_3d,    // 61 //
    Esp_3e,    // 62 //
    Esp_3f,    // 63 //
    Esp_40,    // 64 //
    Esp_41,    // 65 //
    Esp_42,    // 66 //
    Esp_43,    // 67 //
    Esp_44,    // 68 //
    Esp_45,    // 69 //
    Esp_46,    // 70 //
    Esp_47,    // 71 //
    Esp_48,    // 72 //
    Esp_49,    // 73 //
    Esp_4a,    // 74 //
    Esp_4b,    // 75 //
    Esp_4c,    // 76 //
    Esp_4d,    // 77 //
    Esp_4e,    // 78 //
    Esp_4f,    // 79 //
    Esp_50,    // 80 //
    Esp_51,    // 81 //
    Esp_52,    // 82 //
    Esp_53,    // 83 //
    Esp_54,    // 84 //
    Esp_55,    // 85 //
    Esp_56,    // 86 //
    Esp_57,    // 87 //
    Esp_58,    // 88 //
    Esp_59,    // 89 //
    Esp_5a,    // 90 //
    Esp_5b,    // 91 //
    Esp_5c,    // 92 //
    Esp_5d,    // 93 //
    Esp_5e,    // 94 //
    Esp_5f,    // 95 //
};

ULONG* pEspdt[64];    // effect data block per id (-1 = not loaded)
ULONG* pEspmv[64];    // effect move table per id (-1 = not loaded)

ESP_WORK Esp[96];     // effect slot pool
ESP_WORK* pESP;       // slot being run
UCHAR Espid[16];      // loaded effect ids: 0..7 CORE00.ESP, 8..15 room (0xFF = unused)

#define EspWork(m) (*(ULONG*)&(m))   // the 4 bytes starting at member m as one ULONG (ESP_WORK is written with word stores)

#define EspCopy(e) do { ((ULONG*)(e))[0] = ((ULONG*)(e)->pMoveseq)[0]; ((ULONG*)(e))[1] = ((ULONG*)(e)->pMoveseq)[1]; ((ULONG*)(e))[2] = ((ULONG*)(e)->pMoveseq)[2]; ((ULONG*)(e))[3] = ((ULONG*)(e)->pMoveseq)[3]; ((ULONG*)(e))[4] = ((ULONG*)(e)->pMoveseq)[4]; ((ULONG*)(e))[5] = ((ULONG*)(e)->pMoveseq)[5]; } while (0)   // copies the 24-byte move entry at pMoveseq into the slot word by word

UCHAR Esp_init_C(VOID)
{
    ULONG D0;            // loop counter, then the byte count read
    ULONG* pCore_end;    // end of the loaded CORE00.ESP, rounded up to a word

    D0 = 96;
    while (D0)
    {
        D0--;
        Esp[D0].Be_flg = ESP_BE_FREE;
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

    D0 = Cd_read(CORE00_ESP, (ULONG*)ESP_CORE_BUF, CD_READ_TASK, (UCHAR*)"CORE00.ESP");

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
    UCHAR cnt0;      // Espid entry
    UINT cnt1;       // slot index, then Espid index (room entries start at 8)
    UCHAR Ret;       // loop flag: Espid index below 0x10
    ULONG* ptr8;     // room effect table head (pEsp_hed)

    for (cnt1 = 96; cnt1 != 0; )
    {
        cnt1--;
        Esp[cnt1].Be_flg = ESP_BE_FREE;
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

    // only when the room has effect data (first word is not the 0xFFFFFFFF end mark)
    ptr8 = (G.pRoom)->pEsp_hed;
    if (ptr8 != NULL && *ptr8 != 0xFFFFFFFF)
    {
        Esp_data_set0((UCHAR*)ptr8, (G.pRoom)->pEsp_end, (ULONG)ptr8, 8);
        Esp_data_set1((G.pRoom)->pEsp_tim_end, (G.pRoom)->pEsp_tim);
    }
}

UCHAR Esp_data_set0(UCHAR* ptr8, ULONG* ptr32, ULONG addr, ULONG type)
{
    ULONG D0;       // first word of the data block, then its low half (animation entry count)
    ULONG D1;       // high half (sprite group count)
    ULONG id;       // effect id
    ULONG cnt0;     // table entry index
    ULONG addres;   // address of the data block, then of the move table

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

static VOID Esp_data_set1(ULONG* plong, ULONG* ptr)
{
    ULONG D0;               // TIM index
    ULONG D1;               // TIM address, then the sprite group count
    ULONG colSlot;          // VRAM column (64-pixel units) of the current TIM, counting down from 15
    ULONG vramy;            // next free y in the column
    ULONG cluty;            // CLUT row in VRAM, from 0x1E0
    ULONG* pU32;            // data block of the effect owning the TIM
    SPRITEGp* pSpgp;        // sprite group walked to add vramy to V
    TIM_IMAGE Tim;          // current TIM
    ULONG* pTimadr[8];      // TIM addresses, from the offsets read backwards from plong

    D0 = 0;
    do
    {
        plong--;
        D1 = (ULONG)ptr + *plong;
        pTimadr[D0] = (ULONG*)D1;
        D0++;
    } while (D0 < 8);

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

        // next column to the left when the TIM would run past 256 lines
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

        EspData(pU32)->Clut = GetClut(0x120, cluty);

        *(CHAR*)&EspData(pU32)->Tpage = (CHAR)GetTPage(0, 0, Tim.prect->x, Tim.prect->y);

        pSpgp = (SPRITEGp*)((EspData(pU32)->Ndat << 3) + (ULONG)pU32);

        D1 = EspData(pU32)->Unk_02;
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

UCHAR Esp_call(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec)
{
    ULONG id = bit >> ESP_ID_SHIFT;               // effect id
    ULONG tp = (UCHAR)(bit >> ESP_TYPE_SHIFT);    // type byte
    ULONG* pData;                                 // effect data block
    ULONG* pMove;                                 // move table of the type, then its first group
    ULONG nseq;                                   // number of move groups (one slot each)
    ULONG sprg_ofs;                               // sprite group list offset from pData, in halfwords
    ESP_WORK* pEsp;                               // slot being filled
    ULONG* pGrp;                                  // move group of the child
    LONG slot;                                    // parent slot index
    LONG n;                                       // free-slot search index
    ULONG j;                                      // group skip counter
    ESP_BODY_W* pSrc;                             // parent body (Be_flg on)
    UCHAR* pBody0;                                // &Esp[0].Be_flg

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & ESP_TYPE_MOVE))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // skip the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;

    // first free slot, searching down from the top
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == ESP_BE_FREE)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = ESP_BE_SPAWN;
    pEsp->Wk_no = ESP_WK_ROOT;
    pEsp->Padd0 = 0;
    EspWork(pEsp->Id) = (tp << 16) + id;    // Id, Id2 = 0, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = EspData(pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y;
    EspWork(pEsp->Mov_x) = 0;
    EspWork(pEsp->Mov_z) = (ULONG)EspData(pData)->Tpage << 16;
    if (svec != NULL)
    {
        EspWork(pEsp->Hot_x) = ((ULONG*)svec)[0];
        EspWork(pEsp->Hot_z) = ((ULONG*)svec)[1];
    }
    else
    {
        EspWork(pEsp->Hot_x) = 0;
        EspWork(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(EspData(pData)->Clut + (tp >> ESP_TYPE_CLUT_SHIFT) * 0x40);
    EspWork(pEsp->Pos_x) = 0;
    EspWork(pEsp->Pos_z) = bit << 16;    // Pos_z = 0, Mag = low half of bit
    EspWork(pEsp->Old_x) = 0;
    EspWork(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    EspWork(pEsp->Cdir_x) = 0;
    EspWork(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE*)EspData(pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    EspCopy(pEsp);

    // one child per remaining move group, searched below the parent's slot (0xFE when none is free);
    // the Be_flg/Padd0 stores precede the body copy that overwrites them
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == ESP_BE_FREE)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = ESP_BE_SPAWN;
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
        EspCopy(pEsp);
    }
    return (UCHAR)slot;
}

UCHAR Esp_call3D(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec, SVECTOR* dsv)
{
    ULONG id = bit >> ESP_ID_SHIFT;               // effect id
    ULONG tp = (UCHAR)(bit >> ESP_TYPE_SHIFT);    // type byte
    ULONG* pData;                                 // effect data block
    ULONG* pMove;                                 // move table of the type, then its first group
    ULONG nseq;                                   // number of move groups (one slot each)
    ULONG sprg_ofs;                               // sprite group list offset from pData, in halfwords
    ESP_WORK* pEsp;                               // slot being filled
    ULONG* pGrp;                                  // move group of the child
    LONG slot;                                    // parent slot index
    LONG n;                                       // free-slot search index
    ULONG j;                                      // group skip counter
    ESP_BODY_W* pSrc;                             // parent body (Be_flg on)
    UCHAR* pBody0;                                // &Esp[0].Be_flg

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & ESP_TYPE_MOVE))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // skip the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;

    // first free slot, searching down from the top
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == ESP_BE_FREE)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = ESP_BE_SPAWN;
    pEsp->Wk_no = ESP_WK_ROOT;
    pEsp->Padd0 = 0;
    EspWork(pEsp->Id) = (tp << 16) + id;    // Id, Id2 = 0, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = EspData(pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y;
    EspWork(pEsp->Mov_x) = 0;
    EspWork(pEsp->Mov_z) = (ULONG)EspData(pData)->Tpage << 16;
    if (svec != NULL)
    {
        EspWork(pEsp->Hot_x) = ((ULONG*)svec)[0];
        EspWork(pEsp->Hot_z) = ((ULONG*)svec)[1];
    }
    else
    {
        EspWork(pEsp->Hot_x) = 0;
        EspWork(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(EspData(pData)->Clut + (tp >> ESP_TYPE_CLUT_SHIFT) * 0x40);
    EspWork(pEsp->Pos_x) = 0;
    EspWork(pEsp->Pos_z) = bit << 16;    // Pos_z = 0, Mag = low half of bit
    EspWork(pEsp->Old_x) = 0;
    EspWork(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    EspWork(pEsp->Cdir_x) = 0;
    EspWork(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE*)EspData(pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    EspCopy(pEsp);
    EspWork(pEsp->Cdir_x) = *(ULONG*)dsv;
    pEsp->Cdir_z = ((USHORT*)dsv)[2];

    // one child per remaining move group, searched below the parent's slot (0xFE when none is free);
    // the Be_flg/Padd0 stores precede the body copy that overwrites them
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == ESP_BE_FREE)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = ESP_BE_SPAWN;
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
        EspCopy(pEsp);
        EspWork(pEsp->Cdir_x) = *(ULONG*)dsv;
        pEsp->Cdir_z = ((USHORT*)dsv)[2];
    }
    return (UCHAR)slot;
}

UCHAR Esp_call3D2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec, SVECTOR* dsv)
{
    ULONG id = bit >> ESP_ID_SHIFT;               // effect id
    ULONG tp = (UCHAR)(bit >> ESP_TYPE_SHIFT);    // type byte
    ULONG* pData;                                 // effect data block
    ULONG* pMove;                                 // move table of the type, then its first group
    ULONG nseq;                                   // number of move groups (one slot each)
    ULONG sprg_ofs;                               // sprite group list offset from pData, in halfwords
    ESP_WORK* pEsp;                               // slot being filled
    ULONG* pGrp;                                  // move group of the child
    LONG slot;                                    // parent slot index
    LONG n;                                       // free-slot search index
    ULONG j;                                      // group skip counter
    ESP_BODY_W* pSrc;                             // parent body (Be_flg on)
    UCHAR* pBody0;                                // &Esp[0].Be_flg

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & ESP_TYPE_MOVE))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // skip the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;

    // first free slot, searching down from the top
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == ESP_BE_FREE)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = ESP_BE_SPAWN;
    pEsp->Wk_no = ESP_WK_ROOT;
    pEsp->Padd0 = 0;
    EspWork(pEsp->Id) = id + ((dir_y_id2 << 8) & 0xFFFF) + (tp << 16);    // Id, Id2 = low byte of dir_y_id2, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = EspData(pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y_id2 >> 16;
    EspWork(pEsp->Mov_x) = 0;
    EspWork(pEsp->Mov_z) = (ULONG)EspData(pData)->Tpage << 16;
    if (svec != NULL)
    {
        EspWork(pEsp->Hot_x) = ((ULONG*)svec)[0];
        EspWork(pEsp->Hot_z) = ((ULONG*)svec)[1];
    }
    else
    {
        EspWork(pEsp->Hot_x) = 0;
        EspWork(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(EspData(pData)->Clut + (tp >> ESP_TYPE_CLUT_SHIFT) * 0x40);
    EspWork(pEsp->Pos_x) = 0;
    EspWork(pEsp->Pos_z) = bit << 16;    // Pos_z = 0, Mag = low half of bit
    EspWork(pEsp->Old_x) = 0;
    EspWork(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    EspWork(pEsp->Cdir_x) = 0;
    EspWork(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE*)EspData(pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    EspCopy(pEsp);
    EspWork(pEsp->Cdir_x) = *(ULONG*)dsv;
    pEsp->Cdir_z = ((USHORT*)dsv)[2];

    // one child per remaining move group, searched below the parent's slot (0xFE when none is free);
    // the Be_flg/Padd0 stores precede the body copy that overwrites them
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == ESP_BE_FREE)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = ESP_BE_SPAWN;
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
        EspCopy(pEsp);
        EspWork(pEsp->Cdir_x) = *(ULONG*)dsv;
        pEsp->Cdir_z = ((USHORT*)dsv)[2];
    }
    return (UCHAR)slot;
}

UCHAR Esp_call2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec)
{
    ULONG id = bit >> ESP_ID_SHIFT;               // effect id
    ULONG tp = (UCHAR)(bit >> ESP_TYPE_SHIFT);    // type byte
    ULONG* pData;                                 // effect data block
    ULONG* pMove;                                 // move table of the type, then its first group
    ULONG nseq;                                   // number of move groups (one slot each)
    ULONG sprg_ofs;                               // sprite group list offset from pData, in halfwords
    ESP_WORK* pEsp;                               // slot being filled
    ULONG* pGrp;                                  // move group of the child
    LONG slot;                                    // parent slot index
    LONG n;                                       // free-slot search index
    ULONG j;                                      // group skip counter
    ESP_BODY_W* pSrc;                             // parent body (Be_flg on)
    UCHAR* pBody0;                                // &Esp[0].Be_flg

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & ESP_TYPE_MOVE))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // skip the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;

    // first free slot, searching down from the top
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == ESP_BE_FREE)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = ESP_BE_SPAWN;
    pEsp->Wk_no = ESP_WK_ROOT;
    pEsp->Padd0 = 0;
    EspWork(pEsp->Id) = id + ((dir_y_id2 << 8) & 0xFFFF) + (tp << 16);    // Id, Id2 = low byte of dir_y_id2, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = EspData(pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y_id2 >> 16;
    EspWork(pEsp->Mov_x) = 0;
    EspWork(pEsp->Mov_z) = (ULONG)EspData(pData)->Tpage << 16;
    if (svec != NULL)
    {
        EspWork(pEsp->Hot_x) = ((ULONG*)svec)[0];
        EspWork(pEsp->Hot_z) = ((ULONG*)svec)[1];
    }
    else
    {
        EspWork(pEsp->Hot_x) = 0;
        EspWork(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(EspData(pData)->Clut + (tp >> ESP_TYPE_CLUT_SHIFT) * 0x40);
    EspWork(pEsp->Pos_x) = 0;
    EspWork(pEsp->Pos_z) = bit << 16;    // Pos_z = 0, Mag = low half of bit
    EspWork(pEsp->Old_x) = 0;
    EspWork(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    EspWork(pEsp->Cdir_x) = 0;
    EspWork(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE*)EspData(pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    EspCopy(pEsp);

    // one child per remaining move group, searched below the parent's slot (0xFE when none is free);
    // the Be_flg/Padd0 stores precede the body copy that overwrites them
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == ESP_BE_FREE)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = ESP_BE_SPAWN;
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
        EspCopy(pEsp);
    }
    return (UCHAR)slot;
}

UCHAR Esp_call3(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec)
{
    ULONG id = bit >> ESP_ID_SHIFT;               // effect id
    ULONG tp = (UCHAR)(bit >> ESP_TYPE_SHIFT);    // type byte
    ULONG* pData;                                 // effect data block
    ULONG* pMove;                                 // move table of the type, then its first group
    ULONG nseq;                                   // number of move groups (one slot each)
    ULONG sprg_ofs;                               // sprite group list offset from pData, in halfwords
    ESP_WORK* pEsp;                               // slot being filled
    ULONG* pGrp;                                  // move group of the child
    LONG slot;                                    // parent slot index
    LONG n;                                       // free-slot search index
    ULONG j;                                      // group skip counter
    ESP_BODY_W* pSrc;                             // parent body (Be_flg on)
    UCHAR* pBody0;                                // &Esp[0].Be_flg

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & ESP_TYPE_MOVE))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // skip the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;

    // first free slot, searching down from the top
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == ESP_BE_FREE)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = ESP_BE_PENDING;
    pEsp->Wk_no = ESP_WK_ROOT;
    pEsp->Padd0 = 0;
    EspWork(pEsp->Id) = (tp << 16) + id;    // Id, Id2 = 0, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = EspData(pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y;
    EspWork(pEsp->Mov_x) = 0;
    EspWork(pEsp->Mov_z) = (ULONG)EspData(pData)->Tpage << 16;
    if (svec != NULL)
    {
        EspWork(pEsp->Hot_x) = ((ULONG*)svec)[0];
        EspWork(pEsp->Hot_z) = ((ULONG*)svec)[1];
    }
    else
    {
        EspWork(pEsp->Hot_x) = 0;
        EspWork(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(EspData(pData)->Clut + (tp >> ESP_TYPE_CLUT_SHIFT) * 0x40);
    EspWork(pEsp->Pos_x) = 0;
    EspWork(pEsp->Pos_z) = bit << 16;    // Pos_z = 0, Mag = low half of bit
    EspWork(pEsp->Old_x) = 0;
    EspWork(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    EspWork(pEsp->Cdir_x) = 0;
    EspWork(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE*)EspData(pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    EspCopy(pEsp);

    // one child per remaining move group, searched below the parent's slot (0xFE when none is free);
    // the Be_flg/Padd0 stores precede the body copy that overwrites them
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == ESP_BE_FREE)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = ESP_BE_PENDING;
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
        EspCopy(pEsp);
    }
    return (UCHAR)slot;
}

UCHAR Esp_kill(UCHAR id, UCHAR tp, MATRIX* pmat)
{
    ULONG wk_no;     // slot index
    ESP_WORK* pEsp;  // slot being tested

    if (pmat != NULL)
    {
        for (wk_no = 0; wk_no < 96; wk_no++)
        {
            pEsp = &Esp[wk_no];
            if (pEsp->Id == id && pEsp->Type == tp && pEsp->pMat == pmat)
            {
                pEsp->Routine1 = ESP_RTN_NONE;
                pEsp->Routine0 = ESP_RTN_NONE;
                pEsp->Be_flg = ESP_BE_FREE;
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
                pEsp->Routine1 = ESP_RTN_NONE;
                pEsp->Routine0 = ESP_RTN_NONE;
                pEsp->Be_flg = ESP_BE_FREE;
            }
        }
    }
}

UCHAR Esp_kill2(ULONG id2)
{
    ESP_WORK* pEsp;      // slot being tested
    ESP_WORK* pEsp_end;  // &Esp[95], loop end

    pEsp_end = &Esp[95];

    pEsp = Esp - 1;
    do
    {
        pEsp++;
        if (pEsp->Id2 == id2)
        {
            pEsp->Be_flg = pEsp->Routine0 = pEsp->Routine1 = ESP_BE_FREE;   // 0 is also ESP_RTN_NONE for Routine0/1
        }
    } while (pEsp != pEsp_end);
}

VOID Esp_die(VOID)
{
    ULONG flg;           // 1 = free the slot, 0 = keep it
    ESP_WORK* pEsp;      // slot being tested
    ESP_WORK* pEsp_end;  // &Esp[95], loop end

    pEsp_end = &Esp[95];

    pEsp = Esp - 1;
    do
    {
        pEsp++;
        flg = 1;
        if (pEsp->Id == ESP_ID_BLOOD)
        {
            flg = 0;
        }
        else if (pEsp->Id == ESP_ID_FIRE)
        {
            if (pEsp->Type == ESP_TYPE(2, 0))
            {
                flg = 0;
            }

            if (pEsp->Type == ESP_TYPE(3, 0))
            {
                flg = 0;
            }
        }

        if (flg)
        {
            pEsp->Be_flg = pEsp->Routine0 = pEsp->Routine1 = ESP_BE_FREE;   // 0 is also ESP_RTN_NONE for Routine0/1
        }
    } while (pEsp != pEsp_end);
}

VOID Esp_kill_all(VOID)
{
    ESP_WORK* pEsp;      // slot being tested
    ESP_WORK* pEsp_end;  // &Esp[95], loop end

    pEsp_end = &Esp[95];

    pEsp = Esp - 1;
    do
    {
        pEsp++;
        pEsp->Routine1 = ESP_RTN_NONE;
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
    } while (pEsp != pEsp_end);
}

UCHAR Esp_ctrl(UCHAR id, UCHAR tp, USHORT rtn, MATRIX* pmat)
{
    ULONG i;         // slot index
    ESP_WORK* pEsp;  // slot being tested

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
    BOOL moreSlots;  // loop flag (index below 0x60), also the return value
    ULONG wk_no;     // slot index

    if (pmat != NULL)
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
    BOOL moreSlots;  // loop flag (index below 0x60), also the return value
    ULONG wk_no;     // slot index

    if (pmat != NULL)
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
    ESP_WORK* pEsp;                // slot being tested
    ESP_WORK* pBeg = Esp;          // first slot
    ESP_WORK* pEnd = &Esp[96];     // one past the last slot

    if (StopFlag(STOP_ESP))
    {
        // STOP_ESP: only the Ids below run (ESP_ID_GUNFIRE in pass 1 only)
        pESP = pBeg;
        do
        {
            if (pESP->Id == ESP_ID_SPLASH || pESP->Id == ESP_ID_DROP || pESP->Id == ESP_ID_28 || pESP->Id == ESP_ID_15 || pESP->Id == ESP_ID_16 || pESP->Id == ESP_ID_GUNFIRE)
            {
                pEsp = pESP;
                if ((pEsp->Be_flg & ESP_BE_ACTIVE) != 0)
                {
                    if (pEsp->Wk_no != ESP_WK_ROOT && Esp[pEsp->Wk_no].Be_flg == ESP_BE_FREE)
                    {
                        pEsp->Routine1 = ESP_RTN_NONE;
                        pEsp->Routine0 = ESP_RTN_NONE;
                        pEsp->Be_flg = ESP_BE_FREE;
                    }
                    EspTable(pESP->Routine0);
                }
            }
        } while (++pESP < pEnd);
        pESP = pBeg;
        do
        {
            if (pESP->Id == ESP_ID_SPLASH || pESP->Id == ESP_ID_DROP || pESP->Id == ESP_ID_28 || pESP->Id == ESP_ID_15 || pESP->Id == ESP_ID_16)
            {
                pEsp = pESP;
                if ((pEsp->Be_flg & ESP_BE_PENDING) != 0)
                {
                    pEsp->Be_flg = ESP_BE_SPAWN;
                    EspTable(pEsp->Routine0);
                }
                if ((pESP->Be_flg & ESP_BE_ACTIVE) != 0)
                {
                    Esp_pos(0);
                }
            }
        } while (++pESP < pEnd);
    }
    else
    {
        // pass 1: ESP_BE_ACTIVE slots run Routine0; a slot whose parent is free is cleared first
        pESP = pBeg;
        do
        {
            pEsp = pESP;
            if ((pEsp->Be_flg & ESP_BE_ACTIVE) != 0)
            {
                if (pEsp->Wk_no != ESP_WK_ROOT && Esp[pEsp->Wk_no].Be_flg == ESP_BE_FREE)
                {
                    pEsp->Routine1 = ESP_RTN_NONE;
                    pEsp->Routine0 = ESP_RTN_NONE;
                    pEsp->Be_flg = ESP_BE_FREE;
                }
                EspTable(pESP->Routine0);
            }
        } while (++pESP < pEnd);
        // pass 2: ESP_BE_PENDING slots become ESP_BE_SPAWN and run Routine0, ESP_BE_ACTIVE slots run Esp_pos
        pESP = pBeg;
        do
        {
            if ((pESP->Be_flg & ESP_BE_PENDING) != 0)
            {
                pESP->Be_flg = ESP_BE_SPAWN;
                EspTable(pESP->Routine0);
            }
            if ((pESP->Be_flg & ESP_BE_ACTIVE) != 0)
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
        EspTable(pESP->Routine0);
    }

    Esp_pos_matrix();

    EspTable(pESP->Routine1);
    if ((pESP->Be_flg & ESP_BE_MOVE) != 0)
    {
        pESP->Mov_x = (SHORT)(pESP->Mov_x + pESP->Speed_x);
        pESP->Mov_y = (SHORT)(pESP->Mov_y + pESP->Speed_y);
        pESP->Mov_z = (SHORT)(pESP->Mov_z + pESP->Speed_z);

        pESP->Speed_x = (SHORT)(pESP->Speed_x + (SCHAR)pESP->Add_x);
        pESP->Speed_y = (SHORT)(pESP->Speed_y + (SCHAR)pESP->Add_y);
        pESP->Speed_z = (SHORT)(pESP->Speed_z + (SCHAR)pESP->Add_z);
    }

    if ((pESP->Be_flg & ESP_BE_ANIM) != 0)
    {
        if (pESP->Anm_time == 0)
        {
            pESP->Anm_cnt = (UCHAR)(pESP->Anm_cnt + (pESP->Be_flg & ESP_BE_ANIM));
            pAnm = &pESP->pAnmseq[pESP->Anm_cnt];

            if (pAnm->Time == 0)
            {
                if (pAnm->pGp == 0)
                {
                    pESP->Be_flg = pESP->Routine0 = pESP->Routine1 = ESP_BE_FREE;   // 0 is also ESP_RTN_NONE for Routine0/1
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
    if ((pESP->Be_flg & ESP_BE_FOLLOW) != 0)
    {
        *(MATRIX*)pESP->m = *pESP->pMat;
    }

    *EspMat = GsIDMATRIX;

    EspWork(pESP->Old_x) = EspWork(pESP->Pos_x);
    pESP->Old_z = pESP->Pos_z;

    if (pESP->Be_flg & ESP_BE_LOCAL)
    {
        gte_SetRotMatrix(EspMat);
        gte_ldv0((SVECTOR*)&pESP->Mov_x);
        gte_rtv0();
        gte_stlvnl(EspPos);
        EspOfs->vx = (SHORT)(pESP->Hot_x + EspPos->vx);
        EspOfs->vy = (SHORT)(pESP->Hot_y + EspPos->vy);
        EspOfs->vz = (SHORT)(pESP->Hot_z + EspPos->vz);

        gte_SetRotMatrix((MATRIX*)pESP->m);
        gte_ldv0(EspOfs);
        gte_rtv0();
        gte_stlvnl(EspPos);
        pESP->Pos_x = (SHORT)(pESP->t[0] + EspPos->vx);
        pESP->Pos_y = (SHORT)(pESP->t[1] + EspPos->vy);
        pESP->Pos_z = (SHORT)(pESP->t[2] + EspPos->vz);
    }
    else
    {
        RotMatrixY(pESP->DirY, EspMat);
        gte_SetRotMatrix(EspMat);
        gte_ldv0((SVECTOR*)&pESP->Mov_x);
        gte_rtv0();
        gte_stlvnl(EspPos);
        pESP->Pos_x = (SHORT)EspPos->vx;
        pESP->Pos_y = (SHORT)EspPos->vy;
        pESP->Pos_z = (SHORT)EspPos->vz;

        gte_SetRotMatrix((MATRIX*)pESP->m);
        gte_ApplyRotMatrix((SVECTOR*)&pESP->Hot_x, EspPos);
        pESP->Pos_x = (SHORT)(pESP->Pos_x + (pESP->t[0] + EspPos->vx));
        pESP->Pos_y = (SHORT)(pESP->Pos_y + (pESP->t[1] + EspPos->vy));
        pESP->Pos_z = (SHORT)(pESP->Pos_z + (pESP->t[2] + EspPos->vz));
    }
}
