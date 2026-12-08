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

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "EM_SET.H"
#include "EM_SUB.H"
#include "MEM_CARD.H"
#include "OMA.H"
#include "PLAYER.H"
#include "STATUS.H"
#include "DEF\SCENARIO.H"

struct tagFADE
{
    SHORT Kido;             // fade level, tile brightness is Kido >> 7; negative = finished/off
    SHORT Add;              // added to Kido every frame by System_trans
    UCHAR Hrate;            // FADE_BLEND_*, the semi-transparency rate (tpage bits 5-6)
    UCHAR Mask_r;           // 0xFF or 0, ANDed with the brightness for red
    UCHAR Mask_g;           // same for green
    UCHAR Mask_b;           // same for blue
    UCHAR Pri;              // ordering-table entry the tile is linked into
    TILE T[2];              // fade overlay tile, one per display buffer
    DR_MODE Dr_mode[2];     // fade draw mode, one per display buffer
    RECT Rect;              // screen rect written by Fade_set and Fade_adjust
};

struct tagDBUF
{
    DRAWENV Draw;         // draw environment
    DISPENV Disp;         // display environment
    DR_MODE Curtain_Dm;   // curtain draw mode
    DR_MODE Pause_Dm;     // pause overlay draw mode
    TILE Bg_clr;          // background clear tile
};

struct tagMAIN
{
    DBUF Db[2];                         // front/back display buffers
    DBUF* pDb;                          // current display buffer
    ULONG Pad_rmask;                    // buttons with auto-repeat (Pad_rep_set); drives SYS_PAD_REPEAT
    UCHAR Pad_wait_time;                // held frames before the first repeat after a new press
    UCHAR Pad_repeat_time;              // held frames between later repeats
    UCHAR Vloop;                        // VSync wait count passed to VSync
    UCHAR Bg_chg_flg;                   // non-zero: Bg_draw runs this frame; 2 = redraw from the loaded BS data
    FADE Fade[4];                       // fade-effect slots
    RECT Rect;                          // background rect that Bg_draw reads back with StoreImage
    UCHAR Bg_mode;                      // BG_MODE_* (def\FLAG.H), set by Bg_set_mode
    UCHAR Curtain_kido;                 // grey level of the top and bottom curtain tiles
    UCHAR Key_idx;                      // active key-config index
    UCHAR Scrl_type;                    // non-zero: Swap_Cbuff skips the first 20 bytes of one scroll buffer
    UCHAR Padoff_stop_flg[4][2];        // [0][0] pause frame count, [0][1] logo handshake, [1][0] paused,
                                        // [1][1] demo/movie state, [2] and [3] pause buttons as halfwords
                                        // ([1][0] is never set non-zero, and [2] and [3] are never written, in
                                        // the Japanese build)
    UCHAR Pollhost_flg;                 // non-zero: main executes break 0x400 every frame; no setter found
};

// layout of the 8-byte trailer ending a background BS chunk; Bg_draw reads the two words by
// offset and no code uses this type
typedef struct tagBS_INFO
{
    INT ofs;   // offset in the chunk of the SLD-compressed TIM data
    INT flag;  // non-zero when the chunk carries TIM data
} BS_INFO;

// global work area G
struct tagGLOBAL
{
    ULONG Ot0[2][8];                   // GPU ordering table drawn last (front), one per display buffer
    ULONG* pOt0;                       // current-buffer Ot0 head
    ULONG Ot1[2][1024];                // main GPU ordering table, one per display buffer
    ULONG* pOt1;                       // current-buffer Ot1 head
    ULONG Ot2[2][16];                  // GPU ordering table drawn first (back), one per display buffer
    ULONG* pOt2;                       // current-buffer Ot2 head
    UCHAR Padd_data[2][36];            // raw pad data, one block per controller port
    ULONG Padd;                        // current buttons: pad 1 in bits 0-15, pad 2 in bits 16-31
    ULONG Padd_trg;                    // pad buttons pressed this frame
    USHORT Padd1;                      // current pad 1 button state
    USHORT Padd1_trg;                  // pad 1 buttons pressed this frame
    USHORT Padd2;                      // current pad 2 button state
    USHORT Padd2_trg;                  // pad 2 buttons pressed this frame
    ULONG Key;                         // logical KEY_* bits mapped from Padd by the key config
    ULONG Key_trg;                     // KEY_* bits pressed this frame
    ULONG Key_old;                     // previous-frame Key
    ULONG Random;                      // random-number state; Rnd uses the low 16 bits
    ULONG* pPl_emd_top;                // player weapon work: 20 PARTS_W followed by the weapon data
    ULONG* pPl_pac_top;                // player weapon packet area
    ROOM_WORK* pRoom;                  // current room data pointer
    UCHAR* pFree_work_head;            // start of the shared free-work heap
    UCHAR* pFree_work;                 // current free-work allocation pointer
    ENEMY_WORK* pEm;                   // current enemy work pointer
    ENEMY_WORK** ppEnemy_end;          // end of the active-enemy pointer table
    VCUT* Cccut;                       // first cut-table record of the current cut
    VCUT* Cccut_next;                  // first cut-table record of cut Next_cut_no
    CODE_PTR pPldamage_Em[64];         // player damage handlers registered by enemy code, index Id - 0x10
    CODE_PTR pPldie_Em[64];            // player death handlers registered by enemy code, index Id - 0x10
    UCHAR* pBs_check_sum;              // per-(room,cut) background checksum table
    USHORT* pXa_sector;                // per-stage XA sector table
    ULONG* pOld_tim;                   // last TIM mapped by the model setup in SCE0.C
    ULONG* pOld_tmd;                   // last TMD mapped by OM.C/SCE0.C
    IN_DOOR_WORK* pSce_aot_on;         // door data stored by SCE_AT.C for the door being used
    ULONG* Sp_bak;                     // saved stack pointer while the scratchpad stack is in use
    SCE_AOT* Sce_aot[32];              // scene AOT (area-of-trigger) table
    SCE_AOT* pAot_data;                // current AOT record pointer
    ULONG Game_time_offset;            // VSync count from which unsaved play time is measured
    UCHAR Cbuf_id;                     // current display-buffer index
    UCHAR Sound_mode;                  // option bits, SOUND_MODE_* in def\FLAG.H
    UCHAR Bk_equip_no;                 // backup of St.Equip_item_no
    UCHAR Bk_item_num;                 // backup of SaveData.Max_item_num
    ITEM_WORK Bk_item_work[10];        // backed-up inventory snapshot
    KAGE_WORK9 Kage9[5];               // 9-point shadow work table
    KAGE_WORK Kage[50];                // shadow work table
    USHORT* pBs_size;                  // per-(room,cut) background chunk-size table
    VOID* pFree;                       // next free address of the Get_work allocator
    SCA_DATA* pSca_hit_data[32];       // collision hit-shape table pointers
    ULONG Rbj_set_flg;                 // one bit per room RBJ entry, bit 31 first: set entries are dropped at room load
    ULONG System_flg;                  // system state flags
    ULONG Unknown_Flg;                 // no use found
    UCHAR Window_no;                   // Windows screen selector (low 2 bits) and Computer_init argument (high nibble)
    UCHAR Mirror_flg;                  // mirror plane axis: 0 = Z, 1 = X, 2 = Y
    SHORT Mirror_pos;                  // coordinate of the mirror plane
    SHORT Mirror_max;                  // upper bound of the mirror along its other horizontal axis
    SHORT Mirror_min;                  // lower bound of the mirror along its other horizontal axis
    UCHAR Save_cursor;                 // memory card file list position: low nibble row, high nibble scroll
    UCHAR Dummy8[3];                   // [0] stage of the loaded font TIM, [1] initial-data case, [2] next player demo
    VECTOR Wep_hit_pos;                // weapon hit position
    UCHAR ExData[64];                  // Extreme Battle data exchanged with the save data and result screens
    ULONG Status_flg;                  // status flags
    ULONG Stop_flg;                    // processing-stop flags
    ULONG Use_flg[4];                  // script flag array tested by item id when an item is used; cleared by Sce_work_clr
    UCHAR Ctpage;                      // texture page used by Mapping_tim and new models
    UCHAR Cclut;                       // CLUT row used by Mapping_tim and new models
    UCHAR Next_cut_no;                 // cut number to switch to
    UCHAR Enemy_num;                   // active enemy count
    USHORT Room_enemy_flg;             // ROOM_EF_* (DEF\FLAG.H); EM2D.C uses it as a countdown; some sites
                                       // read it with Room_player_flg as one ULONG
    USHORT Room_player_flg;            // ROOM_PF_* (DEF\FLAG.H)
    PLAYER_WORK Player;                // player work data
    ENEMY_WORK* pEnemy[34];            // active-enemy pointer table
    CODE_PTR Em_move_tbl[96];          // enemy move-routine jump table
    CODE_PTR Em_ov_mtbl[2][96];        // enemy-overlay move-routine jump table
    EM_BIN_INFO Em_bin_info[2];        // loaded enemy-overlay binary info
    OBJ_MODEL_WORK Ob_model[32];       // object-model work table
    OBJ_MODEL_WORK* pObj_work_end;     // end of the active object-model table
    SHORT Root_rot;                    // no use by this name found
    SHORT Root_area_no;                // no use by this name found
    SHORT Root_dest_x;                 // no use by this name found
    SHORT Root_dest_z;                 // no use by this name found
    UCHAR nSce_aot;                    // number of active scene AOT records
    UCHAR Get_item_id;                 // id of the item just picked up
    USHORT Pdemo_cnt;                  // player-demo playback frame counter
    UCHAR Up_event_no;                 // cleared by PC_EVENT.C; no reader found
    UCHAR Up_eve_rtn;                  // routine step of the PC_EVENT.C screens
    UCHAR Up_key_rtn;                  // key-handling step (PC_EVENT.C, PC_SYS.C)
    UCHAR Up_wnd_rtn;                  // window step (PC_EVENT.C, PC_SYS.C)
    USHORT Movie_Isrgb24;              // 1 when the current movie is RGB24
    UCHAR Movie_id;                    // current movie id
    UCHAR Ibox_Futa_no;                // Ob_model index of the item-box lid
    SHORT Light3_pos_x;                // no use by this name found
    SHORT Light3_pos_y;                // no use by this name found
    SHORT Light3_pos_z;                // no use by this name found
    USHORT Light3_L;                   // no use by this name found
    UCHAR Light3_col[4];               // no use by this name found
    UCHAR Memcard_rtn;                 // no use by this name found
    UCHAR Front_func_rtn;              // step of the Front_func handler (SCE_AT.C)
    UCHAR Back_func_rtn;               // step of the Back_func handler (SCE_AT.C)
    UCHAR Em_se_set_no;                // enemy sound-effect set index, 0xFF = none
    ULONG Em_default;                  // dummy work whose address fills the unused pEnemy slots (ROOM.C)
    ULONG Unknown_Buffer[145];         // no use by this name found
    SHORT Scrl_y;                      // background scroll row offset (Swap_Cbuff), set by Sce_scr_move
    SHORT Scrl_flg;                    // bit 0 swaps the two scroll buffers; no writer by this name found
    CODE_PTR Front_func;               // handler called by GAME.C each frame while set (SCE_AT.C)
    CODE_PTR Back_func;                // second such handler, called later in the frame (SCE_AT.C)
    UCHAR Font_type;                   // non-zero loads the alternate room RDT set (ROOM.C)
    UCHAR Dummy8_3[3];                 // [0] non-zero stops Pad_set updating the motors (set by DIEDEMO.C); unused in the Japanese build
    SAVE_DATA SaveData;                // save-game data
    UCHAR Pad[12];                     // no use by this name found
};

extern MATRIX LIGHTMATRIX;         // light direction matrix, applied to a model matrix for SetLightMatrix
extern MATRIX COLORMATRIX;         // light colour matrix passed to SetColorMatrix
extern MATRIX GsMWSMATRIX;         // mirrored world/screen matrix, built by Mirror_matrix_set
extern UCHAR Pad_act_align[6];     // PadSetActAlign table (PAD.C Pad_set)
extern ULONG Ev0;                  // SwCARD I/O end event
extern ULONG Ev1;                  // SwCARD time-out event
extern ULONG Ev2;                  // SwCARD new-card event
extern ULONG Ev3;                  // SwCARD error event
extern ULONG Ev10;                 // HwCARD I/O end event
extern ULONG Ev11;                 // HwCARD time-out event
extern ULONG Ev13;                 // HwCARD error event

#define CTPAGE(g)                   (*(USHORT*)&(g).Ctpage)
#define CLUT_PAGE(tpage, clut)      ((tpage) | ((clut) << 8))
// G.Ctpage (texture page) and G.Cclut (CLUT row) are neighbouring bytes that the code often writes or
// copies as one halfword, the page in the low byte
#define Set_Ctpage(tpage, clut)     (CTPAGE(G) = CLUT_PAGE(tpage, clut))

// packs a colour in the r0/g0/b0 byte order of the GPU primitives, red in the low byte
#define RGB(r, g, b)                ((r) | ((g) << 8) | ((b) << 16))

// first argument of Fade_set: fade slot in bits 0-7, FADE_BLEND_* in bits 8-15
#define FADE_ATTR(slot, blend)      ((slot) | ((blend) << 8))

// all three colour channels of the Fade_set mask
#define FADE_MASK_RGB               (FADE_MASK_RED | FADE_MASK_GREEN | FADE_MASK_BLUE)

extern tagGLOBAL G; // global work area

// Memclr count, in 32-bit words, from G.Status_flg to the end of G.SaveData
#define GLOBAL_CLR_WORDS            (((INT)&((tagGLOBAL*)0)->SaveData + sizeof(SAVE_DATA) - \
                                      (INT)&((tagGLOBAL*)0)->Status_flg) / sizeof(ULONG))

extern tagMAIN Main; // main work area (struct tagMAIN above); defined in MAIN.C

// PSX break instruction
#if defined(_MSC_VER)
#define trap(code) ((VOID)0)
#else
#define trap(code) __asm__ volatile ("break %0" : : "i"(code))
#endif // _MSC_VER

/*
    runs Init_system, then the frame loop: pause handling (Start, or pad 1
    missing) and soft reset (SYS_RESET), pad polling, the task scheduler, and
    either the SYS_FADE_OUT drawing or fades, buffer swap and CD control. the
    Japanese build pauses only while pad 1 is missing
 */
VOID main(VOID);

/*
    one-time startup: initialises the scheduler, graphics, CD, memory card and
    pads, resets the globals and queues the Init_main task (slot 0) and
    InitGeom_func (slots 1 and 2)
 */
VOID Init_system(VOID);

/*
    task entry point that initialises the GTE and exits
 */
VOID InitGeom_func(VOID);

/*
    startup task: initialises sound, VRAM and the fade tiles, runs the Logo
    task and waits for its fade-in, opens the card events, resets the MDEC,
    sets up the curtain and pause tiles, loads TEX_TIM (TEX_PAL_TIM with
    LOCALE_TEX_PAL), sets audio/pad/random defaults and SYS_INTRO_PENDING, then
    chains to load-task 0
 */
VOID Init_main(VOID);

/*
    waits for drawing and VSync, runs Snd_se_call and sets the draw/display
    environments.  sets Bg_chg_flg to 1 when Next_cut_no differs from the
    current cut (unless STAT_BG_HOLD), and runs the STR movie if active.  in
    BG_MODE_ROOM it either redraws a changed background with Bg_draw (swapping
    which VRAM half each buffer uses, and drawing no ordering table that frame
    unless a movie plays) or uploads the scroll buffers; BG_MODE_CLEAR adds the
    clear tile.  draws Ot2, Ot1 and Ot0, flips Cbuf_id and, unless a movie plays,
    clears Bg_chg_flg
 */
VOID Swap_Cbuff(VOID);

/*
    sets Main.Bg_mode; for BG_MODE_CLEAR also gives both clear tiles the colour
    Rgb (RGB) and the full-screen rect
 */
VOID Bg_set_mode(ULONG Mode, ULONG Rgb);

/*
    makes Next_cut_no the current cut, sets up its sprites (Psp_set, unless
    SYS_PSP_TRANS), reads its BS chunk from CD (unless SYS_BS_READ_SKIP,
    which is then cleared), maps any TIM data packed in it, MDEC-decodes the
    background into the draw buffer, keeps a copy in BG_IMG_BUF and sets the
    cut's camera.  Bg_chg_flg 2 starts at the decode of the loaded data.  the
    pad motors are stopped meanwhile
 */
VOID Bg_draw(VOID);

/*
    starts a fade over the full screen.  Attr is FADE_ATTR(slot, blend): the
    fade slot (0-3) and how the fade colour is mixed with the picture
    (FADE_BLEND_*).  Add is the level change per frame; the level starts at 0,
    or at Add + 0x8000 when Add is negative.  Mask enables the colour channels
    (FADE_MASK_*); Pri is the ordering-table entry
 */
#if defined(MAIN_TU_ALT_DECL)
INT Fade_set(USHORT Attr, INT Add, ULONG Mask, ULONG Pri);
#else
VOID Fade_set(USHORT Attr, SHORT Add, ULONG Mask, ULONG Pri);
#endif

/*
    sets the level of fade slot No, writes Rgb (RGB) to the current
    buffer's tile and sets its screen rect (full screen when Rect is NULL).
    System_trans recomputes the colour from the level and mask
 */
VOID Fade_adjust(ULONG No, ULONG Kido, ULONG Rgb, RECT* Rect);

/*
    turns fade slot No off by setting its level to -1
 */
VOID Fade_off(ULONG No);

/*
    returns 1 when the level of fade slot No is negative (finished or off), 0
    while the fade is running
 */
ULONG Fade_status(ULONG No);

/*
    advances and queues every active fade slot (slots 0-2 in Ot0, slot 3 in
    Ot2), ramps the curtain level up while STAT_CINESCO is set and down
    otherwise, and queues the curtain tiles unless SYS_DOOR_INIT
 */
VOID System_trans(VOID);

/*
    zeroes G from Status_flg to the end of SaveData (GLOBAL_CLR_WORDS), turns
    the fades off, marks the old room and cut as none, resets the pad bytes and message flags, keeps only
    selected System_flg bits and copies Main.Key_idx into the save data.  the
    DISC2 build then sets STAT_PLAYER; the Japanese build also clears
    SYS_ALT_DATA_SET
 */
VOID Init_global(VOID);

/*
    tests the player against the switch regions of cut Next_cut_no (the
    records after Cccut_next[0]) and changes to the first matching Tcut,
    returning 1.  otherwise, if Flg is non-zero, re-selects Next_cut_no and
    returns 1; else returns 0
 */
ULONG Cut_check(ULONG Flg);

/*
    sets Next_cut_no to Fc and points Cccut_next at that cut's first record
 */
VOID Cut_change(ULONG Fc);

/*
    returns the first record of the room's cut table whose Fcut is Fc; the
    search has no end check
 */
VCUT* Ccut_search(ULONG Fc);

/*
    returns 1 when the XZ position of p is inside both the wedge at corner 0
    and the wedge at corner 2 of the record's quad (edges included)
 */
ULONG Hit_ck_point4(VECTOR* p, VCUT* cp);

/*
    returns 1 when the XZ position of p lies in the rectangle X..X+W, Z..Z+D
    (edges included); y is ignored
 */
ULONG Hit_ck_box(VECTOR* p, BOX* q);

/*
    opens and enables the SwCARD and HwCARD memory card events (Ev0-Ev3,
    Ev10, Ev11, Ev13)
 */
VOID Card_event_set(VOID);

/*
    warning screen task: loads GWARNING_TIM, fades it in, sets
    Padoff_stop_flg[0][1] to 1, waits until another task sets it to 2, fades
    out, restores the flat background, clears the flag and exits. In the
    PAL locales (PAL_LOGO) it first plays movie PAL_LOGO_STR (VIRGIN_STR)
    before it clears the flag
 */
VOID Logo(VOID);

#endif // MAIN_H
