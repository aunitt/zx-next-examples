/* Two native-size poses from Example 11, one sprite on the fence. */
enum {
    WREN_SLOT = LOG_SLOT + 1, WREN_PATTERN = LOG_PATTERN + 1,
    WREN_PALETTE = LOG_PALETTE + 1, POST_TOP = GROUND - 3 * CELL + 1
};

static void load_wren(void)
{
    static const uint8_t colours[] = {0x21, 0x84, 0xd0, 0xf9, 0xfc, 0xff, 0xe9, 0x81};
    ZXN_WRITE_REG(REG_PALETTE_INDEX, WREN_PALETTE * 16 + 1);
    for (uint8_t i = 0; i < sizeof colours; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, colours[i]);
    load_pattern(WREN_PATTERN, props->wren[0]);
    load_pattern(WREN_PATTERN + 1, props->wren[1]);
    load_pattern(WREN_PATTERN + 2, props->nest);
}

static void show_wren(void)
{
    int16_t left = sprite_x(PERCH_X, world.camera) - 8;
    /* The nest raises the bird above Pip's ears. Four writes advance
       the sprite port to the next slot, for the box itself. */
    IO_SPRITE_SLOT = WREN_SLOT;
    IO_SPRITE_ATTRIBUTE = (uint8_t)left;
    IO_SPRITE_ATTRIBUTE = (uint8_t)(POST_TOP - 32);
    IO_SPRITE_ATTRIBUTE = (WREN_PALETTE << 4) | (((uint16_t)left >> 8) & 1);
    IO_SPRITE_ATTRIBUTE = VISIBLE | (WREN_PATTERN + singing);
    IO_SPRITE_ATTRIBUTE = (uint8_t)left;
    IO_SPRITE_ATTRIBUTE = (uint8_t)(POST_TOP - 16);
    IO_SPRITE_ATTRIBUTE = (WREN_PALETTE << 4) | (((uint16_t)left >> 8) & 1);
    IO_SPRITE_ATTRIBUTE = VISIBLE | (WREN_PATTERN + 2);
}
