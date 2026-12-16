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
 *  tools\msg\msg_font.c
 */

/*
    Font loading, the message layout of mess_trans, Mess_print and Branch_disp (src\MOJIDISP.C)
    and a PNG writer. Glyph cells are 14x14, 18 to a row; the texture v coordinate is eight bits.
    MSG_LANG_ITALIAN strings use 8x14 cells from TEX_PAL.TIM at a fixed advance.
*/

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "msg_font.h"
#include "msg_text.h"

/* Prop_tbl of Bio2\msg\MSG_PROP.H: {left trim, width} of the codes below 0x57 */
static const unsigned char g_prop[87][2] = {
    {0, 8}, {2, 5}, {4, 7}, {4, 6}, {5, 6}, {5, 7}, {3, 7}, {3, 8}, {4, 7}, {6, 8}, {1, 8}, {2, 10},
    {1, 12}, {1, 12}, {1, 12}, {1, 12}, {1, 12}, {1, 12}, {1, 12}, {1, 12}, {1, 12}, {1, 12}, {4, 7}, {0, 14},
    {2, 5}, {2, 11}, {4, 6}, {2, 10}, {1, 13}, {0, 14}, {1, 13}, {1, 12}, {1, 12}, {1, 12}, {2, 11}, {1, 13},
    {0, 14}, {4, 7}, {1, 13}, {1, 13}, {1, 13}, {0, 15}, {0, 14}, {1, 12}, {1, 12}, {0, 13}, {0, 14}, {1, 12},
    {1, 13}, {1, 13}, {1, 13}, {0, 15}, {1, 13}, {1, 13}, {1, 13}, {3, 8}, {0, 15}, {3, 8}, {4, 7}, {0, 14},
    {0, 14}, {2, 10}, {2, 10}, {3, 9}, {2, 10}, {3, 9}, {3, 9}, {2, 10}, {2, 11}, {4, 6}, {4, 6}, {2, 11},
    {4, 6}, {0, 14}, {2, 11}, {2, 10}, {2, 10}, {2, 10}, {3, 8}, {3, 9}, {3, 8}, {2, 11}, {2, 11}, {0, 14},
    {2, 11}, {2, 11}, {3, 9}
};

/*
    Branch_tbl and Branch_u_tbl of Bio2\locale\<locale>\MSG_BRANCH_TBL.H: options, x, x step, first string.
    Rows: Japanese, English, Italian, German, French, Spanish. The Italian, German, French and Spanish
    tables are alike for both tables, one string per option, and differ in x and step.
*/
static const short g_branch[6][7][4] = {
    {{2, 0xBC, 0x46, 0}, {3, 0x92, 0x2A, 2}, {6, 0x84, 0x1C, 5}, {2, 0xCA, 0x2A, 11}, {3, 0x84, 0x2A, 13},
     {3, 0x5A, 0x46, 16}, {2, 0x5A, 0x62, 19}},
    {{2, 0xD2, 0x32, 0}, {3, 0x7E, 0x46, 2}, {6, 0x84, 0x1C, 5}, {2, 0xC4, 0x2A, 11}, {3, 0x5A, 0x46, 13},
     {3, 0x70, 0x38, 16}, {2, 0x30, 0x90, 19}},
    {{2, 0xC2, 0x28, 0}, {3, 0x52, 0x50, 2}, {6, 0x62, 0x20, 5}, {2, 0xB2, 0x30, 11}, {3, 0x4A, 0x50, 13},
     {3, 0x72, 0x30, 16}, {2, 0x52, 0x90, 19}},
    {{2, 0xC2, 0x28, 0}, {3, 0x72, 0x40, 2}, {6, 0x62, 0x20, 5}, {2, 0xAA, 0x38, 11}, {3, 0x5A, 0x48, 13},
     {3, 0x62, 0x38, 16}, {2, 0x4A, 0x98, 19}},
    {{2, 0xBA, 0x30, 0}, {3, 0x72, 0x40, 2}, {6, 0x62, 0x20, 5}, {2, 0xAA, 0x38, 11}, {3, 0x5A, 0x48, 13},
     {3, 0x72, 0x30, 16}, {2, 0x62, 0x80, 19}},
    {{2, 0xCA, 0x28, 0}, {3, 0x5A, 0x58, 2}, {6, 0x62, 0x20, 5}, {2, 0x9A, 0x48, 11}, {3, 0x3A, 0x58, 13},
     {3, 0x72, 0x30, 16}, {2, 0x4A, 0x88, 19}}
};

/* branch table language of the disc of t: 0 Italian, 1 German, 2 French, 3 Spanish */
static int branch_lang(const MsgTable* t)
{
    int region = t && t->src ? t->src->region : -1;
    return region == MSG_REGION_DE || region == MSG_REGION_DE_PAL ? 1
           : region == MSG_REGION_FR || region == MSG_REGION_FR_PAL ? 2
           : region == MSG_REGION_ES || region == MSG_REGION_ES_PAL ? 3
                                                                    : 0;
}

/* row of g_branch for lang; variant is the branch_lang of the disc when lang is MSG_LANG_ITALIAN */
static int branch_set(int lang, int variant)
{
    return lang == MSG_LANG_ENGLISH ? 1 : lang == MSG_LANG_ITALIAN ? 2 + variant : 0;
}

/* entry index of option k of an option set whose first string is first */
static int branch_entry(int lang, int first, int k)
{
    return lang == MSG_LANG_ITALIAN ? first + k : (first + k) * 2 + (lang == MSG_LANG_ENGLISH);
}

static int cell_of(int lang)
{
    return lang == MSG_LANG_ITALIAN ? 8 : 14;
}

#define GLYPH_CURSOR    ('&' - 0x24)
#define GLYPH_MARKER    ('/' - 0x24)

static unsigned rd32(const unsigned char* p)
{
    return p[0] | (unsigned)p[1] << 8 | (unsigned)p[2] << 16 | (unsigned)p[3] << 24;
}

/* the first 256x256 texels of a 4 bit TIM with a palette */
static int load_tim(const char* path, unsigned char* page, unsigned short (*clut)[16], int rows, char* err)
{
    unsigned char* d;
    long n;
    long pix;
    long stride;
    int x;
    int y;
    int w;
    int ch;
    if (!msg_read_file(path, &d, &n, err))
    {
        return 0;
    }
    if (n < 32 || rd32(d) != 0x10 || rd32(d + 4) != 8)
    {
        goto bad;
    }
    /* the palette block length is unsigned and must leave room for the pixel block header */
    if (rd32(d + 8) < 12 || rd32(d + 8) > (unsigned)n - 20)
    {
        goto bad;
    }
    pix = 8 + (long)rd32(d + 8);
    w = d[16] | d[17] << 8;
    ch = d[18] | d[19] << 8;
    stride = (d[pix + 8] | d[pix + 9] << 8) * 2L;
    pix += 12;
    if (stride < 128 || pix + 256 * stride > n || (d[pix - 4] | d[pix - 3] << 8) < 64)
    {
        goto bad;
    }
    for (y = 0; y < 256; y++)
    {
        for (x = 0; x < 256; x++)
        {
            int b = d[pix + y * stride + x / 2];
            page[y * 256 + x] = (unsigned char)(x & 1 ? b >> 4 : b & 15);
        }
    }
    for (y = 0; clut && y < rows && y < ch; y++)
    {
        for (x = 0; x < 16 && x < w; x++)
        {
            long at = 20 + 2L * (y * w + x);
            if (at + 2 <= n)
            {
                clut[y][x] = (unsigned short)(d[at] | d[at + 1] << 8);
            }
        }
    }
    free(d);
    return 1;
bad:
    free(d);
    snprintf(err, MSG_ERR, "%s is not the expected font TIM", path);
    return 0;
}

int msg_font_load(MsgFont* f, const char* root, int stage, char* err)
{
    char path[MSG_PATH];
    memset(f, 0, sizeof(*f));
    if (stage < 1 || stage > 7)
    {
        snprintf(err, MSG_ERR, "the stage is 1 to 7");
        return 0;
    }
    f->stage = stage;
    snprintf(path, sizeof(path), "%s\\COMMON\\DATA\\TEX.TIM", root);
    if (!load_tim(path, f->page[0], f->clut, 19, err))
    {
        return 0;
    }
    snprintf(path, sizeof(path), "%s\\COMMON\\DATA\\ST%d_FONT.TIM", root, stage);
    if (!load_tim(path, f->page[1], NULL, 0, err))
    {
        return 0;
    }
    snprintf(path, sizeof(path), "%s\\COMMON\\DATA\\TEX_PAL.TIM", root);
    if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES)
    {
        f->have_pal = load_tim(path, f->pal, f->pal_clut, 19, err);
        return f->have_pal;
    }
    return 1;
}

typedef struct
{
    const MsgFont* f;           /* fonts, or NULL to only lay out */
    unsigned char* rgb;         /* image drawn into, or NULL */
    MsgLayout* info;            /* receives the layout */
    int cell;                   /* width of a glyph cell */
    int italian;                /* page 0 is TEX_PAL.TIM, not TEX.TIM */
    unsigned char* idx;         /* or palette indices drawn into, w x h */
    int w;                      /* size of idx */
    int h;
} Canvas;

static void glyph(Canvas* c, int pg, int u, int v, int x, int y, int color)
{
    int i;
    int j;
    if (x + c->cell > c->info->max_right)
    {
        c->info->max_right = x + c->cell;
    }
    if ((!c->rgb && !c->idx) || !c->f || (c->italian && !pg && !c->f->have_pal))
    {
        return;
    }
    for (j = 0; j < 14; j++)
    {
        for (i = 0; i < c->cell; i++)
        {
            int idx = c->italian && !pg ? c->f->pal[((v + j) & 255) * 256 + ((u + i) & 255)]
                                        : c->f->page[pg][((v + j) & 255) * 256 + ((u + i) & 255)];
            unsigned short px = c->italian && !pg ? c->f->pal_clut[(color * 2) % 19][idx]
                                                  : c->f->clut[(color * 2) % 19][idx];
            unsigned char* d;
            if (c->idx)
            {
                if (px && x + i >= 0 && x + i < c->w && y + j >= 0 && y + j < c->h)
                {
                    c->idx[(y + j) * c->w + x + i] = (unsigned char)idx;
                }
                continue;
            }
            if (!px || x + i < 0 || x + i >= MSG_SCREEN_W || y + j < 0 || y + j >= MSG_SCREEN_H)
            {
                continue;
            }
            d = c->rgb + 3 * ((y + j) * MSG_SCREEN_W + x + i);
            d[0] = (unsigned char)((px & 31) << 3);
            d[1] = (unsigned char)(((px >> 5) & 31) << 3);
            d[2] = (unsigned char)(((px >> 10) & 31) << 3);
        }
    }
}

/*
    draws the glyph or space at p (one or two bytes) at *x and advances *x. prefixed: the byte before p
    is a page prefix, which makes mess_trans leave the width at 14.
*/
static void put_code(Canvas* c, const unsigned char* p, int* x, int y, int color, int prop, int prefixed, int draw)
{
    int code = p[0];
    int adv = c->cell;
    int pg = 0;
    int v;
    int u;
    int n = code;
    if (code == 0xEE || code == 0xEF || code == 0xF0)
    {
        n = p[1];
        pg = code != 0xEE;
        v = n / 18 * 14 + (code == 0xEE ? -46 : code == 0xF0 ? -60 : 0);
    }
    else
    {
        v = n / 18 * 14 + 28;
        if (prop && code < 0x57 && !prefixed)
        {
            *x -= g_prop[code][0];
            adv = g_prop[code][0] + g_prop[code][1];
        }
    }
    u = n % 18 * c->cell;
    if (code && draw)
    {
        glyph(c, pg, u, v & 255, *x, y, color);
    }
    *x += adv;
}

/* Mess_print: ends at 0xFE or 0xF7; 0xF5 draws and advances nothing, 0xF6 advances 7. Returns the end x. */
static int print_string(Canvas* c, const unsigned char* p, int n, int x, int y, int color, int prop)
{
    int i = 0;
    while (i < n && p[i] != 0xFE && p[i] != 0xF7)
    {
        int len = msg_code_len(p + i, n - i);
        if (p[i] == 0xF6)
        {
            x += c->cell / 2;
        }
        else if (p[i] < 0xEE || (p[i] <= 0xF0 && len == 2))
        {
            put_code(c, p + i, &x, y, color, prop, 0, 1);
        }
        i += len;
    }
    return x;
}

typedef struct
{
    int x;                      /* where the next glyph goes */
    int y;
    int line_y;                 /* Mess_pos_y, which 0xFC advances */
    int color;                  /* current palette number */
    int page;                   /* page being laid out */
    int lines;                  /* lines used on the current page */
} Pen;

static void run(Canvas* c, const MsgDrawOpt* opt, const unsigned char* p, int n, int depth, Pen* pen)
{
    int i = 0;
    int prop = opt->prop;
    while (i < n)
    {
        int code = p[i];
        int len = msg_code_len(p + i, n - i);
        int on = pen->page == opt->page;
        int a = len > 1 ? p[i + 1] : 0;
        switch (code)
        {
        case 0xF7:
            if (depth)
            {
                return;
            }
            break;
        case 0xF8:
            if (!depth && opt->names)
            {
                int e = a ? a : opt->item;
                if (e >= 0 && e < opt->names->nent)
                {
                    const MsgSeg* s = &opt->names->seg[opt->names->ent[e]];
                    run(c, opt, s->p, s->body, 1, pen);
                }
            }
            break;
        case 0xF9:
            pen->color = a;
            break;
        case 0xFA:
            /* mess_trans resets the line counter here, though not the pen */
            pen->line_y = opt->y;
            break;
        case 0xFB:
            if (on)
            {
                int mode = opt->lang == MSG_LANG_ENGLISH;
                c->info->branch = a;
                if ((a & 15) < 7)
                {
                    const short* b = g_branch[branch_set(opt->lang, branch_lang(opt->branch))][a & 15];
                    int inl = (a & 0x80) != 0;
                    int bx = inl ? pen->x : b[1];
                    int by = inl ? pen->line_y : opt->y + 16;
                    int k;
                    if (!inl && c->info->lines < 2)
                    {
                        c->info->lines = 2;
                    }
                    for (k = 0; opt->branch && k < b[0]; k++)
                    {
                        int e = branch_entry(opt->lang, b[3], k);
                        if (e < opt->branch->nent)
                        {
                            const MsgSeg* s = &opt->branch->seg[opt->branch->ent[e]];
                            print_string(c, s->p, s->body, bx + b[2] * k, by, 0, mode);
                        }
                    }
                    if (c->rgb && c->f)
                    {
                        glyph(c, 0, GLYPH_CURSOR % 18 * c->cell, GLYPH_CURSOR / 18 * 14 + 28, bx - c->cell, by, 0);
                    }
                }
            }
            return;
        case 0xFC:
            pen->line_y += 16;
            pen->x = opt->x;
            pen->y = pen->line_y;
            break;
        case 0xFD:
        case 0xFE:
            if (code == 0xFD && i + len < n)
            {
                /* only a page break that waits for a key shows the marker */
                if (on && !a)
                {
                    c->info->wait = 1;
                }
                pen->page++;
                pen->x = opt->x;
                pen->y = pen->line_y = opt->y;
                pen->color = opt->color;
                pen->lines = 0;
                break;
            }
            return;
        case 0xF5:
            pen->x += c->cell;
            break;
        case 0xF6:
        case 0xF1:
        case 0xF2:
        case 0xF3:
        case 0xF4:
        case 0xFF:
            break;
        default:
            if (code < 0xEE || len == 2)
            {
                int prefixed = i > 0 && p[i - 1] >= 0xEE && p[i - 1] <= 0xF0;
                int line = (pen->y - opt->y) / 16 + 1;
                put_code(c, p + i, &pen->x, pen->y, pen->color, prop, prefixed, on);
                if (code && line > pen->lines)
                {
                    pen->lines = line;
                    if (line > c->info->max_lines)
                    {
                        c->info->max_lines = line;
                    }
                    if (on && line > c->info->lines)
                    {
                        c->info->lines = line;
                    }
                }
            }
            break;
        }
        i += len;
    }
}

void msg_draw(const MsgFont* f, const unsigned char* body, int n, const MsgDrawOpt* opt,
              unsigned char* rgb, MsgLayout* info)
{
    Canvas c;
    Pen pen;
    memset(info, 0, sizeof(*info));
    info->branch = -1;
    memset(&c, 0, sizeof(c));
    c.f = f;
    c.rgb = rgb;
    c.info = info;
    c.cell = cell_of(opt->lang);
    c.italian = opt->lang == MSG_LANG_ITALIAN;
    memset(&pen, 0, sizeof(pen));
    pen.x = opt->x;
    pen.y = pen.line_y = opt->y;
    pen.color = opt->color;
    if (opt->kind == MSG_DRAW_PRINT || opt->kind == MSG_DRAW_TYPED)
    {
        print_string(&c, body, n, opt->x, opt->y, opt->color, opt->prop);
        info->lines = info->max_lines = 1;
    }
    else if (opt->kind == MSG_DRAW_NAME)
    {
        /* Name_disp: no line breaks, and no prefix test before a width */
        int i = 0;
        int x = opt->x;
        while (i < n && body[i] != 0xF7)
        {
            int len = msg_code_len(body + i, n - i);
            if (body[i] < 0xEE || (body[i] <= 0xF0 && len == 2))
            {
                put_code(&c, body + i, &x, opt->y, opt->color, opt->prop, 0, 1);
            }
            i += len;
        }
        info->lines = info->max_lines = 1;
    }
    else
    {
        run(&c, opt, body, n, 0, &pen);
    }
    info->pages = pen.page + 1;
    if (rgb && f && info->wait)
    {
        glyph(&c, 0, GLYPH_MARKER % 18 * c.cell, GLYPH_MARKER / 18 * 14 + 28, opt->mark_x, opt->y + opt->mark_dy, 3);
    }
}

void msg_draw_index(const MsgFont* f, const unsigned char* body, int n, const MsgDrawOpt* opt, unsigned char* idx,
                    int w, int h, MsgLayout* info)
{
    Canvas c;
    Pen pen;
    memset(info, 0, sizeof(*info));
    info->branch = -1;
    memset(&c, 0, sizeof(c));
    c.f = f;
    c.info = info;
    c.cell = cell_of(opt->lang);
    c.italian = opt->lang == MSG_LANG_ITALIAN;
    c.idx = idx;
    c.w = w;
    c.h = h;
    memset(&pen, 0, sizeof(pen));
    pen.x = opt->x;
    pen.y = pen.line_y = opt->y;
    run(&c, opt, body, n, 0, &pen);
    info->pages = pen.page + 1;
}

/* ------------------------------------------------------------------ where the game prints an entry */

/*
    Width of the card_mes string of entry as Mess_center_x and Mess_width (src\MEM_CARD.C) add it
    up: bytes below 0xEE only (the second byte of a two byte glyph counts as a glyph), the argument of
    0xFD, 0xFB, 0xFA, 0xF9 and 0xF8 skipped, up to the first 0xFE. max limits the bytes read. prop is the
    Mode of Mess_center_x: Prop_tbl widths, else 14 per byte. MSG_LANG_ITALIAN counts 8 per byte.
*/
static int card_width(const MsgTable* t, int entry, int max, int prop)
{
    int s = entry < t->nent ? t->ent[entry] : t->nseg;
    int i = 0;
    int w = 0;
    int seen = 0;
    int it = t->lang == MSG_LANG_ITALIAN;
    while (s < t->nseg && seen < max)
    {
        int c;
        if (i >= t->seg[s].n)
        {
            s++;
            i = 0;
            continue;
        }
        c = t->seg[s].p[i++];
        seen++;
        if (c == 0xFE)
        {
            break;
        }
        if (c >= 0xF8 && c <= 0xFD && c != 0xFC)
        {
            i++;
            seen++;
        }
        else if (c < 0xEE)
        {
            w += it ? 8 : prop && c < 0x57 ? g_prop[c][1] : 14;
        }
    }
    return w;
}

static void place(MsgShow* s, int x, int y, int color)
{
    if (s->n < MSG_PLACES)
    {
        s->at[s->n].x = x;
        s->at[s->n].y = y;
        s->at[s->n].color = color;
        s->n++;
    }
}

#define MC_JP_NAME_X    0x45    /* Japanese: x of the name of a file list row */
#define MC_JP_INFO_X    0x7D    /* Japanese: x of the text after the name */
#define MC_IT_NAME_X    0x44    /* Italian, German, French, Spanish: x of the row names; the text after starts one width of string 34 further */

/* colour of the file list row names, entries 31..41 */
static const unsigned char g_card_name_color[11] = {4, 2, 4, 2, 3, 0, 1, 1, 1, 1, 1};

/* card_mes strings of the Japanese discs: fixed width except the identity window (68..73) */
static void card_show_jp(const MsgTable* t, int e, MsgShow* s)
{
    /* x is centred on the width of string "by" (-1: dx is the x), plus dx */
    static const struct
    {
        short entry;
        short by;
        short dx;
        short y;
        short color;
    } at[] = {
        {0, 3, 0, 0x90, 0}, {1, 3, 0, 0x90, 0}, {2, 3, 0, 0x60, 0}, {2, 2, 0, 0x14, 0}, {3, 3, 0, 0x78, 0},
        {3, 3, 0, 0x14, 0}, {5, 5, 0, 0x40, 0}, {6, 6, 0, 0x40, 0}, {7, 7, 0, 0xC0, 0}, {8, 8, 0, 0xB2, 1},
        {9, -1, 0x8B, 0xC4, 0}, {9, 10, 0, 0x74, 0}, {10, -1, 0x8B, 0xD6, 0}, {10, 10, 0, 0x8C, 0},
        {11, 11, 0, 0x40, 1}, {12, -1, 0x61, 0x60, 0}, {13, -1, 0x61, 0x78, 0}, {14, 15, 0, 0x60, 0},
        {15, 15, 0, 0x78, 0}, {16, 16, 0, 0xCA, 0}, {18, 18, 0, 0x40, 1}, {19, 19, 0, 0x54, 1},
        {66, -1, 0x16, 0x24, 0}, {67, -1, 0x16, 0x24, 0}, {68, 73, -7, 0x2C, 0}, {69, 73, -7, 0x78, 0},
        {70, 73, 7, 0x40, 0}, {71, 73, 7, 0x54, 0}, {72, 73, 7, 0x8C, 0}, {73, 73, 7, 0xA0, 0}
    };
    size_t i;
    s->prop = e >= 68 && e <= 73;
    s->note = "Mess_print from MEM_CARD.C; x is centred as Mess_center_x does it.";
    for (i = 0; i < sizeof(at) / sizeof(at[0]); i++)
    {
        if (at[i].entry == e)
        {
            int x = at[i].by < 0 ? at[i].dx
                    : ((320 - card_width(t, at[i].by, 256, at[i].by == 73)) >> 1) + at[i].dx;
            place(s, x, at[i].y, at[i].color);
        }
    }
    if (e >= 20 && e <= 30)
    {
        int x = (320 - card_width(t, e, 256, 0)) >> 1;
        place(s, x, 0x60, 1);
        place(s, x, 0xC4, 1);
        s->note = "Error message: Mess_print from MEM_CARD.C, centred.";
    }
    else if (e == 17 || (e >= 31 && e <= 41))
    {
        place(s, MC_JP_NAME_X, 0x38, e == 17 ? 0 : g_card_name_color[e - 31]);
        s->note = "Copied by length into the file list row (MEM_CARD.C); first row shown, rows are 20 apart.";
    }
    else if (e >= 42 && e <= 63)
    {
        place(s, MC_JP_INFO_X + (e == 42 ? 0 : card_width(t, 42, 4, 0)), 0x38, 0);
        s->note = "Copied by length into the file list row after the name (MEM_CARD.C); first row shown.";
    }
    if (!s->n)
    {
        s->note = "No code in MEM_CARD.C prints this string.";
    }
}

static int card_centre(const MsgTable* t, int by)
{
    return (320 - card_width(t, by, 256, 0)) >> 1;
}

/* MC_PAIR_X: the smaller centred x of strings a and b, shared by two lines or two choices */
static int card_pair(const MsgTable* t, int a, int b)
{
    int x = card_centre(t, a);
    int y = card_centre(t, b);
    return x < y ? x : y;
}

/* card_mes strings of the Italian, German, French and Spanish builds: 8 pixel cells */
static void card_show_it(const MsgTable* t, int e, MsgShow* s)
{
    /* x is centred on string "by" (-1: dx is the x), or shared with string "by2" (-2: not), plus dx */
    static const struct
    {
        short entry;
        short by;
        short by2;
        short dx;
        short y;
        short color;
    } at[] = {
        {0, 3, -2, 0, 0x90, 0}, {1, 3, -2, 0, 0x90, 0}, {2, 3, -2, 0, 0x60, 0}, {2, 2, -2, 0, 0x14, 0},
        {3, 3, -2, 0, 0x78, 0}, {3, 3, -2, 0, 0x14, 0}, {5, 5, -2, 0, 0x40, 0}, {6, 6, -2, 0, 0x40, 0},
        {7, 7, 75, 0, 0xB2, 0}, {8, 8, -2, 0, 0xB2, 1}, {9, -1, -2, 0x94, 0xC4, 0}, {9, 10, 9, 0, 0x74, 0},
        {10, -1, -2, 0x94, 0xD6, 0}, {10, 10, 9, 0, 0x8C, 0}, {11, 11, -2, 0, 0x40, 1}, {12, 13, 12, 0, 0x60, 0},
        {13, 13, 12, 0, 0x78, 0}, {14, 15, 14, 0, 0x60, 0}, {15, 15, 14, 0, 0x78, 0}, {16, 16, 75, 0, 0xBA, 0},
        {18, 18, 19, 0, 0x40, 1}, {19, 18, 19, 0, 0x54, 1}, {66, -1, -2, 0x16, 0x24, 0}, {67, -1, -2, 0x16, 0x24, 0},
        {68, 70, -2, -0x26, 0x2C, 0}, {69, 70, -2, -0x26, 0x78, 0}, {70, 70, -2, -0x18, 0x40, 0},
        {71, 70, -2, -0x18, 0x54, 0}, {72, 70, -2, -0x18, 0x8C, 0}, {73, 70, -2, -0x18, 0xA0, 0},
        {74, 74, 75, 0, 0xB2, 0}, {75, 7, 75, 0, 0xC0, 0}, {75, 16, 75, 0, 0xCA, 0}, {75, 74, 75, 0, 0xC0, 0}
    };
    int w34 = card_width(t, 34, 256, 0);
    size_t i;
    s->prop = 0;
    s->note = "Mess_print from MEM_CARD.C; x is centred as Mess_center_x does it.";
    for (i = 0; i < sizeof(at) / sizeof(at[0]); i++)
    {
        if (at[i].entry == e)
        {
            int x = at[i].by < 0 ? at[i].dx
                    : (at[i].by2 == -2 ? card_centre(t, at[i].by) : card_pair(t, at[i].by, at[i].by2)) + at[i].dx;
            place(s, x, at[i].y, at[i].color);
        }
    }
    if (e >= 20 && e <= 30)
    {
        int x = card_centre(t, e);
        place(s, x, 0x60, 1);
        place(s, x, 0xC4, 1);
        s->note = "Error message: Mess_print from MEM_CARD.C, centred.";
    }
    else if (e == 17 || (e >= 31 && e <= 41))
    {
        place(s, MC_IT_NAME_X, 0x38, e == 17 ? 0 : g_card_name_color[e - 31]);
        s->note = "Copied into the file list row (MEM_CARD.C); first row shown, rows are 20 apart.";
    }
    else if (e >= 42 && e <= 63)
    {
        place(s, MC_IT_NAME_X + w34 + (e == 42 ? 0 : card_width(t, 42, 4, 0)), 0x38, 0);
        s->note = "Copied into the file list row after the name (MEM_CARD.C); first row shown.";
    }
    if (!s->n)
    {
        s->note = "No code in MEM_CARD.C prints this string.";
    }
}

static void card_show(const MsgTable* t, int e, MsgShow* s)
{
    /* x is centred on the width of string "by" (-1: dx is the x), which is often another string */
    static const struct
    {
        short entry;
        short by;
        short dx;
        short y;
        short color;
    } at[] = {
        {0, 3, 0, 0x90, 0}, {1, 3, 0, 0x90, 0}, {2, 3, 0, 0x60, 0}, {2, 2, 0, 0x14, 0}, {3, 3, 0, 0x78, 0},
        {3, 3, 0, 0x14, 0}, {5, 5, 0, 0x40, 0}, {6, 6, 0, 0x40, 0}, {7, 75, 0, 0xB2, 0}, {8, 8, 0, 0xB2, 1},
        {9, -1, 0x8B, 0xC4, 0}, {9, 10, 0, 0x74, 0}, {10, -1, 0x8B, 0xD6, 0}, {10, 10, 0, 0x8C, 0},
        {11, 11, 0, 0x40, 1}, {12, 13, 0, 0x60, 0}, {13, 13, 0, 0x78, 0}, {14, 15, 0, 0x60, 0},
        {15, 15, 0, 0x78, 0}, {16, 75, 0, 0xBA, 0}, {18, 18, 0, 0x40, 1}, {19, 18, 0, 0x54, 1},
        {66, -1, 0x16, 0x24, 0}, {67, -1, 0x16, 0x24, 0}, {68, 70, -0x13, 0x2C, 0}, {69, 70, -0x13, 0x78, 0},
        {70, 70, -5, 0x40, 0}, {71, 70, -5, 0x54, 0}, {72, 70, -5, 0x8C, 0}, {73, 70, -5, 0xA0, 0},
        {74, 75, 0, 0xB2, 0}, {75, 75, 0, 0xC0, 0}
    };
    int w34;
    int name_x;
    size_t i;
    if (t->src->region == MSG_REGION_JP)
    {
        card_show_jp(t, e, s);
        return;
    }
    if (t->src->region == MSG_REGION_IT || t->src->region == MSG_REGION_DE || t->src->region == MSG_REGION_FR
        || t->src->region == MSG_REGION_ES)
    {
        card_show_it(t, e, s);
        return;
    }
    w34 = card_width(t, 34, 256, 1);
    name_x = (0x68 - w34) / 2 + 0x25;
    s->prop = 1;
    s->note = "Mess_print from MEM_CARD.C; x is centred as Mess_center_x does it.";
    for (i = 0; i < sizeof(at) / sizeof(at[0]); i++)
    {
        if (at[i].entry == e)
        {
            int x = at[i].by < 0 ? at[i].dx : ((320 - card_width(t, at[i].by, 256, 1)) >> 1) + at[i].dx;
            place(s, x, at[i].y, at[i].color);
        }
    }
    if (e >= 20 && e <= 30)
    {
        int x = (320 - card_width(t, e, 256, 1)) >> 1;
        place(s, x, 0x60, 1);
        place(s, x, 0xC4, 1);
        s->note = "Error message: Mess_print from MEM_CARD.C, centred.";
    }
    else if (e == 17 || (e >= 31 && e <= 41))
    {
        place(s, name_x, 0x38, e == 17 ? 0 : g_card_name_color[e - 31]);
        s->note = "Copied by length into the file list row (MEM_CARD.C); first row shown, rows are 20 apart.";
    }
    else if (e >= 42 && e <= 63)
    {
        place(s, name_x + w34 + (e == 42 ? 0 : card_width(t, 42, 4, 1)), 0x38, 0);
        s->note = "Copied by length into the file list row after the name (MEM_CARD.C); first row shown.";
    }
    if (!s->n)
    {
        s->note = "No code in MEM_CARD.C prints this string.";
    }
}

void msg_show(const MsgTable* t, int entry, MsgShow* s)
{
    const char* name = t->src ? t->src->name : "";
    int it = msg_entry_lang(t, entry) == MSG_LANG_ITALIAN;
    memset(s, 0, sizeof(*s));
    s->prop = msg_entry_lang(t, entry) == MSG_LANG_ENGLISH;
    s->mark_x = it ? 0x9C : 0x99;
    s->mark_dy = 0x1C;
    if (!t->src)
    {
        place(s, MSG_ROOM_X, MSG_ROOM_Y, 0);
        s->note = "Room message (Mess_set).";
    }
    else if (!strncmp(name, "mess_sub", 8))
    {
        /* every caller passes MESS_ATTR_STATUS: position given, proportional in both languages */
        place(s, 0x10, 0xAF, 0);
        s->prop = !it;
        s->mark_x = it ? 0x44 : 0x6B;
        s->mark_dy = 0x2A;
        s->note = "Status screen message: MessageSet(16, 175, MESS_ATTR_STATUS) from ST_SUB00-02.C.";
    }
    else if (!strncmp(name, "mess_", 5))
    {
        place(s, MSG_ROOM_X, MSG_ROOM_Y, 0);
        s->note = "Mess_set preset MESS_PRESET_TBL.";
    }
    else if (!strncmp(name, "namelist", 8))
    {
        /* 0x68-0x81 are the file names (ST_SUB00.C); 0x82 up are alternate item names (St_disp_name) */
        place(s, 0x10, entry >= 0x68 && entry < 0x82 ? 0xCB : 0xAF, 0);
        s->prop = !it;
        s->note = "Name_disp from St_disp_name (STATUS.C), also spliced into messages by {item}. The item box"
                  " list prints names at its own positions.";
    }
    else if (!strcmp(name, "door_msg") && t->src->region == MSG_REGION_JP)
    {
        /* DOOR.C prints one of the two strings at the same place, without proportional widths */
        s->prop = 0;
        if (entry < 2)
        {
            place(s, 0x20, 200, 0);
        }
        s->note = "Mess_print during the door animation (DOOR.C).";
    }
    else if (!strcmp(name, "pc_mes") && (t->src->region == MSG_REGION_JP || MSG_REGION_FOREIGN(t->src->region)))
    {
        /* PC_EVENT.C Computer200: the upper line takes entries 1, 3 and 5, the lower line the others */
        s->prop = 0;
        if (entry < 10)
        {
            place(s, 0x22, entry == 1 || entry == 3 || entry == 5 ? 0xB9 : 0xC9, 0);
        }
        s->note = "Caption on the computer screen: Mess_print from PC_EVENT.C (Computer200).";
    }
    else if (!strcmp(name, "door_msg"))
    {
        s->prop = !it;
        if (entry < 3)
        {
            place(s, 0x20, entry == 1 ? 0xB8 : 200, 0);
        }
        s->note = entry < 3 ? "Mess_print during the door animation (DOOR.C)." : "DOOR.C does not use this offset.";
    }
    else if (!strcmp(name, "door_ex"))
    {
        static const short at[4][2] = {{0x36, 0x5F}, {0x3E, 0xB9}, {0x26, 0x7B}, {0x26, 0x7B}};
        s->prop = !it;
        if (entry < 4)
        {
            place(s, at[entry][0], at[entry][1], 0);
        }
        s->note = entry == 1 ? "Mess_print (DOOR_EX.C)." : "Typed out byte by byte, then Mess_print (DOOR_EX.C).";
    }
    else if (!strcmp(name, "card_mes"))
    {
        card_show(t, entry, s);
    }
    else if (!strcmp(name, "ending") || !strcmp(name, "stage6"))
    {
        /* the row of each line within its page, from the row pointer tables */
        static const char ending[17] = {0, 2, 3, 4, 5, 7, 8, 9, 10, 0, 1, 2, 3, 4, 5, 8, 10};
        static const char stage6[18] = {0, 1, 2, 4, 5, 6, 7, 8, 9, 0, 1, 2, 3, 4, 5, 6, 7, 9};
        int six = name[0] == 's';
        s->prop = !it;
        if (entry < (six ? 18 : 17))
        {
            place(s, 0x3C, (six ? stage6[entry] * 14 : ending[entry] * 13) + 0x20, 0);
        }
        s->note = "Typed out, then Mess_print, one line each (page 1 is entries 0-8, page 2 the rest).";
    }
    else if (!strcmp(name, "branch"))
    {
        int lang = msg_entry_lang(t, entry);
        int string = lang == MSG_LANG_ITALIAN ? entry : entry / 2;
        int set;
        for (set = 0; set < 7 && !s->n; set++)
        {
            const short* b = g_branch[branch_set(lang, branch_lang(t))][set];
            if (string >= b[3] && string < b[3] + b[0])
            {
                place(s, b[1] + b[2] * (string - b[3]), MSG_ROOM_Y + 16, 0);
            }
        }
        s->note = "Choice option: Mess_print from Branch_disp; its first table position is shown.";
    }
    else if (!strcmp(name, "opening"))
    {
        /* TITLE.C: MessageSet(0, 180, TI_MSG_ATTR, pointer); TI_MSG_ATTR has no MOJI_PROPORTIONAL under LOCALE_TEX_PAL */
        place(s, 0, 0xB4, 0);
        s->prop = !it;
        s->mark_x = it ? 0x44 : 0x6B;
        s->mark_dy = 0x2A;
        s->note = it ? "Opening message: MessageSet(0, 180, TI_MSG_ATTR) from TITLE.C."
                     : "Opening narration: MessageSet(0, 180, TI_MSG_ATTR) from TITLE.C.";
    }
    else
    {
        s->note = "Not printed: PC_EVENT.C only stores pointers to these strings and never reads them.";
    }
}

void msg_show_opt(const MsgTable* t, int entry, const MsgShow* s, int at, MsgDrawOpt* opt)
{
    int kind = msg_draw_kind(t);
    opt->lang = msg_entry_lang(t, entry);
    opt->prop = s->prop && opt->lang != MSG_LANG_ITALIAN;
    opt->kind = kind;
    opt->x = at < s->n ? s->at[at].x : MSG_ROOM_X;
    opt->y = at < s->n ? s->at[at].y : MSG_ROOM_Y;
    opt->color = at < s->n ? s->at[at].color : 0;
    opt->mark_x = s->mark_x;
    opt->mark_dy = s->mark_dy;
}

int msg_layout_check(const MsgTable* t, int entry, const unsigned char* body, int n, char msg[2][160])
{
    MsgShow s;
    int i;
    int right = 0;
    int bottom = 0;
    int lines = 0;
    int count = 0;
    msg_show(t, entry, &s);
    for (i = 0; i < s.n; i++)
    {
        MsgDrawOpt opt;
        MsgLayout info;
        memset(&opt, 0, sizeof(opt));
        msg_show_opt(t, entry, &s, i, &opt);
        msg_draw(NULL, body, n, &opt, NULL, &info);
        if (info.max_right > right)
        {
            right = info.max_right;
        }
        if (info.max_lines && opt.y + 16 * (info.max_lines - 1) + 14 > bottom)
        {
            bottom = opt.y + 16 * (info.max_lines - 1) + 14;
            lines = info.max_lines;
        }
    }
    if (right > MSG_SCREEN_W)
    {
        snprintf(msg[count++], 160, "a line reaches x=%d, past the screen edge at %d", right, MSG_SCREEN_W);
    }
    if (bottom > MSG_SCREEN_H)
    {
        snprintf(msg[count++], 160, "a page has %d lines and reaches y=%d, below the screen edge at %d", lines, bottom,
                 MSG_SCREEN_H);
    }
    if (count < 2 && s.n && t->src && !strcmp(t->src->name, "card_mes") && entry >= 31 && entry <= 41
        && (t->src->region == MSG_REGION_JP || entry != 34))
    {
        int jp = t->src->region == MSG_REGION_JP;
        int fixed = jp || t->lang == MSG_LANG_ITALIAN;
        MsgDrawOpt opt;
        MsgLayout info;
        /* USA: width of string 34. Japan: fixed distance to the text after the name */
        int column = jp ? MC_JP_INFO_X - MC_JP_NAME_X : card_width(t, 34, 256, 1);
        memset(&opt, 0, sizeof(opt));
        msg_show_opt(t, entry, &s, 0, &opt);
        msg_draw(NULL, body, n, &opt, NULL, &info);
        /* a proportional last glyph cell is 14 wide whatever its advance; a fixed one is its advance */
        if (info.max_right - opt.x > column + (fixed ? 0 : 14))
        {
            snprintf(msg[count++], 160, jp ? "the name is wider than the column MEM_CARD.C leaves for it (%d pixels)"
                     : "the name is wider than the column MEM_CARD.C takes from string 34 (%d pixels)", column);
        }
    }
    return count;
}

/* ------------------------------------------------------------------ PNG */

static unsigned crc32_of(const unsigned char* p, int n)
{
    unsigned c = 0xFFFFFFFFu;
    int i;
    int k;
    for (i = 0; i < n; i++)
    {
        c ^= p[i];
        for (k = 0; k < 8; k++)
        {
            c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        }
    }
    return c ^ 0xFFFFFFFFu;
}

static void be32(MsgBuf* b, unsigned v)
{
    msg_buf_byte(b, (int)(v >> 24));
    msg_buf_byte(b, (int)(v >> 16) & 255);
    msg_buf_byte(b, (int)(v >> 8) & 255);
    msg_buf_byte(b, (int)v & 255);
}

static void chunk(MsgBuf* out, const char* type, const unsigned char* d, int n)
{
    MsgBuf c = {0};
    msg_buf_put(&c, type, 4);
    msg_buf_put(&c, d, n);
    be32(out, (unsigned)n);
    msg_buf_put(out, c.p, c.n);
    be32(out, crc32_of(c.p, c.n));
    msg_buf_free(&c);
}

/* image data goes into stored (uncompressed) deflate blocks */
void msg_png(const unsigned char* rgb, int w, int h, int scale, MsgBuf* out)
{
    MsgBuf raw = {0};
    MsgBuf z = {0};
    MsgBuf head = {0};
    unsigned s1 = 1;
    unsigned s2 = 0;
    int x;
    int y;
    int i;
    for (y = 0; y < h * scale; y++)
    {
        msg_buf_byte(&raw, 0);
        for (x = 0; x < w * scale; x++)
        {
            msg_buf_put(&raw, rgb + 3 * ((y / scale) * w + x / scale), 3);
        }
    }
    msg_buf_byte(&z, 0x78);
    msg_buf_byte(&z, 0x01);
    for (i = 0; i < raw.n; i += 65535)
    {
        int n = raw.n - i > 65535 ? 65535 : raw.n - i;
        msg_buf_byte(&z, i + n == raw.n);
        msg_buf_byte(&z, n & 255);
        msg_buf_byte(&z, n >> 8);
        msg_buf_byte(&z, ~n & 255);
        msg_buf_byte(&z, (~n >> 8) & 255);
        msg_buf_put(&z, raw.p + i, n);
    }
    for (i = 0; i < raw.n; i++)
    {
        s1 = (s1 + raw.p[i]) % 65521;
        s2 = (s2 + s1) % 65521;
    }
    be32(&z, s2 << 16 | s1);
    be32(&head, (unsigned)(w * scale));
    be32(&head, (unsigned)(h * scale));
    msg_buf_put(&head, "\x08\x02\x00\x00\x00", 5);
    msg_buf_put(out, "\x89PNG\r\n\x1a\n", 8);
    chunk(out, "IHDR", head.p, head.n);
    chunk(out, "IDAT", z.p, z.n);
    chunk(out, "IEND", NULL, 0);
    msg_buf_free(&raw);
    msg_buf_free(&z);
    msg_buf_free(&head);
}
