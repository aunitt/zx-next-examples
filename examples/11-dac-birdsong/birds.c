#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>

#include "dac.h"
#include "scene.h"

/* Binary data and byte counts from samples.asm. */
extern const uint8_t call_pcm[], reply_pcm[];
extern const uint16_t call_size, reply_size;

enum { LEFT, CENTRE, RIGHT, FLY, AUTO };
enum {
    NOTE_SLOT = 6, FLY_SLOT,  /* Slots 0-2 are birds, 3-5 are posts. */
    FLIGHT_FRAMES = (SCENE_WIDTH - SIZE) / 2 + 1
};
static uint8_t singer, singing, automatic, flight;

static void chirp(uint8_t side, uint8_t divisor)
{
    static const uint8_t ports[] = {DAC_LEFT, DAC_CENTRE, DAC_RIGHT};
    /* The frame count drives only the beak and notes. The sample length
       and DMA rate alone determine how long the sound lasts. */
    if (side == RIGHT) {
        play(reply_pcm, reply_size, ports[side], divisor);
        singing = 36;
    } else {
        play(call_pcm, call_size, ports[side], divisor);
        singing = 52;
    }
    singer = side;
}

static uint8_t read_keys(void)
{
    static uint8_t held;
    uint8_t down = 0, pressed;
    if (in_key_pressed(IN_KEY_SCANCODE_1)) down |= 1 << LEFT;
    if (in_key_pressed(IN_KEY_SCANCODE_2)) down |= 1 << CENTRE;
    if (in_key_pressed(IN_KEY_SCANCODE_3)) down |= 1 << RIGHT;
    if (in_key_pressed(IN_KEY_SCANCODE_SPACE)) down |= 1 << FLY;
    if (in_key_pressed(IN_KEY_SCANCODE_a)) down |= 1 << AUTO;
    pressed = down & ~held;  /* Holding a key must not restart the sample. */
    held = down;
    return pressed;
}

static void update(uint8_t keys)
{
    /* Replay the same pair at slightly different pitches on the second pass. */
    static const struct { uint8_t side, divisor, gap; } sequence[] = {
        {LEFT, NORMAL, 75}, {RIGHT, NORMAL, 114},
        {LEFT, LOWER, 85},  {RIGHT, HIGHER, 188}
    };
    static uint8_t next, delay;

    if (keys & (1 << FLY)) flight = FLIGHT_FRAMES;
    if (keys & (1 << AUTO)) {
        automatic = !automatic;
        label(240, 231, automatic ? "ON " : "OFF", automatic ? STAR : RIM);
        next = delay = 0;
    }

    if (keys & (1 << LEFT)) chirp(LEFT, NORMAL);
    else if (keys & (1 << CENTRE)) chirp(CENTRE, NORMAL);
    else if (keys & (1 << RIGHT)) chirp(RIGHT, NORMAL);
    else {
        if (!automatic) return;
        if (delay) --delay;
        if (delay) return;
        chirp(sequence[next].side, sequence[next].divisor);
        delay = sequence[next].gap;  /* Frames from this start to the next one. */
        if (++next == sizeof sequence / sizeof sequence[0]) next = 0;
        return;
    }
    /* Give manual calls room before resuming the automatic sequence. */
    delay = 75;
}

static void animate_perches(void)
{
    static const uint16_t notes_x[] = {94, 166, 218};
    uint8_t i;
    for (i = LEFT; i <= RIGHT; ++i) {
        uint8_t open = singing && i == singer && (singing & 4);
        sprite(i, perch[i], BIRD_Y, open ? SINGING : PERCHED, i == RIGHT ? MIRROR_X : 0);
    }
    if (singing) {
        sprite(NOTE_SLOT, notes_x[singer], BIRD_Y - 45 + (singing >> 1), NOTES, 0);
        --singing;
    } else hide(NOTE_SLOT);
}

static void animate_flight(void)
{
    if (flight) {
        /* Move two pixels per frame. Every fourth frame flap and bob. */
        static const uint8_t height[] = {48, 45, 42, 41, 42, 45, 48, 49};
        uint8_t frame = FLIGHT_FRAMES - flight;
        uint8_t flap = frame >> 2;
        sprite(FLY_SLOT, frame * 2, height[flap & 7], UP + (flap & 1), 0);
        --flight;
    } else hide(FLY_SLOT);
}

int main(void)
{
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    init_dac();
    draw_scene();
    for (;;) {
        wait_for_frame();
        update(read_keys());
        animate_perches();
        animate_flight();
    }
}
