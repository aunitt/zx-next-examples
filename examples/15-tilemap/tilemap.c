#include "../../shared/tilemap/scene.h"

World world = {CENTRE, 0};

static void draw_sprites(uint8_t held)
{
    draw_actors(&world, held);
    show_number(FOX_SLOT, 35, FOX_LABEL, world.fox);
    show_number(CAMERA_SLOT, 221, CAM_LABEL, world.camera);
}

int main(void)
{
    setup_trail();
    draw_sprites(0);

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
        if (camera_step) set_tile_scroll(scroll_x);
        animate_fox(step);
        draw_sprites(held);

        if (camera_step) refresh_edge(world.camera, scroll_x, camera_step);
    }
}
