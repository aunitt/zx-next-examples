#include <assert.h>
#include "../../../shared/tilemap/parallax.h"
#include "../../../shared/meadow/meadow.h"
#include "route.h"

/* The simulated screen stores source addresses instead of colours,
   so even a seam between two identical-looking trees is checked. */
static uint16_t ring[VIEW_WIDTH];
static uint16_t offset;
static Parallax view;

/* Load exactly the blocks used by the number keys. No transfer may
   straddle a page or accidentally copy across the end of a repeat. */
static void load_stop(World stop)
{
    assert(stop.camera <= LAST_CAMERA && stop.camera % (BLOCK * 2) == 0);
    assert(screen_x(stop.fox, stop.camera) >= FIRST_X);
    assert(screen_x(stop.fox, stop.camera) <= VIEW_WIDTH - FIRST_X);
    assert(sprite_x(SIGN_X, stop.camera) == (stop.camera ? -32 : SIGN_X));
    Meadow basket = {0};
    assert(!gather(&basket, stop.fox, 0, 0));
    for (int i = 0; i < VIEW_WIDTH; i += BLOCK) {
        uint16_t first = source_column(stop.camera / 2 + i);
        assert(first % 32 + BLOCK <= 32);
        for (int j = 0; j < BLOCK; ++j) ring[i+j] = first + j;
    }
    offset = view.tile_x = view.sky_twice = 0;
}

static void check_view(uint16_t camera)
{
    for (int i = 0; i < VIEW_WIDTH; ++i) {
        unsigned x = camera / 2 + i;
        unsigned expected;
        if (x < ENTRANCE) expected = HILLS_PAGE * 32 + x % PANORAMA_WIDTH;
        else {
            x -= ENTRANCE;
            while (x >= ART_WIDTH) x -= WOOD_WIDTH;
            expected = WOOD_PAGE * 32 + x;
        }
        assert(ring[(offset + i) % VIEW_WIDTH] == expected);
    }
}

static void walk(World *w, int8_t step)
{
    int8_t delta = move_fox(w, step);
    if (advance_layers(&view, delta, 0)) {
        uint16_t slot = edge_slot(&offset, delta);
        ring[slot] = source_column(entering_column(w->camera / 2, delta));
    }
    check_view(w->camera);
}

int main(void)
{
    assert(WOOD_PAGE * 32 + ART_WIDTH <= HILLS_PAGE * 32);
    assert(HILLS_PAGE * 32 + PANORAMA_WIDTH <= SPARE_BANK * 64);
    for (int i = 0; i < JOIN_WIDTH; i += BLOCK)
        assert((ENTRANCE + i) % PANORAMA_WIDTH % 32 + BLOCK <= 32);
    for (unsigned i = 0; i < sizeof stops_along_lane / sizeof stops_along_lane[0]; ++i) {
        World w = stops_along_lane[i];
        load_stop(w);
        check_view(w.camera);
        /* Turn on odd and even steps, including across both joins. */
        for (int j = 0; j < 193; ++j) walk(&w, 1);
        for (int j = 0; j < WORLD_WIDTH; ++j) walk(&w, -1);
        assert(w.fox == FIRST_X);
        for (int j = 0; j < WORLD_WIDTH; ++j) walk(&w, 1);
        assert(w.fox == LAST_X);
    }
    return 0;
}
