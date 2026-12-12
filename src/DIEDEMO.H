/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\DIEDEMO.H
 */

#ifndef DIEDEMO_H
#define DIEDEMO_H

#include "TYPES.H"

#include "MD_SUB.H"
#include "ROOM.H"

typedef struct CUTINFO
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
} CUTINFO;

typedef struct DIEDEMO
{
    SHORT Addpos;           // camera height step per frame; fade ramp acceleration in Die_move_wait
    USHORT Rno;             // state index into pDie_move_tbl
    SHORT Ctr;              // frame counter; fade ramp speed in Die_move_wait
    SHORT Free;             // fade level in Die_move_wait
    RCUT Rcut;              // camera view position and target (View_p, View_r)
    LONG Radius;            // spiral radius
    SHORT Theta;            // spiral angle
    USHORT Prad;            // theta step per frame
    LONG P_radius;          // radius decrement per frame
    UCHAR Free2;            // three-frame phase counter (0-2) in Die_move_wait; later bit 0 selects the sub-player
    UCHAR S_trans_flg;      // death sound transfer started
    USHORT Daddpos;         // Addpos increment per frame
    SHORT Wait_ctr;         // countdown; Rno advances once it goes below 0 (Die_move_delay)
    CUTINFO* pCutinfo;      // active Cutinfo row, set by Die_move_set_cut and Die_move_set_cut_usual
} DIEDEMO;

extern DIEDEMO Diedemo;

/*
    overlay task entry: set Diedemo.Rno and Diedemo.Ctr to 0, then run
    Die_demo_move every frame forever
 */
VOID Die_demo(VOID);

/*
    per-frame dispatcher: run the state handler pDie_move_tbl[Diedemo.Rno]
 */
VOID Die_demo_move(VOID);

/*
    state 0: reset the Diedemo counters; with SYS_DIE_BLOOD pick Wait_ctr from
    Die_wait_tbl by the killing enemy's Id (and Type). Set STOP_SCE,
    STAT_PL_BUSY and STAT_CAM_LOCK; with SYS_TIMER_EXPIRED start the XA voice and
    pad vibration, otherwise clear STAT_TIMER. Go to state 1 if SYS_JAPAN_VER
    and SYS_DIE_BLOOD are both set, else to state 2
 */
VOID Die_move_fade_out(VOID);

/*
    state 1: count Diedemo.Wait_ctr down and advance Diedemo.Rno once it goes
    negative
 */
VOID Die_move_delay(VOID);

/*
    state 2: ramp the white fade up while Diedemo.Free < 0x7FFF (held at 0x7FFE
    while the XA voice of SYS_TIMER_EXPIRED plays), setting G.Stop_flg bits and
    stopping the BGM every third frame. When the fade is done: load the death
    sprites, kill effects, hide the room objects, set the camera cut, start a fade
    back and go to state 3 (SYS_DIE_BLOOD) or 4
 */
VOID Die_move_wait(VOID);

/*
    camera cut for SYS_DIE_BLOOD: pick the Cutinfo row of the killing enemy,
    take the spiral parameters and look-at point from it, then call
    Die_vcut_set, Die_enemy_set, Die_light_set and Spiral_move
 */
VOID Die_move_set_cut(VOID);

/*
    camera cut without SYS_DIE_BLOOD: fixed spiral parameters around the
    player's first part, then Die_vcut_set, Die_enemy_set, Die_light_set and
    Spiral_move. pCutinfo is Cutinfo row 0, so Spiral_move follows the first
    part of the player, or of the sub-player when Free2 bit 0 is set
 */
VOID Die_move_set_cut_usual(VOID);

/*
    set DISP_OFF or SC_AT on the enabled enemies from G.pEnemy[1] on. With
    SYS_TIMER_EXPIRED all of them and the player get DISP_OFF. Otherwise
    enemies with EM_TYPE_STOP_FLG, EM_TYPE_SCE_FLG or EM_TYPE_AUTO_FLG in Type
    get DISP_OFF; those within 7200 (XZ) of the dead player or sub-player get
    SC_AT; the others get DISP_OFF unless Id is EMD_29. Then the object that
    G.Player.pEnemy_ptr (or G.pEnemy[1]->pEnemy_ptr) points at loses DISP_OFF
    and gains bit 3 (SC_AT). With Free2 bit 0 set the player also gets
    DISP_OFF and G.pEnemy[1] loses it
 */
VOID Die_enemy_set(VOID);

/*
    rewrite the current cut's lights: light 2 offset from the camera look-at
    point, light 0 at the player's first part, light 1 black
 */
VOID Die_light_set(VOID);

/*
    fill the death-demo VCUT (+/-1 corner pairs with SYS_JAPAN_VER, else zeros)
    and point G.Cccut at it
 */
VOID Die_vcut_set(VOID);

/*
    state 3: start the death sound transfer once the CD read is idle, run the
    spiral camera and count Diedemo.Ctr; once it exceeds pCutinfo->Wait_ctr stop
    the camera steps and advance to state 4
 */
VOID Die_move_pause(VOID);

/*
    state 4: on the first frame wait for the CD, start the death sound if
    SYS_DIE_BLOOD is set and it has not started, and init the death sprites.
    Each frame move the sprites and camera and set light 0 to grey 60; with
    SYS_DIE_BLOOD light 2 is pure red on Ctr 6-9, then on Ctr 10-20 loses
    red and intensity while gaining green and blue. At Ctr == 0xAA restart the
    camera steps (Addpos 10, Daddpos 2, Prad 0x10), clear Ctr and advance to
    state 5
 */
VOID Die_move_main(VOID);

/*
    state 5: run the sprites and spiral camera, start a screen fade (rate 512)
    at Ctr == 0x6E, advance to state 6 once Ctr > 0xA2, and each frame dim the
    current cut's light 0 (colour by 1, intensity by 100 while above 100)
 */
VOID Die_move_out(VOID);

/*
    state 6: end the death demo; reset Diedemo.Rno, clear SYS_DIE_BLOOD,
    SYS_PSP_OFF and SYS_IN_GAME, call Snd_sys_init2 and end the task
 */
VOID Die_move_end(VOID);

/*
    step the spiral camera (radius, height, angle), orbit the look-at part,
    ease the view reference point toward it and install the view matrix
 */
VOID Spiral_move(VOID);

#endif      // DIEDEMO_H
