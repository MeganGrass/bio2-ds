/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ENDING.H
 */

#ifndef ENDING_H
#define ENDING_H
#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

#include "DEF\TYPES.H"

// Sprite record of the ending sequence, packed to the retail ENDING.BIN layout.
struct tagEND_SPR
{
    UCHAR Be_flg; // visible/highlight flags
    UCHAR Id;     // sprite owner index
    UCHAR Otz;    // ordering table depth
    UCHAR Chars;  // index of the first glyph sequence
    SHORT Ofs_x;  // screen position x
    SHORT Ofs_y;  // screen position y
};

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

// ENDING's private copy of the save block, from Game_play_time on (0x598 bytes).
// ITEM_WORK is declared in STATUS.H, included ahead of this header in ENDING.C.
typedef struct
{
    ULONG      Save_data_head[0];  // zero-size marker for the start of the block
    ULONG      Game_play_time;     // total play time, frame count
    ULONG      Front_play_time;    // play time snapshot at the last stage-clear screen
    UCHAR      Max_item_num;       // inventory slot capacity
    UCHAR      Stereo;             // stereo sound flag
    UCHAR      Pl_id;              // player character id (Leon/Claire)
    UCHAR      Save_area;          // save area/scenario id
    UCHAR      Vol_Se;             // sound effect volume
    UCHAR      Vol_Bgm;            // BGM volume
    UCHAR      Key_idx;            // key config index
    UCHAR      Pl_poison_down;     // poison damage-down flag
    USHORT     Pl_poison_timer;    // poison damage timer
    USHORT     Dummy16;            // unused padding
    ULONG      Status_bak;         // saved player status flags
    UCHAR      Equip_id;           // equipped weapon id
    UCHAR      Equip_no;           // equipped weapon inventory slot
    SHORT      Pl_life;            // player life/health
    USHORT     Zonbi_cnt;          // zombie kill counter
    USHORT     Cure_cnt;           // cure item use counter
    USHORT     Save_cnt;           // save counter
    SHORT      Pl_pos_x;           // player position x
    SHORT      Pl_pos_y;           // player position y
    SHORT      Pl_pos_z;           // player position z
    ULONG      Weapon_mugen;       // infinite-ammo weapon flags
    USHORT     Bgm_tbl[142];       // per-room BGM program-number table
    SHORT      F_atari;            // front collision flag
    SHORT      U_atari;            // under collision flag
    SHORT      Use_id;             // item-use id
    SHORT      Get_id;             // item-get id
    SHORT      Sce_work[8];        // scenario event work area
    SHORT      DSce_work[4];       // door event work area
    SHORT      Sce_tmp_work[8];    // scratch scenario event work
    SHORT      Stage_no;           // current stage number
    SHORT      Room_no;            // current room number
    SHORT      Cut_no;             // current cut number
    SHORT      Room_no_old;        // previous room number
    SHORT      Cut_no_old;         // previous cut number
    SHORT      Sce_random;         // scenario random seed
    SHORT      Player_life;        // player life backup
    SHORT      Sce_timer;          // scenario event timer
    SHORT      Change_player;      // player-switch flag
    SHORT      Def_em_set;         // default enemy set
    SHORT      Def_aot_set;        // default AOT set
    SHORT      Count_down_timer;   // countdown timer
    ULONG      Scenario_flg[8];    // scenario event flags
    ULONG      Common_flg[8];      // common game flags
    ULONG      Room_flg[2];        // room event flags
    ULONG      Enemy_flg[8];       // enemy state flags
    ULONG      Enemy_flg2[8];      // enemy state flags (bank 2)
    ULONG      Item_flg[8];        // item pickup flags
    ULONG      Item_flg2[4];       // item pickup flags (bank 2)
    ULONG      Item_c_flg[7];      // item-check flags
    ULONG      Map_o_flg;          // map "open" flags
    ULONG      Map_flg[4];         // map event flags
    ULONG      Map_c_flg[2];       // map check flags
    ULONG      Map_i_flg;          // map item flags
    ULONG      Pri_be_flg[16][4];  // per-room object visible/behaviour flags
    ULONG      File_flg;           // file (document read) flags
    ULONG      Zapping_flg[2];     // zapping (character-swap scene) flags
    ULONG      Key_flg[2];         // key item flags
    ITEM_WORK  Item_work[11];      // equipped/inventory item records
    ITEM_WORK  Item_boxwork[64];   // item box records
    UCHAR      File_tag_bk[24];    // file-read tag backup
    USHORT     Dummy0;             // unused padding
    UCHAR      Dummy1[2];          // unused padding
    USHORT     Dummy[2];           // unused padding
    ULONG      ExData0[8];         // extra save data (bank 0)
    ULONG      ExData1[4];         // extra save data (bank 1)
    ULONG      ExData2[8];         // extra save data (bank 2)
    ULONG      ExData3[25];        // extra save data (bank 3: ranking/time records)
    ULONG      Zero_clr_end[0];    // zero-size marker for the end of the block
} SAVE_COPY;

extern LONG mode;                           // overlay dispatch mode selector
extern UCHAR Ending_inittbl_area_0[0x2D90]; // INIT_TBL.DAT load area
extern POLY_FT4 Ending_ft4_l[2][200];       // flat-shaded quad primitive pool
extern SAVE_COPY Ending_save_copy_0;        // private copy of the resident save block

/*
    overlay entry. Runs Ending_init, then unless SYS_EX_BATTLE is set it loops
    once per frame: calls the fade handler selected by Ending_fade_flg_0
    (Ending_fade_tbl), draws the score and sleeps one frame. With
    SYS_EX_BATTLE set it runs Ending_main once instead
 */
VOID Ending(VOID);

/*
    Ending initialization: loads TIM graphics, sound room, copies save data,
    resets fade buffers, and calls score init
 */
static VOID Ending_init(VOID);

/*
    Ending teardown / return to title: waits 60 frames, calls Init_global,
    sets Task_lchain to restart
 */
static VOID Ending_exit(VOID);

/*
    fade-out / screen transition: sets fade-out and toggles bg mode bits
 */
static VOID Ending_fade_out(VOID);

/*
    fade-in / screen restore: sets fade-in and updates control flags
 */
static VOID Ending_fade_in(VOID);

/*
    fade direction 1 handler (entry 1 of Ending_fade_tbl). Runs the ending
    scene state machine: a 22-way switch on Ending_disp_mode_tbl2 (modes 22
    and up do nothing), then counts Ending_tline_cnt up by one. Timeline
    thresholds are frame counts. Ending_result_rec_tbl[n].flg is the flag
    byte of result record n
 */
static VOID Ending_fade_unk(VOID);

/*
    draw ranking/score tile glyphs: iterates result entries and emits
    POLY_FT4 quads for each character
 */
static VOID Ending_draw_score(VOID);

/*
    draw score rank medal/icon tiles: emits 10 POLY_FT4 quads from the
    timer-digit display table
 */
static VOID Ending_draw_rank(VOID);

/*
    set/clear display flags for result entry slots (31 slots).
    Slot_mask: bitmask of slots, Val: value to set, Clr_sw: clear-on-zero flag
 */
static VOID Ending_result_flg_set(UINT Slot_mask, UCHAR Val, CHAR Clr_sw);

/*
    calculate and display time/rank score: converts play time to H:MM:SS
    digits, evaluates bonus items and final rank
 */
static VOID Ending_score_set(VOID);

/*
    search player/box inventory for item by type Item_id; returns slot index
    (high-shifted for box slots) or 0 if not found
 */
static INT Ending_item_ck(CHAR Item_id);

/*
    post-ending save data setup: sets player position, stage/room, loads
    init table, prepares new-game save record
 */
static VOID Ending_next_set(VOID);

/*
    load Init_tbl from CD and copy into G.SaveData
 */
static VOID Ending_inittbl_load(VOID);

/*
    load ending TIM file from CD by sector-table index; sets error flag in
    Ending_load_err_flag_0 if the read fails
 */
static VOID Ending_tim_load(UINT Tim_no);

/*
    set fade parameters for one fade slot: writes control word, color, and
    RECT into Main.Fade[Fade_no]
 */
static VOID Ending_fade_set(INT Fade_no, USHORT Ctrl, UINT Col, ULONG* pPos);

/*
    Ending timeline controller: fires scene transitions, credit reveals, and
    TIM loads at specific Ending_tline_cnt frame counts
 */
static VOID Ending_timeline(VOID);

/*
    Ending main task loop: drives credit scroll, typewriter text effect,
    fade in/out state machine, and score display
 */
static VOID Ending_main(VOID);

/*
    draw the stat-screen glyph tiles: emits up to 12 POLY_FT4 quads from
    Ending_stat_work
 */
static VOID Ending_moji_draw(VOID);

/*
    set/clear display flags for stat display slots (12 slots).
    Slot_mask: bitmask, Val: value, Clr_sw: clear-on-zero flag
 */
static VOID Ending_stat_flg_set(UINT Slot_mask, UCHAR Val, CHAR Clr_sw);

#endif // ENDING_H
