#include <stdint.h>
#define FIXED_SKY
#define DITHERED_SKY
static void prepare_forest(uint16_t tile_x);
#include "../../shared/tilemap/walk.h"
#include "../../shared/sunset/copper.h"
#include "../../shared/sunset/gradient.h"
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

static void forest_moves(uint16_t tile_x, uint8_t control)
{
    move(REG_TILEMAP_OFFSET_X_MSB, tile_x >> 8);
    move(REG_TILEMAP_OFFSET_X_LSB, tile_x);
    move(REG_TILEMAP_CONTROL, control);
}

/* Each gradient stop uses a WAIT and two three-MOVE palette writes.
   The split adds another WAIT and two MOVEs before the scroll values.
   All instructions occupy two bytes. */
enum {
    GRADIENT_WORDS = (INTERVALS - FIRST_CHANGE) * (1 + 2 * 3),
    FOREST_ADDRESS = 2 * (GRADIENT_WORDS + 3)
};

static void setup_copper(void)
{
    uint8_t i;
    ZXN_WRITE_REG(REG_COPPER_CONTROL_H, RCCH_COPPER_STOP);
    ZXN_WRITE_REG(REG_COPPER_CONTROL_L, 0);
    setup_colours();

    for (i = FIRST_CHANGE; i < INTERVALS; ++i) {
        emit(CU_WAIT(stops[i].y - TOP_BORDER - 1, HBLANK));
        paint(SKY_INK, stops[i].rgb);
        paint(MIX_INK, stops[i + 1].rgb);
    }

    /* Change roles in horizontal blank just before row 120. The ridges
       now go behind the tiles. Sprites stay in front in both orders. */
    emit(CU_WAIT(SPLIT - TOP_BORDER - 1, HBLANK));
    move(REG_SPRITE_LAYER_SYSTEM, FLAGS | RSLS_LAYER_PRIORITY_SUL);
    move(REG_TILE_DEFINITIONS_BASE_ADDRESS, (ART_BASE - BANK_5) >> 8);
    forest_moves(0, SHOW_TILES);

    /* Palette 1 is now off screen. Restore its first pair below the
       top border for the next pass. Vertical blank restarts the list. */
    paint(SKY_INK, stops[FIRST_CHANGE - 1].rgb);
    paint(MIX_INK, stops[FIRST_CHANGE].rgb);
    emit(CU_STOP);
}

/* The walk updates just these three instructions before the Copper
   reaches them. The live tilemap still needs X = 0 for the sky. */
static void prepare_forest(uint16_t tile_x)
{
    ZXN_WRITE_REG(REG_COPPER_CONTROL_L, FOREST_ADDRESS);
    forest_moves(tile_x, in_key_pressed(IN_KEY_SCANCODE_t) ? 0 : SHOW_TILES);
}

int main(void)
{
    /* Building the sky takes several frames. FIXED_SKY leaves the
       layers off in the shared setup so we can reveal them together. */
    IO_LAYER_2_CONFIG = 0;
    ZXN_WRITE_REG(REG_TILEMAP_CONTROL, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, 0);
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, 0);
    prepare_sky();
    setup_walk();
    make_sky();
    setup_copper();

    wait_for_frame();
    /* Continue the golden horizon behind the trees while M is held. */
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, stops[INTERVALS].rgb >> 1);
    ZXN_WRITE_REG(REG_COPPER_CONTROL_H, RCCH_COPPER_RUN_VBI);
    for (;;) {
        /* Begin the next picture with the mountains in front of the
           stationary sky. Tile definition addresses count from bank 5. */
        set_tile_scroll(0);
        ZXN_WRITE_REG(REG_TILE_DEFINITIONS_BASE_ADDRESS, 0);
        ZXN_WRITE_REG(REG_TILEMAP_CONTROL, SKY_TILES);
        ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, FLAGS | RSLS_LAYER_PRIORITY_SLU);
        IO_LAYER_2_CONFIG = in_key_pressed(IN_KEY_SCANCODE_m) ? 0 : IL2C_SHOW_LAYER_2;
        walk_frame();
        wait_for_frame();
    }
}
