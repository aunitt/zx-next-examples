#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>

#include "ay.h"
#include "foxglove_score.h"

/* Values are AY volumes (0..15), one per tick from the start of a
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

/* In 13 the timer plays the score while the main loop draws it.
   Copy the sounding notes and cursor together before drawing. */
typedef struct {
    uint8_t bar, column, note[VOICES], changed;
} Playhead;

static volatile Playhead playing;
static Playhead shown;
static volatile uint8_t next_bar, next_column, subtick, muted, paused;
static uint8_t age[VOICES], original_audio;

static void at(uint8_t x, uint8_t y, uint8_t colour)
{
    ioctl(1, IOCTL_OTERM_SET_CURSOR_COORD, x, y);
    ioctl(1, IOCTL_OTERM_FCOLOR, BRIGHT | colour);
}

static void draw_player(const char *title, const char *subtitle)
{
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    at(2, 1, PAPER_CYAN | INK_BLACK);
    puts(title);
    at(2, 3, INK_CYAN);
    puts(subtitle);
    at(2, 5, INK_WHITE);
    puts("Bar");
    at(14, 7, INK_CYAN);
    puts("1   2   3   4");
}

static void show_note(uint8_t v)
{
    uint8_t quiet = muted & (1 << v);
    at(10, 9 + 2 * v, quiet ? INK_RED : INK_GREEN);
    puts(quiet ? "OFF" : pitches[shown.note[v]].name);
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

/* The grid shows note starts, ties and rests. */
static char symbol(uint8_t event)
{
    if (event == OFF) return '.';
    if (event == TIE) return '-';
    return pitches[event].name[0];
}

/* The display may skip a column, so erase the actual previous
   highlight. Redraw the whole grid only when the bar changes. */
static void show_column(void)
{
    static uint8_t last_bar = BARS, last_column;
    uint8_t bar = shown.bar, column = shown.column;
    uint8_t v, i, y;
    if (bar != last_bar) {
        for (i = 0; i < BARS; ++i) {
            at(7 + 3 * i, 5, i == bar ? PAPER_GREEN : INK_WHITE);
            putchar('1' + i);
        }
    }
    for (v = 0; v < VOICES; ++v) {
        const uint8_t *row = score[bar][v];
        y = 9 + 2 * v;
        if (bar != last_bar) {
            at(14, y, INK_WHITE);
            for (i = 0; i < COLUMNS; ++i) putchar(symbol(row[i]));
        } else {
            at(14 + last_column, y, INK_WHITE);
            putchar(symbol(row[last_column]));
        }
        at(14 + column, y, PAPER_CYAN);
        putchar(symbol(row[column]));
        show_note(v);
    }
    last_bar = bar;
    last_column = column;
}

/* In 13, take this snapshot with interrupts disabled. The much slower
   console writes in draw_changes() can then run with interrupts on. */
static void snapshot_player(void)
{
    shown = playing;
    playing.changed = 0;
}

static void draw_changes(uint8_t keys)
{
    if (keys) show_status();
    if (shown.changed) show_column();
}

/* A, B and C have their own tone period registers (0/1, 2/3, 4/5).
   A tie leaves both the pitch and the current envelope age alone. */
static void start_column(void)
{
    uint8_t v;
    playing.bar = next_bar;
    playing.column = next_column;
    playing.changed = 1;
    for (v = 0; v < VOICES; ++v) {
        uint8_t event = score[next_bar][v][next_column];
        if (event == TIE) continue;
        playing.note[v] = event;
        age[v] = 0;
        if (event != OFF) {
            uint16_t period = pitches[event].period;
            ay_write(TONE_A_FINE + 2 * v, (uint8_t)period);
            ay_write(TONE_A_COARSE + 2 * v, period >> 8);
        }
    }
}

/* Each call to tick() advances the envelopes. Only one tick in six
   starts a new column. Muted voices keep time with the others. */
static void tick(void)
{
    uint8_t v;
    if (!subtick) start_column();
    for (v = 0; v < VOICES; ++v) {
        uint8_t volume = envelope[v][age[v]];
        if (!playing.note[v] || (muted & (1 << v))) volume = 0;
        ay_write(VOLUME_A + v, volume);
        if (age[v] + 1 < sizeof envelope[v]) ++age[v];
    }

    if (++subtick == TICKS_PER_COLUMN) {
        subtick = 0;
        if (++next_column == COLUMNS) {
            next_column = 0;
            if (++next_bar == BARS) next_bar = 0;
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

static uint8_t pressed_keys(void)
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
    return pressed;
}

static void apply_keys(uint8_t pressed)
{
    if (!pressed) return;

    muted ^= pressed & (KEY_LEAD | KEY_PLUCK | KEY_BASS);
    /* Restart keeps the selected parts, even when starting from pause. */
    if (pressed & KEY_RESTART) {
        next_bar = next_column = subtick = paused = 0;
    } else if (pressed & KEY_PAUSE) {
        paused = !paused;
    }
    set_output();
}

static void init_audio(void)
{
    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_0;
    original_audio = ZXN_READ_REG(REG_PERIPHERAL_4);
    silence();
    ay_write(MIXER, 0x38);  /* All three tones on, all noise off. */
    set_output();
}
