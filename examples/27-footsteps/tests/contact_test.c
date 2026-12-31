#include <assert.h>
#include "../../../shared/walk/contact.h"

static void camera(void)
{
    World world = {CENTRE, 0};
    assert(balance(CENTRE) == MIDDLE);
    for (int dx = 0; dx <= FREE_WALK; ++dx) {
        assert(balance(CENTRE - dx) + balance(CENTRE + dx) == 2 * MIDDLE);
    }

    /* During a lap, the fox stays on the right as the world wraps.
       On reversing, it takes 96 pixels to cross the camera window. */
    for (int i = 0; i < WORLD_WIDTH; ++i) {
        move_fox(&world, 1);
        if (i >= FREE_WALK)
            assert(balance(screen_x(world.fox, world.camera)) == PAN_RIGHT);
    }
    for (int i = 1; i <= 2 * FREE_WALK; ++i) {
        move_fox(&world, -1);
        uint8_t pan = balance(screen_x(world.fox, world.camera));
        if (i == 1) assert(pan == PAN_RIGHT);
        if (i == 24) assert(pan == LEAN_RIGHT);
        if (i == 48) assert(pan == MIDDLE);
        if (i == 72) assert(pan == LEAN_LEFT);
        if (i == 96) assert(pan == PAN_LEFT);
    }
}

static void contacts(void)
{
    enum { IDLE = 8, BLINK = 9 };
    Gait gait = {IDLE, 0};
    for (int frame = 0; frame < 64; ++frame) {
        uint8_t pose = (frame / 4) % 8;
        uint8_t expected = 0;
        if (frame % 32 == 0) expected = PAN_RIGHT;
        if (frame % 32 == 16) expected = OTHER_PAW | PAN_RIGHT;
        assert(contact(&gait, pose, FOLLOW_RIGHT) == expected);
    }

    /* Turn immediately after contact, then hold still and blink. */
    assert(contact(&gait, 0, CENTRE) == MIDDLE);
    for (int i = 0; i < 4; ++i) assert(!contact(&gait, 0, CENTRE));
    assert(!contact(&gait, 1, CENTRE));
    assert(!contact(&gait, 0, CENTRE));
    assert(!contact(&gait, IDLE, CENTRE));
    assert(!contact(&gait, BLINK, CENTRE));
    assert(contact(&gait, 0, CENTRE) == MIDDLE);
}

int main(void)
{
    camera();
    contacts();
    return 0;
}
