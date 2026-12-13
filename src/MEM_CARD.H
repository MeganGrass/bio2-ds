/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MEM_CARD.H
 */

#ifndef MEM_CARD_H
#define MEM_CARD_H

#include "TYPES.H"

#include <LIBGPU.H>
#include "EX_BATTLE.H"
#include "STATUS.H"
#include "ROOM\ROOM.H"

#define INIT_TBL_NUM        6       // SAVE_DATA records in INIT_TBL.DAT (initial save data, save\SAV_*.H)
#define CARD_FILE_SIZE      0x800   // bytes of a save file on the card and of the read buffer MWORK.Card
#define OT_CARD_MASK                1       // Ot0 layer of the memory card scroll masks

#define MemCardMessage(Msg) (&card_mes_data[card_mes_ofs[Msg]]) // address of message Msg (CMOJI_*, 20 + EMESS_*, or a message number) in card_mes_data

enum
{
    CMOJI_00,       // do not save
    CMOJI_01,       // do not load
    CMOJI_02,       // memory card 1
    CMOJI_03,       // memory card 2
    CMOJI_04,       // "do not"
    CMOJI_05,       // save on card 1 or 2
    CMOJI_06,       // load from card 1 or 2
    CMOJI_07,       // checking memory card
    CMOJI_08,       // overwrite?
    CMOJI_09,       // yes
    CMOJI_10,       // no
    CMOJI_11,       // formatting is required
    CMOJI_12,       // format this card
    CMOJI_13,       // do not format this card
    CMOJI_14,       // use memory card
    CMOJI_15,       // do not use memory card
    CMOJI_16,       // now loading
    CMOJI_17,       // no data (empty list row)
    MESS_LEON = 27, // unused
    MESS_CLAIRE,    // unused
    MESS_LEON_R,    // unused
    MESS_CLAIRE_R,  // unused
    MESS_SPY,       // unused
    MESS_SAVE_CNT,  // unused
};

enum
{
    EMESS_0,  // format failed; EMESS_n is message 20 + n
    EMESS_1,  // access error
    EMESS_2,  // no empty block
    EMESS_3,  // no files
    EMESS_4,  // no card inserted
    EMESS_5,  // save failed
    EMESS_6,  // load failed
    EMESS_7,  // this data is Claire's data
    EMESS_8,  // this data is Leon's data
    EMESS_9,  // formatting is required
    EMESS_10, // not Extreme Battle data
};

enum
{
    AREA_0,  // Waiting Room; the AREA_* are SAVE_DATA.Save_area values, rows of Save_area
    AREA_1,  // Hall
    AREA_2,  // Dark Room
    AREA_3,  // Storeroom L
    AREA_4,  // Storeroom R
    AREA_5,  // Control Room 1
    AREA_6,  // Control Room 2
    AREA_7,  // Water Pool
    AREA_8,  // Factory
    AREA_9,  // Pump Room
    AREA_10, // Security Room
    AREA_11, // Monitor Room
    AREA_12, // Gun Shop
    AREA_13, // Cabin
    AREA_14, // Train
    AREA_15, // Scenario 1st
    AREA_16, // Scenario 2nd
    AREA_17, // 4th Survivor
    AREA_18, // EX Battle 1
    AREA_19, // EX Battle 2
    AREA_20, // EX Battle 3
};

enum
{
    SLOT_CHECK,   // Card_access state; calls Wslot_check
    USE_CARD,     // "use memory card" yes/no prompt
    SEL_SLOT,     // slot-select options
    ERR_MESS,     // error message
    CHECK_WAIT,   // goes straight to NOW_CHECKING
    NOW_CHECKING, // shows the checking message for a frame
    CARD_CHECK,   // checks the card and its save files
    FILE_SEL,     // save file list
    READY,        // prepares the save, or validates the file to load
#ifndef LOCALE_JA_JP
    SAVE_MESS,    // shows the saving message
    SAVE_MESS2,   // shows it for a second frame
#endif
    SAVE,         // uses an ink ribbon, Save_push, Card_write
    SAVE_DEMO,    // typing animation of the saved file's line, then exit
    LOAD,         // passes to LOAD2
    LOAD2,        // Card_read, then copy into G.SaveData
    FORMAT_CHECK, // format confirm screen
    FORMAT,       // calls Card_check, Card_format_check and Card_format
    ERR_MESS2,    // error shown over the file list
    OVERWRITE,    // overwrite yes/no prompt
    SCRL_UP,      // adds 20 to Scrl_cnt until 0; entered with -20, so it ends on the same frame
    SCRL_DOWN,    // subtracts 20; entered with 0, so it reaches -20, resets and ends on the same frame
    PAGE_CHANGE,  // list wrap between top and bottom; returns to FILE_SEL on the same frame
    OTHER_SLOT,   // checks the other slot: slot check again, or leave if it fails
    EXIT_CHECK,   // confirm leaving without saving (save during the ending)
    IDENT_SEL     // choose which game's save files to use
};

typedef struct CFILE_INFO
{
    UCHAR title[15][22]; // file names, NUL-terminated
    UCHAR num;           // number of entries
    ULONG total_size;    // total byte size of the entries
    ULONG size[15];      // byte size of each entry
} CFILE_INFO;

typedef struct _CARD
{
    UCHAR magic[2];     // "SC"
    UCHAR type;         // icon frame flag, 0x11 = one frame
    UCHAR blockEntry;   // number of 8 KB blocks of the file
    UCHAR title[64];    // save title text
    UCHAR reserve[28];  // reserved
    UCHAR clut[32];     // icon palette
    UCHAR icon[3][128]; // icon pixels, up to 3 frames
} _CARD;

typedef struct SAVE_DATA
{
    _CARD Card_head;                 // card header
    ULONG Game_play_time;            // play time in frames
    ULONG Front_play_time;           // Game_play_time snapshot taken by DOOR_EX.C; ENDING.C zeroes it
    UCHAR Max_item_num;              // inventory slot capacity
    UCHAR Stereo;                    // G.Sound_mode as saved (any SOUND_MODE_*)
    UCHAR Pl_id;                     // player character id
    UCHAR Save_area;                 // save area number (AREA_*)
    UCHAR Vol_Se;                    // sound effect volume
    UCHAR Vol_Bgm;                   // music volume
    UCHAR Key_idx;                   // key config index
    UCHAR Pl_poison_down;            // Player.Poison_down, the poison damage countdown
    USHORT Pl_poison_timer;          // Player.Poison_timer
    USHORT Dummy16;                  // Extreme Battle: Sce_timer (Save_push); ENDING.C stores a save count; the low byte is read
    ULONG Status_bak;                // G.Status_flg
    UCHAR Equip_id;                  // equipped weapon id
    UCHAR Equip_no;                  // equipped weapon inventory slot
    SHORT Pl_life;                   // player life
    USHORT Zonbi_cnt;                // zombie kill count
    USHORT Cure_cnt;                 // cure-item use count
    USHORT Save_cnt;                 // save count
    SHORT Pl_pos_x;                  // player x position
    SHORT Pl_pos_y;                  // player y position
    SHORT Pl_pos_z;                  // player z position
    ULONG Weapon_mugen;              // infinite-ammo weapon bits and aim setting (MUGEN_*, item\ITEM.H)
    USHORT Bgm_tbl[RDT_COUNT];       // music table per room
    SHORT F_atari;                   // hit area in front of the player; Sce_work_clr resets it to -1
    SHORT U_atari;                   // hit area at the actor position; Sce_work_clr resets it to -1
    SHORT Use_id;                    // item id used; Sce_work_clr resets it to -1
    SHORT Get_id;                    // item id picked up; Sce_work_clr resets it to -1
    SHORT Sce_work[8];               // scene work values
    SHORT DSce_work[4];              // door scene work values
    SHORT Sce_tmp_work[8];           // scene temporary work values
    SHORT Stage_no;                  // current stage number
    SHORT Room_no;                   // current room number
    SHORT Cut_no;                    // current cut number
    SHORT Room_no_old;               // previous room number
    SHORT Cut_no_old;                // previous cut number
    SHORT Sce_random;                // scene random seed
    SHORT Player_life;               // script variable; in Extreme Battle it selects the starting item set
    SHORT Sce_timer;                 // script timer; in Extreme Battle a level number
    SHORT Change_player;             // player id ROOM.C switches to at room load
    SHORT Def_em_set;                // default enemy set
    SHORT Def_aot_set;               // default AOT set
    SHORT Count_down_timer;          // countdown timer
    ULONG Scenario_flg[8];           // story events of the running scenario (SCENARIO_FLG_*, flag\FLAG_SCENARIO.H)
    ULONG Common_flg[8];             // story events, puzzle states, a few engine switches (COMMON_FLG_*, flag\FLAG_COMMON.H)
    ULONG Room_flg[2];               // current room scratch: [0] cleared on room load, [1] after every script pass (ROOM_FLG_*)
    ULONG Enemy_flg[8];              // by Em_set_flg number, Stage_no 0-2: set = does not spawn; a few script flags (ENEMY_FLG_*)
    ULONG Enemy_flg2[8];             // the same for Stage_no 3 and up and the 4th Survivor
    ULONG Item_flg[8];               // pickups gone in Stage_no 0-3, a few event flags (ITEM_FLG_*); bits 248-255 are also EX bombs
    ULONG Item_flg2[4];              // pickups gone in Stage_no 4 and up (ITEM_FLG2_*, flag\FLAG_ITEM.H)
    ULONG Item_c_flg[7];             // by ITEM_ALT_*: set once the item is examined, which gives it its alternate name
    ULONG Map_o_flg;                 // by map page: visited or given by a script (MAP_PAGE_*, flag\FLAG_MAP_O.H)
    ULONG Map_flg[5];                // bits 0-127 rooms visited (Stage_room_to_mapno), bits 128-138 room sprites (MAP_FLG_*)
    ULONG Map_c_flg;                 // rooms drawn in their changed colour on the map (MAP_C_FLG_*, flag\FLAG_MAP_C.H)
    ULONG Map_i_flg;                 // by map page: the page map is owned (MAP_PAGE_*; pages 7 and 8 use each other's bit)
    ULONG Pri_be_flg[16][4];         // [camera cut]: bit g shows background sprite group g; all set on room load
    ULONG File_flg;                  // never read or written
    ULONG Zapping_flg[2];            // events handed to the other scenario, clear results, EX door bit (ZAPPING_EVENT_*)
    ULONG Key_flg[2];                // unlocked doors and drawers (DOOR_LOCK_*, flag\FLAG_KEY.H)
    ITEM_WORK Item_work[11];         // inventory items
    ITEM_WORK Item_boxwork[64];      // item box items
    UCHAR File_tag_bk[FILE_TAG_NUM]; // numbers of the documents read, in order; FILE_TAG_NONE = free slot
    USHORT Pl_cdir_y;                // player facing angle (Player.Cdir_y), restored by TITLE.C
    UCHAR Scenario_clr_cnt;          // scenario clear count kept along the save chain by ENDING.C; above 1 allows ZAPPING_EVENT_20
    UCHAR Spl_poison;                // bit 0: sub-player poisoned (set by ESP_R.C)
    USHORT Spl_life;                 // sub-player life
    USHORT Ex_open_level;            // G.Ex_battle.Open_level, restored by a card load
    ULONG Ex_item_flg[8];            // EX item roll bits by Item_flg number; [7] low byte: complement of the bomb mask; never read
    ULONG Ex_item_flg2[4];           // the same by Item_flg2 number (Stage_no 4 and up)
    ULONG Ex_enemy_flg[8];           // mirrors Enemy_flg
    ULONG Ex_enemy_flg2[8];          // mirrors Enemy_flg2
    EX_RECORD Ex_rec[3];             // best record of each level
    ULONG Ex_run_time[3];            // section times of the last run
    ULONG Dummy[2];                  // unused
} SAVE_DATA;

typedef struct
{
    ULONG Game_play_time;    // play time in frames
    ULONG Front_play_time;   // SAVE_DATA.Front_play_time
    UCHAR Max_item_num;      // inventory slot capacity
    UCHAR Stereo;            // G.Sound_mode as saved (any SOUND_MODE_*)
    UCHAR Pl_id;             // player character id
    UCHAR Save_area;         // save area number (AREA_*)
    UCHAR Vol_Se;            // sound effect volume
    UCHAR Vol_Bgm;           // music volume
    UCHAR Key_idx;           // key config index
    UCHAR Pl_poison_down;    // poison damage countdown
    USHORT Pl_poison_timer;  // poison timer
    USHORT Dummy16;          // SAVE_DATA.Dummy16; only the low byte is read
    ULONG Status_bak;        // G.Status_flg
    UCHAR Equip_id;          // equipped weapon id
    UCHAR Equip_no;          // equipped weapon inventory slot
    SHORT Pl_life;           // player life
    USHORT Zonbi_cnt;        // zombie kill count
    USHORT Cure_cnt;         // cure-item use count
    USHORT Save_cnt;         // save count
    UCHAR Rest[0x80 - 0x22]; // rest of the block, copied but not read
} SAVE_BLOCK;

typedef struct CFILE_INFO_S
{
    UCHAR Pl;        // player id
    UCHAR Save_area; // save area
    USHORT Save_cnt; // save count
} CFILE_INFO_S;

typedef struct MWORK
{
    UCHAR Port;                                         // card port 0/1
    UCHAR Cdisp;                                        // blink phase of the text, 0 = visible half
    UCHAR Input_wait;                                   // frame countdown to the next typing step
    SCHAR Cursor_x;                                     // reveal index of the typed save line: -1 at start, -2 at the end
    UCHAR F_num[16];                                    // card file index per save slot, 0x0F = none
    UCHAR Wait_cnt;                                     // index into Input_wait_tbl
    UCHAR Scrl_ofs;                                     // top visible slot of the save list, 0..10
    UCHAR Scrl_disp;                                    // 0..31 timer of the scroll arrows
    UCHAR Pad_stop;                                     // 1 = pad input gated
    SHORT Bg_kido;                                      // fade level 0..30 of Bg_rect
    SHORT Scrl_cnt;                                     // list slide offset; 0 whenever the screen is drawn
    UCHAR Card_err_flg;                                 // set when OTHER_SLOT's card check fails; mutes the cancel sound
    UCHAR Card_poll_req;                                // card status poll requested
    UCHAR Card_ready;                                   // 1 when the last requested poll got event 1 (time-out)
    UCHAR Cursor_old;                                   // saved highlight row of the list
    ULONG Total_size;                                   // bytes of all files found by an empty-pattern search, 0x1E000 = card full
    RECT Bg_rect;                                       // background panel rect, FadeAdjust(3)
    CFILE_INFO File_info;                               // card directory
    CFILE_INFO_S File_info_s[15];                       // per-file summaries, unused
    struct
    {
        SAVE_DATA Save;                                 // card read buffer start: LOAD2 reads a whole file, Check_card a 0x80-byte save block
        UCHAR Tail[CARD_FILE_SIZE - sizeof(SAVE_DATA)]; // rest of the buffer, never read
    } Card;
    DR_MOVE Scrl_mask[2][2];                            // VRAM moves masking the scrolling list, [top/bottom strip][draw buffer]
    SAVE_BLOCK Save_info[15];                           // save blocks, one per slot
    UCHAR Ident_sel;                                    // 0 = original game saves, nonzero = Dual Shock saves (MC_FIND_*)
    UCHAR Sel_active_flg;                               // TRUE while FILE_SEL (or ERR_MESS for errors 2, 3) shows; never read
    UCHAR Mark_pulse;                                   // pulse phase 0..15 of the Original/Arrange label
    SCHAR Mark_step;                                    // pulse step, +1 or -1
    UCHAR Win_show_flg;                                 // 1 = show the IDENT_SEL window, 0 = skip it
    UCHAR Unk_11d9;                                     // unused; alignment byte before Win_kido
    SHORT Win_kido;                                     // fade level of the window rects
    RECT Win_rect[2];                                   // FadeAdjust(1) and (2) rects
} MWORK;

extern const UCHAR Mc_fname_tmpl[8];

/*
    memory card overlay task: suspends task TASK_MAIN, or else TASK_AUX,
    whichever has status 1, runs Card_access, signals that task and exits (the
    TASK_AUX case also clears Main.Bg_chg_flg); returns at once if neither has
    status 1
 */
VOID Mem_card(VOID);

#ifdef _MEM_CARD_C_

/*
    left X that centres message Msg on the 320 px screen: sums the glyph
    advances up to the end code 0xFE; codes from 0xEE add no width and the
    control codes of Mess_ctrl skip one operand byte

    Msg       message number (card_mes_ofs index)
    Mode      nonzero: Prop_tbl advance for codes below 0x57, otherwise 14 px per
              glyph; ignored by the TEX_PAL builds, which advance 8 px
    returns   X origin, (320 - width) / 2
 */
static INT Mess_center_x(INT Msg, INT Mode);

/*
    pixel width of message Msg, walked like Mess_center_x with Mode nonzero;
    the Japanese build advances 14 px per glyph and the TEX_PAL builds 8 px

    Msg       message number (card_mes_ofs index)
    returns   width in pixels
 */
static INT Mess_width(INT Msg);

#endif      // _MEM_CARD_C_

/*
    runs the memory card save/load menu until it is left; SYS_MEM_CARD set on
    entry selects load mode and is cleared. a load-mode exit sets it again
    when the menu is cancelled or an Extreme Battle or Hunk/Tofu save was
    loaded, not after a load applied by Load_pop
 */
VOID Card_access(VOID);

/*
    sets up the panel fades, clears the work block, loads the memory card
    background, fades in and initialises the scroll mask, window rects and
    menu fields

    Mode   0 = save, 1 = load (save mode has no identity window)
 */
VOID Cardaccess_init(CHAR Mode);

/*
    fades the card screen out and holds a full fade; in save mode outside the
    ending it also asks for the background to be redrawn

    Param   0 = save mode, otherwise load mode
 */
VOID Cardaccess_exit(INT Param);

/*
    draws the screen for state Rno: prompts, the save file list, cursor and
    errors, and updates the panel fades; in SAVE_DEMO it also advances the
    typing of the saved line (Cursor_x, Input_wait) and plays its sounds

    Rno        Card_access state
    Mode       0 = save, 1 = load
    Cursor     highlighted row
    Err_code   EMESS_* number shown by ERR_MESS and ERR_MESS2
 */
VOID Card_mess_disp(INT Rno, INT Mode, UINT Cursor, INT Err_code);

/*
    prints the "&" cursor glyph during the visible half of the blink (the
    TEX_PAL builds print it at X + 4)

    X   screen X
    Y   screen Y
 */
VOID Cursor_disp(ULONG X, ULONG Y);

/*
    fills F_num[0..14] with the pMwork->File_info index of the file for each
    save number (name digits 12-13), 0x0F for none

    F_num   receives the file index per save slot
 */
VOID Search_f_num(UCHAR* F_num);

/*
    lists the selected game's save files, fills F_num and reads each file's
    0x80-byte save block into Save_info; with no files or a read error it runs
    Card_check on the port

    F_num     receives the file index per save slot (see Search_f_num)
    returns   0 when the files were read, or the card check result: 3, the
              Card_format_check result, or 0
 */
INT Check_card(UCHAR* F_num);

/*
    steps the marker pulse and prints the "Original" or "Arrange" label for
    Ident_sel, moved one pixel with the pulse

    Mode   unused
 */
VOID Card_blink_head(ULONG Mode);

/*
    requests the card status of Port; when the request is accepted, flags the
    main loop to read the event

    Port      card port 0/1
    returns   nonzero when the previous poll got the time-out event, else 0
 */
BOOL Card_poll(INT Port);

/*
    shows the checking message and runs Card_check on both slots

    returns   bit 0: slot 1 failed, bit 1: slot 2 failed (the Card_check result
              was 1 or 3)
 */
UINT Wslot_check(VOID);

/*
    builds the card header title for file number Cursor + 1: game, mode
    letter, file number, character, save count and save area name

    Mess        receives the title
    Save_data   unused
    Cursor      save slot, from 0
 */
VOID Card_mess_make(VOID* Mess, ULONG Save_data, CHAR Cursor);

/*
    stores the player id, position, direction, life, poison state, equipment,
    play time (zero during the ending), mode flags, sound volumes, G.Sound_mode
    and key config in the save data
 */
VOID Save_push(VOID);

/*
    applies the loaded save data: status and mode flags, cut, sound volumes,
    G.Sound_mode, equipment, life, poison state and key config
 */
VOID Load_pop(VOID);

/*
    clears the four SwCARD events by testing them
 */
VOID Clear_event(VOID);

/*
    clears the three HwCARD events by testing them
 */
VOID Clear_event2(VOID);

/*
    creates file Name on card Port and writes Cap bytes from Head, up to 3
    attempts, each checked only by reading 512 bytes back

    Head      save image starting with a _CARD; its blockEntry and title are set here
    Port      card port 0/1
    Name      file name
    Title     title text, copied into the _CARD
    Cap       bytes to write
    returns   0 ok, 1 open for writing failed, 2 write or read-back failed
 */
ULONG Card_write(VOID* Head, CHAR Port, CHAR* Name, CHAR* Title, UINT Cap);

/*
    reads Cap bytes at Offset of file Name on card pMwork->Port, up to 3
    attempts

    Head      receives the data
    Name      file name
    Cap       bytes to read
    Offset    byte offset in the file
    returns   0 ok, 2 failed
 */
ULONG Card_read(VOID* Head, CHAR* Name, size_t Cap, off_t Offset);

/*
    lists the files on card Port that match Pattern and empties the unused
    names

    Port      card port 0/1
    Buff      receives the names, sizes, count and total size
    Pattern   file name pattern; "" matches all
 */
VOID Card_search(CHAR Port, CFILE_INFO* Buff, CHAR* Pattern);

/*
    polls the card status of Port up to 8 times, stopping early when an even
    event code repeats; a new card (2) is cleared

    Port      card port 0/1
    returns   0 ok, 1 time-out, 3 error
 */
UINT Card_check(INT Port);

/*
    loads the card directory info of Port up to 3 times; the result is
    undefined if _card_load is never accepted

    Port      card port 0/1
    returns   0 on success, else the last event (1 time-out, 2 new or
              unformatted, 3 error)
 */
INT Card_format_check(INT Port);

/*
    formats the card in Port

    Port      card port 0/1
    returns   0 on success
 */
UINT Card_format(INT Port);

/*
    waits for a SwCARD event

    returns   0 I/O end, 1 time-out, 2 new card, 3 error or poll count exhausted
 */
ULONG Get_card_event(VOID);

/*
    waits for a HwCARD event

    returns   0 I/O end, 1 time-out, 2 error, 3 poll count exhausted
 */
ULONG Get_card_event2(VOID);

/*
    issues _card_clear on Port up to 10 times until the HwCARD I/O end event

    Port      card port 0/1
    returns   0 on I/O end, else the last event (2 if no request was accepted)
 */
INT Card_clear(INT Port);

#endif      // MEM_CARD_H
