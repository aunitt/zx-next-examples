#include "../../shared/foxglove_display.h"
#include "../../shared/line_interrupt.h"
#include "../../shared/frame_counters.h"
#include "../../shared/music_clock.h"

/* The timer owns playback. No drawing, keyboard scanning or waiting
   in the handler. The AY keeps sounding between ticks. */
volatile uint32_t music_ticks;

IM2_DEFINE_ISR(music_isr)
{
    if (!paused) {
        tick();
        ++music_ticks;
    }
}

static void draw_menu(void)
{
    draw_player(" 13      FOXGLOVE LANE      ", "CTC 1   50 Hz target");
    at(2, 15, INK_CYAN);
    puts("Frames    AY ticks  Missed");
    draw_controls();
}

int main(void)
{
    uint32_t last = 0;
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    init_audio();
    draw_menu();
    show_status();
    start_frame_clock();
    im2_install_isr(CTC1_VECTOR, music_isr);
    start_music_clock();

    for (;;) {
        uint32_t now = wait_for_frame(last, gap);
        uint8_t keys = pressed_keys();
        uint8_t clear = update_counters(now - last);
        uint32_t ticks;
        last = now;

        /* Keep key changes (including silencing the AY on pause) and
           the snapshot together. A timer tick cannot split either. */
        intrinsic_di();
        apply_keys(keys);
        if (clear) music_ticks = 0;
        ticks = music_ticks;
        snapshot_player();
        intrinsic_ei();

        draw_changes(keys);
        show_count(2, INK_WHITE, elapsed_frames);
        show_count(12, INK_YELLOW, ticks);
        show_count(22, missed_frames ? INK_RED : INK_GREEN, missed_frames);
    }
}
