/* Build one more mouth for Mr Badger and one bubble for all three lines. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../43-badger/art.h"
#include "words.h"

enum { WIDTH = 16 * BUBBLE_COLS, HEIGHT = 16 * BUBBLE_ROWS,
       OUTLINE = 1, SHADOW, GOLD, PAPER, TEXT = 8 };
static unsigned char bubble[HEIGHT][WIDTH];

/* Five-bit rows, with room below the baseline for p and g. */
static const struct {
    char c;
    unsigned char rows[9];
} font[] = {
    {'A',{14,17,17,31,17,17,17}}, {'H',{17,17,17,31,17,17,17}},
    {'P',{30,17,17,30,16,16,16}}, {'T',{31,4,4,4,4,4,4}},
    {'a',{0,0,14,1,15,17,15}},    {'b',{16,16,30,17,17,17,30}},
    {'c',{0,0,15,16,16,16,15}},   {'d',{1,1,15,17,17,17,15}},
    {'e',{0,0,14,17,31,16,14}},   {'g',{0,0,15,17,17,17,15,1,14}},
    {'h',{16,16,30,17,17,17,17}}, {'i',{4,0,12,4,4,4,14}},
    {'k',{16,16,18,20,24,20,18}}, {'l',{12,4,4,4,4,4,14}},
    {'n',{0,0,30,17,17,17,17}},   {'o',{0,0,14,17,17,17,14}},
    {'p',{0,0,30,17,17,17,30,16,16}}, {'r',{0,0,22,25,16,16,16}},
    {'s',{0,0,15,16,14,1,30}},    {'t',{0,8,30,8,8,9,6}},
    {'u',{0,0,17,17,17,17,15}},   {'v',{0,0,17,17,17,10,4}},
    {'y',{0,0,17,17,17,17,15,1,14}},
    {'4',{2,6,10,18,31,2,2}},     {'!',{4,4,4,4,4,0,4}},
    {',',{0,0,0,0,0,4,4,8}},      {'.',{0,0,0,0,0,0,4}},
    {' ',{0}}
};

static void line(const char *words, int top, unsigned bit)
{
    int width = 6 * (int)strlen(words) - 1;
    if (width > WIDTH - 12) abort();
    int x = (WIDTH - width) / 2;
    for (; *words; ++words, x += 6) {
        size_t i = 0;
        while (i < sizeof font / sizeof font[0] && font[i].c != *words) ++i;
        if (i == sizeof font / sizeof font[0]) {
            fprintf(stderr, "Missing speech character %c\n", *words);
            exit(1);
        }
        for (int y = 0; y < 9; ++y)
            for (int col = 0; col < 5; ++col)
                if (font[i].rows[y] & (16 >> col))
                    bubble[top+y][x+col] |= bit;
    }
}

static void balloon(void)
{
    /* Round the corners, then taper the tail towards the cap. */
    static const int inset[] = {6,4,3,2,1,1,0};
    for (int y = 0; y <= 26; ++y) {
        int edge = y < 6 ? inset[y] : y > 20 ? inset[26-y] : 0;
        for (int x = edge; x < WIDTH - edge; ++x) {
            int side = x < WIDTH/2 ? x : WIDTH - 1 - x;
            int colour = TEXT;
            if (side == edge || !y || y == 26) colour = OUTLINE;
            else if (side == edge + 1 || y == 25 || y == 1) colour = GOLD;
            else if (y < 4) colour = PAPER;
            bubble[y][x] = colour;
        }
    }
    for (int y = 0; y < 7; ++y)
        for (int x = 54 + y; x <= 66 - y; ++x)
            bubble[25+y][x] = x == 54+y || x == 66-y ? OUTLINE : PAPER;
    for (int y = HEIGHT-1; y > 0; --y)
        for (int x = 1; x < WIDTH; ++x)
            if (!bubble[y][x] && bubble[y-1][x-1]) bubble[y][x] = SHADOW;

    char price[32];
    snprintf(price, sizeof price, "%d apples to cross.", FARE_APPLES);
    line("Hello, Pip!", 4, PRICE);
    line(price, 15, PRICE);
    line("Have another look", 4, LOOK_AGAIN);
    line("along the lane!", 15, LOOK_AGAIN);
    line("Thank you, Pip!", 4, WELCOME);
    line("All aboard!", 15, WELCOME);
}

static void open_mouth(void)
{
    /* Same palette as 43. Leave the fur and coat exactly as drawn. */
    static const char key[] = ".xksgawhtvmrboyp";
    for (int y = 16; y < 32; ++y) {
        char row[16];
        memcpy(row, &badger[y][16], sizeof row);
        if (y == 17) memcpy(row, "xxxx", 4);
        if (y == 18) memcpy(row, "xrrx", 4);
        if (y == 19) memcpy(row, "xxx", 3);
        for (int x = 0; x < 16; x += 2) {
            const char *a = strchr(key, row[x]), *b = strchr(key, row[x+1]);
            if (!a || !b) abort();
            putchar((a-key)*16 + (b-key));
        }
    }
}

int main(void)
{
    open_mouth();
    balloon();
    for (int top = 0; top < HEIGHT; top += 16)
        for (int left = 0; left < WIDTH; left += 16)
            for (int y = top; y < top+16; ++y)
                for (int x = left; x < left+16; x += 2)
                    putchar(bubble[y][x]*16 + bubble[y][x+1]);
    return fflush(stdout) || ferror(stdout);
}
