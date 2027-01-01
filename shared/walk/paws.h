#include "contact.h"
#include "../footsteps.h"
#ifdef FALLEN_LOG
#include "knock.h"
#endif

/* One byte carries the paw and its screen position to the CTC interrupt.
   The interrupt owns the sound from the scuff to the end of the thud. */
static volatile uint8_t paw_request;
static uint8_t middle, right_channel;

static void check_paws(uint8_t current_pose, int16_t x)
{
    static Gait gait = {FRONT, 0};
    uint8_t request = contact(&gait, current_pose, x);
#ifdef FALLEN_LOG
    /* Replace a coincident footstep before posting the single byte
       to the interrupt. A quick turn must let the knock finish. */
    if (knock_pending) {
        knock_pending = 0;
        gait.cooldown = MIN_GAP;
        request = KNOCK | balance(x);
    }
#endif
    if (request) paw_request = request;
}

static void init_paws(void)
{
    /* AY 2 has its own mixer and noise generator. Keep AY 0 and AY 1
       centred. In both layouts A is left, but B and C trade places. */
    uint8_t acb = ZXN_READ_REG(REG_PERIPHERAL_3) & RP3_STEREO_ACB;
    middle = acb ? 2 : 1;
    right_channel = acb ? 1 : 2;
    ZXN_WRITE_REG(REG_PERIPHERAL_4, ZXN_READ_REG(REG_PERIPHERAL_4) & ~AY2_MONO);
    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_2;
    silence();
    /* Mixer bits are active low. Enable only the middle tone and
       the two outside noise channels. Silence a part with volume 0. */
    ay_write(MIXER, 0x3f & ~((1 << middle) | 8 | (8 << right_channel)));
}

static uint8_t quieter(uint8_t level, uint8_t cut)
{
    return level > cut ? level - cut : 0;
}

static void play_paw(const Step *row, uint8_t pan)
{
    /* One centred oscillator keeps the thud intact even on a mono
       speaker. The outer voices share the same noise, so the scuff
       can move from side to side without two tones fighting. */
    uint8_t noise = row->noise ? row->volume : 0;
    /* Drop the thud two AY levels to sit below the tune. */
    uint8_t tone = row->tone ? quieter(row->volume, 2) : 0;

    ay_write(TONE_A_FINE + 2 * middle, (uint8_t)row->tone);
    ay_write(TONE_A_COARSE + 2 * middle, row->tone >> 8);
    ay_write(NOISE_PERIOD, row->noise);
    ay_write(VOLUME_A + middle, tone);
    /* At the centre both scuffs lose two AY levels. At a camera
       limit the nearer speaker loses none and the farther loses four. */
    ay_write(VOLUME_A, quieter(noise, pan - PAN_LEFT));
    ay_write(VOLUME_A + right_channel, quieter(noise, PAN_RIGHT - pan));
}

static void tick_paws(void)
{
    static const Step *next;
    static uint8_t remaining, pan;
    uint8_t request = paw_request;
    if (request) {
        paw_request = 0;
#ifdef FALLEN_LOG
        if (request & KNOCK) {
            next = knock;
            pan = request & ~KNOCK;
        } else
#endif
        {
            next = steps + (request & OTHER_PAW ? SECOND_FOOT : 0);
            pan = request & ~OTHER_PAW;
        }
        remaining = 0;
    }
    if (!next) return;
    if (remaining) {
        --remaining;
        return;
    }

    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_2;
    /* The silent gap and the end marker both have volume zero. */
    if (next->volume) {
        play_paw(next, pan);
        remaining = next->frames - 1;
        ++next;
    } else {
        silence();
        next = NULL;
    }
    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_0;
}
