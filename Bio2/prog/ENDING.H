/*
 * ENDING.H - Ending sequence sprite record type
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\ENDING.H
 */
#ifndef ENDING_H
#define ENDING_H
#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

#include "TYPES.H"

/* ---- types migrated from data.h ---- */
/* Sprite record of the ending sequence, laid out as in the retail ENDING.BIN data (packed, so the
 * fields sit at their retail byte offsets). */
struct tagEND_SPR {
	UCHAR Be_flg;
	UCHAR Id;
	UCHAR Otz;
	UCHAR Chars;
	SHORT Ofs_x;
	SHORT Ofs_y;
};


#if defined(_MSC_VER)
#pragma pack(pop)
#endif

/* ENDING's private copy of the save block: the resident SAVE_DATA layout (main.h / MEM_CARD.H's tagSAVE_DATA)
 * from Game_play_time on, sized 0x598 bytes as the retail object (src-retail/prog/ending.h:29-101;
 * src-retail/prog/ending.c:299). Retail overlays carry their own header copies of resident types, so this
 * is its own typedef rather than reusing tagSAVE_DATA, which prefixes a _CARD Card_Head before Game_play_time.
 * ITEM_WORK itself is not redefined here: it is the one already declared in STATUS.H (pulled in by MAIN.H,
 * included ahead of this header in ENDING.C). */
typedef struct {
	ULONG Save_data_head[0];
	ULONG Game_play_time;
	ULONG Front_play_time;
	UCHAR Max_item_num;
	UCHAR Stereo;
	UCHAR Pl_id;
	UCHAR Save_area;
	UCHAR Vol_Se;
	UCHAR Vol_Bgm;
	UCHAR Key_idx;
	UCHAR Pl_poison_down;
	USHORT Pl_poison_timer;
	USHORT Dummy16;
	ULONG Status_bak;
	UCHAR Equip_id;
	UCHAR Equip_no;
	SHORT Pl_life;
	USHORT Zonbi_cnt;
	USHORT Cure_cnt;
	USHORT Save_cnt;
	SHORT Pl_pos_x;
	SHORT Pl_pos_y;
	SHORT Pl_pos_z;
	ULONG Weapon_mugen;
	USHORT Bgm_tbl[142];
	SHORT F_atari;
	SHORT U_atari;
	SHORT Use_id;
	SHORT Get_id;
	SHORT Sce_work[8];
	SHORT DSce_work[4];
	SHORT Sce_tmp_work[8];
	SHORT Stage_no;
	SHORT Room_no;
	SHORT Cut_no;
	SHORT Room_no_old;
	SHORT Cut_no_old;
	SHORT Sce_random;
	SHORT Player_life;
	SHORT Sce_timer;
	SHORT Change_player;
	SHORT Def_em_set;
	SHORT Def_aot_set;
	SHORT Count_down_timer;
	ULONG Scenario_flg[8];
	ULONG Common_flg[8];
	ULONG Room_flg[2];
	ULONG Enemy_flg[8];
	ULONG Enemy_flg2[8];
	ULONG Item_flg[8];
	ULONG Item_flg2[4];
	ULONG Item_c_flg[7];
	ULONG Map_o_flg;
	ULONG Map_flg[4];
	ULONG Map_c_flg[2];
	ULONG Map_i_flg;
	ULONG Pri_be_flg[16][4];
	ULONG File_flg;
	ULONG Zapping_flg[2];
	ULONG Key_flg[2];
	ITEM_WORK Item_work[11];
	ITEM_WORK Item_boxwork[64];
	UCHAR File_tag_bk[24];
	USHORT Dummy0;
	UCHAR Dummy1[2];
	USHORT Dummy[2];
	ULONG ExData0[8];
	ULONG ExData1[4];
	ULONG ExData2[8];
	ULONG ExData3[25];
	ULONG Zero_clr_end[0];
} SAVE_COPY;

/* Globals defined in ENDING.C */
	extern LONG mode;									// 0x8009db40
	extern UCHAR Ending_inittbl_area_0[0x2d90];
	extern POLY_FT4 Ending_ft4_l[2][200];
	extern SAVE_COPY Ending_save_copy_0;
#endif /* ENDING_H_H */
