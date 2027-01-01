/* The first half of page 14 holds the seven scrolling rows.
   The second half holds their tile patterns in the path palette. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "tree.h"

static const char *const art[] = {
#include "crown.inc"
};

#ifdef RIVERBANK
#include "geometry.h"
#else
enum { LANE_COLS = 400 };
#endif
enum { TILE_SIZE = 32 };
static uint8_t page[8192];

int main(void)
{
    if (sizeof art / sizeof art[0] != CROWN_ROWS * CELL_SIZE ||
        TREE_COLUMN + TREE_COLS > LANE_COLS || CROWN_ROWS * LANE_COLS > CROWN_OFFSET ||
        TREE_COLS * CROWN_ROWS >= CROWN_EDGE) return 1;

    /* Pattern zero is transparent. Each 8x8 cell takes 32 bytes,
       with the left pixel in the high nibble of each pair. */
    const char *inks = ".123456789ABCDEF";
    unsigned id = 1;
    for (unsigned row = 0; row < CROWN_ROWS; ++row)
        for (unsigned col = 0; col < TREE_COLS; ++col) {
            uint8_t *tile = page + CROWN_OFFSET + id * TILE_SIZE;
            for (unsigned y = 0; y < CELL_SIZE; ++y) {
                const char *line = art[row * CELL_SIZE + y];
                if (strlen(line) != TREE_COLS * CELL_SIZE) return 1;
                for (unsigned x = 0; x < CELL_SIZE; x += 2) {
                    const char *p = line + col * CELL_SIZE + x;
                    const char *a = strchr(inks, p[0]), *b = strchr(inks, p[1]);
                    if (!a || !b) return 1;
                    *tile++ = (a - inks) * 16 + (b - inks);
                }
            }
            page[row * LANE_COLS + TREE_COLUMN + col] = id++;
        }

    FILE *out = fopen("build/canopy.bin", "wb");
    return !out || fwrite(page, 1, sizeof page, out) != sizeof page || fclose(out);
}
