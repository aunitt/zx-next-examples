#include <assert.h>
#include <stdio.h>
#include "../../../shared/world.h"

static void check_follow_and_reverse(void)
{
    World world = {160, 0};
    int i;

    for (i = 0; i < 48; ++i) assert(move_fox(&world, 1) == 0);
    assert(world.fox == 208 && world.camera == 0);
    assert(move_fox(&world, 1) == 1);
    assert(world.fox == 209 && world.camera == 1);

    /* Turning around leaves the camera where it is until the fox
       reaches the other side of the free-walking area. */
    for (i = 0; i < 96; ++i) assert(move_fox(&world, -1) == 0);
    assert(world.fox == 113 && world.camera == 1);
    assert(move_fox(&world, -1) == -1);
    assert(world.fox == 112 && world.camera == 0);
    assert(move_fox(&world, -1) == -1);
    assert(world.fox == 111 && world.camera == 399);
    assert(screen_x(world.fox, world.camera) == 112);
}

static void check_every_position(void)
{
    int camera, x, step;
    for (camera = 0; camera < WORLD_WIDTH; ++camera) {
        for (x = FOLLOW_LEFT; x <= FOLLOW_RIGHT; ++x) {
            int fox = (camera + x) % WORLD_WIDTH;
            for (step = -1; step <= 1; ++step) {
                World world = {fox, camera};
                int follow = (x + step > FOLLOW_RIGHT) - (x + step < FOLLOW_LEFT);

                assert(move_fox(&world, step) == follow);
                assert(world.fox == (fox + step + WORLD_WIDTH) % WORLD_WIDTH);
                assert(world.camera == (camera + follow + WORLD_WIDTH) % WORLD_WIDTH);
                assert(screen_x(world.fox, world.camera) == x + step - follow);
                move_fox(&world, -step);
                assert(world.fox == fox);
            }
        }
    }
}

static void check_landmark(void)
{
    World world = {FOLLOW_RIGHT, 0};
    int i, previous = screen_x(SIGN_X, world.camera);
    /* The post passes behind the fox, slides off the left and
       eventually comes back through the right edge. */
    assert(screen_x(SIGN_X, 0) == 240);
    assert(screen_x(SIGN_X, 32) == FOLLOW_RIGHT);
    assert(screen_x(SIGN_X, 241) == -1);
    assert(screen_x(SIGN_X, 320) == 320);
    assert(screen_x(SIGN_X, 399) == 241);
    for (i = 0; i < WORLD_WIDTH; ++i) {
        int current;
        assert(move_fox(&world, 1) == 1);
        current = screen_x(SIGN_X, world.camera);
        /* The only jump is from one hidden position to another. */
        if (previous == -40) assert(current == 359);
        else assert(current == previous - 1);
        previous = current;
    }
    assert(world.fox == FOLLOW_RIGHT && world.camera == 0);
}

int main(void)
{
    check_follow_and_reverse();
    check_every_position();
    check_landmark();
    puts("Camera tests passed: follow, reverse, idle, wrap and signpost");
    return 0;
}
