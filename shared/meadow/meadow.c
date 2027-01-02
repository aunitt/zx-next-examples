#include <stdio.h>
#include "jump.h"
Jump jump;
#include "../sunset/fixed_sky.h"
#include "../owl/background.h"
#include "../pickup/pickup.h"
#include "../walk/motion.h"
Motion motion;
#ifdef FALLEN_LOG
#include "log.h"
#include "log_sprite.h"
#endif
#include "leap.h"
#ifdef POSITIONAL_BIRD
#include "wren.h"
#endif
#ifdef FERRY
#include "ferry.h"
#endif

Meadow meadow;
#ifdef FARE
#include "speech.h"
#endif
#ifdef WOODLAND
#include "wood.h"
#endif
#ifdef TALL_WOOD
#include "canopy.h"
#endif

static void load_meadow(void)
{
    /* Sprite palette group 3 starts as a copy of group 2. Only change
       the three skin colours, keeping the leaf, stem and glints. */
    static const uint8_t green[] = {0x50, 0x9c, 0xdc};
    static const uint8_t slash[] = {1,1,2,4,8,8};
    uint8_t i;
    load_pickup();  /* Leaves sprite palette 0 selected. */
    ZXN_WRITE_REG(REG_PALETTE_INDEX, (FRUIT_PALETTE + 1) * 16 + 1);
    for (i = 0; i < sizeof fruit_colours; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, fruit_colours[i]);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, (FRUIT_PALETTE + 1) * 16 + 2);
    for (i = 0; i < sizeof green; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, green[i]);
    load_glyph(SLASH_PATTERN, slash, 10, 8);
}

static void show_meadow(void)
{
    static const uint8_t label[] = {
        A_PATTERN, P_LETTER, P_LETTER, L_PATTERN, E_PATTERN, S_PATTERN
    };
    uint8_t i;
    if (gather(&meadow, world.fox, pixels_up(&jump), in_key_pressed(IN_KEY_SCANCODE_r) != 0))
        chime_requested = 1;

    for (i = 0; i < APPLE_COUNT; ++i)
        draw_item(sprite_x(apple_x[i], world.camera), &meadow.apples[i], i);

    for (i = 0; i < sizeof label; ++i)
        show_glyph(SCORE_SLOT + i, 204 + 10 * i, label[i]);
    show_glyph(SCORE_SLOT + 6, 270, DIGIT_0 + meadow.count);
    show_glyph(SCORE_SLOT + 7, 280, SLASH_PATTERN);
    show_glyph(SCORE_SLOT + 8, 290, DIGIT_0 + APPLE_COUNT);
}

#ifdef BANKED_PROPS
/* While Pip's bank is still visible, finish the other sprite uploads
   in their original order. Only read the banked drawings here. */
static void load_props(void)
{
    load_keycaps();
    load_pattern(SIGN_PATTERN, sign_art);
    load_readout();
    load_meadow();
    load_log();
#ifdef POSITIONAL_BIRD
    load_wren();
#endif
}
#endif

int main(void)
{
    uint8_t held = 0;
#ifdef WOODLAND
    uint8_t trip = WALKING;
#else
    uint8_t full_speed;
#endif
    int8_t step, camera_step = 0;

    IO_LAYER_2_CONFIG = 0;
    ZXN_WRITE_REG(REG_TILEMAP_CONTROL, 0);
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, 0);
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, 0);
    prepare_sky();
    setup_trail();
#ifndef BANKED_PROPS
    load_meadow();
#ifdef FALLEN_LOG
    load_log();
#endif
#endif
#ifdef WOODLAND
    prepare_wood();
#endif
    make_sky();
#ifdef TALL_WOOD
    memcpy(SAVED_SKY, map, SKY_BYTES);
#endif
#ifdef RIVERBANK
    select_patterns(0);
    load_panels();
#ifdef FERRY
    load_ferry();
#ifdef FARE
    load_speech();
#endif
#endif
#endif
    setup_copper();
    start_background_music();
    next_frame();
    ZXN_WRITE_REG(REG_FALLBACK_COLOR, NIGHT);
    ZXN_WRITE_REG(REG_COPPER_CONTROL_H, RCCH_COPPER_RUN_VBI);
    for (;;) {
#ifdef TALL_WOOD
        if (in_wood) {
            set_tile_scroll(view.tile_x);
            ZXN_WRITE_REG(REG_TILE_DEFINITIONS_BASE_ADDRESS, CANOPY_ART);
            ZXN_WRITE_REG(REG_TILEMAP_CONTROL, in_key_pressed(IN_KEY_SCANCODE_t) ? 0 : SHOW_TILES);
            ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, FLAGS | RSLS_LAYER_PRIORITY_SUL);
        } else
#endif
        {
            /* The Copper switches to the path at row 120 in both cases. */
            set_tile_scroll(0);
            ZXN_WRITE_REG(REG_TILE_DEFINITIONS_BASE_ADDRESS, 0);
            ZXN_WRITE_REG(REG_TILEMAP_CONTROL, SKY_TILES);
            ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM, FLAGS | RSLS_LAYER_PRIORITY_SLU);
        }
        IO_LAYER_2_CONFIG = in_key_pressed(IN_KEY_SCANCODE_m) ? 0 : IL2C_SHOW_LAYER_2;
        prepare_forest(view.tile_x);
#ifdef POSITIONAL_BIRD
        /* Two DAC writes per sample. Finish the first batch before
           line zero, then use the sky time to draw the sprites. */
        start_bird_frame();
        show_wren();
#endif
        draw_actors(&world, held);
        check_paws(pose, screen_x(world.fox, world.camera));
        show_jump(&world);
#ifdef FALLEN_LOG
        show_log(world.camera);
#endif

#ifndef POSITIONAL_BIRD
        /* Give the first 80 scanlines of bird audio priority over
           updating the apples and score further down the picture. */
        start_bird_frame();
#endif
        show_meadow();
#ifdef FINITE_LANE
        /* The old foreground has finished at line 224. Update its edge
           now, before filling the rest of the Copper audio. Waiting for
           that audio first can miss the first pines at raster line 88. */
#ifdef WOODLAND
#ifdef RIVERBANK
        if (trip == ARRIVING) select_patterns(world.camera);
#endif
        if (trip == ARRIVING) refill_map();
#endif
        if (camera_step) {
            uint8_t previous = ZXN_READ_MMU2();
            ZXN_WRITE_MMU2(LANE_PAGE);
            update_edge(map, tiles, world.camera, view.tile_x, camera_step);
            ZXN_WRITE_MMU2(previous);
        }
#endif
#ifdef FERRY
        show_ferry();
#endif
        wait_for_sky();
        finish_bird_frame();
#ifdef RIVERBANK
        update_water();
#endif
#ifndef FINITE_LANE
        if (camera_step) update_edge(map, tiles, world.camera, view.tile_x, camera_step);
#endif
        wait_for_foothills();
#ifdef RIVERBANK
        path_border(world.camera);
#endif
        check_audio_keys();
        held = read_controls();
        step = held == RIGHT_HELD ? 1 : held == LEFT_HELD ? -1 : 0;
#ifdef WOODLAND
        trip = travel();
        camera_step = trip ? 0 : leap(&world, step);
#ifdef RIVERBANK
        /* Only common tiles are visible as we leave the clearing.
           Change the unused patterns now, away from the DAC refill. */
        if (camera_step && world.camera - camera_step == CLEARING)
            select_patterns(world.camera);
#endif
        follow_lane(camera_step);
        uint16_t camera = trip == ARRIVING ? stops_along_lane[destination].camera : world.camera;
        shade_border(camera);
#ifdef TALL_WOOD
        prepare_canopy(camera, trip, camera_step);
#endif
        next_frame();
        if (trip == ARRIVING) arrive();
#ifdef FARE
        /* Line 224 leaves the palette ports free until the sky starts. */
        show_speech();
#endif
#ifdef RIVERBANK
        /* The last row of water is now safely behind the beam. */
        finish_scroll();
#endif
#else
        camera_step = leap(&world, step);
        full_speed = in_key_pressed(IN_KEY_SCANCODE_f) != 0;
        scroll_by(advance_layers(&view, camera_step, full_speed), exchange_columns);
        next_frame();
#endif
    }
}
