/* Think of each 256-byte block as two 128-byte pictures. Bit zero
   of the picture number selects the second half. The Next calls this
   bit N6, and places it in different positions on the two ports. */
enum {
    LOAD_SECOND_HALF = 0x80,  /* $303B, bit 7 */
    SECOND_HALF = 0x20,       /* relative sprite attribute 4, bit 5 */
    FOUR_BIT = 0x80           /* anchor attribute 4, bit 7 */
};

static void load_square(uint8_t picture, const char image[][33],
                        uint8_t left, uint8_t top)
{
    uint8_t row, col;
    IO_SPRITE_SLOT = (picture >> 1) | ((picture & 1) ? LOAD_SECOND_HALF : 0);
    for (row = top; row < top + TILE; ++row) {
        const char *pixels = &image[row][left];
        for (col = 0; col < TILE; col += 2) {
            /* Left pixel in the high nibble, right pixel in the low.
               Pip already uses indices 0–15, including transparent 0. */
            uint8_t high = palette_index(pixels[col]);
            uint8_t low = palette_index(pixels[col + 1]);
            IO_SPRITE_PATTERN = (high << 4) | low;
        }
    }
}
