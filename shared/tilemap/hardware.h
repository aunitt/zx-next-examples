/* Bank 5 is normally visible at $4000. Use the upper half above
   the Spectrum system variables. The base registers count 256-byte
   blocks from the start of the bank. */
enum {
    BANK_5 = 0x4000, MAP_BASE = 0x6000, ART_BASE = 0x6800,
    SHOW_TILES = RTC_ENABLE_TILEMAP | RTC_40x32_MODE | RTC_ELIMINATE_ATTRIBUTE_BYTE
};
static MapRow *const map = (MapRow *)MAP_BASE;
static Tile *const tiles = (Tile *)ART_BASE;

static void tile_palette(void)
{
    uint8_t i;
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_TILEMAP_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 1);
    for (i = SUN; i <= RIM; ++i) {
#ifdef RIVERBANK
        /* The fallback border has two blue bits. Use the same
           precision for the three light bands that meet it. */
        if (i == MEADOW || i == PATH || i == HIGHLIGHT) {
            ZXN_WRITE_REG(REG_PALETTE_VALUE_8, dusk[i] >> 1);
            continue;
        }
#endif
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, dusk[i] >> 1);
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, dusk[i] & 1);
    }
    ZXN_WRITE_REG(REG_PALETTE_VALUE_8, 0xf2); /* B, wild rose */
    ZXN_WRITE_REG(REG_PALETTE_VALUE_8, 0x7e); /* C, mint */
#ifdef UNDERGROWTH
    ZXN_WRITE_REG(REG_PALETTE_VALUE_8, 0x29); /* D, deep teal */
    ZXN_WRITE_REG(REG_PALETTE_VALUE_8, 0x36); /* E, young leaves */
    ZXN_WRITE_REG(REG_PALETTE_VALUE_8, 0xe5); /* F, scarlet */
#endif
    ZXN_WRITE_REG(REG_TILEMAP_TRANSPARENCY_INDEX, 0);
}

static void set_tile_scroll(uint16_t tile_x)
{
    ZXN_WRITE_REG(REG_TILEMAP_OFFSET_X_MSB, tile_x >> 8);
    ZXN_WRITE_REG(REG_TILEMAP_OFFSET_X_LSB, (uint8_t)tile_x);
}

#ifdef RIVERBANK
#include "patterns.h"
#elif defined(APPLE_TREE)
#include "plant_tree.h"
#endif

static void setup_tilemap(void)
{
    ZXN_WRITE_REG(REG_ULA_CONTROL, RUC_DISABLE_ULA_OUTPUT);
    ZXN_WRITE_REG(REG_TILEMAP_CONTROL, 0);
    ZXN_WRITE_REG(REG_TILEMAP_BASE_ADDRESS, (MAP_BASE - BANK_5) >> 8);
    ZXN_WRITE_REG(REG_TILE_DEFINITIONS_BASE_ADDRESS, (ART_BASE - BANK_5) >> 8);
    ZXN_WRITE_REG(REG_DEFAULT_TILEMAP_ATTRIBUTE, 0);
    ZXN_WRITE_REG(REG_TILEMAP_OFFSET_Y, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_CONTROL, RCWC_RESET_TILEMAP_CLIP_INDEX);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_TILEMAP, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_TILEMAP, (uint8_t)(VIEW_WIDTH / 2 - 1));
    ZXN_WRITE_REG(REG_CLIP_WINDOW_TILEMAP, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_TILEMAP, (uint8_t)(MAP_ROWS * CELL - 1));
    set_tile_scroll(0);
    tile_palette();

    memset(map, EMPTY, MAP_ROWS * MAP_COLS);
#ifdef RIVERBANK
    load_path();
#else
    load_tiles(tiles);
#ifdef FINITE_LANE
    uint8_t previous = ZXN_READ_MMU2();
    ZXN_WRITE_MMU2(LANE_PAGE);
#ifdef UNDERGROWTH
    /* Copy the plant patterns out of bank 16 before the map replaces them. */
    memcpy(tiles[PLANT_TILE], level, PLANTS * PER_PLANT * TILE_BYTES);
#ifdef APPLE_TREE
    /* The tree follows the plants in bank 16. Leave the split tiles free. */
    memcpy(tiles[TREE_TILE], (uint8_t *)level + PLANTS * PER_PLANT * TILE_BYTES,
           TREE_TILES * TILE_BYTES);
#endif
#endif
    /* Unlike a static C array the page is not cleared by the runtime. */
    memset(level, EMPTY, ROWS * WORLD_COLS);
#endif
    plant_trail();
#ifdef FINITE_LANE
    place_landmarks(tiles);
#endif
#ifdef APPLE_TREE
    plant_tree();
#endif
    build_cabin(tiles);
    fill_map(map);
#ifdef FINITE_LANE
    ZXN_WRITE_MMU2(previous);
#endif
#endif
#ifndef FIXED_SKY
    ZXN_WRITE_REG(REG_TILEMAP_CONTROL, SHOW_TILES);
#endif
}
