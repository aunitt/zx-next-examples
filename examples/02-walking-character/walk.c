#include <arch/zxn.h>
#include <intrinsic.h>
#include <stdint.h>

#include "fox.h"
#include "scenery.h"

enum {
    SIZE = 16 * 4, RIGHT = 320 - SIZE,
    WALK_POSES = 8, TURN = 8, TURN_FRAMES = 10,
    MIRROR_X = 0x08, VISIBLE = 0x80, EXTENDED = 0x40,
    SCALE_4X = (2 << 3) | (2 << 1)
};

uint16_t x;
int8_t direction = 1;
uint8_t pose;

static void load_fox(void)
{
    uint16_t i;
    uint8_t slot;

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 1);
    for (i = 0; i < sizeof fox_colours; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, fox_colours[i]);
    ZXN_WRITE_REG(REG_SPRITE_TRANSPARENCY_INDEX, 0);

    for (slot = 0; slot <= TURN; ++slot) {
        IO_SPRITE_SLOT = slot;
        for (i = 0; i < 256; ++i)
            IO_SPRITE_PATTERN = fox[slot][i] - '0';
    }
}

static void show_fox(void)
{
    /* One visible sprite. Change its pattern number and mirror flag in place. */
    IO_SPRITE_SLOT = 0;
    IO_SPRITE_ATTRIBUTE = (uint8_t)x;
    IO_SPRITE_ATTRIBUTE = (uint8_t)(GROUND - SIZE);
    IO_SPRITE_ATTRIBUTE = (x >> 8) | (direction < 0 && pose != TURN ? MIRROR_X : 0);
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | pose;
    IO_SPRITE_ATTRIBUTE = SCALE_4X;
}

static void wait_for_frame(void)
{
    IO_NEXTREG_REG = REG_ACTIVE_VIDEO_LINE_L;
    while (IO_NEXTREG_DAT == 224) {}
    while (IO_NEXTREG_DAT != 224) {}
}

int main(void)
{
    uint8_t pause = 0;
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);  /* Run at 28 MHz. */
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    draw_scenery();
    load_fox();
    show_fox();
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
            pose = TURN;
            pause = TURN_FRAMES - 1;  /* This refresh counts too. */
        } else {
            /* One pose every four pixels, counting from the last turn. */
            uint16_t distance = direction > 0 ? x : RIGHT - x;
            pose = (distance / 4) % WALK_POSES;
        }
        show_fox();
    }
}
