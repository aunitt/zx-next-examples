/* The Copper gives both margins the same colour. Let them follow
   the proportion of woodland in view. Record the colour bytes once
   as we emit the sky bands, skipping the interleaved DAC samples. */
enum { BANDS = SKY_CHANGES + 2, SHADES = 8 };
static uint16_t ink_address[BANDS];
#ifdef UNDERGROWTH
#include "border_choice.h"
static uint8_t fade[2 * SHADES + 1][BANDS];
#else
static uint8_t fade[SHADES + 1][BANDS];
#endif

static uint8_t blend(uint8_t a, uint8_t b, uint8_t step)
{
    return (a * (SHADES - step) + b * step + SHADES/2) / SHADES;
}

static inline uint8_t fade_ink(uint8_t from, uint8_t to, uint8_t step)
{
    uint8_t red = blend(from >> 5, to >> 5, step);
    uint8_t green = blend((from >> 2) & 7, (to >> 2) & 7, step);
    uint8_t blue = blend(from & 3, to & 3, step);
    return (red << 5) | (green << 2) | blue;
}

static void sky_border_at(uint16_t line, uint8_t colour)
{
    /* Canopy, distant trunks, sunset gaps, shrubs, then the two
       bands above raster line zero. The path keeps its usual colours. */
    static const uint8_t wood[BANDS] = {
        0x09,0x09,0x2d,0x2d,0x4e,0x4e,0x6e,0x6e,
        0xb7,0xb7,0xba,0x6e,0x4e,0x4e, 0x05,0x09
    };
    static uint8_t i;
    border_at(line, colour);
    ink_address[i] = copper_bytes - 1;
    for (uint8_t s = 0; s <= SHADES; ++s) {
        fade[s][i] = fade_ink(colour, wood[i], s);
#ifdef UNDERGROWTH
        if (s) fade[SHADES + s][i] = fade_ink(colour, NIGHT, s);
#endif
    }
    ++i;
}

static void shade_border(uint16_t camera)
{
    static uint8_t previous;
    /* The first tall oak enters around camera 1024. Fade over
       768 pixels, rounding to the nearest of eight 96-pixel steps. */
#ifdef RIVERBANK
    /* Reverse the border fade as the mirrored canopy opens. */
    if (camera > CLEARING - 768)
        camera = camera >= CLEARING ? 0 : 1024 + CLEARING - camera;
#endif
    uint8_t step = camera <= 1024 ? 0 : camera >= 1792 ? SHADES :
                   (camera - 1024 + 48) / 96;
#ifdef UNDERGROWTH
    step = choose_border(step);
    /* Extend the last sky band down to the solid purple verge. */
    ridge_ink = step > SHADES ? fade[step][SKY_CHANGES - 1] : RIDGE;
#endif
    if (step == previous) return;
    for (uint8_t i = 0; i < BANDS; ++i) {
        seek_copper(ink_address[i]);
        ZXN_NEXTREGA(REG_COPPER_DATA, fade[step][i]);
    }
    previous = step;
}
