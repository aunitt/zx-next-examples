#include <assert.h>
#include "../../../shared/meadow/meadow.h"

static void lap(int8_t step)
{
    World w = {CENTRE, 0};
    Meadow m = {0};
    unsigned chimes = 0;
    for (int leg = 0; leg < 2; ++leg) {
        for (int i = 0; i < WORLD_WIDTH; ++i) {
            move_fox(&w, step);
            chimes += gather(&m, w.fox, 0, 0);
            assert(m.count == chimes);
        }
        assert(w.fox == CENTRE && chimes == APPLE_COUNT);
        for (int i = 0; i < APPLE_COUNT; ++i) {
            assert(m.apples[i].collected);
            assert(!m.apples[i].puff);
        }
        step = -step;
    }
}

static void jump_over(void)
{
    Meadow m = {0};
    uint16_t x = apple_x[1];
    for (int dx = -REACH; dx <= REACH; ++dx)
        assert(!gather(&m, x + dx, APPLE_CENTRE + 1, 0));
    assert(!gather(&m, x + REACH + 1, 0, 0));
    assert(gather(&m, x + REACH, APPLE_CENTRE, 0));
    assert(m.count == 1 && m.apples[1].collected && !m.apples[0].collected);
    for (int t = PUFF_FRAMES * PUFF_HOLD; t; --t) {
        assert(m.apples[1].puff == t);
        assert(!gather(&m, x, 0, 0));
    }
    assert(!m.apples[1].puff && m.count == 1);
}

static void reset(void)
{
    Meadow m = {0};
    assert(gather(&m, apple_x[2], 0, 0));
    assert(!gather(&m, apple_x[2], 0, 1));
    assert(!gather(&m, CENTRE, 0, 1));
    assert(m.count == 1);
    assert(gather(&m, apple_x[3], 0, 0));
    assert(!gather(&m, CENTRE, 0, 1));
    assert(!m.count);
    for (int i = 0; i < APPLE_COUNT; ++i)
        assert(!m.apples[i].puff && !m.apples[i].collected);
    assert(gather(&m, apple_x[2], 0, 1));
    assert(!gather(&m, CENTRE, 0, 1) && m.count == 1);
}

int main(void)
{
    lap(1);
    lap(-1);
    jump_over();
    reset();
    return 0;
}
