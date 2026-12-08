/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\gen_overlay_id.c
 */

/*
    Writes one STAGE1_id.s-style stub per overlay, each a single word giving the retail overlay
    BIN header's u32 ID (ASPSX then assembles it into <NAME>_id.OBJ; Makefile.link places it first
    in that overlay's group).

    The id table is the 14 fixed non-enemy overlays below, in that order, then every row of
    tools\enemy_overlays.txt (tab-separated: NAME, group, define, load-addr, hex id) in file order;
    a name already in the table gets its id updated in place (none of the fixed 14 appear in
    enemy_overlays.txt, so in practice this only ever appends). RESULT has no ID word in retail and
    is not listed.

    The stubs go into the output directory: argv[1], else the OUT environment variable, else
    build\PlayStation\disc-1-en-us. Missing directories are created, parents first.

    usage: gen_overlay_id [OUTDIR]   (run from the project root, like the Makefile does)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>

typedef struct
{
    char name[32];
    char hexid[16];
} ENTRY;

static ENTRY entries[256];
static int nentries = 0;

static void upsert(const char* name, const char* hexid)
{
    for (int i = 0; i < nentries; i++)
    {
        if (!strcmp(entries[i].name, name))
        {
            strncpy(entries[i].hexid, hexid, sizeof entries[i].hexid - 1);
            return;
        }
    }
    strncpy(entries[nentries].name, name, sizeof entries[nentries].name - 1);
    strncpy(entries[nentries].hexid, hexid, sizeof entries[nentries].hexid - 1);
    nentries++;
}

/* creates every level of path (backslash- or slash-separated, relative) that does not exist yet */
static void make_dirs(const char* path)
{
    char part[300];
    size_t n = strlen(path);
    if (n >= sizeof part)
    {
        n = sizeof part - 1;
    }
    memcpy(part, path, n);
    part[n] = 0;
    for (size_t i = 1; i <= n; i++)
    {
        if (part[i] == '\\' || part[i] == '/' || part[i] == 0)
        {
            char c = part[i];
            part[i] = 0;
            _mkdir(part);
            part[i] = c;
        }
    }
}

int main(int argc, char** argv)
{
    const char* outdir = (argc > 1) ? argv[1] : getenv("OUT");
    if (!outdir || !outdir[0])
    {
        outdir = "build\\PlayStation\\disc-1-en-us";
    }

    static const struct { const char* name, *hexid; } FIXED[] =
    {
        {"STAGE1", "43"}, {"STAGE2", "44"}, {"STAGE3", "45"}, {"STAGE4", "46"}, {"STAGE5", "47"},
        {"STAGE6", "4a"}, {"STAGE7", "48"}, {"ENDING", "49"}, {"TITLE", "4c"}, {"DIEDEMO", "4d"},
        {"MEM_CARD", "4e"}, {"CONFIG", "4f"}, {"OPENING", "50"}, {"SELECT", "51"},
    };
    for (size_t i = 0; i < sizeof(FIXED) / sizeof(FIXED[0]); i++)
    {
        upsert(FIXED[i].name, FIXED[i].hexid);
    }

    FILE* f = fopen("tools\\enemy_overlays.txt", "rb");
    if (!f)
    {
        fprintf(stderr, "gen_overlay_id: cannot open tools\\enemy_overlays.txt\n");
        return 1;
    }
    char line[512];
    while (fgets(line, sizeof line, f))
    {
        char* fields[8];
        int nf = 0;
        char* p = line;
        fields[nf++] = p;
        while (*p && nf < 8)
        {
            if (*p == '\t')
            {
                *p = 0;
                fields[nf++] = p + 1;
            }
            else if (*p == '\n' || *p == '\r')
            {
                *p = 0;
                break;
            }
            p++;
        }
        /* trim CR/LF off the last captured field too */
        for (char* q = fields[nf - 1]; *q; q++)
        {
            if (*q == '\r' || *q == '\n')
            {
                *q = 0;
                break;
            }
        }
        if (nf >= 5 && fields[0][0])
        {
            upsert(fields[0], fields[4]);
        }
    }
    fclose(f);

    make_dirs(outdir);

    for (int i = 0; i < nentries; i++)
    {
        char path[300];
        snprintf(path, sizeof path, "%s\\%s_id.s", outdir, entries[i].name);
        FILE* o = fopen(path, "wb");
        if (!o)
        {
            fprintf(stderr, "gen_overlay_id: cannot write %s\n", path);
            return 1;
        }
        fprintf(o, "\t.section\t.id_%s\r\n", entries[i].name);
        fprintf(o, "\t.globl\t%s_id\r\n", entries[i].name);
        fprintf(o, "%s_id:\r\n", entries[i].name);
        fprintf(o, "\t.word\t0x%s\r\n", entries[i].hexid);
        fclose(o);
    }
    return 0;
}
