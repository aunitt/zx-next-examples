/* All positions are measured from the start of the lane. Compare the
   centres of the solid wood and Pip's paws. The twig and tail are soft. */
enum {
    LOG_X = 2464, LOG_HEIGHT = 10,
    WOOD_RADIUS = 7, PAW_RADIUS = 8,
    STOP_LEFT = LOG_X - WOOD_RADIUS - PAW_RADIUS,
    STOP_RIGHT = LOG_X + WOOD_RADIUS + PAW_RADIUS
};

/* Only a walking step arriving at a face makes a sound. Pushing
   against it, taking off and sliding back down are all silent. */
static uint8_t hits_log(uint16_t fox, int8_t step, uint8_t airborne)
{
    return !airborne && ((step > 0 && fox == STOP_LEFT - 1) ||
                         (step < 0 && fox == STOP_RIGHT + 1));
}

/* Test the proposed one-pixel move after gravity, before moving either
   Pip or the camera. A step ending exactly at a face is allowed. */
static int8_t log_step(uint16_t fox, int8_t step, Motion *motion, Jump *jump)
{
    uint16_t next = fox + step;
    if (next <= STOP_LEFT || next >= STOP_RIGHT || pixels_up(jump) >= LOG_HEIGHT)
        return step;

    motion->velocity = motion->fraction = 0;
    if (fox <= STOP_LEFT || fox >= STOP_RIGHT) return 0;

    /* A short jump can leave the paws over the wood on the way down.
       Slide off the nearer side one pixel at a time. Keep a little
       downward speed so the fall resumes as soon as the paws are clear. */
    jump->height = LOG_HEIGHT * 4;
    jump->speed = -4;
    if (fox == LOG_X) return step < 0 ? -1 : 1;
    return fox < LOG_X ? -1 : 1;
}
