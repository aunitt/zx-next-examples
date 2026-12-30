# 20 · Scrolling owl

![The fox walks out and back while the owl flies past the mountains](preview.gif)

**Requires FPGA core 3.03.03 or later.** Open `20-flight.nex` on the Next or run `make run` here. The Makefile enables the experimental 3.03.03 core in JNEXT 1.5.46.

Hold **P** until the fox pulls the camera along. When the owl reaches the sun, hold **Space** as well. Watch a peak pass behind the owl, then walk back with **O**. Even when the owl is perfectly still, the blitter has work to do.

| Over the sun | Same pose, different mountains |
| --- | --- |
| ![The owl glides over the sun](tests/sun.png) | ![A ridge passes behind the frozen owl](tests/held.png) |

The cursor keys and a joystick in socket 1 also move the fox. Hold **F** to change the mountain speed from half the camera speed to full speed. **CAM** and **SKY** show the two positions in the 400-pixel world. Hold **T** to hide the forest and path, or **M** to hide Layer 2. The owl disappears with the mountains. The sun and stars stay on the [fixed sky tilemap](../18-fixed-sky/).

## What changed from the fixed camera?

In [Example 19](../19-owl/) we saved the sky once. Here, a mountain can move into the same part of the bitmap while the owl crosses the screen. Restoring the original picture would leave a rectangle of old scenery.

The [flight loop](../../shared/owl/scrolling.c) uses the shadow screen as a temporary store. Only the pixels under the last pose matter. A full pose covers 96 × 48 = 4,608 bytes.

1. **Restore** the old patch at its old bitmap coordinates. Copy zeros too. A zero in the mountains reveals the sky tiles underneath.
2. **Scroll** if the mountains have moved a whole pixel. Exchange one clean column with the hidden 80-pixel strip. Doing this before restoring could send a feather into the strip for a later lap.
3. **Save** the clean pixels under the next pose at matching coordinates on the shadow screen.
4. **Draw** the owl, skipping zero in the artwork so the gaps between feathers show the new background.

[Column exchange](../../shared/column_scroll.h) and [rectangle copies](../../shared/owl/blitter.h) use the same DMA engine. Before a column exchange, `configure_dma()` resets it for ordinary memory copies. Each rectangle sets up physical addressing, strides and its own transparency mode.

## One owl, two rectangles

![The wings cross the end of the Layer 2 bitmap](tests/split.png)

Here the owl starts at screen X = 218. Layer 2 has scrolled 27 pixels, so the blitter starts at bitmap column 245. Only 75 columns fit before the end of the bitmap.

| Piece | Owl columns | Layer 2 columns |
| --- | --- | --- |
| First | 0–74 | 245–319 |
| Second | 75–95 | 0–20 |

[Clip the owl](../../shared/owl/flight.h) to the screen first. Then [split the visible part](../../shared/owl/wrap.h) at the bitmap edge. The second copy continues where the first left off in the drawing. When the owl exits on the left, remember to skip the columns already clipped away too.

Use `scroll_x` for this calculation. It wraps at **320**. The **SKY** counter wraps at **400**. After one full trip through the panorama, SKY reads 000 again but the bitmap offset is 80.

## When to update

The Copper switches from sky to forest at picture row 120, but some foothills are still visible between the trees. We wait until row 149 (raster line 117), where every Layer 2 column looks the same from there down. Now we can change the offset and redraw the owl while the display finishes the lower picture. At raster line 224 we prepare the stationary sky, sprites and counters for the next picture.

| 16 KiB banks | Contents |
| --- | --- |
| 9–13 | Layer 2 mountains and owl |
| 14–15 | Extra 80 mountain columns |
| 16–17 | Six owl drawings |
| 20–24 | Shadow Layer 2, holding the saved patch at the same X and Y |

The [shared build rules](../../shared/owl/scrolling.mk) use `-SO3` and omit the unused heap to leave stack space for the combined example.

## Tests

`make unit` checks every visible source and destination column for all 464 flight steps at all 320 offsets. `make test` also runs [a JNEXT walk](tests/flight.jds) through both wraps, checks that the offset stays put until the beam passes the ridges, then reverses direction at full mountain speed. A separate run checks the older-core message and fails if the program touches the DMA port.
