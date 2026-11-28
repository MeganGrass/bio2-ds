/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM3F.H
 */
#ifndef EM3F_H
#define EM3F_H

#include "DEF\TYPES.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "CONFIG.H"
#include "ROOM.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "SCA.H"
#include "OMA.H"
#include "JOINT.H"

#ifdef OVL_3E
#define EM_MAIN    Em23f
#else
#define EM_MAIN    Em13f
#endif

// functions of EM3F.C

/*
    unless STOP_ENEMY_MOVE is set: runs the Routine_0 handler, then goes to
    Em3f_pose_reset (routine word 3) when Sce_free0 is 1, clearing it
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    first-frame setup: goes to Routine_0 2, applies motion 0, sets Neck_no to
    0, disables the collision boxes (nOba 0) and shadow, and sets Be_flg bits
    0xA and EM_TYPE_INIT_DONE
 */
static VOID Em3f_init(ENEMY_WORK* pEm);

/*
    plays motion 0 while moving the y of parts 1, 2, 4, 6, 8 and 10 by fixed
    steps in set frame ranges; goes to Routine_0 2 when it ends
 */
static VOID Em3f_main(ENEMY_WORK* pEm);

/*
    empty; the Routine_0 2 idle state
 */
static VOID Em3f_wait(ENEMY_WORK* pEm);

/*
    sets the y of parts 1, 2, 4, 6, 8 and 10 to fixed values, plays motion 0
    from frame 0x3B until it ends, then goes to Routine_0 2
 */
static VOID Em3f_pose_reset(ENEMY_WORK* pEm);

#endif    // EM3F_H
