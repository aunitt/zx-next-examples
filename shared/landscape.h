enum {
    FOX_X = (SCENE_WIDTH - FOX_SIZE) / 2,
    LAYER_2_X_MSB = 0x71, MMU3_BASE = 0x6000,
    STRIP_WIDTH = 80,
    SCREEN_PAGE = 2 * FIRST_BANK,
    STRIP_PAGE = SCREEN_PAGE + SCENE_WIDTH / COLUMNS_PER_PAGE
};

/* Carry the last column's two ridges on through the extra 80 pixels,
   ending each at its height on the left edge of the original sunset. */
static void draw_pass(uint8_t *column, uint8_t x, uint16_t noise)
{
    static const uint8_t distant[] = { 101, 85, 66, 83, 90, 101 };
    static const uint8_t near[] = { 106, 114, 100, 115, 122, 106 };
    uint8_t top = ridge_y(distant, x, STILL_SCENE) + (noise >> 15);

    memset(column + top, MOUNTAINS, FOREST_Y - top);
    top = ridge_y(near, x, STILL_SCENE) + (noise >> 15);
    memset(column + top, FOOTHILLS, FOREST_Y - top);
}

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

/* Store the strip in the pages immediately following the visible bitmap. */
static void draw_strip(uint8_t scene)
{
    uint8_t old_page = ZXN_READ_MMU2();
    uint16_t noise = 917;
    uint8_t x;

    for (x = 0; x < STRIP_WIDTH; ++x) {
        uint8_t offset = x % COLUMNS_PER_PAGE;
        uint8_t *column = (uint8_t *)(MMU2_BASE + offset * SCENE_HEIGHT);
        if (offset == 0) ZXN_WRITE_MMU2(STRIP_PAGE + x / COLUMNS_PER_PAGE);

        noise = noise * 109 + 89;
        draw_bitmap_sky(column, SCENE_WIDTH + x, noise);
        draw_pass(column, x, noise);
        if (scene == BACKDROP_ONLY) {
            finish_backdrop(column);
        } else {
            draw_forest(column, 128 + x, noise);
            draw_path(column, SCENE_WIDTH + x, noise);
            draw_cabin(column, x);
        }
    }
    ZXN_WRITE_MMU2(old_page);
}
