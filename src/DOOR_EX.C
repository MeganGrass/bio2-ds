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

#include "TYPES.H"
#include "VIDEO.H"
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
#include "MATRIX.H"
#include "LIB\DIV_CK.H"
#include "LIB\GTE_OPS.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_ITEM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "FLAG\FLAG_ZAPPING.H"
#include "MEM_MAP.H"

#include "MSG\MSG_DOOR_EX.H"
#include "SCE\SCE_FADE.H"
#include "SCE\SCE_SND.H"
#include "STAGE\STAGE.H"

// phase handlers, indexed by Dworkext.rno; NULL ends the sequence
static DOOR_PROC pDoor_proc_tbl_ex[6] =
{
    Door_ex_init,
    Door_ex_move,
    Door_ex_end,
    Door_ex_xa_wait,
    Door_ex_result,
    NULL
};

static UCHAR Door_ex_buf0[0x18];     // first result line as revealed so far
static UCHAR Door_ex_buf1[0x20];     // second result line as revealed so far

DOOR_EX Dworkext;                    // clear-sequence state; zero at start
VCUT Ex_battle_cam1;                 // clear-sequence camera switch cut; zero at start

DOOR_EX_LOGO Door_ex_mark_state;     // clear logo sprite and zoom; zero at start

DOOR_EX_LINE Door_line0[1];          // first result text line
DOOR_EX_LINE Door_line1[1];          // second result text line

VOID Door_main_ex(VOID)
{
    while (pDoor_proc_tbl_ex[Dworkext.rno] != NULL)
    {
        (*pDoor_proc_tbl_ex[Dworkext.rno])();
        Dworkext.rno++;
    }
    Task_exit();
}

VOID Door_ex_init(VOID)
{
    ENEMY_WORK* pEm;        // the player, as enemy slot 0
    DOOR_EX* pEx;           // alias of Dworkext
    UCHAR Stage_no;         // real Stage_no, restored after it is forced to STAGE_8 for Xa_play

    pEx = &Dworkext;
    pEx->flg = 0;
    pEx->clear_time = (G.SaveData.Game_play_time - G.SaveData.Front_play_time) + VSync(-1) - G.Game_time_offset;
    G.pEm = pEm = G.pEnemy[0];

    if (BombFlag(G.SaveData.Item_flg) == BOMB_FLG_ALL)
    {
        // stage hand-over: no clear screen, only the player motion
        pEx->flg |= 0x40;
        SetMove(pEm, 1, 0, 7);
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        pEx->cnt = pEx->cnt_max = 0x78;
        G.Ex_battle.Run_time[2] = G.SaveData.Ex_run_time[2] = pEx->clear_time / 60 * 60;
    }
    else
    {
        Snd_bgm_fade_ON(90, 0x10);
        if ((pEx->flg = (G.SaveData.Stage_no != STAGE_6)))
        {
            G.Ex_battle.Run_time[1] = G.SaveData.Ex_run_time[1] = pEx->clear_time / 60 * 60;
            Cd_read(CLEAR1_PIX, SCRL_BUF, CD_READ_VSYNC, (UCHAR*)"clear1.tim");
        }
        else
        {
            G.Ex_battle.Run_time[0] = G.SaveData.Ex_run_time[0] = pEx->clear_time / 60 * 60;
            Cd_read(CLEAR2_PIX, SCRL_BUF, CD_READ_VSYNC, (UCHAR*)"clear2.tim");
        }
        SetMove(pEm, 2, 0, 0);
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x100);

        Cd_read(STG_NXT, (ULONG*)DOOR_EX_DATA_ADDR, CD_READ_VSYNC, (UCHAR*)StgNxt);
        Door_ex_snd_load();

        Stage_no = G.SaveData.Stage_no;
        G.SaveData.Stage_no = STAGE_8;
        Xa_play(XA_MODE_STAGE, 0);
        SetTexturePage(21, 31);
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
        Door_ex_mark_state.Dx = 54;
        Door_ex_mark_state.Ft4.v1 = 0;
        Door_ex_mark_state.Ft4.u2 = 0;
        Door_ex_mark_state.Ft4.u3 = 0xD4;
        *(ULONG*)&Door_ex_mark_state.Ft4.r0 = 0x2E808080;    // r0, g0, b0, code as one word store
        pEx->cnt = pEx->cnt_max = 0x3C;
    }

    Door_ex_rcut();
    Door_ex_vcut();
    Door_ex_Set_View();
    Door_ex_lit();
    BgSetMode(BG_MODE_NONE, 0, 0, 0);
}

const UCHAR StgNxt[8] = "stg.nxt";     // Cd_read name of the clear-screen file; kept after Door_ex_init for the rodata order

VOID Door_ex_move(VOID)
{
    register ENEMY_WORK* pEm; // the player (G.pEnemy[0]), mirrored into G.pEm
    DOOR_EX* pEx = &Dworkext; // alias of Dworkext

    pEm = G.pEnemy[0];
    G.pEm = pEm;

    while (pEx->cnt != 0)
    {
        if ((pEx->flg & 0x40) != 0)
        {
            JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        }
        else
        {
            if (pEx->cnt == 10)
            {
                SetMove(pEm, 1, 0, 7);
                JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
            }
            if (pEx->cnt < 10)
            {
                JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
            }
            else
            {
                JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x100);
            }
        }

        FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RED | FADE_MASK_GREEN, 1);
        FadeAdjust(0, 0x400, 255, 255, 255, NULL);
        FadeSet(3, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 3);
        FadeAdjust(3, 0x400, 255, 255, 255, NULL);
        Door_ex_Set_View();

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
        Dworkext.cnt--;
    }
    pEx->cnt = 0x3C;
}

VOID Door_ex_end(VOID)
{
    ENEMY_WORK* pEm;          // the player (G.pEnemy[0]), mirrored into G.pEm
    DOOR_EX* pEx = &Dworkext; // alias of Dworkext
    pEm = G.pEnemy[0];
    G.pEm = pEm;

    while (pEx->cnt != 0)
    {
        if (pEx->cnt == 0xF)
        {
            FadeSet(0, FADE_BLEND_SUB, 2048, FADE_MASK_RGB, 3);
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
        Door_ex_next_set();
        G.System_flg &= ~SYS_DOOR;
        Flg_off(G.SaveData.Zapping_flg, ZAPPING_EVENT_63);
        pEx->rno = 4;     // Door_main_ex's rno++ then reaches the NULL entry
        G.SaveData.Item_flg[7] ^= BOMB_FLG_ALL;    // toggles BombFlag, the low byte of Item_flg[7]
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    }
    else
    {
        Door_line0[0].X = 54;
        Door_line0[0].Y = 95;
        Door_line0[0].Cnt = 0x15;
        Door_line1[0].X = 38;
        Door_line1[0].Y = 123;
        Door_line0[0].Idx = 0;
        Door_line1[0].Idx = 0;
        Door_line1[0].Cnt = 0x1F;
        BgSetMode(BG_MODE_NONE, 0, 0, 0);
    }
    Fade_off(3);
}

VOID Door_ex_xa_wait(VOID)
{
    while (StatFlag(STAT_VOICE_OVER))
    {
        Door_ex_ft4_trans(&Door_ex_mark_state.Ft4);
        Task_sleep(1);
    }
}

VOID Door_ex_result(VOID)
{
    register ULONG Time;       // clear time, capped at 99:59:59
    register UCHAR* pM;        // Door_ex_mess.Time, the HH:MM:SS glyph template
    register SHORT Wait;       // delay between glyphs, then the prompt blink counter
    register SHORT i;          // loop index clearing the line buffers

    Wait = 16;
    // Cnt is a USHORT: Cnt - 1 compares as an int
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
    Time = Dworkext.clear_time;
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
        Door_ex_ft4_trans(&Door_ex_mark_state.Ft4);
        if (Door_line0[0].Cnt)
        {
            if (Wait == 0)
            {
                Door_ex_buf0[Door_line0[0].Idx] = Door_ex_mess.Time[Door_line0[0].Idx];
                if (Door_ex_buf0[Door_line0[0].Idx] == 0xFE)
                {
                    SoundEffect(SE_BANK_DOOR, 0x01, SE_2D, 0);
                    Wait = 6;
                }
                else
                {
                    Door_ex_buf0[Door_line0[0].Idx + 1] = 0xFE;
                    if (Door_ex_buf0[Door_line0[0].Idx] == 0)
                    {
                        SoundEffect(SE_BANK_DOOR, 0x02, SE_2D, 0);
                        Wait = 5;
                    }
                    else
                    {
                        SoundEffect(SE_BANK_DOOR, 0x00, SE_2D, 0);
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
            if (!(Dworkext.flg & 0x80))
            {
                BgSetMode(BG_MODE_ROOM, 0, 0, 0);
                // FadeSet takes an INT Add here (MAIN_TU_ALT_DECL): 65280 is -256 in its low 16 bits
                FadeSet(3, FADE_BLEND_SUB, 65280, FADE_MASK_RGB, 3);
                Dworkext.flg |= 0x80;
            }
            if (Door_line1[0].Cnt)
            {
                if (Wait == 0)
                {
                    if (Dworkext.flg & 0x1F)
                    {
                        Door_ex_buf1[Door_line1[0].Idx] = Door_ex_mess.Line1b[Door_line1[0].Idx];
                    }
                    else
                    {
                        Door_ex_buf1[Door_line1[0].Idx] = Door_ex_mess.Line1a[Door_line1[0].Idx];
                    }
                    if (Door_ex_buf1[Door_line1[0].Idx] == 0xFE)
                    {
                        SoundEffect(SE_BANK_DOOR, 0x01, SE_2D, 0);
                        Wait = 6;
                        Door_line1[0].Cnt = 1;
                    }
                    else
                    {
                        Door_ex_buf1[Door_line1[0].Idx + 1] = 0xFE;
                        if (Door_ex_buf1[Door_line1[0].Idx] == 0)
                        {
                            SoundEffect(SE_BANK_DOOR, 0x02, SE_2D, 0);
                            Wait = 5;
                        }
                        else
                        {
                            SoundEffect(SE_BANK_DOOR, 0x00, SE_2D, 0);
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
                Mess_print(62, 185, Door_ex_mess.Push, MOJI_PROPORTIONAL);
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
    G.System_flg &= ~SYS_DOOR;
    Flg_off(G.SaveData.Zapping_flg, ZAPPING_EVENT_63);
}

VOID Door_ex_rcut(VOID)
{
    RCUT* pRcut;            // room cut copied into Dworkext.rcut
    PARTS_W* pParts;        // player's root part
    MATRIX* pWork;          // player's world matrix
    LONG Cdir;              // player facing minus 300, added to dir to form dir_add
    LONG View_py;           // View_p[1], saved while it is zeroed for the XZ distance
    LONG View_ry;           // View_r[1], saved while it is zeroed for the XZ distance
    DOOR_EX* pEx;           // alias of Dworkext
    RCUT* pCut;             // &Dworkext.rcut

    pEx = &Dworkext;
    pRcut = (RCUT*)(G.SaveData.Cut_no * sizeof(RCUT) + (ULONG)G.pRoom->pRcut);
    pParts = G.pEnemy[0]->pSin_parts_ptr;
    pWork = &pParts->Workm;

    pEx->rcut = *pRcut;
    pCut = &Dworkext.rcut;

    Dworkext.dir = (USHORT)ratan2(Dworkext.rcut.View_p[2] - Dworkext.rcut.View_r[2], Dworkext.rcut.View_p[0] - Dworkext.rcut.View_r[0]) & ANGLE_MASK;
    Cdir = *(USHORT*)&G.pEnemy[0]->Cdir_y - 300;
    Dworkext.dir_add = (Dworkext.dir + Cdir) & ANGLE_MASK;
    if ((Dworkext.flg & 0x40) != 0)
    {
        Dworkext.dir_add += ANGLE_360;
    }

    View_py = Dworkext.rcut.View_p[1];
    View_ry = Dworkext.rcut.View_r[1];
    Dworkext.rcut.View_p[1] = 0;
    Dworkext.rcut.View_r[1] = 0;
    Dworkext.cx = Dworkext.rcut.View_r[0];
    Dworkext.cz = Dworkext.rcut.View_r[2];
    Dworkext.dist = SquareRoot0((Dworkext.rcut.View_p[0] - Dworkext.rcut.View_r[0]) * (Dworkext.rcut.View_p[0] - Dworkext.rcut.View_r[0])
                                      + (Dworkext.rcut.View_p[2] - Dworkext.rcut.View_r[2]) * (Dworkext.rcut.View_p[2] - Dworkext.rcut.View_r[2]));
    Dworkext.rcut.View_p[1] = View_py;
    Dworkext.rcut.View_r[1] = View_ry;

    if ((Dworkext.flg & 0x40) != 0)
    {
        Dworkext.dist_step = (Dworkext.dist - 2500) >> 1;
    }
    else
    {
        DIV_S(Dworkext.dist_step, Dworkext.dist - 2500, (LONG)Dworkext.cnt_max);
    }

    pEx->py = pCut->View_p[1];
    pEx->ry = pCut->View_r[1];
    pEx->py_add = pWork->t[1] + 400;
    pEx->py_add -= pCut->View_p[1];
    pEx->ry_add = pWork->t[1] - 200;
    pEx->ry_add -= pCut->View_r[1];
}

VOID Door_ex_Set_View(VOID)
{
    PARTS_W* pParts;        // player's root part
    MATRIX* pWork;          // player's world matrix
    RCUT* pRcut;            // &Dworkext.rcut
    DOOR_EX* pEx;           // alias of Dworkext
    LONG Ang;               // ease angle, -0x400..0x400 over the phase
    LONG Tmp;               // progress through the phase, 0..0x800
    LONG Rate;              // ease value rsin(Ang) + ONE, 0..0x2000
    ULONG Dir;              // camera direction this frame
    LONG Cs;                // cos term easing the distance in a stage hand-over

    pRcut = &Dworkext.rcut;
    pEx = &Dworkext;
    DIV_S(Tmp, (LONG)(Dworkext.cnt_max - Dworkext.cnt) * ANGLE_180, (LONG)Dworkext.cnt_max);
    Ang = Tmp - ANGLE_90;
    pParts = G.pEnemy[0]->pSin_parts_ptr;
    pWork = &pParts->Workm;
    Rate = rsin(Ang) + ONE;

    Dir = Dworkext.dir - ((LONG)(Dworkext.dir_add * Rate) >> 13);
    Dir &= ANGLE_MASK;

    if ((Dworkext.flg & 0x40) != 0)
    {
        if (Dworkext.cnt == 0x50)
        {
            Dworkext.dist_step /= 2;
        }
        Cs = rcos(Ang * 3 + ANGLE_270);
        Dworkext.dist = (Dworkext.dist_step * (Cs + ONE) >> 12) + 2500;
    }
    else
    {
        Dworkext.dist -= Dworkext.dist_step;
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

    if (FOCAL_PIXELS(pRcut->ViewR) > PROJ_DEF)
    {
        pRcut->ViewR -= FOCAL_LEN(1);
    }
    SetGeomScreen(FOCAL_PIXELS(pRcut->ViewR));

    gte_SetRotTransMatrix(&GsWSMATRIX);
}

VOID Door_ex_vcut(VOID)
{
    VCUT* pVcut = &Ex_battle_cam1; // the camera cut being cleared
    SHORT i;                       // camera cut corner index

    for (i = 0; i < 4; i++)
    {
        pVcut->Xz[i][0] = 0;
        pVcut->Xz[i][1] = 0;
    }
    G.Cccut = pVcut;
}

VOID Door_ex_lit(VOID)
{
    LIGHT_CUT_DATA* pLit;   // light data of the current cut
    MATRIX* pHead;          // parts[8] matrix of the player, the light position source
    SHORT i;                // light index
    SHORT j;                // colour channel index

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

VOID Door_ex_next_set(VOID)
{
    G.pSce_aot_on->Next_pos_x = 6132;
    G.pSce_aot_on->Next_pos_y = 0;
    G.pSce_aot_on->Next_pos_z = 28085;
    G.pSce_aot_on->Next_cdir_y = ANGLE_90;
    G.pSce_aot_on->Next_nfloor = 0;
    G.pSce_aot_on->Next_cut = 0;
    G.pSce_aot_on->Next_stage = STAGE_7;
    G.pSce_aot_on->Next_room = 0;
}

VOID Door_ex_snd_load(VOID)
{
    // structure assignment, not memcpy
    *(SND_RAW*)DOOR_SND_HEAD_ADDR = *(SND_RAW*)&((DOOR_EX_FILE*)DOOR_EX_DATA_ADDR)->Snd_head;
    pVh_tbl[SE_BANK_DOOR] = (ULONG*)(DOOR_SND_HEAD_ADDR->Vh_offset + (ULONG)DOOR_SND_HEAD_ADDR);

    // CHAR is unsigned here; the (SCHAR*) casts force signed reads of Vab_id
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
    SsVabTransCompleted(SS_WAIT_COMPLETED);
}

VOID Door_ex_ft4_trans(POLY_FT4* pFt4)
{
    if (Door_ex_mark_state.Dx >= 0)
    {
        Door_ex_mark_state.Dx -= 2;
        Door_ex_mark_state.Dy = Door_ex_mark_state.Dx >> 2;
        FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RED | FADE_MASK_GREEN, 1);
        FadeAdjust(0, 0x400, 255, 255, 255, NULL);
        pFt4->x0 = 54 - Door_ex_mark_state.Dx;
        pFt4->y0 = 48 - Door_ex_mark_state.Dy;
        pFt4->x1 = 265 + Door_ex_mark_state.Dx;
        pFt4->y1 = 48 - Door_ex_mark_state.Dy;
        pFt4->x2 = 54 - Door_ex_mark_state.Dx;
        pFt4->y2 = 87 + Door_ex_mark_state.Dy;
        pFt4->x3 = 265 + Door_ex_mark_state.Dx;
        pFt4->y3 = 87 + Door_ex_mark_state.Dy;
    }
    else
    {
        FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
        FadeAdjust(0, 0x400, 255, 255, 255, NULL);
        *(ULONG*)&pFt4->r0 = 0x2C808080;
    }
    AddPrim(G.pOt0 + OT_DOOR_SPR, pFt4);
}
