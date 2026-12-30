#include <assert.h>
#include "../../../shared/pickup/rules.h"

static void boundaries(void)
{
    assert(!within_reach(SIGN_X, APPLE_X));
    assert(within_reach(APPLE_X - REACH, APPLE_X));
    assert(!within_reach(APPLE_X - REACH - 1, APPLE_X));
    assert(within_reach(APPLE_X + REACH, APPLE_X));
    assert(!within_reach(APPLE_X + REACH + 1, APPLE_X));

    /* Try an item closer to the seam, on either side of pixel 0. */
    assert(within_reach(WORLD_WIDTH - REACH, 0));
    assert(within_reach(0, WORLD_WIDTH - REACH));
    assert(!within_reach(0, WORLD_WIDTH - REACH - 1));
}

static void round_trip(int8_t direction)
{
    World world = {CENTRE, 0};
    Pickup state = {0};
    int chimes = 0;
    int puffs = 0;

    assert(screen_x(APPLE_X, world.camera) + 8 <= 0);
    for (int lap = 0; lap < 2; ++lap) {
        for (int x = 0; x < WORLD_WIDTH; ++x) {
            move_fox(&world, direction);
            chimes += update_pickup(&state, world.fox, 0);
            if (state.puff) ++puffs;
            if (world.fox == APPLE_X) assert(state.collected);
        }
        assert(world.fox == CENTRE);
        assert(chimes == 1 && puffs == PUFF_FRAMES * PUFF_HOLD);
        direction = -direction;
    }
}

static void reset(void)
{
    Pickup state = {0};
    assert(update_pickup(&state, APPLE_X, 0));
    assert(!update_pickup(&state, APPLE_X, 1));
    assert(!update_pickup(&state, CENTRE, 1));
    assert(state.collected);  /* Holding R while leaving cannot reset. */
    assert(!update_pickup(&state, CENTRE, 0));
    assert(!update_pickup(&state, CENTRE, 1));
    assert(!state.collected && !state.puff);
    assert(update_pickup(&state, APPLE_X, 1));
    assert(!update_pickup(&state, APPLE_X, 1));
}

int main(void)
{
    boundaries();
    round_trip(1);
    round_trip(-1);
    reset();
    return 0;
}
