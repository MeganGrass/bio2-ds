/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ROOT_CK.H
 */

#ifndef ROOT_CK_H
#define ROOT_CK_H

#include "DEF\TYPES.H"

/*
    tests a route to Dest_area; returns 1 when the route reached the
    target area, or 2 while still routing toward it
*/
UCHAR Root_ck(ENEMY_WORK* pEm, VECTOR* Dest, UCHAR Dest_area, UCHAR Mode);

/*
    picks a random area from the current room's area block table
*/
UCHAR Rnd_area(VOID);

/*
    tests a target point against the current room's area blocks
*/
UCHAR Guide_check(SHORT target_x, SHORT target_z);

/*
    route helper that finds the shortest neighbour-area path from the
    main body area to the target area
*/
VOID kara_rootck2(UCHAR hontai_area, UCHAR target_area, SHORT target_x, SHORT target_z);

#endif      // ROOT_CK_H
