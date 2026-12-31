/* Keep the original eight steps for comparison. The next eight fade
   to the solid dark blue already above the stars and below the path.
   Both treatments start from the same meadow at step zero. */
static uint8_t banded;
static uint8_t ridge_ink = RIDGE;

static uint8_t choose_border(uint8_t step)
{
    static uint8_t held;
    uint8_t down = in_key_pressed(IN_KEY_SCANCODE_g) != 0;
    if (down && !held) banded ^= 1;
    held = down;
    if (banded || !step) return step;

    /* One step from night, only the brightest sunset bands still
       round up by one red level. Skip that isolated purple stripe
       and use the final blue across both margins from here on. */
    if (step == SHADES - 1) step = SHADES;
    return SHADES + step;
}
