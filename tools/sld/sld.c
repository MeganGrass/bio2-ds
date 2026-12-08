/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\sld\sld.c
 * 
 *  sld -c <in> <out>   compress <in> into SLD-format <out>
 *  sld -d <in> <out>   decompress SLD-format <in> into <out>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char UCHAR;
typedef unsigned int UINT;

#define SLD_MIN_LEN     3
#define SLD_MAX_LEN     273     /* 18 + 255 */
#define SLD_MAX_DIST    2048
#define SLD_MAX_LIT     271     /* 16 + 255 */

static UCHAR* read_whole_file(const char* path, long* out_size)
{
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        fprintf(stderr, "sld: cannot open %s\n", path);
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    UCHAR* buf = (UCHAR*)malloc(size > 0 ? (size_t)size : 1);
    if (!buf)
    {
        fprintf(stderr, "sld: out of memory reading %s\n", path);
        fclose(f);
        return NULL;
    }
    if (size > 0 && fread(buf, 1, (size_t)size, f) != (size_t)size)
    {
        fprintf(stderr, "sld: short read on %s\n", path);
        free(buf);
        fclose(f);
        return NULL;
    }
    fclose(f);
    *out_size = size;
    return buf;
}

/* ---------------------------------------------------------------- decompress */

static int sld_decompress(const UCHAR* src, long src_size, UCHAR** out_buf, long* out_size)
{
    if (src_size < 6)
    {
        fprintf(stderr, "sld: input too short for the 6-byte stream header\n");
        return 1;
    }
    UINT declared_size = (UINT)src[0] | ((UINT)src[1] << 8) | ((UINT)src[2] << 16) | ((UINT)src[3] << 24);
    long sp = 6;

    size_t cap = declared_size > 0 ? (size_t)declared_size + 64 : 64;
    UCHAR* dst = (UCHAR*)malloc(cap);
    size_t dlen = 0;

    if (!dst)
    {
        fprintf(stderr, "sld: out of memory decompressing\n");
        return 1;
    }

#define ENSURE(extra) \
    do { \
        if (dlen + (extra) > cap) { \
            while (dlen + (extra) > cap) cap *= 2; \
            UCHAR* grown = (UCHAR*)realloc(dst, cap); \
            if (!grown) { fprintf(stderr, "sld: out of memory decompressing\n"); free(dst); return 1; } \
            dst = grown; \
        } \
    } while (0)

#define NEED_BYTE(var) \
    do { \
        if (sp >= src_size) { fprintf(stderr, "sld: truncated input (no 0xFF terminator)\n"); free(dst); return 1; } \
        (var) = src[sp++]; \
    } while (0)

    for (;;)
    {
        UCHAR c;
        NEED_BYTE(c);

        if (c == 0xFF)
        {
            break;
        }

        if (c & 0x10)
        {
            /* literal run */
            UINT nib = c & 0x0F;
            UINT count;
            if (nib == 0)
            {
                UCHAR extra;
                NEED_BYTE(extra);
                count = 16 + extra;
            }
            else
            {
                count = 16 - nib;
            }
            if (sp + (long)count > src_size)
            {
                fprintf(stderr, "sld: truncated input (literal run past end)\n");
                free(dst);
                return 1;
            }
            ENSURE(count);
            memcpy(dst + dlen, src + sp, count);
            dlen += count;
            sp += count;
        }
        else
        {
            /* back-reference: distance byte comes right after the control byte, and
               only then (if the length nibble is 15) the extra length byte */
            UINT nib = c & 0x0F;
            UINT length = nib + 3;
            UCHAR b2;
            NEED_BYTE(b2);
            if (nib == 0x0F)
            {
                UCHAR extra;
                NEED_BYTE(extra);
                length = 18 + extra;
            }
            UINT top3 = (c >> 5) & 0x7;
            UINT off = (top3 << 8) | b2;
            UINT dist = SLD_MAX_DIST - off;
            if (dist == 0 || (size_t)dist > dlen)
            {
                fprintf(stderr, "sld: corrupt input (back-reference distance %u exceeds output so far)\n", dist);
                free(dst);
                return 1;
            }
            ENSURE(length);
            size_t msrc = dlen - dist;
            for (UINT i = 0; i < length; i++)
            {
                dst[dlen + i] = dst[msrc + i];
            }
            dlen += length;
        }
    }

#undef ENSURE
#undef NEED_BYTE

    if ((UINT)dlen != declared_size)
    {
        fprintf(stderr, "sld: warning: header declared %u decompressed bytes, got %zu\n",
            declared_size, dlen);
    }

    *out_buf = dst;
    *out_size = (long)dlen;
    return 0;
}

/* ------------------------------------------------------------------ compress */

/* Hash chains over the 3-byte prefix at each position, newest-first, so the match
   search below tries the closest (cheapest-distance) candidates first and can bail
   out early once it has a long-enough match. */
#define HASH_BITS   15
#define HASH_SIZE   (1 << HASH_BITS)
#define MAX_CHAIN    64   /* bound the search so compression stays fast on large files */

static UINT hash3(const UCHAR* p)
{
    UINT h = (UINT)p[0] | ((UINT)p[1] << 8) | ((UINT)p[2] << 16);
    h *= 2654435761u;
    return h >> (32 - HASH_BITS);
}

static void emit_literals(FILE* out, const UCHAR* src, long from, long to)
{
    while (from < to)
    {
        long run = to - from;
        if (run > SLD_MAX_LIT)
        {
            run = SLD_MAX_LIT;
        }
        if (run <= 15)
        {
            UCHAR ctrl = (UCHAR)(0x10 | (16 - run));
            fputc(ctrl, out);
        }
        else
        {
            fputc(0x10, out);
            fputc((UCHAR)(run - 16), out);
        }
        fwrite(src + from, 1, (size_t)run, out);
        from += run;
    }
}

static void emit_match(FILE* out, UINT length, UINT dist)
{
    UINT off = SLD_MAX_DIST - dist;
    UINT top3 = (off >> 8) & 0x7;
    UCHAR b2 = (UCHAR)(off & 0xFF);

    while (length > 0)
    {
        UINT take = length;
        if (take > SLD_MAX_LEN)
        {
            take = SLD_MAX_LEN;
        }
        /* keep every split piece at least SLD_MIN_LEN so each is independently valid */
        if (length - take > 0 && length - take < SLD_MIN_LEN)
        {
            take -= (SLD_MIN_LEN - (length - take));
        }
        if (take <= 17)
        {
            UCHAR ctrl = (UCHAR)((top3 << 5) | (take - 3));
            fputc(ctrl, out);
            fputc(b2, out);
        }
        else
        {
            UCHAR ctrl = (UCHAR)((top3 << 5) | 0x0F);
            fputc(ctrl, out);
            fputc(b2, out);
            fputc((UCHAR)(take - 18), out);
        }
        length -= take;
    }
}

static int sld_compress(const UCHAR* src, long src_size, FILE* out)
{
    /* 6-byte stream header Desld_init always skips: declared decompressed size (LE
       ULONG) then FF FF, matching every real stream sampled from the retail ISO */
    fputc((UCHAR)(src_size & 0xFF), out);
    fputc((UCHAR)((src_size >> 8) & 0xFF), out);
    fputc((UCHAR)((src_size >> 16) & 0xFF), out);
    fputc((UCHAR)((src_size >> 24) & 0xFF), out);
    fputc(0xFF, out);
    fputc(0xFF, out);

    int* head = (int*)malloc(sizeof(int) * HASH_SIZE);
    int* prev = (int*)malloc(sizeof(int) * (src_size > 0 ? (size_t)src_size : 1));
    if (!head || !prev)
    {
        fprintf(stderr, "sld: out of memory compressing\n");
        free(head);
        free(prev);
        return 1;
    }
    for (int i = 0; i < HASH_SIZE; i++)
    {
        head[i] = -1;
    }

    long pos = 0;
    long lit_start = 0;

    while (pos < src_size)
    {
        UINT best_len = 0;
        long best_dist = 0;

        if (pos + SLD_MIN_LEN <= src_size)
        {
            UINT h = hash3(src + pos);
            int cand = head[h];
            int tries = 0;
            long max_len_here = src_size - pos;
            if (max_len_here > SLD_MAX_LEN)
            {
                max_len_here = SLD_MAX_LEN;
            }

            while (cand >= 0 && tries < MAX_CHAIN)
            {
                long dist = pos - cand;
                if (dist > SLD_MAX_DIST)
                {
                    break;
                }
                long len = 0;
                while (len < max_len_here && src[cand + len] == src[pos + len])
                {
                    len++;
                }
                if ((UINT)len > best_len)
                {
                    best_len = (UINT)len;
                    best_dist = dist;
                    if (best_len >= (UINT)max_len_here)
                    {
                        break;
                    }
                }
                cand = prev[cand];
                tries++;
            }
        }

        if (best_len >= SLD_MIN_LEN)
        {
            if (lit_start < pos)
            {
                emit_literals(out, src, lit_start, pos);
            }
            emit_match(out, best_len, (UINT)best_dist);

            /* index every position covered by the match so later matches can reach into it */
            long end = pos + best_len;
            while (pos < end)
            {
                if (pos + SLD_MIN_LEN <= src_size)
                {
                    UINT h = hash3(src + pos);
                    prev[pos] = head[h];
                    head[h] = (int)pos;
                }
                pos++;
            }
            lit_start = pos;
        }
        else
        {
            if (pos + SLD_MIN_LEN <= src_size)
            {
                UINT h = hash3(src + pos);
                prev[pos] = head[h];
                head[h] = (int)pos;
            }
            pos++;
        }
    }

    if (lit_start < src_size)
    {
        emit_literals(out, src, lit_start, src_size);
    }
    fputc(0xFF, out);

    free(head);
    free(prev);
    return 0;
}

/* --------------------------------------------------------------------- main */

static void usage(void)
{
    fprintf(stderr,
        "usage: sld -c <in> <out>   compress <in> into SLD-format <out>\n"
        "       sld -d <in> <out>   decompress SLD-format <in> into <out>\n");
}

int main(int argc, char** argv)
{
    if (argc != 4 || (strcmp(argv[1], "-c") != 0 && strcmp(argv[1], "-d") != 0))
    {
        usage();
        return 1;
    }

    long in_size = 0;
    UCHAR* in_buf = read_whole_file(argv[2], &in_size);
    if (!in_buf)
    {
        return 1;
    }

    if (strcmp(argv[1], "-d") == 0)
    {
        UCHAR* out_buf = NULL;
        long out_size = 0;
        if (sld_decompress(in_buf, in_size, &out_buf, &out_size) != 0)
        {
            free(in_buf);
            return 1;
        }
        FILE* f = fopen(argv[3], "wb");
        if (!f)
        {
            fprintf(stderr, "sld: cannot write %s\n", argv[3]);
            free(in_buf);
            free(out_buf);
            return 1;
        }
        fwrite(out_buf, 1, (size_t)out_size, f);
        fclose(f);
        fprintf(stderr, "sld: decompressed %ld -> %ld bytes\n", in_size, out_size);
        free(out_buf);
    }
    else
    {
        FILE* f = fopen(argv[3], "wb");
        if (!f)
        {
            fprintf(stderr, "sld: cannot write %s\n", argv[3]);
            free(in_buf);
            return 1;
        }
        if (sld_compress(in_buf, in_size, f) != 0)
        {
            fclose(f);
            free(in_buf);
            return 1;
        }
        long out_size = ftell(f);
        fclose(f);
        fprintf(stderr, "sld: compressed %ld -> %ld bytes\n", in_size, out_size);
    }

    free(in_buf);
    return 0;
}
