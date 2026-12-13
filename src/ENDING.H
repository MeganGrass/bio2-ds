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

#include "TYPES.H"

#include "EX_BATTLE.H"
#include "MAIN.H"
#include "STATUS.H"

#define PROJ_ENDING                 200     // SetGeomScreen distance of the ending

#define END_SC_START            0   // first scene: scenario A starts its music, B its movie
#define END_SC_BGM_WAIT         1   // scenario A: 300 frames of music, then the movie
#define END_SC_UNUSED_02        2   // never set
#define END_SC_MOVIE_WAIT       3   // waits for the movie to end
#define END_SC_RANK_INIT        4   // loads the result picture and starts its music
#define END_SC_RANK             5   // result page
#define END_SC_ITEM             6   // reward items on the result page
#define END_SC_SAVE             7   // clear save; scenario A then exits
#define END_SC_4TH_CHECK        8   // to the 4th Survivor notice if it was just unlocked
#define END_SC_4TH_NOTICE       9   // 4th Survivor unlock notice
#define END_SC_4TH_SAVE         10  // save after that notice
#define END_SC_TOFU_CHECK       11  // to the Tofu notice if it was just unlocked
#define END_SC_TOFU_NOTICE      12  // Tofu unlock notice
#define END_SC_TOFU_SAVE        13  // save after that notice
#define END_SC_EXTRA_CHECK      14  // to the extra page if its state bit is set, else exit
#define END_SC_EXTRA            15  // extra page
#define END_SC_EXTRA_EXIT       16  // short wait, then exit
#define END_SC_SP_START         17  // first scene of a 4th Survivor or Tofu clear
#define END_SC_SP_TEXT          18  // its text pages
#define END_SC_SP_RESULT        19  // its result page, then exit
#define END_SC_EX_NOTICE        20  // Extreme Battle notice after a scenario B clear
#define END_SC_EX_SAVE          21  // save after that notice, then 4TH_CHECK

#define END_FLG_FADE_FROM_BLACK     0x00001    // fade-in from black running
#define END_FLG_FADE_TO_BLACK       0x00002    // fade to black running
#define END_FLG_NEXT_EXIT           0x00004    // after the fade to black run Ending_exit; never set
#define END_FLG_NEXT_SCENE          0x00008    // after the fade to black run the scene handler
#define END_FLG_ITEM_15             0x00010    // put the S. Machine Gun in the next game's item box
#define END_FLG_ITEM_17             0x00020    // same for the R. Launcher
#define END_FLG_ITEM_18             0x00040    // same for the Gatling Gun
#define END_FLG_ITEM_NEW            0x00080    // a reward item was not already owned
#define END_FLG_4TH_NEW             0x00100    // 4th Survivor unlocked by this clear
#define END_FLG_TOFU_NEW            0x00200    // Tofu unlocked by this clear
#define END_FLG_EXTRA               0x00400    // show the extra page
#define END_FLG_BG_ROOM             0x00800    // next fade-in uses BG_MODE_ROOM
#define END_FLG_SHOW_RECS           0x01000    // next fade-in switches on the Ending_result_slot_mask_a records
#define END_FLG_CLEAR_RECS          0x02000    // clear the result records when the fade to black ends
#define END_FLG_EX_NOTICE           0x10000    // scenario B clear (not easy): show the Extreme Battle notice

#define END_PIC_LEON                0   // END10.TIM, result page
#define END_PIC_CLAIRE              1   // END11.TIM, result page
#define END_PIC_4TH                 2   // END12.TIM, 4th Survivor unlock notice
#define END_PIC_EXTRA               3   // END13.TIM, extra page
#define END_PIC_TOFU                4   // END14.TIM, Tofu unlock notice
#define END_PIC_SP_4TH              5   // END15.TIM, 4th Survivor result
#define END_PIC_SP_TOFU             6   // END16.TIM, Tofu result
#define END_PIC_DAWN                7   // END17.TIM, Extreme Battle ending background
#define END_PIC_EX_NOTICE           8   // END18.TIM, Extreme Battle notice

#define END_FADE_FROM_BLACK         0   // Ending_fade_in: fade in from black
#define END_FADE_SCENE              1   // Ending_fade_unk: scene handler
#define END_FADE_TO_BLACK           2   // Ending_fade_out: fade to black
#define END_FADE_EXIT               3   // Ending_exit

#ifdef LOCALE_JA_JP
#define END_REWARD_SLOT_MASK \
    (EndRec(END_ITEM_A) | \
     EndRec(END_ITEM_B) | \
     EndRec(END_ITEM_C) | \
     EndRec(END_REWARD_PIC_JA) | \
     EndRec(END_REWARD) | \
     EndRec(END_CHECK_BOX))    // reward records, not already owned
#else
#define END_REWARD_SLOT_MASK \
    (EndRec(END_ITEM_A) | \
     EndRec(END_ITEM_B) | \
     EndRec(END_ITEM_C) | \
     EndRec(END_REWARD_PIC) | \
     EndRec(END_REWARD) | \
     EndRec(END_CHECK_BOX))    // reward records, not already owned
#endif

#define END_SP_TEXT0           0    // 4th Survivor / Tofu clear: text page images
#define END_SP_TEXT1           1
#define END_SP_TEXT2           2
#define END_SP_TEXT3           3
#define END_RANK               4    // Ending_result_rec_tbl records 4..8: rank letters "A".."E" ("S", "A".."D" in Japanese), record END_RANK + Ending_rank_sel_0
#define END_LEON_A             9    // "LEON A"
#define END_CLAIRE_A           10   // "CLAIRE A"
#define END_LEON_B             11   // "LEON B"
#define END_CLAIRE_B           12   // "CLAIRE B"
#define END_CONGRATS           13   // "CONGRATULATIONS!!": its flg gates Ending_draw_rank, its colour tints the time digits
#define END_RANKING            14   // "RANKING"
#define END_CLEAR_GAME         15   // "CLEAR GAME"
#define END_TOTAL_TIME         16   // "TOTAL TIME"
#define END_SAVES              17   // "NUMBER OF SAVES"
#define END_ITEM_A             18   // reward image, glyph 54 (Ending_item_ck(15))
#define END_ITEM_B             19   // reward image, glyph 55 (Ending_item_ck(17))
#define END_ITEM_C             20   // reward image, glyph 56 (Ending_item_ck(18))
#define END_REWARD_PIC         21   // reward page image (outside the Japanese build)
#define END_REWARD_PIC_JA      22   // reward page image (Japanese build)
#define END_REWARD             23   // "YOUR REWARD" ("WEAPON GET" in Japanese)
#define END_CHECK_BOX          24   // "CHECK ITEM BOX!!"
#define END_UNLOCK_A           25   // unlock notice image: 4th Survivor and Extreme Battle
#define END_UNLOCK_B           26   // unlock notice image: Tofu
#define END_EXTRA0             27   // extra page images
#define END_EXTRA1             28
#define END_EXTRA2             29
#define END_EXTRA3             30
#define END_HUNK               31   // "HUNK"
#define END_TOFU               32   // "TOFU"

#define EndRec(no)          (1 << (no))                              // Ending_result_flg_set mask of one record
#define EndRecs(from, to)   ((2 << (to)) - (1 << (from)))            // mask of records from..to
#define END_REC_ALL         0xFFFFFFFF                               // mask of records 0-31
#define SetEndingFlag(rec, val)  Ending_result_flg_set(EndRec(rec), val, 0)    // sets one record's flg, others kept
#define END_STAT_LINE0      0       // Ending_stat_rec_tbl records 0 and 1
#define END_STAT_LINE1      1       // Ending_stat_rec_tbl records 2 and 3
#define END_STAT_LINE2      2       // Ending_stat_rec_tbl records 4 and 5
#define END_STAT_LINE3      3       // Ending_stat_rec_tbl records 6 and 7
#define END_STAT_LINE4      4       // Ending_stat_rec_tbl records 8 and 9
#define END_STAT_HIDE       0       // SetEndingStat val: record not drawn
#define END_STAT_SHOW       1       // record drawn
#define SetEndingStat(pair, val) Ending_stat_flg_set(3 << ((pair) * 2), val, 0)    // flg of stat records pair*2 and pair*2+1
#define EndingFlag(bits)         (Ending_state_flg_0 |= (bits))               // turns END_FLG_* bits on
#define EndingFlagCk(bits)       (Ending_state_flg_0 & (bits))             // END_FLG_* bits that are on

#define END_LOAD_ERR_NONE   0x00    // Ending_load_err_flag_0: no failed read
#define END_LOAD_ERR_TIM    0x01    // a picture read in Ending_tim_load failed; nothing reads it
#define EndingLoadErr(bits)      (Ending_load_err_flag_0 |= (bits))           // turns END_LOAD_ERR_* bits on

typedef struct
{
    ULONG      Save_data_head[0];         // zero-size marker, start of the block
    ULONG      Game_play_time;            // play time in frames
    ULONG      Front_play_time;           // Game_play_time snapshot taken by DOOR_EX.C; zeroed by ENDING.C
    UCHAR      Max_item_num;              // inventory slot capacity
    UCHAR      Stereo;                    // G.Sound_mode as saved; not read from this copy
    UCHAR      Pl_id;                     // player character id
    UCHAR      Save_area;                 // save area number
    UCHAR      Vol_Se;                    // sound effect volume
    UCHAR      Vol_Bgm;                   // music volume
    UCHAR      Key_idx;                   // key config index
    UCHAR      Pl_poison_down;            // poison damage countdown
    USHORT     Pl_poison_timer;           // poison timer
    USHORT     Dummy16;                   // Sce_timer (Save_push) or save count (Ending_next_set)
    ULONG      Status_bak;                // G.Status_flg as saved
    UCHAR      Equip_id;                  // equipped weapon id
    UCHAR      Equip_no;                  // equipped weapon inventory slot
    SHORT      Pl_life;                   // player life
    USHORT     Zonbi_cnt;                 // zombie kill count
    USHORT     Cure_cnt;                  // cure-item use count
    USHORT     Save_cnt;                  // save count
    SHORT      Pl_pos_x;                  // player x position
    SHORT      Pl_pos_y;                  // player y position
    SHORT      Pl_pos_z;                  // player z position
    ULONG      Weapon_mugen;              // infinite-ammo weapon bits and aim setting (MUGEN_*)
    USHORT     Bgm_tbl[RDT_COUNT];        // music table per room
    SHORT      F_atari;                   // hit area in front of the player
    SHORT      U_atari;                   // hit area at the actor position
    SHORT      Use_id;                    // item id used
    SHORT      Get_id;                    // item id picked up
    SHORT      Sce_work[8];               // scene work values
    SHORT      DSce_work[4];              // door scene work values
    SHORT      Sce_tmp_work[8];           // scene temporary work values
    SHORT      Stage_no;                  // current stage number
    SHORT      Room_no;                   // current room number
    SHORT      Cut_no;                    // current cut number
    SHORT      Room_no_old;               // previous room number
    SHORT      Cut_no_old;                // previous cut number
    SHORT      Sce_random;                // scene random seed
    SHORT      Player_life;               // Extreme Battle: character number (G.Ex_battle.Chara_no)
    SHORT      Sce_timer;                 // script timer; Extreme Battle: level (G.Ex_battle.Level)
    SHORT      Change_player;             // player id to switch to at room load
    SHORT      Def_em_set;                // default enemy set
    SHORT      Def_aot_set;               // default AOT set
    SHORT      Count_down_timer;          // countdown timer
    ULONG      Scenario_flg[8];           // story events of the running scenario (SCENARIO_FLG_*)
    ULONG      Common_flg[8];             // story events and puzzle states (COMMON_FLG_*)
    ULONG      Room_flg[2];               // current room scratch flags (ROOM_FLG_*)
    ULONG      Enemy_flg[8];              // enemies that do not spawn, Stage_no 0-2
    ULONG      Enemy_flg2[8];             // enemies that do not spawn, Stage_no 3 and up
    ULONG      Item_flg[8];               // pickups gone, Stage_no 0-3 (ITEM_FLG_*)
    ULONG      Item_flg2[4];              // pickups gone, Stage_no 4 and up (ITEM_FLG2_*)
    ULONG      Item_c_flg[7];             // items examined, which gives them an alternate name (ITEM_ALT_*)
    ULONG      Map_o_flg;                 // map pages visited or given by a script (MAP_PAGE_*)
    ULONG      Map_flg[5];                // rooms visited and room sprites (MAP_FLG_*)
    ULONG      Map_c_flg;                 // rooms drawn in their changed map colour (MAP_C_FLG_*)
    ULONG      Map_i_flg;                 // page maps owned (MAP_PAGE_*)
    ULONG      Pri_be_flg[16][4];         // [camera cut]: background sprite group visibility bits
    ULONG      File_flg;                  // never read or written
    ULONG      Zapping_flg[2];            // events handed to the other scenario, clear results (ZAPPING_EVENT_*)
    ULONG      Key_flg[2];                // unlocked doors and drawers (DOOR_LOCK_*)
    ITEM_WORK  Item_work[11];             // inventory items
    ITEM_WORK  Item_boxwork[64];          // item box items
    UCHAR      File_tag_bk[FILE_TAG_NUM]; // numbers of the documents read, in order
    USHORT     Pl_cdir_y;                 // player facing angle
    UCHAR      Scenario_clr_cnt;          // scenario clear count along the save chain
    UCHAR      Spl_poison;                // bit 0: sub-player poisoned
    USHORT     Spl_life;                  // sub-player life
    USHORT     Ex_open_level;             // G.Ex_battle.Open_level
    ULONG      Ex_item_flg[8];            // EX item roll bits, by Item_flg number
    ULONG      Ex_item_flg2[4];           // EX item roll bits, by Item_flg2 number
    ULONG      Ex_enemy_flg[8];           // mirrors Enemy_flg
    ULONG      Ex_enemy_flg2[8];          // mirrors Enemy_flg2
    EX_RECORD  Ex_rec[3];                 // best record of each Extreme Battle level
    ULONG      Ex_run_time[3];            // section times of the last Extreme Battle run
    ULONG      Dummy[2];                  // unused
    ULONG      Zero_clr_end[0];           // zero-size marker, end of the block
} SAVE_COPY;

typedef struct
{
    UCHAR Flg;    // bit 0: shown
    UCHAR Opt;    // bit 0x20: record disabled
    UCHAR Kind;   // 0x02 in every record, not read
    UCHAR Glyph;  // index into Ending_stat_glyph_tbl
    USHORT X;     // screen x
    USHORT Y;     // screen y
} ENDING_STAT_REC;

typedef struct
{
    UCHAR flg;  // END_REC_DRAW, END_REC_FADE_*
    UCHAR attr; // END_REC_DISABLED
    UCHAR ot;   // ordering-table index, quads go to G.pOt1 + ot
    UCHAR row;  // row number in Ending_glyph_idx_tbl
    SHORT x;    // screen x of the first glyph, advanced by each glyph's width
    SHORT y;    // screen y
    INT colour; // RGB added to the POLY_FT4 code word, stepped by the fades
} ENDING_RESULT;

#define END_REC_OFF             0x00                                // ENDING_RESULT.flg: not drawn
#define END_REC_DRAW            0x01                                // drawn
#define END_REC_FADE_IN         0x04                                // colour steps up each frame
#define END_REC_FADE_OUT        0x08                                // colour steps down; never set
#define END_REC_SHOW_FADE       (END_REC_DRAW | END_REC_FADE_IN)    // drawn and fading in
#define END_REC_DISABLED        0x20                                // ENDING_RESULT.attr: flg is cleared (not tested in Japanese)

/*
    overlay entry: runs Ending_init, then Ending_main in Extreme Battle
    (SYS_EX_BATTLE) or else loops once per frame over the Ending_fade_tbl
    handler selected by Ending_fade_flg_0 (END_FADE_*) and Ending_draw_score
 */
VOID Ending(VOID);

#ifdef _ENDING_C_

/*
    sets up the display, loads the ending TIM (END00.TIM, END19.TIM in
    Extreme Battle) and the ROOM800 sound bank at ENDING_LOAD_BUF, picks the
    first scene, copies the save block, scores the clear and resets the four
    fades. in Extreme Battle it also fills G.Ex_battle from the save data and
    starts the music
 */
static VOID Ending_init(VOID);

/*
    waits 60 frames, resets the globals with Init_global (G.Ex_battle.Result_on
    is set afterwards in Extreme Battle) and chains to the TITLE overlay
 */
static VOID Ending_exit(VOID);

/*
    handler 0, fade in from black: the first call starts fade 0, selects
    BG_MODE_ROOM (state bit 0x800) or a black BG_MODE_CLEAR and, with bit
    0x1000, switches on the Ending_result_slot_mask_a result records; later
    calls wait for the fade to end and then select the scene handler
 */
static VOID Ending_fade_in(VOID);

/*
    handler 2, fade to black: the first call starts fade 0; when it ends it
    selects Ending_exit (state bit 0x4), the scene handler (bit 0x8) or else
    handler 0, clears the result records if bit 0x2000 is set and selects a
    black background
 */
static VOID Ending_fade_out(VOID);

/*
    handler 1, the scene state machine on Ending_disp_mode_tbl2 (END_SC_*); counts one
    frame in Ending_tline_cnt per call (thresholds are frame counts)
    0-7     movies, result page and a memory-card save with the scenario and
            player flags flipped (restored afterwards); case 7 then exits after
            scenario A and goes on to 8 or 20 after B
    8-16    unlock screens gated by END_FLG_* bits, some followed by
            a save
    17-19   special-run result
    20-21   first-time unlock screen and save, then on to 8
 */
static VOID Ending_fade_unk(VOID);

/*
    draws every result record (of 33) whose flg bit 0 is set, one quad per
    glyph of its row, applying its colour fade; outside the Japanese build
    records with attr bit 0x20 are switched off. then draws the time digits
    if the CONGRATULATIONS record is on
 */
static VOID Ending_draw_score(VOID);

/*
    draws the ten glyphs of Ending_time_dgt_0 (clear time and save count) in
    the colour of the CONGRATULATIONS record
 */
static VOID Ending_draw_rank(VOID);

/*
    sets the flg of result records 0-30; outside the Japanese build records
    with attr bit 0x20 end up 0

    Slot_mask   bit n selects record n
    Val         flg value stored in the selected records
    Clr_sw      nonzero: the other records get flg 0
 */
static VOID Ending_result_flg_set(UINT Slot_mask, UCHAR Val, CHAR Clr_sw);

/*
    builds the clear time (hours:minutes:seconds) and save count glyph codes
    and sets the rank. the special run ranks by time alone and shows no save
    count. otherwise the rank comes from time, save and cure-item scores and,
    outside easy mode, the reward-item records and state bits are set and the
    Zapping_flg bits in Ending_save_copy_0 are updated
 */
static VOID Ending_score_set(VOID);

/*
    searches the player inventory, then the item box, for an item

    Item_id   item id
    returns   1-based slot index (shifted left 16 for a box slot), 0 if not
              found; items 17 and 15 only count when their Num byte is 0xFF
 */
static INT Ending_item_ck(CHAR Item_id);

/*
    builds the save data of a follow-on game: loads the INIT_TBL.DAT record
    chosen from STAT_SAVEGAME_EX, SYS_4TH_SURVIVOR, scenario and player (index
    in G.Save_dat); sets start position, player and life, or with
    STAT_SAVEGAME_EX clears the Extreme Battle records and sets player 16;
    reinitialises status and options, and with neither STAT_SAVEGAME_EX nor
    SYS_4TH_SURVIVOR carries over kill and clear data and the reward items
 */
static VOID Ending_next_set(VOID);

/*
    reads INIT_TBL.DAT into Ending_inittbl_area_0 and copies its record
    G.Save_dat over G.SaveData (0x798 bytes; memcpy16 rounds up to 0x7A0,
    so 8 bytes past the end of G.SaveData are written too)
 */
static VOID Ending_inittbl_load(VOID);

/*
    reads the ending TIM file Ending_tim_sect_tbl[Tim_no & 0xFF] to SCRL_BUF;
    sets END_LOAD_ERR_TIM in Ending_load_err_flag_0 if Cd_read returns -1

    Tim_no    index into Ending_tim_sect_tbl (END_PIC_*)
 */
static VOID Ending_tim_load(UINT Tim_no);

/*
    sets Main.Fade[Fade_no] directly: level Ctrl, both tiles coloured Col
    (the tile code is kept) and placed at pPos, or over the whole 320x240
    screen

    Fade_no   fade slot
    Ctrl      fade level (Kido)
    Col       RGB colour
    pPos      position and size words of the rect, or NULL for the full screen
 */
static VOID Ending_fade_set(INT Fade_no, USHORT Ctrl, UINT Col, ULONG* pPos);

/*
    per-frame timeline of Ending_main: at count 0 resets the message state,
    starts fade 0 and waits 90 frames; at fixed counts switches pairs of stat
    records on and off (never shown outside the Japanese build, where every
    record has option bit 0x20 set) and loads END17.TIM as background if
    Sce_timer is 3; then counts one frame
 */
static VOID Ending_timeline(VOID);

/*
    Extreme Battle ending: types two 11-line message pages one character at a
    time, with sounds, while running Ending_timeline and Ending_moji_draw;
    fade 0 runs after each page and Ending_exit follows the second
 */
static VOID Ending_main(VOID);

/*
    draws a semi-transparent quad for each of the 12 stat records at
    Ending_stat_work whose shown flag is set; outside the Japanese build the
    flag stays 0, so nothing is drawn
 */
static VOID Ending_moji_draw(VOID);

/*
    sets the shown flag of the 12 stat records; outside the Japanese build
    records with option bit 0x20 end up 0

    Slot_mask   bit n selects record n
    Val         flag value stored in the selected records
    Clr_sw      nonzero: the other records get 0
 */
static VOID Ending_stat_flg_set(UINT Slot_mask, UCHAR Val, CHAR Clr_sw);

#endif      // _ENDING_C_

#endif      // ENDING_H
