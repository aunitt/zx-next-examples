/* Layer 2 moves half as fast as the camera. Once its left edge is
   inside the solid wood, the stationary sky is completely hidden.
   Save those 15 rows in the gap between the map and the path art. */
enum {
    WOOD_CAMERA = 2 * TREES_START,
    SKY_BYTES = FIRST_ROW * MAP_COLS,
    CANOPY_PAGE = 14,  /* First 8 KiB of bank 7. */
    CANOPY_ART = 0x80 | (CROWN_OFFSET >> 8),
    FIRST_LEAF = FIRST_ROW - CROWN_ROWS
};
#define SAVED_SKY ((uint8_t *)(MAP_BASE + MAP_ROWS * MAP_COLS))
static uint8_t in_wood;

/* The beam has passed the upper rows. Prepare them for the NEXT
   frame, while the Copper is displaying the lower rows from bank 5.
   Both halves must use the same horizontal offset, even mid-tile. */
static void prepare_canopy(uint16_t camera, uint8_t trip, int8_t step)
{
    if (camera < WOOD_CAMERA) {
        if (in_wood) memcpy(map, SAVED_SKY, SKY_BYTES);
        in_wood = 0;
        return;
    }
    if (!step && trip != ARRIVING) return;

    uint8_t old2 = ZXN_READ_MMU2();
    ZXN_WRITE_MMU2(CANOPY_PAGE);
    if (!in_wood) memset(map, 0, FIRST_LEAF * MAP_COLS);
    if (trip == ARRIVING || !in_wood) {
        /* Shortcuts reset the scroll to zero. On foot the first
           screen here is empty, so its scroll offset is immaterial. */
        for (uint8_t y = 0; y < CROWN_ROWS; ++y)
            memcpy(map[FIRST_LEAF + y], &level[y][camera / CELL], MAP_COLS);
    } else {
        Tile *art = (Tile *)(MMU2_BASE + CROWN_OFFSET);
        update_rows(map + FIRST_LEAF, art, camera, view.tile_x, step,
                    CROWN_ROWS, CROWN_EDGE);
    }
    ZXN_WRITE_MMU2(old2);
    in_wood = 1;
}
