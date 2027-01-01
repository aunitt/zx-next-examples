#ifndef TILE_SCROLL_H
#define TILE_SCROLL_H

#include <stdint.h>
#include <string.h>
#include "../world.h"

enum {
    CELL = 8, ROW_BYTES = CELL / 2, TILE_BYTES = CELL * ROW_BYTES,
    MAP_COLS = VIEW_WIDTH / CELL, WORLD_COLS = WORLD_WIDTH / CELL,
    MAP_ROWS = 32,
#ifdef FIXED_SKY
    FIRST_ROW = 15,  /* 120 pixels leave room for the deepest valley. */
#else
    FIRST_ROW = 12,
#endif
    ROWS = MAP_ROWS - FIRST_ROW,
    /* Reserve one temporary pattern per foreground row after the artwork. */
    EDGE_TILE = 128
};

typedef uint8_t Tile[TILE_BYTES];
typedef uint8_t MapRow[MAP_COLS];

/* Only the display has 40 columns. A ten-screen lane needs 400. */
#ifdef FINITE_LANE
typedef uint16_t Column;
#else
typedef uint8_t Column;
#endif

#ifdef LANE_WINDOW
/* Bank 16 is free now the owl is gone. Keep the whole lane in its
   first 8 KiB page. The hardware map and tile art stay in MMU 3. */
enum { LANE_PAGE = 32 };
typedef char LaneFitsPage[ROWS * WORLD_COLS <= 8192 ? 1 : -1];
static uint8_t (*const level)[WORLD_COLS] = (uint8_t (*)[WORLD_COLS])LANE_WINDOW;
#else
static uint8_t level[ROWS][WORLD_COLS];
#endif

static void fill_map(MapRow *map)
{
    uint8_t x, y;
    for (y = 0; y < ROWS; ++y)
        for (x = 0; x < MAP_COLS; ++x)
            map[FIRST_ROW + y][x] = level[y][x];
}

/*
 * The hardware map has 40 columns. Between tile boundaries we see
 * 39 whole world columns and parts of two more. That's 41 columns!
 * The hardware wraps, so both screen edges read the same map slot.
 *
 * For one row of pixels, let A be the tile leaving on the left
 * and B the tile entering on the right. We combine them in that slot.
 *
 * Camera moves right    Pixels in the slot
 *     0 pixels             AAAAAAAA
 *     1 pixel              BAAAAAAA
 *     2 pixels             BBAAAAAA
 *     3 pixels             BBBAAAAA
 *     4 pixels             BBBBAAAA
 *     5 pixels             BBBBBAAA
 *     6 pixels             BBBBBBAA
 *     7 pixels             BBBBBBBA
 *     8 pixels             BBBBBBBB
 *
 * At offset 3 the display starts three pixels into the slot, then
 * wraps back to its first three pixels at the far right of the screen.
 *
 *     AAAAA | ... 39 whole tiles ... | BBB
 *
 * Only offsets 1-7 need a temporary tile. At the next boundary
 * update_edge() restores a normal tile ID. Moving left reverses this.
 */
static void split_tile(uint8_t *out, const uint8_t *left,
                       const uint8_t *right, uint8_t offset, int8_t step)
{
    /* Only one pixel per row changes sides on a single camera step.
       On the first step off a boundary, start with the complete tile
       that occupied the slot. Later steps reuse this temporary copy. */
    uint8_t pixel = step > 0 ? offset - 1 : offset;
    /* Each byte holds two pixels. Even pixels use the high four bits
       (0xf0), odd pixels the low four (0x0f). ~mask keeps the neighbour. */
    uint8_t mask = pixel & 1 ? 0x0f : 0xf0;
    const uint8_t *source = step > 0 ? right : left;
    uint8_t i;

    if (step > 0 && offset == 1) memcpy(out, left, TILE_BYTES);
    if (step < 0 && offset == CELL - 1) memcpy(out, right, TILE_BYTES);
    for (i = pixel >> 1; i < TILE_BYTES; i += ROW_BYTES)
        out[i] = (source[i] & mask) | (out[i] & ~mask);
}

/* Called after one pixel of movement. Only the hardware slot wraps
   at 320. On a finite lane the camera stops at the final full view. */
static void update_rows(MapRow *dest, Tile *tiles, uint16_t camera,
                        uint16_t scroll, int8_t step, uint8_t rows, uint8_t edge)
{
    uint8_t offset = camera % CELL;
    uint8_t slot = scroll / CELL;
    Column first = camera / CELL;
#ifdef FINITE_LANE
    /* At the right stop last is one past the map. The aligned case
       below only reads last - 1 when the final column comes in. */
    Column last = first + MAP_COLS;
#else
    Column last = (first + MAP_COLS) % WORLD_COLS;
#endif
    uint8_t y;

    if (!offset) {
        /* The split has just closed. Restore a normal tile number in
           the last column when walking right, the first when going left. */
        if (step > 0) {
            slot = slot ? slot - 1 : MAP_COLS - 1;
            first = last ? last - 1 : WORLD_COLS - 1;
        }
        for (y = 0; y < rows; ++y)
            dest[y][slot] = level[y][first];
        return;
    }

    for (y = 0; y < rows; ++y) {
        uint8_t left = level[y][first], right = level[y][last];
        if (left != right) {
            /* A temporary pattern per row keeps the original art intact. */
            split_tile(tiles[edge + y], tiles[left], tiles[right], offset, step);
            left = edge + y;
        }
        dest[y][slot] = left;
    }
}

static void update_edge(MapRow *map, Tile *tiles, uint16_t camera,
                        uint16_t scroll, int8_t step)
{
    update_rows(map + FIRST_ROW, tiles, camera, scroll, step, ROWS, EDGE_TILE);
}
#endif
