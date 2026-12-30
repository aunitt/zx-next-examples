#include <arch/zxn.h>
#include <intrinsic.h>
#include <stdint.h>

#include "ay.h"
#include "foxglove_score.h"

/* Values are AY volumes (0..15), one per tick from the start of a
   note. The last value lasts until the next note or rest. */
static const uint8_t envelope[VOICES][12] = {
    {12,11,11,11,11,10,10,10, 9, 9, 9, 8},  /* singing lead */
    {10,10, 9, 8, 7, 6, 5, 5, 4, 3, 2, 0},  /* short pluck */
    {11,10,10,10, 9, 9, 9, 8, 8, 8, 7, 7}   /* rounded bass */
};

/* Bits 0..2 also select the voices in the mute mask. */
enum {
    KEY_LEAD = 1 << LEAD, KEY_PLUCK = 1 << PLUCK, KEY_BASS = 1 << BASS,
    KEY_PAUSE = 8, KEY_RESTART = 16
};

/* In 13 the timer plays the score while the main loop draws it.
   Copy the sounding notes and cursor together before drawing. */
typedef struct {
    uint8_t bar, column, note[VOICES], changed;
} Playhead;

static volatile Playhead playing;
static volatile uint8_t next_bar, next_column, subtick, muted, paused;
static uint8_t age[VOICES], original_audio;

/* A, B and C have their own tone period registers (0/1, 2/3, 4/5).
   A tie leaves both the pitch and the current envelope age alone. */
static void start_column(void)
{
    uint8_t v;
    playing.bar = next_bar;
    playing.column = next_column;
    playing.changed = 1;
    for (v = 0; v < VOICES; ++v) {
        uint8_t event = score[next_bar][v][next_column];
        if (event == TIE) continue;
        playing.note[v] = event;
        age[v] = 0;
        if (event != OFF) {
            uint16_t period = pitches[event].period;
            ay_write(TONE_A_FINE + 2 * v, (uint8_t)period);
            ay_write(TONE_A_COARSE + 2 * v, period >> 8);
        }
    }
}

/* Each call to tick() advances the envelopes. Only one tick in six
   starts a new column. Muted voices keep time with the others. */
static void tick(void)
{
    uint8_t v;
    if (!subtick) start_column();
    for (v = 0; v < VOICES; ++v) {
        uint8_t volume = envelope[v][age[v]];
        if (!playing.note[v] || (muted & (1 << v))) volume = 0;
        ay_write(VOLUME_A + v, volume);
        if (age[v] + 1 < sizeof envelope[v]) ++age[v];
    }

    if (++subtick == TICKS_PER_COLUMN) {
        subtick = 0;
        if (++next_column == COLUMNS) {
            next_column = 0;
            if (++next_bar == BARS) next_bar = 0;
        }
    }
}

static void silence(void)
{
    ay_write(VOLUME_A, 0);
    ay_write(VOLUME_B, 0);
    ay_write(VOLUME_C, 0);
}

/* Send all three parts to both speakers, independent of ABC/ACB.
   Restore the previous mono setting while the tune is paused. */
static void set_output(void)
{
    if (paused) silence();
    ZXN_WRITE_REG(REG_PERIPHERAL_4, paused ? original_audio : original_audio | AY0_MONO);
}

static void apply_keys(uint8_t pressed)
{
    if (!pressed) return;

    muted ^= pressed & (KEY_LEAD | KEY_PLUCK | KEY_BASS);
    /* Restart keeps the selected parts, even when starting from pause. */
    if (pressed & KEY_RESTART) {
        next_bar = next_column = subtick = paused = 0;
    } else if (pressed & KEY_PAUSE) {
        paused = !paused;
    }
    set_output();
}

static void init_audio(void)
{
    IO_TURBOSOUND = IT_ENABLE_LR | IT_SELECT_PSG_0;
    original_audio = ZXN_READ_REG(REG_PERIPHERAL_4);
    silence();
    ay_write(MIXER, 0x38);  /* All three tones on, all noise off. */
    set_output();
}
