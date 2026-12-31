/* Index 0 shows Layer 2 through the trees. 1 to A reuse the sunset
   palette from SUN to RIM. B and C are pink and mint. */
enum {
    EMPTY, TIP_L, TIP_R, MIDDLE_L, MIDDLE_R, BOUGH_L, BOUGH_R,
    TRUNK_L, TRUNK_R, FOREST, VERGE, FIELD, TUFT, FLOWERS,
    TRAIL_TOP, TRAIL, TRAIL_BASE, BANK, ROOTS, SOIL, PLAIN, SPRIG, PEBBLES, CABIN
};

static const char drawings[][65] = {
    "........" "........" "........" "........" /* empty */
    "........" "........" "........" "........",
    ".......3" ".......3" "......34" "......34" /* pine tip */
    ".....344" ".....344" "....3444" "....4444",
    "........" "4......." "4......." "44......"
    "44......" "444....." "444....." "4444....",
    "......34" ".....344" ".....344" "....3444" /* middle */
    "....4444" "...34444" "...44444" "..444444",
    "44......" "44......" "444....." "444....."
    "4444...." "4444...." "44444..." "444444..",
    "....3444" "....3444" "...34444" "...44444" /* lower boughs */
    "..344444" ".3444444" ".4444444" "44444444",
    "4444...." "4444...." "44444..." "44444..."
    "444444.." "4444444." "4444444." "44444444",
    "......44" "......44" "......44" "......44" /* trunk */
    "......44" "......44" "......44" "......44",
    "4......." "4......." "4......." "4......."
    "4......." "4......." "4......." "4.......",
    "44444444" "44444444" "44444444" "44444444" /* forest */
    "44444444" "44444444" "44444444" "44444444",
    "44444444" "44444444" "44544444" "55544554" /* meadow edge */
    "55555555" "55555555" "55555555" "55555555",
    "55555555" "55555555" "55555555" "55555555" /* meadow */
    "55555555" "55555555" "55555555" "55555555",
    "55555555" "55555555" "55555555" "55555555" /* tuft */
    "555555C5" "55555C55" "55C55C55" "55554555",
    "55555555" "55B55555" "5B1B5555" "55B55555" /* flowers */
    "5545555A" "5545C5A1" "5C4C5554" "554555C4",
    "AAAAAAAA" "AAAAAAAA" "99999999" "99999999" /* sunlit path */
    "99999999" "99999999" "88888888" "88888888",
    "88888888" "88988888" "88888888" "88888888" /* pebbles */
    "88888888" "88888888" "88888988" "88888888",
    "88888888" "88888888" "77777777" "77777777" /* shadow */
    "77777777" "77777777" "77777777" "77777777",
    "77777777" "77777777" "77777777" "77777777" /* bank */
    "77777777" "77777777" "77777777" "77777777",
    "77777777" "77767777" "77666776" "67666676" /* roots */
    "66666666" "66666666" "66666666" "66666666",
    "66666666" "66666666" "66666666" "66666666" /* dark soil behind HUD */
    "66666666" "66666666" "66666666" "66666666",
    "88888888" "88888888" "88888888" "88888888" /* clear path */
    "88888888" "88888888" "88888888" "88888888",
    "55555555" "55555555" "55555555" "55555555" /* blades of grass */
    "55555555" "55555555" "54955595" "55459455",
    "88888888" "88888888" "88888888" "88888988" /* two pebbles */
    "88888888" "89988888" "88888888" "88888888"
};

static void load_tiles(Tile *tiles)
{
    uint8_t id, i;
    for (id = 0; id < CABIN; ++id) {
        const char *p = drawings[id];
        for (i = 0; i < TILE_BYTES; ++i) {
            tiles[id][i] = (palette_index(p[0]) << 4) | palette_index(p[1]);
            p += 2;
        }
    }
}

enum { FOREST_ROW = 19, PATH_ROW = GROUND / CELL };

/* Plant a two-tile-wide pine. Reuse the trunk to vary its height. */
static void pine(Column x, uint8_t top)
{
    uint8_t row;
    for (row = top; row < FOREST_ROW; ++row) {
        uint8_t depth = row - top;
        uint8_t id = depth < 3 ? TIP_L + depth * 2 : TRUNK_L;
        level[row - FIRST_ROW][x] = id;
        level[row - FIRST_ROW][x + 1] = id + 1;
    }
}

#ifdef FINITE_LANE
#include "landmarks.h"
#endif

static void plant_trail(void)
{
#ifndef FINITE_LANE
    static const uint8_t tops[] = {
#ifdef FIXED_SKY
        /* The Copper gives the first 15 rows to the fixed sky. */
        15,16,15,17,16,15,17,16,17,17,16,17,16,15,17,16,17,16,15,16,17
#else
        13,14,13,16,15,14,16,15,16,16,15,16,15,14,16,15,16,13,12,14,15
#endif
    };
#endif
    static const uint8_t ground[] = {
        FOREST, VERGE, FIELD, FIELD, FIELD, TRAIL_TOP, PLAIN,
        TRAIL_BASE, BANK, ROOTS, SOIL, SOIL, SOIL
    };
    static const uint8_t edge[] = {
        FIELD, TUFT, FIELD, FLOWERS, TUFT, FIELD, FIELD,
        SPRIG, FIELD, TUFT, FLOWERS, FLOWERS, FIELD, SPRIG,
        FIELD, FIELD, TUFT
    };
    Column i;
    for (i = 0; i < sizeof ground; ++i)
        memset(level[FOREST_ROW - FIRST_ROW + i], ground[i], WORLD_COLS);
#ifndef FINITE_LANE
    for (i = 0; i < sizeof tops; ++i) pine(i * 2, tops[i]);
#endif
    for (i = 0; i < WORLD_COLS; ++i) {
        /* Break up the repeats with clumps of wildflowers and pebbles. */
        level[PATH_ROW - 1 - FIRST_ROW][i] = edge[i % sizeof edge];
        if (i % 5 == 0) level[PATH_ROW + 1 - FIRST_ROW][i] = TRAIL;
        if (i % 7 == 3) level[PATH_ROW + 1 - FIRST_ROW][i] = PEBBLES;
    }
}

/* Cut the cabin from Example 06 into a block of tiles once at startup.
   Two neighbouring columns give us the high and low nibble of each byte. */
static void cabin_column(uint8_t *column, uint8_t x)
{
    uint8_t forest = FOREST_ROW * CELL;
    memset(column, SUN - 1, forest);  /* transparent above the forest */
    memset(column + forest, PINES, 12);
    memset(column + forest + 12, MEADOW, GROUND - forest - 12);
    draw_cabin(column, x);
}

static void build_cabin(Tile *tiles)
{
    enum {
        START_X = 16, START_Y = 128, WIDTH = 7, HEIGHT = 8,
#ifdef FINITE_LANE
        MAP_X = START_X / CELL,
#else
        MAP_X = (VIEW_WIDTH + START_X) / CELL,
#endif
        MAP_Y = START_Y / CELL - FIRST_ROW
    };
    static uint8_t left[GROUND], right[GROUND];
    unsigned x, y;
    for (x = 0; x < WIDTH * CELL; x += 2) {
        cabin_column(left, START_X + x);
        cabin_column(right, START_X + x + 1);
        for (y = 0; y < HEIGHT * CELL; ++y) {
            uint8_t id = CABIN + (y / CELL) * WIDTH + x / CELL;
            uint8_t pair = (y % CELL) * ROW_BYTES + (x % CELL) / 2;
            /* Remap Layer 2's SUN to tile colour 1. */
            uint8_t a = left[START_Y + y] - (SUN - 1);
            uint8_t b = right[START_Y + y] - (SUN - 1);
            tiles[id][pair] = (a << 4) | b;
        }
    }
    for (y = 0; y < HEIGHT; ++y)
        for (x = 0; x < WIDTH; ++x)
            level[MAP_Y + y][MAP_X + x] = CABIN + y * WIDTH + x;
}
