/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SCE2.C
 */

#define EM_SUB_TU_RND_ALT_DECL
#define SCE2_TU_SND_SE_STAD_ALT_DECL

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include "VIDEO.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include "SCE2.H"
#include "CD.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "GAME.H"
#include "JOINT.H"
#include "LINE_SCR.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MIZU_SYS.H"
#include "MOVIE.H"
#include "OM.H"
#include "PAD.H"
#include "PLAYER.H"
#include "PL_WEP.H"
#include "ROOM.H"
#include "SABUN.H"
#include "SCA.H"
#include "SCE0.H"
#include "SND.H"
#include "FLAG\FLAG_SPL.H"
#include "SPL.H"
#include "SPL_AUTO.H"
#include "STATUS.H"
#include "SUB.H"
#include "EM\EM_ID.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_SCRIPT.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_DOORDEMO.H"
#include "FLAG\FLAG_STATUS.H"
#include "ITEM\ITEM.H"
#include "SCE\SCE_OM.H"
#include "SCE\SCE_OPERATOR.H"
#include "SCE\SCE_PLC.H"
#include "SCE\SCE_WORK.H"
#include "SPL\SPL_TBL.H"

#include "ITEM\ITP_SUM.H"
#include "STAGE\STAGE.H"

SCE_EM_SET* pSce_em; // record of the enemy being spawned

ULONG Se_on(SCE_TASK* pSce)
{
    register UCHAR* pData;
    register ULONG D0;       // SE bank
    register ULONG D1;       // SE number (low byte), 3D mode (high byte)
    register ULONG D2;       // work kind (low byte), work number (high byte)
    register ULONG Pos_x;    // work position; 0 for NO_WK
    register ULONG Pos_y;
    register ULONG Pos_z;
    register ENEMY_WORK* pW; // work the offset is relative to
    VECTOR Vec;              // sound position

    pData = pSce->Data;
    D0 = pData[1];
    D1 = *(SHORT*)(pData + 2);
    D2 = *(SHORT*)(pData + 4);

    switch (D2 & 0xFF)
    {
    case NO_WK:
        Pos_x = 0;
        Pos_y = 0;
        Pos_z = 0;
        goto offset_done;
    case PL_WK:
        pW = G.pEnemy[0];
        break;
    case SPL_WK:
        pW = G.pEnemy[1];
        break;
    case EM_WK:
        pW = G.pEnemy[(D2 >> 8) + 2];
        break;
    case OM_WK:
        pW = (ENEMY_WORK*)&G.Ob_model[D2 >> 8];
        break;
    }
    Pos_x = pW->Pos_x;
    Pos_y = pW->Pos_y;
    Pos_z = pW->Pos_z;
offset_done:

    Vec.vx = *(SHORT*)(pData + 6) + Pos_x;
    Vec.vy = *(SHORT*)(pData + 8) + Pos_y;
    Vec.vz = *(SHORT*)(pData + 10) + Pos_z;

    SoundEffect(D0, D1 & 0xFF, D1 >> 8, &Vec);

    pSce->Data = pData + sizeof(SE_ON);
    return SCE_RET_NEXT;
}

ULONG Sca_id_set(SCE_TASK* pSce)
{
    UCHAR* pData;
    SCA_DATA* pSca;
    ULONG Slot; // index of the SCA_DATA record: byte 1 + 1

    pData = pSce->Data;
    Slot = pData[1] + 1;
    pSca = (SCA_DATA*)G.pRoom->pSca + Slot;
    pSca->Id = (pSca->Id & 0x7F) | (((SCA_ID_SET*)pData)->Id & 0xFF80);
    pSce->Data = pData + sizeof(SCA_ID_SET);
    return SCE_RET_NEXT;
}

ULONG Sce_espr_on(SCE_TASK* pSce)
{
    register UCHAR* pData;
    register ULONG D0; // id (low byte), type (high byte)
    register LONG D1;  // work selector, then Mag
    SVECTOR Svec;      // position offset
    MATRIX* pMat;      // matrix the sprite is attached to

    pData = pSce->Data;
    D0 = *(USHORT*)(pData + 2);
    D1 = *(USHORT*)(pData + 4);

    pMat = Get_matrix(D1 & 0xFF, D1 >> 8);

    D1 = *(USHORT*)(pData + 6);
    Svec.vx = *(USHORT*)(pData + 8);
    Svec.vy = *(USHORT*)(pData + 10);
    Svec.vz = *(USHORT*)(pData + 12);

    // the direction is read signed
    EspCallT(D0, D0 >> 8, D1, *(SHORT*)(pData + 14), pMat, &Svec);

    pSce->Data = pData + sizeof(SCE_ESPR_ON);
    return SCE_RET_NEXT;
}

ULONG Sce_espr_on2(SCE_TASK* pSce)
{
    register UCHAR* pData;
    register ULONG D0; // id (low byte), type (high byte)
    register LONG D1;  // work selector, then Mag
    SVECTOR Svec;      // position offset
    MATRIX* pMat;      // matrix the sprite is attached to

    pData = pSce->Data;
    D0 = ((SCE_ESPR_ON2*)pData)->Esp_id_dt;
    D1 = *(USHORT*)(pData + 4);

    pMat = Get_matrix(D1 & 0xFF, D1 >> 8);

    // Mag_late is read before Svec_x
    D1 = ((SCE_ESPR_ON2*)pData)->Mag_late;
    Svec.vx = (USHORT)((SCE_ESPR_ON2*)pData)->Svec_x;
    Svec.vy = (USHORT)((SCE_ESPR_ON2*)pData)->Svec_y;
    Svec.vz = (USHORT)((SCE_ESPR_ON2*)pData)->Svec_z;

    EspCall2T(D0, D0 >> 8, D1, ESP_DIR_ID2(((SCE_ESPR_ON2*)pData)->Dir_y_id1, ((SCE_ESPR_ON2*)pData)->Dir_y_id0), pMat, &Svec);

    pSce->Data = pData + sizeof(SCE_ESPR_ON2);
    return SCE_RET_NEXT;
}

ULONG Sce_espr3d_on(SCE_TASK* pSce)
{
    UCHAR* pData;
    ULONG D0;      // id (low byte), type (high byte)
    INT Mat;       // work kind (low byte), work number (high byte)
    ULONG Mag;     // sprite size
    MATRIX* pMat;  // matrix the sprite is attached to
    SVECTOR Svec;  // position offset
    SVECTOR Svec2; // goes to the sprite's Cdir

    pData = pSce->Data;
    D0 = ((SCE_ESPR3D_ON*)pData)->Esp_id_dt;
    // the halfword at +4 is read once; its two bytes are the Get_matrix arguments
    Mat = (SHORT)((USHORT*)pData)[2];
    pMat = Get_matrix((SCHAR)Mat, Mat >> 8);
    // Mag_late is read before the SVECTOR copies
    Mag = ((SCE_ESPR3D_ON*)pData)->Mag_late;
    Svec.vx = ((SCE_ESPR3D_ON*)pData)->Svec_x;
    Svec.vy = ((SCE_ESPR3D_ON*)pData)->Svec_y;
    Svec.vz = ((SCE_ESPR3D_ON*)pData)->Svec_z;
    Svec2.vx = ((SCE_ESPR3D_ON*)pData)->Dsv_x;
    Svec2.vy = ((SCE_ESPR3D_ON*)pData)->Dsv_y;
    Svec2.vz = ((SCE_ESPR3D_ON*)pData)->Dsv_z;
    EspCall3DT(D0, D0 >> 8, Mag, ((SCE_ESPR3D_ON*)pData)->Dir_y, pMat, &Svec, &Svec2);
    pSce->Data = pData + sizeof(SCE_ESPR3D_ON);
    return SCE_RET_NEXT;
}

ULONG Sce_espr3d_on2(SCE_TASK* pSce)
{
    UCHAR* pData;
    ULONG D0;      // id (low byte), type (high byte)
    INT Mat;       // work kind (low byte), work number (high byte)
    ULONG Mag;     // sprite size
    MATRIX* pMat;  // matrix the sprite is attached to
    SVECTOR Svec;  // position offset
    SVECTOR Svec2; // goes to the sprite's Cdir

    pData = pSce->Data;
    D0 = ((SCE_ESPR3D_ON2*)pData)->Esp_id_dt;
    // the halfword at +4 is read once; its two bytes are the Get_matrix arguments
    Mat = (SHORT)((USHORT*)pData)[2];
    pMat = Get_matrix((SCHAR)Mat, Mat >> 8);
    // Mag_late is read before the SVECTOR copies
    Mag = ((SCE_ESPR3D_ON2*)pData)->Mag_late;
    Svec.vx = ((SCE_ESPR3D_ON2*)pData)->Svec_x;
    Svec.vy = ((SCE_ESPR3D_ON2*)pData)->Svec_y;
    Svec.vz = ((SCE_ESPR3D_ON2*)pData)->Svec_z;
    Svec2.vx = ((SCE_ESPR3D_ON2*)pData)->Dsv_x;
    Svec2.vy = ((SCE_ESPR3D_ON2*)pData)->Dsv_y;
    Svec2.vz = ((SCE_ESPR3D_ON2*)pData)->Dsv_z;
    EspCall3D2T(D0, D0 >> 8, Mag, ESP_DIR_ID2(((SCE_ESPR3D_ON2*)pData)->Dir_y_id1, pData[1]), pMat, &Svec, &Svec2);
    pSce->Data = pData + sizeof(SCE_ESPR3D_ON2);
    return SCE_RET_NEXT;
}

ULONG Sce_espr_kill(SCE_TASK* pSce)
{
    UCHAR* pData;
    MATRIX* pMat; // matrix of the sprites to kill

    pData = pSce->Data;
    pMat = Get_matrix((SCHAR)pData[3], (SCHAR)pData[4]);
    Esp_kill(pSce->Data[1], pSce->Data[2], pMat);
    pSce->Data += sizeof(SCE_ESPR_KILL);
    return SCE_RET_NEXT;
}

ULONG Sce_espr_kill2(SCE_TASK* pSce)
{
    Esp_kill2((ULONG)pSce->Data[1]);
    pSce->Data += sizeof(SCE_ESPR_KILL2);
    return SCE_RET_NEXT;
}

ULONG Sce_espr_task(SCE_TASK* pSce)
{
    UCHAR* pData;
    MATRIX* pMat; // matrix of the sprites to kill
    ESP_WORK* pEsp;
    ULONG Kind;   // work kind; ALL_WK kills every sprite
    ULONG i;

    pData = pSce->Data;
    Kind = pData[1];
    if (Kind != ALL_WK)
    {
        pMat = Get_matrix((SCHAR)Kind, (SCHAR)pData[2]);
        for (i = 0; i < 0x60; i++)
        {
            pEsp = &Esp[i];
            if (pEsp->pMat == pMat)
            {
                pEsp->Routine1 = ESP_RTN_NONE;
                pEsp->Routine0 = ESP_RTN_NONE;
                pEsp->Be_flg = ESP_BE_FREE;
            }
        }
    }
    else
    {
        Esp_kill_all();
    }
    pSce->Data += sizeof(SCE_ESPR_TASK);
    return SCE_RET_NEXT;
}

ULONG Sce_espr_control(SCE_TASK* pSce)
{
    UCHAR* pData;
    MATRIX* pMat; // matrix of the effects to control

    pData = pSce->Data;
    pMat = Get_matrix((SCHAR)pData[4], (SCHAR)pData[5]);
    Esp_ctrl(pData[1], pData[2], (USHORT)pData[3], pMat);
    pSce->Data = pData + sizeof(SCE_ESPR_CONTROL);
    return SCE_RET_NEXT;
}

MATRIX* Get_matrix(SCHAR Work_kind, SCHAR Work_no)
{
    register PARTS_W* pParts;
    register ENEMY_WORK* pEm; // work that owns the part

    if (!(Work_kind & 0x80))
    {
        switch (Work_kind)
        {
        case NO_WK:
            return &GsIDMATRIX;
        case PL_WK:
            return (MATRIX*)G.pEnemy[0]->M;
        case SPL_WK:
            return (MATRIX*)G.pEnemy[1]->M;
        case EM_WK:
            return (MATRIX*)G.pEnemy[Work_no + 2]->M;
        case OM_WK:
            return &G.Ob_model[Work_no].Workm;
        }
    }
    else
    {
        switch ((Work_kind & 0x60) >> 5)
        {
        case 0:
            pEm = G.pEnemy[0];
            break;
        case 1:
            pEm = G.pEnemy[1];
            break;
        case 2:
            pEm = G.pEnemy[Work_no + 2];
            break;
        }
        pParts = &pEm->pSin_parts_ptr[Work_kind & 0x1F];
        return &pParts->Workm;
    }
}

ULONG Plc_motion(SCE_TASK* pSce)
{
    UCHAR* pData;
    ENEMY_WORK* pEm;
    UINT Move_no;
    USHORT Flg;
    UINT Mode;

    pData = pSce->Data;
    pEm = pSce->pWork;
    // the record bytes are read before the first store
    Move_no = pData[2];
    Flg = pData[3];
    Mode = pData[1];
    pEm->Move_cnt = 0;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    *(ULONG*)&pEm->Routine_0 = (Mode << 8) | PL_R0_SCENARIO; // stores the four Routine bytes as one word
    pEm->Move_no = Move_no;
    pEm->Sce_flg = Flg;
    pSce->Data += sizeof(PLC_MOTION);
    return SCE_RET_NEXT;
}

ULONG Plc_dest(SCE_TASK* pSce)
{
    UCHAR* pData;
    ENEMY_WORK* pEm;
    UINT Id; // selects the Subpl table row
    UINT Mode;
    UINT Rout;
    UCHAR Set_no;

    pEm = pSce->pWork;
    pData = pSce->Data;
    Id = (UINT)pEm->Id;
    Mode = (UINT)pData[2];
    if (((pEm->Sce_flg & SCE_FLG_LOOP_ON) == 0) || (pEm->Routine_1 != Mode))
    {
        Rout = (Mode << 8) | PL_R0_SCENARIO;
        *(ULONG*)&pEm->Routine_0 = Rout; // stores the four Routine bytes as one word
    }
    if (Id < PLD_COUNT)
    {
        switch (Mode)
        {
        case DEST_WALK:
        case PLC_FORWARD_ALT:
            pEm->Sce_free0 = (USHORT)Subpl_walk[Id + PLD_COUNT][1];
            break;
        case DEST_RUN:
            pEm->Sce_free0 = (USHORT)Subpl_run[Id + PLD_COUNT][1];
            break;
        case DEST_BACK:
            pEm->Sce_free0 = (USHORT)Subpl_back[Id + PLD_COUNT][1];
            break;
        case DEST_SBACK:
            pEm->Sce_free0 = (USHORT)Subpl_ato[Id + PLD_COUNT][1];
            break;
        case DEST_TURN:
            pEm->Sce_free0 = (USHORT)Subpl_dir[Id + PLD_COUNT][1];
            break;
        }
    }
    else
    {
        switch (Mode)
        {
        case DEST_WALK:
        case PLC_FORWARD_ALT:
            pEm->Sce_free0 = (USHORT)Subpl_walk[Id - EMD_40][1];
            break;
        case DEST_RUN:
            pEm->Sce_free0 = (USHORT)Subpl_run[Id - EMD_40][1];
            break;
        case DEST_BACK:
            pEm->Sce_free0 = (USHORT)Subpl_back[Id - EMD_40][1];
            break;
        case DEST_SBACK:
            pEm->Sce_free0 = (USHORT)Subpl_ato[Id - EMD_40][1];
            break;
        case DEST_TURN:
            pEm->Sce_free0 = (USHORT)Subpl_dir[Id - EMD_40][1];
            break;
        }
    }
    Set_no = pData[3];
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Sce_free1 = 0;
    pEm->Set_flg_no = Set_no;
    pEm->Dest_x = ((PLC_DEST*)pData)->Dest_x;
    pEm->Dest_z = ((PLC_DEST*)pData)->Dest_z;
    pEm->Sce_free2 = pEm->Dest_x;
    pEm->Sce_free3 = pEm->Dest_z;
    pSce->Data = pData + sizeof(PLC_DEST);
    return SCE_RET_NEXT;
}

ULONG Plc_gun(SCE_TASK* pSce)
{
    UCHAR* pData;
    ENEMY_WORK* pEm;
    UINT Rout;

    pEm = pSce->pWork;
    pData = pSce->Data;
    Rout = ((UINT)pData[1] << 8) | PL_R0_SCENARIO;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    *(ULONG*)&pEm->Routine_0 = Rout; // stores the four Routine bytes as one word
    pSce->Data += sizeof(PLC_GUN);
    return SCE_RET_NEXT;
}

ULONG Plc_gun_eff(SCE_TASK* pSce)
{
    volatile ULONG Dead[3]; // dead stack frame: written, never read
    ULONG v25d;
    ULONG k91;

    Dead[0] = 0x8C;
    // the do/while(0) keeps both constant loads ahead of the stores
    do
    {
        v25d = 0x25D;
        k91 = 0x91;
    } while (0);
    Dead[1] = v25d;
    Dead[1] = 0x1F4;
    Dead[2] = 0;
    Dead[2] = -0x19;
    Dead[1] = 0x109;
    Dead[0] = k91;
    Dead[0] = k91;
    Dead[2] = -0x32;
    pSce->Data += sizeof(PLC_GUN_EFF);
    return SCE_RET_NEXT;
}

ULONG Plc_neck(SCE_TASK* pSce)
{
    ENEMY_WORK* pEm;
    PARTS_W* pParts; // part 8 of the work
    ULONG Mode;
    LONG Px;         // Neck_point values; their meaning depends on the mode
    LONG Py;
    LONG Pz;
    LONG Attr;       // neck turn steps (yaw low byte, pitch high byte), sign-extended

    pEm = pSce->pWork;
    Mode = pSce->Data[1];
    pParts = pEm->pSin_parts_ptr + 8;
    pEm->Neck_flg = NECK_FLG_SCE_SPEED;
    Px = ((PLC_NECK*)pSce->Data)->Neck_point_x;
    Py = ((PLC_NECK*)pSce->Data)->Neck_point_y;
    Pz = ((PLC_NECK*)pSce->Data)->Neck_point_z;
    // the USHORT field is read through a SHORT lvalue, so it stays sign-extended
    Attr = *(SHORT*)&((PLC_NECK*)pSce->Data)->Free;

    // the case order fixes the layout of the generated code; other modes leave only NECK_FLG_SCE_SPEED set
    switch (Mode)
    {
    case NECK_FRONT:
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        break;
    case NECK_ANGLE:
        pEm->Neck_flg |= NECK_FLG_FIXED_ANGLE;
        break;
    case NECK_YES:
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FIXED_ANGLE | NECK_FLG_PITCH_TURN_AWAY;
        break;
    case NECK_NO:
        pEm->Neck_flg |= NECK_FLG_FIXED_ANGLE | NECK_FLG_FREEZE_PITCH | NECK_FLG_YAW_TURN_AWAY;
        break;
    case NECK_COORD:
    case NECK_TRACE:
        pEm->Neck_flg |= NECK_FLG_CUSTOM_TARGET;
        break;
    case NECK_AUTO:
        pEm->Neck_flg = 0;
        break;
    }
    pEm->Neck_point_x = Px;
    pEm->Neck_point_y = Py;
    pEm->Neck_point_z = Pz;
    if (Mode == NECK_TRACE)
    {
        // Px is a work type and Py the enemy number; converted to a G.pEnemy[] index
        switch (pEm->Neck_point_x)
        {
        case PL_WK:
            pEm->Neck_point_x = 0;
            break;
        case SPL_WK:
            pEm->Neck_point_x = 1;
            break;
        default:
            pEm->Neck_point_x = pEm->Neck_point_y + 2;
            break;
        }
        pEm->Neck_point_y = -32768;
    }
    // stores the two turn steps into part 8's Sce_add_dir_y and Sce_add_dir_z
    PartsNeck(pParts)->Sce_add_dir_y = (UCHAR)Attr;
    PartsNeck(pParts)->Sce_add_dir_z = (UCHAR)((ULONG)Attr >> 8);
    pSce->Data += sizeof(PLC_NECK);
    return SCE_RET_NEXT;
}

ULONG Plc_ret(SCE_TASK* pSce)
{
    ENEMY_WORK* pEm;

    pEm = pSce->pWork;
    *(UINT*)&pEm->Routine_0 = PL_R0_MOVE; // Routine_0..3 as one word store
    if (pEm->Id < PLD_COUNT)
    {
        pEm->Type &= PL_TYPE_WEP_MASK;
    }
    pEm->Neck_flg = 0;
    pEm->Type &= (USHORT)~(EM_TYPE_SCE_FLG | EM_TYPE_ROOTCK_OFF);
    pSce->Data += sizeof(PLC_RET);
    return SCE_RET_NEXT;
}

ULONG Plc_stop(SCE_TASK* pSce)
{
    ULONG Rout; // the four Routine bytes as one word

    Rout = *(ULONG*)&pSce->pWork->Routine_0;
    if (Rout == ((DEST_STOP << 8) | PL_R0_SCENARIO))
    {
        *(ULONG*)&pSce->pWork->Routine_0 = pSce->R_no_bak;
    }
    else
    {
        pSce->R_no_bak = Rout;
        *(ULONG*)&pSce->pWork->Routine_0 = (DEST_STOP << 8) | PL_R0_SCENARIO;
    }
    pSce->Data += sizeof(PLC_STOP);
    return SCE_RET_NEXT;
}

ULONG Plc_flg(SCE_TASK* pSce)
{
    UCHAR* pData;
    ENEMY_WORK* pEm;
    USHORT Val;

    pData = pSce->Data;
    Val = ((PLC_FLG*)pData)->Num;
    // the tests (EQUAL, OR, XOR) come first and the bodies follow as OR, EQUAL, XOR;
    // a switch or an if chain would lay the code out differently
    if (pData[1] == PLC_FLG_EQUAL) goto equal;
    if (pData[1] == PLC_FLG_OR) goto or;
    if (pData[1] == PLC_FLG_XOR) goto xor;
    goto done;
or:
    pEm = pSce->pWork;
    pEm->Sce_flg |= Val;
    goto done;
equal:
    pSce->pWork->Sce_flg = Val;
    goto done;
xor:
    pEm = pSce->pWork;
    pEm->Sce_flg ^= Val;
done:
    pSce->Data += sizeof(PLC_FLG);
    return SCE_RET_NEXT;
}

ULONG Plc_rot(SCE_TASK* pSce)
{
    UCHAR* pData;

    pData = pSce->Data;
    switch (pData[1])
    {
    case PLC_ROT_SCE_FREE0:
        pSce->pWork->Sce_free0 = ((PLC_ROT*)pData)->Sce_free;
        break;
    case PLC_ROT_SCE_FREE1:
        pSce->pWork->Sce_free1 = ((PLC_ROT*)pData)->Sce_free;
        break;
    }
    pSce->Data += sizeof(PLC_ROT);
    return SCE_RET_NEXT;
}

ULONG Plc_cnt(SCE_TASK* pSce)
{
    pSce->pWork->Move_cnt = pSce->Data[1];
    pSce->Data += sizeof(PLC_CNT);
    return SCE_RET_NEXT;
}

ULONG Sce_em_set(SCE_TASK* pSce)
{
    register GLOBAL* pG = &G;
    register LONG Em_no;     // G.pEnemy index: Em_no + 2 (slot 1 is the sub-player)
    register ULONG Mem_top;  // free-work cursor
    register ULONG Kind;
    register ENEMY_WORK* pEm;
    register ENEMY_WORK* pT; // work of the previous spawn
    register ULONG* A0;      // spawn-flag array (Enemy_flg or Enemy_flg2)

    pSce_em = (SCE_EM_SET*)pSce->Data;

    if (G.SaveData.Stage_no >= STAGE_4)
    {
        A0 = G.SaveData.Enemy_flg2;
    }
    else if (StatFlag(STAT_4TH_SURVIVOR))
    {
        A0 = G.SaveData.Enemy_flg2;
    }
    else
    {
        A0 = G.SaveData.Enemy_flg;
    }

    if (pSce_em->Em_set_flg != EM_SET_FLG_NONE && Flg_ck(A0, pSce_em->Em_set_flg))
        goto exit;

    Em_bin_load(pSce_em->Id);

    Em_no = pSce_em->Em_no + 2;

    if (Em_no != 1)
    {
        pG->Enemy_num++;
    }

    pEm = pG->pEnemy[Em_no] = (ENEMY_WORK*)pG->pFree_work;
    pEm->Work_no = Em_no;
    pG->pFree_work += sizeof(ENEMY_WORK);

    if (pG->ppEnemy_end < &pG->pEnemy[Em_no + 1])
    {
        pG->ppEnemy_end = &pG->pEnemy[Em_no + 1];
    }

    Mem_top = (ULONG)pG->pFree_work;

    pEm->Be_flg = EM_BE_ENABLED;
    pEm->Se_type = pSce_em->Sound_flg;

    // Sound_flg values for Sce_se_set: Se_tmp0 the first nonzero one, Se_tmp1 the latest different one
    if (Sce.Se_tmp0 != pSce_em->Sound_flg)
    {
        if (Sce.Se_tmp0 != 0)
        {
            Sce.Se_tmp1 = pSce_em->Sound_flg;
        }
        else
        {
            Sce.Se_tmp0 = pSce_em->Sound_flg;
        }
    }
    pEm->Pos_x = pEm->Old_x = pSce_em->Pos_x;
    pEm->Pos_y = pEm->Old_y = pSce_em->Pos_y;
    pEm->Pos_z = pEm->Old_z = pSce_em->Pos_z;
    pEm->Sca_old_x = pSce_em->Pos_x;
    pEm->Sca_old_z = pSce_em->Pos_z;
    pEm->Cdir_x = 0;
    pEm->Cdir_y = pSce_em->Cdir_y;
    pEm->Cdir_z = 0;
    pEm->Id = pSce_em->Id;
    pEm->Type = pSce_em->Type;
    pEm->Em_set_flg = pSce_em->Em_set_flg;
    pEm->Model_type = pSce_em->Model_type;
    pEm->nFloor = pSce_em->nFloor;
    pEm->Ground = -1800 * pSce_em->nFloor;
    *(ULONG*)&pEm->Routine_0 = EM_R0_INIT; // clears the four Routine bytes as one word
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;
    pEm->Status_flg = 0;
    pEm->In_screen = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Parts0_pos_y = 4096;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->pTbefore_func = 0;
    pEm->pTafter_func = 0;
    pEm->pOn_om = 0;
    pEm->Kage_ofs = 0;
    pEm->Water = 0;
    pEm->L_pl = 0;
    pEm->L_spl = 0;

    if (pEm->Id < EMD_40)
    {
        pEm->Sc_id = PL_SC_ID_EM;
    }
    else
    {
        pEm->Sc_id = PL_SC_ID_PL;
    }

    pEm->nOba = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1530;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 0x1C2;
    pEm->Atd[0].At_h = 0x5FA;
    pEm->Atd[0].At_d = 0x1C2;
    pEm->Atd[0].W = 0x1C2;
    pEm->Atd[0].D = 0x1C2;

    pEm->Root_ck_cnt = Em_no & 7;

    if (pEm->Id != Sce.C_id)
    {
        Sce.C_id = pEm->Id;
        Sce.C_model_type = pEm->Model_type;
        pT = Sce.pC_em;
        Sce.pC_em = pEm;

        Kind = Em_kind_search(pEm->Id);
        if (Kind != Sce.C_kind)
        {
            pEm->Model_type &= ~MODEL_TYPE_SHARE_SUB_ANIM;
        }

        Sce.C_kind = Kind;

        Mem_top = Emd_load(Sce.C_id, pEm, Mem_top);
        Sce.Type = 0;
        Sce.pCScd = (UCHAR*)G.pRoom->pScd;

        if (pEm->Model_type & MODEL_TYPE_SHARE_SUB_ANIM)
        {
            pEm->pSub0_kan_t_ptr = pT->pSub0_kan_t_ptr;
            pEm->pSub0_seq_t_ptr = pT->pSub0_seq_t_ptr;
            pEm->pSub1_kan_t_ptr = pT->pSub1_kan_t_ptr;
            pEm->pSub1_seq_t_ptr = pT->pSub1_seq_t_ptr;
        }
    }
    else
    {
        // same model as the previous spawn: reuse its pointers
        pEm->pKan_t_ptr = Sce.pC_em->pKan_t_ptr;
        pEm->pSeq_t_ptr = Sce.pC_em->pSeq_t_ptr;
        pEm->pTmd = Sce.pC_em->pTmd;
        pEm->pTmd2 = Sce.pC_em->pTmd2;
        pEm->pSub0_kan_t_ptr = Sce.pC_em->pSub0_kan_t_ptr;
        pEm->pSub0_seq_t_ptr = Sce.pC_em->pSub0_seq_t_ptr;
        pEm->pSub1_kan_t_ptr = Sce.pC_em->pSub1_kan_t_ptr;
        pEm->pSub1_seq_t_ptr = Sce.pC_em->pSub1_seq_t_ptr;
        pEm->pSa_dat = Sce.pC_em->pSa_dat;
        pEm->Tpage = Sce.pC_em->Tpage;
        pEm->Clut = Sce.pC_em->Clut;
    }

    Mem_top = PartsWork_set(pEm, Mem_top);
    Mem_top = PartsWork_link(pEm, Mem_top, pEm->pKan_t_ptr, 0);
    Sa_dat_set(pEm, pEm->pSa_dat);
    pG->pFree_work = (UCHAR*)Mem_top;

    if (StatFlag(STAT_MIRROR_MATRIX))
    {
        pG->pFree_work = (UCHAR*)Mirror_model_cp(pEm, Mem_top);
    }

    pEm->Move_no = 0;
    pEm->Timer0 = pSce_em->Motion;
    pEm->Timer1 = pSce_em->Ctr_flg;
    if (pEm->Type & EM_TYPE_SCE_FLG)
    {
        pEm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH | NECK_FLG_SCE_SPEED;
    }

exit:
    pSce->Data += sizeof(SCE_EM_SET1);
    return SCE_RET_NEXT;
}

ULONG Sce_em_set2(SCE_TASK* pSce)
{
    GLOBAL* pG = &G;
    ULONG* pFlg;    // Enemy_flg or Enemy_flg2, for the spawn check
    ULONG* pExFlg;  // Ex_enemy_flg or Ex_enemy_flg2
    ULONG* pTarget; // array that receives the Flg_on
    ULONG Map;
    UCHAR Prob;     // percent threshold (Rnd_flg)
    UCHAR Bit;      // Em_set_flg bit to set
    LONG Rv;        // Rnd() * 100; shifted right 8 gives 0..99

    pSce_em = (SCE_EM_SET*)pSce->Data;
    // written as in Sce_em_set: if / else if / else with duplicated bodies and direct G accesses,
    // not one ORed condition through pG
    if (G.SaveData.Stage_no >= STAGE_4)
    {
        pFlg = G.SaveData.Enemy_flg2;
        pExFlg = G.SaveData.Ex_enemy_flg2;
    }
    else if (StatFlag(STAT_4TH_SURVIVOR))
    {
        pFlg = G.SaveData.Enemy_flg2;
        pExFlg = G.SaveData.Ex_enemy_flg2;
    }
    else
    {
        pFlg = G.SaveData.Enemy_flg;
        pExFlg = G.SaveData.Ex_enemy_flg;
    }
    Map = Stage_room_to_mapno(pG->SaveData.Stage_no, pG->SaveData.Room_no);
    if (Flg_ck(pG->SaveData.Map_flg, Map) == 0)
    {
        Prob = pSce_em->Rnd_flg;
        Rv = Rnd() * 100;
        if (Rv < 0)
        {
            Rv += 255;
        }
        // a roll below Prob sets the bit in pExFlg, otherwise in pFlg (which blocks the spawn below);
        // each branch reloads Em_set_flg and both reach one Flg_on call
        pTarget = pExFlg;
        if ((ULONG)(Rv >> 8) < (ULONG)Prob)
        {
            Bit = pSce_em->Em_set_flg;
        }
        else
        {
            do { Bit = pSce_em->Em_set_flg; } while (0);
            pTarget = pFlg;
        }
        Flg_on(pTarget, Bit);
    }
    if ((pSce_em->Em_set_flg == EM_SET_FLG_NONE) || (Flg_ck(pFlg, pSce_em->Em_set_flg) == 0))
    {
        {
            UCHAR* pNext;         // free-work cursor
            INT Id;               // G.pEnemy index: Em_no + 2
            UCHAR Ty;             // enemy Id, selects Sc_id
            UCHAR Se;
            ULONG Rv;             // Em_kind_search result, then PartsWork_set result
            ENEMY_WORK* pEw;
            ENEMY_WORK* pEm_prev; // work of the previous spawn
            SCE_EM_SET* pRec;

            Em_bin_load(pSce_em->Id);
            Id = pSce_em->Em_no + 2; // slot 1 (the sub-player) is not counted in Enemy_num
            if (Id != 1)
            {
                pG->Enemy_num++;
            }
            pEw = pG->pEnemy[Id] = (ENEMY_WORK*)pG->pFree_work;
            pEw->Work_no = Id;
            pG->pFree_work += sizeof(ENEMY_WORK);
            if (pG->ppEnemy_end < &pG->pEnemy[Id + 1])
            {
                pG->ppEnemy_end = &pG->pEnemy[Id + 1];
            }
            do { do { pNext = pG->pFree_work; } while (0); } while (0);
            pRec = pSce_em; // loaded before the Be_flg store, which fills the load delay slot
            pEw->Be_flg = EM_BE_ENABLED;
            pEw->Se_type = pRec->Sound_flg;

            // same Se_tmp0 / Se_tmp1 bookkeeping as Sce_em_set
            Se = pSce_em->Sound_flg;
            if (Sce.Se_tmp0 != Se)
            {
                if (Sce.Se_tmp0 != 0)
                {
                    Sce.Se_tmp1 = Se;
                }
                else
                {
                    Sce.Se_tmp0 = Se;
                }
            }

            pEw->Pos_x = pEw->Old_x = pSce_em->Pos_x;
            pEw->Pos_y = pEw->Old_y = pSce_em->Pos_y;
            pEw->Pos_z = pEw->Old_z = pSce_em->Pos_z;
            pEw->Sca_old_x = pSce_em->Pos_x;
            pEw->Sca_old_z = pSce_em->Pos_z;
            pEw->Cdir_x = 0;
            pEw->Cdir_y = pSce_em->Cdir_y;
            pEw->Cdir_z = 0;
            pEw->Id = pSce_em->Id;
            pEw->Type = pSce_em->Type;
            pEw->Em_set_flg = pSce_em->Em_set_flg;
            pEw->Model_type = pSce_em->Model_type;
            pEw->nFloor = pSce_em->nFloor;
            pEw->Ground = pSce_em->nFloor * -1800;
            Ty = pEw->Id;

            *(ULONG*)&pEw->Routine_0 = EM_R0_INIT; // clears the four Routine bytes as one word
            pEw->Damage_flg = 0;
            pEw->Damage_cnt = DAMAGE_CNT_NONE;
            pEw->Status_flg = 0;
            pEw->In_screen = 0;
            pEw->Sce_flg = SCE_FLG_CLEAR;
            pEw->Parts0_pos_y = 4096;
            pEw->Sce_free0 = 0;
            pEw->Sce_free1 = 0;
            pEw->Sce_free2 = 0;
            pEw->Sce_free3 = 0;
            pEw->pTbefore_func = 0;
            pEw->pTafter_func = 0;
            pEw->pOn_om = 0;
            pEw->Kage_ofs = 0;
            pEw->Water = 0;
            pEw->L_pl = 0;
            pEw->L_spl = 0;

            pEw->Sc_id = (Ty < EMD_40) ? PL_SC_ID_EM : PL_SC_ID_PL;
            pEw->nOba = 0;
            pEw->Atd[0].Ofs_x = 0;
            pEw->Atd[0].Ofs_y = -1530;
            pEw->Atd[0].Ofs_z = 0;
            pEw->Atd[0].At_w = 0x1C2;
            pEw->Atd[0].At_h = 0x5FA;
            pEw->Atd[0].At_d = 0x1C2;
            pEw->Atd[0].W = 0x1C2;
            pEw->Atd[0].D = 0x1C2;
            pEw->Root_ck_cnt = Id & 7;

            if (pEw->Id != Sce.C_id)
            {
                Sce.C_id = pEw->Id;
                Sce.C_model_type = pEw->Model_type;
                pEm_prev = Sce.pC_em;
                Sce.pC_em = pEw;
                Rv = Em_kind_search(pEw->Id);
                if (Rv != Sce.C_kind)
                {
                    pEw->Model_type &= ~MODEL_TYPE_SHARE_SUB_ANIM; // cleared when the kind differs from the previous spawn
                }
                Sce.C_kind = (UCHAR)Rv;
                pNext = (UCHAR*)Emd_load(Sce.C_id, pEw, (ULONG)pNext);
                Sce.Type = 0;
                Sce.pCScd = (UCHAR*)G.pRoom->pScd;
                if ((pEw->Model_type & MODEL_TYPE_SHARE_SUB_ANIM) != 0) // take the sub-table pointers from the previous model
                {
                    pEw->pSub0_kan_t_ptr = pEm_prev->pSub0_kan_t_ptr;
                    pEw->pSub0_seq_t_ptr = pEm_prev->pSub0_seq_t_ptr;
                    pEw->pSub1_kan_t_ptr = pEm_prev->pSub1_kan_t_ptr;
                    pEw->pSub1_seq_t_ptr = pEm_prev->pSub1_seq_t_ptr;
                }
            }
            else
            {
                // same model as the previous spawn: reuse its pointers
                pEw->pKan_t_ptr = Sce.pC_em->pKan_t_ptr;
                pEw->pSeq_t_ptr = Sce.pC_em->pSeq_t_ptr;
                pEw->pTmd = Sce.pC_em->pTmd;
                pEw->pTmd2 = Sce.pC_em->pTmd2;
                pEw->pSub0_kan_t_ptr = Sce.pC_em->pSub0_kan_t_ptr;
                pEw->pSub0_seq_t_ptr = Sce.pC_em->pSub0_seq_t_ptr;
                pEw->pSub1_kan_t_ptr = Sce.pC_em->pSub1_kan_t_ptr;
                pEw->pSub1_seq_t_ptr = Sce.pC_em->pSub1_seq_t_ptr;
                pEw->pSa_dat = Sce.pC_em->pSa_dat;
                pEw->Tpage = Sce.pC_em->Tpage;
                pEw->Clut = Sce.pC_em->Clut;
            }
            Rv = PartsWork_set(pEw, (ULONG)pNext);
            pNext = (UCHAR*)PartsWork_link(pEw, Rv, pEw->pKan_t_ptr, 0);
            Sa_dat_set(pEw, pEw->pSa_dat);
            pG->pFree_work = pNext;
            if (StatFlag(STAT_MIRROR_MATRIX))
            {
                pG->pFree_work = (UCHAR*)Mirror_model_cp(pEw, (ULONG)pNext);
            }
            pEw->Move_no = 0;
            pEw->Timer0 = pSce_em->Motion;
            pEw->Timer1 = pSce_em->Ctr_flg;
            if ((pEw->Type & EM_TYPE_SCE_FLG) != 0) // neck starts with yaw locked, pitch frozen, script speed
            {
                pEw->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH | NECK_FLG_SCE_SPEED;
            }
        }
    }
    pSce->Data += sizeof(SCE_EM_SET);
    return SCE_RET_NEXT;
}

ULONG Sce_key_ck(SCE_TASK* pSce)
{
    UCHAR* pData;
    ULONG Res;  // record byte 1; inverted in bit 0 when no key matches
    ULONG Ret;
    ULONG Mask; // KEY_* mask

    pData = pSce->Data;
    Res = pData[1];
    Mask = ((SCE_KEY_CK*)pData)->Key;
    pSce->Data = pData + sizeof(SCE_KEY_CK);
    if ((G.Key & Mask) != 0)
    {
        Ret = Res;
    }
    else
    {
        Ret = Res ^ 1;
    }
    return Ret;
}

ULONG Sce_trg_ck(SCE_TASK* pSce)
{
    UCHAR* pData;
    ULONG Res;  // record byte 1
    ULONG Mask; // KEY_* mask

    pData = pSce->Data;
    Res = pData[1];
    Mask = ((SCE_TRG_CK*)pData)->Key_trg;
    pSce->Data = pData + sizeof(SCE_TRG_CK);
    if (!KeyPress(Mask))
    {
        return Res ^ 1;
    }
    return Res;
}

ULONG Sce_bgm_control(SCE_TASK* pSce)
{
    UCHAR* pData;
    ULONG Res;

    pData = pSce->Data;
    Snd_bgm_ctr(((UINT)pData[1] << BGM_CH_SFT) | ((UINT)pData[2] << BGM_OP_SFT) | ((UINT)pData[3] << BGM_PROG_SFT) | ((UINT)pData[4] << BGM_VOL_SFT) | (UINT)pData[5]);
    Res = SCE_RET_NEXT;
    // empty asm: keeps the return value load ahead of the pointer update
    __asm__ volatile ("" : "=r"(Res) : "0"(Res));
    pSce->Data = pData + sizeof(SCE_BGM_CONTROL);
    return Res;
}

ULONG Sce_bgmtbl_set(SCE_TASK* pSce)
{
    register ULONG D0; // stage (high byte), room
    register ULONG D1; // Main (low byte), Sub track numbers
    register ULONG D2; // control bits (BGM_PANVT_*)

    D0 = *(USHORT*)(pSce->Data + 2);
    D1 = *(USHORT*)(pSce->Data + 4);
    D2 = *(USHORT*)(pSce->Data + 6);

    // called through an INT-returning cast, so its result stays live across the call
    ((LONG (*)(ULONG))Snd_bgm_tbl_set)((D0 << BGMTBL_ROOM_SFT) | D1 | D2);

    pSce->Data += sizeof(SCE_BGMTBL_SET);
    return SCE_RET_NEXT;
}

ULONG Sce_fade_set(SCE_TASK* pSce)
{
    UCHAR* pData;
    UINT Idx;
    SHORT Add; // level change per frame, signed
    USHORT Add_u;
    SHORT* pFade;
    RECT Rc;   // 320x240 rectangle for FadeAdjust

    pData = pSce->Data;
    Idx = pData[1];
    Add = ((SCE_FADE_SET*)pData)->Add;
    Add_u = (USHORT)Add;
    Rc.w = ORTHO_X;
    Rc.x = 0;
    Rc.y = 0;
    Rc.h = ORTHO_Y;
    FadeSet(Idx, pData[2], Add, pData[3], 7);
    FadeAdjust(pData[1], 0, 0, 0, 0, &Rc);
    pFade = &Main.Fade[Idx].Kido;
    if (Add != 0)
    {
        if (Add < 1)
        {
            *pFade = (SHORT)(Add_u - 32768);
        }
        else
        {
            *pFade = 0;
        }
    }
    pSce->Data = pData + sizeof(SCE_FADE_SET);
    return SCE_RET_NEXT;
}

ULONG Sce_fade_adjust(SCE_TASK* pSce)
{
    UCHAR* pData;

    pData = pSce->Data;
    FadeAdjust(pData[1], ((SCE_FADE_ADJUST*)pData)->Brightness, 0, 0, 0, NULL);
    pSce->Data = pData + sizeof(SCE_FADE_ADJUST);
    return SCE_RET_NEXT;
}

ULONG Xa_on(SCE_TASK* pSce)
{
    Xa_play(pSce->Data[1], ((XA_ON*)pSce->Data)->Num);
    G.Status_flg |= STAT_VOICE_OVER;
    pSce->Data += sizeof(XA_ON);
    return SCE_RET_NEXT;
}

ULONG Xa_vol(SCE_TASK* pSce)
{
    UCHAR* pData;

    pData = pSce->Data;
    if (pData[1] < 0x80)
    {
        Cd.Vol = pData[1];
    }
    pSce->Data += sizeof(XA_VOL);
    return SCE_RET_NEXT;
}

ULONG Se_vol(SCE_TASK* pSce)
{
    if (Sce.Se_vol == 0xFF)
    {
        Sce.Se_vol = Volume_Se;
        Volume_Se = (Volume_Se * pSce->Data[1]) / 100;
    }
    else
    {
        Volume_Se = Sce.Se_vol;
        Sce.Se_vol = 0xFF;
    }

    pSce->Data += sizeof(SE_VOL);
    return SCE_RET_NEXT;
}

ULONG Sce_shake_on(SCE_TASK* pSce)
{
    register LONG i;
    register LONG D0;  // slide (record byte 1, signed)
    register LONG D1;  // source line offset (record byte 2, signed)
    register LONG Ofs; // Y offset of the draw environment

    D0 = *(SCHAR*)(pSce->Data + 1);
    D1 = *(SCHAR*)(pSce->Data + 2);

    Ofs = Main.pDb->Draw.ofs[1];

    ((LONG (*)(ULONG, ULONG))line_mode_set)(0, 7);
    i = 0;
    while (i != SCREEN_Y)
    {
        LONG Slide = -D0;
        ((LONG (*)(LONG, LONG, LONG, LONG))line_trans)(i, Slide, D1, Ofs);

        i++;
    }
    ((LONG (*)(VOID))line_scr_end)();

    pSce->Data += sizeof(SCE_SHAKE_ON);
    return SCE_RET_NEXT;
}

ULONG Sce_line_start(SCE_TASK* pSce)
{
    // VOID function called through a value-returning cast; the result is unused
    ((LONG (*)(ULONG, ULONG))line_mode_set)((UINT)pSce->Data[1], (UINT)((SCE_LINE_START*)pSce->Data)->Prio);
    pSce->Data += sizeof(SCE_LINE_START);
    return SCE_RET_NEXT;
}

ULONG Sce_line_main(SCE_TASK* pSce)
{
    UCHAR* pData;

    pData = pSce->Data;
    // VOID function called through a value-returning cast; the result is unused
    ((LONG (*)(LONG, LONG, LONG, LONG))line_trans)((UINT)pData[1], (INT)((SCE_LINE_MAIN*)pData)->Slide_ofs, (INT)((SCE_LINE_MAIN*)pData)->Copy_ofs, (INT)(Main.pDb)->Draw.ofs[1]);
    pSce->Data += sizeof(SCE_LINE_MAIN);
    return SCE_RET_NEXT;
}

ULONG Sce_line_end(SCE_TASK* pSce)
{
    ((INT (*)(VOID))line_scr_end)();
    pSce->Data += sizeof(SCE_LINE_END);
    return SCE_RET_NEXT;
}

ULONG Mizu_div_set(SCE_TASK* pSce)
{
    UCHAR* pPrim0;
    UINT Div_num; // number of primitive sets (record byte 1)
    INT i;
    INT j;
    ULONG Ret;    // pSce->Data, then SCE_RET_NEXT; stays the script pointer when Div_num is 0

    Ret = (ULONG)pSce->Data;
    Div_num = ((UCHAR*)Ret)[1];
    Sce.Mizu_div_max = Div_num;
    if (Div_num != 0)
    {
        Sce.pMizu_div = (POLY_GT4*)G.pFree_work;
        pPrim0 = G.pFree_work;
        G.pFree_work = G.pFree_work + Div_num * 0x548;
        do
        {
            for (i = 0; i < 13; i++)
            {
                for (j = 2; j != 0; j--)
                {
                    // one POLY_GT4 from a Div_prim_coord row of four x/z pairs: u = x * 0x7F / 0x12, v = z * 7, grey rgb
                    ((POLY_GT4*)pPrim0)->tag = 0x0C000000;
                    *(ULONG*)&((POLY_GT4*)pPrim0)->r0 = 0x3E808080;
                    ((POLY_GT4*)pPrim0)->u0 = (UCHAR)(((INT)Div_prim_coord[i][0] * 0x7F) / 0x12);
                    ((POLY_GT4*)pPrim0)->v0 = (UCHAR)(Div_prim_coord[i][1] * 7);
                    *(ULONG*)&((POLY_GT4*)pPrim0)->r1 = 0x00808080;
                    ((POLY_GT4*)pPrim0)->u1 = (UCHAR)(((INT)Div_prim_coord[i][2] * 0x7F) / 0x12);
                    ((POLY_GT4*)pPrim0)->v1 = (UCHAR)(Div_prim_coord[i][3] * 7);
                    *(ULONG*)&((POLY_GT4*)pPrim0)->r2 = 0x00808080;
                    ((POLY_GT4*)pPrim0)->u2 = (UCHAR)(((INT)Div_prim_coord[i][4] * 0x7F) / 0x12);
                    ((POLY_GT4*)pPrim0)->v2 = (UCHAR)(Div_prim_coord[i][5] * 7);
                    *(ULONG*)&((POLY_GT4*)pPrim0)->r3 = 0x00808080;
                    ((POLY_GT4*)pPrim0)->u3 = (UCHAR)(((INT)Div_prim_coord[i][6] * 0x7F) / 0x12);
                    ((POLY_GT4*)pPrim0)->v3 = (UCHAR)(Div_prim_coord[i][7] * 7);
                    pPrim0 = pPrim0 + sizeof(POLY_GT4);
                }
            }
            Div_num--;
        } while (Div_num != 0);
        do { pSce->Data += sizeof(MIZU_DIV_SET); } while (0);
        Ret = SCE_RET_NEXT;
    }
    return Ret;
}

ULONG Keep_Item_ck(SCE_TASK* pSce)
{
    UCHAR* pData;
    UINT Id;
    LONG Idx; // slot found; negative if absent

    pData = pSce->Data;
    Id = pData[1];
    pSce->Data = pData + sizeof(KEEP_ITEM_CK);
    Idx = Search_item_id(Id);
    return (Idx >= 0) ? TRUE : FALSE;
}

ULONG Sce_Item_cmp(SCE_TASK* pSce)
{
    UCHAR* pData;
    UCHAR Num; // quantity of the equipped item, 0 if none
    UCHAR Val;
    ULONG Res; // "Num op Val"; TRUE for an unknown operator

    pData = pSce->Data;
    if ((St.Equip_item_no & 0x80) == 0)
    {
        Num = Inventory(St.Equip_item_no).Num;
    }
    else
    {
        Num = 0;
    }
    // pSce->Data is reloaded instead of using pData + sizeof(SCE_ITEM_CMP)
    pSce->Data += sizeof(SCE_ITEM_CMP);
    Val = pData[2];
    switch (pData[1])
    {
    case EQ:
        Res = (Val == Num);
        break;
    case GT:
        Res = (Val < Num);
        break;
    case GE:
        Res = (Num < Val) ^ 1;
        break;
    case LT:
        Res = (Num < Val);
        break;
    case LE:
        Res = (Val < Num) ^ 1;
        break;
    case NE:
        Res = (Val != Num);
        break;
    case AND:
        Res = ((Val & Num) != 0);
        break;
    default:
        Res = TRUE;
        break;
    }
    return Res;
}

ULONG Sce_Item_lost(SCE_TASK* pSce)
{
    LONG Idx; // slot found; negative if absent

    Idx = Search_item_id((UINT)pSce->Data[1]);
    if (Idx >= 0)
    {
        Inventory(Idx).Id = ITEM_00;
        Inventory(Idx).Num = 0;
        Inventory(Idx).Size = 0;
    }
    Sort_item();
    pSce->Data += sizeof(SCE_ITEM_LOST);
    return SCE_RET_NEXT;
}

ULONG Sce_Item_lost2(SCE_TASK* pSce)
{
    UCHAR* pData;
    LONG Idx; // slot found; negative if absent
    UCHAR Num;

    pData = pSce->Data;
    pSce->Data = pData + sizeof(SCE_ITEM_LOST2);
    Idx = Search_item_id((UINT)pData[1]);
    if (Idx >= 0)
    {
        Num = Inventory(Idx).Num - pData[2];
        Inventory(Idx).Num = Num;
        if (Num == 0)
        {
            Inventory(Idx).Id = ITEM_00;
            Inventory(Idx).Num = 0;
            Inventory(Idx).Size = 0;
        }
        Sort_item();
    }
    return SCE_RET_NEXT;
}

ULONG Weapon_chg(SCE_TASK* pSce)
{
    ULONG Id; // item Id; 0 unequips
    LONG Idx;
    ENEMY_WORK* pPl = (ENEMY_WORK*)&G.Player;

    Id = pSce->Data[1];
    G.Player.Type = (G.Player.Type & PL_TYPE_FLG_MASK) | (USHORT)Id;
    if (Id != ITEM_00)
    {
        Idx = Search_item_id(Id);
        St.Equip_item_no = (UCHAR)Idx;
        St.Equip_item_id = Id;
    }
    else
    {
        St.Equip_item_no = 0x80;
        St.Equip_item_id = ITEM_00;
    }
    Weapon_cls(pPl);
    Pl_weapon_ch(pPl);
    pSce->Data += sizeof(WEAPON_CHG);
    return SCE_RET_NEXT;
}

ULONG Sce_Item_get(SCE_TASK* pSce)
{
    UINT Id;

    Id = (UINT)pSce->Data[1];
    Cd.Fno = ITPS_ITP;
    Cd.Fsize = 0x3000;
    Cd.Fsector = DiscLBA0(floc[ITPS_ITP]) + Id * 6;
    Cd.Fsum = Itp_check_sum[Id];
    Cd_read(ITPS_ITP, (ULONG*)G.pFree_work, CD_READ_PRE_VSYNC, (UCHAR*)"ITP");
    Set_item(Id, (UINT)pSce->Data[2], (ULONG*)((SCE_ITP_BUF*)G.pFree_work)->Item_img);
    pSce->Data += sizeof(SCE_ITEM_GET);
    return SCE_RET_NEXT;
}

ULONG Kage_set(SCE_TASK* pSce)
{
    register KAGE_WORK* pKage;
    register ULONG D0;
    register ULONG D1;
    register ULONG D2;

    switch (pSce->Data[1])
    {
    case PL_WK:
        pKage = (KAGE_WORK*)G.pEnemy[0]->pKage_work;
        break;
    case SPL_WK:
        pKage = (KAGE_WORK*)G.pEnemy[1]->pKage_work;
        break;
    case EM_WK:
        pKage = (KAGE_WORK*)G.pEnemy[*(SCHAR*)(pSce->Data + 2) + 2]->pKage_work; // signed index
        break;
    }
    // pKage stays unassigned for other kinds and is still written through; pSce->Data is reloaded for every field
    D0 = pSce->Data[3];
    D1 = pSce->Data[4];
    D2 = pSce->Data[5];
    // identical arms: the compiler's cross-jump merges them into one call
    if (D0 & 0x80)
    {
        ((ULONG (*)(ULONG*, ULONG))Kage_work_color_set)((ULONG*)pKage, D0 | (D1 << 8) | (D2 << 16));
    }
    else
    {
        ((ULONG (*)(ULONG*, ULONG))Kage_work_color_set)((ULONG*)pKage, D0 | (D1 << 8) | (D2 << 16));
    }
    pKage->Half_x = *(USHORT*)(pSce->Data + 6);
    pKage->Half_z = *(USHORT*)(pSce->Data + 8);
    pKage->Off_x = *(USHORT*)(pSce->Data + 10);
    pKage->Off_z = *(USHORT*)(pSce->Data + 12);
    // both arms are identical
    if (pKage->Half_x)
    {
        pSce->Data += sizeof(KAGE_SET);
        return SCE_RET_NEXT;
    }
    else
    {
        pSce->Data += sizeof(KAGE_SET);
        return SCE_RET_NEXT;
    }
}

ULONG Light_pos_set(SCE_TASK* pSce)
{
    UCHAR* pData;
    UCHAR Axis;
    SHORT (*pPos_work)[3]; // position triple of the light

    pData = pSce->Data;
    pPos_work = (G.pRoom)->pLight[G.SaveData.Cut_no].Pos + pData[2];
    Axis = pData[3];
    switch (Axis)
    {
    case MEMBER_POS_X:
        (*pPos_work)[0] = ((LIGHT_POS_SET*)pData)->Position;
        break;
    case MEMBER_POS_Y:
        (*pPos_work)[1] = ((LIGHT_POS_SET*)pData)->Position;
        break;
    case MEMBER_POS_Z:
        (*pPos_work)[2] = ((LIGHT_POS_SET*)pData)->Position;
        break;
    }
    pSce->Data = pData + sizeof(LIGHT_POS_SET);
    return SCE_RET_NEXT;
}

ULONG Light_kido_set(SCE_TASK* pSce)
{
    UCHAR* pData;

    pData = pSce->Data;
    (G.pRoom)->pLight[G.SaveData.Cut_no].L[pData[1]] = ((LIGHT_KIDO_SET*)pData)->Brightness;
    pSce->Data = pData + sizeof(LIGHT_KIDO_SET);
    return SCE_RET_NEXT;
}

ULONG Light_color_set(SCE_TASK* pSce)
{
    UCHAR* pData;
    UCHAR (*pCol)[3]; // colour triple of the light

    pData = pSce->Data;
    pCol = (G.pRoom)->pLight[G.SaveData.Cut_no].Col + pData[1];
    (*pCol)[0] = pData[2];
    (*pCol)[1] = pData[3];
    (*pCol)[2] = pData[4];
    pSce->Data = pData + sizeof(LIGHT_COLOR_SET);
    return SCE_RET_NEXT;
}

ULONG Light_pos_set2(SCE_TASK* pSce)
{
    UCHAR* pData;
    UCHAR Axis;
    SHORT (*pPos_work)[3]; // position triple of the light

    pData = pSce->Data;
    pPos_work = (G.pRoom)->pLight[pData[1]].Pos + pData[2];
    Axis = pData[3];
    switch (Axis)
    {
    case MEMBER_POS_X:
        (*pPos_work)[0] = ((LIGHT_POS_SET2*)pData)->Position;
        break;
    case MEMBER_POS_Y:
        (*pPos_work)[1] = ((LIGHT_POS_SET2*)pData)->Position;
        break;
    case MEMBER_POS_Z:
        (*pPos_work)[2] = ((LIGHT_POS_SET2*)pData)->Position;
        break;
    }
    pSce->Data = pData + sizeof(LIGHT_POS_SET2);
    return SCE_RET_NEXT;
}

ULONG Light_kido_set2(SCE_TASK* pSce)
{
    UCHAR* pData;

    pData = pSce->Data;
    (G.pRoom)->pLight[pData[2]].L[pData[3]] = ((LIGHT_KIDO_SET2*)pData)->Brightness;
    pSce->Data = pData + sizeof(LIGHT_KIDO_SET2);
    return SCE_RET_NEXT;
}

ULONG Light_color_set2(SCE_TASK* pSce)
{
    UCHAR* pData;
    UCHAR (*pCol)[3]; // colour triple of the light

    pData = pSce->Data;
    pCol = (G.pRoom)->pLight[pData[1]].Col + pData[2];
    (*pCol)[0] = pData[3];
    (*pCol)[1] = pData[4];
    (*pCol)[2] = pData[5];
    pSce->Data = pData + sizeof(LIGHT_COLOR_SET2);
    return SCE_RET_NEXT;
}

ULONG Sce_scr_move(SCE_TASK* pSce)
{
    G.Scrl_y = ((SCE_SCR_MOVE*)pSce->Data)->Scrl_y;
    pSce->Data += sizeof(SCE_SCR_MOVE);
    return SCE_RET_NEXT;
}

ULONG Flr_set(SCE_TASK* pSce)
{
    USHORT* A0; // floor block, then the flag word
    ULONG D0;

    // the block starts with a USHORT count; entries are 12 bytes with the flag word at +10, so entry 0 is at +12 from the
    // block start; the double negation in the address is a code-generation form
    A0 = (USHORT*)(G.pRoom)->pFloor;
    D0 = pSce->Data[1];
    if (D0 < *A0)
    {
        A0 = (USHORT*)(-(-((ULONG)A0 + D0 * 12) - 12));
        if (pSce->Data[2] == 1)
        {
            *A0 &= ~FLOOR_REC_OFF;
        }
        else
        {
            *A0 |= FLOOR_REC_OFF;
        }
    }
    pSce->Data += sizeof(FLR_SET);
    return SCE_RET_NEXT;
}

ULONG Movie_on(SCE_TASK* pSce)
{
    // VOID function called through a value-returning cast; the result is unused
    ((ULONG (*)(ULONG))Init_movie_work)((UINT)pSce->Data[1]);
    pSce->Data += sizeof(MOVIE_ON);
    return SCE_RET_NEXT;
}

ULONG Splc_ret(SCE_TASK* pSce)
{
    ENEMY_WORK* pEw;

    pEw = pSce->pWork;
    SplRoutine(pEw, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT); // Routine_0..3 as one word store
    pEw->pEnemy_neck = &G.Player.Be_flg;
    pEw->Neck_flg = 0;
    pEw->Type = (pEw->Type & (USHORT)~(EM_TYPE_SCE_FLG | EM_TYPE_ROOTCK_OFF)) | EM_TYPE_AUTO_FLG;
    G.Status_flg |= STAT_SUB_PLAYER;
    pEw->Life = G.SaveData.Spl_life;
    pEw->Max_life = 200;
    if ((pEw->Id == EMD_45) || (pEw->Id == EMD_4F))
    {
        SplFree(pEw)->Move_flg &= ~SPL_FLG_LEFT_BEHIND;
    }
    pSce->Data += sizeof(SPLC_RET);
    return SCE_RET_NEXT;
}

ULONG Splc_sce(SCE_TASK* pSce)
{
    ENEMY_WORK* pEw;

    pEw = pSce->pWork;
    SplRoutine(pEw, PL_R0_SCENARIO, DEST_IDLE, RNO_INIT); // Routine_0..3 as one word store
    pEw->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH | NECK_FLG_SCE_SPEED;
    pEw->pEnemy_neck = &pEw->Be_flg;
    pEw->Type = (pEw->Type | (EM_TYPE_SCE_FLG | EM_TYPE_ROOTCK_OFF)) & (USHORT)~EM_TYPE_AUTO_FLG;
    G.Status_flg &= ~STAT_SUB_PLAYER;
    pEw->Life = -1;
    pEw->Max_life = -1;
    pSce->Data += sizeof(SPLC_SCE);
    return SCE_RET_NEXT;
}

ULONG Evt_next2(SCE_TASK* pSce)
{
    G.SaveData.Spl_poison = 0;
    G.SaveData.Spl_life = 200;
    G.pEnemy[1]->Life = 200;
    G.pEnemy[1]->Max_life = 200;
    pSce->Data += sizeof(EVT_NEXT2);
    return SCE_RET_NEXT;
}

ULONG Mirror_set(SCE_TASK* pSce)
{
    G.Status_flg |= STAT_MIRROR_MATRIX;
    G.Mirror_flg = pSce->Data[1];
    G.Mirror_pos = ((MIRROR_SET*)pSce->Data)->Position;
    G.Mirror_min = ((MIRROR_SET*)pSce->Data)->Min;
    G.Mirror_max = ((MIRROR_SET*)pSce->Data)->Max;
    pSce->Data += sizeof(MIRROR_SET);
    return SCE_RET_NEXT;
}

ULONG Sce_parts_bomb(SCE_TASK* pSce)
{
    SCE_PARTS_BOMB* pData;
    PARTS_W* pP_ptr;
    UINT Rgb; // r | g << 8 | b << 16

    pData = (SCE_PARTS_BOMB*)pSce->Data;
    pP_ptr = pSce->pWork->pSin_parts_ptr + pData->Ptr;
    pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
    Rgb = pData->Poly_R;
    Rgb |= (UINT)pData->Poly_G << 8;
    Rgb |= (UINT)pData->Poly_B << 16;
    PartsBomb(pP_ptr)->Cnt0 = 0;
    pP_ptr->Poly_rgb = Rgb;
    PartsBomb(pP_ptr)->V0_x = pData->Free0;
    PartsBomb(pP_ptr)->V0_z = pData->Free2;
    PartsBomb(pP_ptr)->Gxz = pData->Free6;
    PartsBomb(pP_ptr)->V0_y = pData->Free1;
    PartsBomb(pP_ptr)->G = pData->Free3;
    pSce->Data += sizeof(SCE_PARTS_BOMB);
    return SCE_RET_NEXT;
}

ULONG Sce_parts_down(SCE_TASK* pSce)
{
    UCHAR* pData;
    PARTS_W* pP_ptr;

    pData = pSce->Data;
    pP_ptr = pSce->pWork->pSin_parts_ptr + pData[1];
    pP_ptr->Timer3 = 0;
    pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_DOWN | PARTS_BE_KEEP_WORKM | PARTS_BE_OWN_LIGHT;
    pP_ptr->Old_x = ((SCE_PARTS_DOWN*)pData)->Old_x;
    pP_ptr->Old_z = ((SCE_PARTS_DOWN*)pData)->Old_z;
    pP_ptr->Old_y = ((SCE_PARTS_DOWN*)pData)->Old_y;
    pP_ptr->Timer1 = (CHAR)((SCE_PARTS_DOWN*)pData)->Timer1;
    pP_ptr->Old_x2 = ((SCE_PARTS_DOWN*)pData)->Old_x2;
    pP_ptr->Old_y2 = ((SCE_PARTS_DOWN*)pData)->Old_y2;
    pP_ptr->Old_z2 = ((SCE_PARTS_DOWN*)pData)->Old_z2;
    pSce->Data += sizeof(SCE_PARTS_DOWN);
    return SCE_RET_NEXT;
}

ULONG Col_chg_set(SCE_TASK* pSce)
{
    CC_PARTS_WORK* pCcp; // slot owned by the work
    ULONG D0;            // number of slots in use
    ULONG i;
    UCHAR* pData;

    D0 = Cc_work.Ccol_no;
    for (i = 0; i < D0; i++)
    {
        pCcp = &Cc_work.Cc_parts[i];
        if ((ENEMY_WORK*)pCcp->pOm == pSce->pWork)
            goto step;
    }
    goto end;
step:
    pData = pSce->Data;
    pCcp->Cc_ctr = pData[1] | (pCcp->Cc_ctr & (COL_CHG | 0x40));
    pCcp->Cc_cnt = pData[2];
    pCcp->Cc_wait = pData[3];
    pCcp->Cc_num = pData[4];
end:
    pSce->Data += sizeof(COL_CHG_SET);
    return SCE_RET_NEXT;
}

ULONG Plc_heal(SCE_TASK* pSce)
{
    pSce->Data += sizeof(PLC_HEAL);
    G.Player.Poison_timer = 0;
    G.Player.Poison_down = 0;
    G.Player.Life = G.Player.Max_life;
    return SCE_RET_NEXT;
}

ULONG St_map_hint(SCE_TASK* pSce)
{
    St.St_type = ST_TYPE_MAP_HINT;
    Game.Doordemo_flg = DOORDEMO_WAIT;
    Game.Stop_bak = G.Stop_flg;
    G.Status_flg |= STAT_STATUS_SCREEN;
    St.dm00 = pSce->Data[1];
    pSce->Data += sizeof(ST_MAP_HINT);
    return SCE_RET_NEXT;
}

ULONG Sce_em_pos_ck(SCE_TASK* pSce)
{
    UCHAR* pData;
    ENEMY_WORK** ppEm1;
    ENEMY_WORK** ppEm2;
    VECTOR Vec1;
    VECTOR Vec2;
    ULONG Res; // Sca_ck_line result; 0 when nothing is in the way

    pData = pSce->Data;
    ppEm1 = &G.pEnemy[pData[1]];
    ppEm2 = &G.pEnemy[pData[2]];
    Vec1.vx = (*ppEm1)->Pos_x;
    Vec1.vy = (*ppEm1)->Pos_y;
    Vec1.vz = (*ppEm1)->Pos_z;
    Vec2.vx = (*ppEm2)->Pos_x;
    Vec2.vy = (*ppEm2)->Pos_y;
    Vec2.vz = (*ppEm2)->Pos_z;
    pSce->Data = pSce->Data + sizeof(SCE_EM_POS_CK);
    Res = Sca_ck_line(&Vec1, &Vec2, ((SCE_EM_POS_CK*)pData)->Att, pData[3]);
    return (Res == 0);
}

ULONG Poison_ck(SCE_TASK* pSce)
{
    pSce->Data += sizeof(POISON_CK);
    return (G.Player.Poison_timer != 0);
}

ULONG Poison_clr(SCE_TASK* pSce)
{
    *(UINT*)&G.Player.Routine_0 = PL_R0_MOVE; // Routine_0..3 as one word store
    pSce->Data += sizeof(POISON_CLR);
    G.Player.Poison_timer = 0;
    G.Player.Poison_down = 0;
    return SCE_RET_NEXT;
}

ULONG Vib_set0(SCE_TASK* pSce)
{
    // VOID function called through a value-returning cast; the result is unused
    ((INT (*)(LONG, LONG))Pad_vib_set0)(((VIB_SET0*)pSce->Data)->data0, ((VIB_SET0*)pSce->Data)->data1);
    pSce->Data += sizeof(VIB_SET0);
    return SCE_RET_NEXT;
}

ULONG Vib_set1(SCE_TASK* pSce)
{
    UCHAR* pData;

    pData = pSce->Data;
    // VOID function called through a value-returning cast; the result is unused
    ((UCHAR (*)(LONG, LONG, LONG))Pad_vib_set1)(((VIB_SET1*)pData)->data0, pData[1], ((VIB_SET1*)pData)->data1);
    pSce->Data += sizeof(VIB_SET1);
    return SCE_RET_NEXT;
}

ULONG Vib_fade_set(SCE_TASK* pSce)
{
    UCHAR* pData;

    pData = pSce->Data;
    // VOID function called through a value-returning cast; the result is unused
    ((LONG (*)(LONG, LONG, LONG, LONG))Pad_vib_fade_set)(((VIB_FADE_SET*)pData)->data2, pData[2], pData[3], ((VIB_FADE_SET*)pData)->data3);
    pSce->Data += sizeof(VIB_FADE_SET);
    return SCE_RET_NEXT;
}
