#include <stdlib.h>

/* Both interrupt examples count display updates the same way. */
uint32_t elapsed_frames, missed_frames;
static uint8_t gap = 1;

/* Return nonzero on the first frame of a C press. */
static uint8_t update_counters(uint32_t delta)
{
    static uint8_t skip_held, clear_held;
    uint8_t skip = in_key_pressed(IN_KEY_SCANCODE_s);
    uint8_t clear = in_key_pressed(IN_KEY_SCANCODE_c);
    uint8_t reset = clear && !clear_held;

    if (reset) {
        elapsed_frames = missed_frames = 0;
    } else {
        elapsed_frames += delta;
        missed_frames += delta - 1;
    }
    clear_held = clear;

    /* S waits four frames for the next display update, letting the
       three intervening frames go by with interrupts enabled. */
    gap = skip && !skip_held ? 4 : 1;
    skip_held = skip;
    return reset;
}

static void draw_controls(void)
{
    at(2, 18, INK_CYAN);
    puts("-----");
    at(8, 18, INK_YELLOW);
    puts("C");
    at(10, 18, INK_WHITE);
    puts("Clear counters");
    at(25, 18, INK_CYAN);
    puts("-----");
    at(2, 20, INK_YELLOW);
    puts("1-3");
    at(8, 20, INK_WHITE);
    puts("Mute");
    at(18, 20, INK_YELLOW);
    puts("R");
    at(21, 20, INK_WHITE);
    puts("Restart");
    at(2, 22, INK_YELLOW);
    puts("SPACE");
    at(8, 22, INK_WHITE);
    puts("Pause");
    at(18, 22, INK_YELLOW);
    puts("S");
    at(21, 22, INK_WHITE);
    puts("Skip 3");
}

/* Pad the field so the old digits disappear even on counter wrap. */
static void show_count(uint8_t x, uint8_t colour, uint32_t count)
{
    char digits[11];
    uint8_t i;
    ultoa(count, digits, 10);
    at(x, 16, colour);
    for (i = 0; digits[i]; ++i) putchar(digits[i]);
    while (i++ < 10) putchar(' ');
}
