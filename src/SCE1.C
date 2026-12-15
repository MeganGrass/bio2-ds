/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SCE1.C
 */

#define EM_SUB_TU_RND_ALT_DECL

#include "MATRIX.H"
#include "TYPES.H"
#include <LIBGS.H>
#include <LIBGTE.H>
#include "SCE1.H"
#include "DOOR.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "OM.H"
#include "OMA.H"
#include "PL_WEP2.H"
#include "ROOM.H"
#include "SCE0.H"
#include "SCE_AT.H"
#include "SUB.H"
#include "SCE\SCE_SCRIPT.H"
#include "LIB\DIV_CK.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_MESSAGE.H"
#include "FLAG\FLAG_STATUS.H"
#include "SCE\SCE_AOT.H"
#include "SCE\SCE_FLAG.H"
#include "SCE\SCE_ITEM.H"
#include "SCE\SCE_OM.H"
#include "SCE\SCE_OPERATOR.H"
#include "SCE\SCE_WORK.H"
#include "SPL\SPL_TBL.H"

#include "FLAG\FLAG_ADDR.H"
#include "STAGE\STAGE.H"

ULONG Break_point(SCE_TASK* pSce)
{
    pSce->Data += sizeof(BREAK_POINT);
    return SCE_RET_NEXT;
}

ULONG Nop(SCE_TASK* pSce)
{
    pSce->Data += sizeof(NOP);
    return SCE_RET_NEXT;
}

ULONG Evt_end(SCE_TASK* pSce)
{
    LONG Sub_ctr;  // Gosub depth; 0 = top level
    UCHAR* D0;     // return address of the caller level
    LONG Ifel_ctr; // if depth of the caller level

    Sub_ctr = (SCHAR)pSce->Sub_ctr;
    if (Sub_ctr != 0)
    {
        Sub_ctr--;
        D0 = pSce->Ret_addr[Sub_ctr];
        Ifel_ctr = (SCHAR)pSce->Ifel_ctr[Sub_ctr];
        pSce->Sub_ctr = Sub_ctr;
        pSce->Data = D0;
        pSce->pS_SP = &pSce->Stack[Sub_ctr][Ifel_ctr + 1];
        return SCE_RET_NEXT;
    }
    pSce->Status = 0;
    return SCE_RET_YIELD;
}

ULONG Evt_next(SCE_TASK* pSce)
{
    pSce->Data += sizeof(EVT_NEXT);
    return SCE_RET_YIELD;
}

ULONG Evt_chain(SCE_TASK* pSce)
{
    Event_init(pSce, (UINT)pSce->Data[3]);
    return SCE_RET_NEXT;
}

ULONG Evt_exec(SCE_TASK* pSce)
{
    UCHAR* pData;
    UCHAR Evt_no;
    UCHAR Task_level;

    pData = pSce->Data;
    Task_level = pData[1];
    Evt_no = pData[3];
    pSce->Data = pData + sizeof(EVT_EXEC);
    Event_exec((UINT)Task_level, (UINT)Evt_no);
    return SCE_RET_NEXT;
}

ULONG Evt_kill(SCE_TASK* pSce)
{
    Sce.Sce_task[pSce->Data[1]].Status = 0;
    pSce->Data += sizeof(EVT_KILL);
    return SCE_RET_NEXT;
}

ULONG Ifel_ck(SCE_TASK* pSce)
{
    UCHAR* pData;
    ULONG D0; // jump target pushed on the if stack

    pData = pSce->Data;
    pSce->Data = pData + sizeof(IFEL_CK);
    D0 = (ULONG)pSce->Data + ((IFEL_CK*)pData)->Ofs;
    pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr]++;
    *pSce->pS_SP++ = D0;
    return SCE_RET_NEXT;
}

ULONG Else_ck(SCE_TASK* pSce)
{
    pSce->pS_SP = pSce->pS_SP + -1;
    pSce->Data = pSce->Data + ((ELSE_CK*)pSce->Data)->Ofs;
    pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr] = pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr] - 1;
    return SCE_RET_NEXT;
}

ULONG Endif(SCE_TASK* pSce)
{
    pSce->pS_SP = pSce->pS_SP + -1;
    pSce->Data += sizeof(ENDIF);
    pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr] = pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr] - 1;
    return SCE_RET_NEXT;
}

ULONG Sleep(SCE_TASK* pSce)
{
    LONG Sub_idx;   // Sub_ctr, sign-extended
    UCHAR Loop_cnt; // new loop level
    UCHAR* pData;

    pData = pSce->Data;
    Sub_idx = (SCHAR)pSce->Sub_ctr;
    pSce->Data = pData + sizeof(((SLEEP*)pData)->Opcode);
    Loop_cnt = pSce->Loop_ctr[Sub_idx] + 1;
    pSce->Loop_ctr[Sub_idx] = Loop_cnt;
    pSce->Lcnt[Sub_idx][(SCHAR)Loop_cnt] = ((SLEEP*)pData)->Lcnt;
    return SCE_RET_NEXT;
}

ULONG Sleeping(register SCE_TASK* pSce)
{
    register ULONG Sub_ctr;

    Sub_ctr = pSce->Sub_ctr;
    if (--pSce->Lcnt[Sub_ctr][pSce->Loop_ctr[Sub_ctr]] == 0)
    {
        pSce->Data += sizeof(SLEEPING);
        pSce->Loop_ctr[Sub_ctr]--;
    }
    return SCE_RET_YIELD;
}

ULONG Wsleep(SCE_TASK* pSce)
{
    pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] = pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] + 1;
    pSce->Data += sizeof(WSLEEP);
    return SCE_RET_NEXT;
}

ULONG Wsleeping(SCE_TASK* pSce)
{
    if (!StatFlag(STAT_VOICE_OVER) && !MessageFlag(MESS_ON))
    {
        pSce->Data += sizeof(WSLEEPING);
        pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] = pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] - 1;
    }
    return SCE_RET_YIELD;
}

ULONG For(register SCE_TASK* pSce)
{
    register ULONG D0;       // break offset
    register ULONG Sub_ctr;
    register ULONG Loop_ctr; // new loop level
    register UCHAR* pData;

    pData = pSce->Data;
    Sub_ctr = (SCHAR)pSce->Sub_ctr;
    if (((FOR*)pData)->Lcnt != 0)
    {
        Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
        D0 = ((FOR*)pData)->Ofs;
        pSce->Lcnt[Sub_ctr][(SCHAR)Loop_ctr] = ((FOR*)pData)->Lcnt;
        pData += sizeof(FOR);
        pSce->Data = pData;
        pSce->Lbreak[Sub_ctr][(SCHAR)Loop_ctr] = pData + D0;
        pSce->Lstack[Sub_ctr][(SCHAR)Loop_ctr] = pData;
        pSce->Loop_if_class[Sub_ctr][(SCHAR)Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    }
    else
    {
        D0 = ((FOR*)pData)->Ofs;
        pSce->Data = pData + D0 + sizeof(FOR);
    }
    return SCE_RET_NEXT;
}

ULONG For2(SCE_TASK* pSce)
{
    register ULONG D0;       // break offset
    register ULONG Sub_ctr;
    register ULONG Loop_ctr; // new loop level
    register UCHAR* pData;

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    if ((&G.SaveData.F_atari)[pData[5]])
    {
        Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
        D0 = ((FOR2*)pData)->Ofs;
        pSce->Lcnt[Sub_ctr][Loop_ctr] = (&G.SaveData.F_atari)[pData[5]];
        pSce->Data = pData += sizeof(FOR2);
        pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
        pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
        pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    }
    else
    {
        D0 = ((FOR2*)pData)->Ofs;
        pSce->Data = pData + D0 + sizeof(FOR2);
    }
    return SCE_RET_NEXT;
}

ULONG Next(SCE_TASK* pSce)
{
    ULONG Sub_idx;
    ULONG Loop_idx;

    Sub_idx = pSce->Sub_ctr;
    Loop_idx = pSce->Loop_ctr[Sub_idx];
    if (--pSce->Lcnt[Sub_idx][Loop_idx])
    {
        pSce->Data = pSce->Lstack[Sub_idx][Loop_idx];
    }
    else
    {
        pSce->Data += sizeof(NEXT);
        pSce->Loop_ctr[Sub_idx]--;
    }
    return SCE_RET_NEXT;
}

ULONG While(register SCE_TASK* pSce)
{
    register ULONG D0;       // break offset
    register ULONG Loop_ctr; // new loop level
    register ULONG Sub_ctr;
    register UCHAR* pData;

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    D0 = ((WHILE*)pData)->Ofs;
    pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
    pData += sizeof(WHILE);
    pSce->Data = pData;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    if (While_main(pSce, pData, (SCHAR)pData[-3]) != 0)
    {
        return SCE_RET_NEXT;
    }
    else
    {
        pSce->Data = pSce->Lbreak[Sub_ctr][Loop_ctr];
        pSce->Loop_ctr[Sub_ctr]--;
        return SCE_RET_NEXT;
    }
}

ULONG Ewhile(SCE_TASK* pSce)
{
    SCHAR Sub_idx;

    Sub_idx = pSce->Sub_ctr;
    pSce->Data = pSce->Lstack[Sub_idx][pSce->Loop_ctr[Sub_idx]];
    pSce->Loop_ctr[Sub_idx] = pSce->Loop_ctr[Sub_idx] - 1;
    return SCE_RET_NEXT;
}

ULONG Do(register SCE_TASK* pSce)
{
    register ULONG D0;       // break offset
    register ULONG Sub_ctr;
    register ULONG Loop_ctr; // new loop level
    register UCHAR* pData;

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    D0 = ((DO*)pData)->Ofs;
    pData += sizeof(DO);
    pSce->Data = pData;
    pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    return SCE_RET_NEXT;
}

ULONG Edwhile(SCE_TASK* pSce)
{
    ULONG Sub_ctr;
    UCHAR* pCmd;  // record start
    ULONG Ret;
    UCHAR* pData; // first condition term

    pCmd = pSce->Data;
    pData = pCmd + sizeof(EDWHILE);
    pSce->Data = pData;
    Sub_ctr = (SCHAR)pSce->Sub_ctr;
    Ret = While_main(pSce, pData, pCmd[1]);
    if (Ret != 0)
    {
        pSce->Data = pSce->Lstack[Sub_ctr][pSce->Loop_ctr[Sub_ctr]];
        return SCE_RET_NEXT;
    }
    else
    {
        pSce->Loop_ctr[Sub_ctr]--;
        return SCE_RET_NEXT;
    }
}

ULONG While_main(SCE_TASK* pSce, UCHAR* pData, UCHAR Ofs)
{
    SHORT Logic_op; // joins the term to the previous result: 0 = AND, nonzero = OR
    UINT Ret;
    UINT Cmd_ret;
    UCHAR* pEnd;    // end of the condition terms

    pEnd = pData + Ofs;
    Ret = ((SCE_JMP_FUNC)(Sce_jmp_tbl[*pData]))(pSce);
    pData = pSce->Data;
    while (pData != pEnd)
    {
        Logic_op = ((SCE_COND*)pData)->Logic_op;
        pData += sizeof(((SCE_COND*)pData)->Logic_op);
        pSce->Data = pData;
        // the term starts at pData - 2; Op is its opcode
        Cmd_ret = ((SCE_JMP_FUNC)(Sce_jmp_tbl[((SCE_COND*)(pData - 2))->Op]))(pSce);
        pData = pSce->Data;
        if (Logic_op != 0)
        {
            Ret |= Cmd_ret;
        }
        else
        {
            Ret &= Cmd_ret;
        }
    }
    return Ret;
}

ULONG Switch(register SCE_TASK* pSce)
{
    register ULONG D0;       // break offset, then case skip offset
    register ULONG D1;       // record opcode, then the case value
    register ULONG D2;       // switched save-data value
    register ULONG Work_no;  // save-data halfword number
    register ULONG Sub_ctr;
    register ULONG Loop_ctr; // new loop level
    register UCHAR* pData;   // case record cursor

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    Work_no = pData[1];
    D0 = ((SWITCH*)pData)->Ofs;
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    pData += sizeof(SWITCH);
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];

    D2 = (&G.SaveData.F_atari)[Work_no];

    while (1)
    {
        if ((D1 = *pData) == 21)
        {
            pData += sizeof(DEFAULT);
            break;
        }
        if (D1 == 22)
        {
            pSce->Loop_ctr[Sub_ctr]--;
            pData += sizeof(ESWITCH);
            break;
        }
        D0 = ((CASE*)pData)->Ofs;
        D1 = ((CASE*)pData)->Expression;
        pData += sizeof(CASE);
        if (D2 == D1)
        {
            break;
        }
        pData += D0;
    }
    pSce->Data = pData;
    return SCE_RET_NEXT;
}

ULONG Case(SCE_TASK* pSce)
{
    pSce->Data += sizeof(CASE);
    return SCE_RET_NEXT;
}

ULONG Default(SCE_TASK* pSce)
{
    pSce->Data += sizeof(DEFAULT);
    return SCE_RET_NEXT;
}

ULONG Eswitch(SCE_TASK* pSce)
{
    pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] = pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] - 1;
    pSce->Data += sizeof(ESWITCH);
    return SCE_RET_NEXT;
}

ULONG Goto(SCE_TASK* pSce)
{
    ULONG Sub_idx;
    UCHAR Ifel_val; // if depth at the target
    UCHAR Loop_val; // loop level at the target
    LONG Jmp_ofs;   // signed offset from the record start
    UCHAR* pData;

    Sub_idx = (SCHAR)pSce->Sub_ctr;
    pData = pSce->Data;
    Ifel_val = pData[1];
    Loop_val = pData[2];
    Jmp_ofs = ((GOTO*)pData)->Ofs;
    pSce->Ifel_ctr[Sub_idx] = Ifel_val;
    // Ifel_val is unsigned: a stored 0xFF (-1) gives stack index 256, past the row
    pSce->pS_SP = pSce->Stack[Sub_idx] + (Ifel_val + 1);
    pSce->Loop_ctr[Sub_idx] = Loop_val;
    pSce->Data = pData + Jmp_ofs;
    return SCE_RET_NEXT;
}

ULONG Gosub(SCE_TASK* pSce)
{
    register ULONG D0;     // event number
    register ULONG Sub_ctr;
    register UCHAR* pData; // record, then the event offset table

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    D0 = pData[1];
    pData += sizeof(GOSUB);
    pSce->Ret_addr[Sub_ctr] = pData;
    Sub_ctr++;
    pSce->Ifel_ctr[Sub_ctr] = -1;
    pSce->Loop_ctr[Sub_ctr] = -1;
    pSce->pS_SP = pSce->Stack[Sub_ctr];
    pData = Sce.pCScd;
    pSce->Data = pData + ((USHORT*)pData)[D0];
    pSce->Sub_ctr = Sub_ctr;
    return SCE_RET_NEXT;
}

ULONG Return(SCE_TASK* pSce)
{
    SCHAR Sub_idx; // caller level

    Sub_idx = (SCHAR)(pSce->Sub_ctr - 1);
    pSce->Sub_ctr = Sub_idx;
    pSce->Data = pSce->Ret_addr[Sub_idx];
    pSce->pS_SP = pSce->Stack[Sub_idx] + ((SCHAR)pSce->Ifel_ctr[Sub_idx] + 1);
    return SCE_RET_NEXT;
}

ULONG Break(SCE_TASK* pSce)
{
    INT Sub_idx;
    INT Loop_idx;

    Sub_idx = (SCHAR)pSce->Sub_ctr;
    Loop_idx = pSce->Loop_ctr[Sub_idx];
    pSce->Data = pSce->Lbreak[Sub_idx][Loop_idx];
    pSce->Ifel_ctr[Sub_idx] = pSce->Loop_if_class[Sub_idx][Loop_idx];
    pSce->Loop_ctr[Sub_idx] = Loop_idx - 1;
    return SCE_RET_NEXT;
}

ULONG Work_copy(SCE_TASK* pSce)
{
    ULONG Dst_ofs; // destination offset from the record end
    UCHAR* pData;
    UCHAR D0;
    UCHAR D2;      // nonzero: store a halfword, zero: a byte

    pData = pSce->Data;
    D0 = pData[1];
    Dst_ofs = pData[2];
    D2 = pData[3];
    pData += sizeof(WORK_COPY);
    pSce->Data = pData;
    if (D2 != 0)
    {
        *(SHORT*)(pData + Dst_ofs) = G.SaveData.Sce_work[D0 - 4];
    }
    else
    {
        pData[Dst_ofs] = (UCHAR)G.SaveData.Sce_work[D0 - 4];
    }
    return SCE_RET_NEXT;
}

ULONG Rbj_reset(SCE_TASK* pSce)
{
    // called through a LONG-returning cast for code generation
    ((LONG (*)(VOID))Replace_rdt)();
    Sce.Rbj_reset_flg = 1;
    pSce->Data += sizeof(RBJ_RESET);
    return SCE_RET_NEXT;
}

ULONG Ck(SCE_TASK* pSce)
{
    UCHAR* pData;
    LONG D0;
    LONG D1;
    LONG D2;
    ULONG* pFlg;

    pData = pSce->Data;
    D0 = pData[1];
    D1 = ((CK*)pData)->Bit_OnOff; // bit selector; LONG so that D1 >> 8 is an arithmetic shift
    pSce->Data = pData + sizeof(CK);
    pFlg = Flg_addr[D0] + ((D1 >> 5) & 7);
    // the if/else form keeps the masked word in its own register
    if (*pFlg & (0x80000000U >> (D1 & 0x1F)))
    {
        D2 = TRUE;
    }
    else
    {
        D2 = FALSE;
    }
    if ((D1 >> 8) == 0)
    {
        D2 ^= 1;
    }
    return D2;
}

ULONG Set(SCE_TASK* pSce)
{
    UCHAR* pData;
    UCHAR D0;
    LONG D1;
    LONG D2; // operation: 0 clear, 1 set, 7 toggle
    ULONG* pFlg;
    ULONG Top;
    LONG Bit;

    pData = pSce->Data;
    D0 = pData[1];
    D1 = pData[2];
    D2 = pData[3];
    pSce->Data = pData + sizeof(SET);
    pFlg = Flg_addr[D0] + (D1 >> 5);
    Bit = D1 & 0x1F;
    Top = 0x80000000U;
    switch (D2)
    {
    case 0:
        *pFlg &= ~(Top >> Bit);
        return SCE_RET_NEXT;
    case 1:
        *pFlg |= Top >> Bit;
        return SCE_RET_NEXT;
    case 7:
        *pFlg ^= Top >> Bit;
        return SCE_RET_NEXT;
    }
    return SCE_RET_NEXT;
}

ULONG Cmp(SCE_TASK* pSce)
{
    LONG Cmp_val;
    LONG Var_val;
    UINT Cmp_word; // operator (high byte), variable number (low byte)
    UCHAR* pData;
    UINT Var_no;   // variables are numbered from 4

    pData = pSce->Data;
    Cmp_word = ((CMP*)pData)->Flag_Operator;
    Cmp_val = ((CMP*)pData)->Num;
    pSce->Data = pData + sizeof(CMP);
    Var_no = Cmp_word & 0xFF;
    Var_val = G.SaveData.Sce_work[Var_no - 4];
    switch (Cmp_word >> 8)
    {
    case EQ:
        return (ULONG)(Var_val == Cmp_val);
    case GT:
        return (ULONG)(Cmp_val < Var_val);
    case GE:
        return (Var_val < Cmp_val) ^ 1;
    case LT:
        return (ULONG)(Var_val < Cmp_val);
    case LE:
        return (Cmp_val < Var_val) ^ 1;
    case NE:
        return (ULONG)(Var_val != Cmp_val);
    case AND:
        return (ULONG)((Var_val & Cmp_val) != 0);
    }
}

ULONG Save(SCE_TASK* pSce)
{
    UCHAR Var_no; // variables are numbered from 4
    LONG Set_val;
    UCHAR* pData;

    pData = pSce->Data;
    Var_no = pData[1];
    Set_val = ((struct SAVE*)pData)->Num;
    pSce->Data = pData + sizeof(struct SAVE);
    G.SaveData.Sce_work[Var_no - 4] = Set_val;
    return SCE_RET_NEXT;
}

ULONG Copy(SCE_TASK* pSce)
{
    UCHAR Dst_no;
    UCHAR Src_no;
    UCHAR* pData;

    pData = pSce->Data;
    Dst_no = pData[1];
    Src_no = pData[2];
    pSce->Data = pData + sizeof(COPY);
    G.SaveData.Sce_work[Dst_no - 4] = G.SaveData.Sce_work[Src_no - 4];
    return SCE_RET_NEXT;
}

ULONG Calc(SCE_TASK* pSce)
{
    LONG Imm;
    USHORT Cmd_word; // operation (low byte), destination variable (high byte)
    UCHAR* pData;

    pData = pSce->Data;
    Cmd_word = ((CALC*)pData)->Operator_Flag;
    Imm = ((CALC*)pData)->Num;
    pSce->Data = pData + sizeof(CALC);
    Calc_branch(Cmd_word & 0xFF, G.SaveData.Sce_work + ((Cmd_word >> 8) - 4), (INT)Imm);
    return SCE_RET_NEXT;
}

ULONG Calc2(SCE_TASK* pSce)
{
    // the LONG types of these locals are kept for code generation
    LONG Op_no;
    LONG Dst_no;
    LONG Src_val;
    UCHAR* pData;

    pData = pSce->Data;
    Op_no = pData[1];
    Dst_no = pData[2];
    Src_val = G.SaveData.Sce_work[pData[3] - 4];
    pSce->Data = pData + sizeof(CALC2);
    Calc_branch(Op_no, G.SaveData.Sce_work + (Dst_no - 4), Src_val);
    return SCE_RET_NEXT;
}

VOID Calc_branch(ULONG Exp, SHORT* Ans, LONG Num)
{
    LONG Value;

    switch (Exp)
    {
    case CALC_ADD:
        Value = (USHORT)*Ans + Num;
        break;
    case CALC_SUB:
        Value = (USHORT)*Ans - Num;
        break;
    case CALC_MUL:
        *Ans = *Ans * Num;
        return;
    case CALC_DIV:
        {
            INT q;
            DIV_S(q, (INT)*Ans, Num);
            *Ans = (SHORT)q;
        }
        return;
    case CALC_MOD:
        {
            INT r;
            MOD_S(r, (INT)*Ans, Num);
            *Ans = (SHORT)r;
        }
        return;
    case CALC_OR:
        Value = (USHORT)*Ans | Num;
        break;
    case CALC_AND:
        Value = (USHORT)*Ans & Num;
        break;
    case CALC_XOR:
        Value = (USHORT)*Ans ^ Num;
        break;
    case CALC_NOT:
        Value = ~(USHORT)*Ans;
        break;
    case CALC_SL:
        Value = (USHORT)*Ans << Num;
        break;
    case CALC_SR_16BIT:
        Value = (INT)(USHORT)*Ans >> Num;
        break;
    case CALC_SR_32BIT:
        Value = (INT)*Ans >> Num;
        break;
    default:
        return;
    }
    *Ans = Value;
}

ULONG Sce_rnd(SCE_TASK* pSce)
{
    pSce->Data += sizeof(SCE_RND);
    Sce_rnd_set();
    return SCE_RET_NEXT;
}

ULONG Cut_chg(SCE_TASK* pSce)
{
    ULONG D0; // cut number (CUT_NO_MASK); CUT_NO_BG_CHG resets Bg_chg_flg
    ULONG* pStatus_flg;

    // G.Status_flg is cached in a local across the Cut_chg_main call
    pStatus_flg = &G.Status_flg;
    *pStatus_flg |= STAT_CAM_LOCK;
    D0 = pSce->Data[1];
    Cut_chg_main(D0 & CUT_NO_MASK);
    *pStatus_flg |= STAT_CAM_CHANGE;
    if ((D0 & CUT_NO_BG_CHG) != 0)
    {
        Main.Bg_chg_flg = BG_CHG_NONE;
    }
    pSce->Data += sizeof(CUT_CHG);
    return SCE_RET_NEXT;
}

ULONG Cut_old(SCE_TASK* pSce)
{
    Cut_chg_main((UINT)Sce.Cut_old);
    G.Status_flg = (G.Status_flg | STAT_CAM_CHANGE) & ~STAT_CAM_LOCK;
    pSce->Data += sizeof(CUT_OLD);
    return SCE_RET_NEXT;
}

VOID Cut_chg_main(ULONG Cut_no)
{
    Sce.Cut_old = G.SaveData.Cut_no;
    G.SaveData.Cut_no = Cut_no;
    Main.Bg_chg_flg = BG_CHG_NEW_CUT;
    Cut_change(Cut_no);
}

ULONG Cut_auto(SCE_TASK* pSce)
{
    if (pSce->Data[1] == 1)
    {
        G.Status_flg &= ~STAT_CAM_LOCK;
    }
    else
    {
        G.Status_flg |= STAT_CAM_LOCK;
    }
    pSce->Data += sizeof(CUT_AUTO);
    return SCE_RET_NEXT;
}

ULONG Cut_replace(SCE_TASK* pSce)
{
    register ULONG D0; // cut number to swap
    register ULONG D1; // cut number to swap
    register VCUT* pCcut;
    UCHAR Fcut;        // from-cut of the entry; 0xFF ends the table
    ULONG cur;         // copy of Fcut for the compares

    D0 = pSce->Data[1];
    D1 = pSce->Data[2];
    pCcut = G.pRoom->pVcut;
    Fcut = pCcut->Fcut;
    while (Fcut != 0xFF)
    {
        cur = Fcut;
        if (cur == D0)
        {
            pCcut->Fcut = D1;
        }
        else if (cur == D1)
        {
            pCcut->Fcut = D0;
        }
        if (pCcut->Tcut == D0)
        {
            pCcut->Tcut = D1;
        }
        else if (pCcut->Tcut == D1)
        {
            pCcut->Tcut = D0;
        }
        pCcut++;
        Fcut = pCcut->Fcut;
    }
    if ((G.Cccut_next)->Fcut == D0)
    {
        Cut_change(D1);
    }
    pSce->Data += sizeof(CUT_REPLACE);
    return SCE_RET_NEXT;
}

ULONG Cut_be_set(register SCE_TASK* pSce)
{
    register ULONG D0; // from-cut to find, then the entry offset
    register ULONG Be_val;
    register VCUT* pCcut = G.pRoom->pVcut;

    D0 = pSce->Data[1];
    while (pCcut->Fcut != D0)
    {
        pCcut++;
    }

    D0 = pSce->Data[2];
    Be_val = pSce->Data[3];
    pCcut += D0;
    pCcut->Be_flg = Be_val;

    pSce->Data += sizeof(CUT_BE_SET);
    return SCE_RET_NEXT;
}

ULONG Message_on(SCE_TASK* pSce)
{
    UCHAR Mess_no;
    UCHAR Attr_b;
    USHORT Stop_hi; // high half of the Stop_flg bits
    UCHAR* pData;

    pData = pSce->Data;
    Mess_no = pData[2];
    Attr_b = pData[3];
    Stop_hi = ((MESSAGE_ON*)pData)->Stop_data;
    pSce->Data = pData + sizeof(MESSAGE_ON);
    MessageSet(0, 0, Attr_b | MESS_PRESET_ROOM, (UINT)Mess_no, (UINT)Stop_hi << 0x10);
    G.Stop_flg |= (UINT)Stop_hi << 0x10;
    return SCE_RET_NEXT;
}

ULONG Aot_set(SCE_TASK* pSce)
{
    SCE_AOT** ppAot; // slot in G.Sce_aot

    ppAot = &G.Sce_aot[pSce->Data[1]];
    if (*ppAot == NULL)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pSce->Data + 2);
    pSce->Data += sizeof(AOT_SET);
    return SCE_RET_NEXT;
}

ULONG Aot_set_4p(SCE_TASK* pSce)
{
    SCE_AOT** ppAot; // slot in G.Sce_aot

    ppAot = &G.Sce_aot[pSce->Data[1]];
    if (*ppAot == NULL)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pSce->Data + 2);
    pSce->Data[3] |= SAT_POINT4;
    pSce->Data += sizeof(AOT_SET_4P);
    return SCE_RET_NEXT;
}

ULONG Door_aot_set(SCE_TASK* pSce)
{
    SCE_AOT** ppAot; // slot in G.Sce_aot

    ppAot = &G.Sce_aot[pSce->Data[1]];
    if (*ppAot == NULL)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pSce->Data + 2);
    pSce->Data += sizeof(DOOR_AOT_SET);
    return SCE_RET_NEXT;
}

ULONG Door_aot_set_4p(SCE_TASK* pSce)
{
    SCE_AOT** ppAot; // slot in G.Sce_aot

    ppAot = &G.Sce_aot[pSce->Data[1]];
    if (*ppAot == NULL)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pSce->Data + 2);
    pSce->Data[3] |= SAT_POINT4;
    pSce->Data += sizeof(DOOR_AOT_SET_4P);
    return SCE_RET_NEXT;
}

ULONG Item_aot_set(SCE_TASK* pSce)
{
    volatile INT Rsv[2]; // unused; gives the function its frame size
    UCHAR Work_a;        // AOT slot number, then the item action flags
    USHORT Flg_bit;      // taken-flag bit
    ULONG Ret;           // nonzero: already taken
    ULONG* p;            // item flag array of the stage
    UCHAR* pData;
    UINT Ob_no;          // object-model slot (0x20 or more: none)
    GLOBAL* pG;

    pG = &G;
    pData = pSce->Data;
    Flg_bit = ((ITEM_AOT_SET*)pData)->Item_flg;
    Ob_no = (UINT)pData[0x14];
    pSce->Data = pData + sizeof(ITEM_AOT_SET);
    Work_a = pData[1];
    if (pG->Sce_aot[Work_a] == NULL)
    {
        pG->nSce_aot++;
    }
    pG->Sce_aot[Work_a] = (SCE_AOT*)(pData + 2);
    if (STAGE_4 < pG->SaveData.Stage_no)
    {
        p = Flg_addr[FLAG_ITEM_2];
    }
    else
    {
        p = Flg_addr[FLAG_ITEM];
    }
    Ret = Flg_ck((ULONG*)p, (UINT)Flg_bit);
    if (Ret != 0)
    {
        pG->Sce_aot[Work_a]->Id = SCE_NOTHING;
        if (Ob_no < 0x20)
        {
            pG->Ob_model[Ob_no].Be_flg = OM_SLOT_FREED;
            pG->Ob_model[Ob_no].Free0 = 0;
        }
    }
    else
    {
        if (Ob_no < 0x20)
        {
            Work_a = pData[0x15];
            pG->Ob_model[Ob_no].Free0 = Work_a;
            if ((Work_a & ITEM_ACTION_BE_FLG) != 0)
            {
                pG->Ob_model[Ob_no].Be_flg = OM_SLOT_FREED;
            }
        }
    }
    return SCE_RET_NEXT;
}

ULONG Item_aot_set2(SCE_TASK* pSce)
{
    register ULONG D0;     // AOT slot number, then the item action flags
    register ULONG Flg_no; // taken-flag bit
    register ULONG Om_no;  // object-model slot (32 or more: none)
    register ULONG* A0;    // item flag array of the stage
    register ULONG* A1;    // Ex_item flag array of the stage
    register ULONG Rate;   // percent chance of the Ex_item bit
    register UCHAR* pData;
    register GLOBAL* pG;
    SVECTOR Svec;          // unused; gives the function its frame size

    pG = &G;
    pData = pSce->Data;

    Flg_no = *(USHORT*)(pData + 0x12);
    Om_no = pData[0x14];
    pSce->Data = pData + sizeof(ITEM_AOT_SET2);

    D0 = pData[1];
    if (pG->Sce_aot[D0] == 0)
    {
        pG->nSce_aot++;
    }
    pG->Sce_aot[D0] = (SCE_AOT*)(pData + 2);

    if (G.SaveData.Stage_no >= STAGE_5)
    {
        A0 = Flg_addr[FLAG_ITEM_2];
        A1 = Flg_addr[FLAG_EX_1];
    }
    else
    {
        A0 = Flg_addr[FLAG_ITEM];
        A1 = Flg_addr[FLAG_EX_0];
    }

    if (!Flg_ck(pG->SaveData.Map_flg, Stage_room_to_mapno(pG->SaveData.Stage_no, pG->SaveData.Room_no)))
    {
        Rate = pData[0x16];
        if ((ULONG)((INT)Rnd() * 100 / 256) < Rate)
        {
            Flg_on(A1, Flg_no);
        }
        else
        {
            Flg_on(A0, Flg_no);
        }
    }

    if (Flg_ck(A0, Flg_no))
    {
        pG->Sce_aot[D0]->Id = SCE_NOTHING;
        if (Om_no < 32)
        {
            pG->Ob_model[Om_no].Be_flg = OM_SLOT_FREED;
            pG->Ob_model[Om_no].Free0 = 0;
        }
    }
    else if (Om_no < 32)
    {
        D0 = pData[0x15];
        pG->Ob_model[Om_no].Free0 = D0;
        if (D0 & ITEM_ACTION_BE_FLG)
        {
            pG->Ob_model[Om_no].Be_flg = OM_SLOT_FREED;
        }
    }

    return SCE_RET_NEXT;
}

ULONG Item_aot_set_4p(SCE_TASK* pSce)
{
    volatile INT Rsv[2]; // unused; gives the function its frame size
    UCHAR Work_a;        // AOT slot number, then the item action flags
    USHORT Flg_bit;      // taken-flag bit
    ULONG Ret;           // nonzero: already taken
    ULONG* p;            // item flag array of the stage
    UCHAR* pData;
    UINT Ob_no;          // object-model slot (0x20 or more: none)
    GLOBAL* pG;

    pG = &G;
    pData = pSce->Data;
    Flg_bit = ((ITEM_AOT_SET_4P*)pData)->Item_flg;
    Ob_no = (UINT)pData[0x1C];
    pData[3] |= SAT_POINT4;
    pSce->Data = pData + sizeof(ITEM_AOT_SET_4P);
    Work_a = pData[1];
    if (pG->Sce_aot[Work_a] == NULL)
    {
        pG->nSce_aot++;
    }
    pG->Sce_aot[Work_a] = (SCE_AOT*)(pData + 2);
    if (STAGE_4 < pG->SaveData.Stage_no)
    {
        p = Flg_addr[FLAG_ITEM_2];
    }
    else
    {
        p = Flg_addr[FLAG_ITEM];
    }
    Ret = Flg_ck((ULONG*)p, (UINT)Flg_bit);
    if (Ret != 0)
    {
        pG->Sce_aot[Work_a]->Id = SCE_NOTHING;
        if (Ob_no < 0x20)
        {
            pG->Ob_model[Ob_no].Be_flg = OM_SLOT_FREED;
            pG->Ob_model[Ob_no].Free0 = 0;
        }
    }
    else
    {
        if (Ob_no < 0x20)
        {
            Work_a = pData[0x1D];
            pG->Ob_model[Ob_no].Free0 = Work_a;
            if ((Work_a & ITEM_ACTION_BE_FLG) != 0)
            {
                pG->Ob_model[Ob_no].Be_flg = OM_SLOT_FREED;
            }
        }
    }
    return SCE_RET_NEXT;
}

ULONG Aot_reset(SCE_TASK* pSce)
{
    register ULONG D0;  // old AOT type, then data halfword 0
    register ULONG D1;  // data halfword 1
    register ULONG D2;  // data halfword 2
    register SHORT* A0; // data part
    register SCE_AOT* pAot;
    register UCHAR* pData;

    pData = pSce->Data;
    pAot = G.Sce_aot[(SCHAR)pData[1]];
    D0 = pAot->Type;
    pAot->Id = pData[2];
    pAot->Type = pData[3] | (D0 & SAT_POINT4);
    if (D0 & SAT_POINT4)
    {
        A0 = (SHORT*)&((SCE_AOT*)&pAot->Data)->W;
    }
    else
    {
        A0 = (SHORT*)&pAot->Data;
    }
    D0 = ((AOT_RESET*)pData)->Data0;
    D1 = ((AOT_RESET*)pData)->Data1;
    D2 = ((AOT_RESET*)pData)->Data2;
    A0[1] = D1;
    A0[0] = D0;
    A0[2] = D2;
    pSce->Data = pData + sizeof(AOT_RESET);
    return SCE_RET_NEXT;
}

ULONG Aot_on(SCE_TASK* pSce)
{
    SCE_AOT* pArg; // data part passed to the handler

    pCAot = G.Sce_aot[pSce->Data[1]];
    // four-point entry: the data part is the W field of the overlaid SCE_AOT
    pArg = (SCE_AOT*)&((SCE_AOT*)&pCAot->Data)->W;
    if (!AotType(pCAot, SAT_POINT4))
    {
        pArg = (SCE_AOT*)&pCAot->Data;
    }
    Sce_at_jump_tbl[pCAot->Id](pArg);
    pSce->Data += sizeof(AOT_ON);
    return SCE_RET_NEXT;
}

ULONG Obj_model_set(SCE_TASK* pSce)
{
    OBJ_MODEL_WORK* pOm;
    GLOBAL* pG = &G;
    UINT Om_no;
    UINT Sup_mode;      // bits 6-7 of Sup_flg
    UCHAR Sup_flg;      // parent type (bits 6-7), parent number (bits 0-5)
    ULONG* pTmd;
    UCHAR* pData;
    LONG Work_a;        // record fields copied into pOm
    LONG Work_b;
    LONG Work_d;
    LONG Pos_z;
    CC_PARTS_WORK* pCc; // color-change slot

    pData = pSce->Data;

    Om_no = pData[1];
    pOm = &pG->Ob_model[Om_no];

    Work_a = pData[2];
    Work_b = pData[6];
    Work_d = ((OBJ_MODEL_SET*)pData)->Type;
    pOm->Id = Work_a;
    pOm->nFloor = Work_b;
    pOm->Type = Work_d;

    Sup_flg = pData[7];
    if (pOm->Be_flg)
    {
        pOm->Be_flg = 0;
    }
    else
    {
        pOm->Be_flg = (SHORT)(((OBJ_MODEL_SET*)pData)->Be_flg | OM_ENABLED);
    }

    // extends pObj_work_end to cover this slot
    if (G.pObj_work_end < pOm + 1)
    {
        G.pObj_work_end = pOm + 1;
    }

    Work_a = ((OBJ_MODEL_SET*)pData)->Attribute;
    Work_b = ((OBJ_MODEL_SET*)pData)->Pos_x;
    Work_d = ((OBJ_MODEL_SET*)pData)->Pos_y;
    Pos_z = ((OBJ_MODEL_SET*)pData)->Pos_z;
    pOm->Attribute = Work_a;
    pOm->Pos_x = Work_b;
    pOm->Pos_y = Work_d;
    pOm->Pos_z = Pos_z;

    if (Work_a & OM_DISABLED_2)
    {
        pOm->Be_flg &= ~OM_ENABLED;
    }

    Work_a = ((OBJ_MODEL_SET*)pData)->Cdir_x;
    Work_b = ((OBJ_MODEL_SET*)pData)->Cdir_y;
    Work_d = ((OBJ_MODEL_SET*)pData)->Cdir_z;

    pOm->Cdir_x = Work_a;
    pOm->Cdir_y = Work_b;
    pOm->Cdir_z = Work_d;
    Work_a = ((OBJ_MODEL_SET*)pData)->Ofs_x;
    Work_b = ((OBJ_MODEL_SET*)pData)->Ofs_y;
    Work_d = ((OBJ_MODEL_SET*)pData)->Ofs_z;
    pOm->Atd[0].Ofs_x = Work_a;
    pOm->Atd[0].Ofs_y = Work_b;
    pOm->Atd[0].Ofs_z = Work_d;
    Work_a = ((OBJ_MODEL_SET*)pData)->At_w;
    Work_b = ((OBJ_MODEL_SET*)pData)->At_h;
    Work_d = ((OBJ_MODEL_SET*)pData)->At_d;
    pOm->Atd[0].At_w = Work_a;
    pOm->Atd[0].At_h = Work_b;
    pOm->Atd[0].At_d = Work_d;
    pOm->Parts.Be_flg = PARTS_BE_PRESENT;

    Sup_mode = Sup_flg & ON_KIND_MASK;
    switch (Sup_mode)
    {
    case ON_WORLD:
        pOm->pSuper = (ULONG*)&GsIDMATRIX;
        break;
    case ON_PL:
        pOm->pSuper = (ULONG*)pG->Player.M;
        break;
    case ON_EM:
        pOm->pSuper = (ULONG*)pG->pEnemy[Sup_flg & ON_NO_MASK]->M;
        break;
    case ON_OM:
        pOm->pSuper = (ULONG*)&pG->Ob_model[Sup_flg & ON_NO_MASK].Workm;
        break;
    }

    pTmd = pG->pRoom->pOmodel[Om_no].Tmd_adr;
    if (pTmd != (ULONG*)pG->pRoom)
    {
        Om_init(Om_no, pTmd);
    }
    else
    {
        pOm->Be_flg = 0;
    }

    RotMatrix((SVECTOR*)&pOm->Cdir_x, (MATRIX*)pOm->M);
    CompM((MATRIX*)pOm->pSuper, (MATRIX*)pOm->M, &pOm->Workm);

    Work_a = pData[3];
    Work_b = pData[4];
    Work_d = pData[5];

    if (Work_a & (COL_CHG | 0x40))
    {
        pCc = &Cc_work.Cc_parts[Cc_work.Ccol_no];
        pCc->Cc_ctr = Work_a;
        pCc->Cc_wait = Work_b;
        pCc->Cc_num = Work_d;
        pCc->Cc_cnt = 0;
        pCc->pOm = pOm;
        Cc_work.Ccol_no++;
    }

    Oma_set_ofs(pOm);

    pSce->Data = pData + sizeof(OBJ_MODEL_SET);

    return SCE_RET_NEXT;
}

ULONG Super_set(SCE_TASK* pSce)
{
    GLOBAL* pG = &G;
    UCHAR Sup_no;  // parent part number; bit 7: a sub-part
    MATRIX* pMat;
    UINT Sup_val;  // parent type (bits 6-7), parent number (bits 0-5)
    UINT Sup_mode; // bits 6-7 of Sup_val
    ENEMY_WORK* pEm;
    UCHAR* pData;
    LONG Work_a;   // record fields copied into pEm
    LONG Work_b;
    LONG Work_c;

    pData = pSce->Data;
    pEm = pSce->pWork;
    Sup_val = (UINT)pData[2];
    Sup_no = pData[3];
    Sup_mode = Sup_val & ON_KIND_MASK;
    switch (Sup_mode)
    {
    case ON_WORLD:
        pEm->pSuper = (ULONG*)&GsIDMATRIX;
        goto work_params;
    case ON_PL:
        if ((Sup_no & ON_PARTS) != 0)
        {
            pMat = &pG->Player.pSin_parts_ptr[Sup_no & ON_PARTS_NO_MASK].Workm;
        }
        else
        {
            pMat = (MATRIX*)pG->Player.M;
        }
        break;
    case ON_EM:
        // Sup_val - ON_EM is the enemy number (Sup_val & ON_NO_MASK)
        if ((Sup_no & ON_PARTS) != 0)
        {
            pEm->pSuper = (ULONG*)&pG->pEnemy[Sup_val - ON_EM]->pSin_parts_ptr[Sup_no & ON_PARTS_NO_MASK].Workm;
            goto work_params;
        }
        pMat = (MATRIX*)&pG->pEnemy[Sup_val - ON_EM]->M;
        break;
    case ON_OM:
        pMat = &pG->Ob_model[Sup_val - ON_OM].Workm;
        break;
    default:
        goto work_params;
    }
    pEm->pSuper = (ULONG*)pMat;
work_params:
    Work_a = ((SUPER_SET*)pData)->Pos_x;
    Work_b = ((SUPER_SET*)pData)->Pos_y;
    Work_c = ((SUPER_SET*)pData)->Pos_z;
    pEm->Pos_x = Work_a;
    pEm->Pos_y = Work_b;
    pEm->Pos_z = Work_c;
    Work_a = ((SUPER_SET*)pData)->Cdir_x;
    Work_b = ((SUPER_SET*)pData)->Cdir_y;
    Work_c = ((SUPER_SET*)pData)->Cdir_z;
    pEm->Cdir_x = Work_a;
    pEm->Cdir_y = Work_b;
    pEm->Cdir_z = Work_c;
    pSce->Data = pData + sizeof(SUPER_SET);
    return SCE_RET_NEXT;
}

ULONG Super_on(SCE_TASK* pSce)
{
    UCHAR Sup_no;     // parent part number; bit 7: a sub-part
    UINT Sup_val;     // parent type (bits 6-7), parent number (bits 0-5)
    MATRIX* pMat;
    ENEMY_WORK* pEm;
    UCHAR* pData;
    LONG Work_a;      // record fields
    LONG Work_b;
    LONG Work_c;
    MATRIX Loc_mtx;   // built from the record offset and rotation
    MATRIX World_mtx; // Loc_mtx composed with the parent matrix
    SVECTOR Rot_v;    // record rotation, then the +X unit direction
    SVECTOR Dir_w;    // direction in world space

    pData = pSce->Data;
    Sup_val = (UINT)pData[2];
    Sup_no = pData[3];
    switch (Sup_val & ON_KIND_MASK)
    {
    case ON_WORLD:
        pMat = &GsIDMATRIX;
        break;
    case ON_PL:
        if ((Sup_no & ON_PARTS) != 0)
        {
            pMat = (MATRIX*)&G.Player.pSin_parts_ptr[Sup_no & ON_PARTS_NO_MASK].Workm;
        }
        else
        {
            pMat = (MATRIX*)G.Player.M;
        }
        break;
    case ON_EM:
        if ((Sup_no & ON_PARTS) != 0)
        {
            pEm = G.pEnemy[Sup_val - ON_EM];
            pMat = (MATRIX*)&pEm->pSin_parts_ptr[Sup_no & ON_PARTS_NO_MASK].Workm;
        }
        else
        {
            pMat = (MATRIX*)&G.pEnemy[Sup_val - ON_EM]->M;
        }
        break;
    case ON_OM:
        pMat = &G.Ob_model[Sup_val - ON_OM].Workm;
        break;
    }
    Work_a = ((SUPER_ON*)pData)->Mat_x;
    Work_b = ((SUPER_ON*)pData)->Mat_y;
    Work_c = ((SUPER_ON*)pData)->Mat_z;
    Loc_mtx.t[0] = Work_a;
    Loc_mtx.t[1] = Work_b;
    Loc_mtx.t[2] = Work_c;
    Work_a = ((SUPER_ON*)pData)->Rot_x;
    Work_b = ((SUPER_ON*)pData)->Rot_y;
    Work_c = ((SUPER_ON*)pData)->Rot_z;
    Rot_v.vx = Work_a;
    Rot_v.vy = Work_b;
    Rot_v.vz = Work_c;
    RotMatrix(&Rot_v, (MATRIX*)&Loc_mtx);
    CompM(pMat, &Loc_mtx, &World_mtx);
    pEm = pSce->pWork;
    pEm->Pos_x = World_mtx.t[0];
    pEm->Pos_y = World_mtx.t[1];
    pEm->Pos_z = World_mtx.t[2];
    Rot_v.vx = 1000;
    Rot_v.vy = 0;
    Rot_v.vz = 0;
    ApplyMatrixSV((MATRIX*)&World_mtx, &Rot_v, (SVECTOR*)&Dir_w);
    Bow_3D(&Dir_w, (SVECTOR*)&Rot_v);
    pEm->Cdir_x = Rot_v.vx;
    pEm->Cdir_y = Rot_v.vy;
    pEm->Cdir_z = Rot_v.vz + ANGLE_90;
    pSce->Data = pData + sizeof(SUPER_ON);
    return SCE_RET_NEXT;
}

ULONG Super_reset(SCE_TASK* pSce)
{
    LONG Cdir_x; // kept signed; a direct copy would load it unsigned
    LONG Dir_y_s;
    LONG Dir_z_s;
    ENEMY_WORK* pEm;
    UCHAR* pData;
    LONG Wm_x;   // world position to keep
    LONG Wm_y;
    LONG Wm_z;

    pEm = pSce->pWork;
    pData = pSce->Data;
    Wm_x = pEm->Workm.t[0];
    Wm_y = pEm->Workm.t[1];
    Wm_z = pEm->Workm.t[2];
    pEm->pSuper = (ULONG*)&GsIDMATRIX;
    pEm->Pos_x = Wm_x;
    pEm->Pos_y = Wm_y;
    pEm->Pos_z = Wm_z;
    Dir_y_s = ((SUPER_RESET*)pData)->Cdir_y;
    Dir_z_s = ((SUPER_RESET*)pData)->Cdir_z;
    Cdir_x = ((SUPER_RESET*)pData)->Cdir_x;
    pEm->Cdir_x = Cdir_x;
    pEm->Cdir_y = Dir_y_s;
    pEm->Cdir_z = Dir_z_s;
    pSce->Data = pData + sizeof(SUPER_RESET);
    return SCE_RET_NEXT;
}

ULONG Work_set(SCE_TASK* pSce)
{
    UCHAR Kind;
    UCHAR* pData;
    ENEMY_WORK* pEm; // object model viewed as a work
    INT Idx;         // signed index within the kind

    pData = pSce->Data;
    // six word stores clear the twelve speed fields
    *(ULONG*)&pSce->Spd_x = 0;
    *(ULONG*)&pSce->Spd_z = 0;
    *(ULONG*)&pSce->Dspd_y = 0;
    *(ULONG*)&pSce->Aspd_x = 0;
    *(ULONG*)&pSce->Aspd_z = 0;
    *(ULONG*)&pSce->Adspd_y = 0;
    Kind = pData[1];
    Idx = (INT)(SCHAR)pData[2];
    pSce->Data = pData + sizeof(WORK_SET);
    switch (Kind)
    {
    case PL_WK:
        pSce->pWork = G.pEnemy[0];
        break;
    case SPL_WK:
        pSce->pWork = G.pEnemy[1];
        break;
    case EM_WK:
        pSce->pWork = G.pEnemy[Idx + 2];
        break;
    case OM_WK:
        pEm = (ENEMY_WORK*)(G.Ob_model + Idx);
        pSce->pWork = pEm;
        break;
    case WORK_TYPE_DOOR:
        pSce->pWork = (ENEMY_WORK*)pDwork[Idx];
        break;
    }
    return SCE_RET_NEXT;
}

ULONG Parts_set(SCE_TASK* pSce)
{
    SHORT Parts_v;
    PARTS_W* pParts;
    UCHAR* pData;

    pData = pSce->Data;
    Parts_v = ((PARTS_SET*)pData)->Num;
    pParts = pSce->pWork->pSin_parts_ptr + (SCHAR)pData[2];
    switch ((SCHAR)pData[3])
    {
    case PARTS_BE_FLG:
        *(SHORT*)&pParts->Be_flg = Parts_v;
        break;
    case PARTS_BE_FLG2:
        *((SHORT*)&pParts->Be_flg + 1) = Parts_v;
        break;
    case PARTS_RGB0:
        *(SHORT*)&pParts->Poly_rgb = Parts_v;
        break;
    case PARTS_RGB1:
        ((CVECTOR*)&pParts->Poly_rgb)->b = (CHAR)Parts_v;
        break;
    case PARTS_DIR_X:
        pParts->Cdir_x = Parts_v;
        break;
    case PARTS_CDIR_Y:
        pParts->Cdir_y = Parts_v;
        break;
    case PARTS_CDIR_Z:
        pParts->Cdir_z = Parts_v;
        break;
    }
    pSce->Data += sizeof(PARTS_SET);
    return SCE_RET_NEXT;
}

ULONG Speed_set(SCE_TASK* pSce)
{
    UCHAR Spd_idx;
    USHORT Spd_val;
    UCHAR* pData;

    pData = pSce->Data;
    Spd_idx = pData[1];
    Spd_val = ((SPEED_SET*)pData)->Num;
    pSce->Data = pData + sizeof(SPEED_SET);
    // Spd_x, Spd_y, Spd_z, Dspd_x ... Adspd_z are consecutive SHORTs in SCE_TASK
    ((SHORT*)&pSce->Spd_x)[Spd_idx] = (SHORT)Spd_val;
    return SCE_RET_NEXT;
}

ULONG Add_speed(SCE_TASK* pSce)
{
    ULONG S0; // X speed, then X rotation speed
    ULONG S1; // Y speed, then Y rotation speed
    ULONG S2; // Z speed, then Z rotation speed
    ENEMY_WORK* pEm;

    pEm = pSce->pWork;
    S0 = pSce->Spd_x;
    S1 = pSce->Spd_y;
    S2 = pSce->Spd_z;
    pEm->Pos_x += S0;
    pEm->Pos_y += S1;
    pEm->Pos_z += S2;
    S0 = pSce->Dspd_x;
    S1 = pSce->Dspd_y;
    S2 = pSce->Dspd_z;
    pEm->Cdir_x += S0;
    pEm->Cdir_y += S1;
    pEm->Cdir_z += S2;
    pSce->Data += sizeof(ADD_SPEED);
    return SCE_RET_NEXT;
}

ULONG Add_aspeed(SCE_TASK* pSce)
{
    pSce->Spd_x += pSce->Aspd_x;
    pSce->Spd_y += pSce->Aspd_y;
    pSce->Spd_z += pSce->Aspd_z;
    pSce->Dspd_x += pSce->Adspd_x;
    pSce->Dspd_y += pSce->Adspd_y;
    pSce->Dspd_z += pSce->Adspd_z;
    pSce->Data += sizeof(ADD_ASPEED);
    return SCE_RET_NEXT;
}

ULONG Pos_set(SCE_TASK* pSce)
{
    LONG S0;
    LONG S1;
    LONG S2;
    UCHAR* pData;
    ENEMY_WORK* pEm;

    pData = pSce->Data;
    pEm = pSce->pWork;
    S0 = ((POS_SET*)pData)->Pos_x;
    S1 = ((POS_SET*)pData)->Pos_y;
    S2 = ((POS_SET*)pData)->Pos_z;
    pData += sizeof(POS_SET);
    pEm->Pos_x = S0;
    pEm->Pos_y = S1;
    pEm->Pos_z = S2;
    pSce->Data = pData;
    return SCE_RET_NEXT;
}

ULONG Dir_set(SCE_TASK* pSce)
{
    LONG Cdir_x; // kept signed; a direct copy would load it unsigned
    LONG Dir_y_s;
    LONG Dir_z_s;
    UCHAR* pData;
    ENEMY_WORK* pEm;

    pData = pSce->Data;
    pEm = pSce->pWork;
    Dir_y_s = ((DIR_SET*)pData)->Cdir_y;
    Dir_z_s = ((DIR_SET*)pData)->Cdir_z;
    Cdir_x = ((DIR_SET*)pData)->Cdir_x;
    pEm->Cdir_x = Cdir_x;
    pEm->Cdir_y = Dir_y_s;
    pEm->Cdir_z = Dir_z_s;
    pSce->Data = pData + sizeof(DIR_SET);
    return SCE_RET_NEXT;
}

ULONG Member_set(SCE_TASK* pSce)
{
    Member_set_branch(pSce->pWork, (UINT)pSce->Data[1], (INT)((MEMBER_SET*)pSce->Data)->Num);
    pSce->Data += sizeof(MEMBER_SET);
    return SCE_RET_NEXT;
}

ULONG Member_set2(SCE_TASK* pSce)
{
    Member_set_branch(pSce->pWork, (UINT)pSce->Data[1], (INT)G.SaveData.Sce_work[pSce->Data[2] - 4]);
    pSce->Data += sizeof(MEMBER_SET2);
    return SCE_RET_NEXT;
}

VOID Member_set_branch(ENEMY_WORK* pW, ULONG Member, LONG D0)
{
    switch (Member)
    {
    case MEMBER_BE_FLAG0:       *(USHORT*)&pW->Be_flg = D0; break;
    case MEMBER_BE_FLAG1:       *((USHORT*)&pW->Be_flg + 1) = D0; break;
    case MEMBER_ROUTINE0:       pW->Routine_0 = D0; break;
    case MEMBER_ROUTINE1:       pW->Routine_1 = D0; break;
    case MEMBER_ROUTINE2:       pW->Routine_2 = D0; break;
    case MEMBER_ROUTINE3:       pW->Routine_3 = D0; break;
    case MEMBER_ID:             pW->Id = D0; break;
    case MEMBER_TYPE:           pW->Type = D0; break;
    case MEMBER_AT_OBJ_NO:      pW->At_obj_no = D0; break;
    case MEMBER_AT_SCE_NO:      pW->At_sce_no = D0; break;
    case MEMBER_ATTRIBUTE:      pW->Attribute = D0; break;
    case MEMBER_POS_X:          pW->Pos_x = D0; break;
    case MEMBER_POS_Y:          pW->Pos_y = D0; break;
    case MEMBER_POS_Z:          pW->Pos_z = D0; break;
    case MEMBER_CDIR_X:         pW->Cdir_x = D0; break;
    case MEMBER_CDIR_Y:         pW->Cdir_y = D0; break;
    case MEMBER_CDIR_Z:         pW->Cdir_z = D0; break;
    case MEMBER_NFLOOR:         pW->nFloor = D0; break;
    case MEMBER_STATUS_FLAG:    pW->Status_flg = D0; break;
    case MEMBER_GROUND:         pW->Ground = D0; break;
    case MEMBER_DEST_X:         pW->Dest_x = D0; break;
    case MEMBER_DEST_Z:         pW->Dest_z = D0; break;
    case MEMBER_SCE_FLAG:       pW->Sce_flg = D0; break;
    case MEMBER_SCE_FREE0:      pW->Sce_free0 = D0; break;
    case MEMBER_SCE_FREE1:      pW->Sce_free1 = D0; break;
    case MEMBER_SCE_FREE2:      pW->Sce_free2 = D0; break;
    case MEMBER_SCE_FREE3:      pW->Sce_free3 = D0; break;
    case MEMBER_SPD_X_BYTE:     *(UCHAR*)&pW->Spd_x = D0; break;
    case MEMBER_SPD_X:          pW->Spd_x = D0; break;
    case MEMBER_SPD_Y:          pW->Spd_y = D0; break;
    case MEMBER_SPD_Z:          pW->Spd_z = D0; break;
    case MEMBER_HOKAN_FLAG:     pW->Hokan_flg = D0; break;
    case MEMBER_OFS_X:          pW->Atd[0].Ofs_x = D0; break;
    case MEMBER_OFS_Y:          pW->Atd[0].Ofs_y = D0; break;
    case MEMBER_OFS_Z:          pW->Atd[0].Ofs_z = D0; break;
    case MEMBER_AT_W:           pW->Atd[0].At_w = D0; break;
    case MEMBER_AT_H:           pW->Atd[0].At_h = D0; break;
    case MEMBER_AT_D:           pW->Atd[0].At_d = D0; break;
    case MEMBER_PARTS0_POS_Y:   pW->Parts0_pos_y = D0; break;
    case MEMBER_SCA_OLD_X:      pW->Sca_old_x = D0; break;
    case MEMBER_SCA_OLD_Z:      pW->Sca_old_z = D0; break;
    case MEMBER_FREE1:          *(USHORT*)&pW->Free[1] = D0; break;
    case MEMBER_FREE2:          *((USHORT*)&pW->Free[1] + 1) = D0; break;
    case MEMBER_DAMAGE_CNT:     pW->Damage_cnt = D0; break;
    }
}

ULONG Member_copy(SCE_TASK* pSce)
{
    ULONG Dst_no;
    ULONG Mem_no;
    SCHAR* pData;

    // both operand bytes are read signed (plain char is unsigned in this build)
    pData = (SCHAR*)pSce->Data;
    Dst_no = pData[1];
    Mem_no = pData[2];
    pSce->Data = (UCHAR*)(pData + sizeof(MEMBER_COPY));
    G.SaveData.Sce_work[Dst_no - 4] = (SHORT)Load_member_branch(pSce->pWork, Mem_no);
    return SCE_RET_NEXT;
}

ULONG Member_cmp(SCE_TASK* pSce)
{
    INT Cmp_word; // operator (high byte), member number (low byte)
    UCHAR* pData;
    UINT Mem_val;
    ULONG Ret;    // result; also the operator range check
    INT Cmp_op;
    UINT Cmp_val;

    pData = pSce->Data;
    Cmp_word = ((MEMBER_CMP*)pData)->Member_Operator;
    Cmp_val = (UINT)((MEMBER_CMP*)pData)->Num;
    pSce->Data = pData + sizeof(MEMBER_CMP);
    // the do/while(0) keeps the copy of the call result ahead of the range test
    do { Mem_val = Load_member_branch(pSce->pWork, Cmp_word & 0xFF); } while (0);
    Cmp_op = Cmp_word >> 8;
    Ret = (ULONG)((UINT)Cmp_op < 7);
    if (Ret != 0)
    {
        switch (Cmp_op)
        {
        case EQ:      return (ULONG)(Mem_val == Cmp_val);
        case GT:      return (ULONG)((INT)Cmp_val < (INT)Mem_val);
        case GE:      return ((INT)Mem_val < (INT)Cmp_val) ^ 1;
        case LT:      return (ULONG)((INT)Mem_val < (INT)Cmp_val);
        case LE:      return ((INT)Cmp_val < (INT)Mem_val) ^ 1;
        case NE:      return (ULONG)(Mem_val != Cmp_val);
        case AND: Ret = (ULONG)((Mem_val & Cmp_val) != 0); break;
        }
    }
    return Ret;
}

LONG Load_member_branch(ENEMY_WORK* pW, ULONG Member)
{
    UINT Ret;

    Ret = (UINT)(Member < 0x2C);
    if (Ret != 0)
    {
        switch (Member)
        {
        case MEMBER_BE_FLAG0:       Ret = (UINT)(USHORT)pW->Be_flg; break;
        case MEMBER_BE_FLAG1:       Ret = (UINT)*((USHORT*)&pW->Be_flg + 1); break;
        case MEMBER_ROUTINE0:       Ret = (UINT)pW->Routine_0; break;
        case MEMBER_ROUTINE1:       Ret = (UINT)pW->Routine_1; break;
        case MEMBER_ROUTINE2:       Ret = (UINT)pW->Routine_2; break;
        case MEMBER_ROUTINE3:       Ret = (UINT)pW->Routine_3; break;
        case MEMBER_ID:             Ret = (UINT)pW->Id; break;
        case MEMBER_TYPE:           Ret = (UINT)pW->Type; break;
        case MEMBER_AT_OBJ_NO:      Ret = (UINT)pW->At_obj_no; break;
        case MEMBER_AT_SCE_NO:      Ret = (UINT)pW->At_sce_no; break;
        case MEMBER_ATTRIBUTE:      Ret = pW->Attribute; break;
        case MEMBER_POS_X:          Ret = pW->Pos_x; break;
        case MEMBER_POS_Y:          Ret = pW->Pos_y; break;
        case MEMBER_POS_Z:          Ret = pW->Pos_z; break;
        case MEMBER_CDIR_X:         Ret = (UINT)pW->Cdir_x; break;
        case MEMBER_CDIR_Y:         Ret = (UINT)pW->Cdir_y; break;
        case MEMBER_CDIR_Z:         Ret = (UINT)pW->Cdir_z; break;
        case MEMBER_NFLOOR:         Ret = (UINT)pW->nFloor; break;
        case MEMBER_STATUS_FLAG:    Ret = (UINT)pW->Status_flg; break;
        case MEMBER_GROUND:         Ret = (UINT)pW->Ground; break;
        case MEMBER_DEST_X:         Ret = (UINT)pW->Dest_x; break;
        case MEMBER_DEST_Z:         Ret = (UINT)pW->Dest_z; break;
        case MEMBER_SCE_FLAG:       Ret = (UINT)pW->Sce_flg; break;
        case MEMBER_SCE_FREE0:      Ret = (UINT)pW->Sce_free0; break;
        case MEMBER_SCE_FREE1:      Ret = (UINT)pW->Sce_free1; break;
        case MEMBER_SCE_FREE2:      Ret = (UINT)pW->Sce_free2; break;
        case MEMBER_SCE_FREE3:      Ret = (UINT)pW->Sce_free3; break;
        case MEMBER_SPD_X_BYTE:     Ret = (UINT)(UCHAR)pW->Spd_x; break;
        case MEMBER_SPD_X:          Ret = (UINT)pW->Spd_x; break;
        case MEMBER_SPD_Y:          Ret = (UINT)pW->Spd_y; break;
        case MEMBER_SPD_Z:          Ret = (UINT)pW->Spd_z; break;
        case MEMBER_HOKAN_FLAG:     Ret = (UINT)pW->Hokan_flg; break;
        case MEMBER_OFS_X:          Ret = (UINT)pW->Atd[0].Ofs_x; break;
        case MEMBER_OFS_Y:          Ret = (UINT)pW->Atd[0].Ofs_y; break;
        case MEMBER_OFS_Z:          Ret = (UINT)pW->Atd[0].Ofs_z; break;
        case MEMBER_AT_W:           Ret = (UINT)pW->Atd[0].At_w; break;
        case MEMBER_AT_H:           Ret = (UINT)pW->Atd[0].At_h; break;
        case MEMBER_AT_D:           Ret = (UINT)pW->Atd[0].At_d; break;
        case MEMBER_PARTS0_POS_Y:   Ret = (UINT)pW->Parts0_pos_y; break;
        case MEMBER_SCA_OLD_X:      Ret = (UINT)pW->Sca_old_x; break;
        case MEMBER_SCA_OLD_Z:      Ret = (UINT)pW->Sca_old_z; break;
        case MEMBER_FREE1:          Ret = (UINT)(USHORT)pW->Free[1]; break;
        case MEMBER_FREE2:          Ret = (UINT)*((USHORT*)&pW->Free[1] + 1); break;
        case MEMBER_DAMAGE_CNT:     Ret = (UINT)pW->Damage_cnt; break;
        }
    }
    return Ret;
}

ULONG Member_calc(SCE_TASK* pSce)
{
    LONG Imm;
    USHORT Cmd_word; // operation (low byte), member number (high byte)
    SHORT* Ans;

    Cmd_word = ((MEMBER_CALC*)pSce->Data)->Operator_Member;
    Imm = ((MEMBER_CALC*)pSce->Data)->Num;
    Ans = Load_member_addr_branch(pSce->pWork, (UINT)(Cmd_word >> 8));
    Calc_branch(Cmd_word & 0xFF, Ans, (INT)Imm);
    pSce->Data += sizeof(MEMBER_CALC);
    return SCE_RET_NEXT;
}

ULONG Member_calc2(SCE_TASK* pSce)
{
    SHORT* Ans;

    Ans = Load_member_addr_branch(pSce->pWork, (UINT)pSce->Data[2]);
    Calc_branch((UINT)pSce->Data[1], Ans, (INT)G.SaveData.Sce_work[pSce->Data[3] - 4]);
    pSce->Data += sizeof(MEMBER_CALC2);
    return SCE_RET_NEXT;
}

SHORT* Load_member_addr_branch(ENEMY_WORK* pW, ULONG Member)
{
    ENEMY_WORK* pAddr;

    pAddr = (ENEMY_WORK*)(UINT)(Member < 0x2C);
    if ((ENEMY_WORK*)(UINT)(Member < 0x2C) != NULL)
    {
        switch (Member)
        {
        case MEMBER_BE_FLAG0:       pAddr = pW; break;
        case MEMBER_BE_FLAG1:       pAddr = (ENEMY_WORK*)((USHORT*)&pW->Be_flg + 1); break;
        case MEMBER_ROUTINE0:       pAddr = (ENEMY_WORK*)&pW->Routine_0; break;
        case MEMBER_ROUTINE1:       pAddr = (ENEMY_WORK*)&pW->Routine_1; break;
        case MEMBER_ROUTINE2:       pAddr = (ENEMY_WORK*)&pW->Routine_2; break;
        case MEMBER_ROUTINE3:       pAddr = (ENEMY_WORK*)&pW->Routine_3; break;
        case MEMBER_ID:             pAddr = (ENEMY_WORK*)&pW->Id; break;
        case MEMBER_TYPE:           pAddr = (ENEMY_WORK*)&pW->Type; break;
        case MEMBER_AT_OBJ_NO:      pAddr = (ENEMY_WORK*)&pW->At_obj_no; break;
        case MEMBER_AT_SCE_NO:      pAddr = (ENEMY_WORK*)&pW->At_sce_no; break;
        case MEMBER_ATTRIBUTE:      pAddr = (ENEMY_WORK*)&pW->Attribute; break;
        case MEMBER_POS_X:          pAddr = (ENEMY_WORK*)&pW->Pos_x; break;
        case MEMBER_POS_Y:          pAddr = (ENEMY_WORK*)&pW->Pos_y; break;
        case MEMBER_POS_Z:          pAddr = (ENEMY_WORK*)&pW->Pos_z; break;
        case MEMBER_CDIR_X:         pAddr = (ENEMY_WORK*)&pW->Cdir_x; break;
        case MEMBER_CDIR_Y:         pAddr = (ENEMY_WORK*)&pW->Cdir_y; break;
        case MEMBER_CDIR_Z:         pAddr = (ENEMY_WORK*)&pW->Cdir_z; break;
        case MEMBER_NFLOOR:         pAddr = (ENEMY_WORK*)&pW->nFloor; break;
        case MEMBER_STATUS_FLAG:    pAddr = (ENEMY_WORK*)&pW->Status_flg; break;
        case MEMBER_GROUND:         pAddr = (ENEMY_WORK*)&pW->Ground; break;
        case MEMBER_DEST_X:         pAddr = (ENEMY_WORK*)&pW->Dest_x; break;
        case MEMBER_DEST_Z:         pAddr = (ENEMY_WORK*)&pW->Dest_z; break;
        case MEMBER_SCE_FLAG:       pAddr = (ENEMY_WORK*)&pW->Sce_flg; break;
        case MEMBER_SCE_FREE0:      pAddr = (ENEMY_WORK*)&pW->Sce_free0; break;
        case MEMBER_SCE_FREE1:      pAddr = (ENEMY_WORK*)&pW->Sce_free1; break;
        case MEMBER_SCE_FREE2:      pAddr = (ENEMY_WORK*)&pW->Sce_free2; break;
        case MEMBER_SCE_FREE3:      pAddr = (ENEMY_WORK*)&pW->Sce_free3; break;
        case MEMBER_SPD_X_BYTE:
        case MEMBER_SPD_X:
        default:                    pAddr = (ENEMY_WORK*)&pW->Spd_x; break;
        case MEMBER_SPD_Y:          pAddr = (ENEMY_WORK*)&pW->Spd_y; break;
        case MEMBER_SPD_Z:          pAddr = (ENEMY_WORK*)&pW->Spd_z; break;
        case MEMBER_HOKAN_FLAG:     pAddr = (ENEMY_WORK*)&pW->Hokan_flg; break;
        case MEMBER_OFS_X:          pAddr = (ENEMY_WORK*)&pW->Atd[0].Ofs_x; break;
        case MEMBER_OFS_Y:          pAddr = (ENEMY_WORK*)&pW->Atd[0].Ofs_y; break;
        case MEMBER_OFS_Z:          pAddr = (ENEMY_WORK*)&pW->Atd[0].Ofs_z; break;
        case MEMBER_AT_W:           pAddr = (ENEMY_WORK*)&pW->Atd[0].At_w; break;
        case MEMBER_AT_H:           pAddr = (ENEMY_WORK*)&pW->Atd[0].At_h; break;
        case MEMBER_AT_D:           pAddr = (ENEMY_WORK*)&pW->Atd[0].At_d; break;
        case MEMBER_PARTS0_POS_Y:   pAddr = (ENEMY_WORK*)&pW->Parts0_pos_y; break;
        case MEMBER_SCA_OLD_X:      pAddr = (ENEMY_WORK*)&pW->Sca_old_x; break;
        case MEMBER_SCA_OLD_Z:      pAddr = (ENEMY_WORK*)&pW->Sca_old_z; break;
        case MEMBER_FREE1:          pAddr = (ENEMY_WORK*)&pW->Free[1]; break;
        case MEMBER_FREE2:          pAddr = (ENEMY_WORK*)((USHORT*)&pW->Free[1] + 1); break;
        case MEMBER_DAMAGE_CNT:     pAddr = (ENEMY_WORK*)&pW->Damage_cnt; break;
        }
    }
    return (SHORT*)pAddr;
}

ULONG Dir_ck(SCE_TASK* pSce)
{
    LONG Ret; // Goto00_ck turn step; 0 = facing
    UCHAR* pData;

    pData = pSce->Data;
    pSce->Data = pData + sizeof(DIR_CK);
    Ret = Goto00_ck(pSce->pWork, (INT)((DIR_CK*)pData)->Vec_x, (INT)((DIR_CK*)pData)->Vec_z, ((DIR_CK*)pData)->Add_dir);
    return (UINT)(Ret == 0);
}
