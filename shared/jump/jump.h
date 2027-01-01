#include <stdint.h>

/* Measure upwards from the path in quarters of a pixel. Gravity
   takes one quarter-pixel per frame off our upward speed. */
enum { LIFT = 18, GRAVITY = 1 };
#ifdef APPLE_TREE
#include "tree.h"
#else
enum { APPLE_LIFT = 48 };
#endif

typedef struct {
    int16_t height;
    int8_t speed;
    uint8_t held;
} Jump;

static uint8_t pixels_up(const Jump *j)
{
    return (uint16_t)j->height >> 2;
}

static void jump_frame(Jump *j, uint8_t down)
{
    /* Remember presses even in the air. Holding fire through a landing
       must not trigger another jump. */
    if (down && !j->held && !j->height) j->speed = LIFT;
    j->held = down;

    j->height += j->speed;
    if (j->height <= 0) {
        j->height = 0;
        j->speed = 0;
    } else {
        j->speed -= GRAVITY;
    }
}

/* The apple's centre is eight pixels above its bottom. Collect it
   when that centre is between Pip's paws and the top of the head. */
static uint8_t reaches_apple(uint8_t height)
{
    enum { PAWS_TO_HEAD = 28, CENTRE_ABOVE_PATH = APPLE_LIFT + 8 };
    return height <= CENTRE_ABOVE_PATH && height + PAWS_TO_HEAD >= CENTRE_ABOVE_PATH;
}
