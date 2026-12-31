#include <assert.h>
#include "../../../shared/jump/jump.h"
#include "../../../shared/walk/motion.h"

#define JUMPING
static Jump jump;
#include "../../../shared/pickup/rules.h"

/* Every possible second tap during flight should leave the arc alone. */
static void arc(void)
{
    for (int again = 2; again <= 37; ++again) {
        Jump j = {0};
        for (int t = 1; t <= 37; ++t) {
            jump_frame(&j, t == 1 || t == again);
            /* The sum of speeds 18, 17, ... gives this parabola. */
            assert(j.height == t * (37 - t) / 2);
            assert(j.speed == (t == 37 ? 0 : 18 - t));
            if (t == 18 || t == 19) assert(pixels_up(&j) == 42);
        }
    }
}

static void held_fire(void)
{
    Jump j = {0};
    for (int t = 0; t < 80; ++t) jump_frame(&j, 1);
    assert(!j.height && !j.speed);
    jump_frame(&j, 0);
    jump_frame(&j, 1);
    assert(j.height == 18);
    j.height = 3;
    j.speed = -5;
    jump_frame(&j, 0);
    assert(!j.height && !j.speed);
}

static void steering(void)
{
    Jump j = {0};
    World scene = {1, 0};
    Motion m = {0};
    for (int t = 1; t <= 37; ++t) {
        jump_frame(&j, t == 1);
        int8_t pixel = move_pixel(&m, t <= 18 ? -1 : 1, 0);
        move_fox(&scene, pixel);
        if (t == 18) assert(scene.fox == 386 && m.velocity == -24);
        if (t == 21) assert(scene.fox == 385 && !m.velocity);
        if (t == 22) assert(scene.fox == 386 && m.velocity == 3);
    }
    assert(!j.height && scene.fox == 398 && m.velocity == 24);
}

static void collection(void)
{
    Pickup apple = {0}, missed = {0};
    assert(!reaches_apple(27) && reaches_apple(28));
    assert(reaches_apple(56) && !reaches_apple(57));
    assert(!update_pickup(&apple, APPLE_X, 0));
    int chimes = 0;
    for (int t = 1; t <= 37; ++t) {
        jump_frame(&jump, t == 1);
        assert(!update_pickup(&missed, APPLE_X + REACH + 1, 0));
        chimes += update_pickup(&apple, APPLE_X + REACH, 0);
        assert(apple.collected == (t >= 8));
        if (t == 8) assert(apple.puff == PUFF_FRAMES * PUFF_HOLD);
        if (t == 23) assert(!apple.puff);
    }
    assert(chimes == 1);
    assert(!update_pickup(&apple, APPLE_X, 1) && !apple.collected);
}

int main(void)
{
    arc();
    held_fire();
    steering();
    collection();
    return 0;
}
