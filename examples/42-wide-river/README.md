# 42 · A wider river

Launch `42-wide.nex` on a 2 MiB Next, or run `make run` here. Tap **5** and hold **P** to approach the river. Try **Space** at the edge and walk back with **O**. Press **D** to play birdsong while the water moves.

| [Example 41](../41-riverbank/) · 116 pixels | Example 42 · 232 pixels |
| --- | --- |
| ![Pip at the narrow crossing](../41-riverbank/tests/bank.png) | ![Pip looking across the wider river](tests/bank.png) |

## Making room for a ferry

The last screen still contains both banks. We kept the same narrow gap at the horizon and moved the banks apart further down the picture. The [widths](width.h) give the distance from the centre to each bank every eight rows. The painter interpolates the rows between them.

At the top of the path, solid ground ends at x = 44 and starts again at x = 277. The water fills columns 45 through 276. The [camera](../41-riverbank/landing.h) starts looking ahead earlier so Pip can stop at x = 32 and still see the opposite shore. The boat comes later.

## Why did the water look still near the edges?

The Copper already slides each two-row strip across the full screen. Sliding a patch of flat colour looks like standing water. The [original painter](../40-river/paint.c) scattered short strokes across the middle 190 pixels, enough for the old crossing.

[The extra strokes](width.h) cover the outer 65 pixels on each side. The host draws them after the original scenery so the extra random numbers leave the sunset and plants in place. The foreground tiles hide the ends of the strokes on land. We still use 68 strips, the same Copper list size and the same five Layer 2 banks for the river.

While the camera scrolls, the left side of the bitmap can still hold trees. [The build](../41-riverbank/exit.h) checks all 256 wave phases against the exposed lower rows to make sure a ripple cannot reach back into the wood. The upper 16 strips stay still until the river fills the view.

## When a column no longer fits in a byte

The right border follows the painted path, including its dark lip. Its far limit now passes column 255. We store that limit as a distance from the centre and [add 160 back](../41-riverbank/ripple.h) when comparing it with the camera position. The 18 rows still need only 36 bytes.

The [emulator test](tests/meadow.jds) checks the actual border writes beyond column 255 and again over the far shore. It also checks the audio and ripple deadlines at 50 and 60 Hz. On hardware watch the right border go dark over water and return to the path colours on land. JNEXT 1.5.46 shows the same border colour at both ends of a line.
