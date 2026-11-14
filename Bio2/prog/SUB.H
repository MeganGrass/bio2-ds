/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SUB.H
 */

#ifndef SUB_H
#define SUB_H

#include "DEF\TYPES.H"

// types migrated from DATA.H

// light setup for one room cut, stored in the room's light table
struct tagLIGHT_CUT_DATA
{
    UCHAR Mag;         // overall light magnitude
    UCHAR Mode[3];     // per-light mode: 0 = point light, else fixed direction
    UCHAR Col[3][3];   // per-light RGB colour
    UCHAR Ambient[3];  // ambient RGB colour
    SHORT Pos[3][3];   // per-light position (point mode) or direction (fixed mode)
    USHORT L[3];       // per-light falloff distance
};

// one entry of the free-work allocation table: the block address and its size
struct tagMEMORY_MANAGE
{
    VOID* pAddress; // allocated block address, NULL when the slot is free
    ULONG Size;     // allocated block size in bytes
};

// externs

extern MEMORY_MANAGE Mem_man[8];    // free-work allocation table, filled by Get_work and searched by Free_work
extern MEMORY_MANAGE* pCmem_man;    // next free slot in Mem_man

// prototypes

/*
    clears a rectangle of VRAM to black
 */
VOID Vram_clr(USHORT x, USHORT y, USHORT w, USHORT h);

/*
    copies r bytes from q to p
 */
VOID Memcpy(VOID* p, VOID* q, LONG r);

/*
    zeroes r 32-bit words starting at p
 */
VOID Memclr(VOID* p, LONG r);

/*
    opens a TIM image and maps it into VRAM, advancing G.Ctpage and
    G.Cclut past the pages/CLUTs it used
 */
VOID Mapping_tim(ULONG* pTim_Adr);

/*
    maps a TMD model's texture page and CLUT into its primitives; when Mode
    is 0, also relocates the primitive data into the Prim_work_buf scratch
    area so the original data can be reused for other models
 */
ULONG Mapping_tmd(ULONG Mode, ULONG* pTmd_adr, ULONG Ctp, ULONG Ccl);

/*
    builds the GTE view matrix (GsWSMATRIX) from a view point and a view
    reference point
 */
VOID Set_view(LONG* pVp, LONG* pVr);

/*
    rebuilds the light and colour matrices for all three lights of the
    current room cut from a model's light-reference point
 */
VOID Set_light(VECTOR* pV);

/*
    writes one light's direction and colour into LIGHTMATRIX/COLORMATRIX
 */
VOID Set_Light_data(ULONG No, VECTOR* pLig, UCHAR* pRgb);

/*
    sets bit x of the flag array p
 */
VOID Flg_on(ULONG* p, ULONG x);

/*
    clears bit x of the flag array p
 */
VOID Flg_off(ULONG* p, ULONG x);

/*
    returns bit x of the flag array p
 */
ULONG Flg_ck(ULONG* p, ULONG x);

/*
    rotates vector p by dir around the y axis into q
 */
VOID Rot_vector(SHORT dir, SVECTOR* p, SVECTOR* q);

/*
    rotates vector p by dir around the y axis, then applies parent matrix
    pM, into q
 */
VOID Rot_vector_super(SHORT dir, MATRIX* pM, SVECTOR* p, SVECTOR* q);

/*
    builds a world matrix at pPos rotated by Add_dir and combined with pM,
    then derives the resulting yaw/pitch/roll back into pDir
 */
VOID Rot_add_matrix(LONG* pPos, SHORT* pDir, MATRIX* pM, SVECTOR* Add_dir);

/*
    advances pEm's front-facing position (Fpos_x/Fpos_z) one step ahead of
    its current position, along its facing direction
 */
VOID Set_front_pos(ENEMY_WORK* pEm);

/*
    switches the stack pointer to the scratchpad, saving the main stack
    pointer in pStack_bak
 */
VOID SetSpadStack(VOID);

/*
    restores the stack pointer saved by SetSpadStack
 */
VOID ResetSpadStack(VOID);

/*
    switches the stack pointer to the value saved in pStack_bak, saving the
    current stack pointer in G.Sp_bak
 */
VOID SetSpadStack2(VOID);

/*
    restores the stack pointer saved by SetSpadStack2
 */
VOID ResetSpadStack2(VOID);

/*
    allocates Size bytes from the free-work pool, recording the block in
    Mem_man so Free_work can find it again
 */
ULONG Get_work(VOID** p, ULONG Size);

/*
    releases a block allocated by Get_work
 */
ULONG Free_work(VOID** p);

// SUB.C statics (no extern): Tmp_matrix (one copy local to Rot_vector, a separate copy local to
// Rot_vector_super) and pStack_bak (saved stack pointer; SetSpadStack stores sp there)

#endif // SUB_H
