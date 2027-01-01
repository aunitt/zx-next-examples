/* Map IDs on the common screen mean the same thing in both sets.
   Switch on a tile boundary so no split pattern is in use. */
enum { PATH_PAGE = LANE_PAGE + 1, BANK_PAGE = LANE_PAGE + 2, ART_BYTES = 192 * TILE_BYTES };
static void select_patterns(uint16_t camera)
{
    static uint8_t current;
    uint8_t page = camera > CLEARING ? BANK_PAGE : PATH_PAGE;
    if (page != current) {
        uint8_t old = ZXN_READ_MMU2();
        ZXN_WRITE_MMU2(page);
        dma_block((uint8_t *)tiles, (uint8_t *)MMU2_BASE, ART_BYTES);
        ZXN_WRITE_MMU2(old);
        current = page;
    }
}

static uint8_t path_limits[PATH_HEIGHT][2];

static void load_path(void)
{
    uint8_t old = ZXN_READ_MMU2();
    const uint8_t *palette = (const uint8_t *)(MMU2_BASE + ART_BYTES);
    ZXN_WRITE_MMU2(BANK_PAGE);
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_LAYER_2_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 40);
    for (uint8_t i = 0; i < 2*30; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, *palette++);
    memcpy(path_limits, palette, sizeof path_limits);
    ZXN_WRITE_MMU2(LANE_PAGE);
    fill_map(map);
    ZXN_WRITE_MMU2(old);
}

/* The old black soil made the labels easy to read. Keep a small
   strip of that colour behind each label as water passes below. */
static void load_panels(void)
{
    /* Pip uses all of group 0, including 15 for apricot highlights.
       The 8-bit panel can address group 6 directly, after the wren. */
    enum { PANEL = 63, FIRST_PANEL_SLOT = 40, PANEL_COLOUR = 6 * 16 + 1 };
    IO_SPRITE_SLOT = PANEL;
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, PANEL_COLOUR);
    ZXN_WRITE_REG(REG_PALETTE_VALUE_16, dusk[GRASS] >> 1);
    ZXN_WRITE_REG(REG_PALETTE_VALUE_16, dusk[GRASS] & 1);
    for (uint16_t i = 0; i < 256; ++i) IO_SPRITE_PATTERN = PANEL_COLOUR;
    for (uint8_t i = 0; i < 5; ++i) {
        uint16_t x = i < 2 ? 22 + 32*i : 200 + 32*(i-2);
        IO_SPRITE_SLOT = FIRST_PANEL_SLOT + i;
        IO_SPRITE_ATTRIBUTE = (uint8_t)x;
        IO_SPRITE_ATTRIBUTE = 225;
        IO_SPRITE_ATTRIBUTE = x >> 8;
        IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | PANEL;
        IO_SPRITE_ATTRIBUTE = 1 << 3;
    }
}
