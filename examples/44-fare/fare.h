#include <stdint.h>
#include "words.h"

enum { PRICE_FRAMES = 150, TALK_FRAMES = 90 };
typedef struct {
    uint8_t message, age, apples;
} Conversation;

/* Count once per video frame. Keep the reply on screen until Pip
   leaves. A jump hides the bubble and pauses the conversation. */
static uint8_t converse(Conversation *c, uint8_t at_bank, uint8_t airborne, uint8_t apples)
{
    if (!at_bank) {
        c->message = NO_BUBBLE;
        return NO_BUBBLE;
    }
    if (airborne) return NO_BUBBLE;
    if (!c->message || c->apples != apples) {
        /* R can empty the basket while Mr Badger is talking. */
        c->apples = apples;
        c->message = PRICE;
        c->age = 0;
    } else if (c->age < PRICE_FRAMES) {
        ++c->age;
        if (c->age == PRICE_FRAMES && c->message == PRICE) {
            c->message = apples >= FARE_APPLES ? WELCOME : LOOK_AGAIN;
            c->age = 0;
        }
    }
    return c->message;
}

/* Three short bursts of speech with little rests between them. */
static uint8_t mouth_open(uint8_t age)
{
    static const uint8_t beats[] = {1,0,1,1,0,0,1,0,1,0,0,1,0,1,0};
    return age < TALK_FRAMES && beats[age / 6];
}
