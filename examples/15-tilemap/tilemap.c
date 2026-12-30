#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <z80.h>

#include "../../shared/grouped_fox.h"
#include "../../shared/controls.h"
#include "../../shared/keycaps.h"
#include "../../shared/landscape.h"
#include "../../shared/column_scroll.h"
#include "tile_scroll.h"
#include "tiles.h"
#include "hardware.h"
#include "../../shared/sign.h"
#include "../../shared/readout.h"

/* NextReg $15 bit 6 puts low-numbered sprites on top, so the
   fox (slots 0 to 3) passes in front of the sign (slot 6). */
enum { LOW_SLOTS_ON_TOP = 0x40 };

World world = {CENTRE, 0};

static void draw_sprites(uint8_t held)
{
    int16_t x = screen_x(world.fox, world.camera);
    show_group(x - FOX_SIZE / 2, pose, direction);
    show_sign(screen_x(SIGN_X, world.camera));
    show_keycaps(PARTS, held & LEFT_HELD, held & RIGHT_HELD);
    show_number(FOX_SLOT, 35, FOX_LABEL, world.fox);
    show_number(CAMERA_SLOT, 221, CAM_LABEL, world.camera);
}

int main(void)
{
    intrinsic_di();
    ZXN_WRITE_REG(REG_TURBO_MODE, 3);
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    configure_joystick();
    ZXN_WRITE_REG(REG_LAYER_2_OFFSET_Y, 0);
    set_scroll();
    draw_scenery(BACKDROP_ONLY);
    draw_strip(BACKDROP_ONLY);
    setup_tilemap();
    configure_dma();
    use_dma = 1;
    load_group();
    load_keycaps();
    load_pattern(SIGN_PATTERN, sign_art);
    load_readout();
    draw_sprites(0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM,
                  LOW_SLOTS_ON_TOP | RSLS_LAYER_PRIORITY_SUL |
                  RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);

    for (;;) {
        uint8_t held;
        int8_t step, camera_step;
        wait_for_frame();
        held = read_controls();
        /* Hold T to look through the entire foreground as you walk. */
        ZXN_WRITE_REG(REG_TILEMAP_CONTROL, in_key_pressed(IN_KEY_SCANCODE_t) ? 0 : SHOW_TILES);

        step = held == RIGHT_HELD ? 1 : held == LEFT_HELD ? -1 : 0;
        camera_step = move_fox(&world, step);
        scroll_by(camera_step, exchange_columns);
        if (camera_step) set_tile_scroll();
        animate_fox(step);
        draw_sprites(held);

        if (camera_step) {
            /* Update tile RAM in the empty sky, after the frame boundary
               and before the first pine at display y=96. Raster line 0
               is display y=32. Check both bytes to exclude line 256. */
            while (ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_L) != 0 ||
                   ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_H) != 0) {}
            update_edge(map, tiles, world.camera, scroll_x, camera_step);
        }
    }
}
