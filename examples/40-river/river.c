#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <string.h>
#include <z80.h>
#include "../../shared/line_interrupt.h"
#include "../../shared/sunset/copper.h"
#include "river.h"
#include "waves.h"

enum {
    LAYER2_CONTROL = 0x70, MODE_320_256 = 0x10, X_HIGH = 0x71,
    FIRST_BANK = 16, TOP_BORDER = 32, HBLANK = 40,
    SHOW_BANKS = RTC_ENABLE_TILEMAP | RTC_40x32_MODE | RTC_ELIMINATE_ATTRIBUTE_BYTE
};
extern const uint8_t map_data[], tile_data[], sky_palette[], bank_palette[];

static void palette(uint8_t target, const uint8_t *data, uint8_t count)
{
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, target);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 0);
    for (uint8_t i = 0; i < count; ++i) {
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, *data++);
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, *data++);
    }
}

static void setup_picture(void)
{
    IO_LAYER_2_CONFIG = 0;
    ZXN_WRITE_REG(REG_TILEMAP_CONTROL, 0);
    ZXN_WRITE_REG(REG_COPPER_CONTROL_H, RCCH_COPPER_STOP);
    ZXN_WRITE_REG(REG_ULA_CONTROL, RUC_DISABLE_ULA_OUTPUT);
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, RSLS_LAYER_PRIORITY_SUL);

    /* Bank 5. Reuse the disabled ULA's bitmap for the tile patterns.
       The 40x32 map starts above the system variables. */
    memcpy((void *)0x4000, tile_data, TILE_LIMIT * TILE_BYTES);
    memcpy((void *)0x6000, map_data, MAP_BYTES);
    palette(RPC_SELECT_TILEMAP_PALETTE_0, bank_palette, 16);
    ZXN_WRITE_REG(REG_TILEMAP_BASE_ADDRESS, 0x20);
    ZXN_WRITE_REG(REG_TILE_DEFINITIONS_BASE_ADDRESS, 0);
    ZXN_WRITE_REG(REG_DEFAULT_TILEMAP_ATTRIBUTE, 0);
    ZXN_WRITE_REG(REG_TILEMAP_TRANSPARENCY_INDEX, 0);
    ZXN_WRITE_REG(REG_TILEMAP_OFFSET_X_MSB, 0);
    ZXN_WRITE_REG(REG_TILEMAP_OFFSET_X_LSB, 0);
    ZXN_WRITE_REG(REG_TILEMAP_OFFSET_Y, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_CONTROL, RCWC_RESET_TILEMAP_CLIP_INDEX);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_TILEMAP, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_TILEMAP, (uint8_t)(WIDTH/2 - 1));
    ZXN_WRITE_REG(REG_CLIP_WINDOW_TILEMAP, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_TILEMAP, (uint8_t)(HEIGHT - 1));

    palette(RPC_SELECT_LAYER_2_PALETTE_0, sky_palette, SKY_INKS);
    ZXN_WRITE_REG(REG_LAYER_2_RAM_BANK, FIRST_BANK);
    ZXN_WRITE_REG(LAYER2_CONTROL, MODE_320_256);
    ZXN_WRITE_REG(X_HIGH, 0);
    ZXN_WRITE_REG(REG_LAYER_2_OFFSET_X, 0);
    ZXN_WRITE_REG(REG_LAYER_2_OFFSET_Y, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_CONTROL, RCWC_RESET_LAYER_2_CLIP_INDEX);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, (uint8_t)(WIDTH/2 - 1));
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, (uint8_t)(HEIGHT - 1));
}

/* Match the surround to the sunset and path, as in Example 22.
   Changes from row 120 onwards coincide with the two-row water strips. */
static const struct {
    uint8_t y, colour;
} border[] = {
    {35,0x66}, {41,0x86}, {46,0xa6}, {51,0xaa}, {57,0xca},
    {62,0xea}, {68,0xee}, {76,0xed}, {80,0xce}, {94,0x8a},
    {100,0x65}, {110,0x45}, {134,0x6a}, {154,0x6e},
    {192,0xfa}, {194,0x97}, {198,0x52}, {210,0x49},
    {222,0x45}, {234,0x21}
};
enum { BANDS = sizeof border / sizeof border[0], NIGHT = 0x25 };
static uint16_t slot[STRIPS];

/* Wait just beyond the preceding row's right edge. Raster line zero
   is picture row 32. Save only the byte addresses of the X offsets. */
static void setup_copper(void)
{
    uint8_t band = 0, strip = 0;
    uint16_t address = 0;
    ZXN_WRITE_REG(REG_COPPER_CONTROL_L, 0);
    for (uint16_t y = TOP_BORDER + 1; y < HEIGHT; ++y) {
        uint8_t colour = band < BANDS && border[band].y == y;
        uint8_t ripple = y >= HORIZON && (y - HORIZON) % STRIP == 0;
        if (!colour && !ripple) continue;
        emit(CU_WAIT(y - TOP_BORDER - 1, HBLANK));
        address += 2;
        if (colour) {
            emit(CU_MOVE(REG_FALLBACK_COLOR, border[band].colour));
            ++band;
            address += 2;
        }
        if (ripple) {
            emit(CU_MOVE(REG_LAYER_2_OFFSET_X, BIAS));
            slot[strip++] = address + 1;
            address += 2;
        }
    }
    emit(CU_WAIT(HEIGHT - TOP_BORDER - 1, HBLANK));
    emit(CU_MOVE(REG_LAYER_2_OFFSET_X, 0));
    emit(CU_MOVE(REG_FALLBACK_COLOR, NIGHT));
    emit(CU_STOP);
}

static uint8_t phase, still, broad;

static void update_water(void)
{
    uint8_t offset = BIAS;
    for (uint8_t i = 0; i < STRIPS; ++i) {
        /* Keep the run mode when changing the write address. */
        uint16_t address = slot[i];
        ZXN_NEXTREGA(REG_COPPER_CONTROL_H, RCCH_COPPER_RUN_VBI | (address >> 8));
        /* In broad mode the other strips repeat their group's value. */
        if (!still && (!broad || i % BROAD_GROUP == 0))
            offset = displacement(i, phase);
        ZXN_NEXTREGA(REG_COPPER_CONTROL_L, (uint8_t)address);
        ZXN_NEXTREGA(REG_COPPER_DATA, offset);
    }
}

int main(void)
{
    uint32_t last = 0;
    uint8_t held = 0;
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    setup_picture();
    setup_copper();
    start_frame_clock();
    last = wait_for_frame(last, 1);
    ZXN_WRITE_REG(REG_COPPER_CONTROL_H, RCCH_COPPER_RUN_VBI);
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, NIGHT);
    IO_LAYER_2_CONFIG = IL2C_SHOW_LAYER_2;
    for (;;) {
        /* R and B toggle on a new press. T reveals Layer 2 while held. */
        uint8_t keys = (in_key_pressed(IN_KEY_SCANCODE_r) ? 1 : 0) |
                       (in_key_pressed(IN_KEY_SCANCODE_b) ? 2 : 0);
        if (keys & ~held & 1) still ^= 1;
        if (keys & ~held & 2) broad ^= 1;
        held = keys;
        ZXN_WRITE_REG(REG_TILEMAP_CONTROL, in_key_pressed(IN_KEY_SCANCODE_t) ? 0 : SHOW_BANKS);
        update_water();
        if (!still) ++phase;
        last = wait_for_frame(last, 1);
    }
}
