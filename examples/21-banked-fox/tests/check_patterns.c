#include <stdio.h>
#include <ctype.h>
#include "../../../shared/grouped_fox_art.h"

/* JNEXT logged one hex digit per sprite port write. Reassemble the
   four 16x16 patterns in each pose and compare with the original art. */
int main(void)
{
    for (size_t pose = 0; pose < sizeof artwork / sizeof artwork[0]; ++pose) {
        for (int i = 0; i < 32 * 32; ++i) {
            int tile = i / 256;
            int x = 16 * (tile % 2) + i % 16;
            int y = 16 * (tile / 2) + (i / 16) % 16;
            char pixel = artwork[pose][y][x];
            if (toupper(getchar()) != (pixel == '.' ? '0' : pixel)) {
                fprintf(stderr, "Unexpected fox pixel in pose %zu at (%d,%d)\n", pose, x, y);
                return 1;
            }
        }
    }
    if (getchar() != EOF || ferror(stdin)) return 1;
    puts("All fox patterns match the original drawings");
    return 0;
}
