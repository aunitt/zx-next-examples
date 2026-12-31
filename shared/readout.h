/* Sprite labels stay still as Layer 2 scrolls. Double the
   four-by-six letters and digits. M needs one extra column. */
enum {
    DIGIT_0 = SIGN_PATTERN + 1, FOX_LABEL = DIGIT_0 + 10, CAM_LABEL = FOX_LABEL + 3,
    FOX_SLOT = SIGN_SLOT + 1, CAMERA_SLOT = FOX_SLOT + 6
};

static void load_glyph(uint8_t pattern, const uint8_t *rows, uint8_t colour, uint8_t first_bit)
{
    uint8_t x, y;
    IO_SPRITE_SLOT = pattern;
    for (y = 0; y < 16; ++y) {
        uint8_t bits = 0;
        if (y < 12) bits = rows[y >> 1];
        for (x = 0; x < 8; ++x) {
            uint8_t pixel = (bits & first_bit) ? colour : 0;
            IO_SPRITE_PATTERN = pixel;
            IO_SPRITE_PATTERN = pixel;
            bits <<= 1;
        }
    }
}

static void load_readout(void)
{
    static const uint8_t rows[][6] = {
        /* 29 and 30 need 0 and 1. The meadow counts up to 4. */
        {6,9,9,9,9,6}, {2,6,2,2,2,7},
#if !defined(JUMPING) || defined(MULTI_APPLE)
        {14,1,1,6,8,15}, {14,1,6,1,1,14}, {9,9,9,15,1,1},
#endif
#ifndef JUMPING
        {15,8,14,1,1,14},
        {7,8,14,9,9,6}, {15,1,2,2,4,4}, {6,9,6,9,9,6}, {6,9,9,7,1,14},
        {15,8,14,8,8,8}, {6,9,9,9,9,6}, {9,9,6,6,9,9}, /* FOX */
        {7,8,8,8,8,7}, {6,9,9,15,9,9}, {17,27,21,17,17,17} /* CAM */
#endif
    };
    uint8_t i;
    for (i = 0; i < sizeof rows / sizeof rows[0]; ++i) {
        uint8_t pattern = DIGIT_0 + i;
#ifdef JUMPING
        load_glyph(pattern, rows[i], 10, 8);
#else
        uint8_t colour = pattern < FOX_LABEL ? 10 : pattern < CAM_LABEL ? 4 : 12;
        uint8_t first_bit = pattern == CAM_LABEL + 2 ? 16 : 8;
        load_glyph(pattern, rows[i], colour, first_bit);
#endif
    }
}

static void show_glyph(uint8_t slot, uint16_t x, uint8_t pattern)
{
    IO_SPRITE_SLOT = slot;
    IO_SPRITE_ATTRIBUTE = (uint8_t)x;
    IO_SPRITE_ATTRIBUTE = 227;
    IO_SPRITE_ATTRIBUTE = x >> 8;
    IO_SPRITE_ATTRIBUTE = VISIBLE | pattern;
}

static void show_number(uint8_t slot, uint16_t x, uint8_t label, uint16_t value)
{
    uint8_t glyphs[] = {label, label + 1, label + 2,
                        DIGIT_0 + value / 100, DIGIT_0 + value / 10 % 10, DIGIT_0 + value % 10};
    uint8_t i;
    for (i = 0; i < 6; ++i) {
        show_glyph(slot + i, x, glyphs[i]);
        x += i == 2 ? 16 : 10;
    }
}
