/* The walking examples share a native 32×32 fox and its four sprite slots. */
#include "scenery.h"
#include "sprites.h"
#ifdef BANKED_FOX
#include "banked_fox.h"
#else
#include "grouped_fox_art.h"
#endif

enum {
    TILE = 16, FOX_SIZE = TILE * 2,
    PARTS = 4,
    /* The remaining 8-bit patterns start on a 256-byte boundary. */
#ifdef FOUR_BIT_FOX
    FOX_PATTERNS = PARTS * POSES / 2,
#else
    FOX_PATTERNS = PARTS * POSES,
#endif
    UNIFIED = 0x20, RELATIVE = 0x40, PATTERN_OFFSET = 0x01
};

static uint8_t palette_index(char c)
{
    if (c == '.') return 0;
    if (c <= '9') return c - '0';
    return c - 'A' + 10;
}

#ifdef FOUR_BIT_FOX
#include "packed.h"
#else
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
#endif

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

/* Each linked slot is also its offset in 16×16 images from the anchor. */
static void link_square(uint8_t slot, uint8_t dx, uint8_t dy)
{
    IO_SPRITE_SLOT = slot;
    IO_SPRITE_ATTRIBUTE = dx;
    IO_SPRITE_ATTRIBUTE = dy;
    IO_SPRITE_ATTRIBUTE = 0;
#ifdef FOUR_BIT_FOX
    /* In attribute 4, bit 5 means unified on the anchor but selects
       a half-block on a relative sprite. Offsets 1, 2 and 3 select
       the top right, bottom left and bottom right respectively. */
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | (slot >> 1);
    IO_SPRITE_ATTRIBUTE = RELATIVE | PATTERN_OFFSET | ((slot & 1) ? SECOND_HALF : 0);
#else
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | slot;
    IO_SPRITE_ATTRIBUTE = RELATIVE | PATTERN_OFFSET;
#endif
}

static void show_group(uint16_t x, uint8_t pose, int8_t direction)
{
    /* The Next mirrors the offsets around the anchor. When facing left,
       the anchor becomes the top-right square, but x stays the left edge. */
    uint8_t mirror = direction < 0 ? MIRROR_X : 0;
    uint16_t anchor = mirror ? x + TILE : x;

    IO_SPRITE_SLOT = 0;
    IO_SPRITE_ATTRIBUTE = (uint8_t)anchor;
#ifdef JUMPING
    /* The three relative sprites follow the anchor in both axes. */
    IO_SPRITE_ATTRIBUTE = GROUND - FOX_SIZE - pixels_up(&jump);
#else
    IO_SPRITE_ATTRIBUTE = (uint8_t)(GROUND - FOX_SIZE);
#endif
    IO_SPRITE_ATTRIBUTE = (anchor >> 8) | mirror;
#ifdef FOUR_BIT_FOX
    /* A pose spans two 256-byte blocks. Its first square always
       starts in the first half, and the anchor sets the whole group’s depth. */
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | (pose * (PARTS / 2));
    IO_SPRITE_ATTRIBUTE = UNIFIED | FOUR_BIT;
#else
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | (pose * PARTS);
    IO_SPRITE_ATTRIBUTE = UNIFIED;  /* Both scale fields are zero (1×). */
#endif
}

static void load_group(void)
{
#ifdef BANKED_FOX
    load_banked_artwork();
#else
    load_artwork();
#endif
    link_square(1, TILE, 0);
    link_square(2, 0,    TILE);
    link_square(3, TILE, TILE);
}
