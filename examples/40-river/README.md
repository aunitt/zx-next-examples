# 40 · Sunset on the river

Launch `40-river.nex` on the Next or run `make run` here. Watch the sun’s reflection where the path meets the water. This is a silent, fixed-camera study of the future ferry crossing.

![Sunset over the river, with the path on both banks](tests/flow.png)

| Key | Try it |
| --- | --- |
| **R** | Switch between a still reflection and moving water. |
| **B** | Compare eight broad bands with the default fine ripples. Turn motion on with **R** first if the river is still. |
| **T** | Hold to hide the banks and see the entire Layer 2 bitmap. |

## Why don’t the banks ripple?

[Example 16](../16-parallax/) scrolled a bitmap behind a tilemap. Here the bitmap moves by a different amount every two rows. The tiles stay put. Transparent pixels in the tiles leave a narrow opening below the sun, widening towards the bottom. The path is at row 192 on both sides. Removing the tiles reveals how much water is hidden.

![Layer 2 alone, with the full reflection visible](tests/open.png)

[paint.c](paint.c) runs on the build machine. It reuses [Example 17’s dithered gradient](../../shared/sunset/gradient.h) and gives each colour its own palette entry. Below row 120 it reads back up the skyline, darkens the ridges and breaks the sunlight into shorter streaks. The scene is fixed, so we can draw that reflection once. The [five Layer 2 banks](picture.asm) each hold 64 columns of 256 pixels.

[banks.h](banks.h) draws the land, pines, reeds and flowers. The painter packs identical 8×8 tiles just once. The 179 patterns, including an empty one, fit in the 192 slots that the disabled ULA bitmap makes available. The map and patterns never change during the animation.

## A two-row wave

Follow the first strip through [river.c](river.c).

1. Picture row 120 is raster line 88. The top 32 picture rows come before raster line zero. The [Copper](https://wiki.specnext.dev/Copper) waits for horizontal position 40 on line 87, just past the right edge.
2. A MOVE writes the [horizontal Layer 2 offset](https://wiki.specnext.dev/NextReg%3A%2416). Rows 120 and 121 now use that offset. The next WAIT is two lines later.
3. The last strip ends at the bottom of the picture. A final MOVE restores zero so the sky above the next river stays still.

How does an unsigned byte move the picture left *and* right? The painter stores each water pixel eight places to the right. An offset of eight puts it back in place. Seven and nine shift it by one pixel in opposite directions. The [high bit](https://wiki.specnext.dev/NextReg%3A%2471) stays zero.

The CPU remembers the byte address of each offset while building the list. When [the line interrupt](../../shared/line_interrupt.h) wakes the CPU at line 224, it changes just those 68 values before the next water WAIT. [Two sine waves](waves.h) move through each other, with stronger movement towards the viewer. In broad mode groups of strips share an offset. Both modes use the same list.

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
