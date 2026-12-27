#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <z80.h>

#include "../../shared/grouped_fox.h"
#include "../../shared/controls.h"
#include "../../shared/keycaps.h"

enum { FOX_X = (SCENE_WIDTH - FOX_SIZE) / 2, LAYER_2_X_MSB = 0x71 };

/* Which column of the bitmap appears at the left edge of the screen? */
uint16_t scroll_x = 0;

static void set_scroll(void)
{
    /* 320 columns need nine bits. At 256 the low byte goes back to zero
       and bit 0 of NextReg $71 becomes one. */
    ZXN_WRITE_REG(REG_LAYER_2_OFFSET_X, (uint8_t)scroll_x);
    ZXN_WRITE_REG(LAYER_2_X_MSB, scroll_x >> 8);
}

static void walk(uint8_t held)
{
    /* A step to the right brings the next column to the left edge,
       so the scenery moves left. Both keys together mean stand still. */
    if (held == RIGHT_HELD) {
        if (++scroll_x == SCENE_WIDTH) scroll_x = 0;
        animate_fox(1);
    } else if (held == LEFT_HELD) {
        if (scroll_x == 0) scroll_x = SCENE_WIDTH;
        --scroll_x;
        animate_fox(-1);
    } else {
        animate_fox(0);
        return;
    }
    set_scroll();
}

int main(void)
{
    uint8_t held;

    /* Poll the raster as in 04. The video hardware keeps running with
       maskable interrupts disabled. */
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);  /* 28 MHz */
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    configure_joystick();
    ZXN_WRITE_REG(REG_LAYER_2_OFFSET_Y, 0);
    set_scroll();
    draw_scenery(LOOPING_SCENE);
    load_group();
    load_keycaps();
    show_group(FOX_X, pose, direction);
    show_keycaps(PARTS, 0, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM,
                  RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);

    for (;;) {
        wait_for_frame();
        held = read_controls();
        walk(held);
        show_group(FOX_X, pose, direction);
        show_keycaps(PARTS, held & LEFT_HELD, held & RIGHT_HELD);
    }
}
