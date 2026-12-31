#include <assert.h>
#define FIXED_SKY
#include "../../../shared/tilemap/tile_scroll.h"
#include "../../../shared/tilemap/parallax.h"
#include "../../../shared/meadow/meadow.h"

static MapRow map[MAP_ROWS];
static Tile tiles[256];

/* Each test tile has a solid colour. Make adjacent columns and columns
   256 apart different, so a truncated index changes the picture. */
static void setup(void)
{
    assert(sizeof level == 6800 && WORLD_COLS == 400);
    for (int i = 1; i <= 13; ++i)
        memset(tiles[i], i * 17, TILE_BYTES);
    for (int y = 0; y < ROWS; ++y)
        for (int x = 0; x < WORLD_COLS; ++x)
            level[y][x] = 1 + (x + y) % 13;
    fill_map(map);
}

/* Compare the hardware ring with a direct lookup, including both
   halves of a split edge after each single-pixel step. */
static void check_view(int camera, int scroll)
{
    assert(scroll == camera % VIEW_WIDTH);
    for (int y = 0; y < ROWS; ++y) {
        for (int x = 0; x < VIEW_WIDTH; ++x) {
            int pos = (scroll + x) % VIEW_WIDTH;
            int id = map[FIRST_ROW + y][pos / CELL];
            int pair = tiles[id][(pos % CELL) / 2];
            int pixel = pos & 1 ? pair & 15 : pair >> 4;
            assert(pixel == level[y][(camera + x) / CELL]);
        }
    }
}

static void walk(World *w, Parallax *view, int8_t step)
{
    int old = w->camera;
    int8_t delta = move_fox(w, step);
    assert(w->camera <= LAST_CAMERA && w->camera == old + delta);
    int x = screen_x(w->fox, w->camera);
    assert(x >= FIRST_X && x <= VIEW_WIDTH - FIRST_X);
    if (w->camera) assert(x >= FOLLOW_LEFT);
    if (w->camera < LAST_CAMERA) assert(x <= FOLLOW_RIGHT);
    advance_layers(view, delta, 0);
    assert(sky_x(view) == w->camera / 2 % 400);
    if (delta) update_edge(map, tiles, w->camera, view->tile_x, delta);
    check_view(w->camera, view->tile_x);
}

int main(void)
{
    World w = {START_FOX, 0};
    Parallax view = {0};
    Meadow basket = {0};
    setup();
    assert(!within_reach(0, WORLD_WIDTH - 1));
    assert(sprite_x(512 + 100, 0) == -32 && sprite_x(100, 512) == -32);
    assert(sprite_x(10, 13) == -3 && sprite_x(324, 0) == 324);
    for (int i = 0; i < VIEW_WIDTH; ++i) walk(&w, &view, -1);
    assert(w.fox == FIRST_X && w.camera == 0);
    for (int pass = 0; pass < 2; ++pass) {
        int chimes = 0;
        for (int i = 0; i < WORLD_WIDTH; ++i) {
            walk(&w, &view, pass ? -1 : 1);
            chimes += gather(&basket, w.fox, 0, 0);
        }
        assert(chimes == (pass ? 0 : APPLE_COUNT));
        assert(w.fox == (pass ? FIRST_X : LAST_X));
        assert(w.camera == (pass ? 0 : LAST_CAMERA));
    }

    /* Turn around mid-tile above column 255. The camera stays still
       while Pip crosses the follow zone, then retraces those pixels. */
    for (int i = 0; i < 2301; ++i) walk(&w, &view, 1);
    assert(w.camera > 2048 && w.camera % CELL);
    for (int i = 0; i < 2301; ++i) walk(&w, &view, -1);
    assert(w.camera == 0 && !view.tile_x && !view.sky_twice);
    return 0;
}
