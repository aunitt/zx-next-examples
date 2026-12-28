enum { FOOTSTEP_GAP = 8 };  /* Silent frames between successive steps. */

/* A quiet scuff leads into a low, falling thud. Mix noise back in
   as the tone fades. The second foot lands a little lower. */
static const Step steps[] = {
    {1,    0, 29,  8}, {1, 870, 0, 11}, {1, 1040, 0, 10},
    {1, 1180, 31,  9}, {2,   0, 31, 6},
    {FOOTSTEP_GAP, 0, 0, 0},
    {1,    0, 27,  8}, {1, 940, 0, 11}, {1, 1110, 0,  9},
    {1, 1270, 30,  8}, {2,   0, 31, 6}, {0}
};
