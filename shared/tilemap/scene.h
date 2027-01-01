#include <arch/zxn.h>
#include <input.h>
#include <intrinsic.h>
#include <stdint.h>
#include <z80.h>

#include "../grouped_fox.h"
#include "../controls.h"
#include "../keycaps.h"
#include "../landscape.h"
#include "../column_scroll.h"
#ifdef FINITE_LANE
#define LANE_WINDOW MMU2_BASE
#endif
#include "tile_scroll.h"
#ifdef RIVERBANK
enum { EMPTY = 0, FOREST_ROW = 19, PATH_ROW = GROUND / CELL };
#else
#include "tiles.h"
#endif
#include "hardware.h"
#include "../sign.h"
#include "../readout.h"

/* NextReg $15 bit 6 puts low-numbered sprites on top, so the
   fox (slots 0 to 3) passes in front of the sign (slot 6). */
enum { LOW_SLOTS_ON_TOP = 0x40 };

/* The tiled trail, Layer 2 backdrop and sprites from Example 15.
   The main loop decides how far to scroll each layer. */
static void setup_trail(void)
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
    /* In Example 38 load_group already uploaded these while bank 18
       was visible, along with the fruit, puffs and fallen log. */
#ifndef BANKED_PROPS
    load_keycaps();
    load_pattern(SIGN_PATTERN, sign_art);
    load_readout();
#endif
#ifndef FIXED_SKY
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM,
                  LOW_SLOTS_ON_TOP | RSLS_LAYER_PRIORITY_SUL |
                  RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);
#endif
}

static void draw_actors(const World *world, uint8_t held)
{
    int16_t x = screen_x(world->fox, world->camera);
    show_group(x - FOX_SIZE / 2, pose, direction);
    show_sign(sprite_x(SIGN_X, world->camera));
    show_keycaps(PARTS, held & LEFT_HELD, held & RIGHT_HELD);
}

static void refresh_edge(uint16_t camera, uint16_t tile_x, int8_t camera_step)
{
    /* Update the foreground tiles while the sky is visible, after
       the frame boundary and before the first pine. Raster line 0
       is display y=32. Check both bytes to exclude line 256. */
    while (ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_L) != 0 ||
           ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_H) != 0) {}
    update_edge(map, tiles, camera, tile_x, camera_step);
}
