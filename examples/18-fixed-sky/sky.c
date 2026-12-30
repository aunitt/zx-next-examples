#include "../../shared/sunset/fixed_sky.h"

int main(void)
{
    /* Building the sky takes several frames. FIXED_SKY leaves the
       layers off in the shared setup so we can reveal them together. */
    IO_LAYER_2_CONFIG = 0;
    ZXN_WRITE_REG(REG_TILEMAP_CONTROL, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, 0);
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, 0);
    prepare_sky();
    setup_walk();
    make_sky();
    setup_copper();

    wait_for_frame();
    /* Continue the golden horizon behind the trees while M is held. */
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, stops[INTERVALS].rgb >> 1);
    ZXN_WRITE_REG(REG_COPPER_CONTROL_H, RCCH_COPPER_RUN_VBI);
    for (;;) {
        /* Begin the next picture with the mountains in front of the
           stationary sky. Tile definition addresses count from bank 5. */
        set_tile_scroll(0);
        ZXN_WRITE_REG(REG_TILE_DEFINITIONS_BASE_ADDRESS, 0);
        ZXN_WRITE_REG(REG_TILEMAP_CONTROL, SKY_TILES);
        ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, FLAGS | RSLS_LAYER_PRIORITY_SLU);
        IO_LAYER_2_CONFIG = in_key_pressed(IN_KEY_SCANCODE_m) ? 0 : IL2C_SHOW_LAYER_2;
        walk_frame();
        wait_for_frame();
    }
}
