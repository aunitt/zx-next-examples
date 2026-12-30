#include "../../shared/world.h"

/* The camera lets the fox move 48 pixels each way. Use five positions
   across that range. Zero is reserved for an empty sound request. */
enum { PAN_LEFT = 1, LEAN_LEFT, MIDDLE, LEAN_RIGHT, PAN_RIGHT };

static uint8_t balance(int16_t x)
{
    int16_t offset = x - CENTRE;
    if (offset <= -3 * FREE_WALK / 4) return PAN_LEFT;
    if (offset <= -FREE_WALK / 4) return LEAN_LEFT;
    if (offset >= 3 * FREE_WALK / 4) return PAN_RIGHT;
    if (offset >= FREE_WALK / 4) return LEAN_RIGHT;
    return MIDDLE;
}

/* In the eight drawings, the forward paw hits the ground in poses
   0 and 4. Trigger on entry, not on all four frames of a pose.
   Turning restarts the animation at 0. Leave at least half a step
   between sounds so a quick reversal can't make a double tap. */
enum { OTHER_PAW = 0x80, MIN_GAP = 8 };

typedef struct {
    uint8_t previous, cooldown;
} Gait;

static uint8_t contact(Gait *gait, uint8_t pose, int16_t x)
{
    uint8_t old = gait->previous;
    gait->previous = pose;
    if (gait->cooldown) --gait->cooldown;
    if (gait->cooldown || pose == old || (pose != 0 && pose != 4)) return 0;

    gait->cooldown = MIN_GAP;
    return balance(x) | (pose == 4 ? OTHER_PAW : 0);
}
