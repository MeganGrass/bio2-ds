/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\CONFIG.C
 */

#include "DEF\TYPES.H"
#include "ROOM.H"
#include <ASM.H>
#include <LIBCD.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <STDLIB.H>
#include <STRINGS.H>
#include "CONFIG.H"
#include "PAD.H"
#include "SND.H"
#include "MAIN.H"
#include "CD.H"
#include "ESP_R.H"
#include "MONITOR.H"
#include "SCE1.H"
#include "SELECT.H"
#include "ST_SUB00.H"
#include "DOOR.H"
#include "PLAYER.H"
#include "PL_WEP.H"
#include "SCE2.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"

#define CNF_SE(id) Snd_se_stad((id), (VECTOR*)0)


// first sprite (Cnf_spr index) and sprite count of each option row
MODE Cnf_st[CNF_ROW_COUNT] =
{
    { 0x00, 14 },   // 0 //
    { 0x0E, 25 },   // 1 //
    { 0x27,  5 },   // 2 //
    { 0x2C, 16 },   // 3 //
    { 0x3C,  2 },   // 4 //
    { 0x3E,  6 },   // 5 //
};

// glyph u, v, w, h in the CONFIG TIM page; 72 glyphs
UCHAR Cnf_uv[72][4] =
{
    { 0x00, 0x00, 13, 14 }, // 0 //
    { 0x0F, 0x00, 13, 14 }, // 1 //
    { 0x1D, 0x00, 13, 14 }, // 2 //
    { 0x2B, 0x00, 13, 14 }, // 3 //
    { 0x3A, 0x00, 11, 14 }, // 4 //
    { 0x47, 0x00, 11, 14 }, // 5 //
    { 0x54, 0x00, 14, 14 }, // 6 //
    { 0xE1, 0x0E, 12, 14 }, // 7 //
    { 0x66, 0x00,  6, 14 }, // 8 //
    { 0x70, 0x00, 13, 14 }, // 9 //
    { 0x7F, 0x00, 11, 14 }, // 10 //
    { 0x8C, 0x00, 14, 14 }, // 11 //
    { 0x9A, 0x00, 13, 14 }, // 12 //
    { 0xA8, 0x00, 14, 14 }, // 13 //
    { 0xB7, 0x00, 11, 14 }, // 14 //
    { 0xC5, 0x00, 13, 14 }, // 15 //
    { 0xD4, 0x00, 10, 14 }, // 16 //
    { 0xE1, 0x00, 12, 14 }, // 17 //
    { 0xEE, 0x00, 13, 14 }, // 18 //
    { 0x00, 0x0E, 14, 14 }, // 19 //
    { 0x0E, 0x0E, 14, 14 }, // 20 //
    { 0x1C, 0x0E, 14, 14 }, // 21 //
    { 0x2A, 0x0E, 14, 14 }, // 22 //
    { 0x38, 0x0E, 14, 14 }, // 23 //
    { 0x46, 0x0E, 14, 14 }, // 24 //
    { 0x54, 0x0E, 14, 14 }, // 25 //
    { 0x62, 0x0E, 14, 14 }, // 26 //
    { 0x70, 0x0E, 14, 14 }, // 27 //
    { 0x7E, 0x0E, 14, 14 }, // 28 //
    { 0x8C, 0x0E, 14, 14 }, // 29 //
    { 0x9A, 0x0E, 14, 14 }, // 30 //
    { 0xA8, 0x0E, 14, 14 }, // 31 //
    { 0xB6, 0x0E, 14, 14 }, // 32 //
    { 0xC6, 0x0E,  8, 14 }, // 33 //
    { 0xF0, 0x0E, 10, 14 }, // 34 //
    { 0x20, 0x30, 14, 14 }, // 35 //
    { 0xF0, 0x0E, 10, 14 }, // 36 //
    { 0xD3, 0x0F, 11, 14 }, // 37 //
    { 0xA4, 0x30, 90, 14 }, // 38 //
    { 0x28, 0x20, 72, 16 }, // 39 //
    { 0x37, 0x30, 41, 16 }, // 40 //
    { 0x70, 0x20, 72, 16 }, // 41 //
    { 0x70, 0x30, 72, 16 }, // 42 //
    { 0x00, 0x20, 14, 14 }, // 43 //
    { 0x0E, 0x20, 14, 14 }, // 44 //
    { 0x00, 0x30, 14, 14 }, // 45 //
    { 0x0E, 0x30, 14, 14 }, // 46 //
    { 0xB8, 0x20, 71, 16 }, // 47 //
    { 0xB8, 0x30, 71, 16 }, // 48 //
    { 0x94, 0x20,  2,  5 }, // 49 //
    { 0x94, 0x20,  2,  1 }, // 50 //
    { 0x94, 0x20,  2,  3 }, // 51 //
    { 0x1C, 0x38, 64,  8 }, // 52 //
    { 0x1C, 0x38, 42,  8 }, // 53 //
    { 0x1C, 0x38, 20,  8 }, // 54 //
    { 0x60, 0x30, 13, 14 }, // 55 //
    { 0x00, 0x40, 64, 48 }, // 56 //
    { 0x00, 0x70, 64, 48 }, // 57 //
    { 0x00, 0xA0, 64, 48 }, // 58 //
    { 0x40, 0x40, 64, 48 }, // 59 //
    { 0x40, 0x70, 64, 48 }, // 60 //
    { 0x40, 0xA0, 64, 48 }, // 61 //
    { 0x80, 0x40, 64, 48 }, // 62 //
    { 0x80, 0x70, 64, 48 }, // 63 //
    { 0x80, 0xA0, 62, 46 }, // 64 //
    { 0x00, 0xD0, 62, 46 }, // 65 //
    { 0xC0, 0x70, 62, 46 }, // 66 //
    { 0x40, 0xD0, 62, 46 }, // 67 //
    { 0xC0, 0xA0, 62, 46 }, // 68 //
    { 0x80, 0xD0, 62, 46 }, // 69 //
    { 0xC0, 0x40, 62, 46 }, // 70 //
    { 0xC0, 0xD0, 62, 46 }  // 71 //
};

// flags, row, otz, glyph sequence, x, y; rows 6-8 are the background tiles and the scrolling marquee rows
CNF_SPR Cnf_spr[CNF_SPR_COUNT] =
{
    { 0x27, 0, 10, 0x11,   37,  77 },   // 0 //
    { 0x05, 0, 10, 0x37,   37,  95 },   // 1 //
    { 0x05, 0, 10, 0x12,   37, 113 },   // 2 //
    { 0x05, 0, 10, 0x13,   37, 131 },   // 3 //
    { 0x05, 0, 10, 0x14,   37, 149 },   // 4 //
    { 0x05, 0, 10, 0x15,   37, 174 },   // 5 //
    { 0x40, 0, 10, 0x1A,  206,  77 },   // 6 //
    { 0x40, 0, 10, 0x1B,  206,  77 },   // 7 //
    { 0x40, 0, 10, 0x1C,  206,  77 },   // 8 //
    { 0x40, 0, 10, 0x16,  210, 113 },   // 9 //
    { 0x40, 0, 10, 0x17,  176, 113 },   // 10 //
    { 0x40, 0, 10, 0x38,  234,  95 },   // 11 //
    { 0x40, 0, 10, 0x1E,  226,  95 },   // 12 //
    { 0x01, 0, 10, 0x10,  125,  51 },   // 13 //
    { 0x40, 1, 10, 0x1A,  195,  20 },   // 14 //
    { 0x40, 1, 10, 0x1B,  195,  20 },   // 15 //
    { 0x40, 1, 10, 0x1C,  195,  20 },   // 16 //
    { 0x05, 1, 10, 0x15,  209,  37 },   // 17 //
    { 0x00, 1, 10, 0x28,  181,  20 },   // 18 //
    { 0x01, 1, 11, 0x29,  181,  20 },   // 19 //
    { 0x00, 1, 10, 0x2A,  270,  20 },   // 20 //
    { 0x01, 1, 11, 0x2B,  270,  20 },   // 21 //
    { 0x00, 1, 10, 0x2D,   31,  89 },   // 22 //
    { 0x00, 1, 10, 0x27,  239, 137 },   // 23 //
    { 0x00, 1, 10, 0x26,  202, 157 },   // 24 //
    { 0x00, 1, 10, 0x24,  202, 117 },   // 25 //
    { 0x00, 1, 10, 0x25,  181, 137 },   // 26 //
    { 0x00, 1, 10, 0x2D,   31,  89 },   // 27 //
    { 0x00, 1, 10, 0x27,  239, 137 },   // 28 //
    { 0x00, 1, 10, 0x26,  202, 157 },   // 29 //
    { 0x00, 1, 10, 0x24,  202, 117 },   // 30 //
    { 0x00, 1, 10, 0x2C,  164, 137 },   // 31 //
    { 0x00, 1, 10, 0x30,   50,  91 },   // 32 //
    { 0x00, 1, 10, 0x27,  239, 137 },   // 33 //
    { 0x00, 1, 10, 0x26,  202, 157 },   // 34 //
    { 0x00, 1, 10, 0x24,  202, 117 },   // 35 //
    { 0x00, 1, 10, 0x25,  181, 137 },   // 36 //
    { 0x00, 1, 10, 0x2F,  123,  91 },   // 37 //
    { 0x00, 1, 10, 0x2E,  136,  91 },   // 38 //
    { 0x05, 2, 10, 0x38,  111, 110 },   // 39 //
    { 0x05, 2, 10, 0x1E,  180, 110 },   // 40 //
    { 0x05, 2, 10, 0x15,  138, 167 },   // 41 //
    { 0x01, 2, 10, 0x21,  154, 110 },   // 42 //
    { 0x01, 2, 10, 0x37,  108,  51 },   // 43 //
    { 0x05, 3, 10, 0x16,   37,  83 },   // 44 //
    { 0x05, 3, 10, 0x18,   37, 108 },   // 45 //
    { 0x05, 3, 10, 0x19,   37, 131 },   // 46 //
    { 0x05, 3, 10, 0x15,   37, 167 },   // 47 //
    { 0x05, 3, 10, 0x17,  176,  83 },   // 48 //
    { 0x00, 3, 10, 0x1E,  209, 108 },   // 49 //
    { 0x00, 3, 10, 0x1E,  209, 131 },   // 50 //
    { 0x00, 3, 10, 0x28,  192, 108 },   // 51 //
    { 0x01, 3, 11, 0x29,  192, 108 },   // 52 //
    { 0x00, 3, 10, 0x2A,  248, 108 },   // 53 //
    { 0x01, 3, 11, 0x2B,  248, 108 },   // 54 //
    { 0x00, 3, 10, 0x28,  192, 131 },   // 55 //
    { 0x01, 3, 11, 0x29,  192, 131 },   // 56 //
    { 0x00, 3, 10, 0x2A,  248, 131 },   // 57 //
    { 0x01, 3, 11, 0x2B,  248, 131 },   // 58 //
    { 0x01, 3, 10, 0x12,  128,  51 },   // 59 //
    { 0x05, 4, 10, 0x15,  250, 202 },   // 60 //
    { 0x01, 4, 10, 0x13,   74,  38 },   // 61 //
    { 0x05, 5, 10, 0x22,  180, 122 },   // 62 //
    { 0x05, 5, 10, 0x20,  111, 122 },   // 63 //
    { 0x05, 5, 10, 0x15,  138, 167 },   // 64 //
    { 0x01, 5, 10, 0x36,   72,  94 },   // 65 //
    { 0x01, 5, 10, 0x21,  154, 122 },   // 66 //
    { 0x01, 5, 10, 0x14,  131,  51 },   // 67 //
    { 0x01, 6, 20, 0x00,   32,  72 },   // 68 //
    { 0x01, 6, 20, 0x01,   32, 120 },   // 69 //
    { 0x01, 6, 20, 0x02,   96,  72 },   // 70 //
    { 0x01, 6, 20, 0x03,   96, 120 },   // 71 //
    { 0x01, 6, 20, 0x04,  160,  72 },   // 72 //
    { 0x01, 6, 20, 0x05,  160, 120 },   // 73 //
    { 0x01, 6, 20, 0x06,  224,  72 },   // 74 //
    { 0x01, 6, 20, 0x07,  224, 120 },   // 75 //
    { 0x01, 7, 20, 0x08, -120,   0 },   // 76 //
    { 0x01, 7, 20, 0x09,  -60,   0 },   // 77 //
    { 0x01, 7, 20, 0x0A,    0,   0 },   // 78 //
    { 0x01, 7, 20, 0x0B,   60,   0 },   // 79 //
    { 0x01, 7, 20, 0x08,  120,   0 },   // 80 //
    { 0x01, 7, 20, 0x09,  180,   0 },   // 81 //
    { 0x01, 7, 20, 0x0A,  240,   0 },   // 82 //
    { 0x01, 7, 20, 0x0B,  300,   0 },   // 83 //
    { 0x01, 8, 20, 0x0C, -120, 191 },   // 84 //
    { 0x01, 8, 20, 0x0D,  -60, 191 },   // 85 //
    { 0x01, 8, 20, 0x0E,    0, 191 },   // 86 //
    { 0x01, 8, 20, 0x0F,   60, 191 },   // 87 //
    { 0x01, 8, 20, 0x0C,  120, 191 },   // 88 //
    { 0x01, 8, 20, 0x0D,  180, 191 },   // 89 //
    { 0x01, 8, 20, 0x0E,  240, 191 },   // 90 //
    { 0x01, 8, 20, 0x0F,  300, 191 }    // 91 //
};

// glyph sequences (Cnf_uv ids), each ended by 0xFF; one sequence per line
UCHAR Mojiretu[235] =
{
    0x38, 0xFF,
    0x39, 0xFF,
    0x3A, 0xFF,
    0x3B, 0xFF,
    0x3C, 0xFF,
    0x3D, 0xFF,
    0x3E, 0xFF,
    0x3F, 0xFF,
    0x40, 0xFF,
    0x41, 0xFF,
    0x42, 0xFF,
    0x43, 0xFF,
    0x44, 0xFF,
    0x45, 0xFF,
    0x46, 0xFF,
    0x47, 0xFF,
    0x0D, 0x0E, 0x11, 0x08, 0x0D, 0x0C, 0xFF,
    0x09, 0x04, 0x16, 0x37, 0x02, 0x0D, 0x0C, 0x05, 0x08, 0x06, 0x21, 0xFF,
    0x10, 0x0D, 0x12, 0x0C, 0x03, 0xFF,
    0x0B, 0x0D, 0x0C, 0x08, 0x11, 0x0D, 0x0F, 0x37, 0x00, 0x03, 0x22, 0x12, 0x10, 0x11, 0xFF,
    0x0F, 0x04, 0x10, 0x04, 0x11, 0xFF,
    0x04, 0x15, 0x08, 0x11, 0xFF,
    0x10, 0x11, 0x04, 0x0F, 0x04, 0x0D, 0xFF,
    0x0B, 0x0D, 0x0C, 0x00, 0x12, 0x0F, 0x00, 0x0A, 0xFF,
    0x01, 0x06, 0x0B, 0x21, 0x13, 0x0D, 0x0A, 0xFF,
    0x10, 0x04, 0x21, 0x13, 0x0D, 0x0A, 0xFF,
    0x11, 0x16, 0x0E, 0x04, 0x37, 0x00, 0xFF,
    0x11, 0x16, 0x0E, 0x04, 0x37, 0x01, 0xFF,
    0x11, 0x16, 0x0E, 0x04, 0x37, 0x02, 0xFF,
    0x0D, 0x09, 0xFF,
    0x0D, 0x05, 0x05, 0xFF,
    0x02, 0x00, 0x0C, 0x02, 0x04, 0x0A, 0xFF,
    0x16, 0x04, 0x10, 0xFF,
    0x23, 0xFF,
    0x0C, 0x0D, 0xFF,
    0x06, 0xFF,
    0x27, 0xFF,
    0x28, 0xFF,
    0x29, 0xFF,
    0x2A, 0xFF,
    0x2B, 0xFF,
    0x2C, 0xFF,
    0x2D, 0xFF,
    0x2E, 0xFF,
    0x2F, 0xFF,
    0x30, 0xFF,
    0x00, 0x12, 0x11, 0x0D, 0xFF,
    0x0B, 0x00, 0x0C, 0x12, 0x00, 0x0A, 0xFF,
    0x00, 0x08, 0x0B, 0xFF,
    0x34, 0xFF,
    0x35, 0xFF,
    0x36, 0xFF,
    0x26, 0xFF,
    0x07, 0xFF,
    0x0F, 0x04, 0x10, 0x04, 0x11, 0x37, 0x11, 0x07, 0x04, 0x37, 0x06, 0x00, 0x0B, 0x04, 0x25, 0xFF,
    0x13, 0x08, 0x01, 0x0F, 0x00, 0x11, 0x08, 0x0D, 0x0C, 0xFF,
    0x0D, 0x0C, 0xFF
};

ULONG Botan_offset[3] = { 0xFFFE801F, 0xFFFE83E0, 0xFFFF7800 };   // key-config sprite visibility bits, one word per Key_idx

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

ULONG Cnf_unused_word = 0xAA867000;   // no code reads this; value is from the retail image

UCHAR Cnf_status;   // screen flags (bit 3 = partial fade)
UCHAR Bak_cut;      // Cut_no saved on entry
UCHAR Cnf_fo_frame; // fade toggle
UCHAR Cnf_se_chg_x; // volume step, 1 or 10 while held
UCHAR Cnf_se_ctr_c; // frames the volume key has been held
UCHAR Cnf_lit;      // LRGB file index
UCHAR Cnf_cur[3] RAM_SECTION("CONFIG.curs") = {0, 0, 0};
UCHAR Cnf_cursorx0 RAM_SECTION("CONFIG.curs") = 0;   // row 3 cursor
UCHAR Cnf_cursorx1 RAM_SECTION("CONFIG.curs") = 0;   // row 4 cursor
UCHAR Cnf_cursorx2 RAM_SECTION("CONFIG.curs") = 0;   // row 5 cursor; also Cnf_cdd, the key-config working copy
UCHAR Cnf_mode_naw RAM_SECTION("CONFIG.curs") = 0;   // current option row (0-5)
UCHAR Cnf_cheat_sw RAM_SECTION("CONFIG.curs") = 0;   // counts pad bit 0x80 presses while bit 8 is held
UCHAR Cnf_scrl_old RAM_SECTION("CONFIG.curs") = 0;   // saved Main.Scrl_type
UCHAR Cnf_kido RAM_SECTION("CONFIG.curs") = 0;       // animation counter
UCHAR Cnf_ecltpad[4] RAM_SECTION("CONFIG.curs") = {0, 0, 0, 0};   // alignment padding
USHORT Cnf_eclt[512] RAM_SECTION("CONFIG.curs") = {0};   // second CLUT row of CONFIG.TIM, 256 x 2 pixels
UCHAR Cnf_r_no RAM_SECTION("CONFIG.curs") = 0;       // state index (0-5), dispatched by Config_tblj
UCHAR Cnf_pad_md_sw RAM_SECTION("CONFIG.curs") = 0;  // copy of Pad_device_now
UCHAR Cnf_mode_next RAM_SECTION("CONFIG.curs") = 0;  // pending option / mode
UCHAR Cnf_rgbpad RAM_SECTION("CONFIG.curs") = 0;     // alignment padding
ULONG B_rgb RAM_SECTION("CONFIG.curs") = 0;          // pulse colour (RGBC)
VOID* pBak_light RAM_SECTION("CONFIG.curs") = (VOID*)0;   // saved pRoom->pLight
UCHAR Cnf_debug RAM_SECTION("CONFIG.tail1") = 0;     // load error bits
POLY_FT4 Cnf_Oprim[2][120] RAM_SECTION("CONFIG.tail2") = {0};   // double buffer, one 120-primitive list per display buffer
UCHAR Suuji[6] RAM_SECTION("CONFIG.tail3") = {0};    // volume digit glyph ids
VOID* pOprim RAM_SECTION("CONFIG.tail4") = (VOID*)0; // current prim pointer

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
    volatile INT Rsv[2];   // retail reserves 8 more bytes of locals; never read
    ULONG fade_st;
    // retail reserves sp+0x10..0x17, never read

    fade_st = Fade_status(0);
    if (fade_st != 0)
    {
        Fade_set(0x200, 0, 7, 1);
        Cnf_r_no = 1;
        Cnf_status &= 0xF7;
    }
}

VOID Config_fade_out_set(VOID)
{
    RECT rect;

    if ((Cnf_status & 8) != 0)
    {
        Fade_set(0x200, 0xC00, 7, 1);
        if (Cnf_mode_next != 4 && Cnf_mode_naw != 4 && Cnf_mode_next != 1 && Cnf_mode_naw != 1)
        {
            *(ULONG*)&rect.x = 0x300000;
            *(ULONG*)&rect.w = 0x8F0140;
            Fade_adjust(0, 0, 0xFFFFFF, &rect);
        }
        else
        {
            Fade_adjust(0, 0, 0xFFFFFF, NULL);
        }
    }
    else
    {
        Fade_set(0x200, 0x1800, 7, 1);
        Fade_adjust(0, 0, 0xFFFFFF, NULL);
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
    RECT rect;

    if (Fade_status(0) == 0)
    {
        return;
    }

    CNF_GET_SPR(Cnf_mode_naw, Cnf_cur[Cnf_mode_naw]).Be_flg = 5;

    if ((Cnf_status & 8) != 0)
    {
        Fade_set(0x200, -0xC00, 7, 1);

        if (Cnf_mode_next == 1 || Cnf_mode_naw == 1 || Cnf_mode_next == 4 || Cnf_mode_naw == 4)
        {
            if (Cnf_mode_next == 4 || Cnf_mode_next == 1)
            {
                // leave to the colour-TIM reload (state 5)
                Bg_set_mode(2, 0);
                Cnf_status |= 1;
                Bg_set_mode(0, 0);
                if (Cnf_mode_next == 4)
                {
                    Cnf_lit = 1;
                }
                else
                {
                    if (Cnf_pad_md_sw == 7)
                    {
                        Cnf_lit = 2;
                    }
                    if (Cnf_pad_md_sw == 4)
                    {
                        Cnf_lit = 0;
                    }
                }
                Cnf_r_no = 5;
            }
            else
            {
                // back to the option list with the mode bit cleared
                Bg_set_mode(2, 0);
                Cnf_r_no = 0;
                Cnf_status &= 0xFE;
            }
            Fade_adjust(0, 0x7FFF, 0xFFFFFF, NULL);
        }
        else
        {
            // sub-screen case: stay on the same option screen, just return to state 0
            *(ULONG*)&rect.x = 0x300000;
            *(ULONG*)&rect.w = 0x8F0140;
            Fade_adjust(0, 0x7FFF, 0xFFFFFF, &rect);
            Cnf_r_no = 0;
        }
        Cnf_mode_naw = Cnf_mode_next;
    }
    else
    {
        Fade_set(0x200, 0, 7, 1);
        Fade_adjust(0, 0x7FFF, 0, NULL);
        Cnf_r_no = 4;
    }
}

VOID Config_init(VOID)
{
    RECT rect0;
    RECT rect1;
    TIM_IMAGE tim_image;
    TIM_IMAGE* ptim;
    UCHAR cbuf_save;

    Cnf_debug = 0;
    Task_suspend(0);
    Bg_set_mode(2, 0);

    cbuf_save = G.Cbuf_id;
    G.Cbuf_id = 0;
    Fade_adjust(0, 0x7FFF, 0, NULL);
    G.Cbuf_id = 1;
    Fade_adjust(0, 0x7FFF, 0, NULL);

    G.Cbuf_id = cbuf_save;
    Cnf_scrl_old = Main.Scrl_type;
    Main.Scrl_type = 0;

    Pad_rep_set(0xF00C, 0x40C);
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

    if ((G.Sound_mode & 0x20) != 0)
    {
        Cnf_status = 0x20;
    }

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

    ptim = (TIM_IMAGE*)Cd_read(CONFIG_TIM, (ULONG*)0x80198000, 1, (UCHAR*)"CONFIG_TIM_LD");
    if ((LONG)ptim == -1)
    {
        Cnf_debug |= 1;
    }

    if (OpenTIM((ULONG*)0x80198000) != 0)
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

    while (Pad_device_now == 0)
    {
        Task_sleep(1);
    }

    Cnf_pad_md_sw = Pad_device_now;
    Fade_set(0x200, -0x1800, 7, 1);
}

VOID Config_exit(VOID)
{
    ULONG ret;
    RECT rect0;
    TIM_IMAGE tim_image;   // unused; retail reserves sp+0x18..0x2B for it

    ret = Cd_read(CORE01_TIM, (ULONG*)0x80198000, 1, (UCHAR*)"CORE01_TIM_LD");
    Bg_set_mode(2, 0);

    if (ret == 0xFFFFFFFF)
    {
        Cnf_debug |= 1;
    }

    *(ULONG*)&rect0.x = 0x1000380;
    *(ULONG*)&rect0.w = 0x1000080;
    LoadImage(&rect0, (ULONG*)0x80198000);
    DrawSync(0);

    *(ULONG*)&rect0.x = 0x1FE0000;
    *(ULONG*)&rect0.w = 0x20100;
    LoadImage(&rect0, (ULONG*)Cnf_eclt);
    DrawSync(0);

    Main.Scrl_type = Cnf_scrl_old;

    if ((Cnf_status & 0x10) != 0)
    {
        G.System_flg |= SYS_RESET;
    }

    // retail stores G.Sound_mode after each of the two tests
    if ((G.SaveData.Weapon_mugen & 1) != 0)
    {
        G.Sound_mode |= 0x40;
    }
    else
    {
        G.Sound_mode &= 0xBF;
    }

    if ((G.SaveData.Weapon_mugen & 0xFFFFDF00) != 0)
    {
        G.Sound_mode |= 0x20;
    }
    else
    {
        G.Sound_mode &= 0xDF;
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
        Bg_set_mode(0, 0);
    }

    Task_signal(0);
    Task_exit();
}

VOID Config_padd_main(VOID)
{
    if ((Cnf_status & 0xC) == 0)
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
    MODE* pSt1;

    if ((G.Key_trg & KEY_CANCEL) != 0)
    {
        Cnf_r_no = 2;
        Cnf_status |= 4;
        CNF_SE(SOUND_CORE_CANCEL);
    }
    else if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        if (Cnf_cur[Cnf_mode_naw] == 5)
        {
            Cnf_r_no = 2;
            Cnf_status |= 4;
            CNF_SE(SOUND_CORE_CANCEL);
        }
        else
        {
            Cnf_r_no = 2;
            Cnf_status |= 8;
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
                if ((G.SaveData.Weapon_mugen & 1) != 0)
                {
                    Cnf_status |= 0x40;
                }
                else
                {
                    Cnf_status &= 0xBF;
                }
                pSt1 = &Cnf_st[1];
                Cnf_cdd = Cnf_cur[1] = G.SaveData.Key_idx;   // retail: Cnf_cursorx2 = Cnf_cur[1] = G.Key_idx (one chained assignment, not two)
                Cnf_spr[pSt1->Moji_tbl_top + 0].Be_flg = 0;
                Cnf_spr[pSt1->Moji_tbl_top + 1].Be_flg = 0;
                Cnf_spr[pSt1->Moji_tbl_top + 2].Be_flg = 0;
                Cnf_spr[pSt1->Moji_tbl_top + Cnf_cdd].Be_flg = 5;
                while (Pad_device_now == 0)
                {
                    Task_sleep(1);
                }
                Cnf_pad_md_sw = Pad_device_now;
                return;

            case 2:
                // sound-type sub-option (stereo / mono)
                if ((G.Sound_mode & 0x80) != 0)
                {
                    CNF_GET_SPR(2, 0).Be_flg = 5;
                    CNF_GET_SPR(2, 1).Be_flg = 1;
                    Cnf_cur[Cnf_mode_next] = 1;
                    Cnf_status |= 0x80;
                }
                else
                {
                    CNF_GET_SPR(2, 0).Be_flg = 1;
                    CNF_GET_SPR(2, 1).Be_flg = 5;
                    Cnf_cur[Cnf_mode_next] = 0;
                    Cnf_status &= 0x7F;
                }
                return;

            case 3:
                // volume sub-screen: show both volume values
                Cnf_se_chg_x = 1;
                Cnf_se_ctr_c = 0;
                Config_suuji(0, Volume_Bgm, Cnf_mode_next);
                Config_suuji(3, Volume_Se, Cnf_mode_next);
                if ((G.Sound_mode & 1) != 0)
                {
                    Cnf_cur[Cnf_mode_next] = 4;
                    return;
                }
                // stereo off: falls through to the cursor reset of cases 4 and 5
            case 4:
            case 5:
                Cnf_cur[Cnf_mode_next] = 0;
                return;
            }
        }
    }
    else
    {
        // cursor move (left / right) on the option list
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
        // held Select (0x8) with the cheat code button (0x80) counts up
        if ((G.Padd & 8) != 0 && G.Padd_trg == 0x80)
        {
            Cnf_cheat_sw++;
            if (Cnf_cheat_sw < 10)
            {
                return;
            }
            if ((Cnf_status & 0x20) != 0)
            {
                Cnf_status &= 0xDF;
                G.SaveData.Weapon_mugen &= 0x20FF;
            }
            else
            {
                Cnf_status |= 0x20;
                G.SaveData.Weapon_mugen |= 0xFFFFDF00;
                CNF_SE(SOUND_CORE_CONFIRM);
            }
            Cnf_cheat_sw = 0;
            return;
        }
        if ((G.Padd & 8) == 0 || G.Padd_trg != 0)
        {
            Cnf_cheat_sw = 0;
        }
    }

    // pad type changed underneath us (controller plugged / unplugged): reopen the key-config screen;
    // an unchanged, connected pad type is stored back
    if (Cnf_pad_md_sw == Pad_device_now)
    {
        if (Pad_device_now != 0)
        {
            Cnf_pad_md_sw = Pad_device_now;
        }
    }
    else if (Pad_device_now != 0)
    {
        Cnf_r_no = 2;
        Cnf_status |= 8;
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
        Cnf_status |= 8;
        CNF_SE(SOUND_CORE_CANCEL);
        return;
    }

    if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        // accept: store the selected key-config index and the stereo bit
        if (Cnf_cdd == 2)
        {
            G.SaveData.Weapon_mugen &= 0xFFFFFFFE;
        }
        else
        {
            G.SaveData.Weapon_mugen |= 1;
        }
        Cnf_r_no = 2;
        B_rgb = 0x2C808080;
        Cnf_kido = 0;
        Cnf_mode_next = 0;
        Cnf_status |= 8;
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

    // arrow sprite updates (always run when the key block above is skipped)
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
        Cnf_status |= 8;
        CNF_SE(SOUND_CORE_CANCEL);
    }
    else if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        if ((Cnf_status & 0x80) != 0)
        {
            G.Sound_mode |= 0x80;
        }
        else
        {
            Pad_vib_set0(0xF, 0);
            Pad_vib_set1(0xF, 0xFF, 0);
            G.Sound_mode &= 0x7F;
        }
        CNF_SE(SOUND_CORE_CONFIRM);
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= 8;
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
                if ((Cnf_status & 0x80) != 0)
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
                    Cnf_status |= 0x80;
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
                    Cnf_status &= 0x7F;
                    CNF_SE(SOUND_CORE_CURSOR);
                }
                Cnf_cur[Cnf_mode_naw] = 0;
            }
        }
    }
}

VOID Config_padd_snd(VOID)
{
    UCHAR cur_now;
    ULONG mode;

    Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
    Config_suuji(3, Volume_Se, Cnf_mode_naw);

    // cancel (Triangle), or Circle on the exit entry
    if ((G.Key_trg & KEY_CANCEL) != 0 || ((G.Key_trg & KEY_CONFIRM) != 0 && Cnf_cur[Cnf_mode_naw] == 3))
    {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= 8;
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
                mode &= 0xFE;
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
                // Seq_no is sign-extended (retail lb), so a closed slot passes -1.
                // The volume is a signed INT division by 100 (mult/sra).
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
                mode &= 0xFE;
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
                mode |= 1;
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
                mode |= 1;
                G.Sound_mode = mode;
                Snd_sys_stereo(mode);
                CNF_SE(SOUND_CORE_CURSOR);
                break;
            }
        }
    }

    // arrow sprite updates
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
        Cnf_status |= 8;
        Main.Scrl_type = Main.Scrl_type;   // retail reloads and stores it back unchanged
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
        Cnf_status |= 8;
        CNF_SE(SOUND_CORE_CANCEL);
    }
    else if ((G.Key_trg & KEY_CONFIRM) != 0)
    {
        CNF_SE(SOUND_CORE_CONFIRM);
        if (Cnf_cur[Cnf_mode_naw] == 1)
        {
            Cnf_r_no = 2;
            Cnf_status |= 0x10;
        }
        else
        {
            Cnf_r_no = 2;
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Cnf_mode_next = 0;
            Cnf_status |= 8;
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
    UINT r0;
    UINT base1;

    switch (Cnf_mode_naw)
    {
    case 0:
        Cnf_spr[6].Be_flg = 0x40;
        Cnf_spr[7].Be_flg = 0x40;
        Cnf_spr[8].Be_flg = 0x40;
        Cnf_spr[9].Be_flg = 0x40;
        Cnf_spr[10].Be_flg = 0x40;
        Cnf_spr[11].Be_flg = 0x40;
        Cnf_spr[12].Be_flg = 0x40;
        Cnf_spr[G.SaveData.Key_idx + 6].Be_flg = 0x41;
        Cnf_spr[(G.Sound_mode & 1) + 9].Be_flg = 0x41;
        Cnf_spr[(G.Sound_mode >> 7) + 0xB].Be_flg = 0x41;
        break;
    case 1:
        base1 = Cnf_st[1].Moji_tbl_top + 8;
        r0 = 0x11;
        do
        {
            r0--;
            Cnf_spr[base1 + r0].Be_flg = 0;
            Cnf_spr[base1 + r0].Be_flg =
                (UCHAR)((Botan_offset[Cnf_cdd] >> r0) & 1);
        } while (r0 != 0);
        break;
    case 2:
        if ((Cnf_status & 0x80) != 0)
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
            if ((G.Sound_mode & 1) != 0)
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
    UINT row;
    UINT cnt;
    UINT glyph;
    UCHAR otz;
    UCHAR u1, v2;
    USHORT flg;
    ULONG rgb;
    SHORT px;
    SHORT py;
    SHORT x1;
    SHORT y2;
    UCHAR* uv;
    UCHAR* pChars;
    CNF_SPR* pc;
    SHORT* ps;
    UCHAR* pb;
    POLY_FT4* p;

    pc = Cnf_spr;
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
        ps = &pc->Ofs_y;   // retail addresses the row, otz, glyph, x and y fields through one pointer at the y field
        pb = (UCHAR*)ps;
        if ((pc->Be_flg & 1) != 0)
        {
            row = pb[-5];
            flg = 0;
            if (row == Cnf_mode_naw)
            {
                Cnf_spr[Cnf_st[row].Moji_tbl_top + Cnf_cur[row]].Be_flg |= 0x22;
                rgb = 0x2C808080;
                if ((pc->Be_flg & 4) != 0)
                {
                    rgb = 0x2EA07070;
                }
                if (((G.System_flg & SYS_ALT_DATA_SET) != 0) && (pc == &Cnf_spr[37]))
                {
                    rgb = 0x2C505050;
                }
                if ((Cnf_status & 0x20) != 0)
                {
                    if (pc == &Cnf_spr[37])
                    {
                        rgb = 0x2C0000A0;
                    }
                    if (pc == &Cnf_spr[38])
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
                flg = ((Cnf_status & 2) == 0) ? 0x7F80 : 0;
            }
            else
            {
                if (row > 5)
                {
                    rgb = 0x2C606060;
                    flg = 0x7FC0;
                    if (G.Cbuf_id != 0)
                    {
                        // scrolling marquee rows (7 right, 8 left)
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
                if ((Cnf_status & 1) != 0)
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
                    p = (POLY_FT4*)pOprim;
                    uv = Cnf_uv[*pChars];
                    u1 = uv[0] + uv[2];
                    v2 = uv[1] + uv[3];
                    x1 = px + (USHORT)uv[2];
                    y2 = py + (USHORT)uv[3];
                    SetPolyFT4(p);
                    *(ULONG*)&p->r0 = rgb;
                    p->x0 = px;
                    p->y0 = py;
                    p->u0 = uv[0];
                    p->v0 = uv[1];
                    p->clut = flg;
                    p->x1 = x1;
                    p->y1 = py;
                    p->u1 = u1;
                    p->v1 = uv[1];
                    p->tpage = 0x9E;
                    p->x2 = px;
                    p->y2 = y2;
                    p->u2 = uv[0];
                    p->v2 = v2;
                    p->x3 = x1;
                    p->y3 = y2;
                    p->u3 = u1;
                    p->v3 = v2;
                    AddPrim(G.pOt1 + otz, p);
                    px += uv[2];
                    pOprim = (POLY_FT4*)pOprim + 1;
                    pChars++;
                }
            }
        }
        pc++;
    } while (pc != &Cnf_spr[CNF_SPR_COUNT]);
}

VOID Config_suuji_trans(VOID)
{
    SHORT x1;
    SHORT y2;
    UCHAR u1;
    UCHAR v2;
    INT i;
    UCHAR* uv;
    POLY_FT4* p;

    // digit positions
    SHORT pos_x[6] = { 0xED, 0xDF, 0xD1, 0xED, 0xDF, 0xD1 };
    SHORT pos_y[6] = { 0x6C, 0x6C, 0x6C, 0x83, 0x83, 0x83 };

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
            p = (POLY_FT4*)pOprim;
            uv = Cnf_uv[Suuji[i]];
            u1 = uv[0] + uv[2];
            v2 = uv[1] + uv[3];
            x1 = pos_x[i] + (USHORT)uv[2];
            y2 = pos_y[i] + (USHORT)uv[3];
            SetPolyFT4(p);
            *(ULONG*)&p->r0 = 0x2C58A058;
            p->x0 = pos_x[i];
            p->y0 = pos_y[i];
            p->u0 = uv[0];
            p->v0 = uv[1];
            p->clut = 0x7F80;
            p->x1 = x1;
            p->y1 = pos_y[i];
            p->u1 = u1;
            p->v1 = uv[1];
            p->tpage = 0x9E;
            p->x2 = pos_x[i];
            p->y2 = y2;
            p->u2 = uv[0];
            p->v2 = v2;
            p->x3 = x1;
            p->y3 = y2;
            p->u3 = u1;
            p->v3 = v2;
            AddPrim(G.pOt1 + 10, p);
            pOprim = (POLY_FT4*)pOprim + 1;
        }
    } while (i != 0);
}

VOID Config_lrgb(VOID)
{
    USHORT lrgb_file[3] = { PADDU_TIM, COLOR_TIM, PADDDSU_TIM };   // TIM file numbers
    ULONG ret;
    // trailing 0x82 bytes are deliberate alignment padding, not garbage -- keep them
    static const UCHAR color_tim_ld_mess[16] = {'C','O','L','O','R','_','T','I','M','_','L','D','\0',0x82,0x82,0x82};

    ret = Cd_read((UINT)lrgb_file[Cnf_lit], (ULONG*)0x80198000, 0, (UCHAR*)color_tim_ld_mess);
    if (ret == 0xFFFFFFFF)
    {
        Cnf_debug |= 1;
    }
    Cnf_r_no = 0;
}

VOID Config_suuji(INT channel, UINT vol, INT option)
{
    INT spr_idx;
    INT on;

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
        Cnf_spr[spr_idx].Be_flg = 0;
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
        Cnf_spr[spr_idx].Be_flg = on;
    }
}
