/*
 * SUB.H - Shared helper prototypes (VRAM, memory, light, rotation)
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\SUB.H
 */
#ifndef SUB_H
#define SUB_H
#include "TYPES.H"

/* ---- types migrated from data.h ---- */
/* Light setup for one room cut: a magnitude, three light modes and colours, an ambient colour, three light
 * positions and three intensity values. Stored in the room's light table. */
struct tagLIGHT_CUT_DATA {
	UCHAR Mag;
	UCHAR Mode[3];
	UCHAR Col[3][3];
	UCHAR Ambient[3];
	SHORT Pos[3][3];
	USHORT L[3];
};

/* One entry of the free-work allocation table: the block address and its size. Get_work fills it and
 * Free_work searches it. */
struct tagMEMORY_MANAGE {
	VOID* pAddress;
	ULONG Size;
};
// D:\Bio2\prog\SUB.H


extern VOID Vram_clr(register USHORT x, register USHORT y, register USHORT w, register USHORT h);
extern VOID Memcpy(register VOID *p, register VOID *q, register LONG r);
extern VOID Memclr(register VOID *p, register LONG r);
extern VOID Mapping_tim(register ULONG *pTim_Adr);
extern ULONG Mapping_tmd(register ULONG Mode, register ULONG *pTmd_adr, register ULONG Ctp, register ULONG Ccl);
extern VOID Set_view(register LONG *pVp, register LONG *pVr);
extern VOID Set_light(register VECTOR *pV);
extern VOID Set_Light_data(register ULONG No, register VECTOR *pLig, register UCHAR *pRgb);
extern VOID Flg_on(register ULONG *p, register ULONG x);
extern VOID Flg_off(register ULONG *p, register ULONG x);
extern ULONG Flg_ck(register ULONG *p, register ULONG x);
extern VOID Rot_vector(register SHORT dir, register SVECTOR *p, register SVECTOR *q);
extern VOID Rot_vector_super(register SHORT dir, register MATRIX *pM, register SVECTOR *p, register SVECTOR *q);
extern VOID Rot_add_matrix(register LONG *pPos, register SHORT *pDir, register MATRIX *pM, register SVECTOR *Add_dir);
extern VOID Set_front_pos(register ENEMY_WORK *pEm);
extern VOID SetSpadStack(VOID);
extern VOID ResetSpadStack(VOID);
extern VOID SetSpadStack2(VOID);
extern VOID ResetSpadStack2(VOID);
extern ULONG Get_work(register VOID **p, register ULONG Size);
extern ULONG Free_work(register VOID **p);

extern MEMORY_MANAGE Mem_man[8];	// 800D5BA0		// 64 bytes
extern MEMORY_MANAGE *pCmem_man;	// 800AB204		// 8 bytes



/* SUB.C statics (no extern): Tmp_matrix (DS 0x800c3be0 in Rot_vector, 0x800c3c00 in Rot_vector_super) and
 * pStack_bak (DS 0x800c3c28, saved stack pointer; SetSpadStack stores sp there) */
#endif /* SUB_H_H */
