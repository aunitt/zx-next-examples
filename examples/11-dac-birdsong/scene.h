#include "../../shared/scenery.h"
#include "../../shared/sprites.h"
#include "birds.h"

enum { SIZE = 32, POST_Y = GROUND - SIZE, BIRD_Y = POST_Y - SIZE };
static const uint16_t perch[] = {48, 144, 240};
extern const uint8_t font_8x8_clairsys[];

/* Lettering is part of the fixed Layer 2 picture. Each column occupies
   256 consecutive bytes, as in example 05. Each label starts on an 8-pixel
   boundary so a glyph fits on one page. The font starts at ASCII 32. */
static void label(uint16_t x, uint8_t y, const char *text, uint8_t ink)
{
    uint8_t page = ZXN_READ_MMU2();
    while (*text) {
        const uint8_t *glyph = font_8x8_clairsys + (*text++ - 32) * 8;
        uint8_t mask, row;
        for (mask = 128; mask; mask >>= 1, ++x) {
            uint8_t *dest = (uint8_t *)(MMU2_BASE + (x % COLUMNS_PER_PAGE) * SCENE_HEIGHT + y);
            if (mask == 128) ZXN_WRITE_MMU2(2 * FIRST_BANK + x / COLUMNS_PER_PAGE);
            dest[-2] = dest[-1] = dest[8] = dest[9] = SHADE;
            for (row = 0; row < 8; ++row)
                dest[row] = glyph[row] & mask ? ink : SHADE;
        }
    }
    ZXN_WRITE_MMU2(page);
}

static void sprite(uint8_t slot, uint16_t x, uint8_t y, uint8_t pattern, uint8_t mirror)
{
    IO_SPRITE_SLOT = slot;
    IO_SPRITE_ATTRIBUTE = (uint8_t)x;
    IO_SPRITE_ATTRIBUTE = y;
    IO_SPRITE_ATTRIBUTE = (x >> 8) | mirror;
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | pattern;
    IO_SPRITE_ATTRIBUTE = SCALE_2X;
}

static void hide(uint8_t slot)
{
    IO_SPRITE_SLOT = slot;
    IO_SPRITE_ATTRIBUTE = 0;
    IO_SPRITE_ATTRIBUTE = 0;
    IO_SPRITE_ATTRIBUTE = 0;
    IO_SPRITE_ATTRIBUTE = 0;
}

static void draw_scene(void)
{
    static const uint8_t colours[] = {0x21, 0x84, 0xd0, 0xf9, 0xfc, 0xff, 0x45, 0xa8, 0x59};
    uint8_t i;
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    draw_scenery(STILL_SCENE);
    label(24, 201, "  1 LEFT  ", STAR);
    label(120, 201, " 2 CENTRE ", STAR);
    label(216, 201, " 3 RIGHT  ", STAR);
    label(48, 231, " SPACE Fly ", RIM);
    label(176, 231, " A Auto OFF ", RIM);

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 1);
    for (i = 0; i < sizeof colours; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, colours[i]);
    ZXN_WRITE_REG(REG_SPRITE_TRANSPARENCY_INDEX, 0);
    for (i = 0; i < PATTERNS; ++i) load_pattern(i, art[i]);
    for (i = 0; i < 3; ++i) sprite(i + 3, perch[i], POST_Y, POST, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);
}
