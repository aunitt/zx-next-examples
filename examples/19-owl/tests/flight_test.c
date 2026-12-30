#include <assert.h>
#include <stdio.h>
#include "../../../shared/owl/flight.h"

int main(void)
{
    Flight bird;
    unsigned poses = 0, counts[VIEW] = {0};
    for (int t = 0; t < PERIOD; ++t) {
        position(&bird, t);
        assert(bird.pose < POSE_COUNT);
        assert(bird.width <= WIDTH && bird.width + bird.skip <= WIDTH);
        assert(bird.top + HEIGHT <= 128);
        if (bird.width) poses |= 1u << bird.pose;
        /* Project every pixel independently, including both clipped edges. */
        for (int x = 0; x < VIEW; ++x) {
            int column = x - (VIEW - t);
            int drawn = x >= bird.left && x < bird.left + bird.width;
            assert(drawn == (column >= 0 && column < WIDTH));
            if (drawn) {
                assert(x - bird.left + bird.skip == column);
                ++counts[x];
            }
        }
    }
    assert(poses == (1u << POSE_COUNT) - 1);
    for (int x = 0; x < VIEW; ++x) assert(counts[x] == WIDTH);
    puts("Every pose, clip and source column checked for a full flight");
}
