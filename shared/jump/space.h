/* Leave a small oval on the path so it's clear where Pip will land. */
static void load_shadow(void)
{
    uint16_t i;
    IO_SPRITE_SLOT = SHADOW_PATTERN;
    for (i = 0; i < 256; ++i) {
        uint8_t x = i & 15;
        uint8_t y = i >> 4;
        uint8_t inside = y == 1 || ((y == 0 || y == 2) && x >= 3 && x < 13);
        IO_SPRITE_PATTERN = inside ? 1 : 0;
    }
}

static void show_jump(const World *scene)
{
    uint8_t i;
    static const uint8_t label[] = {S_PATTERN, P_LETTER, A_PATTERN, C_PATTERN, E_PATTERN};
#ifdef FINITE_LANE
    /* Pip can pass x=255 once the camera stops at the right end. */
    uint16_t left = screen_x(scene->fox, scene->camera) - 8;
    IO_SPRITE_SLOT = SHADOW_SLOT;
    IO_SPRITE_ATTRIBUTE = (uint8_t)left;
    IO_SPRITE_ATTRIBUTE = (uint8_t)(GROUND - 1);
    IO_SPRITE_ATTRIBUTE = left >> 8;
#else
    /* On the loop Pip always stays between x=112 and x=208. */
    IO_SPRITE_SLOT = SHADOW_SLOT;
    IO_SPRITE_ATTRIBUTE = (uint8_t)(screen_x(scene->fox, scene->camera) - 8);
    IO_SPRITE_ATTRIBUTE = (uint8_t)(GROUND - 1);
    IO_SPRITE_ATTRIBUTE = 0;
#endif
    IO_SPRITE_ATTRIBUTE = SHADOW_PATTERN | (jump.height ? VISIBLE : 0);

    for (i = 0; i < 5; ++i) {
        IO_SPRITE_SLOT = SPACE_SLOT + i;
        IO_SPRITE_ATTRIBUTE = 30 + i * 10;
        IO_SPRITE_ATTRIBUTE = jump.held ? 229 : 227;
        IO_SPRITE_ATTRIBUTE = jump.held ? 0x10 : 0;
        IO_SPRITE_ATTRIBUTE = VISIBLE | label[i];
    }
}
