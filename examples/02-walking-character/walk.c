#include <arch/zxn.h>
#include <intrinsic.h>
#include <stdint.h>

#include "../../shared/fox_sprite.h"

enum { RIGHT = SCENE_WIDTH - FOX_SIZE, TURN_FRAMES = 10 };

uint16_t x;
int8_t direction = 1;
uint8_t pose;

int main(void)
{
    uint8_t pause = 0;

    /* z88dk emits the Z80 DI instruction to disable maskable interrupts.
       The display keeps running, so wait_for_frame() can read the current
       scanline to time the animation without an interrupt handler. */
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);  /* Run at 28 MHz. */
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    draw_scenery(STILL_SCENE);
    load_fox();
    show_fox(x, pose, direction);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM,
                  RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);

    for (;;) {
        wait_for_frame();
        if (pause) {
            --pause;
            continue;
        }
        x += direction;
        if (x == RIGHT || x == 0) {
            direction = -direction;
            pose = FRONT;
            pause = TURN_FRAMES - 1;  /* This refresh counts too. */
        } else {
            /* One pose every four pixels, counting from the last turn. */
            uint16_t distance = direction > 0 ? x : RIGHT - x;
            pose = (distance / 4) % WALK_POSES;
        }
        show_fox(x, pose, direction);
    }
}
