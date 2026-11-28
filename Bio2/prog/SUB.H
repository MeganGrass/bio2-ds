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

// light setup for one room cut, stored in the room's light table
struct tagLIGHT_CUT_DATA
{
    UCHAR Mag;         // scale applied to every normalised light direction (negated)
    UCHAR Mode[3];     // per-light mode: 0 = point light, else fixed direction
    UCHAR Col[3][3];   // per-light RGB colour
    UCHAR Ambient[3];  // ambient RGB colour
    SHORT Pos[3][3];   // per-light position (point mode) or direction (fixed mode)
    USHORT L[3];       // per-light falloff distance (point mode)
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
    copies r bytes from q to p, forward; at least one byte is copied
 */
VOID Memcpy(VOID* p, VOID* q, LONG r);

/*
    zeroes r 32-bit words starting at p; at least one word is zeroed
 */
VOID Memclr(VOID* p, LONG r);

/*
    loads a TIM into VRAM: the image at texture page G.Ctpage and its CLUT,
    if any, at row 0x1E0 + G.Cclut. advances G.Ctpage by the 64-wide pages
    covered and G.Cclut by the CLUT rows
 */
VOID Mapping_tim(ULONG* pTim_Adr);

/*
    maps the TMD's pointers, then adds Ctp to the texture-page field and Ccl
    to the CLUT row field of every polygon's texture record (3 words per
    polygon in even objects, 4 in odd ones). when Mode is 0, also copies all
    the records to the block ending at 0x8018FFF0 and repoints the objects
    at the copy. returns the TMD id word
 */
ULONG Mapping_tmd(ULONG Mode, ULONG* pTmd_adr, ULONG Ctp, ULONG Ccl);

/*
    builds the GTE view matrix (GsWSMATRIX) from a view point and a view
    reference point
 */
VOID Set_view(LONG* pVp, LONG* pVr);

/*
    rebuilds the light and colour matrices for all three lights of the
    current room cut, as seen from the point pV, and sets the ambient back
    colour. a point light's colour fades linearly with xz distance to zero
    at L (both in units of 16)
 */
VOID Set_light(VECTOR* pV);

/*
    writes one light's direction and colour into LIGHTMATRIX/COLORMATRIX
 */
VOID Set_Light_data(ULONG No, VECTOR* pLig, UCHAR* pRgb);

/*
    sets bit x of the flag array p; bits are numbered from the MSB of p[0]
 */
VOID Flg_on(ULONG* p, ULONG x);

/*
    clears bit x of the flag array p (numbered as for Flg_on)
 */
VOID Flg_off(ULONG* p, ULONG x);

/*
    returns bit x of the flag array p, in place: nonzero (the bit's mask,
    not 1) when set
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
    pre-multiplies pM by the rotation Add_dir, renormalises it, and writes
    the new matrix's x, y and z rotation angles to pDir[0..2]. pPos is only
    copied into a local matrix's translation, which affects no result
 */
VOID Rot_add_matrix(LONG* pPos, SHORT* pDir, MATRIX* pM, SVECTOR* Add_dir);

/*
    sets Fpos_x/Fpos_z to the point Atd[0].W * 0xB3 / 128 ahead of pEm's
    position, along Cdir_y
 */
VOID Set_front_pos(ENEMY_WORK* pEm);

/*
    sets SYS_SPAD_STACK, saves the stack pointer in pStack_bak and moves it
    to 0x1F8003FC in the scratchpad.
    SetSpadStack, ResetSpadStack, SetSpadStack2 and ResetSpadStack2 switch
    the stack pointer between the main stack and the scratchpad.  moving $sp
    itself can't be expressed in C, so each does it in inline asm, with no C
    locals and no calls: the epilogue never reloads sp from a frame built on
    the old stack
 */
VOID SetSpadStack(VOID);

/*
    clears SYS_SPAD_STACK and restores the stack pointer saved by
    SetSpadStack
 */
VOID ResetSpadStack(VOID);

/*
    temporary switch back while on the scratchpad stack: clears
    SYS_SPAD_STACK, saves the current stack pointer in G.Sp_bak and loads
    the one saved in pStack_bak
 */
VOID SetSpadStack2(VOID);

/*
    sets SYS_SPAD_STACK and restores the stack pointer saved by
    SetSpadStack2
 */
VOID ResetSpadStack2(VOID);

/*
    takes Size bytes at G.pFree, stores the address in *p and records the
    block in the current Mem_man slot, then advances pCmem_man to the next
    slot with a null address (without checking the end of the table).
    returns the new pCmem_man value, or 1 when the block would not end below
    TASK2_STACK_TOP. no caller found
 */
ULONG Get_work(VOID** p, ULONG Size);

/*
    frees the Mem_man slot holding address *p, clears *p and moves pCmem_man
    back if the slot is earlier; G.pFree is not moved back. returns 0, or 1
    when no slot matches (the search also reads one entry past the table).
    no caller found
 */
ULONG Free_work(VOID** p);

// SUB.C statics (no extern): Svec and Tmp_matrix (separate copies local to Rot_vector and to
// Rot_vector_super), Svec local to Set_front_pos, and pStack_bak (saved stack pointer;
// SetSpadStack stores sp there)

#endif // SUB_H
