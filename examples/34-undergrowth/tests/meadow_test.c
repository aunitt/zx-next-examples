#include <assert.h>
#include <stdint.h>
#include <string.h>

/* Model only the Copper colour bytes. Leave gaps between them as the
   real list also contains waits, palette changes and bird samples. */
enum { SKY_CHANGES = 14, NIGHT = 0x25, RIDGE = 0x65,
       IN_KEY_SCANCODE_g, REG_COPPER_DATA };
static uint8_t key, copper[128], writes;
static uint16_t copper_bytes, address;

static void border_at(uint16_t line, uint8_t colour)
{
    (void)line;
    copper_bytes += 6;
    copper[copper_bytes - 1] = colour;
}

static uint8_t in_key_pressed(int code)
{
    assert(code == IN_KEY_SCANCODE_g);
    return key;
}

static void seek_copper(uint16_t position)
{
    address = position;
}

static void ZXN_NEXTREGA(int reg, uint8_t colour)
{
    assert(reg == REG_COPPER_DATA && address < sizeof copper);
    copper[address] = colour;
    ++writes;
}

#include "shade.h"

static void check_border(void)
{
    uint8_t forward[SHADES + 1][sizeof copper];
    memset(copper, 0xff, sizeof copper);
    for (int i = 0; i < BANDS; ++i)
        sky_border_at(i, i == SKY_CHANGES - 1 ? RIDGE : 0xee);

    for (int s = 0; s <= SHADES; ++s) {
        writes = 0;
        shade_border(1024 + 96 * s);
        if (s >= SHADES - 1) {
            for (int i = 0; i < BANDS; ++i)
                assert(copper[6 * i + 5] == NIGHT);
            assert(ridge_ink == NIGHT);
        }
        assert(writes == (s && s < SHADES ? BANDS : 0));
        memcpy(forward[s], copper, sizeof copper);
    }

    /* G still gives the original woodland fade all eight steps. */
    key = 1;
    shade_border(1696);
    assert(copper[5] == fade_ink(0xee, 0x09, 7) && ridge_ink == RIDGE);
    shade_border(1984);
    assert(copper[5] == 0x09 && ridge_ink == RIDGE);
    writes = 0;
    shade_border(1984);
    key = 0;
    shade_border(1984);
    assert(writes == 0 && banded);
    key = 1;
    shade_border(1984);
    key = 0;
    for (int s = SHADES; s >= 0; --s) {
        shade_border(1024 + 96 * s);
        assert(memcmp(forward[s], copper, sizeof copper) == 0);
    }
    assert(!banded && ridge_ink == RIDGE);
}

int main(void)
{
    check_border();
    return 0;
}
