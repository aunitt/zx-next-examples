#ifndef WORLD_H
#define WORLD_H

#include <stdint.h>

/* Horizontal positions are pixels. The fox and sign are measured at
   their centres, the camera at the left edge of its view. */
enum {
    VIEW_WIDTH = 320, PANORAMA_WIDTH = 400, SIGN_X = 240,
    CENTRE = VIEW_WIDTH / 2, FREE_WALK = 48,
    FOLLOW_LEFT = CENTRE - FREE_WALK, FOLLOW_RIGHT = CENTRE + FREE_WALK
};

typedef struct {
    uint16_t fox;
    uint16_t camera;
} World;

#ifdef FINITE_LANE
#include "lane.h"
#else
enum { WORLD_WIDTH = PANORAMA_WIDTH, START_FOX = CENTRE };
#define sprite_x screen_x

/* Pick the copy nearest the centre of the view. The seam between
   copies is halfway through the 80 pixels hidden behind the camera.
   A negative result lets a sign straddle the left edge. */
static int16_t screen_x(uint16_t x, uint16_t camera)
{
    int16_t offset = (int16_t)x - (int16_t)camera;
    if (offset < CENTRE - WORLD_WIDTH / 2) offset += WORLD_WIDTH;
    if (offset >= CENTRE + WORLD_WIDTH / 2) offset -= WORLD_WIDTH;
    return offset;
}

/* One pixel in either direction, or zero when standing still. */
static uint16_t step_x(uint16_t x, int8_t step)
{
    if (step > 0) return x == WORLD_WIDTH - 1 ? 0 : x + 1;
    if (step < 0) return x == 0 ? WORLD_WIDTH - 1 : x - 1;
    return x;
}

/* Return the camera step, which can differ from the fox's step.
   In particular, moving from 399 to 0 is still just one pixel. */
static int8_t move_fox(World *world, int8_t step)
{
    int16_t x;
    world->fox = step_x(world->fox, step);
    x = screen_x(world->fox, world->camera);
    if (x >= FOLLOW_LEFT && x <= FOLLOW_RIGHT) return 0;
    world->camera = step_x(world->camera, step);
    return step;
}

#endif
#endif
