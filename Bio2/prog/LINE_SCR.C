/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\LINE_SCR.C
 */

#include "DEF\TYPES.H"
#include "CONFIG.H"
#include <ASM.H>
#include <LIBGPU.H>
#include "LINE_SCR.H"
#include "MAIN.H"
#include "SCE1.H"
#include "DEF\FLAG.H"

LINE_SCR Line;         // screen line effect work area

// SCHAR, not CHAR: plain char is unsigned in CCPSX
SCHAR sin_tbl[256] =
{
    3,      // 0 //
    6,      // 1 //
    9,      // 2 //
    12,     // 3 //
    15,     // 4 //
    18,     // 5 //
    21,     // 6 //
    24,     // 7 //
    28,     // 8 //
    31,     // 9 //
    34,     // 10 //
    37,     // 11 //
    40,     // 12 //
    43,     // 13 //
    46,     // 14 //
    48,     // 15 //
    51,     // 16 //
    54,     // 17 //
    57,     // 18 //
    60,     // 19 //
    63,     // 20 //
    65,     // 21 //
    68,     // 22 //
    71,     // 23 //
    73,     // 24 //
    76,     // 25 //
    78,     // 26 //
    81,     // 27 //
    83,     // 28 //
    85,     // 29 //
    88,     // 30 //
    90,     // 31 //
    92,     // 32 //
    94,     // 33 //
    96,     // 34 //
    98,     // 35 //
    100,    // 36 //
    102,    // 37 //
    104,    // 38 //
    106,    // 39 //
    108,    // 40 //
    109,    // 41 //
    111,    // 42 //
    112,    // 43 //
    114,    // 44 //
    115,    // 45 //
    117,    // 46 //
    118,    // 47 //
    119,    // 48 //
    120,    // 49 //
    121,    // 50 //
    122,    // 51 //
    123,    // 52 //
    124,    // 53 //
    124,    // 54 //
    125,    // 55 //
    126,    // 56 //
    126,    // 57 //
    127,    // 58 //
    127,    // 59 //
    127,    // 60 //
    127,    // 61 //
    127,    // 62 //
    127,    // 63 //
    127,    // 64 //
    127,    // 65 //
    127,    // 66 //
    127,    // 67 //
    127,    // 68 //
    126,    // 69 //
    126,    // 70 //
    125,    // 71 //
    124,    // 72 //
    124,    // 73 //
    123,    // 74 //
    122,    // 75 //
    121,    // 76 //
    120,    // 77 //
    119,    // 78 //
    118,    // 79 //
    117,    // 80 //
    115,    // 81 //
    114,    // 82 //
    112,    // 83 //
    111,    // 84 //
    109,    // 85 //
    108,    // 86 //
    106,    // 87 //
    104,    // 88 //
    102,    // 89 //
    100,    // 90 //
    98,     // 91 //
    96,     // 92 //
    94,     // 93 //
    92,     // 94 //
    90,     // 95 //
    88,     // 96 //
    85,     // 97 //
    83,     // 98 //
    81,     // 99 //
    78,     // 100 //
    76,     // 101 //
    73,     // 102 //
    71,     // 103 //
    68,     // 104 //
    65,     // 105 //
    63,     // 106 //
    60,     // 107 //
    57,     // 108 //
    54,     // 109 //
    51,     // 110 //
    48,     // 111 //
    46,     // 112 //
    43,     // 113 //
    40,     // 114 //
    37,     // 115 //
    34,     // 116 //
    31,     // 117 //
    28,     // 118 //
    24,     // 119 //
    21,     // 120 //
    18,     // 121 //
    15,     // 122 //
    12,     // 123 //
    9,      // 124 //
    6,      // 125 //
    3,      // 126 //
    0,      // 127 //
    -3,     // 128 //
    -6,     // 129 //
    -9,     // 130 //
    -12,    // 131 //
    -15,    // 132 //
    -18,    // 133 //
    -21,    // 134 //
    -24,    // 135 //
    -28,    // 136 //
    -31,    // 137 //
    -34,    // 138 //
    -37,    // 139 //
    -40,    // 140 //
    -43,    // 141 //
    -46,    // 142 //
    -48,    // 143 //
    -51,    // 144 //
    -54,    // 145 //
    -57,    // 146 //
    -60,    // 147 //
    -63,    // 148 //
    -65,    // 149 //
    -68,    // 150 //
    -71,    // 151 //
    -73,    // 152 //
    -76,    // 153 //
    -78,    // 154 //
    -81,    // 155 //
    -83,    // 156 //
    -85,    // 157 //
    -88,    // 158 //
    -90,    // 159 //
    -92,    // 160 //
    -94,    // 161 //
    -96,    // 162 //
    -98,    // 163 //
    -100,   // 164 //
    -102,   // 165 //
    -104,   // 166 //
    -106,   // 167 //
    -108,   // 168 //
    -109,   // 169 //
    -111,   // 170 //
    -112,   // 171 //
    -114,   // 172 //
    -115,   // 173 //
    -117,   // 174 //
    -118,   // 175 //
    -119,   // 176 //
    -120,   // 177 //
    -121,   // 178 //
    -122,   // 179 //
    -123,   // 180 //
    -124,   // 181 //
    -124,   // 182 //
    -125,   // 183 //
    -126,   // 184 //
    -126,   // 185 //
    -127,   // 186 //
    -127,   // 187 //
    -127,   // 188 //
    -127,   // 189 //
    -127,   // 190 //
    -127,   // 191 //
    -127,   // 192 //
    -127,   // 193 //
    -127,   // 194 //
    -127,   // 195 //
    -127,   // 196 //
    -126,   // 197 //
    -126,   // 198 //
    -125,   // 199 //
    -124,   // 200 //
    -124,   // 201 //
    -123,   // 202 //
    -122,   // 203 //
    -121,   // 204 //
    -120,   // 205 //
    -119,   // 206 //
    -118,   // 207 //
    -117,   // 208 //
    -115,   // 209 //
    -114,   // 210 //
    -112,   // 211 //
    -111,   // 212 //
    -109,   // 213 //
    -108,   // 214 //
    -106,   // 215 //
    -104,   // 216 //
    -102,   // 217 //
    -100,   // 218 //
    -98,    // 219 //
    -96,    // 220 //
    -94,    // 221 //
    -92,    // 222 //
    -90,    // 223 //
    -88,    // 224 //
    -85,    // 225 //
    -83,    // 226 //
    -81,    // 227 //
    -78,    // 228 //
    -76,    // 229 //
    -73,    // 230 //
    -71,    // 231 //
    -68,    // 232 //
    -65,    // 233 //
    -63,    // 234 //
    -60,    // 235 //
    -57,    // 236 //
    -54,    // 237 //
    -51,    // 238 //
    -48,    // 239 //
    -46,    // 240 //
    -43,    // 241 //
    -40,    // 242 //
    -37,    // 243 //
    -34,    // 244 //
    -31,    // 245 //
    -28,    // 246 //
    -24,    // 247 //
    -21,    // 248 //
    -18,    // 249 //
    -15,    // 250 //
    -12,    // 251 //
    -9,     // 252 //
    -6,     // 253 //
    -3,     // 254 //
    0       // 255 //
};

// amplitude-1 quake (X, Y) offset pairs, one per quake step
UCHAR quake_tbl1[32] =
{
    0,   // 0 //
    1,   // 1 //
    0,   // 2 //
    0,   // 3 //
    0,   // 4 //
    0,   // 5 //
    0,   // 6 //
    1,   // 7 //
    1,   // 8 //
    1,   // 9 //
    0,   // 10 //
    0,   // 11 //
    0,   // 12 //
    1,   // 13 //
    0,   // 14 //
    0,   // 15 //
    0,   // 16 //
    0,   // 17 //
    0,   // 18 //
    0,   // 19 //
    0,   // 20 //
    1,   // 21 //
    0,   // 22 //
    1,   // 23 //
    0,   // 24 //
    0,   // 25 //
    0,   // 26 //
    0,   // 27 //
    1,   // 28 //
    1,   // 29 //
    0,   // 30 //
    0    // 31 //
};

// amplitude-2 quake (X, Y) offset pairs, one per quake step
UCHAR quake_tbl2[32] =
{
    0,   // 0 //
    2,   // 1 //
    0,   // 2 //
    0,   // 3 //
    0,   // 4 //
    2,   // 5 //
    0,   // 6 //
    3,   // 7 //
    1,   // 8 //
    0,   // 9 //
    0,   // 10 //
    1,   // 11 //
    0,   // 12 //
    2,   // 13 //
    0,   // 14 //
    0,   // 15 //
    0,   // 16 //
    2,   // 17 //
    0,   // 18 //
    0,   // 19 //
    2,   // 20 //
    1,   // 21 //
    0,   // 22 //
    2,   // 23 //
    0,   // 24 //
    2,   // 25 //
    0,   // 26 //
    0,   // 27 //
    1,   // 28 //
    1,   // 29 //
    0,   // 30 //
    2    // 31 //
};

// Scr_rasta state
static LONG sinpuku = 64;  // divisor for sin_tbl
static LONG hacho = 2;     // phase step per line
static LONG speed = 2;     // phase advance per call
static LONG mode = 0;      // unused

VOID Scr_effect(VOID)
{
    ULONG Amp; // quake amplitude selector: 1 small, 2 large

    if (G.Status_flg & STAT_QUAKE_SMALL)
    {
        Amp = 1;
    }
    else if (G.Status_flg & STAT_QUAKE_LARGE)
    {
        Amp = 2;
    }
    else
    {
        return;
    }
    Scr_quake(Amp);
}

VOID Scr_quake(ULONG Amp)
{
    ULONG Idx; // index of the current (X, Y) pair in the quake table
    LONG i;    // scanline index, 0..0xEF
    LONG D1; // X offset from the quake table
    LONG D2; // Y offset from the quake table
    LONG Ofs; // Y draw offset of the current double buffer

    Line.Quake_ctr0 = (Line.Quake_ctr0 + 1) & 0xF;
    Idx = Line.Quake_ctr0;
    Idx *= 2;

    if (Amp == 1)
    {
        D1 = quake_tbl1[Idx];
        D2 = quake_tbl1[Idx + 1];
    }
    else
    {
        D1 = quake_tbl2[Idx];
        D2 = quake_tbl2[Idx + 1];
    }

    if (G.Status_flg & STAT_QUAKE_RASTA)
    {
        Scr_rasta(D1, D2);
        return;
    }

    Ofs = Main.pDb->Draw.ofs[1];

    line_mode_set(0, 7);

    i = 0;
    do
    {
        line_trans(i, -D1, D2, Ofs);

        i++;
    } while (i != 0xF0);

    line_scr_end();
}

VOID Scr_rasta(ULONG Amp_x, ULONG Amp_y)
{
    LONG i;    // scanline index, 0..0xEF
    ULONG D0; // running index into sin_tbl
    LONG Ofs; // Y draw offset of the current double buffer

    Line.Line_ctr0 += speed;
    D0 = Line.Line_ctr0;
    Ofs = ((Main.pDb)->Draw).ofs[1];
    line_mode_set(0, 7);
    i = 0;
    do
    {
        D0 = (D0 + hacho) & 0xFF;
        line_trans(i, -Amp_x, (LONG)sin_tbl[D0] / sinpuku + Amp_y, (LONG)Ofs);
        i++;
    } while (i != 0xF0);
    line_scr_end();
}

VOID line_trans(LONG Line_no, LONG Slide_ofs, LONG Copy_ofs, LONG Draw_ofs)
{
    register DR_MOVE* pMove; // move primitive for this scanline
    RECT Rect; // source rectangle of the one-line copy
    register ULONG D0; // destination Y of the line in VRAM
    register ULONG Id; // current double-buffer index
    register LONG D1; // source line number after the copy offset
    register LINE_SCR* pLine; // local alias for global Line state

    if ((Slide_ofs | Copy_ofs) != 0 && Slide_ofs <= 0)
    {
        pLine = &Line;
        D0 = Line_no + Draw_ofs;
        Id = G.Cbuf_id;

        pMove = &Line.Line_move[Id][Line_no];

        Rect.x = -Slide_ofs;
        Rect.w = Slide_ofs + 0x140;
        Rect.h = 1;

        D1 = Line_no + Copy_ofs;
        if (D1 >= 0xF0)
        {
            Rect.y = Draw_ofs + 0xEF;
        }
        else if (D1 < 0)
        {
            Rect.y = Draw_ofs;
        }
        else
        {
            Rect.y = D0 + Copy_ofs;
        }

        SetDrawMove(pMove, &Rect, 0, D0);

        if (Copy_ofs < 0)
        {
            addPrim(pLine->pOt, pMove);
            return;
        }
        catPrim(pLine->pPrim_keep0, pMove);

        pLine->pPrim_keep0 = (ULONG*)pMove;
    }
}

VOID line_scr_end(VOID)
{
    *Line.pPrim_keep0 = (*Line.pPrim_keep0 & 0xFF000000) | (Line.Keep_tag0 & 0xFFFFFF);
}

VOID line_mode_set(ULONG Ot_no, ULONG Prio)
{
    LINE_SCR* pLine; // local alias for global Line state
    tagGLOBAL* pG; // local alias for global G state
    ULONG* pOt; // ordering-table slot the line primitives chain from
    ULONG* pNull; // empty primitive that anchors the chain
    ULONG Id; // current double-buffer index

    pG = &G;
    pLine = &Line;
    Id = G.Cbuf_id;
    // there is no default case, so pOt is uninitialised if Ot_no is above 2
    switch (Ot_no)
    {
    case 0:
        pOt = &pG->Ot0[Id][Prio];
        break;
    case 1:
        pOt = &pG->Ot1[Id][Prio];
        break;
    case 2:
        pOt = &pG->Ot2[Id][Prio];
        break;
    }
    pNull = &pLine->Null_prim[Id];
    addPrim(pOt, pNull);
    pLine->Keep_tag0 = *pNull;
    pLine->pPrim_keep0 = pNull;
    pLine->pOt = pOt;
}

VOID Line_work_init(VOID)
{
    Line.Null_prim[0] = 0;
    Line.Null_prim[1] = 0;
}
