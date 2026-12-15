/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\DOOR.C
 */

#define _DOOR_C_

#include "TYPES.H"
#include "VIDEO.H"
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <LIBSPU.H>
#include <STRINGS.H>
#include "DOOR.H"
#include "CD.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "ROOM.H"
#include "SCE0.H"
#include "SND.H"
#include "SUB.H"
#include "LIB\GTE_OPS.H"
#include "SCE\SCE_SCRIPT.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_COMMON.H"
#include "FLAG\FLAG_ITEM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ROOM\ROOM.H"
#include "STAGE\STAGE.H"
#include "MEM_MAP.H"
#include "SCE\SCE_DOOR.H"
#include "SCE\SCE_FADE.H"

// the door data, work and sound header buffers have no pointer variable: each is addressed as a
// constant (DOOR_DATA_ADDR / DOOR_MEM_ADDR / DOOR_SND_HEAD_ADDR in MEM_MAP.H)

#include "MSG\MSG_DOOR.H"

MATRIX D_LIGHTMATRIX = // light transform matrix for door lighting (Door_Trans)
{
    { { 400, 800, -500 }, { -1800, -1000, -2700 }, { 3500, 6700, 1200 } },
    { 0, 0, 0 }
};

MATRIX D_COLORMATRIX = // color transform matrix for door lighting (Door_Trans)
{
    { { 1600, 1600, 1600 }, { 1600, 1600, 1600 }, { 1600, 1600, 1600 } },
    { 0, 0, 0 }
};

#include "FILE\FILE_DO2.H"

static DOOR* pDoor;             // current door memory block
static ULONG Door_init_flg;     // 1 from the start of Door_init until the door TMD is mapped; Door_snd_trans waits for 0

const RCUT Door_camera = // Door_init camera
{
    0x0000, FOCAL_LEN(200.352),
    { 10000,  0,      0      },
    { 0,      0,      0      },
    0
};

// per-texture-type CD layout for Dtex_file, indexed by Dtex_type
DOOR_INFO Dinfo[55] =
{
    { 0x4B08, 0x8DD0, 0x0000000A, 0x9A, 0x42, 0x0000 },   // 0  //
    { 0x5D78, 0xBA70, 0x0000000C, 0x2E, 0xD0, 0x0000 },   // 1  //
    { 0x4B08, 0x94F0, 0x0000000A, 0x9A, 0xB3, 0x0000 },   // 2  //
    { 0x4B08, 0x8E0C, 0x0000000A, 0x9A, 0xBC, 0x0000 },   // 3  //
    { 0x5D78, 0xAFB8, 0x0000000C, 0x2E, 0xB2, 0x0000 },   // 4  //
    { 0x4B08, 0xB7EC, 0x0000000A, 0x9A, 0x43, 0x0000 },   // 5  //
    { 0x4C98, 0x908C, 0x0000000A, 0x85, 0x61, 0x0000 },   // 6  //
    { 0x4C98, 0x8A64, 0x0000000A, 0x85, 0x36, 0x0000 },   // 7  //
    { 0x4C98, 0x9528, 0x0000000A, 0x85, 0x95, 0x0000 },   // 8  //
    { 0x5D78, 0x9510, 0x0000000C, 0x2E, 0xC3, 0x0000 },   // 9  //
    { 0x59F8, 0xD06C, 0x0000000C, 0x52, 0x24, 0x0000 },   // 10 //
    { 0x4B08, 0x8E70, 0x0000000A, 0x9A, 0x1D, 0x0000 },   // 11 //
    { 0x5D48, 0x901C, 0x0000000C, 0x59, 0xB8, 0x0000 },   // 12 //
    { 0x4B08, 0x91A4, 0x0000000A, 0x9A, 0xDB, 0x0000 },   // 13 //
    { 0x3A28, 0xAA04, 0x00000008, 0x91, 0x0C, 0x0000 },   // 14 //
    { 0x2A88, 0x8BCC, 0x00000006, 0xDB, 0x36, 0x0000 },   // 15 //
    { 0x4B18, 0x8D98, 0x0000000A, 0x97, 0x12, 0x0000 },   // 16 //
    { 0x5D78, 0x9690, 0x0000000C, 0x2E, 0x3E, 0x0000 },   // 17 //
    { 0x3B08, 0x8BCC, 0x00000008, 0x9F, 0x4B, 0x0000 },   // 18 //
    { 0x3DA8, 0x9504, 0x00000008, 0x96, 0xC1, 0x0000 },   // 19 //
    { 0x5DD8, 0x98D8, 0x0000000C, 0x3D, 0x87, 0x0000 },   // 20 //
    { 0x5338, 0x9CDC, 0x0000000B, 0xF5, 0xEC, 0x0000 },   // 21 //
    { 0x2AF8, 0xB5EC, 0x00000006, 0xE8, 0x67, 0x0000 },   // 22 //
    { 0x5A48, 0x9C50, 0x0000000C, 0x25, 0x5C, 0x0000 },   // 23 //
    { 0x4B08, 0x8DCC, 0x0000000A, 0x9A, 0x8A, 0x0000 },   // 24 //
    { 0x5C98, 0xB354, 0x0000000C, 0xAA, 0xA6, 0x0000 },   // 25 //
    { 0x5338, 0x92FC, 0x0000000B, 0xF5, 0xF4, 0x0000 },   // 26 //
    { 0x52B8, 0x9F28, 0x0000000B, 0x75, 0x46, 0x0000 },   // 27 //
    { 0x5CB8, 0x94EC, 0x0000000C, 0x86, 0x13, 0x0000 },   // 28 //
    { 0x5D78, 0x8D04, 0x0000000C, 0xEB, 0x48, 0x0000 },   // 29 //
    { 0x5958, 0xBF0C, 0x0000000C, 0x28, 0xF3, 0x0000 },   // 30 //
    { 0x5298, 0x9878, 0x0000000B, 0xBE, 0x7E, 0x0000 },   // 31 //
    { 0x5C68, 0x8C0C, 0x0000000C, 0x56, 0x34, 0x0000 },   // 32 //
    { 0x5C28, 0x8C0C, 0x0000000C, 0x81, 0x34, 0x0000 },   // 33 //
    { 0x4C98, 0x8654, 0x0000000A, 0x85, 0xC1, 0x0000 },   // 34 //
    { 0x5338, 0x9AFC, 0x0000000B, 0xF5, 0xDC, 0x0000 },   // 35 //
    { 0x58C8, 0xA7F4, 0x0000000C, 0xAC, 0x11, 0x0000 },   // 36 //
    { 0x44D8, 0x85FC, 0x00000009, 0x18, 0x22, 0x0000 },   // 37 //
    { 0x5548, 0xE5B8, 0x0000000B, 0x17, 0x5A, 0x0000 },   // 38 //
    { 0x5A88, 0xD2AC, 0x0000000C, 0x1E, 0x8F, 0x0000 },   // 39 //
    { 0x5A08, 0xB2D4, 0x0000000C, 0xFC, 0x93, 0x0000 },   // 40 //
    { 0x58C8, 0xBF9C, 0x0000000C, 0xAC, 0x77, 0x0000 },   // 41 //
    { 0x4028, 0x8754, 0x00000009, 0x62, 0x3F, 0x0000 },   // 42 //
    { 0x4848, 0x90C0, 0x0000000A, 0x69, 0x18, 0x0000 },   // 43 //
    { 0x5EF8, 0x9698, 0x0000000C, 0xAF, 0x27, 0x0000 },   // 44 //
    { 0x58B8, 0xD1A4, 0x0000000C, 0xE3, 0x84, 0x0000 },   // 45 //
    { 0x4AE8, 0xD7FC, 0x0000000A, 0x4F, 0x9D, 0x0000 },   // 46 //
    { 0x4C98, 0x8E44, 0x0000000A, 0x85, 0x9F, 0x0000 },   // 47 //
    { 0x52B8, 0xA4EC, 0x0000000B, 0x75, 0x0B, 0x0000 },   // 48 //
    { 0x5548, 0xE5B8, 0x0000000B, 0x17, 0xE6, 0x0000 },   // 49 //
    { 0x5D88, 0x8C0C, 0x0000000C, 0xD1, 0x34, 0x0000 },   // 50 //
    { 0x48E8, 0xBF3C, 0x0000000A, 0x67, 0x9E, 0x0000 },   // 51 //
    { 0x5EF8, 0x8C0C, 0x0000000C, 0x70, 0x34, 0x0000 },   // 52 //
    { 0x4D78, 0xBF18, 0x0000000A, 0x06, 0x4D, 0x0000 },   // 53 //
    { 0x52F8, 0x8C1C, 0x0000000B, 0x58, 0x50, 0x0000 },   // 54 //
};

// Door_init/Door_move/Door_exit dispatch table (Door_main)
DOOR_PROC pDoor_proc_tbl[4] =
{
    Door_init,
    Door_move,
    Door_exit,
    NULL
};

DOOR_WORK* pDwork[10];  // door work slot pointers, set by Door_init
UCHAR Fade_rtn;         // BGM fade state; tentative definition, SND.C defines it

#define DOOR_OT_NEAR_ENTRY 511     // G.pOt1 entry where DOOR_ATTR2_OT_1_NEAR starts (byte offset 0x7FC)

// Mess_print attribute of the door lock messages
#ifdef LOCALE_JA_JP
#define DOOR_MSG_ATTR 0
#else
#define DOOR_MSG_ATTR MOJI_PROPORTIONAL
#endif

VOID Door_main(VOID)
{
    register LONG i;    // index into pDoor_proc_tbl

    i = 0;
    while (pDoor_proc_tbl[i] != NULL)
    {
        pDoor_proc_tbl[i]();
        i++;
    }
}

VOID Door_init(VOID)
{
    register LONG Ctr;         // slot index, then task index
    register SHORT* a0;        // halfword pointer that zeroes the DOOR_WORK slots
    DOOR_DATA_BUF* pDoor_data; // door data (DOOR_DATA_ADDR)
    ULONG* pTim_off;           // header TIM offset field, relocated to an absolute address
    ULONG* pTmd;               // door TMD address, from the relocated header
    ULONG* Data_adr;           // pDoor->pTmd_adr before it is advanced past the TMD header
    SCE_TASK* pTask;           // script task slot being initialised (10-13)
    RCUT Camera = Door_camera; // camera cut; Set_view gets its View_p and View_r

    Door_init_flg = 1;
    Door_texture_load();

    pDoor = DOOR_MEM_ADDR;
    G.System_flg |= SYS_DOOR;

    // the ten DOOR_WORK slots follow the DOOR block
    for (Ctr = 9; Ctr >= 0; Ctr--)
    {
        pDwork[Ctr] = (DOOR_WORK*)((UCHAR*)DOOR_MEM_ADDR + sizeof(DOOR) + Ctr * sizeof(DOOR_WORK));
    }

    // zero the slots a halfword at a time up to pDwork[9]->Model_no; the last slot's Free and Free2 are not cleared
    for (a0 = (SHORT*)pDwork[0]; (UCHAR*)a0 <= (UCHAR*)&pDwork[9]->Model_no; a0++)
    {
        *a0 = 0;
    }

    SetTexturePage(21, 31);

    // relocate the header offsets; the prepacket area starts at the TIM's address, reused once the TIM is in VRAM
    pTim_off = &DOOR_DATA_ADDR->hdr.pTim;
    pDoor_data = DOOR_DATA_ADDR;
    *pTim_off += (ULONG)pDoor_data;
    pDoor_data->hdr.pTmd += (ULONG)pDoor_data;
    pDoor->pPrepacket = (ULONG*)*pTim_off;
    Mapping_tim((ULONG*)*pTim_off);

    pDoor->pTmd_adr = pTmd = (ULONG*)pDoor_data->hdr.pTmd;
    if ((G.pSce_aot_on)->Dtex_type != 40)
    {
        Mapping_tmd(1, pTmd, 0x15, 0x1F);
    }
    else
    {
        Mapping_tmd(1, pTmd, 0, 0);
    }

    Data_adr = pDoor->pTmd_adr;
    Door_init_flg = 0;
    pDoor->Divp.ndiv = 3;
    pDoor->Divp.pih = SCREEN_X;
    pDoor->Divp.piv = SCREEN_Y;
    pDoor->Ctr2 = 0;
    pDoor->pTmd_adr = Data_adr + 3;

    for (Ctr = 10; Ctr < 14; Ctr++)
    {
        pTask = &Sce.Sce_task[Ctr];
        pTask->Task_level = (UCHAR)Ctr;
        pTask->Status = 0;
        pTask->Sub_ctr = 0;
        *(SCHAR*)&pTask->Ifel_ctr[0] = -1;
        pTask->Loop_ctr[0] = -1;
    }

    Sce.pCScd = DOOR_DATA_ADDR->hdr.Scd;
    Event_init(Sce.Sce_task + 10, 0);
    SetGeomScreen(PROJ_DOOR);
    Set_view(Camera.View_p, Camera.View_r);
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);

    G.SaveData.DSce_work[0] = (G.pSce_aot_on)->Door_type & (0xFFFF & ~NOBU2);
    G.SaveData.DSce_work[1] = 1;
    G.SaveData.DSce_work[2] = (G.pSce_aot_on)->Door_type & NOBU2;
    G.SaveData.DSce_work[3] = (SHORT)(G.pSce_aot_on)->Dtex_type;

    pDoor->Sound_flg = 0;
}

VOID Door_move(VOID)
{
    register UINT System_flg; // SysFlag(SYS_FADE_OUT) while waiting for the fade

    while ((System_flg = SysFlag(SYS_FADE_OUT)) != 0)
    {
        Task_sleep(1);
    }

    if ((pDwork[0]->Attribute2 & DOOR_ATTR2_VLOOP_GATE) == 0)
    {
        Main.Vloop = 0;
    }

    while (Sce.Sce_task[10].Status != 0)
    {
        if (!StatFlag(STAT_DOOR_LOAD))
        {
            G.SaveData.DSce_work[1] = 0;
        }
        Door_scheduler_main();
        Door_Trans();

        // lock messages of Dtex_type 0x32 and 0x34, shown while Ctr2 is 0x29-0x103
        if (pDoor->Ctr2 >= 0x29 && pDoor->Ctr2 <= 0x103)
        {
            if (G.SaveData.DSce_work[3] == 0x32)
            {
                Mess_print(32, 200, DoorMessage(0), DOOR_MSG_ATTR);
            }
            if (G.SaveData.DSce_work[3] == 0x34)
            {
#ifdef LOCALE_JA_JP
                Mess_print(32, 200, DoorMessage(1), DOOR_MSG_ATTR);
#else
                Mess_print(32, 184, DoorMessage(1), DOOR_MSG_ATTR);
                Mess_print(32, 200, DoorMessage(2), DOOR_MSG_ATTR);
#endif
            }
        }

        pDoor->Ctr2++;
        Task_sleep(1);
    }
}

VOID Door_scheduler_main(VOID)
{
    LONG Ifel_idx;      // snapshot of Sub_ctr (Gosub depth), indexes Ifel_ctr
    ULONG Op_result;    // reused: current opcode's run result, then the popped task-stack address
    SCE_TASK* pSce;     // scene task slot being run (10-13)
    ULONG Task_idx;     // scene task slot index (10-13)

    Sce.Type = 0x01;
    Sce.pCScd = DOOR_DATA_ADDR->hdr.Scd;

    for (Task_idx = 10; Task_idx < 0xE; Task_idx++)
    {
        pSce = &Sce.Sce_task[Task_idx];

        if (pSce->Status == 0)
        {
            continue;
        }
        while (1)
        {
            // run the next opcode: SCE_RET_NEXT runs again now, SCE_RET_YIELD waits for the next frame
            Op_result = ((SCE_JMP_FUNC)(Sce_jmp_tbl[*pSce->Data]))(pSce);
            if (Op_result == SCE_RET_NEXT)
            {
                continue;
            }
            if (Op_result == SCE_RET_YIELD)
            {
                break;
            }
            // other result: with no open block (negative Ifel_ctr) stop this slot, else pop the saved
            // address from the task stack (pS_SP), resume there and decrement Ifel_ctr
            if ((SCHAR)pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr] < 0)
            {
                break;
            }
            Op_result = (ULONG)pSce->pS_SP;
            pSce->pS_SP = (ULONG*)(Op_result - 4);
            Ifel_idx = (SCHAR)pSce->Sub_ctr;
            pSce->Data = (UCHAR*)*pSce->pS_SP;
            pSce->Ifel_ctr[Ifel_idx]--;
        }
    }
}

VOID Door_exit(VOID)
{
    ULONG Fade_stat;    // Fade_status(0) result; 0 while the fade is still running

Door_exit_wait:
    Fade_stat = Fade_status(0);
    if (Fade_stat == 0)
    {
        Task_sleep(1);
        goto Door_exit_wait;
    }

    FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
    FadeAdjust(0, 0x7FFF, 255, 255, 255, NULL);

    if (pDoor->Sound_flg != 0)
    {
        SoundEffect(SE_BANK_DOOR, 0x01, SE_2D, (VECTOR*)&G.Player.Pos_x);
    }

    Main.Vloop = 0x02;
    G.System_flg &= ~SYS_DOOR;
    Task_exit();
}

static VOID Door_Trans(VOID)
{
    DOOR* pDoor_tmp;                // alias of pDoor
    POLY_GT3* pPacket_buf;          // this frame's half of the packet area (Cbuf_id)
    register DOOR_WORK* pCdwork;    // door slot being transformed
    register LONG Slot_idx;         // door slot index (0-9)
    register MATRIX* pMtx_tmp;      // the slot's M, then its pSuper
    register MATRIX* pMtx_work;     // light matrix target, then the slot's M
    register MATRIX* pWorkm_mtx;    // the slot's Workm
    MATRIX Temp_matrix;             // light matrix (gte_stclmv target)

    // this frame's half of the packet area
    pDoor_tmp = pDoor;
    if (G.Cbuf_id == 0)
    {
        pPacket_buf = (POLY_GT3*)pDoor_tmp->pPrepacket;
    }
    else
    {
        pPacket_buf = (POLY_GT3*)((DOOR_PACKET_HALF*)pDoor_tmp->pPrepacket)[1];
    }

    pDoor_tmp->pPackettop = pPacket_buf;
    pDoor->Ctr1 = 0;

    pCdwork = pDwork[0];
    for (Slot_idx = 0; Slot_idx < 10; Slot_idx++, pCdwork++)
    {
        if (pCdwork->Be_flg)
        {
            // rotation from Cdir into M
            RotMatrix((SVECTOR*)&pCdwork->Cdir_x, pMtx_tmp = (MATRIX*)pCdwork->M);

            // ambient back colour
            if (pCdwork->Attribute2 & DOOR_ATTR2_BRIGHT_AMBIENT)
            {
                gte_SetBackColor(136, 136, 136);
            }
            else
            {
                gte_SetBackColor(68, 68, 68);
            }
            gte_SetColorMatrix(&D_COLORMATRIX);

            // light matrix = D_LIGHTMATRIX * Workm
            gte_SetRotMatrix(&D_LIGHTMATRIX);

            pWorkm_mtx = &pCdwork->Workm;
            gte_ldclmv(pWorkm_mtx);
            gte_rtir();
            pMtx_work = &Temp_matrix;
            gte_stclmv(pMtx_work);
            gte_ldclmv((MATRIX*)&pWorkm_mtx->m[0][1]);
            gte_rtir();
            gte_stclmv((MATRIX*)&pMtx_work->m[0][1]);
            gte_ldclmv((MATRIX*)&pWorkm_mtx->m[0][2]);
            gte_rtir();
            gte_stclmv((MATRIX*)&pMtx_work->m[0][2]);
            gte_SetLightMatrix(pMtx_work);

            if (pCdwork->Attribute2 & DOOR_ATTR2_FRAME_ANIM)
            {
                pCdwork->Free += 8;
                pCdwork->Free &= 0x1FF;
                // triangle wave 0..0x100 over the 0x200-step counter
                if (pCdwork->Free & 0x100)
                {
                    pCdwork->Free2 = 0x100 - (pCdwork->Free & 0xFF);
                }
                else
                {
                    pCdwork->Free2 = pCdwork->Free & 0xFF;
                }
                // at Free2 == 0x100 the packed fields overlap: r = 0, g = 1, b = 1
                pCdwork->Poly_rgb = (pCdwork->Free2 << 16) | (pCdwork->Free2 << 8) | pCdwork->Free2;
            }

            // Workm = M composed with the parent matrix, then sort
            pMtx_tmp = (MATRIX*)pCdwork->pSuper;
            gte_SetRotMatrix(pMtx_tmp);
            pMtx_work = (MATRIX*)pCdwork->M;
            gte_ldclmv(pMtx_work);
            gte_rtir();
            gte_stclmv(pWorkm_mtx);
            gte_ldclmv((MATRIX*)&pMtx_work->m[0][1]);
            gte_rtir();
            gte_stclmv((MATRIX*)&pWorkm_mtx->m[0][1]);
            gte_ldclmv((MATRIX*)&pMtx_work->m[0][2]);
            gte_rtir();
            gte_stclmv((MATRIX*)&pWorkm_mtx->m[0][2]);

            gte_SetTransMatrix(pMtx_tmp);
            gte_ldlv0(&pCdwork->Pos_x);
            gte_rt();
            gte_stlvl(pWorkm_mtx->t);

            gte_SetRotTransMatrix(pWorkm_mtx);

            DoorSort((MODEL_WORK*)&pCdwork->Attribute, pCdwork, (TMD_MEM*)pCdwork->pTmd);
        }
    }
}

VOID DoorSort(MODEL_WORK* mw, DOOR_WORK* pDoorwork, TMD_MEM* Tmd)
{
    register POLY_GT3* pPoly_cur;   // this buffer's packet; two POLY_GT3 per triangle, one per display buffer
    register SVECTOR* pVer_base;    // TMD vertex table
    register SVECTOR* pNor_base;    // TMD normal table
    register SHORT* pPrim_iter;     // primitive record pointer (six halfwords per triangle)
    register ULONG Poly_left;       // triangles left
    register ULONG* pOt_entry;      // this triangle's ordering-table entry
    register SVECTOR* s0;           // normal 0 of the current triangle
    register SVECTOR* s1;           // vertex 1 of the current triangle, then its normal
    register SVECTOR* s2;           // vertex 2 of the current triangle, then its normal
    register SVECTOR* s3;           // vertex 0 of the current, then the next triangle
    register ULONG Mask;            // OT-link pointer mask (0xFFFFFF)
    register ULONG Vz_temp;         // vertex z rescaled by the perspective warp
    ULONG Ot_work;                  // average Z, then the old OT link entry
    LONG Nclip_z;                   // gte_nclip result; negative means a back face
    UCHAR poly_code;                // Attribute2 >> DOOR_ATTR2_COLOR_SHIFT; its COLOR_ALT bit picks the code
    ULONG Tag_word;                 // OT tag word: 9 packet words in the high byte

    // at Ctr2 == Type: select DOOR_ATTR2_OT_1 loses DOOR_ATTR2_OT_HI, any other value gains it
    if (((pDoorwork->Attribute2 & DOOR_ATTR2_OT_SWITCH) != 0) && (pDoor->Ctr2 == pDoorwork->Type))
    {
        if ((pDoorwork->Attribute2 & DOOR_ATTR2_OT_MASK) == DOOR_ATTR2_OT_1)
        {
            pDoorwork->Attribute2 &= ~DOOR_ATTR2_OT_HI;
        }
        else
        {
            pDoorwork->Attribute2 |= DOOR_ATTR2_OT_HI;
        }
    }

    poly_code = pDoorwork->Attribute2 >> DOOR_ATTR2_COLOR_SHIFT;

    pPoly_cur = (POLY_GT3*)mw->pPacket + G.Cbuf_id;
    pVer_base = (SVECTOR*)Tmd->ver_top;
    pNor_base = (SVECTOR*)Tmd->nor_top;
    pPrim_iter = (SHORT*)Tmd->prim_top;
    Poly_left = Tmd->n_poly;

    ((CVECTOR*)&mw->Poly_rgb)->cd = (poly_code & (DOOR_ATTR2_COLOR_ALT >> DOOR_ATTR2_COLOR_SHIFT)) | 0x34;
    gte_ldrgb((CVECTOR*)&mw->Poly_rgb);

    Mask = 0xFFFFFF;
    Tag_word = 0x9000000;

    s3 = pVer_base + pPrim_iter[1];
    s1 = pVer_base + pPrim_iter[3];
    s2 = pVer_base + pPrim_iter[5];

    while (Poly_left != 0)
    {
        // z scale of the three vertices, written back into the TMD vertex table, so it accumulates over frames
        if ((pDoorwork->Attribute2 & DOOR_ATTR2_PERSPECTIVE_WARP) != 0)
        {
            Vz_temp = s1->vz;
            Vz_temp *= G.SaveData.Sce_work[0];
            Vz_temp = (USHORT)(Vz_temp >> 8);
            s1->vz = Vz_temp;

            Vz_temp = s2->vz;
            Vz_temp *= G.SaveData.Sce_work[0];
            Vz_temp = (USHORT)(Vz_temp >> 8);
            s2->vz = Vz_temp;

            Vz_temp = s3->vz;
            Vz_temp *= G.SaveData.Sce_work[0];
            Vz_temp = (USHORT)(Vz_temp >> 8);
            s3->vz = Vz_temp;
        }

        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        Poly_left--;

        // save the vertices for DivideGT3
        if ((pDoorwork->Attribute2 & DOOR_ATTR2_SUBDIV_ACTIVE) != 0)
        {
            pDoor->V0 = *s3;
            pDoor->V1 = *s1;
            pDoor->V2 = *s2;
        }

        s0 = pNor_base + pPrim_iter[0];
        s1 = pNor_base + pPrim_iter[2];
        s2 = pNor_base + pPrim_iter[4];

        gte_nclip();

        // advance to the next triangle record and fetch its vertex 0
        pPrim_iter += 6;
        s3 = pVer_base + pPrim_iter[1];

        gte_stopz((LONG*)&Nclip_z);

        if (Nclip_z < 0)
        {
            // back face: skip lighting, advance vertex pointers
            pPoly_cur += 2;
            pDoor->Ctr1++;

            s1 = pVer_base + pPrim_iter[3];
            s2 = pVer_base + pPrim_iter[5];

            continue;
        }

        // front face: light, project, OT-link
        gte_ldv3(s0, s1, s2);
        gte_ncct();

        s1 = pVer_base + pPrim_iter[3];
        s2 = pVer_base + pPrim_iter[5];

        gte_stsxy3_gt3(pPoly_cur);
        gte_strgb3_gt3(pPoly_cur);
        gte_avsz3();
        gte_stotz((LONG*)&Ot_work);

        if (Ot_work >> 6)
        {
            switch (pDoorwork->Attribute2 & DOOR_ATTR2_OT_MASK)
            {
            case DOOR_ATTR2_OT_1:
                pOt_entry = G.pOt1;
                pOt_entry += Ot_work >> 7;
                break;
            case DOOR_ATTR2_OT_1_NEAR:
                pOt_entry = G.pOt1;
                pOt_entry += DOOR_OT_NEAR_ENTRY + (Ot_work >> 7);
                break;
            case DOOR_ATTR2_OT_2:
                pOt_entry = G.pOt2;
                pOt_entry += Ot_work >> 12;
            }

            if ((pDoorwork->Attribute2 & DOOR_ATTR2_SUBDIV_ACTIVE) != 0)
            {
                // subdivided polygon via DivideGT3; all three colour arguments are vertex 0's colour
                pDoor->pPackettop = (POLY_GT3*)DivideGT3(
                    &pDoor->V0, &pDoor->V1, &pDoor->V2,
                    (u_long*)&pPoly_cur->u0, (u_long*)&pPoly_cur->u1, (u_long*)&pPoly_cur->u2,
                    (CVECTOR*)&pPoly_cur->r0, (CVECTOR*)&pPoly_cur->r0, (CVECTOR*)&pPoly_cur->r0,
                    pDoor->pPackettop, (u_long*)pOt_entry, &pDoor->Divp);
            }
            else
            {
                // standard OT link
                Ot_work = *pOt_entry;
                *pOt_entry = (ULONG)pPoly_cur & Mask;
                *(ULONG*)pPoly_cur = (Ot_work & Mask) | Tag_word;
            }
        }

        pPoly_cur += 2;
        pDoor->Ctr1++;
    }
}

VOID Door_model_init(DOOR_WORK* pTmpDwork, ULONG Model_no)
{
    DOOR* pDoor_cur;    // alias of pDoor
    ULONG* Tmd_adr;     // model table, then PresetObjectGT3_neo's new prepacket pointer

    pDoor_cur = pDoor;
    Tmd_adr = pDoor->pTmd_adr;

    pTmpDwork->Poly_rgb = 0x808080;
    pTmpDwork->pTmd = Tmd_adr + Model_no * 0xE;
    pTmpDwork->pTmd2 = Tmd_adr + Model_no * 0xE + 7;

    Tmd_adr = (ULONG*)PresetObjectGT3_neo((MODEL_WORK*)&pTmpDwork->Attribute, pDoor_cur->pPrepacket, 0);
    pDoor->pPrepacket = Tmd_adr;
}

ULONG Door_model_set(SCE_TASK* pSce)
{
    USHORT Attribute2;      // the record's Attribute2
    ULONG Free_flg;         // Attribute2 zero-extended, tested for the parent and sound bits
    MATRIX* pMat;           // reference matrix: world, or a parent slot's Workm
    DOOR_WORK* pDwork_slot; // slot being filled in (pDwork[Work_no])
    DOOR_MODEL_SET* pData;  // this opcode's record, read in place from pSce->Data

    pData = (DOOR_MODEL_SET*)pSce->Data;
    pDwork_slot = pDwork[pData->Work_no];

    pDwork_slot->Id = pData->Id;
    pDwork_slot->Type = (USHORT)pData->Type;
    pDwork_slot->Be_flg = (UINT)pData->Be_flg;
    pDwork_slot->Model_no = (USHORT)pData->Model_no;
    Attribute2 = pData->Attribute2;
    pDwork_slot->Attribute2 = Attribute2;
    Free_flg = Attribute2;
    pDwork_slot->Attribute = (INT)pData->Attribute;
    pDwork_slot->Pos_x = (INT)pData->Pos_x;
    pDwork_slot->Pos_y = (INT)pData->Pos_y;
    pDwork_slot->Pos_z = (INT)pData->Pos_z;
    pDwork_slot->Cdir_x = pData->Cdir_x;
    pDwork_slot->Cdir_y = pData->Cdir_y;
    pDwork_slot->Cdir_z = pData->Cdir_z;

    // reference matrix: world or parent door slot
    if ((Free_flg & DOOR_ATTR2_PARENT) != 0)
    {
        pMat = &pDwork[Free_flg & DOOR_ATTR2_PARENT_MASK]->Workm;
    }
    else
    {
        pMat = &GsWSMATRIX;
    }
    pDwork_slot->pSuper = (ULONG*)pMat;

    if ((Free_flg & DOOR_ATTR2_EXIT_SOUND) != 0)
    {
        pDoor->Sound_flg = 1;
    }

    pSce->Data = (UCHAR*)(pData + 1);
    Door_model_init(pDwork_slot, (UINT)pDwork_slot->Model_no);
    return SCE_RET_NEXT;
}

VOID Door_snd_trans(VOID)
{
    SHORT Bg_clr_sw;        // background already cleared this call
    ULONG Sound_size;       // door sound data size, from Dinfo[]
    DOOR_INFO* pDoor_info;  // this door's Dinfo[] entry
    UCHAR Door_no;          // door texture/sound id (Dtex_type)
    ULONG File_no;          // CD file code of the door sound, from Dtex_file[]
    ULONG Wait_ctr;         // frames waited, for the timeout retries
    UCHAR Sound_sum;        // expected checksum, from Dinfo[]
    SHORT Vab_ret;          // return value of the SsVab calls
    ULONG* Address;         // sound data load address, Sound_size below DOOR_DATA_ADDR
    CD* pCd;                // alias of Cd
    SCHAR* pVab;            // Vab_id[SE_BANK_DOOR] as signed, for the open/closed test

    Bg_clr_sw = 0;
    pCd = &Cd;
    Door_no = (G.pSce_aot_on)->Dtex_type;

    // the timeout exits jump back here
retry:
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    pDoor_info = &Dinfo[(G.pSce_aot_on)->Dtex_type];
    G.Status_flg |= STAT_DOOR_LOAD;

    // wait for Door_init to map the door TIM and TMD
    while (Door_init_flg != 0)
    {
        Task_sleep(1);
    }

    File_no = (ULONG)Dtex_file[Door_no];
    Sound_size = (ULONG)pDoor_info->Sound_size;
    Sound_sum = pDoor_info->Sound_sum;

    pCd->Fsector = DiscLBA1(floc[File_no]);

    Address = (ULONG*)((UCHAR*)DOOR_DATA_ADDR - Sound_size);
    pCd->Fsize = Sound_size;
    pCd->Fsum = Sound_sum;

    Cd_read(File_no, Address, CD_READ_PRE_TASK, (UCHAR*)"DOOR SOUND");

    // copy the EDT/VH block to its staging area
    *(SND_RAW*)DOOR_SND_HEAD_ADDR = *(SND_RAW*)Address;

    pEdt_adr[SE_BANK_DOOR] = (EDT_TABLE_WORK*)DOOR_SND_HEAD_ADDR;
    pVh_tbl[SE_BANK_DOOR] = (ULONG*)((UCHAR*)DOOR_SND_HEAD_ADDR + DOOR_SND_HEAD_ADDR->Vh_offset);

    // close previous VAB if open
    pVab = (SCHAR*)Vab_id;
    if (*pVab >= 0)
    {
        SsVabClose((SHORT)*pVab);
        *pVab = -1;
    }

    // wait for any pending SPU transfer to complete
    Wait_ctr = 0;
    while ((Vab_ret = SsVabTransCompleted(SS_IMEDIATE)) == 0)
    {
        Task_sleep(1);
    }

    // open VH with timeout retry
    do
    {
        Vab_ret = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_DOOR], SE_BANK_DOOR, 0x3DC50);
        Vab_id[SE_BANK_DOOR] = (CHAR)Vab_ret;

        if (!SysFlag(SYS_FADE_OUT) && (!Bg_clr_sw))
        {
            BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
            Bg_clr_sw = 1;
        }

        Task_sleep(1);
        Wait_ctr++;
        if (0xB4 < Wait_ctr)
        {
            goto retry;
        }
    } while ((SCHAR)Vab_id[SE_BANK_DOOR] == -1);

    // transfer VB body with timeout retry
    Wait_ctr = 0;
    do
    {
        Task_sleep(1);
        Wait_ctr++;
        if (0xB4 < Wait_ctr)
        {
            goto retry;
        }

        Vab_ret = SsVabTransBody((UCHAR*)DOOR_DATA_ADDR + sizeof(DOOR_SND_HEAD) - Sound_size, (SHORT)(SCHAR)Vab_id[SE_BANK_DOOR]);
    } while (Vab_ret == -1);

#ifndef LOCALE_JA_JP
    // restart the Snd_cd_watchdog counter
    Cd_watchdog_cnt = 0;
#endif
    do
    {
#ifndef LOCALE_JA_JP
        Snd_cd_watchdog();
#endif
        if (!SysFlag(SYS_FADE_OUT) && (!Bg_clr_sw))
        {
            BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
            Bg_clr_sw = 1;
        }
        Task_sleep(1);
        Vab_ret = SsVabTransCompleted(SS_IMEDIATE);
    } while (Vab_ret == 0);

    G.Status_flg &= ~STAT_DOOR_LOAD;
}

VOID Door_texture_load(VOID)
{
    ULONG Sector;           // absolute CD sector of the texture data
    ULONG File_no;          // FILECODE index of the door texture file
    DOOR_INFO* pDoor_info;  // Dinfo entry of this door
    UCHAR Door_no;          // texture type (Dtex_type) of the active door

    Door_no = (G.pSce_aot_on)->Dtex_type;
    pDoor_info = &Dinfo[Door_no];
    File_no = (ULONG)Dtex_file[Door_no];

    Sector = DiscLBA1(floc[File_no]);
    Sector += pDoor_info->Sector_offset;
    Cd.Fsum = pDoor_info->Data_sum;
    Cd.Fsize = (ULONG)pDoor_info->Data_size;
    G.Status_flg |= STAT_DOOR_LOAD;
    Cd.Fsector = Sector;

    Cd_read(File_no, (ULONG*)DOOR_DATA_ADDR, CD_READ_PRE_TASK, (UCHAR*)"DOOR TEXTURE");
}

VOID Bgm_unlock_ck(VOID)
{
    ULONG Flg_cnt;      // number of bomb bits ITEM_FLG_248-255 set
    ULONG Flg_no;       // Item_flg bit index being counted
    ULONG Room_no;      // room whose BGM table entry is being changed

    Flg_cnt = 0;
    if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_252) == 0)
    {
        for (Flg_no = ITEM_FLG_248; Flg_no < ITEM_FLG_255 + 1; Flg_no++)
        {
            if (Flg_ck(G.SaveData.Item_flg, Flg_no) != 0)
            {
                Flg_cnt++;
            }
        }
        if (6 < Flg_cnt)
        {
            Flg_on(G.SaveData.Common_flg, COMMON_FLG_252);
            SndBgmTblSet(STAGE_1, ROOM_105, 0x34, BGM_NONE);
            for (Room_no = ROOM_107; Room_no < ROOM_117 + 1; Room_no++)
            {
                if (Room_no == ROOM_10F)
                {
                    Room_no = ROOM_110;
                }
                SndBgmTblSet(STAGE_1, Room_no, 0x34, BGM_NONE);
            }
            for (Room_no = ROOM_200; Room_no < ROOM_21B + 1; Room_no++)
            {
                if (Room_no == ROOM_208)
                {
                    Room_no = ROOM_209;
                }
                if (Room_no == ROOM_217)
                {
                    Room_no = ROOM_219;
                }
                SndBgmTblSet(STAGE_2, Room_no, 0x34, BGM_NONE);
            }
            for (Room_no = ROOM_300; Room_no < ROOM_30B + 1; Room_no++)
            {
                if (Room_no == ROOM_305)
                {
                    Room_no = ROOM_307;
                }
                SndBgmTblSet(STAGE_3, Room_no, 0x34, BGM_NONE);
            }
        }
    }
}
