/* Both halves start in the same column. The apple hangs 40 pixels
   into the drawing and stays at the jump height from Example 35. */
enum {
    TREE_COLUMN = 282, STEM_X = 40, TREE_APPLE = 2,
    TREE_ROWS = 9, TREE_COLS = 16, CELL_SIZE = 8,
    APPLE_LIFT = 36, TREE_TILES = 47,
    CROWN_ROWS = 7, CROWN_EDGE = 128 - CROWN_ROWS, CROWN_OFFSET = 4096
};

/* Only these tiles under the split need patterns in bank 5. */
static const struct {
    unsigned char start, width;
} outline[TREE_ROWS] = {
    {2,12}, {3,10}, {4,6}, {6,3}, {7,2}, {7,3}, {7,2}, {6,3}, {5,6}
};
