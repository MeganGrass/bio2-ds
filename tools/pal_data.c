/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLES-00975 (Leon), SLES-10975 (Claire)
 *  SLES-00974 (Leon), SLES-10974 (Claire)
 *  SLES-00973 (Leon), SLES-10973 (Claire)
 *  SLES-00976 (Leon), SLES-10976 (Claire)
 *  SLES-00972 (Leon), SLES-10972 (Claire)
 *
 *  tools\pal_data.c
 */

/*
    Builds the Italian, German, French, Spanish or UK English disc tree from the USA Dual Shock dump and the dump
    of the same disc of the language, and fills the tables of Bio2\locale\it-it, Bio2\locale\de-de, Bio2\locale\fr-fr,
    Bio2\locale\es-es or Bio2\locale\en-gb that depend on it. The dumps are only read. The disc is read from the DS dump:
    SLUS_007.48 is disc 1 (Leon; Italian SLES-00975, SLES_009.75, German SLES-00974, SLES_009.74, French SLES-00973,
    SLES_009.73, Spanish SLES-00976, SLES_009.76, UK English SLES-00972, SLES_009.72; folder PL0, tables under
    locale\<language>\LEON), SLUS_007.56 is disc 2 (Claire; Italian SLES-10975, SLES_109.75, German SLES-10974,
    SLES_109.74, French SLES-10973, SLES_109.73, Spanish SLES-10976, SLES_109.76, UK English SLES-10972,
    SLES_109.72; folder PL1, tables under locale\<language>\CLAIRE).

    usage, from the project root:
        tools\pal_data.exe <ds dump> <language dump> <out folder> [-b <build folder>] [-l <it|de|fr|es|gb>]
        tools\pal_data.exe -v <ds dump> [<build folder>]

    The language is that of the executable the language dump holds (SLES_009.75 or SLES_109.75: Italian, locale\it-it;
    SLES_009.74 or SLES_109.74: German, locale\de-de; SLES_009.73 or SLES_109.73: French, locale\fr-fr; SLES_009.76 or
    SLES_109.76: Spanish, locale\es-es; SLES_009.72 or SLES_109.72: UK English, locale\en-gb); -l names it instead and must
    agree with the dump. Both discs of a language use the same file list.

    UK English is not a translation. The UK discs are the English data of the original game in the PAL layout, and
    the Dual Shock English discs hold the same pictures and tables with later fixes, so the DS disc is the base of
    the UK tree as it is and the tool takes from the UK dump only what is UK English (see put_uk_files). A header of
    Bio2\locale\en-gb holds its own copy of every table, the ones equal to the en-us tables included: the tool
    writes it like the header of any other language.

    The first form copies the DS tree to <out folder>, takes the pictures and captions of COMMON\DATA of the
    language dump, composes the Dual Shock pictures END00.TIM, END18.TIM, ST1_.TIM, DIED0B.DIE and PADDDSU.TIM
    from DS and language parts, puts the room text of the language into the English message block of the rooms with
    the page times of the DS messages, moves the files of the mkpsxiso XML to their new sectors and rewrites
        Bio2\locale\<language>\<LEON|CLAIRE>\FILE_LOC.H   size, sector and checksum of every file
        Bio2\locale\<language>\MAP_FPOS.H                checksums of the map pages of MAPS.PIX (the same for both discs)
        Bio2\locale\<language>\MEMO_FPOS.H               size, sector and checksum of every entry of FILES.TIM (the same
                                                       for both discs)
    With -b (build\PlayStation\disc-<1|2>-<it-it|de-de|fr-fr|es-es> after "make [DISC=2] LOCALE=<IT_IT|DE_DE|FR_FR|ES_ES>") it
    also installs the built overlays and the executable. The enemy archive CDEMD0.EMS (disc 1) or CDEMD1.EMS (disc 2) stays
    the en-us one, and the PAL builds use the en-us FILE_EMD.H. When a header changes, run make again and then this tool again; the second run changes no header.

    -v computes the tables from the unmodified DS dump and compares them with the en-us headers of its disc.

    Build (Visual Studio x64 prompt, from the project root):
        cl /nologo /O2 /MT /W4 /utf-8 /D_CRT_SECURE_NO_WARNINGS /Itools\msg /Fotmp\ /Fetools\pal_data.exe tools\pal_data.c
           tools\msg\msg_core.c tools\msg\msg_tables.c tools\msg\msg_text.c tools\msg\msg_chars.c user32.lib advapi32.lib
*/

#include <windows.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "msg/msg_core.h"

#define PATH_N      1024
#define DS_EXE_1    "SLUS_007.48"
#define DS_EXE_2    "SLUS_007.56"
#define MARKER      "pal_data.out"
#define MAX_ENT     2048
#define STAGES      7
#define MAP_PAGE    0x8000
#define EM_SLOTS    300
#define SCREEN_W    320
#define SCREEN_H    240
#define NOTICE_TOP  90      /* rows of the notice of END18.TIM */
#define NOTICE_END  146
#define TEXT_GREY   25     /* letter level of the END14.TIM of the language (the same in Italian, German, French and Spanish) */

/*
    COMMON\DATA files taken from the disc of the language as they are. Disc 2 of the language holds byte-identical
    copies of all of them, as the DS discs do among themselves, so one list serves Leon and Claire. The list is the
    same for Italian, German, French and Spanish: the 33 files that differ from the DS disc on the German, French and Spanish discs are
    these 31 plus END00.TIM (composed below) and TMOJI.TIM (left as the DS disc has it, see below). "DS" is the USA Dual
    Shock dump, "language" the dump of the Italian, German, French or Spanish disc. German umlauts are written ae, oe, ue here
    French and Spanish accents are left off.

    CONFIG.TIM      TIM, 8 bits per pixel, 256 x 256, one 256-entry CLUT (identical on both). Sprite sheet of the
                    option screen: font rows, then the button captions CANCEL, OK/ATTACK, CANCEL/RUN, RUN, STATUS, NO
                    USE. Only rows 0 to 63 differ (Italian: ANNULLA, OK/ATTACCA, ANNULLA/ESEGUI, ESEGUI, STATUS, NON
                    UTILIZZATO; German, rows 0 to 61: ABBRUCH, OK/ANGRIFF, ABBRUCH/LAUFEN, LAUFEN, STATUS, UNBENUTZT;
                    French, rows 0 to 61: ANNULER, OK/ATTAQUER, ANNULER/COURIR, COURIR, ETAT, NON VALABLE;
                    Spanish, rows 0 to 63: CANCELAR, ACEPTAR/ATACAR, CANCELAR/CORRER, CORRER, ESTADO, NO UTILIZADA).
                    Config_init (CONFIG.C) loads it into CNF_TIM_BUF with Cd_read(CONFIG_TIM).
    COLOR.TIM       raw 320 x 240, 16 bits, no TIM header. Brightness adjustment page of the option screen: colour
                    bars, a red line and a framed text box; the box text is the only difference (rows 120 to 192
                    differ, in French and Spanish rows 120 to 211; English "For the best picture,please adjust ...", Italian "Per
                    un'ottima definizione ...", German "Fuer die beste Bildabstimmung ...", French "Pour obtenir une
                    image parfaite, reglez ...", Spanish "Para conseguir la mejor imagen, por favor, ajusta el brillo de tu
                    monitor ..."). Shown when the option row 4 is entered: Config_fade_out_wait sets
                    Cnf_lit to 1 and Config_lrgb (CONFIG.C) reads lrgb_file[Cnf_lit] into SCRL_BUF.
    GWARNING.TIM    TIM, 16 bits, 320 x 240 (20 byte header). The violence warning over a dark picture of the police
                    station front; the words are in rows 108 to 140, which are the only rows that differ ("This game
                    contains scenes of explicit violence and gore." becomes "Questo gioco contiene scene violente e
                    sanguinose.", "Dieses Spiel enthaelt Szenen, in denen Gewalt deutlich dargestellt wird." or "Ce jeu contient de
                    nombreuses scenes de violence." or "Este juego contiene escenas sangrientas y violentas explicitas.", rows
                    109 to 152 in Spanish, with the heading "Advertencia:"). Logo (MAIN.C) loads it into SCRL_BUF.
    PADDU.TIM       raw 320 x 240, 16 bits. Key configuration page for the standard (digital) pad: the title KEY
                    CONFIG. and the button captions (NO USE, CHANGE, AIM, FORWARD, L.TURN, R.TURN, BACKWARD, UPPER
                    ATTACK, LOWER ATTACK); rows 21 to 202 differ (Italian CONFIG.TASTI, German TASTEN KONFIG., French
                    CONFIG.TOUCHES, rows 19 to 202; Spanish CONFIG. BOTONES, NO UTILIZADA, CAMBIAR, APUNTAR, ADELANTE,
                    GIRAR IZDA., GIRAR DCHA., ATRAS, ATAQUE ALTO, ATAQUE BAJO). Config_lrgb (CONFIG.C) reads it as lrgb_file[0], when option row 1
                    is entered with Cnf_pad_md_sw 4 (the digital pad). The DS PADDU.TIM is not the English PAL PADDU.TIM, so only the disc of the language is a
                    source. PADDDSU.TIM is composed from it below.
    ST0.TIM, ST1.TIM
                    status screen files. Two TIMs: the first (8 bits, 256 x 256, four CLUT rows, 67616 bytes) is the
                    picture of the screen and is identical on the DS and language discs; the second (4 bits, 256 x 72,
                    21 CLUT rows) is the strip of words (EXIT, Fine, Caution, Danger, Poison, FILE, MAP, ITEM, EXIT,
                    OPTION, EQUIP, USE, CHECK, COMBN, AUTO, MANUAL) and is the only part that differs. The two files differ from
                    each other in the first TIM only, their word strips are equal. Status_init_m (STATUS.C) loads ST0.TIM in disc 1 and ST1.TIM in disc
                    2 for the normal game; in the Extreme Battle it picks ST0.TIM, ST1.TIM or ST1_.TIM from
                    G.SaveData.Player_life.
    MAPS.PIX        20 map pages of 0x8000 bytes (MAP_PAGE), no header: 4 bits per pixel, 256 x 256, each page loaded
                    through maps_floc into ST_LOAD_BUF and uploaded to VRAM at (0x1C0, 0x100), 64 halfwords wide.
                    Each page carries the area name (CITY AREA becomes AREA CITTADINA in Italian) and every page
                    differs. St_menu0_map (ST_SUB00.C). The tool recomputes MAP_FPOS.H from it.
    FILES.TIM       TIMs one after another, each on a sector of 0x800 bytes (216 found in the DS file, 215 in the
                    Italian one, 225 in the German one, 187 entries of fits_floc in the French one, 191 in the Spanish one): documents of the file menu, each an 8 bit 128 x 256 picture
                    followed by 4 bit 256 x 144, 176, 128 or 112 pages of text. 207 of the TIMs differ between the
                    DS and the Italian disc, almost every text page. file_moji_load (ST_SUB00.C) reads one entry at
                    a time through the entry of fits_floc (locale\<language>\MEMO_FPOS.H, size, sector and checksum;
                    fits_entries describes the entries). The Italian file is 24576 bytes shorter than the DS one
                    (5232640 against 5257216), the German one 212992 bytes longer (5470208), the French one
                    98304 bytes shorter (5158912) and the Spanish one 4096 bytes longer (5261312), so FILE_LOC.H and
                    MEMO_FPOS.H hold the layout of the language; fill_fpos_fits writes the entries from the file.
    OPEN03.TIM, OPEN04.TIM
                    TIM, 4 bits, 512 x 256, one 16-entry CLUT. Pages of the opening scroll: the story of Raccoon City
                    (left column) and of the scenario hero (right column). The DS pages are Japanese, those of the language
                    discs Italian, German, French and Spanish. Opening_init (OPENING.C) loads OPEN00 to OPEN03 for every scene and
                    OPEN04 for scene 3.
    END12.TIM, END14.TIM
                    raw 320 x 240, 16 bits. Ending pictures (a gas-masked soldier, a block of tofu in a beret) with
                    the notice that another scenario can be played. The rows that differ from DS, which equals the
                    English PAL file there, are 94 to 124 (END12) and 94 to 126 (END14) in Italian ("Salvando la
                    seguente posizione avrete accesso a un nuovo scenario."), 93 to 125 and 94 to 129 in German
                    ("Sie koennen ein anderes Szenario spielen, wenn Sie einen neuen Spielstand anlegen.", two lines
                    centred) and 94 to 125 and 94 to 127 in French ("Vous pouvez jouer un autre scenario si vous faites
                    une nouvelle sauvegarde.", two left aligned lines) and 94 to 124 in both files in Spanish ("Puedes jugar en otro
                    escenario si guardas nuevos datos.", two left aligned lines). Ending_tim_load(2) and (4) read them (cases 8 and
                    11 of Ending_fade_unk, ENDING.C) when Zapping_flg bit 0x13 or 0x14 was set by the clear. END14.TIM
                    also serves as the source of the words of END18.TIM, see make_end18.
    DIED00.DIE, DIED01.DIE, DIED0C.DIE to DIED0F.DIE
                    death screens, each a file that starts with a TIM (8 bits, 256 x 192, 256-entry CLUT) followed by
                    data that is not touched (the CLUT and everything after the picture are identical on both discs).
                    "YOU DIED" in blood letters over a blood splash becomes "SEI MORTO" (Italian; exactly rows 1 to 63
                    differ, in every file) or "SIE SIND TOT" (German; the words start in row 0, so rows 0 to 63 differ,
                    DIED0F has row 63 as DS) or "VOUS ETES MORT" (French; rows 0 to 62 differ, in every file) or "ESTAS MUERTO" (Spanish; exactly rows 1 to
                    63 differ, in every file, as in Italian). Die_spr_load (DIESPR.C) reads DIED00 for player Id 0 and unknown Ids,
                    DIED01 for 1, 3, 5, 7 and 9, and DIED0C to DIED0F for 0x0C to 0x0F (0x0E and 0x0F are set for the
                    sub player). DIED0B.DIE (Id 0x0B) is composed.
    OPNL.CPT, OPNC.CPT, OPNW.CPT, R108.CPT, R40X.CPT, R700L.CPT, R700C.CPT, R703L.CPT, R703C.CPT, R704L.CPT, R704C.CPT
                    movie subtitle files, a run of 256 x 32 pictures one after another, one for each line of the table
                    of the same name in locale\<language>\CAPTION_TBL.H (OPNW.CPT serves Caption_opnw and
                    Caption_opnw2); the files of the language hold exactly one picture for each table row. Each pixel
                    is one byte of grey (the code stores it as R = G = B, 24 bits) and a pair of 0 bytes is followed
                    by a count of further 0 pixels. Decomp_caption (MOVIE.C) expands 0x800 pixels each frame to a
                    total of 0x2000; Caption_print uploads it 384 halfwords wide (CAPTION_WH) at Pos_x, Pos_y of the
                    CAPTION_TBL row while the movie plays. The DS discs hold Japanese subtitles in them (the USA
                    build does not read them), the Italian, German, French and Spanish discs subtitles of their language. The sizes
                    differ.
    R204L16.PIX, R204C16.PIX
                    the subtitle of the movie 10 of Movie_tbl (Caption_r204), uncompressed: raw 256 x 32, 16 bits,
                    16384 bytes (CAPTION_RAW, CAPTION_WH_RAW); the Leon disc loads the L file, the Claire disc the C
                    file. Japanese on DS, "Oddio..." / "Mio Dio..." in Italian, German words in German, "Bon sang..." /
                    "Qu'est-ce que..." in French, "Cielos..." / "Dios mio..." in Spanish.
                    Caption_set (MOVIE.C) loads it straight to CAPTION_IMAGE_BUF.
*/
static const char* const g_data_files[] =
{
    "CONFIG.TIM", "COLOR.TIM", "GWARNING.TIM", "PADDU.TIM", "ST0.TIM", "ST1.TIM", "MAPS.PIX", "FILES.TIM",
    "OPEN03.TIM", "OPEN04.TIM", "END12.TIM", "END14.TIM",
    "DIED00.DIE", "DIED01.DIE", "DIED0C.DIE", "DIED0D.DIE", "DIED0E.DIE", "DIED0F.DIE",
    "OPNL.CPT", "OPNC.CPT", "OPNW.CPT", "R108.CPT", "R40X.CPT", "R700L.CPT", "R700C.CPT", "R703L.CPT",
    "R703C.CPT", "R704L.CPT", "R704C.CPT", "R204L16.PIX", "R204C16.PIX",
};

/* what differs between the languages the tool builds */
typedef struct
{
    const char* id;         /* value of the -l option */
    const char* dir;        /* Bio2\locale subfolder and build folder suffix */
    const char* name;
    const char* macro;      /* value of LOCALE in the makefile */
    const char* exe[2];     /* executable of disc 1 and disc 2 */
    int died_first_row;     /* first picture row of the words of the DIED00.DIE of the language, see make_died0b */
    int uk;                 /* UK English: the DS disc is kept but for the files of put_uk_files, no room text */
} Lang;

static const Lang g_langs[] =
{
    {"it", "it-it", "Italian", "IT_IT", {"SLES_009.75", "SLES_109.75"}, 1, 0},
    {"de", "de-de", "German", "DE_DE", {"SLES_009.74", "SLES_109.74"}, 0, 0},
    {"fr", "fr-fr", "French", "FR_FR", {"SLES_009.73", "SLES_109.73"}, 0, 0},
    {"es", "es-es", "Spanish", "ES_ES", {"SLES_009.76", "SLES_109.76"}, 1, 0},
    {"gb", "en-gb", "UK English", "EN_GB", {"SLES_009.72", "SLES_109.72"}, 0, 1},
};

static const Lang* g_lang = &g_langs[0];

/* one placed element of the XML: a file with an offs attribute, or the dummy */
typedef struct
{
    char source[160];       /* with backslashes; empty for the dummy */
    int mixed;
    long offs;              /* in the DS XML */
    long sectors;           /* in the DS tree */
    long new_offs;
    long size;              /* bytes of the output file */
} Ent;

typedef struct
{
    char* p;
    long n;
} Text;

static Ent g_ent[MAX_ENT];
static int g_nent;
static int g_changed_headers;

/* what differs between the two discs; set by select_disc from the DS dump */
static int g_disc;
static const char* g_ds_exe;
static const char* g_exe;
static const char* g_player;       /* folder of the player's rooms, voices and enemy overlays */
static const char* g_ems_file;     /* the enemy overlay archive the disc reads */
static const char* g_ems_tab;      /* prefix of its tables in FILE_EMD.H */
static const char* g_terminal;     /* the room whose terminal text splits over more messages */
static char g_loc_h[PATH_N];
static char g_en_loc_h[PATH_N];
static char g_en_emd_h[PATH_N];

static void die(const char* what, const char* arg)
{
    fprintf(stderr, "pal_data: %s%s%s\n", what, arg ? ": " : "", arg ? arg : "");
    exit(1);
}

static void join(char* out, const char* a, const char* b)
{
    if (snprintf(out, PATH_N, "%s\\%s", a, b) >= PATH_N)
    {
        die("path too long", b);
    }
}

static unsigned char* load(const char* path, long* n)
{
    unsigned char* p;
    char err[MSG_ERR];
    if (!msg_read_file(path, &p, n, err))
    {
        die(err, NULL);
    }
    return p;
}

static void save(const char* path, const void* p, long n)
{
    FILE* f = fopen(path, "wb");
    if (!f || fwrite(p, 1, (size_t)n, f) != (size_t)n || fclose(f))
    {
        die("cannot write", path);
    }
}

static long file_size(const char* path)
{
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!GetFileAttributesExA(path, GetFileExInfoStandard, &a))
    {
        die("missing file", path);
    }
    return (long)a.nFileSizeLow;
}

static int exists(const char* path)
{
    return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
}

/* the language whose executable a dump holds, NULL when none */
static const Lang* detect_lang(const char* dump)
{
    size_t k;
    for (k = 0; k < sizeof(g_langs) / sizeof(g_langs[0]); k++)
    {
        char path[PATH_N];
        join(path, dump, g_langs[k].exe[0]);
        if (exists(path))
        {
            return &g_langs[k];
        }
        join(path, dump, g_langs[k].exe[1]);
        if (exists(path))
        {
            return &g_langs[k];
        }
    }
    return NULL;
}

/* the disc a DS dump holds; its exe name is the only mark */
static int select_disc(const char* ds)
{
    char path[PATH_N];
    const char* dir;
    join(path, ds, DS_EXE_1);
    g_disc = exists(path) ? 1 : 0;
    if (!g_disc)
    {
        join(path, ds, DS_EXE_2);
        g_disc = exists(path) ? 2 : 0;
    }
    if (!g_disc)
    {
        return 0;
    }
    g_ds_exe = g_disc == 1 ? DS_EXE_1 : DS_EXE_2;
    g_exe = g_lang->exe[g_disc - 1];
    g_player = g_disc == 1 ? "PL0" : "PL1";
    g_ems_file = g_disc == 1 ? "CDEMD0.EMS" : "CDEMD1.EMS";
    g_ems_tab = g_disc == 1 ? "cdemd0" : "cdemd1";
    g_terminal = g_disc == 1 ? "ROOM6130" : "ROOM6131";
    dir = g_disc == 1 ? "LEON" : "CLAIRE";
    snprintf(g_loc_h, sizeof(g_loc_h), "Bio2\\locale\\%s\\%s\\FILE_LOC.H", g_lang->dir, dir);
    snprintf(g_en_loc_h, sizeof(g_en_loc_h), "Bio2\\locale\\en-us\\%s\\FILE_LOC.H", dir);
    snprintf(g_en_emd_h, sizeof(g_en_emd_h), "Bio2\\locale\\en-us\\%s\\FILE_EMD.H", dir);
    return 1;
}

/* ------------------------------------------------------------------ output folder */

static void full_dir(const char* path, char* out)
{
    DWORD n = GetFullPathNameA(path, PATH_N - 2, out, NULL);
    if (!n || n >= PATH_N - 2)
    {
        die("unusable path", path);
    }
    if (out[n - 1] != '\\')
    {
        strcat(out, "\\");
    }
}

static int inside(const char* a, const char* b)
{
    return !_strnicmp(a, b, strlen(b));
}

/* the output must be apart from both dumps, and empty or made by this tool */
static void check_out(const char* out, const char* ds, const char* lg)
{
    char o[PATH_N];
    char d[PATH_N];
    char i[PATH_N];
    char p[PATH_N];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    full_dir(out, o);
    full_dir(ds, d);
    full_dir(lg, i);
    if (inside(o, d) || inside(d, o) || inside(o, i) || inside(i, o))
    {
        die("the output folder overlaps a game dump", out);
    }
    join(p, out, MARKER);
    if (exists(p))
    {
        return;
    }
    join(p, out, "*");
    h = FindFirstFileA(p, &fd);
    if (h != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (strcmp(fd.cFileName, ".") && strcmp(fd.cFileName, ".."))
            {
                die("the output folder is not empty and was not made by this tool", out);
            }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    CreateDirectoryA(out, NULL);
    join(p, out, MARKER);
    save(p, "", 0);
}

static void copy_file(const char* from, const char* to)
{
    SetFileAttributesA(to, FILE_ATTRIBUTE_NORMAL);
    if (!CopyFileA(from, to, FALSE))
    {
        die("cannot copy to", to);
    }
    SetFileAttributesA(to, FILE_ATTRIBUTE_NORMAL);
}

/* copies the DS tree; the XML and the executable are written by their own steps */
static void copy_tree(const char* from, const char* to, int top)
{
    char pattern[PATH_N];
    char a[PATH_N];
    char b[PATH_N];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    join(pattern, from, "*");
    h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE)
    {
        die("cannot list", from);
    }
    CreateDirectoryA(to, NULL);
    do
    {
        const char* dot = strrchr(fd.cFileName, '.');
        if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, ".."))
        {
            continue;
        }
        join(a, from, fd.cFileName);
        join(b, to, fd.cFileName);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            copy_tree(a, b, 0);
        }
        else if (!top || !dot || _stricmp(dot, ".xml"))
        {
            copy_file(a, b);
        }
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

/* ------------------------------------------------------------------ COMMON\DATA */

/*
    Image files of COMMON\DATA and what happens to them. The files taken whole from the disc of the language are listed at
    g_data_files, the composed ones are described at their functions below (END00, END18, ST1_, DIED0B, PADDDSU).
    Every other file stays as the DS disc has it. Formats are as the code reads them.

    Left unchanged because no source exists (the file is not on the Italian, German, French or Spanish discs):

    file          format                    shows                             loaded by
    RES_MOJI.TIM  TIM 8 bit, 256 x 256      Extreme Battle result words       Result_init (RESULT.C), into
                                            (RESULT, NEW RECORD, TRY TO NEXT  RESULT_MOJI_TIM_BUF
                                            LEVEL!!, BEST PLAY, NOW PLAY,
                                            YOU ARE GREAT!!), a Latin glyph
                                            sheet, Japanese name strips
    SELECT_W.TIM  TIM 8 bit, 256 x 256      weapon pictures, a glyph sheet,   Select_bg_load (SELECT.C), the
                                            the words PLAYER SELECT           Extreme Battle character select
    EXTITLE1.TIM  TIM 8 bit, 256 x 256      the logo "Extreme Battle"         Title_ex_init (TITLE.C)
    OPEN05.TIM    TIM 4 bit, 256 x 256      Japanese briefing text, white     Ex_Battle_init (EX_BATTLE.C),
                                            on black                          Ex_open_tbl[0]
    END19.TIM     TIM 4 bit, 256 x 256,     Japanese ending text of the       Ending_init (ENDING.C) when
                  16 colours                Extreme Battle                    SYS_EX_BATTLE is set
    STG.NXT       TIM 8 bit, 256 x 40, at   "STAGE CLEAR"; the rest of the    Door_proc_ex_init (DOOR_EX.C),
                  the start of 25512 bytes  file is data of the clear screen  into DOOR_EX_DATA_ADDR

    Pictures with no text that exist only on the DS discs, left as they are:
        EXTITLE.TIM   raw 320 x 240 with a TIM header: the title background of the Extreme Battle (Title_ex_init)
        RESULT.TIM    the same format: a plaque (Result_init); SELECT_B.TIM: a room (Select_bg_load)
        OPEN06.TIM    TIM 8 bit, grey fill; OPEN07.TIM: noise (Ex_Battle_init)
        END15.TIM, END16.TIM, END17.TIM   raw 320 x 240: a helicopter, a helicopter with a pot, a dawn landscape
                      (Ending_tim_load 5, 6 and 7)
        CLEAR1.PIX, CLEAR2.PIX   raw 320 x 240: the hall of the police station and a corridor (Door_proc_ex_init
                      reads CLEAR2.PIX when Stage_no is 5, else CLEAR1.PIX)

    TMOJI.TIM exists on the Italian, German, French and Spanish discs (TIM 8 bit, 384 x 256, two CLUT rows, loaded by
    Title_bg_load, TITLE.C) but is the PAL layout. It has the Italian (German: DRUECKEN SIE EINE TASTE, NEUES SPIEL,
    SPIEL LADEN, OPTIONEN, NORMAL, LEICHT, ENDE, SPIELSTART; French: APPUYER SUR UNE TOUCHE, NOUVELLE PARTIE, CHARGER
    PARTIE, OPTIONS, NORMAL, FACILE, QUITTER, DEMARRER LE JEU; Spanish: PULSA UN BOTON, NUEVA PARTIDA, CARGAR PARTIDA,
    OPCIONES, NORMAL, FACIL, SALIR, EMPEZAR JUEGO) words for PRESS ANY BUTTON, NEW GAME, LOAD GAME, OPTION, NORMAL, EASY,
    EXIT and GAME START, and none of the DS entries ORIGINAL GAME, ARRANGE GAME, ROOKIE, U.S.A. VERSION, CONTINUE,
    RESULT, LV.1 to LV.3 or the DUAL SHOCK strips, so the DS file is kept (English) for all four languages.

    Checked and needing nothing:

    ITPS.ITP      100 blocks of 0x3000 bytes, one for each item Id. A block is a TIM (8 bit, 112 x 72, 256 colours,
                  0x21A0 bytes) followed by two 40 x 30 8 bit icons at +0x21A0 (Sce_Item_get, SCE2.C; St_com_inspect,
                  ST_SUB00.C). The Italian, German, French and Spanish discs have the English PAL file, which differs from DS in blocks 19
                  and 36 only (other pictures in PAL), so nothing of the language exists.
    ITEMALL.PIX   106 icons of 40 x 30, 8 bit, 1200 bytes each (St_init01, ST_SUB01.C; Status_init_m, STATUS.C).
                  As ITPS.ITP: the Italian, German, French and Spanish files equal the English PAL one and differ from DS in icons 19 and 36
                  only.
    MIX.PIX       14 icons of the same size (St_com_mix, ST_SUB00.C). Identical on all discs.
    Identical on the DS and the discs of the language:
        CORE00.ESP, CORE01.TIM (raw, restored by Config_exit), END10.TIM, END11.TIM, END13.TIM (raw 320 x 240: Leon,
        Claire with Sherry, a man in an alley), OPEN00.TIM to OPEN02.TIM and OPEN10.TIM to OPEN14.TIM (opening
        pictures without text), SPY_LOGO.TIM and TOFULOGO.TIM ("The Survivor", Title_spy_init), TIT_BG.TIM,
        TITLE_O.TIM and TITLE_O2.TIM (title pictures), TYPE00.PIX (a typewriter, Cardaccess_init), ST_FILE.TIM,
        ST_FILE.TS, ST_FILE.TM2, ST_MOJI.TIM, ST4_FONT.TIM, ST6_FONT.TIM, SELECT.TIM, SELECTH.TIM, SELECTH2.TIM and
        SELECTH3.TIM (cast names, profiles and the title PLEASE SELECT MAIN CAST in English; the code does not read
        them), WARNING.TIM (an English piracy notice, 320 x 240; Logo (MAIN.C) shows it first in the PAL locales) and TEX_PAL.TIM (the
        font sheet that the Italian, German, French and Spanish builds load in place of TEX.TIM, MAIN.C).
    Differing between DS and PAL, with the discs of the language equal to PAL, so not translations, and the DS files stay:
        TEX.TIM (4 bit, 1024 x 256: Latin and Japanese glyphs and effect sprites; Init_main, MAIN.C, in the builds
        other than Italian, German, French and Spanish) and ST1_FONT.TIM, ST2_FONT.TIM, ST3_FONT.TIM, ST5_FONT.TIM, ST7_FONT.TIM (Japanese kanji
        sheets, 4 bit, 256 x 256; Set_room, ROOM.C).
*/

/*
    END00.TIM is a TIM of 8 bits per pixel, 1024 x 256, one CLUT of 8 rows. Left to right it holds three item
    pictures with a frame (x 0 to 255, equal on every disc), two blocks of ending text (x 256 to 511 and 512 to
    767), and the glyph sheet of the ending text (x 768 to 1023). Ending_init (ENDING.C) loads it with
    Cd_read(END00_TIM) and maps it with Cclut 16 and Ctpage 8 for every ending other than the Extreme Battle.
    It is taken from the disc of the language, keeping the DS rows 48 to 63 of x 768 to 1023, the Japanese
    HUNK and TOFU name labels, which the Italian, German, French and Spanish pictures leave empty (checked below). The CLUT of
    the language is kept. The DS and English PAL files differ only in the glyph sheet, so only the Italian, German, French and Spanish
    discs have translated text blocks. The German, French and Spanish text blocks are laid out differently from the Italian
    ones (other line breaks and heights, a block of the Brad text and one of the G-virus text), and the German,
    French and Spanish glyph sheets have the same letters, digits and marks as the Italian one (the French and
    Spanish accents are drawn in the text blocks): the position of every line is in the per-locale Bio2\locale\<locale>\SPR_ENDING.H (Ending_glyph_Tbl and Ending_result_rec_tbl) and MSG_ENDING.H, which this file does not set.
*/
static void make_end00(const char* ds, const char* lg, const char* out)
{
    char a[PATH_N];
    char b[PATH_N];
    long na;
    long nb;
    unsigned char* d;
    unsigned char* i;
    long head;
    long width;
    long y;
    join(a, ds, "COMMON\\DATA\\END00.TIM");
    join(b, lg, "COMMON\\DATA\\END00.TIM");
    d = load(a, &na);
    i = load(b, &nb);
    /* TIM header 8 bytes, CLUT block (length at +8), image block header 12 bytes; the CLUTs stay those of the language */
    head = 8 + (long)*(unsigned*)(d + 8) + 12;
    width = *(unsigned short*)(d + head - 4) * 2L;
    if (na != nb || d[4] != 9 || head >= na || width != 1024 || memcmp(d, i, 20) || memcmp(d + head - 12, i + head - 12, 12))
    {
        die("END00.TIM is not the expected picture", NULL);
    }
    for (y = 48; y < 64; y++)
    {
        long at = head + y * width + 768;
        long x;
        for (x = 0; x < 256; x++)
        {
            if (i[at + x] != i[head + 48 * width + 1023])
            {
                die("END00.TIM: the label row of the language disc is not empty", NULL);
            }
        }
        memcpy(i + at, d + at, 256);
    }
    join(a, out, "COMMON\\DATA\\END00.TIM");
    save(a, i, nb);
    free(d);
    free(i);
}

/* loads COMMON\DATA\<name> of a tree */
static unsigned char* load_data(const char* root, const char* name, long* n)
{
    char rel[64];
    char p[PATH_N];
    snprintf(rel, sizeof(rel), "COMMON\\DATA\\%s", name);
    join(p, root, rel);
    return load(p, n);
}

static void save_data(const char* out, const char* name, const void* d, long n)
{
    char rel[64];
    char p[PATH_N];
    snprintf(rel, sizeof(rel), "COMMON\\DATA\\%s", name);
    join(p, out, rel);
    SetFileAttributesA(p, FILE_ATTRIBUTE_NORMAL);
    save(p, d, n);
}

/* bytes of the TIM that starts a block of n bytes: header, CLUT block when flagged, image block; -1 if none */
static long tim_size(const unsigned char* p, long n)
{
    long at = 8;
    int block;
    if (n < 20 || *(const unsigned*)p != 0x10)
    {
        return -1;
    }
    for (block = (p[4] & 8) ? 0 : 1; block < 2; block++)
    {
        long len;
        if (at + 12 > n)
        {
            return -1;
        }
        len = (long)*(const unsigned*)(p + at);
        if (len < 12 || len > n - at)
        {
            return -1;
        }
        at += len;
    }
    return at;
}

/*
    ST1_.TIM is a Dual Shock file of the status screen, 77536 bytes like ST0.TIM and ST1.TIM, with the same two TIMs:
    bytes 0 to 67615, the 8 bit 256 x 256 picture (four CLUT rows), which differs from the picture of ST1.TIM and
    ST0.TIM and stays as it is on the DS disc, and bytes 67616 to 77535, the 4 bit 256 x 72 strip of words (21 CLUT
    rows), which is the second TIM of the ST1.TIM of the language (the DS ST1_.TIM and ST1.TIM have equal strips and
    the ST0.TIM and ST1.TIM of the Italian, the German, the French and the Spanish disc too). The Italian, German, French and Spanish discs
    have no ST1_.TIM.
    Status_init_m (STATUS.C) reads it for G.SaveData.Player_life 3 of the Extreme Battle.
*/
static void make_st1_(const char* ds, const char* lg, const char* out)
{
    long nd;
    long ns;
    long ni;
    unsigned char* d = load_data(ds, "ST1_.TIM", &nd);
    unsigned char* s = load_data(ds, "ST1.TIM", &ns);
    unsigned char* i = load_data(lg, "ST1.TIM", &ni);
    long first = tim_size(d, nd);
    if (nd != ns || nd != ni || first < 0 || tim_size(s, ns) != first || tim_size(i, ni) != first
        || tim_size(d + first, nd - first) != nd - first || memcmp(d + first, s + first, (size_t)(nd - first))
        || tim_size(i + first, ni - first) != ni - first)
    {
        die("ST1_.TIM is not the expected picture", NULL);
    }
    memcpy(d + first, i + first, (size_t)(nd - first));
    save_data(out, "ST1_.TIM", d, nd);
    free(d);
    free(s);
    free(i);
}

/*
    DIED0B.DIE is a Dual Shock file of 77784 bytes, loaded by Die_spr_load (DIESPR.C) for the player Id 0x0B. It starts
    with a TIM (8 bits, 256 x 192, 256-entry CLUT, 49696 bytes) that equals the whole TIM of the DS DIED00.DIE, the
    English "YOU DIED" over the blood splash, followed by 28088 bytes of other data. The Italian, German, French and Spanish
    discs have no DIED0B.DIE. The rows of the words are taken from the DIED00.DIE of the language, the only rows in which
    it differs from the DS DIED00.DIE: rows 1 to 63 in Italian ("SEI MORTO"), rows 0 to 63 in German ("SIE SIND TOT",
    whose letters start in the first row), rows 0 to 62 in French ("VOUS ETES MORT", starting in the first row too;
    row 63 is the DS row, as in German) and rows 1 to 63 in Spanish ("ESTAS MUERTO"). In all of them the rows before and the rows 64 to 191, the CLUT and the data
    after the TIM stay (Lang.died_first_row).
*/
static void make_died0b(const char* ds, const char* lg, const char* out)
{
    long nd;
    long ni;
    unsigned char* d = load_data(ds, "DIED0B.DIE", &nd);
    unsigned char* i = load_data(lg, "DIED00.DIE", &ni);
    long size = tim_size(d, nd);
    long head;
    if (size < 0 || tim_size(i, ni) != size || d[4] != 9)
    {
        die("DIED0B.DIE is not the expected picture", NULL);
    }
    head = 8 + (long)*(unsigned*)(d + 8) + 12;
    /* same headers and CLUT, 128 halfwords (256 pixels) a row */
    if (memcmp(d, i, (size_t)head) || *(unsigned short*)(d + head - 4) != 128 || head + 64 * 256 > size)
    {
        die("DIED0B.DIE is not the expected picture", NULL);
    }
    memcpy(d + head + 256 * g_lang->died_first_row, i + head + 256 * g_lang->died_first_row,
           (size_t)(64 - g_lang->died_first_row) * 256);
    save_data(out, "DIED0B.DIE", d, nd);
    free(d);
    free(i);
}

/*
    PADDDSU.TIM (raw 320 x 240, 16 bits, no TIM header, despite the name) is the key configuration page for the
    Dual Shock (analog) pad: Config_lrgb (CONFIG.C) reads it as lrgb_file[2] when Cnf_pad_md_sw is 7. It is the English
    PADDU.TIM with another controller drawing: the two DS files differ in 1511 pixels (2939 bytes), all inside rows 66 to 162 and
    x 100 to 219 (the drawing behind the captions); everything else, captions included, is that of PADDU.TIM. The
    Italian, German, French and Spanish discs have no PADDDSU.TIM. The pixels in which the two DS files differ are written over the
    PADDU.TIM of the language, which must hold the DS PADDU.TIM values there (checked below; true for all four languages),
    so that the captions of the language (rows 21 to 202 of PADDU.TIM) and the DS drawing come together.
*/
static void make_padddsu(const char* ds, const char* lg, const char* out)
{
    long nd;
    long nu;
    long ni;
    unsigned char* d = load_data(ds, "PADDDSU.TIM", &nd);
    unsigned char* u = load_data(ds, "PADDU.TIM", &nu);
    unsigned char* i = load_data(lg, "PADDU.TIM", &ni);
    long k;
    if (nd != 320 * 240 * 2 || nu != nd || ni != nd)
    {
        die("PADDDSU.TIM is not the expected picture", NULL);
    }
    for (k = 0; k < nd; k += 2)
    {
        if (memcmp(d + k, u + k, 2))
        {
            if (memcmp(i + k, u + k, 2))
            {
                die("PADDDSU.TIM: the PADDU.TIM of the language disc differs where the controller drawing goes", NULL);
            }
            memcpy(i + k, d + k, 2);
        }
    }
    save_data(out, "PADDDSU.TIM", i, ni);
    free(d);
    free(u);
    free(i);
}

/* loads a 320 x 240 16-bit picture of COMMON\DATA, with or without a TIM header; returns its first pixel */
static unsigned short* load_screen(const char* root, const char* name, unsigned char** block, long* n)
{
    *block = load_data(root, name, n);
    if (*n == SCREEN_W * SCREEN_H * 2)
    {
        return (unsigned short*)*block;
    }
    if (*n != SCREEN_W * SCREEN_H * 2 + 20 || tim_size(*block, *n) != *n || (*block)[4] != 2)
    {
        die("not a 320 x 240 picture", name);
    }
    return (unsigned short*)(*block + 20);
}

/* channel c (0 red, 1 green, 2 blue) of a 15-bit pixel */
static int channel(unsigned short v, int c)
{
    return v >> (5 * c) & 31;
}

/*
    END14.TIM is the menu picture TITLE_O2.TIM darkened by a fixed level table for each channel, with the
    notice over it in grey letters of level TEXT_GREY. The table is read from the DS END14.TIM outside the
    rows of the notice, which gives the exact darkened picture under the words of the language.
*/
static void dark_tables(const unsigned short* dark, const unsigned short* src, int table[3][32])
{
    static int seen[3][32][32];
    int c;
    int v;
    int k;
    int p;
    memset(seen, 0, sizeof(seen));
    for (p = SCREEN_W * 2; p < SCREEN_W * (SCREEN_H - 2); p++)
    {
        if (p / SCREEN_W < NOTICE_TOP - 5 || p / SCREEN_W >= NOTICE_END + 5)
        {
            for (c = 0; c < 3; c++)
            {
                seen[c][channel(src[p], c)][channel(dark[p], c)]++;
            }
        }
    }
    for (c = 0; c < 3; c++)
    {
        int last = 0;
        for (v = 0; v < 32; v++)
        {
            int best = 0;
            for (k = 0; k < 32; k++)
            {
                if (seen[c][v][k] > seen[c][v][best])
                {
                    best = k;
                }
            }
            table[c][v] = seen[c][v][best] ? best : last;
            last = table[c][v];
        }
    }
}

/*
    Coverage (0 to 256) of the letters of the END14.TIM of the language at one pixel: how far the pixel rises from the
    darkened menu picture towards TEXT_GREY. Pixels that are not above it, such as the dark edge of the letters,
    count as none.
*/
static int ink(unsigned short pic, unsigned short src, int table[3][32])
{
    int grey = 0;
    int back = 0;
    int c;
    for (c = 0; c < 3; c++)
    {
        grey += channel(pic, c);
        back += table[c][channel(src, c)];
    }
    if (grey <= back || TEXT_GREY * 3 <= back)
    {
        return 0;
    }
    c = (grey - back) * 256 / (TEXT_GREY * 3 - back);
    return c > 256 ? 256 : c;
}

/*
    END18.TIM is a Dual Shock file, raw 320 x 240 with 16 bits and no TIM header, with the notice "You can play another
    scenario if you make a new save data." over EXTITLE.TIM, the title background of the Extreme Battle (a
    fog-covered, burning street full of zombies), in white letters with a black edge, inside a frame two pixels wide
    of black and near-black values. Black is stored as 0x8000. Ending_tim_load(8) in case 7 of Ending_fade_unk
    (ENDING.C) shows it when Ending_state_flg_0 has bit 0x10000, which Ending_score_set sets in a scenario B clear
    when Zapping_flg bit 0x15 was still clear. The Italian, German, French and Spanish discs have no END18.TIM, but END12.TIM and
    END14.TIM carry the same sentence in their language over other pictures.
    Source of each pixel: DS END18.TIM inside the frame equals EXTITLE.TIM (the picture after its 20 byte header)
    outside the rows of the notice, and its English words lie in rows 93 to 125, inside rows NOTICE_TOP to
    NOTICE_END - 1 (90 to 145). The frame (x 0, 1, 318, 319 and rows 0, 1, 238, 239) and rows 0 to 89 and 146 to 239 are
    those of the DS file. Inside rows 90 to 145, columns 2 to 317, every pixel is rebuilt: the background is the
    EXTITLE.TIM pixel, the letters are the coverage found in the END14.TIM of the language (above TITLE_O2.TIM darkened
    by the level table of the DS END14.TIM), drawn in white with the black edge. The words are taken from END14.TIM
    and not END12.TIM and stand where those files have them. The Italian sentence lies in rows 94 to 126, the German
    one (two longer lines, wider than the Italian ones) in rows 94 to 129 and the French one (two lines, left aligned) in
    rows 94 to 127 and the Spanish one (two lines, left aligned) in rows 94 to 124, so all inside the rows NOTICE_TOP
    to NOTICE_END - 1; the letters of the four END14.TIM files are TEXT_GREY.
*/
static void make_end18(const char* ds, const char* lg, const char* out)
{
    static int cover[SCREEN_H][SCREEN_W];
    int table[3][32];
    unsigned char* block[5];
    long n[5];
    unsigned short* d = load_screen(ds, "END18.TIM", &block[0], &n[0]);
    unsigned short* bg = load_screen(ds, "EXTITLE.TIM", &block[1], &n[1]);
    unsigned short* src = load_screen(ds, "TITLE_O2.TIM", &block[2], &n[2]);
    unsigned short* dark = load_screen(ds, "END14.TIM", &block[3], &n[3]);
    unsigned short* pic = load_screen(lg, "END14.TIM", &block[4], &n[4]);
    int x;
    int y;
    int k;
    dark_tables(dark, src, table);
    memset(cover, 0, sizeof(cover));
    for (y = NOTICE_TOP; y < NOTICE_END; y++)
    {
        for (x = 2; x < SCREEN_W - 2; x++)
        {
            cover[y][x] = ink(pic[y * SCREEN_W + x], src[y * SCREEN_W + x], table);
        }
    }
    for (y = NOTICE_TOP; y < NOTICE_END; y++)
    {
        for (x = 2; x < SCREEN_W - 2; x++)
        {
            int at = y * SCREEN_W + x;
            int edge = 0;
            int v = 0;
            int dx;
            int dy;
            int c;
            /* black edge: the letter coverage of the pixel and its eight neighbours, doubled */
            for (dy = -1; dy <= 1; dy++)
            {
                for (dx = -1; dx <= 1; dx++)
                {
                    int e = y + dy >= 0 && y + dy < SCREEN_H && x + dx >= 0 && x + dx < SCREEN_W
                        ? cover[y + dy][x + dx] : 0;
                    if (e > edge)
                    {
                        edge = e;
                    }
                }
            }
            edge = edge * 2 > 256 ? 256 : edge * 2;
            for (c = 0; c < 3; c++)
            {
                int p = channel(bg[at], c) * (256 - edge) / 256;
                p = (p * (256 - cover[y][x]) + 31 * cover[y][x]) / 256;
                v |= p << (5 * c);
            }
            /* black is stored as 0x8000, as in the DS picture */
            d[at] = (unsigned short)(v ? v : 0x8000);
        }
    }
    save_data(out, "END18.TIM", d, n[0]);
    for (k = 0; k < 5; k++)
    {
        free(block[k]);
    }
}

/*
    What the UK English discs (SLES-00972, SLES-10972) have of their own. They are the English data of the original
    game (SLUS-00421) in the PAL layout, with no Dual Shock part, and the DS discs hold the same data with later
    fixes and the Dual Shock additions, so most differences from the DS disc are an older state of the game and
    not the UK. COMMON\DATA of the UK discs, compared with the DS and the original US disc:
        PADDU.TIM      the one picture that is the UK's own: rows 21 to 49 (x 18 to 155) read BUTTON CONFIG. where the
                       US original and the DS file read KEY CONFIG.; everything else is the US picture. Taken, and
                       PADDDSU.TIM is composed from it (make_padddsu).
        END00.TIM, ITEMALL.PIX, ITPS.ITP, TEX.TIM, ST1_FONT.TIM, ST2_FONT.TIM, ST3_FONT.TIM, ST5_FONT.TIM,
        ST7_FONT.TIM   the files of the US original, older than the DS ones (ending glyph rows, two item pictures,
                       the font sheet); the DS files stay
        TMOJI.TIM      the US original but for the shade of the word PREVIEW (rows 115 to 131), and without the DS
                       entries; the DS file stays
        INIT_TBL.DAT   equal to the Italian file; nothing reads it; stays
        OPNL.CPT, OPNC.CPT, OPNW.CPT, R108.CPT, R40X.CPT, R700L.CPT, R700C.CPT, R703L.CPT, R703C.CPT, R704L.CPT,
        R704C.CPT, R204L16.PIX, R204C16.PIX   Italian subtitles that the UK executable never reads; not taken
        TEX_PAL.TIM    the sheet of the other PAL discs, not loaded by the UK build; the DS disc has it already
    CONFIG.TIM, COLOR.TIM, GWARNING.TIM, ST0.TIM, ST1.TIM, MAPS.PIX, FILES.TIM, OPEN03.TIM, OPEN04.TIM, END12.TIM,
    END14.TIM and the DIED files, which the other builds take from their discs, are the same on the UK and the DS
    discs, so MAP_FPOS.H and MEMO_FPOS.H of en-gb hold the same values as those of en-us.
    The room files of the UK discs hold the English text in the first block and no Japanese block. It equals the
    English block of the US original but for entries that have timing only, and it differs from the DS English block
    in typing errors and wordings the DS fixed ("electornically", "regulater", "the bridge is down", "waiting
    room"), so no UK text goes into the rooms. The same holds for the executable tables (namelist_u "Machine Gun",
    "Chemical FR-W09", "Film" and the older mess_sub_u strings are the original game's; the DS items win) and for
    the overlays but MEM_CARD.BIN, whose messages say "memory card" where the US ones say "card" (Bio2\locale\en-gb\MSG_CARD.H).
*/
static void put_uk_files(const char* ds, const char* lg, const char* out)
{
    char rel[64];
    char a[PATH_N];
    char b[PATH_N];
    snprintf(rel, sizeof(rel), "COMMON\\DATA\\PADDU.TIM");
    join(a, lg, rel);
    join(b, out, rel);
    if (!exists(b))
    {
        die("not a file of the DS disc", rel);
    }
    copy_file(a, b);
    make_padddsu(ds, lg, out);
}

/*
    Copies the files of g_data_files from the tree of the language over the DS files of the output tree, then makes the
    composed pictures: END00.TIM, ST1_.TIM, DIED0B.DIE, PADDDSU.TIM and END18.TIM. All other COMMON\DATA files stay as
    the DS disc has them.
*/
static void put_data_files(const char* ds, const char* lg, const char* out)
{
    char rel[64];
    char a[PATH_N];
    char b[PATH_N];
    size_t k;
    if (g_lang->uk)
    {
        put_uk_files(ds, lg, out);
        return;
    }
    for (k = 0; k < sizeof(g_data_files) / sizeof(g_data_files[0]); k++)
    {
        snprintf(rel, sizeof(rel), "COMMON\\DATA\\%s", g_data_files[k]);
        join(a, lg, rel);
        join(b, out, rel);
        if (!exists(b))
        {
            die("not a file of the DS disc", rel);
        }
        copy_file(a, b);
    }
    make_end00(ds, lg, out);
    make_st1_(ds, lg, out);
    make_died0b(ds, lg, out);
    make_padddsu(ds, lg, out);
    make_end18(ds, lg, out);
}

/* ------------------------------------------------------------------ room text */

typedef struct
{
    unsigned char* en;
    int nen;
    unsigned char* lg;
    int nlg;
} Pair;

static Pair g_pair[8192];
static int g_npair;

static int g_rooms_story;
static int g_rooms_arrange_whole;
static int g_rooms_arrange_mixed;
static int g_msg_matched;
static int g_msg_english;
static int g_msg_foreign;
static long g_max_growth;
static int g_msg_retimed;

static MsgTable* sub_table(MsgFile* f)
{
    return msg_file_table(f, "sub");
}

static int load_room(MsgFile* f, const char* root, const char* name)
{
    char rel[64];
    char p[PATH_N];
    char err[MSG_ERR];
    snprintf(rel, sizeof(rel), "%s\\RDT\\%s", g_player, name);
    join(p, root, rel);
    if (!exists(p))
    {
        return 0;
    }
    if (!msg_file_load(f, p, err))
    {
        die(err, p);
    }
    return 1;
}

/* 1 when the body shows at least one glyph */
static int has_text(const unsigned char* p, int n)
{
    int i;
    int len;
    for (i = 0; i < n; i += len)
    {
        len = msg_code_len(p + i, n - i);
        if ((p[i] > 0 && p[i] < 0xEE) || p[i] == 0xEE || p[i] == 0xEF || p[i] == 0xF0 || p[i] == 0xF8)
        {
            return 1;
        }
    }
    return 0;
}

/* the choice code (0xFB nn) of a body, -1 when it has none */
static int branch_of(const unsigned char* p, int n)
{
    int i;
    int len;
    for (i = 0; i < n; i += len)
    {
        len = msg_code_len(p + i, n - i);
        if (p[i] == 0xFB && len == 2)
        {
            return p[i + 1];
        }
    }
    return -1;
}

/*
    Re-encodes an English string kept on the disc of the language: TEX.TIM codes whose glyph differs in the 8 x 14
    sheet of TEX_PAL.TIM get the TEX_PAL code of the same character.
*/
static void to_tex_pal(unsigned char* p, int n)
{
    int i;
    int len;
    for (i = 0; i < n; i += len)
    {
        len = msg_code_len(p + i, n - i);
        switch (p[i])
        {
        case 0x01:
            p[i] = 0x79;    /* . */
            break;
        case 0x03:
        case 0x07:
        case 0x09:
            p[i] = 0x78;    /* opening quote */
            break;
        case 0x04:
        case 0x08:
        case 0x0A:
            p[i] = 0x19;    /* closing quote */
            break;
        case 0x05:
            p[i] = 0x37;    /* ( */
            break;
        case 0x06:
            p[i] = 0x39;    /* ) */
            break;
        default:
            if ((p[i] > 0x56 && p[i] < 0xF1))
            {
                g_msg_foreign++;
            }
            break;
        }
    }
}

/* the sum of the timed pages of a body: the frame counts of 0xFD nn and 0xFE nn, nn not 0 (0 is a key wait) */
static long page_frames(const unsigned char* p, int n)
{
    long sum = 0;
    int i;
    int len;
    for (i = 0; i < n; i += len)
    {
        len = msg_code_len(p + i, n - i);
        if ((p[i] == 0xFD || p[i] == 0xFE) && len == 2)
        {
            sum += p[i + 1];
        }
    }
    return sum;
}

/*
    The page times of the Italian, German, French and Spanish discs are counts of 25 Hz PAL frames, and voice-only messages are
    timed against the English speech of the DS disc. Gives the timed pages of a body of the language the total of
    the DS body it replaces, divided in the proportion of the pages of the language. The length of the body does
    not change.
*/
static void retime(unsigned char* p, int n, const unsigned char* ds, int nds)
{
    long want = page_frames(ds, nds);
    long have = page_frames(p, n);
    long seen = 0;
    long given = 0;
    int i;
    int len;
    if (!want || !have || want == have)
    {
        return;
    }
    for (i = 0; i < n; i += len)
    {
        len = msg_code_len(p + i, n - i);
        if ((p[i] == 0xFD || p[i] == 0xFE) && len == 2 && p[i + 1])
        {
            long upto;
            long v;
            seen += p[i + 1];
            upto = (want * seen + have / 2) / have;
            v = upto - given;
            v = v < 1 ? 1 : v > 255 ? 255 : v;
            p[i + 1] = (unsigned char)v;
            given = upto;
        }
    }
    g_msg_retimed++;
}

/* the block of the language (one block in every room of the Italian, German, French and Spanish discs) replaces the English one;
   msg_core rebuilds the room around it */
static void write_room(MsgFile* ds, const char* out, const char* name)
{
    MsgBuf b;
    char err[MSG_ERR];
    char rel[64];
    char p[PATH_N];
    if (!msg_file_build(ds, 0, &b, err))
    {
        die(err, name);
    }
    if (b.n - ds->n > g_max_growth)
    {
        g_max_growth = b.n - ds->n;
    }
    snprintf(rel, sizeof(rel), "%s\\RDT\\%s", g_player, name);
    join(p, out, rel);
    save(p, b.p, b.n);
    msg_buf_free(&b);
}

/* it is left as loaded: the retimed bodies go into the written room only */
static void put_table(MsgFile* ds, MsgFile* lg, const char* out, const char* name)
{
    MsgTable* sub = sub_table(ds);
    MsgTable keep = *sub;
    MsgTable* t = &lg->tab[0];
    unsigned char** raw = (unsigned char**)calloc((size_t)t->nseg, sizeof(*raw));
    int e;
    int k;
    /* the indices of the terminal room do not correspond, see story_rooms */
    for (e = 0; e < keep.nent && e < t->nent && _strnicmp(name, g_terminal, 8); e++)
    {
        const MsgSeg* a = &keep.seg[keep.ent[e]];
        MsgSeg* b;
        k = t->ent[e];
        b = &t->seg[k];
        if (!raw[k])
        {
            raw[k] = (unsigned char*)malloc((size_t)b->body + 1);
            memcpy(raw[k], b->p, (size_t)b->body);
            retime(b->p, b->body, a->p, a->body);
        }
    }
    *sub = *t;
    strcpy(sub->name, "sub");
    sub->lang = keep.lang;
    sub->data_off = keep.data_off;
    sub->data_cap = keep.data_cap;
    sub->changed = 1;
    write_room(ds, out, name);
    *sub = keep;
    for (k = 0; k < t->nseg; k++)
    {
        if (raw[k])
        {
            memcpy(t->seg[k].p, raw[k], (size_t)t->seg[k].body);
            free(raw[k]);
        }
    }
    free(raw);
}

static void report_branches(const MsgTable* en, const MsgTable* lg, const char* name)
{
    int e;
    for (e = 0; e < en->nent && e < lg->nent; e++)
    {
        const MsgSeg* a = &en->seg[en->ent[e]];
        const MsgSeg* b = &lg->seg[lg->ent[e]];
        if (branch_of(a->p, a->body) != branch_of(b->p, b->body))
        {
            printf("  note: %s message %d: choice code differs (DS %d, %s %d)\n", name, e,
                   branch_of(a->p, a->body), g_lang->name, branch_of(b->p, b->body));
        }
    }
}

static void add_pair(const MsgSeg* en, const MsgSeg* lg)
{
    Pair* q;
    if (g_npair == (int)(sizeof(g_pair) / sizeof(g_pair[0])))
    {
        die("too many messages", NULL);
    }
    q = &g_pair[g_npair++];
    q->nen = en->body;
    q->nlg = lg->body;
    q->en = (unsigned char*)malloc((size_t)en->body + 1);
    q->lg = (unsigned char*)malloc((size_t)lg->body + 1);
    memcpy(q->en, en->p, (size_t)en->body);
    memcpy(q->lg, lg->p, (size_t)lg->body);
}

static int same_body(const unsigned char* a, int na, const unsigned char* b, int nb)
{
    return na == nb && !memcmp(a, b, (size_t)na);
}

static void story_rooms(const char* ds_root, const char* lg_root, const char* out, const char* name)
{
    MsgFile ds;
    MsgFile lg;
    MsgTable* en;
    int e;
    if (!load_room(&ds, ds_root, name))
    {
        die("missing DS room", name);
    }
    if (!load_room(&lg, lg_root, name))
    {
        die("missing room of the language disc", name);
    }
    en = sub_table(&ds);
    if (en && lg.ntab)
    {
        if (lg.tab[0].nent < en->nent)
        {
            die("the room of the language disc has fewer messages", name);
        }
        if (lg.tab[0].nent != en->nent)
        {
            printf("  note: %s has %d %s messages, %d English; the %s block is used whole\n", name,
                   lg.tab[0].nent, g_lang->name, en->nent, g_lang->name);
        }
        put_table(&ds, &lg, out, name);
        g_rooms_story++;
        /* the terminal room (ROOM6130, or ROOM6131 on disc 2) splits its text over more entries, so its indices
           do not correspond */
        if (_strnicmp(name, g_terminal, 8))
        {
            report_branches(en, &lg.tab[0], name);
            for (e = 0; e < en->nent; e++)
            {
                add_pair(&en->seg[en->ent[e]], &lg.tab[0].seg[lg.tab[0].ent[e]]);
            }
        }
    }
    else if (en || lg.ntab)
    {
        printf("  note: %s has messages on one disc only; left as on the DS disc\n", name);
    }
    msg_file_free(&ds);
    msg_file_free(&lg);
}

static int same_table(const MsgTable* a, const MsgTable* b)
{
    int e;
    if (a->nent != b->nent)
    {
        return 0;
    }
    for (e = 0; e < a->nent; e++)
    {
        const MsgSeg* x = &a->seg[a->ent[e]];
        const MsgSeg* y = &b->seg[b->ent[e]];
        if (!same_body(x->p, x->body, y->p, y->body))
        {
            return 0;
        }
    }
    return 1;
}

/* the one body of the language that goes with an English body, NULL when there is none or more than one */
static const Pair* find_pair(const unsigned char* p, int n)
{
    const Pair* hit = NULL;
    int k;
    for (k = 0; k < g_npair; k++)
    {
        if (same_body(g_pair[k].en, g_pair[k].nen, p, n))
        {
            if (hit && !same_body(hit->lg, hit->nlg, g_pair[k].lg, g_pair[k].nlg))
            {
                return NULL;
            }
            hit = &g_pair[k];
        }
    }
    return hit;
}

/*
    An arrange room (stage A to G is stage 1 to 7) whose English block equals the story room's takes that
    room's block of the language. Otherwise each message takes the text of the language of an identical English message: the
    story room's same index first, then its other indices, then any room when all agree. A message
    without a glyph (a voice-only timing entry) matches the same index only. The rest stays English.
*/
static void arrange_room(const char* ds_root, const char* lg_root, const char* out, const char* name)
{
    MsgFile ds;
    MsgFile story;
    MsgFile lg;
    MsgTable* en;
    MsgTable* sen = NULL;
    char twin[32];
    char err[MSG_ERR];
    int have_story;
    int have_it = 0;
    int k;
    if (!load_room(&ds, ds_root, name))
    {
        return;
    }
    en = sub_table(&ds);
    if (!en)
    {
        msg_file_free(&ds);
        return;
    }
    memset(&lg, 0, sizeof(lg));
    snprintf(twin, sizeof(twin), "%s", name);
    twin[4] = (char)('1' + (toupper((unsigned char)name[4]) - 'A'));
    have_story = load_room(&story, ds_root, twin);
    if (have_story)
    {
        sen = sub_table(&story);
        have_it = load_room(&lg, lg_root, twin);
    }
    if (sen && have_it && lg.ntab && same_table(en, sen))
    {
        put_table(&ds, &lg, out, name);
        g_rooms_arrange_whole++;
    }
    else
    {
        /* entries that share a string are one segment, decided once */
        for (k = 0; k < en->nseg; k++)
        {
            const MsgSeg* s = &en->seg[k];
            const unsigned char* body = NULL;
            int nbody = 0;
            int first = -1;
            int e;
            unsigned char* own = NULL;
            for (e = 0; e < en->nent; e++)
            {
                if (en->ent[e] == k)
                {
                    first = e;
                    break;
                }
            }
            if (first < 0)
            {
                continue;
            }
            if (sen && have_it && lg.ntab && _strnicmp(twin, g_terminal, 8))
            {
                const MsgTable* t = &lg.tab[0];
                int j;
                for (j = -1; j < sen->nent && !body; j++)
                {
                    int x = j < 0 ? first : j;
                    if (x < sen->nent && x < t->nent && (j < 0 || has_text(s->p, s->body))
                        && same_body(sen->seg[sen->ent[x]].p, sen->seg[sen->ent[x]].body, s->p, s->body))
                    {
                        body = t->seg[t->ent[x]].p;
                        nbody = t->seg[t->ent[x]].body;
                    }
                }
            }
            if (!body && has_text(s->p, s->body))
            {
                const Pair* q = find_pair(s->p, s->body);
                if (q)
                {
                    body = q->lg;
                    nbody = q->nlg;
                }
            }
            if (body)
            {
                g_msg_matched++;
                own = (unsigned char*)malloc((size_t)nbody + 1);
                memcpy(own, body, (size_t)nbody);
                retime(own, nbody, s->p, s->body);
                body = own;
            }
            else
            {
                if (has_text(s->p, s->body))
                {
                    g_msg_english++;
                    printf("  English kept: %s message %d\n", name, first);
                }
                own = (unsigned char*)malloc((size_t)s->body + 1);
                memcpy(own, s->p, (size_t)s->body);
                to_tex_pal(own, s->body);
                body = own;
                nbody = s->body;
            }
            if (!msg_entry_set(en, first, body, nbody, NULL, 0, err))
            {
                die(err, name);
            }
            free(own);
        }
        write_room(&ds, out, name);
        g_rooms_arrange_mixed++;
    }
    msg_file_free(&ds);
    if (have_story)
    {
        msg_file_free(&story);
    }
    if (have_it)
    {
        msg_file_free(&lg);
    }
}

static void put_room_text(const char* ds, const char* lg, const char* out)
{
    char dir[PATH_N];
    char pattern[PATH_N];
    char sub[16];
    int pass;
    if (g_lang->uk)
    {
        printf("rooms: the UK English rooms are not used (see put_uk_files), the DS rooms stay\n");
        return;
    }
    snprintf(sub, sizeof(sub), "%s\\RDT", g_player);
    join(dir, ds, sub);
    join(pattern, dir, "ROOM*.RDT");
    /* story rooms first: they provide the message pairs of the arrange rooms */
    for (pass = 0; pass < 2; pass++)
    {
        WIN32_FIND_DATAA fd;
        HANDLE h = FindFirstFileA(pattern, &fd);
        if (h == INVALID_HANDLE_VALUE)
        {
            die("no rooms", dir);
        }
        do
        {
            int c = toupper((unsigned char)fd.cFileName[4]);
            if (pass == 0 && c >= '1' && c < '1' + STAGES)
            {
                story_rooms(ds, lg, out, fd.cFileName);
            }
            else if (pass == 1 && c >= 'A' && c < 'A' + STAGES)
            {
                arrange_room(ds, lg, out, fd.cFileName);
            }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    printf("rooms: %d story rooms, %d arrange rooms with the story block, %d arrange rooms by message\n",
           g_rooms_story, g_rooms_arrange_whole, g_rooms_arrange_mixed);
    printf("       %d arrange messages matched, %d kept in English (%d glyphs without a TEX_PAL code)\n",
           g_msg_matched, g_msg_english, g_msg_foreign);
    printf("       %d %s messages retimed to the DS page times\n", g_msg_retimed, g_lang->name);
    printf("       largest room growth %ld bytes\n", g_max_growth);
}

/* ------------------------------------------------------------------ XML layout */

static int attr(const char* el, const char* end, const char* name, char* out, size_t cap)
{
    char key[32];
    const char* p;
    const char* q;
    snprintf(key, sizeof(key), " %s=\"", name);
    p = strstr(el, key);
    if (!p || p >= end)
    {
        return 0;
    }
    p += strlen(key);
    q = strchr(p, '"');
    if (!q || (size_t)(q - p) >= cap)
    {
        die("bad XML attribute", name);
    }
    memcpy(out, p, (size_t)(q - p));
    out[q - p] = 0;
    return 1;
}

static long sectors_of(long size, int mixed)
{
    return mixed ? (size + 2335) / 2336 : (size + 2047) / 2048;
}

static int by_offs(const void* a, const void* b)
{
    long x = ((const Ent*)a)->offs;
    long y = ((const Ent*)b)->offs;
    return x < y ? -1 : x > y;
}

static void find_xml(const char* ds, char* name)
{
    char pattern[PATH_N];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    join(pattern, ds, "*.xml");
    h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE)
    {
        die("no mkpsxiso XML in", ds);
    }
    strcpy(name, fd.cFileName);
    FindClose(h);
}

/* the placed elements of the DS XML, with the sizes of the DS files */
static void read_layout(const char* ds, const char* xml)
{
    const char* p = xml;
    g_nent = 0;
    while ((p = strchr(p, '<')) != NULL)
    {
        const char* end = strchr(p, '>');
        int dummy = !strncmp(p, "<dummy ", 7);
        char v[160];
        Ent* e;
        if (!end)
        {
            break;
        }
        if ((dummy || !strncmp(p, "<file ", 6)) && attr(p, end, "offs", v, sizeof(v)))
        {
            if (g_nent == MAX_ENT)
            {
                die("too many files in the XML", NULL);
            }
            e = &g_ent[g_nent++];
            memset(e, 0, sizeof(*e));
            e->offs = atol(v);
            if (dummy)
            {
                attr(p, end, "sectors", v, sizeof(v));
                e->sectors = atol(v);
            }
            else
            {
                char path[PATH_N];
                char* s;
                attr(p, end, "source", e->source, sizeof(e->source));
                for (s = e->source; *s; s++)
                {
                    if (*s == '/')
                    {
                        *s = '\\';
                    }
                }
                e->mixed = attr(p, end, "type", v, sizeof(v)) && !strcmp(v, "mixed");
                join(path, ds, e->source);
                e->size = file_size(path);
                e->sectors = sectors_of(e->size, e->mixed);
            }
        }
        p = end;
    }
    qsort(g_ent, (size_t)g_nent, sizeof(Ent), by_offs);
}

/*
    Takes the sizes of the files in root (the executable under exe_name) and places every element after
    the one before it, keeping the gap the DS disc leaves between them.
*/
static void place(const char* root, const char* exe_name)
{
    long next = 0;
    long gap = 0;
    int k;
    for (k = 0; k < g_nent; k++)
    {
        Ent* e = &g_ent[k];
        long sectors = e->sectors;
        if (e->source[0])
        {
            char path[PATH_N];
            join(path, root, !strcmp(e->source, g_ds_exe) ? exe_name : e->source);
            e->size = file_size(path);
            sectors = sectors_of(e->size, e->mixed);
        }
        e->new_offs = k ? next + gap : e->offs;
        next = e->new_offs + sectors;
        if (k + 1 < g_nent)
        {
            gap = g_ent[k + 1].offs - e->offs - e->sectors;
            if (gap < 0)
            {
                die("files overlap in the DS XML", e->source);
            }
        }
    }
}

static const Ent* find_ent(const char* name)
{
    int k;
    for (k = 0; k < g_nent; k++)
    {
        if (!_stricmp(g_ent[k].source, name))
        {
            return &g_ent[k];
        }
    }
    /* the table writes the dot of some names as an underscore (STG.NXT is STG_NXT) */
    if (!strchr(name, '.'))
    {
        char dot[160];
        char* last;
        snprintf(dot, sizeof(dot), "%s", name);
        last = strrchr(dot, '_');
        if (last)
        {
            *last = '.';
            return find_ent(dot);
        }
    }
    /* the table writes ST1_.TIM as ST1__.TIM */
    if (strstr(name, "__"))
    {
        char one[160];
        char* two;
        snprintf(one, sizeof(one), "%s", name);
        two = strstr(one, "__");
        memmove(two, two + 1, strlen(two));
        return find_ent(one);
    }
    /* the disc 2 table names the files of PL1\PLD as the files of PL0\PLD, and the demo files PDEMO00 to 02 as PDEMO10 to 12 */
    if (g_disc == 2 && !_strnicmp(name, "PL0\\", 4))
    {
        char other[160];
        char* demo;
        snprintf(other, sizeof(other), "PL1\\%s", name + 4);
        demo = strstr(other, "PDEMO0");
        if (demo)
        {
            demo[5] = '1';
        }
        return find_ent(other);
    }
    /* the table lists the movies of the disc's ZMOVIE folder under the player's folder */
    return !_strnicmp(name, g_player, 3) && name[3] == '\\' ? find_ent(name + 4) : NULL;
}

static void write_xml(const char* xml, const char* path, const char* exe_name)
{
    MsgBuf b = {0};
    const char* p = xml;
    const char* lt;
    while ((lt = strchr(p, '<')) != NULL)
    {
        const char* end = strchr(lt, '>');
        const char* o;
        char v[32];
        int dummy = !strncmp(lt, "<dummy ", 7);
        msg_buf_put(&b, p, (int)(lt - p));
        if (!end)
        {
            p = lt;
            break;
        }
        if ((dummy || !strncmp(lt, "<file ", 6)) && attr(lt, end, "offs", v, sizeof(v)))
        {
            long old = atol(v);
            long now = -1;
            char num[32];
            int k;
            for (k = 0; k < g_nent; k++)
            {
                if (g_ent[k].offs == old)
                {
                    now = g_ent[k].new_offs;
                }
            }
            o = strstr(lt, " offs=\"") + 7;
            msg_buf_put(&b, lt, (int)(o - lt));
            snprintf(num, sizeof(num), "%ld", now);
            msg_buf_str(&b, num);
            o = strchr(o, '"');
            msg_buf_put(&b, o, (int)(end - o));
        }
        else
        {
            msg_buf_put(&b, lt, (int)(end - lt));
        }
        p = end;
    }
    msg_buf_str(&b, p);
    /* the executable element names the file twice; the two names have the same length */
    {
        char* x = (char*)b.p;
        while (strcmp(exe_name, g_ds_exe) && (x = strstr(x, g_ds_exe)) != NULL)
        {
            memcpy(x, exe_name, strlen(exe_name));
        }
    }
    save(path, b.p, b.n);
    msg_buf_free(&b);
}

/* ------------------------------------------------------------------ headers */

static Text read_text(const char* path)
{
    Text t;
    t.p = (char*)load(path, &t.n);
    return t;
}

/* writes a header only when it differs */
static void write_header(const char* path, const Text* t)
{
    long n;
    unsigned char* old = load(path, &n);
    if (n != t->n || memcmp(old, t->p, (size_t)n))
    {
        save(path, t->p, t->n);
        printf("changed: %s\n", path);
        g_changed_headers++;
    }
    free(old);
}

/*
    UK English headers. Bio2\locale\en-gb has its own header of every table. The en-us text with the banner of the
    UK discs (disc names, folder, include guard, all of them as long as the en-us ones) is the template when an
    en-gb header is not there yet.
*/
static void gb_banner(Text* t)
{
    static const char* const from[] = {"SLUS-00748", "SLUS-00756", "\\en-us\\", "_EN_US_"};
    static const char* const to[] = {"SLES-00972", "SLES-10972", "\\en-gb\\", "_EN_GB_"};
    size_t k;
    for (k = 0; k < sizeof(from) / sizeof(from[0]); k++)
    {
        char* p = t->p;
        while ((p = strstr(p, from[k])) != NULL)
        {
            memcpy(p, to[k], strlen(to[k]));
            p += strlen(to[k]);
        }
    }
}

/* the header the build reads: the file of the language, else the en-us one with the UK banner; en: the en-us file */
static Text read_header(const char* path, const char* en)
{
    Text t;
    if (!g_lang->uk || exists(path))
    {
        return read_text(path);
    }
    t = read_text(en);
    gb_banner(&t);
    return t;
}

static void make_dirs(const char* path)
{
    char dir[PATH_N];
    char* s;
    snprintf(dir, sizeof(dir), "%s", path);
    for (s = dir + 1; *s; s++)
    {
        if (*s == '\\')
        {
            *s = 0;
            CreateDirectoryA(dir, NULL);
            *s = '\\';
        }
    }
}

/*
    Writes the header of the language. Every language, the UK one included, has its own file of each header; a UK
    header that is missing is created from the values (the en-us header is not consulted).
*/
static void put_header(const char* path, const char* en, const Text* t)
{
    (void)en;
    if (!g_lang->uk || exists(path))
    {
        write_header(path, t);
        return;
    }
    make_dirs(path);
    save(path, t->p, t->n);
    printf("changed: %s\n", path);
    g_changed_headers++;
}

/* replaces the n bytes at p with s, which must have the same length */
static void patch(char* p, const char* s, size_t n)
{
    if (strlen(s) != n)
    {
        die("a table value does not fit its field", s);
    }
    memcpy(p, s, n);
}

static int read_in_parts(const char* name)
{
    static const char* const ext[] = {".BSS", ".EMS", ".ITP", ".VBS", ".STR", ".XAS"};
    const char* dot = strrchr(name, '.');
    size_t k;
    for (k = 0; dot && k < sizeof(ext) / sizeof(ext[0]); k++)
    {
        if (!_stricmp(dot, ext[k]))
        {
            return 1;
        }
    }
    return 0;
}

/* every "{ size, sector, sec_high, sum }, // path" line of FILE_LOC.H gets the values of the files in root */
static void fill_file_loc(Text* t, const char* root)
{
    char* p = t->p;
    int count = 0;
    while ((p = strstr(p, "{ 0x")) != NULL)
    {
        char* close = strchr(p, '}');
        char* c = strstr(p, "// ");
        char name[160];
        char path[PATH_N];
        char val[64];
        const Ent* e;
        unsigned char* d;
        unsigned size;
        unsigned sector;
        unsigned high;
        unsigned sum;
        long n;
        size_t len;
        if (!close || !c || sscanf(p, "{ %x, %x, %x, %x", &size, &sector, &high, &sum) != 4)
        {
            die("unreadable FILE_LOC.H entry", NULL);
        }
        c += 3;
        len = strcspn(c, " \t\r\n");
        if (len >= sizeof(name))
        {
            die("unreadable FILE_LOC.H name", NULL);
        }
        memcpy(name, c, len);
        name[len] = 0;
        e = find_ent(name);
        if (!e)
        {
            die("FILE_LOC.H file is not in the XML", name);
        }
        join(path, root, e->source);
        /* files the game streams or reads in parts have no checksum of their own */
        if (e->mixed || read_in_parts(name))
        {
            sum = 0xFF;
        }
        else
        {
            d = load(path, &n);
            sum = (unsigned)msg_checksum8(d, n);
            free(d);
        }
        snprintf(val, sizeof(val), "{ 0x%08lX, 0x%04lX, 0x%02lX, 0x%02X }", (unsigned long)e->size,
                 e->new_offs & 0xFFFF, (e->new_offs >> 16) & 0xFF, sum);
        patch(p, val, (size_t)(close - p) + 1);
        p = close;
        count++;
    }
    if (!count)
    {
        die("no entry in FILE_LOC.H", NULL);
    }
}

/* the checksums of the 32 KiB map pages */
static void fill_fpos_map(Text* t, const char* root)
{
    char path[PATH_N];
    char* p = t->p;
    unsigned char* d;
    long n;
    int count = 0;
    join(path, root, "COMMON\\DATA\\MAPS.PIX");
    d = load(path, &n);
    while ((p = strstr(p, "{ 0x")) != NULL)
    {
        char* close = strchr(p, '}');
        char val[64];
        unsigned size;
        unsigned sector;
        unsigned high;
        unsigned sum;
        if (!close || sscanf(p, "{ %x, %x, %x, %x", &size, &sector, &high, &sum) != 4
            || (long)(sector * 0x800 + size) > n)
        {
            die("unreadable MAP_FPOS.H entry", NULL);
        }
        sum = (unsigned)msg_checksum8(d + sector * 0x800, (long)size);
        snprintf(val, sizeof(val), "{ 0x%08X, 0x%04X, 0x%02X, 0x%02X }", size, sector, high, sum);
        patch(p, val, (size_t)(close - p) + 1);
        p = close;
        count++;
    }
    if (count != (int)(n / MAP_PAGE))
    {
        die("MAP_FPOS.H does not have one entry for each map page", NULL);
    }
    free(d);
}

/*
    FILES.TIM is read through the entries of fits_floc (MEMO_FPOS.H): each entry is one read of the file menu
    (file_moji_load, ST_SUB00.C), a size, the sector it starts at and a checksum. The file is a run of TIMs, each
    starting on a sector of 0x800 bytes. A document starts with its picture, an 8 bit TIM (128 x 256), and the first
    page of text, a 4 bit TIM that follows it directly, is read with it as one entry; every further page is one entry
    of its own. So the entries are the TIMs of the file less the pictures. The entry size is the bytes the TIMs of
    the entry take, without the padding of the last sector. File_offset (ST_SUB00.C) holds the index of the first
    entry of each document; the tool prints the document starts of the file it reads.
*/
#define MAX_FITS    1024
#define TIM_SECTOR  0x800

typedef struct
{
    long at;
    long size;
} FitsEnt;

/* the entries of FILES.TIM d, n bytes; returns their count and prints the first entry of each document */
static int fits_entries(const unsigned char* d, long n, FitsEnt* out)
{
    long at = 0;
    int count = 0;
    int docs = 0;
    printf("FILES.TIM documents start at entries:");
    while (at + 20 <= n)
    {
        long size = tim_size(d + at, n - at);
        int picture;
        if (size < 0)
        {
            die("FILES.TIM holds no TIM where one is expected", NULL);
        }
        picture = (d[at + 4] & 3) == 1;
        if (picture)
        {
            long next = at + size;
            long more = next + 20 <= n ? tim_size(d + next, n - next) : -1;
            if (more < 0)
            {
                die("FILES.TIM: a picture without a page", NULL);
            }
            printf(" %d", count);
            docs++;
            size += more;
        }
        if (count == MAX_FITS)
        {
            die("too many entries in FILES.TIM", NULL);
        }
        out[count].at = at;
        out[count].size = size;
        count++;
        at += (size + TIM_SECTOR - 1) / TIM_SECTOR * TIM_SECTOR;
    }
    printf(" (%d documents)\n", docs);
    if (at != n)
    {
        die("FILES.TIM does not end on a sector boundary", NULL);
    }
    return count;
}

/* the entries of fits_floc written as the header lists them */
static void fill_fpos_fits(Text* t, const char* root)
{
    static FitsEnt ent[MAX_FITS];
    char path[PATH_N];
    unsigned char* d;
    long n;
    int count;
    int k;
    char* dim = strstr(t->p, "fits_floc[");
    char* body;
    char* tail;
    MsgBuf b = {0};
    join(path, root, "COMMON\\DATA\\FILES.TIM");
    d = load(path, &n);
    count = fits_entries(d, n, ent);
    if (!dim || !(body = strstr(dim, "\n{\n")) || !(tail = strstr(body, "\n};")))
    {
        die("MEMO_FPOS.H has no fits_floc table", NULL);
    }
    msg_buf_put(&b, t->p, (int)(dim - t->p) + 10);
    {
        char num[16];
        snprintf(num, sizeof(num), "%d", count);
        msg_buf_str(&b, num);
    }
    msg_buf_put(&b, strchr(dim, ']'), (int)(body - strchr(dim, ']')) + 3);
    for (k = 0; k < count; k++)
    {
        char line[96];
        snprintf(line, sizeof(line), "    { 0x%08lX, 0x%04lX, 0x%02lX, 0x%02X }%s  // %d //\n", ent[k].size,
                 ent[k].at / TIM_SECTOR & 0xFFFF, ent[k].at / TIM_SECTOR >> 16 & 0xFF,
                 msg_checksum8(d + ent[k].at, ent[k].size), k + 1 < count ? "," : "", k);
        msg_buf_str(&b, line);
    }
    msg_buf_str(&b, tail + 1);
    free(t->p);
    t->p = (char*)b.p;
    t->n = b.n;
    free(d);
}

/*
    Puts the enemy overlays EMxx00.BIN / EMxx01.BIN of the build into the enemy archive of the disc, CDEMD0.EMS
    or CDEMD1.EMS (slot (xx - 0x10) * 4 and the next one of its _pos table in FILE_EMD.H), and sets their _sum
    entries. With install 0 the file is only compared, and the sums are still computed.
*/
static void enemy_overlays(Text* h, const char* ems_path, const char* build, int install)
{
    static long pos_ofs[EM_SLOTS];
    static long pos_size[EM_SLOTS];
    long n;
    unsigned char* ems = load(ems_path, &n);
    char key[32];
    char* p;
    char* sums;
    char* num[EM_SLOTS];
    int k;
    int done = 0;
    int differ = 0;
    snprintf(key, sizeof(key), "%s_pos[", g_ems_tab);
    p = strstr(h->p, key);
    snprintf(key, sizeof(key), "%s_sum[", g_ems_tab);
    sums = strstr(h->p, key);
    if (!p || !sums || (p = strchr(p, '{')) == NULL || (sums = strchr(sums, '{')) == NULL)
    {
        die("FILE_EMD.H has no tables of the enemy archive", g_ems_tab);
    }
    p++;
    for (k = 0; k < EM_SLOTS; k++)
    {
        char a[32];
        char b[32];
        p = strchr(p, '{');
        if (!p || sscanf(p, "{ %31[^, ] , %31[^} ]", a, b) != 2)
        {
            die("unreadable enemy archive position entry", NULL);
        }
        pos_ofs[k] = strtol(a, NULL, 0);
        pos_size[k] = strtol(b, NULL, 0);
        p++;
    }
    p = sums + 1;
    for (k = 0; k < EM_SLOTS; k++)
    {
        for (;;)
        {
            p += strcspn(p, "0123456789/}");
            if (p[0] == '/')
            {
                p += strcspn(p, "\n");
                continue;
            }
            break;
        }
        if (*p == '}' || !*p)
        {
            die("enemy archive checksum table is too short", NULL);
        }
        num[k] = p;
        p += strspn(p, "0123456789");
    }
    for (k = 0; k < EM_SLOTS; k++)
    {
        char rel[32];
        char path[PATH_N];
        unsigned char* d;
        long size;
        long at = pos_ofs[k] * 0x800;
        char val[16];
        char* start;
        size_t width;
        if (k % 4 > 1 || !pos_size[k])
        {
            continue;
        }
        snprintf(rel, sizeof(rel), "EM%02X%02d.BIN", 0x10 + k / 4, k % 4);
        join(path, build, rel);
        d = load(path, &size);
        if (size != pos_size[k] || at + size > n)
        {
            die("enemy overlay size differs from the position table", path);
        }
        differ += memcmp(ems + at, d, (size_t)size) != 0;
        memcpy(ems + at, d, (size_t)size);
        /* right-justified in the columns the old number and the blanks before it take */
        width = strspn(num[k], "0123456789");
        start = num[k];
        while (start > h->p && start[-1] == ' ' && width < 3)
        {
            start--;
            width++;
        }
        snprintf(val, sizeof(val), "%*d", (int)width, msg_checksum8(d, size));
        patch(start, val, width);
        free(d);
        done++;
    }
    if (install)
    {
        save(ems_path, ems, n);
    }
    printf("enemy overlays: %d, %d differ from %s\n", done, differ, g_ems_file);
    free(ems);
}

/* ------------------------------------------------------------------ main */

static void install_build(const char* build, const char* out)
{
    char path[PATH_N];
    char to[PATH_N];
    char rel[64];
    int k;
    long n;
    unsigned char* cnf;
    char* s;
    for (k = 0; k < g_nent; k++)
    {
        if (!_strnicmp(g_ent[k].source, "COMMON\\BIN\\", 11))
        {
            join(path, build, g_ent[k].source + 11);
            join(to, out, g_ent[k].source);
            copy_file(path, to);
        }
    }
    join(path, build, g_exe);
    join(to, out, g_exe);
    copy_file(path, to);
    join(to, out, g_ds_exe);
    DeleteFileA(to);
    snprintf(rel, sizeof(rel), "SYSTEM.CNF");
    join(path, out, rel);
    cnf = load(path, &n);
    s = strstr((char*)cnf, g_ds_exe);
    if (!s)
    {
        die("SYSTEM.CNF does not boot", g_ds_exe);
    }
    memcpy(s, g_exe, strlen(g_exe));
    save(path, cnf, n);
    free(cnf);
}

static int same_file(const char* path, const Text* t)
{
    long n;
    unsigned char* d = load(path, &n);
    int same = n == t->n && !memcmp(d, t->p, (size_t)n);
    long i;
    long from = 0;
    int shown = 0;
    /* the first lines that differ */
    for (i = 0; !same && i < n && i < t->n && shown < 8; i++)
    {
        if (d[i] != (unsigned char)t->p[i])
        {
            printf("  header   %.*s\n", (int)strcspn((char*)d + from, "\r\n"), (char*)d + from);
            printf("  computed %.*s\n", (int)strcspn(t->p + from, "\r\n"), t->p + from);
            shown++;
            i = from + (long)strcspn((char*)d + from, "\n");
        }
        if (d[i] == '\n')
        {
            from = i + 1;
        }
    }
    free(d);
    printf("%s: %s\n", path, same ? "reproduced exactly" : "DIFFERS");
    return same;
}

/* the tables computed from the unmodified DS dump must be the en-us ones */
static int verify(const char* ds, const char* build)
{
    static const char* const map = "Bio2\\locale\\en-us\\MAP_FPOS.H";
    const char* loc;
    const char* emd;
    char name[MAX_PATH];
    char path[PATH_N];
    char rel[64];
    long n;
    char* xml;
    Text t;
    int ok = 1;
    if (!select_disc(ds))
    {
        die("not a USA Dual Shock dump", ds);
    }
    loc = g_en_loc_h;
    emd = g_en_emd_h;
    find_xml(ds, name);
    join(path, ds, name);
    xml = (char*)load(path, &n);
    read_layout(ds, xml);
    place(ds, g_ds_exe);
    t = read_text(loc);
    /* start from wrong values, so that every field has to be computed */
    {
        char* p = t.p;
        while ((p = strstr(p, "{ 0x")) != NULL)
        {
            patch(p, "{ 0x00000000, 0x0000, 0x00, 0x00 }", 34);
            p += 34;
        }
    }
    fill_file_loc(&t, ds);
    ok &= same_file(loc, &t);
    free(t.p);
    t = read_text(map);
    fill_fpos_map(&t, ds);
    ok &= same_file(map, &t);
    free(t.p);
    if (build)
    {
        snprintf(rel, sizeof(rel), "%s\\PLD\\%s", g_player, g_ems_file);
        join(path, ds, rel);
        t = read_text(emd);
        enemy_overlays(&t, path, build, 0);
        ok &= same_file(emd, &t);
        free(t.p);
    }
    free(xml);
    return ok ? 0 : 1;
}

int main(int argc, char** argv)
{
    char map[PATH_N];
    char fits[PATH_N];
    const char* loc;
    const char* ds;
    const char* lg;
    const char* out;
    const char* build = NULL;
    const char* option = NULL;
    const char* exe;
    char name[MAX_PATH];
    char path[PATH_N];
    char rel[64];
    char* xml;
    long n;
    Text t;
    int a;
    int k = 0;

    /* the option -l <it|de|fr|es|gb> and its value are taken out of the argument list */
    for (a = 1; a < argc; a++)
    {
        if (!strcmp(argv[a], "-l") && a + 1 < argc)
        {
            option = argv[++a];
        }
        else
        {
            argv[++k] = argv[a];
        }
    }
    argc = k + 1;
    if ((argc == 3 || argc == 4) && !strcmp(argv[1], "-v"))
    {
        return verify(argv[2], argc == 4 ? argv[3] : NULL);
    }
    if (argc != 4 && !(argc == 6 && !strcmp(argv[4], "-b")))
    {
        fprintf(stderr, "usage: pal_data <ds dump> <language dump> <out folder> [-b <build folder>] [-l <it|de|fr|es|gb>]\n"
                        "       pal_data -v <ds dump> [<build folder>]\n");
        return 2;
    }
    ds = argv[1];
    lg = argv[2];
    out = argv[3];
    if (argc == 6)
    {
        build = argv[5];
    }
    g_lang = detect_lang(lg);
    if (!g_lang)
    {
        die("the language dump holds none of the executables SLES_009.75, SLES_109.75, SLES_009.74, SLES_109.74, SLES_009.73, SLES_109.73, SLES_009.76, SLES_109.76, SLES_009.72, SLES_109.72", lg);
    }
    if (option && strcmp(option, g_lang->id))
    {
        die("the option -l does not name the language of the dump", option);
    }
    if (!select_disc(ds))
    {
        die("not a USA Dual Shock dump", ds);
    }
    snprintf(map, sizeof(map), "Bio2\\locale\\%s\\MAP_FPOS.H", g_lang->dir);
    snprintf(fits, sizeof(fits), "Bio2\\locale\\%s\\MEMO_FPOS.H", g_lang->dir);
    loc = g_loc_h;
    exe = build ? g_exe : g_ds_exe;
    if (!exists(g_lang->uk ? g_en_loc_h : loc))
    {
        die("run from the project root", NULL);
    }
    join(path, lg, g_exe);
    if (!exists(path))
    {
        snprintf(rel, sizeof(rel), "not the %s dump of the same disc", g_lang->name);
        die(rel, lg);
    }
    check_out(out, ds, lg);

    find_xml(ds, name);
    join(path, ds, name);
    xml = (char*)load(path, &n);
    read_layout(ds, xml);

    printf("copying the DS tree\n");
    copy_tree(ds, out, 1);
    join(path, out, g_exe);
    DeleteFileA(path);
    put_data_files(ds, lg, out);
    put_room_text(ds, lg, out);

    if (build)
    {
        install_build(build, out);
    }

    place(out, exe);
    join(path, out, name);
    write_xml(xml, path, exe);
    t = read_header(loc, g_en_loc_h);
    fill_file_loc(&t, out);
    put_header(loc, g_en_loc_h, &t);
    free(t.p);
    t = read_text(map);
    fill_fpos_map(&t, out);
    write_header(map, &t);
    free(t.p);
    t = read_text(fits);
    fill_fpos_fits(&t, out);
    write_header(fits, &t);
    free(t.p);

    if (g_changed_headers)
    {
        printf("%d header(s) changed: run \"make %sLOCALE=%s\" and then this tool again\n", g_changed_headers,
               g_disc == 2 ? "DISC=2 " : "", g_lang->macro);
    }
    free(xml);
    return 0;
}
