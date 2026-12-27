#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <z80.h>

#include "../../shared/scenery.h"
#include "../../shared/sprites.h"
#include "artwork.h"

enum {
    TILE = 16, FOX_SIZE = TILE * 2,
    PARTS = 4, FOX_PATTERNS = PARTS * POSES,
    UNIFIED = 0x20, RELATIVE = 0x40, PATTERN_OFFSET = 0x01
};

#include "../../shared/movement.h"
#include "../../shared/keycaps.h"

static uint8_t palette_index(char c)
{
    if (c == '.') return 0;
    if (c <= '9') return c - '0';
    return c - 'A' + 10;
}

/* Read a 16×16 square from the full drawing. Each sprite pattern needs
   its own 256 consecutive bytes, in rows from top to bottom. */
static void load_square(uint8_t pattern, const char image[][33],
                        uint8_t left, uint8_t top)
{
    uint8_t row, col;
    IO_SPRITE_SLOT = pattern;
    for (row = top; row < top + TILE; ++row) {
        const char *pixels = &image[row][left];
        for (col = 0; col < TILE; ++col)
            IO_SPRITE_PATTERN = palette_index(pixels[col]);
    }
}

static void load_artwork(void)
{
    /* A–F: white, warm shadow, turquoise, ink, burnt orange, apricot. */
    static const uint8_t extra[] = { 0xff, 0xf5, 0x17, 0x00, 0xe8, 0xf4 };
    uint8_t i;

    load_fox_palette();
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 10);
    for (i = 0; i < sizeof extra; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, extra[i]);

    for (i = 0; i < POSES; ++i) {
        uint8_t base = i * PARTS;
        load_square(base,     artwork[i], 0,    0);
        load_square(base + 1, artwork[i], TILE, 0);
        load_square(base + 2, artwork[i], 0,    TILE);
        load_square(base + 3, artwork[i], TILE, TILE);
    }
}

/* Set up slots 1–3 once. Each slot number doubles as its pattern
   offset from slot 0, the top-left anchor. */
static void link_square(uint8_t slot, uint8_t dx, uint8_t dy)
{
    IO_SPRITE_SLOT = slot;
    IO_SPRITE_ATTRIBUTE = dx;
    IO_SPRITE_ATTRIBUTE = dy;
    IO_SPRITE_ATTRIBUTE = 0;
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | slot;
    IO_SPRITE_ATTRIBUTE = RELATIVE | PATTERN_OFFSET;
}

static void show_group(void)
{
    /* The Next mirrors the offsets around the anchor. When facing left,
       the anchor becomes the top-right square, but x stays the left edge. */
    uint8_t mirror = direction < 0 ? MIRROR_X : 0;
    uint16_t anchor = mirror ? x + TILE : x;

    IO_SPRITE_SLOT = 0;
    IO_SPRITE_ATTRIBUTE = (uint8_t)anchor;
    IO_SPRITE_ATTRIBUTE = (uint8_t)(GROUND - FOX_SIZE);
    IO_SPRITE_ATTRIBUTE = (anchor >> 8) | mirror;
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | (pose * PARTS);
    IO_SPRITE_ATTRIBUTE = UNIFIED;  /* Both scale fields are zero (1×). */
}

int main(void)
{
    uint8_t held;

    /* We poll the scanline and read the controls directly, as in 03. */
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);  /* 28 MHz */
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    configure_joystick();
    draw_scenery();
    load_artwork();
    load_keycaps();

    show_group();
    link_square(1, TILE, 0);
    link_square(2, 0,    TILE);
    link_square(3, TILE, TILE);
    show_keycaps(PARTS, 0, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM,
                  RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);

    for (;;) {
        wait_for_frame();
        held = read_controls();
        update_player(held);
        show_group();
        show_keycaps(PARTS, held & LEFT_HELD, held & RIGHT_HELD);
    }
}
