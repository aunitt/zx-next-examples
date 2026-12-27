/* A single scaled sprite for examples 02 and 03. */
#include "scenery.h"
#include "sprites.h"
#include "fox.h"

enum { FOX_SIZE = 16 * 2, FOX_PATTERNS = POSES };

static void load_fox(void)
{
    uint8_t slot;

    load_fox_palette();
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
