/* Draw the sunset once. Each column is contiguous in 320×256 Layer 2. */
#include <string.h>

enum { SCENE_WIDTH = 320, SCENE_HEIGHT = 256, FOREST_Y = 149, GROUND = 192 };

enum { SKY_BAND_HEIGHT = 16 };

enum { STILL_SCENE, LOOPING_SCENE, BACKDROP_ONLY };

/* Palette indices. The first eight colours form the sky, from top to bottom. */
enum {
    SKY_BANDS = 8, SUN = 9, MOUNTAINS, FOOTHILLS, PINES, MEADOW,
    GRASS, SHADE, PATH, HIGHLIGHT, RIM, STAR
};

static const uint16_t dusk[] = {
    0x04a, 0x08b, 0x0cb, 0x10c, 0x154, 0x19c, 0x1a4, 0x1ec, /* sky */
    0x1fc, 0x1fe,                    /* spare, sun */
    0x114, 0x0cb, 0x08b, 0x0dc,     /* mountains to meadow */
    0x049, 0x04a, 0x0a4, 0x12c, 0x1ed, 0x1fe  /* grass to star */
};

static void load_dusk_palette(void)
{
    uint8_t i;

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_LAYER_2_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 0);
    for (i = 0; i < sizeof dusk / sizeof dusk[0]; ++i) {
        /* Send RRRGGGBBB in two writes, high eight bits first. */
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, dusk[i] >> 1);
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, dusk[i] & 1);
    }
}

/* Examples 17 and 18 use four repeating columns. Keep the storage and
   pattern lookup out of the earlier examples. */
#ifdef DITHERED_SKY
enum { SKY_HEIGHT = SKY_BANDS * SKY_BAND_HEIGHT, SKY_REPEAT = 4 };
static uint8_t sky_pattern[SKY_REPEAT][SKY_HEIGHT];
#endif

static void draw_sky(uint8_t *column, uint16_t x, uint16_t noise)
{
    enum {
        STAR_LIMIT = 76,
        SUN_X = 80, SUN_Y = 79, RADIUS = 26, STRIPE_GAP = 6
    };
    /* Vertical half-height of the disc at each distance from its centre. */
    static const uint8_t half_height[] = {
        26, 26, 26, 26, 26, 26, 25, 25, 25, 24, 24, 24, 23, 22,
        22, 21, 20, 19, 18, 17, 16, 15, 13, 11, 9, 6, 3
    };
    uint16_t distance = x < SUN_X ? SUN_X - x : x - SUN_X;
    uint16_t y;
#ifdef DITHERED_SKY
    uint8_t radius_y;
    const uint8_t *sky = sky_pattern[x % SKY_REPEAT];
    memcpy(column, sky, SKY_HEIGHT);
#else
    uint8_t band, radius_y;
    for (band = 0; band < SKY_BANDS; ++band)
        memset(column + band * SKY_BAND_HEIGHT, band, SKY_BAND_HEIGHT);
#endif
    if (noise % 8 == 0) column[(noise >> 8) % STAR_LIMIT] = STAR;

    if (distance > RADIUS) return;
    radius_y = half_height[distance];
    memset(column + SUN_Y - radius_y, SUN, 2 * radius_y);

    /* Synthwave stripes. Restore the sky colour every sixth row across
       the lower half of the sun, starting four pixels below its centre. */
    for (y = SUN_Y + 4; y < SUN_Y + radius_y; y += STRIPE_GAP) {
#ifdef DITHERED_SKY
        column[y] = sky[y];
#else
        column[y] = y / SKY_BAND_HEIGHT;
#endif
    }
}

/* Example 18 puts draw_sky() on the tilemap. Leave the bitmap
   transparent above the mountains, including the off-screen strip. */
#ifdef FIXED_SKY
#define draw_bitmap_sky(column, x, noise) memset(column, 0, FOREST_Y)
#else
#define draw_bitmap_sky draw_sky
#endif

/* Each ridge gives the Y coordinate every 16 pixels. Interpolate between
   neighbouring points, including the last point just off the right edge. */
static uint8_t ridge_y(const uint8_t *ridge, uint16_t x, uint8_t scene)
{
    enum { SPACING = 16 };
    uint8_t i = x / SPACING, offset = x % SPACING;
    uint8_t next = i + 1;
    uint16_t sum;

    /* Join the final slope to the first peak where the bitmap wraps. */
    if (scene != STILL_SCENE && next == SCENE_WIDTH / SPACING) next = 0;
    sum = ridge[i] * (SPACING - offset) + ridge[next] * offset;
    return sum / SPACING;
}

static void draw_mountains(uint8_t *column, uint16_t x, uint16_t noise, uint8_t scene)
{
    static const uint8_t distant[] = {
        101, 87, 99, 104, 96, 115, 108, 99, 80, 94, 103,
        106, 112, 93, 85, 101, 94, 73, 87, 95, 89
    };
    static const uint8_t foothills[] = {
        106, 113, 123, 115, 124, 131, 127, 133, 121, 118, 105,
        113, 102, 112, 124, 128, 120, 114, 102, 101, 108
    };
    uint8_t roughness = noise >> 15;  /* Add up to one pixel to each ridge. */
    uint8_t top = ridge_y(distant, x, scene) + roughness;
    memset(column + top, MOUNTAINS, FOREST_Y - top);
    top = ridge_y(foothills, x, scene) + roughness;
    memset(column + top, FOOTHILLS, FOREST_Y - top);
}

static void draw_forest(uint8_t *column, uint16_t x, uint16_t noise)
{
    enum { TREE_WIDTH = 16, MEADOW_Y = 161 };
    /* One treetop per 16-pixel strip. Taller trees frame the path. */
    static const uint8_t treetops[] = {
        102, 115, 107, 138, 130, 122, 135, 127, 140, 132,
        124, 137, 129, 121, 134, 126, 139, 113, 105, 118
    };
    uint8_t top = treetops[x / TREE_WIDTH];
    uint8_t offset = x % TREE_WIDTH;
    uint8_t distance = offset < TREE_WIDTH / 2 ? TREE_WIDTH / 2 - offset
                                                : offset - TREE_WIDTH / 2;
    uint8_t tier, meadow = MEADOW_Y + (x / 8) % 4 + (noise >> 14);

    memset(column + FOREST_Y, PINES, meadow - FOREST_Y);
    /* Three triangular tiers, each wider than the one above. */
    for (tier = 0; tier < 3; ++tier) {
        uint8_t half_width = 4 + tier * 2;
        uint8_t y = top + tier * 8 + distance * 2;
        if (distance < half_width)
            memset(column + y, PINES, (half_width - distance) * 2);
    }
    if (distance < 2) memset(column + top, PINES, FOREST_Y - top);
    memset(column + meadow, MEADOW, GROUND - meadow);
}

static void draw_path(uint8_t *column, uint16_t x, uint16_t noise)
{
    /* The path starts at the fox's feet. Offsets below are relative to it. */
    enum { LIP = 2, SURFACE = 6, SHADOW = 18, GRASS_LINE = 31 };
    uint8_t *path = column + GROUND;
    uint8_t texture = noise >> 13;  /* 0 to 7 */
    uint8_t grass = GRASS_LINE + texture;

    memset(path, RIM, LIP);
    memset(path + LIP, HIGHLIGHT, SURFACE - LIP);
    memset(path + SURFACE, PATH, SHADOW - SURFACE);
    memset(path + SHADOW, SHADE, grass - SHADOW);
    memset(path + grass, GRASS, SCENE_HEIGHT - GROUND - grass);

    /* Two blades of grass every 24 pixels and occasional sunlit flecks. */
    if (x % 24 == 5 || x % 24 == 7) {
        column[GROUND - 2] = HIGHLIGHT;
        column[GROUND - 1] = PATH;
    }
    if (noise % 4 == 0) path[SURFACE + 2 + texture] = HIGHLIGHT;
}

/* With a separate tilemap the foothills continue behind the trees.
   Keep a dark band underneath the counters when the tiles are hidden. */
static void finish_backdrop(uint8_t *column)
{
    memset(column + FOREST_Y, FOOTHILLS, GROUND - FOREST_Y);
    memset(column + GROUND, SHADE, SCENE_HEIGHT - GROUND);
}

/* Layer 2 starts at bank 9. Each 8 KiB page contains 32 whole columns.
   Example 06 also uses this layout for its off-screen strip. */
enum {
    LAYER2_CONTROL = 0x70, MODE_320_256 = 0x10, FIRST_BANK = 9,
    MMU2_BASE = 0x4000, COLUMNS_PER_PAGE = 8192 / SCENE_HEIGHT
};

static void draw_scenery(uint8_t scene)
{
    uint8_t old_page = ZXN_READ_MMU2();
    uint16_t x, noise = 341;

    load_dusk_palette();
    ZXN_WRITE_REG(REG_LAYER_2_RAM_BANK, FIRST_BANK);
    ZXN_WRITE_REG(LAYER2_CONTROL, MODE_320_256);

    /* Each 16 KiB bank spans two 8 KiB pages. Map 32 columns at a time. */
    for (x = 0; x < SCENE_WIDTH; ++x) {
        uint8_t offset = x % COLUMNS_PER_PAGE;
        uint8_t *column = (uint8_t *)(MMU2_BASE + offset * SCENE_HEIGHT);
        if (offset == 0) ZXN_WRITE_MMU2(2 * FIRST_BANK + x / COLUMNS_PER_PAGE);

        /* A fixed seed and a 16-bit recurrence keep the texture repeatable. */
        noise = noise * 109 + 89;
        draw_bitmap_sky(column, x, noise);
        draw_mountains(column, x, noise, scene);
        if (scene == BACKDROP_ONLY) {
            finish_backdrop(column);
        } else {
            draw_forest(column, x, noise);
            draw_path(column, x, noise);
        }
    }
    ZXN_WRITE_MMU2(old_page);

    /* Show the full bitmap. Horizontal clip coordinates count pixel pairs. */
    ZXN_WRITE_REG(REG_CLIP_WINDOW_CONTROL, RCWC_RESET_LAYER_2_CLIP_INDEX);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, (uint8_t)(SCENE_WIDTH / 2 - 1));
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, (uint8_t)(SCENE_HEIGHT - 1));
#if !defined(FIXED_SKY) && !defined(DEFER_LAYER_2)
    IO_LAYER_2_CONFIG = IL2C_SHOW_LAYER_2;
#endif
}
