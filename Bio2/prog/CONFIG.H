/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\CONFIG.H
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <LIBGS.H>
#include <LIBSND.H>
#include "DEF\TYPES.H"

struct tagMODE
{
    UCHAR Moji_tbl_top; // first sprite index of the row (index into Cnf_spr)
    UCHAR Moji_Nobj;    // number of sprites in the row
};

struct tagP_XY
{
    UCHAR Hot_x; // hotspot x
    UCHAR Hot_y; // hotspot y
    UCHAR W;     // width
    UCHAR H;     // height
};

struct tagCNF_SPR
{
    UCHAR Be_flg; // bit0 visible, bit1|bit5 selected highlight, bit2 alt colour, bit5 pulse colour (B_rgb), bit6 red colour
    UCHAR Id;     // option row that owns this sprite
    UCHAR Otz;    // ordering table depth
    UCHAR Chars;  // index of the first glyph sequence in Mojiretu[]
    SHORT Ofs_x;  // screen position x (also animated for the scroll rows)
    SHORT Ofs_y;  // screen position y
};

struct tagEDT_TABLE_WORK
{
    UCHAR id_check; // sound effect id
    UCHAR pan_prog; // pan program
    UCHAR tone_pri; // tone priority
    UCHAR monopoly; // monopoly flag
};
typedef struct tagEDT_TABLE_WORK EDT_TABLE_WORK;

struct tagSEQCTR
{
    UCHAR Flg;     // sequence state (0 idle, 2 playing, 15 fading, 0xFF closed)
    UCHAR Ctrl;    // crossfade control byte (0xFF disabled, 0 ready to fade)
    SCHAR Seq_no;  // -1 when the slot is closed
    SCHAR Vab_id;  // VAB id
    SndVolume Vol; // left/right volume
};

struct tagBGMCTR
{
    UCHAR Main; // current main-channel BGM program number
    UCHAR Sub;  // current sub-channel BGM program number
};

struct tagSEENTRY
{
    UCHAR Pri; // priority (0-7)
    UCHAR Vch; // voice channel
};

struct tagREQUEST
{
    USHORT Be_flg;  // request flags
    USHORT SENo;    // sound effect number
    SHORT Vid;      // VAB id
    SHORT Pno;      // program number
    SHORT Tno;      // tone number
    SHORT Not;      // note
    SHORT Fin;      // fine tune
    SHORT Vol;      // volume
    SHORT Vor;      // volume rate
    SHORT flg_3D;   // 3D positioning flag
    LONG Pos_x;     // 3D position x
    LONG Pos_y;     // 3D position y
    LONG Pos_z;     // 3D position z
};

#define CNF_SPR_COUNT 92
#define CNF_ROW_COUNT 6

#define CNF_GET_SPR(r, off) (Cnf_spr[Cnf_st[(r)].Moji_tbl_top + (off)])
#define Cnf_cdd Cnf_cursorx2

extern UCHAR Cnf_r_no;             // state index (0-5), dispatched by Config_tblj, see CNF_STATE_* below
extern UCHAR Cnf_pad_md_sw;        // copy of Pad_device_now
extern UCHAR Cnf_mode_next;        // pending option / mode
extern ULONG B_rgb;                // pulse colour (RGBC)
extern VOID* pBak_light;           // saved pRoom->pLight
extern UCHAR Cnf_debug;            // load error bits
extern POLY_FT4 Cnf_Oprim[2][120]; // double buffer, one 120-primitive list per display buffer
extern UCHAR Suuji[6];             // volume digit glyph ids
extern VOID* pOprim;               // current prim pointer
extern UCHAR Pad_device_now;       // port-1 pad mode from the pad driver (4 digital, 7 analog)
extern UCHAR Cnf_status;           // screen flags (bit 3 = partial fade)
extern UCHAR Bak_cut;              // Cut_no saved on entry
extern UCHAR Cnf_fo_frame;         // fade toggle
extern UCHAR Cnf_se_chg_x;         // volume step, 1 or 10 while held
extern UCHAR Cnf_se_ctr_c;         // frames the volume key has been held
extern UCHAR Cnf_lit;              // LRGB file index
extern UCHAR Cnf_cur[3];           // per-row selection, rows 0-2 only
extern UCHAR Cnf_cursorx0;         // row 3 cursor
extern UCHAR Cnf_cursorx1;         // row 4 cursor
extern UCHAR Cnf_cursorx2;         // row 5 cursor; also Cnf_cdd, the key-config working copy
extern UCHAR Cnf_mode_naw;         // current option row (0-5), dispatched by Config_padd, see CNF_ROW_* below
extern UCHAR Cnf_cheat_sw;         // counts pad bit 0x80 presses while bit 8 is held
extern UCHAR Cnf_scrl_old;         // saved Main.Scrl_type
extern UCHAR Cnf_kido;             // animation counter
extern USHORT Cnf_eclt[512];       // second CLUT row of CONFIG.TIM, 256x2 pixels
extern MODE Cnf_st[CNF_ROW_COUNT];     // first sprite index and sprite count of each option row
extern UCHAR Cnf_uv[72][4];            // glyph u, v, w, h in the CONFIG TIM page; 72 glyphs
extern CNF_SPR Cnf_spr[CNF_SPR_COUNT]; // flags, row, otz, glyph sequence, x, y
extern UCHAR Mojiretu[235];            // glyph sequences (Cnf_uv ids), each ended by 0xFF
extern ULONG Botan_offset[3];          // key-config sprite visibility bits, one word per Key_idx
extern VOID (*Config_tblj[6])(VOID);   // state jump table, indexed by Cnf_r_no
extern VOID (*Config_padd[6])(VOID);   // row jump table, indexed by Cnf_mode_naw
extern EDT_TABLE_WORK* pEdt_adr[6];    // per-bank EDT table pointers (SND.H)

// Cnf_r_no state values, named from their Config_tblj[] jump-table entry
#define CNF_STATE_FADE_IN_WAIT   0  // Config_fade_in_wait
#define CNF_STATE_MAIN           1  // Config_main
#define CNF_STATE_FADE_OUT_SET   2  // Config_fade_out_set
#define CNF_STATE_FADE_OUT_WAIT  3  // Config_fade_out_wait
#define CNF_STATE_EXIT           4  // Config_exit
#define CNF_STATE_LRGB           5  // Config_lrgb

// Cnf_mode_naw row values, named from their Config_padd[] jump-table entry
#define CNF_ROW_OPT  0  // Config_padd_opt
#define CNF_ROW_CON  1  // Config_padd_con
#define CNF_ROW_VIB  2  // Config_padd_vib
#define CNF_ROW_SND  3  // Config_padd_snd
#define CNF_ROW_CLR  4  // Config_padd_clr
#define CNF_ROW_RES  5  // Config_padd_res

/*
    overlay task entry: init once, then loop dispatching the current state
 */
VOID Config(VOID);

/*
    state 1: per-frame option input (dispatches to the padd handler)
 */
VOID Config_main(VOID);

/*
    state 0: wait for the fade-in to finish, then go to state 1
 */
VOID Config_fade_in_wait(VOID);

/*
    state 2: start the fade-out (partial-screen rect for option screens)
 */
VOID Config_fade_out_set(VOID);

/*
    state 3: wait for the fade-out, apply the chosen option and return
 */
VOID Config_fade_out_wait(VOID);

/*
    save game state, reset option state, load the CONFIG TIM, upload to VRAM
 */
VOID Config_init(VOID);

/*
    state 4: reload the game TIM, restore the saved game state, signal and exit
 */
VOID Config_exit(VOID);

/*
    state 2 / input dispatch: Triangle cancels, otherwise run the row handler
 */
VOID Config_padd_main(VOID);

/*
    row 0: top-level option row. Cursor moves between the five entries;
    Circle / Cross (0x1000) opens the selected sub-option (Cnf_mode_next).
 */
VOID Config_padd_opt(VOID);

/*
    row 1: key-config / analog-type selection and the cheat toggle
 */
VOID Config_padd_con(VOID);

/*
    row 2: vibration on/off (cur 0 / 1 / 2 = off / on / exit)
 */
VOID Config_padd_vib(VOID);

/*
    row 3: BGM / SE volume sliders and the stereo toggle.
    cur 0 = stereo entry, 1 = BGM, 2 = SE, 3 = exit, 4 = stereo option.
 */
VOID Config_padd_snd(VOID);

/*
    row 4: accept / cancel only
 */
VOID Config_padd_clr(VOID);

/*
    row 5: screen-position adjustment (cur 0 = off, 1 = accept, 2 = exit)
 */
VOID Config_padd_res(VOID);

/*
    per-frame sprite update: key-config bits, selection markers per row
 */
VOID Config_move(VOID);

/*
    build POLY_FT4 primitives for every visible Cnf_spr and add them to the
    ordering table; glyph sequences come from Mojiretu[], UVs from Cnf_uv[]
 */
VOID Config_main_trans(VOID);

/*
    draw the 6-digit volume strip (BGM digits 0-2, SE digits 3-5)
 */
VOID Config_suuji_trans(VOID);

/*
    state 5: load the colour TIM selected by Cnf_lit, then return to state 0
 */
VOID Config_lrgb(VOID);

/*
    set the Suuji[] glyph ids for one volume channel (0 = BGM, 3 = SE) and
    the visibility flag of its sprite in row option. vol: 0-100 (>=100 shows "100").
 */
VOID Config_suuji(INT channel, UINT vol, INT option);

#endif // CONFIG_H
