#include <assert.h>
#include "../../../shared/world.h"
#include "../../../shared/walk/motion.h"
#include "../../../shared/jump/jump.h"
#include "log.h"

typedef struct {
    World lane;
    Motion motion;
    Jump jump;
    unsigned knocks;
} Player;

static void frame(Player *p, int8_t direction, uint8_t fire)
{
    int8_t step = move_pixel(&p->motion, direction, 0);
    uint8_t was_airborne = p->jump.height != 0;
    jump_frame(&p->jump, fire);
    step = log_step(p->lane.fox, step, &p->motion, &p->jump);
    assert(step >= -1 && step <= 1);
    p->knocks += hits_log(p->lane.fox, step, was_airborne || p->jump.height);
    move_fox(&p->lane, step);
    assert(p->lane.fox <= STOP_LEFT || p->lane.fox >= STOP_RIGHT ||
           pixels_up(&p->jump) >= LOG_HEIGHT);
}

/* Start a little way back, then keep pushing against the wood. */
static void crossing(int8_t direction, uint16_t near, uint16_t far)
{
    Player p = { .lane = {near - 32 * direction, LOG_X - CENTRE} };
    for (int i = 0; i < 60; ++i) frame(&p, direction, 0);
    assert(p.lane.fox == near);
    uint16_t camera = p.lane.camera;
    for (int i = 0; i < 60; ++i) {
        frame(&p, direction, 0);
        assert(p.lane.fox == near && p.lane.camera == camera);
        assert(!p.motion.velocity && !p.motion.fraction);
    }

    assert(p.knocks == 1);
    Player turn = p;
    frame(&turn, -direction, 0);
    assert(turn.lane.fox == near - direction && turn.knocks == 1);
    for (int i = 0; i < 10; ++i) frame(&turn, direction, 0);
    assert(turn.knocks == 2);  /* A fresh approach. */

    /* No run-up. The normal arc must clear both faces without a slide. */
    for (int i = 1; i <= 37; ++i) {
        frame(&p, direction, 1);
        if (i == 18) assert(reaches_apple(pixels_up(&p.jump)));
        if (i == 35) assert(p.lane.fox == far && pixels_up(&p.jump) < LOG_HEIGHT);
    }
    assert(!p.jump.height && (p.lane.fox - far) * direction > 0);
    frame(&p, direction, 1);
    assert(!p.jump.height && p.knocks == 1);  /* Still holding fire. */
}

/* Try every possible short landing, including dead centre. Even
   steering back towards the centre must let Pip reach the ground. */
static void short_jump(uint16_t x, int8_t direction)
{
    Player p = { .lane = {x, LOG_X - CENTRE}, .jump = {LOG_HEIGHT * 4, -4, 0} };
    for (int i = 0; i < 30 && p.jump.height; ++i) frame(&p, direction, 0);
    assert(!p.jump.height && !p.knocks);
    if (x < LOG_X) assert(p.lane.fox <= STOP_LEFT);
    if (x > LOG_X) assert(p.lane.fox >= STOP_RIGHT);
}

int main(void)
{
    crossing(1, STOP_LEFT, STOP_RIGHT);
    crossing(-1, STOP_RIGHT, STOP_LEFT);
    for (uint16_t x = STOP_LEFT + 1; x < STOP_RIGHT; ++x)
        for (int8_t d = -1; d <= 1; ++d) short_jump(x, d);

    assert(sprite_x(LOG_X, LOG_X - CENTRE) == CENTRE);
    assert(sprite_x(LOG_X, 0) == -32);
    assert(sprite_x(LOG_X, LAST_CAMERA) == -32);
    return 0;
}
