# 23 · Background music

**Foxglove Lane** starts as the sun appears. Hold **P** to walk, then hold **Space** when the owl crosses the sun. The owl hangs in the air while the mountains move and the tune plays on. Now tap **B**. The music stops and the walk continues. Tap **B** again to pick up where you left off.

Run `make run` here, or open `23-music.nex` on a Next with **core 3.03.03 or later** for the owl blitter. The [controls from Example 22](../22-sunset-border/) still work. **O** walks left, **F** matches the mountain speed to the camera, **M** hides Layer 2 and **T** hides the foreground.

## Two clocks in one scene

[Example 13](../13-ctc-music/) plays the tune while drawing the score. Here the [same player](../../shared/foxglove.h) drives the three voices of AY 0 while the [scrolling scene](../../shared/owl/scrolling.c) draws the fox and owl. The [score display and its keys](../../shared/foxglove_display.h) stay with the earlier music examples.

| What wakes the CPU? | What happens next? |
| --- | --- |
| [Line interrupt](../../shared/line_interrupt.h) at raster line 224 | The frame counter advances. The main loop prepares the sprites, tilemap and Copper changes for the next picture. |
| [CTC 1 interrupt](../../shared/music_clock.h) every 560,000 master clocks | The [music handler](../../shared/owl/background.h) advances the tune by one tick unless paused. At 28 MHz this gives 50 ticks per second. |

Both interrupts can wake a `HALT`. The frame wait checks the counter and goes back to sleep if only the music needed attention. A 60 Hz display gets more pictures per beat. The exact tempo depends on the master clock.

Three details let these two jobs share the machine.

- The handler writes to the AY ports. It leaves the graphics registers and DMA programming alone.
- The interrupt table, handler, score and stack sit above the two 8 KiB slots that the scrolling code temporarily remaps. The music can read the next note even during a column exchange.
- **B** briefly disables interrupts while changing the pause flag and silencing all three voices. Otherwise a tick could select a different AY register between the two writes that set a volume.

## What if the music takes a whole scanline?

Imagine the main loop reads line 116. The CTC interrupts, the player starts a note, and the next read returns 118. Waiting for **exactly 117** would stall the scene until the next frame.

The [two raster waits](../../shared/owl/raster.h) use the order of events in each frame.

1. After the line 224 interrupt, wait for the beam to wrap into the sky. Check the high byte too, since line 256 also has a low byte of zero. The tilemap edge can safely change while the sky is visible.
2. Once in the new frame, wait until line 117 **or later**. That is picture row 149, just below the foothills. The blitter can now restore the old owl, scroll the mountains and draw the new pose.

The first wait also runs when the camera stands still. Otherwise the second wait could see line 224, decide it was past 117 and draw a frame too early.

## Try the timing tests

- `make unit` runs the [native test](tests/raster_test.c) without an emulator. It feeds the real waits a sequence of register reads, including a jump from 310 to 1 and another from 116 to 118. An extra read fails the test immediately.
- `make test` runs the [music checks](tests/music.jds) during the [owl flight](../20-scrolling-owl/tests/flight.jds). The clocks gradually drift past each other. JNEXT must observe the actual interrupt handler spanning **both** target lines on separate occasions, with one flight update per frame. It also checks the AY deadlines through a full loop, pause and resume, and the unchanged pictures at 50 and 60 Hz.
- `make record` follows the flight without pausing the music. Listen to `build/music.wav` or inspect the AY register writes in `build/music.csv`.
