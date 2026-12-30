#include <assert.h>
#include <stdio.h>
#include "../../../shared/tilemap/parallax.h"

static void check_camera(void)
{
    World world = {CENTRE, 0};
    Parallax view = {0, 0};
    int i;

    /* The landscape stays still for the first 48 steps. */
    for (i = 0; i < FREE_WALK; ++i)
        assert(advance_layers(&view, move_fox(&world, 1), 0) == 0);
    assert(view.tile_x == 0 && view.sky_twice == 0);

    for (i = 1; i <= 2 * WORLD_WIDTH; ++i) {
        int step = move_fox(&world, 1);
        assert(advance_layers(&view, step, 0) == (i % 2 == 0));
        assert(view.tile_x == i % VIEW_WIDTH);
        assert(sky_x(&view) == (i / 2) % WORLD_WIDTH);
        if (i == WORLD_WIDTH) assert(world.camera == 0 && sky_x(&view) == 200);
    }
    assert(world.camera == 0 && sky_x(&view) == 0);
    assert(view.tile_x == 160);  /* Same picture, different map slot. */
}

static void check_change_of_speed(void)
{
    Parallax view = {0, 0};
    assert(advance_layers(&view, 1, 0) == 0);  /* Sky at 0.5 */
    assert(advance_layers(&view, 0, 1) == 0);  /* Press Space while idle */
    assert(advance_layers(&view, 1, 1) == 1);  /* 1.5 */
    assert(advance_layers(&view, 1, 0) == 1);  /* 2.0 */
    assert(advance_layers(&view, -1, 0) == -1);
    assert(advance_layers(&view, -1, 1) == -1);
    assert(advance_layers(&view, -1, 0) == 0);
    assert(view.tile_x == 0 && view.sky_twice == 0);
}

static void check_every_position(void)
{
    int tile, half, step, full;
    const int period = 2 * WORLD_WIDTH;
    for (tile = 0; tile < VIEW_WIDTH; ++tile) {
        for (half = 0; half < period; ++half) {
            for (step = -1; step <= 1; ++step) {
                for (full = 0; full <= 1; ++full) {
                    Parallax view = {tile, half};
                    int next = (half + step * (1 + full) + period) % period;
                    int shift = advance_layers(&view, step, full);
                    assert(view.tile_x == (tile + step + VIEW_WIDTH) % VIEW_WIDTH);
                    assert(view.sky_twice == next);
                    /* The DMA step must reproduce the displayed position,
                       including 399 to 0 and 0 to 399. */
                    assert(shift == 0 || shift == step);
                    assert(step_x(half / 2, shift) == next / 2);
                }
            }
        }
    }
}

int main(void)
{
    check_camera();
    check_change_of_speed();
    check_every_position();
    puts("Parallax tests passed for both speeds, turns and independent wraps");
    return 0;
}
