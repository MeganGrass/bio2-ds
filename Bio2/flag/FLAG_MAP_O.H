/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_MAP_O.H
 */

#ifndef FLAG_MAP_O_H
#define FLAG_MAP_O_H

#define MAP_PAGE_1_0                0   // Map_o_flg and Map_i_flg bit = Map_no (St.Map_no, Map_info index); rooms 100-103, 118, 119, 11A, 11B
#define MAP_PAGE_1_1                1   // rooms 104-107
#define MAP_PAGE_2_0                2   // rooms 200-210, 116; Map_o_flg also set by 20B, 116, A16
#define MAP_PAGE_1_2                3   // rooms 108-110, 112-116, 21B; Map_o_flg also set by 20B, 116, A16
#define MAP_PAGE_1_3                4   // rooms 111, 112, 117; Map_o_flg also set by 112, 20B, A12
#define MAP_PAGE_2_1                5   // rooms 211-216, 219, 21A, 300, 301, 308; Map_o_flg also set by 213
#define MAP_PAGE_3_0                6   // rooms 302-307, 309-30D
#define MAP_PAGE_4_0                7   // rooms 400-403, 409, 40B; Map_o_flg also set by 401, 403, D01, D03; Map_i_flg bit is 8
#define MAP_PAGE_4_1                8   // rooms 400, 401, 403-405, 407, 408, 40A, 40C-40F, 410; Map_o_flg also set by 400 (Claire), 401, 403, D01, D03; Map_i_flg bit is 7
#define MAP_PAGE_5_0                9   // rooms 500-502, 508
#define MAP_PAGE_5_1                10  // rooms 503-505
#define MAP_PAGE_5_2                11  // rooms 503, 506, 507
#define MAP_PAGE_5_3                12  // rooms 505, 509; Map_o_flg set on entering 509, or 505 with COMMON_FLG_99 set and COMMON_FLG_190 clear
#define MAP_PAGE_6_0                13  // rooms 505, 600-604; Map_o_flg also set by 603, F03, 612 (scenario B)
#define MAP_PAGE_6_1                14  // room 603; Map_o_flg also set by 603, F03, 612 (scenario B)
#define MAP_PAGE_6_2                15  // room 605; Map_o_flg also set by 612 (scenario B only)
#define MAP_PAGE_6_3                16  // rooms 505, 601, 606-610, 60E; Map_o_flg also set by 60E, F0E, 612
#define MAP_PAGE_6_4                17  // rooms 612-617, 60E; Map_o_flg also set by 60E, F0E, 612
#define MAP_PAGE_7_0                18  // rooms 601, 700-704; Map_o_flg set on entering any Stage_no 6 room while COMMON_FLG_137 is clear
#define MAP_PAGE_7_1                19  // rooms 703, 704; Map_o_flg set on entering any Stage_no 6 room once COMMON_FLG_137 is set

#endif     // FLAG_MAP_O_H
