# 32 · A longer lane

Pip starts beside the cottage. Hold **O** to try the left stop, then **P** to walk to the far lantern. It takes about a minute at 50 Hz. Collect all four apples, jump at the fence and turn back. The cottage only appears once, and the apples stay picked.

![Pip outside the cottage](tests/home.png)

Run `make run` here or open `32-lane.nex` on the Next. Walk with **O/P**, the cursor keys or Kempston. Jump with **Space** or **fire**. Tap **R** between apples to put them all back. **B** pauses the music, **C** plays the chime and **D** plays the bird call.

## Ten screens in one page

The Next displays 40 columns of 8-pixel tiles. The lane is 400 columns wide, or 3,200 pixels. The top 15 rows belong to the fixed sky, leaving 17 scrolling rows. At one byte per tile number, the whole route takes **400 × 17 = 6,800 bytes**.

At startup we lay down the path, plant the [groves, flowers, fences and lamps](../../shared/meadow/landmarks.h) and add the cottage. Try changing the first lamp's column from 19 to 20. The lamp moves eight pixels, and the rest of the lane stays put. There's no need to read scenery from the SD card on the move.

We use the first 8 KiB page of bank 16, previously used for the owl. The CPU maps page 32 at `$4000` while [building the lane](../../shared/tilemap/hardware.h) and briefly during [each scrolling update](../../shared/meadow/meadow.c), then restores the old page. The hardware map at `$6000` and tile graphics at `$6800` stay accessible in the next slot.

The timing matters when the bird sings. Once the last visible line has passed, we prepare the first 80 lines of Copper audio, then update the tile edge before writing the remaining samples. Filling all the audio first can push the update past raster line 88, when the Next starts drawing the pines.

## What still wraps?

- [Pip and the camera](../../shared/meadow/lane.h) have stops. Pip can walk between screen positions 112 and 208 before the camera follows. At either end the camera stops first, so Pip can walk right up to the edge. The camera ranges from 0 to 2,880.
- The [hardware tilemap](../../shared/tilemap/tile_scroll.h) still wraps every 320 pixels. Between tile boundaries, one slot contains the visible parts of two different columns. The lane needs 16-bit column numbers to get past column 255.
- The Layer 2 mountains repeat every 400 pixels at half speed. Hold **F** for full speed, **M** to hide them or **T** to hide the tilemap.

The sign and apples are sprites. An object 512 pixels away would appear in the same place if we simply sent its low nine X bits to the hardware. We move distant sprites safely out of view. At the far fence even Pip's shadow needs that ninth bit.

## Tests

- `make unit` runs the [native walk](tests/meadow_test.c) in both directions, comparing every horizontal pixel of each scrolling tile row with the full map. It also turns around partway through a tile beyond column 255.
- `make test` adds a [JNEXT walk](tests/meadow.jds) at 50 and 60 Hz. It checks the memory mapping, both stops, four pickups, the jump at the far fence and the return past the last apple.
