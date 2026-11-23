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

struct tagESPECT_BASE
{
    USHORT Be_flg;          // behaviour/state flags
    UCHAR Wk_no;            // work slot index
    SCHAR Padd0;            // alignment pad
    UCHAR Id;               // effect id
    UCHAR Id2;              // secondary effect id
    UCHAR Type;             // effect type
    UCHAR Mov_cnt;          // movement frame counter
    UCHAR Anm_time;         // animation timer
    UCHAR Anm_cnt;          // animation frame counter
    SHORT DirY;             // Y-axis direction/rotation
    SHORT Mov_x;            // per-frame X movement delta
    SHORT Mov_y;            // per-frame Y movement delta
    SHORT Mov_z;            // per-frame Z movement delta
    USHORT Tpage;           // texture page
    SHORT Hot_x;            // hotspot X offset
    SHORT Hot_y;            // hotspot Y offset
    SHORT Hot_z;            // hotspot Z offset
    USHORT Clut;            // CLUT id
    SHORT Pos_x;            // world X position
    SHORT Pos_y;            // world Y position
    SHORT Pos_z;            // world Z position
    USHORT Mag;             // sprite magnification/scale
    SHORT Old_x;            // previous-frame X position
    SHORT Old_y;            // previous-frame Y position
    SHORT Old_z;            // previous-frame Z position
    SHORT Padd1;            // alignment pad
    SHORT Cdir_x;           // camera-relative X direction
    SHORT Cdir_y;           // camera-relative Y direction
    SHORT Cdir_z;           // camera-relative Z direction
    SHORT Padd2;            // alignment pad
    SHORT m[3][3];          // rotation matrix
    SHORT Padd3;            // alignment pad
    LONG t[3];              // translation vector
    MATRIX* pMat;           // associated matrix
    SSEQUENCE* pAnmseq;     // animation sequence
    SPRITEGp* pSprg;        // sprite geometry
    MSEQUENCE* pMoveseq;    // movement sequence
};

struct tagDIEDEMO
{
    SHORT Addpos;           // camera height step per frame (Cam_step)
    USHORT Rno;             // state index, indexes Die_move_tbl
    SHORT Ctr;              // frame counter, meaning depends on state
    SHORT Free;             // fade position counter (Die_move_wait)
    RCUT Rcut;              // camera view position/target (View_p/View_r)
    LONG Radius;            // spiral radius
    SHORT Theta;            // spiral angle
    USHORT Prad;            // theta step per frame
    LONG P_radius;          // radius decrement per frame
    UCHAR Phase;            // three-frame phase counter (0, 1, 2, wraps); handlers test bit 0
    UCHAR S_trans_flg;      // death sound transfer started flag
    USHORT Daddpos;         // Addpos increment per frame
    SHORT Wait_ctr;         // signed countdown; Rno advances once it goes below 0 (Die_move_delay)
    CUTINFO* pCutinfo;      // active cutinfo row, set by Die_move_set_cut and Die_move_set_cut_usual
};

struct tagCUTINFO
{
    LONG Radius;            // initial spiral radius
    LONG P_radius;          // radius decrement per frame
    SHORT Addpos;           // initial camera height step (Cam_step)
    SHORT Prad;             // theta step (Cdir_ck != 0)
    SHORT P_theta;          // theta offset (Cdir_ck != 0)
    SHORT Mrad;             // theta step (Cdir_ck == 0)
    SHORT M_theta;          // theta offset (Cdir_ck == 0)
    SHORT P_viewp;          // view point height offset (Cam_ly)
    USHORT Wait_ctr;        // Die_move_pause frame count
    SHORT R_obj;            // look-at object: 0 player, 1 enemy, else none
    SHORT R_ptr;            // parts index of the look-at object
    SHORT Free;             // unused padding field
};

/*
    entry task, started by MONITOR.C; sets Diedemo.Rno = 0 and Diedemo.Ctr = 0,
    then loops Die_demo_move() and Task_sleep(1) forever
 */
VOID Die_demo(VOID);

/*
    per-frame dispatcher; calls the current state handler through Die_move_tbl[Diedemo.Rno]
 */
VOID Die_demo_move(VOID);

/*
    state 0; cut setup. Resets the camera work, picks Wait_ctr from Die_wait_tbl by enemy
    type when SYS_DIE_BLOOD is set, sets STAT_PL_BUSY and STAT_CAM_LOCK, starts the
    timer-expired XA and pad vibration or clears STAT_TIMER, then advances Rno
 */
VOID Die_move_fade_out(VOID);

/*
    state 1; counts Diedemo.Wait_ctr down by one and advances Diedemo.Rno once it goes negative
 */
VOID Die_move_delay(VOID);

/*
    state 2; ramps the fade while Diedemo.Free < 0x7FFF. Once the fade finishes, loads the
    death sprites, updates the enemy/room flags, and sets the camera cut
 */
VOID Die_move_wait(VOID);

/*
    sets up the camera cut info for the current enemy type
 */
VOID Die_move_set_cut(VOID);

/*
    sets up the default camera cut, used when there is no specific enemy type
 */
VOID Die_move_set_cut_usual(VOID);

/*
    marks enemies near the death point as visible and updates their Be_flg
 */
VOID Die_enemy_set(VOID);

/*
    sets up the lighting for the current cut
 */
VOID Die_light_set(VOID);

/*
    initialises G.Cccut's vcut data from the system flags
 */
VOID Die_vcut_set(VOID);

/*
    state 3; starts the death sound transfer once the CD read is idle, runs the spiral
    camera, and counts Diedemo.Ctr up to pCam_cutinfo->Wait_ctr before advancing to state 4
 */
VOID Die_move_pause(VOID);

/*
    state 4; per-frame light fade of the current cut while SYS_DIE_BLOOD is set, runs the
    sprite and spiral camera, and advances to state 5 at Ctr == 0xAA
 */
VOID Die_move_main(VOID);

/*
    state 5; runs the sprite and spiral camera, starts the screen fade-in at Ctr == 0x6E,
    advances to state 6 after Ctr > 0xA2, and darkens the current cut's first light entry
 */
VOID Die_move_out(VOID);

/*
    state 6; ends the death demo. Resets Diedemo.Rno, clears SYS_DIE_BLOOD, SYS_PSP_TRANS
    and SYS_IN_GAME, then calls Snd_sys_init2 and Task_exit
 */
VOID Die_move_end(VOID);

/*
    computes the spiral camera position for the current frame and installs the view matrix
 */
VOID Spiral_move(VOID);

#endif // DIEDEMO_H