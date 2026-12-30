#include "../../shared/apple.h"
#include "../../shared/ay_effect.h"

/* Only this one-byte request crosses from the main loop to the ISR.
   The interrupt owns the table position and the time left in each row. */
static volatile uint8_t chime_requested;

static void check_chime_key(void)
{
    static uint8_t held;
    uint8_t down = in_key_pressed(IN_KEY_SCANCODE_c) != 0;
    if (down && !held) chime_requested = 1;
    held = down;
}

static void init_chime(void)
{
    /* Enable chip selection without changing the stereo layout.
       Set AY 1 to mono before init_audio() saves the settings for B. */
    ZXN_WRITE_REG(REG_PERIPHERAL_3, ZXN_READ_REG(REG_PERIPHERAL_3) | RP3_ENABLE_TURBOSOUND);
    ZXN_WRITE_REG(REG_PERIPHERAL_4, ZXN_READ_REG(REG_PERIPHERAL_4) | AY1_MONO);
    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_1;
    silence();
    ay_write(MIXER, 0x3f);
    /* init_audio() selects AY 0 next, still with interrupts disabled. */
}

static void tick_chime(void)
{
    static const Step *next;
    static uint8_t remaining;

    if (chime_requested) {
        chime_requested = 0;
        next = apple;
        remaining = 0;
    }
    if (!next) return;
    if (remaining) {
        --remaining;
        return;
    }

    /* Chip and register selection share port $FFFD. Stay inside the
       interrupt until AY 0 is selected again, ready for tick() or B. */
    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_1;
    if (next->frames) {
        play_step(next);
        remaining = next->frames - 1;  /* This tick counts as the first. */
        ++next;
    } else {
        ay_write(VOLUME_A, 0);
        next = NULL;
    }
    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_0;
}
