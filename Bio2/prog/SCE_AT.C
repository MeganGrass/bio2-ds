/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SCE_AT.C
 */

#include "DEF\TYPES.H"
#include <LIBGS.H>
#include <LIBGTE.H>
#include <STRINGS.H>
#include "SCE_AT.H"
#include "EM_SUB.H"
#include "GAME.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "OMA.H"
#include "PAD.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SCE0.H"
#include "SCE1.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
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

        if (!(pAot->Type & attribute) || (pAot->Type & SAT_MANUAL) != auto_flg)
        {
            continue;
        }

        if (!(pAot->nFloor & SCE_FLOOR_ANY))
        {
            if (pEm->nFloor != pAot->nFloor)
            {
                continue;
            }
        }

        // base position (AOT attached to an object model or an enemy)
        if (pAot->Super & SCE_SUPER_ATTACH)
        {
            if (pAot->Super & SCE_SUPER_ENEMY)
            {
                Work[0] = G.pEnemy[pAot->Super & SCE_SUPER_NO_MASK]->Pos_x;
                Work[1] = G.pEnemy[pAot->Super & SCE_SUPER_NO_MASK]->Pos_z;
            }
            else
            {
                Work[0] = G.Ob_model[pAot->Super & SCE_SUPER_NO_MASK].Pos_x;
                Work[1] = G.Ob_model[pAot->Super & SCE_SUPER_NO_MASK].Pos_z;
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

        if (pAot->Type & SAT_UNDER)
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

        if (!(pAot->Type & SAT_FRONT))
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
    ULONG Key_type;         // key item required (or DOOR_KEY_TYPE_NONE, ID_UTIKAGI_O, ID_UTIKAGI_C)
    LONG Key_work;          // Item_work index of the key in inventory, <0 if absent

    pDoor = (IN_DOOR_WORK*)pAot;
    pG = &G;
    if (G.Player.pOn_om != NULL)
    {
        return 0;
    }
    if ((G.Status_flg & (STAT_PLAYER | STAT_SUB_PLAYER)) == (STAT_PLAYER | STAT_SUB_PLAYER) && (G.pEnemy[1]->Be_flg & EM_BE_ENABLED) != 0 && ((*(USHORT*)&G.pEnemy[1]->Free[2]) & 0x2000) != 0)
    {
        Mess_set(0, MESS_PRESET_TBL, 8, STOP_MASK);
        return 0;
    }
    if ((pDoor->Key_id & DOOR_LOCK) == 0 || Flg_ck(pG->SaveData.Key_flg, pDoor->Key_id & DOOR_KEY_ID_FLG_MASK) != 0)
    {
        goto door_enter;
    }
    Key_type = pDoor->Key_type;
    if (Key_type == ID_UTIKAGI_O)
    {
        // unlocked from this side
        Mess_set(0, MESS_PRESET_TBL, 10, STOP_MASK);
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x26, SE_2D), NULL);
        goto door_in;
    }
    if (Key_type == ID_UTIKAGI_C)
    {
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x16, SE_2D), NULL);
        Mess_set(0, MESS_PRESET_TBL, 11, STOP_MASK);
        return 0;
    }
    Key_work = Search_item_id(Key_type);
    if (Key_work >= 0)
    {
        // key in inventory: use it
        Moji.Mess_item = (UCHAR)Key_type;
        Mess_set(0, MESS_PRESET_TBL, 5, STOP_MASK);
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x25, SE_2D), NULL);
        pG->Front_func = Key_lost;
        pG->Front_func_rtn = (UCHAR)(Key_work + 1);
door_in:
        Flg_on(pG->SaveData.Key_flg, pDoor->Key_id & DOOR_KEY_ID_FLG_MASK);
        return 0;
    }
    Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x16, SE_2D), NULL);
    Mess_set(0, MESS_PRESET_TBL, Key_type - 0x4C, STOP_MASK);
    return 0;
door_enter:
    // unlocked: enter
    G.pSce_aot_on = pAot;
    G.Stop_flg |= STOP_MASK;
    Game.Doordemo_flg = DOORDEMO_FADE_OUT;
    return 0;
}

VOID Key_lost(VOID)
{
    static LONG Key_work;   // Item_work index of the key being consumed
    tagGLOBAL* pG = &G;     // local alias for global state G

    if (pG->Front_func_rtn == 0)
    {
        if ((Moji.Mess_flg & MESS_ON) == 0)
        {
            if ((Moji.Mess_flg & MESS_FLG_SEL_NO) == 0)
            {
                pG->SaveData.Item_work[Key_work].Id = ITEM_00;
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
        if ((Moji.Mess_flg & MESS_ON) == 0)
        {
            if (--pG->SaveData.Item_work[Key_work].Num == 0)
            {
                Mess_set(0, MESS_PRESET_TBL, 9, STOP_MASK);
                pG->Stop_flg |= STOP_MASK;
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
    if ((G.System_flg & SYS_ALT_DATA_SET) != 0 && G.Get_item_id == ITEM_30)
    {
        pItem->nItem = 2;
    }
    if ((pItem->Action & ITEM_ACTION_KNEEL) != 0)
    {
        G.Player.Routine_1 = 6;
        G.Player.Routine_2 = 0;
        return 1;
    }
    St.St_type = ST_TYPE_ITEM_GET;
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
    USHORT* pDat;   // message AOT data passed to Mess_set (3 USHORT words)

    pDat = (USHORT*)pAot;
    // cast to an unprototyped call, needed for code generation: pDat[1] + 0x300 is passed as a full
    // word, without USHORT narrowing
    ((LONG (*)())Mess_set)(0, pDat[1] + MESS_PRESET_ROOM, pDat[0], pDat[2] << 16);
    return 0;
}

ULONG Sce_Event(VOID* pAot)
{
    if ((G.Stop_flg & STOP_ROOM_TRANS) == 0)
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
    G.pEm->Be_flg |= EM_BE_SCRIPTED;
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
    G.Stop_flg |= STOP_MASK;
    return 0;
}

VOID Save_entrance(VOID)
{
    register tagGLOBAL* pG = &G;    // local alias for global state G

    switch (pG->Back_func_rtn)
    {
    case 0:
        if (Search_item_id(ITEM_30) >= 0)
        {
            Mess_set(0, MESS_PRESET_TBL, 1, STOP_MASK);
            pG->Back_func_rtn = 1;
        }
        else
        {
            pG->Stop_flg = Game.Stop_bak;
            Mess_set(0, MESS_PRESET_TBL, 0, STOP_MASK);
            pG->Back_func = NULL;
            pG->Back_func_rtn = 0;
        }
        break;
    case 1:
        if ((Moji.Mess_flg & MESS_ON) == 0)
        {
            if ((Moji.Mess_flg & MESS_FLG_SEL_NO) == 0)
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
        pG->Stop_flg |= (STOP_MASK & ~STOP_ALL);
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x15, SE_2D), NULL);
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
        St.St_type = ST_TYPE_ITEM_BOX;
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
    if ((G.pEm->Status_flg & STATUS_FLG_JUST_HIT) != 0)
    {
        G.pEm->Status_flg &= ~STATUS_FLG_JUST_HIT;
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
    St.St_type = ST_TYPE_MAIN;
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

        // Item_flg of the item AOT is the taken-flag index tested in Flg_addr
        pItem = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
        if (!Flg_ck(Flg_addr, (USHORT)pItem->Item_flg))
        {
            if (!Flg_ck(pG->SaveData.Key_flg, pDat[0]))
            {
                if (Search_item_id(ITEM_31) >= 0 || pG->SaveData.Item_work[10].Id == ITEM_48)
                {
                    pG->pAot_data = pCAot;
                    pG->Front_func_rtn = 1;
                    pG->Front_func = Hikidashi_entrance;
                }
                else
                {
                    Mess_set(0, MESS_PRESET_TBL, 2, STOP_MASK);
                }
            }
            else
            {
                pG->pAot_data = pCAot;
                Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x28, SE_2D), NULL);
                pItem = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
                pG->Ob_model[pItem->Om_no].Be_flg |= (OM_ENABLED | OM_FORCE_DRAW);
                Cut_change(pDat[2]);
                Game.Stop_bak = G.Stop_flg;
                G.Stop_flg |= STOP_MASK;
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
            Mess_set(0, MESS_PRESET_TBL, 4, STOP_MASK);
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
        if (pG->SaveData.Item_work[10].Id == ITEM_48)
        {
            Moji.Mess_item = ITEM_48;
        }
        else
        {
            Key_work = Search_item_id(ITEM_31);
            Moji.Mess_item = ITEM_31;
        }
        Mess_set(0, MESS_PRESET_TBL, 3, STOP_MASK);
        pG->Front_func_rtn = 2;
        break;

    case 2:
        if ((Moji.Mess_flg & MESS_ON) == 0)
        {
            if ((Moji.Mess_flg & MESS_FLG_SEL_NO) == 0)
            {
                Flg_on(pG->SaveData.Key_flg, pDat[0]);
                Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x27, SE_2D), NULL);
                if (pG->SaveData.Item_work[10].Id == ITEM_48)
                {
                    Moji.Mess_item = ITEM_48;
                }
                else
                {
                    Moji.Mess_item = ITEM_31;
                    pG->SaveData.Item_work[Key_work].Num--;
                    if (pG->SaveData.Item_work[Key_work].Num == 0)
                    {
                        pG->SaveData.Item_work[Key_work].Size = 0;
                        pG->SaveData.Item_work[Key_work].Id = ITEM_00;
                    }
                    Sort_item();
                }
                Mess_set(0, MESS_PRESET_TBL, 5, STOP_MASK);
            }
            pG->Front_func = NULL;
            pG->Front_func_rtn = 0;
        }
        break;

    case 4:
        if ((G.Status_flg & STAT_STATUS_SCREEN) == 0)
        {
            G.Status_flg &= ~STAT_CAM_LOCK;
            pG->Ob_model[pItem_dat->Om_no].Be_flg &= ~(OM_ENABLED | OM_FORCE_DRAW);
            pG->Front_func = NULL;
            pG->Front_func_rtn = 0;
        }
        break;

    case 5:
        pAot = pG->pAot_data;
        pItem_dat = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
        pG->pAot_data = pG->Sce_aot[pDat[1]];
        St.St_type = ST_TYPE_ITEM_GET;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Status_flg |= STAT_STATUS_SCREEN;
        Game.Doordemo_flg = DOORDEMO_FADE_OUT;
        Cut_change(pG->SaveData.Cut_no_old);
        pG->SaveData.Cut_no = pG->SaveData.Cut_no_old;
        G.Status_flg |= STAT_CAM_LOCK;
        pG->Get_item_id = Moji.Mess_item = pItem_dat->iItem;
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
        Sce_at_check((ENEMY_WORK*)&G.Player, SAT_PL, SAT_MANUAL);
    }

    Sce_at_check((ENEMY_WORK*)&G.Player, SAT_PL, SAT_AUTO);

    for (ppEw = G.pEnemy + 2; ppEw != G.ppEnemy_end; ppEw++)
    {
        pEw = *ppEw;
        if ((pEw->Be_flg & EM_BE_ENABLED) != 0)
        {
            pEw->Water = 0;
            Sce_at_check(pEw, SAT_EM, SAT_AUTO);
        }
    }

    pEw = (ENEMY_WORK*)G.Ob_model;
    pEw2 = (ENEMY_WORK*)&G.Ob_model[G.pRoom->nOmodel];
    while (pEw < pEw2)
    {
        if ((pEw->Be_flg & EM_BE_ENABLED) != 0)
        {
            pEw->Water = 0;
            Sce_at_check(pEw, SAT_OM, SAT_AUTO);
        }
        pEw = (ENEMY_WORK*)((OBJ_MODEL_WORK*)pEw + 1);
    }

    if ((G.pEnemy[1]->Be_flg & EM_BE_ENABLED) != 0)
    {
        G.pEnemy[1]->Water = 0;
        Sce_at_check(G.pEnemy[1], SAT_SU, SAT_AUTO);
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
