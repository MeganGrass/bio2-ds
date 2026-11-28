/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\DOOR.C
 */

#include "DEF\TYPES.H"
#include "ROOM.H"
#include <ASM.H>
#include <INLINE_C.H>
#include <LIBCD.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <LIBSPU.H>
#include <STDLIB.H>
#include <STRINGS.H>
#include "DOOR.H"
#include "CD.H"
#include "EM_SUB.H"
#include "ESP_R.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "OMA.H"
#include "SCE0.H"
#include "SCE1.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "CONFIG.H"
#include "GAME.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\DIV_CK.H"

// the door data, work and sound header buffers have no pointer variable: each is addressed as a
// constant (DOOR_DATA_ADDR / DOOR_MEM_ADDR / DOOR_SND_HEAD_ADDR in DEF\MEM_MAP.H)

// packed lock-message glyph strings (see door_msg_ptr)
UCHAR door_msg[0x3C] =
{
    44,    // 0 //
    72,    // 1 //
    65,    // 2 //
    61,    // 3 //
    79,    // 4 //
    65,    // 5 //
    0,     // 6 //
    83,    // 7 //
    61,    // 8 //
    69,    // 9 //
    80,    // 10 //
    0,     // 11 //
    61,    // 12 //
    0,     // 13 //
    73,    // 14 //
    69,    // 15 //
    74,    // 16 //
    81,    // 17 //
    80,    // 18 //
    65,    // 19 //
    1,     // 20 //
    254,   // 21 //
    0,     // 22 //
    48,    // 23 //
    68,    // 24 //
    65,    // 25 //
    0,     // 26 //
    79,    // 27 //
    69,    // 28 //
    64,    // 29 //
    65,    // 30 //
    0,     // 31 //
    76,    // 32 //
    61,    // 33 //
    63,    // 34 //
    71,    // 35 //
    0,     // 36 //
    69,    // 37 //
    79,    // 38 //
    0,     // 39 //
    62,    // 40 //
    65,    // 41 //
    69,    // 42 //
    74,    // 43 //
    67,    // 44 //
    254,   // 45 //
    0,     // 46 //
    65,    // 47 //
    77,    // 48 //
    81,    // 49 //
    69,    // 50 //
    76,    // 51 //
    76,    // 52 //
    65,    // 53 //
    64,    // 54 //
    1,     // 55 //
    254,   // 56 //
    0,     // 57 //
    0,     // 58 //
    0      // 59 //
};

// offsets into door_msg for the three lock messages
USHORT door_msg_ptr[4] =
{
    0,    // 0 //
    23,   // 1 //
    47,   // 2 //
    0     // 3 //
};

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

// FILECODE indices of the DOOR*_DO2 texture/sound files, by Dtex_type
USHORT Dtex_file[56] =
{
    DOOR00_DO2,   // 0  //
    DOOR01_DO2,   // 1  //
    DOOR02_DO2,   // 2  //
    DOOR03_DO2,   // 3  //
    DOOR04_DO2,   // 4  //
    DOOR05_DO2,   // 5  //
    DOOR06_DO2,   // 6  //
    DOOR07_DO2,   // 7  //
    DOOR08_DO2,   // 8  //
    DOOR09_DO2,   // 9  //
    DOOR0A_DO2,   // 10 //
    DOOR0B_DO2,   // 11 //
    DOOR0C_DO2,   // 12 //
    DOOR0D_DO2,   // 13 //
    DOOR0E_DO2,   // 14 //
    DOOR0F_DO2,   // 15 //
    DOOR10_DO2,   // 16 //
    DOOR11_DO2,   // 17 //
    DOOR12_DO2,   // 18 //
    DOOR13_DO2,   // 19 //
    DOOR14_DO2,   // 20 //
    DOOR15_DO2,   // 21 //
    DOOR16_DO2,   // 22 //
    DOOR17_DO2,   // 23 //
    DOOR18_DO2,   // 24 //
    DOOR19_DO2,   // 25 //
    DOOR1A_DO2,   // 26 //
    DOOR1B_DO2,   // 27 //
    DOOR1C_DO2,   // 28 //
    DOOR1D_DO2,   // 29 //
    DOOR1E_DO2,   // 30 //
    DOOR1F_DO2,   // 31 //
    DOOR20_DO2,   // 32 //
    DOOR21_DO2,   // 33 //
    DOOR22_DO2,   // 34 //
    DOOR23_DO2,   // 35 //
    DOOR24_DO2,   // 36 //
    DOOR25_DO2,   // 37 //
    DOOR26_DO2,   // 38 //
    DOOR27_DO2,   // 39 //
    DOOR28_DO2,   // 40 //
    DOOR29_DO2,   // 41 //
    DOOR2A_DO2,   // 42 //
    DOOR2B_DO2,   // 43 //
    DOOR2C_DO2,   // 44 //
    DOOR2D_DO2,   // 45 //
    DOOR2E_DO2,   // 46 //
    DOOR2F_DO2,   // 47 //
    DOOR30_DO2,   // 48 //
    DOOR31_DO2,   // 49 //
    DOOR32_DO2,   // 50 //
    DOOR33_DO2,   // 51 //
    DOOR34_DO2,   // 52 //
    DOOR35_DO2,   // 53 //
    DOOR36_DO2,   // 54 //
    DOOR00_DO2    // 55 //
};

// pDoor and Door_init_flg are DOOR.C's own .bss block (object statics come before the commons); only DOOR.C uses them
static DOOR* pDoor;             // current door memory block
static ULONG Door_init_flg;     // 1 from the start of Door_init until the door TMD is mapped; Door_snd_trans waits for 0

const RCUT Door_camera = // Door_init camera initialiser (rodata)
{
    0x0000, 0x642D,
    { 0x2710, 0x0000, 0x0000 },
    { 0x0000, 0x0000, 0x0000 },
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
    DOOR_DATA_BUF* pDoor_data;     // door data file header (DOOR_DATA_ADDR)
    ULONG* pTim_off;            // &header's TIM offset field, relocated to an absolute address
    ULONG* pTmd;                // door TMD data address, from the relocated header
    ULONG* Data_adr;            // pDoor->pTmd_adr snapshot, before it's advanced past the TMD header
    SCE_TASK* pTask;            // scene task slot being initialised (10-13)
    RCUT Camera = Door_camera;     // camera cut copied from the rodata initialiser; Set_view gets its View_p and View_r

    Door_init_flg = 1;
    Door_texture_load();

    pDoor = DOOR_MEM_ADDR;
    G.System_flg |= SYS_DOOR_PROCESS;

    // the ten DOOR_WORK slots follow the DOOR block, sizeof(DOOR_WORK) bytes each
    for (Ctr = 9; Ctr >= 0; Ctr--)
    {
        pDwork[Ctr] = (DOOR_WORK*)((UCHAR*)DOOR_MEM_ADDR + sizeof(DOOR) + Ctr * sizeof(DOOR_WORK));
    }

    // zero all ten DOOR_WORK slots a halfword at a time, ending at pDwork[9]->Model_no
    // (the last slot's Free and Free2 are not cleared)
    for (a0 = (SHORT*)pDwork[0]; (UCHAR*)a0 <= (UCHAR*)&pDwork[9]->Model_no; a0++)
    {
        *a0 = 0;
    }

    *(USHORT*)&G.Ctpage = 0x1F15;     // Ctpage (low byte) and Cclut (high byte) are stored together as one halfword

    // relocate the door data header (file-relative offsets); the pre-packet area starts at the TIM's
    // address, which is reused once the TIM has been mapped to VRAM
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
    pDoor->Divp.pih = 0x140;
    pDoor->Divp.piv = 0xF0;
    pDoor->Ctr2 = 0;
    pDoor->pTmd_adr = Data_adr + 3;

    // initialise the four scene task slots 10..13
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
    SetGeomScreen(0x122);
    Set_view(Camera.View_p, Camera.View_r);
    Bg_set_mode(2, 0);

    G.SaveData.DSce_work[0] = (G.pSce_aot_on)->Door_type & 0xFF7F;
    G.SaveData.DSce_work[1] = 1;
    G.SaveData.DSce_work[2] = (G.pSce_aot_on)->Door_type & 0x80;
    G.SaveData.DSce_work[3] = (SHORT)(G.pSce_aot_on)->Dtex_type;

    pDoor->Sound_flg = 0;
}

VOID Door_move(VOID)
{
    register UINT System_flg; // G.System_flg & SYS_FADE_OUT while waiting for the fade

    // wait while SYS_FADE_OUT is set
    while ((System_flg = G.System_flg & SYS_FADE_OUT) != 0)
    {
        Task_sleep(1);
    }

    if ((pDwork[0]->Attribute2 & 0x8000) == 0)
    {
        Main.Vloop = 0;
    }

    while (Sce.Sce_task[10].Status != 0)
    {
        if ((G.Status_flg & STAT_DOOR_LOAD) == 0)
        {
            G.SaveData.DSce_work[1] = 0;
        }
        Door_scheduler_main();
        Door_Trans();

        // print lock message overlays: Ctr2 - 0x29 must fall inside a 0xDB-wide window for the text to show;
        // the lock text is picked from DSce_work[3] (Dtex_type) 0x32 or 0x34
        if ((ULONG)(pDoor->Ctr2 - 0x29) < 0xDB)
        {
            if (G.SaveData.DSce_work[3] == 0x32)
            {
                Mess_print(0x20, 200, door_msg + door_msg_ptr[0], 0x4000);
            }
            if (G.SaveData.DSce_work[3] == 0x34)
            {
                Mess_print(0x20, 0xB8, door_msg + door_msg_ptr[1], 0x4000);
                Mess_print(0x20, 200, door_msg + door_msg_ptr[2], 0x4000);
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
            // run the next opcode: result 1 means "run again now", 2 means "yield until the next frame"
            Op_result = ((SCE_JMP_FUNC)(Sce_jmp_tbl[*pSce->Data]))(pSce);
            if (Op_result == 1)
            {
                continue;
            }
            if (Op_result == 2)
            {
                break;
            }
            // any other result: a negative Ifel_ctr (no open block) ends this slot's run; otherwise pop a saved
            // address from the task stack (pS_SP), resume the script there and decrement Ifel_ctr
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

    Fade_set(0x200, 0, 7, 1);
    Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);

    if (pDoor->Sound_flg != 0)
    {
        Snd_se_stad(0x10000, (VECTOR*)&G.Player.Pos_x);
    }

    Main.Vloop = 0x02;
    G.System_flg &= ~SYS_DOOR_PROCESS;
    Task_exit();
}

typedef ULONG DOOR_PACKET_HALF[0x1400];     // double-buffered prepacket area: the second half starts 0x1400 ULONGs (0x5000 bytes) into pPrepacket

static VOID Door_Trans(VOID)
{
    DOOR* pDoor_tmp;            // local alias for the global pDoor
    POLY_GT3* pPacket_buf;      // this frame's packet-buffer half (Cbuf_id selects which)
    register DOOR_WORK* pCdwork;    // door work slot being transformed (0-9)
    register LONG Slot_idx;          // door work slot index (0-9)
    register MATRIX* pMtx_tmp;     // rotation source: Cdir rotation result, then the slot's pSuper
    register MATRIX* pMtx_work;    // scratch light/world matrix target
    register MATRIX* pWorkm_mtx;   // slot's resulting world matrix (Workm)
    MATRIX Temp_matrix;     // temporary light matrix (gte_stclmv target)

    // select packet buffer half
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
            // Cdir_x, Cdir_y, Cdir_z are the rotation angles; the matrix goes to M
            RotMatrix((SVECTOR*)&pCdwork->Cdir_x, pMtx_tmp = (MATRIX*)pCdwork->M);

            // set ambient light colour
            if (pCdwork->Attribute2 & 0x1000)
            {
                gte_SetBackColor(0x88, 0x88, 0x88);
            }
            else
            {
                gte_SetBackColor(0x44, 0x44, 0x44);
            }
            gte_SetColorMatrix(&D_COLORMATRIX);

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

            // step the brightness animation if flag 0x100 is set
            if (pCdwork->Attribute2 & 0x100)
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
                // at the peak (Free2 == 0x100) the packed bytes overlap: r = 0, g = 1, b = 1
                pCdwork->Poly_rgb = (pCdwork->Free2 << 16) | (pCdwork->Free2 << 8) | pCdwork->Free2;
            }

            // build world-space transform and sort polygons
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

            gte_SetRotMatrix(pWorkm_mtx);
            gte_SetTransMatrix(pWorkm_mtx);

            DoorSort((MODEL_WORK*)&pCdwork->Attribute, pCdwork, (TMD_MEM*)pCdwork->pTmd);
        }
    }
}

#define DOOR_OT_NEAR_ENTRY 511     // base entry in G.pOt1 for OT select 0x80 (0x7FC byte offset / 4)

VOID DoorSort(MODEL_WORK* mw, DOOR_WORK* pDoorwork, TMD_MEM* Tmd)
{
    register POLY_GT3* pPoly_cur;      // this buffer's packet; two POLY_GT3 per triangle, one per display buffer
    register SVECTOR* pVer_base;       // TMD vertex table base
    register SVECTOR* pNor_base;       // TMD normal table base
    register SHORT* pPrim_iter;             // prim_top iteration pointer (six halfwords per triangle)
    register ULONG Poly_left;          // remaining triangle count
    register ULONG* pOt_entry;         // this triangle's chosen ordering-table slot
    register SVECTOR* s0;              // current triangle's vertex-0 normal
    register SVECTOR* s1;              // current triangle's vertex-1 vertex/normal
    register SVECTOR* s2;              // current triangle's vertex-2 vertex/normal
    register SVECTOR* s3;              // current (then next) triangle's vertex-0 vertex
    register ULONG Mask;               // OT-link pointer mask (0xFFFFFF)
    register ULONG Vz_temp;            // vertex z, rescaled for the optional perspective warp
    ULONG Ot_work;             // receives the average Z, then the old OT link entry
    LONG Nclip_z;               // gte_nclip's result; negative means a back face
    UCHAR poly_code;            // Attribute2 >> 13; only its bit 1 (Attribute2 bit 14) goes into the colour code
    ULONG Tag_word;              // fixed OT-link tag bits ORed into each linked packet word

    // when Ctr2 reaches Type: OT select 0xC0 loses bit 0x80, any other value gains it
    if (((pDoorwork->Attribute2 & 0x400) != 0) && (pDoor->Ctr2 == pDoorwork->Type))
    {
        if ((pDoorwork->Attribute2 & 0xC0) == 0xC0)
        {
            pDoorwork->Attribute2 &= 0xFF7F;
        }
        else
        {
            pDoorwork->Attribute2 |= 0x80;
        }
    }

    poly_code = pDoorwork->Attribute2 >> 13;

    pPoly_cur = (POLY_GT3*)mw->pPacket + G.Cbuf_id;
    pVer_base = (SVECTOR*)Tmd->ver_top;
    pNor_base = (SVECTOR*)Tmd->nor_top;
    pPrim_iter = (SHORT*)Tmd->prim_top;
    Poly_left = Tmd->n_poly;

    ((CVECTOR*)&mw->Poly_rgb)->cd = (poly_code & 2) | 0x34;
    gte_ldrgb((CVECTOR*)&mw->Poly_rgb);

    Mask = 0xFFFFFF;
    Tag_word = 0x9000000;

    s3 = pVer_base + pPrim_iter[1];
    s1 = pVer_base + pPrim_iter[3];
    s2 = pVer_base + pPrim_iter[5];

    while (Poly_left != 0)
    {
        // optional z scale of the three vertices; the result is written back into the TMD vertex
        // table, so it accumulates over frames
        if ((pDoorwork->Attribute2 & 0x2000) != 0)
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

        // save verts for DivideGT3 if subdivision active
        if ((pDoorwork->Attribute2 & 0x20) != 0)
        {
            pDoor->V0 = *s3;
            pDoor->V1 = *s1;
            pDoor->V2 = *s2;
        }

        s0 = pNor_base + pPrim_iter[0];
        s1 = pNor_base + pPrim_iter[2];
        s2 = pNor_base + pPrim_iter[4];

        gte_nclip();

        // next triangle record (six halfwords); its vertex index at +2 is fetched right away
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
            switch (pDoorwork->Attribute2 & 0xC0)
            {
            case 0xC0:
                pOt_entry = G.pOt1;
                pOt_entry += Ot_work >> 7;
                break;
            case 0x80:
                pOt_entry = G.pOt1;
                pOt_entry += DOOR_OT_NEAR_ENTRY + (Ot_work >> 7);
                break;
            case 0x40:
                pOt_entry = G.pOt2;
                pOt_entry += Ot_work >> 12;
            }

            if ((pDoorwork->Attribute2 & 0x20) != 0)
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
    DOOR* pDoor_cur;    // local alias for the global pDoor
    ULONG* Tmd_adr;     // reused: this model's TMD base, then PresetObjectGT3_neo's new prepacket pointer

    pDoor_cur = pDoor;
    Tmd_adr = pDoor->pTmd_adr;

    pTmpDwork->Poly_rgb = 0x808080;
    pTmpDwork->pTmd = Tmd_adr + Model_no * 0xE;
    pTmpDwork->pTmd2 = Tmd_adr + Model_no * 0xE + 7;

    Tmd_adr = (ULONG*)PresetObjectGT3_neo((MODEL_WORK*)&pTmpDwork->Attribute, pDoor_cur->pPrepacket, 0);
    pDoor->pPrepacket = Tmd_adr;
}

// Door_model_set script record (22 bytes), read in place from pSce->Data; field names mirror the DOOR_WORK fields
// the bytes are copied into (Unk_00 is not read here, Unk_01 selects the pDwork slot)
typedef struct
{
    UCHAR Unk_00;       // the byte at the script cursor (opcode position); not read here
    UCHAR Unk_01;       // pDwork slot index
    UCHAR Id;           // stored as DOOR_WORK Id
    UCHAR Unk_03;       // stored as DOOR_WORK Type
    UCHAR Be_flg;       // stored as DOOR_WORK Be_flg
    UCHAR Unk_05;       // stored as DOOR_WORK Model_no
    USHORT Unk_06;      // stored as DOOR_WORK Attribute2
    SHORT Attribute;    // stored as DOOR_WORK Attribute
    SHORT Pos_x;        // stored as DOOR_WORK Pos_x
    SHORT Pos_y;        // stored as DOOR_WORK Pos_y
    SHORT Pos_z;        // stored as DOOR_WORK Pos_z
    SHORT Cdir_x;       // stored as DOOR_WORK Cdir_x
    USHORT Cdir_y;      // stored as DOOR_WORK Cdir_y
    USHORT Cdir_z;      // stored as DOOR_WORK Cdir_z
} DOOR_MODEL_SET_REC;

ULONG Door_model_set(SCE_TASK* pSce)
{
    USHORT Attribute2;      // this record's Attribute2 field, before zero-extension into Free_flg
    ULONG Free_flg;         // Attribute2 zero-extended, tested below for the matrix/sound-flag bits
    MATRIX* pMat;           // chosen reference matrix (world, or a parent door slot's Workm)
    DOOR_WORK* pDwork_slot; // door work slot being filled in (pDwork[Unk_01])
    DOOR_MODEL_SET_REC* pData;     // this opcode's record, read in place from pSce->Data

    pData = (DOOR_MODEL_SET_REC*)pSce->Data;
    pDwork_slot = pDwork[pData->Unk_01];

    pDwork_slot->Id = pData->Id;
    pDwork_slot->Type = (USHORT)pData->Unk_03;
    pDwork_slot->Be_flg = (UINT)pData->Be_flg;
    pDwork_slot->Model_no = (USHORT)pData->Unk_05;
    // Attribute2 is zero-extended into Free_flg once, since the flag tests below share it
    Attribute2 = pData->Unk_06;
    pDwork_slot->Attribute2 = Attribute2;
    Free_flg = Attribute2;
    pDwork_slot->Attribute = (INT)pData->Attribute;
    pDwork_slot->Pos_x = (INT)pData->Pos_x;
    pDwork_slot->Pos_y = (INT)pData->Pos_y;
    pDwork_slot->Pos_z = (INT)pData->Pos_z;
    pDwork_slot->Cdir_x = pData->Cdir_x;
    pDwork_slot->Cdir_y = pData->Cdir_y;
    pDwork_slot->Cdir_z = pData->Cdir_z;

    // choose reference matrix: world or parent door slot
    if ((Free_flg & 0x10) != 0)
    {
        pMat = &pDwork[Free_flg & 0xF]->Workm;
    }
    else
    {
        pMat = &GsWSMATRIX;
    }
    pDwork_slot->pSuper = (ULONG*)pMat;

    if ((Free_flg & 0x800) != 0)
    {
        pDoor->Sound_flg = 1;
    }

    pSce->Data = (UCHAR*)(pData + 1);
    Door_model_init(pDwork_slot, (UINT)pDwork_slot->Model_no);
    return 1;
}

VOID Door_snd_trans(VOID)
{
    typedef struct { UCHAR b[sizeof(DOOR_SND_HEAD)]; } SND_RAW;
    SHORT Bg_clr_sw;        // one-shot flag: background already cleared this call
    ULONG Sound_size;       // door sound data size, from Dinfo[]
    DOOR_INFO* pDoor_info;  // this door's Dinfo[] entry
    UCHAR Door_no;          // door texture/sound id (Dtex_type)
    ULONG File_no;          // CD file code for this door's sound, from Dtex_file[]
    ULONG Wait_ctr;         // frame counter for the VH-open/body-transfer timeout retries
    UCHAR Sound_sum;        // expected checksum, from Dinfo[]
    SHORT Vab_ret;          // SsVabOpenHeadSticky/SsVabTransBody/SsVabTransCompleted's return value
    ULONG* Address;         // sound data load address, sized back from DOOR_DATA_ADDR
    tagCD* pCd;             // local alias for the global Cd
    SCHAR* pVab;            // signed-char view of Vab_id[0], for the open/closed sign test

    Bg_clr_sw = 0;
    pCd = &Cd;
    Door_no = (G.pSce_aot_on)->Dtex_type;

    // the two timeout exits jump back here; there is no outer loop
retry:
    SpuSetTransferMode(0);
    pDoor_info = &Dinfo[(G.pSce_aot_on)->Dtex_type];
    G.Status_flg |= STAT_DOOR_LOAD;

    // wait until Door_init has mapped the door TIM and TMD
    while (Door_init_flg != 0)
    {
        Task_sleep(1);
    }

    File_no = (ULONG)Dtex_file[Door_no];
    Sound_size = (ULONG)pDoor_info->Sound_size;
    Sound_sum = pDoor_info->Sound_sum;

    pCd->Fsector = (UINT)floc[File_no].sector +
                   (UINT)floc[File_no].sec_high * 0x10000;

    Address = (ULONG*)((UCHAR*)DOOR_DATA_ADDR - Sound_size);
    pCd->Fsize = Sound_size;
    pCd->Fsum = Sound_sum;

    Cd_read(File_no, Address, 3, (UCHAR*)"DOOR SOUND");

    // copy VAB header to staging area
    *(SND_RAW*)DOOR_SND_HEAD_ADDR = *(SND_RAW*)Address;

    pEdt_adr[0] = (EDT_TABLE_WORK*)DOOR_SND_HEAD_ADDR;
    pVh_tbl[0] = (ULONG*)((UCHAR*)DOOR_SND_HEAD_ADDR + DOOR_SND_HEAD_ADDR->Vh_offset);

    // close previous VAB if open
    pVab = (SCHAR*)Vab_id;
    if (*pVab >= 0)
    {
        SsVabClose((SHORT)*pVab);
        *pVab = -1;
    }

    // wait for any pending SPU transfer to complete
    Wait_ctr = 0;
    while ((Vab_ret = SsVabTransCompleted(0)) == 0)
    {
        Task_sleep(1);
    }

    // open VH with timeout retry
    do
    {
        Vab_ret = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[0], 0, 0x3DC50);
        Vab_id[0] = (CHAR)Vab_ret;

        if (((G.System_flg & SYS_FADE_OUT) == 0) && (!Bg_clr_sw))
        {
            Bg_set_mode(2, 0);
            Bg_clr_sw = 1;
        }

        Task_sleep(1);
        Wait_ctr++;
        if (0xB4 < Wait_ctr)
        {
            goto retry;
        }
    } while ((SCHAR)Vab_id[0] == -1);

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

        Vab_ret = SsVabTransBody((UCHAR*)DOOR_DATA_ADDR + sizeof(DOOR_SND_HEAD) - Sound_size, (SHORT)(SCHAR)Vab_id[0]);
    } while (Vab_ret == -1);

    // restart the watchdog counter that Snd_cd_watchdog bumps (SND.C)
    Cd_watchdog_cnt = 0;
    do
    {
        Snd_cd_watchdog();
        if (((G.System_flg & SYS_FADE_OUT) == 0) && (!Bg_clr_sw))
        {
            Bg_set_mode(2, 0);
            Bg_clr_sw = 1;
        }
        Task_sleep(1);
        Vab_ret = SsVabTransCompleted(0);
    } while (Vab_ret == 0);

    G.Status_flg &= ~STAT_DOOR_LOAD;
}

VOID Door_texture_load(VOID)
{
    ULONG Sector;       // absolute CD sector of the texture data
    ULONG File_no;      // FILECODE index of the door texture file
    DOOR_INFO* pDoor_info; // Dinfo row for this door texture type
    UCHAR Door_no;      // door texture type (Dtex_type) of the active door

    Door_no = (G.pSce_aot_on)->Dtex_type;
    pDoor_info = &Dinfo[Door_no];
    File_no = (ULONG)Dtex_file[Door_no];

    Sector = (UINT)floc[File_no].sector +
             (UINT)floc[File_no].sec_high * 0x10000;
    Sector += pDoor_info->Sector_offset;
    Cd.Fsum = pDoor_info->Data_sum;
    Cd.Fsize = (ULONG)pDoor_info->Data_size;
    G.Status_flg |= STAT_DOOR_LOAD;
    Cd.Fsector = Sector;

    Cd_read(File_no, (ULONG*)DOOR_DATA_ADDR, 3, (UCHAR*)"DOOR TEXTURE");
}

VOID Bgm_unlock_ck(VOID)
{
    ULONG Flg_cnt;      // number of Item_flg bits 0xF8-0xFF set
    ULONG Flg_no;       // Item_flg bit index being counted
    ULONG Bgm_no;       // entry index (bits 16-23 of the Snd_bgm_tbl_set code) being patched

    Flg_cnt = 0;
    if (Flg_ck(G.SaveData.Common_flg, 0xFC) == 0)
    {
        for (Flg_no = 0xF8; Flg_no < 0x100; Flg_no++)
        {
            if (Flg_ck(G.SaveData.Item_flg, Flg_no) != 0)
            {
                Flg_cnt++;
            }
        }
        if (6 < Flg_cnt)
        {
            Flg_on(G.SaveData.Common_flg, 0xFC);
            Snd_bgm_tbl_set(0x105FF34);
            for (Bgm_no = 7; Bgm_no < 0x18; Bgm_no++)
            {
                if (Bgm_no == 0xF)
                {
                    Bgm_no = 0x10;
                }
                Snd_bgm_tbl_set(Bgm_no << 0x10 | 0x100FF34);
            }
            for (Bgm_no = 0; Bgm_no < 0x1C; Bgm_no++)
            {
                if (Bgm_no == 8)
                {
                    Bgm_no = 9;
                }
                if (Bgm_no == 0x17)
                {
                    Bgm_no = 0x19;
                }
                Snd_bgm_tbl_set(Bgm_no << 0x10 | 0x200FF34);
            }
            for (Bgm_no = 0; Bgm_no < 0xC; Bgm_no++)
            {
                if (Bgm_no == 5)
                {
                    Bgm_no = 7;
                }
                Snd_bgm_tbl_set(Bgm_no << 0x10 | 0x300FF34);
            }
        }
    }
}

DOOR_WORK* pDwork[10];     // door work slot pointers, set by Door_init (all zero before that)

UCHAR Fade_rtn;     // tentative definition (real definition is in SND.C)
