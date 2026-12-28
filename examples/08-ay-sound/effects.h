/* Each row lasts a number of video frames. Zero in a period column
   means "switch that source off" in our player. A zero duration ends
   the effect. The AY keeps sounding between writes. */
typedef struct {
    uint8_t frames;
    uint16_t tone;
    uint8_t noise;
    uint8_t volume;
} Step;

/*                      frames, tone, noise, volume */
static const Step jump[] = {
    {2, 490, 0, 12}, {2, 405, 0, 12}, {2, 330, 0, 12},
    {2, 270, 0, 12}, {2, 218, 0, 11}, {2, 176, 0, 10},
    {2, 143, 0,  9}, {2, 120, 0,  7}, {2, 108, 0,  5}, {0}
};

/* A noisy impact followed by a low, falling tone. */
static const Step landing[] = {
    {1, 530, 12, 14}, {2,  830, 21, 13}, {2, 1120, 31, 12},
    {2, 1400, 0, 10}, {3, 1550,  0,  7}, {2, 1680,  0,  4}, {0}
};

/* A bright attack, then let the higher pitch ring out. */
static const Step apple[] = {
    {3, 104, 0, 11}, {2, 70, 0, 12}, {3, 70, 0, 10},
    {4,  70, 0,  8}, {4, 70, 0,  6}, {5, 70, 0,  4}, {0}
};

/* Two swells of noise, with no pitched tone. */
static const Step leaves[] = {
    {3, 0, 3,  5}, {3, 0, 5,  8}, {2, 0, 7, 10}, {3, 0, 4, 8},
    {3, 0, 2,  6}, {2, 0, 4,  7}, {3, 0, 6,  9}, {4, 0, 8, 11},
    {3, 0, 5,  9}, {3, 0, 3,  7}, {4, 0, 2,  4}, {0}
};

/* A quiet scuff leads into a low, falling thud. Mix noise back in
   as the tone fades. The second foot lands a little lower. */
static const Step steps[] = {
    {1,    0, 29,  8}, {1, 870, 0, 11}, {1, 1040, 0, 10},
    {1, 1180, 31,  9}, {2,   0, 31, 6},
    {8,    0,  0,  0},
    {1,    0, 27,  8}, {1, 940, 0, 11}, {1, 1110, 0,  9},
    {1, 1270, 30,  8}, {2,   0, 31, 6}, {0}
};
