# 05 · Horizontal scrolling

![The fox stays in the centre while the sunset scrolls left, wraps around and reverses.](preview.gif)

Hold **P** to walk right or **O** to walk left. The cursor keys and a Kempston joystick on socket 1 also work. Release to stop. Try walking until the sun disappears off one side and reappears on the other.

[Program](scroll.c) · [Scenery](../../shared/scenery.h) · [Grouped fox](../../shared/grouped_fox.h) · [Controls and animation](../../shared/controls.h) · [JNEXT tests](tests/scroll.jds)

Run `make run` here or `make run EXAMPLE=05-horizontal-scrolling` from the [repository root](../../README.md#build-and-run). On the Next, open `05-scroll.nex` in the Browser.

## One screen of scenery

[Example 04](../04-grouped-fox/) changed the fox's X coordinate. Here the fox stays at X = (320 − 32) / 2 = 144. Its feet still move, and the entire sunset moves one pixel in the opposite direction each refresh. The O and P indicators stay in place too.

The world is one 320×256 Layer 2 bitmap. We draw it once at startup. The sun, mountains, trees and path are all pixels in that picture, so they travel at the same speed. In `LOOPING_SCENE` the last slope of each mountain ridge joins its starting height. This keeps the join smooth when it passes through the middle of the screen.

## Which column comes first?

`scroll_x` selects the column that the Next displays at the left edge. The hardware wraps back to column 0 as it reads past the right edge.

| Offset | Bitmap columns from left to right | What you see |
| ---: | --- | --- |
| 0 | 0, 1, 2, …, 319 | Starting view |
| 1 | 1, 2, 3, …, 319, 0 | Picture moves one pixel left |
| 80 | 80, 81, …, 319, 0, …, 79 | The sun straddles both edges |
| 319 | 319, 0, 1, …, 318 | One step before a full lap |

In `walk()`, P increases the offset and O decreases it. After 319 comes 0. A step left from 0 takes us straight to 319. Holding both directions cancels movement.

## Why two writes?

The [Layer 2 horizontal offset](https://wiki.specnext.dev/NextReg%3A%2416) needs nine bits. One byte only gets us as far as 255.

| Offset | NextReg $16 (low byte) | NextReg $71 (bit 0) |
| ---: | ---: | ---: |
| 255 | 255 | 0 |
| 256 | 0 | 1 |
| 319 | 63 | 1 |
| 0 | 0 | 0 |

After `wait_for_frame()` reaches line 224, `set_scroll()` writes both parts of the offset before the next picture. The bitmap stays in its original banks throughout the walk. At 50 Hz a lap takes 320 ÷ 50 = 6.4 seconds.

## Try it

- Temporarily comment out the call to `set_scroll()` inside `walk()`. The fox walks in place.
- Change `LOOPING_SCENE` to `STILL_SCENE` and watch the distant ridge as the two ends meet.

Run `make test` to check the offset, direction and nine complete frames. The script walks a full lap on the keyboard, reverses with the joystick and checks that the view stops when inputs cancel or are released. The preview is a 50 Hz JNEXT recording. Physical hardware testing is pending.
