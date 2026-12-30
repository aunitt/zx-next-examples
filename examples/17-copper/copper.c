#define DITHERED_SKY
#include "../../shared/tilemap/walk.h"
#include <arch/zxn/copper.h>
#include "gradient.h"

/* z88dk's CU_* macros pack the first byte in the low half of the word.
   Each write to NextReg $60 advances the Copper RAM address by one. */
static void emit(uint16_t instruction)
{
    ZXN_WRITE_REG(REG_COPPER_DATA, (uint8_t)instruction);
    ZXN_WRITE_REG(REG_COPPER_DATA, instruction >> 8);
}

/* These MOVEs select one Layer 2 palette entry and send its nine bits
   as RRRGGGBB then B, just like load_dusk_palette() on the CPU. */
static void paint(uint8_t index, uint16_t rgb)
{
    emit(CU_MOVE(REG_PALETTE_INDEX, index));
    emit(CU_MOVE(REG_PALETTE_VALUE_16, rgb >> 1));
    emit(CU_MOVE(REG_PALETTE_VALUE_16, rgb & 1));
}

/* A sky pixel uses either its band number or that number plus 32.
   With no offset both entries show the current colour. Adding 32
   selects the current and next colours instead. Adding 96 selects
   two untouched copies of the original palette. */
enum { STEPPED = 0, SMOOTH = MIX, ORIGINAL = 3 * MIX };

/* The first three stops coincide with the first three bands. Set
   these up on the CPU so the upper border works at 50 and 60 Hz.
   Below that, the Copper updates each band before it is visible. */
enum { TOP_BORDER = 32, FIRST_BAND = TOP_BORDER / SKY_BAND_HEIGHT };

static void load_palettes(void)
{
    uint8_t base, i;
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_LAYER_2_PALETTE_0);
    for (base = 0; base <= ORIGINAL + MIX; base += MIX) {
        ZXN_WRITE_REG(REG_PALETTE_INDEX, base);
        for (i = 0; i < sizeof dusk / sizeof dusk[0]; ++i) {
            uint16_t colour = dusk[i];
            if (i <= FIRST_BAND) {
                if (base <= SMOOTH) colour = stops[i].rgb;
                if (base == SMOOTH + MIX) colour = stops[i + 1].rgb;
            }
            ZXN_WRITE_REG(REG_PALETTE_VALUE_16, colour >> 1);
            ZXN_WRITE_REG(REG_PALETTE_VALUE_16, colour & 1);
        }
    }
}

static void paint_stop(uint8_t i)
{
    uint16_t y = stops[i].y;
    uint8_t band = y / SKY_BAND_HEIGHT;
    paint(STEPPED + band, stops[i].rgb);
    paint(SMOOTH + band, stops[i].rgb);
    paint(SMOOTH + MIX + band, stops[i + 1].rgb);
}

static void load_sunset(void)
{
    enum { HBLANK = 40 };
    uint8_t i;
    /* Stop the Copper and reset the upload address to zero. */
    ZXN_WRITE_REG(REG_COPPER_CONTROL_H, RCCH_COPPER_STOP);
    ZXN_WRITE_REG(REG_COPPER_CONTROL_L, 0);
    load_palettes();

    /* Raster line 0 is display row 32. Write in the previous line's
       horizontal blank (position 40 in units of eight pixels) so even
       the leftmost pixel of the next row gets the new colour. */
    for (i = FIRST_BAND + 1; i < INTERVALS; ++i) {
        uint16_t y = stops[i].y;
        emit(CU_WAIT(y - TOP_BORDER - 1, HBLANK));
        paint_stop(i);
    }

    /* The top three colours are ready before the first WAIT. Restore
       band 2 after the sky for the start of the next frame. */
    emit(CU_WAIT(SKY_HEIGHT - TOP_BORDER, HBLANK));
    paint_stop(FIRST_BAND);
    /* Wait for an impossible line until vertical blank restarts the list. */
    emit(CU_STOP);
    ZXN_WRITE_REG(REG_COPPER_CONTROL_H, RCCH_COPPER_RUN_VBI);
}

int main(void)
{
    prepare_sky();
    setup_walk();
    load_sunset();
    for (;;) {
        uint8_t offset;
        wait_for_frame();
        offset = in_key_pressed(IN_KEY_SCANCODE_c) ? ORIGINAL :
                 in_key_pressed(IN_KEY_SCANCODE_d) ? STEPPED : SMOOTH;
        /* NextReg $70 counts the offset in groups of 16 colours. */
        ZXN_WRITE_REG(LAYER2_CONTROL, MODE_320_256 | (offset >> 4));
        walk_frame();
    }
}
