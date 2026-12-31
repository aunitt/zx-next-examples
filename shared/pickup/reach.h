#include "../world.h"

/* Test horizontal distance independently of the pose and tail. */
enum { REACH = 10, PUFF_FRAMES = 3, PUFF_HOLD = 5 };

static uint8_t within_reach(uint16_t fox, uint16_t item)
{
    /* At the seam, pixels 399 and 0 are neighbours. */
    uint16_t gap = fox > item ? fox - item : item - fox;
    if (gap > WORLD_WIDTH / 2) gap = WORLD_WIDTH - gap;
    return gap <= REACH;
}
