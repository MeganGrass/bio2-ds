/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_ZAPPING.H
 */

#ifndef FLAG_ZAPPING_H
#define FLAG_ZAPPING_H

// G.SaveData.Zapping_flg bit numbers for Flg_ck/Flg_on/Flg_off and script opcodes (0 = top bit of the first word); rooms named as RDT files (A-G: Extreme Battle sets).
// A scenario A clear copies both words into the next B game; a B clear carries only bits 19 and 20 into the next A game
// (ordinary clear save only; ENDING.C skips it for 4th Survivor and Extreme Battle saves). Also holds clear results and the Extreme Battle door bit

#define ZAPPING_EVENT_0             0   // room 214: ITEM_FLG_62 (S. Machine Gun) taken; the 214 locker then offers only the side pack (also in the next B game)
#define ZAPPING_EVENT_1             1   // room 214: side pack equipped (player Id 2 Leon, 3 Claire); the locker then offers only the gun; 208, 40C use side pack Ids
#define ZAPPING_EVENT_2             2   // room 60C, scenario A: first fingerprint verification accepted; 60C in scenario B then asks for the second
#define ZAPPING_EVENT_3             3   // left room 40A in scenario A with Enemy_flg2 bit 0 (enemy 0x23) on; 40A then omits alligator and gas cylinder; 410 (Leon) changes in B
#define ZAPPING_EVENT_4             4   // room 202, scenario A, with Enemy_flg bit 28 (enemy Id 0x4A) on; 202 in scenario B places five enemies 0x1F instead of 0x4A and 0x1E
#define ZAPPING_EVENT_5             5   // room 208 (Leon): player Id 8 chosen; even player Ids below 12 become 8, even enemy Ids 0x50-0x5A load the 0x58 files
#define ZAPPING_EVENT_6             6   // room 208 (Claire): player Id 9 chosen; odd player Ids below 12 become 9, odd enemy Ids 0x50-0x5A load the 0x59 files
#define ZAPPING_EVENT_7             7   // unused
#define ZAPPING_EVENT_8             8   // unused
#define ZAPPING_EVENT_9             9   // room 204: Cord (item 86) used on its shutter switch, closing the shutters; tested by 112, 204, 207, 20B, 20F, 211
#define ZAPPING_EVENT_10            10  // room 20F: Cord (item 86) used on its shutter switch, closing the shutters; tested by 112, 204, 205, 207, 20B, 20F, 211
#define ZAPPING_EVENT_11            11  // unused
#define ZAPPING_EVENT_12            12  // unused
#define ZAPPING_EVENT_13            13  // room 60A, scenario A: floor-hole ivy event ended; 60A in scenario B places three enemies 0x17 instead
#define ZAPPING_EVENT_14            14  // scenario A: gas sprinkler switched on (60A, 612); in B rooms 60E and 610 place enemy 0x39 instead of 0x2E
#define ZAPPING_EVENT_15            15  // room 208 (Leon): player Id 10 chosen; even player Ids below 12 become 10, even enemy Ids 0x50-0x5A load the 0x5A files; overrides bit 5
#define ZAPPING_EVENT_16            16  // room 40A script replaced its cuts 6 and 7 with 13 and 14; with STAT_SCENARIO_B also selects cuts of enemy 0x23 (EM23.C)
#define ZAPPING_EVENT_17            17  // room 103, scenario A (not easy) with no item taken; 103 then places the enemy 0x11 that drops the Special Key
#define ZAPPING_EVENT_18            18  // scenario A clear (not easy) with ITEM_FLG_156 clear; a B clear finding it set with ITEM_FLG_156 clear shows ending screen 3
#define ZAPPING_EVENT_19            19  // scenario B clear (not easy) with the best rank: ending screen 2 and the 4th Survivor save; carried into the next scenario A game
#define ZAPPING_EVENT_20            20  // later scenario B clear (not easy) with bit 19 set and Scenario_clr_cnt 2 or more: ending screen 4, To-fu save; carried over
#define ZAPPING_EVENT_21            21  // scenario B clear (not easy) that finds it clear: ending screen 8 before the Extreme Battle save; not carried over
#define ZAPPING_EVENT_22            22  // unused
#define ZAPPING_EVENT_23            23  // unused
#define ZAPPING_EVENT_24            24  // unused
#define ZAPPING_EVENT_25            25  // unused
#define ZAPPING_EVENT_26            26  // unused
#define ZAPPING_EVENT_27            27  // unused
#define ZAPPING_EVENT_28            28  // unused
#define ZAPPING_EVENT_29            29  // unused
#define ZAPPING_EVENT_30            30  // unused
#define ZAPPING_EVENT_31            31  // unused

#define ZAPPING_EVENT_32            32  // unused
#define ZAPPING_EVENT_33            33  // unused
#define ZAPPING_EVENT_34            34  // unused
#define ZAPPING_EVENT_35            35  // unused
#define ZAPPING_EVENT_36            36  // unused
#define ZAPPING_EVENT_37            37  // unused
#define ZAPPING_EVENT_38            38  // unused
#define ZAPPING_EVENT_39            39  // unused
#define ZAPPING_EVENT_40            40  // unused
#define ZAPPING_EVENT_41            41  // unused
#define ZAPPING_EVENT_42            42  // unused
#define ZAPPING_EVENT_43            43  // unused
#define ZAPPING_EVENT_44            44  // unused
#define ZAPPING_EVENT_45            45  // unused
#define ZAPPING_EVENT_46            46  // unused
#define ZAPPING_EVENT_47            47  // unused
#define ZAPPING_EVENT_48            48  // unused
#define ZAPPING_EVENT_49            49  // unused
#define ZAPPING_EVENT_50            50  // unused
#define ZAPPING_EVENT_51            51  // unused
#define ZAPPING_EVENT_52            52  // unused
#define ZAPPING_EVENT_53            53  // unused
#define ZAPPING_EVENT_54            54  // unused
#define ZAPPING_EVENT_55            55  // unused
#define ZAPPING_EVENT_56            56  // unused
#define ZAPPING_EVENT_57            57  // unused
#define ZAPPING_EVENT_58            58  // unused
#define ZAPPING_EVENT_59            59  // unused
#define ZAPPING_EVENT_60            60  // unused
#define ZAPPING_EVENT_61            61  // unused
#define ZAPPING_EVENT_62            62  // unused
#define ZAPPING_EVENT_63            63  // Extreme Battle: selects Door_main_ex at a door, which clears it; set when BombFlag is BOMB_FLG_ALL and by rooms D00, D02, F06

#endif     // FLAG_ZAPPING_H
