/* One palette for both banks. The transparent tiles between them
   show the moving bitmap, even where the footpath meets the river. */
enum {
    OPEN, NIGHT, PINE, HEATHER, GRASS, MINT, TEAL, SHADE,
    TRACK, LIP, SUNLIT, PINK, REED, OCHRE, BARK, LILAC
};
static const uint16_t land[] = {
    0000, 0102, 0213, 0325, 0335, 0365, 0144, 0223,
    0245, 0457, 0764, 0755, 0133, 0653, 0112, 0545
};

#ifdef WIDE_RIVER
#include "../42-wide-river/width.h"
#else
static const int half_width[2][18] = {
    {17,25,31,35,38,43,47,50,54,58,61,63,70,77,82,87,96,103},
    {15,20,24,31,37,40,43,50,55,59,62,66,72,75,80,92,99,106}
};
enum {
    FIELD_EDGE = 72, FLOWER_EDGE = 72, TUFT_EDGE = 72,
    BLADE_EDGE = 96, RUSH_EDGE = 115,
    FAR_REEDS = 47, NEAR_REEDS = 95, STEM_COUNT = 6
};
#endif

/* The two sides slope out at different rates. Small shelves soften
   the edges and leave enough flat ground for a future landing. */
static int edge(int d, int side)
{
    int i = d / 8, t = d % 8;
    return (half_width[side][i]*(8-t) + half_width[side][i+1]*t) / 8;
}

static void plant(int x, int y, int height, int lean, int flower)
{
    for (int i = 0; i < height; ++i) {
        int u = x + lean * i / height;
        banks[u][y-i] = i + 4 >= height && flower ? flower : REED;
        if (i && i < height/2) banks[x-i/3-1][y-i] = TEAL;
        if (i && i < height/3) banks[x+i/2+1][y-i] = MINT;
    }
}

/* The entire pine is tiled, including branches above the horizon. */
static void pine(int x, int top, int height)
{
    for (int i = 0; i < height; ++i) {
        int y = top+i;
        int half = i / 9 + (i % 9) * (2 + i/9) / 7;
        if (i % 9 == 8) half -= 1;
        if (i >= height-5) half = 1;
        for (int u = -half; u <= half; ++u) {
            if ((unsigned)(x+u) >= WIDTH) continue;
            int ink = abs(u) == half && i%9 < 3 && half > 1 ? PINE : NIGHT;
            banks[x+u][y] = ink;
        }
    }
}

static void shores(void)
{
    for (int y = HORIZON; y < HEIGHT; ++y) {
        int d = y - HORIZON;
        for (int x = 0; x < WIDTH; ++x) {
            int inset = abs(x-CENTRE) - edge(d, x >= CENTRE);
            if (inset < 0) continue;
            int colour = d < 14 ? PINE : d < 32 ? HEATHER : GRASS;
            if (inset < 7 && d < 34) colour = GRASS;
            if (y >= PATH) {
                int p = y - PATH;
                colour = p < 2 ? SUNLIT : p < 6 ? LIP : p < 18 ? TRACK :
                         p < 30 ? SHADE : p < 42 ? PINE : NIGHT;
                if ((p == 10 && x%32 < 3) || (p == 14 && x%32 == 17)) colour = LIP;
            }
            if (inset < 5) colour = y < PATH ? REED : PINE;
            if (inset < 2) colour = y < PATH ? TEAL : NIGHT;
            if (!inset && y < PATH && d%5) colour = d < 25 ? SUNLIT : MINT;
            banks[x][y] = colour;
        }
    }
    pine(18, 87, 63);
    pine(37, 107, 43);
    pine(69, 107, 43);
    pine(84, 121, 29);
    pine(236, 121, 29);
    pine(253, 107, 43);
    pine(285, 107, 43);
    pine(306, 87, 63);

    /* Repeat tufts and flowers at tile boundaries so they share art. */
    for (int x = 0; x < WIDTH; ++x) {
        int distance = abs(x - CENTRE);
        if (distance < FIELD_EDGE) continue;
        for (int y = 150; y < 157; ++y)
            banks[x][y] = y < 152 + (x%8)*3%5 ? HEATHER : GRASS;
        if (x%32 == 4) {
            banks[x][167] = banks[x+1][167] = LILAC;
            banks[x+9][161] = TEAL;
        }
        if (distance >= FLOWER_EDGE && x%32 == 20) {
            plant(x, 188, 7, -2, 0);
            banks[x-2][182] = banks[x][182] = PINK;
            banks[x-1][181] = banks[x-1][183] = SUNLIT;
            plant(x+6, 190, 5, 1, 0);
        }
        if (distance >= TUFT_EDGE && x%64 == 7) {
            plant(x, 190, 9, 2, 0);
            banks[x][182] = banks[x+2][182] = LILAC;
            banks[x+1][181] = banks[x+1][183] = PINK;
        }
        if (distance >= TUFT_EDGE && x%8 == 2) banks[x][189] = TEAL;
        if (x%16 == 2 && distance > BLADE_EDGE) {
            for (int i = 0; i < 12; ++i) {
                static const int blades[12] = {2, 1, 4, 2, 0, 1, 3, 1, 2, 1, 1, 0};
                int top = 222 - blades[i];
                for (int y = top; y <= 224; ++y) banks[x+i][y] = PINE;
                for (int y = 235 - blades[11-i]; y <= 238; ++y) banks[x+i][y] = NIGHT;
            }
        }
    }
    /* Little stands of rushes on the near bank. */
    for (int x = 8; x < WIDTH; x += 24) {
        if (abs(x - CENTRE) < RUSH_EDGE) continue;
        plant(x, 240, 15, 2, 0);
        plant(x-3, 239, 10, -3, 0);
        plant(x+4, 239, 8, 2, 0);
    }
    /* Near reeds rise above the water's edge. Leave the path clear. */
    for (int side = -1; side <= 1; side += 2) {
        int x = CENTRE + side * FAR_REEDS;
        plant(x, 165, 14, -side*3, OCHRE);
        plant(x+side*5, 167, 11, side*3, PINK);
        plant(x+side*8, 170, 8, side, 0);
        x = CENTRE + side * NEAR_REEDS;
        for (int i = 0; i < STEM_COUNT; ++i) {
            /* Draw random values separately for a stable order on
               both GCC and Clang. */
            int height = 14 + noise(13);
            int lean = noise(10) - 5;
            plant(x+side*4*i, 235+i, height, lean, i%2 ? 0 : OCHRE);
        }
    }
}
