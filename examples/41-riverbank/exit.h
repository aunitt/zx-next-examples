/* Build the far end of the wood before the Next starts up. The five
   entrance banks still contain SHOW_HILLS here, so we can see the
   new sunset through the very same gaps in the leaves. */
#include "../../shared/wood/layout.h"
#include "../40-river/waves.h"
static void paint_exit(void)
{
    enum { FIRST_INK = 40, SHOW_HILLS = 255 };
    static uint8_t trees[JOIN_WIDTH][HEIGHT], clearing[WIDTH][HEIGHT];
    for (int i = 0; i < JOIN_WIDTH/64; ++i) {
        char file[32];
        snprintf(file, sizeof file, "build/wood%d.bin", i);
        FILE *in = fopen(file, "rb");
        if (!in || fread(trees + i*64, HEIGHT, 64, in) != 64 || fclose(in)) abort();
    }

    /* Extend the left ridge without repeating the sun. Mirror the
       ridge and carry the distant pine colour down to the verge. */
    for (int x = 0; x < WIDTH; ++x) {
        int ridge = abs((WIDTH - x) % 224 - 112);
        ridge = 112 - ridge;
        for (int y = 0; y < HEIGHT; ++y) {
            int sky = y < HORIZON ? scene[ridge][y] : y < 134 ? FIR : FOREST;
            int tree = trees[WIDTH-1-x][y];
            clearing[x][y] = y < 152 && tree != SHOW_HILLS ? tree : FIRST_INK + sky;
        }
    }
    for (int i = 0; i < WIDTH/64; ++i) {
        char file[32];
        snprintf(file, sizeof file, "build/exit%d.bin", i);
        save(file, clearing + i*64, 16384);
    }

    /* The pines above the tile split belong to the same moving
       picture as the ridges. Keep their feet on the fixed shores. */
    for (int x = 0; x < WIDTH; ++x)
        for (int y = 0; y < HEIGHT; ++y) {
            if (y < HORIZON && banks[x][y]) {
                /* Match the dark trunk to the black soil ink on Layer 2. */
                scene[x][y] = banks[x][y] == NIGHT ? 14 : FIRST_INK + FIR;
                banks[x][y] = OPEN;
                continue;
            }
            scene[x][y] += FIRST_INK;
        }

    /* Place lower water eight pixels LEFT of its target. The Copper
       can always sample to the left while the river enters from the
       right, avoiding wrap into a column of trees. The upper rows
       remain aligned with the trees until both shores are visible. */
    uint8_t row[WIDTH];
    for (int y = HORIZON; y < HEIGHT; ++y) {
        int shift = y < 152 ? BIAS : 2*BIAS;
        for (int x = 0; x < WIDTH; ++x) row[x] = scene[(x + shift) % WIDTH][y];
        for (int x = 0; x < WIDTH; ++x) scene[x][y] = row[x];
    }

    /* Four 8 KiB pages. Each phase starts on a 128-byte boundary,
       so selecting the page and row takes only shifts and masks. */
    static uint8_t waves[256][128];
    for (int phase = 0; phase < 256; ++phase)
        for (int i = 0; i < STRIPS; ++i)
            waves[phase][i] = displacement(i, phase) - (i < 16 ? BIAS : 2*BIAS);
    save("build/waves0.bin", waves, 16384);
    save("build/waves1.bin", waves+128, 16384);
}
