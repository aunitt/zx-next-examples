#include "../../shared/foxglove_display.h"
#include "../../shared/frame.h"

static void draw_menu(void)
{
    draw_player(" 10      FOXGLOVE LANE      ", "AY 0    THREE VOICES");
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

int main(void)
{
    /* Poll the raster and keyboard as in 08 and 09. */
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    init_audio();
    draw_menu();
    show_status();
    for (;;) {
        uint8_t keys;
        wait_for_frame();
        keys = pressed_keys();
        apply_keys(keys);
        if (!paused) tick();
        snapshot_player();
        draw_changes(keys);
    }
}
