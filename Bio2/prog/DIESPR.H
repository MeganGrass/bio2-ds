/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\DIESPR.H
 */

#ifndef DIESPR_H
#define DIESPR_H

#include "DEF\TYPES.H"

struct tagDIESPR
{
    USHORT Rno;                  // state index into Die_spr_tbl
    USHORT Free2;                // frame counter; meaning depends on state
    UCHAR Free4;                 // 0x0F at init
    UCHAR Free5;                 // 1 at init
    USHORT Ctr;                  // frame counter; progress = 100 - Ctr
    POLY_GT4 Pgt4[2][256];       // 16x16 quads per group
    SVECTOR Pos[17][17];         // grid vertices: vx, vy (=0x212), vz
    SHORT Dist[17][17];          // distance from grid origin (SquareRoot0)
    USHORT Pad7352;              // alignment pad
    POLY_FT4 Blood[3][2][16][8]; // blood sprites [group][Cbuf][row][col]
    USHORT Move_start;           // frame count for erase: 0x16 or 0x34
    USHORT Blood_flg;            // set when the blood sprite fades out
};


/*
    maps the TIM into Bg_img_buf, sets pDiespr to Die_spr_work, resets Rno
    and Ctr, builds the main grid via Die_spr_move_init, and builds the
    blood particles via Die_blood_move_init when the death-blood flag is clear
 */
VOID Die_spr_init(VOID);

/*
    per-frame dispatcher: installs the camera view matrix and GTE rotation/
    translation matrices, calls the current state handler through
    Die_spr_tbl[pDiespr->Rno], then runs Die_blood_move_main while the
    death-blood flag is set
 */
VOID Die_spr_move(VOID);

/*
    builds the 2 x 17 x 17 Pos/Dist grid and the 16x16 POLY_GT4 primitives
    for both buffers, then resets Free2, Free4, Free5, Blood_flg and sets
    Move_start from the death-blood flag
 */
VOID Die_spr_move_init(VOID);

/*
    builds the 3 x 2 x 16 x 8 POLY_FT4 blood particle primitives: texture
    page, CLUT, colour, and UV coordinates
 */
VOID Die_blood_move_init(VOID);

/*
    main grid state: vertices fall by Free4, which steps down on the Free5
    cycle; each 16x16 quad is projected with the GTE and its vertex colours
    brighten with distance, then it is added to the OT. Free2 counts frames
    from the Die_spr_move_init start; after Move_start + 48 frames it resets
    Free2 and advances Rno to the hold state
 */
VOID Die_spr_move_main(VOID);

/*
    hold state: wobbles the grid vz values, projects the 16x16 quads of
    buffer Cbuf_id into the OT, then counts Free2 frames and advances Rno
    after 61
 */
VOID Die_spr_move_hold(VOID);

/*
    erase state: rebuilds the grid heights with rsin(), darkens and
    projects the 16x16 quads of buffer Cbuf_id; Free2 above
    DIE_ERASE_LAST_FRAME advances Rno
 */
VOID Die_spr_move_erase(VOID);

/*
    end state: counts Free2 frames; at 181 it resets Free2 and Rno to 0
 */
VOID Die_spr_move_end(VOID);

/*
    per-frame blood particle update: projects the blood quads via the GTE
    and fades them by Ctr, then adds them to the OT. Progress percent is
    100 - Ctr
 */
VOID Die_blood_move_main(VOID);

/*
    loads the death sprite file from the CD, chosen by the player/enemy type
 */
VOID Die_spr_load(VOID);

/*
    copies the VAB header and opens the sound bank for death sounds
 */
VOID Die_snd_trans(ULONG Size);

#endif // DIESPR_H
