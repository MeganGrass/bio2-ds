/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_floc.c
 */

/*
    Reads the floc[] table of FILE_LOC.H (Bio2\locale\<locale>\LEON and \CLAIRE for en-us, ja-jp, it-it, de-de,
    fr-fr, es-es and en-gb): the size, disc sector and sector checksum the game expects of each file.
    The game accepts a file only when its size and sum match, so the editor compares them with the room it built.

    A room has the same name on every regional disc but not always the same bytes or sector, so the table
    is chosen by the disc the room comes from. The region is taken from, in this order:
      1. the disc executable at the root of the disc folder that holds the file, else of the room it was
         spliced from (SLUS_007.48 / .56, SLPS_015.10 / .11, SLES_009.75 / SLES_109.75 Italy,
         SLES_009.74 / SLES_109.74 Germany, SLES_009.73 / SLES_109.73 France, SLES_009.76 / SLES_109.76
         Spain, SLES_009.72 / SLES_109.72 UK)
      2. the region setting
      3. the only region whose table matches the size and sum of the room as opened
      4. USA, reported as assumed
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "scd_gui.h"

typedef struct
{
    FlocEnt* v;      /* entries of the file */
    int n;           /* number of entries */
    char path[MAXP]; /* file the entries came from */
    int loaded;      /* nonzero once path was read, even when it was missing */
} Table;

/* first index is the region (USA, Japan, Italy, Germany, France, Spain, UK), second the disc (LEON, CLAIRE) */
static Table g_tab[7][2];

static const char* const g_region_dir[7] = {"en-us", "ja-jp", "it-it", "de-de", "fr-fr", "es-es", "en-gb"};
static const char* const g_disc_dir[2] = {"LEON", "CLAIRE"};

void floc_reset(void)
{
    int i;
    for (i = 0; i < 14; i++)
    {
        Table* t = &g_tab[i / 2][i % 2];
        free(t->v);
        memset(t, 0, sizeof(*t));
    }
}

static void table_load(Table* t, const char* path)
{
    FILE* f;
    char line[512];
    if (t->loaded && !strcmp(t->path, path))
    {
        return;
    }
    free(t->v);
    t->v = NULL;
    t->n = 0;
    t->loaded = 1;
    snprintf(t->path, sizeof(t->path), "%s", path);
    f = fopen(path, "rb");
    if (!f)
    {
        return;
    }
    while (fgets(line, sizeof(line), f))
    {
        unsigned a, b, c, d;
        const char* p = strchr(line, '{');
        const char* q;
        FlocEnt* e;
        if (!p || sscanf(p, "{ %x , %x , %x , %x }", &a, &b, &c, &d) != 4)
        {
            continue;
        }
        q = strstr(p, "//");
        if (!q)
        {
            continue;
        }
        q += 2;
        while (*q == ' ' || *q == '\t')
        {
            q++;
        }
        {
            FlocEnt* nv = (FlocEnt*)realloc(t->v, (size_t)(t->n + 1) * sizeof(FlocEnt));
            if (!nv)
            {
                break;
            }
            t->v = nv;
        }
        e = &t->v[t->n++];
        e->size = a;
        e->sector = b;
        e->high = c;
        e->sum = d;
        snprintf(e->name, sizeof(e->name), "%s", q);
        {
            size_t l = strlen(e->name);
            while (l && (e->name[l - 1] == '\n' || e->name[l - 1] == '\r' || e->name[l - 1] == ' '))
            {
                e->name[--l] = 0;
            }
        }
    }
    fclose(f);
}

/* gets the "PLn\RDT\ROOMxxxx.RDT" tail of a path, or the file name when there is none */
static void tail_of(const char* path, char* out, size_t cap)
{
    const char* s[3] = {NULL, NULL, NULL};
    const char* p;
    int n = 0;
    char tmp[MAXP];
    snprintf(tmp, sizeof(tmp), "%s", path);
    for (p = tmp; *p; p++)
    {
        if (*p == '/')
        {
            *(char*)p = '\\';
        }
    }
    for (p = tmp + strlen(tmp); p > tmp && n < 3; p--)
    {
        if (p[-1] == '\\')
        {
            s[n++] = p;
        }
    }
    /* any other three-part tail is a folder of the user's own: only the file name identifies the room there */
    if (n >= 3 && (!_strnicmp(s[2], "PL0\\", 4) || !_strnicmp(s[2], "PL1\\", 4)))
    {
        snprintf(out, cap, "%s", s[2]);
    }
    else
    {
        snprintf(out, cap, "%s", path_name(path));
    }
}

/*
    looks for a disc executable in a folder

    dir     folder to search
    region  receives the region (FLOC_USA, FLOC_JAPAN, FLOC_ITALY, FLOC_GERMANY, FLOC_FRANCE, FLOC_SPAIN, FLOC_UK)
    disc    receives the disc (1 Leon, 2 Claire)
    returns 1 when an executable is found, 0 when there is none
 */
static int exe_in(const char* dir, int* region, int* disc)
{
    static const struct
    {
        const char* name;
        int region;
        int disc;
    } exe[14] = {{"SLUS_007.48", FLOC_USA, 1},   {"SLUS_007.56", FLOC_USA, 2},   {"SLPS_015.10", FLOC_JAPAN, 1},
                {"SLPS_015.11", FLOC_JAPAN, 2}, {"SLES_009.75", FLOC_ITALY, 1}, {"SLES_109.75", FLOC_ITALY, 2},
                {"SLES_009.74", FLOC_GERMANY, 1}, {"SLES_109.74", FLOC_GERMANY, 2},
                {"SLES_009.73", FLOC_FRANCE, 1}, {"SLES_109.73", FLOC_FRANCE, 2},
                {"SLES_009.76", FLOC_SPAIN, 1}, {"SLES_109.76", FLOC_SPAIN, 2},
                {"SLES_009.72", FLOC_UK, 1}, {"SLES_109.72", FLOC_UK, 2}};
    int i;
    for (i = 0; i < 14; i++)
    {
        char p[MAXP + 16];
        DWORD a;
        snprintf(p, sizeof(p), "%s\\%s", dir, exe[i].name);
        a = GetFileAttributesA(p);
        if (a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY))
        {
            *region = exe[i].region;
            *disc = exe[i].disc;
            return 1;
        }
    }
    return 0;
}

/* looks for a disc executable in the folder of a file and the two above it (<disc>\PLn\RDT\ROOMxxxx.RDT) */
static int disc_identity(const char* path, int* region, int* disc)
{
    char dir[MAXP];
    int level;
    if (!path || !path[0] || !GetFullPathNameA(path, sizeof(dir), dir, NULL))
    {
        return 0;
    }
    for (level = 0; level < 3; level++)
    {
        char* s = strrchr(dir, '\\');
        if (!s)
        {
            break;
        }
        *s = 0;
        if (exe_in(dir, region, disc))
        {
            return 1;
        }
    }
    return 0;
}

/*
    finds the entry of a room in the tables of one region

    defdir      folder that holds the locale folders
    region      FLOC_USA .. FLOC_UK
    which       0 searches LEON, 1 CLAIRE, -1 both
    tail        room name as tail_of gives it
    out         receives the entry
    found_disc  receives 0 for LEON or 1 for CLAIRE
    returns     1 when found
 */
static int find_entry(const char* defdir, int region, int which, const char* tail, FlocEnt* out, int* found_disc)
{
    int k;
    int i;
    for (k = 0; k < 2; k++)
    {
        int w = which >= 0 ? which : k;
        Table* t = &g_tab[region - 1][w];
        char path[MAXP];
        if (which >= 0 && k > 0)
        {
            break;
        }
        snprintf(path, sizeof(path), "%s\\%s\\%s\\FILE_LOC.H", defdir, g_region_dir[region - 1], g_disc_dir[w]);
        table_load(t, path);
        for (i = 0; i < t->n; i++)
        {
            /* a room kept outside a PLn\RDT folder is matched by its file name: ROOMxxxx.RDT is unique across both discs */
            if (!_stricmp(t->v[i].name, tail) || (!strchr(tail, '\\') && !_stricmp(path_name(t->v[i].name), tail)))
            {
                *out = t->v[i];
                *found_disc = w;
                return 1;
            }
        }
    }
    return 0;
}

/* gives the table index of a room: from its PLn folder, else from the disc number (1 Leon, 2 Claire), else -1 */
static int which_disc(const char* tail, int disc)
{
    if (!_strnicmp(tail, "PL0\\", 4))
    {
        return 0;
    }
    if (!_strnicmp(tail, "PL1\\", 4))
    {
        return 1;
    }
    return disc == 1 ? 0 : disc == 2 ? 1 : -1;
}

int floc_match_region(const char* defdir, const char* rdt_path, unsigned size, unsigned sum)
{
    char tail[MAXP];
    FlocEnt e;
    int region;
    int w;
    int hit = 0;
    int hits = 0;
    tail_of(rdt_path, tail, sizeof(tail));
    for (region = FLOC_USA; region <= FLOC_UK; region++)
    {
        if (find_entry(defdir, region, which_disc(tail, 0), tail, &e, &w) && e.size == size && e.sum == sum)
        {
            hit = region;
            hits++;
        }
    }
    return hits == 1 ? hit : 0;
}

int floc_lookup(const char* defdir, const FlocWhere* where, FlocEnt* out, char* disc_name, size_t cap, int* assumed)
{
    char tail[MAXP];
    int region = 0;
    int disc = 0;
    int w;
    tail_of(where->path, tail, sizeof(tail));
    *assumed = 0;
    if (!disc_identity(where->path, &region, &disc) && !disc_identity(where->origin, &region, &disc))
    {
        region = where->region ? where->region : where->match;
        disc = where->disc;
        if (!region)
        {
            region = FLOC_USA;
            *assumed = 1;
        }
    }
    if (!find_entry(defdir, region, which_disc(tail, disc), tail, out, &w))
    {
        return 0;
    }
    snprintf(disc_name, cap, "%s%s", region == FLOC_JAPAN ? "ja-jp " : region == FLOC_ITALY ? "it-it " : region == FLOC_GERMANY ? "de-de " : region == FLOC_FRANCE ? "fr-fr " : region == FLOC_SPAIN ? "es-es " : region == FLOC_UK ? "en-gb " : "", g_disc_dir[w]);
    return 1;
}
