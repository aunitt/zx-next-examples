/* In 03 and 04 the fox walks between the two edges of a static scene. */
#include "controls.h"

enum { RIGHT_LIMIT = SCENE_WIDTH - FOX_SIZE };
uint16_t x = RIGHT_LIMIT / 2;

static void update_player(uint8_t held)
{
    int8_t next = 0;

    /* Opposite inputs cancel. Holding against an edge counts as idle. */
    if (held == LEFT_HELD && x > 0) next = -1;
    if (held == RIGHT_HELD && x < RIGHT_LIMIT) next = 1;

    x += next;
    animate_fox(next);
}
