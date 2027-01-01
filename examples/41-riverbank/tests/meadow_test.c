#include <assert.h>
#include "../../../shared/world.h"
#include "route.h"

/* The shortcut and walking a complete route must agree on the last
   camera position. Turn round at every step of the final screen. */
static void walk(World w)
{
    int frames = 0;
    while (w.fox != LAST_X) {
        World old = w;
        int step = move_fox(&w, 1);
        assert(++frames < 2 * WORLD_WIDTH);
        assert(w.camera <= LAST_CAMERA && w.fox <= LAST_X);
        assert(w.fox >= old.fox && w.fox <= old.fox+1);
        assert(w.camera == old.camera + step);
        assert(step || w.fox == old.fox+1);
        assert(sprite_x(w.fox, w.camera) >= FIRST_X);
        if (w.camera > CLEARING) {
            World turn = w;
            move_fox(&turn, -1);
            assert(turn.fox == w.fox-1 && turn.camera == w.camera);
        }
    }
    assert(w.camera == LAST_CAMERA && screen_x(w.fox, w.camera) == LANDING_X);
    for (int i = 0; i < 200; ++i) assert(!move_fox(&w, 1));
    assert(w.fox == LAST_X && w.camera == LAST_CAMERA);
    frames = 0;
    while (w.fox != FIRST_X) {
        World old = w;
        move_fox(&w, -1);
        assert(++frames < 2 * WORLD_WIDTH);
        assert(w.fox <= old.fox && w.fox+1 >= old.fox);
        assert(w.camera <= old.camera && w.camera+1 >= old.camera);
        assert(sprite_x(w.fox, w.camera) >= FIRST_X);
    }
    assert(!w.camera && !move_fox(&w, -1));
}

int main(void)
{
    for (unsigned i = 0; i < sizeof stops_along_lane / sizeof(World); ++i)
        walk(stops_along_lane[i]);

    /* The same 320-column ring is reused for the whole journey. */
    uint16_t offset = 0;
    for (int camera = 1; camera <= LAST_CAMERA; ++camera) {
        int left = landscape_x(camera);
        if (camera > CLEARING) assert(left == landscape_x(camera-1) + 1);
        if (left == landscape_x(camera-1)) continue;
        uint16_t x = entering_column(left, 1);
        assert(edge_slot(&offset, 1) == x % VIEW_WIDTH);
        if (x >= CLEARING/2)
            assert(source_column(x) == EXIT_PAGE*32 + x - CLEARING/2);
    }
    for (int camera = LAST_CAMERA; camera; --camera) {
        int left = landscape_x(camera-1);
        if (left != landscape_x(camera))
            assert(edge_slot(&offset, -1) == entering_column(left, -1) % VIEW_WIDTH);
    }
    assert(offset == 0);
    return 0;
}
