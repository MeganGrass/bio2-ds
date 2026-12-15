/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MAIN.H
 */

#ifndef MAIN_H
#define MAIN_H

#include "TYPES.H"

#include <LIBGPU.H>
#include <LIBGTE.H>
#include "EM_SET.H"
#include "EM_SUB.H"
#include "EX_BATTLE.H"
#include "MEM_CARD.H"
#include "OMA.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SCA.H"
#include "STATUS.H"
#include "ROOM\ROOM.H"
#include "SCE\SCE_FADE.H"
#include "SCE\SCE_SCRIPT.H"

#define BG_SECTOR_SIZE              (CD_SECTOR / 64)    // background sector size in 64-byte units

#define ChecksumBS(room, cut)       (((UCHAR (*)[CUT_MAX])G.pBs_check_sum)[room][cut])  // G.pBs_check_sum entry of a cut in a room (CUT_MAX cuts per room)

#define SAV_DATA_LEON_A             0   // G.Save_dat: INIT_TBL.DAT record a new game starts from
#define SAV_DATA_LEON_B             1
#define SAV_DATA_CLAIRE_A           2
#define SAV_DATA_CLAIRE_B           3
#define SAV_DATA_4TH_SURVIVOR       4
#define SAV_DATA_EX_BATTLE          5

#define OT0_LEN                     8       // entries of G.Ot0 (ClearOTagR length); drawn last (front)
#define OT1_LEN                     1024    // entries of G.Ot1; main table
#define OT2_LEN                     16      // entries of G.Ot2; drawn first (back)
#define OT0_BACK                    (OT0_LEN - 1) // last Ot0 entry, drawn first of its table
#define OT1_BACK                    (OT1_LEN - 1) // last Ot1 entry
#define OT2_BACK                    (OT2_LEN - 1) // last Ot2 entry, drawn before everything else
#define OT_PAUSE                    1       // Ot0 layer of the pause overlay; lower layers are drawn further in front
#define OT_CURTAIN                  4       // Ot0 layer of the cinema curtain

#define CTPAGE(g)                   (*(USHORT*)&(g).Ctpage)                 // G.Ctpage and G.Cclut (neighbouring bytes) as one halfword
#define CLUT_PAGE(tpage, clut)      ((tpage) | ((clut) << 8))               // tpage in the low byte, clut in the high byte
#define SetTexturePage(tpage, clut) (CTPAGE(G) = CLUT_PAGE(tpage, clut))    // sets G.Ctpage and G.Cclut

#define RGB(r, g, b)                ((r) | ((g) << 8) | ((b) << 16))    // colour in GPU r0/g0/b0 byte order, red in the low byte
#define FT4_CODE                    0x2C000000      // POLY_FT4 code byte, to OR into an r0/g0/b0/code word
#define FT4_SEMI_CODE               0x2E000000      // same for a semi-transparent POLY_FT4

#define FADE_ATTR(slot, blend)      ((slot) | ((blend) << 8))   // first argument of Fade_set: slot in bits 0-7, FADE_BLEND_* in bits 8-15
#define FadeSet(slot, blend, add, mask, pri)    Fade_set(FADE_ATTR(slot, blend), add, mask, pri)    // Fade_set with slot and blend given separately

#define FADE_MASK_RGB               (FADE_MASK_RED | FADE_MASK_GREEN | FADE_MASK_BLUE)  // all colour channels of the Fade_set mask

#define SysFlag(mask)               (G.System_flg & (mask))     // bits of mask set in G.System_flg (SYS_*)
#define StatFlag(mask)              (G.Status_flg & (mask))     // bits of mask set in G.Status_flg (STAT_*)
#define StopFlag(mask)              (G.Stop_flg & (mask))       // bits of mask set in G.Stop_flg (STOP_*)

#define GLOBAL_CLR_WORDS            (((INT)&((GLOBAL*)0)->SaveData + sizeof(SAVE_DATA) - \
                                      (INT)&((GLOBAL*)0)->Status_flg) / sizeof(ULONG))  // Memclr word count from G.Status_flg to the end of G.SaveData

#define PauseCnt                    (Main.Padoff_stop_flg[0][0])          // Main.Padoff_stop_flg: frames the pause screen has been up
#define pPauseCnt                   (pMain->Padoff_stop_flg[0][0])        // PauseCnt through the local pMain
#define LogoSync                    (Main.Padoff_stop_flg[0][1])          // LOGO_SYNC_*: handshake between the warning/logo tasks
#define GamePause                   (Main.Padoff_stop_flg[1][0])          // TRUE while the game is paused with Start
#define SkipState                   (Main.Padoff_stop_flg[1][1])          // SKIP_*: how the last demo or movie ended
#define KeyPauseHeld                (*(USHORT*)Main.Padoff_stop_flg[2])   // pad 1 buttons held while paused (R3 counts as Start)
#define KeyPausePressed             (*(USHORT*)Main.Padoff_stop_flg[3])   // pad 1 buttons newly pressed while paused

#define LOGO_SYNC_NONE              0   // LogoSync: no handshake in progress
#define LOGO_SYNC_SHOWN             1   // warning screen is up, waiting to be released
#define LOGO_SYNC_RELEASE           2   // the waiting task may carry on

#define SKIP_NONE                   0   // SkipState: the demo or movie ran to its end, or is playing
#define SKIP_DEMO                   1   // the demo was cut short
#define SKIP_MOVIE                  2   // the movie was cancelled with START or timed out

#if defined(_MSC_VER)
#define trap(code) ((VOID)0)
#else
#define trap(code) __asm__ volatile ("break %0" : : "i"(code))  // PSX break instruction
#endif // _MSC_VER

#define BgSetMode(mode, r, g, b)    Bg_set_mode(mode, RGB(r, g, b))     // Bg_set_mode with the colour as three components
#define FadeAdjust(slot, level, r, g, b, rect) Fade_adjust(slot, level, RGB(r, g, b), rect)  // Fade_adjust with the colour as three components

typedef struct FADE
{
    SHORT Kido;         // fade level, tile brightness is Kido >> 7; negative = finished/off
    SHORT Add;          // added to Kido every frame by System_trans
    UCHAR Hrate;        // FADE_BLEND_*, the semi-transparency rate (tpage bits 5-6)
    UCHAR Mask_r;       // 0xFF or 0, ANDed with the brightness for red
    UCHAR Mask_g;       // same for green
    UCHAR Mask_b;       // same for blue
    UCHAR Pri;          // ordering-table entry the tile is linked into
    TILE T[2];          // fade overlay tile, one per display buffer
    DR_MODE Dr_mode[2]; // fade draw mode, one per display buffer
    RECT Rect;          // screen rect written by Fade_set and Fade_adjust
} FADE;

typedef struct DBUF
{
    DRAWENV Draw;       // draw environment
    DISPENV Disp;       // display environment
    DR_MODE Curtain_Dm; // curtain draw mode
    DR_MODE Pause_Dm;   // pause overlay draw mode
    TILE Bg_clr;        // background clear tile
} DBUF;

typedef struct MAIN
{
    DBUF Db[2];                  // front/back display buffers
    DBUF* pDb;                   // current display buffer
    ULONG Pad_rmask;             // buttons with auto-repeat (Pad_rep_set); drives SYS_PAD_REPEAT
    UCHAR Pad_wait_time;         // held frames before the first repeat after a new press
    UCHAR Pad_repeat_time;       // held frames between later repeats
    UCHAR Vloop;                 // VSync wait count passed to VSync
    UCHAR Bg_chg_flg;            // BG_CHG_*; non-zero: Bg_draw runs this frame
    FADE Fade[4];                // fade-effect slots
    RECT Rect;                   // background rect that Bg_draw reads back with StoreImage
    UCHAR Bg_mode;               // BG_MODE_*, set by Bg_set_mode
    UCHAR Curtain_kido;          // grey level of the top and bottom curtain tiles
    UCHAR Key_idx;               // active key-config index
    UCHAR Scrl_type;             // non-zero: Swap_Cbuff skips the first 20 bytes of one scroll buffer
    UCHAR Padoff_stop_flg[4][2]; // pause state, used through PauseCnt, LogoSync, GamePause, SkipState, KeyPauseHeld, KeyPausePressed
    UCHAR Pollhost_flg;          // non-zero: main executes trap(0x400) every frame; never set
} MAIN;

typedef struct BS_INFO
{
    INT ofs;  // word at chunk size - 8: offset in the chunk of the SLD-compressed TIM data
    INT flag; // word at chunk size - 4: non-zero when the chunk carries TIM data
} BS_INFO;

typedef struct GLOBAL
{
    ULONG Ot0[2][OT0_LEN];         // GPU ordering table drawn last (front), one per display buffer
    ULONG* pOt0;                   // current-buffer Ot0 head
    ULONG Ot1[2][OT1_LEN];         // main GPU ordering table, one per display buffer
    ULONG* pOt1;                   // current-buffer Ot1 head
    ULONG Ot2[2][OT2_LEN];         // GPU ordering table drawn first (back), one per display buffer
    ULONG* pOt2;                   // current-buffer Ot2 head
    UCHAR Padd_data[2][36];        // raw pad data, one block per controller port
    ULONG Padd;                    // current buttons: pad 1 in bits 0-15, pad 2 in bits 16-31
    ULONG Padd_trg;                // pad buttons pressed this frame
    USHORT Padd1;                  // current pad 1 button state
    USHORT Padd1_trg;              // pad 1 buttons pressed this frame
    USHORT Padd2;                  // current pad 2 button state
    USHORT Padd2_trg;              // pad 2 buttons pressed this frame
    ULONG Key;                     // logical KEY_* bits mapped from Padd by the key config
    ULONG Key_trg;                 // KEY_* bits pressed this frame
    ULONG Key_old;                 // previous-frame Key
    ULONG Random;                  // random-number state; Rnd uses the low 16 bits
    ULONG* pPl_emd_top;            // player weapon work: 20 PARTS_W followed by the weapon data
    ULONG* pPl_pac_top;            // player weapon packet area
    ROOM_WORK* pRoom;              // current room data pointer
    UCHAR* pFree_work_head;        // start of the shared free-work heap
    UCHAR* pFree_work;             // current free-work allocation pointer
    ENEMY_WORK* pEm;               // current enemy work pointer
    ENEMY_WORK** ppEnemy_end;      // end of the active-enemy pointer table
    VCUT* Cccut;                   // first cut-table record of the current cut
    VCUT* Cccut_next;              // first cut-table record of cut Next_cut_no
    CODE_PTR pPldamage_Em[64];     // player damage handlers registered by enemy code, index Id - 0x10
    CODE_PTR pPldie_Em[64];        // player death handlers registered by enemy code, index Id - 0x10
    UCHAR* pBs_check_sum;          // per-(room,cut) background checksum table
    USHORT* pXa_sector;            // per-stage XA sector table
    ULONG* pOld_tim;               // last TIM mapped by the model setup in SCE0.C
    ULONG* pOld_tmd;               // last TMD mapped by OM.C/SCE0.C
    IN_DOOR_WORK* pSce_aot_on;     // door data stored by SCE_AT.C for the door being used
    ULONG* Sp_bak;                 // saved stack pointer while the scratchpad stack is in use
    SCE_AOT* Sce_aot[32];          // scene AOT (area-of-trigger) table
    SCE_AOT* pAot_data;            // current AOT record pointer
    ULONG Game_time_offset;        // VSync count from which unsaved play time is measured
    UCHAR Cbuf_id;                 // current display-buffer index
    UCHAR Sound_mode;              // option bits, SOUND_MODE_*
    UCHAR Bk_equip_no;             // backup of St.Equip_item_no
    UCHAR Bk_item_num;             // backup of SaveData.Max_item_num
    ITEM_WORK Bk_item_work[10];    // backed-up inventory snapshot
    KAGE_WORK9 Kage9[5];           // 9-point shadow work table
    KAGE_WORK Kage[50];            // shadow work table
    USHORT* pBs_size;              // per-(room,cut) background chunk-size table
    VOID* pFree;                   // next free address of the Get_work allocator
    SCA_DATA* pSca_hit_data[32];   // collision hit-shape table pointers (SCA_HIT_MAX entries, see SCA.H)
    ULONG Rbj_set_flg;             // FLAG_RBJ_SET: bit n (from the top) makes Rbj_reset drop room RBJ entry n; cleared by Set_room
    ULONG System_flg;              // system state flags
    ULONG Unknown_Flg;             // not used
    UCHAR Window_no;               // Windows screen selector (low 2 bits) and Computer_init argument (high nibble)
    UCHAR Mirror_flg;              // mirror plane axis: 0 = Z, 1 = X, 2 = Y
    SHORT Mirror_pos;              // coordinate of the mirror plane
    SHORT Mirror_max;              // upper bound of the mirror along its other horizontal axis
    SHORT Mirror_min;              // lower bound of the mirror along its other horizontal axis
    UCHAR Save_cursor;             // memory card file list position: low nibble row, high nibble scroll
    UCHAR Font_stage_no;           // stage whose font TIM is loaded (Set_stage), STAGE_n
    UCHAR Save_dat;                // SAV_DATA_*
    UCHAR Pdemo_no;                // player demo to play next, 0..2
    VECTOR Wep_hit_pos;            // weapon hit position
    EX_BATTLE Ex_battle;           // Extreme Battle result data (EX_BATTLE.H); Init_global does not clear it
    ULONG Status_flg;              // status flags
    ULONG Stop_flg;                // processing-stop flags
    ULONG Use_flg[4];              // script flag array tested by item id when an item is used; cleared by Sce_work_clr
    UCHAR Ctpage;                  // texture page used by Mapping_tim and new models
    UCHAR Cclut;                   // CLUT row used by Mapping_tim and new models
    UCHAR Next_cut_no;             // cut number to switch to
    UCHAR Enemy_num;               // active enemy count
    USHORT Room_enemy_flg;         // ROOM_EF_*; some sites read it with Room_player_flg as one ULONG
    USHORT Room_player_flg;        // ROOM_PF_*
    PLAYER_WORK Player;            // player work data
    ENEMY_WORK* pEnemy[34];        // active-enemy pointer table
    CODE_PTR Em_move_tbl[96];      // enemy move-routine jump table
    CODE_PTR Em_ov_mtbl[2][96];    // enemy-overlay move-routine jump table
    EM_BIN_INFO Em_bin_info[2];    // loaded enemy-overlay binary info
    OBJ_MODEL_WORK Ob_model[32];   // object-model work table
    OBJ_MODEL_WORK* pObj_work_end; // end of the active object-model table
    SHORT Root_rot;                // not used
    SHORT Root_area_no;            // not used
    SHORT Root_dest_x;             // not used
    SHORT Root_dest_z;             // not used
    UCHAR nSce_aot;                // number of active scene AOT records
    UCHAR Get_item_id;             // id of the item just picked up
    USHORT Pdemo_cnt;              // player-demo playback frame counter
    UCHAR Up_event_no;             // cleared by PC_EVENT.C, never read
    UCHAR Up_eve_rtn;              // routine step of the PC_EVENT.C screens
    UCHAR Up_key_rtn;              // WFRAME_*: frame animation request and state (PC_EVENT.C, PC_SYS.C)
    UCHAR Up_wnd_rtn;              // WFRAME_GROW / _SHRINK for Wframe_move (PC_EVENT.C, PC_SYS.C)
    USHORT Movie_Isrgb24;          // 1 when the current movie is RGB24
    UCHAR Movie_id;                // current movie id
    UCHAR Ibox_Futa_no;            // Ob_model index of the item-box lid
    SHORT Light3_pos_x;            // not used
    SHORT Light3_pos_y;            // not used
    SHORT Light3_pos_z;            // not used
    USHORT Light3_L;               // not used
    UCHAR Light3_col[4];           // not used
    UCHAR Memcard_rtn;             // not used
    UCHAR Front_func_rtn;          // step of Front_func: SCE_KEY_LOST_* or SCE_HIKIDASHI_* (SCE_AT.H)
    UCHAR Back_func_rtn;           // step of Back_func: SCE_SAVE_* or SCE_ITEMBOX_* (SCE_AT.H)
    UCHAR Em_se_set_no;            // enemy sound-effect set index, 0xFF = none
    ULONG Em_default;              // dummy work whose address fills the unused pEnemy slots (ROOM.C)
    ULONG Unknown_Buffer[145];     // not used
    SHORT Scrl_y;                  // background scroll row offset (Swap_Cbuff), set by Sce_scr_move
    SHORT Scrl_flg;                // bit 0 swaps the two scroll buffers in Swap_Cbuff; never set
    CODE_PTR Front_func;           // handler called by GAME.C each frame while set (SCE_AT.C)
    CODE_PTR Back_func;            // second such handler, called later in the frame (SCE_AT.C)
    UCHAR Font_type;               // non-zero loads the alternate room RDT set (ROOM.C)
    UCHAR Vib_stop_flg;            // non-zero stops Pad_set updating the motors (set by DIEDEMO.C)
    UCHAR Unknown_pad[2];          // pads SaveData to its struct offset
    SAVE_DATA SaveData;            // save-game data
    UCHAR Pad[12];                 // not used
} GLOBAL;

extern MATRIX LIGHTMATRIX;
extern MATRIX COLORMATRIX;
extern MATRIX GsMWSMATRIX;
extern UCHAR Pad_act_align[6];
extern ULONG Ev0;
extern ULONG Ev1;
extern ULONG Ev2;
extern ULONG Ev3;
extern ULONG Ev10;
extern ULONG Ev11;
extern ULONG Ev13;
extern GLOBAL G;
extern MAIN Main;

/*
    runs Init_system, then the frame loop: pause handling and soft reset
    (SYS_RESET), pad polling, the task scheduler, and either the SYS_FADE_OUT
    drawing or fades, buffer swap and CD control. pauses on Start, or when pad 1
    is missing; the Japanese build only when pad 1 is missing
 */
VOID main(VOID);

/*
    one-time startup: initialises the scheduler, graphics, CD, memory card and
    pads, resets the globals and queues the Init_main task (TASK_MAIN) and
    InitGeom_func (TASK_SUB, TASK_AUX)
 */
VOID Init_system(VOID);

/*
    task entry that initialises the GTE and exits
 */
VOID InitGeom_func(VOID);

/*
    startup task: initialises sound, VRAM and the fade tiles, runs the Logo
    task and waits for its fade-in, opens the card events, resets the MDEC,
    sets up the curtain and pause tiles, loads TEX_TIM (TEX_PAL_TIM with
    LOCALE_TEX_PAL), sets audio, pad and random defaults and SYS_INTRO_PENDING,
    then chains to TASK_TITLE
 */
VOID Init_main(VOID);

/*
    waits for drawing and VSync, runs Snd_se_call, sets the draw and display
    environments and sets Bg_chg_flg to BG_CHG_NEW_CUT when Next_cut_no
    differs from the current cut (unless STAT_BG_HOLD). runs Movie while
    SYS_MOVIE is set. in BG_MODE_ROOM it either redraws a changed background
    with Bg_draw (swapping the VRAM half each buffer uses; nothing else is drawn
    that frame unless a movie plays) or uploads the scroll buffers;
    BG_MODE_CLEAR adds the clear tile. draws Ot2, Ot1 and Ot0, flips Cbuf_id and,
    unless a movie plays, clears Bg_chg_flg
 */
VOID Swap_Cbuff(VOID);

/*
    sets Main.Bg_mode; for BG_MODE_CLEAR also gives both clear tiles the colour
    Rgb and the full-screen rect

    Mode      BG_MODE_*
    Rgb       colour, RGB(r, g, b); used only for BG_MODE_CLEAR
 */
VOID Bg_set_mode(ULONG Mode, ULONG Rgb);

/*
    makes Next_cut_no the current cut, sets up its sprites (Psp_set, unless
    SYS_PSP_OFF), reads its BS chunk from CD (unless SYS_BS_READ_SKIP, which
    is then cleared), maps any TIM data packed in it, MDEC-decodes the
    background into the draw buffer, keeps a copy in BG_IMG_BUF and sets the
    cut's camera. with Bg_chg_flg BG_CHG_REDRAW it starts at the decode of the
    already loaded data. the pad motors are stopped meanwhile
 */
VOID Bg_draw(VOID);

/*
    starts a fade over the full screen; the level starts at 0, or at Add + 0x8000
    when Add is negative

    Attr      FADE_ATTR(slot, blend): fade slot 0-3 and FADE_BLEND_* mixing of the fade colour
    Add       level change per frame
    Mask      colour channels enabled, FADE_MASK_*
    Pri       ordering table entry of the tile
 */
#if defined(MAIN_TU_ALT_DECL)
INT Fade_set(USHORT Attr, INT Add, ULONG Mask, ULONG Pri);
#else
VOID Fade_set(USHORT Attr, SHORT Add, ULONG Mask, ULONG Pri);
#endif

/*
    sets the level of a fade slot, writes the colour to the current buffer's
    tile and sets its screen rect. System_trans recomputes the colour from the
    level and mask

    No        fade slot, 0-3
    Kido      fade level
    Rgb       tile colour, RGB(r, g, b)
    Rect      screen rect of the fade, NULL for the full screen
 */
VOID Fade_adjust(ULONG No, ULONG Kido, ULONG Rgb, RECT* Rect);

/*
    turns a fade slot off by setting its level to -1

    No        fade slot, 0-3
 */
VOID Fade_off(ULONG No);

/*
    tests whether a fade slot has finished

    No        fade slot, 0-3
    returns   1 when the level is negative (finished or off), 0 while the fade runs
 */
ULONG Fade_status(ULONG No);

/*
    advances and queues every active fade slot (slots 0-2 in Ot0, slot 3 in
    Ot2), ramps the curtain level up while STAT_CINESCO is set and down
    otherwise, and queues the curtain tiles unless SYS_CURTAIN_OFF
 */
VOID System_trans(VOID);

/*
    zeroes G from Status_flg to the end of SaveData (GLOBAL_CLR_WORDS), turns
    the fades off, marks the old room and cut as none, resets the pad bytes
    and message flags, keeps only selected System_flg bits and copies
    Main.Key_idx into the save data. the DISC2 build then sets STAT_PLAYER; the
    Japanese build also clears SYS_WESTERN_VER
 */
VOID Init_global(VOID);

/*
    tests the player against the switch regions of cut Next_cut_no (the
    records after Cccut_next[0]) and changes to the Tcut of the first match

    Flg       non-zero: re-select Next_cut_no when no region matches
    returns   1 when the cut was changed, else 0
 */
ULONG Cut_check(ULONG Flg);

/*
    sets Next_cut_no and points Cccut_next at that cut's first record

    Fc        cut number
 */
VOID Cut_change(ULONG Fc);

/*
    finds the first record of the room's cut table whose Fcut matches; the
    search has no end check

    Fc        cut number
    returns   the record
 */
VCUT* Ccut_search(ULONG Fc);

/*
    tests the XZ position of p against both wedges of the record's quad (at
    corner 0 and corner 2); edges count as inside

    p         position, y is ignored
    cp        cut record
    returns   1 when p is inside both wedges, else 0
 */
ULONG Hit_ck_point4(VECTOR* p, VCUT* cp);

/*
    tests the XZ position of p against the rectangle X..X+W, Z..Z+D; edges
    count as inside

    p         position, y is ignored
    q         rectangle
    returns   1 when p is inside, else 0
 */
ULONG Hit_ck_box(VECTOR* p, BOX* q);

/*
    opens and enables the SwCARD and HwCARD memory card events (Ev0-Ev3, Ev10,
    Ev11, Ev13)
 */
VOID Card_event_set(VOID);

/*
    warning screen task: loads GWARNING_TIM, fades it in, sets LogoSync to
    LOGO_SYNC_SHOWN, waits until another task sets LOGO_SYNC_RELEASE, fades
    out, restores the flat background, clears LogoSync and exits. in the PAL
    locales (PAL_LOGO) it then plays movie PAL_LOGO_STR
 */
VOID Logo(VOID);

#endif      // MAIN_H
