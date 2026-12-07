/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *  SLES-00975 (Leon), SLES-10975 (Claire)
 *  SLES-00974 (Leon), SLES-10974 (Claire)
 *  SLES-00973 (Leon), SLES-10973 (Claire)
 *
 *  tools\msg\msg_text.c
 */

/*
    The codec between message bytes and tagged text (msg_text.h) and the check of an edited message.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "msg_text.h"

/* second-page codes whose glyph differs between the stage fonts, with the stages (bit 0 is stage 1) that
   have the glyph the character table names; found by comparing the cells of the seven ST*_FONT.TIM */
static const struct
{
    unsigned short code;
    unsigned char stages;
} g_stage_glyph[] = {
    {0xEFE1, 0x01}, {0xF002, 0x40}, {0xF007, 0x02}, {0xF016, 0x40}, {0xF036, 0x07}, {0xF037, 0x07},
    {0xF038, 0x07}, {0xF039, 0x07}, {0xF03A, 0x07}, {0xF040, 0x77}, {0xF041, 0x02}, {0xF042, 0x17},
    {0xF043, 0x03}, {0xF044, 0x03}, {0xF045, 0x2E}, {0xF046, 0x4F}, {0xF047, 0x33}
};

int msg_code_in_stage(int code, int stage)
{
    size_t i;
    if (stage < 1 || stage > 7)
    {
        return 1;
    }
    for (i = 0; i < sizeof(g_stage_glyph) / sizeof(g_stage_glyph[0]); i++)
    {
        if (g_stage_glyph[i].code == code)
        {
            return (g_stage_glyph[i].stages >> (stage - 1)) & 1;
        }
    }
    return 1;
}

/* the character table of the glyph sheet a language is drawn with, and its length */
static const MsgChar* chars_of(int lang, int* n)
{
    *n = lang == MSG_LANG_ITALIAN ? msg_nchars_it : msg_nchars;
    return lang == MSG_LANG_ITALIAN ? msg_chars_it : msg_chars;
}

/* the character a code reads as, or NULL */
static const char* char_of(int code, int stage, int lang)
{
    const MsgChar* tab;
    int n;
    int i;
    if (!msg_code_in_stage(code, stage))
    {
        return NULL;
    }
    /* one glyph serves as the long vowel mark and the hyphen */
    if (code == 0x3B && lang == MSG_LANG_ENGLISH)
    {
        return "-";
    }
    tab = chars_of(lang, &n);
    for (i = 0; i < n; i++)
    {
        if (tab[i].code == code)
        {
            return tab[i].text;
        }
    }
    return NULL;
}

void msg_decode(const unsigned char* p, int n, int stage, int lang, int breaks, MsgBuf* out)
{
    int i = 0;
    char tag[32];
    while (i < n)
    {
        int c = p[i];
        int len = msg_code_len(p + i, n - i);
        int a = len > 1 ? p[i + 1] : 0;
        int brk = 0;
        const char* s = NULL;
        tag[0] = 0;
        if (c < 0xEE || (len == 2 && c <= 0xF0))
        {
            int code = len == 2 ? c << 8 | a : c;
            s = char_of(code, stage, lang);
            if (!s)
            {
                snprintf(tag, sizeof(tag), "{g:%04X}", code);
            }
        }
        else if (len == 1 && (c == 0xF5 || c == 0xF6 || c == 0xF7))
        {
            snprintf(tag, sizeof(tag), "{F%d}", c - 0xF0);
        }
        else if (len == 1 && c == 0xFC)
        {
            s = "{nl}";
            brk = 1;
        }
        else if (len == 2)
        {
            switch (c)
            {
            case 0xF8:
                if (a)
                {
                    snprintf(tag, sizeof(tag), "{item 0x%02x}", a);
                }
                else
                {
                    s = "{item}";
                }
                break;
            case 0xF9:
                snprintf(tag, sizeof(tag), "{rgb_%d}", a);
                break;
            case 0xFA:
                snprintf(tag, sizeof(tag), "{spd_%d}", a);
                break;
            case 0xFB:
                snprintf(tag, sizeof(tag), "{brn_0x%02x}", a);
                break;
            case 0xFD:
                brk = 1;
                if (a)
                {
                    snprintf(tag, sizeof(tag), "{page_%d}", a);
                }
                else
                {
                    s = "{page}";
                }
                break;
            case 0xFE:
                if (a)
                {
                    snprintf(tag, sizeof(tag), "{end_%d}", a);
                }
                else
                {
                    s = "{end}";
                }
                break;
            }
        }
        if (!s && !tag[0])
        {
            /* F1-F4, FF, or a code whose argument is missing */
            snprintf(tag, sizeof(tag), "{byte 0x%02x}", c);
            len = 1;
        }
        msg_buf_str(out, s ? s : tag);
        i += len;
        if (breaks && brk && i < n)
        {
            msg_buf_str(out, "\n");
        }
    }
}

static int number(const char* s, int max, int* v)
{
    char* end;
    long x;
    if (!isdigit((unsigned char)*s))
    {
        return 0;
    }
    x = strtol(s, &end, s[0] == '0' && (s[1] == 'x' || s[1] == 'X') ? 16 : 10);
    if (*end || x < 0 || x > max)
    {
        return 0;
    }
    *v = (int)x;
    return 1;
}

static void put2(MsgBuf* out, int c, int a)
{
    msg_buf_byte(out, c);
    msg_buf_byte(out, a);
}

/* the bytes of the tag whose name and arguments are s */
static int encode_tag(const char* s, MsgBuf* out)
{
    static const struct
    {
        const char* name;
        unsigned char code;
    } arg[] = {{"item ", 0xF8}, {"rgb_", 0xF9}, {"clr_", 0xF9}, {"spd_", 0xFA}, {"page_", 0xFD}, {"end_", 0xFE},
               {"speed ", 0xFA}, {"brn_", 0xFB}, {"color ", 0xF9}, {"branch ", 0xFB},
               {"page after ", 0xFD}, {"page ", 0xFD}, {"end after ", 0xFE}, {"end ", 0xFE}};
    size_t i;
    int v;
    if (!strcmp(s, "nl"))
    {
        msg_buf_byte(out, 0xFC);
    }
    else if (!strcmp(s, "page"))
    {
        put2(out, 0xFD, 0);
    }
    else if (!strcmp(s, "end"))
    {
        put2(out, 0xFE, 0);
    }
    else if (!strcmp(s, "item"))
    {
        put2(out, 0xF8, 0);
    }
    else if (!strcmp(s, "F5") || !strcmp(s, "F6") || !strcmp(s, "F7"))
    {
        msg_buf_byte(out, 0xF0 + s[1] - '0');
    }
    else if (!strncmp(s, "g:", 2))
    {
        char* end;
        long code = strtol(s + 2, &end, 16);
        if (*end || end == s + 2 || code < 0 || (code > 0xED && (code < 0xEE00 || code > 0xF0FF)))
        {
            return 0;
        }
        if (code > 0xFF)
        {
            put2(out, (int)(code >> 8), (int)(code & 0xFF));
        }
        else
        {
            msg_buf_byte(out, (int)code);
        }
    }
    else if (!strncmp(s, "byte ", 5))
    {
        if (!number(s + 5, 255, &v))
        {
            return 0;
        }
        msg_buf_byte(out, v);
    }
    else
    {
        for (i = 0; i < sizeof(arg) / sizeof(arg[0]); i++)
        {
            size_t l = strlen(arg[i].name);
            if (!strncmp(s, arg[i].name, l) && number(s + l, 255, &v))
            {
                put2(out, arg[i].code, v);
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

/* the longest character of the table that text starts with, or NULL */
static const MsgChar* glyph_at(const char* text, int len, int lang, int* used)
{
    const MsgChar* tab;
    const MsgChar* best = NULL;
    int n;
    int k;
    tab = chars_of(lang, &n);
    *used = 0;
    for (k = 0; k < n; k++)
    {
        int l = (int)strlen(tab[k].text);
        if (l > *used && l <= len && !memcmp(text, tab[k].text, (size_t)l))
        {
            best = &tab[k];
            *used = l;
        }
    }
    return best;
}

int msg_encode(const char* text, int len, int stage, int lang, MsgBuf* out, int* errpos, char* err)
{
    int i = 0;
    int bl;
    while (i < len)
    {
        if (errpos)
        {
            *errpos = i;
        }
        if (text[i] == '\r' || text[i] == '\n')
        {
            i++;
        }
        else if (text[i] == '{' && !glyph_at(text + i, len - i, lang, &bl))
        {
            char tag[32];
            int j = i + 1;
            while (j < len && text[j] != '}' && text[j] != '\n')
            {
                j++;
            }
            if (j >= len || text[j] != '}' || j - i - 1 >= (int)sizeof(tag))
            {
                snprintf(err, MSG_ERR, "unterminated tag");
                return 0;
            }
            memcpy(tag, text + i + 1, (size_t)(j - i - 1));
            tag[j - i - 1] = 0;
            if (!encode_tag(tag, out))
            {
                snprintf(err, MSG_ERR, "unknown tag {%s}", tag);
                return 0;
            }
            i = j + 1;
        }
        else
        {
            const MsgChar* g = glyph_at(text + i, len - i, lang, &bl);
            if (!g)
            {
                int l = 1;
                while (i + l < len && (text[i + l] & 0xC0) == 0x80)
                {
                    l++;
                }
                snprintf(err, MSG_ERR, "no glyph code for '%.*s'", l, text + i);
                return 0;
            }
            if (!msg_code_in_stage(g->code, stage))
            {
                snprintf(err, MSG_ERR, "the stage %d font has another glyph where '%s' is in other stages", stage,
                         g->text);
                return 0;
            }
            if (g->code > 0xFF)
            {
                put2(out, g->code >> 8, g->code & 0xFF);
            }
            else
            {
                msg_buf_byte(out, g->code);
            }
            i += bl;
        }
    }
    return 1;
}

int msg_draw_kind(const MsgTable* t)
{
    static const char* const print[] = {"door_msg", "card_mes", "branch", "door_ex"};
    size_t i;
    if (t->term == MSG_TERM_NAME)
    {
        return MSG_DRAW_NAME;
    }
    if (!t->src)
    {
        return MSG_DRAW_SET;
    }
    /* only the Japanese, Italian, German, French and Spanish builds draw the pc_mes strings (PC_EVENT.C, Mess_print) */
    if ((t->src->region == MSG_REGION_JP || MSG_REGION_FOREIGN(t->src->region)) && !strcmp(t->src->name, "pc_mes"))
    {
        return MSG_DRAW_PRINT;
    }
    if (!strcmp(t->src->name, "ending") || !strcmp(t->src->name, "stage6"))
    {
        return MSG_DRAW_TYPED;
    }
    for (i = 0; i < sizeof(print) / sizeof(print[0]); i++)
    {
        if (!strcmp(t->src->name, print[i]))
        {
            return MSG_DRAW_PRINT;
        }
    }
    return MSG_DRAW_SET;
}

/* whether the renderer of draw has a case for the control code c (0xF1 and up) */
static int has_case(int c, int draw)
{
    switch (c)
    {
    case 0xF5:
        return draw != MSG_DRAW_NAME;
    case 0xF6:
        return draw == MSG_DRAW_PRINT || draw == MSG_DRAW_TYPED;
    case 0xF7:
        return draw == MSG_DRAW_NAME;
    case 0xFE:
        return draw != MSG_DRAW_NAME;
    case 0xF8:
    case 0xF9:
    case 0xFA:
    case 0xFB:
    case 0xFC:
    case 0xFD:
        return draw == MSG_DRAW_SET;
    }
    return 0;
}

/*
    The 0xFA that closes the {spd_0} at p[i], found as Mess_disp finds it: it steps over the argument
    of 0xEE..0xF0, 0xF8 and 0xF9 only, and does not stop at the end of the message. -1 when the message
    holds none with an argument.
*/
static int speed_close(const unsigned char* p, int n, int i)
{
    int j;
    for (j = i + 2; j < n && p[j] != 0xFA; j++)
    {
        if ((p[j] >= 0xEE && p[j] <= 0xF0) || p[j] == 0xF8 || p[j] == 0xF9)
        {
            j++;
        }
    }
    return j + 1 < n ? j : -1;
}

int msg_validate(const unsigned char* p, int n, int draw, int open_end, char* err)
{
    int found;
    int body = msg_body_len(p, n, draw == MSG_DRAW_NAME ? MSG_TERM_NAME : MSG_TERM_MESSAGE, &found);
    int closing = -1;
    int i;
    if (!found && !open_end)
    {
        snprintf(err, MSG_ERR, "the message has no terminator (%s)", draw == MSG_DRAW_NAME ? "{F7}" : "{end} or {brn_0xnn}");
        return 0;
    }
    if (found && body != n)
    {
        snprintf(err, MSG_ERR, "there is text after the terminator");
        return 0;
    }
    for (i = 0; i < n; i += msg_code_len(p + i, n - i))
    {
        int c = p[i];
        int len = msg_code_len(p + i, n - i);
        if (len == 1 && c >= 0xEE && c != 0xF5 && c != 0xF6 && c != 0xF7 && c != 0xFC && !(c >= 0xF1 && c <= 0xF4)
            && c != 0xFF)
        {
            snprintf(err, MSG_ERR, "code 0x%02X at byte %d has no argument", c, i);
            return 0;
        }
        if (c > 0xF0 && !has_case(c, draw))
        {
            snprintf(err, MSG_ERR, "code 0x%02X at byte %d: the game's renderer of this table has no case for it", c, i);
            return 0;
        }
        if (c == 0xFB && (p[i + 1] & 15) >= MSG_BRANCHES)
        {
            snprintf(err, MSG_ERR, "{brn_0x%02x}: there are %d option sets, 0 to %d", p[i + 1], MSG_BRANCHES,
                     MSG_BRANCHES - 1);
            return 0;
        }
        if (c == 0xF8 && p[i + 1] >= MSG_ITEMS)
        {
            snprintf(err, MSG_ERR, "{item 0x%02x}: the highest item number is 0x%02x", p[i + 1], MSG_ITEMS - 1);
            return 0;
        }
        if (c == 0xFA && i == closing)
        {
            closing = -1;
        }
        else if (c == 0xFA && !p[i + 1] && closing < 0)
        {
            closing = speed_close(p, n, i);
            if (closing < 0)
            {
                snprintf(err, MSG_ERR, "{spd_0} needs a later {spd_n}: the game reads on past the message for it");
                return 0;
            }
        }
    }
    if (draw == MSG_DRAW_TYPED)
    {
        for (i = 0; i < n && p[i] != 0xFE; i++)
        {
        }
        if (i > MSG_LINE_MAX)
        {
            snprintf(err, MSG_ERR, "the line is %d bytes; the game types it through a buffer that holds %d", i, MSG_LINE_MAX);
            return 0;
        }
    }
    return 1;
}

/* index of the first 0xFE byte, n when there is none: what the game's copy and typing loops look for */
static int end_at(const unsigned char* p, int n)
{
    int i;
    for (i = 0; i < n && p[i] != 0xFE; i++)
    {
    }
    return i;
}

/*
    MEM_CARD.C: Memcpy of 14 (Japanese build: 8), 15, 4 and 24 bytes into the file list row, and the
    digits written into it. The Italian, German, French and Spanish builds copy the 14 bytes of a name and the 4 of the save count,
    and the other strings as far as their width goes, so only those two are limited.
*/
static int check_card(int region, int e, const unsigned char* p, int n, char* err)
{
    /* entries 37..40: Mc_slot_ofs; the Japanese build always adds to byte 3 */
    static const unsigned char digits[2][4] = {{4, 6, 3, 5}, {3, 3, 3, 3}};
    const unsigned char* digit = digits[region == MSG_REGION_JP];
    int name = region == MSG_REGION_JP ? 8 : 14;
    int italian = region == MSG_REGION_IT || region == MSG_REGION_DE || region == MSG_REGION_FR || region == MSG_REGION_ES;
    int copy = e >= 31 && e <= 41 ? name : italian ? 0 : e == 17 ? 15 : e >= 43 && e <= 63 ? 24 : 0;
    if (copy && end_at(p, n) >= copy)
    {
        snprintf(err, MSG_ERR, "MEM_CARD.C copies %d bytes of this string: {end} must start within them (at most %d"
                 " bytes of text)", copy, copy - 1);
        return 0;
    }
    if (e >= 37 && e <= 40 && (end_at(p, n) <= digit[e - 37] || p[digit[e - 37]] != 0x0C))
    {
        snprintf(err, MSG_ERR, "byte %d must stay the digit 0: MEM_CARD.C adds the save number to it", digit[e - 37]);
        return 0;
    }
    if (e == 42 && (n != 4 || p[0] >= 0xEE || p[1] != 0x0C || p[2] != 0x0C || p[3] >= 0xEE))
    {
        snprintf(err, MSG_ERR, "this string is exactly 4 bytes, a character, 00 and a character: MEM_CARD.C copies 4"
                 " bytes and adds the save count to the digits");
        return 0;
    }
    return 1;
}

int msg_check_entry(const MsgTable* t, int entry, const unsigned char* p, int n, char* err)
{
    static const unsigned char clock[6] = {11, 12, 14, 15, 17, 18};
    const char* name = t->src ? t->src->name : "";
    int typed = msg_draw_kind(t) == MSG_DRAW_TYPED || (!strcmp(name, "door_ex") && entry != 1);
    int i;
    if (typed)
    {
        for (i = 0; i < n && p[i] != 0xFE; i++)
        {
            if (p[i] >= 0xEE && p[i] <= 0xF0)
            {
                snprintf(err, MSG_ERR, "the line is typed byte by byte: a two byte glyph (byte %d) would be cut in half", i);
                return 0;
            }
        }
    }
    if (!strcmp(name, "card_mes"))
    {
        return check_card(t->src->region, entry, p, n, err);
    }
    if (!strcmp(name, "door_ex") && entry == 0)
    {
        int ok = end_at(p, n) == 19;
        for (i = 0; ok && i < 6; i++)
        {
            ok = p[clock[i]] == 0x0C;
        }
        if (!ok)
        {
            snprintf(err, MSG_ERR, "DOOR_EX.C writes the clear time into bytes 11-18: keep 19 bytes before {end}, with"
                     " the digit 0 at bytes 11, 12, 14, 15, 17 and 18");
            return 0;
        }
    }
    return 1;
}
