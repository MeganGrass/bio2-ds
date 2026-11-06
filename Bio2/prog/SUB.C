/*
 * SUB.C - Shared utilities: memory, VRAM, view/light, flags, alloc
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\SUB.C
 */
#include "TYPES.H"
#include "MONITOR.H"
#include "ROOM.H"
#include "SLD.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include "SUB.h"
#include "EM_SUB.H"
#include "ESP_R.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "SELECT.H"
#include "flag.h"
#include "DIVCHK.H"

/* DS 0x800d5ba0 */
MEMORY_MANAGE Mem_man[8];


/* DS 0x800ab204 (pCmem_man) */
MEMORY_MANAGE *pCmem_man = Mem_man;	/* retail initial value = Mem_man */


/* Clear a rectangle of VRAM to black (ClearImage with a zero colour). */
/* DS 0x800769c4 (Vram_clr) */
/* STRICT */
VOID Vram_clr(register USHORT x, register USHORT y, register USHORT w, register USHORT h)
{
	auto RECT Rect;						// FFFFFFF0		// 8 bytes

	Rect.x = x;
	Rect.y = y;
	Rect.w = w;
	Rect.h = h;
	ClearImage(&Rect, 0, 0, 0);
}

/* DS 0x80076a00 (Memcpy) */
/* STRICT */
VOID Memcpy(register VOID *p, register VOID *q, register LONG r)
{
	register ULONG end_adr;

	end_adr = (ULONG)((int)p + r);
	do {
		*(UCHAR *)p = *(UCHAR *)q;
		p = (VOID *)((int)p + 1);
		q = (VOID *)((int)q + 1);
	} while ((ULONG)p < end_adr);
}

/* Zero r 32-bit words starting at p. The loop tests after the decrement, so r must be at least 1. */
/* DS 0x80076a28 (Memclr) */
/* STRICT */
VOID Memclr(register VOID *p, register LONG r)
{
	do {
		*(ULONG *)p = 0;
		r--;
		p = (VOID *)((int)p + 4);
	} while (r > 0);
}

/* DS 0x80076a40 (Mapping_tim) */
/* STRICT */
VOID Mapping_tim(register ULONG *pTim_Adr)
{
	auto TIM_IMAGE Tim_image;				// FFFFFFD8		// 20 bytes
	register TIM_IMAGE *pTim;				// 20 bytes
	INT tp_cnt;
	INT vram_base;
	RECT *pRect;
	SHORT vram_x;

	OpenTIM(pTim_Adr);
	pTim = ReadTIM(&Tim_image);
	pRect = pTim->prect;
	vram_base = G.Ctpage * 0x40;
	if (G.Ctpage >= 0x10) {
		vram_x = vram_base - 0x400;
	} else {
		vram_x = vram_base;
	}
	pRect->x = vram_x;
	pTim->prect->y = (SHORT)((G.Ctpage >= 0x10) << 8);
	LoadImage(pTim->prect, pTim->paddr);
	tp_cnt = (INT)pTim->prect->w + 0x3f;
	if (tp_cnt < 0) {
		tp_cnt = (INT)pTim->prect->w + 0x7e;
	}
	G.Ctpage += (CHAR)(tp_cnt >> 6);
	if (pTim->caddr != (ULONG *)0) {
		pTim->crect->y = G.Cclut + 0x1e0;
		LoadImage(pTim->crect, pTim->caddr);
		G.Cclut += (CHAR)pTim->crect->h;
	}
	DrawSync(0);
}

/* DS 0x80076b60 (Mapping_tmd) */
/* STRICT */
ULONG Mapping_tmd(register ULONG Mode, register ULONG *pTmd_adr, register ULONG Ctp, register ULONG Ccl)
{
	register ULONG *pPrim;
	register ULONG *pPrim2;
	register ULONG *pTmd;
	register ULONG i;
	register ULONG nObj;
	register ULONG nPoly;
	register ULONG Length;
	register ULONG Psize;
	register ULONG *pNp;
	ULONG tmd_id;

	tmd_id = *pTmd_adr;

	mapModelingData(pTmd_adr + 1);

	nObj = pTmd_adr[2];
	pTmd_adr += 3;
	pTmd = pTmd_adr;

	pPrim2 = (ULONG *)pTmd[6];
	Psize = 0;

	Ctp <<= 16;
	Ccl <<= 22;

	for (i = 0; i < nObj; i++) {
		pNp = pTmd + 5;

		pPrim = (ULONG *)pNp[i * 7 + 1];
		nPoly = pNp[i * 7];
		Length = (i & 1) + 3;

		Psize += Length * nPoly * 4;

		while (nPoly) {
			pPrim[1] += Ctp;
			pPrim[0] += Ccl;

			pPrim += Length;
			nPoly--;
		}
	}

	if (Mode == 0) {
		/* DS adds 0xfb0 to the Prim_work_buf address (0x8018f040) as one constant */
		pPrim = (ULONG *)(0x8018fff0 - Psize);
		memcpy16(pPrim, pPrim2, Psize);

		for (i = 0; i < nObj; i++) {
			pNp = pTmd + 5;
			pNp[i * 7 + 1] = (ULONG)pPrim;
			nPoly = pNp[i * 7];
			Length = (i & 1) + 3;

			pPrim += Length * nPoly;
		}
	}
	return tmd_id;
}

/* DS 0x80076cb0 (Set_view) */
/* STRICT */
VOID Set_view(register LONG *pVp, register LONG *pVr)
{
	auto MATRIX Mat;						// FFFFFFA8		// 32 bytes
	register SHORT Sx;
	register SHORT Cx;
	register LONG F1;
	register LONG F2;
	register LONG Dx;
	register LONG Dy;
	register LONG Dz;
	auto VECTOR V;							// FFFFFFC8		// 16 bytes

	GsWSMATRIX = GsIDMATRIX;

	Dx = pVr[0] - pVp[0];
	Dy = pVr[1] - pVp[1];
	Dz = pVr[2] - pVp[2];

	/* DS divides by F1 before the second SquareRoot0 and keeps both quotients (sine and cosine of the pitch) in registers until Mat is built */
	F1 = SquareRoot0(Dx * Dx + Dy * Dy + Dz * Dz);
	DIV_S(Sx, Dy << 12, F1);	/* DS: div with break checks */
	F2 = SquareRoot0(Dx * Dx + Dz * Dz);
	DIV_S(Cx, F2 << 12, F1);

	Mat = GsIDMATRIX;
	Mat.m[1][1] = Cx;
	Mat.m[2][2] = Cx;
	Mat.m[1][2] = -Sx;
	Mat.m[2][1] = Sx;
	MulMatrix(&GsWSMATRIX, &Mat);

	if (F2 != 0) {
		DIV_S(Sx, Dx << 12, F2);
		DIV_S(Cx, Dz << 12, F2);
		Mat = GsIDMATRIX;
		Mat.m[0][0] = Cx;
		Mat.m[2][2] = Cx;
		Mat.m[0][2] = -Sx;
		Mat.m[2][0] = Sx;
		MulMatrix(&GsWSMATRIX, &Mat);
	}

	V.vx = -pVp[0];
	V.vy = -pVp[1];
	V.vz = -pVp[2];
	ApplyMatrixLV(&GsWSMATRIX, &V, (VECTOR *)&GsWSMATRIX.t);
}

/* DS 0x80076f88 (Set_light) */
/* STRICT */
VOID Set_light(register VECTOR *pV)
{
	register LONG i;
	register LONG Dis;
	auto VECTOR Vec;						// FFFFFFC8		// 16 bytes
	auto UCHAR Col[4];						// FFFFFFD8		// 4 bytes
	register LIGHT_CUT_DATA *pLight;

	pLight = (G.pRoom)->pLight + G.SaveData.Cut_no;
	for (i = 0; i < 3; i++) {
		if (pLight->Mode[i] == 0) {
			Vec.vx = (pV->vx - (INT)pLight->Pos[i][0]) >> 4;
			Vec.vy = (pV->vy - (INT)pLight->Pos[i][1]) >> 4;
			Vec.vz = (pV->vz - (INT)pLight->Pos[i][2]) >> 4;
			Dis = SquareRoot0(Vec.vx * Vec.vx + Vec.vz * Vec.vz);
			Dis = (INT)(pLight->L[i] >> 4) - Dis;
			if (Dis < 0) {
				Dis = 0;
			}
			if (pLight->L[i] != 0) {
				Col[0] = pLight->Col[i][0] * Dis / (pLight->L[i] >> 4);
				Col[1] = pLight->Col[i][1] * Dis / (pLight->L[i] >> 4);
				Col[2] = pLight->Col[i][2] * Dis / (pLight->L[i] >> 4);
			} else {
				*(ULONG *)Col = 0;
			}
			Set_Light_data(i, &Vec, Col);
		} else {
			Vec.vx = (LONG)pLight->Pos[i][0];
			Vec.vy = (LONG)pLight->Pos[i][1];
			Vec.vz = (LONG)pLight->Pos[i][2];
			Set_Light_data(i, &Vec, pLight->Col[i]);
		}
	}
	SetBackColor((UINT)pLight->Ambient[0], (UINT)pLight->Ambient[1], (UINT)pLight->Ambient[2]);
}

/* DS 0x80077200 (Set_Light_data) */
/* STRICT */
VOID Set_Light_data(register ULONG No, register VECTOR *pLig, register UCHAR *pRgb)
{
	auto VECTOR normVec;
	LIGHT_CUT_DATA *pLight;
	SHORT *pLm;
	SHORT *pCm;

	pLight = (G.pRoom)->pLight + G.SaveData.Cut_no;
	pLm = &LIGHTMATRIX.m[No][0];
	pCm = &COLORMATRIX.m[0][No];
	VectorNormal(pLig, &normVec);
	pLm[0] = normVec.vx * -(USHORT)pLight->Mag;
	pLm[1] = normVec.vy * -(USHORT)pLight->Mag;
	pLm[2] = normVec.vz * -(USHORT)pLight->Mag;
	pCm[0] = (USHORT)*pRgb << 4;
	pCm[3] = (USHORT)pRgb[1] << 4;
	pCm[6] = (USHORT)pRgb[2] << 4;
}

/* DS 0x8007730c (Flg_on) */
/* STRICT */
VOID Flg_on(register ULONG *p, register ULONG x)
{
	p[x >> 5] |= 0x80000000U >> (x & 0x1f);
}

/* DS 0x80077334 (Flg_off) */
/* STRICT */
VOID Flg_off(register ULONG *p, register ULONG x)
{
	p[x >> 5] &= ~(0x80000000U >> (x & 0x1f));
}

/* DS 0x80077360 (Flg_ck) */
/* STRICT */
ULONG Flg_ck(register ULONG *p, register ULONG x)
{
	return p[x >> 5] & (0x80000000U >> (x & 0x1f));
}

/* DS 0x80077384 (Rot_vector) */
/* STRICT */
VOID Rot_vector(register SHORT dir, register SVECTOR *p, register SVECTOR *q)
{
	static SVECTOR Svec = {0, 0, 0, 0};	// 800AB208		// 8 bytes
	static MATRIX Tmp_matrix;			// 800C3BE0		// 32 bytes: first in SUB's .bss block
	register SHORT *pVy;
	register MATRIX *pMat;

	/* DS forms &Svec.vy once (lui/addiu), stores the direction through it and passes it minus 2 (&Svec) to RotMatrix. */
	pVy = &Svec.vy;
	*pVy = dir;
	pMat = &Tmp_matrix;
	RotMatrix((SVECTOR *)(pVy - 1), pMat);
	ApplyMatrixSV(pMat, p, q);
}

/* DS 0x800773ec (Rot_vector_super) */
/* STRICT */
VOID Rot_vector_super(register SHORT dir, register MATRIX *pM, register SVECTOR *p, register SVECTOR *q)
{
	static SVECTOR Svec = {0, 0, 0, 0};	// 800AB210		// 8 bytes
	static MATRIX Tmp_matrix;			// 800C3C00		// 32 bytes: this function's own copy, after Rot_vector's
	register SHORT *pVy;
	register MATRIX *pMat;

	/* DS forms &Svec.vy once (lui/addiu), stores the direction through it and passes it minus 2 (&Svec) to RotMatrix. */
	pVy = &Svec.vy;
	*pVy = dir;
	pMat = &Tmp_matrix;
	RotMatrix((SVECTOR *)(pVy - 1), pMat);
	MulMatrix2(pM, pMat);
	ApplyMatrixSV(pMat, p, q);
}

/* DS 0x8007746c (Rot_add_matrix) */
/* STRICT */
VOID Rot_add_matrix(register LONG *pPos, register SHORT *pDir, register MATRIX *pM, register SVECTOR *Add_dir)
{
	auto MATRIX Mat;						// FFFFFF98		// 32 bytes
	auto MATRIX Mat2;						// FFFFFFB8		// 32 bytes
	auto SVECTOR Svec;						// FFFFFFD8		// 8 bytes
	auto VECTOR Vec;						// FFFFFFE0		// 16 bytes
	LONG ang;
	INT m02;
	INT m12;
	INT ySq;
	INT x;
	INT y;

	Mat.t[0] = pPos[0];
	Mat.t[1] = pPos[1];
	Mat.t[2] = pPos[2];
	RotMatrix((SVECTOR *)Add_dir, &Mat);
	MulMatrix2(&Mat, (MATRIX *)pM);
	MatrixNormal((MATRIX *)pM, (MATRIX *)pM);

	m02 = (INT)pM->m[0][2];
	m12 = (INT)pM->m[1][2];
	x = (INT)pM->m[2][2];
	/* y holds the squared length first, then the quotient (one register in DS) */
	y = m02 * m02;
	y += m12 * m12;
	y += x * x;
	DIV_S(y, m02 << 0xc, y / 0x1000);	/* DS: div with break checks */

	ang = ratan2(-m12, x);
	*pDir = (SHORT)ang;

	ySq = y * y;
	if (ySq < 0) {
		ySq += 0xfff;
	}
	ang = SquareRoot12(0x1000 - (ySq >> 0xc));
	ang = ratan2(y, ang);
	pDir[1] = (SHORT)ang;
	pDir[2] = 0;

	Mat.t[0] = 0;
	Mat.t[1] = 0;
	Mat.t[2] = 0;
	RotMatrix((SVECTOR *)pDir, &Mat);
	TransposeMatrix(&Mat, &Mat2);

	Svec.vx = pM->m[0][0];
	Svec.vy = pM->m[1][0];
	Svec.vz = pM->m[2][0];
	ApplyMatrix(&Mat2, &Svec, &Vec);
	ang = ratan2(Vec.vy, Vec.vx);
	pDir[2] = (SHORT)ang;
}

/* DS 0x80077600 (Set_front_pos) */
/* STRICT */
VOID Set_front_pos(register ENEMY_WORK *pEm)
{
	static SVECTOR Svec;					// 800C3C20		// 8 bytes: the last item of SUB's .bss block before pStack_bak
	register SVECTOR *pSvec;
	INT Tmp;

	pSvec = &Svec;
	Tmp = (INT)((UINT)pEm->Atd[0].W * 0xb3) >> 7;
	Svec.vz = 0;
	pSvec->vx = (SHORT)Tmp;
	Rot_vector(pEm->Cdir_y, pSvec, pSvec);
	pEm->Fpos_x = pSvec->vx + (SHORT)pEm->Pos_x;
	pEm->Fpos_z = Svec.vz + (SHORT)pEm->Pos_z;
}

/* Scratchpad stack switch (DS 0x8007769c..0x80077748). The DS functions move $sp
 * itself, which cannot be expressed in C (no C construct names the stack-pointer
 * register), so the sp moves stay inline asm. Each asm sits in a function with
 * no C locals and no calls: a local array would give the function a frame that
 * the epilogue reloads from the scratchpad sp. pStack_bak is the DS slot
 * 0x800c3c28 and G.Sp_bak is DS 0x800ce554 (G+0x236c); both hold raw sp values,
 * not arrays, in DS. */
/* DS 0x800c3c28 (pStack_bak): the last item of SUB's .bss block in DS (after the function statics Tmp_matrix,
 * Tmp_matrix and Svec), so it is a file static. */
static ULONG *pStack_bak;

/* Scratchpad stack switch. SetSpadStack and ResetSpadStack bracket code that runs with the stack in the
 * scratchpad (SYS_SPAD_STACK set while active). The saved main stack pointer is pStack_bak. The *2 pair
 * works the same way but keeps the saved pointer in G.Sp_bak. */
/* Flag on, pStack_bak = sp, sp = 0x1f8003fc */
/* DS 0x8007769c (SetSpadStack) */
/* STRICT */
VOID SetSpadStack(VOID)
{
	G.System_flg |= SYS_SPAD_STACK;
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
	__asm__ volatile ("move $8, %0\n\tsw $29, 0($8)" : : "r"(&pStack_bak) : "$8", "memory");
	__asm__ volatile ("move $29, %0" : : "r"(0x1f8003fc));
#endif
}

/* Flag off, sp = pStack_bak */
/* DS reads the saved sp as a value (lui a1 / lw a1,pStack_bak) and copies it with move sp,a1; the "r"
 * operand makes CCPSX load pStack_bak into a register the same way. Host builds have no sp to switch. */
/* DS 0x800776d8 (ResetSpadStack) */
/* STRICT */
VOID ResetSpadStack(VOID)
{
	G.System_flg &= ~SYS_SPAD_STACK;
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
	__asm__ volatile ("move $29, %0" : : "r"(pStack_bak));
#endif
}

/* Flag off, G.Sp_bak = sp, sp = pStack_bak */
/* DS 0x80077708 (SetSpadStack2) */
/* STRICT */
VOID SetSpadStack2(VOID)
{
	G.System_flg &= ~SYS_SPAD_STACK;
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
	__asm__ volatile ("move $8, %0\n\tsw $29, 0($8)" : : "r"(&G.Sp_bak) : "$8", "memory");
	__asm__ volatile ("move $8, %0\n\tlw $29, 0($8)" : : "r"(&pStack_bak) : "$8");
#endif
}

/* Flag on, sp = G.Sp_bak */
/* DS 0x8007774c (ResetSpadStack2) */
/* STRICT */
VOID ResetSpadStack2(VOID)
{
	G.System_flg |= SYS_SPAD_STACK;
	/* DS builds the address of G.Sp_bak in a1, copies it to t0 and loads sp through t0
	   (move t0,a1 / lw sp,0(t0)), so the asm takes the address in a register and moves it to
	   $8 (t0) itself; $8 is listed as clobbered. */
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
	__asm__ volatile ("move $8, %0\n\tlw $29, 0($8)" : : "r"(&G.Sp_bak) : "$8");
#endif
}

/* Allocate Size bytes from the free-work pool. The pointer is recorded in Mem_man so Free_work can find it
 * again; the result is returned through *p. */
/* DS 0x8007777c (Get_work) */
/* STRICT */
ULONG Get_work(register VOID **p, register ULONG Size)
{
	VOID *pFree;
	MEMORY_MANAGE *pMem;

	pFree = G.pFree;
	if ((UCHAR *)G.pFree + Size < (UCHAR *)TASK2_STACK_TOP) {
		/* DS reads pCmem_man before the store through p and reads it again for Size. */
		pMem = pCmem_man;
		*p = pFree;
		pMem->pAddress = pFree;
		G.pFree = (UCHAR *)G.pFree + Size;
		pCmem_man->Size = Size;
		do {
			pCmem_man++;
		} while (pCmem_man->pAddress != (VOID *)0);
		return (ULONG)pCmem_man;
	}
	return 1;
}

/* DS 0x800777f4 (Free_work) */
/* STRICT */
ULONG Free_work(register VOID **p)
{
	register MEMORY_MANAGE *pMem;
	BOOL isBefore;
	ULONG Ret;

	pMem = Mem_man;
	while ((pMem->pAddress != *p) && (pMem != &Mem_man[8])) {
		pMem++;
	}
	if (pMem == &Mem_man[8]) {
		Ret = 1;
	} else {
		*p = (VOID *)0;
		isBefore = (pMem < pCmem_man);
		pMem->pAddress = (VOID *)0;
		if (isBefore) {
			pCmem_man = pMem;
		}
		Ret = 0;
	}
	return Ret;
}
