/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_COMMON.H
 */

#ifndef FLAG_COMMON_H
#define FLAG_COMMON_H

#define COMMON_FLG_0                0   // Common_flg bank bit; EB = Extreme Battle, rooms named as RDT files: room 108 water tank valve opened; Easy Mode: more pages in the second-disc Rookie file; EB: room A10 ladder
#define COMMON_FLG_1                1   // room 106 zombie event done (script event 11): the door back outside is refused
#define COMMON_FLG_2                2   // shed key used on the door of room 105; EB: room D03 sets it on its first ladder use
#define COMMON_FLG_3                3   // room 107 entered at a camera cut other than 0: later enemy set and cuts; EB: room D01 sets it
#define COMMON_FLG_4                4   // EB room G00: its script event 2 has run; later entries run event 3, or event 10 once COMMON_FLG_5 is set
#define COMMON_FLG_5                5   // room 201 entrance of enemy 0x22 started (scenario A, cut 4); EB room G00 sets it in event 3
#define COMMON_FLG_6                6   // room 200 entered once (opening camera pan done); while set, Game_loop does not set SYS_NEW_GAME_DIED; EB room A0A keeps its second enemy set
#define COMMON_FLG_7                7   // first talk scene of room 202 done (scenario A): room 200 locks a door from the other side; EB room B0F keeps its second enemy set
#define COMMON_FLG_8                8   // EB room C02 keeps its second layout (script event 5)
#define COMMON_FLG_9                9   // second talk scene of room 202 done (scenario A, aot 6); EB room A0C keeps its second enemy set
#define COMMON_FLG_10               10  // noise at the back door of room 106 started (scenario A on entry, scenario B by script event 5); EB room A14 keeps its second enemy set
#define COMMON_FLG_11               11  // EB room B05 keeps one of its two enemy sets
#define COMMON_FLG_12               12  // EB room B19 keeps one of its two enemy sets
#define COMMON_FLG_13               13  // EB room F14 keeps one of its two enemy sets
#define COMMON_FLG_14               14  // Red Card Key used on the powered card reader of room 211 (COMMON_FLG_60); EB room D05 keeps its second enemy set
#define COMMON_FLG_15               15  // Leon and Claire met and handed over the radio; Easy Mode: more pages in the Rookie file; EB room B04 keeps its second enemy set
#define COMMON_FLG_16               16  // EB room C08 keeps its second enemy set
#define COMMON_FLG_17               17  // EB room F06 keeps its second enemy set
#define COMMON_FLG_18               18  // Red Jewel set in the first relief of room 10B (aot 14); EB room B01 keeps its second enemy set
#define COMMON_FLG_19               19  // Red Jewel set in the second relief of room 10B (aot 15); EB room C03 keeps its second enemy set
#define COMMON_FLG_20               20  // EB room C09 keeps its second enemy set
#define COMMON_FLG_21               21  // EB room F02 keeps its second enemy set
#define COMMON_FLG_22               22  // EB room E02 keeps its second enemy set
#define COMMON_FLG_23               23  // power switch of the moving shelves in room 112 is on (toggled); EB room E08 keeps its second enemy set
#define COMMON_FLG_24               24  // room 112 shelves arranged correctly with the power on (cleared by script event 14 on power off); EB room F08 keeps its second enemy set
#define COMMON_FLG_25               25  // EB room F0C keeps its second enemy set
#define COMMON_FLG_26               26  // room 101 first entry: opening scene (script event 8) has run; EB room F0E: trigger area 5 reached
#define COMMON_FLG_27               27  // room 101 aftermath state (script event 10, door events of rooms 102 and 11D); EB room F0E: trigger area 4 reached
#define COMMON_FLG_28               28  // EB room B09 keeps its second item layout; set by room 20B script event 5, no C code uses it
#define COMMON_FLG_29               29  // EB room D08 keeps its second item layout; set by room 20B script event 6, no C code uses it
#define COMMON_FLG_30               30  // central bridge of room 408 lowered (oil pressure regulator), also tested by room 409; EB room F0A keeps its second layout
#define COMMON_FLG_31               31  // Annette scene done in room 409 (Leon) or 408 (Claire); EB room A07 keeps its second enemy set
#define COMMON_FLG_32               32  // selects room setup and BGM in rooms 405 and 409 (and D05); set by rooms 409 and 405, cleared by rooms 404, 407, 40A and the room 409 Annette scene
#define COMMON_FLG_33               33  // set on entering room 200 or 113 while COMMON_FLG_15 is set: room 115 no longer places the partner (enemy 0x51 Leon, 0x50 Claire)
#define COMMON_FLG_34               34  // warehouse door of room 401 unlocked with the Small Key or lockpick
#define COMMON_FLG_35               35  // room 21A aot 3 event brought in enemy 0x4F (preset for Claire): floor 5 enabled
#define COMMON_FLG_36               36  // fireplace of room 206 lit with the Lighter
#define COMMON_FLG_37               37  // keypad of room 20B answered correctly: compartment with the police station map opens
#define COMMON_FLG_38               38  // first statue of room 10C pushed into place (trigger area 3); with COMMON_FLG_39 releases the Red Jewel
#define COMMON_FLG_39               39  // second statue of room 10C pushed into place (trigger area 4); with COMMON_FLG_38 releases the Red Jewel
#define COMMON_FLG_40               40  // room 114 scene with enemy 0x45 played (Claire), with COMMON_FLG_255
#define COMMON_FLG_41               41  // room 205 scenario B: set on arrival from room 204 (script event 5) or when COMMON_FLG_153 picks the other enemy set; later entries use the awake placement
#define COMMON_FLG_42               42  // unused
#define COMMON_FLG_43               43  // both Red Jewels in the reliefs of room 10B and statue event done: changed camera cuts
#define COMMON_FLG_44               44  // unused
#define COMMON_FLG_45               45  // unused
#define COMMON_FLG_46               46  // first area event of room 205 (aot 3: wakes enemies 0-4) has run
#define COMMON_FLG_47               47  // second area event of room 205 (aot 4: wakes enemies 5-9) has run
#define COMMON_FLG_48               48  // room 10C entered; room 205 enables its area events (COMMON_FLG_46, 47) only while set, scenario B clears it there
#define COMMON_FLG_49               49  // room 109 aot 6 event done, scenario A (shaking, floor 1 enabled)
#define COMMON_FLG_50               50  // room 109 aot 7 event done, scenario B (script event 13, the crows)
#define COMMON_FLG_51               51  // room 40A event with enemy 0x23 done (aot 5): enemy and trigger not set up again
#define COMMON_FLG_52               52  // room 410 talk scene done (aot 2); while set and COMMON_FLG_77 clear, rooms 401 and 403 (Leon) have the partner (enemy 0x41); room 208 uses it to pick player Id 4/6
#define COMMON_FLG_53               53  // room 112 aot 9 event done (the player falls): trigger removed
#define COMMON_FLG_54               54  // Red Card Key taken in room 215 (scenario A): zombie event (script event 7 or 8), camera cut changes
#define COMMON_FLG_55               55  // clock tower gears of room 111 running (COMMON_FLG_76 set, switch pushed); rooms 117, 219 and 303 test it
#define COMMON_FLG_56               56  // room 117 scene done, scenario B (script event 6), after COMMON_FLG_55
#define COMMON_FLG_57               57  // boss event of room 303 (Leon) or 309 (Claire) started
#define COMMON_FLG_58               58  // lock released by the four plugs in room 303 (Leon) or the button in room 309 (Claire)
#define COMMON_FLG_59               59  // lid in room 21A opened with the Manhole Opener; set on entry when COMMON_FLG_88 is set
#define COMMON_FLG_60               60  // room 213 switches give the correct power level: card reader of room 211 works
#define COMMON_FLG_61               61  // room 21A area event (trigger area 9, script event 11) run while enemy 0x50 alive; preset for Claire
#define COMMON_FLG_62               62  // player Id 0 and 2: Texture_Move applied to the model; set by room 404, tested by rooms 403 and 21B
#define COMMON_FLG_63               63  // room 503 first entered in scenario B: opening event has run
#define COMMON_FLG_64               64  // room 503 event done (script event 6): partner left at the control panel; cleared by script event 11 (Leon) or 7 (Claire)
#define COMMON_FLG_65               65  // set when the area event of room 215 (script event 13) has run, scenario A
#define COMMON_FLG_66               66  // unused
#define COMMON_FLG_67               67  // room 507: enemy 0x2A dropped in (cut 8, needs Item_flg2 bit 9 and COMMON_FLG_94 clear); not set up again
#define COMMON_FLG_68               68  // room 404 scene with Leon lying wounded (script event 18 Leon, 17 Claire, scenario B); room 404 (Leon) places him again
#define COMMON_FLG_69               69  // set in room 20E when item bit 0x38 (scenario A) or 0x6E (scenario B) has been taken
#define COMMON_FLG_70               70  // the blue card key has been used on the door lock terminal (Computer200); rooms 110 and 200 test it
#define COMMON_FLG_71               71  // state of the wall switch in room 10E (Claire), toggled each time it is pushed
#define COMMON_FLG_72               72  // the Unicorn Medal has been placed in the fountain of room 200
#define COMMON_FLG_73               73  // set by the one-time shaking event of room 40D (aot 2)
#define COMMON_FLG_74               74  // toggled each time the crank is used in room 111
#define COMMON_FLG_75               75  // the faucet puzzle of room 20D has been solved and the G. Cogwheel has come out
#define COMMON_FLG_76               76  // the G. Cogwheel has been put into the clock mechanism of room 111
#define COMMON_FLG_77               77  // room 40E entered: rooms 401 and 403 (Leon) no longer place the partner (see COMMON_FLG_52)
#define COMMON_FLG_78               78  // the scenario B area event of room 20D (aot 9 or 10: shaking, changed camera cut) has run
#define COMMON_FLG_79               79  // the scenario B area event of room 20C (aot 4: shaking, changed camera cut) has run
#define COMMON_FLG_80               80  // room 10D (Leon, scenario B): enemy 0x2A event skipped (set on entry from any room but 10E once Item_flg 0x6A is on)
#define COMMON_FLG_81               81  // unused
#define COMMON_FLG_82               82  // unused
#define COMMON_FLG_83               83  // room 212: set by the walk-in event that brings in its dogs (enemy 0x20)
#define COMMON_FLG_84               84  // set by sce_event_05 of room 20D when the fireplace is lit; the room tests it on later visits
#define COMMON_FLG_85               85  // set on the first entry to room 204, which then runs its sce_event_06
#define COMMON_FLG_86               86  // set by sce_event_09 of room 204 (movie 10), and in scenario B on entry to 204
#define COMMON_FLG_87               87  // Bomb & Det. used in room 10A (Claire) or room 30B set (Leon, scenario B); room 10A tests it for the opened state of its cuts and areas
#define COMMON_FLG_88               88  // set whenever room 304 is set up; room 303 (Claire, scenario B) shows extra models and room 21A sets COMMON_FLG_59 while set
#define COMMON_FLG_89               89  // hand-braked object of room 216 moved (set by rooms 216, 307 and 30B); room 216 tests it for its door, brake message and enemy 0x41
#define COMMON_FLG_90               90  // room 613: set when its six enemy 0x3B (Enemy_flg2 0x21-0x25 and 0x2E) are all dead
#define COMMON_FLG_91               91  // fingerprint registered on the terminal of room 613 (Computer613, with STAT_GUEST_REG); room 60C accepts the player only while set
#define COMMON_FLG_92               92  // set by room 604 (scenario B) when sce_event_04 starts, and by room 603 in EB; rooms 603, 604, 606 and 608 change messages and events
#define COMMON_FLG_93               93  // the sky tram power has been turned on at the control panel of room 40E
#define COMMON_FLG_94               94  // the monitor of room 507 has been turned on
#define COMMON_FLG_95               95  // ends the waiting pose of enemy 0x2E; set by sce_event_05 of room 60B, which tests it for its enemy placement
#define COMMON_FLG_96               96  // the shutter of room 60C has been opened with its switch; room 610 also tests it
#define COMMON_FLG_97               97  // room 505: set when its first partner event after COMMON_FLG_99 ends (Leon sce_event_21; Claire sce_event_20 or 22)
#define COMMON_FLG_98               98  // the C. Panel Key has been used on the machine control panel of room 503
#define COMMON_FLG_99               99  // the turn table of room 504 has been activated
#define COMMON_FLG_100              100 // the light switch of room 610 has been pushed
#define COMMON_FLG_101              101 // turn table control of room 504 unlocked: C. Panel Key used on it, or room entered in scenario B
#define COMMON_FLG_102              102 // room 200: set when its sce_event_05 is started once at camera cut 4 (scenario A, COMMON_FLG_7 on)
#define COMMON_FLG_103              103 // set by rooms 500 and 40E (Claire); rooms 40E and 501 test it to choose the arrival event
#define COMMON_FLG_104              104 // the Vaccine Cart. has been set in the VAM of room 610 (Claire)
#define COMMON_FLG_105              105 // the VAM of room 610 has been started (Claire); rooms 610 test it for the finished state
#define COMMON_FLG_106              106 // the Main Fuse has been put into the breaker (rooms 608 and 611); rooms 608, 60B, 60C and 611 test it
#define COMMON_FLG_107              107 // room 603: sce_event_20 object trigger done and removed
#define COMMON_FLG_108              108 // room 603: set by sce_event_28 on starting sce_event_21 (Leon) or 22 (Claire) after COMMON_FLG_115, so it happens once
#define COMMON_FLG_109              109 // set at the end of events of room 505 with the partner (Leon sce_event_29 and 32; Claire sce_event_26 and 29)
#define COMMON_FLG_110              110 // room 616: the first walk-in trigger for an enemy 0x24 (AOT 7) has fired
#define COMMON_FLG_111              111 // room 616: the second walk-in trigger for an enemy 0x24 (AOT 8) has fired
#define COMMON_FLG_112              112 // room 21A: set by sce_event_06 if enemy 0x50 is alive, and on room setup for Claire
#define COMMON_FLG_113              113 // set when the player goes down the ladder in room 503
#define COMMON_FLG_114              114 // set by sce_event_06 of room 21A, and on room setup for Claire
#define COMMON_FLG_115              115 // room 603 (scenario B): set when sce_event_28 (enemy 0x2C) starts, so it runs once; cleared in EB
#define COMMON_FLG_116              116 // the Eagle Medal has been placed in the device of room 407
#define COMMON_FLG_117              117 // the Wolf Medal has been placed in the device of room 407
#define COMMON_FLG_118              118 // both medals are in place in room 407; effect 0x4B shrinks and kills itself
#define COMMON_FLG_119              119 // the Fuse Case has been set in the control box of room 60D
#define COMMON_FLG_120              120 // room 505 (scenario B): sce_event_38 (Claire 31) run on arrival from room 606 has played
#define COMMON_FLG_121              121 // room 405 (Leon's file, played as Id 14): set by sce_event_11, which runs once on entry from room 404
#define COMMON_FLG_122              122 // the police B1 map of room 213 has been taken
#define COMMON_FLG_123              123 // unused
#define COMMON_FLG_124              124 // room 403: the Lighter has been used on the first alcohol lamp (Leon sce_event_20, Claire 18)
#define COMMON_FLG_125              125 // room 403: the Lighter has been used on the second alcohol lamp (Leon sce_event_21, Claire 19)
#define COMMON_FLG_126              126 // custom hand gun burst switched off (item menu, ITEM_CMD_BURST, ITEM_04 only); cleared by Status_init; pl_mv05_w4_t2 jumps Move_cnt 3 to 10 while set
#define COMMON_FLG_127              127 // Ada or Sherry has taken over (St_chenge_pl saved the inventory); on other player ids St_chenge_pl restores it and clears the bit
#define COMMON_FLG_128              128 // set by room 20A (scenario B) when COMMON_FLG_79 is on; room 20C then no longer places its enemy 0x2A
#define COMMON_FLG_129              129 // room 113: the walk-in event that starts its zombies (Leon sce_event_06 or 08, Claire 05 or 07) has run
#define COMMON_FLG_130              130 // set by the first scene of room 607 (sce_event_02 or 08)
#define COMMON_FLG_131              131 // room 60A: its sce_event_06 has ended (also set if Enemy_flg2 0x13 or ZAPPING_EVENT_13 ended it)
#define COMMON_FLG_132              132 // set by room 615 (Claire) once the vaccine has been made and taken; never tested
#define COMMON_FLG_133              133 // sce_event_10 walk-in story scene done in room 608 (Claire) or 611 (Leon); tested by rooms 606, 607 and 608
#define COMMON_FLG_134              134 // unused
#define COMMON_FLG_135              135 // room 102: its walk-in event (sce_event_06) has run; on later visits the room runs sce_event_18 instead
#define COMMON_FLG_136              136 // the Joint S Plug and Joint N Plug have been put into the generator of room 702
#define COMMON_FLG_137              137 // the lever of the train in room 703 has been moved
#define COMMON_FLG_138              138 // room 700 (scenario B): set on the first entry, which runs sce_event_08 and 09
#define COMMON_FLG_139              139 // the Master Key has been used in room 601; rooms 606 and 607 also test it
#define COMMON_FLG_140              140 // tunnel gate switch of room 700 on; room 703 tests it and sets it in EB
#define COMMON_FLG_141              141 // room 703: set when sce_event_07 is started, so it runs once
#define COMMON_FLG_142              142 // room 60C: the second fingerprint check has passed and the door is open
#define COMMON_FLG_143              143 // room 60C: the first fingerprint check has passed
#define COMMON_FLG_144              144 // the storage of the two high capacity plugs in room 701 has been opened
#define COMMON_FLG_145              145 // the elevator power switch of room 605 has been turned on; room 602 tests it
#define COMMON_FLG_146              146 // room 306: set while the water is filled; toggled by the water lever (sce_event_02)
#define COMMON_FLG_147              147 // room 306: set when all three pushable boxes are in place as the water is filled
#define COMMON_FLG_148              148 // the emergency ladder of room 110 has been pushed down; rooms 110 and 200 test it
#define COMMON_FLG_149              149 // the MO disk has been used in room 616 to open the shutter
#define COMMON_FLG_150              150 // unused
#define COMMON_FLG_151              151 // room 702: set once enemy 0x2B (Enemy_flg2 0x28) is dead; the room then no longer places it
#define COMMON_FLG_152              152 // room 119: set when sce_event_05 is started at camera cut 4; later visits run sce_event_04 instead
#define COMMON_FLG_153              153 // set by the walk-in events of room 112 (sce_event_28-30, 32 and 33)
#define COMMON_FLG_154              154 // set once COMMON_FLG_130 is on, by rooms 505, 608, 611 (Leon, scenario A) and 601; room 607 (Leon) then skips its first enemy
#define COMMON_FLG_155              155 // set by sce_event_10 of room 40A; the room then removes AOT 2; cleared when COMMON_FLG_156 is set
#define COMMON_FLG_156              156 // set on leaving room 40A (sce_event_27 or 28) if Room_flg 0x1E is on; rooms 40A and 40E test it
#define COMMON_FLG_157              157 // room 615 (Claire): the Base Vaccine has been put into the synthesis machine
#define COMMON_FLG_158              158 // room 615 (Claire): the switch of the synthesis machine has been turned on
#define COMMON_FLG_159              159 // the Weapon Box Key has been used on the box of room 615
#define COMMON_FLG_160              160 // room 702: set on the first entry, which runs sce_event_02
#define COMMON_FLG_161              161 // room 403: set while its pushable object (object model 2) is at Z above -17500
#define COMMON_FLG_162              162 // room 403: set while its pushable object (object model 2) is at Z below -19800
#define COMMON_FLG_163              163 // the warehouse door of room 403 has been opened (sce_event_08)
#define COMMON_FLG_164              164 // anti-B.O.W. gas released (rooms 60A, 612): enemies 0x22, 0x24, 0x2E start with less life; stage 6 rooms set STAT_FADE_CK (green gas tint)
#define COMMON_FLG_165              165 // the laboratory map of room 612 has been taken
#define COMMON_FLG_166              166 // unused
#define COMMON_FLG_167              167 // unused
#define COMMON_FLG_168              168 // room 204 (scenario B): Enemy_flg 9-14 cleared once so those enemies are placed again
#define COMMON_FLG_169              169 // room 703: the biohazard warning has played and the train self-destruct countdown has started
#define COMMON_FLG_170              170 // room 60A: the message "It still locks unharmed" (sce_event_01) has been shown
#define COMMON_FLG_171              171 // room 10B (scenario B): set when sce_event_13 is started with the Blue Card Key held
#define COMMON_FLG_172              172 // room 606: set when sce_event_03 finds Key_flg bit 24 (Master Key door) on, triggering AOT 1
#define COMMON_FLG_173              173 // the player has changed clothes with the wardrobe of room 208; cleared on changing back
#define COMMON_FLG_174              174 // room 304: set on the first visit, which runs sce_event_24 (Claire sce_event_10); cleared in EB
#define COMMON_FLG_175              175 // the Special Key has been used on the wardrobe of room 208
#define COMMON_FLG_176              176 // room 608 (Claire): sce_event_19 has run after the Master Key was taken; set so that it runs once
#define COMMON_FLG_177              177 // room 60E: Map_o_flg bit 16 and Map_flg 0x89 have been set from sce_event_06
#define COMMON_FLG_178              178 // room 60E: Map_o_flg bit 17 and Map_flg 0x8A have been set from sce_event_06
#define COMMON_FLG_179              179 // room 108 (scenario B): set when movie 8 plays on entry from room 107
#define COMMON_FLG_180              180 // unused
#define COMMON_FLG_181              181 // room 108: set when sce_event_14 plays movie 9
#define COMMON_FLG_182              182 // room 60A: ZAPPING_EVENT_14 or COMMON_FLG_164 found on, gas console event replaced by a message; only guards its own Set
#define COMMON_FLG_183              183 // room 701: set by sce_event_13, a walk-in event that sets CDOWN_TIMER to 300
#define COMMON_FLG_184              184 // set when the train lever of room 703 is pulled (Leon sce_event_12, Claire 13)
#define COMMON_FLG_185              185 // room 109: set once Enemy_flg 0x69 (its enemy 0x2A) goes on
#define COMMON_FLG_186              186 // room 703: set on the first entry with COMMON_FLG_136 on; never tested elsewhere
#define COMMON_FLG_187              187 // the Lighter has been used in room 501
#define COMMON_FLG_188              188 // room 606 (scenario A): set by sce_event_04, which turns AOT 3 into a door
#define COMMON_FLG_189              189 // set by the trigger AOT 0x12 of rooms 405 and D05 (sce_event_10)
#define COMMON_FLG_190              190 // set by events of room 505 with the partner (Leon sce_event_27 and 32; Claire sce_event_24 and 29)
#define COMMON_FLG_191              191 // set by sce_event_07 of room 704 and G04 (Leon); room 703 then adds the triggers for its countdown
#define COMMON_FLG_192              192 // room 204: set when the Cord is used on the shutter (sce_event_14) while COMMON_FLG_153 is on
#define COMMON_FLG_193              193 // room 20F: set by sce_event_11, so that it is run again on later visits
#define COMMON_FLG_194              194 // room 615 (Claire): set once ITEM_FLG2_43 has been taken; only guards its own Set
#define COMMON_FLG_195              195 // unused
#define COMMON_FLG_196              196 // unused
#define COMMON_FLG_197              197 // unused
#define COMMON_FLG_198              198 // unused
#define COMMON_FLG_199              199 // unused
#define COMMON_FLG_200              200 // unused
#define COMMON_FLG_201              201 // unused
#define COMMON_FLG_202              202 // unused
#define COMMON_FLG_203              203 // unused
#define COMMON_FLG_204              204 // unused
#define COMMON_FLG_205              205 // unused
#define COMMON_FLG_206              206 // unused
#define COMMON_FLG_207              207 // unused
#define COMMON_FLG_208              208 // unused
#define COMMON_FLG_209              209 // unused
#define COMMON_FLG_210              210 // unused
#define COMMON_FLG_211              211 // unused
#define COMMON_FLG_212              212 // unused
#define COMMON_FLG_213              213 // unused
#define COMMON_FLG_214              214 // unused
#define COMMON_FLG_215              215 // unused
#define COMMON_FLG_216              216 // unused
#define COMMON_FLG_217              217 // unused
#define COMMON_FLG_218              218 // unused
#define COMMON_FLG_219              219 // unused
#define COMMON_FLG_220              220 // unused
#define COMMON_FLG_221              221 // unused
#define COMMON_FLG_222              222 // unused
#define COMMON_FLG_223              223 // unused
#define COMMON_FLG_224              224 // unused
#define COMMON_FLG_225              225 // unused
#define COMMON_FLG_226              226 // unused
#define COMMON_FLG_227              227 // unused
#define COMMON_FLG_228              228 // unused
#define COMMON_FLG_229              229 // unused
#define COMMON_FLG_230              230 // unused
#define COMMON_FLG_231              231 // unused
#define COMMON_FLG_232              232 // unused
#define COMMON_FLG_233              233 // unused
#define COMMON_FLG_234              234 // unused
#define COMMON_FLG_235              235 // unused
#define COMMON_FLG_236              236 // unused
#define COMMON_FLG_237              237 // unused
#define COMMON_FLG_238              238 // unused
#define COMMON_FLG_239              239 // unused
#define COMMON_FLG_240              240 // unused
#define COMMON_FLG_241              241 // unused
#define COMMON_FLG_242              242 // unused
#define COMMON_FLG_243              243 // unused
#define COMMON_FLG_244              244 // unused
#define COMMON_FLG_245              245 // unused
#define COMMON_FLG_246              246 // unused
#define COMMON_FLG_247              247 // unused
#define COMMON_FLG_248              248 // unused
#define COMMON_FLG_249              249 // unused
#define COMMON_FLG_250              250 // unused
#define COMMON_FLG_251              251 // unused
#define COMMON_FLG_252              252 // Bgm_unlock_ck has patched the BGM table (set when more than 6 of ITEM_FLG_248-255 are on)
#define COMMON_FLG_253              253 // unused
#define COMMON_FLG_254              254 // EB: set by GAME.C right after it starts the pEx_battle task (only while clear); MEM_CARD.C tests it in a loaded save while SYS_EX_BATTLE is set
#define COMMON_FLG_255              255 // shows a model part of player Id 15 and enemies 0x45/0x4F; story scripts set it in rooms 113 (Leon), 114 and clear it in 10E, 113, 604; EB: set on room load while the room's Map_flg bit is clear

#endif      // FLAG_COMMON_H
