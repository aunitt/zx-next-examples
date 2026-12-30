/* Build on the host. Keep owl.txt readable in rows, but store each
   pose in columns so the blitter can copy it directly into Layer 2. */
#include <stdio.h>
#include <string.h>
#include "flight.h"

static int pack(FILE *out, int start)
{
    const char *inks = ".123456789ABCDEF";
    unsigned char columns[WIDTH][HEIGHT];
    char row[WIDTH + 3];
    for (int pose = start; pose < start + PER_BANK; ++pose) {
        for (int y = 0; y < HEIGHT; ++y) {
            if (scanf("%98s", row) != 1 || strlen(row) != WIDTH) {
                fprintf(stderr, "Expected %d pixels in pose %d row %d\n", WIDTH, pose, y);
                return 1;
            }
            for (int x = 0; x < WIDTH; ++x) {
                const char *ink = strchr(inks, row[x]);
                if (!ink) {
                    fprintf(stderr, "Unknown pixel '%c' in pose %d row %d\n", row[x], pose, y);
                    return 1;
                }
                columns[x][y] = ink == inks ? 0 : 32 + (ink - inks);
            }
        }
        if (fwrite(columns, 1, sizeof columns, out) != sizeof columns) return 1;
    }
    return 0;
}

int main(void)
{
    const char *paths[] = {"build/bank16.bin", "build/bank17.bin"};
    char extra;
    for (int i = 0; i < POSE_COUNT / PER_BANK; ++i) {
        FILE *out = fopen(paths[i], "wb");
        if (!out || pack(out, i * PER_BANK) || fclose(out)) return 1;
    }
    return scanf(" %c", &extra) != EOF || ferror(stdin);
}
