/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\CONFIG.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <STRINGS.H>
#include "CONFIG.H"
#include "CD.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "PAD.H"
#include "ROOM.H"
#include "SND.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\MEM_MAP.H"
#include "DEF\PAD_DEF.H"

#define CNF_SE(id) Snd_se_stad((id), NULL)

#include "DEF\SPR_CONFIG.H"

#ifdef LOCALE_JA_JP
ULONG Botan_offset[3] = { 0xFFFFF00F, 0xFFFFF0F0, 0xFFFFFF00 };   // key-config sprite visibility bits, one word per Key_idx
#else
ULONG Botan_offset[3] = { 0xFFFE801F, 0xFFFE83E0, 0xFFFF7800 };   // key-config sprite visibility bits, one word per Key_idx
#endif

// state jump table, indexed by Cnf_r_no
VOID (*Config_tblj[6])(VOID) =
{
    Config_fade_in_wait,
    Config_main,
    Config_fade_out_set,
    Config_fade_out_wait,
    Config_exit,
    Config_lrgb
};

// row jump table, indexed by Cnf_mode_naw
VOID (*Config_padd[6])(VOID) =
{
    Config_padd_opt,
    Config_padd_con,
    Config_padd_vib,
    Config_padd_snd,
    Config_padd_clr,
    Config_padd_res
};

#ifdef LOCALE_JA_JP
#ifdef DISC2
ULONG Cnf_unused_word = 0;   // no code reads this
#else
ULONG Cnf_unused_word = 0x00000F00;   // no code reads this
#endif
#else
#ifdef DISC2
ULONG Cnf_unused_word = 0;   // no code reads this
#else
ULONG Cnf_unused_word = 0xAA867000;   // no code reads this
#endif
#endif

UCHAR Cnf_status = 0;   // screen flags, CNF_STAT_* in CONFIG.H
UCHAR Bak_cut = 0;      // Cut_no saved on entry
UCHAR Cnf_fo_frame = 0; // set on the first Config_fade_out_set frame
UCHAR Cnf_se_chg_x = 0; // volume step, 1 or 10 once a volume key stays held
UCHAR Cnf_se_ctr_c = 0; // volume changes made while left/right is held
UCHAR Cnf_lit = 0;      // index into the TIM file table of Config_lrgb
UCHAR Cnf_cur[3] = {0, 0, 0};   // cursor of rows 0-2; Cnf_cur[3..5] reaches the three bytes below
UCHAR Cnf_cursorx0 = 0;   // row 3 cursor
UCHAR Cnf_cursorx1 = 0;   // row 4 cursor
UCHAR Cnf_cursorx2 = 0;   // row 5 cursor; also Cnf_cdd, the key-config working copy
UCHAR Cnf_mode_naw = 0;   // current option row (0-5)
UCHAR Cnf_cheat_sw = 0;   // counts Square presses while R1 is held
UCHAR Cnf_scrl_old = 0;   // saved Main.Scrl_type
UCHAR Cnf_kido = 0;       // frame counter for the colour pulse
UCHAR Cnf_ecltpad[4] = {0, 0, 0, 0};   // alignment padding
USHORT Cnf_eclt[512] = {0};   // saved VRAM rows 510-511, 256 x 2 pixels
UCHAR Cnf_r_no = 0;       // state index (0-5), dispatched by Config_tblj
UCHAR Cnf_pad_md_sw = PAD_DEVICE_NONE;  // copy of Pad_device_now
UCHAR Cnf_mode_next = 0;  // option row to switch to
ULONG B_rgb = 0;          // pulse colour (RGBC)
VOID* pBak_light = NULL;   // saved pRoom->pLight
UCHAR Cnf_debug = 0;     // load error bits
POLY_FT4 Cnf_Oprim[2][120] = {0};   // double buffer, one 120-primitive list per display buffer
UCHAR Suuji[6] = {0};    // volume digit glyph ids
VOID* pOprim = NULL; // current prim pointer

VOID Config(VOID)
{
    Config_init();
    do
    {
        pOprim = Cnf_Oprim[G.Cbuf_id];
        Config_tblj[Cnf_r_no]();
        Config_move();
        Config_main_trans();
        Task_sleep(1);
    } while (1);
}

VOID Config_main(VOID)
{
    Config_padd_main();
}

VOID Config_fade_in_wait(VOID)
{
    volatile INT Rsv[2];   // 8 bytes of stack padding; never read
    ULONG fade_st;      // result of Fade_status(0); non-zero once the fade has finished

    fade_st = Fade_status(0);
    if (fade_st != 0)
    {
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
        Cnf_r_no = 1;
        Cnf_status &= ~CNF_STAT_ROW_CHANGE;
    }
}

VOID Config_fade_out_set(VOID)
{
    RECT rect;          // screen rectangle passed to Fade_adjust as the fade area

    if ((Cnf_status & CNF_STAT_ROW_CHANGE) != 0)
    {
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0xC00, FADE_MASK_RGB, 1);
        if (Cnf_mode_next != 4 && Cnf_mode_naw != 4 && Cnf_mode_next != 1 && Cnf_mode_naw != 1)
        {
            *(ULONG*)&rect.x = 0x300000;
            *(ULONG*)&rect.w = 0x8F0140;
            Fade_adjust(0, 0, RGB(255, 255, 255), &rect);
        }
        else
        {
            Fade_adjust(0, 0, RGB(255, 255, 255), NULL);
        }
    }
    else
    {
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x1800, FADE_MASK_RGB, 1);
        Fade_adjust(0, 0, RGB(255, 255, 255), NULL);
    }
    if (Cnf_fo_frame != 0)
    {
        Cnf_r_no = 3;
        Cnf_fo_frame = 0;
    }
    else
    {
        Cnf_fo_frame = 1;
    }
}

VOID Config_fade_out_wait(VOID)
{
    RECT rect;          // screen rectangle passed to Fade_adjust as the fade area

    if (Fade_status(0) == 0)
    {
        return;
    }

    CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;

    if ((Cnf_status & CNF_STAT_ROW_CHANGE) != 0)
    {
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0xC00, FADE_MASK_RGB, 1);

        if (Cnf_mode_next == 1 || Cnf_mode_naw == 1 || Cnf_mode_next == 4 || Cnf_mode_naw == 4)
        {
            if (Cnf_mode_next == 4 || Cnf_mode_next == 1)
            {
                // entering row 1 or 4: load that screen's TIM (state 5)
                Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
                Cnf_status |= CNF_STAT_HIDE_BG;
                Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
                if (Cnf_mode_next == 4)
                {
                    Cnf_lit = 1;
                }
                else
                {
                    if (Cnf_pad_md_sw == PAD_DEVICE_ANALOG)
                    {
                        Cnf_lit = 2;
                    }
                    if (Cnf_pad_md_sw == PAD_DEVICE_DIGITAL)
                    {
                        Cnf_lit = 0;
                    }
                }
                Cnf_r_no = 5;
            }
            else
            {
                // leaving row 1 or 4: clear CNF_STAT_HIDE_BG and go to state 0
                Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
                Cnf_r_no = 0;
                Cnf_status &= ~CNF_STAT_HIDE_BG;
            }
            Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), NULL);
        }
        else
        {
            // neither row is 1 or 4: fade back in over the partial area and go to state 0
            *(ULONG*)&rect.x = 0x300000;
            *(ULONG*)&rect.w = 0x8F0140;
            Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), &rect);
            Cnf_r_no = 0;
        }
        Cnf_mode_naw = Cnf_mode_next;
    }
    else
    {
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
        Fade_adjust(0, 0x7FFF, RGB(0, 0, 0), NULL);
        Cnf_r_no = 4;
    }
}

VOID Config_init(VOID)
{
    RECT rect0;         // VRAM destination rectangle for the CONFIG TIM pixel data
    RECT rect1;         // VRAM rows 510-511: saved to Cnf_eclt, then reused to upload two CLUT rows
    TIM_IMAGE tim_image; // parsed header of the loaded CONFIG TIM
    TIM_IMAGE* ptim;    // Cd_read result, then the ReadTIM result
    UCHAR cbuf_save;    // G.Cbuf_id saved while both draw buffers are cleared

    Cnf_debug = 0;
    Task_suspend(0);
    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));

    cbuf_save = G.Cbuf_id;
    G.Cbuf_id = 0;
    Fade_adjust(0, 0x7FFF, RGB(0, 0, 0), NULL);
    G.Cbuf_id = 1;
    Fade_adjust(0, 0x7FFF, RGB(0, 0, 0), NULL);

    G.Cbuf_id = cbuf_save;
    Cnf_scrl_old = Main.Scrl_type;
    Main.Scrl_type = 0;

    Pad_rep_set(PAD_L1 | PAD_R1 | PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, PAD_REP_TIME(12, 4));
    SetGeomScreen(0xD0);
    SetGeomOffset(0, 0);
    Main.Vloop = 0;
    pBak_light = G.pRoom->pLight;
    Cnf_r_no = 0;
    Cnf_kido = 0;
    B_rgb = 0x2C808080;
    Cnf_status = 0;
    Cnf_lit = 0;
    Cnf_cdd = 0;
    Bak_cut = (UCHAR)G.SaveData.Cut_no;

#ifdef LOCALE_JA_JP
    if ((G.Sound_mode & SOUND_MODE_PAD_VIB) != 0)
    {
        Cnf_status = CNF_STAT_PAD_VIB;
    }
    if ((G.SaveData.Weapon_mugen & MUGEN_MANUAL_AIM) != 0)
    {
        Cnf_status |= CNF_STAT_MANUAL_AIM;
    }
    if ((G.SaveData.Weapon_mugen & MUGEN_CHEAT) != 0)
    {
        Cnf_status |= CNF_STAT_CHEAT;
    }
#else
    if ((G.Sound_mode & SOUND_MODE_CHEAT) != 0)
    {
        Cnf_status = CNF_STAT_CHEAT;
    }
#endif

    Cnf_mode_next = 0;
    Cnf_mode_naw = 0;
    Cnf_cur[0] = 0;
    Cnf_cur[1] = 0;
    Cnf_cur[2] = 0;
    Cnf_cursorx0 = 0;
    Cnf_cursorx1 = 0;
    Cnf_fo_frame = 0;
    Cnf_cheat_sw = 0;
    Cnf_se_chg_x = 0;

    *(ULONG*)&rect1.x = 0x1FE0000;
    *(ULONG*)&rect1.w = 0x20100;
    StoreImage(&rect1, (ULONG*)Cnf_eclt);
    DrawSync(0);

    ptim = (TIM_IMAGE*)Cd_read(CONFIG_TIM, CNF_TIM_BUF, 1, (UCHAR*)"CONFIG_TIM_LD");
    if ((LONG)ptim == -1)
    {
        Cnf_debug |= 1;
    }

    if (OpenTIM(CNF_TIM_BUF) != 0)
    {
        Cnf_debug |= 2;
    }

    ptim = ReadTIM(&tim_image);
    if (ptim == NULL)
    {
        Cnf_debug |= 4;
    }

    *(ULONG*)&rect0.x = 0x1000380;
    *(ULONG*)&rect0.w = 0x1000080;
    LoadImage(&rect0, ptim->paddr);
    DrawSync(0);

    rect1.h = 1;
    LoadImage(&rect1, ptim->caddr);
    DrawSync(0);

    rect1.y++;
    LoadImage(&rect1, CNF_PAL_BUF);
    DrawSync(0);

    while (Pad_device_now == PAD_DEVICE_NONE)
    {
        Task_sleep(1);
    }

    Cnf_pad_md_sw = Pad_device_now;
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x1800, FADE_MASK_RGB, 1);
}

VOID Config_exit(VOID)
{
    ULONG ret;          // Cd_read result, tested against 0xFFFFFFFF, which Cd_read never returns
    RECT rect0;         // VRAM destination rectangle for the restored CORE01 TIM and palette
    TIM_IMAGE tim_image;   // unused; reserves stack space

    ret = Cd_read(CORE01_TIM, CNF_TIM_BUF, 1, (UCHAR*)"CORE01_TIM_LD");
    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));

    if (ret == 0xFFFFFFFF)
    {
        Cnf_debug |= 1;
    }

    *(ULONG*)&rect0.x = 0x1000380;
    *(ULONG*)&rect0.w = 0x1000080;
    LoadImage(&rect0, CNF_TIM_BUF);
    DrawSync(0);

    *(ULONG*)&rect0.x = 0x1FE0000;
    *(ULONG*)&rect0.w = 0x20100;
    LoadImage(&rect0, (ULONG*)Cnf_eclt);
    DrawSync(0);

    Main.Scrl_type = Cnf_scrl_old;

    if ((Cnf_status & CNF_STAT_SOFT_RESET) != 0)
    {
        G.System_flg |= SYS_RESET;
    }

    // G.Sound_mode is stored after each of the two tests
    if ((G.SaveData.Weapon_mugen & MUGEN_MANUAL_AIM) != 0)
    {
        G.Sound_mode |= SOUND_MODE_MANUAL_AIM;
    }
    else
    {
        G.Sound_mode &= ~SOUND_MODE_MANUAL_AIM;
    }

    if ((G.SaveData.Weapon_mugen & MUGEN_CHEAT) != 0)
    {
        G.Sound_mode |= SOUND_MODE_CHEAT;
    }
    else
    {
        G.Sound_mode &= ~SOUND_MODE_CHEAT;
    }

    if ((G.System_flg & SYS_CONFIG) == 0)
    {
        G.pRoom->pLight = pBak_light;
        G.SaveData.Cut_no = Bak_cut;
        G.Next_cut_no = Bak_cut;
        Main.Vloop = 2;
        SetGeomOffset(0xA0, 0x78);
        SetGeomScreen((UINT)(G.pRoom->pRcut[G.SaveData.Cut_no].ViewR >> 7));
        Main.Bg_chg_flg = 2;
        Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    }

    Task_signal(0);
    Task_exit();
}

VOID Config_padd_main(VOID)
{
    if ((Cnf_status & (CNF_STAT_LEAVING | CNF_STAT_ROW_CHANGE)) == 0)
    {
        if ((G.Padd1_trg & PAD_SELECT) != 0)
        {
            CNF_SE(SOUND_CORE_CANCEL);
            Cnf_r_no = 2;
        }
        else
        {
            Config_padd[Cnf_mode_naw]();
        }
    }
}

VOID Config_padd_opt(VOID)
{
    MODE* pSt1;     // selected sub-screen's row entry in Cnf_st (for its Moji_tbl_top)

    if ((G.Key_trg & KEY_CANCEL) != 0)
    {
        Cnf_r_no = 2;
        Cnf_status |= CNF_STAT_LEAVING;
        CNF_SE(SOUND_CORE_CANCEL);
    }
    else if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        if (Cnf_cur[Cnf_mode_naw] == 5)
        {
            Cnf_r_no = 2;
            Cnf_status |= CNF_STAT_LEAVING;
            CNF_SE(SOUND_CORE_CANCEL);
        }
        else
        {
            Cnf_r_no = 2;
            Cnf_status |= CNF_STAT_ROW_CHANGE;
            CNF_SE(SOUND_CORE_CONFIRM);
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Cnf_mode_next = Cnf_cur[Cnf_mode_naw] + 1;
            switch (Cnf_mode_next)
            {
            case 0:
            default:
                return;

            case 1:
                // key configuration sub-screen
                if ((G.SaveData.Weapon_mugen & MUGEN_MANUAL_AIM) != 0)
                {
                    Cnf_status |= CNF_STAT_MANUAL_AIM;
                }
                else
                {
                    Cnf_status &= ~CNF_STAT_MANUAL_AIM;
                }
                pSt1 = &Cnf_st[1];
                Cnf_cdd = Cnf_cur[1] = G.SaveData.Key_idx;   // one chained assignment of Cnf_cursorx2 and Cnf_cur[1], not two
                Cnf_work[pSt1->Moji_tbl_top + 0].Be_flg = 0;
                Cnf_work[pSt1->Moji_tbl_top + 1].Be_flg = 0;
                Cnf_work[pSt1->Moji_tbl_top + 2].Be_flg = 0;
                Cnf_work[pSt1->Moji_tbl_top + Cnf_cdd].Be_flg = 5;
                while (Pad_device_now == PAD_DEVICE_NONE)
                {
                    Task_sleep(1);
                }
                Cnf_pad_md_sw = Pad_device_now;
                return;

            case 2:
                // vibration sub-screen: SOUND_MODE_PAD_VIB puts the cursor on 1
                if ((G.Sound_mode & SOUND_MODE_PAD_VIB) != 0)
                {
                    CNF_GET_SPR(2, 0).Be_flg = 5;
                    CNF_GET_SPR(2, 1).Be_flg = 1;
                    Cnf_cur[Cnf_mode_next] = 1;
                    Cnf_status |= CNF_STAT_PAD_VIB;
                }
                else
                {
                    CNF_GET_SPR(2, 0).Be_flg = 1;
                    CNF_GET_SPR(2, 1).Be_flg = 5;
                    Cnf_cur[Cnf_mode_next] = 0;
                    Cnf_status &= ~CNF_STAT_PAD_VIB;
                }
                return;

            case 3:
                // volume sub-screen: show both volume values
                Cnf_se_chg_x = 1;
                Cnf_se_ctr_c = 0;
                Config_suuji(0, Volume_Bgm, Cnf_mode_next);
                Config_suuji(3, Volume_Se, Cnf_mode_next);
                if ((G.Sound_mode & SOUND_MODE_MONO) != 0)
                {
                    Cnf_cur[Cnf_mode_next] = 4;
                    return;
                }
                // stereo selected (SOUND_MODE_MONO clear): falls through to the cursor reset of cases 4 and 5
            case 4:
            case 5:
                Cnf_cur[Cnf_mode_next] = 0;
                return;
            }
        }
    }
    else
    {
        // cursor move (up / down) on the option list
        if ((G.System_flg & SYS_PAD_REPEAT) == 0)
        {
            return;
        }
        if ((G.Padd1 & PAD_UP) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
            Cnf_cur[Cnf_mode_naw]--;
            if (Cnf_cur[Cnf_mode_naw] == 0xFF)
            {
                Cnf_cur[Cnf_mode_naw] = 0;
            }
            else
            {
                CNF_SE(SOUND_CORE_CURSOR);
            }
        }
        if ((G.Padd1 & PAD_DOWN) == 0)
        {
            return;
        }
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
        Cnf_cur[Cnf_mode_naw]++;
        if (Cnf_cur[Cnf_mode_naw] == 6)
        {
            Cnf_cur[Cnf_mode_naw] = 5;
            return;
        }
        CNF_SE(SOUND_CORE_CURSOR);
    }
}

VOID Config_padd_con(VOID)
{
    if ((G.System_flg & SYS_IN_GAME) != 0)
    {
        // with R1 held, Square as the only new press counts up; the tenth toggles the cheat state
        if ((G.Padd & PAD_R1) != 0 && G.Padd_trg == PAD_SQUARE)
        {
            Cnf_cheat_sw++;
            if (Cnf_cheat_sw < 10)
            {
                return;
            }
            if ((Cnf_status & CNF_STAT_CHEAT) != 0)
            {
                Cnf_status &= ~CNF_STAT_CHEAT;
                G.SaveData.Weapon_mugen &= ~MUGEN_CHEAT;
            }
            else
            {
                Cnf_status |= CNF_STAT_CHEAT;
                G.SaveData.Weapon_mugen |= MUGEN_CHEAT;
                CNF_SE(SOUND_CORE_CONFIRM);
            }
            Cnf_cheat_sw = 0;
            return;
        }
        if ((G.Padd & PAD_R1) == 0 || G.Padd_trg != 0)
        {
            Cnf_cheat_sw = 0;
        }
    }

#ifdef LOCALE_JA_JP
    // Start toggles the AUTO/MANUAL aim choice (CNF_STAT_MANUAL_AIM), stored on confirm
    if (((G.System_flg & SYS_ALT_DATA_SET) == 0) && ((G.Padd1_trg & PAD_START) != 0))
    {
        CNF_SE(SOUND_CORE_CONFIRM);
        if ((Cnf_status & CNF_STAT_MANUAL_AIM) == 0)
        {
            Cnf_status |= CNF_STAT_MANUAL_AIM;
        }
        else
        {
            Cnf_status &= ~CNF_STAT_MANUAL_AIM;
        }
    }
#endif

    // a change to a different connected pad mode reopens the key-config screen (a disconnect is ignored);
    // an unchanged, connected pad mode is stored back
    if (Cnf_pad_md_sw == Pad_device_now)
    {
        if (Pad_device_now != PAD_DEVICE_NONE)
        {
            Cnf_pad_md_sw = Pad_device_now;
        }
    }
    else if (Pad_device_now != PAD_DEVICE_NONE)
    {
        Cnf_r_no = 2;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        CNF_SE(SOUND_CORE_CONFIRM);
        B_rgb = 0x2C808080;
        Cnf_kido = 0;
        Cnf_mode_next = 1;
        Cnf_pad_md_sw = Pad_device_now;
        return;
    }

    if ((G.Key_trg & KEY_CANCEL) != 0)
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        CNF_SE(SOUND_CORE_CANCEL);
        return;
    }

    if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
#ifdef LOCALE_JA_JP
        // accept: store the key-config index; MUGEN_MANUAL_AIM takes the aim choice. the sound
        // played is the cancel one
        if ((Cnf_status & CNF_STAT_MANUAL_AIM) != 0)
        {
            G.SaveData.Weapon_mugen |= MUGEN_MANUAL_AIM;
        }
        else
        {
            G.SaveData.Weapon_mugen &= ~MUGEN_MANUAL_AIM;
        }
#else
        // accept: store the key-config index; MUGEN_MANUAL_AIM is cleared for index 2 and set
        // otherwise. the sound played is the cancel one
        if (Cnf_cdd == 2)
        {
            G.SaveData.Weapon_mugen &= ~MUGEN_MANUAL_AIM;
        }
        else
        {
            G.SaveData.Weapon_mugen |= MUGEN_MANUAL_AIM;
        }
#endif
        Cnf_r_no = 2;
        B_rgb = 0x2C808080;
        Cnf_kido = 0;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        G.SaveData.Key_idx = Cnf_cdd;
        Main.Key_idx = Cnf_cdd;
        CNF_SE(SOUND_CORE_CANCEL);
        return;
    }

    if ((G.System_flg & SYS_PAD_REPEAT) != 0)
    {
        if ((G.Padd1 & PAD_UP) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == 3)
            {
                CNF_SE(SOUND_CORE_CURSOR);
            }
            CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 1).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 3).Be_flg = 5;
            Cnf_cur[Cnf_mode_naw] = Cnf_cdd;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
        }
        if ((G.Padd1 & PAD_DOWN) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] != 3)
            {
                CNF_SE(SOUND_CORE_CURSOR);
            }
            CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 1).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cdd).Be_flg = 5;
            Cnf_cur[Cnf_mode_naw] = 3;
            CNF_GET_SPR(Cnf_mode_naw, 3).Be_flg = 5;
        }
        if (((G.Padd1 & PAD_LEFT) != 0) && (Cnf_cur[Cnf_mode_naw] != 3))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_SE(SOUND_CORE_CURSOR);
            Cnf_cdd--;
            if (Cnf_cdd == 0xFF)
            {
                Cnf_cdd = 2;
            }
            Cnf_cur[Cnf_mode_naw] = Cnf_cdd;
            CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 1).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
        }
        if (((G.Padd1 & PAD_RIGHT) != 0) && (Cnf_cur[Cnf_mode_naw] != 3))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_SE(SOUND_CORE_CURSOR);
            Cnf_cdd++;
            if (Cnf_cdd == 3)
            {
                Cnf_cdd = 0;
            }
            Cnf_cur[Cnf_mode_naw] = Cnf_cdd;
            CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 1).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 0;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
        }
    }

    // arrow sprites: 4/6 replace 5/7 while Left/Right is held and the cursor is not on entry 3
    CNF_GET_SPR(Cnf_mode_naw, 4).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 5).Be_flg = 1;
    CNF_GET_SPR(Cnf_mode_naw, 6).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 7).Be_flg = 1;
    if (((G.Padd1 & PAD_LEFT) != 0) && (Cnf_cur[Cnf_mode_naw] != 3))
    {
        CNF_GET_SPR(Cnf_mode_naw, 4).Be_flg = 1;
        CNF_GET_SPR(Cnf_mode_naw, 5).Be_flg = 0;
    }
    if (((G.Padd1 & PAD_RIGHT) != 0) && (Cnf_cur[Cnf_mode_naw] != 3))
    {
        CNF_GET_SPR(Cnf_mode_naw, 6).Be_flg = 1;
        CNF_GET_SPR(Cnf_mode_naw, 7).Be_flg = 0;
    }
}

VOID Config_padd_vib(VOID)
{
    if ((G.Key_trg & KEY_CANCEL) != 0)
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        CNF_SE(SOUND_CORE_CANCEL);
    }
    else if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        if ((Cnf_status & CNF_STAT_PAD_VIB) != 0)
        {
            G.Sound_mode |= SOUND_MODE_PAD_VIB;
        }
        else
        {
            Pad_vib_set0(0xF, 0);
            Pad_vib_set1(0xF, 0xFF, 0);
            G.Sound_mode &= ~SOUND_MODE_PAD_VIB;
        }
        CNF_SE(SOUND_CORE_CONFIRM);
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
    }
    else if ((G.System_flg & SYS_PAD_REPEAT) != 0)
    {
        if ((G.Padd1 & PAD_UP) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == 2)
            {
                CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 0)
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                if ((Cnf_status & CNF_STAT_PAD_VIB) != 0)
                {
                    Cnf_cur[Cnf_mode_naw] = 1;
                }
                else
                {
                    Cnf_cur[Cnf_mode_naw] = 0;
                }
            }
        }
        if ((G.Padd1 & PAD_DOWN) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
            if (Cnf_cur[Cnf_mode_naw] != 2)
            {
                CNF_SE(SOUND_CORE_CURSOR);
            }
            Cnf_cur[Cnf_mode_naw] = 2;
        }
        if (Cnf_cur[Cnf_mode_naw] != 2)
        {
            if ((G.Padd1 & PAD_RIGHT) != 0)
            {
                B_rgb = 0x2C808080;
                Cnf_kido = 0;
                CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 1)
                {
                    Cnf_status |= CNF_STAT_PAD_VIB;
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 1;
            }
            if ((G.Padd1 & PAD_LEFT) != 0)
            {
                Cnf_kido = 0;
                B_rgb = 0x2C808080;
                CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 0)
                {
                    Cnf_status &= ~CNF_STAT_PAD_VIB;
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 0;
            }
        }
    }
}

VOID Config_padd_snd(VOID)
{
    UCHAR cur_now;      // current cursor row of the active menu
    ULONG mode;         // working copy of G.Sound_mode while SOUND_MODE_MONO is cleared or set

    Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
    Config_suuji(3, Volume_Se, Cnf_mode_naw);

    // the cancel key, or the confirm key on the exit entry
    if ((G.Key_trg & KEY_CANCEL) != 0 || ((G.Key_trg & KEY_CONFIRM) != 0 && Cnf_cur[Cnf_mode_naw] == 3))
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        CNF_SE(SOUND_CORE_CANCEL);
        return;
    }
    if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        return;
    }

    if ((G.Padd1 & (PAD_LEFT | PAD_RIGHT)) != 0)
    {
        if (Cnf_se_ctr_c > 9)
        {
            Cnf_se_ctr_c--;
            Cnf_se_chg_x = 10;
        }
    }
    else
    {
        Cnf_se_chg_x = 1;
        Cnf_se_ctr_c = 0;
    }

    if ((G.System_flg & SYS_PAD_REPEAT) != 0)
    {
        if ((G.Padd1 & PAD_UP) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
            if (Cnf_cur[Cnf_mode_naw] < 4)
            {
                Cnf_cur[Cnf_mode_naw]--;
                if (Cnf_cur[Cnf_mode_naw] == 0xFF)
                {
                    Cnf_cur[Cnf_mode_naw] = 0;
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
            }
        }

        if ((G.Padd1 & PAD_DOWN) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            cur_now = Cnf_cur[Cnf_mode_naw];
            if (cur_now == 0 || cur_now == 4)
            {
                CNF_GET_SPR(Cnf_mode_naw, cur_now).Be_flg = 1;
            }
            else
            {
                CNF_GET_SPR(Cnf_mode_naw, cur_now).Be_flg = 5;
            }
            if (Cnf_cur[Cnf_mode_naw] < 4)
            {
                Cnf_cur[Cnf_mode_naw]++;
                if (Cnf_cur[Cnf_mode_naw] == 4)
                {
                    Cnf_cur[Cnf_mode_naw] = 3;   // exit entry: no sound
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
            }
            else
            {
                Cnf_cur[Cnf_mode_naw] = 1;
                CNF_SE(SOUND_CORE_CURSOR);
            }
        }

        if ((G.Padd1 & PAD_LEFT) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            cur_now = Cnf_cur[Cnf_mode_naw];
            switch (cur_now)
            {
            case 0:
                CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 5;
                Cnf_cur[Cnf_mode_naw] = 0;
                mode = G.Sound_mode;
                mode &= (UCHAR)~SOUND_MODE_MONO;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                CNF_SE(SOUND_CORE_CURSOR);
                break;
            case 1:
                Cnf_se_ctr_c++;
                Volume_Bgm -= Cnf_se_chg_x;
                if (Volume_Bgm >= 0x65)
                {
                    Volume_Bgm = 0;
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
                CNF_GET_SPR(Cnf_mode_naw, 7).Be_flg = 1;
                // Seq_no is a sign-extended byte, so a closed slot passes -1.
                // The volume is a signed INT division by 100.
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, (SHORT)((Seq_ctr[0].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[0].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, (SHORT)((Seq_ctr[1].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[1].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, (SHORT)((Seq_ctr[2].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[2].Vol.right * Volume_Bgm) / 100));
                break;
            case 2:
                Cnf_se_ctr_c++;
                Volume_Se -= Cnf_se_chg_x;
                if (Volume_Se >= 0x65)
                {
                    Volume_Se = 0;
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Config_suuji(3, Volume_Se, Cnf_mode_naw);
                CNF_GET_SPR(Cnf_mode_naw, 0xB).Be_flg = 1;
                break;
            case 4:
                CNF_GET_SPR(Cnf_mode_naw, 4).Be_flg = 5;
                Cnf_cur[Cnf_mode_naw] = 0;
                mode = G.Sound_mode;
                mode &= (UCHAR)~SOUND_MODE_MONO;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                CNF_SE(SOUND_CORE_CURSOR);
                break;
            }
        }

        if ((G.Padd1 & PAD_RIGHT) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            cur_now = Cnf_cur[Cnf_mode_naw];
            switch (cur_now)
            {
            case 0:
                CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 5;
                Cnf_cur[Cnf_mode_naw] = 4;
                mode = G.Sound_mode;
                mode |= SOUND_MODE_MONO;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                CNF_SE(SOUND_CORE_CURSOR);
                break;
            case 1:
                Cnf_se_ctr_c++;
                Volume_Bgm += Cnf_se_chg_x;
                if (Volume_Bgm >= 0x65)
                {
                    Volume_Bgm = 100;
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
                CNF_GET_SPR(Cnf_mode_naw, 9).Be_flg = 1;
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, (SHORT)((Seq_ctr[0].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[0].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, (SHORT)((Seq_ctr[1].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[1].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, (SHORT)((Seq_ctr[2].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[2].Vol.right * Volume_Bgm) / 100));
                break;
            case 2:
                Cnf_se_ctr_c++;
                Volume_Se += Cnf_se_chg_x;
                if (Volume_Se >= 0x65)
                {
                    Volume_Se = 100;
                }
                else
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Config_suuji(3, Volume_Se, Cnf_mode_naw);
                CNF_GET_SPR(Cnf_mode_naw, 0xD).Be_flg = 1;
                break;
            case 4:
                CNF_GET_SPR(Cnf_mode_naw, 4).Be_flg = 5;
                Cnf_cur[Cnf_mode_naw] = 0;
                mode = G.Sound_mode;
                mode |= SOUND_MODE_MONO;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                CNF_SE(SOUND_CORE_CURSOR);
                break;
            }
        }
    }

    // arrow sprites: reset all, then light the held direction on the BGM or SE entry
    // (this overwrites the sprite flags set in the Left/Right cases above)
    CNF_GET_SPR(Cnf_mode_naw, 7).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 8).Be_flg = 1;
    CNF_GET_SPR(Cnf_mode_naw, 9).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 0xA).Be_flg = 1;
    CNF_GET_SPR(Cnf_mode_naw, 0xB).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 0xC).Be_flg = 1;
    CNF_GET_SPR(Cnf_mode_naw, 0xD).Be_flg = 0;
    CNF_GET_SPR(Cnf_mode_naw, 0xE).Be_flg = 1;
    if ((G.Padd1 & PAD_LEFT) != 0)
    {
        if (Cnf_cur[Cnf_mode_naw] == 1)
        {
            CNF_GET_SPR(Cnf_mode_naw, 7).Be_flg = 1;
            CNF_GET_SPR(Cnf_mode_naw, 8).Be_flg = 0;
        }
        if (Cnf_cur[Cnf_mode_naw] == 2)
        {
            CNF_GET_SPR(Cnf_mode_naw, 0xB).Be_flg = 1;
            CNF_GET_SPR(Cnf_mode_naw, 0xC).Be_flg = 0;
        }
    }
    if ((G.Padd1 & PAD_RIGHT) != 0)
    {
        if (Cnf_cur[Cnf_mode_naw] == 1)
        {
            CNF_GET_SPR(Cnf_mode_naw, 9).Be_flg = 1;
            CNF_GET_SPR(Cnf_mode_naw, 0xA).Be_flg = 0;
        }
        if (Cnf_cur[Cnf_mode_naw] == 2)
        {
            CNF_GET_SPR(Cnf_mode_naw, 0xD).Be_flg = 1;
            CNF_GET_SPR(Cnf_mode_naw, 0xE).Be_flg = 0;
        }
    }
}

VOID Config_padd_clr(VOID)
{
    if ((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) != 0)
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        Main.Scrl_type = Main.Scrl_type;   // reloaded and stored back unchanged
        if ((G.Key_trg & KEY_CONFIRM) != 0)
        {
            CNF_SE(SOUND_CORE_CONFIRM);
        }
        else
        {
            CNF_SE(SOUND_CORE_CANCEL);
        }
    }
}

VOID Config_padd_res(VOID)
{
    if ((G.Key_trg & KEY_CANCEL) != 0)
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        CNF_SE(SOUND_CORE_CANCEL);
    }
    else if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        CNF_SE(SOUND_CORE_CONFIRM);
        if (Cnf_cur[Cnf_mode_naw] == 1)
        {
            Cnf_r_no = 2;
            Cnf_status |= CNF_STAT_SOFT_RESET;
        }
        else
        {
            Cnf_r_no = 2;
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Cnf_mode_next = 0;
            Cnf_status |= CNF_STAT_ROW_CHANGE;
        }
    }
    else if ((G.System_flg & SYS_PAD_REPEAT) != 0)
    {
        if ((G.Padd1 & PAD_UP) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == 2)
            {
                CNF_GET_SPR(Cnf_mode_naw, 2).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 0)
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 0;
            }
        }
        if ((G.Padd1 & PAD_DOWN) != 0)
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
            if (Cnf_cur[Cnf_mode_naw] != 2)
            {
                CNF_SE(SOUND_CORE_CURSOR);
            }
            Cnf_cur[Cnf_mode_naw] = 2;
        }
        if (Cnf_cur[Cnf_mode_naw] != 2)
        {
            if ((G.Padd1 & PAD_LEFT) != 0)
            {
                B_rgb = 0x2C808080;
                Cnf_kido = 0;
                CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 1)
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 1;
            }
            if ((G.Padd1 & PAD_RIGHT) != 0)
            {
                Cnf_kido = 0;
                B_rgb = 0x2C808080;
                CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;
                if (Cnf_cur[Cnf_mode_naw] != 0)
                {
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 0;
            }
        }
    }
}

VOID Config_move(VOID)
{
    UINT r0;        // key-config bit index into Botan_offset[Cnf_cdd], runs 16 down to 0
    UINT base1;     // Cnf_work index of the first of those 17 sprites

    switch (Cnf_mode_naw)
    {
    case 0:
        Cnf_work[6].Be_flg = 0x40;
        Cnf_work[7].Be_flg = 0x40;
        Cnf_work[8].Be_flg = 0x40;
        Cnf_work[9].Be_flg = 0x40;
        Cnf_work[10].Be_flg = 0x40;
        Cnf_work[11].Be_flg = 0x40;
        Cnf_work[12].Be_flg = 0x40;
        Cnf_work[G.SaveData.Key_idx + 6].Be_flg = 0x41;
        Cnf_work[(G.Sound_mode & SOUND_MODE_MONO) + 9].Be_flg = 0x41;
        Cnf_work[(G.Sound_mode >> SOUND_MODE_VIB_FLG) + 0xB].Be_flg = 0x41;
        break;
    case 1:
        base1 = Cnf_st[1].Moji_tbl_top + 8;
#ifdef LOCALE_JA_JP
        r0 = 0xC;
#else
        r0 = 0x11;
#endif
        do
        {
            r0--;
            Cnf_work[base1 + r0].Be_flg = 0;
            Cnf_work[base1 + r0].Be_flg =
                (UCHAR)((Botan_offset[Cnf_cdd] >> r0) & 1);
        } while (r0 != 0);
#ifdef LOCALE_JA_JP
        if (((G.System_flg & SYS_ALT_DATA_SET) != 0) || ((Cnf_status & CNF_STAT_MANUAL_AIM) != 0))
        {
            Cnf_work[CNF_SPR_AIM_MANUAL].Be_flg = 1;
            Cnf_work[CNF_SPR_AIM_AUTO].Be_flg = 0;
        }
        else
        {
            Cnf_work[CNF_SPR_AIM_MANUAL].Be_flg = 0;
            Cnf_work[CNF_SPR_AIM_AUTO].Be_flg = 1;
        }
#endif
        break;
    case 2:
        if ((Cnf_status & CNF_STAT_PAD_VIB) != 0)
        {
            CNF_GET_SPR(2, 1).Be_flg = 5;
            CNF_GET_SPR(Cnf_mode_naw, 1).Be_flg = 1;
        }
        else
        {
            CNF_GET_SPR(2, 0).Be_flg = 5;
            CNF_GET_SPR(Cnf_mode_naw, 0).Be_flg = 1;
        }
        break;
    case 3:
        if (Cnf_cursorx0 == 0)
        {
            if ((G.Sound_mode & SOUND_MODE_MONO) != 0)
            {
                Cnf_cursorx0 = 4;
            }
            else
            {
                Cnf_cursorx0 = 0;
            }
        }
        Config_suuji_trans();
        break;
    }
}

VOID Config_main_trans(VOID)
{
    UINT row;           // sprite's row id, read via pb[-5]
    UINT cnt;           // count of sequence ends passed while scanning Mojiretu
    UINT glyph;         // glyph-sequence index to stop at, from pb[-3]
    UCHAR otz;          // ordering-table (depth) layer for this sprite, from pb[-4]
    UCHAR u1;           // right texel coord of the current glyph
    UCHAR v2;           // bottom texel coord of the current glyph
    USHORT flg;         // CLUT id to draw with; 0 means skip drawing this sprite
    ULONG rgb;          // primitive colour (RGBC)
    SHORT px;           // draw x of the current glyph, advanced by each glyph's width
    SHORT py;           // draw y of the first glyph
    SHORT x1;           // bottom-right screen x of the current glyph quad
    SHORT y2;           // bottom-right screen y of the current glyph quad
    P_XY* uv;           // Cnf_char entry of the current glyph
    UCHAR* pChars;      // cursor into the Mojiretu glyph-id stream
    CNF_SPR* pc;        // walking pointer over Cnf_work[]
    SHORT* ps;          // aliases pc's row/otz/glyph/x/y fields, see comment below
    UCHAR* pb;          // byte view of ps, used to reach the fields before it
    POLY_FT4* pPoly;    // next free primitive slot (from pOprim)

    pc = Cnf_work;
    if ((Cnf_kido & 0x20) != 0)
    {
        B_rgb += 0x20202;
    }
    else
    {
        B_rgb -= 0x20202;
    }
    Cnf_kido++;

    do
    {
        ps = &pc->Ofs_y;   // the row, otz, glyph, x and y fields are addressed through one pointer at the y field
        pb = (UCHAR*)ps;
        if ((pc->Be_flg & 1) != 0)
        {
            row = pb[-5];
            flg = 0;
            if (row == Cnf_mode_naw)
            {
                Cnf_work[Cnf_st[row].Moji_tbl_top + Cnf_cur[row]].Be_flg |= 0x22;
                rgb = 0x2C808080;
                if ((pc->Be_flg & 4) != 0)
                {
                    rgb = 0x2EA07070;
                }
                if (((G.System_flg & SYS_ALT_DATA_SET) != 0) && (pc == &Cnf_work[CNF_SPR_AIM_MANUAL]))
                {
                    rgb = 0x2C505050;
                }
                if ((Cnf_status & CNF_STAT_CHEAT) != 0)
                {
                    if (pc == &Cnf_work[CNF_SPR_AIM_MANUAL])
                    {
                        rgb = 0x2C0000A0;
                    }
                    if (pc == &Cnf_work[CNF_SPR_AIM_AUTO])
                    {
                        rgb = 0x2C0000A0;
                    }
                }
                if ((pc->Be_flg & 0x20) != 0)
                {
                    rgb = B_rgb;
                }
                if ((pc->Be_flg & 0x40) != 0)
                {
                    rgb = 0x2EFF5858;
                }
                flg = ((Cnf_status & CNF_STAT_HIDE_ROW) == 0) ? 0x7F80 : 0;
            }
            else
            {
                if (row > 5)
                {
                    rgb = 0x2C606060;
                    flg = 0x7FC0;
                    if (G.Cbuf_id != 0)
                    {
                        // scrolling rows (7 moves right, 8 left, with wrap), stepped only when Cbuf_id is nonzero
                        if (row == 7)
                        {
                            ps[-1]++;
                            if (ps[-1] > 0x168)
                            {
                                ps[-1] = -0x77;
                            }
                        }
                        if (pb[-5] == 8)
                        {
                            ps[-1]--;
                            if (ps[-1] < -0x78)
                            {
                                ps[-1] = 0x167;
                            }
                        }
                    }
                }
                if ((Cnf_status & CNF_STAT_HIDE_BG) != 0)
                {
                    flg = 0;
                }
            }

            if (flg != 0)
            {
                pChars = Mojiretu;
                cnt = 0;
                if (pb[-3] != 0)
                {
                    glyph = pb[-3];
                    do
                    {
                        if (*pChars == 0xFF)
                        {
                            cnt++;
                        }
                        pChars++;
                    } while (glyph != cnt);
                }
                px = ps[-1];
                otz = pb[-4];
                py = ps[0];
                while (*pChars != 0xFF)
                {
                    pPoly = (POLY_FT4*)pOprim;
                    uv = &Cnf_char[*pChars];
#if defined(LOCALE_IT_IT)
                    // glyph 0x49 (the accented I) is drawn 3 dots higher
                    if (*pChars == 0x49)
                    {
                        py -= 3;
                    }
#elif defined(LOCALE_ES_ES)
                    // glyphs 0x48 and 0x49 (the accented U and I) are drawn 3 dots higher
                    if (*pChars == 0x48 || *pChars == 0x49)
                    {
                        py -= 3;
                    }
#endif
                    u1 = uv->Hot_x + uv->W;
                    v2 = uv->Hot_y + uv->H;
                    x1 = px + (USHORT)uv->W;
                    y2 = py + (USHORT)uv->H;
                    SetPolyFT4(pPoly);
                    *(ULONG*)&pPoly->r0 = rgb;
                    pPoly->x0 = px;
                    pPoly->y0 = py;
                    pPoly->u0 = uv->Hot_x;
                    pPoly->v0 = uv->Hot_y;
                    pPoly->clut = flg;
                    pPoly->x1 = x1;
                    pPoly->y1 = py;
                    pPoly->u1 = u1;
                    pPoly->v1 = uv->Hot_y;
                    pPoly->tpage = 0x9E;
                    pPoly->x2 = px;
                    pPoly->y2 = y2;
                    pPoly->u2 = uv->Hot_x;
                    pPoly->v2 = v2;
                    pPoly->x3 = x1;
                    pPoly->y3 = y2;
                    pPoly->u3 = u1;
                    pPoly->v3 = v2;
                    AddPrim(G.pOt1 + otz, pPoly);
#if defined(LOCALE_IT_IT)
                    if (*pChars == 0x49)
                    {
                        py += 3;
                    }
#elif defined(LOCALE_ES_ES)
                    if (*pChars == 0x48 || *pChars == 0x49)
                    {
                        py += 3;
                    }
#endif
                    px += uv->W;
                    pOprim = (POLY_FT4*)pOprim + 1;
                    pChars++;
                }
            }
        }
        pc++;
    } while (pc != &Cnf_work[CNF_SPR_COUNT]);
}

VOID Config_suuji_trans(VOID)
{
    SHORT x1;           // bottom-right screen x of the current digit quad
    SHORT y2;           // bottom-right screen y of the current digit quad
    UCHAR u1;           // bottom-right texel x of the current digit
    UCHAR v2;           // bottom-right texel y of the current digit
    INT i;              // digit slot index into Suuji[]/pos_x[]/pos_y[], counts down from 5
    P_XY* uv;           // Cnf_char entry of the current glyph
    POLY_FT4* pPoly;    // next free primitive slot (from pOprim)

    // draw x of each digit slot
    SHORT pos_x[6] =
    {
        0xED,   // 0 //
        0xDF,   // 1 //
        0xD1,   // 2 //
        0xED,   // 3 //
        0xDF,   // 4 //
        0xD1    // 5 //
    };
    // draw y of each digit slot
    SHORT pos_y[6] =
    {
        0x6C,   // 0 //
        0x6C,   // 1 //
        0x6C,   // 2 //
        0x83,   // 3 //
        0x83,   // 4 //
        0x83    // 5 //
    };

    i = 6;
    do
    {
        i--;
        if (Suuji[i] == 0xFF)
        {
            i -= 2;
        }
        else
        {
            pPoly = (POLY_FT4*)pOprim;
            uv = &Cnf_char[Suuji[i]];
            u1 = uv->Hot_x + uv->W;
            v2 = uv->Hot_y + uv->H;
            x1 = pos_x[i] + (USHORT)uv->W;
            y2 = pos_y[i] + (USHORT)uv->H;
            SetPolyFT4(pPoly);
            *(ULONG*)&pPoly->r0 = 0x2C58A058;
            pPoly->x0 = pos_x[i];
            pPoly->y0 = pos_y[i];
            pPoly->u0 = uv->Hot_x;
            pPoly->v0 = uv->Hot_y;
            pPoly->clut = 0x7F80;
            pPoly->x1 = x1;
            pPoly->y1 = pos_y[i];
            pPoly->u1 = u1;
            pPoly->v1 = uv->Hot_y;
            pPoly->tpage = 0x9E;
            pPoly->x2 = pos_x[i];
            pPoly->y2 = y2;
            pPoly->u2 = uv->Hot_x;
            pPoly->v2 = v2;
            pPoly->x3 = x1;
            pPoly->y3 = y2;
            pPoly->u3 = u1;
            pPoly->v3 = v2;
            AddPrim(G.pOt1 + 10, pPoly);
            pOprim = (POLY_FT4*)pOprim + 1;
        }
    } while (i != 0);
}

VOID Config_lrgb(VOID)
{
    USHORT lrgb_file[3] = { PADDU_TIM, COLOR_TIM, PADDDSU_TIM };   // TIM file numbers
    ULONG ret;          // Cd_read result, tested against 0xFFFFFFFF, which Cd_read never returns
    // the trailing bytes after the NUL are alignment padding
#ifdef LOCALE_JA_JP
#ifdef DISC2
    static const UCHAR color_tim_ld_mess[16] =
    {
        'C',    // 0 //
        'O',    // 1 //
        'L',    // 2 //
        'O',    // 3 //
        'R',    // 4 //
        '_',    // 5 //
        'T',    // 6 //
        'I',    // 7 //
        'M',    // 8 //
        '_',    // 9 //
        'L',    // 10 //
        'D',    // 11 //
        '\0',   // 12 //
        0x6D,   // 13 //
        0x77,   // 14 //
        0x6F    // 15 //
    };
#else
    static const UCHAR color_tim_ld_mess[16] =
    {
        'C',    // 0 //
        'O',    // 1 //
        'L',    // 2 //
        'O',    // 3 //
        'R',    // 4 //
        '_',    // 5 //
        'T',    // 6 //
        'I',    // 7 //
        'M',    // 8 //
        '_',    // 9 //
        'L',    // 10 //
        'D',    // 11 //
        '\0',   // 12 //
        0x5B,   // 13 //
        0x0D,   // 14 //
        0xEA    // 15 //
    };
#endif
#else
#ifdef DISC2
    static const UCHAR color_tim_ld_mess[16] =
    {
        'C',    // 0 //
        'O',    // 1 //
        'L',    // 2 //
        'O',    // 3 //
        'R',    // 4 //
        '_',    // 5 //
        'T',    // 6 //
        'I',    // 7 //
        'M',    // 8 //
        '_',    // 9 //
        'L',    // 10 //
        'D',    // 11 //
        '\0',   // 12 //
        0x80,   // 13 //
        0xF9,   // 14 //
        0xF2    // 15 //
    };
#else
    static const UCHAR color_tim_ld_mess[16] =
    {
        'C',    // 0 //
        'O',    // 1 //
        'L',    // 2 //
        'O',    // 3 //
        'R',    // 4 //
        '_',    // 5 //
        'T',    // 6 //
        'I',    // 7 //
        'M',    // 8 //
        '_',    // 9 //
        'L',    // 10 //
        'D',    // 11 //
        '\0',   // 12 //
        0x82,   // 13 //
        0x82,   // 14 //
        0x82    // 15 //
    };
#endif
#endif

    ret = Cd_read((UINT)lrgb_file[Cnf_lit], SCRL_BUF, 0, (UCHAR*)color_tim_ld_mess);
    if (ret == 0xFFFFFFFF)
    {
        Cnf_debug |= 1;
    }
    Cnf_r_no = 0;
}

VOID Config_suuji(INT channel, UINT vol, INT option)
{
    INT spr_idx;    // Cnf_work index of this channel's zero-volume sprite
    INT on;             // Be_flg value that shows that sprite

    if (vol != 0)
    {
        if (vol >= 100)
        {
            Suuji[channel] = 0x17;
            Suuji[channel + 1] = 0x17;
            Suuji[channel + 2] = 0x18;
        }
        else
        {
            Suuji[channel + 1] = (vol / 10 == 0) ? 55 : vol / 10 + 23;
            Suuji[channel + 2] = 0x37;
            Suuji[channel] = vol % 10 + 23;
        }
        if (channel != 0)
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + 6;
        }
        else
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + 5;
        }
        Cnf_work[spr_idx].Be_flg = 0;
    }
    else
    {
        Suuji[channel] = 0xFF;
        Suuji[channel + 1] = 0xFF;
        Suuji[channel + 2] = 0xFF;
        if (channel != 0)
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + 6;
            on = 1;
        }
        else
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + 5;
            on = 1;
        }
        Cnf_work[spr_idx].Be_flg = on;
    }
}
