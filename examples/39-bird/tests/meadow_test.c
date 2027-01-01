#include <assert.h>
#include "perch.h"

static void pass(int side)
{
    Visit visit = {0};
    for (int x = 200; x >= -200; --x) {
        uint8_t expected = x == HEARING ? GREETING :
                           x == 20 ? SONG : x == -60 ? FAREWELL : QUIET;
        assert(listen(&visit, side * x) == expected);
        for (int wait = 0; wait < 100; ++wait)
            assert(listen(&visit, side * x) == QUIET);
    }
    assert(listen(&visit, -side * HEARING) == GREETING);
}

int main(void)
{
    pass(1);
    pass(-1);
    Visit visit = {0};
    assert(listen(&visit, HEARING) == GREETING);
    assert(listen(&visit, HEARING + 1) == QUIET);
    assert(listen(&visit, HEARING) == QUIET);
    assert(listen(&visit, -8) == SONG);
    assert(listen(&visit, 70) == QUIET); /* Turn back before the last phrase. */
    assert(listen(&visit, 2000) == QUIET); /* Shortcut to the wood. */
    assert(listen(&visit, HEARING) == GREETING);

    Gains previous = pan(0);
    assert(previous.left == previous.right && previous.left > 0);
    for (int dx = 1; dx <= 3200; ++dx) {
        Gains a = pan(dx), b = pan(-dx);
        assert(a.left == b.right && a.right == b.left);
        assert(a.left <= a.right);
        assert(a.left <= previous.left && a.right <= previous.right);
        if (dx >= REARM) assert(!a.right);
        if (dx == HEARING) assert(a.right > a.left);
        previous = a;
    }
    return 0;
}
