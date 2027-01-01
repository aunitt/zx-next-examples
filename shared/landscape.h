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

#include "cabin.h"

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
