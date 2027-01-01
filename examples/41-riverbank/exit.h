/* Build the far end of the wood before the Next starts up. The five
   entrance banks still contain SHOW_HILLS here, so we can see the
   new sunset through the very same gaps in the leaves. */
#include "../../shared/wood/layout.h"
#include "../40-river/waves.h"
#include "geometry.h"

/* Record where solid ground ends on each path row. The right margin
   sees these columns in order as the river scrolls into view. */
static int on_path(int x, int y)
{
    int ink = banks[x][y];
    return ink == SUNLIT || ink == LIP || ink == TRACK;
}

static void path_edges(void)
{
    uint8_t limits[PATH_HEIGHT][2];
    for (int i = 0; i < PATH_HEIGHT; ++i) {
        int left = CENTRE, right = CENTRE;
        /* Include the dark lip of the bank in the gap. Find the
           painted path itself, including its lighter pebbles. */
        while (left >= 0 && !on_path(left, PATH + i)) --left;
        while (right < WIDTH && !on_path(right, PATH + i)) ++right;
        if (left < 0 || right == WIDTH || right - 1 - RIGHT_ORIGIN > UINT8_MAX) abort();
        limits[i][0] = left + 1;
        /* In 42 the far bank passes x=255. Count from the centre. */
        limits[i][1] = right - 1 - RIGHT_ORIGIN;
    }
    save("build/edges.bin", limits, sizeof limits);
}

/* The woodland's dark soil meets the shadow at about row 226.
   Open the purple strip gradually behind the first clump of reeds.
   Repeat the soil edge every tile after that so the reed drawings
   can share tiles, leaving room for the taper. */
static void reed_bed(void)
{
    enum { BED_WIDTH = 40, TAPER = 16, TILE = 8 };
    static const uint8_t top[TAPER] = {
        227, 226, 226, 225, 226, 224, 225, 224,
        223, 224, 222, 223, 221, 219, 222, 221
    };
    static const uint8_t base[TILE] = {227, 228, 227, 229, 229, 230, 229, 232};
    static const uint8_t soil[TILE] = {234, 234, 233, 231, 234, 233, 234, 232};
    for (int x = 0; x < WIDTH; ++x) {
        if (x >= BED_WIDTH && x < WIDTH - BED_WIDTH) continue;
        int bottom = x < TILE ? base[x] : soil[x % TILE];
        for (int y = 218; y < 234; ++y) {
            int ink = banks[x][y];
            if (ink != SHADE && ink != PINE && ink != NIGHT) continue;
            if (y >= bottom) banks[x][y] = NIGHT;
            else if (x < TAPER) banks[x][y] = y < top[x] ? SHADE : PINE;
            else if (ink == NIGHT) banks[x][y] = PINE;
        }
    }
}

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

    path_edges();
    reed_bed();

    /* Match the first grass pixel in each column of the meadow's
       VERGE tile (shared/tilemap/tiles.h). Only repaint the ground
       so the flowers, reeds and sloping waterline stay intact. */
    static const uint8_t verge[8] = {3, 3, 2, 4, 4, 3, 3, 4};
    for (int x = 0; x < WIDTH; ++x) {
        for (int y = 152; y < 164; ++y) {
            int ink = banks[x][y];
            if (ink == GRASS || ink == HEATHER)
                banks[x][y] = y < 160 + verge[x % 8] ? PINE : GRASS;
        }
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
    /* While the river enters, a left shift past its first column
       would pull the old woodland into the water. Check the actual
       transparent edges of both rows against every phase. */
    for (int y = 152; y < HEIGHT; ++y) {
        int first = 0;
        while (first < WIDTH && banks[first][y] != OPEN) ++first;
        for (int phase = 0; phase < 256; ++phase) {
            int offset = (int8_t)waves[phase][(y - HORIZON) / STRIP];
            if (offset > 0 || first + offset < 0) abort();
        }
    }
    save("build/waves0.bin", waves, 16384);
    save("build/waves1.bin", waves+128, 16384);
}
