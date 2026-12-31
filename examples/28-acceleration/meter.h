/* The pickup display only needs digits 0 and 1. Reuse the remaining
   eight digit patterns for the mode label and the velocity scale. */
enum {
    V_LETTER = DIGIT_0 + 2, R_LETTER, M_LETTER, S_LETTER, N_LETTER,
    DIM_BAR, LIT_BAR, ZERO_MARK,
    MODE_SLOT = SCORE_SLOT + 6, METER_SLOT = MODE_SLOT + 5
};

static void load_meter(void)
{
    static const uint8_t rows[][6] = {
        {9,9,9,9,6,6}, {14,9,9,14,10,9}, {17,27,21,17,17,17},
        {7,8,6,1,1,14}, {9,13,13,11,11,9}
    };
    static const uint8_t bar[] = {0,1,1,1,1,0};
    static const uint8_t mark[] = {1,1,1,1,1,1};
    uint8_t i;
    for (i = 0; i < 5; ++i)
        load_glyph(V_LETTER + i, rows[i], i ? 4 : 10, i == 2 ? 16 : 8);
    load_glyph(DIM_BAR, bar, 6, 1);
    load_glyph(LIT_BAR, bar, 7, 1);
    load_glyph(ZERO_MARK, mark, 10, 1);
}

/* A second row above the original y=227 readout. */
static void upper(uint8_t slot, uint16_t x, uint8_t pattern)
{
    IO_SPRITE_SLOT = slot;
    IO_SPRITE_ATTRIBUTE = (uint8_t)x;
    IO_SPRITE_ATTRIBUTE = 212;
    IO_SPRITE_ATTRIBUTE = x >> 8;
    IO_SPRITE_ATTRIBUTE = VISIBLE | pattern;
}

static void show_hit(uint8_t hit)
{
    upper(HIT_SLOT, 226, H_PATTERN);
    upper(HIT_SLOT + 1, 235, I_PATTERN);
    upper(HIT_SLOT + 2, 243, T_PATTERN);
    upper(HIT_SLOT + 3, 282, DIGIT_0 + hit);
}

static void show_meter(void)
{
    /* Start outside both ranges to draw the initial state. */
    static uint8_t previous_mode = 2;
    static int8_t previous_speed = FULL_SPEED + 1;
    int8_t i;
    if (motion.snap != previous_mode) {
        previous_mode = motion.snap;
        upper(MODE_SLOT, 30, V_LETTER);
        upper(MODE_SLOT + 1, 48, motion.snap ? S_LETTER : R_LETTER);
        upper(MODE_SLOT + 2, 58, motion.snap ? N_LETTER : A_PATTERN);
        upper(MODE_SLOT + 3, 68, motion.snap ? A_PATTERN : M_LETTER);
        upper(MODE_SLOT + 4, 80, P_LETTER);
    }

    /* Each lit segment represents up to 1/8 pixel per frame. */
    if (motion.velocity == previous_speed) return;
    previous_speed = motion.velocity;
    show_glyph(METER_SLOT, 58, ZERO_MARK);
    for (i = 0; i < 8; ++i) {
        int8_t threshold = i * (FULL_SPEED / 8);
        show_glyph(METER_SLOT + 1 + i, 54 - i * 4,
                   motion.velocity < -threshold ? LIT_BAR : DIM_BAR);
        show_glyph(METER_SLOT + 9 + i, 62 + i * 4,
                   motion.velocity > threshold ? LIT_BAR : DIM_BAR);
    }
}
