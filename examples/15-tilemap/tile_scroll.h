#ifndef TILE_SCROLL_H
#define TILE_SCROLL_H

#include <stdint.h>
#include "../../shared/world.h"

enum {
    CELL = 8, ROW_BYTES = CELL / 2, TILE_BYTES = CELL * ROW_BYTES,
    MAP_COLS = VIEW_WIDTH / CELL, WORLD_COLS = WORLD_WIDTH / CELL,
    MAP_ROWS = 32, FIRST_ROW = 12, ROWS = MAP_ROWS - FIRST_ROW,
    EDGE_TILE = 128
};

typedef uint8_t Tile[TILE_BYTES];
typedef uint8_t MapRow[MAP_COLS];

/* Keep the 50-column level separate from the 40-column hardware map.
   The first 12 rows are always transparent. */
static uint8_t level[ROWS][WORLD_COLS];

static void fill_map(MapRow *map)
{
    uint8_t x, y;
    for (y = 0; y < ROWS; ++y)
        for (x = 0; x < MAP_COLS; ++x)
            map[FIRST_ROW + y][x] = level[y][x];
}

/* Between tile boundaries one map cell appears at BOTH screen edges.
   At offset 3 its first three pixels appear on the right, the other
   five on the left. Each byte stores two pixels, high nibble first. */
static void split_tile(uint8_t *out, const uint8_t *left,
                       const uint8_t *right, uint8_t offset)
{
    uint8_t row, pair;
    for (pair = 0; pair < ROW_BYTES; ++pair) {
        /* Take both pixels, just the first pixel, or neither from the right. */
        uint8_t mask = 0;
        if (offset >= 2 * pair + 2) mask = 0xff;
        else if (offset == 2 * pair + 1) mask = 0xf0;
        for (row = 0; row < CELL; ++row) {
            uint8_t i = row * ROW_BYTES + pair;
            out[i] = (right[i] & mask) | (left[i] & ~mask);
        }
    }
}

/* Called after one pixel of movement. Both positions count pixels,
   but the hardware offset wraps at 320 and the camera at 400. */
static void update_edge(MapRow *map, Tile *tiles, uint16_t camera,
                        uint16_t scroll, int8_t step)
{
    uint8_t offset = camera % CELL;
    uint8_t slot = scroll / CELL;
    uint8_t first = camera / CELL;
    uint8_t last = (first + MAP_COLS) % WORLD_COLS;
    uint8_t y;

    if (!offset) {
        /* The split has just closed. Restore a normal tile number in
           the last column when walking right, the first when going left. */
        if (step > 0) {
            slot = slot ? slot - 1 : MAP_COLS - 1;
            first = last ? last - 1 : WORLD_COLS - 1;
        }
        for (y = 0; y < ROWS; ++y)
            map[FIRST_ROW + y][slot] = level[y][first];
        return;
    }

    for (y = 0; y < ROWS; ++y) {
        uint8_t left = level[y][first], right = level[y][last];
        if (left != right) {
            /* A temporary pattern per row keeps the original art intact. */
            split_tile(tiles[EDGE_TILE + y], tiles[left], tiles[right], offset);
            left = EDGE_TILE + y;
        }
        map[FIRST_ROW + y][slot] = left;
    }
}
#endif
