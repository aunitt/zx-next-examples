/* The eleventh screen includes the water and the opposite shore.
   Stop Pip just short of the near bank. */
#include "geometry.h"
enum {
    WORLD_WIDTH = LANE_COLS * 8, START_FOX = 96,
    FIRST_X = 16, LAST_X = LAST_CAMERA + LANDING_X
};

/* Look ahead a little further every four camera pixels. On those
   steps only the camera moves. After 512 pixels (736 in Example 42)
   Pip is at x=80 (24 in 42), with a short walk left to the bank.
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
