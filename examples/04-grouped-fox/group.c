#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <z80.h>

#include "../../shared/grouped_fox.h"
#include "../../shared/movement.h"
#include "../../shared/keycaps.h"

int main(void)
{
    uint8_t held;

    /* We poll the scanline and read the controls directly, as in 03. */
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);  /* 28 MHz */
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    configure_joystick();
    draw_scenery(STILL_SCENE);
    load_group();
    load_keycaps();

    show_group(x, pose, direction);
    show_keycaps(PARTS, 0, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM,
                  RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);

    for (;;) {
        wait_for_frame();
        held = read_controls();
        update_player(held);
        show_group(x, pose, direction);
        show_keycaps(PARTS, held & LEFT_HELD, held & RIGHT_HELD);
    }
}
