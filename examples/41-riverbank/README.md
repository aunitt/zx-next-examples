# 41 · Down to the riverbank

Launch `41-bank.nex` or run `make run` here. This example uses RAM banks up to 54. Use a Next with 2 MiB of memory.

Tap **5** to start just before the last apple, then hold **P**. The trees thin out, the sunset appears and Pip stops on the near bank. Keep pressing right and jump with **Space**. Pip can look across the water but cannot cross yet. Walk back with **O** and notice that the apple stays collected.

![Pip waiting by the water](tests/bank.png)

For the longer approach, tap **4** and walk up to the log. Hold right and jump to clear it. The walk also works with a joystick and fire. **1** goes home, **2** visits the meadow and **3** takes you to the wood entrance. **B** pauses the music and **D** plays the bird call, just as in [Example 39](../39-bird/).

## Where did the sun go?

| Leaving the wood | Walking towards the light |
| --- | --- |
| ![Pip under the last few trees](tests/clearing.png) | ![The river enters from the right](tests/approach.png) |

In the meadow the sun sits at x = 80 on the stationary sky tilemap. Deep inside the wood, tree cover hides that sky. On the way out we can put a different sunset on Layer 2. [The painter](exit.h) reads the woodland entrance from right to left and fills the gaps between its trees with the new sky and mountains. Only the trees are mirrored.

The scenery behind Pip normally scrolls one pixel for every two camera pixels. As the first column of the river scene enters, [the background catches up to walking speed](channel.h). The banks now move at the same speed as the water. The sun and the streak of light beneath it travel together until they reach x = 160.

[The camera](landing.h) looks further ahead over the last 512 pixels. Every fourth step advances the camera while Pip holds his position in the world. When the camera stops, Pip has ten more pixels to walk. His centre stops at x = 90, leaving his paws on dry land.

## How do the tiles change without a cut?

The 440-column lane needs 7,480 bytes for the 17 rows below the sky. [The build](pack_lane.c) prepares this map and two sets of tiles. It packs one screen of grass and path **first** so the same 13 tile numbers draw it in either set. The rest of the slots can hold different drawings.

At camera position 2,880 only that common screen is visible. As Pip leaves it, [DMA copies 6 KiB](patterns.h) of patterns for the next stretch. Only unused drawings change. The reverse walk uses the same trick. The map and path patterns occupy bank 16. Bank 17 holds the riverbank patterns and colours.

## Why does the path disappear from only one border?

The grass in the standalone river scene starts a tile higher than the woodland grass. [The painter](exit.h) carries the purple strip under the pines on both banks so the first solid grass row stays at 164. The grass and the two blue bands of the path use the same two blue bits as the border.

The left margin stays on land. The right margin passes over water. For each of the 18 path rows, the painter records the first and last columns of the gap, including the dark lip. These 36 bytes follow the palette in bank 17.

[The Copper](../../shared/sunset/border.h) changes the fallback colour halfway across each of those rows, safely behind the picture. [The CPU](ripple.h) sets the right-hand colour to dark blue when the last visible column falls in the gap. After the right margin the Copper restores the next row's left colour. This follows the slope in both directions.

JNEXT 1.5.46 displays one fallback colour per scanline, so its screenshots show both margins dark while the river passes the right edge. [The test](tests/meadow.jds) also checks the timing and colours of all 36 Copper writes on the approach. On a Next, look for a continuous path on the left.

## Keeping the water and the sound in step

[Example 40](../40-river/) could slide the water with a one-byte offset. Here a ripple might move from column 319 to column 0 as the camera scrolls. [The Copper list](ripple.h) sets both parts of the horizontal offset for each two-row strip. The CPU restores the ordinary scroll position after the bottom row so the sky stays steady.

The screen wraps horizontally. When the water first appears on the right, looking even one pixel too far right would bring a tree from the left edge into the reflection. We store the lower reflection eight pixels to the left so the Copper can always sample inside the picture. The top 16 strips also carry the last tree trunks and stay still until the camera reaches the bank. All 68 strips then use the fine ripples from Example 40.

| Copper instructions | 50 Hz | 60 Hz |
| --- | ---: | ---: |
| Sky, tile split and border | 190 | 190 |
| 68 water strips, each with a WAIT and two MOVEs | 204 | 204 |
| Stereo bird samples, three instructions per pair | 621 | 528 |
| **Total out of 1,024** | **1,015** | **922** |

The two sky inks are consecutive, so the palette auto-increment saves 13 instructions. Nine path rows reuse the water's horizontal blank wait. On a 312-line display one extra stereo pair brings the total to 1,018.

The line interrupt wakes the CPU after the picture. It refills the first 54 stereo pairs before raster line zero, then the rest before line 81. [Two short assembly loops](crossing.asm) write samples in batches and patch the ripple offsets before the water starts on line 88. Banks 43–47 hold the mirrored exit, 48–52 the river and 53–54 the precomputed wave offsets.

## Checks

`make test` walks the packed tile edges in both directions and [tests the camera](tests/meadow_test.c) from each shortcut. [JNEXT](tests/meadow.jds) approaches the water, jumps, turns back and returns home at both refresh rates. It checks the audio and water deadlines while the bird sings and compares five views at each rate.
