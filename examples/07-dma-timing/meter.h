/* The two badges live in the sprite layer, outside the scrolling bitmap.
   Each glyph occupies eight pixels of a 16x16 pattern. A shortcut key
   uses the full width. Patterns follow the two movement keys. */
enum {
    ZERO = P_PATTERN + 1, DASH = ZERO + 10, SPACE,
    LETTER_C, LETTER_P, LETTER_U, LETTER_D, LETTER_M, LETTER_A,
    KEY_M, KEY_D, END_PATTERN,
    BADGE_SLOT = PARTS + 2, BADGE_SIZE = 8,
    BADGE_Y = 225, NORMAL = 0x20, SELECTED = 0x30
};

/* Each row is five bits wide, most significant pixel on the left. */
static const uint8_t glyphs[][7] = {
    {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14},
    {14,17,1,2,4,8,31},     {30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2},     {31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14}, {31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14}, {14,17,17,15,1,1,14},
    {0,0,0,14,0,0,0},       {0},  /* dash and space */
    {15,16,16,16,16,16,15}, {30,17,17,30,16,16,16},  /* C P */
    {17,17,17,17,17,17,14}, {30,17,17,17,17,17,30},  /* U D */
    {17,27,21,21,17,17,17}, {14,17,17,31,17,17,17}   /* M A */
};

static void load_meter(void)
{
    /* Palette offsets 2 and 3 select cool ink or a gold highlight.
       Index zero is transparent, followed by paper, accent and text. */
    static const uint8_t cool[] = {0x25, 0x17, 0xbb};
    static const uint8_t gold[] = {0x25, 0xfc, 0xff};
    uint8_t pattern, i, x, y;

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, NORMAL + 1);
    for (i = 0; i < sizeof cool; ++i) ZXN_WRITE_REG(REG_PALETTE_VALUE_8, cool[i]);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, SELECTED + 1);
    for (i = 0; i < sizeof gold; ++i) ZXN_WRITE_REG(REG_PALETTE_VALUE_8, gold[i]);

    for (pattern = ZERO; pattern < END_PATTERN; ++pattern) {
        uint8_t key = pattern >= KEY_M;
        uint8_t glyph = key ? (pattern == KEY_M ? LETTER_M : LETTER_D) : pattern;
        IO_SPRITE_SLOT = pattern;
        for (y = 0; y < 16; ++y) {
            uint8_t bits = y >= 4 && y < 11 ? glyphs[glyph - ZERO][y - 4] : 0;
            for (x = 0; x < 16; ++x) {
                uint8_t pixel = key ? 2 : 1;
                if (x >= (key ? 5 : 1) && x < (key ? 10 : 6)) {
                    if (bits & 16) pixel = key ? 1 : 3;
                    bits <<= 1;
                }
                if (!key && x >= 8) pixel = 0;
                if (key && (x == 0 || x == 15) && (y == 0 || y == 14)) pixel = 0;
                if (y == 15) pixel = 0;
                IO_SPRITE_PATTERN = pixel;
            }
        }
    }
}

static void show_badge(uint8_t slot, uint16_t x, uint8_t dma, uint8_t ticks)
{
    uint8_t label = dma ? LETTER_D : LETTER_C;
    uint8_t tiles[BADGE_SIZE] = {
        dma ? KEY_D : KEY_M, label, label + 1, label + 2, SPACE,
        ticks >= 100 ? ZERO + ticks / 100 : SPACE,
        ticks ? ZERO + ticks / 10 % 10 : DASH,
        ticks ? ZERO + ticks % 10 : DASH
    };
    uint8_t i;
    for (i = 0; i < BADGE_SIZE; ++i) {
        IO_SPRITE_SLOT = slot + i;
        IO_SPRITE_ATTRIBUTE = (uint8_t)x;
        IO_SPRITE_ATTRIBUTE = BADGE_Y;
        IO_SPRITE_ATTRIBUTE = (dma == use_dma ? SELECTED : NORMAL) | (x >> 8);
        IO_SPRITE_ATTRIBUTE = VISIBLE | tiles[i];
        x += i == 0 ? 20 : 8;
    }
}

static void show_meter(void)
{
    /* The CTC reading often stays unchanged for the whole walk. */
    static uint8_t previous_mode = 0xff, cpu, dma;
    if (use_dma == previous_mode && memcpy_ticks == cpu && dma_ticks == dma) return;
    previous_mode = use_dma;
    cpu = memcpy_ticks;
    dma = dma_ticks;
    show_badge(BADGE_SLOT, 36, 0, cpu);
    show_badge(BADGE_SLOT + BADGE_SIZE, 208, 1, dma);
}
