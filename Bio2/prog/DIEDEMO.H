/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\DIEDEMO.H
 */

#ifndef DIEDEMO_H
#define DIEDEMO_H

#include <LIBGPU.H>
#include <LIBGTE.H>
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "MD_SUB.H"

struct tagSPRITEGp
{
    UCHAR U;        // sprite texture U coordinate
    UCHAR V;        // sprite texture V coordinate
    SCHAR Ofsx;     // X offset from the hotspot
    SCHAR Ofsy;     // Y offset from the hotspot
};

// no code uses this struct
struct tagESPECT_BASE
{
    USHORT Be_flg;
    UCHAR Wk_no;
    SCHAR Padd0;
    UCHAR Id;
    UCHAR Id2;
    UCHAR Type;
    UCHAR Mov_cnt;
    UCHAR Anm_time;
    UCHAR Anm_cnt;
    SHORT DirY;
    SHORT Mov_x;
    SHORT Mov_y;
    SHORT Mov_z;
    USHORT Tpage;
    SHORT Hot_x;
    SHORT Hot_y;
    SHORT Hot_z;
    USHORT Clut;
    SHORT Pos_x;
    SHORT Pos_y;
    SHORT Pos_z;
    USHORT Mag;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Padd1;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    SHORT Padd2;
    SHORT m[3][3];
    SHORT Padd3;
    LONG t[3];
    MATRIX* pMat;
    SSEQUENCE* pAnmseq;
    SPRITEGp* pSprg;
    MSEQUENCE* pMoveseq;
};

struct tagDIEDEMO
{
    SHORT Addpos;           // camera height step per frame; fade ramp acceleration in Die_move_wait
    USHORT Rno;             // state index, indexes pDie_move_tbl
    SHORT Ctr;              // frame counter; fade ramp speed in Die_move_wait
    SHORT Free;             // fade level (Die_move_wait)
    RCUT Rcut;              // camera view position/target (View_p/View_r)
    LONG Radius;            // spiral radius
    SHORT Theta;            // spiral angle
    USHORT Prad;            // theta step per frame
    LONG P_radius;          // radius decrement per frame
    UCHAR Free2;            // three-frame phase counter (0, 1, 2, wraps); later bit 0 selects the sub-player
    UCHAR S_trans_flg;      // death sound transfer started flag
    USHORT Daddpos;         // Addpos increment per frame
    SHORT Wait_ctr;         // signed countdown; Rno advances once it goes below 0 (Die_move_delay)
    CUTINFO* pCutinfo;      // active cutinfo row, set by Die_move_set_cut and Die_move_set_cut_usual
};

struct tagCUTINFO
{
    LONG Radius;            // initial spiral radius
    LONG P_radius;          // radius decrement per frame
    SHORT Addpos;           // initial camera height step
    SHORT Prad;             // theta step (Cdir_ck != 0)
    SHORT P_theta;          // theta offset (Cdir_ck != 0)
    SHORT Mrad;             // theta step (Cdir_ck == 0)
    SHORT M_theta;          // theta offset (Cdir_ck == 0)
    SHORT P_viewp;          // view point y offset from the look-at part
    USHORT Wait_ctr;        // Die_move_pause frame count
    SHORT R_obj;            // look-at object: 0 player or sub-player (Free2 bit 0), 1 killing enemy
    SHORT R_ptr;            // parts index of the look-at object
    SHORT Free;             // nonzero in some table rows, not read
};

/*
    entry task, started by MONITOR.C; sets Diedemo.Rno = 0 and Diedemo.Ctr = 0,
    then loops Die_demo_move() and Task_sleep(1) forever
 */
VOID Die_demo(VOID);

/*
    per-frame dispatcher; calls the current state handler through pDie_move_tbl[Diedemo.Rno]
 */
VOID Die_demo_move(VOID);

/*
    state 0; resets the Diedemo counters, picks Wait_ctr from Die_wait_tbl by the
    killing enemy's Id (and Type) when SYS_DIE_BLOOD is set, sets stop bit
    0x02000000, STAT_PL_BUSY and STAT_CAM_LOCK, starts the timer-expired XA and pad
    vibration or clears STAT_TIMER. Goes to state 1 if SYS_ALT_DEATH_FX and
    SYS_DIE_BLOOD are both set, else to state 2
 */
VOID Die_move_fade_out(VOID);

/*
    state 1; counts Diedemo.Wait_ctr down by one and advances Diedemo.Rno once it goes negative
 */
VOID Die_move_delay(VOID);

/*
    state 2; ramps the fade while Diedemo.Free < 0x7FFF (held just below the end while
    the timer-expired XA voice plays), setting G.Stop_flg bits and calling
    Snd_bgm_ctr every third frame. On the next call after that, loads the death
    sprites, kills effects, sets model flags and the camera cut, starts a fade back
    and goes to state 3 (SYS_DIE_BLOOD set) or 4
 */
VOID Die_move_wait(VOID);

/*
    camera cut for SYS_DIE_BLOOD: picks the Cutinfo row for the killing enemy's Id,
    sets the spiral parameters and look-at point from it, then sets up the vcut,
    enemy flags, lights and camera
 */
VOID Die_move_set_cut(VOID);

/*
    camera cut when SYS_DIE_BLOOD is clear: fixed spiral parameters, starting
    around the player's first part, then sets up the vcut, enemy flags, lights and
    camera. pCutinfo is set to row 0, so Spiral_move follows the first part of
    the player, or of the sub-player when Free2 bit 0 is set
 */
VOID Die_move_set_cut_usual(VOID);

/*
    sets Be_flg bits 0x80000 / 8 on the active enemies from G.pEnemy[1] on. With
    SYS_TIMER_EXPIRED all of them and the player get 0x80000; otherwise enemies
    with any Type bit of 0xC400 get 0x80000, those within 7200 (XZ) of the dead
    player or sub-player get 8, the others 0x80000 unless Id is 41; then the object
    that G.Player.pEnemy_ptr (or G.pEnemy[1]->pEnemy_ptr) points at loses 0x80000
    and gains 8. In the sub-player case (Free2 bit 0) the player also gets 0x80000
    and G.pEnemy[1] loses it
 */
VOID Die_enemy_set(VOID);

/*
    rewrites the current cut's lights: light 2 offset from the camera look-at point,
    light 0 at the player's first part, light 1 black
 */
VOID Die_light_set(VOID);

/*
    fills the death-demo VCUT (+/-1 corner pairs with SYS_ALT_DEATH_FX, else zeros)
    and points G.Cccut at it
 */
VOID Die_vcut_set(VOID);

/*
    state 3; starts the death sound transfer once the CD read is idle, runs the spiral
    camera, and counts Diedemo.Ctr until it exceeds Diedemo.pCutinfo->Wait_ctr, then
    stops the camera steps and advances to state 4
 */
VOID Die_move_pause(VOID);

/*
    state 4; on its first frame waits for the CD, starts the death sound if
    SYS_DIE_BLOOD is set and it has not started, and inits the death sprites. Each
    frame moves the sprites and camera, sets pDiespr->Free to 1 and light 0 to
    grey 60; with SYS_DIE_BLOOD light 2 is pure red on frames 6-9, then on frames
    10-20 loses red and L while gaining green and blue. At Ctr == 0xAA restarts the
    camera steps (Addpos 10, Daddpos 2, Prad 0x10), clears Ctr and advances to
    state 5
 */
VOID Die_move_main(VOID);

/*
    state 5; runs the sprites and spiral camera, starts a screen fade (rate +0x200) at
    Ctr == 0x6E, advances to state 6 once Ctr > 0xA2, and each frame dims the current
    cut's light 0 (colour by 1, L by 100 while above 100)
 */
VOID Die_move_out(VOID);

/*
    state 6; ends the death demo. Resets Diedemo.Rno, clears SYS_DIE_BLOOD, SYS_PSP_TRANS
    and SYS_IN_GAME, then calls Snd_sys_init2 and Task_exit
 */
VOID Die_move_end(VOID);

/*
    steps the spiral camera (radius, height, angle), orbits the look-at part, eases the
    view reference point toward it and installs the view matrix
 */
VOID Spiral_move(VOID);

#endif // DIEDEMO_H