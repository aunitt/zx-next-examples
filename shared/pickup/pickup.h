#include "rules.h"
#include "art.h"

/* Keep the digits. Reuse the old FOX, CAM and SKY label patterns
   for seven letters, the apple and the three stages of the puff. */
enum {
    H_PATTERN = FOX_LABEL, I_PATTERN, T_PATTERN, A_PATTERN,
    P_LETTER, L_PATTERN, E_PATTERN, APPLE_PATTERN, PUFF_PATTERN,
    ITEM_SLOT = SIGN_SLOT + 1, HIT_SLOT, SCORE_SLOT = HIT_SLOT + 4,
    FRUIT_PALETTE = 2
};

static void load_pickup(void)
{
    static const uint8_t rows[][6] = {
        {9,9,15,9,9,9}, {7,2,2,2,2,7}, {7,2,2,2,2,2}, /* HIT */
        {6,9,9,15,9,9}, {14,9,9,14,8,8}, {8,8,8,8,8,15}, {15,8,14,8,8,15}
    };
    uint8_t i;
    for (i = 0; i < 7; ++i)
        load_glyph(H_PATTERN + i, rows[i], i < 3 ? 12 : 4, 8);

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, FRUIT_PALETTE * 16 + 1);
    for (i = 0; i < sizeof fruit_colours; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, fruit_colours[i]);
    load_pattern(APPLE_PATTERN, apple_art);
    for (i = 0; i < PUFF_FRAMES; ++i) load_pattern(PUFF_PATTERN + i, puff_art[i]);
}

static void draw_item(int16_t centre, const Pickup *state)
{
    /* Reuse a single slot. The larger puff rises as it spreads,
       still anchored to the same point on the scrolling path. */
    int16_t left = centre - 8;
    uint8_t top = (uint8_t)(GROUND - 16);
    uint8_t pattern = APPLE_PATTERN;
    uint8_t scale = 0;
    if (state->puff) {
        uint8_t stage = (PUFF_FRAMES * PUFF_HOLD - state->puff) / PUFF_HOLD;
        left -= 8;
        top = GROUND - 32 - 7 * stage;
        pattern = PUFF_PATTERN + stage;
        scale = SCALE_2X;
    }
    IO_SPRITE_SLOT = ITEM_SLOT;
    IO_SPRITE_ATTRIBUTE = (uint8_t)left;
    IO_SPRITE_ATTRIBUTE = top;
    IO_SPRITE_ATTRIBUTE = (FRUIT_PALETTE << 4) | (((uint16_t)left >> 8) & 1);
    IO_SPRITE_ATTRIBUTE = EXTENDED | pattern | (state->collected && !state->puff ? 0 : VISIBLE);
    IO_SPRITE_ATTRIBUTE = scale;
}

#ifdef MOMENTUM
static void show_hit(uint8_t hit);
#endif

static void show_pickup(const World *scene)
{
    static Pickup state;
    /* Read once per frame. Reading clears the flag, and ANY pair of
       sprites in the last picture (even fox and sign) could set it. */
    uint8_t hit = IO_SPRITE_FLAGS & ISF_COLLISION;
    if (update_pickup(&state, scene->fox, in_key_pressed(IN_KEY_SCANCODE_r) != 0))
        chime_requested = 1;
    draw_item(screen_x(APPLE_X, scene->camera), &state);

#ifdef MOMENTUM
    show_hit(hit);
#else
    show_glyph(HIT_SLOT, 30, H_PATTERN);
    show_glyph(HIT_SLOT + 1, 39, I_PATTERN);
    show_glyph(HIT_SLOT + 2, 47, T_PATTERN);
    show_glyph(HIT_SLOT + 3, 62, DIGIT_0 + hit);
#endif
    show_glyph(SCORE_SLOT, 226, A_PATTERN);
    show_glyph(SCORE_SLOT + 1, 236, P_LETTER);
    show_glyph(SCORE_SLOT + 2, 246, P_LETTER);
    show_glyph(SCORE_SLOT + 3, 256, L_PATTERN);
    show_glyph(SCORE_SLOT + 4, 266, E_PATTERN);
    show_glyph(SCORE_SLOT + 5, 282, DIGIT_0 + state.collected);
}
