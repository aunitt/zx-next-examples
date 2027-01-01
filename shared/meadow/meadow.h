#include "../pickup/reach.h"

/* Each entry keeps the same identity when it scrolls off screen.
   Alternate red and green in walking order from Pip's starting point. */
#ifdef APPLE_TREE
static const uint16_t apple_x[] = {184, 836, TREE_COLUMN * CELL_SIZE + STEM_X, 3056};
#elif defined(FINITE_LANE)
static const uint16_t apple_x[] = {184, 836, 2072, 3056};
#else
static const uint16_t apple_x[] = {204, 294, 380, 92};
#endif
enum { APPLE_COUNT = sizeof apple_x / sizeof apple_x[0], APPLE_CENTRE = 8 };

typedef struct {
    uint8_t collected;
    uint8_t puff;
} Pickup;

typedef struct {
    uint8_t count;
    uint8_t reset_held;
    Pickup apples[APPLE_COUNT];
} Meadow;

/* Return 1 for a new pickup only. The apples are far enough apart
   that Pip can reach at most one of them in a frame. */
static uint8_t gather(Meadow *m, uint16_t fox, uint8_t height, uint8_t reset)
{
    uint8_t i, picked = 0;
    uint8_t restart = reset && !m->reset_held;
    m->reset_held = reset;
    for (i = 0; i < APPLE_COUNT; ++i) {
        Pickup *item = &m->apples[i];
        if (item->puff) --item->puff;
#ifdef APPLE_TREE
        /* The apple on the branch uses the jump test from Example 29.
           The other three can still be stepped over in mid-air. */
        if (!within_reach(fox, apple_x[i])) continue;
        if (i == TREE_APPLE ? !reaches_apple(height) : height > APPLE_CENTRE) continue;
#else
        if (height > APPLE_CENTRE || !within_reach(fox, apple_x[i])) continue;
#endif

        /* Ignore R over an apple, even a collected one. Otherwise it
           could instantly reappear, disappear and chime again. */
        restart = 0;
        if (!item->collected) {
            item->collected = 1;
            item->puff = PUFF_FRAMES * PUFF_HOLD;
            ++m->count;
            picked = 1;
        }
    }
    if (restart) {
        m->count = 0;
        for (i = 0; i < APPLE_COUNT; ++i)
            m->apples[i].collected = m->apples[i].puff = 0;
    }
    return picked;
}
