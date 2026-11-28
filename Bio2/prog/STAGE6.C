/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE6.C
 */
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "CONFIG.H"
#include "ROOM.H"
#include <ASM.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "STAGE6.H"
#include "CD.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "SND.H"
#include "SUB.H"
#include "DOOR.H"
#include "ESP_R.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"

/* Message text: each line is a run of font codes ending at the 0xFE terminator (Stage6_update
   copies one more character of the line at a time until it reaches 0xFE); the 0x00 bytes inside
   a line are word breaks. The lines are stored back to back, each followed by a NUL;
   Stage6_msg_ptr_tbl points at the start of each line. Entries 3 and 18 of the pointer table are
   the blank line Stage6_msg_empty. */
UCHAR Stage6_msg_text[368] =
    "\035\000D=V=N@KQO\000RENQO\000D=O\376\000"
    ">AAJ\000@APA\077PA@\000EJOE@A\376\000"
    "PDA\000PN=JOLKNP\000PN=EJ\001\376\000"
    ".APQNJ\000PK\000PDA\000LKHE\077A\376\000"
    "LNA\077EJ\077P\030\000BEJ@\376\000"
    "PDA\000\011\020\000OLA\077E=H\000>KI>O\012\376\000"
    "HK\077=PA@\000SEPDEJ\000=J@\000QOA\376\000"
    "PDAI\000PK\000EJ\077EJAN=PA\000=HH\376\000"
    "PN=\077AO\000KB\000PDA\000RENQO\032\032\376\000"
    "\035HPDKQCD\000QJGJKSJ\376\000"
    "PDNA=PO\000=J@\000PANNKNO\376\000"
    "SEHH\000>A\000AJ\077KQJPANA@\376\000"
    "PDNKQCDKQP\000UKQN\376\000"
    "IEOOEKJ\030\000PDA\000B=PA\000KB\000=HH\376\000"
    "PDA\000DQI=JGEJ@\000@ALAJ@O\376\000"
    "QLKJ\000UKQN\000EIIA@E=PA\376\000"
    "=\077PEKJ\001\001\376\000"
    "#++ \000(1\037'\032\376";

// byte offset of each message line in Stage6_msg_text; not read by any code
USHORT Stage6_msg_ofs_tbl[18] =
{
    0,    // 0 //
    23,    // 1 //
    45,    // 2 //
    67,    // 3 //
    89,    // 4 //
    105,    // 5 //
    128,    // 6 //
    152,    // 7 //
    176,    // 8 //
    199,    // 9 //
    217,    // 10 //
    238,    // 11 //
    259,    // 12 //
    276,    // 13 //
    302,    // 14 //
    325,    // 15 //
    346,    // 16 //
    356,    // 17 //
};

// blank message line
UCHAR Stage6_msg_empty[2] = { 0xFE, 0x00 };

// pointers to each message line (entries 3 and 18 are the blank line)
UCHAR* Stage6_msg_ptr_tbl[20] =
{
    Stage6_msg_text + 0x0,          // 0 //
    Stage6_msg_text + 0x17,         // 1 //
    Stage6_msg_text + 0x2D,         // 2 //
    Stage6_msg_empty,               // 3 //
    Stage6_msg_text + 0x43,         // 4 //
    Stage6_msg_text + 0x59,         // 5 //
    Stage6_msg_text + 0x69,         // 6 //
    Stage6_msg_text + 0x80,         // 7 //
    Stage6_msg_text + 0x98,         // 8 //
    Stage6_msg_text + 0xB0,         // 9 //
    Stage6_msg_text + 0xC7,         // 10 //
    Stage6_msg_text + 0xD9,         // 11 //
    Stage6_msg_text + 0xEE,         // 12 //
    Stage6_msg_text + 0x103,        // 13 //
    Stage6_msg_text + 0x114,        // 14 //
    Stage6_msg_text + 0x12E,        // 15 //
    Stage6_msg_text + 0x145,        // 16 //
    Stage6_msg_text + 0x15A,        // 17 //
    Stage6_msg_empty,               // 18 //
    Stage6_msg_text + 0x164         // 19 //
};

// typing delay of each character, indexed by Stage6_msg_idx_a: a character stays the newest one for value + 1 frames
UCHAR Stage6_msg_len_tbl[332] =
{
    0x05,    // 0 //
    0x0A,    // 1 //
    0x05,    // 2 //
    0x03,    // 3 //
    0x05,    // 4 //
    0x03,    // 5 //
    0x05,    // 6 //
    0x05,    // 7 //
    0x03,    // 8 //
    0x03,    // 9 //
    0x05,    // 10 //
    0x0A,    // 11 //
    0x05,    // 12 //
    0x03,    // 13 //
    0x05,    // 14 //
    0x03,    // 15 //
    0x05,    // 16 //
    0x0A,    // 17 //
    0x05,    // 18 //
    0x03,    // 19 //
    0x05,    // 20 //
    0x05,    // 21 //
    0x03,    // 22 //
    0x03,    // 23 //
    0x05,    // 24 //
    0x0A,    // 25 //
    0x05,    // 26 //
    0x03,    // 27 //
    0x05,    // 28 //
    0x03,    // 29 //
    0x05,    // 30 //
    0x05,    // 31 //
    0x03,    // 32 //
    0x05,    // 33 //
    0x0A,    // 34 //
    0x03,    // 35 //
    0x05,    // 36 //
    0x05,    // 37 //
    0x03,    // 38 //
    0x05,    // 39 //
    0x03,    // 40 //
    0x05,    // 41 //
    0x05,    // 42 //
    0x03,    // 43 //
    0x0A,    // 44 //
    0x05,    // 45 //
    0x05,    // 46 //
    0x03,    // 47 //
    0x05,    // 48 //
    0x05,    // 49 //
    0x05,    // 50 //
    0x03,    // 51 //
    0x05,    // 52 //
    0x05,    // 53 //
    0x0A,    // 54 //
    0x05,    // 55 //
    0x05,    // 56 //
    0x03,    // 57 //
    0x03,    // 58 //
    0x05,    // 59 //
    0x06,    // 60 //
    0x05,    // 61 //
    0x03,    // 62 //
    0x05,    // 63 //
    0x03,    // 64 //
    0x05,    // 65 //
    0x05,    // 66 //
    0x0A,    // 67 //
    0x05,    // 68 //
    0x03,    // 69 //
    0x0A,    // 70 //
    0x05,    // 71 //
    0x05,    // 72 //
    0x03,    // 73 //
    0x0A,    // 74 //
    0x05,    // 75 //
    0x03,    // 76 //
    0x05,    // 77 //
    0x03,    // 78 //
    0x05,    // 79 //
    0x03,    // 80 //
    0x05,    // 81 //
    0x05,    // 82 //
    0x03,    // 83 //
    0x05,    // 84 //
    0x03,    // 85 //
    0x05,    // 86 //
    0x05,    // 87 //
    0x05,    // 88 //
    0x0A,    // 89 //
    0x05,    // 90 //
    0x03,    // 91 //
    0x05,    // 92 //
    0x05,    // 93 //
    0x05,    // 94 //
    0x05,    // 95 //
    0x03,    // 96 //
    0x0A,    // 97 //
    0x06,    // 98 //
    0x06,    // 99 //
    0x0A,    // 100 //
    0x05,    // 101 //
    0x05,    // 102 //
    0x03,    // 103 //
    0x05,    // 104 //
    0x03,    // 105 //
    0x03,    // 106 //
    0x05,    // 107 //
    0x0A,    // 108 //
    0x05,    // 109 //
    0x03,    // 110 //
    0x05,    // 111 //
    0x05,    // 112 //
    0x05,    // 113 //
    0x06,    // 114 //
    0x05,    // 115 //
    0x03,    // 116 //
    0x05,    // 117 //
    0x03,    // 118 //
    0x05,    // 119 //
    0x03,    // 120 //
    0x05,    // 121 //
    0x0A,    // 122 //
    0x05,    // 123 //
    0x03,    // 124 //
    0x05,    // 125 //
    0x05,    // 126 //
    0x03,    // 127 //
    0x05,    // 128 //
    0x0A,    // 129 //
    0x03,    // 130 //
    0x05,    // 131 //
    0x05,    // 132 //
    0x0A,    // 133 //
    0x03,    // 134 //
    0x05,    // 135 //
    0x03,    // 136 //
    0x05,    // 137 //
    0x05,    // 138 //
    0x03,    // 139 //
    0x05,    // 140 //
    0x0A,    // 141 //
    0x05,    // 142 //
    0x03,    // 143 //
    0x0A,    // 144 //
    0x03,    // 145 //
    0x05,    // 146 //
    0x05,    // 147 //
    0x03,    // 148 //
    0x05,    // 149 //
    0x03,    // 150 //
    0x05,    // 151 //
    0x03,    // 152 //
    0x05,    // 153 //
    0x03,    // 154 //
    0x0A,    // 155 //
    0x03,    // 156 //
    0x05,    // 157 //
    0x03,    // 158 //
    0x05,    // 159 //
    0x05,    // 160 //
    0x03,    // 161 //
    0x05,    // 162 //
    0x03,    // 163 //
    0x05,    // 164 //
    0x0A,    // 165 //
    0x03,    // 166 //
    0x05,    // 167 //
    0x0A,    // 168 //
    0x05,    // 169 //
    0x05,    // 170 //
    0x03,    // 171 //
    0x0A,    // 172 //
    0x05,    // 173 //
    0x03,    // 174 //
    0x05,    // 175 //
    0x03,    // 176 //
    0x05,    // 177 //
    0x06,    // 178 //
    0x06,    // 179 //
    0x03,    // 180 //
    0x05,    // 181 //
    0x05,    // 182 //
    0x05,    // 183 //
    0x03,    // 184 //
    0x03,    // 185 //
    0x05,    // 186 //
    0x05,    // 187 //
    0x0A,    // 188 //
    0x03,    // 189 //
    0x05,    // 190 //
    0x05,    // 191 //
    0x05,    // 192 //
    0x03,    // 193 //
    0x05,    // 194 //
    0x05,    // 195 //
    0x05,    // 196 //
    0x05,    // 197 //
    0x05,    // 198 //
    0x03,    // 199 //
    0x03,    // 200 //
    0x05,    // 201 //
    0x05,    // 202 //
    0x0A,    // 203 //
    0x03,    // 204 //
    0x05,    // 205 //
    0x05,    // 206 //
    0x0A,    // 207 //
    0x05,    // 208 //
    0x03,    // 209 //
    0x05,    // 210 //
    0x05,    // 211 //
    0x03,    // 212 //
    0x05,    // 213 //
    0x05,    // 214 //
    0x05,    // 215 //
    0x03,    // 216 //
    0x05,    // 217 //
    0x05,    // 218 //
    0x0A,    // 219 //
    0x05,    // 220 //
    0x03,    // 221 //
    0x0A,    // 222 //
    0x03,    // 223 //
    0x05,    // 224 //
    0x05,    // 225 //
    0x03,    // 226 //
    0x03,    // 227 //
    0x05,    // 228 //
    0x05,    // 229 //
    0x03,    // 230 //
    0x05,    // 231 //
    0x03,    // 232 //
    0x05,    // 233 //
    0x05,    // 234 //
    0x05,    // 235 //
    0x05,    // 236 //
    0x03,    // 237 //
    0x03,    // 238 //
    0x05,    // 239 //
    0x05,    // 240 //
    0x03,    // 241 //
    0x03,    // 242 //
    0x05,    // 243 //
    0x0A,    // 244 //
    0x05,    // 245 //
    0x03,    // 246 //
    0x03,    // 247 //
    0x05,    // 248 //
    0x05,    // 249 //
    0x03,    // 250 //
    0x05,    // 251 //
    0x05,    // 252 //
    0x03,    // 253 //
    0x03,    // 254 //
    0x05,    // 255 //
    0x06,    // 256 //
    0x0A,    // 257 //
    0x05,    // 258 //
    0x05,    // 259 //
    0x03,    // 260 //
    0x0A,    // 261 //
    0x05,    // 262 //
    0x03,    // 263 //
    0x05,    // 264 //
    0x03,    // 265 //
    0x0A,    // 266 //
    0x03,    // 267 //
    0x05,    // 268 //
    0x0A,    // 269 //
    0x03,    // 270 //
    0x05,    // 271 //
    0x04,    // 272 //
    0x05,    // 273 //
    0x05,    // 274 //
    0x03,    // 275 //
    0x0A,    // 276 //
    0x05,    // 277 //
    0x03,    // 278 //
    0x05,    // 279 //
    0x03,    // 280 //
    0x05,    // 281 //
    0x05,    // 282 //
    0x03,    // 283 //
    0x05,    // 284 //
    0x05,    // 285 //
    0x0A,    // 286 //
    0x05,    // 287 //
    0x03,    // 288 //
    0x05,    // 289 //
    0x03,    // 290 //
    0x05,    // 291 //
    0x05,    // 292 //
    0x05,    // 293 //
    0x03,    // 294 //
    0x05,    // 295 //
    0x03,    // 296 //
    0x05,    // 297 //
    0x0A,    // 298 //
    0x05,    // 299 //
    0x03,    // 300 //
    0x03,    // 301 //
    0x05,    // 302 //
    0x0A,    // 303 //
    0x03,    // 304 //
    0x05,    // 305 //
    0x05,    // 306 //
    0x03,    // 307 //
    0x05,    // 308 //
    0x03,    // 309 //
    0x03,    // 310 //
    0x05,    // 311 //
    0x03,    // 312 //
    0x03,    // 313 //
    0x05,    // 314 //
    0x05,    // 315 //
    0x03,    // 316 //
    0x03,    // 317 //
    0x05,    // 318 //
    0x06,    // 319 //
    0x06,    // 320 //
    0x05,    // 321 //
    0x03,    // 322 //
    0x03,    // 323 //
    0x05,    // 324 //
    0x0A,    // 325 //
    0x05,    // 326 //
    0x03,    // 327 //
    0x05,    // 328 //
    0x05,    // 329 //
    0x05,    // 330 //
    0x00,    // 331 //
};

// flash object sprite table, 10 bytes per entry: texture page x, CLUT x / 16, CLUT y (16 bits), u, v,
// texture width, texture height, screen width, screen height
UCHAR Stage6_poly_tbl[140] =
{
    // entry 0
    0x0C,   // 0 //
    0x00,   // 1 //
    0xF1,   // 2 //
    0x01,   // 3 //
    0x00,   // 4 //
    0x00,   // 5 //
    0xFF,   // 6 //
    0x20,   // 7 //
    0xFF,   // 8 //
    0x20,   // 9 //
    // entry 1
    0x0C,   // 10 //
    0x00,   // 11 //
    0xF1,   // 12 //
    0x01,   // 13 //
    0x00,   // 14 //
    0x20,   // 15 //
    0xFF,   // 16 //
    0x20,   // 17 //
    0xFF,   // 18 //
    0x20,   // 19 //
    // entry 2
    0x0C,   // 20 //
    0x00,   // 21 //
    0xF1,   // 22 //
    0x01,   // 23 //
    0x00,   // 24 //
    0x40,   // 25 //
    0xFF,   // 26 //
    0x20,   // 27 //
    0xFF,   // 28 //
    0x20,   // 29 //
    // entry 3
    0x0C,   // 30 //
    0x00,   // 31 //
    0xF1,   // 32 //
    0x01,   // 33 //
    0x00,   // 34 //
    0x60,   // 35 //
    0xFF,   // 36 //
    0x20,   // 37 //
    0xFF,   // 38 //
    0x20,   // 39 //
    // entry 4
    0x0C,   // 40 //
    0x00,   // 41 //
    0xF1,   // 42 //
    0x01,   // 43 //
    0x00,   // 44 //
    0x80,   // 45 //
    0xFF,   // 46 //
    0x20,   // 47 //
    0xFF,   // 48 //
    0x20,   // 49 //
    // entry 5
    0x0C,   // 50 //
    0x00,   // 51 //
    0xF1,   // 52 //
    0x01,   // 53 //
    0x00,   // 54 //
    0xA0,   // 55 //
    0xFF,   // 56 //
    0x20,   // 57 //
    0xFF,   // 58 //
    0x20,   // 59 //
    // entry 6
    0x0E,   // 60 //
    0x00,   // 61 //
    0xF3,   // 62 //
    0x01,   // 63 //
    0x00,   // 64 //
    0x00,   // 65 //
    0x78,   // 66 //
    0xB4,   // 67 //
    0x50,   // 68 //
    0x78,   // 69 //
    // entry 7
    0x0E,   // 70 //
    0x00,   // 71 //
    0xF3,   // 72 //
    0x01,   // 73 //
    0x03,   // 74 //
    0x14,   // 75 //
    0x78,   // 76 //
    0xB4,   // 77 //
    0x50,   // 78 //
    0x78,   // 79 //
    // entry 8
    0x0E,   // 80 //
    0x00,   // 81 //
    0xF3,   // 82 //
    0x01,   // 83 //
    0x05,   // 84 //
    0x1E,   // 85 //
    0x78,   // 86 //
    0xB4,   // 87 //
    0x50,   // 88 //
    0x78,   // 89 //
    // entry 9
    0x0E,   // 90 //
    0x00,   // 91 //
    0xF3,   // 92 //
    0x01,   // 93 //
    0x07,   // 94 //
    0x00,   // 95 //
    0x78,   // 96 //
    0xB4,   // 97 //
    0x50,   // 98 //
    0x78,   // 99 //
    // entry 10
    0x0E,   // 100 //
    0x00,   // 101 //
    0xF3,   // 102 //
    0x01,   // 103 //
    0x00,   // 104 //
    0x4B,   // 105 //
    0x78,   // 106 //
    0xB4,   // 107 //
    0x50,   // 108 //
    0x78,   // 109 //
    // entry 11
    0x0E,   // 110 //
    0x00,   // 111 //
    0xF3,   // 112 //
    0x01,   // 113 //
    0x05,   // 114 //
    0x32,   // 115 //
    0x78,   // 116 //
    0xB4,   // 117 //
    0x50,   // 118 //
    0x78,   // 119 //
    // entry 12
    0x0E,   // 120 //
    0x00,   // 121 //
    0xF3,   // 122 //
    0x01,   // 123 //
    0x03,   // 124 //
    0x28,   // 125 //
    0x78,   // 126 //
    0xB4,   // 127 //
    0x50,   // 128 //
    0x78,   // 129 //
    // entry 13
    0x0E,   // 130 //
    0x00,   // 131 //
    0xF3,   // 132 //
    0x01,   // 133 //
    0x07,   // 134 //
    0x4B,   // 135 //
    0x78,   // 136 //
    0xB4,   // 137 //
    0x50,   // 138 //
    0x78    // 139 //
};

// flash object table, 8 bytes per entry: visibility (bit 0 = drawn), type, one byte no code reads,
// Stage6_poly_tbl index, screen x (16 bits), screen y (16 bits)
UCHAR Stage6_obj_tbl[160] =
{
    // entry 0
    0x00,   // 0 //
    0x00,   // 1 //
    0x02,   // 2 //
    0x00,   // 3 //
    0x20,   // 4 //
    0x00,   // 5 //
    0xB4,   // 6 //
    0x00,   // 7 //
    // entry 1
    0x00,   // 8 //
    0x01,   // 9 //
    0x02,   // 10 //
    0x00,   // 11 //
    0x20,   // 12 //
    0x00,   // 13 //
    0xB4,   // 14 //
    0x00,   // 15 //
    // entry 2
    0x00,   // 16 //
    0x00,   // 17 //
    0x02,   // 18 //
    0x01,   // 19 //
    0x20,   // 20 //
    0x00,   // 21 //
    0xB4,   // 22 //
    0x00,   // 23 //
    // entry 3
    0x00,   // 24 //
    0x01,   // 25 //
    0x02,   // 26 //
    0x01,   // 27 //
    0x20,   // 28 //
    0x00,   // 29 //
    0xB4,   // 30 //
    0x00,   // 31 //
    // entry 4
    0x00,   // 32 //
    0x00,   // 33 //
    0x02,   // 34 //
    0x02,   // 35 //
    0x20,   // 36 //
    0x00,   // 37 //
    0xB4,   // 38 //
    0x00,   // 39 //
    // entry 5
    0x00,   // 40 //
    0x01,   // 41 //
    0x02,   // 42 //
    0x02,   // 43 //
    0x20,   // 44 //
    0x00,   // 45 //
    0xB4,   // 46 //
    0x00,   // 47 //
    // entry 6
    0x00,   // 48 //
    0x00,   // 49 //
    0x02,   // 50 //
    0x03,   // 51 //
    0x20,   // 52 //
    0x00,   // 53 //
    0xB4,   // 54 //
    0x00,   // 55 //
    // entry 7
    0x00,   // 56 //
    0x01,   // 57 //
    0x02,   // 58 //
    0x03,   // 59 //
    0x20,   // 60 //
    0x00,   // 61 //
    0xB4,   // 62 //
    0x00,   // 63 //
    // entry 8
    0x00,   // 64 //
    0x00,   // 65 //
    0x02,   // 66 //
    0x04,   // 67 //
    0x20,   // 68 //
    0x00,   // 69 //
    0xB4,   // 70 //
    0x00,   // 71 //
    // entry 9
    0x00,   // 72 //
    0x01,   // 73 //
    0x02,   // 74 //
    0x04,   // 75 //
    0x20,   // 76 //
    0x00,   // 77 //
    0xB4,   // 78 //
    0x00,   // 79 //
    // entry 10
    0x00,   // 80 //
    0x00,   // 81 //
    0x02,   // 82 //
    0x05,   // 83 //
    0x20,   // 84 //
    0x00,   // 85 //
    0xB4,   // 86 //
    0x00,   // 87 //
    // entry 11
    0x00,   // 88 //
    0x01,   // 89 //
    0x02,   // 90 //
    0x05,   // 91 //
    0x20,   // 92 //
    0x00,   // 93 //
    0xB4,   // 94 //
    0x00,   // 95 //
    // entry 12
    0x00,   // 96 //
    0x10,   // 97 //
    0x00,   // 98 //
    0x06,   // 99 //
    0x05,   // 100 //
    0x00,   // 101 //
    0x0F,   // 102 //
    0x00,   // 103 //
    // entry 13
    0x00,   // 104 //
    0x10,   // 105 //
    0x00,   // 106 //
    0x07,   // 107 //
    0x50,   // 108 //
    0x00,   // 109 //
    0x0F,   // 110 //
    0x00,   // 111 //
    // entry 14
    0x00,   // 112 //
    0x10,   // 113 //
    0x00,   // 114 //
    0x08,   // 115 //
    0xA0,   // 116 //
    0x00,   // 117 //
    0x0F,   // 118 //
    0x00,   // 119 //
    // entry 15
    0x00,   // 120 //
    0x10,   // 121 //
    0x00,   // 122 //
    0x09,   // 123 //
    0xEB,   // 124 //
    0x00,   // 125 //
    0x0F,   // 126 //
    0x00,   // 127 //
    // entry 16
    0x00,   // 128 //
    0x10,   // 129 //
    0x00,   // 130 //
    0x0A,   // 131 //
    0x05,   // 132 //
    0x00,   // 133 //
    0x69,   // 134 //
    0x00,   // 135 //
    // entry 17
    0x00,   // 136 //
    0x10,   // 137 //
    0x00,   // 138 //
    0x0B,   // 139 //
    0x50,   // 140 //
    0x00,   // 141 //
    0x69,   // 142 //
    0x00,   // 143 //
    // entry 18
    0x00,   // 144 //
    0x10,   // 145 //
    0x00,   // 146 //
    0x0C,   // 147 //
    0xA0,   // 148 //
    0x00,   // 149 //
    0x69,   // 150 //
    0x00,   // 151 //
    // entry 19
    0x00,   // 152 //
    0x10,   // 153 //
    0x00,   // 154 //
    0x0D,   // 155 //
    0xEB,   // 156 //
    0x00,   // 157 //
    0x69,   // 158 //
    0x00    // 159 //
};

// CLUT offsets (in 16-pixel steps) the random flicker phase picks from
UCHAR Stage6_rnd_tbl[8] =
{
    0x00,    // 0 //
    0x02,    // 1 //
    0x04,    // 2 //
    0x06,    // 3 //
    0x08,    // 4 //
    0x0A,    // 5 //
    0x0C,    // 6 //
    0x0E,    // 7 //
};

// CD file numbers for the 3 stage TIM loads
USHORT Stage6_file_tbl[3] = { OPEN05_TIM, OPEN06_TIM, OPEN07_TIM };

// stage 6 BS size table
USHORT Bs_size6[24][16] =
{
    { 0x9070, 0x8D2C, 0x7594, 0x8D88, 0xA594, 0x9B6C, 0x7994, 0x9E88, 0x6F60, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 0 //
    { 0x5D5C, 0x7650, 0xBECC, 0x7808, 0x7A08, 0x69B8, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 1 //
    { 0x5D6C, 0x663C, 0x9AFC, 0x9AB4, 0x51B0, 0x519C, 0x54C0, 0x7040, 0x64A4, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 2 //
    { 0x4EE0, 0xB2B8, 0x84C4, 0x91F4, 0xA76C, 0x7CBC, 0x9F24, 0xA588, 0x92C0, 0x6524, 0xC6D8, 0xAE78, 0x60B0, 0x585C, 0x576C, 0x9684 },    // 3 //
    { 0x9C90, 0x6FDC, 0xC33C, 0xB478, 0x6178, 0x6700, 0xD0E4, 0xAC10, 0x42CC, 0x5454, 0xA830, 0x6B2C, 0x9C58, 0x7510, 0x588C, 0x7470 },    // 4 //
    { 0x8178, 0x6CC0, 0xE640, 0xBB20, 0x9940, 0x54FC, 0xBDF8, 0x9684, 0x7470, 0x6EC0, 0x64F0, 0x540C, 0x0008, 0x0008, 0x0008, 0x0008 },    // 5 //
    { 0x76DC, 0x8DB0, 0x6F2C, 0x76D8, 0x5DC4, 0x9630, 0x7008, 0x5BBC, 0x6288, 0x6D50, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 6 //
    { 0x7B48, 0x87B4, 0x7358, 0x69E0, 0x635C, 0x5998, 0xA90C, 0x7A18, 0x59F0, 0x5A1C, 0x5750, 0x7588, 0x6FCC, 0x7008, 0x0008, 0x0008 },    // 7 //
    { 0xAF04, 0x8494, 0xB740, 0x5060, 0x6EE8, 0x9074, 0x5688, 0xC5F4, 0x8870, 0x7464, 0xDCFC, 0x9B50, 0x6868, 0x6128, 0x626C, 0x6204 },    // 8 //
    { 0x7188, 0x78D8, 0x58C0, 0x70F8, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 9 //
    { 0x6540, 0x876C, 0x83C4, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 10 //
    { 0x6E10, 0x9700, 0xB0F8, 0x4ED4, 0x7508, 0x9978, 0x6B00, 0xC0C8, 0xCF20, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 11 //
    { 0x5A14, 0xBA20, 0x92A4, 0x984C, 0x5358, 0xACC4, 0x6A98, 0x8EBC, 0x7CC0, 0x6E04, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 12 //
    { 0x7034, 0xA6E4, 0xB974, 0x6ED4, 0x7EBC, 0x6EBC, 0x6F80, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 13 //
    { 0x69A4, 0x79B4, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 14 //
    { 0x661C, 0x6B4C, 0x7C98, 0x74BC, 0x7C48, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 15 //
    { 0x55BC, 0x7CBC, 0x82F0, 0x529C, 0x64F8, 0x503C, 0x9E14, 0x7A38, 0x32B8, 0x7CC8, 0x831C, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 16 //
    { 0xAF04, 0x8494, 0xB740, 0xCA04, 0x6EE8, 0x9074, 0x9598, 0xC5F4, 0x8870, 0x7464, 0xDCFC, 0x9B50, 0x50B0, 0x52DC, 0x80A0, 0x5168 },    // 17 //
    { 0x7358, 0x8628, 0x87D4, 0x9D24, 0xA1D8, 0x9E0C, 0x7BA4, 0x77C4, 0x6138, 0x78C8, 0xDAC8, 0xD854, 0x0008, 0x0008, 0x0008, 0x0008 },    // 18 //
    { 0xB838, 0xB524, 0x8340, 0xC2D4, 0x6244, 0x7298, 0x7280, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },    // 19 //
    { 0x4D94, 0x51D8, 0xC330, 0xA12C, 0x6800, 0x6F1C, 0x5654, 0x5E30, 0x78B4, 0x5E64, 0x5848, 0x5204, 0x58B0, 0x7C2C, 0x0008, 0x0008 },    // 20 //
    { 0x8D74, 0x985C, 0xC244, 0x86FC, 0xBB34, 0x9E68, 0x8FB4, 0x9FCC, 0xBF10, 0xAC5C, 0x90E4, 0x6E28, 0x71B0, 0x5A84, 0x0008, 0x0008 },    // 21 //
    { 0x5A08, 0xCD08, 0xCC00, 0xA8DC, 0x9A10, 0x63A8, 0x7760, 0xA100, 0xE708, 0x782C, 0x5034, 0xD6F0, 0x0008, 0x0008, 0x0008, 0x0008 },    // 22 //
    { 0x8A24, 0xE6E4, 0xE958, 0xCAB8, 0x85DC, 0xA02C, 0xA568, 0x91A4, 0x7D00, 0x9934, 0xA440, 0x8C98, 0x5BA4, 0x9458, 0x8B18, 0xC62C },    // 23 //
};

// stage 6 BS checksum table
UCHAR Bs_check_sum6[24][16] =
{
    { 0xCF, 0x51, 0xCA, 0xED, 0x74, 0x19, 0x52, 0x3D, 0xC1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 0 //
    { 0xFC, 0x87, 0x4F, 0xA2, 0xF6, 0xAD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 1 //
    { 0x4D, 0xBC, 0x07, 0x11, 0xBA, 0xB8, 0xE1, 0x28, 0xE8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 2 //
    { 0x63, 0xBD, 0xF2, 0x15, 0xF6, 0xFD, 0xEE, 0xC8, 0x57, 0xF8, 0x87, 0x39, 0x58, 0xC7, 0x96, 0xE6 },    // 3 //
    { 0x11, 0xFD, 0x69, 0x48, 0x60, 0x47, 0x0B, 0xB1, 0x10, 0x58, 0x92, 0x9C, 0xF2, 0xC7, 0x27, 0x2A },    // 4 //
    { 0xE3, 0x47, 0x36, 0x57, 0x34, 0x85, 0x9E, 0xE6, 0x2A, 0x71, 0x18, 0x51, 0x00, 0x00, 0x00, 0x00 },    // 5 //
    { 0x2B, 0xA8, 0xC9, 0xE4, 0x56, 0x9E, 0x9D, 0xC3, 0xBF, 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 6 //
    { 0x88, 0xEB, 0x4C, 0x44, 0x71, 0xE1, 0xE8, 0x30, 0x99, 0x7C, 0x7C, 0x61, 0x95, 0x9D, 0x00, 0x00 },    // 7 //
    { 0xEE, 0xB9, 0x77, 0xB1, 0x46, 0xA4, 0xD2, 0x73, 0x0F, 0x93, 0x92, 0x26, 0xA6, 0x18, 0x3A, 0xEB },    // 8 //
    { 0x08, 0xEF, 0x82, 0xDF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 9 //
    { 0xE5, 0xEA, 0x83, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 10 //
    { 0x1A, 0x8D, 0x50, 0x59, 0x46, 0x3C, 0x43, 0xE5, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 11 //
    { 0x86, 0x47, 0x90, 0xA6, 0x86, 0x19, 0x6E, 0xD4, 0xDC, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 12 //
    { 0xD0, 0x75, 0xE8, 0x15, 0x49, 0xCF, 0x95, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 13 //
    { 0xCF, 0xEA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 14 //
    { 0x50, 0xA7, 0xC9, 0x43, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 15 //
    { 0xE5, 0xD3, 0x0E, 0x40, 0xF4, 0x75, 0xBD, 0xD6, 0x69, 0x01, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 16 //
    { 0xEE, 0xB9, 0x77, 0x9B, 0x46, 0xA4, 0x1A, 0x73, 0x0F, 0x93, 0x92, 0x26, 0x73, 0x5E, 0xDE, 0x55 },    // 17 //
    { 0x56, 0x5C, 0x9C, 0x47, 0xF4, 0x7B, 0xD1, 0x67, 0x61, 0x1B, 0xD1, 0xCA, 0x00, 0x00, 0x00, 0x00 },    // 18 //
    { 0x1B, 0xC6, 0x3C, 0x91, 0x4C, 0x2A, 0xA5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },    // 19 //
    { 0xB1, 0xAA, 0x74, 0x73, 0xD0, 0x59, 0xC6, 0xAC, 0xD1, 0x03, 0x29, 0x56, 0xA8, 0x64, 0x00, 0x00 },    // 20 //
    { 0x88, 0xD7, 0x67, 0xB1, 0xB2, 0x0F, 0x62, 0xD4, 0x70, 0xFC, 0xA8, 0xBE, 0xBC, 0xDC, 0x00, 0x00 },    // 21 //
    { 0x55, 0x0F, 0x21, 0x3E, 0x9F, 0xA7, 0xD2, 0x79, 0x70, 0xF7, 0xF8, 0x1F, 0x00, 0x00, 0x00, 0x00 },    // 22 //
    { 0xD7, 0x26, 0x07, 0xEA, 0x95, 0x40, 0xC8, 0x82, 0x57, 0x8C, 0x11, 0x4A, 0xBC, 0x7D, 0x20, 0xBF },    // 23 //
};

// stage 6 XA sector table
#ifdef DISC2
USHORT Xa_sector06[60][3] =
{
    { 0x000B, 0x0000, 0x001B },    // 0 //
    { 0x000A, 0x00A0, 0x001D },    // 1 //
    { 0x000C, 0x001A, 0x000C },    // 2 //
    { 0x000B, 0x009B, 0x000F },    // 3 //
    { 0x000A, 0x00BD, 0x0010 },    // 4 //
    { 0x000A, 0x0082, 0x001E },    // 5 //
    { 0x0003, 0x00B8, 0x0015 },    // 6 //
    { 0x0008, 0x008D, 0x002B },    // 7 //
    { 0x000B, 0x001B, 0x001B },    // 8 //
    { 0x000B, 0x0036, 0x001B },    // 9 //
    { 0x000C, 0x003C, 0x000A },    // 10 //
    { 0x0002, 0x0000, 0x0088 },    // 11 //
    { 0x0002, 0x0088, 0x0043 },    // 12 //
    { 0x0007, 0x0063, 0x0034 },    // 13 //
    { 0x0009, 0x0094, 0x0023 },    // 14 //
    { 0x000B, 0x0051, 0x0017 },    // 15 //
    { 0x000B, 0x00B9, 0x000D },    // 16 //
    { 0x0009, 0x0026, 0x0025 },    // 17 //
    { 0x000C, 0x0000, 0x000D },    // 18 //
    { 0x0005, 0x0000, 0x006D },    // 19 //
    { 0x0007, 0x0097, 0x0033 },    // 20 //
    { 0x0008, 0x0061, 0x002C },    // 21 //
    { 0x0008, 0x00B8, 0x0012 },    // 22 //
    { 0x0008, 0x0032, 0x002F },    // 23 //
    { 0x000B, 0x00AA, 0x000F },    // 24 //
    { 0x0003, 0x0000, 0x007A },    // 25 //
    { 0x000B, 0x007A, 0x0011 },    // 26 //
    { 0x0009, 0x00B7, 0x0012 },    // 27 //
    { 0x0000, 0x0000, 0x00CD },    // 28 //
    { 0x000B, 0x008B, 0x0010 },    // 29 //
    { 0x0001, 0x00A7, 0x0026 },    // 30 //
    { 0x000B, 0x0068, 0x0012 },    // 31 //
    { 0x0009, 0x0000, 0x0026 },    // 32 //
    { 0x0009, 0x0070, 0x0024 },    // 33 //
    { 0x0006, 0x006B, 0x0054 },    // 34 //
    { 0x000C, 0x0046, 0x000A },    // 35 //
    { 0x000A, 0x0043, 0x0020 },    // 36 //
    { 0x000C, 0x0026, 0x000B },    // 37 //
    { 0x000C, 0x0064, 0x0008 },    // 38 //
    { 0x0006, 0x00BF, 0x000E },    // 39 //
    { 0x000A, 0x0022, 0x0021 },    // 40 //
    { 0x000B, 0x00C6, 0x0007 },    // 41 //
    { 0x000C, 0x006C, 0x0007 },    // 42 //
    { 0x000A, 0x0063, 0x001F },    // 43 //
    { 0x000C, 0x0073, 0x0007 },    // 44 //
    { 0x0004, 0x0000, 0x0074 },    // 45 //
    { 0x0007, 0x0000, 0x0063 },    // 46 //
    { 0x000C, 0x007A, 0x0006 },    // 47 //
    { 0x000C, 0x0031, 0x000B },    // 48 //
    { 0x0009, 0x004B, 0x0025 },    // 49 //
    { 0x000C, 0x000D, 0x000D },    // 50 //
    { 0x000C, 0x0050, 0x000A },    // 51 //
    { 0x0005, 0x006D, 0x005E },    // 52 //
    { 0x000A, 0x0000, 0x0022 },    // 53 //
    { 0x0003, 0x007A, 0x003E },    // 54 //
    { 0x0004, 0x0074, 0x0058 },    // 55 //
    { 0x0008, 0x0000, 0x0032 },    // 56 //
    { 0x000C, 0x005A, 0x000A },    // 57 //
    { 0x0001, 0x0000, 0x00A7 },    // 58 //
    { 0x0006, 0x0000, 0x006B },    // 59 //
};
#else
USHORT Xa_sector06[66][3] =
{
    { 0x000D, 0x0086, 0x001B },    // 0 //
    { 0x0006, 0x00BF, 0x000D },    // 1 //
    { 0x0003, 0x0000, 0x0080 },    // 2 //
    { 0x0007, 0x0068, 0x0048 },    // 3 //
    { 0x000B, 0x00C2, 0x000B },    // 4 //
    { 0x0004, 0x0000, 0x007C },    // 5 //
    { 0x000F, 0x0031, 0x000D },    // 6 //
    { 0x0007, 0x0000, 0x0068 },    // 7 //
    { 0x000A, 0x006F, 0x0035 },    // 8 //
    { 0x000B, 0x0034, 0x0033 },    // 9 //
    { 0x000E, 0x0032, 0x0016 },    // 10 //
    { 0x000E, 0x0048, 0x0016 },    // 11 //
    { 0x000D, 0x0046, 0x0020 },    // 12 //
    { 0x0005, 0x0000, 0x006C },    // 13 //
    { 0x000D, 0x0066, 0x0020 },    // 14 //
    { 0x000C, 0x0000, 0x002B },    // 15 //
    { 0x0008, 0x0066, 0x0048 },    // 16 //
    { 0x000F, 0x0077, 0x0009 },    // 17 //
    { 0x0005, 0x00C6, 0x0006 },    // 18 //
    { 0x000F, 0x0063, 0x000A },    // 19 //
    { 0x0001, 0x00A7, 0x0026 },    // 20 //
    { 0x0009, 0x007F, 0x003C },    // 21 //
    { 0x0006, 0x006B, 0x0054 },    // 22 //
    { 0x000F, 0x006D, 0x000A },    // 23 //
    { 0x000E, 0x009F, 0x0014 },    // 24 //
    { 0x000E, 0x00B3, 0x0013 },    // 25 //
    { 0x000B, 0x0067, 0x002E },    // 26 //
    { 0x000A, 0x00A4, 0x0029 },    // 27 //
    { 0x0002, 0x0000, 0x0088 },    // 28 //
    { 0x000F, 0x0058, 0x000B },    // 29 //
    { 0x0009, 0x00BB, 0x0011 },    // 30 //
    { 0x0003, 0x0080, 0x004B },    // 31 //
    { 0x0009, 0x0000, 0x0040 },    // 32 //
    { 0x0007, 0x00B0, 0x001C },    // 33 //
    { 0x0008, 0x0000, 0x0066 },    // 34 //
    { 0x000F, 0x003E, 0x000D },    // 35 //
    { 0x0004, 0x007C, 0x0049 },    // 36 //
    { 0x000C, 0x00A4, 0x0026 },    // 37 //
    { 0x0008, 0x00AE, 0x001F },    // 38 //
    { 0x000C, 0x002B, 0x002A },    // 39 //
    { 0x000D, 0x00BC, 0x000F },    // 40 //
    { 0x000E, 0x0000, 0x001A },    // 41 //
    { 0x000E, 0x005E, 0x0016 },    // 42 //
    { 0x000E, 0x0074, 0x0016 },    // 43 //
    { 0x000A, 0x0039, 0x0036 },    // 44 //
    { 0x000B, 0x0000, 0x0034 },    // 45 //
    { 0x000C, 0x0055, 0x0028 },    // 46 //
    { 0x000D, 0x0000, 0x0023 },    // 47 //
    { 0x000F, 0x0013, 0x000F },    // 48 //
    { 0x000E, 0x001A, 0x0018 },    // 49 //
    { 0x0004, 0x00C5, 0x0008 },    // 50 //
    { 0x000D, 0x00A1, 0x001B },    // 51 //
    { 0x000C, 0x007D, 0x0027 },    // 52 //
    { 0x0002, 0x0088, 0x0041 },    // 53 //
    { 0x000E, 0x008A, 0x0015 },    // 54 //
    { 0x0009, 0x0040, 0x003F },    // 55 //
    { 0x000A, 0x0000, 0x0039 },    // 56 //
    { 0x0005, 0x006C, 0x005A },    // 57 //
    { 0x000F, 0x0000, 0x0013 },    // 58 //
    { 0x000F, 0x0022, 0x000F },    // 59 //
    { 0x000D, 0x0023, 0x0023 },    // 60 //
    { 0x000B, 0x0095, 0x002D },    // 61 //
    { 0x000F, 0x004B, 0x000D },    // 62 //
    { 0x0000, 0x0000, 0x00CD },    // 63 //
    { 0x0001, 0x0000, 0x00A7 },    // 64 //
    { 0x0006, 0x0000, 0x006B },    // 65 //
};
#endif

#ifndef DISC2
/* initialised bytes, not part of the uninitialised work block below and not read by any code;
   kept as part of the overlay image */
UCHAR Stage6_data_tail[4] =
{
    0x06,    // 0 //
    0x4F,    // 1 //
    0x6C,    // 2 //
    0x64,    // 3 //
};
#endif

// Stage 6 work data (uninitialised, overlay COMMON block).

UCHAR Stage6_dmy_type;        // unreferenced padding byte

UCHAR Stage6_cut_sel_0;        // cut number saved by Stage6_init and restored by Stage6_exit

UCHAR Stage6_exit_req_type;        // nonzero: the next finished fade-out calls Stage6_exit

ULONG Stage6_flash_flg;        // object select mask for Stage6_set_visi, bit n = object n

ULONG Stage6_msg_idx_a;        // Stage6_msg_len_tbl index: characters typed on the current page

SHORT Stage6_fade_step_mode;        // added to Stage6_fade_value every frame

USHORT Stage6_unused_bc6e_id0;        // set to 0xFF3D by Stage6_init, never read

ULONG Stage6_msg_chr_t;        // char index in line

UCHAR Stage6_msg_buf_w[32];        // message print buffer

ULONG Stage6_mess_line;        // line index on the current page

ULONG Stage6_msg_timer;        // frame timer for the character delay and the line and page-end pauses

UCHAR Stage6_fade_num_0;        // fade slot Stage6_exit tests with Fade_status (set to 0)

USHORT Stage6_flash_ph_0;        // 0: timed sequence, 1: random flicker

UCHAR Stage6_rnd_prev_0;        // previous random CLUT offset

LONG Stage6_f_cnt;        // frame counter, steps from -2 back to -2 instead of reaching -1; not otherwise read

// unreferenced padding
UCHAR Stage6_dmy_b[34];

SHORT Stage6_fade_value;        // level written to fade slot 0 every frame

ULONG Stage6_msg_state_type0;        // message state machine step

UCHAR Stage6_unused_bcd8_end0;        // set to 1 by Stage6_init, never read

SHORT Stage6_object_num;        // number of objects

UCHAR Stage6_unused_bcdc_min;        // set to 1 by Stage6_init, never read

USHORT Stage6_flash_timer_end;        // flash sequence frame counter

UCHAR Stage6_rnd_clut_p;        // current random CLUT offset

USHORT Stage6_unused_bce2;        // cleared by Stage6_init, never read

UCHAR Stage6_msg_bs;        // first Stage6_msg_ptr_tbl entry of the current page (0 or 10)

LIGHT_CUT_DATA* Stage6_light_bak_w;        // room's pLight pointer saved by Stage6_init

UCHAR Stage6_unused_bcec;        // cleared by Stage6_init, never read

UCHAR* Stage6_obj_adr_top;        // current object table pointer

ULONG Stage6_unused;        // unreferenced

ULONG Stage6_msg_cnt;        // loop index for message draw

// per-Cbuf_id primitive buffer: one block of POLY_FT4 per double-buffer index
POLY_FT4 Stage6_poly_buf[2][32];

static VOID Stage6_main(VOID)
{
    Stage6_init();
    Stage6_update();
}

static VOID Stage6_init(VOID)
{
    /* Reserves 0x10..0x37 of this frame; these bytes are never read or written, only
       reserved to keep the frame's size fixed. */
    volatile UCHAR frame_reserve[40];
    USHORT i;                // texture slot index, then frame countdown
    SHORT saveStageNo;       // stage number saved around the stage 7 XA playback
    UCHAR saveCbuf;          // draw buffer index saved while both buffers are faded
    UCHAR* pClut;            // alias for G.Cclut, which is lowered by 3 before the XA playback and not raised again here

    Task_suspend(0);
    G.Stop_flg |= 0x2000000;
    Bg_set_mode(2, 0);
    SetGeomScreen(200);
    SetGeomOffset(0, 0);
    Stage6_unused_bcdc_min = 1;
    Stage6_rnd_prev_0 = 1;
    Stage6_unused_bcd8_end0 = 1;
    Main.Vloop = 0;
    Stage6_object_num = 20;
    Stage6_light_bak_w = (G.pRoom)->pLight;
    Stage6_unused_bce2 = 0;
    Stage6_rnd_clut_p = 0;
    Stage6_flash_ph_0 = 0;
    Stage6_fade_num_0 = 0;
    Stage6_flash_timer_end = 0;
    Stage6_flash_flg = 0;
    Stage6_unused_bcec = 0;
    Stage6_f_cnt = 0;
    Stage6_exit_req_type = 0;
    Stage6_msg_bs = 0;
    Stage6_msg_state_type0 = 0;
    Stage6_mess_line = 0;
    Stage6_msg_chr_t = 0;
    Stage6_msg_timer = 0;
    Stage6_msg_idx_a = 0;
    Stage6_fade_value = 0;
    Stage6_fade_step_mode = 0;
    Stage6_unused_bc6e_id0 = 0xFF3D;
    Stage6_cut_sel_0 = (UCHAR)G.SaveData.Cut_no;
    for (i = 0; i < 3; i++)
    {
        while (Cd_read(Stage6_file_tbl[i], (ULONG*)TIMFile, 1, (UCHAR*)"OP_TIM_LD") == -1)
        {
            ;
        }
        G.Ctpage = i + 12;
        Mapping_tim((ULONG*)TIMFile);
        Task_sleep(1);
    }
    // starts XA segment 2 with Stage_no temporarily 7, which makes Xa_play use its special Xa_sector00 table and Xa_no[8]
    pClut = &G.Cclut;
    saveStageNo = G.SaveData.Stage_no;
    G.SaveData.Stage_no = 7;
    *pClut -= 3;
    Xa_play(0, 2);
    G.SaveData.Stage_no = saveStageNo;
    saveCbuf = G.Cbuf_id;
    Cd.Vol = 0x6C;
    Stage6_obj_adr_top = Stage6_obj_tbl;
    G.Cbuf_id = 0;
    Fade_adjust(0, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(1, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(2, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(3, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    G.Cbuf_id = 1;
    Fade_adjust(0, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(1, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(2, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    Fade_adjust(3, 0xFFFFFFFF, 0xFFFFFF, (RECT*)0x0);
    G.Cbuf_id = saveCbuf;
    i = 90;
    while (i != 0)
    {
        i--;
        Task_sleep(1);
    }
    Fade_set(0x200, 0, 7, 0);
}

static VOID Stage6_exit(VOID)
{
    ULONG fadeSt;                // fade status read in the loop condition

    // the loop runs only while the fade is unfinished and Cd.Vol is 0, and its body makes Cd.Vol nonzero, so it
    // can wait at most one frame. Stage6_update calls this only after Fade_status(0) has returned nonzero

    while ((fadeSt = Fade_status((UINT)Stage6_fade_num_0), fadeSt == 0 && (Cd.Vol == 0)))
    {
        Cd.Vol = 0xFFFFFFFE;
        Task_sleep(1);
    }
    if ((G.Status_flg & STAT_XA_VOICE) != 0)
    {
        Xa_error();
    }
    (G.pRoom)->pLight = Stage6_light_bak_w;
    G.Next_cut_no = G.SaveData.Cut_no = Stage6_cut_sel_0;
    G.Stop_flg = 0;
    Game.Doordemo_flg = DOORDEMO_IDLE;
    Main.Vloop = 2;
    SetGeomOffset(0xA0, 0x78);
    SetGeomScreen((UINT)((G.pRoom)->pRcut[G.SaveData.Cut_no].ViewR >> 7));
    Main.Bg_chg_flg = 2;
    Bg_set_mode(0, 0);
    Snd_bgm_ctr(0x1000000);
    Snd_bgm_tbl_set(0x612FF37);
    Task_signal(0);
    G.Game_time_offset = VSync(-1);
    Task_exit();
}

static VOID Stage6_flash_ctrl(VOID)
{
    UCHAR rndVal;                // random draw used to pick the next flicker clut index

    switch (Stage6_flash_ph_0)
    {
    case 0:
        if (Stage6_flash_timer_end == 6)
        {
            Stage6_flash_flg = 3;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x1AA)
        {
            Stage6_flash_flg = 3;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x1C3)
        {
            Stage6_flash_flg = 0xC;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x341)
        {
            Stage6_flash_flg = 0xC;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x357)
        {
            Stage6_flash_flg = 0x30;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x532)
        {
            Stage6_flash_flg = 0x30;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x567)
        {
            Stage6_flash_flg = 0xC0;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x741)
        {
            Stage6_flash_flg = 0xC0;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x757)
        {
            Stage6_flash_flg = 0x300;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x953)
        {
            Stage6_flash_flg = 0x300;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x97C)
        {
            Stage6_flash_flg = 0xC00;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x9DD)
        {
            Stage6_flash_flg = 0xC00;
            Stage6_set_visi(0, 0);
            Stage6_flash_timer_end = 0;
            Stage6_flash_ph_0 = 1;
        }
        break;
    case 1:
        do
        {
            rndVal = Rnd();
            Stage6_rnd_clut_p = Stage6_rnd_tbl[rndVal & 7];
        } while (Stage6_rnd_clut_p == Stage6_rnd_prev_0);
        Stage6_rnd_prev_0 = Stage6_rnd_clut_p;
        if (Stage6_flash_timer_end == 1)
        {
            Snd_se_stad(0x20A0000, (VECTOR*)0x0);
            Stage6_flash_flg = 0xF000;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 2)
        {
            Stage6_flash_flg = 0xF000;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x14)
        {
            Stage6_flash_flg = 0xF0000;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x15)
        {
            Stage6_flash_flg = 0xF0000;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x23)
        {
            Stage6_flash_flg = 0xFF000;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x24)
        {
            Stage6_flash_flg = 0xFF000;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x2D)
        {
            Stage6_flash_flg = 0xF0000;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x2E)
        {
            Stage6_flash_flg = 0xF0000;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x32)
        {
            Stage6_flash_flg = 0xF000;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x33)
        {
            Stage6_flash_flg = 0xF000;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x37)
        {
            Stage6_flash_flg = 0xF0000;
            Stage6_set_visi(1, 0);
        }
        if (Stage6_flash_timer_end == 0x39)
        {
            Stage6_flash_flg = 0xF0000;
            Stage6_set_visi(0, 0);
        }
        if (Stage6_flash_timer_end == 0x3C)
        {
            Stage6_flash_flg = 0xFF000;
            Stage6_set_visi(1, 0);
        }
        break;
    }
    Stage6_flash_timer_end++;
}

static VOID Stage6_update(VOID)
{
    ULONG fadeSt;                // fade status, reused as the sound effect id in the message state machine

Stage6_restart:
    while (1)
    {
        if (((G.Padd1_trg & PAD_START) != 0) && (Stage6_flash_ph_0 == 0))
        {
            Stage6_fade_step_mode = 0x400;
            Stage6_exit_req_type = 1;
        }
        Stage6_fade_value += Stage6_fade_step_mode;
        Fade_adjust(0, (INT)Stage6_fade_value, 0, (RECT*)0x0);
        fadeSt = Fade_status(0);
        if (fadeSt != 0)
        {
            Stage6_fade_step_mode = 0;
            Stage6_fade_value = -1;
            goto Stage6_fade_end;
        }
        switch (Stage6_msg_state_type0)
        {
        case 0:
            Stage6_msg_chr_t = 0;
            Stage6_msg_state_type0 = 1;
        case 1:
            if (Stage6_msg_ptr_tbl[Stage6_mess_line + Stage6_msg_bs] [Stage6_msg_chr_t] == 0xFE)
            {
                Stage6_mess_line++;
                if (Stage6_mess_line >= 10)
                {
                    Stage6_msg_state_type0 = 3;
                }
                else
                {
                    Snd_se_stad(0x2230000, (VECTOR*)0x0);
                    Stage6_msg_state_type0 = 2;
                }
            }
            else
            {
                Memcpy(Stage6_msg_buf_w, Stage6_msg_ptr_tbl [Stage6_mess_line + Stage6_msg_bs], Stage6_msg_chr_t + 1);
                Stage6_msg_buf_w[1 + Stage6_msg_chr_t] = 0xFE;
                Mess_print(0x3C, Stage6_mess_line * 0xE + 0x20, Stage6_msg_buf_w, 0x4034);
                if (Stage6_msg_timer == 0)
                {
                    fadeSt = 0x2240000;
                    if (Stage6_msg_buf_w[Stage6_msg_chr_t] != 0)
                    {
                        fadeSt = 0x2220000;
                    }
                    Snd_se_stad(fadeSt, (VECTOR*)0x0);
                    if (Stage6_msg_timer == 0)
                    {
                        Stage6_msg_buf_w[Stage6_msg_chr_t] = 0xFE;
                    }
                }
                Mess_print(0x3C, Stage6_mess_line * 0xE + 0x20, Stage6_msg_buf_w, 0x4002);
                Stage6_msg_timer++;
                if ((UCHAR)Stage6_msg_len_tbl[Stage6_msg_idx_a] < Stage6_msg_timer)
                {
                    Stage6_msg_chr_t++;
                    Stage6_msg_idx_a++;
                    Stage6_msg_timer = 0;
                }
            }
            break;
        case 2:
            Stage6_msg_timer++;
            if (0x14 < Stage6_msg_timer)
            {
                Stage6_msg_timer = 0;
                Stage6_msg_state_type0 = 0;
            }
            break;
        case 3:
            Stage6_msg_timer = 0x3C;
            Stage6_msg_state_type0 = 4;
        case 4:
            Stage6_msg_timer--;
            if (Stage6_msg_timer == 0)
            {
                if (Stage6_fade_step_mode == 0)
                {
                    if (Stage6_exit_req_type == 0)
                    {
                        Stage6_fade_step_mode = 0x400;
                    }
                    else
                    {
                        Stage6_fade_step_mode = 0x80;
                    }
                }
                Stage6_msg_state_type0 = 5;
            }
            break;
        case 5:
            fadeSt = Fade_status(0);
            if (fadeSt != 0)
            {
                goto Stage6_fade_end;
            }
        }
        Stage6_msg_cnt = 0;
        if (Stage6_mess_line != 0)
        {
            do
            {
                if (Stage6_msg_ptr_tbl [Stage6_msg_cnt + Stage6_msg_bs] != (UCHAR*)0x0)
                {
                    Mess_print(0x3C, Stage6_msg_cnt * 0xE + 0x20, Stage6_msg_ptr_tbl [Stage6_msg_cnt + Stage6_msg_bs], 0x4002);
                }
                Stage6_msg_cnt++;
            } while (Stage6_msg_cnt < Stage6_mess_line);
        }
        Stage6_flash_ctrl();
        Stage6_draw();
        Stage6_f_cnt++;
        if (Stage6_f_cnt == -1)
        {
            Stage6_f_cnt = -2;
        }
        Task_sleep(1);
    }
Stage6_fade_end:
    if (Stage6_exit_req_type != 0)
    {
        Stage6_exit();
        return;
    }
    Fade_set(0x200, 0, 7, 0);
    Stage6_exit_req_type = 1;
    Stage6_msg_state_type0 = 0;
    Stage6_mess_line = 0;
    Stage6_msg_chr_t = 0;
    Stage6_msg_timer = 0;
    Stage6_msg_idx_a = 0;
    Stage6_fade_value = 0;
    Stage6_fade_step_mode = 0;
    Stage6_msg_bs = 10;
    goto Stage6_restart;
}

static VOID Stage6_draw(VOID)
{
    INT objRem;          // objects left to process
    UCHAR* pTbl;         // 10-byte entry of Stage6_poly_tbl for the current object (clut, uv, size)
    UCHAR* pObj;         // current 8-byte object record (flags, type, sprite index, x, y)
    POLY_FT4* p;         // next free primitive in this frame's Stage6_poly_buf block
    POLY_FT4* pPrim;     // second alias of p used for the lower vertices and AddPrim
    USHORT posX;         // object screen x (left edge)
    USHORT posY;         // object screen y (top edge)
    USHORT x1;           // right edge: posX + sprite width
    USHORT y2;           // bottom edge: posY + sprite height
    UCHAR u1;            // right texture coordinate: u0 + width
    UCHAR v2;            // bottom texture coordinate: v0 + height

    pObj = Stage6_obj_adr_top;
    p = Stage6_poly_buf[G.Cbuf_id];
    objRem = (INT)Stage6_object_num;
    do
    {
        objRem--;
        if ((*pObj & 1) != 0)
        {
            posX = *(USHORT*)(pObj + 4);
            posY = *(USHORT*)(pObj + 6);
            pTbl = &Stage6_poly_tbl[pObj[3] * 10];
            x1 = posX + pTbl[8];
            y2 = posY + pTbl[9];
            u1 = pTbl[4] + pTbl[6];
            v2 = pTbl[5] + pTbl[7];
            SetPolyFT4(p);
            *(ULONG*)&p->r0 = 0x2C808080;
            p->x0 = posX;
            p->y0 = posY;
            p->u0 = pTbl[4];
            p->v0 = pTbl[5];
            p->x1 = x1;
            p->y1 = posY;
            p->u1 = u1;
            p->v1 = pTbl[5];
            pPrim = p;
            if ((pObj[1] & 0x10) != 0)
            {
                p->clut = GetClut((pTbl[1] + Stage6_rnd_clut_p) * 0x10, *(USHORT*)(pTbl + 2));
                p->tpage = (pTbl[0] & 0xF) | 0x80;
            }
            else
            {
                p->clut = GetClut(pTbl[1] << 4, *(USHORT*)(pTbl + 2));
                p->tpage = pTbl[0] & 0xF;
            }
            pPrim->x2 = posX;
            pPrim->y2 = y2;
            pPrim->u2 = pTbl[4];
            pPrim->v2 = v2;
            pPrim->x3 = x1;
            pPrim->y3 = y2;
            pPrim->u3 = u1;
            pPrim->v3 = v2;
            AddPrim(Moji.Moji_mode[G.Cbuf_id] + 3, pPrim);
            p++;
        }
        pObj += 8;
    } while (objRem != 0);
}

static VOID Stage6_set_visi(UCHAR vis_val, CHAR clr_flg)
{
    UCHAR* pObj;         // current 8-byte object record
    UINT idx;            // object index, also the bit tested in Stage6_flash_flg

    pObj = Stage6_obj_adr_top;
    idx = 0;
    do
    {
        if ((Stage6_flash_flg >> idx & 1) != 0)
        {
            *pObj = vis_val;
        }
        else if (clr_flg != 0)
        {
            *pObj = 0;
        }
        if (pObj[1] != 16)
        {
            *pObj = 0;
        }
        idx++;
        pObj += 8;
    } while (idx < (UINT)(INT)Stage6_object_num);
}

VOID Stage6(VOID)
{
    G.pBs_size = (USHORT*)Bs_size6;
    G.pBs_check_sum = (UCHAR*)Bs_check_sum6;
    G.pXa_sector = Xa_sector06[0];
    pStage6_sce = (CODE_PTR)Stage6_main;
    Task_exit();
}
