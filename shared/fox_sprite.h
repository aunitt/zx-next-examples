/* Shared by the automatic walk and player-controlled examples. */
#include "scenery.h"
#include "fox.h"

enum {
    FOX_SIZE = 16 * 2,
    WALK_POSES = 8, FRONT = WALK_POSES, BLINK, FOX_PATTERNS,
    MIRROR_X = 0x08, VISIBLE = 0x80, EXTENDED = 0x40,
    SCALE_2X = (1 << 3) | (1 << 1)  /* Fifth attribute: double both axes. */
};

/* Each drawing is a string of 256 palette digits, one per pixel. */
static void load_pattern(uint8_t pattern, const char *pixels)
{
    uint16_t i;
    IO_SPRITE_SLOT = pattern;
    for (i = 0; i < 256; ++i)
        IO_SPRITE_PATTERN = pixels[i] - '0';
}

static void load_fox(void)
{
    uint16_t i;
    uint8_t slot;

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 1);
    for (i = 0; i < sizeof fox_colours; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, fox_colours[i]);
    ZXN_WRITE_REG(REG_SPRITE_TRANSPARENCY_INDEX, 0);

    for (slot = 0; slot < FOX_PATTERNS; ++slot)
        load_pattern(slot, fox[slot]);
}

static void show_fox(uint16_t x, uint8_t pose, int8_t direction)
{
    /* One visible sprite. Change its pattern number and mirror flag in place. */
    IO_SPRITE_SLOT = 0;
    IO_SPRITE_ATTRIBUTE = (uint8_t)x;
    IO_SPRITE_ATTRIBUTE = (uint8_t)(GROUND - FOX_SIZE);
    IO_SPRITE_ATTRIBUTE = (x >> 8) | (direction < 0 && pose < WALK_POSES ? MIRROR_X : 0);
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | pose;
    IO_SPRITE_ATTRIBUTE = SCALE_2X;
}

static void wait_for_frame(void)
{
    /* The 192 picture lines and 32 lower border lines end just before
       line 224. If we're still on 224, wait for it to pass first so
       we can't count the same frame twice. */
    IO_NEXTREG_REG = REG_ACTIVE_VIDEO_LINE_L;
    while (IO_NEXTREG_DAT == 224) {}
    while (IO_NEXTREG_DAT != 224) {}
}
