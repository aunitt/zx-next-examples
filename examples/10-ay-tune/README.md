# 10 · An AY tune

![Foxglove Lane playing its first bar](tests/playing.png)

**Foxglove Lane** is an original eight-bar tune for one AY chip. It starts automatically. As you listen, the cyan cursor moves through the score and the green bar number advances from 1 to 8. Then the tune goes back to the beginning.

[Main loop](tune.c) · [Player](../../shared/foxglove.h) · [Score](../../shared/foxglove_score.h) · [Shared AY register definitions](../../shared/ay.h)

## Listen to the parts

Run `make run` here, or open `10-tune.nex` in the Next's Browser.

| Key | Action |
| --- | --- |
| **1** | Toggle the lead melody on channel A |
| **2** | Toggle the plucked accompaniment on channel B |
| **3** | Toggle the bass on channel C |
| **Space** | Pause or resume in place |
| **R** | Play from the beginning with the current mute choices |

Try pressing **1** and **2** to hear the bass alone. Bring **2** back and listen to the short plucked notes filling the gaps. Finally bring **1** back. The muted voices keep following the score, so they always rejoin in time.

Listen for the opening phrase again in bar 5. It starts the same way, then climbs higher. In bar 8 the lead leaves a little space before the last four notes carry it back into bar 1.

## Read the score

Each bar has three rows in [foxglove_score.h](../../shared/foxglove_score.h), one for each voice. Read the rows together from left to right. Each group of four columns lasts one beat.

| In the score | On the grid | What the player does |
| --- | --- | --- |
| `Fs5` | `F` | Start F sharp in octave 5. The green note readout shows `F#5`. |
| `TIE` | `-` | Continue the previous note without restarting its volume changes. |
| `OFF` | `.` | Set the voice's volume to zero for a rest. |

For example, the lead starts with `Fs5, TIE, TIE, E5`. The first note lasts three columns. The E starts in the last quarter of the beat. Try changing the first tie to another `Fs5` and listen for the extra attack.

## From notes to sound

The AY takes a tone period. The table in [foxglove_score.h](../../shared/foxglove_score.h) uses a nominal 1.75 MHz clock and rounds each period to the nearest integer. For example, A4 at 440 Hz gives `1750000 / (16 × 440) ≈ 249`. A smaller period produces a higher pitch.

At the start of each column, `start_column()` writes the low and high bytes of new periods to registers 0–5. The mixer enables the three tones and keeps noise off. AY 0 is temporarily routed to both speakers so each part is audible on either side. Pause silences all three voices and restores the previous mono setting.

Every frame, `tick()` writes a volume to registers 8, 9 and 10. Each row of `envelope` in [foxglove.h](../../shared/foxglove.h) gives one voice its shape. The pluck fades to zero in twelve frames. The lead and bass settle at a quieter level that lasts until the next note or rest.

## Timing and recording

The main loop waits for [scanline 224](../../shared/frame.h). At 50 Hz, six frames per column and four columns per beat give 125 beats per minute. Eight bars last about 15 seconds. At 60 Hz the same code plays faster, at 150 beats per minute. The pitch table stays the same. [Example 12](../12-line-interrupt/) plays the same score using a line interrupt.

Run `make record` here to save roughly two passes of the tune from JNEXT to `build/tune.wav`. The recording is for listening. `make test` checks the screen while playing, muting, pausing and restarting using the [keyboard script](tests/controls.jds).
