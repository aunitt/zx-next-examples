#include <assert.h>
#include "../../../shared/walk/motion.h"
#include "../../../shared/world.h"

static void check_direction(int8_t dir)
{
    Motion m = {0};
    int distance = 0;
    int frame;

    /* A tap is enough to place the fox one pixel more precisely. */
    assert(move_pixel(&m, dir, 0) == dir);
    assert(move_pixel(&m, 0, 0) == 0);
    assert(m.velocity == 0 && m.fraction == 0);

    for (frame = 1; frame <= 40; ++frame) {
        int8_t pixel = move_pixel(&m, dir, 0);
        assert(pixel == 0 || pixel == dir);
        assert(m.velocity == dir * (frame < 8 ? 3 * frame : 24));
        distance += pixel * dir;
        if (frame <= 8) {
            /* Sum the first n velocities, rounding distance up. */
            assert(distance == (3 * frame * (frame + 1) / 2 + 23) / 24);
        }
    }
    assert(distance == 37);
    for (frame = 1; frame <= 6; ++frame) {
        distance += move_pixel(&m, 0, 0) * dir;
        assert(m.velocity == dir * (24 - 4 * frame));
    }
    assert(distance == 39 && m.fraction == 0);
    assert(move_pixel(&m, 0, 0) == 0);

    for (frame = 0; frame < 8; ++frame) move_pixel(&m, dir, 0);
    assert(move_pixel(&m, -dir, 0) == dir && m.velocity == dir * 16);
    assert(move_pixel(&m, -dir, 0) == 0 && m.velocity == dir * 8);
    assert(move_pixel(&m, -dir, 0) == 0 && m.velocity == 0);
    assert(move_pixel(&m, -dir, 0) == -dir && m.velocity == -dir * 3);
    /* Brake again before reaching full speed. Clamp at rest. */
    assert(move_pixel(&m, dir, 0) == 0 && m.velocity == 0);
    assert(move_pixel(&m, dir, 0) == dir);
}

static void check_switch(void)
{
    Motion m = {0};
    move_pixel(&m, 1, 0);
    assert(move_pixel(&m, -1, 1) == -1 && m.snap && !m.fraction);
    assert(move_pixel(&m, 1, 1) == 1 && m.velocity == 24);
    assert(move_pixel(&m, 0, 1) == 0 && m.velocity == 0);
    assert(move_pixel(&m, -1, 0) == -1 && m.velocity == -24);
    /* Returning to RAMP preserves the speed already reached. */
    assert(move_pixel(&m, 0, 1) == 0 && !m.snap && m.velocity == -20);
}

static void check_lap(int8_t dir)
{
    Motion m = {0};
    World scene = {CENTRE, 0};
    int frame;
    int scrolled = 0;
    for (frame = 0; frame < WORLD_WIDTH + 3; ++frame) {
        int8_t pixel = move_pixel(&m, dir, 0);
        scrolled += move_fox(&scene, pixel);
    }
    assert(scene.fox == CENTRE);
    assert(scrolled == dir * (WORLD_WIDTH - FREE_WALK));
    assert(screen_x(scene.fox, scene.camera) == CENTRE + dir * FREE_WALK);
}

int main(void)
{
    check_direction(1);
    check_direction(-1);
    check_switch();
    check_lap(1);
    check_lap(-1);
    return 0;
}
