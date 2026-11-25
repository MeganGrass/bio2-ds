/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  tools\scd_floc.c
 */

/*
    Reads the floc[] table of FILE_LOC.H (Bio2\prog\def\LEON and \CLAIRE): the size, disc sector and sector
    checksum the game expects of each file. Cd_read accepts a file only when its size and sum match, so the
    editor compares them with the room it has built.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "scd_gui.h"

typedef struct
{
    FlocEnt* v;
    int n;
    char path[MAXP];
    int loaded;
} Table;

static Table g_tab[2];

void floc_reset(void)
{
    int i;
    for (i = 0; i < 2; i++)
    {
        free(g_tab[i].v);
        memset(&g_tab[i], 0, sizeof(g_tab[i]));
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

/* The "PLn\RDT\ROOMxxxx.RDT" tail of a path, or the file name when there is no such tail. */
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
    if (n >= 3)
    {
        snprintf(out, cap, "%s", s[2]);
    }
    else
    {
        snprintf(out, cap, "%s", path_name(path));
    }
}

int floc_lookup(const char* defdir, int disc, const char* rdt_path, FlocEnt* out, char* disc_name, size_t cap)
{
    char tail[MAXP];
    char path[MAXP];
    int which = -1;
    int i;
    int k;
    tail_of(rdt_path, tail, sizeof(tail));
    if (!_strnicmp(tail, "PL0\\", 4))
    {
        which = 0;
    }
    else if (!_strnicmp(tail, "PL1\\", 4))
    {
        which = 1;
    }
    else if (disc == 1)
    {
        which = 0;
    }
    else if (disc == 2)
    {
        which = 1;
    }
    for (k = 0; k < 2; k++)
    {
        int w = which >= 0 ? which : k;
        if (which >= 0 && k > 0)
        {
            break;
        }
        snprintf(path, sizeof(path), "%s\\%s\\FILE_LOC.H", defdir, w == 0 ? "LEON" : "CLAIRE");
        table_load(&g_tab[w], path);
        for (i = 0; i < g_tab[w].n; i++)
        {
            /* a room kept outside a PLn\RDT folder is matched by its file name: ROOMxxxx.RDT is unique across both discs */
            if (!_stricmp(g_tab[w].v[i].name, tail) || (!strchr(tail, '\\') && !_stricmp(path_name(g_tab[w].v[i].name), tail)))
            {
                *out = g_tab[w].v[i];
                snprintf(disc_name, cap, "%s", w == 0 ? "LEON" : "CLAIRE");
                return 1;
            }
        }
    }
    return 0;
}
