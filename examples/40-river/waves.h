/* Signed sine values, one turn in 64 steps. Two slow waves travel
   through one another. The nearest rows move furthest. */
static uint8_t displacement(uint8_t strip, uint8_t phase)
{
    static const int8_t sine[] = {
         0, 1, 2, 2, 3, 4, 4, 5, 6, 6, 7, 7, 7, 8, 8, 8,
         8, 8, 8, 8, 7, 7, 7, 6, 6, 5, 4, 4, 3, 2, 2, 1,
         0,-1,-2,-2,-3,-4,-4,-5,-6,-6,-7,-7,-7,-8,-8,-8,
        -8,-8,-8,-8,-7,-7,-7,-6,-6,-5,-4,-4,-3,-2,-2,-1
    };
    /* One byte is a whole turn. The gaps between phases get smaller
       towards the foreground so waves spread out in perspective.
       A runs three turns downstream while B runs two upstream. */
    uint8_t angle = (uint8_t)(strip * (160 - strip));
    uint8_t a = (uint8_t)(angle - phase * 3);
    uint8_t b = (uint8_t)(strip * 37 + phase * 2);
    int16_t wave = 2 * sine[a >> 2] + sine[b >> 2];
    uint8_t strength = 3 + (strip >> 2);
    return BIAS + (wave * strength) / 64;
}
