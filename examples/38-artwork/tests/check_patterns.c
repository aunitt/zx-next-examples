#include <stdio.h>

/* Expected upload order in the original artwork, independent of how
   the target compiler lays out the bank or addresses the MMU window. */
static const char drawings[][257] = {
#include "../../../shared/keys.inc"
#include "../../../shared/sign.inc"
#include "../../../shared/pickup/apple.inc"
#include "../../../shared/pickup/puff.inc"
#include "../../../shared/log/log.inc"
};

int main(void)
{
    for (size_t i = 0; i < sizeof drawings / sizeof drawings[0]; ++i) {
        for (int pixel = 0; pixel < 256; ++pixel) {
            if (getchar() != drawings[i][pixel]) {
                fprintf(stderr, "Drawing %zu differs at (%d,%d)\n", i, pixel % 16, pixel / 16);
                return 1;
            }
        }
    }
    if (getchar() != EOF || ferror(stdin)) return 1;
    puts("All eight sprite patterns match their original drawings");
    return 0;
}
