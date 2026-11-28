/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\MAIN.H
 */

#ifndef MAIN_H
#define MAIN_H

#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "DEF\TYPES.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "OMA.H"
#include "SCA.H"
#include "SCE0.H"
#include "SCE_AT.H"
#include "STATUS.H"
#include "SUB.H"
#include "EM_SET.H"
#include "MEM_CARD.H"

// PSX break instruction
#if defined(_MSC_VER)
#define trap(code) ((VOID)0)
#else
#define trap(code) __asm__ volatile ("break %0" : : "i"(code))
#endif // _MSC_VER

// cut region record of the room's pVcut table (Ccut_search, Cut_check, Hit_ck_point4).
// the records sharing one Fcut are contiguous: Cut_check skips the first and treats the
// following ones as camera switch regions
struct tagVCUT
{
    UCHAR Be_flg;   // Cut_check ignores a switch region while this is zero
    UCHAR nFloor;   // player floor the switch region applies to, 0xFF for all floors
    UCHAR Fcut;     // cut number the record belongs to
    UCHAR Tcut;     // cut switched to when the player is inside the region
    SHORT Xz[4][2]; // region quad, x/z pairs
};

// declared only: no code uses this type
struct tagAT_TBL
{
    SHORT Off_x;
    SHORT Off_y;
    SHORT Off_z;
    USHORT R;
    USHORT H;
    USHORT W;
};

// declared only: no code uses this type
struct tagAT_WORK
{
    SHORT Off_x;
    SHORT Off_y;
    SHORT Off_z;
};

// declared only: no code uses this type
struct tagWOUND_WORK
{
    UCHAR Be_flg;
    UCHAR Timer;
    UCHAR dummy00;
    UCHAR dummy01;
    DR_MOVE Prim;
};

// declared only: no code uses this type
struct tagBOM_WORK
{
    UCHAR wk_no;
};

// PARTS_W.Free layout of an exploding part (Parts_bomb in JOINT.C, Bomb_Parts_SortGT3/GT4)
struct tagPARTS_BOMB_FREE_WORK
{
    SHORT V0_x;     // heading (y rotation) of the horizontal motion
    SHORT V0_y;     // vertical speed per frame
    SHORT V0_z;     // horizontal speed per frame along the heading
    SHORT G;        // added to V0_y every frame by Parts_bomb
    USHORT Cnt0;    // bit 15: Bomb_tbl row; bits 0-14: frame count
    SHORT Offset_y; // no use by this name found
    SHORT Gxz;      // added to V0_z every frame by Parts_bomb, which clamps a negative result to 0
};

// PARTS_W.Free layout of a part driven by the neck/swing code in EM_SUB.C.  the field notes give
// the neck use; Kami_rot05 adds N_rot_y to the part's Cdir_z and N_rot_z to its Cdir_x
struct tagPARTS_NECK_FREE_WORK
{
    SHORT N_rot_y;        // extra y angle added to the part's Cdir_y
    SHORT N_rot_z;        // extra z angle added to the part's Cdir_z
    SHORT Add_dir_y;      // per-frame y turn step
    SHORT Add_dir_z;      // per-frame z turn step
    SHORT L_rot_y;        // y turn limit to each side
    SHORT L_rot_z;        // z turn limit to each side
    UCHAR Sce_add_dir_y;  // y turn step used instead when Neck_flg has NECK_FLG_SCE_SPEED
    UCHAR Sce_add_dir_z;  // z turn step used instead when Neck_flg has NECK_FLG_SCE_SPEED
};

// the type is not used by name; its two words match the two Free words that JOINT.C passes
// to Model_color_plus
struct tagPARTS_COLOR_CH_FREE_WORK
{
    ULONG Color1;
    ULONG Color2;
};

// PARTS_W.Free layout of a part drawn by Ryu_Parts_SortGT3/GT4 (updated by Parts_ryu)
struct tagPARTS_RYU_FREE_WORK
{
    SHORT Gt3_y;    // vertical offset used by Ryu_Parts_SortGT3
    SHORT Gt4_y;    // vertical offset used by Ryu_Parts_SortGT4
    CHAR Gt3_gy;    // added to Gt3_y every frame while the timer runs
    CHAR Gt4_gy;    // added to Gt4_y every frame while the timer runs
    SHORT R_timer;  // counts down while bits 0-14 are non-zero; on reaching 0x8000 the part starts to fall
    UCHAR Down_flg; // no use by this name found
};

// declared only: no code uses this type
struct tagSUBPLAY_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;
    UCHAR Sc_id;
    UCHAR At_obj_no;
    UCHAR At_sce_no;
    UCHAR Work_no;
    UCHAR At_em_no;
    USHORT At_em_flg;
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    USHORT dummy00;
    MATRIX Workm;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    USHORT dummy01;
    ULONG Poly_rgb;
    ULONG* pSuper;
    AT_DATA Atd[4];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR nFloor;
    UCHAR Parts_num;
    ULONG* pKan_t_ptr;
    SHORT Water;
    USHORT Type;
    ULONG Sca_info;
    SCA_DATA* pSca_hit_data;
    SHORT Sca_old_x;
    SHORT Sca_old_z;
    MATRIX Super_matrix;
    SVECTOR Super_vector;
    SHORT Spd_x;
    SHORT Spd_y;
    SHORT Spd_z;
    UCHAR In_screen;
    UCHAR Model_Tex_type;
    UCHAR Move_no;
    UCHAR Move_cnt;
    UCHAR Hokan_flg;
    UCHAR Mplay_flg;
    UCHAR Root_ck_cnt;
    CHAR D_life_u;
    CHAR D_life_c;
    CHAR D_life_d;
    USHORT Status_flg;
    SHORT Life;
    SHORT Timer0;
    SHORT Timer1;
    SHORT Fpos_x;
    SHORT Fpos_y;
    SHORT Fpos_z;
    SHORT Max_life;
    SHORT Base_pos_x;
    SHORT Base_pos_y;
    SHORT Base_pos_z;
    CHAR Timer2;
    SCHAR Timer3;
    ULONG* pKage_work;
    SHORT Neck_point_x;
    SHORT Neck_point_y;
    SHORT Neck_point_z;
    SHORT Size;
    ULONG* pNow_seq;
    ULONG* pSeq_t_ptr;
    ULONG* pSub0_kan_t_ptr;
    ULONG* pSub0_seq_t_ptr;
    ULONG* pSub1_kan_t_ptr;
    ULONG* pSub1_seq_t_ptr;
    ULONG* pRoom_kan_t_ptr;
    ULONG* pRoom_seq_t_ptr;
    PARTS_W* pSin_parts_ptr;
    ULONG* pParts_tmd;
    ULONG* pParts_packet;
    ULONG* pM_char_ptr;
    ULONG* pM_option_tmd;
    ULONG* pM_option_packet;
    ULONG* pM_Kage_work;
    ULONG* pEnemy_ptr;
    ULONG* pEnemy_neck;
    ULONG* pSa_dat;
    UCHAR Neck_flg;
    UCHAR Neck_no;
    SHORT Ground;
    SHORT Dest_x;
    SHORT Dest_z;
    USHORT Down_cnt;
    UCHAR At_hit_flg;
    UCHAR Set_flg_no;
    USHORT Sce_flg;
    UCHAR Em_set_flg;
    UCHAR Model_type;
    USHORT Damage_flg;
    UCHAR Damage_no;
    UCHAR Damage_cnt;
    SHORT Sce_free0;
    SHORT Sce_free1;
    SHORT Sce_free2;
    SHORT Sce_free3;
    SHORT Spl_flg;
    SHORT Parts0_pos_y;
    SCA_DATA* pT_xz;
    OBJ_MODEL_WORK* pOn_om;
    ULONG nOba;
    UCHAR Attw_timer;
    UCHAR Attw_seq_no;
    SHORT Eff_at_r;
    ULONG L_pl;
    ULONG L_spl;
    SHORT Dir_spl;
    CHAR Se_type;
    UCHAR Area_no;
    ULONG Tmp_routine;
    ULONG* pDamage_work;
    VOID* pTbefore_func;
    VOID* pTafter_func;
    SHORT Spd_base_x;
    SHORT Spd_base_y;
    SHORT Spd_base_z;
    SHORT Kage_ofs;
};

// declared only: no code uses this type (G.pRoom is a ROOM_WORK)
struct tagROOM_HEAD
{
    UCHAR nSprite;
    UCHAR nCut;
    UCHAR nOmodel;
    UCHAR nItem;
    UCHAR nDoor;
    UCHAR nRoom_at;
    UCHAR Reverb_lv;
    UCHAR nSprite_max;
    ULONG* pEdt0;
    ULONG* pVh0;
    ULONG* pVb0;
    ULONG padd0;
    ULONG padd1;
    ULONG* pRbj_end;
    ULONG* pSca;
    RCUT* pRcut;
    VCUT* pVcut;
    LIGHT_CUT_DATA* pLight;
    MODEL_LINK_INFO* pOmodel;
    SHORT* pFloor;
    SHORT* pBlock;
    UCHAR* pMessage;
    UCHAR* pMessage_sub;
    ULONG* pScrl;
    SHORT* pScdx;
    SHORT* pScd;
    ULONG* pEsp_hed;
    ULONG* pEsp_end;
    ULONG* pEsp_tim;
    ULONG* pEsp_tim_end;
    ULONG* pRbj;
};

// declared only: no code uses this type
struct tagDVIEW
{
    LONG X;
    LONG Y;
    LONG Z;
};

// area record with a quad boundary, read by SCE_AT.C through casts
struct tagSCE_AOT2
{
    UCHAR Id;         // same four leading bytes as SCE_AOT (SCE1.H)
    UCHAR Type;       // flags
    UCHAR nFloor;     // floor the area is active on
    UCHAR Super;
    SHORT Xz[4][2];   // area quad, x/z pairs
    USHORT Data[0];   // +0x14: variable-length trailing data
};

// declared only: no code uses this type
struct tagSEARCH_AOT
{
    UCHAR Id;
    UCHAR Type;
    USHORT Dummy_data;
    SHORT X;
    SHORT Z;
    USHORT W;
    USHORT D;
    USHORT Data0;
    USHORT Data1;
    USHORT Data2;
    USHORT Data3;
};

// declared only: no code uses this type
struct tagIN_DOOR_WORK2
{
    UCHAR Id;
    UCHAR Type;
    UCHAR nFloor;
    UCHAR Super;
    SHORT X;
    SHORT Z;
    USHORT W;
    USHORT D;
    IN_DOOR_WORK in_door;
};

// declared only: no code uses this type
struct tagSCE_AT_DATA
{
    SHORT Data0;
    SHORT Data1;
    SHORT Data2;
};

// declared only: no code uses this type
struct tagCORPSE_SAVE_WORK
{
    UCHAR Id;
    UCHAR Size;
    UCHAR Ksize_x;
    UCHAR Ksize_z;
    UCHAR Cdir_y;
    CHAR Pos_x;
    CHAR Pos_y;
    CHAR Pos_z;
};

// declared only: no code uses this type
struct tagCORPSE_WORK
{
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    USHORT dummy00;
    MATRIX Workm;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    USHORT dummy01;
    ULONG Poly_rgb;
    ULONG* pSuper;
    ULONG Size;
};

// declared only: no code uses this type
struct tagAF_MOVE_TBL
{
    VOID* pFunc;
    ENEMY_WORK* pEwork;
};

struct tagFADE
{
    SHORT Kido;             // fade level, tile brightness is Kido >> 7; negative = finished/off
    SHORT Add;              // added to Kido every frame by System_trans
    UCHAR Hrate;            // semi-transparency rate (tpage bits 5-6)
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
    UCHAR Bg_mode;                      // 0 = room background, 2 = flat colour tile, other values draw neither
    UCHAR Curtain_kido;                 // grey level of the top and bottom curtain tiles
    UCHAR Key_idx;                      // active key-config index
    UCHAR Scrl_type;                    // non-zero: Swap_Cbuff skips the first 20 bytes of one scroll buffer
    UCHAR Padoff_stop_flg[4][2];        // [0][0] pause frame count, [0][1] logo handshake, [1][0] paused,
                                        // [1][1] demo/movie state, [2] and [3] pause buttons as halfwords
    UCHAR Pollhost_flg;                 // non-zero: main executes break 0x400 every frame; no setter found
};

struct tagGAME
{
    UCHAR Doordemo_flg;    // door-transition sequence state, DOORDEMO_* (GAME.H)
    UCHAR Plight_flg;      // non-zero requests the temporary player light (Gun_light_set)
    UCHAR Plight_cnt;      // Gun_light_set step; Gun_light_reset clears the request once it reaches 2
    UCHAR Plight_col[3];   // player-light RGB color
    ULONG Plight_bak[10];  // copy of the room light record of the cut, restored by Gun_light_reset
    VECTOR Plight_pos;     // player-light position
    ULONG Move_flg;        // GAME.C per-frame flags, accessed as a word; only bit 0 is ever set, and
                           // Esp_move runs while the word is non-zero
    ULONG Stop_bak;        // saved G.Stop_flg
};

struct tagPDEMO
{
    UCHAR Stage_no;         // stage index
    UCHAR Room_no;          // room index
    UCHAR Cut_no;           // cut index
    UCHAR Equip_id;         // equipped weapon id
    UCHAR Equip_no;         // equipped weapon slot
    UCHAR Key_idx;          // key-config index
    UCHAR Player_id;        // player character id
    UCHAR Dummy;            // unused
    ITEM_WORK Item_wk[11];  // inventory used by the demo
    USHORT Pdemo_cnt;       // number of recorded input frames
    SHORT Pos_x;            // player position x
    SHORT Pos_y;            // player position y
    SHORT Pos_z;            // player position z
    SHORT Cdir_y;           // player direction y
    USHORT Padd[900];       // recorded pad state, one entry per frame (Pad_set)
};

// declared only: no code uses this type
struct tagFLAG_DISP_TBL
{
    USHORT X;
    UCHAR Y;
    UCHAR Num;
    ULONG* Adr;
};

// declared only: no code uses this type
struct tagROOM_POS
{
    USHORT Be_flg;
    SHORT X;
    SHORT Z;
    USHORT nFloor;
    UCHAR Name[17];
};

// declared only: no code uses this type
struct tagDB_WORK
{
    UCHAR Menu_flg;
    UCHAR Menu_no;
    UCHAR J_stage;
    UCHAR Xa_no;
    UCHAR Xa_cnt_no;
    UCHAR Disp_at_flg;
    UCHAR Disp_shori_flg;
    UCHAR Disp_monosashi_flg;
    UCHAR Est_test_flg;
    UCHAR Est_test_num;
    USHORT Xa_cnt[8];
    UCHAR J_room[7];
    USHORT Wnd_col;
    USHORT Wnd_x;
    USHORT Wnd_y;
    USHORT Wnd_w;
    USHORT Wnd_h;
    TILE Fade[2];
    DR_MODE Dm[2];
    ULONG Mem[16];
    USHORT S_cnt[16];
    UCHAR R_no;
};

// declared only: no code uses this type
struct tagUTILS
{
    UCHAR Menu_flg;
    UCHAR R_no;
    UCHAR Menu_no;
    UCHAR Dummy;
    TILE Fade[2];
    DR_MODE Dm[2];
};

// declared only: no code uses this type
struct tagFLG_VIEW
{
    UCHAR CLine;
    UCHAR R_no;
    CHAR Pos_x;
    CHAR Pos_y;
    CHAR Flg_no;
    UCHAR Wait_ctr;
    UCHAR Repeat_ctr;
};

// declared only: no code uses this type
struct tagVIEW_CTR
{
    UCHAR R_no;
    CHAR Mode;
    UCHAR Mode_change;
    UCHAR Lock_on;
    UCHAR Col_chg_on;
    UCHAR Col_chg_mode;
    ENEMY_WORK* pE;
    RCUT Rcut_wk;
};

// declared only: no code uses this type
struct tagATTACK_WEAPON_EM_REN
{
    SHORT Tyu_ue;
    SHORT Tyu_ge;
};

// ejected magazine settings (Pl_mag, PL_WEP.C)
struct tagPL_MAG_TBL
{
    UCHAR Parts_no; // player model part that is ejected
    CHAR V_y;       // initial vertical speed
    UCHAR V_xz;     // initial horizontal speed
    UCHAR Flg;      // bounce/placement flags, stored into the part's Timer3
    SHORT Dir;      // heading offset added to the player's Cdir_y
};

// declared only: no code uses this type
struct tagATTACK_PRIM_F4
{
    PRIM_F4 Pac0[2];
    PRIM_F4 Pac1[2];
    PRIM_F4 Pac2[2];
};

// PARTS_W.Free layout of a bow arrow (PL_WEP2.C)
struct tagPARTS_BOW_FREE_WORK
{
    UCHAR R_0;        // routine index
    UCHAR Hit_no;     // index of the hit part in pAe->pSin_parts_ptr
    SHORT Dir_y;      // arrow direction y
    ENEMY_WORK* pAe;  // enemy the arrow hit (NULL if none)
};

// declared only: no code uses this type
struct tagEM10_FREE
{
    UCHAR Walk_no;
    UCHAR Kahan_r0;
    USHORT Etc_flg;
    UCHAR K_move_no;
    UCHAR K_move_cnt;
    UCHAR K_hokan_flg;
    UCHAR K_timer0;
    SHORT K_dir_y;
    UCHAR Dm_r0;
    CHAR Dm_cnt;
    ULONG* pK_kage;
    ULONG Old_r;
    ULONG Next_r;
    UCHAR Hanare_cnt;
    UCHAR Die_r0;
    SHORT Ground;
    UCHAR Mot_dm;
    UCHAR Rnd_area;
    USHORT A_timer;
    UCHAR W_timer;
    UCHAR Dam_s;
    UCHAR Fire_c;
    UCHAR Ude_down;
    UCHAR Ude_down_r0;
    UCHAR Ude_flg;
    SHORT Dummy;
    SHORT U_pos_x;
    SHORT U_pos_y;
    SHORT U_pos_z;
};

// declared only: no code uses this type
struct tagVIEW_ENV
{
    DR_MODE Tex_mode;
    SPRT Sprt;
    TILE View_mask[6];
    LINE_F4 Waku4[4];
    LINE_F2 Waku2[19];
    TILE Cedit_tile[9];
    TILE Cedit_col[256];
    POLY_G4 Cedit_bar[3];
    LINE_F2 Cedit_line2[34];
    LINE_F2 Cedit_waku[6];
    LINE_F2 Cedit_cur2[2];
    LINE_F4 Cedit_cur4[2];
    LINE_F2 Net_line2[48];
    DR_MOVE Clut_move;
};

// declared only: no code uses this type
struct tagVIEW_WORK
{
    UCHAR r_no_0;
    UCHAR r_no_1;
    UCHAR r_no_2;
    UCHAR r_no_3;
    CHAR Col_mode;
    UCHAR Net_mode;
    UCHAR Tpage;
    UCHAR Pos_y;
    USHORT Clt_x;
    USHORT Clt_y;
    UCHAR Clut_no;
    UCHAR Bar_no;
    USHORT dummy;
    USHORT Clut_wk[256];
    RECT Clut_get;
};

// declared only: no code uses this type
struct tagVRAMVIEW
{
    VIEW_ENV View_env[2];
    VIEW_WORK View_work;
    UCHAR mode;
};

// declared only: no code uses this type
struct tagCAPTION_TBL
{
    USHORT Start_frame;
    USHORT Disp_count;
    USHORT No;
    USHORT Height;
    USHORT Pos_x;
    USHORT Pos_y;
};

// declared only: no code uses this type
struct tagCAPTION_ID
{
    CAPTION_TBL* pTbl_ptr;
    ULONG Filecode;
    ULONG CaptionBuffId;
};

// declared only: no code uses this type
struct tagCAPTION
{
    CAPTION_TBL* pTbl_ptr;
    UCHAR* pBuff;
    UCHAR* pSuper_buff;
    ULONG* pAdr;
    USHORT End_of_jimaku;
    USHORT Decomp_end;
    ULONG Decomp_size;
};

// Globals used by MAIN.C (defined in their owning modules)

// layout of the 8-byte trailer ending a background BS chunk; Bg_draw reads the two words by
// offset and no code uses this type
typedef struct tagBS_INFO
{
    INT ofs;   // offset in the chunk of the SLD-compressed TIM data
    INT flag;  // non-zero when the chunk carries TIM data
} BS_INFO;

/*
    SLD decompressor; Bg_draw uses it to unpack the compressed TIM data stored
    in a background BS chunk (see SLD.H)
 */
VOID Desld_init(ULONG* pBuf);
INT Desld_proc(VOID);

// Function prototypes

/*
    runs Init_system, then the frame loop: pause handling (Start, or pad 1
    missing) and soft reset (SYS_RESET), pad polling, the task scheduler, and
    either the SYS_FADE_OUT drawing or fades, buffer swap and CD control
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
    sets up the curtain and pause tiles, loads TEX_TIM, sets audio/pad/random
    defaults and SYS_INTRO_PENDING, then chains to load-task 0
 */
VOID Init_main(VOID);

/*
    waits for drawing and VSync, runs Snd_se_call and sets the draw/display
    environments.  sets Bg_chg_flg to 1 when Next_cut_no differs from the
    current cut (unless STAT_BG_HOLD), and runs the STR movie if active.  in
    Bg_mode 0 it either redraws a changed background with Bg_draw (swapping
    which VRAM half each buffer uses, and drawing no ordering table that frame
    unless a movie plays) or uploads the scroll buffers; mode 2 adds the clear
    tile.  draws Ot2, Ot1 and Ot0, flips Cbuf_id and, unless a movie plays,
    clears Bg_chg_flg
 */
VOID Swap_Cbuff(VOID);

/*
    sets Main.Bg_mode; for mode 2 also gives both clear tiles the colour Rgb
    and the full-screen rect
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
    starts fade slot (A0 & 0xFF) over the full screen with semi-transparency
    rate A0 >> 8.  Add is the level change per frame; the level starts at 0,
    or at Add + 0x8000 when Add is negative.  Mask bits 2, 1, 0 enable red,
    green, blue; Pri is the ordering-table entry
 */
VOID Fade_set(USHORT A0, SHORT Add, ULONG Mask, ULONG Pri);

/*
    sets the level of fade slot No, writes Rgb to the current buffer's tile
    and sets its screen rect (full screen when Rect is NULL).  System_trans
    recomputes the colour from the level and mask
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
    clears 0x1419 words from G.Status_flg, turns the fades off, marks the old
    room and cut as none, resets the pad bytes and message flags, keeps only
    selected System_flg bits and copies Main.Key_idx into the save data.  the
    DISC2 build then sets STAT_PLAYER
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
    out, restores the flat background, clears the flag and exits
 */
VOID Logo(VOID);

// Globals defined in MAIN.C
extern MATRIX LIGHTMATRIX;         // light direction matrix, applied to a model matrix for SetLightMatrix
extern MATRIX COLORMATRIX;         // light colour matrix passed to SetColorMatrix
extern UCHAR Pad_act_align[6];     // PadSetActAlign table (PAD.C Pad_set)
extern TILE Curtain[2][2];         // curtain tiles, [top/bottom strip][display buffer]
extern TILE Pause[2];              // pause overlay tiles, per display buffer
extern ULONG Ev0;                  // SwCARD I/O end event
extern ULONG Ev1;                  // SwCARD time-out event
extern ULONG Ev2;                  // SwCARD new-card event
extern ULONG Ev3;                  // SwCARD error event
extern ULONG Ev10;                 // HwCARD I/O end event
extern ULONG Ev11;                 // HwCARD time-out event
extern ULONG Ev13;                 // HwCARD error event

// global work area G (struct tagGLOBAL)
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
    VOID* pPldamage_Em[64];            // player damage handlers registered by enemy code, index Id - 0x10
    VOID* pPldie_Em[64];               // player death handlers registered by enemy code, index Id - 0x10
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
    UCHAR Sound_mode;                  // option bits: 0 stereo, 5-6 set by CONFIG.C, 7 stops pad motors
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
    VOID* Em_move_tbl[96];             // enemy move-routine jump table
    VOID* Em_ov_mtbl[2][96];           // enemy-overlay move-routine jump table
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
    VOID* Front_func;                  // handler called by GAME.C each frame while set (SCE_AT.C)
    VOID* Back_func;                   // second such handler, called later in the frame (SCE_AT.C)
    UCHAR Font_type;                   // non-zero loads the alternate room RDT set (ROOM.C)
    UCHAR Dummy8_3[3];                 // [0] non-zero stops Pad_set updating the motors (set by DIEDEMO.C)
    SAVE_DATA SaveData;                // save-game data
    UCHAR Pad[12];                     // no use by this name found
};

extern tagGLOBAL G; // global work area

// Game and demo globals defined in GAME.C
extern tagGAME Game;             // game-state globals
extern PDEMO demo_tbl0;          // player-demo playback record
extern UCHAR Key_idx_last_2;     // SaveData.Key_idx kept while a player demo uses its own

extern tagMAIN Main; // main work area (struct tagMAIN above); defined in MAIN.C
#endif // MAIN_H
