/* One 16x16 sprite. The cut end faces Pip on the way into the wood.
   Reuse the apple loader's digit format with a separate palette. */
enum {
    LOG_SLOT = SCORE_SLOT + 9, LOG_PATTERN = PUFF_PATTERN + PUFF_FRAMES,
    LOG_PALETTE = FRUIT_PALETTE + 2
};

static const char log_art[] =
    "0000000000110010"
    "0000000881761121"
    "0000000099312310"
    "0000000019323100"
    "0000011193234100"
    "0001122299343210"
    "0011233229132410"
    "0176676613432441"
    "1776656661323441"
    "1766565666144341"
    "1665666566123441"
    "1665665566134410"
    "0166555614444100"
    "0015665514411000"
    "0001111111100000"
    "0001111111111000";

static void load_log(void)
{
    /* Outline, bark, growth rings, heartwood, light, leaf and moss. */
    static const uint8_t colours[] = {
        0x21, 0xad, 0x65, 0x45, 0xa9, 0xf5, 0xfd, 0x7e, 0x36
    };
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, LOG_PALETTE * 16 + 1);
    for (uint8_t i = 0; i < sizeof colours; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, colours[i]);
    load_pattern(LOG_PATTERN, log_art);
}

static void show_log(uint16_t camera)
{
    int16_t left = sprite_x(LOG_X, camera) - TILE / 2;
    IO_SPRITE_SLOT = LOG_SLOT;
    IO_SPRITE_ATTRIBUTE = (uint8_t)left;
    IO_SPRITE_ATTRIBUTE = (uint8_t)(GROUND - TILE + 1);
    IO_SPRITE_ATTRIBUTE = (LOG_PALETTE << 4) | (((uint16_t)left >> 8) & 1);
    IO_SPRITE_ATTRIBUTE = VISIBLE | LOG_PATTERN;
}
