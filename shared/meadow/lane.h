/* The lane has ends. Only the hardware display and mountain panorama
   wrap. Keep all 32 pixels of Pip inside the picture at either end. */
#ifdef RIVERBANK
#include "landing.h"
#else
enum {
    WORLD_WIDTH = 10 * VIEW_WIDTH,
    START_FOX = 96, FIRST_X = 16, LAST_X = WORLD_WIDTH - FIRST_X,
    LAST_CAMERA = WORLD_WIDTH - VIEW_WIDTH
};

#endif

static int16_t screen_x(uint16_t x, uint16_t camera)
{
    return (int16_t)x - (int16_t)camera;
}

static uint8_t blocked(uint16_t x, int8_t step)
{
    return (step < 0 && x == FIRST_X) || (step > 0 && x == LAST_X);
}

static int8_t move_fox(World *world, int8_t step)
{
#ifndef RIVERBANK
    int16_t x;
#endif
    if (!step || blocked(world->fox, step)) return 0;
#ifdef RIVERBANK
    return track_bank(world, step);
#else
    world->fox += step;
    x = screen_x(world->fox, world->camera);
    if (step > 0 && x > FOLLOW_RIGHT && world->camera < LAST_CAMERA) {
        ++world->camera;
        return 1;
    }
    if (step < 0 && x < FOLLOW_LEFT && world->camera) {
        --world->camera;
        return -1;
    }
    return 0;
#endif
}

/* A sprite's nine-bit X would alias a distant object every 512 pixels.
   Park off-screen objects beyond the widest half-sprite (the puff). */
static int16_t sprite_x(uint16_t x, uint16_t camera)
{
    int16_t centre = screen_x(x, camera);
    if (centre <= -16 || centre >= VIEW_WIDTH + 16) return -32;
    return centre;
}
