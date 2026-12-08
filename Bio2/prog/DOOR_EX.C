/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\DOOR_EX.C
 */

#define MAIN_TU_ALT_DECL

#include "DEF\TYPES.H"
#include <INLINE_C.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <STRINGS.H>
#include "DOOR_EX.H"
#include "CD.H"
#include "DOOR.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "ROOM.H"
#include "SND.H"
#include "SUB.H"
#include "LIB\DIV_CK.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\MEM_MAP.H"

#include "DEF\MSG_DOOR_EX.H"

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

DOOR_EX_WORK Door_exb_work; // Extreme Battle clear-sequence state; zero at start
VCUT Ex_battle_cam1;        // zero at start

DOOR_EX_LOGO Door_ex_mark_state;    // zero at start

// the two result text lines, two separate objects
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
        SET_MOVE(pEm, 1, 0, 7);
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x200));
        pEx->cnt = pEx->cnt_max = 0x78;
        *(ULONG*)&G.ExData[60] = G.SaveData.ExData3[0x16] = pEx->clear_time / 60 * 60;
    }
    else
    {
        Snd_bgm_fade_ON(90, 0x10);
        if ((pEx->flg = (G.SaveData.Stage_no != 5)))
        {
            *(ULONG*)&G.ExData[56] = G.SaveData.ExData3[0x15] = pEx->clear_time / 60 * 60;
            Cd_read(CLEAR1_PIX, SCRL_BUF, 0, (UCHAR*)"clear1.tim");
        }
        else
        {
            *(ULONG*)&G.ExData[52] = G.SaveData.ExData3[0x14] = pEx->clear_time / 60 * 60;
            Cd_read(CLEAR2_PIX, SCRL_BUF, 0, (UCHAR*)"clear2.tim");
        }
        SET_MOVE(pEm, 2, 0, 0);
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

        Cd_read(STG_NXT, (ULONG*)DOOR_EX_DATA_ADDR, 0, (UCHAR*)StgNxt);
        Door_proc_ex_snd_load();

        Stage_no = G.SaveData.Stage_no;
        G.SaveData.Stage_no = 7;
        Xa_play(0, 0);
        Set_Ctpage(21, 31);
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
    Bg_set_mode(BG_MODE_NONE, RGB(0, 0, 0));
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
            Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x200));
        }
        else
        {
            if (pEx->cnt == 10)
            {
                SET_MOVE(pEm, 1, 0, 7);
                Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x200));
            }
            if (pEx->cnt < 10)
            {
                Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x200));
            }
            else
            {
                Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));
            }
        }

        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RED | FADE_MASK_GREEN, 1);
        Fade_adjust(0, 0x400, RGB(255, 255, 255), NULL);
        Fade_set(FADE_ATTR(3, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 3);
        Fade_adjust(3, 0x400, RGB(255, 255, 255), NULL);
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
            Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x800, FADE_MASK_RGB, 3);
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
        Flg_off(G.SaveData.Zapping_flg, ZAPPING_EVENT_63);
        pEx->rno = 4;     // -> table[5] == NULL: exit
        G.SaveData.Item_flg[7] ^= 0xFF;
        Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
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
        Bg_set_mode(BG_MODE_NONE, RGB(0, 0, 0));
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
                    Snd_se_stad(SE_STAD(SE_BANK_DOOR, 0x01, SE_2D), 0);
                    Wait = 6;
                }
                else
                {
                    Door_ex_buf0[Door_line0[0].Idx + 1] = 0xFE;
                    if (Door_ex_buf0[Door_line0[0].Idx] == 0)
                    {
                        Snd_se_stad(SE_STAD(SE_BANK_DOOR, 0x02, SE_2D), 0);
                        Wait = 5;
                    }
                    else
                    {
                        Snd_se_stad(SE_STAD(SE_BANK_DOOR, 0x00, SE_2D), 0);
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
                Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
                // Fade_set takes an INT Add here (MAIN_TU_ALT_DECL), so Add is not sign-extended from 16 bits;
                // Fade_set only reads its low 16 bits, so the value is unchanged
                Fade_set(FADE_ATTR(3, FADE_BLEND_SUB), 0xFF00, FADE_MASK_RGB, 3);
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
                        Snd_se_stad(SE_STAD(SE_BANK_DOOR, 0x01, SE_2D), 0);
                        Wait = 6;
                        Door_line1[0].Cnt = 1;
                    }
                    else
                    {
                        Door_ex_buf1[Door_line1[0].Idx + 1] = 0xFE;
                        if (Door_ex_buf1[Door_line1[0].Idx] == 0)
                        {
                            Snd_se_stad(SE_STAD(SE_BANK_DOOR, 0x02, SE_2D), 0);
                            Wait = 5;
                        }
                        else
                        {
                            Snd_se_stad(SE_STAD(SE_BANK_DOOR, 0x00, SE_2D), 0);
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
        Mess_print(Door_line0[0].X, Door_line0[0].Y, Door_ex_buf0, MOJI_PROPORTIONAL);
        Mess_print(Door_line1[0].X, Door_line1[0].Y, Door_ex_buf1, MOJI_PROPORTIONAL);
        if (!Door_line0[0].Cnt && !Door_line1[0].Cnt)
        {
            if (!(++Wait & 0x10))
            {
                Mess_print(0x3E, 0xB9, Door_ex_mess.Push, MOJI_PROPORTIONAL);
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
    Flg_off(G.SaveData.Zapping_flg, ZAPPING_EVENT_63);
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

VOID Door_proc_ex_snd_load(VOID)
{
    // struct assignment: the 0xC38-byte block compiles to an inline word loop plus a tail, not a memcpy call
    *(SND_RAW*)DOOR_SND_HEAD_ADDR = *(SND_RAW*)&((DOOR_EX_FILE*)DOOR_EX_DATA_ADDR)->Snd_head;
    pVh_tbl[SE_BANK_DOOR] = (ULONG*)(DOOR_SND_HEAD_ADDR->Vh_offset + (ULONG)DOOR_SND_HEAD_ADDR);

    // plain CHAR is unsigned by default here; the (SCHAR*) casts below force signed reads of Vab_id[SE_BANK_DOOR]
    if (*(SCHAR*)&Vab_id[SE_BANK_DOOR] >= 0)
    {
        SsVabClose(*(SCHAR*)&Vab_id[SE_BANK_DOOR]);
        *(SCHAR*)&Vab_id[SE_BANK_DOOR] = -1;
    }
    pEdt_adr[SE_BANK_DOOR] = (EDT_TABLE_WORK*)DOOR_SND_HEAD_ADDR;

    do
    {
        Vab_id[SE_BANK_DOOR] = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_DOOR], SE_BANK_DOOR, 0x3DC50);
    } while (*(SCHAR*)&Vab_id[SE_BANK_DOOR] == -1);
    SsVabTransBody((UCHAR*)DOOR_EX_DATA_ADDR + sizeof(DOOR_EX_FILE), *(SCHAR*)&Vab_id[SE_BANK_DOOR]);
    SsVabTransCompleted(1);
}

VOID Door_proc_ex_ft4_trans(POLY_FT4* pFt4)
{
    if (Door_ex_mark_state.Dx >= 0)
    {
        Door_ex_mark_state.Dx -= 2;
        Door_ex_mark_state.Dy = Door_ex_mark_state.Dx >> 2;
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RED | FADE_MASK_GREEN, 1);
        Fade_adjust(0, 0x400, RGB(255, 255, 255), NULL);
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
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
        Fade_adjust(0, 0x400, RGB(255, 255, 255), NULL);
        *(ULONG*)&pFt4->r0 = 0x2C808080;
    }
    AddPrim(G.pOt0 + 5, pFt4);
}
