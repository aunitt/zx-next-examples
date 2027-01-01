/* One RRRGGGBB colour per band. The same colour appears on both
   sides, so aim partway down the mountains. The bands
   stay still as the scenery scrolls. */
enum { NIGHT = 0x25, RIDGE = 0x65, TREES = 0x45, BORDER_INK = 16 };
static const struct {
    uint8_t y, colour;
} sky_bands[] = {
    { 35, 0x66}, { 41, 0x86}, { 46, 0xa6}, { 51, 0xaa},
    { 57, 0xca}, { 62, 0xea}, { 68, 0xee}, { 76, 0xed},
    { 84, 0xf1}, { 90, 0xd1}, { 98, 0xad}, {103, 0x8a},
    {114, 0x85}, {119, RIDGE}
};

enum {
    SKY_CHANGES = sizeof sky_bands / sizeof sky_bands[0],
    /* Each band inserts a WAIT and MOVE before the forest patch. */
    BORDER_WORDS = SKY_CHANGES * 2
};

static void border_at(uint16_t line, uint8_t colour)
{
    /* Change colour after the right margin of the previous line. */
    emit(CU_WAIT(line - 1, HBLANK));
    move(REG_FALLBACK_COLOR, colour);
}

#ifdef WOODLAND
#include "shade.h"
#else
#define sky_border_at border_at
#endif

/* Merge with the palette changes in beam order. The first 32 picture
   rows belong at the end of the list, after the bottom of the scene. */
static uint8_t border_until(uint8_t band, uint8_t y)
{
    while (band < SKY_CHANGES && sky_bands[band].y <= y) {
        sky_border_at(sky_bands[band].y - TOP_BORDER, sky_bands[band].colour);
        ++band;
    }
    return band;
}

/* With M held, the transparent gaps between the pines also reveal
   the fallback colour. Keep the original gold there for contrast. */
static void forest_border(uint8_t tiles)
{
    uint8_t hidden = in_key_pressed(IN_KEY_SCANCODE_m) != 0;
    uint8_t gold = stops[INTERVALS].rgb >> 1;
#ifdef UNDERGROWTH
    move(REG_FALLBACK_COLOR, hidden ? gold : ridge_ink);
#else
    move(REG_FALLBACK_COLOR, hidden ? gold : RIDGE);
#endif
    /* Start at the solid forest tile beneath the trunks. Above it
       the gaps between pines still show the ridge as we scroll. */
    border_at(FOREST_ROW * CELL - TOP_BORDER, hidden ? gold : TREES);
    /* Carry the pines through the uneven verge. Row 164 is the first
       solid meadow row. T hides the tiles, so turn off the ULA too
       in that case to reveal the mountains behind them. */
    emit(CU_WAIT(164 - TOP_BORDER - 1, HBLANK));
#ifdef RIVERBANK
    /* ULA paper would also cover the river wherever the tiles are
       transparent. Keep it off and colour the margins directly. */
    move(REG_FALLBACK_COLOR, tiles ? dusk[MEADOW] >> 1 : NIGHT);
#else
    move(REG_ULA_CONTROL, tiles ? 0 : RUC_DISABLE_ULA_OUTPUT);
#endif
}

/* Raster line zero is picture row 32. Rows 0 to 31 use the last
   32 line numbers, which depend on the machine and refresh rate.
   Sample a complete run of lines with bit 8 set, once at startup. */
static uint16_t frame_lines(void)
{
    uint8_t last = 0;
    while (ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_H)) {}
    while (!ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_H)) {}
    while (ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_H)) {
        uint8_t low = ZXN_READ_REG(REG_ACTIVE_VIDEO_LINE_L);
        if (low > last) last = low;
    }
    return 256 + last + 1;
}

/* The fallback has only two blue bits. For the path and dark soil,
   use the same nine-bit colours as the tiles. zx_border(INK_BLACK)
   selects ULA paper zero, entry 16, for the surrounding border. */
static void path_at(uint16_t y, uint8_t ink)
{
    emit(CU_WAIT(y - TOP_BORDER - 1, HBLANK));
#ifdef RIVERBANK
    move(REG_FALLBACK_COLOR, dusk[ink] >> 1);
#else
    paint(BORDER_INK, dusk[ink]);
#endif
}

static void finish_border(void)
{
    uint16_t height = frame_lines();
    uint16_t top = height - TOP_BORDER;
#ifdef BIRDSONG
    /* The DAC list must cover exactly the same raster as the border. */
    init_bird(height);
#endif
#ifndef RIVERBANK
    move(REG_PALETTE_CONTROL, RPC_SELECT_ULA_PALETTE_0);
    paint(BORDER_INK, dusk[MEADOW]);
#endif
    path_at(GROUND, RIM);
#ifdef RIVERBANK
    for (uint8_t i = 0; i < PATH_HEIGHT; ++i) {
        /* The beam is safely inside the picture. Set the right edge,
           then restore the next left edge after the visible line. */
        emit(CU_WAIT(PATH_LINE + i, MID_LINE));
        right_slot[i] = copper_bytes + 1;
        move(REG_FALLBACK_COLOR, path_colour(i));
        emit(CU_WAIT(PATH_LINE + i, HBLANK));
        move(REG_FALLBACK_COLOR, path_colour(i + 1));
    }
#else
    /* T hides the path and exposes Layer 2’s dark band at row 192. */
    move(REG_FALLBACK_COLOR, NIGHT);
    path_at(GROUND + 2u, HIGHLIGHT);
    path_at(GROUND + 6u, PATH);
    path_at(GROUND + 18u, SHADE);
#endif
    path_at(GROUND + 35u, GRASS);
#ifndef RIVERBANK
    move(REG_PALETTE_CONTROL, RPC_SELECT_TILEMAP_PALETTE_1);
#endif

    /* The 50 Hz HDMI window includes 16 rows above the picture.
       Switch back to the night colour before the first of those rows. */
    emit(CU_WAIT(top - 16 - 1, HBLANK));
#ifdef RIVERBANK
    move(REG_FALLBACK_COLOR, NIGHT);
#else
    move(REG_ULA_CONTROL, RUC_DISABLE_ULA_OUTPUT);
#endif
    sky_border_at(top + 8, 0x45);
    sky_border_at(top + 24, 0x65);
}
