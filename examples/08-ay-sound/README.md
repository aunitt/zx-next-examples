# 08 · AY sound effects

![The soundboard playing a rustle with noise enabled and tone off](tests/leaves.png)

How many sounds can we get from one channel? This example uses channel A on AY chip 0 and a plain Spectrum text screen. Each effect is a short table of numbers. The AY generates the sound as we change those numbers.

[Program](sound.c) · [Effect tables](effects.h) · [Apple chime](../../shared/apple.h) · [Shared footsteps](../../shared/footsteps.h) · [JNEXT test](tests/sound.jds)

## Try it

Run `make run` here or `make run EXAMPLE=08-ay-sound` from the [repository root](../../README.md#build-and-run). On the Next, open `08-sound.nex` in the Browser.

| Key | Effect | Listen for |
| --- | --- | --- |
| **1** | Jump | A rising pitch that fades away |
| **2** | Landing | A burst of noise over a falling tone |
| **3** | Collect apple | A bright attack with a higher, ringing tail |
| **4** | Rustling leaves | Two swells of noise |
| **5** | Footsteps | A quiet scuff and a low thud for each foot |
| **Space** | Silence | Stops the current effect |

Tap a number to play once. Holding it won't repeat the sound. Try pressing **4** and then **1** before the rustle finishes. The jump takes over immediately because there's only one voice.

## Read an effect

The first row of the jump in [effects.h](effects.h) is `{2, 490, 0, 12}`.

| Field | Value | Meaning |
| --- | ---: | --- |
| Frames | 2 | Keep these settings for two refreshes, about 40 ms at 50 Hz |
| Tone period | 490 | A longer period gives a lower pitch |
| Noise period | 0 | Switch off noise for this step |
| Volume | 12 | A level from 0 (silent) to 15 (loudest) |

The next row shortens the tone period to 405, so the pitch rises. The last rows reduce the volume. This sequence of volume changes is a software envelope. Try doubling the first field in every jump row to hear the same pitches over twice as much time.

A duration of zero ends the effect. A duration above zero with volume zero gives a timed pause, like the eight frames between footsteps. The [frame wait](../../shared/frame.h) polls the display once per refresh. At 60 Hz the steps take less time, but the program sends the same pitch values.

## From a row to the AY

`ay_write()` selects a register through port `$FFFD` and writes its value through `$BFFD`. The AY keeps generating sound until we change the settings.

| Register | What we write |
| --- | --- |
| 0 and 1 | Low eight and high four bits of channel A's tone period |
| 6 | Five-bit noise period |
| 7 | Mixer switches for tone and noise |
| 8 | Channel A's volume. Bit 4 stays clear for software control |
| 9 and 10 | Zero at startup to mute B and C |

The mixer switches work backwards. Starting with all six sources disabled (`$3F`), clear bit 0 for tone A and bit 3 for noise A. The jump uses `$3E`, the rustle uses `$37` and the landing starts with `$36`. A zero period on screen means our player disabled that source using the mixer. Writing zero to a period register alone would not mute it.

Channel A normally plays on the left. The program sets bit 5 of [NextReg $09](https://wiki.specnext.dev/NextReg%3A%2409) to send AY 0 to both speakers while an effect plays. It restores the previous setting on silence. See [Turbo Sound Next Control](https://wiki.specnext.dev/Turbo_Sound_Next_Control) for chip selection and ports.

## Test and record

`make test` simulates the keys in JNEXT. The [script](tests/sound.jds) watches the two AY ports to check pitch changes, mixer settings, volume, pauses and stopping. It also captures the idle, jump and leaves screens for comparison.

Run `make record` in this directory to record the same key sequence. Listen to `build/effects.wav` and inspect `build/registers.csv` for the corresponding writes. The five effects play in order, followed by a rustle interrupted by a jump and then Space. The WAV is a recording of the emulator's output. The Next only needs the NEX file.
