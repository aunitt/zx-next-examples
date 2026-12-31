#include "scene.h"
#include "parallax.h"
#include "counters.h"

World world = {START_FOX, 0};
Parallax view = {0, 0};

static void setup_walk(void)
{
    setup_trail();
    load_sky_label();
    draw_actors(&world, 0);
    show_counters(0, 0, 0);
}

/* Called once per frame, just after the visible picture ends. */
static void walk_frame(void)
{
    uint8_t held, full_speed;
    int8_t step, camera_step, sky_step;

    held = read_controls();
    full_speed = in_key_pressed(IN_KEY_SCANCODE_SPACE) != 0;
#ifndef FIXED_SKY
    ZXN_WRITE_REG(REG_TILEMAP_CONTROL, in_key_pressed(IN_KEY_SCANCODE_t) ? 0 : SHOW_TILES);
#endif

    step = held == RIGHT_HELD ? 1 : held == LEFT_HELD ? -1 : 0;
    camera_step = move_fox(&world, step);

    /* Only camera movement scrolls the scenery. The trees follow
       every pixel. The mountains usually follow every other pixel. */
    sky_step = advance_layers(&view, camera_step, full_speed);
    scroll_by(sky_step, exchange_columns);
#ifdef FIXED_SKY
    prepare_forest(view.tile_x);
#else
    if (camera_step) set_tile_scroll(view.tile_x);
#endif

    animate_fox(step);
    draw_actors(&world, held);
    show_counters(world.camera, sky_x(&view), full_speed);

    /* The split edge belongs to the foreground, even on a frame
       when the mountains stand still. */
    if (camera_step) refresh_edge(world.camera, view.tile_x, camera_step);
}
