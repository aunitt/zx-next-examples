#include <assert.h>
#include "../fare.h"

static void visit(uint8_t apples, uint8_t expected)
{
    Conversation c = {0};
    assert(converse(&c, 0, 0, apples) == NO_BUBBLE);
    assert(converse(&c, 1, 1, apples) == NO_BUBBLE);
    for (int i = 0; i < PRICE_FRAMES; ++i) {
        assert(converse(&c, 1, 0, apples) == PRICE);
        assert(c.age == i);
        if (i == 20) {
            assert(converse(&c, 1, 1, apples) == NO_BUBBLE);
            assert(c.age == i);
        }
    }
    assert(converse(&c, 1, 0, apples) == expected && !c.age);
    /* Waiting several times round an eight-bit clock never restarts
       the speech. Walking away and returning does. */
    for (int i = 0; i < 1000; ++i)
        assert(converse(&c, 1, 0, apples) == expected);
    assert(!mouth_open(c.age));
    assert(converse(&c, 0, 0, apples) == NO_BUBBLE);
    assert(converse(&c, 1, 0, apples) == PRICE && !c.age);
}

int main(void)
{
    for (int i = 0; i < FARE_APPLES; ++i) visit(i, LOOK_AGAIN);
    visit(FARE_APPLES, WELCOME);
    visit(FARE_APPLES + 1, WELCOME);

    Conversation c = {WELCOME, 10, FARE_APPLES};
    assert(converse(&c, 1, 0, 0) == PRICE && !c.age);
    for (int i = 0; i < PRICE_FRAMES; ++i) converse(&c, 1, 0, 0);
    assert(c.message == LOOK_AGAIN);
    assert(mouth_open(0) && !mouth_open(6) && mouth_open(12));
    for (int i = TALK_FRAMES; i < 256; ++i) assert(!mouth_open(i));
    return 0;
}
