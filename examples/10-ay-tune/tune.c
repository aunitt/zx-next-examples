#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>

#include "../../shared/frame.h"
#include "../../shared/ay.h"
#include "score.h"

/* Values are AY volumes (0..15), one per frame from the start of a
   note. The last value lasts until the next note or rest. */
static const uint8_t envelope[VOICES][12] = {
    {12,11,11,11,11,10,10,10, 9, 9, 9, 8},  /* singing lead */
    {10,10, 9, 8, 7, 6, 5, 5, 4, 3, 2, 0},  /* short pluck */
    {11,10,10,10, 9, 9, 9, 8, 8, 8, 7, 7}   /* rounded bass */
};

/* Bits 0..2 also select the voices in the mute mask. */
enum {
    KEY_LEAD = 1 << LEAD, KEY_PLUCK = 1 << PLUCK, KEY_BASS = 1 << BASS,
    KEY_PAUSE = 8, KEY_RESTART = 16
};

static uint8_t bar, column, frame;
static uint8_t note[VOICES], age[VOICES];
static uint8_t muted, paused, original_audio;

static void at(uint8_t x, uint8_t y, uint8_t colour)
{
    ioctl(1, IOCTL_OTERM_SET_CURSOR_COORD, x, y);
    ioctl(1, IOCTL_OTERM_FCOLOR, BRIGHT | colour);
}

static void draw_menu(void)
{
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    at(2, 1, PAPER_CYAN | INK_BLACK);
    puts(" 10      FOXGLOVE LANE      ");
    at(2, 3, INK_CYAN);
    puts("AY 0    THREE VOICES");
    at(2, 5, INK_WHITE);
    puts("Bar");
    at(14, 7, INK_CYAN);
    puts("1   2   3   4");
    at(2, 16, INK_CYAN);
    puts("----------------------------");
    at(3, 18, INK_YELLOW);
    puts("1-3");
    at(3, 20, INK_YELLOW);
    puts("SPACE");
    at(3, 22, INK_YELLOW);
    puts("R");
    at(11, 18, INK_WHITE);
    puts("Mute / unmute");
    at(11, 20, INK_WHITE);
    puts("Pause / play");
    at(11, 22, INK_WHITE);
    puts("Restart");
}

static void show_note(uint8_t v)
{
    uint8_t quiet = muted & (1 << v);
    at(10, 9 + 2 * v, quiet ? INK_RED : INK_GREEN);
    puts(quiet ? "OFF" : pitches[note[v]].name);
}

static void show_status(void)
{
    static const char *const part[] = {"1 Lead ", "2 Pluck", "3 Bass "};
    uint8_t v;
    at(23, 3, paused ? INK_YELLOW : INK_GREEN);
    puts(paused ? "PAUSED " : "PLAYING");
    for (v = 0; v < VOICES; ++v) {
        at(2, 9 + 2 * v, muted & (1 << v) ? INK_RED : INK_YELLOW);
        puts(part[v]);
        show_note(v);
    }
}

/* The grid shows note starts, ties and rests. Redraw a whole row only
   on a bar change. Between columns just move the highlighted strip. */
static char symbol(uint8_t event)
{
    if (event == OFF) return '.';
    if (event == TIE) return '-';
    return pitches[event].name[0];
}

static void show_column(void)
{
    uint8_t v, i, y;
    if (column == 0) {
        for (i = 0; i < BARS; ++i) {
            at(7 + 3 * i, 5, i == bar ? PAPER_GREEN : INK_WHITE);
            putchar('1' + i);
        }
    }
    for (v = 0; v < VOICES; ++v) {
        const uint8_t *row = score[bar][v];
        y = 9 + 2 * v;
        if (column == 0) {
            at(14, y, INK_WHITE);
            for (i = 0; i < COLUMNS; ++i) putchar(symbol(row[i]));
        } else {
            at(14 + column - 1, y, INK_WHITE);
            putchar(symbol(row[column - 1]));
        }
        at(14 + column, y, PAPER_CYAN);
        putchar(symbol(row[column]));
        show_note(v);
    }
}

/* A, B and C have their own tone period registers (0/1, 2/3, 4/5).
   A tie leaves both the pitch and the current envelope age alone. */
static void start_column(void)
{
    uint8_t v;
    for (v = 0; v < VOICES; ++v) {
        uint8_t event = score[bar][v][column];
        if (event == TIE) continue;
        note[v] = event;
        age[v] = 0;
        if (event != OFF) {
            uint16_t period = pitches[event].period;
            ay_write(TONE_A_FINE + 2 * v, (uint8_t)period);
            ay_write(TONE_A_COARSE + 2 * v, period >> 8);
        }
    }
}

/* Every video frame advances the envelopes. Only one frame in six
   starts a new column. Muted voices keep time with the others. */
static void tick(void)
{
    uint8_t v;
    if (!frame) start_column();
    for (v = 0; v < VOICES; ++v) {
        uint8_t volume = envelope[v][age[v]];
        if (!note[v] || (muted & (1 << v))) volume = 0;
        ay_write(VOLUME_A + v, volume);
        if (age[v] + 1 < sizeof envelope[v]) ++age[v];
    }
    if (!frame) show_column();

    if (++frame == FRAMES_PER_COLUMN) {
        frame = 0;
        if (++column == COLUMNS) {
            column = 0;
            if (++bar == BARS) bar = 0;
        }
    }
}

static void silence(void)
{
    ay_write(VOLUME_A, 0);
    ay_write(VOLUME_B, 0);
    ay_write(VOLUME_C, 0);
}

/* Send all three parts to both speakers, independent of ABC/ACB.
   Restore the previous mono setting while the tune is paused. */
static void set_output(void)
{
    if (paused) silence();
    ZXN_WRITE_REG(REG_PERIPHERAL_4, paused ? original_audio : original_audio | AY0_MONO);
}

static void read_keys(void)
{
    static uint8_t held;
    uint8_t down = 0, pressed;
    if (in_key_pressed(IN_KEY_SCANCODE_1)) down |= KEY_LEAD;
    if (in_key_pressed(IN_KEY_SCANCODE_2)) down |= KEY_PLUCK;
    if (in_key_pressed(IN_KEY_SCANCODE_3)) down |= KEY_BASS;
    if (in_key_pressed(IN_KEY_SCANCODE_SPACE)) down |= KEY_PAUSE;
    if (in_key_pressed(IN_KEY_SCANCODE_r)) down |= KEY_RESTART;
    /* One toggle per key press, however long it is held. */
    pressed = down & ~held;
    held = down;
    if (!pressed) return;

    muted ^= pressed & (KEY_LEAD | KEY_PLUCK | KEY_BASS);
    /* Restart keeps the selected parts, even when starting from pause. */
    if (pressed & KEY_RESTART) {
        bar = column = frame = paused = 0;
    } else if (pressed & KEY_PAUSE) {
        paused = !paused;
    }
    set_output();
    show_status();
}

int main(void)
{
    /* Poll the raster and keyboard as in 08 and 09. */
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_0;
    original_audio = ZXN_READ_REG(REG_PERIPHERAL_4);
    silence();
    ay_write(MIXER, 0x38);  /* All three tones on, all noise off. */
    set_output();
    draw_menu();
    show_status();
    for (;;) {
        wait_for_frame();
        read_keys();
        if (!paused) tick();
    }
}
