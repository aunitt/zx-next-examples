/* A still backdrop, drawn once. The walk itself only uses sprite hardware.
   Replace draw_scenery() with an empty function to work against black. */
#include <string.h>

enum { GROUND = 192 };

/* Layer 2 uses 9-bit RRRGGGBBB colours, uploaded in two writes. */
static const uint16_t dusk[] = {
    0x04a, 0x08b, 0x0cb, 0x10c, 0x154, 0x19c, 0x1a4, 0x1ec,
    0x1fc, 0x1fe, 0x114, 0x0cb, 0x08b, 0x0dc, 0x049, 0x04a,
    0x0a4, 0x12c, 0x1ed, 0x1fe
};

/* Linear interpolation between the peaks of a mountain ridge. */
static uint8_t height(const uint8_t *ridge, uint16_t x)
{
    uint8_t i = x / 16, t = x % 16;
    uint16_t sum = ridge[i] * (16 - t) + ridge[i + 1] * t;
    return sum >> 4;
}

static void draw_scenery(void)
{
    static const uint8_t distant[] = {
        101, 87, 99, 104, 96, 115, 108, 99, 80, 94, 103,
        106, 112, 93, 85, 101, 94, 73, 87, 95, 89
    };
    static const uint8_t foothills[] = {
        106, 113, 123, 115, 124, 131, 127, 133, 121, 118, 105,
        113, 102, 112, 124, 128, 120, 114, 102, 101, 108
    };
    static const uint8_t sun[] = {
        26,26,26,26,26,26,25,25,25,24,24,24,23,22,22,21,20,19,18,17,16,15,13,11,9,6,3
    };
    uint8_t old_page = ZXN_READ_MMU2();
    uint16_t col, seed = 341;
    uint8_t i, *p;

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_LAYER_2_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 0);
    for (i = 0; i < sizeof dusk / sizeof dusk[0]; ++i) {
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, dusk[i] >> 1);
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, dusk[i] & 1);
    }

    /* 320x256 Layer 2 is column-major. Map 32 columns at a time at $4000. */
    ZXN_WRITE_REG(REG_LAYER_2_RAM_BANK, 9);
    ZXN_WRITE_REG(0x70, 0x10);
    for (col = 0; col < 320; ++col) {
        uint8_t h, d, pine;
        if (col % 32 == 0) ZXN_WRITE_MMU2(18 + col / 32);
        p = (uint8_t *)(0x4000 + (col % 32) * 256);
        seed = seed * 109 + 89;

        for (i = 0; i < 8; ++i) memset(p + 16 * i, i, 16);
        if ((seed & 7) == 0) p[(seed >> 8) % 76] = 19;
        if (col >= 54 && col <= 106) {
            d = col < 80 ? 80 - col : col - 80;
            h = sun[d];
            memset(p + 79 - h, 9, 2 * h);
            /* Give the lower half of the sun its synthwave stripes.
               Every sixth row, restore the sky's 16-pixel colour band (i >> 4). */
            for (i = 83; i < 106; i += 6)
                if (p[i] == 9) p[i] = i >> 4;
        }
        h = height(distant, col) + (seed >> 15);
        memset(p + h, 10, 140 - h);
        h = height(foothills, col) + (seed >> 15);
        memset(p + h, 11, 160 - h);

        /* A line of conifers. Taller trees frame the two ends of the walk. */
        d = (col + 8) % 16;
        if (d > 8) d = 16 - d;
        pine = 120 + (col / 16 * 13) % 21;
        if (col < 48 || col >= 272) pine -= 18;
        memset(p + 149, 12, 25);
        for (i = 0; i < 3; ++i) {
            if (d <= 3 + i * 2) {
                h = pine + i * 8 + d * 2;
                memset(p + h, 12, (4 + i * 2 - d) * 2);
            }
        }
        if (d < 2) memset(p + pine, 12, 150 - pine);
        h = 161 + (col / 8 % 4) + (seed >> 14);
        memset(p + h, 13, GROUND - h);

        /* A sunlit path with tufts of grass below it. */
        memset(p + GROUND, 18, 2);
        memset(p + GROUND + 2, 17, 4);
        memset(p + GROUND + 6, 16, 12);
        memset(p + GROUND + 18, 15, 46);
        h = 223 + (seed >> 13);
        memset(p + h, 14, 256 - h);
        if (col % 24 == 5 || col % 24 == 7) {
            p[GROUND - 2] = 17;
            p[GROUND - 1] = 16;
        }
        if ((seed & 3) == 0) p[GROUND + 8 + (seed >> 13)] = 17;
    }
    ZXN_WRITE_MMU2(old_page);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_CONTROL, RCWC_RESET_LAYER_2_CLIP_INDEX);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, 159);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, 0);
    ZXN_WRITE_REG(REG_CLIP_WINDOW_LAYER_2, 255);
    IO_LAYER_2_CONFIG = IL2C_SHOW_LAYER_2;
}
