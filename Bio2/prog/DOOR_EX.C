/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\DOOR_EX.C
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

DOOR_EX_MESS Door_ex_mess =
{
    // Time: "clear time" line
    {
        0x1F,   // 0 //
        0x28,   // 1 //
        0x21,   // 2 //
        0x1D,   // 3 //
        0x2E,   // 4 //
        0x00,   // 5 //
        0x30,   // 6 //
        0x25,   // 7 //
        0x29,   // 8 //
        0x21,   // 9 //
        0x00,   // 10 //
        0x0C,   // 11 //
        0x0C,   // 12 //
        0x16,   // 13 //
        0x0C,   // 14 //
        0x0C,   // 15 //
        0x16,   // 16 //
        0x0C,   // 17 //
        0x0C,   // 18 //
        0xFE,   // 19 //
        0x00    // 20 //
    },
    // Push: "press button" prompt
    {
        0x2C,   // 0 //
        0x2E,   // 1 //
        0x21,   // 2 //
        0x2F,   // 3 //
        0x2F,   // 4 //
        0x00,   // 5 //
        0x1D,   // 6 //
        0x2A,   // 7 //
        0x35,   // 8 //
        0x00,   // 9 //
        0x1E,   // 10 //
        0x31,   // 11 //
        0x30,   // 12 //
        0x30,   // 13 //
        0x2B,   // 14 //
        0x2A,   // 15 //
        0xFE,   // 16 //
        0x00    // 17 //
    },
    // Line1a: second line, (Door_exb_work.flg & 0x1F) == 0
    {
        0x22,   // 0 //
        0x45,   // 1 //
        0x43,   // 2 //
        0x44,   // 3 //
        0x50,   // 4 //
        0x00,   // 5 //
        0x50,   // 6 //
        0x4B,   // 7 //
        0x00,   // 8 //
        0x50,   // 9 //
        0x44,   // 10 //
        0x41,   // 11 //
        0x00,   // 12 //
        0x4C,   // 13 //
        0x4B,   // 14 //
        0x48,   // 15 //
        0x45,   // 16 //
        0x3F,   // 17 //
        0x41,   // 18 //
        0x00,   // 19 //
        0x4C,   // 20 //
        0x4E,   // 21 //
        0x41,   // 22 //
        0x3F,   // 23 //
        0x45,   // 24 //
        0x4A,   // 25 //
        0x3F,   // 26 //
        0x50,   // 27 //
        0x1A,   // 28 //
        0xFE,   // 29 //
        0x00    // 30 //
    },
    // Line1b: second line, (Door_exb_work.flg & 0x1F) != 0
    {
        0x2B,   // 0 //
        0x3E,   // 1 //
        0x50,   // 2 //
        0x3D,   // 3 //
        0x45,   // 4 //
        0x4A,   // 5 //
        0x00,   // 6 //
        0x50,   // 7 //
        0x44,   // 8 //
        0x41,   // 9 //
        0x00,   // 10 //
        0x10,   // 11 //
        0x00,   // 12 //
        0x4F,   // 13 //
        0x4C,   // 14 //
        0x41,   // 15 //
        0x3F,   // 16 //
        0x45,   // 17 //
        0x3D,   // 18 //
        0x48,   // 19 //
        0x00,   // 20 //
        0x3E,   // 21 //
        0x4B,   // 22 //
        0x49,   // 23 //
        0x3E,   // 24 //
        0x4F,   // 25 //
        0x1A,   // 26 //
        0xFE,   // 27 //
        0x00,   // 28 //
        0x00,   // 29 //
        0x00,   // 30 //
        0x00,   // 31 //
        0x15,   // 32 //
        0x00,   // 33 //
        0x27,   // 34 //
        0x00,   // 35 //
        0x46,   // 36 //
        0x00    // 37 //
    }
};

// Extreme Battle door phase handlers, indexed by Door_exb_work.rno; NULL ends the sequence
static DOOR_PROC pDoor_proc_tbl_ex[6] =
{
    Door_proc_ex_init,
    Door_proc_ex_move,
    Door_proc_ex_end,
    Door_proc_ex_xa_wait,
    Door_proc_ex_result,
    NULL
};

// first result line as revealed so far; static, kept in this object's own .bss alongside Door_ex_buf1
static UCHAR Door_ex_buf0[0x18];

// second result line as revealed so far
static UCHAR Door_ex_buf1[0x20];

// Extreme Battle door sequence: clear time, clear logo and result

DOOR_EX_WORK Door_exb_work;    // Extreme Battle clear-sequence state; zero at start

VCUT Ex_battle_cam1;    // zero at start

// "clear" logo sprite and its zoom, one 0x2C byte object
typedef struct
{
    POLY_FT4 Ft4;       // sprite
    SHORT Dx;           // extra half-width while zooming; negative once done
    SHORT Dy;           // extra half-height, Dx >> 2
} DOOR_EX_LOGO;
DOOR_EX_LOGO Door_ex_mark_state;    // zero at start

// the two result text lines, two separate objects; declared without a size first so they are
// addressed through full 32-bit addresses, not gp-relative
extern DOOR_EX_LINE Door_line0[];    // first result text line (see DOOR_EX_LINE)
extern DOOR_EX_LINE Door_line1[];    // second result text line (see DOOR_EX_LINE)
DOOR_EX_LINE Door_line0[1];    // first result text line (see DOOR_EX_LINE)
DOOR_EX_LINE Door_line1[1];    // second result text line (see DOOR_EX_LINE)

VOID Door_main_ex(VOID)
{
    while (pDoor_proc_tbl_ex[Door_exb_work.rno] != NULL)
    {
        (*pDoor_proc_tbl_ex[Door_exb_work.rno])();
        Door_exb_work.rno++;
    }
    Task_exit();
}

VOID Door_proc_ex_init(VOID)
{
    ENEMY_WORK* pEm;        // the player, treated as enemy slot 0 for this clear-sequence motion
    DOOR_EX_WORK* pEx;      // local alias for &Door_exb_work
    UCHAR Stage_no;         // real Stage_no, saved/restored around the forced Stage_no 7 for Xa_play

    pEx = &Door_exb_work;
    pEx->flg = 0;
    pEx->clear_time = (G.SaveData.Game_play_time - G.SaveData.Front_play_time) + VSync(-1) - G.Game_time_offset;
    G.pEm = pEm = G.pEnemy[0];

    if ((UCHAR)G.SaveData.Item_flg[7] == 0xFF)
    {
        // stage hand-over: no clear screen, just the player motion
        pEx->flg |= 0x40;
        *(UINT*)&pEm->Move_no = 0x70001;     // Move_no 1, Move_cnt 0, Hokan_flg 7, Mplay_flg 0
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        pEx->cnt = pEx->cnt_max = 0x78;
        *(ULONG*)&G.ExData[60] = G.SaveData.ExData3[0x16] = pEx->clear_time / 60 * 60;
    }
    else
    {
        Snd_bgm_fade_ON(90, 0x10);
        if ((pEx->flg = (G.SaveData.Stage_no != 5)))
        {
            *(ULONG*)&G.ExData[56] = G.SaveData.ExData3[0x15] = pEx->clear_time / 60 * 60;
            Cd_read(CLEAR1_PIX, (ULONG*)TIMFile, 0, (UCHAR*)"clear1.tim");
        }
        else
        {
            *(ULONG*)&G.ExData[52] = G.SaveData.ExData3[0x14] = pEx->clear_time / 60 * 60;
            Cd_read(CLEAR2_PIX, (ULONG*)TIMFile, 0, (UCHAR*)"clear2.tim");
        }
        *(UINT*)&pEm->Move_no = 0x2;     // Move_no 2, Move_cnt 0, Hokan_flg 0, Mplay_flg 0
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x100);

        Cd_read(STG_NXT, (ULONG*)DOOR_EX_DATA_ADDR, 0, (UCHAR*)StgNxt);
        Door_proc_ex_snd_load();

        Stage_no = G.SaveData.Stage_no;
        G.SaveData.Stage_no = 7;
        Xa_play(0, 0);
        *(USHORT*)&G.Ctpage = 0x1F15;     // Ctpage (low byte) and Cclut (high byte) are stored together as one halfword
        G.SaveData.Stage_no = Stage_no;
        Mapping_tim((ULONG*)DOOR_EX_DATA_ADDR);

        SetPolyFT4(&Door_ex_mark_state.Ft4);
        Door_ex_mark_state.Ft4.u0 = 0;
        Door_ex_mark_state.Ft4.v0 = 0;
        Door_ex_mark_state.Ft4.u1 = 0xD4;
        Door_ex_mark_state.Ft4.v2 = 0x28;
        Door_ex_mark_state.Ft4.v3 = 0x28;
        Door_ex_mark_state.Ft4.tpage = 0x95;
        Door_ex_mark_state.Ft4.clut = 0x7FC0;
        Door_ex_mark_state.Dx = 0x36;
        Door_ex_mark_state.Ft4.v1 = 0;
        Door_ex_mark_state.Ft4.u2 = 0;
        Door_ex_mark_state.Ft4.u3 = 0xD4;
        *(ULONG*)&Door_ex_mark_state.Ft4.r0 = 0x2E808080;     // r0, g0, b0, code as one word store
        pEx->cnt = pEx->cnt_max = 0x3C;
    }

    Door_proc_ex_rcut();
    Door_proc_ex_vcut();
    Door_proc_ex_Set_View();
    Door_proc_ex_lit();
    Bg_set_mode(1, 0);
}

const UCHAR StgNxt[8] = "stg.nxt";     // Cd_read message string for the clear-screen file

VOID Door_proc_ex_move(VOID)
{
    register ENEMY_WORK* pEm; // the player (G.pEnemy[0]), mirrored into G.pEm
    DOOR_EX_WORK* pEx = &Door_exb_work; // extreme-battle door work block

    pEm = G.pEnemy[0];
    G.pEm = pEm;

    while (pEx->cnt != 0)
    {
        if ((pEx->flg & 0x40) != 0)
        {
            Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        }
        else
        {
            if (pEx->cnt == 10)
            {
                *(UINT*)&pEm->Move_no = 0x70001;     // Move_no 1, Move_cnt 0, Hokan_flg 7, Mplay_flg 0
                Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
            }
            if (pEx->cnt < 10)
            {
                Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
            }
            else
            {
                Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x100);
            }
        }

        Fade_set(0x200, 0, 6, 1);
        Fade_adjust(0, 0x400, 0xFFFFFF, NULL);
        Fade_set(0x203, 0, 7, 3);
        Fade_adjust(3, 0x400, 0xFFFFFF, NULL);
        Door_proc_ex_Set_View();

        if (pEm->pTbefore_func != NULL)
        {
            (*(EM_TRANS_FUNC)pEm->pTbefore_func)(pEm);
        }
        Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, (VECTOR*)&pEm->Pos_x);
        if (pEm->pTafter_func != NULL)
        {
            (*(EM_TRANS_FUNC)pEm->pTafter_func)(pEm);
        }
        Task_sleep(1);
        Door_exb_work.cnt--;
    }
    pEx->cnt = 0x3C;
}

VOID Door_proc_ex_end(VOID)
{
    ENEMY_WORK* pEm;    // the player (G.pEnemy[0]), mirrored into G.pEm
    DOOR_EX_WORK* pEx = &Door_exb_work; // extreme-battle door work block
    pEm = G.pEnemy[0];
    G.pEm = pEm;

    while (pEx->cnt != 0)
    {
        if (pEx->cnt == 0xF)
        {
            Fade_set(0x200, 0x800, 7, 3);
        }
        if (pEm->pTbefore_func != NULL)
        {
            (*(EM_TRANS_FUNC)pEm->pTbefore_func)(pEm);
        }
        Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, (VECTOR*)&pEm->Pos_x);
        if (pEm->pTafter_func != NULL)
        {
            (*(EM_TRANS_FUNC)pEm->pTafter_func)(pEm);
        }
        Task_sleep(1);
        pEx->cnt--;
    }

    if ((pEx->flg & 0x40) != 0)
    {
        Door_proc_ex_next_set();
        G.System_flg &= ~SYS_DOOR_PROCESS;
        Flg_off(G.SaveData.Zapping_flg, 0x3F);
        pEx->rno = 4;     // -> table[5] == NULL: exit
        G.SaveData.Item_flg[7] ^= 0xFF;
        Bg_set_mode(2, 0);
    }
    else
    {
        Door_line0[0].X = 0x36;
        Door_line0[0].Y = 0x5F;
        Door_line0[0].Cnt = 0x15;
        Door_line1[0].X = 0x26;
        Door_line1[0].Y = 0x7B;
        Door_line0[0].Idx = 0;
        Door_line1[0].Idx = 0;
        Door_line1[0].Cnt = 0x1F;
        Bg_set_mode(1, 0);
    }
    Fade_off(3);
}

VOID Door_proc_ex_xa_wait(VOID)
{
    while ((G.Status_flg & STAT_XA_VOICE) != 0)
    {
        Door_proc_ex_ft4_trans(&Door_ex_mark_state.Ft4);
        Task_sleep(1);
    }
}

VOID Door_proc_ex_result(VOID)
{
    register ULONG Time;       // clear-time snapshot, clamped to 99:59:59
    register UCHAR* pM;        // Door_ex_mess.Time: HH:MM:SS digit-glyph template, filled in below
    register SHORT Wait;       // typewriter-effect delay counter between glyphs
    register SHORT i;          // loop index clearing the line buffers

    Wait = 0x10;
    // Cnt is USHORT: Cnt - 1 is compared as an int (no 16-bit sign extension)
    for (i = 0; i < Door_line0[0].Cnt - 1; i++)
    {
        Door_ex_buf0[i] = 0;
    }
    for (i = 0; i < Door_line1[0].Cnt - 1; i++)
    {
        Door_ex_buf1[i] = 0;
    }
    Door_ex_buf1[0] = 0xFE;
    Door_ex_buf0[0] = 0xFE;
    Time = Door_exb_work.clear_time;
    pM = Door_ex_mess.Time;
    if (Time > 0x14996C4)
    {
        Time = 0x14996C4;     // cap at 99:59:59
    }
    pM[0x0C] = pM[0x0E] = pM[0x0F] = pM[0x11] = pM[0x12] = 0xC;
    pM[0x0B] = Time / 0x20F580 + 0xC;
    pM[0x0C] += Time / 0x34BC0 - Time / 0x20F580 * 10;
    pM[0x0E] = Time % 0x34BC0 / 36000 + 0xC;
    pM[0x0F] += Time % 0x34BC0 / 3600 - Time % 0x34BC0 / 36000 * 10;
    pM[0x11] = Time % 3600 / 600 + 0xC;
    pM[0x12] += Time % 3600 / 60 - Time % 3600 / 600 * 10;
    while (1)
    {
        Door_proc_ex_ft4_trans(&Door_ex_mark_state.Ft4);
        if (Door_line0[0].Cnt)
        {
            if (Wait == 0)
            {
                Door_ex_buf0[Door_line0[0].Idx] = Door_ex_mess.Time[Door_line0[0].Idx];
                if (Door_ex_buf0[Door_line0[0].Idx] == 0xFE)
                {
                    Snd_se_stad(0x10000, 0);
                    Wait = 6;
                }
                else
                {
                    Door_ex_buf0[Door_line0[0].Idx + 1] = 0xFE;
                    if (Door_ex_buf0[Door_line0[0].Idx] == 0)
                    {
                        Snd_se_stad(0x20000, 0);
                        Wait = 5;
                    }
                    else
                    {
                        Snd_se_stad(0, 0);
                        Wait = 4;
                    }
                }
                Door_line0[0].Idx++;
                Door_line0[0].Cnt--;
            }
            else
            {
                Wait--;
            }
        }
        else
        {
            if (!(Door_exb_work.flg & 0x80))
            {
                Bg_set_mode(0, 0);
                // the function pointer cast makes Add a USHORT argument at this call site (zero-extended
                // rather than sign-extended); Fade_set only reads its low 16 bits, so the value is unchanged
                ((VOID (*)(USHORT, USHORT, ULONG, ULONG))Fade_set)(0x203, 0xFF00, 7, 3);
                Door_exb_work.flg |= 0x80;
            }
            if (Door_line1[0].Cnt)
            {
                if (Wait == 0)
                {
                    if (Door_exb_work.flg & 0x1F)
                    {
                        Door_ex_buf1[Door_line1[0].Idx] = Door_ex_mess.Line1b[Door_line1[0].Idx];
                    }
                    else
                    {
                        Door_ex_buf1[Door_line1[0].Idx] = Door_ex_mess.Line1a[Door_line1[0].Idx];
                    }
                    if (Door_ex_buf1[Door_line1[0].Idx] == 0xFE)
                    {
                        Snd_se_stad(0x10000, 0);
                        Wait = 6;
                        Door_line1[0].Cnt = 1;
                    }
                    else
                    {
                        Door_ex_buf1[Door_line1[0].Idx + 1] = 0xFE;
                        if (Door_ex_buf1[Door_line1[0].Idx] == 0)
                        {
                            Snd_se_stad(0x20000, 0);
                            Wait = 5;
                        }
                        else
                        {
                            Snd_se_stad(0, 0);
                            Wait = 4;
                        }
                    }
                    Door_line1[0].Idx++;
                    Door_line1[0].Cnt--;
                }
                else
                {
                    Wait--;
                }
            }
        }
        Mess_print(Door_line0[0].X, Door_line0[0].Y, Door_ex_buf0, 0x4000);
        Mess_print(Door_line1[0].X, Door_line1[0].Y, Door_ex_buf1, 0x4000);
        if (!Door_line0[0].Cnt && !Door_line1[0].Cnt)
        {
            if (!(++Wait & 0x10))
            {
                Mess_print(0x3E, 0xB9, Door_ex_mess.Push, 0x4000);
            }
            if (G.Padd1_trg)
            {
                G.Game_time_offset = VSync(-1);
                G.SaveData.Front_play_time = G.SaveData.Game_play_time;
                break;
            }
        }
        Task_sleep(1);
    }
    G.System_flg &= ~SYS_DOOR_PROCESS;
    Flg_off(G.SaveData.Zapping_flg, 0x3F);
}

VOID Door_proc_ex_rcut(VOID)
{
    RCUT* pRcut;            // room's saved cut, source copied into Door_exb_work.rcut
    PARTS_W* pParts;        // player's root part
    MATRIX* pWork;          // player's world matrix
    LONG Cdir;              // player facing minus 300, added to the camera direction to form dir_add
    LONG View_py;           // saved View_p[1], zeroed out during the XZ-only distance calc
    LONG View_ry;           // saved View_r[1], zeroed out during the XZ-only distance calc
    DOOR_EX_WORK* pEx;      // local alias for &Door_exb_work
    RCUT* pCut;             // &Door_exb_work.rcut, after the copy above

    pEx = &Door_exb_work;
    pRcut = (RCUT*)(G.SaveData.Cut_no * sizeof(RCUT) + (ULONG)G.pRoom->pRcut);
    pParts = G.pEnemy[0]->pSin_parts_ptr;
    pWork = &pParts->Workm;

    pEx->rcut = *pRcut;
    pCut = &Door_exb_work.rcut;

    Door_exb_work.dir = (USHORT)ratan2(Door_exb_work.rcut.View_p[2] - Door_exb_work.rcut.View_r[2], Door_exb_work.rcut.View_p[0] - Door_exb_work.rcut.View_r[0]) & 0xFFF;
    Cdir = *(USHORT*)&G.pEnemy[0]->Cdir_y - 300;
    Door_exb_work.dir_add = (Door_exb_work.dir + Cdir) & 0xFFF;
    if ((Door_exb_work.flg & 0x40) != 0)
    {
        Door_exb_work.dir_add += 0x1000;
    }

    View_py = Door_exb_work.rcut.View_p[1];
    View_ry = Door_exb_work.rcut.View_r[1];
    Door_exb_work.rcut.View_p[1] = 0;
    Door_exb_work.rcut.View_r[1] = 0;
    Door_exb_work.cx = Door_exb_work.rcut.View_r[0];
    Door_exb_work.cz = Door_exb_work.rcut.View_r[2];
    Door_exb_work.dist = SquareRoot0((Door_exb_work.rcut.View_p[0] - Door_exb_work.rcut.View_r[0]) * (Door_exb_work.rcut.View_p[0] - Door_exb_work.rcut.View_r[0])
                                      + (Door_exb_work.rcut.View_p[2] - Door_exb_work.rcut.View_r[2]) * (Door_exb_work.rcut.View_p[2] - Door_exb_work.rcut.View_r[2]));
    Door_exb_work.rcut.View_p[1] = View_py;
    Door_exb_work.rcut.View_r[1] = View_ry;

    if ((Door_exb_work.flg & 0x40) != 0)
    {
        Door_exb_work.dist_step = (Door_exb_work.dist - 2500) >> 1;
    }
    else
    {
        DIV_S(Door_exb_work.dist_step, Door_exb_work.dist - 2500, (LONG)Door_exb_work.cnt_max);
    }

    pEx->py = pCut->View_p[1];
    pEx->ry = pCut->View_r[1];
    pEx->py_add = pWork->t[1] + 400;
    pEx->py_add -= pCut->View_p[1];
    pEx->ry_add = pWork->t[1] - 200;
    pEx->ry_add -= pCut->View_r[1];
}

VOID Door_proc_ex_Set_View(VOID)
{
    PARTS_W* pParts;        // player's root part
    MATRIX* pWork;          // player's world matrix
    RCUT* pRcut;            // local alias for &Door_exb_work.rcut
    DOOR_EX_WORK* pEx;      // local alias for &Door_exb_work
    LONG Ang;               // ease progress angle, -0x400..0x400 over the phase
    LONG Tmp;               // DIV_S result: progress through the phase, 0..0x800
    LONG Rate;              // 0..0x2000 ease-curve value (rsin(Ang) + 0x1000)
    ULONG Dir;              // this frame's camera direction
    LONG Cs;                // cos term easing the distance in a stage hand-over

    pRcut = &Door_exb_work.rcut;
    pEx = &Door_exb_work;
    DIV_S(Tmp, (LONG)(Door_exb_work.cnt_max - Door_exb_work.cnt) * 0x800, (LONG)Door_exb_work.cnt_max);
    Ang = Tmp - 0x400;
    pParts = G.pEnemy[0]->pSin_parts_ptr;
    pWork = &pParts->Workm;
    Rate = rsin(Ang) + 0x1000;     // 0..0x2000 ease curve

    Dir = Door_exb_work.dir - ((LONG)(Door_exb_work.dir_add * Rate) >> 13);
    Dir &= 0xFFF;

    if ((Door_exb_work.flg & 0x40) != 0)
    {
        if (Door_exb_work.cnt == 0x50)
        {
            Door_exb_work.dist_step /= 2;
        }
        Cs = rcos(Ang * 3 + 0xC00);
        Door_exb_work.dist = (Door_exb_work.dist_step * (Cs + 0x1000) >> 12) + 2500;
    }
    else
    {
        Door_exb_work.dist -= Door_exb_work.dist_step;
    }

    pRcut->View_p[0] = pEx->cx + (pEx->dist * rcos(Dir) >> 12);
    pRcut->View_p[2] = pEx->cz + (pEx->dist * rsin(Dir) >> 12);
    pRcut->View_p[1] = pEx->py + (pEx->py_add * Rate >> 13);

    pEx->cx += (pWork->t[0] - pEx->cx) / 30;
    pEx->cz += (pWork->t[2] - pEx->cz) / 30;

    pRcut->View_r[0] += (pWork->t[0] - pRcut->View_r[0]) / 30;
    pRcut->View_r[2] += (pWork->t[2] - pRcut->View_r[2]) / 30;
    pRcut->View_r[1] = pEx->ry + (pEx->ry_add * Rate >> 13);

    Set_view(pRcut->View_p, pRcut->View_r);

    if (0xD0 < (pRcut->ViewR >> 7))
    {
        pRcut->ViewR -= 0x80;
    }
    SetGeomScreen(pRcut->ViewR >> 7);

    gte_SetRotMatrix(&GsWSMATRIX);
    gte_SetTransMatrix(&GsWSMATRIX);
}

VOID Door_proc_ex_vcut(VOID)
{
    VCUT* pVcut = &Ex_battle_cam1; // extreme-battle camera cut table being cleared
    SHORT i;            // camera cut corner index

    for (i = 0; i < 4; i++)
    {
        pVcut->Xz[i][0] = 0;
        pVcut->Xz[i][1] = 0;
    }
    G.Cccut = pVcut;
}

VOID Door_proc_ex_lit(VOID)
{
    LIGHT_CUT_DATA* pLit; // light data for the current camera cut
    MATRIX* pHead;      // parts[8] matrix of the player (G.pEnemy[0]), the light position source
    SHORT i;            // light index
    SHORT j;            // colour channel index

    pHead = &G.pEnemy[0]->pSin_parts_ptr[8].Workm;
    pLit = &G.pRoom->pLight[G.SaveData.Cut_no];

    pLit->Ambient[2] = 0x80;
    pLit->Ambient[1] = 0x80;
    pLit->Ambient[0] = 0x80;

    for (i = 1; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            pLit->Col[i][j] = 0;
        }
    }

    pLit->Col[0][0] = 0x78;
    pLit->Col[0][1] = 0x78;
    pLit->Col[0][2] = 0x78;
    pLit->L[0] = 4000;
    pLit->Mode[0] = 0;
    pLit->Pos[0][0] = (SHORT)pHead->t[0];
    pLit->Pos[0][1] = (SHORT)pHead->t[1] - 400;
    pLit->Pos[0][2] = (SHORT)pHead->t[0];     // z is set from t[0] (x), not t[2]
}

VOID Door_proc_ex_next_set(VOID)
{
    G.pSce_aot_on->Next_pos_x = 0x17F4;
    G.pSce_aot_on->Next_pos_y = 0;
    G.pSce_aot_on->Next_pos_z = 0x6DB5;
    G.pSce_aot_on->Next_cdir_y = 0x400;
    G.pSce_aot_on->Next_nfloor = 0;
    G.pSce_aot_on->Next_cut = 0;
    G.pSce_aot_on->Next_stage = 6;
    G.pSce_aot_on->Next_room = 0;
}

// clear-screen file (STG_NXT, loaded at DOOR_EX_DATA_ADDR): Door_proc_ex_init maps the TIM at its
// start; the EDT/VH block copied to DOOR_SND_HEAD_ADDR is at offset 0x2A20, the sample body follows it
typedef struct
{
    UCHAR Unk_0000[0x2A20];        // bytes before the sound block (starts with the TIM)
    DOOR_SND_HEAD Snd_head;        // EDT/VH block
} DOOR_EX_FILE;

VOID Door_proc_ex_snd_load(VOID)
{
    typedef struct { UCHAR b[sizeof(DOOR_SND_HEAD)]; } SND_RAW;

    // struct assignment: the 0xC38-byte block compiles to an inline word loop plus a tail, not a memcpy call
    *(SND_RAW*)DOOR_SND_HEAD_ADDR = *(SND_RAW*)&((DOOR_EX_FILE*)DOOR_EX_DATA_ADDR)->Snd_head;
    pVh_tbl[0] = (ULONG*)(DOOR_SND_HEAD_ADDR->Vh_offset + (ULONG)DOOR_SND_HEAD_ADDR);

    // plain CHAR is unsigned by default here; the (SCHAR*) casts below force signed reads of Vab_id[0]
    if (*(SCHAR*)&Vab_id[0] >= 0)
    {
        SsVabClose(*(SCHAR*)&Vab_id[0]);
        *(SCHAR*)&Vab_id[0] = -1;
    }
    pEdt_adr[0] = (EDT_TABLE_WORK*)DOOR_SND_HEAD_ADDR;

    do
    {
        Vab_id[0] = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[0], 0, 0x3DC50);
    } while (*(SCHAR*)&Vab_id[0] == -1);
    SsVabTransBody((UCHAR*)DOOR_EX_DATA_ADDR + sizeof(DOOR_EX_FILE), *(SCHAR*)&Vab_id[0]);
    SsVabTransCompleted(1);
}

VOID Door_proc_ex_ft4_trans(POLY_FT4* pFt4)
{
    if (Door_ex_mark_state.Dx >= 0)
    {
        Door_ex_mark_state.Dx -= 2;
        Door_ex_mark_state.Dy = Door_ex_mark_state.Dx >> 2;
        Fade_set(0x200, 0, 6, 1);
        Fade_adjust(0, 0x400, 0xFFFFFF, NULL);
        pFt4->x0 = 0x36 - Door_ex_mark_state.Dx;
        pFt4->y0 = 0x30 - Door_ex_mark_state.Dy;
        pFt4->x1 = 0x109 + Door_ex_mark_state.Dx;
        pFt4->y1 = 0x30 - Door_ex_mark_state.Dy;
        pFt4->x2 = 0x36 - Door_ex_mark_state.Dx;
        pFt4->y2 = 0x57 + Door_ex_mark_state.Dy;
        pFt4->x3 = 0x109 + Door_ex_mark_state.Dx;
        pFt4->y3 = 0x57 + Door_ex_mark_state.Dy;
    }
    else
    {
        Fade_set(0x200, 0, 7, 1);
        Fade_adjust(0, 0x400, 0xFFFFFF, NULL);
        *(ULONG*)&pFt4->r0 = 0x2C808080;
    }
    AddPrim(G.pOt0 + 5, pFt4);
}
