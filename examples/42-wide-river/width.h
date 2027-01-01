/* Distances from the centre to solid ground, sampled every eight rows.
   Leave the horizon unchanged. At path height 116 + 117 - 1 gives 232
   open pixels. Keep 16 pixels of land on the left even in front, so a
   strip shifted left by up to 15 never reads the previous scene. */
static const int half_width[2][18] = {
    {17,32,44,51,62,78,86,97,109,116,119,122,128,133,138,141,143,145},
    {15,28,39,53,64,76,90,96,106,117,120,123,130,132,137,142,146,150}
};

/* Keep the small plants on dry ground. Distances are from the centre. */
enum {
    FIELD_EDGE = 88, FLOWER_EDGE = 124, TUFT_EDGE = 120,
    BLADE_EDGE = 155, RUSH_EDGE = 150,
    FAR_REEDS = 89, NEAR_REEDS = 130, STEM_COUNT = 5
};

/* Example 40 scatters ten short strokes across the middle 190 pixels.
   Continue that texture on both sides at roughly the same density.
   Run after shores() so the extra random numbers cannot move the
   original reflections or plants. Only the host draws these strokes. */
static void outer_ripples(void)
{
    enum { OUTER = (WIDTH - CENTRE_SPAN) / 2 };
    for (int d = 0; d < DEPTH; ++d) {
        for (int side = 0; side < 2; ++side) {
            for (int i = 0; i < 3; ++i) {
                int x = side * (WIDTH - OUTER) + noise(OUTER);
                int length = 1 + noise(3 + d / 12);
                int colour = ripple_ink(d);
                for (int j = 0; j < length; ++j)
                    scene[(x + BIAS + j) % WIDTH][HORIZON + d] = colour;
            }
        }
    }
}
