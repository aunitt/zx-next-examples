/* Common sprite settings for the fox examples. */
enum {
    WALK_POSES = 8, FRONT = WALK_POSES, BLINK, POSES,
    MIRROR_X = 0x08, VISIBLE = 0x80, EXTENDED = 0x40,
    SCALE_2X = (1 << 3) | (1 << 1)  /* Fifth attribute: double both axes. */
};

/* Index 0 is transparent. Dark outline, rust, orange, gold, cream,
   deep teal, mint, pink and dark rust. Each colour is RRRGGGBB. */
static const uint8_t fox_colours[] = {
    0x21, 0xa4, 0xf0, 0xf8, 0xfe, 0x12, 0x7f, 0xf6, 0x85
};

/* Each drawing is a string of 256 palette digits, one per pixel. */
static void load_pattern(uint8_t pattern, const char *pixels)
{
    uint16_t i;
    IO_SPRITE_SLOT = pattern;
    for (i = 0; i < 256; ++i)
        IO_SPRITE_PATTERN = pixels[i] - '0';
}

static void load_fox_palette(void)
{
    uint8_t i;

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 1);
    for (i = 0; i < sizeof fox_colours; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, fox_colours[i]);
    ZXN_WRITE_REG(REG_SPRITE_TRANSPARENCY_INDEX, 0);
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
