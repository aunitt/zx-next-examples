#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "layout.h"
#include "tree.h"
#include "colours.h"

/* Check the two assumptions that make a change of scenery invisible.
   The half-speed background is opaque, and the first screen of upper
   tiles is empty regardless of where the hardware scroll has wrapped. */
static void check_background(void)
{
    for (int bank = JOIN_WIDTH / 64; bank < ART_WIDTH / 64; ++bank) {
        char name[32];
        snprintf(name, sizeof name, "build/wood%d.bin", bank);
        FILE *f = fopen(name, "rb");
        assert(f);
        for (int x = 0; x < 64; ++x)
            for (int y = 0; y < 256; ++y) {
                int pixel = fgetc(f);
                assert(pixel != EOF);
                if (y < 120) assert(pixel != 0 && pixel != SHOW_HILLS);
            }
        assert(!fclose(f));
    }
}

/* Decode the packed page just as the Next will. Check the complete
   view, including transparent cells and the last row before the split. */
static const char *const drawing[] = {
#include "crown.inc"
};

int main(void)
{
    unsigned char page[8192];
    FILE *f = fopen("build/canopy.bin", "rb");
    assert(f);
    assert(fread(page, 1, sizeof page, f) == sizeof page);
    assert(fgetc(f) == EOF && !fclose(f));
    for (int y = 0; y < CROWN_ROWS * 8; ++y)
        for (int x = 0; x < 3200; ++x) {
            int id = page[y / 8 * 400 + x / 8];
            assert(id < CROWN_EDGE);
            if (x < 2 * TREES_START + 320) assert(!id);
            int byte = page[CROWN_OFFSET + id * 32 + y % 8 * 4 + x % 8 / 2];
            int ink = x % 2 ? byte & 15 : byte >> 4;
            int u = x - TREE_COLUMN * 8;
            char expected = u >= 0 && u < TREE_COLS * 8 ? drawing[y][u] : '.';
            assert(".123456789ABCDEF"[ink] == expected);
        }
    check_background();
    return 0;
}
