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

#include "DEF\TYPES.H"

/*
    sets pEm->Dest_x/Dest_z, the point pEm steers for. the goal is Dest's x/z,
    or the centre of area Dest_area when Mode is nonzero. each call counts
    Root_ck_cnt down, cycling through 6..0; while its bit 7 is clear, the call
    also sets STATUS_FLG_ROOT_CK if the line between pEm's and the player's
    neck parts is clear, and clears the bit if not. the cases, in order:
    - EM_TYPE_ROOTCK_OFF: copies Dest's x/z (whatever Mode is); returns 2
    - EM_TYPE_SCE_FLG, or Root_ck_cnt bit 7: writes no point; returns 2
    - Mode is 0 and pEm or Dest is outside every area: writes no point; there
      is no return statement on this path, and the value that comes back is 0
    - pEm is in the goal's area: writes the goal; returns 1
    - G.pEm->Root_ck_cnt is not 0: keeps the old point; returns 2
    - otherwise: kara_rootck2 writes a waypoint; returns 1
    the last two cases rely on pEm being G.pEm
*/
#if defined(ROOT_CK_TU_UCHAR_ALT_DECL)
UCHAR Root_ck(ENEMY_WORK* pEm, VECTOR* Dest, UCHAR Dest_area, INT Mode);
#elif defined(ROOT_CK_TU_ALT_DECL)
INT Root_ck(ENEMY_WORK* pEm, VOID* Dest, UCHAR Dest_area, UCHAR Mode);
#else
UCHAR Root_ck(ENEMY_WORK* pEm, VECTOR* Dest, UCHAR Dest_area, UCHAR Mode);
#endif

/*
    picks a random area number of the current room; returns 0xFF when the room
    has no areas
*/
#ifdef ROOT_CK_TU_ALT_DECL
INT Rnd_area(VOID);
#else
UCHAR Rnd_area(VOID);
#endif

/*
    returns the number of the current room's area that contains the point (the
    highest number if several do), or 0xFF if none does. an area's upper x and
    z edges are outside it. the room must have at least one area
*/
#if defined(ROOT_CK_TU_UCHAR_ALT_DECL)
UCHAR Guide_check(INT target_x, INT target_z);
#elif defined(ROOT_CK_TU_ALT_DECL)
INT Guide_check(INT target_x, INT target_z);
#else
UCHAR Guide_check(SHORT target_x, SHORT target_z);
#endif

/*
    searches the neighbour-area paths from hontai_area (G.pEm's area) to
    target_area and keeps the one with the lowest length score: x plus z
    distances from the enemy through the edge points up to the next-to-last,
    then 1/8 of the straight-line distances from there to the last edge point
    and on to (target_x, target_z). writes G.pEm->Dest_x/Dest_z: the midpoint of
    the path's first shared edge, moved 800 off the edge toward the enemy's side
    when the enemy would approach it at a shallow angle; or the following point
    (the next edge's midpoint, else the target) when the straight line through
    the enemy and that point passes between the ends of the first edge, each end
    inset by 800. recording a new best path also overwrites the current search
    area with that path's first area, so a further descent from the same depth
    measures its edge from the wrong area. if no path reaches target_area, the
    point written comes from uninitialised locals
*/
VOID kara_rootck2(UCHAR hontai_area, UCHAR target_area, SHORT target_x, SHORT target_z);

#endif      // ROOT_CK_H
