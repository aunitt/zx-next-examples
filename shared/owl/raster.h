/* The line interrupt wakes us at 224. Wait for the raster to wrap
   into the sky, even when the camera is still. A music tick can take
   several lines, so accept any early sky line instead of just zero.
   Read the low byte first to avoid mistaking 255 -> 256 for line 0. */
static void wait_for_sky(void)
{
    while (ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_L) >= 224 ||
           ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_H)) {}
}

/* Now we're in the new frame. Wait until Layer 2 is clear of the
   mountains before changing columns and restoring the owl. */
static void wait_for_foothills(void)
{
#ifdef WOODLAND
    /* Shrubs reach the first solid tile row, three lines lower. */
    while (ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_L) < FOREST_ROW * CELL - TOP_BORDER) {}
#else
    while (ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_L) < FOREST_Y - TOP_BORDER) {}
#endif
}
