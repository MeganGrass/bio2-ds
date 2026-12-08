/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\DIESPR.H
 */

#ifndef DIESPR_H
#define DIESPR_H

#include "DEF\TYPES.H"

struct tagDIESPR
{
    USHORT Rno;                  // state index into pDie_spr_tbl
    USHORT Ctr;                  // frame counter; meaning depends on state
    UCHAR Addpos;                // grid vy step per frame in Die_spr_move_main, 0x0F at init
    UCHAR Addctr;                // frames until Addpos steps down, 1 at init
    USHORT Ctr2;                 // blood frame counter; progress = 100 - Ctr2
    POLY_GT4 Pgt4[2][256];       // 16x16 quads for each display buffer
    SVECTOR Pos[17][17];         // grid vertices [column][row]; vy is 0x212 at init
    SHORT Dist[17][17];          // distance in the xz plane from point (240, 88) (SquareRoot0)
    USHORT Pad7352;              // alignment pad
    POLY_FT4 Blood[3][2][16][8]; // blood sprites [group][Cbuf][row][col]
    USHORT Move_start;           // Ctr value at which the grid starts moving: 0x16, or 0x34 with SYS_DIE_BLOOD
    USHORT Free;                 // cleared at init, set to 1 by Die_move_main and the fading blood; no reader found
};

extern DIESPR* pDiespr; // sprite work (DIESPR.C)

/*
    uploads the TIM at DIE_FILE_BUF to VRAM (texture page 0x15, CLUT row 0x1F),
    sets pDiespr to DIE_SPR_WORK, resets Rno and Ctr2, builds the grid via
    Die_spr_move_init, and builds the blood particles via Die_blood_move_init
    when SYS_ALT_DEATH_FX is clear
 */
VOID Die_spr_init(VOID);

/*
    per-frame dispatcher: installs the camera view matrix and GTE rotation/
    translation matrices, calls the current state handler through
    pDie_spr_tbl[pDiespr->Rno], then runs Die_blood_move_main while the
    death-blood flag is set
 */
VOID Die_spr_move(VOID);

/*
    builds the 17 x 17 Pos/Dist grid and the 16x16 POLY_GT4 primitives for
    both buffers, then resets Ctr, Addpos, Addctr, Free and sets Move_start
    from SYS_DIE_BLOOD
 */
VOID Die_spr_move_init(VOID);

/*
    builds the 3 x 2 x 16 x 8 POLY_FT4 blood particle primitives: texture
    page, CLUT, colour, and UV coordinates
 */
VOID Die_blood_move_init(VOID);

/*
    main grid state: does nothing until Ctr reaches Move_start. Then each
    frame adds Addpos (which steps down on the Addctr cycle) to every vertex
    vy, projects the 16x16 quads with the GTE, raises each vertex red value
    (more for a smaller Dist, capped at 250) in both buffers and adds the
    current buffer's quads to the OT. Once Ctr exceeds Move_start + 48 it
    resets Ctr and advances Rno to the hold state
 */
VOID Die_spr_move_main(VOID);

/*
    hold state: randomly adds 0 or 1 to some grid vz values, projects the
    16x16 quads of buffer Cbuf_id into the OT, and advances Rno when Ctr
    reaches 61
 */
VOID Die_spr_move_hold(VOID);

/*
    erase state: sets the grid vy values to an rsin() wave that grows with
    Ctr, darkens the red of the 16x16 quads of buffer Cbuf_id and draws them;
    Ctr above DIE_ERASE_LAST_FRAME advances Rno
 */
VOID Die_spr_move_erase(VOID);

/*
    end state: counts Ctr frames; at 181 it resets Ctr and Rno to 0
 */
VOID Die_spr_move_end(VOID);

/*
    per-frame blood update, progress = 100 - Ctr2; plays SOUND_CORE_DIE
    while progress is 100 and no SPU transfer is pending. With SYS_ALT_DEATH_FX
    clear, draws three blood layers (starting at Ctr2 1, 5 and 10) over the
    grid, brightening each at its start, rippling them after Ctr2 20 and
    fading them once progress is below 41; returns early, without counting,
    once progress is negative. Otherwise only counts Ctr2
 */
VOID Die_blood_move_main(VOID);

/*
    reads a DIEDxx.DIE file to DIE_FILE_BUF, chosen by the player Id; with
    SYS_DIE_BLOOD clear, a sub-player present and G.pEnemy[1] in Routine_0 3,
    selects DIED0E or DIED0F and sets Diedemo.Free2 to 1
 */
VOID Die_spr_load(VOID);

/*
    copies the Size byte death sound EDT/VAB header block from DIE_VH_SRC to
    ARMS_EDT_BUF, points pEdt_adr[4] and pVh_tbl[4] into it, reopens VAB slot 4
    from it (retrying until it opens) and starts the transfer of the sample data
    at DIE_VB_BUF
 */
VOID Die_snd_trans(ULONG Size);

#endif // DIESPR_H
