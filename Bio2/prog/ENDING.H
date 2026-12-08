/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ENDING.H
 */

#ifndef ENDING_H
#define ENDING_H

#include "DEF\TYPES.H"
#include "MAIN.H"

// ENDING's private copy of the save block, from Game_play_time on (0x598 bytes); field names
// follow SAVE_DATA (MEM_CARD.H).
// ITEM_WORK is declared in STATUS.H, included ahead of this header in ENDING.C.
typedef struct
{
    ULONG      Save_data_head[0];  // zero-size marker for the start of the block
    ULONG      Game_play_time;     // total play time, frame count
    ULONG      Front_play_time;    // play time snapshot at the last stage-clear screen
    UCHAR      Max_item_num;       // inventory slot capacity
    UCHAR      Stereo;             // SaveData.Stereo (G.Sound_mode); not read from this copy
    UCHAR      Pl_id;              // player character id (Leon/Claire)
    UCHAR      Save_area;          // save area index
    UCHAR      Vol_Se;             // sound effect volume
    UCHAR      Vol_Bgm;            // BGM volume
    UCHAR      Key_idx;            // key config index
    UCHAR      Pl_poison_down;     // poison damage-down flag
    USHORT     Pl_poison_timer;    // poison damage timer
    USHORT     Dummy16;            // Ending_next_set stores the save count here; Save_push stores Sce_timer
    ULONG      Status_bak;        // saved player status flags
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
    USHORT     Bgm_tbl[RDT_COUNT]; // per-room BGM program-number table
    SHORT      F_atari;            // script variable: front collision of the last Aot test
    SHORT      U_atari;            // script variable: collision at the actor position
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
    SHORT      Sce_random;         // scenario random value, stored by SCE0.C
    SHORT      Player_life;        // in Extreme Battle, the player's Ex_battle_life[] class
    SHORT      Sce_timer;          // script variable; Extreme Battle keeps 1-3 here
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
    UCHAR      File_tag_bk[FILE_TAG_NUM]; // file-read tag backup
    USHORT     Dummy0;             // TITLE.C loads the player's Cdir_y from it
    UCHAR      Dummy1[2];          // [0] raised by one after a scenario A clear; [1] flag byte (bit 0 read by SPL_AUTO.C)
    USHORT     Dummy[2];           // [0] saved sub-player life; [1] copy of G.ExData[1]
    ULONG      ExData0[8];         // extra save data (bank 0)
    ULONG      ExData1[4];         // extra save data (bank 1)
    ULONG      ExData2[8];         // extra save data (bank 2)
    ULONG      ExData3[25];        // extra save data (bank 3: ranking/time records)
    ULONG      Zero_clr_end[0];    // zero-size marker for the end of the block
} SAVE_COPY;

// stat-display record (8 bytes) of Ending_stat_rec_tbl
typedef struct
{
    UCHAR Flg;    // +0
    UCHAR Opt;    // +1
    UCHAR Kind;   // +2, unread (0x02 in every record)
    UCHAR Glyph;  // +3, index into Ending_stat_glyph_tbl
    USHORT X;     // +4
    USHORT Y;     // +6
} ENDING_STAT_REC;

// 16-byte word-aligned block: Ending_init copies SaveData.ExData3[8..19] into G.ExData[4..51]
// with three structure assignments.
typedef struct
{
    ULONG Word[4]; // one 16-byte ranking/run-time record, copied as a unit
} ENDING_EXDATA_COPY;

// G.SaveData.ExData3 from word 8 on: three 16-byte ranking records then three run times (the
// save-data counterpart of G.ExData[4..63]). The view starts at G so that the field offsets stay
// constant.
typedef struct
{
    USHORT Rank;     // low byte: the G.ExData[3] mode value RESULT.C stored with the run
    SHORT Recorded;  // set to 1 by RESULT.C once a run is stored
    ULONG Time[3];   // the three time counters of the stored run
} ENDING_EX_REC;
typedef struct
{
    UCHAR Before[(INT)&((GLOBAL*)0)->SaveData.ExData3[8]]; // padding up to ExData3[8]
    ENDING_EX_REC Rec[3];                                   // the three ranking records
    ULONG Run[3];                                           // the three run-time words
} ENDING_SAVE_EX_VIEW;

// Result-screen record (12 bytes) of Ending_result_rec_tbl, walked by Ending_draw_score and
// Ending_result_flg_set:
//   flg     bit 0 draw, bit 2 colour fades in, bit 3 colour fades out (no code sets bit 3).
//           Ending_result_flg_set stores Val (0, 1 or 5) and Ending_fade_unk stores 0 or 5 (draw + fade in).
//   attr    bit 0x20 keeps the record off (its flg is cleared every frame); not tested in the
//           Japanese build.
//   ot      ordering-table index, the quads go to G.pOt1 + ot.
//   row     row number in Ending_glyph_idx_tbl (the row starts after `row` 0xFF bytes).
//   x       screen x of the first glyph; each glyph advances it by its w.
//   y       screen y.
//   colour  RGB added to the POLY_FT4 code word. The fades step it by Ending_scrl_spd.
//           Fade in ends once it exceeds 0xF0F0EF and then sets it to 0x808080, so it passes
//           0x808080 on the way. Fade out ends, with flg and colour 0, only when the signed
//           value exceeds 0x80807F after a step.
// Natural alignment gives these offsets (no padding); sizeof is 12, and the INT member keeps the
// array 4-aligned, so the halfword and word accesses are aligned.
typedef struct
{
    UCHAR flg;  // +0
    UCHAR attr; // +1
    UCHAR ot;   // +2
    UCHAR row;  // +3
    SHORT x;    // +4
    SHORT y;    // +6
    INT colour; // +8
} ENDING_RESULT;

/*
    overlay entry. Runs Ending_init, then unless SYS_EX_BATTLE is set it loops
    once per frame: calls the handler selected by Ending_fade_flg_0
    (Ending_fade_tbl), draws the result records and sleeps one frame. With
    SYS_EX_BATTLE set it runs Ending_main once instead
 */
VOID Ending(VOID);

#ifdef _ENDING_C_

/*
    set up the display, load the ending TIM and ROOM800 sound bank, pick the
    first scene, copy the save block, score the clear and switch the four
    fades off; with SYS_EX_BATTLE it also fills G.ExData from the save data
    and starts the music. END00.TIM or END19.TIM is loaded to ENDING_LOAD_BUF
    (MEM_MAP.H) and then ROOM800.SND over the same start
 */
static VOID Ending_init(VOID);

/*
    wait 60 frames, reset the globals with Init_global (setting G.ExData[0]
    after Extreme Battle) and chain to the TITLE overlay
 */
static VOID Ending_exit(VOID);

/*
    handler 0, fade in from black: the first call starts fade 0 with a
    negative step, selects BG_MODE_ROOM (state bit 0x800) or a black
    BG_MODE_CLEAR and, with bit 0x1000, switches on the masked result records; later
    calls wait for the fade to end and then select the scene handler
 */
static VOID Ending_fade_out(VOID);

/*
    handler 2, fade to black: the first call starts fade 0 with a positive
    step; when it ends, selects Ending_exit (state bit 0x4), the scene handler
    (bit 0x8) or else handler 0, clears the result records if bit 0x2000 is
    set, and selects a black background
 */
static VOID Ending_fade_in(VOID);

/*
    handler 1, the scene state machine on Ending_disp_mode_tbl2, followed by
    one count of Ending_tline_cnt (thresholds are frame counts):
    0-7 movies, result page and a memory-card save made with the scenario and
    player flags flipped (restored afterwards; case 7 then exits after
    scenario A and goes on to 8 or 20 after B);
    8-16 unlock screens gated by Ending_state_flg_0 bits, some followed by a
    save; 17-19 special-run result; 20-21 first-time unlock screen and save,
    then on to 8. Other values only count
 */
static VOID Ending_fade_unk(VOID);

/*
    draw every result record (of 33) whose flg bit 0 is set, one quad per
    glyph of its row, applying its colour fade; except in the Japanese
    build, records with attr bit 0x20 are switched off. Then draws the time
    digits if the CONGRATULATIONS record is on
 */
static VOID Ending_draw_score(VOID);

/*
    draw the ten glyphs of Ending_time_dgt_0 (clear time and save count) in
    the colour of the CONGRATULATIONS record
 */
static VOID Ending_draw_rank(VOID);

/*
    for result records 0-30: store Val in flg where the Slot_mask bit is set,
    else zero it if Clr_sw is nonzero; except in the Japanese build, records
    with attr bit 0x20 are always zeroed
 */
static VOID Ending_result_flg_set(UINT Slot_mask, UCHAR Val, CHAR Clr_sw);

/*
    build the clear time (hours:minutes:seconds) and save count glyph codes and
    set the rank. The special run ranks by time alone and shows no save count.
    Otherwise the rank comes from time, save and cure-item scores and, outside
    easy mode, the reward-item records and state bits are set and
    Zapping_flg bits in Ending_save_copy_0 are updated
 */
static VOID Ending_score_set(VOID);

/*
    search player/box inventory for item by type Item_id; returns the
    1-based slot index (shifted left 16 for box slots) or 0 if not found.
    Item_work[11] and Item_boxwork[64] are real ITEM_WORK arrays (Id then
    Num, 4 bytes each), searched in that order, each from the last entry
    down; items 17 and 15 only count when the Num byte is 0xFF
 */
static INT Ending_item_ck(CHAR Item_id);

/*
    build the save data for a follow-on game: load the INIT_TBL.DAT record
    chosen from STAT_EX_SAVE, SYS_TIMER, scenario and player (index kept in
    G.Dummy8[1]); set the start position, player and life, or with
    STAT_EX_SAVE clear the Extreme Battle records and set player 16;
    reinitialise status and options, and with neither STAT_EX_SAVE nor
    SYS_TIMER carry over kill and clear data and the reward items
 */
static VOID Ending_next_set(VOID);

/*
    read INIT_TBL.DAT into Ending_inittbl_area_0 and copy its record
    G.Dummy8[1] over G.SaveData (0x798 bytes asked for; memcpy16 rounds up to
    0x7A0, so 8 bytes past the end of G.SaveData are written too)
 */
static VOID Ending_inittbl_load(VOID);

/*
    read the file Ending_tim_sect_tbl[Tim_no & 0xFF] to SCRL_BUF; sets bit 0 of
    Ending_load_err_flag_0 if Cd_read returns -1
 */
static VOID Ending_tim_load(UINT Tim_no);

/*
    write Main.Fade[Fade_no] directly: Kido = Ctrl, both tiles get colour Col
    (RGB, keeping the tile code) and the position and size words at pPos, or the
    whole 320x240 screen if pPos is NULL
 */
static VOID Ending_fade_set(INT Fade_no, USHORT Ctrl, UINT Col, ULONG* pPos);

/*
    per-frame timeline of Ending_main: at count 0 reset the message state,
    start fade 0 and wait 90 frames; at fixed counts switch pairs of stat
    records on and off (no visible effect in the English build: every record
    is disabled by its option bit 0x20), and load END17.TIM as background if Sce_timer is 3;
    then count one frame
 */
static VOID Ending_timeline(VOID);

/*
    Extreme Battle ending: type two 11-line message pages one character at a
    time, with sounds, while running Ending_timeline and calling
    Ending_moji_draw; fade 0 darkens after each page, and Ending_exit follows
    the second
 */
static VOID Ending_main(VOID);

/*
    draw a semi-transparent quad for each of the 12 stat records at
    Ending_stat_work whose shown flag is set; with the records of
    Ending_stat_rec_tbl the flag always stays 0 in the English build, so
    nothing is drawn there
 */
static VOID Ending_moji_draw(VOID);

/*
    for the 12 stat records: store Val in the shown flag where the Slot_mask
    bit is set, else zero it if Clr_sw is nonzero; except in the Japanese
    build, records with option bit 0x20 are always zeroed
 */
static VOID Ending_stat_flg_set(UINT Slot_mask, UCHAR Val, CHAR Clr_sw);

#endif      // _ENDING_C_

#endif // ENDING_H
