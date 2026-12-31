/* Keep the original eight steps for comparison. The next eight fade
   to the solid night colour already above the stars and below the path.
   Both treatments start from the same meadow at step zero. */
static uint8_t banded;
static uint8_t ridge_ink = RIDGE;

static uint8_t choose_border(uint8_t step)
{
    static uint8_t held;
    uint8_t down = in_key_pressed(IN_KEY_SCANCODE_g) != 0;
    if (down && !held) banded ^= 1;
    held = down;
    return banded || !step ? step : SHADES + step;
}
