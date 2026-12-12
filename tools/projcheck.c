/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\projcheck.c
 */

/*
    Checks that bio2-ds.vcxproj and bio2-ds.vcxproj.filters list exactly the files in the tree.

    Expected files: everything under Bio2 and src (recursively); in tools the source, header, text and ini
    files, and in tools\gen_msg, tools\msg, tools\scd and tools\sld also the batch files (not built .exe
    files or the custom-sdk directory); in the project root the makefiles, batch files and .MD documents, except
    FUNCTION_MAP.MD, which does not belong in the project.

    Reported, with exit code 1 if any line is printed:
      - a file on disk that the vcxproj does not list
      - a vcxproj entry whose file does not exist
      - an entry listed twice in the vcxproj
      - a vcxproj entry missing from the filters file, or a filters entry missing from the vcxproj
      - a <Filter> reference that no <Filter Include="..."> declares

    Paths are compared case-insensitively with / and \ treated alike.

    usage: projcheck [PROJECT_ROOT]      (default: the current directory)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

typedef struct
{
    char** item;
    int count;
    int cap;
} List;

static int problems;

static void list_add(List* l, const char* s)
{
    if (l->count == l->cap)
    {
        l->cap = l->cap ? l->cap * 2 : 256;
        l->item = (char**)realloc(l->item, l->cap * sizeof(char*));
        if (!l->item)
        {
            fprintf(stderr, "projcheck: out of memory\n");
            exit(2);
        }
    }
    l->item[l->count] = _strdup(s);
    l->count++;
}

static void normalize(char* s)
{
    for (; *s; s++)
    {
        if (*s == '/')
        {
            *s = '\\';
        }
    }
}

static int list_find(const List* l, const char* s)
{
    for (int i = 0; i < l->count; i++)
    {
        if (_stricmp(l->item[i], s) == 0)
        {
            return 1;
        }
    }
    return 0;
}

static char* read_file(const char* path)
{
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        fprintf(stderr, "projcheck: cannot open %s\n", path);
        exit(2);
    }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* buf = (char*)malloc(n + 1);
    if (!buf || fread(buf, 1, n, f) != (size_t)n)
    {
        fprintf(stderr, "projcheck: cannot read %s\n", path);
        exit(2);
    }
    buf[n] = 0;
    fclose(f);
    return buf;
}

/* every <Tag Include="path"> in the project except ProjectConfiguration and Filter elements */
static void parse_items(const char* text, List* out)
{
    const char* p = text;
    while ((p = strstr(p, " Include=\"")) != NULL)
    {
        const char* q = p;
        while (q > text && *q != '<')
        {
            q--;
        }
        char tag[64];
        int n = 0;
        for (q++; *q && !isspace((unsigned char)*q) && *q != '>' && n < 63; q++)
        {
            tag[n++] = *q;
        }
        tag[n] = 0;
        p += 10;
        const char* e = strchr(p, '"');
        if (!e)
        {
            break;
        }
        if (strcmp(tag, "ProjectConfiguration") != 0 && strcmp(tag, "Filter") != 0)
        {
            char* s = (char*)malloc(e - p + 1);
            memcpy(s, p, e - p);
            s[e - p] = 0;
            normalize(s);
            list_add(out, s);
            free(s);
        }
        p = e;
    }
}

/* values of the given tag's attribute or text, depending on mode */
static void parse_filter_decls(const char* text, List* out)
{
    const char* p = text;
    while ((p = strstr(p, "<Filter Include=\"")) != NULL)
    {
        p += 17;
        const char* e = strchr(p, '"');
        if (!e)
        {
            break;
        }
        char* s = (char*)malloc(e - p + 1);
        memcpy(s, p, e - p);
        s[e - p] = 0;
        list_add(out, s);
        free(s);
        p = e;
    }
}

static void parse_filter_refs(const char* text, List* out)
{
    const char* p = text;
    while ((p = strstr(p, "<Filter>")) != NULL)
    {
        p += 8;
        const char* e = strstr(p, "</Filter>");
        if (!e)
        {
            break;
        }
        char* s = (char*)malloc(e - p + 1);
        memcpy(s, p, e - p);
        s[e - p] = 0;
        list_add(out, s);
        free(s);
        p = e;
    }
}

static int has_ext(const char* name, const char* exts)
{
    const char* dot = strrchr(name, '.');
    if (!dot)
    {
        return 0;
    }
    dot++;
    while (*exts)
    {
        size_t n = strcspn(exts, ",");
        if (strlen(dot) == n && _strnicmp(dot, exts, n) == 0)
        {
            return 1;
        }
        exts += n;
        if (*exts == ',')
        {
            exts++;
        }
    }
    return 0;
}

/* dir is relative to the root, without trailing slash; recurse adds subdirectories, exts filters files (NULL = all) */
static void scan(const char* dir, int recurse, const char* exts, List* out)
{
    char pattern[MAX_PATH];
    WIN32_FIND_DATAA fd;
    snprintf(pattern, sizeof pattern, "%s\\*", dir);
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE)
    {
        return;
    }
    do
    {
        char rel[MAX_PATH];
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0)
        {
            continue;
        }
        snprintf(rel, sizeof rel, "%s\\%s", dir, fd.cFileName);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            if (recurse)
            {
                scan(rel, 1, exts, out);
            }
        }
        else if (!exts || has_ext(fd.cFileName, exts))
        {
            list_add(out, rel);
        }
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

static void report(const char* what, const char* path)
{
    printf("projcheck: %s: %s\n", what, path);
    problems++;
}

int main(int argc, char** argv)
{
    if (argc > 2)
    {
        fprintf(stderr, "usage: projcheck [PROJECT_ROOT]\n");
        return 2;
    }
    if (argc == 2 && !SetCurrentDirectoryA(argv[1]))
    {
        fprintf(stderr, "projcheck: cannot enter %s\n", argv[1]);
        return 2;
    }

    char* proj = read_file("bio2-ds.vcxproj");
    char* filt = read_file("bio2-ds.vcxproj.filters");

    List inproj = {0}, infilt = {0}, ondisk = {0}, decl = {0}, refs = {0};
    parse_items(proj, &inproj);
    parse_items(filt, &infilt);
    parse_filter_decls(filt, &decl);
    parse_filter_refs(filt, &refs);

    scan("Bio2", 1, NULL, &ondisk);
    scan("src", 1, NULL, &ondisk);
    scan("tools", 0, "c,h,txt,ini,s,inc", &ondisk);
    scan("tools\\gen_msg", 1, "c,h,txt,ini,s,inc,bat", &ondisk);
    scan("tools\\msg", 1, "c,h,txt,ini,s,inc,bat", &ondisk);
    scan("tools\\scd", 1, "c,h,txt,ini,s,inc,bat", &ondisk);
    scan("tools\\sld", 1, "c,h,txt,ini,s,inc,bat", &ondisk);
    scan(".", 0, "bat,md", &ondisk);
    int kept = 0;
    for (int i = 0; i < ondisk.count; i++)
    {
        if (strncmp(ondisk.item[i], ".\\", 2) == 0)
        {
            memmove(ondisk.item[i], ondisk.item[i] + 2, strlen(ondisk.item[i]) - 1);
        }
        if (_stricmp(ondisk.item[i], "FUNCTION_MAP.MD") != 0)
        {
            ondisk.item[kept] = ondisk.item[i];
            kept++;
        }
    }
    ondisk.count = kept;
    list_add(&ondisk, "makefile");
    list_add(&ondisk, "makefile.link");

    for (int i = 0; i < ondisk.count; i++)
    {
        if (!list_find(&inproj, ondisk.item[i]))
        {
            report("on disk but not in bio2-ds.vcxproj", ondisk.item[i]);
        }
    }
    for (int i = 0; i < inproj.count; i++)
    {
        if (GetFileAttributesA(inproj.item[i]) == INVALID_FILE_ATTRIBUTES)
        {
            report("in bio2-ds.vcxproj but not on disk", inproj.item[i]);
        }
        for (int j = 0; j < i; j++)
        {
            if (_stricmp(inproj.item[i], inproj.item[j]) == 0)
            {
                report("listed twice in bio2-ds.vcxproj", inproj.item[i]);
                break;
            }
        }
        if (!list_find(&infilt, inproj.item[i]))
        {
            report("in bio2-ds.vcxproj but not in bio2-ds.vcxproj.filters", inproj.item[i]);
        }
    }
    for (int i = 0; i < infilt.count; i++)
    {
        if (!list_find(&inproj, infilt.item[i]))
        {
            report("in bio2-ds.vcxproj.filters but not in bio2-ds.vcxproj", infilt.item[i]);
        }
    }
    for (int i = 0; i < refs.count; i++)
    {
        if (!list_find(&decl, refs.item[i]))
        {
            report("filter used but never declared", refs.item[i]);
        }
    }

    if (problems)
    {
        printf("projcheck: %d problem(s) -- update bio2-ds.vcxproj and bio2-ds.vcxproj.filters\n", problems);
        return 1;
    }
    printf("projcheck: bio2-ds.vcxproj and filters list all %d files\n", ondisk.count);
    return 0;
}
