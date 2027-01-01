#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include "../river.h"
#include "../waves.h"

int main(void)
{
    int widest = 0;
    for (int row = 0; row < STRIPS; ++row) {
        int minimum = BIAS, maximum = BIAS;
        for (int frame = 0; frame < 256; ++frame) {
            int x = displacement(row, frame);
            int next = displacement(row, (uint8_t)(frame + 1));
            /* Check the wrap back to phase zero too. */
            assert(abs(next - x) <= 1);
            assert(x > 0 && x < 2 * BIAS);
            if (x < minimum) minimum = x;
            if (x > maximum) maximum = x;
        }
        assert(minimum < BIAS && maximum > BIAS);
        if (row == 0) assert(maximum - minimum <= 2);
        if (maximum - minimum > widest) widest = maximum - minimum;
    }
    assert(widest >= 12);
    return 0;
}
