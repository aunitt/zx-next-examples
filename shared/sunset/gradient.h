/* Each stop gives the first row of a colour and its RRRGGGBBB value.
   Include each 16-row boundary because the sky index changes there.
   The last colour is the target for the tiny gaps between peaks. */
static const struct {
    uint8_t y;
    uint16_t rgb;
} stops[] = {
    {  0, 0x04b}, { 16, 0x08b}, { 32, 0x0cb}, { 38, 0x0cc},
    { 44, 0x10c}, { 48, 0x14c}, { 54, 0x154}, { 60, 0x194},
    { 64, 0x1d4}, { 72, 0x1dc}, { 80, 0x1db}, { 88, 0x1e3},
    { 96, 0x1eb}, {104, 0x1ec}, {112, 0x1f4}, {128, 0x1fc}
};

enum { INTERVALS = sizeof stops / sizeof stops[0] - 1, MIX = 32 };

/* Prepare just four columns once. The same pattern repeats across both
   the visible bitmap and the extra 80 columns of the panorama. */
static void prepare_sky(void)
{
    /* A 4x4 Bayer matrix. More pixels use the next colour as the
       blend amount rises. At half strength they form a checkerboard. */
    static const uint8_t threshold[4][4] = {
        { 0, 8, 2,10}, {12, 4,14, 6},
        { 3,11, 1, 9}, {15, 7,13, 5}
    };
    uint8_t i, x;
    uint16_t y;

    for (i = 0; i < INTERVALS; ++i) {
        uint8_t start = stops[i].y, end = stops[i + 1].y;
        for (y = start; y < end; ++y) {
            uint8_t amount = 16u * (y - start) / (end - start);
            for (x = 0; x < SKY_REPEAT; ++x) {
                uint8_t index = y / SKY_BAND_HEIGHT;
                if (threshold[y % 4][x] < amount) index += MIX;
                sky_pattern[x][y] = index;
            }
        }
    }
}
