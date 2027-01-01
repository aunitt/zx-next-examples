/* The eleventh screen includes the water and the opposite shore.
   At path height the near edge is x=102. Leave room for Pip's paws. */
#include "geometry.h"
enum {
    WORLD_WIDTH = LANE_COLS * 8, START_FOX = 96,
    FIRST_X = 16, LAST_X = LAST_CAMERA + 90
};

/* Look ahead a little further every four camera pixels. On those
   steps only the camera moves. By the river Pip is at x=80 instead
   of x=208, leaving ten steps to walk with the camera stationary.
   Undo the same change on the return walk, with room to turn. */
static int8_t track_bank(World *w, int8_t step)
{
    uint16_t camera = w->camera;
    uint8_t lead = camera > LEAD_START ? (camera - LEAD_START) / 4 : 0;
    int16_t x = w->fox - camera;
    if (step > 0) {
        if (camera == LAST_CAMERA || x < FOLLOW_RIGHT - lead) {
            ++w->fox;
            return 0;
        }
        ++w->camera;
        if (camera < LEAD_START || camera % 4 != 3) ++w->fox;
        return 1;
    }
    if (camera == 0 || x > FOLLOW_LEFT - (lead >> 1)) {
        --w->fox;
        return 0;
    } else {
        --w->camera;
        if (camera <= LEAD_START || camera % 8) --w->fox;
        return -1;
    }
}
