# 29 · Jumping and gravity

Walk along the path until you see the apple beside the cottage. This time you can walk straight underneath it. Stand below it and press **Space** or **Kempston fire**. Watch Pip stretch out, collect the apple with a chime and lower those paws for the landing.

![Pip jumping to collect the apple above the path](tests/pickup.png)

Tap **R** once you're back on the path. Now try collecting it on the run. The shadow shows where Pip would land if you stopped moving sideways. Hold **O** or **P**, use the cursor keys or move the joystick. Try turning in the air.

Run `make run` here or launch `29-jump.nex` on a Next with **core 3.03.03 or later** for the owl blitter. Hold **H** to freeze the owl. **B** pauses the music, **C** plays the chime and **D** plays the bird. The SPACE label lights up for the keyboard and joystick alike.

## What gives the jump its shape?

The [jump code](../../shared/jump/jump.h) measures height upwards from the path. Gravity acts downwards. We count in quarters of a pixel so we can change speed a little each frame with integer arithmetic.

1. A fresh press on the ground sets the upward speed to 18 quarters, or 4½ pixels per frame.
2. Add the speed to the height, then subtract one from the speed. Pip rises by 18, 17, 16 quarters and so on. At zero speed the height stays the same for one frame.
3. The speed becomes negative. Pip falls faster each frame until the height reaches or crosses zero. Clamp both height and speed to zero on landing.

The highest point is 171 quarters, or 42¾ pixels. We draw the whole 42 pixels by subtracting them from the sprite anchor's screen Y. All four parts follow together. A jump lasts 37 updates, about 0.74 seconds at 50 Hz and 0.62 seconds at 60 Hz.

A tap and a long press give the same arc. We remember the button state in the air too, so holding it through landing or tapping it in flight won't trigger another jump.

## What happens to the walk?

[Sideways movement](../../shared/walk/motion.h) uses Example 28's RAMP rates throughout the jump. The [animation](../../shared/jump/leap.h) uses the direction of travel and keeps the last facing when you stop. Pip has [two new drawings](../../shared/jump/jump_art.h) in bank 18. Neither is a paw contact, so the footsteps stop in the air. Landing on the move starts a fresh stride.

## Why do four sprites need 48 patterns?

A sprite describes where to draw something. Its pattern supplies the pixels. Pip uses four linked sprites to show one 32×32 pose. To change poses without uploading pixels during play, we keep all 12 sets of four patterns ready.

| Artwork | Sprite slots reserved | 16×16 patterns stored |
| --- | ---: | ---: |
| Pip | 4 | 48 |
| O and P keys, sign, shadow | 4 | 4 |
| SPACE, APPLE and the score | 11 | 8 |
| Apple and three puff stages | 1 | 4 |
| **Total** | **20** | **64** |

The [new readout](../../shared/jump/space.h) shares the P, A and E between SPACE and APPLE. The score needs just the digits 0 and 1. The owl uses the Layer 2 blitter, so it takes no sprite patterns.

These [8-bit patterns](https://wiki.specnext.dev/Sprites#Sprite_Patterns) fill the sprite hardware’s 16 KiB. That memory is separate from [bank 18](../../shared/banked_fox.h), which holds the original drawings. We could draw more apples immediately by pointing more sprites at the same pattern.

## When does the apple count?

The [pickup rule](../../shared/pickup/rules.h) still checks whether the centres are within ten horizontal pixels, including across the world boundary. It also checks height. The apple's centre is 56 pixels above the path. Pip can reach 28 pixels above the paws, so the earliest catch is on the eighth update. The puff starts at the apple, and the collected flag prevents a second chime on the way down.

## Tests

- `make unit` checks the [arc, button presses, landing, mid-air steering and pickup boundaries](tests/jump_test.c) with a native C compiler.
- `make test` also runs a [JNEXT walk](tests/flight.jds) at 50 and 60 Hz. It checks the two input methods, the poses, silent flight between steps and a single chime. It compares eight views at each refresh rate and the older-core message.
