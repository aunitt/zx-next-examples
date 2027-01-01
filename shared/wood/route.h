/* All distances here are Layer 2 columns. The camera moves twice
   as fast. First the repeating hills, then one entrance, then woods. */
#include "layout.h"
enum {
    WOOD_PAGE = 2 * 20, HILLS_PAGE = 2 * 31,
    SPARE_BANK = 38, BLOCK = 16
};

#ifdef RIVERBANK
#include "channel.h"
#endif

/* Each source page holds 32 columns. Only the deep wood repeats
   once we leave the meadow. */
static uint16_t source_column(uint16_t x)
{
    if (x < ENTRANCE)
        return HILLS_PAGE * 32 + (x < PANORAMA_WIDTH ? x : x - PANORAMA_WIDTH);
#ifdef RIVERBANK
    if (x >= CLEARING / 2)
        return EXIT_PAGE * 32 + x - CLEARING / 2;
#endif
    if (x >= TREES_START)
        return WOOD_PAGE * 32 + JOIN_WIDTH + (x - TREES_START) % WOOD_WIDTH;
    return WOOD_PAGE * 32 + x - ENTRANCE;
}

/* Camera positions divisible by 32 start on both an 8-pixel tile
   and a 16-column DMA block. Keep Pip clear of the four apples. */
static const World stops_along_lane[] = {
    {START_FOX, 0}, {736, 576}, {1376, 1216},
#ifdef TALL_WOOD
    {2368, 2208},  /* Leave room to switch away from the sky before the tree. */
#else
    {2144, 1984},
#endif
#ifdef WIDE_RIVER
    /* The camera starts looking ahead earlier on the wider approach. */
    {2936, 2816}
#elif defined(RIVERBANK)
    {2976, 2816}  /* Approach on foot, just before the last apple. */
#else
    {LAST_X, LAST_CAMERA}
#endif
};

/* A shift to the right reuses the old left column for the new
   right edge. Going back, the old right column becomes the left. */
static uint16_t edge_slot(uint16_t *offset, int8_t step)
{
    uint16_t old = *offset;
    if (step < 0) {
        *offset = old ? old - 1 : VIEW_WIDTH - 1;
        return *offset;
    }
    *offset = old + 1 == VIEW_WIDTH ? 0 : old + 1;
    return old;
}

static uint16_t entering_column(uint16_t left, int8_t step)
{
    return step < 0 ? left : left + VIEW_WIDTH - 1;
}
