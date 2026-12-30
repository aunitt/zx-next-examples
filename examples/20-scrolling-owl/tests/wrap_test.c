#include <assert.h>
#include "../../../shared/owl/wrap.h"

int main(void)
{
    Flight bird, part[2];
    for (int t = 0; t < PERIOD; ++t) {
        position(&bird, t);
        for (int offset = 0; offset < VIEW; ++offset) {
            int n = split_pose(part, &bird, offset);
            int covered = 0;
            assert(n <= 2);
            assert((n == 0) == (bird.width == 0));
            for (int i = 0; i < n; ++i) {
                assert(part[i].width > 0 && part[i].left + part[i].width <= VIEW);
                assert(part[i].top == bird.top && part[i].pose == bird.pose);
                if (i) assert(part[i].left == 0);
                for (int x = 0; x < part[i].width; ++x) {
                    assert(part[i].left + x == (bird.left + offset + covered) % VIEW);
                    assert(part[i].skip + x == bird.skip + covered);
                    ++covered;
                }
            }
            assert(covered == bird.width);
        }
    }
    return 0;
}
