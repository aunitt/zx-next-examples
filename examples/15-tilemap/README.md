# 15 · A tiled foreground

![The fox walks towards the cabin, hides the foreground and returns](preview.gif)

Hold **P** until you see the cabin. Let go, then hold **T**. The trees, wildflowers, grass, path and cabin disappear together. The mountains, sun and sprites stay put. Try walking with **T** held and release it to see where the foreground has moved.

Run `make run` here or open `15-tilemap.nex` on the Next. **O** goes left. The cursor keys and a joystick in socket 1 work too. **FOX** and **CAM** still give the world positions of the fox's centre and the left edge of the view.

## How the three layers fit together

| Front to back | What the hardware displays |
| --- | --- |
| Sprites | Fox, sign, key indicators and counters |
| Tilemap | The forest, meadow, cabin and trail, with transparent space between branches |
| Layer 2 | Sky, sun, mountains and a dark band behind the counters |

[The main loop](tilemap.c) uses [Example 14's camera](../../shared/world.h). Whenever the camera moves, the bitmap and tilemap scroll by exactly the same pixel. The cabin should stay under the same mountain peak, even when you turn around. The [DMA exchange](../../shared/column_scroll.h) still supplies the next bitmap column.

## From a drawing to a tile

Open [tiles.h](../../shared/tilemap/tiles.h) and find the wildflowers. Each character is one pixel in an 8×8 pattern. The dot means transparent, `5` is meadow, `B` is pink and `C` is mint. Two pixels share a byte, so a pattern takes 32 bytes.

The [hardware map](../../shared/tilemap/hardware.h) holds one tile number per cell. All cells share one palette and orientation in this example. A pair of tiles makes a pine tip. Another pair supplies the trunk, repeated as often as needed. The cabin uses the [drawing from Example 06](../../shared/landscape.h), cut into 7×8 tiles at startup.

Try changing a single `FLOWERS` in the `edge` sequence to `TUFT` and rebuilding. That changes one spot in each repeat of the sequence. Change the pink pixels in the flower drawing instead and every copy changes.

## Why the two edges share a tile

The world is 400 pixels wide, or 50 tiles. The hardware map is 40 tiles across, exactly enough for 320 pixels when the camera is aligned to a tile. After three pixels of scrolling the view needs pieces of **41** different columns.

| Screen pixels | Source |
| --- | --- |
| 0–4 | Last five pixels of world tile 0 |
| 5–316 | All of world tiles 1 to 39 |
| 317–319 | First three pixels of world tile 40 |

The hardware wraps, so both ends read map slot 0. [`update_edge()`](../../shared/tilemap/tile_scroll.h) combines those pieces in a temporary tile for each row where the two patterns differ. Each step changes just one pixel per row in the split tile. At the next tile boundary the slot goes back to a regular tile number. We keep all 320 pixels visible and leave the original artwork alone.

Timing matters here. The main loop sets both scroll offsets and the sprites after the bottom of the picture. It waits until raster line 0 (display row 32) to write the edge tiles for the new picture. The first 96 display rows have no foreground, so the hardware is still showing sky while those patterns change.

The position in the level wraps at 400. The hardware offset wraps at 320. After one lap the picture is identical even though the hardware offset has advanced by 80.

## Memory and registers

Bank 5 holds the 40×32 map at `$6000` and patterns at `$6800`. Pattern 0 is empty. Patterns 128–147 are reserved for the split edges. The 50-column level in ordinary C memory omits the twelve empty rows above the trees. During the bitmap exchange the CPU briefly maps other RAM over these addresses. It restores bank 5 before writing the tilemap.

See the [hardware tilemap guide](https://wiki.specnext.dev/Tilemap), [tilemap control](https://wiki.specnext.dev/NextReg:$6B) and [layer priority](https://wiki.specnext.dev/NextReg:$15).

## Tests

`make unit` runs a [native C test](tests/tiles_test.c) with distinct patterns. It compares the wrapping hardware view with direct lookups in a full level, including a reversal five pixels into a tile. The two offsets line up every 1,600 pixels.

`make test` also builds the Next program and runs the [JNEXT walk](tests/tiles.jds). It checks the first tile boundary, hides and restores the foreground during movement, and compares the view after a lap in either direction with the starting picture.
