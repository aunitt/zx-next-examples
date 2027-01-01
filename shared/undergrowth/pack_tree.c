/* Draw the tree in the same 16 inks as the lane. Each dot leaves
   the background visible. Below the bushes we need to supply the
   purple bank and grass ourselves because a tile replaces its cell. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"

static const char *const art[] = {
#include "tree.inc"
};

static unsigned ink(unsigned x, unsigned y)
{
    char c = art[y][x];
    if (c == '.') {
        if (y < 32) return 0;
        return y < 44 ? 4 : 5;
    }
    const char *inks = "0123456789ABCDEF";
    const char *p = strchr(inks, c);
    if (!p) {
        fprintf(stderr, "Unknown ink at %u,%u\n", x, y);
        exit(1);
    }
    return p - inks;
}

int main(void)
{
    unsigned tiles = 0;
    if (sizeof art / sizeof art[0] != TREE_ROWS * CELL_SIZE) return 1;
    for (unsigned row = 0; row < TREE_ROWS; ++row) {
        unsigned left = outline[row].start * CELL_SIZE;
        unsigned end = left + outline[row].width * CELL_SIZE;
        if (end > TREE_COLS * CELL_SIZE) return 1;
        for (unsigned y = row * CELL_SIZE; y < (row + 1) * CELL_SIZE; ++y) {
            if (strlen(art[y]) != TREE_COLS * CELL_SIZE ||
                strspn(art[y], ".") < left || strspn(art[y] + end, ".") < TREE_COLS * CELL_SIZE - end) {
                fprintf(stderr, "Check tree outline at row %u\n", y);
                return 1;
            }
        }
        for (unsigned tile = left; tile < end; tile += CELL_SIZE) {
            for (unsigned y = row * CELL_SIZE; y < (row + 1) * CELL_SIZE; ++y)
                for (unsigned x = tile; x < tile + CELL_SIZE; x += 2)
                    if (putchar(ink(x,y) * 16 + ink(x+1,y)) == EOF) return 1;
            ++tiles;
        }
    }
    return tiles != TREE_TILES || fflush(stdout) != 0;
}
