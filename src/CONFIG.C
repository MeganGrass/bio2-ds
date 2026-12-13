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

#include "TYPES.H"
#include "VIDEO.H"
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
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_SND_MODE.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "MEM_MAP.H"
#include "INPUT\PAD_DEF.H"

#include "SCE\SCE_FADE.H"
#include "SPRITE\SPR_CONFIG.H"

#define CNF_SPR_KEY_A   6    // Cnf_work sprite marked on row 0: key type A; Key_idx selects KEY_A..C
#define CNF_SPR_KEY_B   7    // key type B
#define CNF_SPR_KEY_C   8    // key type C
#define CNF_SPR_STEREO  9    // "STEREO"
#define CNF_SPR_MONO    10   // CNF_SPR_STEREO + the SOUND_MODE_MONO bit
#define CNF_SPR_VIB_ON  11   // "ON"
#define CNF_SPR_VIB_OFF 12   // CNF_SPR_VIB_ON + the SOUND_MODE_PAD_VIB bit

#ifdef LOCALE_JA_JP
ULONG Botan_offset[KEY_TYPE_NUM] = { 0xFFFFF00F, 0xFFFFF0F0, 0xFFFFFF00 };   // key-config sprite visibility bits, one word per Key_idx
#else
ULONG Botan_offset[KEY_TYPE_NUM] = { 0xFFFE801F, 0xFFFE83E0, 0xFFFF7800 };   // key-config sprite visibility bits, one word per Key_idx
#endif

// state jump table, indexed by Cnf_r_no
VOID (*Config_tblj[CNF_STATE_NUM])(VOID) =
{
    Config_fade_in_wait,
    Config_main,
    Config_fade_out_set,
    Config_fade_out_wait,
    Config_exit,
    Config_lrgb
};

// row jump table, indexed by Cnf_mode_naw
VOID (*Config_padd[CNF_ROW_COUNT])(VOID) =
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

UCHAR Cnf_status = CNF_STAT_CLEAR;                         // screen flags, CNF_STAT_*
UCHAR Bak_cut = 0;                                         // Cut_no saved on entry
UCHAR Cnf_fo_frame = FALSE;                                // set on the first Config_fade_out_set frame
UCHAR Cnf_se_chg_x = CNF_VOL_STEP_NONE;                    // volume step, 1 or 10 once a volume key stays held
UCHAR Cnf_se_ctr_c = 0;                                    // volume changes made while left/right is held
UCHAR Cnf_lit = CNF_TIM_PADDU;                             // Config_lrgb file index, CNF_TIM_*
UCHAR Cnf_cur[3] = {CNF_OPT_CON, KEY_TYPE_A, CNF_VIB_ON};  // cursor of rows 0-2; rows 3-5 index the three bytes below
UCHAR Cnf_cursorx0 = CNF_SND_STEREO;                       // row 3 cursor
UCHAR Cnf_cursorx1 = CNF_CLR_EXIT;                         // row 4 cursor
UCHAR Cnf_cursorx2 = CNF_RES_NO;                           // row 5 cursor; also Cnf_cdd, the key-config working copy
UCHAR Cnf_mode_naw = CNF_ROW_OPT;                          // current option row (0-5)
UCHAR Cnf_cheat_sw = 0;                                    // counts Square presses while R1 is held
UCHAR Cnf_scrl_old = 0;                                    // saved Main.Scrl_type
UCHAR Cnf_kido = 0;                                        // frame counter for the colour pulse
UCHAR Cnf_ecltpad[4] = {0, 0, 0, 0};                       // alignment padding
USHORT Cnf_eclt[512] = {0};                                // saved VRAM rows 510-511, 256 x 2 pixels
UCHAR Cnf_r_no = CNF_STATE_FADE_IN_WAIT;                   // state index (0-5), dispatched by Config_tblj
UCHAR Cnf_pad_md_sw = PAD_DEVICE_NONE;                     // copy of Pad_device_now
UCHAR Cnf_mode_next = CNF_ROW_OPT;                         // option row to switch to
ULONG B_rgb = 0;                                           // pulse colour (RGBC)
VOID* pBak_light = NULL;                                   // saved pRoom->pLight
UCHAR Cnf_debug = CNF_DBG_CLEAR;                           // load error bits, CNF_DBG_*
POLY_FT4 Cnf_Oprim[2][120] = {0};                          // double buffer, one 120-primitive list per display buffer
UCHAR Suuji[6] = {0};                                      // volume digit glyph ids
VOID* pOprim = NULL;                                       // next free primitive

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
    volatile INT Rsv[2];    // 8 bytes of stack padding; never read
    ULONG fade_st;          // non-zero once the fade has finished

    fade_st = Fade_status(0);
    if (fade_st != 0)
    {
        FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
        Cnf_r_no = CNF_STATE_MAIN;
        Cnf_status &= ~CNF_STAT_ROW_CHANGE;
    }
}

VOID Config_fade_out_set(VOID)
{
    RECT rect;          // fade area for FadeAdjust

    if ((Cnf_status & CNF_STAT_ROW_CHANGE) != 0)
    {
        FadeSet(0, FADE_BLEND_SUB, 3072, FADE_MASK_RGB, 1);
        if (Cnf_mode_next != CNF_ROW_CLR && Cnf_mode_naw != CNF_ROW_CLR && Cnf_mode_next != CNF_ROW_CON && Cnf_mode_naw != CNF_ROW_CON)
        {
            *(ULONG*)&rect.x = 0x300000;
            *(ULONG*)&rect.w = (0x8F << 16) | ORTHO_X;
            FadeAdjust(0, 0, 255, 255, 255, &rect);
        }
        else
        {
            FadeAdjust(0, 0, 255, 255, 255, NULL);
        }
    }
    else
    {
        FadeSet(0, FADE_BLEND_SUB, 6144, FADE_MASK_RGB, 1);
        FadeAdjust(0, 0, 255, 255, 255, NULL);
    }
    if (Cnf_fo_frame != FALSE)
    {
        Cnf_r_no = CNF_STATE_FADE_OUT_WAIT;
        Cnf_fo_frame = FALSE;
    }
    else
    {
        Cnf_fo_frame = TRUE;
    }
}

VOID Config_fade_out_wait(VOID)
{
    RECT rect;          // fade area for FadeAdjust

    if (Fade_status(0) == 0)
    {
        return;
    }

    ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;

    if ((Cnf_status & CNF_STAT_ROW_CHANGE) != 0)
    {
        FadeSet(0, FADE_BLEND_SUB, -3072, FADE_MASK_RGB, 1);

        if (Cnf_mode_next == CNF_ROW_CON || Cnf_mode_naw == CNF_ROW_CON || Cnf_mode_next == CNF_ROW_CLR || Cnf_mode_naw == CNF_ROW_CLR)
        {
            if (Cnf_mode_next == CNF_ROW_CLR || Cnf_mode_next == CNF_ROW_CON)
            {
                // entering row 1 or 4: load its picture (state 5)
                BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
                Cnf_status |= CNF_STAT_HIDE_BG;
                BgSetMode(BG_MODE_ROOM, 0, 0, 0);
                if (Cnf_mode_next == CNF_ROW_CLR)
                {
                    Cnf_lit = CNF_TIM_COLOR;
                }
                else
                {
                    if (Cnf_pad_md_sw == PAD_DEVICE_ANALOG)
                    {
                        Cnf_lit = CNF_TIM_PADDDSU;
                    }
                    if (Cnf_pad_md_sw == PAD_DEVICE_DIGITAL)
                    {
                        Cnf_lit = CNF_TIM_PADDU;
                    }
                }
                Cnf_r_no = CNF_STATE_LRGB;
            }
            else
            {
                // leaving row 1 or 4
                BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
                Cnf_r_no = CNF_STATE_FADE_IN_WAIT;
                Cnf_status &= ~CNF_STAT_HIDE_BG;
            }
            FadeAdjust(0, 0x7FFF, 255, 255, 255, NULL);
        }
        else
        {
            // neither row is 1 or 4: fade back in over the partial area
            *(ULONG*)&rect.x = 0x300000;
            *(ULONG*)&rect.w = (0x8F << 16) | ORTHO_X;
            FadeAdjust(0, 0x7FFF, 255, 255, 255, &rect);
            Cnf_r_no = CNF_STATE_FADE_IN_WAIT;
        }
        Cnf_mode_naw = Cnf_mode_next;
    }
    else
    {
        FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
        FadeAdjust(0, 0x7FFF, 0, 0, 0, NULL);
        Cnf_r_no = CNF_STATE_EXIT;
    }
}

VOID Config_init(VOID)
{
    RECT rect0;             // VRAM destination of the CONFIG TIM pixels
    RECT rect1;             // VRAM rows 510-511: saved to Cnf_eclt, then reused to upload two CLUT rows
    TIM_IMAGE tim_image;    // ReadTIM output
    TIM_IMAGE* ptim;        // Cd_read result, then the ReadTIM result
    UCHAR cbuf_save;        // G.Cbuf_id saved while both draw buffers are cleared

    Cnf_debug = CNF_DBG_CLEAR;
    Task_suspend(TASK_MAIN);
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);

    cbuf_save = G.Cbuf_id;
    G.Cbuf_id = 0;
    FadeAdjust(0, 0x7FFF, 0, 0, 0, NULL);
    G.Cbuf_id = 1;
    FadeAdjust(0, 0x7FFF, 0, 0, 0, NULL);

    G.Cbuf_id = cbuf_save;
    Cnf_scrl_old = Main.Scrl_type;
    Main.Scrl_type = 0;

    KeyRepeat(PAD_L1 | PAD_R1 | PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, 12, 4);
    SetGeomScreen(PROJ_DEF);
    SetGeomOffset(0, 0);
    Main.Vloop = 0;
    pBak_light = G.pRoom->pLight;
    Cnf_r_no = CNF_STATE_FADE_IN_WAIT;
    Cnf_kido = 0;
    B_rgb = 0x2C808080;
    Cnf_status = CNF_STAT_CLEAR;
    Cnf_lit = CNF_TIM_PADDU;
    Cnf_cdd = KEY_TYPE_A;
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

    Cnf_mode_next = CNF_ROW_OPT;
    Cnf_mode_naw = CNF_ROW_OPT;
    Cnf_cur[CNF_ROW_OPT] = CNF_OPT_CON;
    Cnf_cur[CNF_ROW_CON] = KEY_TYPE_A;
    Cnf_cur[CNF_ROW_VIB] = CNF_VIB_ON;
    Cnf_cursorx0 = CNF_SND_STEREO;
    Cnf_cursorx1 = CNF_CLR_EXIT;
    Cnf_fo_frame = FALSE;
    Cnf_cheat_sw = 0;
    Cnf_se_chg_x = CNF_VOL_STEP_NONE;

    *(ULONG*)&rect1.x = 0x1FE0000;
    *(ULONG*)&rect1.w = 0x20100;
    StoreImage(&rect1, (ULONG*)Cnf_eclt);
    DrawSync(0);

    ptim = (TIM_IMAGE*)Cd_read(CONFIG_TIM, CNF_TIM_BUF, CD_READ_TASK, (UCHAR*)"CONFIG_TIM_LD");
    if ((LONG)ptim == -1)
    {
        Cnf_debug |= CNF_DBG_CD_READ;
    }

    if (OpenTIM(CNF_TIM_BUF) != 0)
    {
        Cnf_debug |= CNF_DBG_OPEN_TIM;
    }

    ptim = ReadTIM(&tim_image);
    if (ptim == NULL)
    {
        Cnf_debug |= CNF_DBG_READ_TIM;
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
    FadeSet(0, FADE_BLEND_SUB, -6144, FADE_MASK_RGB, 1);
}

VOID Config_exit(VOID)
{
    ULONG ret;              // Cd_read result; never 0xFFFFFFFF
    RECT rect0;             // VRAM destination of the restored CORE01 TIM and the saved rows
    TIM_IMAGE tim_image;    // unused; reserves stack space

    ret = Cd_read(CORE01_TIM, CNF_TIM_BUF, CD_READ_TASK, (UCHAR*)"CORE01_TIM_LD");
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);

    if (ret == 0xFFFFFFFF)
    {
        Cnf_debug |= CNF_DBG_CD_READ;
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

    if (!SysFlag(SYS_CONFIG))
    {
        G.pRoom->pLight = pBak_light;
        G.SaveData.Cut_no = Bak_cut;
        G.Next_cut_no = Bak_cut;
        Main.Vloop = 2;
        SetGeomOffset(ASPECT_X, ASPECT_Y);
        SetGeomScreen((UINT)(FOCAL_PIXELS(G.pRoom->pRcut[G.SaveData.Cut_no].ViewR)));
        Main.Bg_chg_flg = BG_CHG_REDRAW;
        BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    }

    Task_signal(TASK_MAIN);
    Task_exit();
}

VOID Config_padd_main(VOID)
{
    if ((Cnf_status & (CNF_STAT_LEAVING | CNF_STAT_ROW_CHANGE)) == 0)
    {
        if (KeyTrgPad1(PAD_SELECT))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            Cnf_r_no = CNF_STATE_FADE_OUT_SET;
        }
        else
        {
            Config_padd[Cnf_mode_naw]();
        }
    }
}

VOID Config_padd_opt(VOID)
{
    MODE* pSt1;     // Cnf_st entry of the key-config row

    if (KeyPress(KEY_CANCEL))
    {
        Cnf_r_no = CNF_STATE_FADE_OUT_SET;
        Cnf_status |= CNF_STAT_LEAVING;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
    }
    else if (KeyPress(KEY_CONFIRM))
    {
        if (Cnf_cur[Cnf_mode_naw] == CNF_OPT_EXIT)
        {
            Cnf_r_no = CNF_STATE_FADE_OUT_SET;
            Cnf_status |= CNF_STAT_LEAVING;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
        }
        else
        {
            Cnf_r_no = CNF_STATE_FADE_OUT_SET;
            Cnf_status |= CNF_STAT_ROW_CHANGE;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Cnf_mode_next = Cnf_cur[Cnf_mode_naw] + 1;
            switch (Cnf_mode_next)
            {
            case CNF_ROW_OPT:
            default:
                return;

            case CNF_ROW_CON:
                if ((G.SaveData.Weapon_mugen & MUGEN_MANUAL_AIM) != 0)
                {
                    Cnf_status |= CNF_STAT_MANUAL_AIM;
                }
                else
                {
                    Cnf_status &= ~CNF_STAT_MANUAL_AIM;
                }
                pSt1 = &Cnf_st[CNF_ROW_CON];
                Cnf_cdd = Cnf_cur[CNF_ROW_CON] = G.SaveData.Key_idx;  // one chained assignment
                Cnf_work[pSt1->Moji_tbl_top + KEY_TYPE_A].Be_flg = CNF_BE_HIDE;
                Cnf_work[pSt1->Moji_tbl_top + KEY_TYPE_B].Be_flg = CNF_BE_HIDE;
                Cnf_work[pSt1->Moji_tbl_top + KEY_TYPE_C].Be_flg = CNF_BE_HIDE;
                Cnf_work[pSt1->Moji_tbl_top + Cnf_cdd].Be_flg = CNF_BE_IDLE;
                while (Pad_device_now == PAD_DEVICE_NONE)
                {
                    Task_sleep(1);
                }
                Cnf_pad_md_sw = Pad_device_now;
                return;

            case CNF_ROW_VIB:
                // SOUND_MODE_PAD_VIB set: cursor on CNF_VIB_OFF
                if ((G.Sound_mode & SOUND_MODE_PAD_VIB) != 0)
                {
                    ConfigSprite(CNF_ROW_VIB, CNF_VIB_ON).Be_flg = CNF_BE_IDLE;
                    ConfigSprite(CNF_ROW_VIB, CNF_VIB_OFF).Be_flg = CNF_BE_ON;
                    Cnf_cur[Cnf_mode_next] = CNF_VIB_OFF;
                    Cnf_status |= CNF_STAT_PAD_VIB;
                }
                else
                {
                    ConfigSprite(CNF_ROW_VIB, CNF_VIB_ON).Be_flg = CNF_BE_ON;
                    ConfigSprite(CNF_ROW_VIB, CNF_VIB_OFF).Be_flg = CNF_BE_IDLE;
                    Cnf_cur[Cnf_mode_next] = CNF_VIB_ON;
                    Cnf_status &= ~CNF_STAT_PAD_VIB;
                }
                return;

            case CNF_ROW_SND:
                Cnf_se_chg_x = CNF_VOL_STEP;
                Cnf_se_ctr_c = 0;
                Config_suuji(CNF_SUUJI_BGM, Volume_Bgm, Cnf_mode_next);
                Config_suuji(CNF_SUUJI_SE, Volume_Se, Cnf_mode_next);
                if ((G.Sound_mode & SOUND_MODE_MONO) != 0)
                {
                    Cnf_cur[Cnf_mode_next] = CNF_SND_MONO;
                    return;
                }
                // stereo selected: falls through to the cursor reset
            case CNF_ROW_CLR:
            case CNF_ROW_RES:
                Cnf_cur[Cnf_mode_next] = CNF_CUR_FIRST;
                return;
            }
        }
    }
    else
    {
        if (!SysFlag(SYS_PAD_REPEAT))
        {
            return;
        }
        if (KeyPressPad1(PAD_UP))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
            Cnf_cur[Cnf_mode_naw]--;
            if (Cnf_cur[Cnf_mode_naw] == CNF_CUR_UNDER)
            {
                Cnf_cur[Cnf_mode_naw] = CNF_OPT_CON;
            }
            else
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
        }
        if (!KeyPressPad1(PAD_DOWN))
        {
            return;
        }
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
        Cnf_cur[Cnf_mode_naw]++;
        if (Cnf_cur[Cnf_mode_naw] == CNF_OPT_NUM)
        {
            Cnf_cur[Cnf_mode_naw] = CNF_OPT_EXIT;
            return;
        }
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
    }
}

VOID Config_padd_con(VOID)
{
    if (SysFlag(SYS_IN_GAME))
    {
        // R1 held and Square the only new press: the tenth toggles the cheat
        if (KeyPressPad(PAD_R1) && G.Padd_trg == PAD_SQUARE)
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
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
            }
            Cnf_cheat_sw = 0;
            return;
        }
        if (!KeyPressPad(PAD_R1) || G.Padd_trg != 0)
        {
            Cnf_cheat_sw = 0;
        }
    }

#ifdef LOCALE_JA_JP
    // Start toggles the AUTO/MANUAL aim choice
    if (!SysFlag(SYS_WESTERN_VER) && KeyTrgPad1(PAD_START))
    {
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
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

    // a different connected pad mode reopens the row; a disconnect is ignored
    if (Cnf_pad_md_sw == Pad_device_now)
    {
        if (Pad_device_now != PAD_DEVICE_NONE)
        {
            Cnf_pad_md_sw = Pad_device_now;
        }
    }
    else if (Pad_device_now != PAD_DEVICE_NONE)
    {
        Cnf_r_no = CNF_STATE_FADE_OUT_SET;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        B_rgb = 0x2C808080;
        Cnf_kido = 0;
        Cnf_mode_next = CNF_ROW_CON;
        Cnf_pad_md_sw = Pad_device_now;
        return;
    }

    if (KeyPress(KEY_CANCEL))
    {
        Cnf_r_no = CNF_STATE_FADE_OUT_SET;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = CNF_ROW_OPT;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
        return;
    }

    if (KeyPress(KEY_CONFIRM))
    {
#ifdef LOCALE_JA_JP
        // confirm: MUGEN_MANUAL_AIM takes the aim choice; plays the cancel sound
        if ((Cnf_status & CNF_STAT_MANUAL_AIM) != 0)
        {
            G.SaveData.Weapon_mugen |= MUGEN_MANUAL_AIM;
        }
        else
        {
            G.SaveData.Weapon_mugen &= ~MUGEN_MANUAL_AIM;
        }
#else
        // confirm: MUGEN_MANUAL_AIM is cleared for key type C, set otherwise; plays the cancel sound
        if (Cnf_cdd == KEY_TYPE_C)
        {
            G.SaveData.Weapon_mugen &= ~MUGEN_MANUAL_AIM;
        }
        else
        {
            G.SaveData.Weapon_mugen |= MUGEN_MANUAL_AIM;
        }
#endif
        Cnf_r_no = CNF_STATE_FADE_OUT_SET;
        B_rgb = 0x2C808080;
        Cnf_kido = 0;
        Cnf_mode_next = CNF_ROW_OPT;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        G.SaveData.Key_idx = Cnf_cdd;
        Main.Key_idx = Cnf_cdd;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
        return;
    }

    if (SysFlag(SYS_PAD_REPEAT))
    {
        if (KeyPressPad1(PAD_UP))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == CNF_CON_EXIT)
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_A).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_B).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_C).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, CNF_CON_EXIT).Be_flg = CNF_BE_IDLE;
            Cnf_cur[Cnf_mode_naw] = Cnf_cdd;
            ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
        }
        if (KeyPressPad1(PAD_DOWN))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] != CNF_CON_EXIT)
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_A).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_B).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_C).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, Cnf_cdd).Be_flg = CNF_BE_IDLE;
            Cnf_cur[Cnf_mode_naw] = CNF_CON_EXIT;
            ConfigSprite(Cnf_mode_naw, CNF_CON_EXIT).Be_flg = CNF_BE_IDLE;
        }
        if (KeyPressPad1(PAD_LEFT) && (Cnf_cur[Cnf_mode_naw] != CNF_CON_EXIT))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            Cnf_cdd--;
            if (Cnf_cdd == CNF_CUR_UNDER)
            {
                Cnf_cdd = KEY_TYPE_C;
            }
            Cnf_cur[Cnf_mode_naw] = Cnf_cdd;
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_A).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_B).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_C).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
        }
        if (KeyPressPad1(PAD_RIGHT) && (Cnf_cur[Cnf_mode_naw] != CNF_CON_EXIT))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            Cnf_cdd++;
            if (Cnf_cdd == KEY_TYPE_NUM)
            {
                Cnf_cdd = KEY_TYPE_A;
            }
            Cnf_cur[Cnf_mode_naw] = Cnf_cdd;
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_A).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_B).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, KEY_TYPE_C).Be_flg = CNF_BE_HIDE;
            ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
        }
    }

    // arrows: the lit sprite replaces the dim one while Left/Right is held off CNF_CON_EXIT
    ConfigSprite(Cnf_mode_naw, CNF_CON_L_LIT).Be_flg = CNF_BE_HIDE;
    ConfigSprite(Cnf_mode_naw, CNF_CON_L_DIM).Be_flg = CNF_BE_ON;
    ConfigSprite(Cnf_mode_naw, CNF_CON_R_LIT).Be_flg = CNF_BE_HIDE;
    ConfigSprite(Cnf_mode_naw, CNF_CON_R_DIM).Be_flg = CNF_BE_ON;
    if (KeyPressPad1(PAD_LEFT) && (Cnf_cur[Cnf_mode_naw] != CNF_CON_EXIT))
    {
        ConfigSprite(Cnf_mode_naw, CNF_CON_L_LIT).Be_flg = CNF_BE_ON;
        ConfigSprite(Cnf_mode_naw, CNF_CON_L_DIM).Be_flg = CNF_BE_HIDE;
    }
    if (KeyPressPad1(PAD_RIGHT) && (Cnf_cur[Cnf_mode_naw] != CNF_CON_EXIT))
    {
        ConfigSprite(Cnf_mode_naw, CNF_CON_R_LIT).Be_flg = CNF_BE_ON;
        ConfigSprite(Cnf_mode_naw, CNF_CON_R_DIM).Be_flg = CNF_BE_HIDE;
    }
}

VOID Config_padd_vib(VOID)
{
    if (KeyPress(KEY_CANCEL))
    {
        Cnf_r_no = CNF_STATE_FADE_OUT_SET;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = CNF_ROW_OPT;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
    }
    else if (KeyPress(KEY_CONFIRM))
    {
        if ((Cnf_status & CNF_STAT_PAD_VIB) != 0)
        {
            G.Sound_mode |= SOUND_MODE_PAD_VIB;
        }
        else
        {
            Pad_vib_set0(15, 0);
            Pad_vib_set1(15, 255, 0);
            G.Sound_mode &= ~SOUND_MODE_PAD_VIB;
        }
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        Cnf_r_no = CNF_STATE_FADE_OUT_SET;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = CNF_ROW_OPT;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
    }
    else if (SysFlag(SYS_PAD_REPEAT))
    {
        if (KeyPressPad1(PAD_UP))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == CNF_VIB_EXIT)
            {
                ConfigSprite(Cnf_mode_naw, CNF_VIB_EXIT).Be_flg = CNF_BE_IDLE;
                if (Cnf_cur[Cnf_mode_naw] != CNF_VIB_ON)
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                if ((Cnf_status & CNF_STAT_PAD_VIB) != 0)
                {
                    Cnf_cur[Cnf_mode_naw] = CNF_VIB_OFF;
                }
                else
                {
                    Cnf_cur[Cnf_mode_naw] = CNF_VIB_ON;
                }
            }
        }
        if (KeyPressPad1(PAD_DOWN))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
            if (Cnf_cur[Cnf_mode_naw] != CNF_VIB_EXIT)
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
            Cnf_cur[Cnf_mode_naw] = CNF_VIB_EXIT;
        }
        if (Cnf_cur[Cnf_mode_naw] != CNF_VIB_EXIT)
        {
            if (KeyPressPad1(PAD_RIGHT))
            {
                B_rgb = 0x2C808080;
                Cnf_kido = 0;
                ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
                if (Cnf_cur[Cnf_mode_naw] != CNF_VIB_OFF)
                {
                    Cnf_status |= CNF_STAT_PAD_VIB;
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                Cnf_cur[Cnf_mode_naw] = CNF_VIB_OFF;
            }
            if (KeyPressPad1(PAD_LEFT))
            {
                Cnf_kido = 0;
                B_rgb = 0x2C808080;
                ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
                if (Cnf_cur[Cnf_mode_naw] != CNF_VIB_ON)
                {
                    Cnf_status &= ~CNF_STAT_PAD_VIB;
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                Cnf_cur[Cnf_mode_naw] = CNF_VIB_ON;
            }
        }
    }
}

VOID Config_padd_snd(VOID)
{
    UCHAR cur_now;      // cursor of the current row
    ULONG mode;         // G.Sound_mode with SOUND_MODE_MONO cleared or set

    Config_suuji(CNF_SUUJI_BGM, Volume_Bgm, Cnf_mode_naw);
    Config_suuji(CNF_SUUJI_SE, Volume_Se, Cnf_mode_naw);

    if (KeyPress(KEY_CANCEL) || (KeyPress(KEY_CONFIRM) && Cnf_cur[Cnf_mode_naw] == CNF_SND_EXIT))
    {
        Cnf_r_no = CNF_STATE_FADE_OUT_SET;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = CNF_ROW_OPT;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
        return;
    }
    if (KeyPress(KEY_CONFIRM))
    {
        return;
    }

    if (KeyPressPad1(PAD_LEFT | PAD_RIGHT))
    {
        if (Cnf_se_ctr_c > 9)
        {
            Cnf_se_ctr_c--;
            Cnf_se_chg_x = CNF_VOL_STEP_FAST;
        }
    }
    else
    {
        Cnf_se_chg_x = CNF_VOL_STEP;
        Cnf_se_ctr_c = 0;
    }

    if (SysFlag(SYS_PAD_REPEAT))
    {
        if (KeyPressPad1(PAD_UP))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
            if (Cnf_cur[Cnf_mode_naw] < CNF_SND_MONO)
            {
                Cnf_cur[Cnf_mode_naw]--;
                if (Cnf_cur[Cnf_mode_naw] == CNF_CUR_UNDER)
                {
                    Cnf_cur[Cnf_mode_naw] = CNF_SND_STEREO;
                }
                else
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
            }
        }

        if (KeyPressPad1(PAD_DOWN))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            cur_now = Cnf_cur[Cnf_mode_naw];
            if (cur_now == CNF_SND_STEREO || cur_now == CNF_SND_MONO)
            {
                ConfigSprite(Cnf_mode_naw, cur_now).Be_flg = CNF_BE_ON;
            }
            else
            {
                ConfigSprite(Cnf_mode_naw, cur_now).Be_flg = CNF_BE_IDLE;
            }
            if (Cnf_cur[Cnf_mode_naw] < CNF_SND_MONO)
            {
                Cnf_cur[Cnf_mode_naw]++;
                if (Cnf_cur[Cnf_mode_naw] == CNF_SND_EXIT + 1)
                {
                    Cnf_cur[Cnf_mode_naw] = CNF_SND_EXIT;  // exit entry: no sound
                }
                else
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
            }
            else
            {
                Cnf_cur[Cnf_mode_naw] = CNF_SND_BGM;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
        }

        if (KeyPressPad1(PAD_LEFT))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            cur_now = Cnf_cur[Cnf_mode_naw];
            switch (cur_now)
            {
            case CNF_SND_STEREO:
                ConfigSprite(Cnf_mode_naw, CNF_SND_STEREO).Be_flg = CNF_BE_IDLE;
                Cnf_cur[Cnf_mode_naw] = CNF_SND_STEREO;
                mode = G.Sound_mode;
                mode &= (UCHAR)~SOUND_MODE_MONO;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                break;
            case CNF_SND_BGM:
                Cnf_se_ctr_c++;
                Volume_Bgm -= Cnf_se_chg_x;
                if (Volume_Bgm >= 0x65)
                {
                    Volume_Bgm = 0;
                }
                else
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                Config_suuji(CNF_SUUJI_BGM, Volume_Bgm, Cnf_mode_naw);
                ConfigSprite(Cnf_mode_naw, CNF_SND_BGM_L_LIT).Be_flg = CNF_BE_ON;
                // Seq_no is sign-extended (a closed slot passes -1); the volume is a signed division by 100
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, (SHORT)((Seq_ctr[0].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[0].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, (SHORT)((Seq_ctr[1].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[1].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, (SHORT)((Seq_ctr[2].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[2].Vol.right * Volume_Bgm) / 100));
                break;
            case CNF_SND_SE:
                Cnf_se_ctr_c++;
                Volume_Se -= Cnf_se_chg_x;
                if (Volume_Se >= 0x65)
                {
                    Volume_Se = 0;
                }
                else
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                Config_suuji(CNF_SUUJI_SE, Volume_Se, Cnf_mode_naw);
                ConfigSprite(Cnf_mode_naw, CNF_SND_SE_L_LIT).Be_flg = CNF_BE_ON;
                break;
            case CNF_SND_MONO:
                ConfigSprite(Cnf_mode_naw, CNF_SND_MONO).Be_flg = CNF_BE_IDLE;
                Cnf_cur[Cnf_mode_naw] = CNF_SND_STEREO;
                mode = G.Sound_mode;
                mode &= (UCHAR)~SOUND_MODE_MONO;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                break;
            }
        }

        if (KeyPressPad1(PAD_RIGHT))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            cur_now = Cnf_cur[Cnf_mode_naw];
            switch (cur_now)
            {
            case CNF_SND_STEREO:
                ConfigSprite(Cnf_mode_naw, CNF_SND_STEREO).Be_flg = CNF_BE_IDLE;
                Cnf_cur[Cnf_mode_naw] = CNF_SND_MONO;
                mode = G.Sound_mode;
                mode |= SOUND_MODE_MONO;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                break;
            case CNF_SND_BGM:
                Cnf_se_ctr_c++;
                Volume_Bgm += Cnf_se_chg_x;
                if (Volume_Bgm >= 0x65)
                {
                    Volume_Bgm = 100;
                }
                else
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                Config_suuji(CNF_SUUJI_BGM, Volume_Bgm, Cnf_mode_naw);
                ConfigSprite(Cnf_mode_naw, CNF_SND_BGM_R_LIT).Be_flg = CNF_BE_ON;
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, (SHORT)((Seq_ctr[0].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[0].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, (SHORT)((Seq_ctr[1].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[1].Vol.right * Volume_Bgm) / 100));
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, (SHORT)((Seq_ctr[2].Vol.left * Volume_Bgm) / 100), (SHORT)((Seq_ctr[2].Vol.right * Volume_Bgm) / 100));
                break;
            case CNF_SND_SE:
                Cnf_se_ctr_c++;
                Volume_Se += Cnf_se_chg_x;
                if (Volume_Se >= 0x65)
                {
                    Volume_Se = 100;
                }
                else
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                Config_suuji(CNF_SUUJI_SE, Volume_Se, Cnf_mode_naw);
                ConfigSprite(Cnf_mode_naw, CNF_SND_SE_R_LIT).Be_flg = CNF_BE_ON;
                break;
            case CNF_SND_MONO:
                ConfigSprite(Cnf_mode_naw, CNF_SND_MONO).Be_flg = CNF_BE_IDLE;
                Cnf_cur[Cnf_mode_naw] = CNF_SND_STEREO;
                mode = G.Sound_mode;
                mode |= SOUND_MODE_MONO;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                break;
            }
        }
    }

    // arrows: reset all, then light the held direction on the BGM or SE entry (overwrites the Left/Right cases above)
    ConfigSprite(Cnf_mode_naw, CNF_SND_BGM_L_LIT).Be_flg = CNF_BE_HIDE;
    ConfigSprite(Cnf_mode_naw, CNF_SND_BGM_L_DIM).Be_flg = CNF_BE_ON;
    ConfigSprite(Cnf_mode_naw, CNF_SND_BGM_R_LIT).Be_flg = CNF_BE_HIDE;
    ConfigSprite(Cnf_mode_naw, CNF_SND_BGM_R_DIM).Be_flg = CNF_BE_ON;
    ConfigSprite(Cnf_mode_naw, CNF_SND_SE_L_LIT).Be_flg = CNF_BE_HIDE;
    ConfigSprite(Cnf_mode_naw, CNF_SND_SE_L_DIM).Be_flg = CNF_BE_ON;
    ConfigSprite(Cnf_mode_naw, CNF_SND_SE_R_LIT).Be_flg = CNF_BE_HIDE;
    ConfigSprite(Cnf_mode_naw, CNF_SND_SE_R_DIM).Be_flg = CNF_BE_ON;
    if (KeyPressPad1(PAD_LEFT))
    {
        if (Cnf_cur[Cnf_mode_naw] == CNF_SND_BGM)
        {
            ConfigSprite(Cnf_mode_naw, CNF_SND_BGM_L_LIT).Be_flg = CNF_BE_ON;
            ConfigSprite(Cnf_mode_naw, CNF_SND_BGM_L_DIM).Be_flg = CNF_BE_HIDE;
        }
        if (Cnf_cur[Cnf_mode_naw] == CNF_SND_SE)
        {
            ConfigSprite(Cnf_mode_naw, CNF_SND_SE_L_LIT).Be_flg = CNF_BE_ON;
            ConfigSprite(Cnf_mode_naw, CNF_SND_SE_L_DIM).Be_flg = CNF_BE_HIDE;
        }
    }
    if (KeyPressPad1(PAD_RIGHT))
    {
        if (Cnf_cur[Cnf_mode_naw] == CNF_SND_BGM)
        {
            ConfigSprite(Cnf_mode_naw, CNF_SND_BGM_R_LIT).Be_flg = CNF_BE_ON;
            ConfigSprite(Cnf_mode_naw, CNF_SND_BGM_R_DIM).Be_flg = CNF_BE_HIDE;
        }
        if (Cnf_cur[Cnf_mode_naw] == CNF_SND_SE)
        {
            ConfigSprite(Cnf_mode_naw, CNF_SND_SE_R_LIT).Be_flg = CNF_BE_ON;
            ConfigSprite(Cnf_mode_naw, CNF_SND_SE_R_DIM).Be_flg = CNF_BE_HIDE;
        }
    }
}

VOID Config_padd_clr(VOID)
{
    if (KeyPress(KEY_CONFIRM | KEY_CANCEL))
    {
        Cnf_r_no = CNF_STATE_FADE_OUT_SET;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = CNF_ROW_OPT;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        Main.Scrl_type = Main.Scrl_type;   // no-op store, kept
        if (KeyPress(KEY_CONFIRM))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        }
        else
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
        }
    }
}

VOID Config_padd_res(VOID)
{
    if (KeyPress(KEY_CANCEL))
    {
        Cnf_r_no = CNF_STATE_FADE_OUT_SET;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = CNF_ROW_OPT;
        Cnf_status |= CNF_STAT_ROW_CHANGE;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
    }
    else if (KeyPress(KEY_CONFIRM))
    {
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        if (Cnf_cur[Cnf_mode_naw] == CNF_RES_YES)
        {
            Cnf_r_no = CNF_STATE_FADE_OUT_SET;
            Cnf_status |= CNF_STAT_SOFT_RESET;
        }
        else
        {
            Cnf_r_no = CNF_STATE_FADE_OUT_SET;
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Cnf_mode_next = CNF_ROW_OPT;
            Cnf_status |= CNF_STAT_ROW_CHANGE;
        }
    }
    else if (SysFlag(SYS_PAD_REPEAT))
    {
        if (KeyPressPad1(PAD_UP))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == CNF_RES_EXIT)
            {
                ConfigSprite(Cnf_mode_naw, CNF_RES_EXIT).Be_flg = CNF_BE_IDLE;
                if (Cnf_cur[Cnf_mode_naw] != CNF_RES_NO)
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                Cnf_cur[Cnf_mode_naw] = CNF_RES_NO;
            }
        }
        if (KeyPressPad1(PAD_DOWN))
        {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
            if (Cnf_cur[Cnf_mode_naw] != CNF_RES_EXIT)
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
            Cnf_cur[Cnf_mode_naw] = CNF_RES_EXIT;
        }
        if (Cnf_cur[Cnf_mode_naw] != CNF_RES_EXIT)
        {
            if (KeyPressPad1(PAD_LEFT))
            {
                B_rgb = 0x2C808080;
                Cnf_kido = 0;
                ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
                if (Cnf_cur[Cnf_mode_naw] != CNF_RES_YES)
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                Cnf_cur[Cnf_mode_naw] = CNF_RES_YES;
            }
            if (KeyPressPad1(PAD_RIGHT))
            {
                Cnf_kido = 0;
                B_rgb = 0x2C808080;
                ConfigSprite(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = CNF_BE_IDLE;
                if (Cnf_cur[Cnf_mode_naw] != CNF_RES_NO)
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                Cnf_cur[Cnf_mode_naw] = CNF_RES_NO;
            }
        }
    }
}

VOID Config_move(VOID)
{
    UINT r0;        // bit index into Botan_offset[Cnf_cdd], counts down from CNF_CON_LABEL_NUM - 1
    UINT base1;     // Cnf_work index of the first label sprite

    switch (Cnf_mode_naw)
    {
    case CNF_ROW_OPT:
        Cnf_work[CNF_SPR_KEY_A].Be_flg = CNF_BE_BLUE;
        Cnf_work[CNF_SPR_KEY_B].Be_flg = CNF_BE_BLUE;
        Cnf_work[CNF_SPR_KEY_C].Be_flg = CNF_BE_BLUE;
        Cnf_work[CNF_SPR_STEREO].Be_flg = CNF_BE_BLUE;
        Cnf_work[CNF_SPR_MONO].Be_flg = CNF_BE_BLUE;
        Cnf_work[CNF_SPR_VIB_ON].Be_flg = CNF_BE_BLUE;
        Cnf_work[CNF_SPR_VIB_OFF].Be_flg = CNF_BE_BLUE;
        Cnf_work[G.SaveData.Key_idx + CNF_SPR_KEY_A].Be_flg = CNF_BE_MARK;
        Cnf_work[(G.Sound_mode & SOUND_MODE_MONO) + CNF_SPR_STEREO].Be_flg = CNF_BE_MARK;
        Cnf_work[(G.Sound_mode >> SOUND_MODE_VIB_FLG) + CNF_SPR_VIB_ON].Be_flg = CNF_BE_MARK;
        break;
    case CNF_ROW_CON:
        base1 = Cnf_st[CNF_ROW_CON].Moji_tbl_top + CNF_CON_LABEL;
        r0 = CNF_CON_LABEL_NUM;
        do
        {
            r0--;
            Cnf_work[base1 + r0].Be_flg = CNF_BE_HIDE;
            Cnf_work[base1 + r0].Be_flg =
                (UCHAR)((Botan_offset[Cnf_cdd] >> r0) & 1);
        } while (r0 != 0);
#ifdef LOCALE_JA_JP
        if (SysFlag(SYS_WESTERN_VER) || ((Cnf_status & CNF_STAT_MANUAL_AIM) != 0))
        {
            Cnf_work[CNF_SPR_AIM_MANUAL].Be_flg = CNF_BE_ON;
            Cnf_work[CNF_SPR_AIM_AUTO].Be_flg = CNF_BE_HIDE;
        }
        else
        {
            Cnf_work[CNF_SPR_AIM_MANUAL].Be_flg = CNF_BE_HIDE;
            Cnf_work[CNF_SPR_AIM_AUTO].Be_flg = CNF_BE_ON;
        }
#endif
        break;
    case CNF_ROW_VIB:
        if ((Cnf_status & CNF_STAT_PAD_VIB) != 0)
        {
            ConfigSprite(CNF_ROW_VIB, CNF_VIB_OFF).Be_flg = CNF_BE_IDLE;
            ConfigSprite(Cnf_mode_naw, CNF_VIB_OFF).Be_flg = CNF_BE_ON;
        }
        else
        {
            ConfigSprite(CNF_ROW_VIB, CNF_VIB_ON).Be_flg = CNF_BE_IDLE;
            ConfigSprite(Cnf_mode_naw, CNF_VIB_ON).Be_flg = CNF_BE_ON;
        }
        break;
    case CNF_ROW_SND:
        if (Cnf_cursorx0 == CNF_SND_STEREO)
        {
            if ((G.Sound_mode & SOUND_MODE_MONO) != 0)
            {
                Cnf_cursorx0 = CNF_SND_MONO;
            }
            else
            {
                Cnf_cursorx0 = CNF_SND_STEREO;
            }
        }
        Config_suuji_trans();
        break;
    }
}

VOID Config_main_trans(VOID)
{
    UINT row;           // Id of the sprite (pb[-5])
    UINT cnt;           // glyph-sequence ends passed while scanning Mojiretu
    UINT glyph;         // glyph-sequence index to stop at (pb[-3])
    UCHAR otz;          // ordering table depth (pb[-4])
    UCHAR u1;           // right texel coord of the current glyph
    UCHAR v2;           // bottom texel coord of the current glyph
    USHORT flg;         // CLUT id; 0 skips the sprite
    ULONG rgb;          // primitive colour (RGBC)
    SHORT px;           // draw x of the current glyph, advanced by each glyph's width
    SHORT py;           // draw y of the first glyph
    SHORT x1;           // bottom-right screen x of the glyph quad
    SHORT y2;           // bottom-right screen y of the glyph quad
    P_XY* uv;           // Cnf_char entry of the current glyph
    UCHAR* pChars;      // cursor into the Mojiretu glyph stream
    CNF_SPR* pc;        // walking pointer over Cnf_work[]
    SHORT* ps;          // points at pc->Ofs_y; ps[-1] is Ofs_x
    UCHAR* pb;          // byte view of ps, reaches Id, Otz and Chars before it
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
        ps = &pc->Ofs_y;   // one pointer reaches Id, Otz, Chars, Ofs_x and Ofs_y
        pb = (UCHAR*)ps;
        if ((pc->Be_flg & CNF_BE_ON) != 0)
        {
            row = pb[-5];
            flg = 0;
            if (row == Cnf_mode_naw)
            {
                Cnf_work[Cnf_st[row].Moji_tbl_top + Cnf_cur[row]].Be_flg |= CNF_BE_CURSOR;
                rgb = 0x2C808080;
                if ((pc->Be_flg & CNF_BE_DIM) != 0)
                {
                    rgb = 0x2EA07070;
                }
                if (SysFlag(SYS_WESTERN_VER) && (pc == &Cnf_work[CNF_SPR_AIM_MANUAL]))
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
                if ((pc->Be_flg & CNF_BE_PULSE) != 0)
                {
                    rgb = B_rgb;
                }
                if ((pc->Be_flg & CNF_BE_BLUE) != 0)
                {
                    rgb = 0x2EFF5858;
                }
                flg = ((Cnf_status & CNF_STAT_HIDE_ROW) == 0) ? 0x7F80 : 0;
            }
            else
            {
                if (row > CNF_ROW_RES)
                {
                    rgb = 0x2C606060;
                    flg = 0x7FC0;
                    if (G.Cbuf_id != 0)
                    {
                        // scrolling rows (7 moves right, 8 left, with wrap), stepped only when Cbuf_id is nonzero
                        if (row == CNF_ID_SCRL_TOP)
                        {
                            ps[-1]++;
                            if (ps[-1] > 0x168)
                            {
                                ps[-1] = -0x77;
                            }
                        }
                        if (pb[-5] == CNF_ID_SCRL_BTM)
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
    SHORT x1;           // bottom-right screen x of the digit quad
    SHORT y2;           // bottom-right screen y of the digit quad
    UCHAR u1;           // bottom-right texel x of the digit
    UCHAR v2;           // bottom-right texel y of the digit
    INT i;              // digit slot in Suuji[], pos_x[] and pos_y[], counts down from 5
    P_XY* uv;           // Cnf_char entry of the digit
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
    USHORT lrgb_file[CNF_TIM_NUM] = { PADDU_TIM, COLOR_TIM, PADDDSU_TIM };  // TIM file numbers
    ULONG ret;          // Cd_read result; never 0xFFFFFFFF
    // the bytes after the NUL are alignment padding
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

    ret = Cd_read((UINT)lrgb_file[Cnf_lit], SCRL_BUF, CD_READ_VSYNC, (UCHAR*)color_tim_ld_mess);
    if (ret == 0xFFFFFFFF)
    {
        Cnf_debug |= CNF_DBG_CD_READ;
    }
    Cnf_r_no = CNF_STATE_FADE_IN_WAIT;
}

VOID Config_suuji(INT channel, UINT vol, INT option)
{
    INT spr_idx;    // Cnf_work index of this channel's "OFF" sprite
    INT on;         // Be_flg value that shows that sprite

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
        if (channel != CNF_SUUJI_BGM)
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + CNF_SND_SE_ZERO;
        }
        else
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + CNF_SND_BGM_ZERO;
        }
        Cnf_work[spr_idx].Be_flg = CNF_BE_HIDE;
    }
    else
    {
        Suuji[channel] = 0xFF;
        Suuji[channel + 1] = 0xFF;
        Suuji[channel + 2] = 0xFF;
        if (channel != CNF_SUUJI_BGM)
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + CNF_SND_SE_ZERO;
            on = CNF_BE_ON;
        }
        else
        {
            spr_idx = Cnf_st[option].Moji_tbl_top + CNF_SND_BGM_ZERO;
            on = CNF_BE_ON;
        }
        Cnf_work[spr_idx].Be_flg = on;
    }
}
