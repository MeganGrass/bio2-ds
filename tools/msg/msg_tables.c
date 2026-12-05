/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  tools\msg\msg_tables.c
 */

/*
    The message tables outside the rooms: file offsets of the arrays of the Bio2\def\MSG_*.H headers on
    the two discs. Their neighbours are addressed absolutely, so none of them can grow. The ASCII and
    Shift-JIS strings (MSG_SEL, MSG_SAVE, MSG_R200, MSG_R613) are not message code and are not listed.
*/

#include "msg_core.h"

#define EN  MSG_LANG_ENGLISH
#define JP  MSG_LANG_JAPANESE
#define M   MSG_TERM_MESSAGE
#define NM  MSG_TERM_NAME

const MsgSource msg_sources[] = {
    /* name        file            data Leon, Claire   size    offsets Leon, Claire  n   lang          term fixed pointer base */
    {"door_msg",   NULL,           {0x8AC2C, 0x8ABE8}, 60,     {0x8AC68, 0x8AC24},   4,  EN,             M,  0, 0},
    {"namelist",   NULL,           {0x8E73C, 0x8E6F8}, 1276,   {0x8EC38, 0x8EBF4},   140, JP,            NM, 0, 0},
    {"namelist_u", NULL,           {0x8ED50, 0x8ED0C}, 1628,   {0x8F3AC, 0x8F368},   140, EN,            NM, 0, 0},
    {"mess_tbl",   NULL,           {0x8F4C4, 0x8F480}, 728,    {0x8F79C, 0x8F758},   24, JP,             M,  0, 0},
    {"mess_u",     NULL,           {0x8F7CC, 0x8F788}, 924,    {0x8FB68, 0x8FB24},   24, EN,             M,  0, 0},
    {"mess_sub",   NULL,           {0x8FB98, 0x8FB54}, 4828,   {0x90E74, 0x90E30},   116, JP,            M,  0, 0},
    {"mess_sub_u", NULL,           {0x90F5C, 0x90F18}, 5920,   {0x9267C, 0x92638},   116, EN,            M,  0, 0},
    {"branch",     NULL,           {0x92764, 0x92720}, 220,    {0x92840, 0x927FC},   42, MSG_LANG_PAIRS, M,  0, 0},
    {"door_ex",    NULL,           {0x92BC0, 0x92B7C}, 100,    {0x92C24, 0x92BE0},   4,  EN,             M,  1, 0},
    {"pc_mes",     NULL,           {0x945C8, 0x94584}, 160,    {0x94668, 0x94624},   10, JP,             M,  0, 0},
    {"card_mes",   "MEM_CARD.BIN", {0x4404, 0x4408},   1092,   {0x4848, 0x484C},     76, EN,             M,  0, 0},
    {"ending",     "ENDING.BIN",   {0x3CC0, 0x3CC0},   335,    {0x3E10, 0x3E10},     17, EN,             M,  0, 0x8011A000u},
    {"stage6",     "STAGE6.BIN",   {0x11E0, 0x11E0},   368,    {0x1350, 0x1350},     18, EN,             M,  0, 0x8011A000u},
    {"opening",    "TITLE.BIN",    {0x6794, 0x67AC},   732,    {0x6A70, 0x6A88},     6,  EN,             M,  0, 0}
};

const int msg_nsources = (int)(sizeof(msg_sources) / sizeof(msg_sources[0]));
