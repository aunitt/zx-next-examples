#include <stdint.h>

enum {
    WIDTH = 96, HEIGHT = 48, POSE_COUNT = 6, PER_BANK = 3,
    VIEW = 320, CROSSING = VIEW + WIDTH, PERIOD = CROSSING + 48,
    START_Y = 40, LOW_POINT = 296, DIP = LOW_POINT / 8
};

typedef struct {
    uint16_t left;
    uint8_t top, width, skip, pose;
} Flight;

/* Each drawing keeps the eye on the same flight path while the wings
   use more room above or below it. Drift down to the sun and climb out. */
static inline void position(Flight *bird, uint16_t frame)
{
    static const uint8_t shoulder[] = {24, 28, 32, 19, 13, 18};
    static const uint8_t wing[] = {0,1,2,2,1,0,3,5,4,4,5,3};
    static const int8_t bob[] = {0,1,2,1,-2,-1};
    uint8_t descent;
    int16_t left = VIEW - (int16_t)frame;
    bird->left = bird->top = bird->skip = 0;
    bird->width = 0;
    bird->pose = 0;
    if (frame >= CROSSING) return;

    /* Clip to the screen, skipping complete columns of the pose at left. */
    bird->left = left > 0 ? left : 0;
    bird->skip = left < 0 ? -left : 0;
    bird->width = WIDTH - bird->skip;
    if (bird->left + bird->width > VIEW) bird->width = VIEW - bird->left;

    /* Two frames per pose, 24 per beat. In each 96-frame cycle
       flap twice then glide. Skip the pair of beats over the sun. */
    if (frame % 96 < 48 && (frame < 240 || frame >= 336))
        bird->pose = wing[(frame / 2) % 12];
    /* Descend one pixel every eight frames, then climb twice as fast. */
    descent = frame <= LOW_POINT ? frame / 8 : DIP - (frame - LOW_POINT) / 4;
    bird->top = START_Y + descent - shoulder[bird->pose] + bob[bird->pose];
}
