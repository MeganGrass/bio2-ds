/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_SCENARIO.H
 */

#ifndef FLAG_SCENARIO_H
#define FLAG_SCENARIO_H

// G.SaveData.Scenario_flg bit numbers for Flg_ck/Flg_on/Flg_off and script opcodes (0 = top bit of the first word); rooms named as RDT files (A-G: Extreme Battle sets)

#define SCENARIO_FLG_0              0   // room 21B scene (Claire) where she meets Chief Irons; tested by 21B
#define SCENARIO_FLG_1              1   // room 21B (Claire): button below the picture pushed; the three stones can be used
#define SCENARIO_FLG_2              2   // room 21B (Claire): Eagle Stone (item 58) placed; with bits 3 and 4, all stones in place
#define SCENARIO_FLG_3              3   // room 21B (Claire): Serpent Stone (item 54) placed
#define SCENARIO_FLG_4              4   // room 21B (Claire): Jaguar Stone (item 55) placed
#define SCENARIO_FLG_5              5   // Irons' confrontation scene in room 300 (Claire); room 300 tests it to choose enemies and events
#define SCENARIO_FLG_6              6   // room 21B scene (Claire) where she finds Sherry again; tested by 21B
#define SCENARIO_FLG_7              7   // room 21B scene (Claire) where she tells Sherry to wait; tested by 21B
#define SCENARIO_FLG_8              8   // room 21B scene (Claire) where she says she found a way out (scenario A: calls Leon); tested by 21B
#define SCENARIO_FLG_9              9   // voiced scene of room 308 (Claire, scenario A); tested there so it plays once
#define SCENARIO_FLG_10             10  // room 21B (Claire): elevator message first shown; while clear, 21B puts it on the elevator
#define SCENARIO_FLG_11             11  // event of room 300 (Claire, scenario B) after SCENARIO_FLG_5; picks between two events
#define SCENARIO_FLG_12             12  // one-time voiced event of room 21B (Claire), started on entry while SCENARIO_FLG_64 is set
#define SCENARIO_FLG_13             13  // one-time voiced event of room 606 (Claire, scenario B); tested so it is not placed again
#define SCENARIO_FLG_14             14  // unused
#define SCENARIO_FLG_15             15  // unused
#define SCENARIO_FLG_16             16  // unused
#define SCENARIO_FLG_17             17  // unused
#define SCENARIO_FLG_18             18  // unused
#define SCENARIO_FLG_19             19  // unused
#define SCENARIO_FLG_20             20  // unused
#define SCENARIO_FLG_21             21  // unused
#define SCENARIO_FLG_22             22  // unused
#define SCENARIO_FLG_23             23  // unused
#define SCENARIO_FLG_24             24  // unused
#define SCENARIO_FLG_25             25  // unused
#define SCENARIO_FLG_26             26  // unused
#define SCENARIO_FLG_27             27  // unused
#define SCENARIO_FLG_28             28  // unused
#define SCENARIO_FLG_29             29  // unused
#define SCENARIO_FLG_30             30  // unused
#define SCENARIO_FLG_31             31  // unused

#define SCENARIO_FLG_32             32  // one-time voiced event of room 10A (Claire), placed while COMMON_FLG_0 is set; tested by 10A
#define SCENARIO_FLG_33             33  // Claire: room 209 broken lock opened with the lockpick. Leon: room 216 scene where he meets Ada
#define SCENARIO_FLG_34             34  // first entry to room 400 (Claire), which starts a scene; 21B places Sherry while SCENARIO_FLG_8 is set and this is clear
#define SCENARIO_FLG_35             35  // room 408 scene with Annette (Claire, scenario B), who stays there unconscious; cleared by rooms 405 and 40A (Claire)
#define SCENARIO_FLG_36             36  // end of room 60C scene (Leon) and room 40C scene (Claire); tested by 606, 60B, 60C, 611; Easy Mode: disc 1 Rookie page count
#define SCENARIO_FLG_37             37  // room 208 old-gun scene (Claire) and room 410 scene where Ada treats Leon (scenario B); each tested so it happens once
#define SCENARIO_FLG_38             38  // unused
#define SCENARIO_FLG_39             39  // unused
#define SCENARIO_FLG_40             40  // unused
#define SCENARIO_FLG_41             41  // unused
#define SCENARIO_FLG_42             42  // unused
#define SCENARIO_FLG_43             43  // unused
#define SCENARIO_FLG_44             44  // unused
#define SCENARIO_FLG_45             45  // unused
#define SCENARIO_FLG_46             46  // unused
#define SCENARIO_FLG_47             47  // unused
#define SCENARIO_FLG_48             48  // unused
#define SCENARIO_FLG_49             49  // unused
#define SCENARIO_FLG_50             50  // unused
#define SCENARIO_FLG_51             51  // unused
#define SCENARIO_FLG_52             52  // unused
#define SCENARIO_FLG_53             53  // unused
#define SCENARIO_FLG_54             54  // unused
#define SCENARIO_FLG_55             55  // unused
#define SCENARIO_FLG_56             56  // unused
#define SCENARIO_FLG_57             57  // unused
#define SCENARIO_FLG_58             58  // unused
#define SCENARIO_FLG_59             59  // unused
#define SCENARIO_FLG_60             60  // unused
#define SCENARIO_FLG_61             61  // unused
#define SCENARIO_FLG_62             62  // unused
#define SCENARIO_FLG_63             63  // unused

#define SCENARIO_FLG_64             64  // room 10E scene where Claire meets Sherry, and room 301 scene where Leon talks to Ben; tested by 10E, 21B, 301
#define SCENARIO_FLG_65             65  // Leon: room 301 scene of Ben's death. Claire: one-time event of room 10E at camera cut 1 or 8
#define SCENARIO_FLG_66             66  // Leon: room 219 scene; room 301 then plays Ben's death while SCENARIO_FLG_65 is clear. Claire: room 614 scene with Annette
#define SCENARIO_FLG_67             67  // Leon: first entry to room 219. Claire: room 614 self-destruct scene; tested by 612, 614; Easy Mode: disc 2 Rookie page count
#define SCENARIO_FLG_68             68  // Leon: room 301 after Ben's manhole line replayed once. Claire: room 614 (scenario A), a one-time sound played once
#define SCENARIO_FLG_69             69  // unused
#define SCENARIO_FLG_70             70  // unused
#define SCENARIO_FLG_71             71  // unused
#define SCENARIO_FLG_72             72  // unused
#define SCENARIO_FLG_73             73  // unused
#define SCENARIO_FLG_74             74  // unused
#define SCENARIO_FLG_75             75  // unused
#define SCENARIO_FLG_76             76  // unused
#define SCENARIO_FLG_77             77  // unused
#define SCENARIO_FLG_78             78  // unused
#define SCENARIO_FLG_79             79  // unused
#define SCENARIO_FLG_80             80  // room 30B (Leon, scenario B): Ada picks up what Sherry dropped; shows an extra model part of Ada (PLAYER.C, SPL.C)
#define SCENARIO_FLG_81             81  // unused
#define SCENARIO_FLG_82             82  // unused
#define SCENARIO_FLG_83             83  // unused
#define SCENARIO_FLG_84             84  // unused
#define SCENARIO_FLG_85             85  // unused
#define SCENARIO_FLG_86             86  // unused
#define SCENARIO_FLG_87             87  // unused
#define SCENARIO_FLG_88             88  // unused
#define SCENARIO_FLG_89             89  // unused
#define SCENARIO_FLG_90             90  // unused
#define SCENARIO_FLG_91             91  // unused
#define SCENARIO_FLG_92             92  // unused
#define SCENARIO_FLG_93             93  // unused
#define SCENARIO_FLG_94             94  // unused
#define SCENARIO_FLG_95             95  // unused

#define SCENARIO_FLG_96             96  // unused
#define SCENARIO_FLG_97             97  // room 304 scene between Leon and Ada, tested so it plays once; cleared by 304 while COMMON_FLG_254 is set
#define SCENARIO_FLG_98             98  // room 219 scene (Leon) that also sets SCENARIO_FLG_66; entering from room 111 then only shakes the room; cleared by 219 while COMMON_FLG_254 is set
#define SCENARIO_FLG_99             99  // scene of room 30A (Claire); while clear, 30A shows the go-back-for-Sherry message or sets up the scene; cleared by 30A while COMMON_FLG_254 is set
#define SCENARIO_FLG_100            100 // room 115 scene (Claire) at the door once ITEM_FLG_20 and ITEM_FLG_104 are set; tested by 115
#define SCENARIO_FLG_101            101 // room 303 (Leon): Bishop Plug (item 59) inserted; with bits 102-104 set, the lock is released
#define SCENARIO_FLG_102            102 // room 303 (Leon): Rook Plug (item 60) inserted
#define SCENARIO_FLG_103            103 // room 303 (Leon): Knight Plug (item 61) inserted
#define SCENARIO_FLG_104            104 // room 303 (Leon): King Plug (item 62) inserted
#define SCENARIO_FLG_105            105 // unused
#define SCENARIO_FLG_106            106 // room 602 scene (Leon, scenario B) where Annette says Ada is a spy; tested there so it plays once
#define SCENARIO_FLG_107            107 // set by room 304 (Leon) scripts while STAT_SUB_PLAYER is cleared there; no C code tests it
#define SCENARIO_FLG_108            108 // unused
#define SCENARIO_FLG_109            109 // unused
#define SCENARIO_FLG_110            110 // unused
#define SCENARIO_FLG_111            111 // unused
#define SCENARIO_FLG_112            112 // unused
#define SCENARIO_FLG_113            113 // unused
#define SCENARIO_FLG_114            114 // unused
#define SCENARIO_FLG_115            115 // unused
#define SCENARIO_FLG_116            116 // unused
#define SCENARIO_FLG_117            117 // unused
#define SCENARIO_FLG_118            118 // unused
#define SCENARIO_FLG_119            119 // unused
#define SCENARIO_FLG_120            120 // unused
#define SCENARIO_FLG_121            121 // unused
#define SCENARIO_FLG_122            122 // unused
#define SCENARIO_FLG_123            123 // unused
#define SCENARIO_FLG_124            124 // unused
#define SCENARIO_FLG_125            125 // unused
#define SCENARIO_FLG_126            126 // unused
#define SCENARIO_FLG_127            127 // unused

#define SCENARIO_FLG_128            128 // room 303 (Leon) or 30D (Claire) while SCENARIO_FLG_129 is clear; 30B (Leon) or 307 (Claire) then starts the first partner scene
#define SCENARIO_FLG_129            129 // first partner scene: Sherry's in room 307 (Claire), Ada's in 30B (Leon); tested by 303, 307, 30B, 30D
#define SCENARIO_FLG_130            130 // room 305 event that returns control from the partner (CHG_PL 0 or 1); tested by 305, 307, 30B
#define SCENARIO_FLG_131            131 // second partner scene in room 307 (Claire) or 30B (Leon); tested so it plays once
#define SCENARIO_FLG_132            132 // room 612 scene (Claire, scenario A) calling Leon from the monitor room; room 607 then shows the Sherry-is-missing message
#define SCENARIO_FLG_133            133 // room 612 scene with Annette (Claire, scenario B); tested so it is set up once
#define SCENARIO_FLG_134            134 // room 612 entry (Claire, scenario B) when the Annette scene is set up; while set, one event area shows a message instead
#define SCENARIO_FLG_135            135 // unused
#define SCENARIO_FLG_136            136 // unused
#define SCENARIO_FLG_137            137 // unused
#define SCENARIO_FLG_138            138 // unused
#define SCENARIO_FLG_139            139 // unused
#define SCENARIO_FLG_140            140 // unused
#define SCENARIO_FLG_141            141 // unused
#define SCENARIO_FLG_142            142 // unused
#define SCENARIO_FLG_143            143 // unused
#define SCENARIO_FLG_144            144 // unused
#define SCENARIO_FLG_145            145 // unused
#define SCENARIO_FLG_146            146 // unused
#define SCENARIO_FLG_147            147 // unused
#define SCENARIO_FLG_148            148 // unused
#define SCENARIO_FLG_149            149 // unused
#define SCENARIO_FLG_150            150 // unused
#define SCENARIO_FLG_151            151 // unused
#define SCENARIO_FLG_152            152 // unused
#define SCENARIO_FLG_153            153 // unused
#define SCENARIO_FLG_154            154 // unused
#define SCENARIO_FLG_155            155 // unused
#define SCENARIO_FLG_156            156 // unused
#define SCENARIO_FLG_157            157 // unused
#define SCENARIO_FLG_158            158 // unused
#define SCENARIO_FLG_159            159 // unused

#define SCENARIO_FLG_160            160 // room 610 (Leon) once ITEM_FLG2_14 is set: the room's BGM table entry is replaced; tested so this is done once
#define SCENARIO_FLG_161            161 // room 60C scene (Leon); no C code tests it
#define SCENARIO_FLG_162            162 // room 611 scene (Leon); STATUS.C tests it to put the lighter (ITEM_47) in inventory slot 10 (not compiled on disc 2)
#define SCENARIO_FLG_163            163 // unused
#define SCENARIO_FLG_164            164 // unused
#define SCENARIO_FLG_165            165 // unused
#define SCENARIO_FLG_166            166 // unused
#define SCENARIO_FLG_167            167 // unused
#define SCENARIO_FLG_168            168 // unused
#define SCENARIO_FLG_169            169 // unused
#define SCENARIO_FLG_170            170 // unused
#define SCENARIO_FLG_171            171 // unused
#define SCENARIO_FLG_172            172 // unused
#define SCENARIO_FLG_173            173 // unused
#define SCENARIO_FLG_174            174 // unused
#define SCENARIO_FLG_175            175 // unused
#define SCENARIO_FLG_176            176 // unused
#define SCENARIO_FLG_177            177 // unused
#define SCENARIO_FLG_178            178 // unused
#define SCENARIO_FLG_179            179 // unused
#define SCENARIO_FLG_180            180 // unused
#define SCENARIO_FLG_181            181 // unused
#define SCENARIO_FLG_182            182 // unused
#define SCENARIO_FLG_183            183 // unused
#define SCENARIO_FLG_184            184 // unused
#define SCENARIO_FLG_185            185 // unused
#define SCENARIO_FLG_186            186 // unused
#define SCENARIO_FLG_187            187 // unused
#define SCENARIO_FLG_188            188 // unused
#define SCENARIO_FLG_189            189 // unused
#define SCENARIO_FLG_190            190 // unused
#define SCENARIO_FLG_191            191 // unused

#define SCENARIO_FLG_192            192 // after the sky tram scene of room 500 (Leon) and when its control panel is used in room 40E (Claire, scenario B); tested by 40E, 500
#define SCENARIO_FLG_193            193 // room 607 scene (Leon, scenario B) taking Sherry to Claire; room 601 tests it for its elevator events and messages
#define SCENARIO_FLG_194            194 // unused
#define SCENARIO_FLG_195            195 // unused
#define SCENARIO_FLG_196            196 // unused
#define SCENARIO_FLG_197            197 // unused
#define SCENARIO_FLG_198            198 // unused
#define SCENARIO_FLG_199            199 // unused
#define SCENARIO_FLG_200            200 // unused
#define SCENARIO_FLG_201            201 // unused
#define SCENARIO_FLG_202            202 // unused
#define SCENARIO_FLG_203            203 // unused
#define SCENARIO_FLG_204            204 // unused
#define SCENARIO_FLG_205            205 // unused
#define SCENARIO_FLG_206            206 // unused
#define SCENARIO_FLG_207            207 // unused
#define SCENARIO_FLG_208            208 // unused
#define SCENARIO_FLG_209            209 // unused
#define SCENARIO_FLG_210            210 // unused
#define SCENARIO_FLG_211            211 // unused
#define SCENARIO_FLG_212            212 // unused
#define SCENARIO_FLG_213            213 // unused
#define SCENARIO_FLG_214            214 // unused
#define SCENARIO_FLG_215            215 // unused
#define SCENARIO_FLG_216            216 // unused
#define SCENARIO_FLG_217            217 // unused
#define SCENARIO_FLG_218            218 // unused
#define SCENARIO_FLG_219            219 // unused
#define SCENARIO_FLG_220            220 // unused
#define SCENARIO_FLG_221            221 // unused
#define SCENARIO_FLG_222            222 // unused
#define SCENARIO_FLG_223            223 // unused

#define SCENARIO_FLG_224            224 // unused
#define SCENARIO_FLG_225            225 // unused
#define SCENARIO_FLG_226            226 // unused
#define SCENARIO_FLG_227            227 // unused
#define SCENARIO_FLG_228            228 // unused
#define SCENARIO_FLG_229            229 // unused
#define SCENARIO_FLG_230            230 // unused
#define SCENARIO_FLG_231            231 // unused
#define SCENARIO_FLG_232            232 // unused
#define SCENARIO_FLG_233            233 // unused
#define SCENARIO_FLG_234            234 // unused
#define SCENARIO_FLG_235            235 // unused
#define SCENARIO_FLG_236            236 // unused
#define SCENARIO_FLG_237            237 // unused
#define SCENARIO_FLG_238            238 // unused
#define SCENARIO_FLG_239            239 // unused
#define SCENARIO_FLG_240            240 // unused
#define SCENARIO_FLG_241            241 // unused
#define SCENARIO_FLG_242            242 // unused
#define SCENARIO_FLG_243            243 // unused
#define SCENARIO_FLG_244            244 // unused
#define SCENARIO_FLG_245            245 // unused
#define SCENARIO_FLG_246            246 // unused
#define SCENARIO_FLG_247            247 // unused
#define SCENARIO_FLG_248            248 // unused
#define SCENARIO_FLG_249            249 // unused
#define SCENARIO_FLG_250            250 // unused
#define SCENARIO_FLG_251            251 // unused
#define SCENARIO_FLG_252            252 // unused
#define SCENARIO_FLG_253            253 // unused
#define SCENARIO_FLG_254            254 // unused
#define SCENARIO_FLG_255            255 // unused

#endif     // FLAG_SCENARIO_H
