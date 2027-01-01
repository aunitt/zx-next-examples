/* A little cabin makes the new section easy to recognise. It is painted
   into the same bitmap as the trees. The windows borrow the sun colour. */
static void draw_cabin(uint8_t *column, uint8_t x)
{
    enum { CENTRE = 40, EAVES = 148, BASE = 172 };
    uint8_t d = x < CENTRE ? CENTRE - x : x - CENTRE;
    uint8_t roof = EAVES - 19 + (d * 3u) / 4u;
    uint8_t y;

    if (d > 24) return;
    if (x >= 50 && x <= 54) {
        memset(column + 128, SHADE, 15);
        column[128] = RIM;
    }
    memset(column + roof, PINES, EAVES + 3 - roof);
    column[roof] = RIM;
    column[roof + 1] = HIGHLIGHT;

    if (d > 20) return;
    for (y = EAVES; y < BASE; ++y)
        column[y] = (y % 4 == 0 || d == 20) ? PINES : MOUNTAINS;
    memset(column + BASE, SHADE, 2);
    if (d <= 4) {
        memset(column + BASE - 16, PINES, 16);
        if (x == CENTRE + 2) column[BASE - 7] = SUN;
    }
    if (d >= 8 && d <= 16) {
        memset(column + 154, SHADE, 11);
        if (d != 8 && d != 12 && d != 16) {
            memset(column + 155, SUN, 3);
            memset(column + 159, SUN, 4);
        }
        column[165] = RIM;
    }
    if (d <= 3 && d != 0) memset(column + 141, SUN, 4);

    /* A short path widens from the doorstep to the trail. */
    for (y = (uint8_t)(BASE + 2); y < GROUND; ++y) {
        uint8_t width = 3 + (y - BASE) / 4u;
        if (d < width) column[y] = FOOTHILLS;
        if (d == width) column[y] = PINES;
    }
}
