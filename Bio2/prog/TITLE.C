/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\TITLE.C
 */
#include "DEF\TYPES.H"
#include "GAME.H"
#include "MAIN.H"
#include "CONFIG.H"
#include "SLD.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "TITLE.H"
#include "CD.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "PAD.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SCE0.H"
#include "SND.H"
#include "SPL.H"
#include "STATUS.H"
#include "SUB.H"
#include "DOOR.H"
#include "PL_WEP.H"
#include "SCE2.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "SPL_TBL.H"
#include "DEF\CONTROLLER.H"

// memory card file header template ("SC", 3 icon frames, Shift-JIS title, CLUT, 3 icon bitmaps); no code of this overlay reads it
ULONG Card_head[128] =
{
    0x01134353,   // 0 //
    0x43836F83,   // 1 //
    0x51824983,   // 2 //
    0x58836583,   // 3 //
    0x66836783,   // 4 //
    0x5E835B81,   // 5 //
    0x00000000,   // 6 //
    0x00000000,   // 7 //
    0x00000000,   // 8 //
    0x00000000,   // 9 //
    0x00000000,   // 10 //
    0x00000000,   // 11 //
    0x00000000,   // 12 //
    0x00000000,   // 13 //
    0x00000000,   // 14 //
    0x00000000,   // 15 //
    0x00000000,   // 16 //
    0x00000000,   // 17 //
    0x00000000,   // 18 //
    0x00000000,   // 19 //
    0x00000000,   // 20 //
    0x00000000,   // 21 //
    0x00000000,   // 22 //
    0x00000000,   // 23 //
    0x4B5F0000,   // 24 //
    0x267736FC,   // 25 //
    0x012D0171,   // 26 //
    0x7DE07000,   // 27 //
    0x58000000,   // 28 //
    0x03C07800,   // 29 //
    0x001E7BC0,   // 30 //
    0x03DE781E,   // 31 //
    0x05500000,   // 32 //
    0x00000550,   // 33 //
    0x55550000,   // 34 //
    0x00005555,   // 35 //
    0x55450000,   // 36 //
    0x00055445,   // 37 //
    0x53355000,   // 38 //
    0x00554334,   // 39 //
    0x54135000,   // 40 //
    0x00544114,   // 41 //
    0x41113000,   // 42 //
    0x05341111,   // 43 //
    0x11411031,   // 44 //
    0x05211141,   // 45 //
    0x24111253,   // 46 //
    0x55551114,   // 47 //
    0x11255555,   // 48 //
    0x02215521,   // 49 //
    0x22311200,   // 50 //
    0x55551132,   // 51 //
    0x41111555,   // 52 //
    0x03214311,   // 53 //
    0x11112400,   // 54 //
    0x04213422,   // 55 //
    0x11124000,   // 56 //
    0x00321122,   // 57 //
    0x12232300,   // 58 //
    0x03432211,   // 59 //
    0x33422230,   // 60 //
    0x32224333,   // 61 //
    0x00044330,   // 62 //
    0x32334000,   // 63 //
    0x05500000,   // 64 //
    0x00000550,   // 65 //
    0x55550000,   // 66 //
    0x00005555,   // 67 //
    0x55450000,   // 68 //
    0x00055445,   // 69 //
    0x53355000,   // 70 //
    0x00554334,   // 71 //
    0x54135000,   // 72 //
    0x00544114,   // 73 //
    0x41113000,   // 74 //
    0x05341111,   // 75 //
    0x11411300,   // 76 //
    0x05211141,   // 77 //
    0x24111321,   // 78 //
    0x55551114,   // 79 //
    0x11255555,   // 80 //
    0x02215521,   // 81 //
    0x22311200,   // 82 //
    0x55551132,   // 83 //
    0x41111555,   // 84 //
    0x03214311,   // 85 //
    0x11112400,   // 86 //
    0x04213422,   // 87 //
    0x11124000,   // 88 //
    0x00321122,   // 89 //
    0x12232300,   // 90 //
    0x03432211,   // 91 //
    0x33422230,   // 92 //
    0x32224333,   // 93 //
    0x00044330,   // 94 //
    0x32334000,   // 95 //
    0x05500000,   // 96 //
    0x00000550,   // 97 //
    0x55550000,   // 98 //
    0x00005555,   // 99 //
    0x55450000,   // 100 //
    0x00055445,   // 101 //
    0x53355000,   // 102 //
    0x00554334,   // 103 //
    0x54135000,   // 104 //
    0x00544114,   // 105 //
    0x41113000,   // 106 //
    0x05341111,   // 107 //
    0x11411300,   // 108 //
    0x05211141,   // 109 //
    0x24111300,   // 110 //
    0x55551114,   // 111 //
    0x11255555,   // 112 //
    0x02215521,   // 113 //
    0x22311231,   // 114 //
    0x55551132,   // 115 //
    0x41111555,   // 116 //
    0x03214311,   // 117 //
    0x11112400,   // 118 //
    0x04213422,   // 119 //
    0x11124000,   // 120 //
    0x00321122,   // 121 //
    0x12232300,   // 122 //
    0x03432211,   // 123 //
    0x33422230,   // 124 //
    0x32224333,   // 125 //
    0x00044330,   // 126 //
    0x32334000    // 127 //
};

// opening-message text/control-code data, indexed through Open_msg_ptr
UCHAR Open_msg_00[] =
{
    0xFA,   // 0 //
    0x00,   // 1 //
    0x00,   // 2 //
    0x00,   // 3 //
    0x00,   // 4 //
    0x00,   // 5 //
    0x00,   // 6 //
    0x00,   // 7 //
    0x00,   // 8 //
    0x30,   // 9 //
    0x44,   // 10 //
    0x41,   // 11 //
    0x55,   // 12 //
    0x00,   // 13 //
    0x53,   // 14 //
    0x41,   // 15 //
    0x4E,   // 16 //
    0x41,   // 17 //
    0x00,   // 18 //
    0x4C,   // 19 //
    0x3D,   // 20 //
    0x4E,   // 21 //
    0x50,   // 22 //
    0x41,   // 23 //
    0x40,   // 24 //
    0x00,   // 25 //
    0x3E,   // 26 //
    0x55,   // 27 //
    0xFC,   // 28 //
    0x00,   // 29 //
    0x00,   // 30 //
    0x00,   // 31 //
    0x00,   // 32 //
    0x00,   // 33 //
    0x00,   // 34 //
    0x00,   // 35 //
    0x3D,   // 36 //
    0x4A,   // 37 //
    0x00,   // 38 //
    0x51,   // 39 //
    0x4A,   // 40 //
    0x41,   // 41 //
    0x4F,   // 42 //
    0x3F,   // 43 //
    0x3D,   // 44 //
    0x4C,   // 45 //
    0x3D,   // 46 //
    0x3E,   // 47 //
    0x48,   // 48 //
    0x41,   // 49 //
    0x00,   // 50 //
    0x40,   // 51 //
    0x41,   // 52 //
    0x4F,   // 53 //
    0x50,   // 54 //
    0x45,   // 55 //
    0x4A,   // 56 //
    0x55,   // 57 //
    0x01,   // 58 //
    0xFA,   // 59 //
    0x01,   // 60 //
    0xFD,   // 61 //
    0x73,   // 62 //
    0xFA,   // 63 //
    0x00,   // 64 //
    0x00,   // 65 //
    0x00,   // 66 //
    0x00,   // 67 //
    0x00,   // 68 //
    0x00,   // 69 //
    0x00,   // 70 //
    0x30,   // 71 //
    0x44,   // 72 //
    0x45,   // 73 //
    0x4F,   // 74 //
    0x00,   // 75 //
    0x45,   // 76 //
    0x4F,   // 77 //
    0x00,   // 78 //
    0x46,   // 79 //
    0x51,   // 80 //
    0x4F,   // 81 //
    0x50,   // 82 //
    0x00,   // 83 //
    0x50,   // 84 //
    0x44,   // 85 //
    0x41,   // 86 //
    0x00,   // 87 //
    0x3E,   // 88 //
    0x41,   // 89 //
    0x43,   // 90 //
    0x45,   // 91 //
    0x4A,   // 92 //
    0x4A,   // 93 //
    0x45,   // 94 //
    0x4A,   // 95 //
    0x43,   // 96 //
    0xFC,   // 97 //
    0x00,   // 98 //
    0x00,   // 99 //
    0x00,   // 100 //
    0x00,   // 101 //
    0x00,   // 102 //
    0x00,   // 103 //
    0x4B,   // 104 //
    0x42,   // 105 //
    0x00,   // 106 //
    0x50,   // 107 //
    0x44,   // 108 //
    0x41,   // 109 //
    0x45,   // 110 //
    0x4E,   // 111 //
    0x00,   // 112 //
    0x53,   // 113 //
    0x4B,   // 114 //
    0x4E,   // 115 //
    0x4F,   // 116 //
    0x50,   // 117 //
    0x00,   // 118 //
    0x4A,   // 119 //
    0x45,   // 120 //
    0x43,   // 121 //
    0x44,   // 122 //
    0x50,   // 123 //
    0x49,   // 124 //
    0x3D,   // 125 //
    0x4E,   // 126 //
    0x41,   // 127 //
    0x01,   // 128 //
    0xFA,   // 129 //
    0x01,   // 130 //
    0xFE,   // 131 //
    0x73,   // 132 //
    0xFA,   // 133 //
    0x00,   // 134 //
    0x00,   // 135 //
    0x00,   // 136 //
    0x00,   // 137 //
    0x00,   // 138 //
    0x00,   // 139 //
    0x00,   // 140 //
    0x00,   // 141 //
    0x00,   // 142 //
    0x00,   // 143 //
    0x00,   // 144 //
    0x1D,   // 145 //
    0x50,   // 146 //
    0x00,   // 147 //
    0x50,   // 148 //
    0x44,   // 149 //
    0x41,   // 150 //
    0x00,   // 151 //
    0x4F,   // 152 //
    0x3D,   // 153 //
    0x49,   // 154 //
    0x41,   // 155 //
    0x00,   // 156 //
    0x50,   // 157 //
    0x45,   // 158 //
    0x49,   // 159 //
    0x41,   // 160 //
    0x18,   // 161 //
    0xFC,   // 162 //
    0x00,   // 163 //
    0x00,   // 164 //
    0x00,   // 165 //
    0x00,   // 166 //
    0x00,   // 167 //
    0x00,   // 168 //
    0x00,   // 169 //
    0x00,   // 170 //
    0x00,   // 171 //
    0x00,   // 172 //
    0x3D,   // 173 //
    0x50,   // 174 //
    0x00,   // 175 //
    0x50,   // 176 //
    0x44,   // 177 //
    0x41,   // 178 //
    0x00,   // 179 //
    0x4F,   // 180 //
    0x3D,   // 181 //
    0x49,   // 182 //
    0x41,   // 183 //
    0x00,   // 184 //
    0x4C,   // 185 //
    0x48,   // 186 //
    0x3D,   // 187 //
    0x3F,   // 188 //
    0x41,   // 189 //
    0x01,   // 190 //
    0xFA,   // 191 //
    0x01,   // 192 //
    0xFD,   // 193 //
    0x5A,   // 194 //
    0xFA,   // 195 //
    0x00,   // 196 //
    0x00,   // 197 //
    0x00,   // 198 //
    0x00,   // 199 //
    0x00,   // 200 //
    0x00,   // 201 //
    0x00,   // 202 //
    0x00,   // 203 //
    0x00,   // 204 //
    0x00,   // 205 //
    0x35,   // 206 //
    0x4B,   // 207 //
    0x51,   // 208 //
    0x00,   // 209 //
    0x44,   // 210 //
    0x3D,   // 211 //
    0x52,   // 212 //
    0x41,   // 213 //
    0x00,   // 214 //
    0x50,   // 215 //
    0x4B,   // 216 //
    0x00,   // 217 //
    0x4F,   // 218 //
    0x51,   // 219 //
    0x4E,   // 220 //
    0x52,   // 221 //
    0x45,   // 222 //
    0x52,   // 223 //
    0x41,   // 224 //
    0xFC,   // 225 //
    0x00,   // 226 //
    0x00,   // 227 //
    0x00,   // 228 //
    0x00,   // 229 //
    0x00,   // 230 //
    0x00,   // 231 //
    0x00,   // 232 //
    0x00,   // 233 //
    0x00,   // 234 //
    0x50,   // 235 //
    0x44,   // 236 //
    0x45,   // 237 //
    0x4F,   // 238 //
    0x00,   // 239 //
    0x4A,   // 240 //
    0x45,   // 241 //
    0x43,   // 242 //
    0x44,   // 243 //
    0x50,   // 244 //
    0x49,   // 245 //
    0x3D,   // 246 //
    0x4E,   // 247 //
    0x41,   // 248 //
    0xFA,   // 249 //
    0x01,   // 250 //
    0xFD,   // 251 //
    0x5A,   // 252 //
    0xFA,   // 253 //
    0x00,   // 254 //
    0xFC,   // 255 //
    0x00,   // 256 //
    0x00,   // 257 //
    0x00,   // 258 //
    0x00,   // 259 //
    0x00,   // 260 //
    0x00,   // 261 //
    0x00,   // 262 //
    0x00,   // 263 //
    0x50,   // 264 //
    0x4B,   // 265 //
    0x00,   // 266 //
    0x47,   // 267 //
    0x4A,   // 268 //
    0x4B,   // 269 //
    0x53,   // 270 //
    0x00,   // 271 //
    0x50,   // 272 //
    0x44,   // 273 //
    0x41,   // 274 //
    0x00,   // 275 //
    0x50,   // 276 //
    0x4E,   // 277 //
    0x51,   // 278 //
    0x41,   // 279 //
    0x00,   // 280 //
    0x41,   // 281 //
    0x4A,   // 282 //
    0x40,   // 283 //
    0x01,   // 284 //
    0xFA,   // 285 //
    0x01,   // 286 //
    0xFE,   // 287 //
    0x32,   // 288 //
    0xFA,   // 289 //
    0x00,   // 290 //
    0xFC,   // 291 //
    0x00,   // 292 //
    0x00,   // 293 //
    0x00,   // 294 //
    0x00,   // 295 //
    0x35,   // 296 //
    0x4B,   // 297 //
    0x51,   // 298 //
    0x00,   // 299 //
    0x4B,   // 300 //
    0x4A,   // 301 //
    0x3F,   // 302 //
    0x41,   // 303 //
    0x00,   // 304 //
    0x3D,   // 305 //
    0x43,   // 306 //
    0x3D,   // 307 //
    0x45,   // 308 //
    0x4A,   // 309 //
    0x00,   // 310 //
    0x4F,   // 311 //
    0x50,   // 312 //
    0x41,   // 313 //
    0x4C,   // 314 //
    0x4C,   // 315 //
    0x41,   // 316 //
    0x40,   // 317 //
    0x00,   // 318 //
    0x45,   // 319 //
    0x4A,   // 320 //
    0x50,   // 321 //
    0x4B,   // 322 //
    0xFA,   // 323 //
    0x01,   // 324 //
    0xFD,   // 325 //
    0x3C,   // 326 //
    0xFA,   // 327 //
    0x00,   // 328 //
    0xFC,   // 329 //
    0x00,   // 330 //
    0x00,   // 331 //
    0x00,   // 332 //
    0x00,   // 333 //
    0x50,   // 334 //
    0x44,   // 335 //
    0x41,   // 336 //
    0x00,   // 337 //
    0x53,   // 338 //
    0x4B,   // 339 //
    0x4E,   // 340 //
    0x48,   // 341 //
    0x40,   // 342 //
    0x00,   // 343 //
    0x4B,   // 344 //
    0x42,   // 345 //
    0x00,   // 346 //
    0x4F,   // 347 //
    0x51,   // 348 //
    0x4E,   // 349 //
    0x52,   // 350 //
    0x45,   // 351 //
    0x52,   // 352 //
    0x3D,   // 353 //
    0x48,   // 354 //
    0x00,   // 355 //
    0x44,   // 356 //
    0x4B,   // 357 //
    0x4E,   // 358 //
    0x4E,   // 359 //
    0x4B,   // 360 //
    0x4E,   // 361 //
    0x01,   // 362 //
    0xFA,   // 363 //
    0x01,   // 364 //
    0xFD,   // 365 //
    0x3C,   // 366 //
    0xFA,   // 367 //
    0x00,   // 368 //
    0xFC,   // 369 //
    0x00,   // 370 //
    0x00,   // 371 //
    0x00,   // 372 //
    0x00,   // 373 //
    0x00,   // 374 //
    0x00,   // 375 //
    0x00,   // 376 //
    0x00,   // 377 //
    0x00,   // 378 //
    0x00,   // 379 //
    0x00,   // 380 //
    0x00,   // 381 //
    0x00,   // 382 //
    0x00,   // 383 //
    0x23,   // 384 //
    0x4B,   // 385 //
    0x4B,   // 386 //
    0x40,   // 387 //
    0x00,   // 388 //
    0x48,   // 389 //
    0x51,   // 390 //
    0x3F,   // 391 //
    0x47,   // 392 //
    0x01,   // 393 //
    0x01,   // 394 //
    0x01,   // 395 //
    0xFA,   // 396 //
    0x01,   // 397 //
    0xFE,   // 398 //
    0x23,   // 399 //
    0xFA,   // 400 //
    0x00,   // 401 //
    0x00,   // 402 //
    0x00,   // 403 //
    0x00,   // 404 //
    0x00,   // 405 //
    0x00,   // 406 //
    0x00,   // 407 //
    0x00,   // 408 //
    0x00,   // 409 //
    0x00,   // 410 //
    0x00,   // 411 //
    0x00,   // 412 //
    0x22,   // 413 //
    0x45,   // 414 //
    0x43,   // 415 //
    0x44,   // 416 //
    0x50,   // 417 //
    0x45,   // 418 //
    0x4A,   // 419 //
    0x43,   // 420 //
    0x00,   // 421 //
    0x42,   // 422 //
    0x4B,   // 423 //
    0x41,   // 424 //
    0x4F,   // 425 //
    0x00,   // 426 //
    0x45,   // 427 //
    0x4F,   // 428 //
    0xFC,   // 429 //
    0x00,   // 430 //
    0x00,   // 431 //
    0x00,   // 432 //
    0x00,   // 433 //
    0x00,   // 434 //
    0x00,   // 435 //
    0x00,   // 436 //
    0x00,   // 437 //
    0x00,   // 438 //
    0x00,   // 439 //
    0x00,   // 440 //
    0x4A,   // 441 //
    0x4B,   // 442 //
    0x50,   // 443 //
    0x00,   // 444 //
    0x50,   // 445 //
    0x44,   // 446 //
    0x41,   // 447 //
    0x00,   // 448 //
    0x4B,   // 449 //
    0x4A,   // 450 //
    0x48,   // 451 //
    0x55,   // 452 //
    0x00,   // 453 //
    0x53,   // 454 //
    0x3D,   // 455 //
    0x55,   // 456 //
    0xFA,   // 457 //
    0x01,   // 458 //
    0xFD,   // 459 //
    0x73,   // 460 //
    0xFA,   // 461 //
    0x00,   // 462 //
    0xFC,   // 463 //
    0x00,   // 464 //
    0x00,   // 465 //
    0x00,   // 466 //
    0x00,   // 467 //
    0x00,   // 468 //
    0x00,   // 469 //
    0x00,   // 470 //
    0x00,   // 471 //
    0x50,   // 472 //
    0x4B,   // 473 //
    0x00,   // 474 //
    0x4F,   // 475 //
    0x51,   // 476 //
    0x4E,   // 477 //
    0x52,   // 478 //
    0x45,   // 479 //
    0x52,   // 480 //
    0x41,   // 481 //
    0x00,   // 482 //
    0x50,   // 483 //
    0x44,   // 484 //
    0x45,   // 485 //
    0x4F,   // 486 //
    0x00,   // 487 //
    0x44,   // 488 //
    0x4B,   // 489 //
    0x4E,   // 490 //
    0x4E,   // 491 //
    0x4B,   // 492 //
    0x4E,   // 493 //
    0x01,   // 494 //
    0xFA,   // 495 //
    0x01,   // 496 //
    0xFE,   // 497 //
    0x73,   // 498 //
    0xFA,   // 499 //
    0x00,   // 500 //
    0xFC,   // 501 //
    0x00,   // 502 //
    0x00,   // 503 //
    0x00,   // 504 //
    0x00,   // 505 //
    0x00,   // 506 //
    0x00,   // 507 //
    0x00,   // 508 //
    0x00,   // 509 //
    0x00,   // 510 //
    0x00,   // 511 //
    0x00,   // 512 //
    0x00,   // 513 //
    0x23,   // 514 //
    0x01,   // 515 //
    0x01,   // 516 //
    0x01,   // 517 //
    0x00,   // 518 //
    0x23,   // 519 //
    0x3B,   // 520 //
    0x32,   // 521 //
    0x45,   // 522 //
    0x4E,   // 523 //
    0x51,   // 524 //
    0x4F,   // 525 //
    0x01,   // 526 //
    0x01,   // 527 //
    0x01,   // 528 //
    0xFA,   // 529 //
    0x01,   // 530 //
    0xFD,   // 531 //
    0x73,   // 532 //
    0xFA,   // 533 //
    0x00,   // 534 //
    0x00,   // 535 //
    0x00,   // 536 //
    0x00,   // 537 //
    0x00,   // 538 //
    0x00,   // 539 //
    0x00,   // 540 //
    0x00,   // 541 //
    0x00,   // 542 //
    0x00,   // 543 //
    0x00,   // 544 //
    0x00,   // 545 //
    0x25,   // 546 //
    0x00,   // 547 //
    0x44,   // 548 //
    0x3D,   // 549 //
    0x52,   // 550 //
    0x41,   // 551 //
    0x00,   // 552 //
    0x50,   // 553 //
    0x4B,   // 554 //
    0x00,   // 555 //
    0x3E,   // 556 //
    0x4E,   // 557 //
    0x45,   // 558 //
    0x4A,   // 559 //
    0x43,   // 560 //
    0x00,   // 561 //
    0x45,   // 562 //
    0x50,   // 563 //
    0xFC,   // 564 //
    0x00,   // 565 //
    0x00,   // 566 //
    0x00,   // 567 //
    0x00,   // 568 //
    0x00,   // 569 //
    0x00,   // 570 //
    0x00,   // 571 //
    0x00,   // 572 //
    0x00,   // 573 //
    0x00,   // 574 //
    0x00,   // 575 //
    0x50,   // 576 //
    0x4B,   // 577 //
    0x00,   // 578 //
    0x31,   // 579 //
    0x49,   // 580 //
    0x3E,   // 581 //
    0x4E,   // 582 //
    0x41,   // 583 //
    0x48,   // 584 //
    0x48,   // 585 //
    0x3D,   // 586 //
    0x01,   // 587 //
    0x01,   // 588 //
    0x01,   // 589 //
    0xFA,   // 590 //
    0x01,   // 591 //
    0xFE,   // 592 //
    0x73,   // 593 //
    0xFA,   // 594 //
    0x00,   // 595 //
    0x00,   // 596 //
    0x00,   // 597 //
    0x00,   // 598 //
    0x00,   // 599 //
    0x30,   // 600 //
    0x44,   // 601 //
    0x41,   // 602 //
    0x00,   // 603 //
    0x4B,   // 604 //
    0x4A,   // 605 //
    0x48,   // 606 //
    0x55,   // 607 //
    0x00,   // 608 //
    0x50,   // 609 //
    0x44,   // 610 //
    0x45,   // 611 //
    0x4A,   // 612 //
    0x43,   // 613 //
    0x00,   // 614 //
    0x50,   // 615 //
    0x44,   // 616 //
    0x3D,   // 617 //
    0x50,   // 618 //
    0x00,   // 619 //
    0x49,   // 620 //
    0x3D,   // 621 //
    0x50,   // 622 //
    0x50,   // 623 //
    0x41,   // 624 //
    0x4E,   // 625 //
    0x4F,   // 626 //
    0xFC,   // 627 //
    0x00,   // 628 //
    0x00,   // 629 //
    0x00,   // 630 //
    0x00,   // 631 //
    0x4A,   // 632 //
    0x4B,   // 633 //
    0x53,   // 634 //
    0x00,   // 635 //
    0x45,   // 636 //
    0x4F,   // 637 //
    0x00,   // 638 //
    0x55,   // 639 //
    0x4B,   // 640 //
    0x51,   // 641 //
    0x4E,   // 642 //
    0x00,   // 643 //
    0x42,   // 644 //
    0x45,   // 645 //
    0x43,   // 646 //
    0x44,   // 647 //
    0x50,   // 648 //
    0x45,   // 649 //
    0x4A,   // 650 //
    0x43,   // 651 //
    0x00,   // 652 //
    0x4F,   // 653 //
    0x4C,   // 654 //
    0x45,   // 655 //
    0x4E,   // 656 //
    0x45,   // 657 //
    0x50,   // 658 //
    0x01,   // 659 //
    0xFA,   // 660 //
    0x01,   // 661 //
    0xFD,   // 662 //
    0x73,   // 663 //
    0xFA,   // 664 //
    0x00,   // 665 //
    0x00,   // 666 //
    0x00,   // 667 //
    0x00,   // 668 //
    0x00,   // 669 //
    0x35,   // 670 //
    0x4B,   // 671 //
    0x51,   // 672 //
    0x4E,   // 673 //
    0x00,   // 674 //
    0x3D,   // 675 //
    0x3F,   // 676 //
    0x50,   // 677 //
    0x45,   // 678 //
    0x4B,   // 679 //
    0x4A,   // 680 //
    0x4F,   // 681 //
    0x00,   // 682 //
    0x53,   // 683 //
    0x45,   // 684 //
    0x48,   // 685 //
    0x48,   // 686 //
    0x00,   // 687 //
    0x40,   // 688 //
    0x41,   // 689 //
    0x50,   // 690 //
    0x41,   // 691 //
    0x4E,   // 692 //
    0x49,   // 693 //
    0x45,   // 694 //
    0x4A,   // 695 //
    0x41,   // 696 //
    0xFC,   // 697 //
    0x00,   // 698 //
    0x00,   // 699 //
    0x00,   // 700 //
    0x00,   // 701 //
    0x50,   // 702 //
    0x44,   // 703 //
    0x41,   // 704 //
    0x00,   // 705 //
    0x42,   // 706 //
    0x3D,   // 707 //
    0x50,   // 708 //
    0x41,   // 709 //
    0x00,   // 710 //
    0x4B,   // 711 //
    0x42,   // 712 //
    0x00,   // 713 //
    0x3D,   // 714 //
    0x48,   // 715 //
    0x48,   // 716 //
    0x00,   // 717 //
    0x44,   // 718 //
    0x51,   // 719 //
    0x49,   // 720 //
    0x3D,   // 721 //
    0x4A,   // 722 //
    0x47,   // 723 //
    0x45,   // 724 //
    0x4A,   // 725 //
    0x40,   // 726 //
    0x01,   // 727 //
    0xFA,   // 728 //
    0x01,   // 729 //
    0xFE,   // 730 //
    0x73    // 731 //
};

// byte offset into Open_msg_00 of each opening message
USHORT Open_msg_ptr[6] =
{
    0x0000,   // 0 //
    0x0085,   // 1 //
    0x0121,   // 2 //
    0x0190,   // 3 //
    0x01F3,   // 4 //
    0x0252    // 5 //
};

// --- Ex overlay sub-routines (Title_ex_main rtn table) ---

// dispatch table of the extra-mode sub-routines, indexed by Ti.Ex_rtn in Title_ex_main
static VOID* Title_ex_tbl[4] =
{
    (VOID*)Ex_fade,       // 0 //
    (VOID*)Ex_rtn1,       // 1 //
    (VOID*)Ex_pl_sel,     // 2 //
    (VOID*)Ex_mode_wait,  // 3 //
};

// per-character starting life class for extra-mode battles
UCHAR Ex_battle_life[] =
{
    0x00,   // 0 //
    0x01,   // 1 //
    0x00,   // 2 //
    0x01,   // 3 //
    0x00,   // 4 //
    0x01,   // 5 //
    0x00,   // 6 //
    0x01,   // 7 //
    0x00,   // 8 //
    0x01,   // 9 //
    0x00,   // 10 //
    0x03,   // 11 //
    0x00,   // 12 //
    0x00,   // 13 //
    0x02,   // 14 //
    0x00    // 15 //
};

// the two moji background tiles, one pair per frame buffer; indexed as Moji_tile_tbl[i][j] in Title_init
// and Moji_tile_tbl[0/1][Cbuf_id] in Title_moji_tile, with a row stride of 2 TILEs
TILE Moji_tile_tbl[2][2] =
{
    {
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 320, 40 },    // 0 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 320, 40 }     // 1 //
    },    // row 0 //
    {
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 200, 320, 40 },    // 0 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 200, 320, 40 }     // 1 //
    }     // row 1 //
};

// per-cell layout for every Title_prim sprite, read by Moji_set_work
T_MOJI_TBL Moji_work_tbl[62] =
{
    { 33, 132, 256, 16, 0x00, 0x20, 0x08, 0x1E, 0x01, 0x01 },    // 0 //
    { 33, 133, 256, 16, 0x00, 0x20, 0x08, 0x1E, 0x01, 0x02 },    // 1 //
    { 32, 148, 256, 16, 0x00, 0x10, 0x08, 0x1E, 0x01, 0x01 },    // 2 //
    { 32, 149, 256, 16, 0x00, 0x10, 0x08, 0x1E, 0x01, 0x02 },    // 3 //
    { 32, 164, 256, 16, 0x00, 0x70, 0x08, 0x1E, 0x01, 0x01 },    // 4 //
    { 32, 165, 256, 16, 0x00, 0x70, 0x08, 0x1E, 0x01, 0x02 },    // 5 //
    { 32, 180, 256, 16, 0x00, 0x30, 0x08, 0x1E, 0x01, 0x01 },    // 6 //
    { 32, 181, 256, 16, 0x00, 0x30, 0x08, 0x1E, 0x01, 0x02 },    // 7 //
    { 40, 152, 128, 16, 0x00, 0x90, 0x08, 0x1E, 0x01, 0x01 },    // 8 //
    { 40, 153, 128, 16, 0x00, 0x90, 0x08, 0x1E, 0x01, 0x02 },    // 9 //
    { 168, 152, 256, 16, 0x80, 0x90, 0x08, 0x1E, 0x01, 0x01 },   // 10 //
    { 168, 153, 256, 16, 0x80, 0x90, 0x08, 0x1E, 0x01, 0x02 },   // 11 //
    { 32, 172, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x01 },    // 12 //
    { 32, 173, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x02 },    // 13 //
    { 32, 152, 256, 16, 0x00, 0x80, 0x08, 0x1E, 0x01, 0x01 },    // 14 //
    { 32, 153, 256, 16, 0x00, 0x80, 0x08, 0x1E, 0x01, 0x02 },    // 15 //
    { 32, 172, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x01 },    // 16 //
    { 32, 173, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x02 },    // 17 //
    { 32, 152, 128, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x01 },    // 18 //
    { 32, 153, 128, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x02 },    // 19 //
    { 160, 152, 256, 16, 0x80, 0xC0, 0x08, 0x1E, 0x01, 0x01 },   // 20 //
    { 160, 153, 256, 16, 0x80, 0xC0, 0x08, 0x1E, 0x01, 0x02 },   // 21 //
    { 32, 172, 256, 16, 0x00, 0xD0, 0x08, 0x1E, 0x01, 0x01 },    // 22 //
    { 32, 173, 256, 16, 0x00, 0xD0, 0x08, 0x1E, 0x01, 0x02 },    // 23 //
    { 320, 102, 128, 24, 0x80, 0x70, 0x08, 0x1E, 0x00, 0x00 },   // 24 //
    { 32, 172, 256, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x01 },    // 25 //
    { 32, 173, 256, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x02 },    // 26 //
    { 32, 192, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x01 },    // 27 //
    { 32, 193, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x02 },    // 28 //
    { 32, 198, 256, 24, 0x00, 0x58, 0x08, 0x1E, 0x00, 0x00 },    // 29 //
    { 100, 40, 75, 40, 0x00, 0x00, 0x0B, 0x1C, 0x01, 0x01 },     // 30 //
    { 25, 80, 128, 56, 0x00, 0x28, 0x0B, 0x1C, 0x01, 0x01 },     // 31 //
    { 153, 80, 128, 56, 0x00, 0x60, 0x0B, 0x1C, 0x01, 0x01 },    // 32 //
    { 281, 80, 12, 56, 0x00, 0x98, 0x0B, 0x1C, 0x01, 0x01 },     // 33 //
    { 150, 20, 128, 200, 0x80, 0x00, 0x0B, 0x1D, 0x01, 0x01 },   // 34 //
    { 18, 76, 128, 80, 0x00, 0x00, 0x0A, 0x1F, 0x01, 0x02 },     // 35 //
    { 146, 76, 128, 80, 0x00, 0x50, 0x0A, 0x1F, 0x01, 0x02 },    // 36 //
    { 274, 76, 128, 80, 0x00, 0xA0, 0x0A, 0x1F, 0x01, 0x02 },    // 37 //
    { 156, 108, 96, 24, 0x20, 0xA0, 0x0A, 0x1F, 0x01, 0x01 },    // 38 //
    { 252, 108, 56, 24, 0x20, 0xB8, 0x0A, 0x1F, 0x01, 0x01 },    // 39 //
    { 156, 108, 96, 24, 0x20, 0xD0, 0x0A, 0x1F, 0x01, 0x02 },    // 40 //
    { 252, 108, 56, 24, 0x20, 0xE8, 0x0A, 0x1F, 0x01, 0x02 },    // 41 //
    { 34, 152, 256, 16, 0x00, 0x20, 0x08, 0x1E, 0x01, 0x01 },    // 42 //
    { 34, 153, 256, 16, 0x00, 0x20, 0x08, 0x1E, 0x01, 0x02 },    // 43 //
    { 32, 168, 256, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x01 },    // 44 //
    { 32, 169, 256, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x02 },    // 45 //
    { 32, 184, 256, 16, 0x00, 0xE0, 0x08, 0x1E, 0x01, 0x01 },    // 46 //
    { 32, 185, 256, 16, 0x00, 0xE0, 0x08, 0x1E, 0x01, 0x02 },    // 47 //
    { 32, 200, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x01 },    // 48 //
    { 32, 201, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x02 },    // 49 //
    { 0, 8, 256, 88, 0x00, 0x00, 0x0B, 0x1C, 0x01, 0x01 },       // 50 //
    { 184, 8, 256, 88, 0x00, 0x58, 0x0B, 0x1C, 0x01, 0x01 },     // 51 //
    { 0, 8, 256, 88, 0x00, 0x00, 0x0B, 0x1C, 0x01, 0x01 },       // 52 //
    { 184, 8, 256, 88, 0x00, 0x58, 0x0B, 0x1C, 0x01, 0x01 },     // 53 //
    { 96, 172, 32, 16, 0x40, 0xF0, 0x08, 0x1E, 0x01, 0x01 },     // 54 //
    { 96, 173, 32, 16, 0x40, 0xF0, 0x08, 0x1E, 0x01, 0x02 },     // 55 //
    { 144, 172, 32, 16, 0x70, 0xF0, 0x08, 0x1E, 0x01, 0x01 },    // 56 //
    { 144, 173, 32, 16, 0x70, 0xF0, 0x08, 0x1E, 0x01, 0x02 },    // 57 //
    { 192, 172, 32, 16, 0xA0, 0xF0, 0x08, 0x1E, 0x01, 0x01 },    // 58 //
    { 192, 173, 32, 16, 0xA0, 0xF0, 0x08, 0x1E, 0x01, 0x02 },    // 59 //
    { 32, 192, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x01 },    // 60 //
    { 32, 193, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x02 }     // 61 //
};

// Ex_mode_sel_flg, Ex_room_work, Sel_mode_flg, Rookie_flg_bak, Game_mode_flg and Sound_sel_flg are
// function-local statics inside their owning functions (Ex_mode_sel, Title, Title_sel_mode x2,
// Title_game_mode_sel, Title_sel_sound), not file-scope globals; see each owning function below.

DR_MODE Frame_d[2][4];  // draw-mode packets for Info_tile

TITLE_WORK Ti;  // the Title overlay's per-frame work state

// one 0x40-byte prim cell of the Title prim buffer; Spr[] holds the sprite primitives and Dr[] their
// draw-mode packets, one of each per frame buffer
struct TITLE_PRIM
{
    SPRT Spr[2];    // sprite primitives, one per frame buffer
    DR_MODE Dr[2];  // draw-mode packets, one per frame buffer
};
typedef struct TITLE_PRIM TITLE_PRIM;

VOID Title_ex_init(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    Main.Vloop = 0;
    G.System_flg |= SYS_EX_BATTLE;
    Snd_sys_core_set(20, 0);
    Cd_read(EXTITLE1_TIM, (ULONG*)0x8011A000 /* Tex_tim_buf */, 0, (UCHAR*)"Extitle1");
    *(USHORT*)&G.Ctpage = 0x1C0B;  // sets Ctpage 11 and Cclut 28 in one halfword store
    Mapping_tim((ULONG*)0x8011A000 /* Tex_tim_buf */);
    Main.Scrl_type = 1;
    Fade_set(0x203, 0, 7, 0);
    Fade_adjust(3, 0x7C00, 0, (RECT*)0x0);
    Cd_read(EXTITLE_TIM, (ULONG*)0x80198000 /* Bg_img_buf */, 0, (UCHAR*)"Extitle");
    Moji_set_work();
    Ti.Kido = 0xF8;
    Ti.Disp_add = 2;
    Ti.Bg_y = 0xF0;
    Ti.Fade_val = 0;
    Ti.Fade_add = 0;
    Ti.Fade_val2 = 0;
    Ti.Cur = 0;
    Ti.Add = 0;
    Ti.Disp_cnt = 0;
    Ti.Sub_rtn0 = 0;
    Ti.Sub_rtn1 = 0;
    Ti.Sub_rtn2 = 0;
    Ti.Sub_rtn3 = 0;
    Ti.Moji_kido = 0;
    Ti.Moji_kido2 = 0;
    Ti.Tile_kido = 0;
    Ti.Bg_cnt = -1;
    ti->Main_rtn++;
    G.SaveData.Dummy[1] = (USHORT)G.ExData[1];
    Bg_set_mode(0, 0);
    Fade_off(0);
    Fade_off(1);
    Fade_off(2);
    Fade_set(0x203, 0, 7, 0);
    Fade_adjust(3, 0x7C00, 0, (RECT*)0x0);
}

VOID Title_ex_main(VOID)
{
    (*(VOID (*)(VOID))Title_ex_tbl[Ti.Sub_rtn0])();
}

static VOID Ex_fade(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    Fade_adjust(3, (LONG)ti->Kido << 7, 0, (RECT*)0x0);
    if ((G.Padd1_trg & (PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT)) != 0)
    {
        ti->Timer = 0x20;
        ti->Sub_rtn1 = 1;
    }
    if (ti->Sub_rtn1 == 0)
    {
        ti->Kido = ti->Kido + -4;
    }
    else
    {
        ti->Kido = ti->Kido + -0x20;
    }
    if (ti->Kido < 1)
    {
        if (ti->Sub_rtn1 == 0)
        {
            ti->Timer = 0x20;
        }
        ti->Kido = 0;
        ti->Sub_rtn1 = 0;
        ti->Sub_rtn0++;
        Fade_off(3);
    }
    Title_moji_disp(0, (ULONG)ti->Sub_rtn1, 0, 0);
}

static VOID Ex_rtn1(VOID)
{
    (*(VOID (*)(VOID))(&Title_ex_tbl[2])[Ti.Sub_rtn1])();
}

static VOID Ex_pl_sel(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (ti->Sub_rtn2)
    {
    case 0:
        if (ti->Timer == 0)
        {
            ti->Sub_rtn2++;
        }
        Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
        break;
    case 1:
        if ((LONG)G.System_flg < 0)
        {
            if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
            {
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
                ti->Cur--;
            }
            if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur < 3))
            {
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
                ti->Cur++;
            }
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            switch (ti->Cur)
            {
            case 1:
                if (G.ExData[1] == 0)
                {
                    ti->Ex_cur = 0;
                    ti->Sub_rtn1 = 1;
                    ti->Sub_rtn2 = 0;
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 0xFF, 0);
                    Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                }
                else
                {
                    Snd_se_stad(0x4060000, (VECTOR*)0x0);
                    ti->Sub_rtn2 = 2;
                }
                break;
            case 3:
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                ti->Sub_rtn1 = 1;
                ti->Sub_rtn2 = 0;
                break;
            case 2:
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                ti->Sub_rtn1 = 1;
                ti->Sub_rtn2 = 0;
                break;
            default:
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                ti->Sub_rtn1 = 1;
                ti->Sub_rtn2 = 0;
                break;
            }
        }
        Title_disp_flicker();
        Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
        break;
    case 2:
        Ex_mode_sel();
        break;
    }
}

static VOID Ex_mode_sel(VOID)
{
    static ULONG Ex_mode_sel_flg;   // 1 while the selected mode is sliding back out
    register LONG i;  // option row index
    register LONG j;  // draw-buffer index
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (ti->Sub_rtn3)
    {
    case 0:
        ti->Moji_kido = 0x80;
        ti->Ex_rtn = 0;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        ti->Disp_add = 2;
        ti->Cur = 0;
        ti->Ex_cur = 0;
        Ex_mode_sel_flg = 0;
        ti->Sub_rtn3 = 1;
        if (G.ExData[1] >= 2)
        {
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    ti->Prim[54 + i].Spr[j].x0 = 0x60;
                    ti->Prim[56 + i].Spr[j].x0 = 0x90;
                    ti->Prim[58 + i].Spr[j].x0 = 0xC0;
                }
            }
        }
        else
        {
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    ti->Prim[54 + i].Spr[j].x0 = 0x78;
                    ti->Prim[56 + i].Spr[j].x0 = 0xA8;
                    ti->Prim[58 + i].Spr[j].x0 = 0x140;
                }
            }
        }
        /* fall through */
    case 1:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn3++;
        }
        break;
    case 2:
        if ((ti->Cur == 0) && ((LONG)G.System_flg < 0))
        {
            if (((G.Padd1 & PAD_LEFT) != 0) && (ti->Ex_cur != 0))
            {
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
                ti->Ex_cur--;
            }
            if (((G.Padd1 & PAD_RIGHT) != 0) && (ti->Ex_cur < G.ExData[1]))
            {
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
                ti->Ex_cur++;
            }
        }
        if (((G.Padd1_trg & PAD_UP) != 0) && (ti->Cur != 0))
        {
            Snd_se_stad(0x4040000, (VECTOR*)0x0);
            ti->Cur--;
        }
        if (((G.Padd1_trg & PAD_DOWN) != 0) && (ti->Cur == 0))
        {
            Snd_se_stad(0x4040000, (VECTOR*)0x0);
            ti->Cur++;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            if (ti->Cur == 0)
            {
                ti->Sub_rtn3 = 4;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
            }
            else
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                ti->Sub_rtn3 = 3;
            }
        }
        else
        {
            if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                ti->Sub_rtn3 = 3;
            }
            Title_disp_flicker();
        }
        break;
    case 3:
        Ex_mode_sel_flg = 1;
        ti->Disp_add = 2;
        ti->Disp_cnt = 0;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (--ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = 1;
            ti->Sub_rtn2 = 1;
            ti->Sub_rtn3 = 0;
        }
        break;
    case 4:
        if (Title_fade_wait(0) == 0)
        {
            break;
        }
        ti->Sub_rtn3++;
        break;
    case 5:
        ti->Main_rtn = 2;
        ti->Sub_rtn0 = 3;
        G.System_flg |= SYS_NEW_GAME;
        break;
    }
    Title_mode_disp((LONG)ti->Cur, (LONG)ti->Ex_cur);
    Title_moji_disp(1, 3, 0x18, Ex_mode_sel_flg);
}

static VOID Ex_mode_wait(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state
    LONG fade_done;  // nonzero once Title_fade_wait reports the fade finished
    ULONG* pSt;  // start of the status area (G.Status_flg) cleared for a fresh run

    switch (ti->Sub_rtn2)
    {
    case 0:
        Ti.Ex_rtn = 0;
        ti->Sub_rtn2++;
    case 1:
        if (ti->Cur < 2)
        {
            fade_done = Title_fade_wait(0);
        }
        else
        {
            fade_done = Title_fade_wait(1);
        }
        if (fade_done != 0)
        {
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        switch (ti->Cur)
        {
        case 1:
            ti->Main_rtn = 2;
            ti->Sub_rtn0 = 3;
            G.System_flg |= SYS_NEW_GAME;
            break;
        case 0:
            ti->Main_rtn = 2;
            ti->Sub_rtn0 = 2;
            break;
        case 2:
            ti->Main_rtn = 7;
            break;
        case 3:
            pSt = &G.Status_flg;
            G.SaveData.Status_bak = 0;
            *pSt = 0;
            Memclr(pSt, 0x1419);
            G.System_flg &= ~SYS_EX_BATTLE;
#ifdef DISC2
            G.Status_flg |= STAT_PLAYER;
#endif
            Snd_sys_core_set(17, 0);
            Title_bg_reload();
            ti->Main_rtn = 1;
            break;
        }
        break;
    }
    Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
}

static VOID Title_moji_disp(ULONG Cur, ULONG Pass_mask, LONG Disp_dist, LONG Disp_dir)
{
    // sets y positions, brightness, and queues primitives for each moji entry.
    // Pass_mask selects which display passes are active (bit flags); Disp_dist is
    // the displacement magnitude and Disp_dir its direction.
    register ULONG i;  // mode text row index
    ULONG j;  // column index within the row
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state
    register ULONG Cnt;  // animation step 0-8 (Moji_move_cnt, or 8 minus it) fed to the quartic ease
    LONG disp_fp;  // squared slide-in timer scaled by 128; divided by 0x400 it is the x offset in pixels
    LONG quotient;  // disp_fp / 0x400, the x offset of the sliding sprites
    SHORT coord;  // quotient narrowed to a halfword for the x0 store
    register SPRT* pSp;  // sprite of the moji cell being updated

    if ((Pass_mask & 1) != 0)
    {
        if (Ti.Timer != 0)
        {
            Ti.Timer--;
            disp_fp = Ti.Timer * (Ti.Timer << 7);
            Title_prim[50].Spr[G.Cbuf_id].x0 = -(quotient = disp_fp / 0x400);
            coord = quotient;
            Title_prim[51].Spr[G.Cbuf_id].x0 = 0xBC - (disp_fp / 0x400);
            Title_prim[52].Spr[G.Cbuf_id].x0 = coord;
            {
                ULONG address = G.Cbuf_id * 5UL;  // byte offset of the current frame buffer (Cbuf_id * 20), then the address of Title_prim[53].Spr[Cbuf_id]
                ULONG base;  // address of Title_prim[53]
                ULONG negative;  // negated byte offset; base - negative is base + offset
                USHORT timer;  // copy of Ti.Timer tested after the sprite store

                do
                {
                    base = (ULONG)&Title_prim[53];
                    address <<= 2;
                    negative = -address;
                    address = base - negative;
                    ((SPRT*)address)->x0 = quotient + 0xBC;
                    timer = Ti.Timer;
                } while (0);
                if (!timer)
                {
                    for (i = 0; i < 4; i++)
                    {
                        ti->Prim[50 + i].Spr[G.Cbuf_id].x0 = ti->Prim[50 + i].Spr[G.Cbuf_id ^ 1].x0;
                    }
                }
            }
            for (i = 0; i < 4; i++)
            {
                ti->Prim[50 + i].Spr[G.Cbuf_id].r0 = ti->Prim[50 + i].Spr[G.Cbuf_id].g0 = ti->Prim[50 + i].Spr[G.Cbuf_id].b0 = 0x80;
            }
        }
        else
        {
            if (Title_prim[52].Spr[G.Cbuf_id].r0 != 0)
            {
                for (i = 0; i < 2; i++)
                {
                    ti->Prim[52 + i].Spr[G.Cbuf_id].r0 -= 8;
                    ti->Prim[52 + i].Spr[G.Cbuf_id].g0 = ti->Prim[52 + i].Spr[G.Cbuf_id].b0 = ti->Prim[52 + i].Spr[G.Cbuf_id].r0;
                    ti->Prim[52 + i].Spr[G.Cbuf_id ^ 1].r0 -= 8;
                }
            }
        }
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[50].Spr[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[51].Spr[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[52].Spr[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[53].Spr[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[50].Dr[G.Cbuf_id]);
    }

    if ((ti->Timer == 0) && ((Pass_mask & 2) != 0))
    {
        if (Disp_dir != 0)
        {
            Cnt = ti->Moji_move_cnt;
        }
        else
        {
            Cnt = 8 - ti->Moji_move_cnt;
        }
        for (i = 0; i < 4; i++)
        {
            for (j = 0; j < 2; j++)
            {
                pSp = &ti->Prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id];
                pSp->y0 = Moji_work_tbl[i * 2 + 0x2A + j].y;

                pSp->r0 = pSp->g0 = pSp->b0 = 0x80;

                if (ti->Moji_move_cnt != 0)
                {
                    if (i == Cur)
                    {
                        if (Disp_dir != 0)
                        {
                            pSp->y0 -= Disp_dist * Cnt * Cnt * Cnt * Cnt / 4096;
                        }
                        else
                        {
                            pSp->y0 -= Disp_dist - Disp_dist * Cnt * Cnt * Cnt * Cnt / 4096;
                        }
                    }
                    else
                    {
                        pSp->r0 = pSp->g0 = pSp->b0 = ti->Moji_kido;
                    }
                }

                if (i == Cur)
                {
                    if (ti->Moji_move_cnt == 8)
                    {
                        if (j == 0)
                        {
                            Title_prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id].clut = 0x7F80;
                        }
                        else
                        {
                            Title_prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id].clut = 0x7F80;
                        }
                    }
                    else
                    {
                        if (j == 0)
                        {
                            Title_prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id].clut = 0x7F80;
                        }
                        else
                        {
                            Title_prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id].clut = 0x7F80;
                        }
                        pSp->r0 = pSp->g0 = pSp->b0 = ti->Disp_cnt - 0x80;
                    }
                }
                else
                {
                    Title_prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id].clut = 0x7F8C;
                }

                AddPrim(G.pOt1 + 1, (VOID*)pSp);
                AddPrim(G.pOt1 + 1, (VOID*)&ti->Prim[i * 2 + 0x2A + j].Dr[G.Cbuf_id]);
            }
        }
    }
}

static VOID Title_mode_disp(LONG Mode, LONG Sel_no)
{
    // draws the eight mode-menu moji (4 rows x 2 cells, Title_prim cells 54..61) with the base
    // brightness Ti.Moji_kido2 and then highlights the selected cell: cell 54 + Sel_no * 2 for
    // Mode 0, cell 60 otherwise (clut 0x7F80, brightness Moji_kido2 + Disp_cnt)
    register ULONG i;  // column index within the row
    register ULONG j;  // mode text row index
    UCHAR kido2;  // copy of Moji_kido2 used for all three colour channels
    CHAR disp_col;  // highlight brightness, Moji_kido2 + Disp_cnt
    SPRT* pPrim;  // sprite currently being written
    TITLE_WORK* ti;  // local alias for the global title work state

    ti = &Ti;
    for (j = 0; j < 4; j++)
    {
        for (i = 0; i < 2; i++)
        {
            kido2 = ti->Moji_kido2;
            pPrim = &ti->Prim[j * 2 + 54 + i].Spr[G.Cbuf_id];
            pPrim->b0 = ti->Moji_kido2;
            pPrim->g0 = kido2;
            pPrim->r0 = kido2;
            Title_prim[j * 2 + i + 54].Spr[G.Cbuf_id].clut = 0x7F8C;
            AddPrim(G.pOt1 + 1, (VOID*)&ti->Prim[j * 2 + 54 + i].Spr[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&ti->Prim[j * 2 + 54 + i].Dr[G.Cbuf_id]);
        }
    }
    if (Mode != 0)
    {
        Title_prim[60].Spr[G.Cbuf_id].clut = 0x7F80;
        pPrim = &ti->Prim[60].Spr[G.Cbuf_id];
    }
    else
    {
        Title_prim[Sel_no * 2 + 54].Spr[G.Cbuf_id].clut = 0x7F80;
        pPrim = &ti->Prim[Sel_no * 2 + 54].Spr[G.Cbuf_id];
    }
    disp_col = ti->Moji_kido2 + ti->Disp_cnt;
    pPrim->b0 = disp_col;
    pPrim->g0 = disp_col;
    pPrim->r0 = disp_col;
}

VOID Ex_battle_result(VOID)
{
    Task_lexecute(2, 7);
    Task_sleep(1);
    Ti.Main_rtn = 5;
    Ti.Tile_kido = 0;
    Ti.Bg_cnt = 0;
}

static LONG Title_fade_wait(LONG Mirror)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    if (Mirror == 0)
    {
        switch (Ti.Ex_rtn)
        {
        case 0:
            Snd_se_stad(0x4000000, (VECTOR*)0x0);
            Fade_set(0x100, -0x800, 7, 1);
            Ti.Ex_rtn++;
        case 1:
            if (Fade_status(0) != 0)
            {
                ti->Ex_rtn++;
            }
            break;
        case 2:
            Fade_set(0x200, 0x80, 7, 1);
            Fade_adjust(0, 0x1000, 0x101010, (RECT*)0x0);
            Ti.Ex_rtn++;
        case 3:
            if (Fade_status(0) != 0)
            {
                Fade_set(0x200, 0, 7, 1);
                Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);
                return 1;
            }
            break;
        }
    }
    else
    {
        switch (Ti.Ex_rtn)
        {
        case 0:
            Fade_set(0x200, 0x1800, 7, 1);
            Fade_adjust(0, 0x200, 0x101010, (RECT*)0x0);
            Ti.Ex_rtn++;
        case 1:
            if (Fade_status(0) != 0)
            {
                Fade_set(0x200, 0, 7, 1);
                Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);
                return 1;
            }
            break;
        }
    }
    return 0;
}

VOID Title(VOID)
{
    // room-sound block that Title hands to Snd_sys_room_set through G.pRoom for the extra-mode result sound
    static ROOM_WORK Ex_room_work;

    // dispatch table of the top-level title states, indexed by Ti.Main_rtn
    static VOID* Title_rtn_tbl[8] =
    {
        (VOID*)Capcom_logo,      // 0 //
        (VOID*)Title_init,       // 1 //
        (VOID*)Title_main,       // 2 //
        (VOID*)Title_spy_init,   // 3 //
        (VOID*)Title_spy_main,   // 4 //
        (VOID*)Title_ex_init,    // 5 //
        (VOID*)Title_ex_main,    // 6 //
        (VOID*)Ex_battle_result, // 7 //
    };

    ULONG read_size;  // bytes returned by Cd_read for ROOM800.SND, added to pFree_work

    Pad_rep_set(0xF000, 0x60A);
    Ti.Main_rtn = 0;
    Title_prim = (TITLE_PRIM*)0x8018F040;  // Prim_work_buf, addressed by constant
    Moji_set_work();
    // ExData[0] set means the extra-mode data is present: start in the extra-mode result state and load
    // the ROOM800.SND sound block into the free work area before the title runs; the read is repeated
    // while Cd_read returns 0xFFFFFFFF.
    if (G.ExData[0] != 0)
    {
        Ti.Main_rtn = 7;
        Snd_sys_core_set(17, 0);
        G.pFree_work = (UCHAR*)0x80168000;
        do
        {
            read_size = Cd_read(ROOM800_SND, (ULONG*)G.pFree_work, 1, (UCHAR*)"ROOM800_SND_LD");
        } while (read_size == 0xFFFFFFFF);
        Ex_room_work.Reverb_lv = 0;
        Ex_room_work.pEdt0 = (ULONG*)0x80168000;
        Ex_room_work.pVh0 = (ULONG*)0x801680C0;
        Ex_room_work.pVb0 = (ULONG*)0x80168CE0;
        G.pFree_work += read_size;
        G.pRoom = &Ex_room_work;
        Snd_sys_room_set();
        Title_bg_load();
    }
    do
    {
        (*(VOID (*)(VOID))Title_rtn_tbl[Ti.Main_rtn])();
        Task_sleep(1);
    } while (1);
}

VOID Capcom_logo(VOID)
{
    Snd_sys_init2();
    Snd_sys_core_set(17, 0);
    Main.Padoff_stop_flg[0][1] = 2;
    Task_sleep(1);
    if ((G.System_flg & SYS_INTRO_PENDING) != 0)
    {
        Title_bg_load();
        while (Main.Padoff_stop_flg[0][1] != 0)
        {
            Task_sleep(1);
        }
        Init_movie_work(0);
        while ((G.System_flg & SYS_STR_MOVIE) != 0)
        {
            Task_sleep(1);
        }
        Title_bg_reload();
        if (Main.Padoff_stop_flg[1][1] == 2)
        {
            G.System_flg &= ~SYS_INTRO_PENDING;
        }
    }
    else
    {
        Title_bg_load();
        Title_bg_reload();
    }
    Main.Scrl_type = 1;
    Ti.Main_rtn = 1;
    if ((G.System_flg & SYS_TIMER) != 0)
    {
        Ti.Main_rtn = 3;
    }
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        Ti.Main_rtn = 5;
    }
}

VOID Title_bg_load(VOID)
{
    Cd_read(TIT_BG_TIM, (ULONG*)0x80132420 /* Title_bg_work_buf */, 0, (UCHAR*)"Title BG");
    Cd_read(TMOJI_TIM, (ULONG*)0x8011A000 /* Tex_tim_buf */, 0, (UCHAR*)"Tmoji BG");
    *(USHORT*)&G.Ctpage = 0x1E08;  // sets Ctpage 8 and Cclut 30 in one halfword store
    Mapping_tim((ULONG*)0x8011A000 /* Tex_tim_buf */);
}

VOID Title_bg_reload(VOID)
{
    memcpy16((ULONG*)0x80198000 /* Bg_img_buf */, (ULONG*)0x80132420 /* Title_bg_work_buf */, 0x25814);
}

VOID Title_init(VOID)
{
    ULONG i;  // tile row index
    ULONG j;  // tile column index
    TITLE_WORK* ti;  // local alias for the global title work state

    ti = &Ti;
    SetGeomOffset(0xA0, 0x78);
    Main.Scrl_type = 1;
    Ti.Bg_y = -0x2E;
    Ti.Bg_cnt = -1;
    Main.Vloop = 0;
    Ti.Sel_mode = 0;
    Ti.Cur = 0;
    Ti.Disp_cnt = 0;
    Ti.Disp_add = 1;
    Ti.Sub_rtn0 = 0;
    Ti.Sub_rtn1 = 0;
    Ti.Sub_rtn2 = 0;
    Ti.Sub_rtn3 = 0;
    Ti.Stereo_bak = 0;
    Ti.Timer = 0;
    Ti.Rookie_cnt = 0;
    Ti.Rookie_flg = 0;
    Ti.Tile_kido = 0;
    Ti.Fade_val = 0;
    Ti.Fade_add = 0x20;
    Ti.Fade_val2 = 0;
    if ((G.System_flg & SYS_INTRO_PENDING) != 0)
    {
        G.System_flg &= ~SYS_INTRO_PENDING;
        Bg_set_mode(2, 0);
        Title_bg_reload();
        Fade_set(0x100, 0, 7, 1);
        Fade_adjust(0, 0x7F80, 0, (RECT*)0x0);
        Ti.Bg_y = 0xF0;
        Ti.Sub_rtn0 = 6;
    }
    else
    {
        Bg_set_mode(0, 0);
        Title_bg_reload();
        Fade_set(0x200, 0, 7, 1);
        Fade_adjust(0, 0x7C00, 0, (RECT*)0x0);
        Ti.Add = -0x400;
        Ti.Kido = 0x7C00;
        Ti.Sub_rtn0 = 1;
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            SetTile(&Moji_tile_tbl[i][j]);
            SetSemiTrans(&Moji_tile_tbl[i][j], 1);
        }
    }
    SetDrawMode((DR_MODE*)&ti->Moji0, 0, 0, 200, (RECT*)0x0);
    SetDrawMode((DR_MODE*)&ti->Moji1, 0, 0, 200, (RECT*)0x0);
    Moji_set_work();
    ti->Main_rtn++;
    if ((G.Sound_mode & 0x20) != 0)
    {
        G.SaveData.Weapon_mugen |= 0xFFFFDF00;
    }
    else
    {
        G.SaveData.Weapon_mugen &= 0x2001;
    }
}

VOID Title_main(VOID)
{
    // dispatch table of the main-menu sub-states, indexed by Ti.Sub_rtn0
    static VOID* Title_main_tbl[7] =
    {
        (VOID*)Title_main_wait,      // 0 //
        (VOID*)Title_main_select,    // 1 //
        (VOID*)Title_main_load,      // 2 //
        (VOID*)Title_main_game,      // 3 //
        (VOID*)Title_game_mode_sel,  // 4 //
        (VOID*)Title_main_option,    // 5 //
        (VOID*)Title_bg_init,        // 6 //
    };

    (*(VOID (*)(VOID))Title_main_tbl[Ti.Sub_rtn0])();
    Title_bg_disp();
}

// dispatch table of the spy-mode sub-routines, indexed by Ti.Sub_rtn0 in Title_spy_main
static VOID* Title_spy_tbl[2] = { (VOID*)Spy_sub0, (VOID*)Spy_sel };

TILE Info_tile[2][4] =
{
    {
        { 0x00000000, 0x64, 0x64, 0x64, 0x00, 0, 24, 20, 195 },      // 0 //
        { 0x00000000, 0x64, 0x64, 0x64, 0x00, 152, 24, 168, 195 },   // 1 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 },          // 2 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 }           // 3 //
    },                                                               // 0 //
    {
        { 0x00000000, 0x64, 0x64, 0x64, 0x00, 0, 24, 20, 195 },      // 0 //
        { 0x00000000, 0x64, 0x64, 0x64, 0x00, 152, 24, 168, 195 },   // 1 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 },          // 2 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 }           // 3 //
    }                                                                // 1 //
};

VOID Title_main_game(VOID)
{
    Task_chain(Game_loop);
}

VOID Title_main_wait(VOID)
{
    ULONG fade_sts;  // Fade_status result, nonzero once the fade has finished
    register TITLE_WORK* ti = &Ti;  // local alias for the global title work state
    register USHORT* pTrg;  // pad 1 trigger bits (G.Padd1_trg)

    ti->Kido += ti->Add;
    Fade_set(0x200, 0, 7, 1);
    Fade_adjust(0, (LONG)ti->Kido, 0, (RECT*)0x0);
    fade_sts = Fade_status(0);
    if (fade_sts != 0)
    {
        ti->Add = 0;
        ti->Kido = -1;
    }
    pTrg = &G.Padd1_trg;
    if ((*pTrg & 0x9FF) == 0)
    {
        fade_sts = Fade_status(0);
        if (fade_sts == 0)
        {
            goto fade_busy;
        }
        if ((*pTrg & 0x9FF) != 0)
        {
            goto skip_fade;
        }
    }
    else
    {
skip_fade:
        Ti.Fade_val2 = 0x80;
        Ti.Fade_val = 0x80;
        Ti.Fade_add = 0;
        if ((*pTrg & 0x9FF) != 0)
        {
            Snd_se_stad(0x4060000, (VECTOR*)0x0);
        }
    }
    ti->Add = -0x1000;
    ti->Timer = 0;
    ti->Sub_rtn0 = 1;
    ti->Sub_rtn1 = 0;
    ti->Sub_rtn2 = 0;
fade_busy:
    Moji_License();
}

static VOID Title_bg_init(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (Ti.Sub_rtn1)
    {
    case 0:
        Bg_set_mode(0, 0);
        Ti.Tile_kido = 0x36;
        Ti.Bg_cnt = 0x16;
        Ti.Bg_y = 0;
        Ti.Sub_rtn1 = 1;
    case 1:
        ti->Sub_rtn0 = 1;
        ti->Sub_rtn1 = 0;
        break;
    case 2:
        Ti.Sub_rtn0 = 1;
        Ti.Sub_rtn1 = 0;
        break;
    }
    Title_moji_tile();
}

VOID Title_main_select(VOID)
{
    ULONG fade_sts;  // Fade_status result, nonzero once the fade has finished
    ULONG Kido;  // copy of Ti.Kido passed to Fade_adjust as the fade brightness

    Ti.Kido += Ti.Add;
    Fade_set(0x200, 0, 7, 1);
    Kido = (ULONG)Ti.Kido;
    Fade_adjust(0, Kido, 0, (RECT*)0x0);
    fade_sts = Fade_status(0);
    if (fade_sts != 0)
    {
        Ti.Add = 0;
        Ti.Kido = -1;
    }
    Ti.Timer++;
    if (Ti.Timer >= 0x708)
    {
        if (Ti.Timer == 0x708)
        {
            Ti.Add = 0x100;
            Ti.Kido = 0;
        }
        else
        {
            fade_sts = Fade_status(0);
            if (fade_sts != 0)
            {
                Fade_set(0x200, 0, 7, 1);
                Fade_adjust(0, 0x7FFF, 0, (RECT*)0x0);
                G.System_flg |= SYS_DEMO_MODE;
                Cd_read(G.Dummy8[2] + PDEMO00_DAT, (ULONG*)&demo_tbl0, 0, (UCHAR*)"PDEM_DAT");
                G.Dummy8[2]++;
                if (2 < G.Dummy8[2])
                {
                    G.Dummy8[2] = 0;
                }
                Ti.Sub_rtn0 = 3;
            }
        }
        if ((G.Padd1_trg & (PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT)) != 0)
        {
            Snd_se_stad(0x4050000, (VECTOR*)0x0);
            Ti.Timer = 0;
            Ti.Add = -0x1000;
            Ti.Sub_rtn2 = 0;
        }
    }
    else
    {
        if (G.Padd1_trg != 0)
        {
            Ti.Fade_val2 = 0x80;
            Ti.Fade_val = 0x80;
            Ti.Fade_add = 0;
            Ti.Timer = 0;
        }
        switch (Ti.Sub_rtn1)
        {
        case 0:
            Title_sel_menu();
            break;
        case 1:
            Title_sel_mode();
            break;
        case 2:
            Title_sel_sound();
            break;
        case 4:
            Title_game_mode_sel();
            break;
        case 3:
            Ti.Sub_rtn0 = Ti.Sel_mode + 2;
            if (Ti.Sub_rtn0 != 5)
            {
                Snd_se_stad(0x4000000, (VECTOR*)0x0);
                Fade_set(0x100, -0x800, 7, 1);
                while (fade_sts = Fade_status(0), fade_sts == 0)
                {
                    Moji_Sel();
                    Title_bg_disp();
                    Task_sleep(1);
                }
                Fade_set(0x200, 0x80, 7, 1);
                Fade_adjust(0, 0x200, 0x101010, (RECT*)0x0);
                while (fade_sts = Fade_status(0), fade_sts == 0)
                {
                    Moji_Sel();
                    Title_bg_disp();
                    Task_sleep(1);
                }
            }
            else
            {
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                Fade_set(0x200, 0x1800, 7, 1);
                Fade_adjust(0, 0x200, 0x101010, (RECT*)0x0);
                while (1)
                {
                    fade_sts = Fade_status(0);
                    if (fade_sts != 0)
                    {
                        break;
                    }
                    Title_bg_disp();
                    Moji_Sel();
                    Task_sleep(1);
                }
            }
            Fade_set(0x200, 0, 7, 1);
            Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);
            Task_sleep(1);
            break;
        }
    }
    Moji_License();
}

VOID Moji_Sel(VOID)
{
    ULONG Mode;  // selected menu entry (Ti.Cur), used as both highlighted and moving row

    Moji_License();
    if (((G.System_flg & SYS_ARRANGE) != 0) || ((G.System_flg & (SYS_ALT_DATA_SET | SYS_ALT_DEATH_FX)) == (SYS_ALT_DATA_SET | SYS_ALT_DEATH_FX)))
    {
        Moji_Game_mode((ULONG)Ti.Cur);
        Moji_SelectMode(2, 2, 0x21, 0);
    }
    else
    {
        if (Ti.Sel_mode == 1)
        {
            Moji_mode_disp((LONG)Ti.Cur);
            Moji_SelectMode(1, 1, 0x14, 0);
        }
        else
        {
            Mode = (ULONG)Ti.Cur;
            Moji_SelectMode(Mode, Mode, 0, 0);
        }
    }
}

VOID Title_sel_menu(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (Ti.Sub_rtn2)
    {
    case 0:
        Ti.Disp_add = 2;
        Ti.Moji_move_cnt = 0;
        Ti.Disp_cnt = 0;
        Ti.Sub_rtn2 = 1;
    case 1:
        break;
    default:
        return;
    }
    if ((LONG)G.System_flg < 0)
    {
        if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur < 3))
        {
            ti->Cur++;
            Snd_se_stad(0x4040000, (VECTOR*)0x0);
        }
        if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
        {
            ti->Cur--;
            Snd_se_stad(0x4040000, (VECTOR*)0x0);
        }
    }
    Title_disp_flicker();
    Moji_SelectMode((ULONG)ti->Cur, 0, 0, 0);
    if (((G.Key_trg & KEY_CONFIRM) == 0) && ((G.Padd_trg & PAD_START) == 0))
    {
        return;
    }
    switch (ti->Cur)
    {
    case 0:
        ti->Sel_mode = 0;
        ti->Sub_rtn1 = 3;
        ti->Sub_rtn2 = 0;
        Pad_vib_set0(7, 0);
        Pad_vib_set1(9, 0xFF, 0);
        Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
        break;
    case 1:
        Snd_se_stad(0x4060000, (VECTOR*)0x0);
        ti->Cur = 0;
        ti->Sub_rtn1 = 1;
        ti->Sub_rtn2 = 0;
        ti->Rookie_cnt = 0;
        break;
    case 2:
        Snd_se_stad(0x4060000, (VECTOR*)0x0);
        ti->Sel_mode = 2;
        ti->Cur = 0;
        ti->Sub_rtn1 = 4;
        ti->Sub_rtn2 = 0;
        ti->Rookie_cnt = 0;
        break;
    case 3:
        ti->Sel_mode = 3;
        ti->Sub_rtn1 = 3;
        ti->Sub_rtn2 = 0;
        break;
    default:
        break;
    }
}

VOID Title_sel_mode(VOID)
{
    static ULONG Sel_mode_flg;     // 1 while the selected difficulty is sliding back out
    static ULONG Rookie_flg_bak;  // Rookie_flg backup while browsing the sub-menu, restored on cancel
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (ti->Sub_rtn2)
    {
    case 0:
        ti->Moji_kido = 0x80;
        ti->Disp_add = 2;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        Sel_mode_flg = 0;
        ti->Sub_rtn2 = 1;
        Rookie_flg_bak = ti->Rookie_flg;
    case 1:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        if ((LONG)G.System_flg < 0)
        {
            if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur == 0))
            {
                ti->Cur++;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
            if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
            {
                ti->Cur--;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        if (ti->Cur == 0)
        {
            if (((G.Padd1_trg & PAD_LEFT) != 0) && (ti->Rookie_flg == 1))
            {
                ti->Rookie_flg = 0;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
            if (((G.Padd1_trg & PAD_RIGHT) != 0) && (ti->Rookie_flg == 0))
            {
                ti->Rookie_flg = 1;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        Title_disp_flicker();
        if ((G.Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(0x4050000, (VECTOR*)0x0);
            ti->Sub_rtn2 = 3;
            ti->Rookie_flg = Rookie_flg_bak;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            switch (ti->Cur)
            {
            case 0:
                G.System_flg |= SYS_NEW_GAME;
                if (ti->Rookie_flg == 1)
                {
                    G.System_flg |= SYS_EASY_MODE;
                }
                ti->Sel_mode = 1;
                ti->Sub_rtn1 = 3;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                break;
            case 1:
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                ti->Sub_rtn2 = 3;
                ti->Rookie_flg = 0;
                break;
            }
        }
        break;
    case 3:
        Sel_mode_flg = 1;
        ti->Disp_cnt = 0;
        ti->Moji_move_cnt--;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = 1;
            ti->Sub_rtn1 = 0;
            ti->Sub_rtn2 = 0;
            ti->Sub_rtn3 = 0;
        }
        break;
    }
    Moji_mode_disp((LONG)ti->Cur);
    Moji_SelectMode(1, 1, 0x14, Sel_mode_flg);
}

static VOID Title_game_mode_sel(VOID)
{
    static ULONG Game_mode_flg;   // 1 while the selected game mode is sliding back out
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (ti->Sub_rtn2)
    {
    case 0:
        ti->Moji_kido = 0x80;
        ti->Disp_add = 2;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        Game_mode_flg = 0;
        ti->Sub_rtn2 = 1;
    case 1:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        if ((LONG)G.System_flg < 0)
        {
            if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur == 0))
            {
                ti->Cur++;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
            if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
            {
                ti->Cur--;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        Title_disp_flicker();
        if ((G.Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(0x4050000, (VECTOR*)0x0);
            ti->Sub_rtn2 = 3;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            if (ti->Cur == 0)
            {
                ti->Sel_mode = 1;
                ti->Sub_rtn1 = 3;
                G.System_flg |= SYS_ARRANGE | SYS_EASY_MODE;
                G.System_flg |= SYS_NEW_GAME;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
            }
            else
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                ti->Sub_rtn2 = 3;
            }
        }
        break;
    case 3:
        Game_mode_flg = 1;
        ti->Disp_cnt = 0;
        ti->Moji_move_cnt--;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = 2;
            ti->Sub_rtn1 = 0;
            ti->Sub_rtn2 = 0;
            ti->Sub_rtn3 = 0;
        }
        break;
    }
    Moji_Game_mode((ULONG)ti->Cur);
    Moji_SelectMode(2, 2, 0x21, Game_mode_flg);
}

VOID Title_sel_sound(VOID)
{
    static ULONG Sound_sel_flg;   // 1 while the selected sound setting is sliding back out
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (ti->Sub_rtn2)
    {
    case 0:
        ti->Moji_kido = 0x80;
        ti->Disp_add = 2;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        Sound_sel_flg = 0;
        ti->Sub_rtn2 = 1;
    case 1:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        if ((G.Padd1_trg & PAD_DOWN) != 0)
        {
            if (ti->Cur == 0)
            {
                ti->Cur++;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        if ((G.Padd1_trg & PAD_UP) != 0)
        {
            if (ti->Cur != 0)
            {
                ti->Cur--;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        if (ti->Cur == 0)
        {
            if (((G.Padd1_trg & PAD_LEFT) != 0) && ((G.Sound_mode & 1) != 0))
            {
                G.Sound_mode &= 0xFE;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
            if (((G.Padd1_trg & PAD_RIGHT) != 0) && ((G.Sound_mode & 1) == 0))
            {
                G.Sound_mode |= 1;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        Title_disp_flicker();
        if ((G.Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(0x4050000, (VECTOR*)0x0);
            ti->Sub_rtn2 = 3;
            G.Sound_mode = ti->Stereo_bak;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            Snd_sys_stereo(G.Sound_mode);
            if (ti->Cur == 0)
            {
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
            }
            else
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
            }
            ti->Sub_rtn2 = 3;
        }
        break;
    case 3:
        Sound_sel_flg = 1;
        ti->Disp_cnt = 0;
        ti->Disp_add = 2;
        ti->Moji_move_cnt--;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = 2;
            ti->Sub_rtn1 = 0;
            ti->Sub_rtn2 = 0;
        }
        break;
    }
    Moji_Sound((ULONG)ti->Cur);
    Moji_SelectMode(2, 2, 0x2F, Sound_sel_flg);
}

VOID Title_main_load(VOID)
{
    ULONG sys_flg;  // snapshot of G.System_flg taken after the load task returns
    ULONG new_flg;  // sys_flg with SYS_CARD_LOAD cleared

    Main.Scrl_type = 0;
    G.System_flg |= SYS_CARD_LOAD;
    Task_lexecute(1, 1);
    Task_sleep(1);
    sys_flg = G.System_flg;
    Main.Scrl_type = 1;
    if ((sys_flg & SYS_CARD_LOAD) != 0)
    {
        new_flg = sys_flg & ~SYS_CARD_LOAD;
        G.System_flg = new_flg;
        if ((sys_flg & SYS_TIMER) != 0)
        {
            Ti.Main_rtn = 3;
        }
        else if ((new_flg & SYS_EX_BATTLE) != 0)
        {
            Ti.Main_rtn = 5;
        }
        else
        {
            Title_bg_reload();
            Ti.Main_rtn = 1;
        }
    }
    else
    {
        G.System_flg = sys_flg & ~SYS_NEW_GAME;
        Ti.Sub_rtn0 = 3;
    }
}

VOID Title_main_option(VOID)
{
    ULONG* pFlg = &G.System_flg;  // cached for both the set and the clear below

    *pFlg |= SYS_CONFIG;
    Task_lexecute(1, 4);
    Task_sleep(1);
    Main.Scrl_type = 1;
    *pFlg &= ~SYS_CONFIG;
    Title_bg_reload();
    Ti.Main_rtn = 1;
}

// --- Title_spy (spy/tofu overlay) ---

VOID Title_main_information(VOID)
{
}

VOID Title_spy_init(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    Main.Vloop = 0;
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        Snd_sys_core_set(19, 0);
        // Tex_tim_buf, addressed by constant
        Cd_read(TOFULOGO_TIM, (ULONG*)0x8011A000, 0, (UCHAR*)"Toufu logo");
    }
    else
    {
        Snd_sys_core_set(18, 0);
        Cd_read(SPY_LOGO_TIM, (ULONG*)0x8011A000, 0, (UCHAR*)"Spy logo");
    }
    *(USHORT*)&G.Ctpage = 0x1C0B;  // sets Ctpage 11 and Cclut 28 in one halfword store
    Mapping_tim((ULONG*)0x8011A000);
    Main.Scrl_type = 1;
    Fade_set(0x203, 0, 7, 0);
    Fade_adjust(3, 0x7C00, 0, (RECT*)0x0);
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        // Bg_img_buf, addressed by constant
        Cd_read(TITLE_O2_TIM, (ULONG*)0x80198000, 0, (UCHAR*)"Title_o2");
    }
    else
    {
        Cd_read(TITLE_O_TIM, (ULONG*)0x80198000, 0, (UCHAR*)"Title_o");
    }
    Moji_set_work();
    ti->Disp_add = 2;
    ti->Bg_y = 0xF0;
    ti->Fade_val = 0;
    ti->Fade_add = 0;
    ti->Fade_val2 = 0;
    ti->Cur = 0;
    ti->Add = 0;
    ti->Kido = 0;
    ti->Disp_cnt = 0;
    ti->Sub_rtn0 = 0;
    ti->Sub_rtn1 = 0;
    ti->Sub_rtn2 = 0;
    ti->Sub_rtn3 = 0;
    ti->Moji_kido = 0;
    ti->Moji_kido2 = 0;
    ti->Tile_kido = 0;
    ti->Bg_cnt = -1;
    ti->Main_rtn++;
    Bg_set_mode(0, 0);
    Fade_off(0);
}

VOID Title_spy_main(VOID)
{
    (*(VOID (*)(VOID))Title_spy_tbl[Ti.Sub_rtn0])();
}

static VOID Spy_sub0(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    Fade_adjust(3, 0x7C00, 0, (RECT*)0x0);
    switch (ti->Sub_rtn1)
    {
    case 0:
        ti->Moji_kido += 2;
        Title_logo_disp(0, ti->Moji_kido, 1);
        if (ti->Moji_kido >= 0x80)
        {
            ti->Moji_kido = 0x80;
            ti->Sub_rtn1++;
        }
        break;
    case 1:
        ti->Moji_kido2++;
        Title_logo_disp(ti->Moji_kido2, 0x80, 1);
        if (ti->Moji_kido2 >= 0x80)
        {
            ti->Moji_kido2 = 0x80;
            ti->Add = -0x100;
            ti->Kido = 0x5A00;
            ti->Sub_rtn1++;
        }
        break;
    case 2:
        Title_logo_disp(0x80, 0x80, 1);
        ti->Kido += ti->Add;
        Fade_adjust(3, ti->Kido, 0, (RECT*)0x0);
        if (Fade_status(3) != 0)
        {
            Snd_se_stad(0x4060000, (VECTOR*)0x0);
            ti->Kido = -1;
            ti->Add = 0;
            ti->Sub_rtn0 = 1;
        }
        break;
    }
    if ((G.Padd1_trg & (PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT)) != 0)
    {
        Snd_se_stad(0x4060000, (VECTOR*)0x0);
        ti->Add = -0x1000;
        ti->Sub_rtn0++;
        if (ti->Kido == 0)
        {
            ti->Kido = 0x5A00;
        }
    }
}

static VOID Spy_sel(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    ti->Kido += ti->Add;
    Fade_adjust(3, ti->Kido, 0, (RECT*)0x0);
    if (Fade_status(3) != 0)
    {
        ti->Add = 0;
        ti->Kido = -1;
    }
    if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
    {
        if (Fade_status(3) != 0)
        {
            if (ti->Cur == 0)
            {
                ti->Main_rtn = 2;
                ti->Sub_rtn0 = 3;
                G.System_flg |= SYS_NEW_GAME;
                if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
                {
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 0xFF, 0);
                    Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                    Pad_vib_set1(0x14, 0x78, 0x1E);
                    Pad_vib_fade_set(0x10, 0x78, 0x32, 0x32);
                }
                else
                {
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 0xFF, 0);
                    Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                }
                Snd_se_stad(0x4000000, (VECTOR*)0x0);
                Fade_set(0x100, -0x800, 7, 1);
                while (Fade_status(0) == 0)
                {
                    Title_logo_disp(0x80, 0x80, 0);
                    Moji_spy_disp();
                    Task_sleep(1);
                }
                Fade_set(0x200, 0x80, 7, 1);
            }
            else
            {
                ti->Main_rtn = 1;
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                G.System_flg &= ~SYS_TIMER;
                G.System_flg &= ~SYS_TOFU_SURVIVOR;
                Fade_set(0x200, 0x1800, 7, 1);
            }
            Fade_adjust(0, 0x200, 0x101010, (RECT*)0x0);
            while (Fade_status(0) == 0)
            {
                Title_logo_disp(0x80, 0x80, 0);
                Moji_spy_disp();
                Task_sleep(1);
            }
            Fade_set(0x200, 0, 7, 1);
            Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);
            Task_sleep(1);
            if (ti->Cur != 0)
            {
                Snd_sys_core_set(17, 0);
            }
            Title_bg_reload();
            return;
        }
        ti->Add = -0x1000;
    }
    Title_disp_flicker();
    if (((G.Padd1_trg & PAD_UP) != 0) && (ti->Cur == 1))
    {
        Snd_se_stad(0x4040000, (VECTOR*)0x0);
        ti->Cur = 0;
    }
    if (((G.Padd1_trg & PAD_DOWN) != 0) && (ti->Cur == 0))
    {
        Snd_se_stad(0x4040000, (VECTOR*)0x0);
        ti->Cur = 1;
    }
    ti->Moji_kido += 16;
    if (ti->Moji_kido >= 0x80)
    {
        ti->Moji_kido = 0x80;
    }
    ti->Moji_kido2 += 16;
    if (ti->Moji_kido2 >= 0x80)
    {
        ti->Moji_kido2 = 0x80;
    }
    Title_logo_disp(ti->Moji_kido2, ti->Moji_kido, 1);
    Moji_spy_disp();
}

static VOID Title_information(VOID)
{
    ULONG fade_sts;  // Fade_status result, nonzero once the fade has finished
    LONG i;  // tile row index
    LONG j;  // tile column index
    LONG state;  // 0 fade-in wait, 1 input, 2 slide right, 3 slide left, 4 fade-out start, 5 fade-out wait, 6 movie
    LONG choice;  // 0 none or cancel, 1 play the information movie, 2 set SYS_TIMER
    LONG move_cnt;  // slide step counter 8..0 driving the quartic ease
    LONG ofs_x;  // x offset of the two information tiles, 0 to 0x94
    LONG side;  // selected side, 0 left and 1 right

    Task_suspend(0);
    Fade_set(0x200, 0x555, 7, 0);
    Fade_adjust(0, 0, 0, (RECT*)0x0);
    while (1)
    {
        fade_sts = Fade_status(0);
        if (fade_sts != 0)
        {
            break;
        }
        Task_sleep(1);
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            USHORT tpage;  // texture page for the semi-transparent tile draw mode
            SetTile(&Info_tile[i][j]);
            SetSemiTrans(&Info_tile[i][j], 1);
            tpage = GetTPage(1, 2, 0x200, 0);
            SetDrawMode(&Frame_d[i][j], 0, 0, (ULONG)tpage, (RECT*)0x0);
        }
    }
    // re-entered by goto below instead of looping; move_cnt is first assigned in state 1
Title_info_restart:
    {
        Fade_set(0x200, -0x554, 7, 0);
        Fade_adjust(0, 0, 0, (RECT*)0x0);
        side = 0;
        ofs_x = 0;
        state = 0;
        choice = 0;
        while (1)
        {
            switch (state)
            {
            case 0:
                fade_sts = Fade_status(0);
                if (fade_sts != 0)
                {
                    state = 1;
                }
                break;
            case 1:
                move_cnt = 8;
                if ((side == 0) && ((G.Padd1_trg & PAD_RIGHT) != 0))
                {
                    Snd_se_stad(0x4040000, (VECTOR*)0x0);
                    state = 2;
                }
                if ((side == 1) && ((G.Padd1_trg & PAD_LEFT) != 0))
                {
                    Snd_se_stad(0x4040000, (VECTOR*)0x0);
                    state = 3;
                }
                if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
                {
                    if (side == 0)
                    {
                        Snd_se_stad(0x4060000, (VECTOR*)0x0);
                        choice = 1;
                    }
                    else
                    {
                        Snd_se_stad(0x4060000, (VECTOR*)0x0);
                        choice = 2;
                    }
                    state = 4;
                }
                if ((G.Key_trg & KEY_CANCEL) != 0)
                {
                    Snd_se_stad(0x4050000, (VECTOR*)0x0);
                    Ti.Main_rtn = 1;
                    state = 4;
                }
                break;
            case 2:
                side = 1;
                ofs_x = 0x94 - (0x94 * move_cnt * move_cnt * move_cnt * move_cnt) / 0x1000;
                move_cnt--;
                if (move_cnt < 0)
                {
                    state = 0;
                }
                break;
            case 3:
                side = 0;
                ofs_x = (0x94 * move_cnt * move_cnt * move_cnt * move_cnt) / 0x1000;
                move_cnt--;
                if (move_cnt < 0)
                {
                    state = 0;
                }
                break;
            case 4:
                Fade_set(0x200, 0x555, 7, 0);
                Fade_adjust(0, 0, 0, (RECT*)0x0);
                state = 5;
                /* fall through */
            case 5:
                fade_sts = Fade_status(0);
                if (fade_sts != 0)
                {
                    Bg_set_mode(2, 0);
                    switch (choice)
                    {
                    case 1:
                        state = 6;
                        Init_movie_work(5);
                        break;
                    case 2:
                        G.System_flg |= SYS_TIMER;
                        /* fall through */
                    case 0:
                        Task_signal(0);
                        Task_exit();
                        break;
                    }
                }
                break;
            case 6:
                while ((G.System_flg & SYS_STR_MOVIE) != 0)
                {
                    Task_sleep(1);
                }
                Bg_set_mode(0, 0);
                Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);
                goto Title_info_restart;
            }
            Info_tile[G.Cbuf_id][0].w = ofs_x + 0x14;
            Info_tile[G.Cbuf_id][1].x0 = ofs_x + 0x98;
            Info_tile[G.Cbuf_id][1].w = 0xA8 - ofs_x;
            for (i = 0; i < 2; i++)
            {
                AddPrim(G.pOt1 + 1, &Info_tile[G.Cbuf_id][i]);
                AddPrim(G.pOt1 + 1, &Frame_d[G.Cbuf_id][i]);
            }
            Task_sleep(1);
        }
    }
}

VOID Init_tbl_load(VOID)
{
    register GLOBAL* pG = &G;  // local alias for global G state
    UCHAR (*Init_tbl)[0x798] = (UCHAR (*)[0x798])0x8018D270;  // save-data init table buffer

    G.pFree_work = (UCHAR*)0x8011A000;  // Tex_tim_buf
    Cd_read(INIT_TBL_DAT, (ULONG*)Init_tbl, 0, (UCHAR*)"Init tbl");
    memcpy16((ULONG*)&pG->SaveData, (ULONG*)Init_tbl[G.Dummy8[1]], 0x798);
}

VOID Moji_set_work(VOID)
{
    register ULONG i;  // Title_prim index
    register ULONG j;  // draw-buffer index
    USHORT tpage;  // texture page of the current Moji_work_tbl entry
    SPRT* p;  // sprite of the entry being initialised
    TITLE_PRIM* pp;  // Title_prim entry being initialised
    DR_MODE* dr;  // draw-mode packet of that entry

    for (j = 0; j < 2; j++)
    {
        for (i = 0; i < 0x3E; i++)
        {
            pp = &Title_prim[i];
            p = &pp->Spr[j];
            dr = &pp->Dr[j];
            *(UINT*)&p->r0 = 0x808080;  // r0, g0, b0 = 0x80, code = 0, in one store
            p->x0 = Moji_work_tbl[i].x;
            p->y0 = Moji_work_tbl[i].y;
            p->w  = Moji_work_tbl[i].w;
            p->h  = Moji_work_tbl[i].h;
            p->u0 = Moji_work_tbl[i].u;
            p->v0 = Moji_work_tbl[i].v;
            p->clut = (Moji_work_tbl[i].clut_y + 0x1E0) * 0x40;
            SetSprt(p);
            SetSemiTrans(p, (ULONG)Moji_work_tbl[i].flag);
            tpage = GetTPage(1, (ULONG)Moji_work_tbl[i].rate, (ULONG)Moji_work_tbl[i].clut_x << 6, 0);
            SetDrawMode(dr, 0, 0, (ULONG)tpage, (RECT*)0x0);
        }
    }
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        TITLE_PRIM* pt = Title_prim;  // local alias for the Title prim buffer base
        pt[34].Spr[0].x0 += 0x10;
        pt[34].Spr[0].y0 = pt[34].Spr[0].y0 + -4;
        pt[34].Spr[1].x0 += 0x10;
        pt[34].Spr[1].y0 = pt[34].Spr[1].y0 + -4;
    }
}

VOID Moji_SelectMode(ULONG Mode, ULONG No, ULONG Dis, ULONG Flg)
{
    ULONG row_idx;  // row index
    ULONG col_idx;  // column index
    ULONG move_pos;  // animation step 0-8 fed to the quartic ease
    UCHAR kido_save;  // copy of Moji_kido applied to the rows that are not moving
    CHAR disp_col;  // pulsing brightness, Disp_cnt + 0x80, of the selected entry
    SPRT* p;  // sprite being updated

    if (Flg != 0)
    {
        move_pos = Ti.Moji_move_cnt;
    }
    else
    {
        move_pos = 8 - Ti.Moji_move_cnt;
    }
    for (row_idx = 0; row_idx < 4; row_idx++)
    {
        for (col_idx = 0; col_idx < 2; col_idx++)
        {
            p = &Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id];
            p->y0 = Moji_work_tbl[row_idx * 2 + col_idx].y;
            p->b0 = 0x80;
            p->g0 = 0x80;
            p->r0 = 0x80;
            if (Ti.Moji_move_cnt != 0)
            {
                if (row_idx == No)
                {
                    if (Flg != 0)
                    {
                        p->y0 -= Dis * move_pos * move_pos * move_pos * move_pos >> 0xC;
                    }
                    else
                    {
                        p->y0 -= Dis - (Dis * move_pos * move_pos * move_pos * move_pos >> 0xC);
                    }
                }
                else
                {
                    kido_save = Ti.Moji_kido;
                    p->b0 = kido_save;
                    p->g0 = kido_save;
                    p->r0 = kido_save;
                }
            }
            // the column test and cell expression are kept even though both arms are equal here
            if (row_idx == Mode)
            {
                if (Ti.Moji_move_cnt == 8)
                {
                    if (col_idx == 0)
                    {
                        Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7F80;
                    }
                    else
                    {
                        Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7F80;
                    }
                }
                else
                {
                    if (col_idx == 0)
                    {
                        Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7F80;
                    }
                    else
                    {
                        Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7F80;
                    }
                    disp_col = Ti.Disp_cnt + 0x80;
                    p->b0 = disp_col;
                    p->g0 = disp_col;
                    p->r0 = disp_col;
                }
            }
            else
            {
                Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7F8C;
            }
            AddPrim(G.pOt1 + 1, p);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[row_idx * 2 + col_idx].Dr[G.Cbuf_id]);
        }
    }
}

static VOID Moji_mode_disp(LONG Mode)
{
    register ULONG i;  // row index
    register ULONG j;  // column index within the row
    register LONG k;  // row of the highlighted entry within the cell group, 0 to 2
    register SPRT* pSp;  // sprite of the cell being updated
    UCHAR kido;  // copy of Moji_kido2 applied to all three colour channels
    CHAR disp_col;  // highlight brightness, Moji_kido2 + Disp_cnt
    LONG cell;  // first Title_prim cell of the group plus the column
    LONG ofs;  // cell offset of the current row (row * 2)

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + 8;
            pSp = &Title_prim[i * 2 + cell].Spr[G.Cbuf_id];
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    // the column test and cell expression are kept even though both arms are equal here; row is only set for Mode 0 and 1
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case 0:
            if (Ti.Rookie_flg == 1)
            {
                Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7F8C;
                if (j == 0)
                {
                    Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                k = 1;
            }
            else
            {
                Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7F8C;
                if (j == 0)
                {
                    Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                k = 0;
            }
            Title_prim[j + 12].Spr[G.Cbuf_id].clut = 0x7F8C;
            break;
        case 1:
            Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7F8C;
            Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + 12].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + 12].Spr[G.Cbuf_id].clut = 0x7F8C;
            }
            k = 2;
            break;
        }
    }
    pSp = &Title_prim[k * 2 + 8].Spr[G.Cbuf_id];
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < 3; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + 8;  // Title_prim cell of the column within the group

            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Spr[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Dr[G.Cbuf_id]);
        }
    }
}

VOID Moji_Game_mode(register ULONG Mode)
{
    register ULONG i;  // row index
    register ULONG j;  // column index within the row
    register ULONG k;  // row of the highlighted entry within the cell group, 0 or 1
    register SPRT* pSp;  // sprite of the cell being updated
    UCHAR kido;  // copy of Moji_kido2 applied to all three colour channels
    CHAR disp_col;  // highlight brightness, Moji_kido2 + Disp_cnt
    LONG cell;  // first Title_prim cell of the group plus the column
    LONG ofs;  // cell offset of the current row (row * 2)

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + 14;
            pSp = &Title_prim[i * 2 + cell].Spr[G.Cbuf_id];
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    // the column test and cell expression are kept even though both arms are equal here; row is only set for Mode 0 and 1
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case 0:
            if (j == 0)
            {
                Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            k = 0;
            Title_prim[j + 16].Spr[G.Cbuf_id].clut = 0x7F8C;
            break;
        case 1:
            Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + 16].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            k = 1;
            break;
        }
    }
    pSp = &Title_prim[k * 2 + 14].Spr[G.Cbuf_id];
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < 2; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + 14;  // Title_prim cell of the column within the group

            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Spr[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Dr[G.Cbuf_id]);
        }
    }
}

VOID Moji_Sound(register ULONG Mode)
{
    register ULONG i;  // row index
    register ULONG j;  // column index within the row
    register ULONG k;  // row of the highlighted entry within the cell group, 0 to 2
    register SPRT* pSp;  // sprite of the cell being updated
    UCHAR kido;  // copy of Moji_kido2 applied to all three colour channels
    CHAR disp_col;  // highlight brightness, Moji_kido2 + Disp_cnt
    LONG cell;  // first Title_prim cell of the group plus the column
    LONG ofs;  // cell offset of the current row (row * 2)

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + 18;
            pSp = &Title_prim[i * 2 + cell].Spr[G.Cbuf_id];
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    // the column test and cell expression are kept even though both arms are equal here
    for (j = 0; j < 2; j++)
    {
        if (Mode == 0)
        {
            if ((G.Sound_mode & 1) != 0)
            {
                Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7F8C;
                if (j == 0)
                {
                    Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                k = 1;
            }
            else
            {
                if (j == 0)
                {
                    Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                k = 0;
                Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7F8C;
            }
            Title_prim[j + 22].Spr[G.Cbuf_id].clut = 0x7F8C;
        }
        else
        {
            Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7F8C;
            Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + 22].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + 22].Spr[G.Cbuf_id].clut = 0x7F8C;
            }
            k = 2;
        }
    }
    pSp = &Title_prim[k * 2 + 18].Spr[G.Cbuf_id];
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < 3; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + 18;  // Title_prim cell of the column within the group

            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Spr[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Dr[G.Cbuf_id]);
        }
    }
}

static VOID Moji_spy_disp(VOID)
{
    register ULONG i;  // row index
    register ULONG j;  // column index within the row
    register SPRT* pSp;  // sprite of the cell being updated
    CHAR disp_col;  // highlight brightness, Disp_cnt + 0x80

    // deliberately empty
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
        }
    }

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            pSp = &Title_prim[i * 2 + 25 + j].Spr[G.Cbuf_id];
            pSp->b0 = 0x80;
            pSp->g0 = 0x80;
            pSp->r0 = 0x80;
            // the column test and cell expression are kept even though both arms are equal here
            if (i == Ti.Cur)
            {
                if (j == 0)
                {
                    Title_prim[i * 2 + 25 + j].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[i * 2 + 25 + j].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                disp_col = Ti.Disp_cnt + 0x80;
                pSp->b0 = disp_col;
                pSp->g0 = disp_col;
                pSp->r0 = disp_col;
            }
            else
            {
                Title_prim[i * 2 + 25 + j].Spr[G.Cbuf_id].clut = 0x7F8C;
            }
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[i * 2 + 25 + j].Spr[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[i * 2 + 25 + j].Dr[G.Cbuf_id]);
        }
    }
}

static VOID Title_logo_disp(ULONG Kido_a, ULONG Kido_b, LONG Semi_trans)
{
    SPRT* pPrim;  // logo sprite being updated
    ULONG cnt;  // index of the logo sprite, Title_prim[30 + cnt]

    cnt = 0;
    do
    {
        pPrim = &Title_prim[cnt + 30].Spr[G.Cbuf_id];
        pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_a;
        SetSemiTrans(pPrim, Semi_trans);
        AddPrim(G.pOt1 + 2, pPrim);
        AddPrim(G.pOt1 + 2, (VOID*)&Title_prim[cnt + 30].Dr[G.Cbuf_id]);
        cnt++;
    } while (cnt < 4);
    pPrim = &Title_prim[34].Spr[G.Cbuf_id];
    pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_b;
    AddPrim(G.pOt1 + 2, pPrim);
    AddPrim(G.pOt1 + 2, (VOID*)&Title_prim[34].Dr[G.Cbuf_id]);
}

// --- static display helpers ---

VOID Moji_License(VOID)
{
    // ppOt/ppPrim: reloaded once per AddPrim call below
    ULONG** ppOt = &G.pOt1;
    TITLE_PRIM** ppPrim = &Ti.Prim;

    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[29].Spr[G.Cbuf_id]);
    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[29].Dr[G.Cbuf_id]);
    Moji_Sample();
}

VOID Moji_Sample(VOID)
{
    // ppOt/ppPrim: reloaded once per AddPrim call below
    ULONG** ppOt = &G.pOt1;
    TITLE_PRIM** ppPrim = &Ti.Prim;

    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[24].Spr[G.Cbuf_id]);
    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[24].Dr[G.Cbuf_id]);
}

static VOID Title_bg_disp(VOID)
{
    // moves the three Title_prim tiles 35-37 up by 0x2E pixels (y0 = Ti.Bg_y + 0x4C, Bg_y 0 to -0x2E) while
    // Ti.Bg_cnt counts down, then (Bg_cnt < 0 and Main.Fade[0].Kido < 1) steps the two fade levels
    // Ti.Fade_val / Ti.Fade_val2 and queues the sprite pairs 38/39 and 40/41 with those brightness values
    TITLE_PRIM* pPrim;  // base of the Title_prim array
    TITLE_PRIM* pP;  // Title_prim[38], the first fade sprite
    LONG tmp_i;  // copy of Ti.Bg_cnt used for the ease

    if (Ti.Tile_kido != 0)
    {
        Ti.Tile_kido = Ti.Tile_kido + -2;
    }
    if (-1 < Ti.Bg_cnt)
    {
        Ti.Bg_cnt--;
        tmp_i = Ti.Bg_cnt;
        Ti.Bg_y = (SHORT)((tmp_i * 0x2E * tmp_i) / 0x1E4) + -0x2E;
    }
    Title_prim[35].Spr[G.Cbuf_id].y0 = Ti.Bg_y + 0x4C;
    Title_prim[36].Spr[G.Cbuf_id].y0 = Ti.Bg_y + 0x4C;
    Title_prim[37].Spr[G.Cbuf_id].y0 = Ti.Bg_y + 0x4C;
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[35].Spr[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[35].Dr[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[36].Spr[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[36].Dr[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[37].Spr[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[37].Dr[G.Cbuf_id]);
    if ((Ti.Bg_cnt < 0) && (Main.Fade[0].Kido < 1))
    {
        if (Ti.Fade_val < 0x100)
        {
            Ti.Fade_val += (USHORT)Ti.Fade_add;
            if (Ti.Fade_val2 < 0x80)
            {
                Ti.Fade_val2 += (USHORT)Ti.Fade_add;
            }
            if (Ti.Fade_val == 0x100)
            {
                Ti.Fade_val = 0xFF;
                Ti.Fade_add = -4;
            }
        }
        if ((Ti.Fade_add < 0) && (Ti.Fade_val == 0x7F))
        {
            Ti.Fade_add = 0;
            Ti.Fade_val = 0x80;
            Ti.Fade_val2 = 0x80;
        }
    }
    pPrim = Title_prim;
    pP = &pPrim[38];
    if (Ti.Fade_val > 0)
    {
        pP->Spr[G.Cbuf_id].r0 = pP->Spr[G.Cbuf_id].g0 = pP->Spr[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val;
        pPrim[39].Spr[G.Cbuf_id].r0 = pPrim[39].Spr[G.Cbuf_id].g0 = pPrim[39].Spr[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val;
        AddPrim(G.pOt0 + 2, (VOID*)&Title_prim[38].Spr[G.Cbuf_id]);
        AddPrim(G.pOt0 + 2, (VOID*)&Title_prim[39].Spr[G.Cbuf_id]);
        AddPrim(G.pOt0 + 2, (VOID*)&Title_prim[38].Dr[G.Cbuf_id]);
    }
    if (Ti.Fade_val2 > 0)
    {
        pPrim[40].Spr[G.Cbuf_id].r0 = pPrim[40].Spr[G.Cbuf_id].g0 = pPrim[40].Spr[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val2;
        pPrim[41].Spr[G.Cbuf_id].r0 = pPrim[41].Spr[G.Cbuf_id].g0 = pPrim[41].Spr[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val2;
        AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[40].Spr[G.Cbuf_id]);
        AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[41].Spr[G.Cbuf_id]);
        AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[40].Dr[G.Cbuf_id]);
    }
}

static VOID Title_moji_tile(VOID)
{
    // sets the brightness of the two Moji_tile_tbl tiles of the current frame buffer (row 0's
    // [Cbuf_id] and row 1's [Cbuf_id]) and queues them, plus the DR_MODE packet of Ti.Moji0,
    // when Ti.Tile_kido is positive
    UCHAR bright;  // Ti.Tile_kido narrowed to a byte brightness
    ULONG cbuf_idx;  // index of the current frame buffer
    TILE* pTile0;  // row 0 tile of the current frame buffer
    TILE* pTile2;  // row 1 tile of the current frame buffer
    tagGLOBAL* pg;  // local alias for global G state

    pg = &G;
    cbuf_idx = (ULONG)pg->Cbuf_id;
    pTile0 = &Moji_tile_tbl[0][cbuf_idx];
    pTile2 = &Moji_tile_tbl[1][cbuf_idx];
    bright = (UCHAR)Ti.Tile_kido;
    pTile2->r0 = bright;
    pTile2->g0 = bright;
    pTile2->b0 = bright;
    pTile0->r0 = bright;
    pTile0->g0 = bright;
    pTile0->b0 = bright;
    if (0 < Ti.Tile_kido)
    {
        AddPrim(pg->pOt0 + 4, pTile0);
        AddPrim(pg->pOt0 + 4, pTile2);
        SetDrawMode((DR_MODE*)(&Ti.Moji0 + pg->Cbuf_id), 0, 0, 200, (RECT*)0x0);
        AddPrim(pg->pOt0 + 4, &Ti.Moji0 + pg->Cbuf_id);
    }
}

VOID Title_game_init(VOID)
{
    register tagGLOBAL* g;  // local alias for global G state

    Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
    Ex_demo_skip = 1;
    Main.Scrl_type = 0;
    Bg_set_mode(2, 0);
    Fade_off(0);
    g = &G;
    g->SaveData.Stereo = (g->SaveData.Stereo | G.Sound_mode) & 1;
    if ((LONG)G.Status_flg < 0)
    {
        G.Dummy8[1] = 2;
    }
    else
    {
        G.Dummy8[1] = 0;
    }
    if ((G.Status_flg & STAT_SCENARIO_B) != 0)
    {
        g->Dummy8[1]++;
    }
    if ((G.System_flg & SYS_TIMER) != 0)
    {
        g->Dummy8[1] = 4;
        G.Status_flg |= STAT_SPECIAL_RUN;
    }
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        g->Dummy8[1] = 5;
    }
    if ((G.System_flg & (SYS_EX_BATTLE | SYS_NEW_GAME)) == (SYS_EX_BATTLE | SYS_NEW_GAME))
    {
        Task_lexecute(1, 3);
    }
    Task_sleep(1);
    if ((G.System_flg & (SYS_EX_BATTLE | SYS_DEMO_MODE | SYS_TIMER)) == 0)
    {
        Task_lexecute(1, 5);
        Task_sleep(1);
    }
    if ((G.System_flg & SYS_NEW_GAME) != 0)
    {
        if ((G.System_flg & SYS_TIMER) != 0)
        {
            Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[4]], 0);
        }
        else if ((G.System_flg & SYS_EX_BATTLE) == 0)
        {
            Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[0]], 0);
        }
    }
    else
    {
        if ((G.System_flg & SYS_EX_BATTLE) != 0)
        {
            Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[5]], 0);
        }
        else if ((G.System_flg & SYS_DEMO_MODE) != 0)
        {
            Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[3]], 0);
        }
        else if ((ULONG)(g->SaveData.Save_area - 0xF) < 2)
        {
            if ((G.Status_flg & STAT_SCENARIO_B) == 0)
            {
                Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[0]], 0);
            }
            else
            {
                Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[1]], 0);
            }
        }
        else
        {
            Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[2]], 0);
        }
    }
    if ((G.System_flg & SYS_NEW_GAME) != 0)
    {
        if ((G.System_flg & SYS_EASY_MODE) != 0)
        {
            G.Status_flg |= STAT_EASY_MODE;
        }
        Init_tbl_load();
        if ((G.System_flg & SYS_TIMER) != 0)
        {
            g->SaveData.Stage_no = 2;
            g->SaveData.Room_no = 4;
            g->SaveData.Cut_no = 3;
            g->Player.Pos_x = -0x1CFF;
            g->Player.Pos_y = 0;
            g->Player.Pos_z = -0x5FAC;
            g->Player.Cdir_y = 0x800;
            g->Player.nFloor = 0;
            if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
            {
                g->Player.Id = 13;
                g->Player.Life = 400;
            }
            else
            {
                g->Player.Id = 12;
                g->Player.Life = 200;
            }
        }
        else if ((G.System_flg & SYS_EX_BATTLE) != 0)
        {
            g->SaveData.Player_life = (SHORT)*(Ex_battle_life + (ULONG)g->Player.Id);
            g->SaveData.Dummy[1] = (USHORT)g->ExData[1];
            g->SaveData.Sce_timer = Ti.Ex_cur + 1;
            Memcpy(g->SaveData.ExData3 + 8, g->ExData + 4, 0x3C);
            g->SaveData.Stage_no = 5;
            g->Font_type = 9;
            g->SaveData.Room_no = 0x12;
            g->SaveData.Cut_no = 1;
            g->Player.Pos_x = -0x450A;
            g->Player.Pos_z = -0x1EF3;
            g->Player.Cdir_y = -0x6AB;
            g->Player.Pos_y = 0;
            g->Player.nFloor = 0;
            g->Player.Life = 200;
            Sce_rnd_item_set();
        }
        else
        {
            if ((G.Status_flg & STAT_SCENARIO_B) == 0)
            {
                g->Player.Pos_x = 0x4972;
                g->Player.Pos_z = -0xC5C;
                g->SaveData.Stage_no = 0;
                g->SaveData.Room_no = 0;
                g->SaveData.Cut_no = 0;
                g->Player.Pos_y = 0;
                g->Player.Cdir_y = 0x800;
                g->Player.nFloor = 0;
            }
            else
            {
                g->SaveData.Room_no = 4;
                g->Player.Pos_x = -0x4600;
                g->Player.Pos_z = -0x54DA;
                g->SaveData.Stage_no = 0;
                g->SaveData.Cut_no = 0;
                g->Player.Pos_y = 0;
                g->Player.Cdir_y = 400;
                g->Player.nFloor = 0;
            }
            g->SaveData.Dummy[0] = 200;
            g->SaveData.Dummy1[1] = 0;
            g->Player.Id = 0;
            if ((LONG)G.Status_flg < 0)
            {
                g->Player.Id = 1;
            }
            g->SaveData.Pl_life = 200;
            g->Player.Life = 200;
        }
        g->Player.Poison_timer = 0;
        g->Player.Poison_down = 0;
        g->Player.Old_x = g->Player.Sca_old_x = (SHORT)g->Player.Pos_x;
        g->Player.Old_z = g->Player.Sca_old_x = (SHORT)g->Player.Pos_z;
        g->Player.Ground = (SHORT)g->Player.Pos_y;
        g->SaveData.Key_idx = Main.Key_idx;
        Status_init();
    }
    else
    {
        if ((G.System_flg & SYS_DEMO_MODE) != 0)
        {
            G.System_flg &= ~SYS_EASY_MODE;
            g->SaveData.Max_item_num = 8;
            G.Status_flg &= ~STAT_EASY_MODE;
            g->SaveData.Stage_no = (SHORT)demo_tbl0.Stage_no;
            g->SaveData.Room_no = (SHORT)demo_tbl0.Room_no;
            g->SaveData.Cut_no = (SHORT)demo_tbl0.Cut_no;
            g->SaveData.Equip_id = demo_tbl0.Equip_id;
            St.Equip_item_id = g->SaveData.Equip_id;
            g->SaveData.Equip_no = demo_tbl0.Equip_no;
            St.Equip_item_no = g->SaveData.Equip_no;
            g->Player.Id = demo_tbl0.Player_id;
            g->Player.Pos_x = (LONG)demo_tbl0.Pos_x;
            g->Player.Pos_y = (LONG)demo_tbl0.Pos_y;
            g->Player.Pos_z = (LONG)demo_tbl0.Pos_z;
            g->Player.Cdir_y = demo_tbl0.Cdir_y;
            // floor number: signed height divided by -0x708 (1800)
            g->Player.nFloor = demo_tbl0.Pos_y / -0x708;
            Memcpy(g->SaveData.Item_work, demo_tbl0.Item_wk, 0x2C);
            g->SaveData.Pl_life = 200;
            g->Player.Life = g->SaveData.Pl_life;
            Main.Padoff_stop_flg[1][1] = 0;
            Key_idx_last_2 = g->SaveData.Key_idx;
            g->SaveData.Key_idx = demo_tbl0.Key_idx;
        }
        else
        {
            g->Player.Id = g->SaveData.Pl_id;
            g->Player.Pos_x = (LONG)g->SaveData.Pl_pos_x;
            g->Player.Pos_y = (LONG)g->SaveData.Pl_pos_y;
            g->Player.Pos_z = (LONG)g->SaveData.Pl_pos_z;
            g->Player.Cdir_y = g->SaveData.Dummy0;
            g->Player.Life = g->SaveData.Pl_life;
            // floor number: signed height divided by -0x708 (1800)
            g->Player.nFloor = g->SaveData.Pl_pos_y / -0x708;
            if ((G.System_flg & SYS_EX_BATTLE) != 0)
            {
                g->Font_type = 9;
            }
        }
        g->SaveData.Room_no_old = 0xFF;
    }
    Status_init_m();
    if ((g->Sound_mode & 0x20) != 0)
    {
        g->SaveData.Weapon_mugen |= 0xFFFFDF00;
    }
    else
    {
        g->SaveData.Weapon_mugen &= 0x2001;
    }
    // a Dummy8[1] value outside 0..5, or an Ex battle life class outside 0..3, simply skips the
    // call and falls through to Snd_sys_init_sub2() below; there is no default case either place
    switch (g->Dummy8[1])
    {
    case 0:
    case 1:
        Snd_sys_core_set(0, 4);
        break;
    case 2:
    case 3:
        Snd_sys_core_set(1, 4);
        break;
    case 4:
        if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
        {
            Snd_sys_core_set(13, 4);
        }
        else
        {
            Snd_sys_core_set(12, 4);
        }
        break;
    case 5:
        switch (Ex_battle_life[g->Player.Id])
        {
        case 0:
            Snd_sys_core_set(0, 4);
            break;
        case 1:
            Snd_sys_core_set(1, 4);
            break;
        case 2:
            Snd_sys_core_set(14, 4);
            break;
        case 3:
            Snd_sys_core_set(11, 4);
            break;
        }
        break;
    }
    Snd_sys_init_sub2();
    Esp_init_C();
    Em_move_tbl_set();
    Set_stage();
    g->pEnemy[0] = (ENEMY_WORK*)&g->Player;
    g->Player.Be_flg = 1;
    g->pFree_work = g->pFree_work_head;
    SetSpadStack();
    Player_set((ENEMY_WORK*)&g->Player);
    ResetSpadStack();
    Spl_set();
    Kage_work_init();
    Kage_work9_init();
    Sce_test_init();
    Set_room();
    while ((Moji.Mess_flg & 0x80) != 0)
    {
        Task_sleep(1);
    }
    G.System_flg |= SYS_IN_GAME;
    g->Game_time_offset = VSync(-1);
    Main.Vloop = 2;
    Bg_set_mode(0, 0);
    Main.Bg_chg_flg = 1;
    Cut_change((LONG)g->SaveData.Cut_no);
    Cut_check(1);
    Ex_demo_skip = 0;
}

static VOID Title_disp_flicker(VOID)
{
    Ti.Disp_cnt += Ti.Disp_add;
    if ((Ti.Disp_cnt == 0) || (0x30 < Ti.Disp_cnt))
    {
        Ti.Disp_add *= -1;
    }
}
