/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\msg\msg_tables.c
 */

/*
    The message tables outside the rooms: file offsets of the arrays of the message headers (MSG_*.H in
    Bio2\def, Bio2\def\en-us and Bio2\def\ja-jp) on the two USA and the two Japanese discs. Their
    neighbours are addressed absolutely, so none of them can grow. The ASCII and Shift-JIS strings
    (MSG_SEL, MSG_SAVE, MSG_R200, MSG_R613) are not message code and are not listed; neither are the
    sprite index strings (SPR_CNF, SPR_RSLT) and the movie subtitles of the Japanese discs, which are
    pictures (CAPTION_TBL.H holds their timing).
*/

#include "msg_core.h"

#define US  MSG_REGION_US
#define JA  MSG_REGION_JP
#define EN  MSG_LANG_ENGLISH
#define JP  MSG_LANG_JAPANESE
#define PR  MSG_LANG_PAIRS
#define M   MSG_TERM_MESSAGE
#define NM  MSG_TERM_NAME

const MsgSource msg_sources[] = {
    /* name        file       region  data Leon, Claire    size  offsets Leon, Claire  n   lang term fixed pointer base */
    {"door_msg",   NULL,           US, {0x8AC2C, 0x8ABE8}, 60,   {0x8AC68, 0x8AC24}, 4,   EN, M,  0, 0},
    {"namelist",   NULL,           US, {0x8E73C, 0x8E6F8}, 1276, {0x8EC38, 0x8EBF4}, 140, JP, NM, 0, 0},
    {"namelist_u", NULL,           US, {0x8ED50, 0x8ED0C}, 1628, {0x8F3AC, 0x8F368}, 140, EN, NM, 0, 0},
    {"mess_tbl",   NULL,           US, {0x8F4C4, 0x8F480}, 728,  {0x8F79C, 0x8F758}, 24,  JP, M,  0, 0},
    {"mess_u",     NULL,           US, {0x8F7CC, 0x8F788}, 924,  {0x8FB68, 0x8FB24}, 24,  EN, M,  0, 0},
    {"mess_sub",   NULL,           US, {0x8FB98, 0x8FB54}, 4828, {0x90E74, 0x90E30}, 116, JP, M,  0, 0},
    {"mess_sub_u", NULL,           US, {0x90F5C, 0x90F18}, 5920, {0x9267C, 0x92638}, 116, EN, M,  0, 0},
    {"branch",     NULL,           US, {0x92764, 0x92720}, 220,  {0x92840, 0x927FC}, 42,  PR, M,  0, 0},
    {"door_ex",    NULL,           US, {0x92BC0, 0x92B7C}, 100,  {0x92C24, 0x92BE0}, 4,   EN, M,  1, 0},
    {"pc_mes",     NULL,           US, {0x945C8, 0x94584}, 160,  {0x94668, 0x94624}, 10,  JP, M,  0, 0},
    {"card_mes",   "MEM_CARD.BIN", US, {0x04404, 0x04408}, 1092, {0x04848, 0x0484C}, 76,  EN, M,  0, 0},
    {"ending",     "ENDING.BIN",   US, {0x03CC0, 0x03CC0}, 335,  {0x03E10, 0x03E10}, 17,  EN, M,  0, 0x8011A000u},
    {"stage6",     "STAGE6.BIN",   US, {0x011E0, 0x011E0}, 368,  {0x01350, 0x01350}, 18,  EN, M,  0, 0x8011A000u},
    {"opening",    "TITLE.BIN",    US, {0x06794, 0x067AC}, 732,  {0x06A70, 0x06A88}, 6,   EN, M,  0, 0},
    {"door_msg",   NULL,           JA, {0x8AE5C, 0x8AF04}, 40,   {0x8AE84, 0x8AF2C}, 2,   JP, M,  0, 0},
    {"namelist",   NULL,           JA, {0x8E954, 0x8E9FC}, 1276, {0x8EE50, 0x8EEF8}, 140, JP, NM, 0, 0},
    {"namelist_u", NULL,           JA, {0x8EF68, 0x8F010}, 1628, {0x8F5C4, 0x8F66C}, 140, EN, NM, 0, 0},
    {"mess_tbl",   NULL,           JA, {0x8F6DC, 0x8F784}, 728,  {0x8F9B4, 0x8FA5C}, 24,  JP, M,  0, 0},
    {"mess_u",     NULL,           JA, {0x8F9E4, 0x8FA8C}, 924,  {0x8FD80, 0x8FE28}, 24,  EN, M,  0, 0},
    {"mess_sub",   NULL,           JA, {0x8FDB0, 0x8FE58}, 4828, {0x9108C, 0x91134}, 116, JP, M,  0, 0},
    {"mess_sub_u", NULL,           JA, {0x91174, 0x9121C}, 5884, {0x92870, 0x92918}, 117, EN, M,  0, 0},
    {"branch",     NULL,           JA, {0x9295C, 0x92A04}, 220,  {0x92A38, 0x92AE0}, 42,  PR, M,  0, 0},
    {"door_ex",    NULL,           JA, {0x936A4, 0x9374C}, 100,  {0x93708, 0x937B0}, 4,   EN, M,  1, 0},
    {"pc_mes",     NULL,           JA, {0x950AC, 0x95154}, 160,  {0x9514C, 0x951F4}, 10,  JP, M,  0, 0},
    {"card_mes",   "MEM_CARD.BIN", JA, {0x040B0, 0x040B4}, 928,  {0x04450, 0x04454}, 74,  JP, M,  0, 0},
    {"ending",     "ENDING.BIN",   JA, {0x03C58, 0x03C58}, 335,  {0x03DA8, 0x03DA8}, 17,  EN, M,  0, 0x8011A000u},
    {"stage6",     "STAGE6.BIN",   JA, {0x011C8, 0x011C8}, 368,  {0x01338, 0x01338}, 18,  EN, M,  0, 0x8011A000u},
    {"opening",    "TITLE.BIN",    JA, {0x06948, 0x06960}, 732,  {0x06C24, 0x06C3C}, 6,   EN, M,  0, 0}
};

const int msg_nsources = (int)(sizeof(msg_sources) / sizeof(msg_sources[0]));
