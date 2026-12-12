/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_ITEM.H
 */

#ifndef FLAG_ITEM_H
#define FLAG_ITEM_H

#define BombFlag(Item_flg)          (*(UCHAR*)&(Item_flg)[7])  // bits 248-255 of Item_flg or Ex_item_flg: the eight EB bomb bits

#define BOMB_FLG_ALL                0xFF  // BombFlag with all eight set: no bomb left

#define ITEM_FLG_0                  0   // Item_flg (bank FLAG_ITEM), Stage_no 0-3, Ex_item_flg alike; set once the pickup is gone; EB = Extreme Battle; room 101: H. Gun Bullets; room 204: Knife; EB room B02: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG_1                  1   // room 101: H. Gun Bullets; EB room B02: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG_2                  2   // room 21B: H. Gun Bullets (Leon)
#define ITEM_FLG_3                  3   // room 204: H. Gun Bullets
#define ITEM_FLG_4                  4   // room 105: Cabin Key; EB room A1A: H. Gun Bullets
#define ITEM_FLG_5                  5   // set by the script of room 202; only the scan of all item bits in room 103 reads it
#define ITEM_FLG_6                  6   // unused
#define ITEM_FLG_7                  7   // room 106: Ink Ribbon
#define ITEM_FLG_8                  8   // room 106: Valve Handle; EB room B0E: Bow Gun Bolts / Flame Rounds / Shotgun Shells
#define ITEM_FLG_9                  9   // room 106: H. Gun Bullets; EB room B0E: Bow Gun Bolts / Flame Rounds / Shotgun Shells
#define ITEM_FLG_10                 10  // unused
#define ITEM_FLG_11                 11  // room 106: Bow Gun (Claire); EB room D03: G. Rounds / H. Gun Bullets
#define ITEM_FLG_12                 12  // room 21B: Precinct Key (Claire)
#define ITEM_FLG_13                 13  // room 109: H. Gun Bullets; EB room D03: G. Rounds / H. Gun Bullets
#define ITEM_FLG_14                 14  // unused
#define ITEM_FLG_15                 15  // room 101: Bow Gun / Shotgun; EB room D01: Blue Herb
#define ITEM_FLG_16                 16  // EB room D01: Blue Herb
#define ITEM_FLG_17                 17  // room 110: Unicorn Medal; EB room D01: Green Herb
#define ITEM_FLG_18                 18  // room 113: Flame Rounds / H. Gun Bullets / H. Gun Parts; EB room D01: Green Herb
#define ITEM_FLG_19                 19  // room 206: document file 4; EB room D01: Green Herb
#define ITEM_FLG_20                 20  // room 115: document file 0; EB room D01: Acid Rounds / Bow Gun Bolts / M. Bullets / Shotgun Shells; room 114 tests it
#define ITEM_FLG_21                 21  // room 112: Bishop Plug / Serpent Stone; EB room D01: Acid Rounds / Bow Gun Bolts / M. Bullets / Shotgun Shells
#define ITEM_FLG_22                 22  // room 112: Red Herb; EB room D08: Bow Gun Bolts / G. Rounds / Shotgun Parts / Shotgun Shells
#define ITEM_FLG_23                 23  // EB room D08: Bow Gun Bolts / G. Rounds / Shotgun Shells
#define ITEM_FLG_24                 24  // room 213: Flame Rounds / H. Gun Bullets; EB room D09: R. Launcher
#define ITEM_FLG_25                 25  // room 208: document file 9; EB room A0B: G. Rounds / H. Gun Bullets
#define ITEM_FLG_26                 26  // EB room A0B: G. Rounds / H. Gun Bullets
#define ITEM_FLG_27                 27  // room 20F: Green Herb; EB room B00: Bow Gun Bolts / G. Rounds / M. Bullets / Shotgun Shells
#define ITEM_FLG_28                 28  // room 206: H. Gun Bullets
#define ITEM_FLG_29                 29  // room 21A: Crank / Red Herb; EB room B03: G. Rounds / H. Gun Bullets
#define ITEM_FLG_30                 30  // room 113: Precinct Key (Leon); EB room B15: G. Rounds / H. Gun Bullets
#define ITEM_FLG_31                 31  // room 206: Red Jewel; EB room B15: G. Rounds / H. Gun Bullets
#define ITEM_FLG_32                 32  // room 10C: Red Jewel; EB room B15: H. Gun Bullets
#define ITEM_FLG_33                 33  // room 20A: Green Herb; EB room B15: H. Gun Bullets
#define ITEM_FLG_34                 34  // room 203: H. Gun Bullets (Leon)
#define ITEM_FLG_35                 35  // room 203: Ink Ribbon; EB room A06: Red Herb
#define ITEM_FLG_36                 36  // room 203: F. Aid Spray (Leon)
#define ITEM_FLG_37                 37  // room 10F: document file 7
#define ITEM_FLG_38                 38  // room 10F: Small Key (Leon); EB room B1B: Bow Gun Bolts / Flame Rounds / M. Bullets / Shotgun Shells
#define ITEM_FLG_39                 39  // rooms 10F and 203: Lighter (Claire); EB room B1B: Bow Gun Bolts / Flame Rounds / M. Bullets / Shotgun Shells
#define ITEM_FLG_40                 40  // room 115: F. Aid Spray (Leon); EB room A12: G. Rounds / H. Gun Bullets
#define ITEM_FLG_41                 41  // EB room A12: G. Rounds / H. Gun Bullets
#define ITEM_FLG_42                 42  // EB room A12: G. Rounds / H. Gun Bullets
#define ITEM_FLG_43                 43  // room 115: document file 1 (Claire); EB room A12: G. Rounds / H. Gun Bullets
#define ITEM_FLG_44                 44  // room 301: document file 6 (Leon); EB room A12: H. Gun Bullets
#define ITEM_FLG_45                 45  // room 40C: Wolf Medal (Claire); EB room A12: H. Gun Bullets
#define ITEM_FLG_46                 46  // room 204: Green Herb
#define ITEM_FLG_47                 47  // room 21B: document file 5 (Claire); EB room B13: Green Herb
#define ITEM_FLG_48                 48  // room 20B: H. Gun Bullets; EB room B13: Green Herb
#define ITEM_FLG_49                 49  // EB room B13: Green Herb
#define ITEM_FLG_50                 50  // room 215: Red Card Key; EB room B0E: Acid Rounds / Bow Gun Bolts / H. Gun Bullets / Shotgun Shells
#define ITEM_FLG_51                 51  // room 403: Flame Rounds / Ink Ribbon; EB room B0E: Acid Rounds / Bow Gun Bolts / H. Gun Bullets / Shotgun Shells
#define ITEM_FLG_52                 52  // room 403: F. Aid Spray (Leon)
#define ITEM_FLG_53                 53  // room 403: Green Herb (Claire); EB room A13: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG_54                 54  // unused
#define ITEM_FLG_55                 55  // room 111: Blue Stone / Knight Plug; EB room B00: Bow Gun Bolts / G. Rounds / Shotgun Shells; room 21B tests it
#define ITEM_FLG_56                 56  // room 20E: Eagle Stone / Rook Plug; tested by the script of room 20E (scenario A; see COMMON_FLG_69 in FLAG_COMMON.H)
#define ITEM_FLG_57                 57  // room 116: Green Herb; EB room A0B: H. Gun Bullets
#define ITEM_FLG_58                 58  // room 116: Green Herb; EB room A0B: H. Gun Bullets
#define ITEM_FLG_59                 59  // room 116: Green Herb
#define ITEM_FLG_60                 60  // room 20E: Small Key
#define ITEM_FLG_61                 61  // room 20E: H. Gun Bullets; EB room A12: H. Gun Bullets
#define ITEM_FLG_62                 62  // room 214: S. Machine Gun; EB room A12: H. Gun Bullets; tested by the scripts of rooms 401 and 60F
#define ITEM_FLG_63                 63  // side pack taken (rooms 214, 60F set it): Max_item_num becomes 10; room 410 (Leon) tests it
#define ITEM_FLG_64                 64  // room 214: H. Gun Bullets (Leon); EB room B14: Flame Rounds / H. Gun Bullets / M. Bullets
#define ITEM_FLG_65                 65  // room 214: Acid Rounds / Bow Gun Bolts / H. Gun Bullets; EB room B14: Acid Rounds / H. Gun Bullets / M. Bullets
#define ITEM_FLG_66                 66  // EB room B14: Flame Rounds / H. Gun Bullets / Shotgun Shells
#define ITEM_FLG_67                 67  // room 214: H. Gun Bullets (Claire); EB room B14: Acid Rounds / H. Gun Bullets / Shotgun Shells
#define ITEM_FLG_68                 68  // room 214: H. Gun Bullets / M. Bullets / Shotgun Shells; EB room D05: G. Rounds / H. Gun Bullets
#define ITEM_FLG_69                 69  // room 209: Film; EB room D05: G. Rounds / H. Gun Bullets
#define ITEM_FLG_70                 70  // room 209: Film; EB room B13: Green Herb
#define ITEM_FLG_71                 71  // room 209: Shotgun Shells (Leon); EB room B13: Green Herb
#define ITEM_FLG_72                 72  // room 209: Bow Gun Bolts (Claire); EB room B13: Green Herb
#define ITEM_FLG_73                 73  // room 209: Plastic Bomb (Claire); EB room B0B: G. Rounds / H. Gun Bullets; tested by the script of room 202
#define ITEM_FLG_74                 74  // room 20B: H. Gun Bullets; EB room B0B: G. Rounds / H. Gun Bullets
#define ITEM_FLG_75                 75  // EB room B0B: G. Rounds / H. Gun Bullets
#define ITEM_FLG_76                 76  // EB room B0B: H. Gun Bullets
#define ITEM_FLG_77                 77  // EB room B0B: H. Gun Bullets
#define ITEM_FLG_78                 78  // room 20B: Shotgun Shells (Leon); EB room B0B: H. Gun Bullets
#define ITEM_FLG_79                 79  // room 20B: Acid Rounds (Claire)
#define ITEM_FLG_80                 80  // EB room B08: Green Herb
#define ITEM_FLG_81                 81  // room 20B: Green Herb; EB room B08: Green Herb
#define ITEM_FLG_82                 82  // room 20B: Valve Handle; EB room B08: Green Herb
#define ITEM_FLG_83                 83  // EB room B09: Bow Gun Bolts / Flame Rounds / M. Bullets / Shotgun Shells; tested and set by the script of room 20B
#define ITEM_FLG_84                 84  // room 20B: Ink Ribbon; EB room B09: Bow Gun Bolts / Flame Rounds / M. Bullets / Magnum Parts / Shotgun Shells
#define ITEM_FLG_85                 85  // room 210: Acid Rounds / M. Bullets / Magnum; EB room D0D: Green Herb
#define ITEM_FLG_86                 86  // EB room D0D: Green Herb
#define ITEM_FLG_87                 87  // room 210: Shotgun Shells (Leon); EB room A0F: Green Herb
#define ITEM_FLG_88                 88  // EB room A0F: Green Herb
#define ITEM_FLG_89                 89  // EB room A0F: Green Herb
#define ITEM_FLG_90                 90  // EB room A13: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG_91                 91  // room 210: document file 15; EB room B03: G. Rounds / H. Gun Bullets
#define ITEM_FLG_92                 92  // room 201: F. Aid Spray / H. Gun Bullets / Shotgun Shells; EB room B03: G. Rounds / H. Gun Bullets
#define ITEM_FLG_93                 93  // room 200: Precinct Key; EB room B03: H. Gun Bullets; also tested by the script of room 114
#define ITEM_FLG_94                 94  // room 201: document file 3; EB room B03: H. Gun Bullets
#define ITEM_FLG_95                 95  // room 10B: King Plug (Leon); EB room B03: H. Gun Bullets
#define ITEM_FLG_96                 96  // room 10B: Blue Stone (Claire); EB room C0C: Bow Gun Bolts / G. Rounds / Shotgun Shells
#define ITEM_FLG_97                 97  // room 10B: Precinct Key; EB room C0C: Bow Gun Bolts / G. Rounds / Shotgun Shells
#define ITEM_FLG_98                 98  // room 10B: Blue Card Key; EB room C0D: Red Herb
#define ITEM_FLG_99                 99  // room 10B: Shotgun Shells (Leon); EB room C0D: Red Herb
#define ITEM_FLG_100                100 // EB room C00: Bow Gun Bolts / G. Rounds / Shotgun Shells
#define ITEM_FLG_101                101 // room 115: H. Gun Bullets; EB room D03: H. Gun Bullets
#define ITEM_FLG_102                102 // EB room D03: Bow Gun Bolts / Flame Rounds / Shotgun Shells
#define ITEM_FLG_103                103 // room 115: Bow Gun / G. Launcher / Magnum / Shotgun; EB room D03: Bow Gun Bolts / Flame Rounds / Shotgun Shells
#define ITEM_FLG_104                104 // room 115: Precinct Key / Unicorn Medal; EB room D03: Red Herb
#define ITEM_FLG_105                105 // room 10E: document file 8; EB room D03: Red Herb
#define ITEM_FLG_106                106 // room 10E: Crank / F. Aid Spray / H. Gun Bullets; EB room C00: Bow Gun Bolts / G. Rounds / Shotgun Shells; room 10D tests it
#define ITEM_FLG_107                107 // unused
#define ITEM_FLG_108                108 // room 20D: G. Cogwheel; EB room B14: Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG_109                109 // room 20D: Film; EB room A06: Red Herb
#define ITEM_FLG_110                110 // room 20E: F. Aid Spray; EB room D05: H. Gun Bullets; room 20E tests it (scenario B, see COMMON_FLG_69)
#define ITEM_FLG_111                111 // room 202: document file 2; EB room B14: Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG_112                112 // unused
#define ITEM_FLG_113                113 // room 202: Detonator / Precinct Key; tested by the script of room 209
#define ITEM_FLG_114                114 // room 202: Green Herb
#define ITEM_FLG_115                115 // room 202: H. Gun Bullets
#define ITEM_FLG_116                116 // room 202: H. Gun Bullets
#define ITEM_FLG_117                117 // room 219: Film / H. Gun Bullets
#define ITEM_FLG_118                118 // room 301: Bow Gun Bolts / Manhole Opener
#define ITEM_FLG_119                119 // room 306: Precinct Key; tested by rooms 110, 112, 204, 205, 207, 20F, 211, 216, 219, 305; set by rooms 110 and 305
#define ITEM_FLG_120                120 // unused
#define ITEM_FLG_121                121 // unused
#define ITEM_FLG_122                122 // unused
#define ITEM_FLG_123                123 // unused
#define ITEM_FLG_124                124 // room 307: Precinct Key (Claire); room 30B: Precinct Key (Leon); tested by the script of room 216
#define ITEM_FLG_125                125 // room 208: document file 11
#define ITEM_FLG_126                126 // room 208: document file 12
#define ITEM_FLG_127                127 // room 208: document file 13
#define ITEM_FLG_128                128 // room 401: Ink Ribbon
#define ITEM_FLG_129                129 // room 401: F. Aid Spray / H. Gun Bullets / M.G. Bullets
#define ITEM_FLG_130                130 // room 401: H. Gun Bullets
#define ITEM_FLG_131                131 // room 401: G. Rounds / Shotgun Shells
#define ITEM_FLG_132                132 // room 401: document file 18 (Claire)
#define ITEM_FLG_133                133 // unused
#define ITEM_FLG_134                134 // room 30C: Blue Herb
#define ITEM_FLG_135                135 // room 21A: Blue Herb
#define ITEM_FLG_136                136 // room 301: Blue Herb
#define ITEM_FLG_137                137 // event of room 306, set and tested by its script
#define ITEM_FLG_138                138 // unused
#define ITEM_FLG_139                139 // room 10F: Ink Ribbon
#define ITEM_FLG_140                140 // room 30C: Ink Ribbon (Leon); room 30D: Ink Ribbon (Claire)
#define ITEM_FLG_141                141 // room 208: Ink Ribbon
#define ITEM_FLG_142                142 // room 212: Red Herb
#define ITEM_FLG_143                143 // room 20F: Acid Rounds / Shotgun Shells
#define ITEM_FLG_144                144 // room 216: Green Herb
#define ITEM_FLG_145                145 // room 113: H. Gun Bullets / Shotgun Shells
#define ITEM_FLG_146                146 // room 109: Green Herb
#define ITEM_FLG_147                147 // unused
#define ITEM_FLG_148                148 // room 207: Green Herb
#define ITEM_FLG_149                149 // room 408: Green Herb
#define ITEM_FLG_150                150 // room 408: Green Herb
#define ITEM_FLG_151                151 // unused
#define ITEM_FLG_152                152 // room 200: G. Launcher / H. Gun Bullets / Shotgun
#define ITEM_FLG_153                153 // room 203: document file 14
#define ITEM_FLG_154                154 // room 102: H. Gun Bullets
#define ITEM_FLG_155                155 // unused
#define ITEM_FLG_156                156 // room 103: Special Key; a scenario A clear with it clear sets ZAPPING_EVENT_18, tested by a scenario B clear
#define ITEM_FLG_157                157 // room 10F: H. Gun Bullets
#define ITEM_FLG_158                158 // room 208: Colt S.A.A.
#define ITEM_FLG_159                159 // room 208: Film
#define ITEM_FLG_160                160 // room 208: document file 19
#define ITEM_FLG_161                161 // room 118: H. Gun Bullets
#define ITEM_FLG_162                162 // event of room 404, set and tested by its script
#define ITEM_FLG_163                163 // unused
#define ITEM_FLG_164                164 // room 402: Blue Herb (Leon)
#define ITEM_FLG_165                165 // room 402: Blue Herb (Leon)
#define ITEM_FLG_166                166 // room 200: Ink Ribbon
#define ITEM_FLG_167                167 // room 207: Green Herb
#define ITEM_FLG_168                168 // room 401: Green Herb (Leon)
#define ITEM_FLG_169                169 // room 401: Bow Gun Bolts / M. Bullets
#define ITEM_FLG_170                170 // room 20C: Red Herb
#define ITEM_FLG_171                171 // room 20E: H. Gun Bullets
#define ITEM_FLG_172                172 // room 301: Green Herb
#define ITEM_FLG_173                173 // room 403: Green Herb / H. Gun Bullets
#define ITEM_FLG_174                174 // room 403: Green Herb (Claire)
#define ITEM_FLG_175                175 // room 403: G. Rounds / Shotgun Shells
#define ITEM_FLG_176                176 // room 403: H. Gun Bullets / M. Bullets
#define ITEM_FLG_177                177 // unused
#define ITEM_FLG_178                178 // room 401: Green Herb (Leon)
#define ITEM_FLG_179                179 // room 401: Green Herb (Leon)
#define ITEM_FLG_180                180 // room 410: F. Aid Spray
#define ITEM_FLG_181                181 // room 410: Ink Ribbon
#define ITEM_FLG_182                182 // room 410: Wolf Medal (Claire)
#define ITEM_FLG_183                183 // room 409: document file 17
#define ITEM_FLG_184                184 // room 409: Eagle Medal; tested by the scripts of rooms 405 and D05
#define ITEM_FLG_185                185 // room 408: Flame Rounds / Shotgun Shells
#define ITEM_FLG_186                186 // room 400: Blue Herb
#define ITEM_FLG_187                187 // room 400: Blue Herb
#define ITEM_FLG_188                188 // room 203: Crank
#define ITEM_FLG_189                189 // unused
#define ITEM_FLG_190                190 // room 405: Wolf Medal
#define ITEM_FLG_191                191 // room 405: Flame Rounds / Shotgun Shells / Small Key
#define ITEM_FLG_192                192 // room 403: document file 18 (Leon)
#define ITEM_FLG_193                193 // room 30B: G. Rounds / Shotgun Shells; tested by the script of room 307
#define ITEM_FLG_194                194 // room 307: G. Rounds / Shotgun Shells; tested by the script of room 30B
#define ITEM_FLG_195                195 // room 11A: H. Gun Bullets
#define ITEM_FLG_196                196 // unused
#define ITEM_FLG_197                197 // unused
#define ITEM_FLG_198                198 // unused
#define ITEM_FLG_199                199 // room 20E: Cord
#define ITEM_FLG_200                200 // room 21B: document file 16
#define ITEM_FLG_201                201 // room 300: Acid Rounds (Claire)
#define ITEM_FLG_202                202 // room 40E: H. Gun Bullets / Shotgun Shells
#define ITEM_FLG_203                203 // room 40E: Flame Rounds / H. Gun Bullets
#define ITEM_FLG_204                204 // room 117: G. Rounds (Claire)
#define ITEM_FLG_205                205 // room 109: H. Gun Bullets
#define ITEM_FLG_206                206 // room 10D: M. Bullets / Shotgun Shells
#define ITEM_FLG_207                207 // room 20C: Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG_208                208 // room 20D: H. Gun Bullets
#define ITEM_FLG_209                209 // room 115: Film
#define ITEM_FLG_210                210 // room 10C: H. Gun Bullets
#define ITEM_FLG_211                211 // room 103: Green Herb
#define ITEM_FLG_212                212 // unused
#define ITEM_FLG_213                213 // room 108: Acid Rounds / H. Gun Bullets / Shotgun Shells
#define ITEM_FLG_214                214 // room 408: Ink Ribbon
#define ITEM_FLG_215                215 // room 20D: F. Aid Spray
#define ITEM_FLG_216                216 // room 208: H. Gun Bullets
#define ITEM_FLG_217                217 // room 20B: Green Herb
#define ITEM_FLG_218                218 // room 20F: Green Herb
#define ITEM_FLG_219                219 // room 210: Ink Ribbon
#define ITEM_FLG_220                220 // room 10B: Ink Ribbon
#define ITEM_FLG_221                221 // room 211: H. Gun Bullets
#define ITEM_FLG_222                222 // unused
#define ITEM_FLG_223                223 // unused
#define ITEM_FLG_224                224 // unused
#define ITEM_FLG_225                225 // unused
#define ITEM_FLG_226                226 // unused
#define ITEM_FLG_227                227 // unused
#define ITEM_FLG_228                228 // unused
#define ITEM_FLG_229                229 // unused
#define ITEM_FLG_230                230 // unused
#define ITEM_FLG_231                231 // unused
#define ITEM_FLG_232                232 // unused
#define ITEM_FLG_233                233 // unused
#define ITEM_FLG_234                234 // unused
#define ITEM_FLG_235                235 // unused
#define ITEM_FLG_236                236 // unused
#define ITEM_FLG_237                237 // unused
#define ITEM_FLG_238                238 // unused
#define ITEM_FLG_239                239 // unused
#define ITEM_FLG_240                240 // unused
#define ITEM_FLG_241                241 // unused
#define ITEM_FLG_242                242 // unused
#define ITEM_FLG_243                243 // unused
#define ITEM_FLG_244                244 // unused
#define ITEM_FLG_245                245 // unused
#define ITEM_FLG_246                246 // unused
#define ITEM_FLG_247                247 // unused
#define ITEM_FLG_248                248 // EB room A05: Antivirus bomb (bomb bit)
#define ITEM_FLG_249                249 // room 202: Small Key (Leon); EB room A0E: Antivirus bomb (bomb bit)
#define ITEM_FLG_250                250 // EB room A11: Antivirus bomb (bomb bit)
#define ITEM_FLG_251                251 // EB room A15: Antivirus bomb (bomb bit)
#define ITEM_FLG_252                252 // EB room B06: Antivirus bomb (bomb bit)
#define ITEM_FLG_253                253 // room 213: Green Herb; EB room B0D: Antivirus bomb (bomb bit)
#define ITEM_FLG_254                254 // EB room B10: Antivirus bomb (bomb bit)
#define ITEM_FLG_255                255 // room 410: F. Aid Spray / Ink Ribbon; EB room C01: Antivirus bomb (bomb bit)

#define ITEM_FLG2_0                 0   // Item_flg2 (bank FLAG_ITEM_2), Stage_no 4 and up, Ex_item_flg2 alike; room 60E: Green Herb; EB room F03: Red Herb
#define ITEM_FLG2_1                 1   // room 60E: Green Herb; EB room F03: Red Herb
#define ITEM_FLG2_2                 2   // room 503: Flame Rounds / M. Bullets; EB room E02: Acid Rounds / Bow Gun Bolts / M. Bullets / Shotgun Shells
#define ITEM_FLG2_3                 3   // room 503: Acid Rounds / G. Rounds / Shotgun Shells; EB room E08: Bow Gun Bolts / Flame Rounds / Shotgun Shells
#define ITEM_FLG2_4                 4   // unused
#define ITEM_FLG2_5                 5   // EB room F0A: G. Rounds / H. Gun Bullets / H. Gun Parts
#define ITEM_FLG2_6                 6   // room 609: Ink Ribbon; EB room F0A: G. Rounds / H. Gun Bullets
#define ITEM_FLG2_7                 7   // EB room F04: S. Machine Gun
#define ITEM_FLG2_8                 8   // unused
#define ITEM_FLG2_9                 9   // room 507: C. Panel Key; EB room F09: Bow Gun Bolts / Flame Rounds / M. Bullets / Shotgun Shells; rooms 503 and 507 test it
#define ITEM_FLG2_10                10  // EB room F09: Bow Gun Bolts / Flame Rounds / M. Bullets / Shotgun Shells
#define ITEM_FLG2_11                11  // room 505: Flame Rounds / M. Bullets; EB room F13: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG2_12                12  // room 610: F. Aid Spray (Leon); EB room F13: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG2_13                13  // EB room F0D: G. Rounds / H. Gun Bullets
#define ITEM_FLG2_14                14  // room 610: MO disk; EB room F0D: G. Rounds / H. Gun Bullets; tested by the scripts of rooms 60C and 616
#define ITEM_FLG2_15                15  // room 610: Vaccine Cart (Claire); EB room F0D: H. Gun Bullets
#define ITEM_FLG2_16                16  // room 60C: G-virus (Leon); EB room F0D: H. Gun Bullets
#define ITEM_FLG2_17                17  // room 610: Base Vaccine (Claire); EB room F0A: H. Gun Bullets
#define ITEM_FLG2_18                18  // room 501: W. Box Key; EB room F10: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG2_19                19  // EB room F10: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG2_20                20  // room 604: Master Key (Leon); EB room F15: G. Rounds / H. Gun Bullets
#define ITEM_FLG2_21                21  // room 502: Shotgun Parts / Spark Shot; EB room F15: G. Rounds / H. Gun Bullets
#define ITEM_FLG2_22                22  // EB room F05: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG2_23                23  // room 505: C. Panel Key; EB room F05: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG2_24                24  // room 60D: Main Fuse; EB room F0F: Green Herb
#define ITEM_FLG2_25                25  // EB room F0F: Green Herb; event flag of rooms 504 and 506, set and tested by their scripts
#define ITEM_FLG2_26                26  // room 503: F. Aid Spray; EB room F0F: Green Herb
#define ITEM_FLG2_27                27  // room 607: Ink Ribbon; EB room F0F: Green Herb
#define ITEM_FLG2_28                28  // EB room F0F: Green Herb
#define ITEM_FLG2_29                29  // room 608: Master Key (Claire); EB room F0F: Green Herb; tested by the scripts of rooms 606 and 607
#define ITEM_FLG2_30                30  // room 60F: M.G. Bullets / S. Machine Gun; EB room F07: Green Herb
#define ITEM_FLG2_31                31  // EB room F07: Green Herb
#define ITEM_FLG2_32                32  // EB room E03: G. Rounds / H. Gun Bullets
#define ITEM_FLG2_33                33  // room 614: document file 20 (Claire); EB room E03: H. Gun Bullets
#define ITEM_FLG2_34                34  // room 701: Joint S Plug; EB room F07: Green Herb
#define ITEM_FLG2_35                35  // EB room F06: Blue Herb
#define ITEM_FLG2_36                36  // EB room F05: Acid Rounds / Bow Gun Bolts / Shotgun Shells
#define ITEM_FLG2_37                37  // room 609: G. Rounds / Shotgun Shells; EB room E02: Acid Rounds / Bow Gun Bolts / M. Bullets / Shotgun Shells
#define ITEM_FLG2_38                38  // room 609: G. Rounds / Shotgun Shells; EB room E08: Bow Gun Bolts / Flame Rounds / Shotgun Shells
#define ITEM_FLG2_39                39  // room 701: Joint N Plug; EB room F15: H. Gun Bullets
#define ITEM_FLG2_40                40  // room 702: R. Launcher; EB room F15: H. Gun Bullets
#define ITEM_FLG2_41                41  // room 615: G. Rounds / Magnum Parts; EB room F06: Blue Herb
#define ITEM_FLG2_42                42  // room 615: G. Rounds (Claire)
#define ITEM_FLG2_43                43  // room 615: Lab Card Key / P. Room Key; tested by rooms 602, 612, 614, 615; set by room 602; counted in the Rookie file page total (ST_SUB00.C)
#define ITEM_FLG2_44                44  // room 615: Vaccine (Claire); tested by the script of room 616
#define ITEM_FLG2_45                45  // room 610: M. Bullets
#define ITEM_FLG2_46                46  // room 610: G. Rounds
#define ITEM_FLG2_47                47  // room 60A: Lab Card Key
#define ITEM_FLG2_48                48  // unused
#define ITEM_FLG2_49                49  // unused
#define ITEM_FLG2_50                50  // room 60A: document file 21
#define ITEM_FLG2_51                51  // room 60A: Bow Gun Bolts / Flamethrower
#define ITEM_FLG2_52                52  // room 607: Green Herb
#define ITEM_FLG2_53                53  // room 607: Flame Rounds / H. Gun Bullets / Shotgun Shells
#define ITEM_FLG2_54                54  // room 607: Acid Rounds / Flame Rounds / M. Bullets
#define ITEM_FLG2_55                55  // room 615: F. Aid Spray
#define ITEM_FLG2_56                56  // room 614: Red Herb
#define ITEM_FLG2_57                57  // room 603: Green Herb
#define ITEM_FLG2_58                58  // room 603: Ink Ribbon
#define ITEM_FLG2_59                59  // room 603: Flame Rounds / Shotgun Shells
#define ITEM_FLG2_60                60  // unused
#define ITEM_FLG2_61                61  // room 60D: Fuse Case
#define ITEM_FLG2_62                62  // room 60A: document file 10
#define ITEM_FLG2_63                63  // room 603: document file 22
#define ITEM_FLG2_64                64  // room 508: Green Herb
#define ITEM_FLG2_65                65  // room 508: Blue Herb / Green Herb
#define ITEM_FLG2_66                66  // unused
#define ITEM_FLG2_67                67  // unused
#define ITEM_FLG2_68                68  // rooms 504 and 506: H. Gun Bullets
#define ITEM_FLG2_69                69  // room 60D: F. Aid Spray
#define ITEM_FLG2_70                70  // unused
#define ITEM_FLG2_71                71  // unused
#define ITEM_FLG2_72                72  // unused
#define ITEM_FLG2_73                73  // room 602: M. Bullets (Leon)
#define ITEM_FLG2_74                74  // room 616: Green Herb
#define ITEM_FLG2_75                75  // room 616: Green Herb
#define ITEM_FLG2_76                76  // room 507: Acid Rounds / Shotgun Shells
#define ITEM_FLG2_77                77  // unused
#define ITEM_FLG2_78                78  // room 704: Ink Ribbon; EB room G04: Ink Ribbon (Leon)
#define ITEM_FLG2_79                79  // room 704: Platform Key; EB room G04: Platform Key (Leon)
#define ITEM_FLG2_80                80  // room 503: Ink Ribbon
#define ITEM_FLG2_81                81  // room 616: Green Herb
#define ITEM_FLG2_82                82  // room 615: Ink Ribbon
#define ITEM_FLG2_83                83  // unused
#define ITEM_FLG2_84                84  // unused
#define ITEM_FLG2_85                85  // unused
#define ITEM_FLG2_86                86  // unused
#define ITEM_FLG2_87                87  // unused
#define ITEM_FLG2_88                88  // unused
#define ITEM_FLG2_89                89  // unused
#define ITEM_FLG2_90                90  // unused
#define ITEM_FLG2_91                91  // unused
#define ITEM_FLG2_92                92  // unused
#define ITEM_FLG2_93                93  // unused
#define ITEM_FLG2_94                94  // unused
#define ITEM_FLG2_95                95  // unused
#define ITEM_FLG2_96                96  // unused
#define ITEM_FLG2_97                97  // unused
#define ITEM_FLG2_98                98  // unused
#define ITEM_FLG2_99                99  // unused
#define ITEM_FLG2_100               100 // unused
#define ITEM_FLG2_101               101 // unused
#define ITEM_FLG2_102               102 // unused
#define ITEM_FLG2_103               103 // unused
#define ITEM_FLG2_104               104 // unused
#define ITEM_FLG2_105               105 // unused
#define ITEM_FLG2_106               106 // unused
#define ITEM_FLG2_107               107 // unused
#define ITEM_FLG2_108               108 // unused
#define ITEM_FLG2_109               109 // unused
#define ITEM_FLG2_110               110 // unused
#define ITEM_FLG2_111               111 // unused
#define ITEM_FLG2_112               112 // unused
#define ITEM_FLG2_113               113 // unused
#define ITEM_FLG2_114               114 // unused
#define ITEM_FLG2_115               115 // unused
#define ITEM_FLG2_116               116 // unused
#define ITEM_FLG2_117               117 // unused
#define ITEM_FLG2_118               118 // unused
#define ITEM_FLG2_119               119 // unused
#define ITEM_FLG2_120               120 // unused
#define ITEM_FLG2_121               121 // unused
#define ITEM_FLG2_122               122 // unused
#define ITEM_FLG2_123               123 // unused
#define ITEM_FLG2_124               124 // unused
#define ITEM_FLG2_125               125 // unused
#define ITEM_FLG2_126               126 // unused
#define ITEM_FLG2_127               127 // unused

#endif      // FLAG_ITEM_H
