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
    for (int y = 0; y < 16; ++y) row(badger[y]);
    for (int y = 0; y < 16; ++y) {
        /* Close the eye without changing the cap or muzzle. */
        if (y == 12) row("....xhhhakkkkkkk");
        else if (y == 13) row("...xwhhakkkxxxxk");
        else row(badger[y]);
    }
    for (int tile = 1; tile < 4; ++tile)
        for (int y = 0; y < 16; ++y)
            row(&badger[16 * (tile / 2) + y][16 * (tile % 2)]);
    for (int tile = 0; tile < 5; ++tile)
        for (int y = 0; y < 16; ++y)
            row(&punt[y][16 * tile]);

    return fflush(stdout) || ferror(stdout);
}
