#include "../../shared/foxglove_display.h"
#include "../../shared/line_interrupt.h"
#include "../../shared/frame_counters.h"

static void draw_menu(void)
{
    draw_player(" 12      FOXGLOVE LANE      ", "LINE 224    IM 2");
    at(2, 15, INK_CYAN);
    puts("Elapsed frames");
    at(18, 15, INK_CYAN);
    puts("Missed");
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
    for (;;) {
        uint32_t now = wait_for_frame(last, gap);
        uint8_t keys = pressed_keys();
        update_counters(now - last);
        last = now;
        apply_keys(keys);
        if (!paused) tick();
        snapshot_player();
        draw_changes(keys);
        show_count(2, INK_WHITE, elapsed_frames);
        show_count(18, missed_frames ? INK_RED : INK_GREEN, missed_frames);
    }
}
