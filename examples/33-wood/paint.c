/* A small host-side pixel painter. The Next only has to copy finished
   columns. The first five banks are the entrance, the other six repeat. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "colours.h"
#include "layout.h"

enum { WIDTH = ART_WIDTH, JOIN = JOIN_WIDTH, FLOOR = 152, HEIGHT = 256 };
static uint8_t picture[WIDTH][HEIGHT];

/* Fixed seed and explicit drawing order keep the art identical on
   different hosts. Wrap branches crossing the right-hand seam. */
static unsigned seed = 17;

static int jitter(unsigned range)
{
    seed = (seed * 109 + 89) & 65535;
    return (seed >> 3) % range;
}

static void dot(int x, int y, int ink)
{
    if (x >= WIDTH) x -= WIDTH - JOIN;
    if (x < 0 || x >= WIDTH) abort();  /* Never clip at the meadow edge. */
    if ((unsigned)y < FLOOR) picture[x][y] = ink;
}

static void oval(int x, int y, int w, int h, int ink)
{
    for (int v = -h; v <= h; ++v)
        for (int u = -w; u <= w; ++u)
            if (u*u*h*h + v*v*w*w <= w*w*h*h) dot(x+u, y+v, ink);
}

/* Rounded foliage with small groups of leaves on the sunlit edge. */
static void crown(int x, int y, int w, int ink, int light)
{
    oval(x, y, w, w/2, ink);
    for (int i = 0; i < 24; ++i) {
        int u = x + jitter(w*2) - w;
        int v = y + jitter(w) - w/2;
        int r = 2 + jitter(6);
        oval(u, v, r, r/2+1, ink);
        if (i % 3 == 0) {
            dot(u-1, v-r/2, light);
            dot(u, v-r/2, light);
            dot(u+2, v-r/2-1, light);
        }
    }
}

/* Taper a branch from the trunk to the edge of its crown. */
static void limb(int x, int y, int reach, int rise, int width, int ink)
{
    int length = abs(reach);
    for (int i = 0; i <= length; ++i) {
        int u = x + (reach < 0 ? -i : i);
        int v = y - rise*i/length - 4*i*(length-i)*5/(length*length);
        for (int j = 0; j <= width*(length-i)/length; ++j) dot(u,v+j,ink);
    }
}

static void oak(int x, int width, int fork, int lean)
{
    for (int y = 0; y < FLOOR; ++y) {
        int centre = x + lean*(FLOOR-y)/FLOOR;
        int radius = width + (y > 130 ? (y-130)/3 : 0);
        for (int u = -radius; u <= radius; ++u) {
            int ink = u < -width/2 ? GROOVE : BARK;
            if (u == -radius || (u == 2-width && y%26 < 14)) ink = LIT_BARK;
            if (u == width/2 || (u == 0 && y%39 < 28)) ink = NIGHT_LEAF;
            dot(centre+u, y, ink);
        }
    }
    int trunk = x + lean*(FLOOR-fork)/FLOOR;
    limb(trunk, fork, -36, 29, width, BARK);
    limb(trunk-16, fork-16, -7, 20, 3, BARK);
    limb(trunk, fork-12, 42, 25, width, BARK);
    limb(trunk+23, fork-30, 16, -3, 2, BARK);
    crown(trunk-34, fork-34, 19, LEAF, MOSS);
    crown(trunk+39, fork-40, 24, LEAF, SAGE);
    crown(trunk, fork-54, 33, NIGHT_LEAF, LEAF);
    crown(trunk-18, fork-49, 24, NIGHT_LEAF, MOSS);
}

/* Freestanding trees have complete crowns. Let the mountains and
   sunset show through between them, including above the branches. */
static void sapling(int x, int y, int w)
{
    for (int v = y; v < FLOOR; ++v) {
        int u = x + (v-y)/26;
        for (int j = -w; j <= w; ++j)
            dot(u+j, v, j == -w ? LIT_BARK : BARK);
    }
    limb(x, y+16, -4*w, 5*w, w, BARK);
    limb(x, y+9, 5*w, 4*w, w, BARK);
    crown(x-4*w, y+12-5*w, 4*w, LEAF, MOSS);
    crown(x+4*w, y+6-4*w, 4*w, LEAF, MOSS);
    crown(x, y-6*w, 5*w, MOSS, SAGE);
}

static void bush(int x, int height, int w)
{
    oval(x, FLOOR-1, w, height, LEAF);
    for (int u = -w/2; u <= w/2; u += 6) {
        int top = FLOOR - height + abs(u)/2;
        crown(x+u, top, 6, MOSS, SAGE);
        dot(x+u, top-2, ROSE);
        dot(x+u+2, top, PEACH);
    }
}

static void paint(void)
{
    /* Uncovered pixels in the entrance use the original hills.
       Below the foothills every column must stay identical. */
    for (int x = 0; x < WIDTH; ++x) {
        for (int y = 0; y < FLOOR; ++y) {
            int ink = y < 48 ? VIOLET : y < 66 ? HEATHER :
                      y < 82 ? MAUVE : y < 98 ? ROSE : PEACH;
            picture[x][y] = x < 299 ? SHOW_HILLS : ink;
        }
        for (int y = FLOOR; y < HEIGHT; ++y)
            picture[x][y] = y < 192 ? 11 : 15; /* foothills, soil */
    }

    /* Far trunks, a line of low shrubs and shafts of sunset light. */
    for (int x = 302; x < WIDTH; x += 6 + jitter(10)) {
        int w = 1 + jitter(3), top = 42 + jitter(30);
        for (int y = top; y < FLOOR; ++y)
            for (int u = 0; u < w; ++u)
                dot(x+u+(y-top)/32, y, y < 101 ? HEATHER : MAUVE);
        limb(x, top+24, -12, 16, 2, HEATHER);
        crown(x, top, 14, HEATHER, MAUVE);
    }
    for (int x = 209; x < WIDTH; x += 11) {
        int y = 115 + jitter(16);
        oval(x, y+16, 18, 24, HEATHER);
        crown(x, y, 12, VIOLET, MAUVE);
    }
    for (int x = 266; x < WIDTH; x += 23 + jitter(20)) {
        int lean = jitter(14)-7;
        for (int y = 0; y < FLOOR; ++y) {
            int u = x + lean*y/100;
            for (int j = 0; j < 6; ++j) dot(u+j,y,j == 0 ? TWIG : VIOLET);
        }
        limb(x, 84, 27, 31, 4, VIOLET);
        limb(x, 65, -21, 21, 4, VIOLET);
        crown(x, 42+jitter(11), 22, VIOLET, HEATHER);
    }
    for (int x = 249; x < WIDTH; x += 19)
        crown(x, 11, 36, LEAF, MOSS);
    sapling(68, 123, 1);
    sapling(117, 104, 2);
    sapling(164, 93, 2);
    sapling(198, 78, 3);
    oak(242, 6, 88, 9);
    oak(299, 10, 74, -4);
    oak(375, 8, 91, 7);
    oak(450, 13, 69, -12);
    oak(484, 5, 83, 6);
    oak(563, 9, 79, -9);
    oak(633, 12, 92, 13);
    oak(685, 8, 66, 0);
    for (int x = 270; x < WIDTH; x += 24)
        crown(x, 0, 33, NIGHT_LEAF, LEAF);

    for (int x = 189; x < WIDTH; x += 9) {
        int y = 131+jitter(13);
        oval(x, y+8, 12, 12, LEAF);
        crown(x, y, 9, MOSS, SAGE);
    }
    /* Leave gaps between the first bushes. Bring the crowns down
       to meet the shrubs at different distances along the path. */
    bush(19, 3, 6);
    bush(52, 6, 10);
    bush(75, 4, 7);
    bush(106, 8, 14);
    bush(127, 13, 15);
    bush(152, 6, 9);
    bush(174, 15, 16);
    bush(202, 19, 16);
    /* Scattered leaf tips along the foot of the shrubs. */
    for (int x = 185; x < WIDTH; x += 4 + jitter(7)) {
        int y = FLOOR-1-jitter(5);
        oval(x, y, 4, 2, LEAF);
        dot(x-2, y-3, MOSS);
        dot(x-1, y-3, MOSS);
    }
    for (int x = 217; x < WIDTH; x += 16 + jitter(24)) {
        int y = 79+jitter(52);
        oval(x, y, 2, 2, AMBER);
        oval(x, y, 1, 1, HONEY);
        dot(x, y, FIREFLY);
        dot(x+6, y-4, HONEY);
    }
}

int main(void)
{
    paint();
    if (sizeof woodland / sizeof woodland[0] != FIREFLY - FIRST_WOOD_INK + 1) return 1;
    for (int bank = 0; bank < WIDTH/64; ++bank) {
        char name[32];
        snprintf(name, sizeof name, "build/wood%d.bin", bank);
        FILE *out = fopen(name, "wb");
        if (!out || fwrite(picture+64*bank, HEIGHT, 64, out) != 64 || fclose(out)) return 1;
    }
    return 0;
}
