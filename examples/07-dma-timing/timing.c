#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <string.h>
#include <z80.h>

#include "../../shared/grouped_fox.h"
#include "../../shared/controls.h"
#include "../../shared/keycaps.h"
#include "../../shared/landscape.h"

#include "../../shared/ctc.h"
#include "../../shared/column_scroll.h"

/* Export the last sample for each method to the JNEXT debugger. */
uint8_t memcpy_ticks = 0;
uint8_t dma_ticks = 0;

#include "meter.h"

static void swap_columns(void)
{
    uint8_t elapsed;

    ctc_start();
    exchange_columns();
    elapsed = ctc_stop();

    if (use_dma) dma_ticks = elapsed;
    else memcpy_ticks = elapsed;
}

static void walk(uint8_t held)
{
    int8_t step = held == RIGHT_HELD ? 1 : held == LEFT_HELD ? -1 : 0;
    scroll_by(step, swap_columns);
    animate_fox(step);
}

int main(void)
{
    uint8_t held;

    /* Poll line 224 with maskable interrupts disabled as in 05. */
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    configure_joystick();
    ZXN_WRITE_REG(REG_LAYER_2_OFFSET_Y, 0);
    set_scroll();
    draw_scenery(LOOPING_SCENE);
    draw_strip(LOOPING_SCENE);
    ctc_init();
    configure_dma();
    load_group();
    load_keycaps();
    load_meter();
    show_meter();
    show_group(FOX_X, pose, direction);
    show_keycaps(PARTS, 0, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM,
                  RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);

    for (;;) {
        wait_for_frame();
        if (in_key_pressed(IN_KEY_SCANCODE_m)) use_dma = 0;
        else if (in_key_pressed(IN_KEY_SCANCODE_d)) use_dma = 1;
        held = read_controls();
        walk(held);
        show_group(FOX_X, pose, direction);
        show_keycaps(PARTS, held & LEFT_HELD, held & RIGHT_HELD);
        show_meter();
    }
}
