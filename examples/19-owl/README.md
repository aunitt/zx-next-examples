# 19 · Owl at sunset

![A side-on owl beats its wings and glides across the sun above the fox](preview.gif)

**Requires FPGA core 3.03.03 or later.** The [System/Next 26.11a release](https://www.specnext.com/latestdistro/) includes the blitter for Issues 2, 4 and 5. Run `19-owl.nex` from the Browser or use `make run` here. For JNEXT 1.5.46 the Makefile enables `--experimental-core-30303`. The NEX header requests this core and the program checks the version before sending any blitter commands.

Walk with **O / P**, the cursor keys or a joystick in socket 1. Hold **Space** to freeze the owl while the fox walks. Release it to continue. Try stopping the owl over the sun and watching the gaps between the feathers.

| Wings up | Wings down |
| --- | --- |
| ![Raised wings](tests/up.png) | ![Downstroke](tests/down.png) |

## Two copies per step

The fox uses four hardware sprites as in [Example 04](../04-grouped-fox/). The owl uses **zero sprite slots**. Its pixels become part of the Layer 2 picture. Moving the owl therefore needs a little housekeeping.

1. At startup, draw the landscape once and copy its top 128 lines to the shadow Layer 2 screen. This gives us a clean copy of every pixel the owl can cover.
2. Restore the previous rectangle from that copy, including the sun, stripes and stars. Copy every byte, even zero.
3. Move one pixel left and choose the wing pose. Copy the new rectangle with colour key zero. The blitter skips those pixels, leaving the background visible through the gaps.

The camera stays still so the clean copy remains valid. The [main loop](owl.c) waits for raster line 96, picture row 128, before changing the sky. The display has passed the owl by then. The two transfers can finish while the lower picture is being scanned, even when vertical blank is short. The fox and counters update at the frame boundary.

## How a rectangle fits in RAM

Each of the six 96×48 drawings in [owl.txt](owl.txt) uses a dot for transparency and 1–F for feather, eye and beak colours. The [host packer](pack.c) converts each drawing to 4,608 bytes. [poses.asm](poses.asm) puts three poses in bank 16 and three in 17, totalling 27 KiB of artwork. The screen starts in bank 9 and the clean copy in bank 20.

In 320×256 mode, consecutive bytes go **down** a column. The blitter calls that a row. To draw the whole owl we ask for 96 rows of 48 bytes. The stride is the distance between the starts of successive columns.

| Operation | Bytes down | Columns | Source stride | Destination stride |
| --- | ---: | ---: | ---: | ---: |
| Save the sky once | 128 | 320 | 256 | 256 |
| Restore a full patch | 48 | 96 | 256 | 256 |
| Draw a full pose | 48 | 96 | 48 | 256 |

[blitter.h](blitter.h) sends physical source addresses to the zxnDDMA on port `$6B`. Layer 2 X,Y mode calculates the destination and its stride. This reaches the artwork and both screens without changing any CPU memory mappings. See section 2.5 of the [zxnDDMA guide](https://gitlab.com/thesmog358/tbblue/-/blob/master/docs/zxnDDMA/zxnddma.gde).

[flight.h](flight.h) clips the rectangle at both edges. When the left edge cuts off ten columns, the source starts 480 bytes into the pose. At zero width we skip the transfer altogether. The hardware would treat a count of zero as one.

## Reading the counters

**SKY** times the opaque restoration. **OWL** times the transparent drawing. Both show the last completed operation in [CTC ticks](../../shared/ctc.h), each 256 master clocks. The measurements include address calculations and programming the blitter. Continuous DMA holds the CPU during the copy.

Both numbers fall near the edges as fewer columns fit. They can differ by a column because SKY measures the old position and OWL the new one. At full width JNEXT 1.5.46 measured 81 and 90 ticks respectively, about 1.56 ms combined at 28 MHz. These are emulator readings. Compare them with the full-width counts on your Next.

## Tests

`make unit` checks every column of all 464 flight steps, including the off-screen interval. `make test` also runs [the JNEXT flight](tests/owl.jds), checks the CTC against the emulator clock, counts all 415 draws and restores, and checks the pause, both edges and the next pass. The image comparisons exclude the live numbers. A second run with the default JNEXT 1.5.46 core checks the version message and rejects any write to the blitter port.
