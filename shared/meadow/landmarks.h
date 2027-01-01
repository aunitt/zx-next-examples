/* Column numbers here are in 8-pixel tiles, never screen coordinates.
   Ten screens give us 400 columns, numbered 0 to 399. */
enum { GROVE, FENCE, BLOOMS, LAMP };
typedef struct {
    Column start;
    uint8_t kind, width;
} Landmark;

#ifdef UNDERGROWTH
#include "patches.h"
#endif

static const Landmark lane[] = {
    /* Cottage garden and signpost */
    {10, FENCE, 9}, {19, LAMP, 1}, {21, BLOOMS, 7}, {25, GROVE, 12},
    {38, GROVE, 16}, {43, BLOOMS, 8}, {57, FENCE, 13}, {69, LAMP, 1},
    /* An open stretch with a pair of lanterns */
    {78, GROVE, 10}, {88, LAMP, 1}, {89, BLOOMS, 11}, {100, LAMP, 1},
    {107, GROVE, 24}, {115, FENCE, 7}, {133, BLOOMS, 16},
#ifdef UNDERGROWTH
    /* Break the last grove into smaller groups, then single pines. */
    {152, GROVE, 6}, {162, GROVE, 2}, {170, GROVE, 2},
    {166, FENCE, 15}, {181, LAMP, 1}, {226, FENCE, 11}, {237, LAMP, 1},
    {277, LAMP, 1}, {302, LAMP, 1},
#ifdef FALLEN_LOG
    {312, FENCE, 8},  /* Leave clear ground behind the twig at column 308. */
#else
    {303, FENCE, 17},
#endif
    {320, LAMP, 1}, {349, FENCE, 7},
#else
    {152, GROVE, 14}, {166, FENCE, 15}, {181, LAMP, 1},
    /* The pines get closer together */
    {184, GROVE, 36}, {199, BLOOMS, 8}, {223, GROVE, 20},
    {226, FENCE, 11}, {237, LAMP, 1}, {249, GROVE, 16}, {252, BLOOMS, 12},
    {268, GROVE, 32}, {277, LAMP, 1}, {288, BLOOMS, 8},
    /* A last clearing and the fence at the far end */
    {302, LAMP, 1}, {303, FENCE, 17}, {320, LAMP, 1}, {324, BLOOMS, 11},
    {338, GROVE, 14}, {349, FENCE, 7}, {359, GROVE, 40}, {368, BLOOMS, 9},
#endif
    {387, LAMP, 1}, {388, FENCE, 11}, {399, LAMP, 1}
};

/* Cabin patterns end below 80. Leave space for the temporary edge
   tiles starting at 128. Colours are the same as the meadow tiles. */
enum { POST = 80, POST_BASE, RAIL, RAIL_BASE, LANTERN, POLE, FOOT };
static const char details[][65] = {
    "55555555" "55999555" "59888955" "59888755"
    "59888755" "89888788" "49888744" "49888744",
    "59888755" "89888788" "49888744" "49888744"
    "59888755" "59888755" "54888455" "55444555",
    "55555555" "55555555" "55555555" "55555555"
    "55555555" "88888888" "44444444" "44444444",
    "55555555" "88888888" "44444444" "44444444"
    "55555555" "55555555" "55555555" "55555555",
    "44466444" "44666644" "46666664" "461AA164"
    "46111164" "461AA164" "44666644" "44466444",
    "55566555" "55586555" "55586555" "55586555"
    "55586555" "55586555" "55586555" "55586555",
    "55586555" "55586555" "55586555" "55586555"
    "55688655" "55688655" "56666665" "55555555"
};

static void place_landmarks(Tile *tiles)
{
    uint8_t i, j;
    for (i = 0; i < sizeof details / sizeof details[0]; ++i)
        for (j = 0; j < TILE_BYTES; ++j) {
            const char *pair = &details[i][j * 2];
            tiles[POST + i][j] = (palette_index(pair[0]) << 4) | palette_index(pair[1]);
        }

    for (i = 0; i < sizeof lane / sizeof lane[0]; ++i) {
        const Landmark *object = &lane[i];
        for (j = 0; j < object->width; ++j) {
            Column x = object->start + j;
            uint8_t base = PATH_ROW - FIRST_ROW - 1;
            switch (object->kind) {
            case GROVE:
                if (!(j & 1)) pine(x, FIRST_ROW + (x + x / 7) % 3);
                break;
            case FENCE:
                level[base - 2][x] = j & 1 ? RAIL : POST;
                level[base - 1][x] = j & 1 ? RAIL_BASE : POST_BASE;
                break;
            case BLOOMS:
                level[base][x] = j % 3 ? FLOWERS : SPRIG;
                break;
            case LAMP:
                level[base - 4][x] = LANTERN;
                level[base - 3][x] = POLE;
                level[base - 2][x] = POLE;
                level[base - 1][x] = FOOT;
                break;
            }
        }
    }
#ifdef UNDERGROWTH
    plant_patches();
#endif
}
