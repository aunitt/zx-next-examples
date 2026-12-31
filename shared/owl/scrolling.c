#include <stdio.h>
#ifdef JUMPING
#include "jump.h"
Jump jump;
#define HOLD_OWL IN_KEY_SCANCODE_h
#else
#define HOLD_OWL IN_KEY_SCANCODE_SPACE
#endif
#include "../sunset/fixed_sky.h"
#include "wrap.h"
#include "blitter.h"
#include "plumage.h"

#ifdef BACKGROUND_MUSIC
#include "background.h"
#endif

#ifdef PICKUP
#include "../pickup/pickup.h"
#endif

#if defined(MOMENTUM) || defined(JUMPING)
#include "../walk/motion.h"
Motion motion;
#endif

#ifdef JUMPING
#ifdef FOUR_BIT_FOX
#define EXAMPLE "30"
#else
#define EXAMPLE "29"
#endif
#include "leap.h"
#elif defined(MOMENTUM)
#define EXAMPLE "28"

static int8_t walk(World *scene, int8_t input, uint8_t v_down)
{
    int8_t pixel = move_pixel(&motion, input, v_down);
    /* Advance one animation tick per pixel. Between pixels keep
       the current pose, including the zero-speed frame of a turn.
       At rest, resume the usual idle and blink clock. */
    if (pixel || (!motion.velocity && !input)) animate_fox(pixel);
    return move_fox(scene, pixel);
}

#include "meter.h"
#elif defined(FOOTSTEPS)
#define EXAMPLE "27"
#elif defined(PICKUP)
#define EXAMPLE "26"
#elif defined(BIRDSONG)
#define EXAMPLE "25"
#elif defined(AY_CHIME)
#define EXAMPLE "24"
#elif defined(BACKGROUND_MUSIC)
#define EXAMPLE "23"
#elif defined(SUNSET_BORDER)
#define EXAMPLE "22"
#elif defined(BANKED_FOX)
#define EXAMPLE "21"
#else
#define EXAMPLE "20"
#endif

uint16_t frame;
uint8_t pieces;
static Flight patch[2];

/* Keep the clean pixels at matching X,Y coordinates on the shadow
   screen. The mountains move, so take a fresh copy before each draw. */
static void save_patch(const Flight *part)
{
    uint32_t source = BANK_ADDRESS(FIRST_BANK) + (uint32_t)part->left * SCENE_HEIGHT + part->top;
    blit(source, SCENE_HEIGHT, part->left, part->top, part->width, HEIGHT, SHADOW);
}

static void fly(int8_t sky_step)
{
    Flight bird;
    uint8_t i;

    /* Restore at the OLD offset before a column can leave the screen.
       Otherwise a feather can go into the strip and return a lap later. */
    for (i = 0; i < pieces; ++i) restore_sky(&patch[i]);
    if (sky_step) {
        /* The column swap uses the same DMA engine in ordinary mode.
           Reset its physical addressing, dimensions and colour key. */
        configure_dma();
        scroll_by(sky_step, exchange_columns);
    }

    /* Example 29 gives Space to Pip. Hold H to freeze the owl. */
    if (!in_key_pressed(HOLD_OWL) && ++frame == PERIOD) frame = 0;
    position(&bird, frame);
    pieces = split_pose(patch, &bird, scroll_x);
    for (i = 0; i < pieces; ++i) {
        save_patch(&patch[i]);
        draw_owl(&patch[i]);
    }
}

int main(void)
{
    uint8_t held = 0, full_speed = 0;
    int8_t step, camera_step = 0;
    uint8_t version = ZXN_READ_REG(REG_VERSION);
    if (version < 0x33 || (version == 0x33 && ZXN_READ_REG(REG_SUB_VERSION) < 3)) {
        puts("Example " EXAMPLE " needs core 3.03.03\nfor the zxnDDMA blitter.");
        for (;;) {}
    }

    IO_LAYER_2_CONFIG = 0;
    ZXN_WRITE_REG(REG_TILEMAP_CONTROL, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, 0);
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, 0);
    prepare_sky();
#ifdef PICKUP
    setup_trail();
    load_pickup();
#else
    setup_walk();
#endif
#ifdef MOMENTUM
    load_meter();
#endif
    make_sky();
    ZXN_WRITE_REG(REG_LAYER_2_SHADOW_RAM_BANK, BACKUP_BANK);
    plumage();
    setup_copper();
#ifdef BACKGROUND_MUSIC
    start_background_music();
    next_frame();
#else
    wait_for_frame();
#endif
#ifdef SUNSET_BORDER
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, NIGHT);
#else
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, stops[INTERVALS].rgb >> 1);
#endif
    ZXN_WRITE_REG(REG_COPPER_CONTROL_H, RCCH_COPPER_RUN_VBI);
    for (;;) {
        /* As in 18, reset the tilemap to the stationary sky. The
           Copper will switch it to the scrolling forest at row 120. */
        set_tile_scroll(0);
        ZXN_WRITE_REG(REG_TILE_DEFINITIONS_BASE_ADDRESS, 0);
        ZXN_WRITE_REG(REG_TILEMAP_CONTROL, SKY_TILES);
        ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, FLAGS | RSLS_LAYER_PRIORITY_SLU);
        IO_LAYER_2_CONFIG = in_key_pressed(IN_KEY_SCANCODE_m) ? 0 : IL2C_SHOW_LAYER_2;
        prepare_forest(view.tile_x);
        draw_actors(&world, held);
#ifdef FOOTSTEPS
        check_paws(pose, screen_x(world.fox, world.camera));
#endif
#ifdef PICKUP
        show_pickup(&world);
#else
        show_counters(world.camera, sky_x(&view), full_speed);
#endif

#ifdef BACKGROUND_MUSIC
#ifdef BIRDSONG
        start_bird_frame();
#endif
#ifdef MOMENTUM
        /* Fill the first 80 scanlines of sound before redrawing the
           meter. At 60 Hz the beam can wrap during a mode change. */
        show_meter();
#endif
        wait_for_sky();
#ifdef BIRDSONG
        finish_bird_frame();
#endif
        if (camera_step) update_edge(map, tiles, world.camera, view.tile_x, camera_step);
        wait_for_foothills();
        check_audio_keys();
#else
        if (camera_step) refresh_edge(world.camera, view.tile_x, camera_step);

        /* Wait until the beam has passed the foothills, even with no
           owl to draw. Below FOREST_Y every Layer 2 column is alike. */
        while (ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_L) != FOREST_Y - TOP_BORDER) {}
#endif

        held = read_controls();
        step = held == RIGHT_HELD ? 1 : held == LEFT_HELD ? -1 : 0;
#ifdef JUMPING
        camera_step = leap(&world, step);
#elif defined(MOMENTUM)
        camera_step = walk(&world, step, in_key_pressed(IN_KEY_SCANCODE_v) != 0);
#else
        camera_step = move_fox(&world, step);
        animate_fox(step);
#endif
        full_speed = in_key_pressed(IN_KEY_SCANCODE_f) != 0;
        fly(advance_layers(&view, camera_step, full_speed));
#ifdef BACKGROUND_MUSIC
        next_frame();
#else
        wait_for_frame();
#endif
    }
}
