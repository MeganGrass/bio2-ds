/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SCE_AT.C
 */
#include "DEF\TYPES.H"
#include <LIBCD.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include <STRINGS.H>
#include "GAME.H"
#include "CD.H"
#include "ROOM.H"
#include "SCE_AT.H"
#include "DOOR.H"
#include "EM_SUB.H"
#include "ESP_R.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "OMA.H"
#include "PAD.H"
#include "SCE0.H"
#include "SCE1.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "GAME.H"
#include "PLAYER.H"
#include "PL_WEP.H"
#include "SCE2.H"
#include "DEF\FLAG.H"
#include "DEF\SCENARIO.H"

// AOT handler table, indexed by SCE_AOT.Id
SCE_AT_FUNC Sce_at_jump_tbl[15] =
{
    Nothing,         // 0 //
    Sce_Door,        // 1 //
    Sce_Item,        // 2 //
    Sce_Normal,      // 3 //
    Sce_Message,     // 4 //
    Sce_Event,       // 5 //
    Sce_Flg_chg,     // 6 //
    Sce_Water,       // 7 //
    Sce_Move,        // 8 //
    Sce_Save,        // 9 //
    Sce_Itembox,     // 10 //
    Sce_Damage,      // 11 //
    Sce_Status,      // 12 //
    Sce_Hikidashi,   // 13 //
    Sce_Windows,     // 14 //
};

/*
    AOT ("at" trigger) data layout used by this file:
    SCE_AOT: Id, Type, nFloor, Super, X, Z, W, D, Data[] (header 0x0C)
    4-point AOTs (Type & SCE_POINT4, SCE_AOT2) hold four X/Z pairs from +0x04,
    8 bytes more than X, Z, W, D, so their data starts at +0x14 instead of +0x0C.
    The AOT handlers receive a pointer to the data part.
*/

SCE_AOT* pCAot;          // AOT currently being handled by an at-trigger function
ULONG Old_Fatari;        // F_atari saved before the hit test, restored by Nothing
ULONG Old_Uatari;        // U_atari saved before the hit test, restored by Nothing

ULONG Sce_at_check(ENEMY_WORK* pEm, ULONG attribute, ULONG auto_flg)
{
    SVECTOR Svec;               // forward probe offset (0x26C along Cdir_y)
    VECTOR Vec;                 // probe point in front of the entity (Pos + Svec)
    register ULONG Hit_flg;     // result of the last point/box hit test
    register ULONG i;           // number of live AOT slots visited so far
    register ULONG D0;          // cached G.nSce_aot (live AOT count)
    // [0..1] base x/z, [2..9] four x/z points, or X,Z,W,D in [2..5] for a box
    SHORT Work[10];             // AOT area, base-relative
    register SCE_AOT* pAot;     // AOT currently tested
    ULONG j;                    // index into G.Sce_aot[] (includes empty slots)

    Svec.vx = 0x26C;
    Svec.vz = 0;
    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Vec.vx = Svec.vx + pEm->Pos_x;
    Vec.vz = Svec.vz + pEm->Pos_z;
    G.pEm = pEm;

    D0 = G.nSce_aot;
    i = 0;
    j = 0;
    while (i < D0)
    {
        pCAot = pAot = G.Sce_aot[j];
        j++;
        if (pAot == NULL)
        {
            continue;
        }

        Old_Fatari = G.SaveData.F_atari;
        Old_Uatari = G.SaveData.U_atari;
        i++;

        if (!(pAot->Type & attribute) || (pAot->Type & SCE_MANUAL) != auto_flg)
        {
            continue;
        }

        if (!(pAot->nFloor & 0x80))
        {
            if (pEm->nFloor != pAot->nFloor)
            {
                continue;
            }
        }

        // base position (AOT attached to an object model or an enemy)
        if (pAot->Super & 0x80)
        {
            if (pAot->Super & 0x40)
            {
                Work[0] = G.pEnemy[pAot->Super & 0x3F]->Pos_x;
                Work[1] = G.pEnemy[pAot->Super & 0x3F]->Pos_z;
            }
            else
            {
                Work[0] = G.Ob_model[pAot->Super & 0x3F].Pos_x;
                Work[1] = G.Ob_model[pAot->Super & 0x3F].Pos_z;
            }
        }
        else
        {
            *(LONG*)Work = 0;
        }

        // 4-point area: all four points are relative to the base
        if (pAot->Type & SCE_POINT4)
        {
            Work[2] = Work[0] + ((SCE_AOT2*)pAot)->Xz[0][0];
            Work[3] = Work[1] + ((SCE_AOT2*)pAot)->Xz[0][1];
            Work[4] = Work[0] + ((SCE_AOT2*)pAot)->Xz[1][0];
            Work[5] = Work[1] + ((SCE_AOT2*)pAot)->Xz[1][1];
            Work[6] = Work[0] + ((SCE_AOT2*)pAot)->Xz[2][0];
            Work[7] = Work[1] + ((SCE_AOT2*)pAot)->Xz[2][1];
            Work[8] = Work[0] + ((SCE_AOT2*)pAot)->Xz[3][0];
            Work[9] = Work[1] + ((SCE_AOT2*)pAot)->Xz[3][1];
        }
        else
        {
            // box: only X and Z are relative to the base, W and D are sizes
            Work[2] = Work[0] + pAot->X;
            Work[3] = Work[1] + pAot->Z;
            Work[4] = pAot->W;
            Work[5] = pAot->D;
        }

        if (pAot->Type & SCE_UNDER)
        {
            if (pAot->Type & SCE_POINT4)
            {
                Hit_flg = Hit_ck_point4((VECTOR*)&pEm->Pos_x, (VCUT*)Work);
            }
            else
            {
                Hit_flg = Hit_ck_box((VECTOR*)&pEm->Pos_x, (BOX*)&Work[2]);
            }
            if (Hit_flg != 0)
            {
                G.SaveData.U_atari = j - 1;
                goto hit;
            }
        }

        if (!(pAot->Type & SCE_FRONT))
        {
            continue;
        }

        if (pAot->Type & SCE_POINT4)
        {
            Hit_flg = Hit_ck_point4(&Vec, (VCUT*)Work);
        }
        else
        {
            Hit_flg = Hit_ck_box(&Vec, (BOX*)&Work[2]);
        }
        if (!Hit_flg)
        {
            continue;
        }

        G.SaveData.F_atari = j - 1;
hit:
        if (auto_flg)
        {
            if (!pAot->Id)
            {
                continue;
            }
            pEm->At_sce_no = j - 1;
            // the 4-point data starts at +0x14, after X1,Z1,X2,Z2; SCE_AOT.Data is at +0x0C, so W (+0x08 from Data) gives that address
            if (pAot->Type & SCE_POINT4)
            {
                return Sce_at_jump_tbl[pAot->Id](&((SCE_AOT*)&pAot->Data)->W);
            }
            return Sce_at_jump_tbl[pAot->Id](&pAot->Data);
        }

        pEm->At_sce_no = j - 1;
        if (pAot->Type & SCE_POINT4)
        {
            Sce_at_jump_tbl[pAot->Id](&((SCE_AOT*)&pAot->Data)->W);
        }
        else
        {
            Sce_at_jump_tbl[pAot->Id](&pAot->Data);
        }
    }
    return 0;
}

ULONG Nothing(VOID* pAot)
{
    G.SaveData.F_atari = (SHORT)Old_Fatari;
    G.SaveData.U_atari = (SHORT)Old_Uatari;
    return 0;
}

ULONG Sce_Door(VOID* pAot)
{
    IN_DOOR_WORK* pDoor;    // door AOT data
    tagGLOBAL* pG;          // local alias for global state G
    ULONG Key_type;         // key item required (or DOOR_KEY_TYPE_* special value)
    LONG Key_work;          // Item_work index of the key in inventory, <0 if absent

    pDoor = (IN_DOOR_WORK*)pAot;
    pG = &G;
    if (G.Player.pOn_om != NULL)
    {
        return 0;
    }
    if ((G.Status_flg & (STAT_PLAYER | STAT_SUB_PLAYER)) == (STAT_PLAYER | STAT_SUB_PLAYER) && (G.pEnemy[1]->Be_flg & 1) != 0 && ((*(USHORT*)&G.pEnemy[1]->Free[2]) & 0x2000) != 0)
    {
        Mess_set(0, 0x100, 8, 0xFF000000);
        return 0;
    }
    if ((pDoor->Key_id & 0x80) == 0 || Flg_ck(pG->SaveData.Key_flg, pDoor->Key_id & 0x3F) != 0)
    {
        goto door_enter;
    }
    Key_type = pDoor->Key_type;
    if (Key_type == DOOR_KEY_TYPE_UNLOCK)
    {
        // unlocked from this side
        Mess_set(0, 0x100, 10, 0xFF000000);
        Snd_se_stad(0x2260000, NULL);
        goto door_in;
    }
    if (Key_type == DOOR_KEY_TYPE_LOCKED)
    {
        Snd_se_stad(0x2160000, NULL);
        Mess_set(0, 0x100, 11, 0xFF000000);
        return 0;
    }
    Key_work = Search_item_id(Key_type);
    if (Key_work >= 0)
    {
        // key in inventory: use it
        Moji.Mess_item = (UCHAR)Key_type;
        Mess_set(0, 0x100, 5, 0xFF000000);
        Snd_se_stad(0x2250000, NULL);
        pG->Front_func = Key_lost;
        pG->Front_func_rtn = (UCHAR)(Key_work + 1);
door_in:
        Flg_on(pG->SaveData.Key_flg, pDoor->Key_id & 0x3F);
        return 0;
    }
    Snd_se_stad(0x2160000, NULL);
    Mess_set(0, 0x100, Key_type - 0x4C, 0xFF000000);
    return 0;
door_enter:
    // unlocked: enter
    G.pSce_aot_on = pAot;
    G.Stop_flg |= 0xFF000000;
    Game.Doordemo_flg = DOORDEMO_FADE_OUT;
    return 0;
}

VOID Key_lost(VOID)
{
    static LONG Key_work;   // Item_work index of the key being consumed
    tagGLOBAL* pG = &G;     // local alias for global state G

    if (pG->Front_func_rtn == 0)
    {
        if ((Moji.Mess_flg & 0x80) == 0)
        {
            if ((Moji.Mess_flg & 1) == 0)
            {
                pG->SaveData.Item_work[Key_work].Id = 0;
                pG->SaveData.Item_work[Key_work].Size = 0;
                Sort_item();
            }
            else
            {
                pG->SaveData.Item_work[Key_work].Num = 1;
            }
            pG->Front_func = NULL;
        }
    }
    else
    {
        Key_work = pG->Front_func_rtn - 1;
        if ((Moji.Mess_flg & 0x80) == 0)
        {
            if (--pG->SaveData.Item_work[Key_work].Num == 0)
            {
                Mess_set(0, 0x100, 9, 0xFF000000);
                pG->Stop_flg |= 0xFF000000;
            }
            else
            {
                pG->Front_func = NULL;
            }
            pG->Front_func_rtn = 0;
        }
    }
}

ULONG Sce_Item(VOID* pAot)
{
    SCE_ITEM_DATA* pItem;   // item AOT data

    pItem = (SCE_ITEM_DATA*)pAot;
    G.Get_item_id = Moji.Mess_item = *(UCHAR*)pItem;
    G.pAot_data = pCAot;
    if ((G.System_flg & SYS_ALT_DATA_SET) != 0 && G.Get_item_id == 0x1E)
    {
        pItem->Data1 = 2;
    }
    if ((pItem->Free & ITEM_ACTION_KNEEL) != 0)
    {
        G.Player.Routine_1 = 6;
        G.Player.Routine_2 = 0;
        return 1;
    }
    St.St_type = 2;
    Game.Doordemo_flg = DOORDEMO_FADE_OUT;
    Game.Stop_bak = G.Stop_flg;
    G.Status_flg |= STAT_STATUS_SCREEN;
    return 0;
}

ULONG Sce_Normal(VOID* pAot)
{
    return 0;
}

ULONG Sce_Message(VOID* pAot)
{
    // local declaration without a parameter list, kept for code generation: pDat[1] + 0x300 is
    // passed as a full word, without USHORT narrowing
    LONG Mess_set();
    USHORT* pDat;   // message AOT data passed to Mess_set (3 USHORT words)

    pDat = (USHORT*)pAot;
    Mess_set(0, pDat[1] + 0x300, pDat[0], pDat[2] << 16);
    return 0;
}

ULONG Sce_Event(VOID* pAot)
{
    if ((G.Stop_flg & 0x2000000) == 0)
    {
        Event_exec(((USHORT*)pAot)[0], ((UCHAR*)pAot)[3]);
    }
    return 0;
}

ULONG Sce_Flg_chg(VOID* pAot)
{
    USHORT* pDat;   // flag-change AOT data: [0] flag table, [1] bit number, [2] set/clear
    ULONG* pFlg;    // flag word being modified
    ULONG Bit;      // bit number within the flag table

    pDat = (USHORT*)pAot;
    Bit = pDat[1];
    // the word index is taken from the low byte of the bit number ((Bit & 0xFF) >> 5): bit
    // numbers above 255 wrap into the first eight words of the table. The bit inside the
    // word still uses all of Bit (& 0x1F).
    pFlg = Flg_addr[pDat[0]] + ((UCHAR)Bit >> 5);
    if (pDat[2] != 0)
    {
        *pFlg |= 0x80000000U >> (Bit & 0x1F);
    }
    else
    {
        *pFlg &= ~(0x80000000U >> (Bit & 0x1F));
    }
    return 0;
}

ULONG Sce_Water(VOID* pAot)
{
    G.pEm->Water = ((SHORT*)pAot)[0];
    return 0;
}

ULONG Sce_Move(VOID* pAot)
{
    ENEMY_WORK* pEm;    // entity being moved (G.pEm)
    SHORT* pDat;        // move AOT data: x/y/z displacement

    pDat = (SHORT*)pAot;
    pEm = G.pEm;
    pEm->Pos_x += pDat[0];
    pEm->Pos_y += pDat[1];
    pEm->Pos_z += pDat[2];
    G.pEm->Be_flg |= 0x20000;
    return 0;
}

ULONG Sce_Save(VOID* pAot)
{
    SCE_AOT* pAot2;     // the AOT being handled (pCAot), with its full header

    pAot2 = pCAot;
    G.Back_func = Save_entrance;
    G.Back_func_rtn = 0;
    // the position of this store, before the Stop_bak copy, is kept for code generation;
    // the data is read at +0x0C, also for a four-point AOT
    G.SaveData.Save_area = (UCHAR)pAot2->Data[0];
    Game.Stop_bak = G.Stop_flg;
    G.Stop_flg |= 0xFF000000;
    return 0;
}

VOID Save_entrance(VOID)
{
    register tagGLOBAL* pG = &G;    // local alias for global state G

    switch (pG->Back_func_rtn)
    {
    case 0:
        if (Search_item_id(0x1E) >= 0)
        {
            Mess_set(0, 0x100, 1, 0xFF000000);
            pG->Back_func_rtn = 1;
        }
        else
        {
            pG->Stop_flg = Game.Stop_bak;
            Mess_set(0, 0x100, 0, 0xFF000000);
            pG->Back_func = NULL;
            pG->Back_func_rtn = 0;
        }
        break;
    case 1:
        if ((Moji.Mess_flg & 0x80) == 0)
        {
            if ((Moji.Mess_flg & 1) == 0)
            {
                Game.Doordemo_flg = DOORDEMO_FADE_OUT;
                pG->System_flg |= SYS_SAVE_GAME;
            }
            else
            {
                pG->Stop_flg = Game.Stop_bak;
            }
            pG->Back_func = NULL;
            pG->Back_func_rtn = 0;
        }
        break;
    }
}

ULONG Sce_Itembox(VOID* pAot)
{
    SCE_AOT* pAot2;     // the AOT being handled (pCAot), with its full header
    USHORT* pDat;       // itembox AOT data: [0] lid object no, [1] tpage

    pAot2 = pCAot;
    pDat = pAot2->Data;
    G.Ibox_Futa_no = (UCHAR)pDat[0];
    St.Itembox_tpage = (UCHAR)pDat[1];
    G.Back_func = Item_box_entrance;
    G.Back_func_rtn = 0;
    return 0;
}

VOID Item_box_entrance(VOID)
{
    static SHORT Dir_spd;    // lid rotation speed; frame counter in step 3
    static SHORT Spd_add;    // lid rotation acceleration
    // pointer to the item box OBJ_MODEL_WORK (G.Ob_model[Ibox_Futa_no]); the lid
    // rotation is its Cdir_z.
    static OBJ_MODEL_WORK* pOwork;
    SHORT Old_spd;          // unused; reserves this stack/register slot
    tagGLOBAL* pG = &G;     // local alias for global state G

    switch (pG->Back_func_rtn)
    {
    case 0:
        Dir_spd = 1;
        Spd_add = 3;
        Game.Stop_bak = pG->Stop_flg;
        pG->Stop_flg |= 0x7F000000;
        Snd_se_stad(0x2150000, NULL);
        pG->Back_func_rtn = 1;
        pOwork = &pG->Ob_model[pG->Ibox_Futa_no];
        // fall through
    case 1:
        // lid opening: accelerate
        pOwork->Cdir_z -= Dir_spd;
        Dir_spd += Spd_add;
        if (pOwork->Cdir_z < -399)
        {
            pG->Back_func_rtn = 2;
            // reverses the acceleration; written as a multiply by -1 (not a negation) for
            // code generation
            Spd_add *= -1;
        }
        break;

    case 2:
        // lid opening: decelerate until the speed reaches 0
        pOwork->Cdir_z -= Dir_spd;
        Dir_spd += Spd_add;
        if (Dir_spd > 0)
        {
            break;
        }
        St.St_type = 1;
        Game.Doordemo_flg = DOORDEMO_FADE_OUT;
        Dir_spd = 0;
        pG->Back_func_rtn = 3;
        pG->Status_flg |= STAT_STATUS_SCREEN;
        // fall through
    case 3:
        // wait a few frames, then set the lid angle back to 0
        Dir_spd++;
        if (Dir_spd < 5)
        {
            break;
        }
        pOwork->Cdir_z = 0;
        pG->Back_func_rtn = 0;
        pG->Back_func = NULL;
        break;

    default:
        break;
    }
}

ULONG Sce_Damage(VOID* pAot)
{
    USHORT* pDat;   // damage AOT data: [0] Routine_1 of the hit routine, [1] damage amount
    LONG Dir;       // knockback direction relative to the entity's facing; the centre uses pCAot's X/Z/W/D

    if ((G.pEm->Damage_cnt & 0x80) != 0)
    {
        return 1;
    }
    pDat = (USHORT*)pAot;
    if ((G.pEm->Status_flg & 2) != 0)
    {
        G.pEm->Status_flg &= ~2;
        return 1;
    }
    G.pEm->Damage_cnt |= 0x80;
    G.pEm->Life -= pDat[1];
    if (G.pEm->Life < 0)
    {
        if (G.pEm->Routine_0 != 3)
        {
            G.pEm->Routine_0 = 3;
            G.pEm->Routine_1 = 0;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
    }
    else
    {
        G.pEm->Routine_0 = 2;
        G.pEm->Routine_1 = (UCHAR)pDat[0];
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        Dir = Direction_ck(pCAot->X + (pCAot->W >> 1), pCAot->Z + (pCAot->D >> 1), G.pEm->Pos_x, G.pEm->Pos_z);
        Dir -= G.pEm->Cdir_y;
        G.pEm->Spd_x = 200;
        Add_speedXZ(G.pEm, Dir);
        Pad_vib_set0(4, 0);
        Pad_vib_set1(10, 0x96, 0);
    }
    return 1;
}

ULONG Sce_Status(VOID* pAot)
{
    Game.Doordemo_flg = DOORDEMO_FADE_OUT;
    St.St_type = 0;
    Game.Stop_bak = G.Stop_flg;
    G.Status_flg |= STAT_STATUS_SCREEN;
    return 0;
}

ULONG Sce_Hikidashi(VOID* pAot)
{
    register tagGLOBAL* pG = &G;                // local alias for global state G
    register USHORT* pDat = (USHORT*)pAot;      // drawer AOT data: [0] key flag, [1] item AOT index, [2] cut
    register ULONG* Flg_addr;                   // taken-items flag table for the current stage
    SCE_ITEM_DATA* pItem;                       // item AOT data inside the drawer

    if (!G.Front_func && !G.Player.Damage_cnt && !(G.Status_flg & (STAT_STATUS_SCREEN | STAT_PL_BUSY)) && G.Next_cut_no == G.SaveData.Cut_no)
    {
        // Item_flg (stages 0 to 3) or Item_flg2 (stage 4 and later) records the items already taken
        if (G.SaveData.Stage_no >= 4)
        {
            Flg_addr = pG->SaveData.Item_flg2;
        }
        else
        {
            Flg_addr = pG->SaveData.Item_flg;
        }

        // Data2 of the item AOT is the taken-flag index tested in Flg_addr
        pItem = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
        if (!Flg_ck(Flg_addr, (USHORT)pItem->Data2))
        {
            if (!Flg_ck(pG->SaveData.Key_flg, pDat[0]))
            {
                if (Search_item_id(0x1F) >= 0 || pG->SaveData.Item_work[10].Id == 0x30)
                {
                    pG->pAot_data = pCAot;
                    pG->Front_func_rtn = 1;
                    pG->Front_func = Hikidashi_entrance;
                }
                else
                {
                    Mess_set(0, 0x100, 2, 0xFF000000);
                }
            }
            else
            {
                pG->pAot_data = pCAot;
                Snd_se_stad(0x2280000, NULL);
                pItem = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
                pG->Ob_model[pItem->Om_no].Be_flg |= 0x11;
                Cut_change(pDat[2]);
                Game.Stop_bak = G.Stop_flg;
                G.Stop_flg |= 0xFF000000;
                G.Status_flg |= STAT_PL_BUSY;

                pG->Cccut_next->Xz[0][0] = -32700;
                pG->Cccut_next->Xz[1][0] = -32700;
                pG->Cccut_next->Xz[2][0] = -32600;
                pG->Cccut_next->Xz[3][0] = -32600;
                pG->Cccut_next->Xz[0][1] = -32700;
                pG->Cccut_next->Xz[1][1] = -32600;
                pG->Cccut_next->Xz[2][1] = -32600;
                pG->Cccut_next->Xz[3][1] = -32700;

                pG->Front_func_rtn = 0x23;
                pG->Front_func = Hikidashi_entrance;
            }
        }
        else
        {
            Mess_set(0, 0x100, 4, 0xFF000000);
        }
    }
    return 0;
}

VOID Hikidashi_entrance(VOID)
{
    tagGLOBAL* pG = &G;               // local alias for global state G
    static LONG Key_work;             // Item_work index of the key being consumed
    static SCE_ITEM_DATA* pItem_dat;  // item AOT data inside the drawer
    static SCE_AOT* pAot;             // AOT of the drawer being opened; stored in step 5, never read
    USHORT* pDat;                     // drawer AOT data: [0] key flag, [1] item AOT index

    pDat = pG->pAot_data->Data;
    switch (pG->Front_func_rtn)
    {
    case 0:
        break;

    case 1:
        if (pG->SaveData.Item_work[10].Id == 0x30)
        {
            Moji.Mess_item = 0x30;
        }
        else
        {
            Key_work = Search_item_id(0x1F);
            Moji.Mess_item = 0x1F;
        }
        Mess_set(0, 0x100, 3, 0xFF000000);
        pG->Front_func_rtn = 2;
        break;

    case 2:
        if ((Moji.Mess_flg & 0x80) == 0)
        {
            if ((Moji.Mess_flg & 1) == 0)
            {
                Flg_on(pG->SaveData.Key_flg, pDat[0]);
                Snd_se_stad(0x2270000, NULL);
                if (pG->SaveData.Item_work[10].Id == 0x30)
                {
                    Moji.Mess_item = 0x30;
                }
                else
                {
                    Moji.Mess_item = 0x1F;
                    pG->SaveData.Item_work[Key_work].Num--;
                    if (pG->SaveData.Item_work[Key_work].Num == 0)
                    {
                        pG->SaveData.Item_work[Key_work].Size = 0;
                        pG->SaveData.Item_work[Key_work].Id = 0;
                    }
                    Sort_item();
                }
                Mess_set(0, 0x100, 5, 0xFF000000);
            }
            pG->Front_func = NULL;
            pG->Front_func_rtn = 0;
        }
        break;

    case 4:
        if ((G.Status_flg & STAT_STATUS_SCREEN) == 0)
        {
            G.Status_flg &= ~STAT_CAM_LOCK;
            pG->Ob_model[pItem_dat->Om_no].Be_flg &= ~0x11;
            pG->Front_func = NULL;
            pG->Front_func_rtn = 0;
        }
        break;

    case 5:
        pAot = pG->pAot_data;
        pItem_dat = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
        pG->pAot_data = pG->Sce_aot[pDat[1]];
        St.St_type = 2;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Status_flg |= STAT_STATUS_SCREEN;
        Game.Doordemo_flg = DOORDEMO_FADE_OUT;
        Cut_change(pG->SaveData.Cut_no_old);
        pG->SaveData.Cut_no = pG->SaveData.Cut_no_old;
        G.Status_flg |= STAT_CAM_LOCK;
        pG->Get_item_id = Moji.Mess_item = pItem_dat->Data0;
        pG->Front_func_rtn--;
        break;

    default:
        pG->Front_func_rtn--;
        break;
    }
}

ULONG Sce_Windows(VOID* pAot)
{
    ULONG b2;   // window number high part (byte 2 of the AOT data)
    ULONG b0;   // window number low part (byte 0 of the AOT data)

    // reading both bytes before Doordemo_flg is set is kept for code generation
    b2 = ((UCHAR*)pAot)[2];
    b0 = ((UCHAR*)pAot)[0];
    Game.Doordemo_flg = DOORDEMO_EXIT_WINDOWS;
    G.Window_no = b2 * 16 + b0;
    return 0;
}

VOID Sce_at(VOID)
{
    ENEMY_WORK** ppEw;      // cursor over the enemy pointer table
    ENEMY_WORK* pEw;        // entity being tested
    ENEMY_WORK* pEw2;       // end of the object-model array

    if (G.Player.Life < 0)
    {
        return;
    }

    G.Player.Water = 0;
    if ((G.Status_flg & STAT_INSPECT) != 0)
    {
        Sce_at_check((ENEMY_WORK*)&G.Player, SCE_PLAYER, SCE_MANUAL);
    }

    Sce_at_check((ENEMY_WORK*)&G.Player, SCE_PLAYER, 0);

    for (ppEw = G.pEnemy + 2; ppEw != G.ppEnemy_end; ppEw++)
    {
        pEw = *ppEw;
        if ((pEw->Be_flg & 1) != 0)
        {
            pEw->Water = 0;
            Sce_at_check(pEw, SCE_ENEMY, 0);
        }
    }

    pEw = (ENEMY_WORK*)G.Ob_model;
    pEw2 = (ENEMY_WORK*)&G.Ob_model[G.pRoom->nOmodel];
    while (pEw < pEw2)
    {
        if ((pEw->Be_flg & OM_ENABLED) != 0)
        {
            pEw->Water = 0;
            Sce_at_check(pEw, SCE_04, 0);
        }
        pEw = (ENEMY_WORK*)((OBJ_MODEL_WORK*)pEw + 1);
    }

    if ((G.pEnemy[1]->Be_flg & 1) != 0)
    {
        G.pEnemy[1]->Water = 0;
        Sce_at_check(G.pEnemy[1], SCE_08, 0);
    }
}

LONG Water_ck(LONG Pos_x, LONG Pos_z)
{
    VECTOR Vec;                 // point being tested
    register ULONG i;           // number of live AOT slots visited so far
    register ULONG D0;          // cached G.nSce_aot (live AOT count)
    register SCE_AOT* pAot;     // AOT currently tested
    SHORT Work[10];   // [0..1] unused (uninitialised), [2..9] points
    ULONG j;                    // index into G.Sce_aot[] (includes empty slots)

    Vec.vx = Pos_x;
    Vec.vy = 0;
    Vec.vz = Pos_z;

    D0 = G.nSce_aot;
    i = 0;
    j = 0;
    while (i < D0)
    {
        pAot = G.Sce_aot[j];
        j++;
        if (pAot == NULL)
        {
            continue;
        }
        i++;
        if (pAot->Id != SCE_WATER)
        {
            continue;
        }
        if ((pAot->Type & SCE_POINT4) != 0)
        {
            Work[2] = ((SCE_AOT2*)pAot)->Xz[0][0];
            Work[3] = ((SCE_AOT2*)pAot)->Xz[0][1];
            Work[4] = ((SCE_AOT2*)pAot)->Xz[1][0];
            Work[5] = ((SCE_AOT2*)pAot)->Xz[1][1];
            Work[6] = ((SCE_AOT2*)pAot)->Xz[2][0];
            Work[7] = ((SCE_AOT2*)pAot)->Xz[2][1];
            Work[8] = ((SCE_AOT2*)pAot)->Xz[3][0];
            Work[9] = ((SCE_AOT2*)pAot)->Xz[3][1];
            if (Hit_ck_point4(&Vec, (VCUT*)Work) != 0)
            {
                return (SHORT)((SCE_AOT2*)pAot)->Data[0];   // +0x14
            }
        }
        else
        {
            if (Hit_ck_box(&Vec, (BOX*)&pAot->X) != 0)
            {
                return (SHORT)pAot->Data[0];   // +0x0C
            }
        }
    }
    return 0;
}

typedef struct
{
    BOX Box;        // area checked against (check_x, check_z)
    UCHAR Type;     // floor (sound) type returned on a hit
    UCHAR Dummy;    // unused
    SHORT Floor;    // floor number this record applies to; a record with bit 7 set is skipped
} FLOOR_REC;

UCHAR Floor_check(LONG check_x, LONG check_z, ULONG nfloor)
{
    register SHORT* A0;     // cursor over the 12-byte floor records
    register ULONG D0;      // records remaining
    register ULONG D1;      // floor field of the current record
    VECTOR Vec;             // point being tested

    A0 = G.pRoom->pFloor;
    D0 = *A0++;
    A0 += D0 * 6;          // end of the 12-byte record table
    Vec.vx = check_x;
    Vec.vz = check_z;

    while (D0-- > 0U)
    {
        A0 -= 6;              // previous 12-byte record
        D1 = A0[5];           // Floor field (+10)
        if (!(D1 & 0x80) && nfloor == (D1 & 0x7F) && Hit_ck_box(&Vec, (BOX*)A0))
        {
            return ((UCHAR*)A0)[8];   // Type byte (+8)
        }
    }
    return 0x1D;
}
