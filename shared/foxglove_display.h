#include <input.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include "foxglove.h"

static Playhead shown;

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
