#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../../shared/tilemap/tile_scroll.h"

static MapRow map[MAP_ROWS];
static Tile tiles[256];

/* Give every pair of neighbours different pixels. Some rows repeat
   every ten tiles to exercise the identical-edges shortcut too. */
static void sample_level(void)
{
    int row, col, i;
    for (row = 0; row < ROWS; ++row)
        for (col = 0; col < WORLD_COLS; ++col)
            level[row][col] = 1 + (col + row) % (row % 3 ? WORLD_COLS : 10);
    for (col = 1; col <= WORLD_COLS; ++col)
        for (i = 0; i < TILE_BYTES; ++i)
            tiles[col][i] = (uint8_t)(col * 31 + i * 13);
}

static int pixel(int id, int x, int y)
{
    int pair = tiles[id][y * 4 + x / 2];
    return x % 2 ? pair & 15 : pair >> 4;
}

/* Independent reference: look up a pixel in the full level directly.
   The resulting picture must match the hardware's wrapping 40 slots. */
static void check_view(int camera, int scroll)
{
    int row, x, y;
    for (row = 0; row < ROWS; ++row) {
        for (x = 0; x < VIEW_WIDTH; ++x) {
            int world_x = (camera + x) % WORLD_WIDTH;
            int screen_x = (scroll + x) % VIEW_WIDTH;
            int expected = level[row][world_x / CELL];
            int actual = map[FIRST_ROW + row][screen_x / CELL];
            if (actual == expected) continue;
            assert(actual == EDGE_TILE + row);
            for (y = 0; y < CELL; ++y)
                assert(pixel(actual, screen_x % CELL, y) == pixel(expected, world_x % CELL, y));
        }
    }
}

int main(void)
{
    World world = {FOLLOW_RIGHT, 0};
    int scroll = 0, i, step;
    sample_level();
    fill_map(map);
    check_view(0, 0);

    /* The two rings realign after 1,600 pixels. Go another five,
       then reverse with a split tile still visible. */
    for (step = 1; step >= -1; step -= 2) {
        if (step < 0) {
            for (i = 0; i < FOLLOW_RIGHT - FOLLOW_LEFT; ++i)
                assert(move_fox(&world, -1) == 0);
        }
        for (i = 0; i < 1605; ++i) {
            assert(move_fox(&world, step) == step);
            scroll = (scroll + step + VIEW_WIDTH) % VIEW_WIDTH;
            update_edge(map, tiles, world.camera, scroll, step);
            check_view(world.camera, scroll);
        }
    }
    assert(world.camera == 0 && scroll == 0);
    for (i = 0; i < ROWS; ++i)
        assert(memcmp(map[FIRST_ROW + i], level[i], MAP_COLS) == 0);
    puts("Tilemap tests passed for both rings and a mid-tile reversal");
    return 0;
}
