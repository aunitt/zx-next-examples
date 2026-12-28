# 09 · Stereo footsteps

![The centre position highlighted with channel C active in ACB mode](tests/walk.png)

Can you hear a character cross the screen with your eyes closed? This example moves the [footsteps from Example 08](../../shared/footsteps.h) between three positions. It uses a single AY chip.

[Program](stereo.c) · [Shared AY registers and step format](../../shared/ay.h) · [Audio test](tests/check_stereo.c)

## Try it

Use stereo headphones or two speakers. Run `make run` here, or open `09-stereo.nex` in the Next's Browser.

| Key | What to listen for |
| --- | --- |
| **1** | Two footsteps on the left |
| **2** | The same pair centred between the speakers |
| **3** | Two footsteps on the right |
| **4** | Six footsteps at a steady pace, two at each position |
| **Space** | Stop immediately |

Try **1** and **3** to check the speakers are the right way round, then **2** to check the balance. Close your eyes for **4**. Each pair starts in a new position. A new number interrupts playback and holding a key plays it only once.

## How the Next routes a sound

An AY chip has three voices, A, B and C. The [stereo setting in NextReg $08](https://wiki.specnext.dev/NextReg%3A%2408) decides where the voices go. The bottom line shows the current order and the active voice.

| Bit 5 | Order | Left | Centre | Right |
| --- | --- | --- | --- | --- |
| 0 | ABC | A | B | C |
| 1 | ACB | A | C | B |

For example, to play in the centre, `select_position()` chooses B in ABC mode and C in ACB mode. The Next sends the centre voice to both speakers. The program leaves the order alone.

The [Turbo Sound control port](https://wiki.specnext.dev/Turbo_Sound_Next_Control) selects AY 0 with both outputs enabled. If [NextReg $09](https://wiki.specnext.dev/NextReg%3A%2409) has bit 5 set, AY 0 would play in mono. We save the setting, clear that bit during playback and restore the original value on silence, including when you press Space.

## Moving a pair of footsteps

`play_step()` uses the channel number (A = 0, B = 1, C = 2) to find the right registers. The tone period uses two registers per channel. Noise has one period shared by the whole chip.

| Channel | Tone registers | Volume register | Tone bit in mixer | Noise bit in mixer |
| --- | --- | --- | --- | --- |
| A | 0, 1 | 8 | 0 | 3 |
| B | 2, 3 | 9 | 1 | 4 |
| C | 4, 5 | 10 | 2 | 5 |

The mixer starts with all six sources disabled. Clearing a bit enables that source. The program mutes the previous voice before changing position, so its last note cannot carry over.

Each footfall lasts six video frames. Eight silent frames separate the two feet. Key **4** inserts the same gap between pairs, so the walking rhythm continues as the position changes. The program polls the keyboard every frame, including during gaps.

## Test the audio

Run `make record` here to create `build/stereo.wav` and `build/registers.csv`. The [JNEXT script](tests/stereo.jds) plays keys **1**, **2** and **3** in ABC mode, then switches the emulator to ACB with mono enabled and presses **4**. Listen for the same left, centre, right sequence twice.

`make test` also builds a small [native C checker](tests/check_stereo.c) with `cc` on the host. It reads JNEXT's raw 44.1 kHz stereo WAV. A gap of at least 50 ms splits the recording into footfalls. The checker expects twelve footfalls in order, followed by silence.

- For a left or right footfall, the opposite speaker must be silent.
- For a centre footfall, the two channels must match sample for sample.
- Each footfall must contain at least 20 ms of non-zero samples, so a click cannot pass as a step.

An [interruption test](tests/interrupt.jds) switches from a walk to the right speaker, presses Space and checks that the original mono setting returns. The screenshots check the labels and highlighted position. The WAV test checks the emulator's output. A physical listening test also covers the cabling and speakers.
