#ifdef MULTI_APPLE
#include "meadow.h"
#else
#include "rules.h"
#endif
#include "art.h"

/* The apple and puff are the last four patterns we load. Packing
   the fox moves all the 8-bit artwork down together. */
enum {
#ifdef MULTI_APPLE
    SLASH_PATTERN = DIGIT_0 + APPLE_COUNT + 1,
    S_PATTERN, C_PATTERN, SHADOW_PATTERN,
#elif defined(JUMPING)
    /* In 29 the jump fills the last eight spare blocks. Keep only
       digits 0 and 1 for the score. Use the same layout in 30. */
    S_PATTERN = DIGIT_0 + 2, C_PATTERN, SHADOW_PATTERN,
#else
    H_PATTERN = FOX_LABEL, I_PATTERN, T_PATTERN,
#endif
    A_PATTERN,
    P_LETTER, L_PATTERN, E_PATTERN, APPLE_PATTERN, PUFF_PATTERN,
    ITEM_SLOT = SIGN_SLOT + 1,
#ifdef JUMPING
    SHADOW_SLOT = ITEM_SLOT + APPLE_COUNT,
    SPACE_SLOT, SCORE_SLOT = SPACE_SLOT + 5,
#else
    HIT_SLOT, SCORE_SLOT = HIT_SLOT + 4,
#endif
    FRUIT_PALETTE = 2
};

#ifdef JUMPING
#include "space.h"
#endif

static void load_pickup(void)
{
    static const uint8_t rows[][6] = {
#ifdef JUMPING
        {7,8,6,1,1,14}, {7,8,8,8,8,7}, /* S, C */
#else
        {9,9,15,9,9,9}, {7,2,2,2,2,7}, {7,2,2,2,2,2}, /* HIT */
#endif
        {6,9,9,15,9,9}, {14,9,9,14,8,8}, {8,8,8,8,8,15}, {15,8,14,8,8,15}
    };
    uint8_t i;
#ifdef JUMPING
    load_glyph(S_PATTERN, rows[0], 4, 8);
    load_glyph(C_PATTERN, rows[1], 4, 8);
    for (i = 0; i < 4; ++i) load_glyph(A_PATTERN + i, rows[i + 2], 4, 8);
    load_shadow();
#else
    for (i = 0; i < 7; ++i)
        load_glyph(H_PATTERN + i, rows[i], i < 3 ? 12 : 4, 8);
#endif

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, FRUIT_PALETTE * 16 + 1);
    for (i = 0; i < sizeof fruit_colours; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, fruit_colours[i]);
    load_pattern(APPLE_PATTERN, apple_art);
    for (i = 0; i < PUFF_FRAMES; ++i) load_pattern(PUFF_PATTERN + i, puff_art[i]);
}

#ifdef MULTI_APPLE
static void draw_item(int16_t centre, const Pickup *state, uint8_t index)
{
    uint8_t slot = ITEM_SLOT + index;
    uint8_t palette = FRUIT_PALETTE + (index & 1);
#else
static void draw_item(int16_t centre, const Pickup *state)
{
    enum { slot = ITEM_SLOT, palette = FRUIT_PALETTE };
#endif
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
#ifdef APPLE_TREE
    if (index == TREE_APPLE) top -= APPLE_LIFT;
#elif defined(JUMPING) && !defined(MULTI_APPLE)
    top -= APPLE_LIFT;  /* The puff starts at the raised apple too. */
#endif
    IO_SPRITE_SLOT = slot;
    IO_SPRITE_ATTRIBUTE = (uint8_t)left;
    IO_SPRITE_ATTRIBUTE = top;
    IO_SPRITE_ATTRIBUTE = (palette << 4) | (((uint16_t)left >> 8) & 1);
    IO_SPRITE_ATTRIBUTE = EXTENDED | pattern | (state->collected && !state->puff ? 0 : VISIBLE);
    IO_SPRITE_ATTRIBUTE = scale;
}

#ifdef MOMENTUM
static void show_hit(uint8_t hit);
#endif

#ifndef MULTI_APPLE
static void show_pickup(const World *scene)
{
    static Pickup state;
#ifdef JUMPING
    show_jump(scene);
#else
    /* Read once per frame. Reading clears the flag, and ANY pair of
       sprites in the last picture (even fox and sign) could set it. */
    uint8_t hit = IO_SPRITE_FLAGS & ISF_COLLISION;
#endif
    if (update_pickup(&state, scene->fox, in_key_pressed(IN_KEY_SCANCODE_r) != 0))
        chime_requested = 1;
    draw_item(screen_x(APPLE_X, scene->camera), &state);

#ifdef MOMENTUM
    show_hit(hit);
#elif !defined(JUMPING)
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
#endif
