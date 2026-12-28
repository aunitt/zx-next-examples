#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>

#include "../../shared/frame.h"
#include "../../shared/ay.h"
#include "../../shared/footsteps.h"

enum { LEFT, CENTRE, RIGHT, WALK };
enum { CHANNEL_A, CHANNEL_B, CHANNEL_C };

static uint8_t original_audio;
static uint8_t position, channel, walking, remaining;
static const Step *next_step;

static void at(uint8_t x, uint8_t y, uint8_t colour)
{
    ioctl(1, IOCTL_OTERM_SET_CURSOR_COORD, x, y);
    ioctl(1, IOCTL_OTERM_FCOLOR, BRIGHT | colour);
}

static void draw_menu(void)
{
    static const char *const labels[] = {
        "Left", "Centre", "Right", "Walk left to right"
    };
    uint8_t i;
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    at(2, 1, PAPER_CYAN | INK_BLACK);
    puts(" 09     STEREO FOOTSTEPS    ");
    at(3, 3, INK_CYAN);
    puts("Press a number to play");
    for (i = 0; i < 4; ++i) {
        at(3, 5 + 2 * i, INK_YELLOW);
        putchar('1' + i);
        at(10, 5 + 2 * i, INK_WHITE);
        puts(labels[i]);
    }
    at(3, 13, INK_YELLOW);
    puts("SPACE");
    at(10, 13, INK_WHITE);
    puts("Silence");
    at(2, 15, INK_CYAN);
    puts("----------------------------");
}

static void select_position(void)
{
    uint8_t acb = ZXN_READ_REG(REG_PERIPHERAL_3) & RP3_STEREO_ACB;
    static const char *const names[] = {"  LEFT  ", " CENTRE ", " RIGHT  "};
    uint8_t i;
    /* NextReg $08 bit 5 selects ABC or ACB, in left-to-right order.
       Follow that setting instead of changing it for all three chips. */
    if (position == LEFT) channel = CHANNEL_A;
    else if (position == CENTRE) channel = acb ? CHANNEL_C : CHANNEL_B;
    else channel = acb ? CHANNEL_B : CHANNEL_C;

    for (i = LEFT; i <= RIGHT; ++i) {
        at(2 + i * 10, 18, next_step && position == i ? PAPER_GREEN : INK_WHITE);
        puts(names[i]);
    }
    at(3, 21, INK_CYAN);
    printf("AY 0   %s", acb ? "ACB" : "ABC");
    at(18, 21, INK_GREEN);
    if (next_step) printf("Channel %c", 'A' + channel);
    else puts("Silent   ");
}

static void mute(void)
{
    ay_write(VOLUME_A, 0);
    ay_write(VOLUME_B, 0);
    ay_write(VOLUME_C, 0);
    ay_write(MIXER, 0x3f);
}

static void stop(void)
{
    mute();
    next_step = NULL;
    ZXN_WRITE_REG(REG_PERIPHERAL_4, original_audio);
    select_position();
}

static void play_step(const Step *step)
{
    /* Tone periods occupy register pairs 0/1, 2/3 and 4/5.
       Noise is shared. Mixer bits 0..2 enable tones, 3..5 noise,
       with a zero enabling the source on the selected channel. */
    uint8_t mixer = 0x3f;
    if (step->tone) mixer &= ~(1 << channel);
    if (step->noise) mixer &= ~(8 << channel);
    ay_write(TONE_A_FINE + 2 * channel, (uint8_t)step->tone);
    ay_write(TONE_A_COARSE + 2 * channel, step->tone >> 8);
    ay_write(NOISE_PERIOD, step->noise);
    ay_write(MIXER, mixer);
    ay_write(VOLUME_A + channel, step->volume);
}

static void tick(void)
{
    if (!next_step) return;
    if (!remaining) {
        if (!next_step->frames) {
            if (!walking || position == RIGHT) {
                stop();
                return;
            }
            /* Keep the same cadence between pairs as within a pair. */
            mute();
            ++position;
            next_step = steps;
            remaining = FOOTSTEP_GAP;
        } else {
            if (next_step == steps) select_position();
            play_step(next_step);
            remaining = next_step->frames;
            ++next_step;
        }
    }
    --remaining;
}

static void read_keys(void)
{
    static const uint16_t keys[] = {
        IN_KEY_SCANCODE_1, IN_KEY_SCANCODE_2, IN_KEY_SCANCODE_3, IN_KEY_SCANCODE_4
    };
    static uint8_t held;
    uint8_t i, down = 0;
    for (i = 0; i < 4; ++i)
        if (in_key_pressed(keys[i])) down |= 1 << i;

    if (in_key_pressed(IN_KEY_SCANCODE_SPACE)) {
        if (next_step) stop();
    } else {
        for (i = 0; i < 4; ++i) {
            if (down & ~held & (1 << i)) {
                /* Save once per playback, including when one key
                   interrupts another before we restore the mono bit. */
                if (!next_step) original_audio = ZXN_READ_REG(REG_PERIPHERAL_4);
                mute();
                ZXN_WRITE_REG(REG_PERIPHERAL_4, original_audio & ~AY0_MONO);
                walking = i == WALK;
                position = walking ? LEFT : i;
                next_step = steps;
                remaining = 0;
                break;
            }
        }
    }
    held = down;
}

int main(void)
{
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_0;
    mute();
    draw_menu();
    select_position();
    for (;;) {
        wait_for_frame();
        read_keys();
        tick();
    }
}
