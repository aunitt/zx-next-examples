#include <stdint.h>

/* Middle of the post in tile column 65. Pip listens from world.fox,
   even when the camera pauses to let him turn around. */
enum { PERCH_X = 65 * 8 + 4, HEARING = 96, REARM = 128, PAUSE = 4320 };
enum { QUIET, GREETING, SONG, FAREWELL };
typedef struct {
    int8_t side;
    uint8_t phrase;
} Visit;

typedef struct {
    uint8_t left, right;
} Gains;

/* Count each landmark once per visit. Walking away from the first
   greeting or waiting by the post doesn't keep triggering it. */
static inline uint8_t listen(Visit *visit, int16_t dx)
{
    if (dx < -REARM || dx > REARM) {
        visit->phrase = QUIET;
    } else if (!visit->phrase) {
        if (dx < -HEARING || dx > HEARING) return QUIET;
        visit->side = dx < 0 ? -1 : 1;
        return visit->phrase = GREETING;
    } else {
        int16_t ahead = visit->side < 0 ? -dx : dx;
        if (visit->phrase == GREETING && ahead <= 20) return visit->phrase = SONG;
        if (visit->phrase == SONG && ahead <= -60) return visit->phrase = FAREWELL;
    }
    return QUIET;
}

/* Gains are in 32nds. Both ears get the same level at the post.
   As Pip moves away, the more distant ear fades faster. */
static Gains pan(int16_t dx)
{
    uint16_t distance = dx < 0 ? -dx : dx;
    uint8_t louder = distance < REARM ? 16 - (distance >> 3) : 0;
    uint8_t softer = distance < 56 ? 16 - (distance >> 2) : louder >> 2;
    Gains gain;
    gain.left = dx < 0 ? louder : softer;
    gain.right = dx < 0 ? softer : louder;
    return gain;
}
