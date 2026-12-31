/* Slice the drawings into 8x8 tiles on the build machine. A dot lets
   Layer 2 through on the far bank, or keeps the field colour up close.
   D and E are new leaf colours, F is the mushroom cap. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "plants.h"

static const char *const art[PLANTS][16] = {
    [FERN] = {
        ".............EE.........",
        "............EED.........",
        "........C..DED..........",
        ".......CEED.D..CE.......",
        ".......DEED.D.CED.......",
        "..EE.....DDDD.DD....E...",
        "..DEEE..EE.DDD...EEE....",
        "...DDDDEEE.DD.EEDDD.....",
        ".....DDDD.DDD.DDD..EE...",
        ".EED...DDDDDDD...EEDD...",
        "..DEEDD..DDD.DDEEDD.....",
        "...DDDDDD.D4DDD4..DDDD..",
        ".....444DD444D4.DDDD....",
        "..DDDDDD444444444DD.....",
        "....4444444444444444....",
        ".44444444444444444444..."
    },
    [BRAMBLE] = {
        "...........ED...........",
        ".......EE..DD...EE......",
        "......DEEED4..EED.......",
        "....D...DDD4.DEED.......",
        "....DEEE..D4DD..DD.E....",
        "...EE.DDD444D...DEED....",
        "..EDD.DDD4B4DD.EED4.....",
        "...DD44B44F444DDD4..EE..",
        ".ED.444F4DDDD44B44.EED..",
        ".DD4444DEEEDD44F444D4...",
        "...444DED444D444DD444DD.",
        "D.DD4444444444DDDEED4D..",
        ".DD44DDDD44DD4444DD444..",
        "..444D4444444444444444D.",
        "44444444444444444444444.",
        "444444444444444444444444"
    },
    [LEAVES] = {
        "........................",
        "....EE..................",
        "....DEE..........E......",
        ".....DED..DE....EE......",
        "......DEDDDEE..EED......",
        "..ED...DD4DDDDDED.......",
        "...DED..D4DD4DDD..EEE...",
        "....DDED44444D4DEEDD....",
        ".....4DDD44D444DDD4.....",
        "..EEE.4DD44D44DD4..DE...",
        "..DEDDD4444444444DDD....",
        "....4444DD44444DD44.....",
        ".DDDD444444444444444DD..",
        "..4444444444444444444...",
        "4444444444444444444444..",
        "444444444444444444444444"
    },
    [CAPS] = {
        "........................",
        "........................",
        "........................",
        "...........44444........",
        "..........4FF1FF4.......",
        ".........4F11FFFF4......",
        "........4FFFFFF1FF4.....",
        "........4FF1FFFFFF4.....",
        "....444..4AAAAAAA4......",
        "...4F1F4..4411A44..C....",
        "..4FFFFF4..411A4..ED....",
        "..4AAAAA4..411A4.EED....",
        "...44144.E.411A4DD4.E...",
        ".ED.414.DD44114444DD....",
        "..44444444444444444.....",
        "........................"
    },
    [ROOT] = {
        "........................",
        "........................",
        "........................",
        ".......E...C............",
        ".......DE.ED............",
        ".....E..DDD.............",
        "......DD44444...........",
        ".......4AA3344..........",
        "......4A334434..E.......",
        "....44A33443344D........",
        "..443334434443344.......",
        ".434444434...443344.....",
        "..4...434......4443444..",
        ".....434..........444...",
        "...4444.................",
        "........................"
    },
    [SPROUT] = {
        "........................",
        "........................",
        "........................",
        "........................",
        "........................",
        "..............CC........",
        ".............E..E.......",
        ".......CE...E..ED.......",
        "......E..E..D...........",
        "......DE.D..D....C......",
        ".........D..D..CE.......",
        "....CE...D.ED.ED........",
        ".....EEDD4.D4DD..CE.....",
        ".......DD4444DDDE.......",
        ".....4444444444444......",
        "........................"
    }
};

static int ink(int plant, char pixel)
{
    if (pixel == '.') return plant < CAPS ? 0 : 5;
    const char *inks = "0123456789ABCDEF";
    const char *match = strchr(inks, pixel);
    return match ? (int)(match - inks) : -1;
}

int main(void)
{
    FILE *out = fopen("build/plants.bin", "wb");
    if (!out) return 1;
    for (int p = 0; p < PLANTS; ++p) {
        for (int tile = 0; tile < PER_PLANT; ++tile) {
            for (int y = 0; y < 8; ++y) {
                const char *line = art[p][tile / ACROSS * 8 + y];
                if (!line || strlen(line) != ACROSS * 8) {
                    fprintf(stderr, "Check the width of plant %d, row %d\n", p, tile / ACROSS * 8 + y);
                    return 1;
                }
                for (int x = 0; x < 8; x += 2) {
                    int i = tile % ACROSS * 8 + x;
                    int a = ink(p, line[i]), b = ink(p, line[i+1]);
                    if (a < 0 || b < 0 || fputc(a * 16 + b, out) == EOF) return 1;
                }
            }
        }
    }
    return fclose(out) != 0;
}
