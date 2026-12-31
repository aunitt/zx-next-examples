# 27 · Stereo footsteps

Put on headphones and hold **P**. Once the fox reaches the right of the path, turn back with **O**. The first steps back still sound a little louder on the right. The sound crosses the screen with the fox.

Tap **B** to pause the tune and hear the paws on their own. Stand still and let the last step fade. Tap **B** again and collect the apple to hear all three AY chips together.

Run `make run` here or launch `27-steps.nex` on a Next with **core 3.03.03 or later** for the owl blitter. All the [Example 26 controls](../26-apple/) still work.

## What triggers a step?

In the [eight walking poses](../../shared/grouped_fox_art.h), a paw lands in poses 0 and 4. Each pose lasts four video frames. The [contact check](../../shared/walk/contact.h) fires once on entering either pose, giving one sound every 16 frames during a steady walk. Turning restarts the animation at pose 0. An eight-frame minimum gap prevents two taps in quick succession.

The main loop packs the paw and its position into a single byte. The [CTC interrupt](../../shared/owl/background.h) picks up that request and plays one footfall from [Example 08](../../shared/footsteps.h). Each sound lasts six ticks, about 120 ms. Walking at 60 Hz brings the steps closer together while their duration stays the same.

## How do the footsteps move?

The camera lets the fox move 48 pixels either side of the screen centre. We take the fox’s [screen position](../../shared/world.h) when the paw lands, so scrolling past the end of the world leaves the balance alone.

| Fox centre in pixels | Scuff | Left volume reduction | Right volume reduction |
| --- | --- | ---: | ---: |
| 112–124 | Left | 0 | 4 |
| 125–148 | Slightly left | 1 | 3 |
| 149–171 | Centre | 2 | 2 |
| 172–195 | Slightly right | 3 | 1 |
| 196–208 | Right | 4 | 0 |

The numbers are AY volume steps. The [player](../../shared/walk/paws.h) keeps the low thud centred and pans only the scuff. In an early test we played the same low note on two tone generators. Their square waves could cancel when mixed to mono. One centred tone avoids that problem. The outside voices share a noise generator, so they can play the same scuff at different levels.

## Three chips at once

| Chip | Sound | Output |
| --- | --- | --- |
| AY 0 | *Foxglove Lane* | Three voices, centred |
| AY 1 | Apple chime | Channel A, centred |
| AY 2 | Footsteps | Centre tone and stereo noise |

[NextReg $09](https://wiki.specnext.dev/NextReg%3A%2409) lets us enable stereo on AY 2 while the music and chime stay centred. As in [Example 09](../09-stereo/), we read the [ABC or ACB setting](https://wiki.specnext.dev/NextReg%3A%2408). A is always left. B and C swap the middle and right positions. Each effect returns control to AY 0 before leaving the interrupt.

## Listen to the tests

Run `make unit` for the [native contact and camera tests](tests/contact_test.c). Run `make test` to produce the recordings below. They are also in the **test-results** download under `examples/27-footsteps/build/`.

| Recording | Listen for |
| --- | --- |
| `walk.wav` | Footsteps under the tune and two apple chimes |
| `solo.wav` | Music pauses, then 17 steps from centre to right, across to left and back to centre at 50 Hz in ABC order |
| `sixty.wav` | The same path at 60 Hz in ACB order |

The [WAV checker](tests/check_walk.c) measures each footfall on both speakers. It checks the direction, strength, duration and final silence. The [combined walk](tests/mix.jds) checks that both chimes finish while the fox walks. The five gameplay pictures should match Example 26 exactly.
