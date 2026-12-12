/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\stage\STAGE.H
 */

#ifndef _ROOM_H_
#define _ROOM_H_

// G.SaveData.Room_no values: the number of a room within its stage. Room 21B is Room_no 27 of
// Stage_no 1 (STAGE_2), so the three digits are the stage and the Room_no in hex. The comments are
// the room names of the beta build's room name table: the romaji spelling as the beta has it,
// then the English. Rooms 217, 218 and 406 have no RDT file but are named here because the map code
// compares against them.

#define ROOM_100                   0    // URADOURI WEST    // Back street west
#define ROOM_101                   1    // GUN SHOP         // Gun shop
#define ROOM_102                   2    // ROJI             // Alley
#define ROOM_103                   3    // SHIKICHI HALL    // Grounds hall
#define ROOM_104                   4    // URADOURI EAST    // Back street east
#define ROOM_105                   5    // SHIKICHI URA     // Grounds rear
#define ROOM_106                   6    // KOYA             // Hut
#define ROOM_107                   7    // SHIKICHI EAST    // Grounds east
#define ROOM_108                   8    // OKUJYOU          // Rooftop
#define ROOM_109                   9    // 2F URAGUCHI      // 2F back entrance
#define ROOM_10A                   10   // HERI ROUKA       // Helipad corridor
#define ROOM_10B                   11   // BIJYUTSU SOUKO   // Art storeroom
#define ROOM_10C                   12   // 2F KAIDAN        // 2F staircase
#define ROOM_10D                   13   // SYOCHOU ROUKA    // Chief's corridor
#define ROOM_10E                   14   // OUSETSUSHITSU    // Reception room
#define ROOM_10F                   15   // 2F SAVE ROOM     // 2F save room
#define ROOM_110                   16   // HALL 2F          // 2F hall
#define ROOM_111                   17   // TOKEI DAI        // Clock stand
#define ROOM_112                   18   // TOSYOSHITU       // Library
#define ROOM_113                   19   // T ROUKA          // T-shaped corridor
#define ROOM_114                   20   // GYAKU KO ROUKA   // Reverse U-shaped corridor
#define ROOM_115                   21   // STARS ROOM       // S.T.A.R.S. room
#define ROOM_116                   22   // MIGI KAIDAN      // Right staircase
#define ROOM_117                   23   // HALL 3F          // 3F hall
#define ROOM_118                   24   // TUIKA 2          // Extra 2
#define ROOM_119                   25   // TUIKA 3          // Extra 3
#define ROOM_11A                   26   // TUIKA 4          // Extra 4
#define ROOM_11B                   27   // TUIKA 5          // Extra 5
#define ROOM_11C                   28   // OMAKE OKUJYOU    // Bonus rooftop
#define ROOM_11D                   29   // ROJI BAK         // Alley (backup)

#define ROOM_200                   0    // HALL             // Hall
#define ROOM_201                   1    // MACHIAISHITSU    // Waiting room
#define ROOM_202                   2    // WEST OFFICE      // West office
#define ROOM_203                   3    // SHIRYOUSHITSU    // Document room
#define ROOM_204                   4    // L ROUKA          // L-shaped corridor
#define ROOM_205                   5    // KAIGISITU MAE    // In front of the conference room
#define ROOM_206                   6    // SOUSA KAIGI      // Investigation conference room
#define ROOM_207                   7    // 1F KAIDANROUKA   // 1F staircase corridor
#define ROOM_208                   8    // SYASIN ANSITU    // Photo darkroom
#define ROOM_209                   9    // OUSYUU SOUKO     // Evidence storeroom
#define ROOM_20A                   10   // KYUUKEI ROUKA    // Rest corridor
#define ROOM_20B                   11   // EAST OFFICE      // East office
#define ROOM_20C                   12   // TATE KO ROUKA    // Vertical U-shaped corridor
#define ROOM_20D                   13   // KISYASHITSU      // Press room
#define ROOM_20E                   14   // TORISHIRABE      // Interrogation room
#define ROOM_20F                   15   // MIGIKAIDANROUK   // Right staircase corridor
#define ROOM_210                   16   // SYUKUCHYOKU      // Night duty room
#define ROOM_211                   17   // CHIKA EAST       // Basement east
#define ROOM_212                   18   // SOTOBORI         // Outer moat
#define ROOM_213                   19   // KIKAISHITSU      // Machine room
#define ROOM_214                   20   // KENJYUU SOUKO    // Firearms storeroom
#define ROOM_215                   21   // KENSHISHITSU     // Autopsy room
#define ROOM_216                   22   // CHIKACYUUSYAJO   // Underground parking lot
#define ROOM_217                   23   // OKUJYOU          // Rooftop
#define ROOM_218                   24   // OKUJYOU          // Rooftop
#define ROOM_219                   25   // RYUUCHI ROUKA    // Holding cell corridor
#define ROOM_21A                   26   // KENSYA           // Kennel
#define ROOM_21B                   27   // SYOCHOUSHITSU    // Chief's office

#define ROOM_300                   0    // SYOCHOU KAKUSI   // Chief's hidden room
#define ROOM_301                   1    // RYUUCHIJYOU      // Holding cells
#define ROOM_302                   2    // SYORI CHIKA T    // Sewage treatment basement T
#define ROOM_303                   3    // LEON BOSS        // Leon boss
#define ROOM_304                   4    // LEON DEGUTI      // Leon exit
#define ROOM_305                   5    // SOTO CHINDEN     // Outer sedimentation basin
#define ROOM_306                   6    // SHORI UE BEYA    // Treatment upper room
#define ROOM_307                   7    // KOUJITYUU TUU    // Passage under construction
#define ROOM_308                   8    // KAKUSHI TSUURO   // Hidden passage
#define ROOM_309                   9    // CLEA BOSS        // Claire boss
#define ROOM_30A                   10   // CLEA DEGUTI      // Claire exit
#define ROOM_30B                   11   // SYORI CHIKA 2    // Sewage treatment basement 2
#define ROOM_30C                   12   // SYORI SAVE W     // Sewage treatment save room west
#define ROOM_30D                   13   // SYORI SAVE E     // Sewage treatment save room east

#define ROOM_400                   0    // BUNKI TUURO      // Branching passage
#define ROOM_401                   1    // MINAMI KANRISI   // South management room
#define ROOM_402                   2    // L JI ROUKA       // L-shaped corridor
#define ROOM_403                   3    // KITA KANRISITU   // North management room
#define ROOM_404                   4    // T JI ROUKA       // T-shaped corridor
#define ROOM_405                   5    // GESUI SYUDOU A   // Sewer main A
#define ROOM_406                   6    // KOUZUI TUURO     // Flood passage
#define ROOM_407                   7    // GESUI SYUDOU B   // Sewer main B
#define ROOM_408                   8    // FUKINUKE 1F      // Atrium 1F
#define ROOM_409                   9    // FUKINUKE 2F      // Atrium 2F
#define ROOM_40A                   10   // GAS TSUURO       // Gas passage
#define ROOM_40B                   11   // KAKUSI TUURO     // Hidden passage
#define ROOM_40C                   12   // DUST SYUUT       // Dust chute
#define ROOM_40D                   13   // DOUKUTU          // Cave
#define ROOM_40E                   14   // CHIKA HANNYUU    // Underground delivery entrance
#define ROOM_40F                   15   // TUUFUUKOU        // Ventilation shaft
#define ROOM_410                   16   // GOMITAMEBA       // Garbage dump

#define ROOM_500                   0    // ROPEWAY          // Ropeway
#define ROOM_501                   1    // ROPEWAY NORIBA   // Ropeway platform
#define ROOM_502                   2    // CHIKA TSUURO     // Underground passage
#define ROOM_503                   3    // PANEL SHITSU     // Panel room
#define ROOM_504                   4    // TURN TABLE ARI   // Turntable (with)
#define ROOM_505                   5    // DENSYA           // Train
#define ROOM_506                   6    // TURN TABLE NAS   // Turntable (without)
#define ROOM_507                   7    // KAKUSHI BEYA     // Hidden room
#define ROOM_508                   8    // TIKATUURO B      // Underground passage B
#define ROOM_509                   9    // TURN TABLE 2     // Turntable 2

#define ROOM_600                   0    // TURN TABLE 2     // Turntable 2
#define ROOM_601                   1    // ELEVATOR         // Elevator
#define ROOM_602                   2    // TUURO            // Passage
#define ROOM_603                   3    // PONPUSITU        // Pump room
#define ROOM_604                   4    // DOURYOKUSITU U   // Power room upper
#define ROOM_605                   5    // DOURYOKUSITU S   // Power room S
#define ROOM_606                   6    // TURN TABLE B3    // Turntable B3
#define ROOM_607                   7    // KEIBISITU        // Security room
#define ROOM_608                   8    // MAIN SYAFUTO     // Main shaft
#define ROOM_609                   9    // KOSITU A         // Private room A
#define ROOM_60A                   10   // KOSITU B         // Private room B
#define ROOM_60B                   11   // HIDARI TUURO     // Left passage
#define ROOM_60C                   12   // MIGI TUURO       // Right passage
#define ROOM_60D                   13   // REITOUSITU       // Freezer room
#define ROOM_60E                   14   // KAIDAN UE        // Top of the stairs
#define ROOM_60F                   15   // G KAPUSERU       // G capsule
#define ROOM_610                   16   // CT SCAN          // CT scan
#define ROOM_611                   17   // MAIN SYAFUTO     // Main shaft
#define ROOM_612                   18   // KANSEISITU       // Control room
#define ROOM_613                   19   // DENSANSITU       // Computer room
#define ROOM_614                   20   // T JI ROUKA       // T-shaped corridor
#define ROOM_615                   21   // P-4 JILTUKENSI   // P-4 laboratory
#define ROOM_616                   22   // SOUKOMAE ROUKA   // Corridor in front of the storeroom
#define ROOM_617                   23   // G SOUKO          // G storeroom

#define ROOM_700                   0    // IRIGUCHI         // Entrance
#define ROOM_701                   1    // HOME             // Platform
#define ROOM_702                   2    // TYRANT BEYA      // Tyrant room
#define ROOM_703                   3    // SOUSYAJYOU       // Train yard
#define ROOM_704                   4    // SYARYOU          // Rail car

#define CUT_MAX         16                  // Bs_sizeN/Bs_check_sumN (STGn_BS.H) second dimension: cuts per room
#define CUT_STAGE1      (ROOM_11D + 1)      // first dimension: rooms per stage
#define CUT_STAGE2      (ROOM_21B + 1)
#define CUT_STAGE3      (ROOM_30D + 1)
#define CUT_STAGE4      (ROOM_410 + 1)
#define CUT_STAGE5      (ROOM_509 + 1)
#define CUT_STAGE6      (ROOM_617 + 1)
#define CUT_STAGE7      (ROOM_704 + 1)

#define RDT_STAGE1      0                   // Bgm_tbl index nroom[Stage_no] + Room_no: first slot of stage 1
#define RDT_STAGE2      (RDT_STAGE1 + ROOM_11D + 2)
#define RDT_STAGE3      (RDT_STAGE2 + ROOM_21B + 3)
#define RDT_STAGE4      (RDT_STAGE3 + ROOM_30D + 3)
#define RDT_STAGE5      (RDT_STAGE4 + ROOM_410 + 3)
#define RDT_STAGE6      (RDT_STAGE5 + ROOM_509 + 3)
#define RDT_STAGE7      (RDT_STAGE6 + ROOM_617 + 3)
#define RDT_COUNT       (RDT_STAGE7 + ROOM_704 + 4)     // slots in all blocks

#endif      // _ROOM_H_
