/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SUB.H
 */

#ifndef SUB_H
#define SUB_H

#include "TYPES.H"

#include "EM_SUB.H"

typedef struct MEMORY_MANAGE
{
    VOID* pAddress; // allocated block address, NULL when the slot is free
    ULONG Size;     // allocated block size in bytes
} MEMORY_MANAGE;

/*
    clears a VRAM rectangle to black

    x         left edge in VRAM pixels
    y         top edge in VRAM pixels
    w         width in VRAM pixels
    h         height in VRAM pixels
 */
VOID Vram_clr(USHORT x, USHORT y, USHORT w, USHORT h);

/*
    copies bytes forward; at least one byte is copied

    p         destination
    q         source
    r         byte count
 */
VOID Memcpy(VOID* p, VOID* q, LONG r);

/*
    zeroes 32-bit words; at least one word is zeroed

    p         start address, word aligned
    r         word count
 */
VOID Memclr(VOID* p, LONG r);

/*
    loads a TIM into VRAM: the image at texture page G.Ctpage and its CLUT, if any, at row
    0x1E0 + G.Cclut. Advances G.Ctpage by the 64-wide pages covered and G.Cclut by the CLUT
    rows

    pTim_Adr  TIM data
 */
VOID Mapping_tim(ULONG* pTim_Adr);

/*
    maps the TMD's pointers, then adds Ctp to the texture page field and Ccl to the CLUT row
    field of every polygon's texture record (3 words per polygon in even objects, 4 in odd)

    Mode      0 = also copy all the records to the block ending at TMD_TEX_END and repoint
              the objects at the copy
    pTmd_adr  TMD data
    Ctp       texture page number to add
    Ccl       CLUT row to add
    returns   the TMD id word
 */
ULONG Mapping_tmd(ULONG Mode, ULONG* pTmd_adr, ULONG Ctp, ULONG Ccl);

/*
    builds the GTE view matrix (GsWSMATRIX) from a view point and a view reference point

    pVp       view point {x, y, z}
    pVr       view reference point {x, y, z}
 */
VOID Set_view(LONG* pVp, LONG* pVr);

/*
    rebuilds the light and colour matrices for all three lights of the current room cut, as
    seen from a point, and sets the ambient back colour. A point light's colour fades linearly
    with the xz distance to zero at L (both in units of 16)

    pV        point the lights are seen from, in world coordinates
 */
VOID Set_light(VECTOR* pV);

/*
    writes one light's direction and colour into LIGHTMATRIX and COLORMATRIX

    No        light number, 0..2
    pLig      light direction, normalised here
    pRgb      light colour, 3 bytes (R, G, B)
 */
VOID Set_Light_data(ULONG No, VECTOR* pLig, UCHAR* pRgb);

/*
    sets a bit of a flag array; bits are numbered from the MSB of p[0]

    p         flag array
    x         bit number
 */
VOID Flg_on(ULONG* p, ULONG x);

/*
    clears a bit of a flag array (numbered as for Flg_on)

    p         flag array
    x         bit number
 */
VOID Flg_off(ULONG* p, ULONG x);

/*
    tests a bit of a flag array (numbered as for Flg_on)

    p         flag array
    x         bit number
    returns   the bit's mask in place (not 1) when set, else 0
 */
ULONG Flg_ck(ULONG* p, ULONG x);

/*
    rotates a vector around the y axis

    dir       angle, 4096 = full turn
    p         vector to rotate
    q         result
 */
#if defined(SUB_TU_ALT_DECL)
INT Rot_vector(INT dir, SVECTOR* p, SVECTOR* q);
#else
VOID Rot_vector(SHORT dir, SVECTOR* p, SVECTOR* q);
#endif

/*
    rotates a vector around the y axis, then applies a parent matrix

    dir       angle, 4096 = full turn
    pM        parent matrix
    p         vector to rotate
    q         result
 */
VOID Rot_vector_super(SHORT dir, MATRIX* pM, SVECTOR* p, SVECTOR* q);

/*
    pre-multiplies a matrix by a rotation, renormalises it and writes its x, y and z
    rotation angles to pDir

    pPos      only copied into a local matrix's translation, no effect on the result
    pDir      receives the three rotation angles
    pM        matrix, updated in place
    Add_dir   rotation to pre-multiply with
 */
VOID Rot_add_matrix(LONG* pPos, SHORT* pDir, MATRIX* pM, SVECTOR* Add_dir);

/*
    sets Fpos_x and Fpos_z to the point Atd[0].W * 0xB3 / 128 ahead of the enemy's position,
    along Cdir_y

    pEm       enemy work
 */
VOID Set_front_pos(ENEMY_WORK* pEm);

/*
    moves the stack pointer to SPAD_STACK_TOP in the scratchpad, saving it in pStack_bak,
    and sets SYS_SPAD_STACK. SetSpadStack, ResetSpadStack, SetSpadStack2 and ResetSpadStack2
    change $sp in inline asm, with no C locals and no calls, so the epilogue never reloads sp
    from a frame built on the old stack
 */
VOID SetSpadStack(VOID);

/*
    clears SYS_SPAD_STACK and restores the stack pointer saved by SetSpadStack
 */
VOID ResetSpadStack(VOID);

/*
    switches back to the main stack while on the scratchpad stack: clears SYS_SPAD_STACK,
    saves the current stack pointer in G.Sp_bak and loads the one saved in pStack_bak
 */
VOID SetSpadStack2(VOID);

/*
    sets SYS_SPAD_STACK and restores the stack pointer saved by SetSpadStack2
 */
VOID ResetSpadStack2(VOID);

/*
    takes a block at G.pFree, stores its address in *p and records it in the current Mem_man
    slot, then advances pCmem_man to the next slot with a null address (the end of the table
    is not checked). Not called anywhere

    p         receives the block address
    Size      block size in bytes
    returns   the new pCmem_man value, or 1 when the block would not end below
              TASK2_STACK_TOP
 */
ULONG Get_work(VOID** p, ULONG Size);

/*
    frees the Mem_man slot holding address *p, clears *p and moves pCmem_man back if the slot
    is earlier; G.pFree is not moved back. The search also reads one entry past the table.
    Not called anywhere

    p         address of the block pointer to free
    returns   0, or 1 when no slot matches
 */
ULONG Free_work(VOID** p);

#endif      // SUB_H
