#include <stdint.h>
#define FIXED_SKY
#define DITHERED_SKY
static void prepare_forest(uint16_t tile_x);
#include "../tilemap/walk.h"
#include "copper.h"
#include "gradient.h"
#include "sky_tiles.h"

enum {
    SPLIT = FIRST_ROW * CELL, TOP_BORDER = 32, HBLANK = 40,
    SKY_TILES = SHOW_TILES | RTC_SELECT_PALETTE_1,
    FLAGS = LOW_SLOTS_ON_TOP | RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER,
    TRANSPARENT = 0xe3, FIRST_CHANGE = 3
};

static void setup_colours(void)
{
    /* Only the ridges remain opaque on Layer 2. Index zero marks the
       space above them, including the hidden 80 columns of the loop. */
    ZXN_WRITE_REG(REG_GLOBAL_TRANSPARENCY_COLOR, TRANSPARENT);
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_LAYER_2_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 0);
    ZXN_WRITE_REG(REG_PALETTE_VALUE_8, TRANSPARENT);

    /* Tilemap palette 0 still holds the forest colours. Set up the
       first three pairs in palette 1 before the first Copper change. */
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_TILEMAP_PALETTE_1);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 1);
    for (uint8_t i = 0; i < 2 * FIRST_CHANGE; ++i) {
        uint16_t colour = stops[(i + 1u) / 2u].rgb;
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, colour >> 1);
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, colour & 1);
    }
    ZXN_WRITE_REG(REG_PALETTE_VALUE_16, dusk[SUN] >> 1);
    ZXN_WRITE_REG(REG_PALETTE_VALUE_16, dusk[SUN] & 1);
}

static void move(uint8_t reg, uint8_t value)
{
    emit(CU_MOVE(reg, value));
}

#ifdef SUNSET_BORDER
#include "border.h"
#else
enum { BORDER_WORDS = 0 };
#endif

static void forest_moves(uint16_t tile_x, uint8_t control)
{
    move(REG_TILEMAP_OFFSET_X_MSB, tile_x >> 8);
    move(REG_TILEMAP_OFFSET_X_LSB, tile_x);
    move(REG_TILEMAP_CONTROL, control);
#ifdef SUNSET_BORDER
    forest_border(control);
#endif
}

#ifdef RIVERBANK
/* Palette writes advance the index automatically. SKY_INK and
   MIX_INK are neighbours, so save one MOVE per pair for the path. */
static void paint_pair(uint8_t i)
{
    paint(SKY_INK, stops[i].rgb);
    move(REG_PALETTE_VALUE_16, stops[i + 1].rgb >> 1);
    move(REG_PALETTE_VALUE_16, stops[i + 1].rgb & 1);
}
#endif

/* Each gradient stop uses a WAIT and two palette writes.
   The split adds another WAIT and two MOVEs before the scroll values.
   All instructions occupy two bytes. */
enum {
#ifdef RIVERBANK
    GRADIENT_WORDS = (INTERVALS - FIRST_CHANGE) * (1 + 5),
#else
    GRADIENT_WORDS = (INTERVALS - FIRST_CHANGE) * (1 + 2 * 3),
#endif
    FOREST_ADDRESS = 2 * (GRADIENT_WORDS + BORDER_WORDS + 3)
};

static void setup_copper(void)
{
    uint8_t i;
#ifdef SUNSET_BORDER
    uint8_t band = 0;
#endif
    ZXN_WRITE_REG(REG_COPPER_CONTROL_H, RCCH_COPPER_STOP);
    ZXN_WRITE_REG(REG_COPPER_CONTROL_L, 0);
    setup_colours();

    for (i = FIRST_CHANGE; i < INTERVALS; ++i) {
#ifdef SUNSET_BORDER
        /* Merge border changes and palette changes in beam order. */
        band = border_until(band, stops[i].y);
#endif
        emit(CU_WAIT(stops[i].y - TOP_BORDER - 1, HBLANK));
#ifdef RIVERBANK
        paint_pair(i);
#else
        paint(SKY_INK, stops[i].rgb);
        paint(MIX_INK, stops[i + 1].rgb);
#endif
    }

#ifdef SUNSET_BORDER
    border_until(band, SPLIT);
#endif

    /* Change roles in horizontal blank just before row 120. The ridges
       now go behind the tiles. Sprites stay in front in both orders. */
    emit(CU_WAIT(SPLIT - TOP_BORDER - 1, HBLANK));
    move(REG_SPRITE_LAYER_SYSTEM, FLAGS | RSLS_LAYER_PRIORITY_SUL);
    move(REG_TILE_DEFINITIONS_BASE_ADDRESS, (ART_BASE - BANK_5) >> 8);
    forest_moves(0, SHOW_TILES);

    /* Palette 1 is now off screen. Restore its first pair below the
       top border for the next pass. Vertical blank restarts the list. */
#ifdef RIVERBANK
    paint_pair(FIRST_CHANGE - 1);
#else
    paint(SKY_INK, stops[FIRST_CHANGE - 1].rgb);
    paint(MIX_INK, stops[FIRST_CHANGE].rgb);
#endif
#ifdef SUNSET_BORDER
    finish_border();
#endif
    emit(CU_STOP);
}

/* Patch the forest scroll and visibility before the Copper reaches
   them. Example 22 also updates the background behind the pines.
   Without the DAC writes this fits in the first 256 bytes of Copper RAM. */
static void prepare_forest(uint16_t tile_x)
{
#ifdef BIRDSONG
    patch_forest(FOREST_ADDRESS);
#else
    ZXN_WRITE_REG(REG_COPPER_CONTROL_L, FOREST_ADDRESS);
#endif
    forest_moves(tile_x, in_key_pressed(IN_KEY_SCANCODE_t) ? 0 : SHOW_TILES);
}
