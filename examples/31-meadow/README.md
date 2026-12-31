# 31 · Meadow apples

Walk right with **P**. The first apple disappears with a puff and a chime. About halfway from the sign to the green apple, jump to clear it. Keep walking past the cottage until the counter says **APPLES 3/4**. Turn round and see if you can find the one you missed.

![Pip clearing a green apple on the way to the cottage](tests/skip.png)

Run `make run` here or open `31-meadow.nex` on the Next. Walk with **O/P**, the cursor keys or Kempston. Jump with **Space** or **fire**. Tap **R** between apples to start another collection without moving Pip. **B** pauses the music, **C** plays the chime and **D** plays the bird call.

## Four apples, one drawing

The Next can display the [same pattern](../../shared/pickup/art.h) in several sprite slots at once. Each apple gets its own position and [palette offset](https://wiki.specnext.dev/Sprites#Sprite_Palette). We load the drawing once.

[The meadow](../../shared/meadow/meadow.c) copies the red palette group into the next group and replaces three shades of red with green. Take a pixel marked `3` in the drawing. Group 2 selects palette entry 2 × 16 + 3 = 35. Group 3 selects 51. The leaf, stalk and highlight keep their colours. Both kinds of apple count equally.

Pip still uses the 4-bit patterns from [30](../30-four-bit/). The apples still use the 8-bit pattern from [26](../26-apple/). Each apple lends its slot to the puff for 15 frames, then hides until reset.

## Remembering what we picked

The [apple positions](../../shared/meadow/meadow.h) are measured along the existing 400-pixel loop. Each position has a matching entry in a small array. Walking off screen leaves that entry alone. Only drawing needs the camera position.

Pip can collect an apple within ten horizontal pixels of its centre, even across the end of the loop. The centre is eight pixels above the path. Once Pip’s paws are higher, a jump can clear the apple. Only a fresh pickup increments the count and requests a chime. Pressing **R** on a pickup spot is ignored to avoid an immediate second chime.

## A clear sky

This example leaves the owl in the earlier blitter experiments. The mountains still scroll with ordinary DMA. Omitting the owl drawings saves two 16 KiB banks and lets JNEXT run this example without the experimental blitter switch. The earlier scenery controls still work. Hold **M** to hide the mountains, **T** to hide the path and trees or **F** to scroll the mountains at full speed.

## Tests

- `make unit` runs the [native C checks](tests/meadow_test.c) for a lap in each direction, reach, jumping, puff duration and reset.
- `make test` also runs the [JNEXT walk](tests/meadow.jds) at 50 and 60 Hz. It compares eight scenes at each rate and checks that the four pickups trigger exactly four chimes, including the return trip.
