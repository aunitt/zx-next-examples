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

#include "dma.h"

/* Export the last sample for each method to the JNEXT debugger. */
uint8_t use_dma = 0;
uint8_t memcpy_ticks = 0;
uint8_t dma_ticks = 0;

#include "meter.h"

/* The world consists of 320 visible columns followed by 80 hidden ones.
   Each part has its own first column and wraps at its own width. */
uint16_t scroll_x = 0;
uint8_t strip_x = 0;

static void set_scroll(void)
{
    /* Only the visible part has a hardware offset, just like example 05. */
    ZXN_WRITE_REG(REG_LAYER_2_OFFSET_X, (uint8_t)scroll_x);
    ZXN_WRITE_REG(LAYER_2_X_MSB, scroll_x >> 8);
}

static void exchange_columns(void)
{
    static uint8_t saved[SCENE_HEIGHT];
    uint8_t old_screen = ZXN_READ_MMU2();
    uint8_t old_strip = ZXN_READ_MMU3();
    uint8_t *screen = (uint8_t *)(MMU2_BASE + (scroll_x % COLUMNS_PER_PAGE) * SCENE_HEIGHT);
    uint8_t *strip = (uint8_t *)(MMU3_BASE + (strip_x % COLUMNS_PER_PAGE) * SCENE_HEIGHT);

    /* Map one page from each part. In this mode a column is 256 consecutive
       bytes, so we can exchange two columns with three short copies. */
    ZXN_WRITE_MMU2(SCREEN_PAGE + scroll_x / COLUMNS_PER_PAGE);
    ZXN_WRITE_MMU3(STRIP_PAGE + strip_x / COLUMNS_PER_PAGE);
    if (use_dma) {
        dma_copy(saved, screen);
        dma_copy(screen, strip);
        dma_copy(strip, saved);
    } else {
        memcpy(saved, screen, SCENE_HEIGHT);
        memcpy(screen, strip, SCENE_HEIGHT);
        memcpy(strip, saved, SCENE_HEIGHT);
    }
    ZXN_WRITE_MMU3(old_strip);
    ZXN_WRITE_MMU2(old_screen);
}

/* Channel 0, timer mode, no interrupts. Divide the master clock by
   256 so even the slower exchange fits in a single 8-bit count. */
__sfr __banked __at 0x183b CTC0;
enum { CONTROL = 1, RESET_TIMER = 2, CONSTANT_FOLLOWS = 4, DIVIDE_256 = 32 };

static void swap_columns(void)
{
    uint8_t elapsed;

    CTC0 = CONTROL | RESET_TIMER | CONSTANT_FOLLOWS | DIVIDE_256;
    CTC0 = 0;  /* Time constant 0 means 256. Counting starts now. */
    exchange_columns();
    elapsed = (uint8_t)(0 - CTC0);  /* The CTC counts down. */
    CTC0 = CONTROL | RESET_TIMER;  /* Stop before updating the badges. */

    if (use_dma) dma_ticks = elapsed;
    else memcpy_ticks = elapsed;
}

static void walk(uint8_t held)
{
    if (held == RIGHT_HELD) {
        /* The old left edge will become the new right edge. Fill it first. */
        swap_columns();
        if (++scroll_x == SCENE_WIDTH) scroll_x = 0;
        if (++strip_x == STRIP_WIDTH) strip_x = 0;
        animate_fox(1);
    } else if (held == LEFT_HELD) {
        /* Undo those operations in reverse order, even halfway round a lap. */
        if (scroll_x == 0) scroll_x = SCENE_WIDTH;
        if (strip_x == 0) strip_x = STRIP_WIDTH;
        --scroll_x;
        --strip_x;
        swap_columns();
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

    /* Poll line 224 with maskable interrupts disabled as in 05. */
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    configure_joystick();
    ZXN_WRITE_REG(REG_LAYER_2_OFFSET_Y, 0);
    set_scroll();
    draw_scenery(LOOPING_SCENE);
    draw_strip();
    /* Two resets cover a channel still expecting a time constant. */
    CTC0 = CONTROL | RESET_TIMER;
    CTC0 = CONTROL | RESET_TIMER;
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
