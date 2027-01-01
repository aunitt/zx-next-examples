#include <assert.h>
#include "../../../shared/jump/jump.h"
#include "meadow.h"

static void check_reach(void)
{
    const uint16_t x = apple_x[TREE_APPLE];
    for (int dx = -REACH - 1; dx <= REACH + 1; ++dx) {
        for (int height = 0; height <= 50; ++height) {
            Meadow m = {0};
            int close = dx >= -10 && dx <= 10;
            /* The centre is 44 pixels up. Pip reaches 28 above the paws. */
            int picked = close && height >= 16 && height <= 44;
            assert(gather(&m, x + dx, height, 0) == picked);
            assert(m.count == picked);
        }
    }
}

/* Walk the whole lane and come back. Only a jump on the way home
   can finish the basket. A held fire button gives one jump. */
static void check_walk(void)
{
    World w = {START_FOX, 0};
    Meadow m = {0};
    Jump j = {0};
    unsigned chimes = 0;
    while (w.fox < LAST_X) {
        move_fox(&w, 1);
        chimes += gather(&m, w.fox, 0, 0);
    }
    assert(m.count == 3 && chimes == 3 && !m.apples[TREE_APPLE].collected);

    while (w.fox > FIRST_X) {
        move_fox(&w, -1);
        jump_frame(&j, w.fox <= apple_x[TREE_APPLE] + 18);
        chimes += gather(&m, w.fox, pixels_up(&j), 0);
        if (w.fox == apple_x[TREE_APPLE]) {
            assert(pixels_up(&j) == 42 && m.count == 4);
            assert(m.apples[TREE_APPLE].puff);
        }
    }
    assert(m.count == 4 && chimes == 4);
    assert(!m.apples[TREE_APPLE].puff);
    /* Reset between pickups. The branch must still need a jump. */
    assert(!gather(&m, w.fox, 0, 1) && !m.count);
    assert(!gather(&m, apple_x[TREE_APPLE], 0, 0));
    assert(gather(&m, apple_x[TREE_APPLE], 20, 0));
}

int main(void)
{
    assert(apple_x[TREE_APPLE] == 2072);
    assert(sprite_x(apple_x[TREE_APPLE], 1984) == 88);
    assert(sprite_x(apple_x[TREE_APPLE], 0) == -32);
    check_reach();
    check_walk();
    return 0;
}
