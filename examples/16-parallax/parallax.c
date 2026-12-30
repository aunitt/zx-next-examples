#include "../../shared/tilemap/walk.h"

int main(void)
{
    setup_walk();
    for (;;) {
        wait_for_frame();
        walk_frame();
    }
}
