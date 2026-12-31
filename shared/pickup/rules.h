#include "reach.h"

enum { APPLE_X = 388, APPLE_COUNT = 1 };

typedef struct {
    uint8_t collected;
    uint8_t puff;  /* Frames remaining, including the current frame. */
    uint8_t reset_held;
} Pickup;

/* Return 1 only on the frame that earns a chime. A fresh press of R
   away from the apple lets us try again without moving the camera. */
static uint8_t update_pickup(Pickup *state, uint16_t fox, uint8_t reset)
{
    uint8_t close = within_reach(fox, APPLE_X);
#ifdef JUMPING
    close = close && reaches_apple(pixels_up(&jump));
#endif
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
