/* One unified group, with the upper left of Mr Badger's face as
   anchor. The bottom row starts five pixels to its left.

       0 1        0 can blink
       2 3
      4 5 6 7 8   boots, punt and glints
*/
enum {
    FERRY_SLOT = WREN_SLOT + 2, FERRY_BLOCK = WREN_PATTERN + 3,
    FERRY_PALETTE = 7, FERRY_PARTS = 9,
    FERRY_BLOCKS = (FERRY_PARTS + 1) / 2,  /* One extra face, two pictures per block. */
    ANCHOR_SECOND_HALF = 0x40,
    /* At the last camera position the water starts at column 45. */
    MOORING = LAST_CAMERA + 45, CAP_HEIGHT = 36, CAP_INSET = 5
};
extern const uint8_t ferry_pixels[];

static void load_ferry(void)
{
    /* Palette 6 holds the panels. Use 7 for ink, fur, cap, waistcoat
       and wood. Index zero is transparent, as it is for Pip. */
    static const uint8_t colours[] = {
        0x21,0x25,0x49,0x8e,0xb6,0xfa,0xff,
        0x09,0x31,0x7a,0x85,0xc9,0xf1,0xf9,0xad
    };
    uint8_t previous = ZXN_READ_MMU2();
    const uint8_t *pixel = ferry_pixels;
    ZXN_WRITE_MMU2(BANK_PAGE);
    for (uint8_t i = 0; i < FERRY_BLOCKS; ++i) {
        IO_SPRITE_SLOT = FERRY_BLOCK + i;
        for (uint16_t n = 0; n < 256; ++n) IO_SPRITE_PATTERN = *pixel++;
    }
    ZXN_WRITE_MMU2(previous);

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, FERRY_PALETTE * 16 + 1);
    for (uint8_t i = 0; i < sizeof colours; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, colours[i]);

    /* Skip the closed eye. Unlike Pip's animation, the followers use
       absolute pattern numbers so a blink cannot change the boat. */
    for (uint8_t i = 1; i < FERRY_PARTS; ++i) {
        uint8_t picture = i + 1;
        IO_SPRITE_SLOT = FERRY_SLOT + i;
        IO_SPRITE_ATTRIBUTE = i < 4 ? (i & 1) * TILE : (i - 4) * TILE - CAP_INSET;
        IO_SPRITE_ATTRIBUTE = i < 4 ? (i >> 1) * TILE : 2 * TILE;
        IO_SPRITE_ATTRIBUTE = FERRY_PALETTE << 4;
        IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | (FERRY_BLOCK + (picture >> 1));
        IO_SPRITE_ATTRIBUTE = RELATIVE | ((picture & 1) ? SECOND_HALF : 0);
    }
}

static void show_ferry(void)
{
    static uint8_t phase;
    static const int8_t bob[] = {0, 1, 1, 0, 0, -1, -1, 0};
    uint16_t left = MOORING - world.camera;
    uint16_t anchor = left + CAP_INSET;
    /* Test the hull's left edge before narrowing X to nine bits. The
       anchor can still be just outside the picture as the stern enters.
       Clearing its visibility also hides every relative sprite. */
    uint8_t visible = left < VIEW_WIDTH ? VISIBLE : 0;
    /* Start the idle cycle as the boat enters. Each height lasts
       eight frames. Close the eye for the last five of every 128. */
    uint8_t blink = (phase & 127) >= 128 - 5;
    IO_SPRITE_SLOT = FERRY_SLOT;
    IO_SPRITE_ATTRIBUTE = (uint8_t)anchor;
    IO_SPRITE_ATTRIBUTE = GROUND - CAP_HEIGHT + bob[(phase >> 3) & 7];
    IO_SPRITE_ATTRIBUTE = (FERRY_PALETTE << 4) | ((anchor >> 8) & 1);
    IO_SPRITE_ATTRIBUTE = visible | EXTENDED | FERRY_BLOCK;
    /* On an anchor N6 (the second half of the block) is bit 6.
       On the relative sprites above it is bit 5. */
    IO_SPRITE_ATTRIBUTE = FOUR_BIT | UNIFIED | (blink ? ANCHOR_SECOND_HALF : 0);
    phase = visible ? phase + 1 : 0;
}
