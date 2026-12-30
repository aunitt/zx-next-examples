#ifndef PARALLAX_H
#define PARALLAX_H

#include "../../shared/world.h"

/* The tilemap and Layer 2 now have separate hardware offsets.
   scroll_by() in column_scroll.h still owns the Layer 2 offset. */
typedef struct {
    uint16_t tile_x;     /* 0..319, in pixels */
    uint16_t sky_twice;  /* 0..799, in half-pixels along the 400-pixel panorama */
} Parallax;

static uint16_t sky_x(const Parallax *view)
{
    return view->sky_twice / 2;
}

/* Advance by the signed camera step, even when the camera crosses
   399 -> 0. Using camera / 2 would jump back 200 pixels at that seam.
   Return the whole-pixel step to send to Layer 2 (-1, 0 or 1). */
static int8_t advance_layers(Parallax *view, int8_t step, uint8_t full_speed)
{
    uint16_t previous = sky_x(view);
    int16_t tiles = (int16_t)view->tile_x + step;
    int16_t sky = (int16_t)view->sky_twice + (full_speed ? step * 2 : step);

    if (tiles < 0) tiles += VIEW_WIDTH;
    if (tiles >= VIEW_WIDTH) tiles -= VIEW_WIDTH;
    view->tile_x = tiles;

    /* Keep the half-pixel when stopping, turning or changing speed.
       A complete lap of the sky takes 800 half-pixels. */
    if (sky < 0) sky += 2 * WORLD_WIDTH;
    if (sky >= 2 * WORLD_WIDTH) sky -= 2 * WORLD_WIDTH;
    view->sky_twice = sky;
    return sky_x(view) == previous ? 0 : step;
}

#endif
