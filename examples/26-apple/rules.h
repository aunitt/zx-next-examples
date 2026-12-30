#include "../../shared/world.h"

/* Both actors stand on the same path. Count a pickup when the apple
   reaches the fox's paws, regardless of the pose or tail position. */
enum { APPLE_X = 388, REACH = 10, PUFF_FRAMES = 3, PUFF_HOLD = 5 };

typedef struct {
    uint8_t collected;
    uint8_t puff;  /* Frames remaining, including the current frame. */
    uint8_t reset_held;
} Pickup;

static uint8_t within_reach(uint16_t fox, uint16_t item)
{
    /* At the seam, pixels 399 and 0 are neighbours. */
    uint16_t gap = fox > item ? fox - item : item - fox;
    if (gap > WORLD_WIDTH / 2) gap = WORLD_WIDTH - gap;
    return gap <= REACH;
}

/* Return 1 only on the frame that earns a chime. A fresh press of R
   away from the apple lets us try again without moving the camera. */
static uint8_t update_pickup(Pickup *state, uint16_t fox, uint8_t reset)
{
    uint8_t close = within_reach(fox, APPLE_X);
    if (reset && !state->reset_held && !close) {
        state->collected = 0;
        state->puff = 0;
    }
    state->reset_held = reset;
    if (state->puff) --state->puff;
    if (state->collected || !close) return 0;

    state->collected = 1;
    state->puff = PUFF_FRAMES * PUFF_HOLD;
    return 1;
}
