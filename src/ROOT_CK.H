/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ROOT_CK.H
 */

#ifndef ROOT_CK_H
#define ROOT_CK_H

#include "TYPES.H"

#include "EM_SUB.H"

/*
    writes the point pEm steers for to Dest_x and Dest_z. Root_ck_cnt counts down 6..0; while its bit 7
    is clear, STATUS_FLG_ROOT_CK is set or cleared by whether the line to the player's neck is clear

    pEm         enemy to route
    Dest        goal point, x/z
    Dest_area   goal area, used when Mode is nonzero
    Mode        0 = go to Dest; nonzero = go to the centre of area Dest_area
    returns     1 point written; 0 with Mode 0 and a point outside every area (no return statement);
                2 Dest copied (EM_TYPE_ROOTCK_OFF) or no new point (EM_TYPE_SCE_FLG, Root_ck_cnt bit 7,
                G.pEm->Root_ck_cnt nonzero)
 */
#if defined(ROOT_CK_TU_UCHAR_ALT_DECL)
UCHAR Root_ck(ENEMY_WORK* pEm, VECTOR* Dest, UCHAR Dest_area, INT Mode);
#elif defined(ROOT_CK_TU_ALT_DECL)
INT Root_ck(ENEMY_WORK* pEm, VOID* Dest, UCHAR Dest_area, UCHAR Mode);
#else
UCHAR Root_ck(ENEMY_WORK* pEm, VECTOR* Dest, UCHAR Dest_area, UCHAR Mode);
#endif

/*
    picks a random area of the current room

    returns   area number, 0xFF when the room has no areas
 */
#ifdef ROOT_CK_TU_ALT_DECL
INT Rnd_area(VOID);
#else
UCHAR Rnd_area(VOID);
#endif

/*
    finds the area of the current room that contains a point; the upper x and
    z edges of an area are outside it. the room must have at least one area

    target_x   point x
    target_z   point z
    returns    area number (the highest if several contain the point), 0xFF if none
 */
#if defined(ROOT_CK_TU_UCHAR_ALT_DECL)
UCHAR Guide_check(INT target_x, INT target_z);
#elif defined(ROOT_CK_TU_ALT_DECL)
INT Guide_check(INT target_x, INT target_z);
#else
UCHAR Guide_check(SHORT target_x, SHORT target_z);
#endif

/*
    routes G.pEm from hontai_area to target_area: takes the shortest neighbour-area path (scored by x plus z
    distance via the shared-edge midpoints, the last two legs as 1/8 of the straight line) and writes its first
    waypoint to Dest_x and Dest_z: the first shared edge's midpoint, moved 800 toward the enemy's side when
    approached at a shallow angle, or the next point when the line to it passes between the edge ends (inset
    by 800). a new best path overwrites the search's current area; with no path the point is uninitialised

    hontai_area   area G.pEm stands in
    target_area   goal area
    target_x      goal x
    target_z      goal z
 */
VOID kara_rootck2(UCHAR hontai_area, UCHAR target_area, SHORT target_x, SHORT target_z);

#endif      // ROOT_CK_H
