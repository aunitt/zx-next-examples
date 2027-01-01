/* The tree starts two tiles left of the apple's centre. Both are
   measured along the lane, so scrolling cannot move them apart. */
enum {
    TREE_COLUMN = 257, STEM_X = 16, TREE_APPLE = 2,
    TREE_ROWS = 9, TREE_COLS = 9, CELL_SIZE = 8,
    APPLE_LIFT = 36, TREE_TILES = 47
};

/* First occupied tile and count, from the crown down to the roots.
   The packer and the Next walk exactly the same outline. */
static const struct {
    unsigned char start, width;
} outline[TREE_ROWS] = {
    {3,3}, {1,7}, {0,9}, {0,9}, {3,5}, {4,3}, {4,2}, {3,3}, {2,6}
};
