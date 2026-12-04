/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\CD_EMD.H
 */

#ifndef _CD_EMD_H_
#define _CD_EMD_H_

// CDEMD0.EMS file index
DATA_POS cdemd0_pos[300] =
{
    { 0x00,     0xCF4C },   //   0 // EM10_00.BIN
    { 0x1A,     0xCF4C },   //   1 // EM10_01.BIN
    { 0x34,     0x10420 },  //   2 // EM10.TIM
    { 0x55,     0x23DCC },  //   3 // EM10.EMD
    { NULL,     NULL },     //   4 // EM11_00.BIN
    { NULL,     NULL },     //   5 // EM11_01.BIN
    { 0x9D,     0x10420 },  //   6 // EM11.TIM
    { 0xBE,     0x247DC },  //   7 // EM11.EMD
    { NULL,     NULL },     //   8 // EM12_00.BIN
    { NULL,     NULL },     //   9 // EM12_01.BIN
    { 0x107,    0x20820 },  //  10 // EM12.TIM
    { 0x149,    0x23B5C },  //  11 // EM12.EMD
    { NULL,     NULL },     //  12 // EM13_00.BIN
    { NULL,     NULL },     //  13 // EM13_01.BIN
    { 0x191,    0x10420 },  //  14 // EM13.TIM
    { 0x1B2,    0x23D2C },  //  15 // EM13.EMD
    { NULL,     NULL },     //  16 // EM14_00.BIN
    { NULL,     NULL },     //  17 // EM14_01.BIN
    { NULL,     NULL },     //  18 // EM14.TIM
    { NULL,     NULL },     //  19 // EM14.EMD
    { NULL,     NULL },     //  20 // EM15_00.BIN
    { NULL,     NULL },     //  21 // EM15_01.BIN
    { 0x1FA,    0x10420 },  //  22 // EM15.TIM
    { 0x21B,    0x23CAC },  //  23 // EM15.EMD
    { NULL,     NULL },     //  24 // EM16_00.BIN
    { NULL,     NULL },     //  25 // EM16_01.BIN
    { 0x263,    0x10420 },  //  26 // EM16.TIM
    { 0x284,    0x23A5C },  //  27 // EM16.EMD
    { NULL,     NULL },     //  28 // EM17_00.BIN
    { NULL,     NULL },     //  29 // EM17_01.BIN
    { 0x2CC,    0x10420 },  //  30 // EM17.TIM
    { 0x2ED,    0x24E98 },  //  31 // EM17.EMD
    { NULL,     NULL },     //  32 // EM18_00.BIN
    { NULL,     NULL },     //  33 // EM18_01.BIN
    { 0x337,    0x10420 },  //  34 // EM18.TIM
    { 0x358,    0x22604 },  //  35 // EM18.EMD
    { NULL,     NULL },     //  36 // EM19_00.BIN
    { NULL,     NULL },     //  37 // EM19_01.BIN
    { NULL,     NULL },     //  38 // EM19.TIM
    { NULL,     NULL },     //  39 // EM19.EMD
    { NULL,     NULL },     //  40 // EM1A_00.BIN
    { NULL,     NULL },     //  41 // EM1A_01.BIN
    { NULL,     NULL },     //  42 // EM1A.TIM
    { NULL,     NULL },     //  43 // EM1A.EMD
    { NULL,     NULL },     //  44 // EM1B_00.BIN
    { NULL,     NULL },     //  45 // EM1B_01.BIN
    { NULL,     NULL },     //  46 // EM1B.TIM
    { NULL,     NULL },     //  47 // EM1B.EMD
    { NULL,     NULL },     //  48 // EM1C_00.BIN
    { NULL,     NULL },     //  49 // EM1C_01.BIN
    { NULL,     NULL },     //  50 // EM1C.TIM
    { NULL,     NULL },     //  51 // EM1C.EMD
    { NULL,     NULL },     //  52 // EM1D_00.BIN
    { NULL,     NULL },     //  53 // EM1D_01.BIN
    { NULL,     NULL },     //  54 // EM1D.TIM
    { NULL,     NULL },     //  55 // EM1D.EMD
    { NULL,     NULL },     //  56 // EM1E_00.BIN
    { NULL,     NULL },     //  57 // EM1E_01.BIN
    { 0x39D,    0x20820 },  //  58 // EM1E.TIM
    { 0x3DF,    0x22798 },  //  59 // EM1E.EMD
    { NULL,     NULL },     //  60 // EM1F_00.BIN
    { NULL,     NULL },     //  61 // EM1F_01.BIN
    { 0x424,    0x20820 },  //  62 // EM1F.TIM
    { 0x466,    0x22604 },  //  63 // EM1F.EMD
    { 0x4AB,    0x56FA },   //  64 // EM20_00.BIN
    { 0x4B6,    0x56FA },   //  65 // EM20_01.BIN
    { 0x4C1,    0x10420 },  //  66 // EM20.TIM
    { 0x4E2,    0x1D938 },  //  67 // EM20.EMD
    { 0x51E,    0x4A88 },   //  68 // EM21_00.BIN
    { 0x528,    0x4A88 },   //  69 // EM21_01.BIN
    { 0x532,    0x8220 },   //  70 // EM21.TIM
    { 0x543,    0x7E28 },   //  71 // EM21.EMD
    { 0x553,    0x7698 },   //  72 // EM22_00.BIN
    { 0x562,    0x7698 },   //  73 // EM22_01.BIN
    { 0x571,    0x10420 },  //  74 // EM22.TIM
    { 0x592,    0x2AB74 },  //  75 // EM22.EMD
    { 0x5E8,    0x48E8 },   //  76 // EM23_00.BIN
    { 0x5F2,    0x48E8 },   //  77 // EM23_01.BIN
    { 0x5FC,    0x20820 },  //  78 // EM23.TIM
    { 0x63E,    0x2E318 },  //  79 // EM23.EMD
    { 0x69B,    0x5DA0 },   //  80 // EM24_00.BIN
    { 0x6A7,    0x5DA0 },   //  81 // EM24_01.BIN
    { 0x6B3,    0x10420 },  //  82 // EM24.TIM
    { 0x6D4,    0x1FAB0 },  //  83 // EM24.EMD
    { 0x714,    0x66D4 },   //  84 // EM25_00.BIN
    { 0x721,    0x66D4 },   //  85 // EM25_01.BIN
    { 0x72E,    0x10420 },  //  86 // EM25.TIM
    { 0x74F,    0xD0C8 },   //  87 // EM25.EMD
    { 0x76A,    0x10FA },   //  88 // EM26_00.BIN
    { 0x76D,    0x10FA },   //  89 // EM26_01.BIN
    { 0x770,    0x8220 },   //  90 // EM26.TIM
    { 0x781,    0x1A14 },   //  91 // EM26.EMD
    { 0x785,    0x389C },   //  92 // EM27_00.BIN
    { 0x78D,    0x389C },   //  93 // EM27_01.BIN
    { 0x795,    0x8220 },   //  94 // EM27.TIM
    { 0x7A6,    0x9AD0 },   //  95 // EM27.EMD
    { 0x7BA,    0x67B0 },   //  96 // EM28_00.BIN
    { 0x7C7,    0x67B0 },   //  97 // EM28_01.BIN
    { 0x7D4,    0x20820 },  //  98 // EM28.TIM
    { 0x816,    0x2DF0C },  //  99 // EM28.EMD
    { 0x872,    0x1EFC },   // 100 // EM29_00.BIN
    { 0x876,    0x1EFC },   // 101 // EM29_01.BIN
    { 0x87A,    0x8220 },   // 102 // EM29.TIM
    { 0x88B,    0x3110 },   // 103 // EM29.EMD
    { 0x892,    0x4F10 },   // 104 // EM2A_00.BIN
    { 0x89C,    0x4F10 },   // 105 // EM2A_01.BIN
    { 0x8A6,    0x10420 },  // 106 // EM2A.TIM
    { 0x8C7,    0x21C84 },  // 107 // EM2A.EMD
    { 0x90B,    0x4D68 },   // 108 // EM2B_00.BIN
    { 0x915,    0x4D68 },   // 109 // EM2B_01.BIN
    { 0x91F,    0x18620 },  // 110 // EM2B.TIM
    { 0x950,    0x22278 },  // 111 // EM2B.EMD
    { 0x995,    0x1F4 },    // 112 // EM2C_00.BIN
    { 0x996,    0x1F4 },    // 113 // EM2C_01.BIN
    { 0x997,    0x8220 },   // 114 // EM2C.TIM
    { 0x9A8,    0x3E5C },   // 115 // EM2C.EMD
    { 0x9B0,    0x1528 },   // 116 // EM2D_00.BIN
    { 0x9B3,    0x1528 },   // 117 // EM2D_01.BIN
    { 0x9B6,    0x8220 },   // 118 // EM2D.TIM
    { 0x9C7,    0x6020 },   // 119 // EM2D.EMD
    { 0x9D4,    0x5A7A },   // 120 // EM2E_00.BIN
    { 0x9E0,    0x5A7A },   // 121 // EM2E_01.BIN
    { 0x9EC,    0x10420 },  // 122 // EM2E.TIM
    { 0xA0D,    0x34ECC },  // 123 // EM2E.EMD
    { 0xA77,    0x2464 },   // 124 // EM2F_00.BIN
    { 0xA7C,    0x2464 },   // 125 // EM2F_01.BIN
    { 0xA81,    0x8220 },   // 126 // EM2F.TIM
    { 0xA92,    0x1578 },   // 127 // EM2F.EMD
    { 0xA95,    0x76AC },   // 128 // EM30_00.BIN
    { 0xAA4,    0x76AC },   // 129 // EM30_01.BIN
    { 0xAB3,    0x18620 },  // 130 // EM30.TIM
    { 0xAE4,    0x2527C },  // 131 // EM30.EMD
    { 0xB2F,    0x7D58 },   // 132 // EM31_00.BIN
    { 0xB3F,    0x7D58 },   // 133 // EM31_01.BIN
    { 0xB4F,    0x18620 },  // 134 // EM31.TIM
    { 0xB80,    0x2F264 },  // 135 // EM31.EMD
    { NULL,     NULL },     // 136 // EM32_00.BIN
    { NULL,     NULL },     // 137 // EM32_01.BIN
    { NULL,     NULL },     // 138 // EM32.TIM
    { NULL,     NULL },     // 139 // EM32.EMD
    { 0xBDF,    0x67B8 },   // 140 // EM33_00.BIN
    { 0xBEC,    0x67B8 },   // 141 // EM33_01.BIN
    { 0xBF9,    0x18620 },  // 142 // EM33.TIM
    { 0xC2A,    0x320A8 },  // 143 // EM33.EMD
    { 0xC8F,    0xB2D4 },   // 144 // EM34_00.BIN
    { 0xCA6,    0xB2D4 },   // 145 // EM34_01.BIN
    { 0xCBD,    0x18620 },  // 146 // EM34.TIM
    { 0xCEE,    0x42D94 },  // 147 // EM34.EMD
    { NULL,     NULL },     // 148 // EM35_00.BIN
    { NULL,     NULL },     // 149 // EM35_01.BIN
    { NULL,     NULL },     // 150 // EM35.TIM
    { NULL,     NULL },     // 151 // EM35.EMD
    { 0xD74,    0x5BB4 },   // 152 // EM36_00.BIN
    { 0xD80,    0x5BB4 },   // 153 // EM36_01.BIN
    { 0xD8C,    0x20620 },  // 154 // EM36.TIM
    { 0xDCD,    0x1B6D4 },  // 155 // EM36.EMD
    { 0xE04,    0x59F0 },   // 156 // EM37_00.BIN
    { 0xE10,    0x59F0 },   // 157 // EM37_01.BIN
    { 0xE1C,    0x8220 },   // 158 // EM37.TIM
    { 0xE2D,    0xE7F0 },   // 159 // EM37.EMD
    { NULL,     NULL },     // 160 // EM38_00.BIN
    { NULL,     NULL },     // 161 // EM38_01.BIN
    { NULL,     NULL },     // 162 // EM38.TIM
    { NULL,     NULL },     // 163 // EM38.EMD
    { 0xE4A,    0x5A7A },   // 164 // EM39_00.BIN
    { 0xE56,    0x5A7A },   // 165 // EM39_01.BIN
    { 0xE62,    0x10420 },  // 166 // EM39.TIM
    { 0xE83,    0x34ECC },  // 167 // EM39.EMD
    { 0xEED,    0x4E80 },   // 168 // EM3A_00.BIN
    { 0xEF7,    0x4E80 },   // 169 // EM3A_01.BIN
    { 0xF01,    0x10420 },  // 170 // EM3A.TIM
    { 0xF22,    0xAA5C },   // 171 // EM3A.EMD
    { 0xF38,    0x14D6 },   // 172 // EM3B_00.BIN
    { 0xF3B,    0x14D6 },   // 173 // EM3B_01.BIN
    { 0xF3E,    0x8220 },   // 174 // EM3B.TIM
    { 0xF4F,    0xD98 },    // 175 // EM3B.EMD
    { NULL,     NULL },     // 176 // EM3C_00.BIN
    { NULL,     NULL },     // 177 // EM3C_01.BIN
    { NULL,     NULL },     // 178 // EM3C.TIM
    { NULL,     NULL },     // 179 // EM3C.EMD
    { NULL,     NULL },     // 180 // EM3D_00.BIN
    { NULL,     NULL },     // 181 // EM3D_01.BIN
    { NULL,     NULL },     // 182 // EM3D.TIM
    { NULL,     NULL },     // 183 // EM3D.EMD
    { 0xF51,    0x270 },    // 184 // EM3E_00.BIN
    { 0xF52,    0x270 },    // 185 // EM3E_01.BIN
    { 0xF53,    0x8220 },   // 186 // EM3E.TIM
    { 0xF64,    0xD810 },   // 187 // EM3E.EMD
    { 0xF80,    0x37C },    // 188 // EM3F_00.BIN
    { 0xF81,    0x37C },    // 189 // EM3F_01.BIN
    { 0xF82,    0x8220 },   // 190 // EM3F.TIM
    { 0xF93,    0x6574 },   // 191 // EM3F.EMD
    { NULL,     NULL },     // 192 // EM40_00.BIN
    { NULL,     NULL },     // 193 // EM40_01.BIN
    { 0xFA0,    0x18620 },  // 194 // EM40.TIM
    { 0xFD1,    0xD648 },   // 195 // EM40.EMD
    { NULL,     NULL },     // 196 // EM41_00.BIN
    { NULL,     NULL },     // 197 // EM41_01.BIN
    { 0xFEC,    0x10420 },  // 198 // EM41.TIM
    { 0x100D,   0x12DF0 },  // 199 // EM41.EMD
    { NULL,     NULL },     // 200 // EM42_00.BIN
    { NULL,     NULL },     // 201 // EM42_01.BIN
    { NULL,     NULL },     // 202 // EM42.TIM
    { NULL,     NULL },     // 203 // EM42.EMD
    { NULL,     NULL },     // 204 // EM43_00.BIN
    { NULL,     NULL },     // 205 // EM43_01.BIN
    { 0x1033,   0x18620 },  // 206 // EM43.TIM
    { 0x1064,   0x12DF0 },  // 207 // EM43.EMD
    { NULL,     NULL },     // 208 // EM44_00.BIN
    { NULL,     NULL },     // 209 // EM44_01.BIN
    { 0x108A,   0x18620 },  // 210 // EM44.TIM
    { 0x10BB,   0x12638 },  // 211 // EM44.EMD
    { NULL,     NULL },     // 212 // EM45_00.BIN
    { NULL,     NULL },     // 213 // EM45_01.BIN
    { 0x10E0,   0x10420 },  // 214 // EM45.TIM
    { 0x1101,   0x120FC },  // 215 // EM45.EMD
    { NULL,     NULL },     // 216 // EM46_00.BIN
    { NULL,     NULL },     // 217 // EM46_01.BIN
    { 0x1126,   0x18620 },  // 218 // EM46.TIM
    { 0x1157,   0x12638 },  // 219 // EM46.EMD
    { NULL,     NULL },     // 220 // EM47_00.BIN
    { NULL,     NULL },     // 221 // EM47_01.BIN
    { 0x117C,   0x18620 },  // 222 // EM47.TIM
    { 0x11AD,   0xC834 },   // 223 // EM47.EMD
    { NULL,     NULL },     // 224 // EM48_00.BIN
    { NULL,     NULL },     // 225 // EM48_01.BIN
    { 0x11C7,   0x18620 },  // 226 // EM48.TIM
    { 0x11F8,   0x789C },   // 227 // EM48.EMD
    { NULL,     NULL },     // 228 // EM49_00.BIN
    { NULL,     NULL },     // 229 // EM49_01.BIN
    { 0x1208,   0x18620 },  // 230 // EM49.TIM
    { 0x1239,   0xC834 },   // 231 // EM49.EMD
    { NULL,     NULL },     // 232 // EM4A_00.BIN
    { NULL,     NULL },     // 233 // EM4A_01.BIN
    { 0x1253,   0x18620 },  // 234 // EM4A.TIM
    { 0x1284,   0x27338 },  // 235 // EM4A.EMD
    { NULL,     NULL },     // 236 // EM4B_00.BIN
    { NULL,     NULL },     // 237 // EM4B_01.BIN
    { NULL,     NULL },     // 238 // EM4B.TIM
    { NULL,     NULL },     // 239 // EM4B.EMD
    { NULL,     NULL },     // 240 // EM4C_00.BIN
    { NULL,     NULL },     // 241 // EM4C_01.BIN
    { NULL,     NULL },     // 242 // EM4C.TIM
    { NULL,     NULL },     // 243 // EM4C.EMD
    { NULL,     NULL },     // 244 // EM4D_00.BIN
    { NULL,     NULL },     // 245 // EM4D_01.BIN
    { NULL,     NULL },     // 246 // EM4D.TIM
    { NULL,     NULL },     // 247 // EM4D.EMD
    { NULL,     NULL },     // 248 // EM4E_00.BIN
    { NULL,     NULL },     // 249 // EM4E_01.BIN
    { NULL,     NULL },     // 250 // EM4E.TIM
    { NULL,     NULL },     // 251 // EM4E.EMD
    { NULL,     NULL },     // 252 // EM4F_00.BIN
    { NULL,     NULL },     // 253 // EM4F_01.BIN
    { 0x12D3,   0x10420 },  // 254 // EM4F.TIM
    { 0x12F4,   0x1230C },  // 255 // EM4F.EMD
    { NULL,     NULL },     // 256 // EM50_00.BIN
    { NULL,     NULL },     // 257 // EM50_01.BIN
    { 0x1319,   0x18620 },  // 258 // EM50.TIM
    { 0x134A,   0x124D8 },  // 259 // EM50.EMD
    { NULL,     NULL },     // 260 // EM51_00.BIN
    { NULL,     NULL },     // 261 // EM51_01.BIN
    { 0x136F,   0x10420 },  // 262 // EM51.TIM
    { 0x1390,   0x12AE4 },  // 263 // EM51.EMD
    { NULL,     NULL },     // 264 // EM52_00.BIN
    { NULL,     NULL },     // 265 // EM52_01.BIN
    { NULL,     NULL },     // 266 // EM52.TIM
    { NULL,     NULL },     // 267 // EM52.EMD
    { NULL,     NULL },     // 268 // EM53_00.BIN
    { NULL,     NULL },     // 269 // EM53_01.BIN
    { NULL,     NULL },     // 270 // EM53.TIM
    { NULL,     NULL },     // 271 // EM53.EMD
    { NULL,     NULL },     // 272 // EM54_00.BIN
    { NULL,     NULL },     // 273 // EM54_01.BIN
    { 0x13B6,   0x10420 },  // 274 // EM54.TIM
    { 0x13D7,   0x124D8 },  // 275 // EM54.EMD
    { NULL,     NULL },     // 276 // EM55_00.BIN
    { NULL,     NULL },     // 277 // EM55_01.BIN
    { 0x13FC,   0x10420 },  // 278 // EM55.TIM
    { 0x141D,   0x12A34 },  // 279 // EM55.EMD
    { NULL,     NULL },     // 280 // EM56_00.BIN
    { NULL,     NULL },     // 281 // EM56_01.BIN
    { NULL,     NULL },     // 282 // EM56.TIM
    { NULL,     NULL },     // 283 // EM56.EMD
    { NULL,     NULL },     // 284 // EM57_00.BIN
    { NULL,     NULL },     // 285 // EM57_01.BIN
    { NULL,     NULL },     // 286 // EM57.TIM
    { NULL,     NULL },     // 287 // EM57.EMD
    { NULL,     NULL },     // 288 // EM58_00.BIN
    { NULL,     NULL },     // 289 // EM58_01.BIN
    { 0x1443,   0x10420 },  // 290 // EM58.TIM
    { 0x1464,   0x124F0 },  // 291 // EM58.EMD
    { NULL,     NULL },     // 292 // EM59_00.BIN
    { NULL,     NULL },     // 293 // EM59_01.BIN
    { 0x1489,   0x18620 },  // 294 // EM59.TIM
    { 0x14BA,   0x12C2C },  // 295 // EM59.EMD
    { NULL,     NULL },     // 296 // EM5A_00.BIN
    { NULL,     NULL },     // 297 // EM5A_01.BIN
    { 0x14E0,   0x18620 },  // 298 // EM5A.TIM
    { 0x1511,   0x130F0 }   // 299 // EM5A.EMD
};

// CDEMD0_EMS checksum table
#ifdef DISC2
UCHAR cdemd0_sum[300] =
{
     96,  66, 181, 135,   0,   0,  12, 190,   0,   0, 147,  22,   0,   0,  76, 125,   // 0 //
      0,   0,   0,   0,   0,   0,  13, 248,   0,   0, 235, 111,   0,   0, 202, 236,   // 16 //
      0,   0, 156, 253,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 32 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 228,  80,   0,   0, 228, 253,   // 48 //
    111,  76, 250, 133,  74, 107,  26, 164, 162, 140,  37, 224, 228, 197, 219, 137,   // 64 //
    231, 197, 233,  85,   9,  40, 114,   7, 245, 210,  85, 195, 166, 135, 141,  20,   // 80 //
      2,  33,  23,  52,  37,   4,  51, 184, 120,  71,   8, 209, 201, 232,  27, 176,   // 96 //
     49,  18,  13,  71, 232, 201, 117,  79,  23,  54, 217,  21, 222, 255,  22, 117,   // 112 //
     88, 122,  60, 100,  20,  53, 232, 217,   0,   0,   0,   0, 242, 220, 150,   2,   // 128 //
    187, 154, 154, 152,   0,   0,   0,   0,  73, 106, 214,  68, 110,  79, 186,  28,   // 144 //
      0,   0,   0,   0,  23,  54,  60,  21,  96,  67,  71, 171,  76, 108,  51,  27,   // 160 //
      0,   0,   0,   0,   0,   0,   0,   0, 178, 173, 169,  55,  64,  33, 251, 158,   // 176 //
      0,   0, 106,  96,   0,   0, 160, 147,   0,   0,   0,   0,   0,   0,  40, 147,   // 192 //
      0,   0,   4,  61,   0,   0, 121, 108,   0,   0,  71,  61,   0,   0,  18,  58,   // 208 //
      0,   0,  51, 219,   0,   0, 104,  58,   0,   0,  42,  83,   0,   0,   0,   0,   // 224 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 245,  68,   // 240 //
      0,   0,  86,  13,   0,   0,  37,  83,   0,   0,   0,   0,   0,   0,   0,   0,   // 256 //
      0,   0, 254,  13,   0,   0, 193,  86,   0,   0,   0,   0,   0,   0,   0,   0,   // 272 //
      0,   0,  90, 201,   0,   0,  81, 252,   0,   0, 131, 246                        // 288 //
};
#else
// CDEMD0_EMS checksum table
UCHAR cdemd0_sum[300] =
{
    106,  72, 181, 135,   0,   0,  12, 190,   0,   0, 147,  22,   0,   0,  76, 125,   // 0 //
      0,   0,   0,   0,   0,   0,  13, 248,   0,   0, 235, 111,   0,   0, 202, 236,   // 16 //
      0,   0, 156, 253,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 32 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 228,  80,   0,   0, 228, 253,   // 48 //
    222, 253, 250, 133,  18,  51,  26, 164, 162, 140,  37, 224,  20,  53, 219, 137,   // 64 //
    201, 235, 233,  85,   9,  40, 114,   7, 245, 210,  85, 195, 166, 135, 141,  20,   // 80 //
    218, 249,  23,  52,  47,  14,  51, 184, 248, 199,   8, 209,  47,  14,  27, 176,   // 96 //
     49,  18,  13,  71, 232, 201, 117,  79,  86, 119, 217,  21, 222, 255,  22, 117,   // 112 //
     71, 101,  60, 100,  29,  60, 232, 217,   0,   0,   0,   0, 252, 210, 150,   2,   // 128 //
    178, 147, 154, 152,   0,   0,   0,   0,  73, 106, 214,  68, 175, 142, 186,  28,   // 144 //
      0,   0,   0,   0,  86, 119,  60,  21,  40,  11,  71, 171,  76, 108,  51,  27,   // 160 //
      0,   0,   0,   0,   0,   0,   0,   0, 178, 173, 169,  55,  64,  33, 251, 158,   // 176 //
      0,   0, 106,  96,   0,   0, 160, 147,   0,   0,   0,   0,   0,   0,  40, 147,   // 192 //
      0,   0,   4,  61,   0,   0, 121, 108,   0,   0,  71,  61,   0,   0,  18,  58,   // 208 //
      0,   0,  51, 219,   0,   0, 104,  58,   0,   0,  42,  83,   0,   0,   0,   0,   // 224 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 245,  68,   // 240 //
      0,   0,  86,  13,   0,   0,  37,  83,   0,   0,   0,   0,   0,   0,   0,   0,   // 256 //
      0,   0, 254,  13,   0,   0, 193,  86,   0,   0,   0,   0,   0,   0,   0,   0,   // 272 //
      0,   0,  90, 201,   0,   0,  81, 252,   0,   0, 131, 246                        // 288 //
};
#endif

// CDEMD1_EMS position / size table (Claire-side players; also the enemy overlays with DISC2)
DATA_POS cdemd1_pos[300] =
{
    { 0x00,     0xCF4C },   //   0 // EM10_00.BIN
    { 0x1A,     0xCF4C },   //   1 // EM10_01.BIN
    { 0x34,     0x10420 },  //   2 // EM10.TIM
    { 0x55,     0x23F60 },  //   3 // EM10.EMD
    { NULL,     NULL },     //   4 // EM11_00.BIN
    { NULL,     NULL },     //   5 // EM11_01.BIN
    { 0x9D,     0x10420 },  //   6 // EM11.TIM
    { 0xBE,     0x24970 },  //   7 // EM11.EMD
    { NULL,     NULL },     //   8 // EM12_00.BIN
    { NULL,     NULL },     //   9 // EM12_01.BIN
    { 0x108,    0x20820 },  //  10 // EM12.TIM
    { 0x14A,    0x23CF0 },  //  11 // EM12.EMD
    { NULL,     NULL },     //  12 // EM13_00.BIN
    { NULL,     NULL },     //  13 // EM13_01.BIN
    { 0x192,    0x10420 },  //  14 // EM13.TIM
    { 0x1B3,    0x23EC0 },  //  15 // EM13.EMD
    { NULL,     NULL },     //  16 // EM14_00.BIN
    { NULL,     NULL },     //  17 // EM14_01.BIN
    { NULL,     NULL },     //  18 // EM14.TIM
    { NULL,     NULL },     //  19 // EM14.EMD
    { NULL,     NULL },     //  20 // EM15_00.BIN
    { NULL,     NULL },     //  21 // EM15_01.BIN
    { 0x1FB,    0x10420 },  //  22 // EM15.TIM
    { 0x21C,    0x23E40 },  //  23 // EM15.EMD
    { NULL,     NULL },     //  24 // EM16_00.BIN
    { NULL,     NULL },     //  25 // EM16_01.BIN
    { 0x264,    0x10420 },  //  26 // EM16.TIM
    { 0x285,    0x23BF0 },  //  27 // EM16.EMD
    { NULL,     NULL },     //  28 // EM17_00.BIN
    { NULL,     NULL },     //  29 // EM17_01.BIN
    { 0x2CD,    0x10420 },  //  30 // EM17.TIM
    { 0x2EE,    0x2502C },  //  31 // EM17.EMD
    { NULL,     NULL },     //  32 // EM18_00.BIN
    { NULL,     NULL },     //  33 // EM18_01.BIN
    { 0x339,    0x10420 },  //  34 // EM18.TIM
    { 0x35A,    0x22798 },  //  35 // EM18.EMD
    { NULL,     NULL },     //  36 // EM19_00.BIN
    { NULL,     NULL },     //  37 // EM19_01.BIN
    { NULL,     NULL },     //  38 // EM19.TIM
    { NULL,     NULL },     //  39 // EM19.EMD
    { NULL,     NULL },     //  40 // EM1A_00.BIN
    { NULL,     NULL },     //  41 // EM1A_01.BIN
    { NULL,     NULL },     //  42 // EM1A.TIM
    { NULL,     NULL },     //  43 // EM1A.EMD
    { NULL,     NULL },     //  44 // EM1B_00.BIN
    { NULL,     NULL },     //  45 // EM1B_01.BIN
    { NULL,     NULL },     //  46 // EM1B.TIM
    { NULL,     NULL },     //  47 // EM1B.EMD
    { NULL,     NULL },     //  48 // EM1C_00.BIN
    { NULL,     NULL },     //  49 // EM1C_01.BIN
    { NULL,     NULL },     //  50 // EM1C.TIM
    { NULL,     NULL },     //  51 // EM1C.EMD
    { NULL,     NULL },     //  52 // EM1D_00.BIN
    { NULL,     NULL },     //  53 // EM1D_01.BIN
    { NULL,     NULL },     //  54 // EM1D.TIM
    { NULL,     NULL },     //  55 // EM1D.EMD
    { NULL,     NULL },     //  56 // EM1E_00.BIN
    { NULL,     NULL },     //  57 // EM1E_01.BIN
    { 0x39F,    0x20820 },  //  58 // EM1E.TIM
    { 0x3E1,    0x22798 },  //  59 // EM1E.EMD
    { NULL,     NULL },     //  60 // EM1F_00.BIN
    { NULL,     NULL },     //  61 // EM1F_01.BIN
    { 0x426,    0x20820 },  //  62 // EM1F.TIM
    { 0x468,    0x22798 },  //  63 // EM1F.EMD
    { 0x4AD,    0x56FA },   //  64 // EM20_00.BIN
    { 0x4B8,    0x56FA },   //  65 // EM20_01.BIN
    { 0x4C3,    0x10420 },  //  66 // EM20.TIM
    { 0x4E4,    0x1D938 },  //  67 // EM20.EMD
    { 0x520,    0x4A88 },   //  68 // EM21_00.BIN
    { 0x52A,    0x4A88 },   //  69 // EM21_01.BIN
    { 0x534,    0x8220 },   //  70 // EM21.TIM
    { 0x545,    0x7FCC },   //  71 // EM21.EMD
    { 0x555,    0x7698 },   //  72 // EM22_00.BIN
    { 0x564,    0x7698 },   //  73 // EM22_01.BIN
    { 0x573,    0x10420 },  //  74 // EM22.TIM
    { 0x594,    0x2AB70 },  //  75 // EM22.EMD
    { 0x5EA,    0x48E8 },   //  76 // EM23_00.BIN
    { 0x5F4,    0x48E8 },   //  77 // EM23_01.BIN
    { 0x5FE,    0x20820 },  //  78 // EM23.TIM
    { 0x640,    0x2E318 },  //  79 // EM23.EMD
    { 0x69D,    0x5DA0 },   //  80 // EM24_00.BIN
    { 0x6A9,    0x5DA0 },   //  81 // EM24_01.BIN
    { 0x6B5,    0x10420 },  //  82 // EM24.TIM
    { 0x6D6,    0x1FAB0 },  //  83 // EM24.EMD
    { 0x716,    0x66D4 },   //  84 // EM25_00.BIN
    { 0x723,    0x66D4 },   //  85 // EM25_01.BIN
    { 0x730,    0x10420 },  //  86 // EM25.TIM
    { 0x751,    0xD0C8 },   //  87 // EM25.EMD
    { 0x76C,    0x10FA },   //  88 // EM26_00.BIN
    { 0x76F,    0x10FA },   //  89 // EM26_01.BIN
    { 0x772,    0x8220 },   //  90 // EM26.TIM
    { 0x783,    0x1BB8 },   //  91 // EM26.EMD
    { 0x787,    0x389C },   //  92 // EM27_00.BIN
    { 0x78F,    0x389C },   //  93 // EM27_01.BIN
    { 0x797,    0x8220 },   //  94 // EM27.TIM
    { 0x7A8,    0x9AD0 },   //  95 // EM27.EMD
    { 0x7BC,    0x67B0 },   //  96 // EM28_00.BIN
    { 0x7C9,    0x67B0 },   //  97 // EM28_01.BIN
    { 0x7D6,    0x20820 },  //  98 // EM28.TIM
    { 0x818,    0x2DF0C },  //  99 // EM28.EMD
    { 0x874,    0x1EFC },   // 100 // EM29_00.BIN
    { 0x878,    0x1EFC },   // 101 // EM29_01.BIN
    { 0x87C,    0x8220 },   // 102 // EM29.TIM
    { 0x88D,    0x28D8 },   // 103 // EM29.EMD
    { 0x893,    0x4F10 },   // 104 // EM2A_00.BIN
    { 0x89D,    0x4F10 },   // 105 // EM2A_01.BIN
    { 0x8A7,    0x10420 },  // 106 // EM2A.TIM
    { 0x8C8,    0x21C84 },  // 107 // EM2A.EMD
    { 0x90C,    0x4D68 },   // 108 // EM2B_00.BIN
    { 0x916,    0x4D68 },   // 109 // EM2B_01.BIN
    { 0x920,    0x18620 },  // 110 // EM2B.TIM
    { 0x951,    0x23484 },  // 111 // EM2B.EMD
    { 0x998,    0x1F4 },    // 112 // EM2C_00.BIN
    { 0x999,    0x1F4 },    // 113 // EM2C_01.BIN
    { 0x99A,    0x8220 },   // 114 // EM2C.TIM
    { 0x9AB,    0x4000 },   // 115 // EM2C.EMD
    { 0x9B3,    0x1528 },   // 116 // EM2D_00.BIN
    { 0x9B6,    0x1528 },   // 117 // EM2D_01.BIN
    { 0x9B9,    0x8220 },   // 118 // EM2D.TIM
    { 0x9CA,    0x6020 },   // 119 // EM2D.EMD
    { 0x9D7,    0x5A7A },   // 120 // EM2E_00.BIN
    { 0x9E3,    0x5A7A },   // 121 // EM2E_01.BIN
    { 0x9EF,    0x10420 },  // 122 // EM2E.TIM
    { 0xA10,    0x34ECC },  // 123 // EM2E.EMD
    { 0xA7A,    0x2464 },   // 124 // EM2F_00.BIN
    { 0xA7F,    0x2464 },   // 125 // EM2F_01.BIN
    { 0xA84,    0x8220 },   // 126 // EM2F.TIM
    { 0xA95,    0x1578 },   // 127 // EM2F.EMD
    { 0xA98,    0x76AC },   // 128 // EM30_00.BIN
    { 0xAA7,    0x76AC },   // 129 // EM30_01.BIN
    { 0xAB6,    0x18620 },  // 130 // EM30.TIM
    { 0xAE7,    0x2527C },  // 131 // EM30.EMD
    { 0xB32,    0x7D58 },   // 132 // EM31_00.BIN
    { 0xB42,    0x7D58 },   // 133 // EM31_01.BIN
    { 0xB52,    0x18620 },  // 134 // EM31.TIM
    { 0xB83,    0x2F264 },  // 135 // EM31.EMD
    { NULL,     NULL },     // 136 // EM32_00.BIN
    { NULL,     NULL },     // 137 // EM32_01.BIN
    { NULL,     NULL },     // 138 // EM32.TIM
    { NULL,     NULL },     // 139 // EM32.EMD
    { 0xBE2,    0x67B8 },   // 140 // EM33_00.BIN
    { 0xBEF,    0x67B8 },   // 141 // EM33_01.BIN
    { 0xBFC,    0x18620 },  // 142 // EM33.TIM
    { 0xC2D,    0x320A8 },  // 143 // EM33.EMD
    { 0xC92,    0xB2D4 },   // 144 // EM34_00.BIN
    { 0xCA9,    0xB2D4 },   // 145 // EM34_01.BIN
    { 0xCC0,    0x18620 },  // 146 // EM34.TIM
    { 0xCF1,    0x42D94 },  // 147 // EM34.EMD
    { NULL,     NULL },     // 148 // EM35_00.BIN
    { NULL,     NULL },     // 149 // EM35_01.BIN
    { NULL,     NULL },     // 150 // EM35.TIM
    { NULL,     NULL },     // 151 // EM35.EMD
    { 0xD77,    0x5BB4 },   // 152 // EM36_00.BIN
    { 0xD83,    0x5BB4 },   // 153 // EM36_01.BIN
    { 0xD8F,    0x20620 },  // 154 // EM36.TIM
    { 0xDD0,    0x1B6D4 },  // 155 // EM36.EMD
    { 0xE07,    0x59F0 },   // 156 // EM37_00.BIN
    { 0xE13,    0x59F0 },   // 157 // EM37_01.BIN
    { 0xE1F,    0x8220 },   // 158 // EM37.TIM
    { 0xE30,    0xE7F0 },   // 159 // EM37.EMD
    { NULL,     NULL },     // 160 // EM38_00.BIN
    { NULL,     NULL },     // 161 // EM38_01.BIN
    { NULL,     NULL },     // 162 // EM38.TIM
    { NULL,     NULL },     // 163 // EM38.EMD
    { 0xE4D,    0x5A7A },   // 164 // EM39_00.BIN
    { 0xE59,    0x5A7A },   // 165 // EM39_01.BIN
    { 0xE65,    0x10420 },  // 166 // EM39.TIM
    { 0xE86,    0x34ECC },  // 167 // EM39.EMD
    { 0xEF0,    0x4E80 },   // 168 // EM3A_00.BIN
    { 0xEFA,    0x4E80 },   // 169 // EM3A_01.BIN
    { 0xF04,    0x10420 },  // 170 // EM3A.TIM
    { 0xF25,    0xAC00 },   // 171 // EM3A.EMD
    { 0xF3B,    0x14D6 },   // 172 // EM3B_00.BIN
    { 0xF3E,    0x14D6 },   // 173 // EM3B_01.BIN
    { 0xF41,    0x8220 },   // 174 // EM3B.TIM
    { 0xF52,    0xD98 },    // 175 // EM3B.EMD
    { NULL,     NULL },     // 176 // EM3C_00.BIN
    { NULL,     NULL },     // 177 // EM3C_01.BIN
    { NULL,     NULL },     // 178 // EM3C.TIM
    { NULL,     NULL },     // 179 // EM3C.EMD
    { NULL,     NULL },     // 180 // EM3D_00.BIN
    { NULL,     NULL },     // 181 // EM3D_01.BIN
    { NULL,     NULL },     // 182 // EM3D.TIM
    { NULL,     NULL },     // 183 // EM3D.EMD
    { 0xF54,    0x270 },    // 184 // EM3E_00.BIN
    { 0xF55,    0x270 },    // 185 // EM3E_01.BIN
    { 0xF56,    0x8220 },   // 186 // EM3E.TIM
    { 0xF67,    0xD810 },   // 187 // EM3E.EMD
    { 0xF83,    0x37C },    // 188 // EM3F_00.BIN
    { 0xF84,    0x37C },    // 189 // EM3F_01.BIN
    { 0xF85,    0x8220 },   // 190 // EM3F.TIM
    { 0xF96,    0x6574 },   // 191 // EM3F.EMD
    { NULL,     NULL },     // 192 // EM40_00.BIN
    { NULL,     NULL },     // 193 // EM40_01.BIN
    { 0xFA3,    0x18620 },  // 194 // EM40.TIM
    { 0xFD4,    0xD648 },   // 195 // EM40.EMD
    { NULL,     NULL },     // 196 // EM41_00.BIN
    { NULL,     NULL },     // 197 // EM41_01.BIN
    { 0xFEF,    0x10420 },  // 198 // EM41.TIM
    { 0x1010,   0x13718 },  // 199 // EM41.EMD
    { NULL,     NULL },     // 200 // EM42_00.BIN
    { NULL,     NULL },     // 201 // EM42_01.BIN
    { 0x1037,   0x18620 },  // 202 // EM42.TIM
    { 0x1068,   0xC600 },   // 203 // EM42.EMD
    { NULL,     NULL },     // 204 // EM43_00.BIN
    { NULL,     NULL },     // 205 // EM43_01.BIN
    { 0x1081,   0x18620 },  // 206 // EM43.TIM
    { 0x10B2,   0x13718 },  // 207 // EM43.EMD
    { NULL,     NULL },     // 208 // EM44_00.BIN
    { NULL,     NULL },     // 209 // EM44_01.BIN
    { 0x10D9,   0x18620 },  // 210 // EM44.TIM
    { 0x110A,   0x12638 },  // 211 // EM44.EMD
    { NULL,     NULL },     // 212 // EM45_00.BIN
    { NULL,     NULL },     // 213 // EM45_01.BIN
    { 0x112F,   0x10420 },  // 214 // EM45.TIM
    { 0x1150,   0x120FC },  // 215 // EM45.EMD
    { NULL,     NULL },     // 216 // EM46_00.BIN
    { NULL,     NULL },     // 217 // EM46_01.BIN
    { NULL,     NULL },     // 218 // EM46.TIM
    { NULL,     NULL },     // 219 // EM46.EMD
    { NULL,     NULL },     // 220 // EM47_00.BIN
    { NULL,     NULL },     // 221 // EM47_01.BIN
    { 0x1175,   0x18620 },  // 222 // EM47.TIM
    { 0x11A6,   0xC834 },   // 223 // EM47.EMD
    { NULL,     NULL },     // 224 // EM48_00.BIN
    { NULL,     NULL },     // 225 // EM48_01.BIN
    { 0x11C0,   0x18620 },  // 226 // EM48.TIM
    { 0x11F1,   0x7A0C },   // 227 // EM48.EMD
    { NULL,     NULL },     // 228 // EM49_00.BIN
    { NULL,     NULL },     // 229 // EM49_01.BIN
    { 0x1201,   0x18620 },  // 230 // EM49.TIM
    { 0x1232,   0xC834 },   // 231 // EM49.EMD
    { NULL,     NULL },     // 232 // EM4A_00.BIN
    { NULL,     NULL },     // 233 // EM4A_01.BIN
    { 0x124C,   0x18620 },  // 234 // EM4A.TIM
    { 0x127D,   0x274CC },  // 235 // EM4A.EMD
    { NULL,     NULL },     // 236 // EM4B_00.BIN
    { NULL,     NULL },     // 237 // EM4B_01.BIN
    { 0x12CC,   0x10420 },  // 238 // EM4B.TIM
    { 0x12ED,   0x478C },   // 239 // EM4B.EMD
    { NULL,     NULL },     // 240 // EM4C_00.BIN
    { NULL,     NULL },     // 241 // EM4C_01.BIN
    { NULL,     NULL },     // 242 // EM4C.TIM
    { NULL,     NULL },     // 243 // EM4C.EMD
    { NULL,     NULL },     // 244 // EM4D_00.BIN
    { NULL,     NULL },     // 245 // EM4D_01.BIN
    { NULL,     NULL },     // 246 // EM4D.TIM
    { NULL,     NULL },     // 247 // EM4D.EMD
    { NULL,     NULL },     // 248 // EM4E_00.BIN
    { NULL,     NULL },     // 249 // EM4E_01.BIN
    { NULL,     NULL },     // 250 // EM4E.TIM
    { NULL,     NULL },     // 251 // EM4E.EMD
    { NULL,     NULL },     // 252 // EM4F_00.BIN
    { NULL,     NULL },     // 253 // EM4F_01.BIN
    { 0x12F6,   0x10420 },  // 254 // EM4F.TIM
    { 0x1317,   0x1230C },  // 255 // EM4F.EMD
    { NULL,     NULL },     // 256 // EM50_00.BIN
    { NULL,     NULL },     // 257 // EM50_01.BIN
    { 0x133C,   0x18620 },  // 258 // EM50.TIM
    { 0x136D,   0x124D8 },  // 259 // EM50.EMD
    { NULL,     NULL },     // 260 // EM51_00.BIN
    { NULL,     NULL },     // 261 // EM51_01.BIN
    { 0x1392,   0x10420 },  // 262 // EM51.TIM
    { 0x13B3,   0x12AE4 },  // 263 // EM51.EMD
    { NULL,     NULL },     // 264 // EM52_00.BIN
    { NULL,     NULL },     // 265 // EM52_01.BIN
    { NULL,     NULL },     // 266 // EM52.TIM
    { NULL,     NULL },     // 267 // EM52.EMD
    { NULL,     NULL },     // 268 // EM53_00.BIN
    { NULL,     NULL },     // 269 // EM53_01.BIN
    { NULL,     NULL },     // 270 // EM53.TIM
    { NULL,     NULL },     // 271 // EM53.EMD
    { NULL,     NULL },     // 272 // EM54_00.BIN
    { NULL,     NULL },     // 273 // EM54_01.BIN
    { 0x13D9,   0x10420 },  // 274 // EM54.TIM
    { 0x13FA,   0x124D8 },  // 275 // EM54.EMD
    { NULL,     NULL },     // 276 // EM55_00.BIN
    { NULL,     NULL },     // 277 // EM55_01.BIN
    { 0x141F,   0x10420 },  // 278 // EM55.TIM
    { 0x1440,   0x12A34 },  // 279 // EM55.EMD
    { NULL,     NULL },     // 280 // EM56_00.BIN
    { NULL,     NULL },     // 281 // EM56_01.BIN
    { NULL,     NULL },     // 282 // EM56.TIM
    { NULL,     NULL },     // 283 // EM56.EMD
    { NULL,     NULL },     // 284 // EM57_00.BIN
    { NULL,     NULL },     // 285 // EM57_01.BIN
    { NULL,     NULL },     // 286 // EM57.TIM
    { NULL,     NULL },     // 287 // EM57.EMD
    { NULL,     NULL },     // 288 // EM58_00.BIN
    { NULL,     NULL },     // 289 // EM58_01.BIN
    { 0x1466,   0x10420 },  // 290 // EM58.TIM
    { 0x1487,   0x124F0 },  // 291 // EM58.EMD
    { NULL,     NULL },     // 292 // EM59_00.BIN
    { NULL,     NULL },     // 293 // EM59_01.BIN
    { 0x14AC,   0x18620 },  // 294 // EM59.TIM
    { 0x14DD,   0x12C2C },  // 295 // EM59.EMD
    { NULL,     NULL },     // 296 // EM5A_00.BIN
    { NULL,     NULL },     // 297 // EM5A_01.BIN
    { 0x1503,   0x18620 },  // 298 // EM5A.TIM
    { 0x1534,   0x130F0 }   // 299 // EM5A.EMD
};

// CDEMD1_EMS checksum table
#ifdef DISC2
UCHAR cdemd1_sum[300] =
{
     96,  66, 181, 189,   0,   0,  12,  90,   0,   0, 147, 190,   0,   0,  76, 155,   // 0 //
      0,   0,   0,   0,   0,   0,  13, 132,   0,   0, 235, 217,   0,   0, 202, 130,   // 16 //
      0,   0, 156,  80,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 32 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 228,  80,   0,   0, 228,  80,   // 48 //
    111,  76, 250, 172,  74, 107,  26,  50, 162, 140,  37, 140, 228, 197, 219,  29,   // 64 //
    231, 197, 233,  85,   9,  40, 114,   7, 245, 210,  85, 175, 166, 135, 141, 206,   // 80 //
      2,  33,  23, 108,  37,   4,  51,  40, 120,  71,   8,  88, 201, 232,  27, 115,   // 96 //
     49,  18,  13, 232, 232, 201, 117,  93,  23,  54, 217, 252, 222, 255,  22, 117,   // 112 //
     88, 122,  60, 229,  20,  53, 232, 163,   0,   0,   0,   0, 242, 220, 150,  93,   // 128 //
    187, 154, 154,  48,   0,   0,   0,   0,  73, 106, 214,  68, 110,  79, 186,  17,   // 144 //
      0,   0,   0,   0,  23,  54,  60, 252,  96,  67,  71, 222,  76, 108,  51,  27,   // 160 //
      0,   0,   0,   0,   0,   0,   0,   0, 178, 173, 169,  55,  64,  33, 251, 158,   // 176 //
      0,   0, 106,  96,   0,   0, 160, 189,   0,   0, 185, 209,   0,   0,  40, 189,   // 192 //
      0,   0,   4,  61,   0,   0, 121, 108,   0,   0,   0,   0,   0,   0,  18,  58,   // 208 //
      0,   0,  51, 112,   0,   0, 104,  58,   0,   0,  42, 176,   0,   0, 118,  31,   // 224 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 245,  68,   // 240 //
      0,   0,  86,  13,   0,   0,  37,  83,   0,   0,   0,   0,   0,   0,   0,   0,   // 256 //
      0,   0, 254,  13,   0,   0, 193,  86,   0,   0,   0,   0,   0,   0,   0,   0,   // 272 //
      0,   0,  90, 201,   0,   0,  81, 252,   0,   0, 131, 246                        // 288 //
};
#else
// CDEMD1_EMS checksum table
UCHAR cdemd1_sum[300] =
{
    106,  72, 181, 189,   0,   0,  12,  90,   0,   0, 147, 190,   0,   0,  76, 155,   // 0 //
      0,   0,   0,   0,   0,   0,  13, 132,   0,   0, 235, 217,   0,   0, 202, 130,   // 16 //
      0,   0, 156,  80,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 32 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 228,  80,   0,   0, 228,  80,   // 48 //
    222, 253, 250, 172,  18,  51,  26,  50, 162, 140,  37, 140,  20,  53, 219,  29,   // 64 //
    201, 235, 233,  85,   9,  40, 114,   7, 245, 210,  85, 175, 166, 135, 141, 206,   // 80 //
    218, 249,  23, 108,  47,  14,  51,  40, 248, 199,   8,  88,  47,  14,  27, 115,   // 96 //
     49,  18,  13, 232, 232, 201, 117,  93,  86, 119, 217, 252, 222, 255,  22, 117,   // 112 //
     71, 101,  60, 229,  29,  60, 232, 163,   0,   0,   0,   0, 252, 210, 150,  93,   // 128 //
    178, 147, 154,  48,   0,   0,   0,   0,  73, 106, 214,  68, 175, 142, 186,  17,   // 144 //
      0,   0,   0,   0,  86, 119,  60, 252,  40,  11,  71, 222,  76, 108,  51,  27,   // 160 //
      0,   0,   0,   0,   0,   0,   0,   0, 178, 173, 169,  55,  64,  33, 251, 158,   // 176 //
      0,   0, 106,  96,   0,   0, 160, 189,   0,   0, 185, 209,   0,   0,  40, 189,   // 192 //
      0,   0,   4,  61,   0,   0, 121, 108,   0,   0,   0,   0,   0,   0,  18,  58,   // 208 //
      0,   0,  51, 112,   0,   0, 104,  58,   0,   0,  42, 176,   0,   0, 118,  31,   // 224 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 245,  68,   // 240 //
      0,   0,  86,  13,   0,   0,  37,  83,   0,   0,   0,   0,   0,   0,   0,   0,   // 256 //
      0,   0, 254,  13,   0,   0, 193,  86,   0,   0,   0,   0,   0,   0,   0,   0,   // 272 //
      0,   0,  90, 201,   0,   0,  81, 252,   0,   0, 131, 246                        // 288 //
};
#endif

// a third EMD position / size table; not referenced by any code
DATA_POS cdemd2_pos[300] =
{
    { NULL,     NULL },     //   0 // EM10_00.BIN
    { NULL,     NULL },     //   1 // EM10_01.BIN
    { 0x00,     0x10420 },  //   2 // EM10.TIM
    { 0x21,     0x23F60 },  //   3 // EM10.EMD
    { NULL,     NULL },     //   4 // EM11_00.BIN
    { NULL,     NULL },     //   5 // EM11_01.BIN
    { NULL,     NULL },     //   6 // EM11.TIM
    { NULL,     NULL },     //   7 // EM11.EMD
    { NULL,     NULL },     //   8 // EM12_00.BIN
    { NULL,     NULL },     //   9 // EM12_01.BIN
    { 0x69,     0x20820 },  //  10 // EM12.TIM
    { 0xAB,     0x23CF0 },  //  11 // EM12.EMD
    { NULL,     NULL },     //  12 // EM13_00.BIN
    { NULL,     NULL },     //  13 // EM13_01.BIN
    { 0xF3,     0x10420 },  //  14 // EM13.TIM
    { 0x114,    0x23EC0 },  //  15 // EM13.EMD
    { NULL,     NULL },     //  16 // EM14_00.BIN
    { NULL,     NULL },     //  17 // EM14_01.BIN
    { NULL,     NULL },     //  18 // EM14.TIM
    { NULL,     NULL },     //  19 // EM14.EMD
    { NULL,     NULL },     //  20 // EM15_00.BIN
    { NULL,     NULL },     //  21 // EM15_01.BIN
    { NULL,     NULL },     //  22 // EM15.TIM
    { NULL,     NULL },     //  23 // EM15.EMD
    { NULL,     NULL },     //  24 // EM16_00.BIN
    { NULL,     NULL },     //  25 // EM16_01.BIN
    { NULL,     NULL },     //  26 // EM16.TIM
    { NULL,     NULL },     //  27 // EM16.EMD
    { NULL,     NULL },     //  28 // EM17_00.BIN
    { NULL,     NULL },     //  29 // EM17_01.BIN
    { NULL,     NULL },     //  30 // EM17.TIM
    { NULL,     NULL },     //  31 // EM17.EMD
    { NULL,     NULL },     //  32 // EM18_00.BIN
    { NULL,     NULL },     //  33 // EM18_01.BIN
    { NULL,     NULL },     //  34 // EM18.TIM
    { NULL,     NULL },     //  35 // EM18.EMD
    { NULL,     NULL },     //  36 // EM19_00.BIN
    { NULL,     NULL },     //  37 // EM19_01.BIN
    { NULL,     NULL },     //  38 // EM19.TIM
    { NULL,     NULL },     //  39 // EM19.EMD
    { NULL,     NULL },     //  40 // EM1A_00.BIN
    { NULL,     NULL },     //  41 // EM1A_01.BIN
    { NULL,     NULL },     //  42 // EM1A.TIM
    { NULL,     NULL },     //  43 // EM1A.EMD
    { NULL,     NULL },     //  44 // EM1B_00.BIN
    { NULL,     NULL },     //  45 // EM1B_01.BIN
    { NULL,     NULL },     //  46 // EM1B.TIM
    { NULL,     NULL },     //  47 // EM1B.EMD
    { NULL,     NULL },     //  48 // EM1C_00.BIN
    { NULL,     NULL },     //  49 // EM1C_01.BIN
    { NULL,     NULL },     //  50 // EM1C.TIM
    { NULL,     NULL },     //  51 // EM1C.EMD
    { NULL,     NULL },     //  52 // EM1D_00.BIN
    { NULL,     NULL },     //  53 // EM1D_01.BIN
    { NULL,     NULL },     //  54 // EM1D.TIM
    { NULL,     NULL },     //  55 // EM1D.EMD
    { NULL,     NULL },     //  56 // EM1E_00.BIN
    { NULL,     NULL },     //  57 // EM1E_01.BIN
    { NULL,     NULL },     //  58 // EM1E.TIM
    { NULL,     NULL },     //  59 // EM1E.EMD
    { NULL,     NULL },     //  60 // EM1F_00.BIN
    { NULL,     NULL },     //  61 // EM1F_01.BIN
    { 0x15C,    0x20820 },  //  62 // EM1F.TIM
    { 0x19E,    0x22798 },  //  63 // EM1F.EMD
    { NULL,     NULL },     //  64 // EM20_00.BIN
    { NULL,     NULL },     //  65 // EM20_01.BIN
    { 0x1E3,    0x10420 },  //  66 // EM20.TIM
    { 0x204,    0x1D938 },  //  67 // EM20.EMD
    { NULL,     NULL },     //  68 // EM21_00.BIN
    { NULL,     NULL },     //  69 // EM21_01.BIN
    { NULL,     NULL },     //  70 // EM21.TIM
    { NULL,     NULL },     //  71 // EM21.EMD
    { NULL,     NULL },     //  72 // EM22_00.BIN
    { NULL,     NULL },     //  73 // EM22_01.BIN
    { NULL,     NULL },     //  74 // EM22.TIM
    { NULL,     NULL },     //  75 // EM22.EMD
    { NULL,     NULL },     //  76 // EM23_00.BIN
    { NULL,     NULL },     //  77 // EM23_01.BIN
    { NULL,     NULL },     //  78 // EM23.TIM
    { NULL,     NULL },     //  79 // EM23.EMD
    { NULL,     NULL },     //  80 // EM24_00.BIN
    { NULL,     NULL },     //  81 // EM24_01.BIN
    { NULL,     NULL },     //  82 // EM24.TIM
    { NULL,     NULL },     //  83 // EM24.EMD
    { NULL,     NULL },     //  84 // EM25_00.BIN
    { NULL,     NULL },     //  85 // EM25_01.BIN
    { 0x240,    0x10420 },  //  86 // EM25.TIM
    { 0x261,    0xD0C8 },   //  87 // EM25.EMD
    { NULL,     NULL },     //  88 // EM26_00.BIN
    { NULL,     NULL },     //  89 // EM26_01.BIN
    { 0x27C,    0x8220 },   //  90 // EM26.TIM
    { 0x28D,    0x1BB8 },   //  91 // EM26.EMD
    { NULL,     NULL },     //  92 // EM27_00.BIN
    { NULL,     NULL },     //  93 // EM27_01.BIN
    { NULL,     NULL },     //  94 // EM27.TIM
    { NULL,     NULL },     //  95 // EM27.EMD
    { NULL,     NULL },     //  96 // EM28_00.BIN
    { NULL,     NULL },     //  97 // EM28_01.BIN
    { NULL,     NULL },     //  98 // EM28.TIM
    { NULL,     NULL },     //  99 // EM28.EMD
    { NULL,     NULL },     // 100 // EM29_00.BIN
    { NULL,     NULL },     // 101 // EM29_01.BIN
    { 0x291,    0x8220 },   // 102 // EM29.TIM
    { 0x2A2,    0x28D8 },   // 103 // EM29.EMD
    { NULL,     NULL },     // 104 // EM2A_00.BIN
    { NULL,     NULL },     // 105 // EM2A_01.BIN
    { NULL,     NULL },     // 106 // EM2A.TIM
    { NULL,     NULL },     // 107 // EM2A.EMD
    { NULL,     NULL },     // 108 // EM2B_00.BIN
    { NULL,     NULL },     // 109 // EM2B_01.BIN
    { NULL,     NULL },     // 110 // EM2B.TIM
    { NULL,     NULL },     // 111 // EM2B.EMD
    { NULL,     NULL },     // 112 // EM2C_00.BIN
    { NULL,     NULL },     // 113 // EM2C_01.BIN
    { NULL,     NULL },     // 114 // EM2C.TIM
    { NULL,     NULL },     // 115 // EM2C.EMD
    { NULL,     NULL },     // 116 // EM2D_00.BIN
    { NULL,     NULL },     // 117 // EM2D_01.BIN
    { NULL,     NULL },     // 118 // EM2D.TIM
    { NULL,     NULL },     // 119 // EM2D.EMD
    { NULL,     NULL },     // 120 // EM2E_00.BIN
    { NULL,     NULL },     // 121 // EM2E_01.BIN
    { NULL,     NULL },     // 122 // EM2E.TIM
    { NULL,     NULL },     // 123 // EM2E.EMD
    { NULL,     NULL },     // 124 // EM2F_00.BIN
    { NULL,     NULL },     // 125 // EM2F_01.BIN
    { NULL,     NULL },     // 126 // EM2F.TIM
    { NULL,     NULL },     // 127 // EM2F.EMD
    { NULL,     NULL },     // 128 // EM30_00.BIN
    { NULL,     NULL },     // 129 // EM30_01.BIN
    { NULL,     NULL },     // 130 // EM30.TIM
    { NULL,     NULL },     // 131 // EM30.EMD
    { NULL,     NULL },     // 132 // EM31_00.BIN
    { NULL,     NULL },     // 133 // EM31_01.BIN
    { NULL,     NULL },     // 134 // EM31.TIM
    { NULL,     NULL },     // 135 // EM31.EMD
    { NULL,     NULL },     // 136 // EM32_00.BIN
    { NULL,     NULL },     // 137 // EM32_01.BIN
    { NULL,     NULL },     // 138 // EM32.TIM
    { NULL,     NULL },     // 139 // EM32.EMD
    { NULL,     NULL },     // 140 // EM33_00.BIN
    { NULL,     NULL },     // 141 // EM33_01.BIN
    { NULL,     NULL },     // 142 // EM33.TIM
    { NULL,     NULL },     // 143 // EM33.EMD
    { NULL,     NULL },     // 144 // EM34_00.BIN
    { NULL,     NULL },     // 145 // EM34_01.BIN
    { NULL,     NULL },     // 146 // EM34.TIM
    { NULL,     NULL },     // 147 // EM34.EMD
    { NULL,     NULL },     // 148 // EM35_00.BIN
    { NULL,     NULL },     // 149 // EM35_01.BIN
    { NULL,     NULL },     // 150 // EM35.TIM
    { NULL,     NULL },     // 151 // EM35.EMD
    { NULL,     NULL },     // 152 // EM36_00.BIN
    { NULL,     NULL },     // 153 // EM36_01.BIN
    { NULL,     NULL },     // 154 // EM36.TIM
    { NULL,     NULL },     // 155 // EM36.EMD
    { NULL,     NULL },     // 156 // EM37_00.BIN
    { NULL,     NULL },     // 157 // EM37_01.BIN
    { NULL,     NULL },     // 158 // EM37.TIM
    { NULL,     NULL },     // 159 // EM37.EMD
    { NULL,     NULL },     // 160 // EM38_00.BIN
    { NULL,     NULL },     // 161 // EM38_01.BIN
    { NULL,     NULL },     // 162 // EM38.TIM
    { NULL,     NULL },     // 163 // EM38.EMD
    { NULL,     NULL },     // 164 // EM39_00.BIN
    { NULL,     NULL },     // 165 // EM39_01.BIN
    { NULL,     NULL },     // 166 // EM39.TIM
    { NULL,     NULL },     // 167 // EM39.EMD
    { NULL,     NULL },     // 168 // EM3A_00.BIN
    { NULL,     NULL },     // 169 // EM3A_01.BIN
    { NULL,     NULL },     // 170 // EM3A.TIM
    { NULL,     NULL },     // 171 // EM3A.EMD
    { NULL,     NULL },     // 172 // EM3B_00.BIN
    { NULL,     NULL },     // 173 // EM3B_01.BIN
    { NULL,     NULL },     // 174 // EM3B.TIM
    { NULL,     NULL },     // 175 // EM3B.EMD
    { NULL,     NULL },     // 176 // EM3C_00.BIN
    { NULL,     NULL },     // 177 // EM3C_01.BIN
    { NULL,     NULL },     // 178 // EM3C.TIM
    { NULL,     NULL },     // 179 // EM3C.EMD
    { NULL,     NULL },     // 180 // EM3D_00.BIN
    { NULL,     NULL },     // 181 // EM3D_01.BIN
    { NULL,     NULL },     // 182 // EM3D.TIM
    { NULL,     NULL },     // 183 // EM3D.EMD
    { NULL,     NULL },     // 184 // EM3E_00.BIN
    { NULL,     NULL },     // 185 // EM3E_01.BIN
    { NULL,     NULL },     // 186 // EM3E.TIM
    { NULL,     NULL },     // 187 // EM3E.EMD
    { NULL,     NULL },     // 188 // EM3F_00.BIN
    { NULL,     NULL },     // 189 // EM3F_01.BIN
    { NULL,     NULL },     // 190 // EM3F.TIM
    { NULL,     NULL },     // 191 // EM3F.EMD
    { NULL,     NULL },     // 192 // EM40_00.BIN
    { NULL,     NULL },     // 193 // EM40_01.BIN
    { NULL,     NULL },     // 194 // EM40.TIM
    { NULL,     NULL },     // 195 // EM40.EMD
    { NULL,     NULL },     // 196 // EM41_00.BIN
    { NULL,     NULL },     // 197 // EM41_01.BIN
    { NULL,     NULL },     // 198 // EM41.TIM
    { NULL,     NULL },     // 199 // EM41.EMD
    { NULL,     NULL },     // 200 // EM42_00.BIN
    { NULL,     NULL },     // 201 // EM42_01.BIN
    { NULL,     NULL },     // 202 // EM42.TIM
    { NULL,     NULL },     // 203 // EM42.EMD
    { NULL,     NULL },     // 204 // EM43_00.BIN
    { NULL,     NULL },     // 205 // EM43_01.BIN
    { NULL,     NULL },     // 206 // EM43.TIM
    { NULL,     NULL },     // 207 // EM43.EMD
    { NULL,     NULL },     // 208 // EM44_00.BIN
    { NULL,     NULL },     // 209 // EM44_01.BIN
    { NULL,     NULL },     // 210 // EM44.TIM
    { NULL,     NULL },     // 211 // EM44.EMD
    { NULL,     NULL },     // 212 // EM45_00.BIN
    { NULL,     NULL },     // 213 // EM45_01.BIN
    { 0x2A8,    0x10420 },  // 214 // EM45.TIM
    { 0x2C9,    0x120FC },  // 215 // EM45.EMD
    { NULL,     NULL },     // 216 // EM46_00.BIN
    { NULL,     NULL },     // 217 // EM46_01.BIN
    { NULL,     NULL },     // 218 // EM46.TIM
    { NULL,     NULL },     // 219 // EM46.EMD
    { NULL,     NULL },     // 220 // EM47_00.BIN
    { NULL,     NULL },     // 221 // EM47_01.BIN
    { 0x2EE,    0x18620 },  // 222 // EM47.TIM
    { 0x31F,    0xC834 },   // 223 // EM47.EMD
    { NULL,     NULL },     // 224 // EM48_00.BIN
    { NULL,     NULL },     // 225 // EM48_01.BIN
    { NULL,     NULL },     // 226 // EM48.TIM
    { NULL,     NULL },     // 227 // EM48.EMD
    { NULL,     NULL },     // 228 // EM49_00.BIN
    { NULL,     NULL },     // 229 // EM49_01.BIN
    { 0x339,    0x18620 },  // 230 // EM49.TIM
    { 0x36A,    0xC834 },   // 231 // EM49.EMD
    { NULL,     NULL },     // 232 // EM4A_00.BIN
    { NULL,     NULL },     // 233 // EM4A_01.BIN
    { NULL,     NULL },     // 234 // EM4A.TIM
    { NULL,     NULL },     // 235 // EM4A.EMD
    { NULL,     NULL },     // 236 // EM4B_00.BIN
    { NULL,     NULL },     // 237 // EM4B_01.BIN
    { NULL,     NULL },     // 238 // EM4B.TIM
    { NULL,     NULL },     // 239 // EM4B.EMD
    { NULL,     NULL },     // 240 // EM4C_00.BIN
    { NULL,     NULL },     // 241 // EM4C_01.BIN
    { NULL,     NULL },     // 242 // EM4C.TIM
    { NULL,     NULL },     // 243 // EM4C.EMD
    { NULL,     NULL },     // 244 // EM4D_00.BIN
    { NULL,     NULL },     // 245 // EM4D_01.BIN
    { NULL,     NULL },     // 246 // EM4D.TIM
    { NULL,     NULL },     // 247 // EM4D.EMD
    { NULL,     NULL },     // 248 // EM4E_00.BIN
    { NULL,     NULL },     // 249 // EM4E_01.BIN
    { NULL,     NULL },     // 250 // EM4E.TIM
    { NULL,     NULL },     // 251 // EM4E.EMD
    { NULL,     NULL },     // 252 // EM4F_00.BIN
    { NULL,     NULL },     // 253 // EM4F_01.BIN
    { NULL,     NULL },     // 254 // EM4F.TIM
    { NULL,     NULL },     // 255 // EM4F.EMD
    { NULL,     NULL },     // 256 // EM50_00.BIN
    { NULL,     NULL },     // 257 // EM50_01.BIN
    { 0x384,    0x18620 },  // 258 // EM50.TIM
    { 0x3B5,    0x124D8 },  // 259 // EM50.EMD
    { NULL,     NULL },     // 260 // EM51_00.BIN
    { NULL,     NULL },     // 261 // EM51_01.BIN
    { NULL,     NULL },     // 262 // EM51.TIM
    { NULL,     NULL },     // 263 // EM51.EMD
    { NULL,     NULL },     // 264 // EM52_00.BIN
    { NULL,     NULL },     // 265 // EM52_01.BIN
    { NULL,     NULL },     // 266 // EM52.TIM
    { NULL,     NULL },     // 267 // EM52.EMD
    { NULL,     NULL },     // 268 // EM53_00.BIN
    { NULL,     NULL },     // 269 // EM53_01.BIN
    { NULL,     NULL },     // 270 // EM53.TIM
    { NULL,     NULL },     // 271 // EM53.EMD
    { NULL,     NULL },     // 272 // EM54_00.BIN
    { NULL,     NULL },     // 273 // EM54_01.BIN
    { NULL,     NULL },     // 274 // EM54.TIM
    { NULL,     NULL },     // 275 // EM54.EMD
    { NULL,     NULL },     // 276 // EM55_00.BIN
    { NULL,     NULL },     // 277 // EM55_01.BIN
    { NULL,     NULL },     // 278 // EM55.TIM
    { NULL,     NULL },     // 279 // EM55.EMD
    { NULL,     NULL },     // 280 // EM56_00.BIN
    { NULL,     NULL },     // 281 // EM56_01.BIN
    { NULL,     NULL },     // 282 // EM56.TIM
    { NULL,     NULL },     // 283 // EM56.EMD
    { NULL,     NULL },     // 284 // EM57_00.BIN
    { NULL,     NULL },     // 285 // EM57_01.BIN
    { NULL,     NULL },     // 286 // EM57.TIM
    { NULL,     NULL },     // 287 // EM57.EMD
    { NULL,     NULL },     // 288 // EM58_00.BIN
    { NULL,     NULL },     // 289 // EM58_01.BIN
    { 0x3DA,    0x10420 },  // 290 // EM58.TIM
    { 0x3FB,    0x124F0 },  // 291 // EM58.EMD
    { NULL,     NULL },     // 292 // EM59_00.BIN
    { NULL,     NULL },     // 293 // EM59_01.BIN
    { 0x420,    0x18620 },  // 294 // EM59.TIM
    { 0x451,    0x12C2C },  // 295 // EM59.EMD
    { NULL,     NULL },     // 296 // EM5A_00.BIN
    { NULL,     NULL },     // 297 // EM5A_01.BIN
    { 0x477,    0x18620 },  // 298 // EM5A.TIM
    { 0x4A8,    0x130F0 }   // 299 // EM5A.EMD
};

// checksum table paired with cdemd2_pos; not referenced by any code
UCHAR cdemd2_sum[300] =
{
      0,   0, 181, 189,   0,   0,   0,   0,   0,   0, 147, 190,   0,   0,  76, 155,   // 0 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 16 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 32 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 228,  80,   // 48 //
      0,   0, 250, 172,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 64 //
      0,   0,   0,   0,   0,   0, 114,   7,   0,   0,  85, 175,   0,   0,   0,   0,   // 80 //
      0,   0,   0,   0,   0,   0,  51,  40,   0,   0,   0,   0,   0,   0,   0,   0,   // 96 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 112 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 128 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 144 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 160 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 176 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 192 //
      0,   0,   0,   0,   0,   0, 121, 108,   0,   0,   0,   0,   0,   0,  18,  58,   // 208 //
      0,   0,   0,   0,   0,   0, 104,  58,   0,   0,   0,   0,   0,   0,   0,   0,   // 224 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 240 //
      0,   0,  86,  13,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 256 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 272 //
      0,   0,  90, 201,   0,   0,  81, 252,   0,   0, 131, 246                        // 288 //
};

// a fourth EMD position / size table (184 entries); not referenced by any code
DATA_POS cdemd3_pos[184] =
{
    { 0x00,     0xCFA8 },   //   0 // EM10_00.BIN
    { 0x1A,     0xCFA8 },   //   1 // EM10_01.BIN
    { 0x34,     0x10420 },  //   2 // EM10.TIM
    { 0x55,     0x23DCC },  //   3 // EM10.EMD
    { NULL,     NULL },     //   4 // EM11_00.BIN
    { NULL,     NULL },     //   5 // EM11_01.BIN
    { 0x9D,     0x10420 },  //   6 // EM11.TIM
    { 0xBE,     0x247DC },  //   7 // EM11.EMD
    { NULL,     NULL },     //   8 // EM12_00.BIN
    { NULL,     NULL },     //   9 // EM12_01.BIN
    { 0x107,    0x20820 },  //  10 // EM12.TIM
    { 0x149,    0x23B5C },  //  11 // EM12.EMD
    { NULL,     NULL },     //  12 // EM13_00.BIN
    { NULL,     NULL },     //  13 // EM13_01.BIN
    { 0x191,    0x10420 },  //  14 // EM13.TIM
    { 0x1B2,    0x23D2C },  //  15 // EM13.EMD
    { NULL,     NULL },     //  16 // EM14_00.BIN
    { NULL,     NULL },     //  17 // EM14_01.BIN
    { NULL,     NULL },     //  18 // EM14.TIM
    { NULL,     NULL },     //  19 // EM14.EMD
    { NULL,     NULL },     //  20 // EM15_00.BIN
    { NULL,     NULL },     //  21 // EM15_01.BIN
    { 0x1FA,    0x10420 },  //  22 // EM15.TIM
    { 0x21B,    0x23CAC },  //  23 // EM15.EMD
    { NULL,     NULL },     //  24 // EM16_00.BIN
    { NULL,     NULL },     //  25 // EM16_01.BIN
    { 0x263,    0x10420 },  //  26 // EM16.TIM
    { 0x284,    0x23A5C },  //  27 // EM16.EMD
    { NULL,     NULL },     //  28 // EM17_00.BIN
    { NULL,     NULL },     //  29 // EM17_01.BIN
    { 0x2CC,    0x10420 },  //  30 // EM17.TIM
    { 0x2ED,    0x24E98 },  //  31 // EM17.EMD
    { NULL,     NULL },     //  32 // EM18_00.BIN
    { NULL,     NULL },     //  33 // EM18_01.BIN
    { 0x337,    0x10420 },  //  34 // EM18.TIM
    { 0x358,    0x22604 },  //  35 // EM18.EMD
    { NULL,     NULL },     //  36 // EM19_00.BIN
    { NULL,     NULL },     //  37 // EM19_01.BIN
    { NULL,     NULL },     //  38 // EM19.TIM
    { NULL,     NULL },     //  39 // EM19.EMD
    { NULL,     NULL },     //  40 // EM1A_00.BIN
    { NULL,     NULL },     //  41 // EM1A_01.BIN
    { NULL,     NULL },     //  42 // EM1A.TIM
    { NULL,     NULL },     //  43 // EM1A.EMD
    { NULL,     NULL },     //  44 // EM1B_00.BIN
    { NULL,     NULL },     //  45 // EM1B_01.BIN
    { NULL,     NULL },     //  46 // EM1B.TIM
    { NULL,     NULL },     //  47 // EM1B.EMD
    { NULL,     NULL },     //  48 // EM1C_00.BIN
    { NULL,     NULL },     //  49 // EM1C_01.BIN
    { NULL,     NULL },     //  50 // EM1C.TIM
    { NULL,     NULL },     //  51 // EM1C.EMD
    { NULL,     NULL },     //  52 // EM1D_00.BIN
    { NULL,     NULL },     //  53 // EM1D_01.BIN
    { NULL,     NULL },     //  54 // EM1D.TIM
    { NULL,     NULL },     //  55 // EM1D.EMD
    { NULL,     NULL },     //  56 // EM1E_00.BIN
    { NULL,     NULL },     //  57 // EM1E_01.BIN
    { 0x39D,    0x20820 },  //  58 // EM1E.TIM
    { 0x3DF,    0x22604 },  //  59 // EM1E.EMD
    { NULL,     NULL },     //  60 // EM1F_00.BIN
    { NULL,     NULL },     //  61 // EM1F_01.BIN
    { 0x424,    0x20820 },  //  62 // EM1F.TIM
    { 0x466,    0x22604 },  //  63 // EM1F.EMD
    { 0x4AB,    0x56F6 },   //  64 // EM20_00.BIN
    { 0x4B6,    0x56F6 },   //  65 // EM20_01.BIN
    { 0x4C1,    0x10420 },  //  66 // EM20.TIM
    { 0x4E2,    0x1D938 },  //  67 // EM20.EMD
    { 0x51E,    0x4A88 },   //  68 // EM21_00.BIN
    { 0x528,    0x4A88 },   //  69 // EM21_01.BIN
    { 0x532,    0x8220 },   //  70 // EM21.TIM
    { 0x543,    0x7E28 },   //  71 // EM21.EMD
    { 0x553,    0x7698 },   //  72 // EM22_00.BIN
    { 0x562,    0x7698 },   //  73 // EM22_01.BIN
    { 0x571,    0x10420 },  //  74 // EM22.TIM
    { 0x592,    0x2AB74 },  //  75 // EM22.EMD
    { 0x5E8,    0x48E8 },   //  76 // EM23_00.BIN
    { 0x5F2,    0x48E8 },   //  77 // EM23_01.BIN
    { 0x5FC,    0x20820 },  //  78 // EM23.TIM
    { 0x63E,    0x2E318 },  //  79 // EM23.EMD
    { 0x69B,    0x5D90 },   //  80 // EM24_00.BIN
    { 0x6A7,    0x5D90 },   //  81 // EM24_01.BIN
    { 0x6B3,    0x10420 },  //  82 // EM24.TIM
    { 0x6D4,    0x1FAB0 },  //  83 // EM24.EMD
    { 0x714,    0x6684 },   //  84 // EM25_00.BIN
    { 0x721,    0x6684 },   //  85 // EM25_01.BIN
    { 0x72E,    0x10420 },  //  86 // EM25.TIM
    { 0x74F,    0xD0C8 },   //  87 // EM25.EMD
    { 0x76A,    0x10F2 },   //  88 // EM26_00.BIN
    { 0x76D,    0x10F2 },   //  89 // EM26_01.BIN
    { 0x770,    0x8220 },   //  90 // EM26.TIM
    { 0x781,    0x1A14 },   //  91 // EM26.EMD
    { 0x785,    0x389C },   //  92 // EM27_00.BIN
    { 0x78D,    0x389C },   //  93 // EM27_01.BIN
    { 0x795,    0x8220 },   //  94 // EM27.TIM
    { 0x7A6,    0x9AD0 },   //  95 // EM27.EMD
    { 0x7BA,    0x67B0 },   //  96 // EM28_00.BIN
    { 0x7C7,    0x67B0 },   //  97 // EM28_01.BIN
    { 0x7D4,    0x20820 },  //  98 // EM28.TIM
    { 0x816,    0x2DF0C },  //  99 // EM28.EMD
    { 0x872,    0x1E84 },   // 100 // EM29_00.BIN
    { 0x876,    0x1E84 },   // 101 // EM29_01.BIN
    { 0x87A,    0x8220 },   // 102 // EM29.TIM
    { 0x88B,    0x3110 },   // 103 // EM29.EMD
    { 0x892,    0x4E28 },   // 104 // EM2A_00.BIN
    { 0x89C,    0x4E28 },   // 105 // EM2A_01.BIN
    { 0x8A6,    0x10420 },  // 106 // EM2A.TIM
    { 0x8C7,    0x21C84 },  // 107 // EM2A.EMD
    { 0x90B,    0x4D68 },   // 108 // EM2B_00.BIN
    { 0x915,    0x4D68 },   // 109 // EM2B_01.BIN
    { 0x91F,    0x18620 },  // 110 // EM2B.TIM
    { 0x950,    0x22278 },  // 111 // EM2B.EMD
    { 0x995,    0x1F4 },    // 112 // EM2C_00.BIN
    { 0x996,    0x1F4 },    // 113 // EM2C_01.BIN
    { 0x997,    0x8220 },   // 114 // EM2C.TIM
    { 0x9A8,    0x3E5C },   // 115 // EM2C.EMD
    { 0x9B0,    0x1528 },   // 116 // EM2D_00.BIN
    { 0x9B3,    0x1528 },   // 117 // EM2D_01.BIN
    { 0x9B6,    0x8220 },   // 118 // EM2D.TIM
    { 0x9C7,    0x6020 },   // 119 // EM2D.EMD
    { 0x9D4,    0x5A82 },   // 120 // EM2E_00.BIN
    { 0x9E0,    0x5A82 },   // 121 // EM2E_01.BIN
    { 0x9EC,    0x10420 },  // 122 // EM2E.TIM
    { 0xA0D,    0x34ECC },  // 123 // EM2E.EMD
    { 0xA77,    0x2464 },   // 124 // EM2F_00.BIN
    { 0xA7C,    0x2464 },   // 125 // EM2F_01.BIN
    { 0xA81,    0x8220 },   // 126 // EM2F.TIM
    { 0xA92,    0x1578 },   // 127 // EM2F.EMD
    { 0xA95,    0x76AC },   // 128 // EM30_00.BIN
    { 0xAA4,    0x76AC },   // 129 // EM30_01.BIN
    { 0xAB3,    0x18620 },  // 130 // EM30.TIM
    { 0xAE4,    0x2527C },  // 131 // EM30.EMD
    { 0xB2F,    0x7D58 },   // 132 // EM31_00.BIN
    { 0xB3F,    0x7D58 },   // 133 // EM31_01.BIN
    { 0xB4F,    0x18620 },  // 134 // EM31.TIM
    { 0xB80,    0x2F264 },  // 135 // EM31.EMD
    { NULL,     NULL },     // 136 // EM32_00.BIN
    { NULL,     NULL },     // 137 // EM32_01.BIN
    { NULL,     NULL },     // 138 // EM32.TIM
    { NULL,     NULL },     // 139 // EM32.EMD
    { 0xBDF,    0x67B8 },   // 140 // EM33_00.BIN
    { 0xBEC,    0x67B8 },   // 141 // EM33_01.BIN
    { 0xBF9,    0x18620 },  // 142 // EM33.TIM
    { 0xC2A,    0x320A8 },  // 143 // EM33.EMD
    { 0xC8F,    0xB090 },   // 144 // EM34_00.BIN
    { 0xCA6,    0xB090 },   // 145 // EM34_01.BIN
    { 0xCBD,    0x18620 },  // 146 // EM34.TIM
    { 0xCEE,    0x42D94 },  // 147 // EM34.EMD
    { NULL,     NULL },     // 148 // EM35_00.BIN
    { NULL,     NULL },     // 149 // EM35_01.BIN
    { NULL,     NULL },     // 150 // EM35.TIM
    { NULL,     NULL },     // 151 // EM35.EMD
    { 0xD74,    0x5A20 },   // 152 // EM36_00.BIN
    { 0xD80,    0x5A20 },   // 153 // EM36_01.BIN
    { 0xD8C,    0x20620 },  // 154 // EM36.TIM
    { 0xDCD,    0x1B6D4 },  // 155 // EM36.EMD
    { 0xE04,    0x59D4 },   // 156 // EM37_00.BIN
    { 0xE10,    0x59D4 },   // 157 // EM37_01.BIN
    { 0xE1C,    0x8220 },   // 158 // EM37.TIM
    { 0xE2D,    0xE7F0 },   // 159 // EM37.EMD
    { NULL,     NULL },     // 160 // EM38_00.BIN
    { NULL,     NULL },     // 161 // EM38_01.BIN
    { NULL,     NULL },     // 162 // EM38.TIM
    { NULL,     NULL },     // 163 // EM38.EMD
    { 0xE4A,    0x5A82 },   // 164 // EM39_00.BIN
    { 0xE56,    0x5A82 },   // 165 // EM39_01.BIN
    { 0xE62,    0x10420 },  // 166 // EM39.TIM
    { 0xE83,    0x34ECC },  // 167 // EM39.EMD
    { 0xEED,    0x4E80 },   // 168 // EM3A_00.BIN
    { 0xEF7,    0x4E80 },   // 169 // EM3A_01.BIN
    { 0xF01,    0x10420 },  // 170 // EM3A.TIM
    { 0xF22,    0xAA5C },   // 171 // EM3A.EMD
    { 0xF38,    0x14D6 },   // 172 // EM3B_00.BIN
    { 0xF3B,    0x14D6 },   // 173 // EM3B_01.BIN
    { 0xF3E,    0x8220 },   // 174 // EM3B.TIM
    { 0xF4F,    0xD98 },    // 175 // EM3B.EMD
    { NULL,     NULL },     // 176 // EM3C_00.BIN
    { NULL,     NULL },     // 177 // EM3C_01.BIN
    { NULL,     NULL },     // 178 // EM3C.TIM
    { NULL,     NULL },     // 179 // EM3C.EMD
    { NULL,     NULL },     // 180 // EM3D_00.BIN
    { NULL,     NULL },     // 181 // EM3D_01.BIN
    { NULL,     NULL },     // 182 // EM3D.TIM
    { NULL,     NULL }      // 183 // EM3D.EMD
};

// checksum table paired with cdemd3_pos; not referenced by any code
UCHAR cdemd3_sum[184] =
{
     38,   7, 181, 135,   0,   0,  12, 190,   0,   0, 147,  22,   0,   0,  76, 125,   // 0 //
      0,   0,   0,   0,   0,   0,  13, 248,   0,   0, 235, 111,   0,   0, 202, 236,   // 16 //
      0,   0, 156, 253,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   // 32 //
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 228, 253,   0,   0, 228, 253,   // 48 //
     87, 116, 250, 133, 243, 210,  26, 164, 155, 181,  37, 224, 155, 186, 219, 137,   // 64 //
    229, 199, 233,  85, 147, 178, 114,   7,  94, 121,  85, 195,  84, 117, 141,  20,   // 80 //
     21,  54,  23,  52, 151, 182,  51, 184, 141, 178,   8, 209,  72, 105,  27, 176,   // 96 //
     49,  18,  13,  71, 232, 201, 117,  79, 179, 146, 217,  21, 222, 255,  22, 117,   // 112 //
    135, 165,  60, 100,  90, 123, 232, 217,   0,   0,   0,   0, 140, 162, 150,   2,   // 128 //
     16,  49, 154, 152,   0,   0,   0,   0, 175, 140, 214,  68,  43,  10, 186,  28,   // 144 //
      0,   0,   0,   0, 179, 146,  60,  21,   4,  39,  71, 171,  76, 108,  51,  27,   // 160 //
      0,   0,   0,   0,   0,   0,   0,   0                                            // 176 //
};

#endif      // _CD_EMD_H_
