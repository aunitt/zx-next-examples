# 40 · Sunset on the river

Launch `40-river.nex` on the Next or run `make run` here. Watch the sun’s reflection where the path meets the water. This is a silent, fixed-camera study of the future ferry crossing.

The river starts out as a **full-width reflection**. We draw it once, use the Copper to slide strips of water sideways, then let a stationary tilemap in front give the river its shape.

| Layer 2 alone · hold **T** | Layer 2 with the tilemap · release **T** |
| --- | --- |
| ![The reflection fills the entire width below the mountains](tests/open.png) | ![The banks cover the sides, leaving a river below the sun](tests/still.png) |

Both pictures show still water. Tap **R** once after launch to try this comparison, then tap **R** again and watch the reflection move under the reeds.

| Key | Try it |
| --- | --- |
| **R** | Switch between a still reflection and moving water. |
| **B** | Compare eight broad bands with the default fine ripples. Turn motion on with **R** first if the river is still. |
| **T** | Hold to hide the banks and see the entire Layer 2 bitmap. |

## Why don’t the banks ripple?

Look across the picture at row 192, where the path meets the water. The Copper scrolls the **entire** Layer 2 row, just as [Example 16](../16-parallax/) scrolled the background. The Next shows the path wherever the tilemap is opaque and the moving water wherever it is transparent. That opening is narrow at the horizon and wide near the viewer. The Copper never needs to know where either bank begins.

## What gets drawn once?

[paint.c](paint.c) runs on the build machine. It reuses [Example 17’s dithered gradient](../../shared/sunset/gradient.h) and gives each colour its own palette entry. Starting at row 120 it reads back up the skyline, darkens the ridges and breaks the sunlight into shorter streaks. The scene is fixed, so we can draw that reflection once. The [five Layer 2 banks](picture.asm) each hold 64 columns of 256 pixels.

[banks.h](banks.h) draws the land, pines, reeds and flowers. The painter packs identical 8×8 tiles just once. The 179 patterns, including an empty one, fit in the 192 slots that the disabled ULA bitmap makes available. The map and patterns never change during the animation.

## What changes each frame?

**The CPU prepares 68 numbers.** The water runs from row 120 to row 255. That gives us 136 rows, or 68 strips of two rows each. At startup, `setup_copper()` in [river.c](river.c) builds a list of instructions and remembers where each strip’s horizontal offset lives in that list.

When [the line interrupt](../../shared/line_interrupt.h) wakes the CPU at raster line 224 (just after the last picture row), `update_water()` writes one byte per strip for the next frame. The bitmap and tiles stay untouched. [Two sine waves](waves.h) travel in opposite directions, shifting the reflection gently near the horizon and further in the foreground. Press **B** to make neighbouring strips share an offset so the movement is easier to see.

**The Copper applies those numbers as the screen is drawn.** Follow the first strip through the list.

1. Picture row 120 is raster line 88. The top 32 picture rows come before raster line zero. The [Copper](https://wiki.specnext.dev/Copper) waits for horizontal position 40 on line 87, just past the right edge.
2. A MOVE writes the [horizontal Layer 2 offset](https://wiki.specnext.dev/NextReg%3A%2416). Rows 120 and 121 now use that offset. The next WAIT is two lines later.
3. This repeats down the river. After the last strip, a MOVE restores the offset to zero so the next frame’s sky stays still.

How does an unsigned byte move the picture left *and* right? The painter stores each water pixel eight places to the right. An offset of eight puts it back in place. Seven and nine shift it by one pixel in opposite directions. The [high bit](https://wiki.specnext.dev/NextReg%3A%2471) stays zero.

## How much of the Copper does it use?

| Copper work | Instructions |
| --- | ---: |
| 68 water strips, one WAIT and one MOVE each | 136 |
| 12 border changes above the river, two instructions each | 24 |
| 8 border changes sharing water WAITs | 8 |
| Final WAIT, two restores and STOP | 4 |
| **Total** | **172 of 1,024** |

This list runs on its own. Combining it with [Example 39](../39-bird/) will require interleaving water, scenery and stereo audio in raster order.

## Checks

`make test` checks every strip at all 256 phases, including the step back to zero. [JNEXT](tests/river.jds) exercises the three controls, checks the update deadline and compares five views at both 50 and 60 Hz. The animation advances one phase per frame, so the same cycle plays faster at 60 Hz.
