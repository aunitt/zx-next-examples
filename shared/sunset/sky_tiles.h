/* One map, two sets of 8x8 patterns in bank 5. The ULA is off, so its
   6 KiB bitmap at $4000 can hold 192 sky tiles. The forest uses $6800. */
enum {
    SKY_TILE_LIMIT = 6144 / TILE_BYTES,
    SKY_INK = 5, MIX_INK = 6, LIGHT = 7
};

/* Translate the two dither colours per band from Example 17 into
   tile nibbles. Pairs 1/2 and 3/4 cover the top border. Below it
   the Copper reuses 5/6. The stars and sun share the same cream. */
static uint8_t sky_ink(uint8_t pixel)
{
    uint8_t band = pixel % MIX;
    if (pixel == SUN || pixel == STAR) return LIGHT;
    if (band > 2) band = 2;
    return 1 + 2 * band + (pixel >= MIX);
}

static void make_sky(void)
{
    static uint8_t columns[CELL][SKY_HEIGHT];
    Tile *art = (Tile *)BANK_5;
    uint16_t noise = 341;  /* Same star positions as draw_scenery(). */
    uint8_t tx, ty, x, y, next = FIRST_ROW;

    /* Build eight columns at a time, before any mountains cover them. */
    for (tx = 0; tx < MAP_COLS; ++tx) {
        for (x = 0; x < CELL; ++x) {
            noise = noise * 109 + 89;
            draw_sky(columns[x], tx * CELL + x, noise);
        }
        for (ty = 0; ty < FIRST_ROW; ++ty) {
            Tile cell;
            uint8_t n = 0, lit = 0, id = ty;
            for (y = ty * CELL; y < (ty + 1) * CELL; ++y) {
                for (x = 0; x < CELL; x += 2) {
                    uint8_t a = sky_ink(columns[x][y]);
                    uint8_t b = sky_ink(columns[x + 1][y]);
                    cell[n++] = (a << 4) | b;
                    if (a == LIGHT || b == LIGHT) lit = 1;
                }
            }

            /* Plain sky repeats every four pixels, so it needs just
               one tile per row. Only the sun and stars need extras.
               Keep changes to the art within the ULA bitmap. */
            if (lit) {
                if (next == SKY_TILE_LIMIT) continue;
                id = next++;
            }
            memcpy(art[id], cell, TILE_BYTES);
            map[ty][tx] = id;
        }
    }
}
