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

#include "TYPES.H"

#define OT_DIE_SPR                  5       // Ot0 layer of the die demo polygons
#define OT_BLOOD                    6       // Ot0 layer of the die demo blood

typedef struct DIESPR
{
    USHORT Rno;                  // state index into pDie_spr_tbl
    USHORT Ctr;                  // frame counter of the current state
    UCHAR Addpos;                // grid vy step per frame in Die_spr_move_main, 0x0F at init
    UCHAR Addctr;                // frames until Addpos steps down, 1 at init
    USHORT Ctr2;                 // blood frame counter; progress = 100 - Ctr2
    POLY_GT4 Pgt4[2][256];       // 16x16 grid quads per display buffer
    SVECTOR Pos[17][17];         // grid vertices [column][row]; vy is 0x212 at init
    SHORT Dist[17][17];          // xz distance of each vertex from point (240, 88)
    USHORT Pad7352;              // alignment pad
    POLY_FT4 Blood[3][2][16][8]; // blood sprites [group][Cbuf][row][col]
    USHORT Move_start;           // Ctr at which the grid starts moving: 0x16, or 0x34 with SYS_DIE_BLOOD
    USHORT Free;                 // cleared at init, set to 1 by Die_blood_move_main and Diedemo; never read
} DIESPR;

extern DIESPR* pDiespr;

/*
    uploads the TIM at DIE_FILE_BUF to VRAM (texture page 21, CLUT row 31) and
    builds the grid, plus the blood quads unless SYS_JAPAN_VER is set;
    sets pDiespr to DIE_SPR_WORK
 */
VOID Die_spr_init(VOID);

/*
    per-frame update: sets the camera and GTE matrices, runs the state handler
    pDie_spr_tbl[Rno], then Die_blood_move_main while SYS_DIE_BLOOD is set
 */
VOID Die_spr_move(VOID);

/*
    builds the 17 x 17 Pos/Dist grid and the GT4 quads of both buffers; resets
    Ctr, Addpos, Addctr and Free and sets Move_start
 */
VOID Die_spr_move_init(VOID);

/*
    builds the 3 x 2 x 16 x 8 FT4 blood quads: texture page, CLUT, colour, UVs
 */
VOID Die_blood_move_init(VOID);

/*
    state 0, grid drop: idle until Ctr reaches Move_start. Then each frame
    lowers the vertices by Addpos (stepping down to 0), projects the quads,
    raises their red (more near the centre, capped at 250) in both buffers and
    draws the current buffer. At Ctr > Move_start + 48 resets Ctr and advances Rno
 */
VOID Die_spr_move_main(VOID);

/*
    state 1, hold: randomly raises some vertex vz by 0 or 1, projects and draws
    the quads of the current buffer. At Ctr 61 resets Ctr and advances Rno
 */
VOID Die_spr_move_hold(VOID);

/*
    state 2, erase: sets the vertex vy to an rsin() wave that grows with Ctr,
    darkens the quads' red and draws them. Above DIE_ERASE_LAST_FRAME resets Ctr
    and advances Rno
 */
VOID Die_spr_move_erase(VOID);

/*
    state 3, end: at Ctr 181 resets Ctr and Rno to 0
 */
VOID Die_spr_move_end(VOID);

/*
    per-frame blood update, progress = 100 - Ctr2. Plays SOUND_CORE_DIE at
    progress 100 once no SPU transfer is pending. Without SYS_JAPAN_VER draws
    three blood layers over the grid (starting at Ctr2 1, 5 and 10), rippling
    them after Ctr2 20 and fading them below progress 41; returns without
    counting once progress is negative. With it only counts Ctr2
 */
VOID Die_blood_move_main(VOID);

/*
    reads the DIEDxx.DIE file for the player Id to DIE_FILE_BUF. With
    SYS_DIE_BLOOD clear, a sub-player and G.pEnemy[1] in PL_R0_DIE it reads
    DIED0E or DIED0F instead and sets Diedemo.Free2
 */
VOID Die_spr_load(VOID);

/*
    installs the death sound bank in slot SE_BANK_CORE: copies the EDT/VAB
    header block from DIE_VH_SRC to ARMS_EDT_BUF, reopens the VAB from it
    (retrying until it opens) and starts the transfer of DIE_VB_BUF

    Size    bytes of the header block, 0xC68 in both callers
 */
VOID Die_snd_trans(ULONG Size);

#endif      // DIESPR_H
