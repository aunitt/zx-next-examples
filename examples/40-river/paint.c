/* Host-side artwork for a still camera. Layer 2 stores whole columns.
   The separate foreground uses 8x8 tiles with ink zero transparent. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "river.h"

enum { SKY_HEIGHT = 128, SKY_BAND_HEIGHT = 16, SKY_REPEAT = 4 };
static uint8_t sky_pattern[SKY_REPEAT][SKY_HEIGHT];
#include "../../shared/sunset/gradient.h"

static uint8_t scene[WIDTH][HEIGHT], banks[WIDTH][HEIGHT];
static uint16_t colours[SKY_INKS];  /* Octal constants give one digit per RGB channel. */
static unsigned seed = 341;

static int noise(int limit)
{
    seed = (seed * 109 + 89) & 65535;
    return (seed >> 3) % limit;
}

enum {
    SUN = INTERVALS + 1, PEACH, DISTANT, RIDGE, FOREST, FIR,
    DEEP, VIOLET, PLUM, ROSE, CORAL, AMBER, GOLD, CREAM
};

/* The same dithered palette stops as Example 17. With a fixed view we
   can give each stop its own Layer 2 ink and save the Copper for water. */
static void sunset(void)
{
    static const uint16_t inks[] = {
        0776, 0764, 0634, 0424, 0313, 0213,
        0113, 0224, 0424, 0534, 0743, 0753, 0764, 0776
    };
    if (SUN + sizeof inks / sizeof inks[0] != SKY_INKS) abort();
    prepare_sky();
    for (int i = 0; i <= INTERVALS; ++i) colours[i] = stops[i].rgb;
    memcpy(colours + SUN, inks, sizeof inks);

    for (int x = 0; x < WIDTH; ++x) {
        int i = 0;
        for (int y = 0; y < HORIZON; ++y) {
            if (y == stops[i + 1].y) ++i;
            int dx = x - CENTRE, dy = y - 80;
            int ink = i + (sky_pattern[x % 4][y] >= MIX);
            /* Keep the familiar stripes across the lower half. */
            if (dx * dx + dy * dy <= 26 * 26 && !(dy >= 4 && (dy - 4) % 6 == 0))
                ink = SUN;
            scene[x][y] = ink;
        }
    }
    for (int i = 0; i < 56; ++i) {
        int x = 1 + noise(WIDTH - 2);
        int y = 2 + noise(50);
        scene[x][y] = SUN;
        if (i % 13 == 0) {
            scene[x-1][y] = scene[x+1][y] = PEACH;
            scene[x][y-1] = scene[x][y+1] = PEACH;
        }
    }
}

/* Three ridges descend towards the gap under the sun. */
static void mountains(void)
{
    static const int heights[][21] = {
        {79,65,78,85,71,78,92,83,93,103,111,102,91,85,73,84,69,57,73,84,77},
        {91,96,87,94,101,96,100,105,101,110,115,112,101,98,90,103,96,82,92,90,96},
        {99,103,102,97,106,104,110,111,114,117,120,118,114,110,109,103,105,98,102,97,97}
    };
    for (int layer = 0; layer < 3; ++layer) {
        for (int x = 0; x < WIDTH; ++x) {
            int i = x / 16, t = x % 16;
            int top = (heights[layer][i]*(16-t) + heights[layer][i+1]*t) / 16;
            int y = top + noise(2);
            if (y < HORIZON) memset(scene[x]+y, DISTANT+layer, HORIZON-y);
        }
    }
    for (int x = 0; x < WIDTH; x += 2 + noise(4)) {
        int distance = abs(x - CENTRE);
        if (distance < 21) continue;
        int height = 2 + noise(3 + distance / 7);
        for (int j = 0; j < height; ++j) {
            int radius = (j + j % 6) / 6;
            for (int u = x-radius; u <= x+radius; ++u)
                if ((unsigned)u < WIDTH) scene[u][HORIZON-height+j] = FIR;
        }
    }
}

enum { CENTRE_SPAN = 190 };
static int ripple_ink(int depth)
{
    return (depth < 45 ? ROSE : depth < 85 ? PLUM : VIOLET) + noise(3) - 1;
}

static void water(void)
{
    /* Invert the skyline. Stretch the disc into broken light towards
       the viewer. Wider highlights in front make the surface recede. */
    for (int d = 0; d < DEPTH; ++d) {
        int y = HORIZON + d;
        int reflected = HORIZON - 1 - d * 3 / 4;
        int drift = noise(7) - 3;
        int width = 3 + d / 14 + noise(6);
        int break_light = noise(6);
        int glare = d < 68 ? CREAM : d < 90 ? GOLD : AMBER;
        for (int x = 0; x < WIDTH; ++x) {
            int u = x + drift;
            int ink = scene[(u + WIDTH) % WIDTH][reflected];
            int distance = abs(u - CENTRE);
            int depth = d + (x % 4 < 2 ? 1 : -1);
            int colour = depth < 14 ? AMBER : depth < 36 ? CORAL :
                         depth < 55 ? ROSE : depth < 81 ? PLUM :
                         depth < 112 ? VIOLET : DEEP;
            if (ink >= DISTANT) colour = ink == DISTANT ? ROSE :
                ink == RIDGE ? PLUM : ink == FOREST ? VIOLET : DEEP;
            if (ink == SUN) colour = d % 4 == 0 ? CORAL : AMBER;
            if (distance < width && break_light >= 1 + d / 42)
                colour = glare - (d % 2);
            /* A small positive bias lets the Copper move either way
               using just the low byte of the horizontal offset. */
            scene[(x + BIAS) % WIDTH][y] = colour;
        }
        for (int i = 0; i < 10; ++i) {
            int x = CENTRE + noise(CENTRE_SPAN) - CENTRE_SPAN / 2;
            int length = 1 + noise(3 + d / 12);
            int colour = abs(x - CENTRE) < width + 7 ? glare - noise(2) :
                         ripple_ink(d);
            for (int j = 0; j < length; ++j) scene[x + BIAS + j][y] = colour;
        }
        /* Small, disconnected flecks of sunlight on the wave crests. */
        if (d % 3) {
            int x = CENTRE + BIAS + noise(width * 3) - width * 3 / 2;
            scene[x][y] = CREAM;
            for (int j = 1; j < 2 + d / 24; ++j) scene[x+j][y] = CREAM;
        }
    }
}

#include "banks.h"

static void save(const char *name, const void *bytes, size_t length)
{
    FILE *f = fopen(name, "wb");
    if (!f || fwrite(bytes, 1, length, f) != length || fclose(f)) {
        perror(name);
        exit(1);
    }
}

/* The Next reads each 9-bit RGB palette entry as eight bits then one. */
static void palette(const char *name, const uint16_t *rgb, int count)
{
    uint8_t data[SKY_INKS * 2];
    for (int i = 0; i < count; ++i) {
        data[2*i] = rgb[i] >> 1;
        data[2*i+1] = rgb[i] & 1;
    }
    save(name, data, count*2);
}

static void pack_tiles(void)
{
    uint8_t map[MAP_BYTES] = {0}, tiles[TILE_LIMIT][TILE_BYTES] = {{0}};
    int used = 1;
    for (int y = 0; y < HEIGHT; y += 8) {
        for (int x = 0; x < WIDTH; x += 8) {
            uint8_t tile[TILE_BYTES];
            int n = 0, id = 0;
            for (int j = y; j < y + 8; ++j)
                for (int i = x; i < x + 8; i += 2)
                    tile[n++] = (banks[i][j] << 4) | banks[i+1][j];
            while (id < used && memcmp(tiles[id], tile, TILE_BYTES)) ++id;
            if (id == TILE_LIMIT) {
                fprintf(stderr, "Tile limit reached at %d,%d\n", x, y);
                exit(1);
            }
            if (id == used) memcpy(tiles[used++], tile, TILE_BYTES);
            map[y / 8 * 40 + x / 8] = id;
        }
    }
    printf("Banks use %d tiles including transparent tile zero\n", used);
    save("build/map.bin", map, sizeof map);
    save("build/tiles.bin", tiles, sizeof tiles);
}

#ifdef RIVERBANK
#include "../41-riverbank/exit.h"
#endif

int main(void)
{
    sunset();
    mountains();
    water();
    shores();
#ifdef WIDE_RIVER
    outer_ripples();
#endif
#ifdef RIVERBANK
    paint_exit();
#endif
    pack_tiles();
    palette("build/dusk.bin", colours, CREAM + 1);
    palette("build/land.bin", land, 16);
    for (int i = 0; i < 5; ++i) {
        char name[32];
        snprintf(name, sizeof name, "build/river%d.bin", i);
        save(name, scene + 64*i, 16384);
    }
    return 0;
}
