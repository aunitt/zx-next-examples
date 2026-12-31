#include "../world.h"

/* Test horizontal distance independently of the pose and tail. */
enum { REACH = 10, PUFF_FRAMES = 3, PUFF_HOLD = 5 };

static uint8_t within_reach(uint16_t fox, uint16_t item)
{
    uint16_t gap = fox > item ? fox - item : item - fox;
#ifndef FINITE_LANE
    /* Only on the loop are pixels 399 and 0 neighbours. */
    if (gap > WORLD_WIDTH / 2) gap = WORLD_WIDTH - gap;
#endif
    return gap <= REACH;
}
