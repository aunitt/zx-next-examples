#include "perch.h"

enum { SPLIT_PAIR = (SPLIT_LINE * 2 + 2) / 3 };
static uint8_t singing;
static uint16_t stop_at;
/* Shared with write_pair in sample.asm. Only the main loop writes
   these bytes, so music interrupts leave the current pair alone. */
Gains gains;
uint8_t pair_sample;
extern void write_pair(uint16_t address) __z88dk_fastcall;

#ifdef RIVERBANK
#include "burst.h"
#endif

static void fill_pairs(uint8_t first, uint8_t end)
{
    uint8_t old1, old2;
    /* Overwrite a full frame with silence after the last sample.
       Otherwise the Copper would keep replaying the tail. */
    if (played >= stop_at + pairs) return;
    old1 = ZXN_READ_MMU1();
    old2 = ZXN_READ_MMU2();
    ZXN_WRITE_MMU1(BIRD_PAGE);
    ZXN_WRITE_MMU2(BIRD_PAGE + 1);
#ifdef RIVERBANK
    refill(first, end);
#else
    for (uint8_t i = first; i < end; ++i) {
        pair_sample = played < stop_at ? *(const uint8_t *)(WINDOW + played) : SILENT;
        ++played;
        write_pair(sound_slot[i]);
    }
#endif
    ZXN_WRITE_MMU2(old2);
    ZXN_WRITE_MMU1(old1);
}

static void start_bird_frame(void)
{
    static Visit visit;
    static uint8_t held, audition;
    int16_t dx = PERCH_X - (int16_t)world.fox;
    uint8_t phrase = listen(&visit, dx);
    uint8_t down = in_key_pressed(IN_KEY_SCANCODE_d) != 0;

    /* D keeps Example 25's centred playback for comparison. Automatic
       calls use the quiet gap between the two parts of the recording. */
    if ((down && !held) || phrase) {
        audition = down && !held;
        played = !audition && phrase == FAREWELL ? PAUSE : 0;
        stop_at = !audition && phrase == GREETING ? PAUSE : bird_length;
    }
    held = down;
    gains = pan(audition ? 0 : dx);
    /* Offsets in twitter.bin. Close the beak in the three quiet
       gaps of this particular recording, at either frame rate. */
    singing = !audition && played < stop_at &&
        (played < 1450 || (played >= 1650 && played < 4050) ||
         (played >= 4450 && played < 5500) || (played >= 5800 && played < 7030));
    fill_pairs(0, SPLIT_PAIR);
}

static void finish_bird_frame(void)
{
    fill_pairs(SPLIT_PAIR, pairs);
}
