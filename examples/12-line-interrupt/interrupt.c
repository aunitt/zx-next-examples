#include <im2.h>
#include <stdlib.h>
#include "../../shared/foxglove.h"

/* The interrupt clock runs continuously. The main loop owns both
   display counters, so clearing them cannot disturb the next wait. */
static volatile uint32_t frame_clock;
uint32_t elapsed_frames, missed_frames;  /* Also visible to JNEXT. */

IM2_DEFINE_ISR(line_isr)
{
    ++frame_clock;
}

static void start_frame_clock(void)
{
    /* With only the line source enabled and vector prefix zero, the
       Next supplies vector 0. We need just two bytes on a page boundary.
       Allow up to 255 bytes of padding before that one entry. */
    static uint8_t storage[255 + 2];
    uint16_t page = ((uint16_t)storage + 255) & 0xff00;

    ZXN_WRITE_REG(REG_INTERRUPT_ENABLE_0, 0);
    ZXN_WRITE_REG(REG_INTERRUPT_ENABLE_1, 0);
    ZXN_WRITE_REG(REG_INTERRUPT_ENABLE_2, 0);
    im2_init((void *)page);
    im2_install_isr(0, line_isr);

    /* Keep the NMI setting, select hardware IM 2 and set line bit 8
       to zero. Enable just the line interrupt, leaving the ULA off. */
    ZXN_WRITE_REG(REG_INTERRUPT_CONTROL,
        (ZXN_READ_REG(REG_INTERRUPT_CONTROL) & RIC_ENABLE_STACKLESS_NMI) | RIC_MODE_HW_IM2);
    ZXN_WRITE_REG(REG_LINE_INTERRUPT_CONTROL, RLIC_DISABLE_ULA_INTERRUPT);
    ZXN_WRITE_REG(REG_LINE_INTERRUPT_VALUE_L, 224);
    ZXN_WRITE_REG(REG_INTERRUPT_STATUS_0, RI0_LINE);  /* Clear any old request. */
    ZXN_WRITE_REG(REG_INTERRUPT_ENABLE_0, RI0_LINE);
}

static uint32_t wait_for_frame(uint32_t last, uint8_t gap)
{
    uint32_t now;
    /* Take a coherent four-byte snapshot. If the frame has already
       arrived, use it straight away. Otherwise EI delays acceptance
       until after HALT, so an interrupt cannot slip between the two. */
    intrinsic_di();
    for (;;) {
        now = frame_clock;
        if (now - last >= gap) break;
        __asm__("ei\n\thalt\n\tdi");
    }
    intrinsic_ei();
    return now;
}

static void draw_menu(void)
{
    draw_player(" 12      FOXGLOVE LANE      ", "LINE 224    IM 2");
    at(2, 15, INK_CYAN);
    puts("Elapsed frames");
    at(18, 15, INK_CYAN);
    puts("Missed");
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

int main(void)
{
    uint32_t last = 0;
    uint8_t gap = 1, skip_held = 0, clear_held = 0;
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    init_audio();
    draw_menu();
    show_status();
    start_frame_clock();
    for (;;) {
        uint32_t now = wait_for_frame(last, gap);
        uint32_t delta = now - last;
        uint8_t skip = in_key_pressed(IN_KEY_SCANCODE_s);
        uint8_t clear = in_key_pressed(IN_KEY_SCANCODE_c);
        last = now;

        /* Start a new measurement once per press, even while paused. */
        if (clear && !clear_held) {
            elapsed_frames = missed_frames = 0;
        } else {
            elapsed_frames += delta;
            missed_frames += delta - 1;
        }
        clear_held = clear;

        /* S simulates a slow main loop. Wait four frames for the next
           update, letting the three intervening frames go by. */
        gap = skip && !skip_held ? 4 : 1;
        skip_held = skip;
        read_keys();
        if (!paused) tick();
        show_count(2, INK_WHITE, elapsed_frames);
        show_count(18, missed_frames ? INK_RED : INK_GREEN, missed_frames);
    }
}
