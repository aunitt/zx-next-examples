# 13 · CTC music clock

![Three missed display updates while Foxglove Lane keeps playing](tests/skipped.png)

Listen to **Foxglove Lane** in [Example 12](../12-line-interrupt/) and press **S**. The player holds a note a little longer as the main loop skips three updates. Now run `13-ctc.nex` and press **S** again. The picture still hesitates, but the music keeps its beat.

[Main loop and music interrupt](music.c) · [Timer setup](../../shared/music_clock.h) · [Line interrupt](../../shared/line_interrupt.h) · [Shared player](../../shared/foxglove.h)

## Try it

Run `make run` here or launch the program from the Next's Browser. The screen has three counters.

| Counter | What it measures |
| --- | --- |
| Frames | Video frame interrupts since startup or the last clear |
| AY ticks | Music updates played since startup or the last clear |
| Missed | Display updates skipped by the main loop |

- Press **S** to skip three display updates. **Missed** goes up by three. The counters on screen catch up together when the main loop draws again.
- Press **Space** to pause. **Frames** keeps counting and **AY ticks** stops. Press **Space** again to resume.
- Press **C** to clear all three counts without moving the cursor or changing the sound.
- Press **1**, **2** or **3** to mute and unmute individual parts. **R** restarts the tune with the same mutes and keeps the counters.

## Two interrupts, two jobs

The [line interrupt](../../shared/line_interrupt.h) still counts frames at line 224. The new [music interrupt](music.c) calls `tick()` to advance the score, shape the three volume envelopes and write to the AY. Both can wake the CPU from `HALT`. After a music interrupt, `wait_for_frame()` checks the frame count and goes back to sleep if the next display update is still some way off.

The Next's [counter/timer circuit](https://wiki.specnext.dev/CTC) connects the output of one channel to the input of the next. [Example 07](../07-dma-timing/) used one timer as a stopwatch. Here we need a longer period, so [music_clock.h](../../shared/music_clock.h) links two channels.

| Stage | Setting | Output at a 28 MHz master clock |
| --- | --- | --- |
| CTC 0, timer | Divide by 16 and count 175 steps | 10,000 pulses per second |
| CTC 1, counter | Count 200 pulses | 50 interrupts per second |

Only channel 1 needs to interrupt the CPU. We install its handler at vector 8 and enable channel 1 in [NextReg `$C5`](https://wiki.specnext.dev/NextReg:$C5). With the [IM 2 prefix](https://wiki.specnext.dev/NextReg:$C0) set to zero, the line interrupt uses vector 0, CTC 0 would use 6 and CTC 1 uses 8. We arm the counter first so it sees the very first timer pulse.

Each music tick takes **560,000 master clocks**. At 28 MHz that gives 20 ms per tick. Six ticks per column and four columns per beat give 125 beats per minute. The tune no longer speeds up just because the display draws more frames per second. The exact tempo still depends on the master clock, which [varies with video timing](https://wiki.specnext.dev/Refresh_Rates). Even at a nominal 50 Hz the two counts can drift apart.

## Drawing without interrupting the music

The player records the bar, column and notes currently sounding. The main loop briefly disables interrupts to apply any key changes and take a consistent copy. This also protects the AY register pair when **Space** silences the chip. Interrupts are back on before we draw any text.

When the display falls behind, it draws the latest position and erases the previous highlight. There is no queue of old notes to play back. This works because **S** leaves interrupts enabled. A long stretch of code with interrupts disabled could still spoil the timing.

## Checking the beat in JNEXT

Run `make test`. The [debugger script](tests/controls.jds) watches the write that starts CTC 0. It then checks the write to AY volume A on every tick against the original start time. The small allowance covers interrupt entry and the extra pitch writes at the start of a note. A late write cannot shift the following deadline.

The script skips three display updates twice and changes the emulated refresh setting from 50 to 60 Hz between skips. It checks more than a full eight-bar loop before trying pause and restart. The program itself leaves your display settings alone.

![More display frames than AY ticks after changing the emulator to 60 Hz](tests/faster.png)
