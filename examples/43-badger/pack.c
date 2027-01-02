/* Pack only the occupied squares of the ferry. The two faces share
   one sprite slot, so store open and shut in the same 256-byte block. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "art.h"

static unsigned ink(char pixel)
{
    static const char key[] = ".xksgawhtvmrboyp";
    const char *match = strchr(key, pixel);
    if (!pixel || !match) {
        fprintf(stderr, "Bad or missing ferry pixel\n");
        exit(1);
    }
    return (unsigned)(match - key);
}

/* As in Example 30, the first pixel occupies the high nibble. */
static void row(const char *pixels)
{
    for (int x = 0; x < 16; x += 2)
        putchar((ink(pixels[x]) << 4) | ink(pixels[x+1]));
}

int main(void)
{
    /* Put the top right tile first so the eye is on the anchor. */
    for (int y = 0; y < 16; ++y) row(&badger[y][16]);
    for (int y = 0; y < 16; ++y) {
        char closed[16];
        memcpy(closed, &badger[y][16], sizeof closed);
        if (y == 12) memcpy(closed, "kkkk", 4);
        if (y == 13) memcpy(closed, "xxxx", 4);
        row(closed);
    }
    for (int y = 0; y < 16; ++y) row(badger[y]);
    for (int tile = 0; tile < 2; ++tile)
        for (int y = 16; y < 32; ++y)
            row(&badger[y][16 * tile]);
    for (int tile = 0; tile < 5; ++tile)
        for (int y = 0; y < 16; ++y)
            row(&punt[y][16 * tile]);

    return fflush(stdout) || ferror(stdout);
}
