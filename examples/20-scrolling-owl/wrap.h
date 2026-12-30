#include "../../shared/owl/flight.h"

/* The owl is already clipped to the view. Translate its screen X into
   the rolling bitmap. A single pose can straddle columns 319 and 0. */
static uint8_t split_pose(Flight parts[2], const Flight *bird, uint16_t offset)
{
    uint16_t start = bird->left + offset;
    if (!bird->width) return 0;
    if (start >= VIEW) start -= VIEW;
    parts[0] = *bird;
    parts[0].left = start;
    if (start + bird->width <= VIEW) return 1;

    parts[0].width = VIEW - start;
    parts[1] = *bird;
    parts[1].left = 0;
    parts[1].width -= parts[0].width;
    parts[1].skip += parts[0].width;
    return 2;
}
