# 22 · Sunset border

Walk with **O / P** and watch where the path meets the edge of the screen. The mountains slide past the owl, but the coloured bands on either side stay put.

| [21 · One fallback colour](../21-banked-fox/) | 22 · Copper bands |
| --- | --- |
| ![Pale yellow border around the scrolling scene](before.png) | ![Sky, forest and path colours continuing into the border](tests/sun.png) |

Open `22-edge.nex` on a Next with **core 3.03.03 or later** for the owl blitter. How much border you see depends on your display and overscan. Run `make run` here to see the full border in JNEXT, or use the command below with the downloaded program.

```sh
jnext --no-sdcard --experimental-core-30303 --full-border --load 22-edge.nex
```

## How do we colour the space outside the picture?

With the ULA disabled, the Next shows its [fallback colour](https://wiki.specnext.dev/NextReg%3A%244A) wherever all the layers are transparent. That includes the outer border. [border.h](../../shared/sunset/border.h) gives the [Copper](https://wiki.specnext.dev/Copper) a list of colour changes. Each WAIT pauses until the beam has cleared the previous line's right margin. A MOVE then sets the colour for the next line.

The left and right edges share one colour per row. A tree can reach the left edge while the right edge shows a gap. We keep the ridge colour down to the first solid [forest tile](../../shared/tilemap/tiles.h) beneath the trunks. That tile starts at row 19 × 8 = 152, wherever the camera is. For the mountains we choose a height partway down the peaks. The artwork inside the 320 × 256 picture stays unchanged.

| First picture row | What the border follows |
| ---: | --- |
| 0 | The night sky and the broad colours of the dithered sunset |
| 103 | Distant mountains, shading into the nearer ridge at row 119 |
| 152 | Solid pine base and the uneven ground at its feet |
| 164 | The first solid row of meadow |
| 192 | Pink rim, then the highlight at 194 and blue path at 198 |
| 210 | The shadow under the path, then dark ground at 227 |

## Why change technique at the meadow?

The fallback register has just two blue bits. The path and soil use three. From row 164 the tiles cover the whole picture, so we can safely turn the ULA on behind them. The black border selected at startup uses ULA palette entry 16. The Copper repaints that entry with the same nine-bit [colours](../../shared/scenery.h) as the tiles. This also avoids showing the sky tiles stored in ULA screen memory.

Try holding **T** to hide the foreground. The Copper keeps the ULA off so you can see Layer 2. Hold **M** instead to hide the mountains and owl. The gaps between the pines now reveal the same gold fallback colour as in Example 21. The [other controls](../20-scrolling-owl/) still work, including **Space** to freeze the owl and **F** to speed up the mountains.

## Where does the list start?

Raster line zero is 32 rows down the picture. The [shared Copper list](../../shared/sunset/fixed_sky.h) interleaves border changes with sky palette writes, then switches the tilemap to the forest at row 120. The extra 14 WAIT/MOVE pairs move the forest update to byte 230. Its eight instructions still fit in the first 256 bytes of Copper RAM.

At the end of the list the Copper turns the ULA off again and sets up the night sky for the top of the next picture. The last 32 raster lines have different numbers at 50 and 60 Hz, so the program measures the frame length once at startup.

`make test` checks all eight play-area captures against Example 20. It also compares a full 50 Hz frame against the picture above and repeats the same walk at [60 Hz](tests/sixty.jds), where JNEXT shows a shorter vertical window.
