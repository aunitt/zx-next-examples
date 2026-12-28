# 04 · Grouped fox

![Four linked sprites form a fox with a sweeping tail, turquoise scarf and idle blink](preview.gif)

Try **O** and **P**, the cursor keys or a Kempston joystick on socket 1. Release to stop and watch for the blink. Compare the fox's eyes, ears and tail with [Example 03](../03-player-movement/). Both foxes occupy 32×32 pixels and move one pixel per refresh.

[Program](group.c) · [Group code](../../shared/grouped_fox.h) · [Pixel art](../../shared/grouped_fox_art.h) · [Movement](../../shared/movement.h) · [Input and animation](../../shared/controls.h) · [Emulator tests](tests/group.jds)

Run `make run` here or `make run EXAMPLE=04-grouped-fox` from the [repository root](../../README.md#build-and-run). On a Next, open `04-group.nex` in the Browser. All the artwork is in the file.

## Same size, four times the detail

![The original fox on the left and the new fox on the right, blinking and walking in step](comparison.gif)

This enlarged comparison plays the two sets of drawings in place. The left fox uses the 16×16 art from 03 at 2×. The right fox uses the new 32×32 art at 1×. The full scene above was recorded in JNEXT.

| | 03 · One scaled sprite | 04 · Unified group |
| --- | --- | --- |
| Pixels drawn by the artist per pose | 16 × 16 = 256 | 32 × 32 = 1,024 |
| Fox sprite slots | 1 | 4 |
| Magnification | 2× on each axis | 1× on each axis |
| Pattern memory for ten poses | 2,560 bytes | 10,240 bytes |

A **pattern** is a picture in sprite memory. A **slot** tells the Next which pattern to show and where. We can keep all ten poses in memory and use the same four slots throughout the walk.

## Build a pose

Every drawing in [grouped_fox_art.h](../../shared/grouped_fox_art.h) has 32 rows of 32 characters. A dot leaves the scenery visible. Each other character selects a colour. At startup, `load_square()` reads 16 pixels from each of 16 rows and sends them to one 8-bit pattern. We repeat that for all four quarters of each drawing.

For pose 3, the first pattern is 3 × 4 = 12. Here is the arrangement before mirroring.

| | Left column | Right column |
| --- | --- | --- |
| Top | Slot 0 · anchor · pattern 12 | Slot 1 · (+16, 0) · pattern 13 |
| Bottom | Slot 2 · (0, +16) · pattern 14 | Slot 3 · (+16, +16) · pattern 15 |

## Link the pieces once

1. **Start with slot 0.** The fifth attribute sets the unified bit (`0x20`). Both magnification fields are zero, so one drawn pixel fills one screen pixel.
2. **Attach the next three slots.** In `link_square()`, the fifth attribute combines `RELATIVE` (`0x40`) and `PATTERN_OFFSET` (`0x01`). Each slot stores a position relative to the anchor and a pattern offset of 1, 2 or 3.
3. **Animate just the anchor.** In `show_group()`, changing the base pattern from 12 to 16 also moves the relatives to patterns 17, 18 and 19. The input indicators occupy independent slots 4 and 5 and use patterns 40 and 41.

## Why does the anchor move 16 pixels on a turn?

The Next mirrors both the pixels and the offsets around the anchor. The square at +16 moves to −16. To keep `x` at the left edge of the whole character, we put the anchor in the right column when facing left.

```text
                  x       x + 16
Facing right     [ 0 ]    [ 1 ]
                 [ 2 ]    [ 3 ]

Facing left      [ 1 ]    [ 0 ]
                 [ 3 ]    [ 2 ]
```

At X = 240 the mirrored anchor is at 256. Its low byte is zero and its ninth bit is one. This is why the code calculates both bytes from the adjusted anchor position. Try removing the extra 16 pixels and watch where the fox lands on a turn.

See the [Next sprite attributes and unified sprite rules](https://wiki.specnext.dev/Sprites#Relative_Sprites).

## What the tests check

Run `make test` for a keyboard and joystick trip across the screen. JNEXT compares nine complete frames, including the two halves straddling X = 256, the first mirrored step, both edges and the blink. The preview uses the same input sequence as Example 03 at 50 Hz. Physical hardware testing is pending.
