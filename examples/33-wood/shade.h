/* The Copper gives both margins the same colour. Let them follow
   the proportion of woodland in view. Record the colour bytes once
   as we emit the sky bands, skipping the interleaved DAC samples. */
enum { BANDS = SKY_CHANGES + 2, SHADES = 8 };
static uint16_t ink_address[BANDS];
static uint8_t fade[SHADES + 1][BANDS];

static uint8_t blend(uint8_t a, uint8_t b, uint8_t step)
{
    return (a * (SHADES - step) + b * step + SHADES/2) / SHADES;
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
        uint8_t red = blend(colour >> 5, wood[i] >> 5, s);
        uint8_t green = blend((colour >> 2) & 7, (wood[i] >> 2) & 7, s);
        uint8_t blue = blend(colour & 3, wood[i] & 3, s);
        fade[s][i] = (red << 5) | (green << 2) | blue;
    }
    ++i;
}

static void shade_border(uint16_t camera)
{
    static uint8_t previous;
    /* The first tall oak enters around camera 1024. Fade over
       768 pixels, rounding to the nearest of eight 96-pixel steps. */
    uint8_t step = camera <= 1024 ? 0 : camera >= 1792 ? SHADES :
                   (camera - 1024 + 48) / 96;
    if (step == previous) return;
    for (uint8_t i = 0; i < BANDS; ++i) {
        seek_copper(ink_address[i]);
        ZXN_NEXTREGA(REG_COPPER_DATA, fade[step][i]);
    }
    previous = step;
}
