/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_MAP.H
 */

#ifndef FLAG_MAP_H
#define FLAG_MAP_H

#include "ROOM\ROOM.H"

#define MAP_FLG_STG1                0                               // Map_flg: first bit of each stage (Stage_room_to_mapno adds the room); room 100
#define MAP_FLG_STG2                (MAP_FLG_STG1 + ROOM_11D + 1)   // bit of room 200 (Stage_no 1)
#define MAP_FLG_STG3                (MAP_FLG_STG2 + ROOM_21B + 1)   // bit of room 300 (Stage_no 2)
#define MAP_FLG_STG4                (MAP_FLG_STG3 + ROOM_30D + 1)   // bit of room 400 (Stage_no 3)
#define MAP_FLG_STG5                (MAP_FLG_STG4 + ROOM_410 + 1)   // bit of room 500 (Stage_no 4)
#define MAP_FLG_STG6                (MAP_FLG_STG5 + ROOM_509 + 1)   // bit of room 600 (Stage_no 5)
#define MAP_FLG_STG7                (MAP_FLG_STG6 + ROOM_617 + 1)   // bit of room 700 (Stage_no 6)

#define MAP_FLG_100                 (MAP_FLG_STG1 + ROOM_100)   // Map_flg: bit set when the room is visited; map page 0
#define MAP_FLG_101                 (MAP_FLG_STG1 + ROOM_101)   // map page 0
#define MAP_FLG_102                 (MAP_FLG_STG1 + ROOM_102)   // map page 0
#define MAP_FLG_103                 (MAP_FLG_STG1 + ROOM_103)   // map page 0
#define MAP_FLG_104                 (MAP_FLG_STG1 + ROOM_104)   // map page 1
#define MAP_FLG_105                 (MAP_FLG_STG1 + ROOM_105)   // map page 1
#define MAP_FLG_106                 (MAP_FLG_STG1 + ROOM_106)   // map page 1
#define MAP_FLG_107                 (MAP_FLG_STG1 + ROOM_107)   // map page 1
#define MAP_FLG_108                 (MAP_FLG_STG1 + ROOM_108)   // map page 3
#define MAP_FLG_109                 (MAP_FLG_STG1 + ROOM_109)   // map page 3
#define MAP_FLG_10A                 (MAP_FLG_STG1 + ROOM_10A)   // map page 3
#define MAP_FLG_10B                 (MAP_FLG_STG1 + ROOM_10B)   // map page 3
#define MAP_FLG_10C                 (MAP_FLG_STG1 + ROOM_10C)   // map page 3
#define MAP_FLG_10D                 (MAP_FLG_STG1 + ROOM_10D)   // map page 3
#define MAP_FLG_10E                 (MAP_FLG_STG1 + ROOM_10E)   // map page 3
#define MAP_FLG_10F                 (MAP_FLG_STG1 + ROOM_10F)   // map page 3
#define MAP_FLG_110                 (MAP_FLG_STG1 + ROOM_110)   // map page 3
#define MAP_FLG_111                 (MAP_FLG_STG1 + ROOM_111)   // map page 4
#define MAP_FLG_112                 (MAP_FLG_STG1 + ROOM_112)   // map page 3
#define MAP_FLG_113                 (MAP_FLG_STG1 + ROOM_113)   // map page 3
#define MAP_FLG_114                 (MAP_FLG_STG1 + ROOM_114)   // map page 3
#define MAP_FLG_115                 (MAP_FLG_STG1 + ROOM_115)   // map page 3
#define MAP_FLG_116                 (MAP_FLG_STG1 + ROOM_116)   // sprites use MAP_FLG_116_P3 and MAP_FLG_116_P2
#define MAP_FLG_117                 (MAP_FLG_STG1 + ROOM_117)   // map page 4
#define MAP_FLG_118                 (MAP_FLG_STG1 + ROOM_118)   // map page 0
#define MAP_FLG_119                 (MAP_FLG_STG1 + ROOM_119)   // map page 0
#define MAP_FLG_11A                 (MAP_FLG_STG1 + ROOM_11A)   // map page 0
#define MAP_FLG_11B                 (MAP_FLG_STG1 + ROOM_11B)   // map page 0
#define MAP_FLG_11C                 (MAP_FLG_STG1 + ROOM_11C)   // no map row reads it
#define MAP_FLG_11D                 (MAP_FLG_STG1 + ROOM_11D)   // no map row reads it
#define MAP_FLG_200                 (MAP_FLG_STG2 + ROOM_200)   // map page 2
#define MAP_FLG_201                 (MAP_FLG_STG2 + ROOM_201)   // map page 2
#define MAP_FLG_202                 (MAP_FLG_STG2 + ROOM_202)   // map page 2
#define MAP_FLG_203                 (MAP_FLG_STG2 + ROOM_203)   // map page 2
#define MAP_FLG_204                 (MAP_FLG_STG2 + ROOM_204)   // map page 2
#define MAP_FLG_205                 (MAP_FLG_STG2 + ROOM_205)   // map page 2
#define MAP_FLG_206                 (MAP_FLG_STG2 + ROOM_206)   // map page 2
#define MAP_FLG_207                 (MAP_FLG_STG2 + ROOM_207)   // map page 2
#define MAP_FLG_208                 (MAP_FLG_STG2 + ROOM_208)   // map page 2
#define MAP_FLG_209                 (MAP_FLG_STG2 + ROOM_209)   // map page 2
#define MAP_FLG_20A                 (MAP_FLG_STG2 + ROOM_20A)   // map page 2
#define MAP_FLG_20B                 (MAP_FLG_STG2 + ROOM_20B)   // map page 2
#define MAP_FLG_20C                 (MAP_FLG_STG2 + ROOM_20C)   // map page 2
#define MAP_FLG_20D                 (MAP_FLG_STG2 + ROOM_20D)   // map page 2
#define MAP_FLG_20E                 (MAP_FLG_STG2 + ROOM_20E)   // map page 2; with Room_no not 14 the row is drawn only if set (St_disp_map also if the map is owned)
#define MAP_FLG_20F                 (MAP_FLG_STG2 + ROOM_20F)   // map page 2
#define MAP_FLG_210                 (MAP_FLG_STG2 + ROOM_210)   // map page 2
#define MAP_FLG_211                 (MAP_FLG_STG2 + ROOM_211)   // map page 5
#define MAP_FLG_212                 (MAP_FLG_STG2 + ROOM_212)   // map page 5
#define MAP_FLG_213                 (MAP_FLG_STG2 + ROOM_213)   // map page 5
#define MAP_FLG_214                 (MAP_FLG_STG2 + ROOM_214)   // map page 5
#define MAP_FLG_215                 (MAP_FLG_STG2 + ROOM_215)   // map page 5
#define MAP_FLG_216                 (MAP_FLG_STG2 + ROOM_216)   // map page 5
#define MAP_FLG_219                 (MAP_FLG_STG2 + ROOM_219)   // map page 5
#define MAP_FLG_21A                 (MAP_FLG_STG2 + ROOM_21A)   // map page 5
#define MAP_FLG_21B                 (MAP_FLG_STG2 + ROOM_21B)   // map page 3
#define MAP_FLG_300                 (MAP_FLG_STG3 + ROOM_300)   // map page 5
#define MAP_FLG_301                 (MAP_FLG_STG3 + ROOM_301)   // map page 5
#define MAP_FLG_302                 (MAP_FLG_STG3 + ROOM_302)   // map page 6; counted by the Rookie page total on disc 1
#define MAP_FLG_303                 (MAP_FLG_STG3 + ROOM_303)   // map page 6
#define MAP_FLG_304                 (MAP_FLG_STG3 + ROOM_304)   // map page 6
#define MAP_FLG_305                 (MAP_FLG_STG3 + ROOM_305)   // map page 6
#define MAP_FLG_306                 (MAP_FLG_STG3 + ROOM_306)   // map page 6; counted by the Rookie page total
#define MAP_FLG_307                 (MAP_FLG_STG3 + ROOM_307)   // map page 6
#define MAP_FLG_308                 (MAP_FLG_STG3 + ROOM_308)   // map page 5
#define MAP_FLG_309                 (MAP_FLG_STG3 + ROOM_309)   // map page 6
#define MAP_FLG_30A                 (MAP_FLG_STG3 + ROOM_30A)   // map page 6
#define MAP_FLG_30B                 (MAP_FLG_STG3 + ROOM_30B)   // map page 6
#define MAP_FLG_30C                 (MAP_FLG_STG3 + ROOM_30C)   // map page 6
#define MAP_FLG_30D                 (MAP_FLG_STG3 + ROOM_30D)   // map page 6
#define MAP_FLG_400                 (MAP_FLG_STG4 + ROOM_400)   // map pages 7 and 8
#define MAP_FLG_401                 (MAP_FLG_STG4 + ROOM_401)   // no map row reads it; cleared by the script of D01
#define MAP_FLG_402                 (MAP_FLG_STG4 + ROOM_402)   // map page 7
#define MAP_FLG_403                 (MAP_FLG_STG4 + ROOM_403)   // no map row reads it; cleared by the script of D03
#define MAP_FLG_404                 (MAP_FLG_STG4 + ROOM_404)   // map page 8
#define MAP_FLG_405                 (MAP_FLG_STG4 + ROOM_405)   // map page 8
#define MAP_FLG_407                 (MAP_FLG_STG4 + ROOM_407)   // map page 8; counted by the Rookie page total
#define MAP_FLG_408                 (MAP_FLG_STG4 + ROOM_408)   // map page 8
#define MAP_FLG_409                 (MAP_FLG_STG4 + ROOM_409)   // map page 7
#define MAP_FLG_40A                 (MAP_FLG_STG4 + ROOM_40A)   // map page 8
#define MAP_FLG_40B                 (MAP_FLG_STG4 + ROOM_40B)   // map page 7
#define MAP_FLG_40C                 (MAP_FLG_STG4 + ROOM_40C)   // map page 8
#define MAP_FLG_40D                 (MAP_FLG_STG4 + ROOM_40D)   // map page 8
#define MAP_FLG_40E                 (MAP_FLG_STG4 + ROOM_40E)   // map page 8
#define MAP_FLG_40F                 (MAP_FLG_STG4 + ROOM_40F)   // map page 8
#define MAP_FLG_410                 (MAP_FLG_STG4 + ROOM_410)   // map page 8
#define MAP_FLG_500                 (MAP_FLG_STG5 + ROOM_500)   // map page 9
#define MAP_FLG_501                 (MAP_FLG_STG5 + ROOM_501)   // map page 9; Easy mode: counted by the Rookie page total on disc 1 and, in ja-jp, disc 2
#define MAP_FLG_502                 (MAP_FLG_STG5 + ROOM_502)   // map page 9
#define MAP_FLG_503                 (MAP_FLG_STG5 + ROOM_503)   // map pages 10 and 11
#define MAP_FLG_504                 (MAP_FLG_STG5 + ROOM_504)   // map page 10; also set by the script of 503
#define MAP_FLG_505                 (MAP_FLG_STG5 + ROOM_505)   // map pages 10, 12, 13 and 16
#define MAP_FLG_506                 (MAP_FLG_STG5 + ROOM_506)   // map page 11
#define MAP_FLG_507                 (MAP_FLG_STG5 + ROOM_507)   // map page 11
#define MAP_FLG_508                 (MAP_FLG_STG5 + ROOM_508)   // map page 9
#define MAP_FLG_509                 (MAP_FLG_STG5 + ROOM_509)   // map page 12; also set by the script of 505
#define MAP_FLG_600                 (MAP_FLG_STG6 + ROOM_600)   // map page 13
#define MAP_FLG_601                 (MAP_FLG_STG6 + ROOM_601)   // map pages 13, 16 and 18
#define MAP_FLG_602                 (MAP_FLG_STG6 + ROOM_602)   // map page 13
#define MAP_FLG_603                 (MAP_FLG_STG6 + ROOM_603)   // sprites use MAP_FLG_603_P13 and MAP_FLG_603_P14; no map row reads this bit
#define MAP_FLG_604                 (MAP_FLG_STG6 + ROOM_604)   // map page 13
#define MAP_FLG_605                 (MAP_FLG_STG6 + ROOM_605)   // map page 15
#define MAP_FLG_606                 (MAP_FLG_STG6 + ROOM_606)   // map page 16; also set by the script of 505; Easy mode: Rookie page total on disc 1 and, in ja-jp, disc 2
#define MAP_FLG_607                 (MAP_FLG_STG6 + ROOM_607)   // map page 16
#define MAP_FLG_608                 (MAP_FLG_STG6 + ROOM_608)   // map page 16
#define MAP_FLG_609                 (MAP_FLG_STG6 + ROOM_609)   // map page 16
#define MAP_FLG_60A                 (MAP_FLG_STG6 + ROOM_60A)   // map page 16
#define MAP_FLG_60B                 (MAP_FLG_STG6 + ROOM_60B)   // map page 16
#define MAP_FLG_60C                 (MAP_FLG_STG6 + ROOM_60C)   // map page 16
#define MAP_FLG_60D                 (MAP_FLG_STG6 + ROOM_60D)   // map page 16
#define MAP_FLG_60E                 (MAP_FLG_STG6 + ROOM_60E)   // sprites use MAP_FLG_60E_P16 and MAP_FLG_60E_P17; no map row reads this bit
#define MAP_FLG_60F                 (MAP_FLG_STG6 + ROOM_60F)   // map page 16
#define MAP_FLG_610                 (MAP_FLG_STG6 + ROOM_610)   // map page 16
#define MAP_FLG_611                 (MAP_FLG_STG6 + ROOM_611)   // no map row reads it
#define MAP_FLG_612                 (MAP_FLG_STG6 + ROOM_612)   // map page 17
#define MAP_FLG_613                 (MAP_FLG_STG6 + ROOM_613)   // map page 17
#define MAP_FLG_614                 (MAP_FLG_STG6 + ROOM_614)   // map page 17
#define MAP_FLG_615                 (MAP_FLG_STG6 + ROOM_615)   // map page 17
#define MAP_FLG_616                 (MAP_FLG_STG6 + ROOM_616)   // map page 17
#define MAP_FLG_617                 (MAP_FLG_STG6 + ROOM_617)   // map page 17
#define MAP_FLG_700                 (MAP_FLG_STG7 + ROOM_700)   // map page 18; Easy mode: counted by the Rookie page total in ja-jp only (both discs)
#define MAP_FLG_701                 (MAP_FLG_STG7 + ROOM_701)   // map page 18
#define MAP_FLG_702                 (MAP_FLG_STG7 + ROOM_702)   // map page 18
#define MAP_FLG_703                 (MAP_FLG_STG7 + ROOM_703)   // map pages 18 and 19
#define MAP_FLG_704                 (MAP_FLG_STG7 + ROOM_704)   // map pages 18 and 19

#define MAP_FLG_112_P4              128   // Map_flg bit used by a MAP_INFO.H sprite row; second sprite of room 112 on map page 4; set by scripts of 112 and A12
#define MAP_FLG_116_P3              129   // sprite of room 116 on map page 3; set by scripts of 116 and A16
#define MAP_FLG_116_P2              130   // sprite of room 116 on map page 2; set by scripts of 116 and A16
#define MAP_FLG_401_P7              131   // sprite of room 401 on map page 7; set by scripts of 401 and D01
#define MAP_FLG_401_P8              132   // sprite of room 401 on map page 8; set by scripts of 401 and D01
#define MAP_FLG_403_P7              133   // sprite of room 403 on map page 7; set by scripts of 403 and D03
#define MAP_FLG_403_P8              134   // sprite of room 403 on map page 8; set by scripts of 403 and D03
#define MAP_FLG_603_P13             135   // sprite of room 603 on map page 13; set by scripts of 603 and F03
#define MAP_FLG_603_P14             136   // sprite of room 603 on map page 14; set by scripts of 603 and F03
#define MAP_FLG_60E_P16             137   // sprite of room 60E on map page 16; set by scripts of 60E and F0E
#define MAP_FLG_60E_P17             138   // sprite of room 60E on map page 17; set by scripts of 60E and F0E

#endif     // FLAG_MAP_H
