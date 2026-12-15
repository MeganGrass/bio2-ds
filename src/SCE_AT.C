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

#define SCE_AT_TU_MESS_SET_ALT_DECL

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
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
#include "FLAG\FLAG_SPL.H"
#include "SPL.H"
#include "STATUS.H"
#include "SUB.H"
#include "SCE\SCE_SCRIPT.H"
#include "FLAG\FLAG_DOORDEMO.H"
#include "FLAG\FLAG_MESSAGE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "MSG\MESS_TBL.H"
#include "SCE\SCE_AOT.H"
#include "SCE\SCE_DOOR.H"
#include "SCE\SCE_ITEM.H"
#include "SCE\SCE_OM.H"
#include "STAGE\STAGE.H"

SCE_AT_FUNC Sce_at_jump_tbl[15] =    // AOT handlers indexed by SCE_AOT.Id; each takes the AOT data part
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

SCE_AOT* pCAot;      // AOT being handled
ULONG Old_Fatari;    // F_atari saved before the hit test, restored by Nothing
ULONG Old_Uatari;    // U_atari saved before the hit test, restored by Nothing

ULONG Sce_at_check(ENEMY_WORK* pEm, ULONG attribute, ULONG auto_flg)
{
    SVECTOR Svec;               // forward probe offset (620 along Cdir_y)
    VECTOR Vec;                 // probe point in front of pEm
    register ULONG Hit_flg;     // result of the last hit test
    register ULONG i;           // live AOT slots visited so far
    register ULONG D0;          // G.nSce_aot (live AOT count)
    SHORT Work[10];             // AOT area: [0..1] base x/z, then four x/z points or X, Z, W, D
    register SCE_AOT* pAot;     // AOT being tested
    ULONG j;                    // index into G.Sce_aot[], empty slots included

    Svec.vx = 620;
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

        if (!AotType(pAot, attribute) || AotType(pAot, SAT_MANUAL) != auto_flg)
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

        // base position: the work the AOT is attached to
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
        if (AotType(pAot, SAT_POINT4))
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

        if (AotType(pAot, SAT_UNDER))
        {
            if (AotType(pAot, SAT_POINT4))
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

        if (!AotType(pAot, SAT_FRONT))
        {
            continue;
        }

        if (AotType(pAot, SAT_POINT4))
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
            // 4-point AOT data starts at +0x14, 8 bytes past SCE_AOT.Data
            if (AotType(pAot, SAT_POINT4))
            {
                return Sce_at_jump_tbl[pAot->Id](&((SCE_AOT*)&pAot->Data)->W);
            }
            return Sce_at_jump_tbl[pAot->Id](&pAot->Data);
        }

        pEm->At_sce_no = j - 1;
        if (AotType(pAot, SAT_POINT4))
        {
            Sce_at_jump_tbl[pAot->Id](&((SCE_AOT*)&pAot->Data)->W);
        }
        else
        {
            Sce_at_jump_tbl[pAot->Id](&pAot->Data);
        }
    }
    return SCE_RET_NONE;
}

ULONG Nothing(VOID* pAot)
{
    G.SaveData.F_atari = (SHORT)Old_Fatari;
    G.SaveData.U_atari = (SHORT)Old_Uatari;
    return SCE_RET_NONE;
}

ULONG Sce_Door(VOID* pAot)
{
    IN_DOOR_WORK* pDoor;    // door AOT data
    GLOBAL* pG;
    ULONG Key_type;         // key item id, or a DOOR_KEY_TYPE_* value
    LONG Key_work;          // Item_work index of the key, <0 if not carried

    pDoor = (IN_DOOR_WORK*)pAot;
    pG = &G;
    if (G.Player.pOn_om != NULL)
    {
        return SCE_RET_NONE;
    }
    if (StatFlag(STAT_PLAYER | STAT_SUB_PLAYER) == (STAT_PLAYER | STAT_SUB_PLAYER) && (G.pEnemy[1]->Be_flg & EM_BE_ENABLED) != 0 && (SplFree(G.pEnemy[1])->Move_flg & SPL_FLG_LEFT_BEHIND) != 0)
    {
        MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_SHERRY_ALONE, STOP_MASK);
        return SCE_RET_NONE;
    }
    if ((pDoor->Key_id & DOOR_LOCK) == 0 || Flg_ck(pG->SaveData.Key_flg, pDoor->Key_id & DOOR_KEY_ID_FLG_MASK) != 0)
    {
        goto door_enter;
    }
    Key_type = pDoor->Key_type;
    if (Key_type == DOOR_KEY_TYPE_INNER_OPEN)
    {
        // unlocked from this side
        MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_UNLOCKED, STOP_MASK);
        SoundEffect(SE_BANK_ROOM, 0x26, SE_2D, NULL);
        goto door_in;
    }
    if (Key_type == DOOR_KEY_TYPE_INNER_LOCKED)
    {
        SoundEffect(SE_BANK_ROOM, 0x16, SE_2D, NULL);
        MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_LOCKED_INSIDE, STOP_MASK);
        return SCE_RET_NONE;
    }
    Key_work = Search_item_id(Key_type);
    if (Key_work >= 0)
    {
        // key in inventory: use it
        Moji.Mess_item = (UCHAR)Key_type;
        MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_KEY_USED, STOP_MASK);
        SoundEffect(SE_BANK_ROOM, 0x25, SE_2D, NULL);
        pG->Front_func = Key_lost;
        pG->Front_func_rtn = (UCHAR)SCE_KEY_LOST_USE(Key_work);
door_in:
        Flg_on(pG->SaveData.Key_flg, pDoor->Key_id & DOOR_KEY_ID_FLG_MASK);
        return SCE_RET_NONE;
    }
    SoundEffect(SE_BANK_ROOM, 0x16, SE_2D, NULL);
    MessageSet(0, 0, MESS_PRESET_TBL, Key_type - (ITEM_88 - MESS_TBL_LOCKED_KEY), STOP_MASK);
    return SCE_RET_NONE;
door_enter:
    G.pSce_aot_on = pAot;
    G.Stop_flg |= STOP_MASK;
    Game.Doordemo_flg = DOORDEMO_WAIT;
    return SCE_RET_NONE;
}

VOID Key_lost(VOID)
{
    static LONG Key_work;   // Item_work index of the key being consumed
    GLOBAL* pG = &G;

    if (pG->Front_func_rtn == SCE_KEY_LOST_DISCARD)
    {
        if (!MessageFlag(MESS_ON))
        {
            if (!MessageFlag(MESS_CANCEL))
            {
                pInventory(Key_work).Id = ITEM_00;
                pInventory(Key_work).Size = 0;
                Sort_item();
            }
            else
            {
                pInventory(Key_work).Num = 1;
            }
            pG->Front_func = NULL;
        }
    }
    else
    {
        Key_work = SCE_KEY_LOST_SLOT(pG->Front_func_rtn);
        if (!MessageFlag(MESS_ON))
        {
            if (--pInventory(Key_work).Num == 0)
            {
                MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_KEY_DISCARD_ASK, STOP_MASK);
                pG->Stop_flg |= STOP_MASK;
            }
            else
            {
                pG->Front_func = NULL;
            }
            pG->Front_func_rtn = SCE_KEY_LOST_DISCARD;
        }
    }
}

ULONG Sce_Item(VOID* pAot)
{
    SCE_ITEM_DATA* pItem;   // item AOT data

    pItem = (SCE_ITEM_DATA*)pAot;
    G.Get_item_id = Moji.Mess_item = *(UCHAR*)pItem;
    G.pAot_data = pCAot;
    if (SysFlag(SYS_WESTERN_VER) && G.Get_item_id == ITEM_30)
    {
        pItem->nItem = 2;
    }
    if ((pItem->Action & ITEM_ACTION_KNEEL) != 0)
    {
        G.Player.Routine_1 = PL_R1_MV_ITEM_GET;
        G.Player.Routine_2 = RNO_INIT;
        return SCE_RET_ACTION;
    }
    St.St_type = ST_TYPE_ITEM_GET;
    Game.Doordemo_flg = DOORDEMO_WAIT;
    Game.Stop_bak = G.Stop_flg;
    G.Status_flg |= STAT_STATUS_SCREEN;
    return SCE_RET_NONE;
}

ULONG Sce_Normal(VOID* pAot)
{
    return SCE_RET_NONE;
}

ULONG Sce_Message(VOID* pAot)
{
    USHORT* pDat;   // message AOT data: number, attribute, stop-flag high half

    pDat = (USHORT*)pAot;
    MessageSet(0, 0, pDat[1] + MESS_PRESET_ROOM, pDat[0], pDat[2] << 16);
    return SCE_RET_NONE;
}

ULONG Sce_Event(VOID* pAot)
{
    if (!StopFlag(STOP_SCE))
    {
        Event_exec(((USHORT*)pAot)[0], ((UCHAR*)pAot)[3]);
    }
    return SCE_RET_NONE;
}

ULONG Sce_Flg_chg(VOID* pAot)
{
    USHORT* pDat;   // flag-change AOT data: [0] flag table, [1] bit number, [2] set/clear
    ULONG* pFlg;    // flag word being modified
    ULONG Bit;      // bit number within the flag table

    pDat = (USHORT*)pAot;
    Bit = pDat[1];
    // the word index uses only the low byte of Bit; the bit inside the word uses Bit & 0x1F
    pFlg = Flg_addr[pDat[0]] + ((UCHAR)Bit >> 5);
    if (pDat[2] != 0)
    {
        *pFlg |= 0x80000000U >> (Bit & 0x1F);
    }
    else
    {
        *pFlg &= ~(0x80000000U >> (Bit & 0x1F));
    }
    return SCE_RET_NONE;
}

ULONG Sce_Water(VOID* pAot)
{
    G.pEm->Water = ((SHORT*)pAot)[0];
    return SCE_RET_NONE;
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
    return SCE_RET_NONE;
}

ULONG Sce_Save(VOID* pAot)
{
    SCE_AOT* pAot2;     // the AOT being handled (pCAot), with its full header

    pAot2 = pCAot;
    G.Back_func = Save_entrance;
    G.Back_func_rtn = SCE_SAVE_CHECK;
    // store order kept for code generation; Data is read at +0x0C even for a four-point AOT
    G.SaveData.Save_area = (UCHAR)pAot2->Data[0];
    Game.Stop_bak = G.Stop_flg;
    G.Stop_flg |= STOP_MASK;
    return SCE_RET_NONE;
}

VOID Save_entrance(VOID)
{
    register GLOBAL* pG = &G;

    switch (pG->Back_func_rtn)
    {
    case SCE_SAVE_CHECK:
        if (Search_item_id(ITEM_30) >= 0)
        {
            MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_SAVE_ASK, STOP_MASK);
            pG->Back_func_rtn = SCE_SAVE_ANSWER;
        }
        else
        {
            pG->Stop_flg = Game.Stop_bak;
            MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_NO_RIBBON, STOP_MASK);
            pG->Back_func = NULL;
            pG->Back_func_rtn = SCE_SAVE_CHECK;
        }
        break;
    case SCE_SAVE_ANSWER:
        if (!MessageFlag(MESS_ON))
        {
            if (!MessageFlag(MESS_CANCEL))
            {
                Game.Doordemo_flg = DOORDEMO_WAIT;
                pG->System_flg |= SYS_SAVE_GAME;
            }
            else
            {
                pG->Stop_flg = Game.Stop_bak;
            }
            pG->Back_func = NULL;
            pG->Back_func_rtn = SCE_SAVE_CHECK;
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
    G.Back_func_rtn = SCE_ITEMBOX_INIT;
    return SCE_RET_NONE;
}

VOID Item_box_entrance(VOID)
{
    static SHORT Dir_spd;               // lid rotation speed; frame counter in SCE_ITEMBOX_CLOSE
    static SHORT Spd_add;               // lid rotation acceleration
    static OBJ_MODEL_WORK* pOwork;      // G.Ob_model[Ibox_Futa_no], the lid; Cdir_z is its angle
    SHORT Old_spd;                      // unused; reserves a stack slot
    GLOBAL* pG = &G;

    switch (pG->Back_func_rtn)
    {
    case SCE_ITEMBOX_INIT:
        Dir_spd = 1;
        Spd_add = 3;
        Game.Stop_bak = pG->Stop_flg;
        pG->Stop_flg |= (STOP_MASK & ~STOP_PL);
        SoundEffect(SE_BANK_ROOM, 0x15, SE_2D, NULL);
        pG->Back_func_rtn = SCE_ITEMBOX_OPEN;
        pOwork = &pG->Ob_model[pG->Ibox_Futa_no];
        // fall through
    case SCE_ITEMBOX_OPEN:
        pOwork->Cdir_z -= Dir_spd;
        Dir_spd += Spd_add;
        if (pOwork->Cdir_z < -399)
        {
            pG->Back_func_rtn = SCE_ITEMBOX_SLOW;
            // multiply by -1 instead of a negation, for code generation
            Spd_add *= -1;
        }
        break;

    case SCE_ITEMBOX_SLOW:
        pOwork->Cdir_z -= Dir_spd;
        Dir_spd += Spd_add;
        if (Dir_spd > 0)
        {
            break;
        }
        St.St_type = ST_TYPE_ITEM_BOX;
        Game.Doordemo_flg = DOORDEMO_WAIT;
        Dir_spd = 0;
        pG->Back_func_rtn = SCE_ITEMBOX_CLOSE;
        pG->Status_flg |= STAT_STATUS_SCREEN;
        // fall through
    case SCE_ITEMBOX_CLOSE:
        Dir_spd++;
        if (Dir_spd < 5)
        {
            break;
        }
        pOwork->Cdir_z = 0;
        pG->Back_func_rtn = SCE_ITEMBOX_INIT;
        pG->Back_func = NULL;
        break;

    default:
        break;
    }
}

ULONG Sce_Damage(VOID* pAot)
{
    USHORT* pDat;   // damage AOT data: [0] Routine_1 of the hit routine, [1] damage amount
    LONG Dir;       // knockback direction relative to the entity's facing

    if ((G.pEm->Damage_cnt & DAMAGE_CNT_HOLD) != 0)
    {
        return SCE_RET_ACTION;
    }
    pDat = (USHORT*)pAot;
    if ((G.pEm->Status_flg & STATUS_FLG_JUST_HIT) != 0)
    {
        G.pEm->Status_flg &= ~STATUS_FLG_JUST_HIT;
        return SCE_RET_ACTION;
    }
    G.pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
    G.pEm->Life -= pDat[1];
    if (G.pEm->Life < 0)
    {
        if (G.pEm->Routine_0 != PL_R0_DIE)
        {
            G.pEm->Routine_0 = PL_R0_DIE;
            G.pEm->Routine_1 = PL_R1_DIE;
            G.pEm->Routine_2 = RNO_INIT;
            G.pEm->Routine_3 = RNO_INIT;
        }
    }
    else
    {
        G.pEm->Routine_0 = PL_R0_DAMAGE;
        G.pEm->Routine_1 = (UCHAR)pDat[0];
        G.pEm->Routine_2 = RNO_INIT;
        G.pEm->Routine_3 = RNO_INIT;
        Dir = Direction_ck(pCAot->X + (pCAot->W >> 1), pCAot->Z + (pCAot->D >> 1), G.pEm->Pos_x, G.pEm->Pos_z);
        Dir -= G.pEm->Cdir_y;
        G.pEm->Spd_x = 200;
        Add_speedXZ(G.pEm, Dir);
        Pad_vib_set0(4, 0);
        Pad_vib_set1(10, 150, 0);
    }
    return SCE_RET_ACTION;
}

ULONG Sce_Status(VOID* pAot)
{
    Game.Doordemo_flg = DOORDEMO_WAIT;
    St.St_type = ST_TYPE_MAIN;
    Game.Stop_bak = G.Stop_flg;
    G.Status_flg |= STAT_STATUS_SCREEN;
    return SCE_RET_NONE;
}

ULONG Sce_Hikidashi(VOID* pAot)
{
    register GLOBAL* pG = &G;
    register USHORT* pDat = (USHORT*)pAot;      // drawer AOT data: key flag, item AOT index, camera cut
    register ULONG* Flg_addr;                   // taken-items flag table for the current stage
    SCE_ITEM_DATA* pItem;                       // item AOT data inside the drawer

    if (!G.Front_func && !G.Player.Damage_cnt && !StatFlag(STAT_STATUS_SCREEN | STAT_PL_BUSY) && G.Next_cut_no == G.SaveData.Cut_no)
    {
        // Item_flg (stages 0 to 3) or Item_flg2 (stage 4 and later) records the items already taken
        if (G.SaveData.Stage_no >= STAGE_5)
        {
            Flg_addr = pG->SaveData.Item_flg2;
        }
        else
        {
            Flg_addr = pG->SaveData.Item_flg;
        }

        // taken-flag index of the item AOT
        pItem = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
        if (!Flg_ck(Flg_addr, (USHORT)pItem->Item_flg))
        {
            if (!Flg_ck(pG->SaveData.Key_flg, pDat[0]))
            {
                if (Search_item_id(ITEM_31) >= 0 || pInventory(ITEM_SLOT_PERSONAL).Id == ITEM_48)
                {
                    pG->pAot_data = pCAot;
                    pG->Front_func_rtn = SCE_HIKIDASHI_ASK;
                    pG->Front_func = Hikidashi_entrance;
                }
                else
                {
                    MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_DESK_LOCKED, STOP_MASK);
                }
            }
            else
            {
                pG->pAot_data = pCAot;
                SoundEffect(SE_BANK_ROOM, 0x28, SE_2D, NULL);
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

                pG->Front_func_rtn = SCE_HIKIDASHI_CLOSEUP;
                pG->Front_func = Hikidashi_entrance;
            }
        }
        else
        {
            MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_NOTHING_MORE, STOP_MASK);
        }
    }
    return SCE_RET_NONE;
}

VOID Hikidashi_entrance(VOID)
{
    GLOBAL* pG = &G;
    static LONG Key_work;             // Item_work index of the key being consumed
    static SCE_ITEM_DATA* pItem_dat;  // item AOT data inside the drawer
    static SCE_AOT* pAot;             // AOT of the drawer; stored in SCE_HIKIDASHI_TAKE, never read
    USHORT* pDat;                     // drawer AOT data: key flag, item AOT index

    pDat = pG->pAot_data->Data;
    switch (pG->Front_func_rtn)
    {
    case SCE_HIKIDASHI_IDLE:
        break;

    case SCE_HIKIDASHI_ASK:
        if (pInventory(ITEM_SLOT_PERSONAL).Id == ITEM_48)
        {
            Moji.Mess_item = ITEM_48;
        }
        else
        {
            Key_work = Search_item_id(ITEM_31);
            Moji.Mess_item = ITEM_31;
        }
        MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_DESK_KEY_ASK, STOP_MASK);
        pG->Front_func_rtn = SCE_HIKIDASHI_ANSWER;
        break;

    case SCE_HIKIDASHI_ANSWER:
        if (!MessageFlag(MESS_ON))
        {
            if (!MessageFlag(MESS_CANCEL))
            {
                Flg_on(pG->SaveData.Key_flg, pDat[0]);
                SoundEffect(SE_BANK_ROOM, 0x27, SE_2D, NULL);
                if (pInventory(ITEM_SLOT_PERSONAL).Id == ITEM_48)
                {
                    Moji.Mess_item = ITEM_48;
                }
                else
                {
                    Moji.Mess_item = ITEM_31;
                    pInventory(Key_work).Num--;
                    if (pInventory(Key_work).Num == 0)
                    {
                        pInventory(Key_work).Size = 0;
                        pInventory(Key_work).Id = ITEM_00;
                    }
                    Sort_item();
                }
                MessageSet(0, 0, MESS_PRESET_TBL, MESS_TBL_KEY_USED, STOP_MASK);
            }
            pG->Front_func = NULL;
            pG->Front_func_rtn = SCE_HIKIDASHI_IDLE;
        }
        break;

    case SCE_HIKIDASHI_CLOSE:
        if (!StatFlag(STAT_STATUS_SCREEN))
        {
            G.Status_flg &= ~STAT_CAM_LOCK;
            pG->Ob_model[pItem_dat->Om_no].Be_flg &= ~(OM_ENABLED | OM_FORCE_DRAW);
            pG->Front_func = NULL;
            pG->Front_func_rtn = SCE_HIKIDASHI_IDLE;
        }
        break;

    case SCE_HIKIDASHI_TAKE:
        pAot = pG->pAot_data;
        pItem_dat = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
        pG->pAot_data = pG->Sce_aot[pDat[1]];
        St.St_type = ST_TYPE_ITEM_GET;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Status_flg |= STAT_STATUS_SCREEN;
        Game.Doordemo_flg = DOORDEMO_WAIT;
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
    ULONG b2;   // byte 2 of the AOT data, window number high part
    ULONG b0;   // byte 0 of the AOT data, window number low part

    // both bytes are read before Doordemo_flg is set, for code generation
    b2 = ((UCHAR*)pAot)[2];
    b0 = ((UCHAR*)pAot)[0];
    Game.Doordemo_flg = DOORDEMO_WINDOWS;
    G.Window_no = b2 * 16 + b0;
    return SCE_RET_NONE;
}

VOID Sce_at(VOID)
{
    ENEMY_WORK** ppEw;      // walks the enemy pointer table
    ENEMY_WORK* pEw;        // work being tested
    ENEMY_WORK* pEw2;       // end of the object-model array

    if (G.Player.Life < 0)
    {
        return;
    }

    G.Player.Water = 0;
    if (StatFlag(STAT_INSPECT))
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
        Sce_at_check(G.pEnemy[1], SAT_SPL, SAT_AUTO);
    }
}

LONG Water_ck(LONG Pos_x, LONG Pos_z)
{
    VECTOR Vec;                 // point being tested
    register ULONG i;           // live AOT slots visited so far
    register ULONG D0;          // G.nSce_aot (live AOT count)
    register SCE_AOT* pAot;     // AOT being tested
    SHORT Work[10];             // four x/z points in [2..9]; [0..1] not set
    ULONG j;                    // index into G.Sce_aot[], empty slots included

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
        if (AotType(pAot, SAT_POINT4))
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
                return (SHORT)((SCE_AOT2*)pAot)->Data[0];
            }
        }
        else
        {
            if (Hit_ck_box(&Vec, (BOX*)&pAot->X) != 0)
            {
                return (SHORT)pAot->Data[0];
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
        A0 -= 6;
        D1 = A0[5];           // Floor field (+10)
        if (!(D1 & FLOOR_REC_OFF) && nfloor == (D1 & FLOOR_REC_NO_MASK) && Hit_ck_box(&Vec, (BOX*)A0))
        {
            return ((UCHAR*)A0)[8];   // Type byte (+8)
        }
    }
    return 0x1D;
}
