/* The tiles from 128 onwards are rewritten at the scrolling edge.
   The tree lives just beyond them, still inside MMU slot 3. */
enum { TREE_TILE = EDGE_TILE + ROWS };
typedef char TreeFitsSlot[ART_BASE + (TREE_TILE + TREE_TILES) * TILE_BYTES <= 0x8000 ? 1 : -1];

static void plant_tree(void)
{
    uint8_t tile = TREE_TILE;
    for (uint8_t y = 0; y < TREE_ROWS; ++y)
        for (uint8_t x = 0; x < outline[y].width; ++x)
            level[PATH_ROW - FIRST_ROW - TREE_ROWS + y][TREE_COLUMN + outline[y].start + x] = tile++;
}
