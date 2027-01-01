# 39 · A wren in the meadow

Run `make run` here or launch `39-bird.nex` on the Next. Stereo headphones make this easiest to hear.

1. Tap **2** for the meadow lanterns. Hold **O** to walk left. A little wren on a nesting box calls from the left, sings above Pip and answers from the right.
2. Keep going until the box leaves the screen. Press **B** to pause the tune and walk back with **P**. The speakers trade places. Try stopping under the box. The bird finishes its song and waits for another visit.
3. Tap **D** anywhere to hear the full recording centred. Hold the key to check it only plays once.

![Pip passing beneath the wren](tests/together.png)

## Where is the listener?

Put Pip’s ears at his position on the path. The fence post is in tile column 65, so its centre is at pixel `65 × 8 + 4 = 524`. Subtract Pip’s position to find which ear is closer. This works even when Pip turns and the camera stands still.

[perch.h](perch.h) tracks a visit in either direction. All three phrases come from the same synthetic [reply from Example 11](../11-dac-birdsong/README.md).

| Where Pip is | What the wren does |
| --- | --- |
| 96 pixels before the box | Opens with the first part of the recording |
| 20 pixels before | Plays the whole song, loudest as Pip passes underneath |
| 60 pixels beyond | Finishes with the last part |
| More than 128 pixels away | Gets ready for another visit |

Each phrase can play once per visit. Turning round at the edge of hearing leaves a little room before the next greeting. [The two poses](../../shared/perched.inc) and [nesting box](nest.inc) use three patterns and two sprite slots. The box keeps Pip’s ears clear of the wren as he walks past. [The beak](stereo.h) closes in the quiet gaps.

## How do we fit stereo alongside the sunset?

[Example 25](../25-birdsong/) sent one byte to both speakers. Now the [Copper](https://wiki.specnext.dev/Copper) waits once and sends two different levels to the [DACs](https://wiki.specnext.dev/SpecDrum/DAC), B on the left and C on the right. A pair every line would take 3 × 311 + 162 picture instructions. That’s 1,095 words, beyond the Copper’s 1,024.

Instead, [the list](../../shared/sunset/bird.h) plays two pairs every three lines. The first WAIT is at horizontal position 8, the next roughly halfway across the following line at 36. Both leave room for the picture changes at 40.

| JNEXT | Pairs per frame | Total Copper words including the picture |
| --- | ---: | ---: |
| 50 Hz, 311 lines | 207 | 783 |
| 60 Hz, 264 lines | 176 | 690 |

The [build](pack_call.c) filters the original 11,454 samples and converts every three into two. That preserves the pitch and duration at the slower playback rate. Actual timing varies a little with the video mode.

## Why a volume table?

[Bank 19](sample.asm) already held the recording. Now page 38 holds the 7,636-byte clip and page 39 holds 17 rows of 256 volume levels. The quietest row is all 128, the DAC’s silent midpoint. The loudest row halves the original amplitude to leave room for the tune.

Once per frame, [stereo.h](stereo.h) chooses one row for each ear. With page 39 at `$4000`, the Z80 can put the row in the high address byte and the raw sample in the low byte. [write_pair](sample.asm) changes just the high byte for the other speaker. This short assembly routine keeps the first 54 pairs ahead of the beam even with only 40 lines between the interrupt and line zero at 60 Hz. After the raster wraps, the CPU fills the remaining pairs and restores both memory mappings.

## Tests

`make test` runs [native checks](tests/meadow_test.c) for distance, direction, stopping and turning back. [JNEXT](tests/meadow.jds) walks past twice at both refresh rates, checks the refill deadlines and plays a centred call across a shortcut to the wood. [The audio check](tests/check_call.c) compares each speaker’s Copper writes against the clip, including sample order, levels, scanlines and silence after playback.
