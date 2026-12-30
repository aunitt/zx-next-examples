# 17 · Copper sunset

![The same view cycles through the original bands, the Copper colours and the dithered sunset](preview.gif)

Run `make run` here or open `17-copper.nex` on the Next. Look at the colour behind the stripes in the sun. Hold **C** to see the original sky, then try **D** on its own. Release both keys to soften the steps.

| Hold C · Original | Hold D · Copper | Release both · Copper with dithering |
| --- | --- | --- |
| ![Eight broad bands](tests/original.png) | ![More colours around the sun](tests/stepped.png) | ![Neighbouring colours mixed together](tests/sunset.png) |

Walk with **O** and **P**, the cursor keys or a joystick in socket 1. **Space** matches the speed of the mountains to the trees. **T** hides the foreground. The [walk](../../shared/tilemap/walk.h) is shared with [Example 16](../16-parallax/). The sun still travels with the mountains.

## How can one pixel value have three colours?

In the original bitmap, rows 48 to 63 all use palette index 3 for the sky. Imagine looking down a column of clear sky with **D** held. The [Copper](https://wiki.specnext.dev/Copper) changes what index 3 means while the display scans down the picture.

| Display rows | Index 3 in the Layer 2 palette |
| --- | --- |
| 48–53 | `0x14c` |
| 54–59 | `0x154` |
| 60–63 | `0x194` |

The bitmap stays put. Only the palette entry changes. The sun, stars and ridges use other entries, so they keep their colours.

[The C program](copper.c) uploads a list of instructions once. To change the sky at row 54, the Copper does the following each frame.

1. **WAIT** for raster line 21, horizontal position 40. Raster line 0 is row 32 of our 320×256 picture. Line 21 is row 53, and position 40 is in the blank interval after the visible pixels. The change will be ready at the left edge of row 54.
2. **MOVE** the palette index to NextReg `$40`.
3. **MOVE** the high eight bits of the colour and then its last blue bit to NextReg `$44`. The [palette register](https://wiki.specnext.dev/NextReg%3A%2444) takes two writes for a nine-bit colour.

The list updates three entries at each stop so the comparisons are always available. The CPU sets up the top of the sky first. After the sky, the Copper restores the colours needed at row 32 for the next pass. `CU_STOP` waits for a line the display never reaches. Vertical blank starts the list again.

## Smoothing the steps

The Next gives us eight levels each of red, green and blue. We can change colour on every scanline, but sometimes two neighbouring shades differ by just one level of one channel. There is no intermediate value to write.

[The dither pattern](../../shared/sunset/gradient.h) mixes the two colours across a four-by-four grid. For example, halfway from row 48 to row 54, half the dots show the current shade and half show the next one. Step back from the display and the two shades blend. Up close you can see the dots.

The pattern repeats across all 400 columns, including the 80 stored off screen. The [sky drawing code](../../shared/scenery.h) also restores the pattern in the gaps across the sun.

## Switching skies with one register

Each sky pixel holds either its original band number or that number plus 32. [NextReg `$70`](https://wiki.specnext.dev/Layer_2_Control_Register) adds an offset in groups of 16 palette entries. For band 3 the two pixel values are 3 and 35.

| View | Offset | Entries used | Colours at row 51 |
| --- | ---: | --- | --- |
| D | 0 | 3 and 35 | Both `0x14c` |
| Smooth | 32 | 35 and 67 | `0x14c` and `0x154` |
| C | 96 | 99 and 131 | Both the original `0x10c` |

The Copper keeps running in all three views. The original entries are outside its list. All three offsets give the same colours for the rest of the landscape.

## Tests

`make test` builds the program and runs the [JNEXT script](tests/copper.jds). It checks all three skies with the fox still, then compares the restored view against the initial picture. It switches skies again near the cabin and checks that the camera and mountains keep moving at their expected rates.
