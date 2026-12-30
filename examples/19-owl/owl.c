#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <stdio.h>
#include <z80.h>

#define DITHERED_SKY
#define DEFER_LAYER_2
#include "../../shared/grouped_fox.h"
#include "../../shared/movement.h"
#include "../../shared/keycaps.h"
#include "../../shared/sign.h"
#include "../../shared/readout.h"
#include "../../shared/sunset/gradient.h"
#include "../../shared/ctc.h"
#include "flight.h"
#include "blitter.h"

/* The camera is still, so bake the gradient into the bitmap once.
   Use a different palette entry for each stop instead of changing
   the ink with the Copper as the display scans down the sky. */
static void sunset(void)
{
    enum { FIRST_COLOUR = 64 };
    uint8_t i, y, col;
    prepare_sky();
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_LAYER_2_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, FIRST_COLOUR);
    for (i = 0; i <= INTERVALS; ++i) {
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, stops[i].rgb >> 1);
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, stops[i].rgb & 1);
    }
    i = 0;
    for (y = 0; y < SKY_HEIGHT; ++y) {
        if (stops[i + 1].y == y) ++i;
        for (col = 0; col < SKY_REPEAT; ++col)
            sky_pattern[col][y] = FIRST_COLOUR + i + (sky_pattern[col][y] >= MIX);
    }
    draw_scenery(STILL_SCENE);
}

static void plumage(void)
{
    /* A dot in owl.txt encodes transparent zero. Colours 1..F use entries 33..47. */
    static const uint16_t colours[] = {
        0x041,0x08a,0x0ca,0x112,0x15a,0x1a2,0x1eb,0x1f4,
        0x1fe,0x1e9,0x199,0x08b,0x0d3,0x11c,0x1ac
    };
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_LAYER_2_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 33);
    for (uint8_t i = 0; i < sizeof colours / sizeof colours[0]; ++i) {
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, colours[i] >> 1);
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, colours[i] & 1);
    }
}

/* Reuse the two three-letter labels and sprite slots from Example 14.
   The 8-bit patterns must all fit below pattern 64. */
enum { SKY_NAME = FOX_LABEL, OWL_NAME = CAM_LABEL };
static void load_labels(void)
{
    static const uint8_t letters[][6] = {
        {7,8,6,1,1,14}, {9,10,12,12,10,9}, {9,9,6,2,2,2}, /* SKY */
        {6,9,9,9,9,6}, {17,17,17,21,21,10}, {8,8,8,8,8,15} /* OWL */
    };
    load_readout();
    for (uint8_t i = 0; i < 6; ++i)
        load_glyph(SKY_NAME + i, letters[i], i < 3 ? 12 : 4, i == 4 ? 16 : 8);
}

uint8_t sky_ticks, owl_ticks;
uint16_t frame;
Flight owl;

static void fly(void)
{
    /* Restore even the gaps between feathers before drawing a new
       pose. A zero width means off screen. Never give it to the DMA. */
    if (owl.width) {
        ctc_start();
        restore_sky(&owl);
        sky_ticks = ctc_stop();
    }
    if (++frame == PERIOD) frame = 0;
    position(&owl, frame);
    if (owl.width) {
        ctc_start();
        draw_owl(&owl);
        owl_ticks = ctc_stop();
    }
}

int main(void)
{
    uint8_t version = ZXN_READ_REG(REG_VERSION);
    if (version < 0x33 || (version == 0x33 && ZXN_READ_REG(REG_SUB_VERSION) < 3)) {
        puts("Example 19 needs core 3.03.03\nfor the zxnDDMA blitter.");
        for (;;) {}
    }

    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    configure_joystick();
    sunset();
    plumage();
    save_sky();
    ctc_init();
    load_group();
    load_keycaps();
    load_labels();

    wait_for_frame();
    IO_LAYER_2_CONFIG = IL2C_SHOW_LAYER_2;
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);
    for (;;) {
        uint8_t held = read_controls();
        update_player(held);
        show_group(x, pose, direction);
        show_keycaps(PARTS, held & LEFT_HELD, held & RIGHT_HELD);
        show_number(FOX_SLOT, 30, SKY_NAME, sky_ticks);
        show_number(CAMERA_SLOT, 224, OWL_NAME, owl_ticks);

        /* Raster line 96 is display row 128. Once the beam has passed
           the sky, we have the whole lower picture to draw the next owl. */
        while (ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_L) != SKY_HEIGHT - 32) {}
        if (!in_key_pressed(IN_KEY_SCANCODE_SPACE)) fly();
        wait_for_frame();
    }
}
