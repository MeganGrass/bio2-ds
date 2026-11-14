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

// cut / collision region record (Ccut_search, Hit_ck_point4, Dievcut, Ex_battle_cam1)
struct tagVCUT
{
    UCHAR Be_flg;   // non-zero when this record is active
    UCHAR nFloor;   // floor index this cut boundary applies to, 0xFF for all floors
    UCHAR Fcut;     // "from" cut number
    UCHAR Tcut;     // "to" cut number
    SHORT Xz[4][2]; // boundary quad, x/z pairs
};

struct tagAT_TBL
{
    SHORT Off_x; // hit-box offset x
    SHORT Off_y; // hit-box offset y
    SHORT Off_z; // hit-box offset z
    USHORT R;    // hit-box radius
    USHORT H;    // hit-box height
    USHORT W;    // hit-box width
};

struct tagAT_WORK
{
    SHORT Off_x; // working offset x
    SHORT Off_y; // working offset y
    SHORT Off_z; // working offset z
};

struct tagWOUND_WORK
{
    UCHAR Be_flg;   // non-zero while this wound slot is active
    UCHAR Timer;    // lifetime counter
    UCHAR dummy00;  // padding
    UCHAR dummy01;  // padding
    DR_MOVE Prim;   // sprite move-draw primitive
};

struct tagBOM_WORK
{
    UCHAR wk_no; // index of the owning bomb work slot
};

struct tagPARTS_BOMB_FREE_WORK
{
    SHORT V0_x;     // initial velocity x
    SHORT V0_y;     // initial velocity y
    SHORT V0_z;     // initial velocity z
    SHORT G;        // gravity applied per frame
    USHORT Cnt0;    // frame counter
    SHORT Offset_y; // vertical offset
    SHORT Gxz;      // ground-plane velocity magnitude
};

struct tagPARTS_NECK_FREE_WORK
{
    SHORT N_rot_y;        // neck rotation y
    SHORT N_rot_z;        // neck rotation z
    SHORT Add_dir_y;      // added direction y
    SHORT Add_dir_z;      // added direction z
    SHORT L_rot_y;        // look rotation y
    SHORT L_rot_z;        // look rotation z
    UCHAR Sce_add_dir_y;  // scene-relative added direction y
    UCHAR Sce_add_dir_z;  // scene-relative added direction z
};

struct tagPARTS_COLOR_CH_FREE_WORK
{
    ULONG Color1; // first blend color
    ULONG Color2; // second blend color
};

struct tagPARTS_RYU_FREE_WORK
{
    SHORT Gt3_y;    // gt3 polygon offset y
    SHORT Gt4_y;    // gt4 polygon offset y
    CHAR Gt3_gy;    // gt3 gradient y
    CHAR Gt4_gy;    // gt4 gradient y
    SHORT R_timer;  // repeat timer
    UCHAR Down_flg; // non-zero once the part has fallen
};

struct tagSUBPLAY_WORK
{
    ULONG Be_flg;                   // non-zero while this subplay slot is active
    UCHAR Routine_0;                // current routine index, group 0
    UCHAR Routine_1;                // current routine index, group 1
    UCHAR Routine_2;                // current routine index, group 2
    UCHAR Routine_3;                // current routine index, group 3
    UCHAR Id;                       // subplay-character id
    UCHAR Sc_id;                    // scene id
    UCHAR At_obj_no;                // attack-trigger object-model index
    UCHAR At_sce_no;                // attack-trigger scene index
    UCHAR Work_no;                  // owning work-slot index
    UCHAR At_em_no;                 // attack-trigger enemy index
    USHORT At_em_flg;               // attack-trigger enemy flags
    ULONG Attribute;                // draw/collision attribute flags
    ULONG* pTmd;                    // TMD model data
    ULONG* pPacket;                 // GPU packet buffer
    ULONG* pTmd2;                   // secondary TMD model data
    ULONG* pPacket2;                // secondary GPU packet buffer
    SHORT M[3][3];                  // rotation matrix
    LONG Pos_x;                     // world position x
    LONG Pos_y;                     // world position y
    LONG Pos_z;                     // world position z
    SHORT Old_x;                    // previous-frame position x
    SHORT Old_y;                    // previous-frame position y
    SHORT Old_z;                    // previous-frame position z
    SHORT Old_x2;                   // two-frames-back position x
    SHORT Old_y2;                   // two-frames-back position y
    SHORT Old_z2;                   // two-frames-back position z
    USHORT dummy00;                 // padding
    MATRIX Workm;                   // working transform matrix
    SHORT Cdir_x;                   // current direction x
    SHORT Cdir_y;                   // current direction y
    SHORT Cdir_z;                   // current direction z
    USHORT dummy01;                 // padding
    ULONG Poly_rgb;                 // polygon base color
    ULONG* pSuper;                  // overlay (super) data pointer
    AT_DATA Atd[4];                 // attack hit-box table
    UCHAR Tpage;                    // texture page
    UCHAR Clut;                     // texture CLUT index
    UCHAR nFloor;                   // current floor index
    UCHAR Parts_num;                // part count
    ULONG* pKan_t_ptr;              // joint-animation table pointer
    SHORT Water;                    // water-surface level
    USHORT Type;                    // subplay character type
    ULONG Sca_info;                 // collision-shape info
    SCA_DATA* pSca_hit_data;        // collision hit-shape table
    SHORT Sca_old_x;                // previous collision position x
    SHORT Sca_old_z;                // previous collision position z
    MATRIX Super_matrix;            // overlay transform matrix
    SVECTOR Super_vector;           // overlay direction vector
    SHORT Spd_x;                    // velocity x
    SHORT Spd_y;                    // velocity y
    SHORT Spd_z;                    // velocity z
    UCHAR In_screen;                // non-zero while on-screen
    UCHAR Model_Tex_type;           // model texture type
    UCHAR Move_no;                  // current motion number
    UCHAR Move_cnt;                 // motion frame counter
    UCHAR Hokan_flg;                // interpolation flag
    UCHAR Mplay_flg;                // motion-play flag
    UCHAR Root_ck_cnt;              // root motion check counter
    CHAR D_life_u;                  // damage-life delta, upper
    CHAR D_life_c;                  // damage-life delta, current
    CHAR D_life_d;                  // damage-life delta, down
    USHORT Status_flg;              // status flags
    SHORT Life;                     // current life
    SHORT Timer0;                   // general timer 0
    SHORT Timer1;                   // general timer 1
    SHORT Fpos_x;                   // fine-grained position x
    SHORT Fpos_y;                   // fine-grained position y
    SHORT Fpos_z;                   // fine-grained position z
    SHORT Max_life;                 // maximum life
    SHORT Base_pos_x;               // base position x
    SHORT Base_pos_y;               // base position y
    SHORT Base_pos_z;               // base position z
    CHAR Timer2;                    // general timer 2
    SCHAR Timer3;                   // general timer 3
    ULONG* pKage_work;              // shadow work pointer
    SHORT Neck_point_x;             // neck-joint point x
    SHORT Neck_point_y;             // neck-joint point y
    SHORT Neck_point_z;             // neck-joint point z
    SHORT Size;                     // model bounding size
    ULONG* pNow_seq;                // current animation sequence pointer
    ULONG* pSeq_t_ptr;              // sequence table pointer
    ULONG* pSub0_kan_t_ptr;         // sub-model 0 joint table pointer
    ULONG* pSub0_seq_t_ptr;         // sub-model 0 sequence table pointer
    ULONG* pSub1_kan_t_ptr;         // sub-model 1 joint table pointer
    ULONG* pSub1_seq_t_ptr;         // sub-model 1 sequence table pointer
    ULONG* pRoom_kan_t_ptr;         // room-local joint table pointer
    ULONG* pRoom_seq_t_ptr;         // room-local sequence table pointer
    PARTS_W* pSin_parts_ptr;        // model-part table pointer
    ULONG* pParts_tmd;              // part TMD data
    ULONG* pParts_packet;           // part GPU packet buffer
    ULONG* pM_char_ptr;             // main character data pointer
    ULONG* pM_option_tmd;           // option-model TMD data
    ULONG* pM_option_packet;        // option-model GPU packet buffer
    ULONG* pM_Kage_work;            // main character shadow work pointer
    ULONG* pEnemy_ptr;              // bound enemy pointer
    ULONG* pEnemy_neck;             // bound enemy neck-joint pointer
    ULONG* pSa_dat;                 // morph (SA) data pointer
    UCHAR Neck_flg;                 // neck-tracking flag
    UCHAR Neck_no;                  // neck-joint index
    SHORT Ground;                   // ground height
    SHORT Dest_x;                   // destination x
    SHORT Dest_z;                   // destination z
    USHORT Down_cnt;                // fall counter
    UCHAR At_hit_flg;               // attack-hit flag
    UCHAR Set_flg_no;               // set-flag index
    USHORT Sce_flg;                 // scene flags
    UCHAR Em_set_flg;               // enemy-set flag
    UCHAR Model_type;               // model type
    USHORT Damage_flg;              // low byte: hit-angle classification, see EM_SUB.H's DAMAGE_FLG_*; high byte: caller-computed hit_flg payload
    UCHAR Damage_no;                // damage-table index
    UCHAR Damage_cnt;               // damage-effect counter
    SHORT Sce_free0;                // scene-free scratch 0
    SHORT Sce_free1;                // scene-free scratch 1
    SHORT Sce_free2;                // scene-free scratch 2
    SHORT Sce_free3;                // scene-free scratch 3
    SHORT Spl_flg;                  // subplay flags
    SHORT Parts0_pos_y;             // part 0 position y
    SCA_DATA* pT_xz;                // x/z collision shape pointer
    OBJ_MODEL_WORK* pOn_om;         // ridden object-model pointer
    ULONG nOba;                     // object-model bind index
    UCHAR Attw_timer;               // attack-weapon timer
    UCHAR Attw_seq_no;              // attack-weapon sequence index
    SHORT Eff_at_r;                 // effect attack radius
    ULONG L_pl;                     // player-light value
    ULONG L_spl;                    // subplay-light value
    SHORT Dir_spl;                  // subplay direction
    CHAR Se_type;                   // sound-effect type
    UCHAR Area_no;                  // area index
    ULONG Tmp_routine;              // saved routine, for temporary override
    ULONG* pDamage_work;            // damage-effect work pointer
    VOID* pTbefore_func;            // pre-motion callback
    VOID* pTafter_func;             // post-motion callback
    SHORT Spd_base_x;               // base velocity x
    SHORT Spd_base_y;               // base velocity y
    SHORT Spd_base_z;               // base velocity z
    SHORT Kage_ofs;                 // shadow vertical offset
};

struct tagROOM_HEAD
{
    UCHAR nSprite;                 // number of sprite entries
    UCHAR nCut;                    // number of cut records
    UCHAR nOmodel;                 // number of object-model entries
    UCHAR nItem;                   // number of item entries
    UCHAR nDoor;                   // number of door entries
    UCHAR nRoom_at;                // number of room attack-trigger entries
    UCHAR Reverb_lv;               // room reverb level
    UCHAR nSprite_max;             // maximum concurrent sprites
    ULONG* pEdt0;                  // ED table pointer
    ULONG* pVh0;                   // VH table pointer
    ULONG* pVb0;                   // VB table pointer
    ULONG padd0;                   // padding
    ULONG padd1;                   // padding
    ULONG* pRbj_end;               // end of the room-object (RBJ) table
    ULONG* pSca;                   // room collision-shape table pointer
    RCUT* pRcut;                   // room-cut table pointer
    VCUT* pVcut;                   // cut-boundary table pointer
    LIGHT_CUT_DATA* pLight;        // per-cut lighting table pointer
    MODEL_LINK_INFO* pOmodel;      // object-model link table pointer
    SHORT* pFloor;                 // floor-height table pointer
    SHORT* pBlock;                 // block (collision grid) table pointer
    UCHAR* pMessage;               // message table pointer
    UCHAR* pMessage_sub;           // secondary message table pointer
    ULONG* pScrl;                  // background-scroll table pointer
    SHORT* pScdx;                  // scroll-delta-x table pointer
    SHORT* pScd;                   // scroll-delta table pointer
    ULONG* pEsp_hed;               // ESP (special effect) table head
    ULONG* pEsp_end;               // ESP table end
    ULONG* pEsp_tim;               // ESP timing table
    ULONG* pEsp_tim_end;           // ESP timing table end
    ULONG* pRbj;                   // room-object (RBJ) table pointer
};

struct tagDVIEW
{
    LONG X; // view position x
    LONG Y; // view position y
    LONG Z; // view position z
};

struct tagSCE_AOT2
{
    UCHAR Id;         // AOT record id
    UCHAR Type;       // AOT record type
    UCHAR nFloor;     // floor index this AOT applies to
    UCHAR Super;      // overlay (super) index
    SHORT Xz[4][2];   // boundary quad, x/z pairs
    USHORT Data[0];   // variable-length trailing AOT data
};

struct tagSEARCH_AOT
{
    UCHAR Id;           // AOT record id
    UCHAR Type;         // AOT record type
    USHORT Dummy_data;  // unused
    SHORT X;            // boundary position x
    SHORT Z;            // boundary position z
    USHORT W;           // boundary width
    USHORT D;           // boundary depth
    USHORT Data0;       // record-specific data 0
    USHORT Data1;       // record-specific data 1
    USHORT Data2;       // record-specific data 2
    USHORT Data3;       // record-specific data 3
};

struct tagIN_DOOR_WORK2
{
    UCHAR Id;              // AOT record id
    UCHAR Type;            // AOT record type
    UCHAR nFloor;          // floor index this door applies to
    UCHAR Super;           // overlay (super) index
    SHORT X;               // boundary position x
    SHORT Z;               // boundary position z
    USHORT W;              // boundary width
    USHORT D;              // boundary depth
    IN_DOOR_WORK in_door;  // door record
};

struct tagSCE_AT_DATA
{
    SHORT Data0; // record-specific data 0
    SHORT Data1; // record-specific data 1
    SHORT Data2; // record-specific data 2
};

struct tagCORPSE_SAVE_WORK
{
    UCHAR Id;       // corpse character id
    UCHAR Size;     // corpse size class
    UCHAR Ksize_x;  // collision size x
    UCHAR Ksize_z;  // collision size z
    UCHAR Cdir_y;   // direction y
    CHAR Pos_x;     // saved position x
    CHAR Pos_y;     // saved position y
    CHAR Pos_z;     // saved position z
};

struct tagCORPSE_WORK
{
    ULONG Attribute;    // draw/collision attribute flags
    ULONG* pTmd;        // TMD model data
    ULONG* pPacket;     // GPU packet buffer
    ULONG* pTmd2;       // secondary TMD model data
    ULONG* pPacket2;    // secondary GPU packet buffer
    SHORT M[3][3];      // rotation matrix
    LONG Pos_x;         // world position x
    LONG Pos_y;         // world position y
    LONG Pos_z;         // world position z
    SHORT Old_x;        // previous-frame position x
    SHORT Old_y;        // previous-frame position y
    SHORT Old_z;        // previous-frame position z
    SHORT Old_x2;       // two-frames-back position x
    SHORT Old_y2;       // two-frames-back position y
    SHORT Old_z2;       // two-frames-back position z
    USHORT dummy00;     // padding
    MATRIX Workm;       // working transform matrix
    SHORT Cdir_x;       // current direction x
    SHORT Cdir_y;       // current direction y
    SHORT Cdir_z;       // current direction z
    USHORT dummy01;     // padding
    ULONG Poly_rgb;     // polygon base color
    ULONG* pSuper;      // overlay (super) data pointer
    ULONG Size;         // corpse bounding size
};

struct tagAF_MOVE_TBL
{
    VOID* pFunc;        // animation-frame callback
    ENEMY_WORK* pEwork; // owning enemy work pointer
};

struct tagFADE
{
    SHORT Kido;             // current fade level, -1 when idle
    SHORT Add;              // per-frame fade delta
    UCHAR Hrate;            // semi-transparency rate
    UCHAR Mask_r;           // red channel mask
    UCHAR Mask_g;           // green channel mask
    UCHAR Mask_b;           // blue channel mask
    UCHAR Pri;              // ordering-table priority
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
    ULONG Pad_rmask;                    // pad rumble mask
    UCHAR Pad_wait_time;                // pad rumble wait time
    UCHAR Pad_repeat_time;              // pad rumble repeat time
    UCHAR Vloop;                        // VSync wait count passed to VSync
    UCHAR Bg_chg_flg;                   // non-zero while the background needs redrawing
    FADE Fade[4];                       // fade-effect slots
    RECT Rect;                          // current background screen rect
    UCHAR Bg_mode;                      // background mode (0=none, 2=flat color)
    UCHAR Curtain_kido;                 // curtain overlay fade level
    UCHAR Key_idx;                      // active key-config index
    UCHAR Scrl_type;                    // background scroll type
    UCHAR Padoff_stop_flg[4][2];        // pause-menu state per controller port
    UCHAR Pollhost_flg;                 // non-zero to request a host poll (trap)
};

struct tagGAME
{
    UCHAR Doordemo_flg;    // non-zero during a door demo
    UCHAR Plight_flg;      // player-light effect flag
    UCHAR Plight_cnt;      // player-light effect frame counter
    UCHAR Plight_col[3];   // player-light RGB color
    ULONG Plight_bak[10];  // saved player-light backup values
    VECTOR Plight_pos;     // player-light position
    ULONG Move_flg;        // movement flags, accessed as a word; only the low byte is used
    ULONG Stop_bak;        // saved stop-flag backup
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
    UCHAR UNKNOWN;          // unused
    ITEM_WORK Item_wk[11];  // player demo inventory snapshot
    USHORT Pdemo_cnt;       // demo-playback frame counter
    SHORT Pos_x;            // player position x
    SHORT Pos_y;            // player position y
    SHORT Pos_z;            // player position z
    SHORT Cdir_y;           // player direction y
    USHORT Padd[900];       // padding / recorded-input buffer
};

struct tagFLAG_DISP_TBL
{
    USHORT X;     // display column
    UCHAR Y;      // display row
    UCHAR Num;    // digit count
    ULONG* Adr;   // address of the flag value to display
};

struct tagROOM_POS
{
    USHORT Be_flg;   // non-zero when this room-position entry is valid
    SHORT X;         // position x
    SHORT Z;         // position z
    USHORT nFloor;   // floor index
    UCHAR Name[17];  // room name string
};

struct tagDB_WORK
{
    UCHAR Menu_flg;               // debug-menu active flag
    UCHAR Menu_no;                // debug-menu selection
    UCHAR J_stage;                // jump-to stage index
    UCHAR Xa_no;                  // jump-to XA track index
    UCHAR Xa_cnt_no;              // XA count-table index
    UCHAR Disp_at_flg;            // show attack-trigger boxes flag
    UCHAR Disp_shori_flg;         // show processing-info flag
    UCHAR Disp_monosashi_flg;     // show measurement-ruler flag
    UCHAR Est_test_flg;           // ESP test mode flag
    UCHAR Est_test_num;           // ESP test entry index
    USHORT Xa_cnt[8];             // XA track play counts
    UCHAR J_room[7];              // jump-to room index per stage
    USHORT Wnd_col;               // debug window text color
    USHORT Wnd_x;                 // debug window position x
    USHORT Wnd_y;                 // debug window position y
    USHORT Wnd_w;                 // debug window width
    USHORT Wnd_h;                 // debug window height
    TILE Fade[2];                 // debug window fade tiles
    DR_MODE Dm[2];                // debug window draw modes
    ULONG Mem[16];                // free-memory snapshot
    USHORT S_cnt[16];             // sound-channel counters
    UCHAR R_no;                   // current room index
};

struct tagUTILS
{
    UCHAR Menu_flg;  // utility-menu active flag
    UCHAR R_no;      // current room index
    UCHAR Menu_no;   // utility-menu selection
    UCHAR Dummy;     // padding
    TILE Fade[2];    // utility window fade tiles
    DR_MODE Dm[2];   // utility window draw modes
};

struct tagFLG_VIEW
{
    UCHAR CLine;        // console line number
    UCHAR R_no;         // current room index
    CHAR Pos_x;         // display position x
    CHAR Pos_y;         // display position y
    CHAR Flg_no;        // selected flag index
    UCHAR Wait_ctr;     // key-repeat wait counter
    UCHAR Repeat_ctr;   // key-repeat counter
};

struct tagVIEW_CTR
{
    UCHAR R_no;            // current room index
    CHAR Mode;             // view-debug mode
    UCHAR Mode_change;     // mode-change request flag
    UCHAR Lock_on;         // camera lock-on flag
    UCHAR Col_chg_on;      // collision-color change flag
    UCHAR Col_chg_mode;    // collision-color change mode
    ENEMY_WORK* pE;        // targeted enemy pointer
    RCUT Rcut_wk;          // working room-cut record
};

struct tagATTACK_WEAPON_EM_REN
{
    SHORT Tyu_ue; // upper reach of the melee weapon arc
    SHORT Tyu_ge; // lower reach of the melee weapon arc
};

struct tagPL_MAG_TBL
{
    UCHAR Parts_no; // model part index
    CHAR V_y;       // vertical velocity
    UCHAR V_xz;     // horizontal velocity magnitude
    UCHAR Flg;      // magazine/ammo flags
    SHORT Dir;      // ejection direction
};

struct tagATTACK_PRIM_F4
{
    PRIM_F4 Pac0[2]; // weapon-trail primitive, slot 0
    PRIM_F4 Pac1[2]; // weapon-trail primitive, slot 1
    PRIM_F4 Pac2[2]; // weapon-trail primitive, slot 2
};

struct tagPARTS_BOW_FREE_WORK
{
    UCHAR R_0;        // routine index
    UCHAR Hit_no;     // hit-table index
    SHORT Dir_y;      // arrow direction y
    ENEMY_WORK* pAe;  // owning enemy pointer
};

struct tagEM10_FREE
{
    UCHAR Walk_no;         // walk-cycle index
    UCHAR Kahan_r0;        // leg-interpolation routine index
    USHORT Etc_flg;        // miscellaneous flags
    UCHAR K_move_no;       // knife-motion index
    UCHAR K_move_cnt;      // knife-motion frame counter
    UCHAR K_hokan_flg;     // knife interpolation flag
    UCHAR K_timer0;        // knife timer 0
    SHORT K_dir_y;         // knife direction y
    UCHAR Dm_r0;           // damage-motion routine index
    CHAR Dm_cnt;           // damage-motion counter
    ULONG* pK_kage;        // knife shadow work pointer
    ULONG Old_r;           // previous routine index
    ULONG Next_r;          // next routine index
    UCHAR Hanare_cnt;      // separation (break-away) counter
    UCHAR Die_r0;          // death routine index
    SHORT Ground;          // ground height
    UCHAR Mot_dm;          // motion-damage index
    UCHAR Rnd_area;        // random-area selector
    USHORT A_timer;        // attack timer
    UCHAR W_timer;         // wait timer
    UCHAR Dam_s;           // damage-sound index
    UCHAR Fire_c;          // fire-effect counter
    UCHAR Ude_down;        // arm-down flag
    UCHAR Ude_down_r0;     // arm-down routine index
    UCHAR Ude_flg;         // arm-state flags
    SHORT Dummy;           // padding
    SHORT U_pos_x;         // upper-body position x
    SHORT U_pos_y;         // upper-body position y
    SHORT U_pos_z;         // upper-body position z
};

struct tagVIEW_ENV
{
    DR_MODE Tex_mode;         // texture-editor draw mode
    SPRT Sprt;                // texture-editor sprite
    TILE View_mask[6];        // debug-view mask tiles
    LINE_F4 Waku4[4];         // 4-point frame lines
    LINE_F2 Waku2[19];        // 2-point frame lines
    TILE Cedit_tile[9];       // CLUT-editor tiles
    TILE Cedit_col[256];      // CLUT-editor color swatches
    POLY_G4 Cedit_bar[3];     // CLUT-editor gradient bars
    LINE_F2 Cedit_line2[34];  // CLUT-editor grid lines
    LINE_F2 Cedit_waku[6];    // CLUT-editor frame lines
    LINE_F2 Cedit_cur2[2];    // CLUT-editor 2-point cursor
    LINE_F4 Cedit_cur4[2];    // CLUT-editor 4-point cursor
    LINE_F2 Net_line2[48];    // debug-net grid lines
    DR_MOVE Clut_move;        // CLUT-editor move-draw primitive
};

struct tagVIEW_WORK
{
    UCHAR r_no_0;        // room index, slot 0
    UCHAR r_no_1;        // room index, slot 1
    UCHAR r_no_2;        // room index, slot 2
    UCHAR r_no_3;        // room index, slot 3
    CHAR Col_mode;       // collision-view mode
    UCHAR Net_mode;      // debug-net mode
    UCHAR Tpage;         // texture page
    UCHAR Pos_y;         // display position y
    USHORT Clt_x;        // CLUT position x
    USHORT Clt_y;        // CLUT position y
    UCHAR Clut_no;       // CLUT index
    UCHAR Bar_no;        // gradient-bar index
    USHORT dummy;        // padding
    USHORT Clut_wk[256]; // working CLUT data
    RECT Clut_get;       // CLUT capture rect
};

struct tagVRAMVIEW
{
    VIEW_ENV View_env[2];   // VRAM-viewer environments
    VIEW_WORK View_work;    // VRAM-viewer working state
    UCHAR mode;             // VRAM-viewer mode
};

struct tagCAPTION_TBL
{
    USHORT Start_frame;  // frame the caption starts displaying
    USHORT Disp_count;   // display duration in frames
    USHORT No;           // caption message number
    USHORT Height;       // caption box height
    USHORT Pos_x;        // display position x
    USHORT Pos_y;        // display position y
};

struct tagCAPTION_ID
{
    CAPTION_TBL* pTbl_ptr;    // caption table pointer
    ULONG Filecode;           // caption-data file code
    ULONG CaptionBuffId;      // caption decompression buffer id
};

struct tagCAPTION
{
    CAPTION_TBL* pTbl_ptr;    // caption table pointer
    UCHAR* pBuff;             // decompressed caption buffer
    UCHAR* pSuper_buff;       // compressed (super) caption buffer
    ULONG* pAdr;              // current read address
    USHORT End_of_jimaku;     // non-zero once the caption stream ends
    USHORT Decomp_end;        // non-zero once decompression finishes
    ULONG Decomp_size;        // decompressed byte size
};

// Globals used by MAIN.C (defined in their owning modules)

extern RECT Rect[2]; // scroll offset and the RECT passed to LoadImage in Swap_Cbuff

extern RECT Rect_bg; // background-scroll RECT (Bg_draw)

// one entry of the per-(room,cut) Bs_info table (Bs_info_tbl below)
typedef struct tagBS_INFO
{
    INT ofs;   // offset of the BS chunk in Bs_buf
    INT flag;  // non-zero when the BS chunk is used
} BS_INFO;

/*
    SLD decompressor (engine code, not PsyQ); unpacks compressed TIM data for
    the OT depth textures that are overlaid on the prerendered backgrounds
 */
VOID Desld_init(ULONG* pBuf);
INT Desld_proc(VOID);

// Function prototypes

/*
    per-frame dispatcher: polls the pad, runs the pause menu, advances the
    scheduler and the fade/curtain effects, then swaps display buffers
 */
VOID main(VOID);

/*
    one-time startup: resets the graphics/sound/pad/card subsystems and
    kicks off the Init_main and InitGeom_func tasks
 */
VOID Init_system(VOID);

/*
    task entry point that initialises the GTE and exits
 */
VOID InitGeom_func(VOID);

/*
    task entry point that finishes system setup, shows the warning logo
    and the intro, then chains into the main task
 */
VOID Init_main(VOID);

/*
    waits for the draw to finish, scrolls or redraws the background as
    needed, then swaps the front and back display buffers
 */
VOID Swap_Cbuff(VOID);

/*
    sets the background mode and, for the flat-color mode, the clear color
 */
VOID Bg_set_mode(ULONG Mode, ULONG Rgb);

/*
    decompresses and displays the current room/cut background image
 */
VOID Bg_draw(VOID);

/*
    starts a fade effect: sets its rate, mask color and priority
 */
VOID Fade_set(USHORT A0, SHORT Add, ULONG Mask, ULONG Pri);

/*
    sets a fade's level and color directly, with an optional screen rect
 */
VOID Fade_adjust(ULONG No, ULONG Kido, ULONG Rgb, RECT* Rect);

/*
    stops a fade effect
 */
VOID Fade_off(ULONG No);

/*
    returns non-zero while the given fade is still in progress
 */
ULONG Fade_status(ULONG No);

/*
    advances every fade slot and the curtain overlay by one frame and
    queues their draw primitives
 */
VOID System_trans(VOID);

/*
    resets the global work area to its post-load defaults
 */
VOID Init_global(VOID);

/*
    checks the player's position against the current cut boundaries and
    switches cut when crossed or when forced
 */
ULONG Cut_check(ULONG Flg);

/*
    switches the active cut number and looks up its boundary record
 */
VOID Cut_change(ULONG Fc);

/*
    finds the cut-boundary record for the given cut number
 */
VCUT* Ccut_search(ULONG Fc);

/*
    tests whether a point lies inside a (possibly concave) cut-boundary quad
 */
ULONG Hit_ck_point4(VECTOR* p, VCUT* cp);

/*
    tests whether a point lies inside an axis-aligned box
 */
ULONG Hit_ck_box(VECTOR* p, BOX* q);

/*
    opens and enables the memory-card event handles
 */
VOID Card_event_set(VOID);

/*
    task entry point for the warning-logo fade-in/fade-out sequence
 */
VOID Logo(VOID);

// Globals defined in MAIN.C
extern MATRIX LIGHTMATRIX;         // LIBGS unit matrix with lighting applied
extern MATRIX COLORMATRIX;         // LIBGS unit matrix with color applied
extern UCHAR Pad_act_align[6];     // PadSetActAlign table (PAD.C Pad_set)
extern TILE Curtain[2][2];         // curtain overlay tiles, per display buffer
extern TILE Pause[2];              // pause overlay tiles, per display buffer
extern ULONG Ev0;                  // card event handle 0
extern ULONG Ev1;                  // card event handle 1
extern ULONG Ev2;                  // card event handle 2
extern ULONG Ev3;                  // card event handle 3
extern ULONG Ev10;                 // card event handle 10
extern ULONG Ev11;                 // card event handle 11
extern ULONG Ev13;                 // card event handle 13

// global work area G (struct tagGLOBAL)
struct tagGLOBAL
{
    ULONG Ot0[2][8];                   // GTE ordering table, near layer, one per display buffer
    ULONG* pOt0;                       // current-buffer Ot0 head
    ULONG Ot1[2][1024];                // GTE ordering table, main layer, one per display buffer
    ULONG* pOt1;                       // current-buffer Ot1 head
    ULONG Ot2[2][16];                  // GTE ordering table, far layer, one per display buffer
    ULONG* pOt2;                       // current-buffer Ot2 head
    UCHAR Padd_data[2][36];            // raw pad data, one block per controller port
    ULONG Padd;                        // current pad button state
    ULONG Padd_trg;                    // pad buttons pressed this frame
    USHORT Padd1;                      // current pad 1 button state
    USHORT Padd1_trg;                  // pad 1 buttons pressed this frame
    USHORT Padd2;                      // current pad 2 button state
    USHORT Padd2_trg;                  // pad 2 buttons pressed this frame
    ULONG Key;                         // current debug-key state
    ULONG Key_trg;                     // debug keys pressed this frame
    ULONG Key_old;                     // previous-frame debug-key state
    ULONG Random;                      // random-number seed
    ULONG* pPl_emd_top;                // player EMD model data pointer
    ULONG* pPl_pac_top;                // player GPU packet buffer pointer
    ROOM_WORK* pRoom;                  // current room data pointer
    UCHAR* pFree_work_head;            // start of the shared free-work heap
    UCHAR* pFree_work;                 // current free-work allocation pointer
    ENEMY_WORK* pEm;                   // current enemy work pointer
    ENEMY_WORK** ppEnemy_end;          // end of the active-enemy pointer table
    VCUT* Cccut;                       // current cut-boundary record
    VCUT* Cccut_next;                  // next cut-boundary record
    VOID* pPldamage_Em[64];            // enemies that have damaged the player this frame
    VOID* pPldie_Em[64];               // enemies killed by the player this frame
    UCHAR* pBs_check_sum;              // per-(room,cut) background checksum table
    USHORT* pXa_sector;                // per-stage XA sector table
    ULONG* pOld_tim;                   // previously loaded TIM data pointer
    ULONG* pOld_tmd;                   // previously loaded TMD data pointer
    IN_DOOR_WORK* pSce_aot_on;         // door AOT record the player is currently inside
    ULONG* Sp_bak;                     // saved stack-pointer backup
    SCE_AOT* Sce_aot[32];              // scene AOT (area-of-trigger) table
    SCE_AOT* pAot_data;                // current AOT record pointer
    ULONG Game_time_offset;            // play-time counter offset
    UCHAR Cbuf_id;                     // current display-buffer index
    UCHAR Sound_mode;                  // sound output mode
    UCHAR Bk_equip_no;                 // backed-up equipped weapon id
    UCHAR Bk_item_num;                 // backed-up item count
    ITEM_WORK Bk_item_work[10];        // backed-up inventory snapshot
    KAGE_WORK9 Kage9[5];               // 9-point shadow work table
    KAGE_WORK Kage[50];                // shadow work table
    USHORT* pBs_size;                  // per-(room,cut) background chunk-size table
    VOID* pFree;                       // general free-work pointer
    SCA_DATA* pSca_hit_data[32];       // collision hit-shape table pointers
    ULONG Rbj_set_flg;                 // room-object (RBJ) set flags
    ULONG System_flg;                  // system state flags
    ULONG Unknown_Flg;                 // unidentified flags
    UCHAR Window_no;                   // active window index
    UCHAR Mirror_flg;                  // mirror-view flag
    SHORT Mirror_pos;                  // mirror position
    SHORT Mirror_max;                  // mirror position maximum
    SHORT Mirror_min;                  // mirror position minimum
    UCHAR Save_cursor;                 // save-menu cursor position
    UCHAR Dummy8[3];                   // padding
    VECTOR Wep_hit_pos;                // weapon hit position
    UCHAR ExData[64];                  // extended save-data scratch
    ULONG Status_flg;                  // status flags
    ULONG Stop_flg;                    // processing-stop flags
    ULONG Use_flg[4];                  // item/equipment use flags
    UCHAR Ctpage;                      // current texture page
    UCHAR Cclut;                       // current CLUT index
    UCHAR Next_cut_no;                 // cut number to switch to
    UCHAR Enemy_num;                   // active enemy count
    USHORT Room_enemy_flg;             // room-enemy state flags, see ROOM_EF_* below; adjacent to Room_player_flg, some sites read both as one ULONG
    USHORT Room_player_flg;            // room-player state flags, see ROOM_PF_* below
    PLAYER_WORK Player;                // player work data
    ENEMY_WORK* pEnemy[34];            // active-enemy pointer table
    VOID* Em_move_tbl[96];             // enemy move-routine jump table
    VOID* Em_ov_mtbl[2][96];           // enemy-overlay move-routine jump table
    EM_BIN_INFO Em_bin_info[2];        // loaded enemy-overlay binary info
    OBJ_MODEL_WORK Ob_model[32];       // object-model work table
    OBJ_MODEL_WORK* pObj_work_end;     // end of the active object-model table
    SHORT Root_rot;                    // root-motion rotation
    SHORT Root_area_no;                // root-motion area index
    SHORT Root_dest_x;                 // root-motion destination x
    SHORT Root_dest_z;                 // root-motion destination z
    UCHAR nSce_aot;                    // number of active scene AOT records
    UCHAR Get_item_id;                 // id of the item just picked up
    USHORT Pdemo_cnt;                  // player-demo playback frame counter
    UCHAR Up_event_no;                 // update-event index
    UCHAR Up_eve_rtn;                  // update-event routine index
    UCHAR Up_key_rtn;                  // update-key routine index
    UCHAR Up_wnd_rtn;                  // update-window routine index
    USHORT Movie_Isrgb24;              // non-zero when the current movie is RGB24
    UCHAR Movie_id;                    // current movie file id
    UCHAR Ibox_Futa_no;                // item-box lid model index
    SHORT Light3_pos_x;                // light 3 position x
    SHORT Light3_pos_y;                // light 3 position y
    SHORT Light3_pos_z;                // light 3 position z
    USHORT Light3_L;                   // light 3 intensity
    UCHAR Light3_col[4];               // light 3 RGBA color
    UCHAR Memcard_rtn;                 // memory-card routine index
    UCHAR Front_func_rtn;              // front-callback routine index
    UCHAR Back_func_rtn;               // back-callback routine index
    UCHAR Em_se_set_no;                // enemy sound-effect set index
    ULONG Em_default;                  // default enemy-table index
    ULONG Unknown_Buffer[145];         // unreferenced
    SHORT Scrl_y;                      // background scroll position y
    SHORT Scrl_flg;                    // background scroll flags
    VOID* Front_func;                  // front-draw callback
    VOID* Back_func;                   // back-draw callback
    UCHAR Font_type;                   // active font type
    UCHAR Dummy8_3[3];                 // padding
    SAVE_DATA SaveData;                // save-game data
    UCHAR Pad[12];                     // unreferenced tail padding
};

extern tagGLOBAL G; // global work area

// Game and demo globals defined in GAME.C
extern tagGAME Game;             // game-state globals
extern PDEMO demo_tbl0;          // player-demo playback record
extern UCHAR Key_idx_last_2;     // last-used key-config index

extern tagMAIN Main; // main work area (struct tagMAIN above); defined in MAIN.C
#endif // MAIN_H
