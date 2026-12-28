#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>

#include "../../shared/frame.h"
#include "effects.h"

enum {
    TONE_A_FINE = 0, TONE_A_COARSE = 1, NOISE_PERIOD = 6, MIXER = 7,
    VOLUME_A = 8, VOLUME_B = 9, VOLUME_C = 10,
    AY0_MONO = 0x20  /* NextReg $09, bit 5 */
};

/* Select the register at $FFFD, then write its value at $BFFD. */
static void ay_write(uint8_t reg, uint8_t value)
{
    IO_AY_REG = reg;
    IO_AY_DAT = value;
}

static void play_step(const Step *step)
{
    /* Mixer bits are active low. Start with all six sources disabled,
       then clear bit 0 for tone A and bit 3 for noise A as needed. */
    uint8_t mixer = 0x3f;
    if (step->tone) mixer &= ~0x01;
    if (step->noise) mixer &= ~0x08;

    /* The 12-bit tone period spans two registers. A shorter period
       raises the pitch. Noise has a separate 5-bit period. */
    ay_write(TONE_A_FINE, (uint8_t)step->tone);
    ay_write(TONE_A_COARSE, step->tone >> 8);
    ay_write(NOISE_PERIOD, step->noise);
    ay_write(MIXER, mixer);
    ay_write(VOLUME_A, step->volume);  /* 0..15 keeps the envelope bit clear. */
}

static const struct {
    uint16_t key;
    const char *name;
    const Step *sound;
} effects[] = {
    {IN_KEY_SCANCODE_1, "Jump",            jump},
    {IN_KEY_SCANCODE_2, "Landing",         landing},
    {IN_KEY_SCANCODE_3, "Collect apple",   apple},
    {IN_KEY_SCANCODE_4, "Rustling leaves", leaves},
    {IN_KEY_SCANCODE_5, "Footsteps",       steps}
};

#define EFFECT_COUNT (sizeof effects / sizeof effects[0])

static void at(uint8_t x, uint8_t y, uint8_t colour)
{
    ioctl(1, IOCTL_OTERM_SET_CURSOR_COORD, x, y);
    ioctl(1, IOCTL_OTERM_FCOLOR, BRIGHT | colour);
}

static void draw_menu(void)
{
    uint8_t i;
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    at(2, 1, PAPER_CYAN | INK_BLACK);
    puts(" 08     AY SOUND EFFECTS    ");
    at(3, 3, INK_CYAN);
    puts("Press a number to play");
    for (i = 0; i < EFFECT_COUNT; ++i) {
        at(3, 5 + 2 * i, INK_YELLOW);
        putchar('1' + i);
        at(10, 5 + 2 * i, INK_WHITE);
        puts(effects[i].name);
    }
    at(3, 15, INK_YELLOW);
    puts("SPACE");
    at(10, 15, INK_WHITE);
    puts("Silence");
    at(2, 17, INK_CYAN);
    puts("----------------------------");
    at(3, 18, INK_CYAN);
    puts("Status");
    at(3, 20, INK_WHITE);
    puts("Tone period");
    at(3, 21, INK_WHITE);
    puts("Noise period");
    at(3, 22, INK_WHITE);
    puts("Volume");
}

static void show_step(const Step *step)
{
    at(23, 20, INK_YELLOW);
    printf("%4u", step->tone);
    at(23, 21, INK_YELLOW);
    printf("%4u", (unsigned)step->noise);
    at(23, 22, INK_YELLOW);
    printf("%4u", (unsigned)step->volume);
}

static const Step *next_step;
static uint8_t remaining;
static uint8_t original_audio;

static void stop(void)
{
    static const Step silence = {0};
    next_step = NULL;
    /* Mute before disconnecting the generators. Disabling both sources
       alone can leave the channel at a constant nonzero level. */
    ay_write(VOLUME_A, 0);
    ay_write(MIXER, 0x3f);
    ZXN_WRITE_REG(REG_PERIPHERAL_4, original_audio);
    at(13, 18, INK_GREEN);
    puts("Silent         ");
    show_step(&silence);
}

static void read_keys(void)
{
    static uint8_t held;
    uint8_t i, down = 0;
    for (i = 0; i < EFFECT_COUNT; ++i)
        if (in_key_pressed(effects[i].key)) down |= 1 << i;

    /* Only a new press starts an effect. SPACE always wins, even if
       a number is pressed too. Keep tracking held keys while muted. */
    if (in_key_pressed(IN_KEY_SCANCODE_SPACE)) {
        if (next_step) stop();
    } else {
        for (i = 0; i < EFFECT_COUNT; ++i) {
            if ((down & ~held) & (1 << i)) {
                next_step = effects[i].sound;
                remaining = 0;
                /* Channel A normally plays on the left. Centre it for
                   this effect and restore the user's setting in stop(). */
                ZXN_WRITE_REG(REG_PERIPHERAL_4, original_audio | AY0_MONO);
                at(13, 18, INK_GREEN);
                printf("%-15s", effects[i].name);
                break;
            }
        }
    }
    held = down;
}

static void tick(void)
{
    if (!next_step) return;
    if (!remaining) {
        if (!next_step->frames) {
            stop();
            return;
        }
        play_step(next_step);
        show_step(next_step);
        remaining = next_step->frames;
        ++next_step;
    }
    --remaining;
}

int main(void)
{
    /* Poll the keyboard and scanline directly, without a ROM handler. */
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);  /* 28 MHz */
    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_0;
    original_audio = ZXN_READ_REG(REG_PERIPHERAL_4);
    ay_write(VOLUME_A, 0);
    ay_write(VOLUME_B, 0);
    ay_write(VOLUME_C, 0);
    draw_menu();
    stop();
    for (;;) {
        wait_for_frame();
        read_keys();
        tick();
    }
}
