#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <z80.h>

#include "../../shared/fox_sprite.h"
#include "../../shared/movement.h"
#include "../../shared/keycaps.h"

int main(void)
{
    uint8_t held;

    /* z88dk emits the Z80 DI instruction to disable maskable interrupts.
       The display keeps running, so wait_for_frame() can still read the
       current scanline. read_controls() reads the keyboard and joystick
       directly, so we don't rely on the ROM to scan the keys each frame. */
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);  /* 28 MHz */
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    configure_joystick();
    draw_scenery(STILL_SCENE);
    load_fox();
    load_keycaps();
    show_fox(x, pose, direction);
    show_keycaps(1, 0, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM,
                  RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);

    for (;;) {
        wait_for_frame();
        held = read_controls();
        update_player(held);
        show_fox(x, pose, direction);
        show_keycaps(1, held & LEFT_HELD, held & RIGHT_HELD);
    }
}
