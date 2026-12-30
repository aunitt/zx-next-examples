#include <stdint.h>

/* 24 is divisible by 8, 6 and 3. All three rates are whole numbers
   if we count velocity in 24ths of a pixel per video frame. */
enum {
    FULL_SPEED = 24, ACCEL = FULL_SPEED / 8,
    COAST = FULL_SPEED / 6, BRAKE = FULL_SPEED / 3
};

typedef struct {
    int8_t velocity;
    uint8_t fraction, snap, v_held;
} Motion;

static int8_t approach(int8_t value, int8_t target, int8_t rate)
{
    if (value == target) return value;
    if (value < target) {
        value += rate;
        return value > target ? target : value;
    }
    value -= rate;
    return value < target ? target : value;
}

/* Input is -1, 0 or +1. Only whole pixels go to the existing world,
   camera and scrolling code, even while the velocity is changing. */
static int8_t move_pixel(Motion *m, int8_t input, uint8_t v_down)
{
    int8_t old = m->velocity;
    if (v_down && !m->v_held) m->snap ^= 1;
    m->v_held = v_down;
    if (m->snap) {
        m->velocity = input * FULL_SPEED;
        m->fraction = 0;
        return input;
    }

    if (!input)
        m->velocity = approach(old, 0, COAST);
    else if ((old > 0 && input < 0) || (old < 0 && input > 0))
        m->velocity = approach(old, 0, BRAKE);
    else
        m->velocity = approach(old, input * FULL_SPEED, ACCEL);

    if (!m->velocity) {
        m->fraction = 0;
        return 0;
    }

    /* Round distance up so even a one-frame tap moves one pixel.
       Carry the fraction until rest. A reversal always goes through
       zero, so leftover distance never leaks into the other direction. */
    if (!old) m->fraction = FULL_SPEED - 1;
    m->fraction += m->velocity < 0 ? -m->velocity : m->velocity;
    if (m->fraction < FULL_SPEED) return 0;
    m->fraction -= FULL_SPEED;
    return m->velocity < 0 ? -1 : 1;
}
