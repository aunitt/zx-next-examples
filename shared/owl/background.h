#include "../foxglove.h"
#include "../line_interrupt.h"
#include "../music_clock.h"
#include "raster.h"
#ifdef AY_CHIME
#include "chime.h"
#endif

#ifdef FOOTSTEPS
#include "../walk/paws.h"
#endif

/* Keep all playback code and data above the two slots that the
   scrolling code pages in and out. tick() writes only the AY ports. */
IM2_DEFINE_ISR(music_isr)
{
    if (!paused) tick();
#ifdef AY_CHIME
    /* The effect has its own clock position, even during a pause. */
    tick_chime();
#endif
#ifdef FOOTSTEPS
    tick_paws();
#endif
}

static void start_background_music(void)
{
    /* setup_trail() has disabled interrupts. Install both handlers
       before the first wait enables them. */
#ifdef AY_CHIME
    init_chime();
#endif
#ifdef FOOTSTEPS
    init_paws();
#endif
    init_audio();
    start_frame_clock();
    im2_install_isr(CTC1_VECTOR, music_isr);
    start_music_clock();
}

static void next_frame(void)
{
    static uint32_t last;
    last = wait_for_frame(last, 1);
}

static void check_audio_keys(void)
{
    static uint8_t held;
    uint8_t down = in_key_pressed(IN_KEY_SCANCODE_b) != 0;
    if (down && !held) {
        /* Pausing silences the AY. Don't let a tick come between
           selecting an AY register and writing its value. */
        intrinsic_di();
        apply_keys(KEY_PAUSE);
        intrinsic_ei();
    }
    held = down;
#ifdef AY_CHIME
    check_chime_key();
#endif
}
