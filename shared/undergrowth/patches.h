#include "plants.h"

/* Positions are tile columns along the path. Leave occasional gaps in
   the low foliage so the slower Layer 2 shrubs show between the fronds. */
static const struct {
    Column x;
    uint8_t plant;
} patches[] = {
    {144, SPROUT}, {158, FERN}, {165, LEAVES}, {162, CAPS},
    {176, BRAMBLE}, {182, FERN}, {184, SPROUT}, {190, LEAVES},
    {196, FERN}, {199, BRAMBLE}, {194, ROOT}, {204, CAPS},
    {210, LEAVES}, {213, FERN}, {217, SPROUT}, {223, BRAMBLE},
    {230, FERN}, {233, LEAVES}, {240, ROOT}, {243, FERN},
    {247, SPROUT}, {249, BRAMBLE}, {252, FERN}, {254, CAPS},
#if !defined(APPLE_TREE) || defined(TALL_WOOD)
    /* Leave the space under the apple tree clear in Example 35. */
    {259, LEAVES}, {263, FERN},
#endif
    {271, ROOT}, {272, BRAMBLE},
    {275, LEAVES}, {279, SPROUT},
#ifndef TALL_WOOD
    /* The taller tree has roots here in Example 36. */
    {283, FERN}, {287, CAPS}, {291, BRAMBLE},
#endif
    {294, FERN}, {297, SPROUT}, {301, LEAVES},
    {310, FERN}, {313, BRAMBLE}, {322, CAPS}, {324, LEAVES},
    {327, FERN}, {330, ROOT}, {335, BRAMBLE}, {339, SPROUT},
    {344, FERN}, {347, LEAVES}, {356, CAPS}, {357, BRAMBLE},
    {360, FERN}, {364, ROOT}, {368, LEAVES}, {371, FERN},
    {374, SPROUT}, {379, BRAMBLE}, {384, FERN}, {384, CAPS},
    {391, LEAVES}, {394, BRAMBLE}, {397, FERN}
};

static void plant_patches(void)
{
    /* Thin out the meadow flowers too. Keep the occasional tuft. */
    for (Column x = 184; x < WORLD_COLS; ++x)
        level[PATH_ROW - FIRST_ROW - 1][x] = x % 7 ? FIELD : TUFT;

    for (uint8_t i = 0; i < sizeof patches / sizeof patches[0]; ++i) {
        uint8_t plant = patches[i].plant;
        uint8_t row = (plant < CAPS ? FOREST_ROW : PATH_ROW) - FIRST_ROW - DOWN;
        uint8_t tile = PLANT_TILE + plant * PER_PLANT;
        for (uint8_t y = 0; y < DOWN; ++y)
            for (uint8_t x = 0; x < ACROSS; ++x)
                level[row + y][patches[i].x + x] = tile++;
    }
}
