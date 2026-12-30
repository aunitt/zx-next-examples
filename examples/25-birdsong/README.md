# 25 · Sampled birdsong

Tap **D** while the fox walks past the trees. Press **C** at the same time to hear the apple chime over the bird and *Foxglove Lane*. Tap **B** to pause just the tune and try **D** again. A held key plays once. Release and tap again to restart the chirp.

Run `make run` here or open `25-bird.nex` on a Next running **core 3.03.03 or later**. The [other controls](../24-ay-chime/) still work.

## Who plays each sound?

| Sound | Output | Timing |
| --- | --- | --- |
| Foxglove Lane | AY 0, three voices | CTC 1 |
| Apple chime | AY 1, channel A | CTC 1 |
| Bird reply | DACs A and D, both speakers | Copper, once per scanline |

## Why use the Copper?

[Example 11](../11-dac-birdsong/) used timed DMA to play samples. In this scene the owl blitter and the scrolling code already share the [single DMA channel](https://wiki.specnext.dev/DMA). A new transfer would replace the audio transfer.

We tried using a CTC 2 timer interrupt to send each sample to the DAC. The timer requested a new byte every 63 microseconds, but the CPU could be waiting for the owl blitter when the interrupt arrived. We played the chirp three times in JNEXT. All 11,454 bytes arrived in order each time, yet playback took 0.75, 0.81 and 0.82 seconds. At the requested rate it should have taken 0.72 seconds.

The [Copper](https://wiki.specnext.dev/Copper) already changes colours as the beam moves down the screen. It can also write to [NextReg $2D](https://wiki.specnext.dev/DAC_A%2BD_Mirror_%28mono%29_Register), which sends one unsigned byte to both speakers. The CPU prepares the samples in batches. The Copper delivers them at regular intervals even while the CPU waits for a blit.

With the Copper, all six complete chirps in our 50 Hz and 60 Hz JNEXT tests lasted **0.75 seconds** to the nearest hundredth.

```text
Bank 19 (entire bird recording)
   │
   │  CPU fills the sample bytes in the MOVE instructions
   ▼
Copper RAM (one frame of sound and graphics)
   │
   │  Copper writes one byte to $2D per scanline
   ├──► DAC A ──► Left speaker
   └──► DAC D ──► Right speaker
```

## Adding sound to the sunset

[The player](../../shared/sunset/bird.h) inserts two instructions for every raster line, including the border and blanking lines. For example, on line 20 the Copper does the following.

1. **WAIT** for line 20, horizontal position 8.
2. **MOVE** the next sample to register $2D. A value of 128 gives silence.
3. Carry out any sky or border changes scheduled for position 40.

At startup we remember the address of each sample byte in Copper RAM. We also remember where the original picture instructions went. The [forest scroll patch](../../shared/sunset/fixed_sky.h) crosses several waits, so writing eight consecutive words there would now overwrite some of the sound.

The Copper repeats its list once per frame. The CPU replaces the sample bytes in two batches.

- After the line interrupt at 224, refill lines 0–79. The Copper is still playing the end of the old frame.
- Once the beam wraps into the sky, refill line 80 onwards. The Copper is now reading the first batch.

At the end of the chirp we write a full frame of silence to clear the old samples. After that the CPU leaves the sound slots alone until the next press.

The sample rate follows the horizontal scan frequency. In JNEXT both test modes use 1,824 master clocks per line. At 28 MHz that gives about 15,351 samples per second, so the reply sounds slightly longer and lower than in 11. Exact pitch depends on the video timing.

## Where does the sample fit?

[The assembler](../../shared/sunset/sample.asm) includes the original [reply.raw](../11-dac-birdsong/reply.raw) from Example 11. It is an 11,454-byte synthetic bird effect generated with OpenAI Sound, stored as unsigned 8-bit mono PCM. No extra file is needed on the SD card.

The reply is larger than the gap before the stack in 24. Bank 19 sits between the fox drawings in bank 18 and the shadow picture in banks 20–24. It has 4,930 bytes left after the reply.

The CPU reads the sample through a single 8 KiB window at `$2000–$3FFF`. MMU 1 maps page 38 for the first 8,192 bytes and page 39 for the remaining 3,262. Each batch restores the previous mapping. The scrolling code still has MMU 2 and 3 to itself.

| Local build with z88dk 28293 | 24 · Chime | 25 · Birdsong |
| --- | ---: | ---: |
| Resident code, constants and data | 24,280 bytes | 26,001 bytes |
| Gap before initial stack pointer | 8,320 bytes | 6,599 bytes |
| NEX file | 82,432 bytes | 98,816 bytes |

The stack grows into that gap. The two address tables account for 1,024 of the 1,721 extra resident bytes.

### How much Copper RAM is left?

The Copper has its own 2,048 bytes of RAM. Each scanline needs a two-byte WAIT and a two-byte MOVE for sound. The sunset, border and forest use the same 162 instructions at either refresh rate, including the final stop.

| Copper RAM in JNEXT | 50 Hz · 311 lines | 60 Hz · 264 lines |
| --- | ---: | ---: |
| Graphics and stop (162 × 2 bytes) | 324 bytes | 324 bytes |
| Sound (4 bytes per line) | 1,244 bytes | 1,056 bytes |
| **Total used** | **1,568 bytes** | **1,380 bytes** |
| **Free** | **480 bytes** | **668 bytes** |

A longer recording would need more sample storage, but it would use the same amount of Copper RAM. The CPU keeps refilling the same instructions.

## Try the tests

`make test` repeats the walk and the chime checks at 50 and 60 Hz. The [JNEXT script](tests/bird.jds) starts with an unusual MMU 1 mapping and checks that both batches restore it. The [native checker](tests/check_bird.c) follows both DACs through a held key, a call with the music paused, an interrupted call and a restart. It checks the sample values, scanline order and return to silence.

Listen to `build/bird.wav` from the shorter 60 Hz run. It is also in the **test-results** download under `examples/25-birdsong/build/`. The larger per-line CSV files stay in `build/traces/` locally.
