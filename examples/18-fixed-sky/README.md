# 18 · Fixed sun and stars

![The fox walks towards the cabin and back as a mountain crosses the striped sun](preview.gif)

Run `make run` here or open `18-sky.nex` on the Next. Hold **P** until the camera follows the fox. Watch the peak on the right of the sun. At **CAM 096** it reaches the centre of the disc. Hold **M** to reveal the whole sun, then release it and walk back with **O**.

| Starting view | CAM 096 · SKY 048 |
| --- | --- |
| ![Sun between two peaks](tests/start.png) | ![A peak covers the lower half of the sun](tests/peak.png) |

**SKY** still measures the scroll of the Layer 2 panorama. In this example only the mountains move on that layer. The peak starts at X = 128 and travels 48 pixels to X = 80. The centre of the sun stays at X = 80 throughout.

The cursor keys and a joystick in socket 1 also work. Hold **Space** to match mountain and forest speeds. Even then, the sun and stars stay still.

| Hold M · Hide the mountains | Hold T · Hide the forest and path |
| --- | --- |
| ![The sky behind the trees](tests/clear.png) | ![The mountain ridge behind the sign and fox](tests/ridges.png) |

## One tilemap, two jobs

The Next draws the screen from top to bottom. That gives us a chance to change what the [hardware tilemap](https://wiki.specnext.dev/Tilemap) does partway down the picture. Both regions use the same **40×32 map** at `$6000` in bank 5. Each cell contains one tile number.

| | Sky · pixel rows 0–119 | Land · pixel rows 120–255 |
| --- | --- | --- |
| Tilemap rows | 0–14 | 15–31 |
| Horizontal scroll | Zero | Camera movement |
| Tile graphics | `$4000` | `$6800` |
| Tilemap palette | 1 | 0 |
| Front to back | Sprites, mountains, sky | Sprites, forest, mountains |

The mountain ridge reaches its lowest point at about row 116. Row 120 is the next tile boundary. We shortened the tallest pines so that no tree crosses the join. The sky and the forest never compete for the same tile row.

[The main loop](sky.c) sets up the top of the picture after the previous frame ends. Above the ridge, Layer 2 pixels use the transparent colour. The tilemap shows through these gaps. The opaque mountains cover the sun wherever the two overlap.

## When does the Copper switch?

At startup the mountains are ready well before the sky tiles. The screen stays black while we build the tiles. Once the Copper list is ready, `wait_for_frame()` lets us turn on Layer 2, the tilemap and the sprites together between pictures.

Raster line 0 is picture row 32. A [Copper WAIT](https://wiki.specnext.dev/Copper) on line 87 at horizontal position 40 reaches the blank interval after row 119. Five MOVEs in [the shared Copper list](../../shared/sunset/fixed_sky.h) prepare the forest before the next visible pixel.

1. Put the tilemap in front of Layer 2 using [NextReg `$15`](https://wiki.specnext.dev/NextReg%3A%2415). The fox and sign stay on top.
2. Select the forest tile graphics with `$6f`.
3. Set the high and low bytes of the tilemap scroll with `$2f` and `$30`.
4. Select the forest palette with `$6b`, or disable the tilemap for the lower region while **T** is held.

The last three MOVEs depend on the camera and keyboard. Each frame the CPU rewrites just those six bytes of Copper memory before the split. Writing directly to the live scroll registers that early would move the sky too.

## What does the sky cost?

The sun and stars use **zero sprite slots and zero sprite patterns**. [The sky builder](../../shared/sunset/sky_tiles.h) repacks the sunset from [Example 17](../17-copper/) into 8×8 tiles. The four-pixel dither pattern repeats twice across each plain tile. All the plain cells on a given row can share one drawing.

The 600 sky cells use 15 plain patterns and 85 with part of the sun or a star. At 32 bytes each, that takes 3,200 bytes of the 6,144-byte ULA bitmap, available here because ULA output is off. The [gradient](../../shared/sunset/gradient.h) uses the same colours as the dithered view in 17. The Copper now updates the sky tile palette. For the **C** and **D** colour comparisons, run Example 17.

## Tests

`make test` runs [a JNEXT walk](tests/sky.jds) with checks for the peak crossing, both layer controls, independent scroll wraps, reversing over the seam and matched speeds. After two laps, the complete moving picture must match the first walking pose.
