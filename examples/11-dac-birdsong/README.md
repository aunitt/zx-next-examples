# 11 · DAC birdsong

![A bird flies past as the right bird answers](tests/reply.png)

Press **A**, then **Space**. Listen for a call on the left and a shorter reply on the right. Watch the bird fly while the calls play. On the second exchange the first bird sounds a little lower and the reply a little higher. Both exchanges use the same two samples.

[Main loop](birds.c) · [DAC and DMA setup](dac.h) · [Pixel art](birds.h) · [Scene](scene.h)

## Try it

Run `make run` here or open `11-birds.nex` in the Next's Browser. Use headphones or stereo speakers to hear the positions clearly.

| Key | Action |
| --- | --- |
| **1** | Play the long call on the left |
| **2** | Play the same call through both speakers |
| **3** | Play the short reply on the right |
| **Space** | Send a fourth bird across the sky |
| **A** | Start or stop automatic exchanges |

A fresh number press replaces the current sound. Holding a key plays it once. Switching automatic mode off lets the current call finish. The flight is independent so you can try it during any call.

## From bytes to birdsong

In [10](../10-ay-tune/) we gave the AY a pitch and a volume. Here we store the actual waveform. Each byte sets the output level of a digital-to-analogue converter (DAC) until the next byte arrives. Unsigned 8-bit audio uses 128 for silence. Both clips fade back to 128 so the output returns to rest.

The Next has four [8-bit DACs](https://wiki.specnext.dev/SpecDrum/DAC). We enable them with bit 3 of [NextReg $08](https://wiki.specnext.dev/NextReg:$08), preserving the other settings. We use two of them.

| Output port | DAC | Speaker |
| --- | --- | --- |
| `$3F` | A | Left |
| `$DF` | A and D | Both from one write |
| `$5F` | D | Right |

### Who feeds the DAC?

[Example 07](../07-dma-timing/) used continuous DMA to copy a column as fast as possible. Here the destination is a fixed I/O port. The source advances through the sample one byte at a time. In **timed burst mode** the DMA controller returns the bus to the CPU between bytes. The CPU can read the keyboard and move the sprites without an interrupt handler.

The [DMA prescaler](https://wiki.specnext.dev/DMA) sets the time between bytes. At a nominal 28 MHz master clock, the rate is `875000 / divisor` bytes per second. A divisor of 55 gives about 15,909 samples per second. Try changing it to 58 for a longer, lower call or 52 for a shorter, higher one. Video timing can affect the exact rate.

Only the animation and the gaps between calls count video frames. At 60 Hz they run faster than at 50 Hz. The sample ends when DMA reaches the byte count. Another DMA transfer, such as the scrolling copy in 07, would take over the same channel.

### The two clips

[call.raw](call.raw) and [reply.raw](reply.raw) are two excerpts from a synthetic garden-bird sound effect generated with OpenAI Sound. They were high-pass filtered, trimmed, levelled and faded, then stored as unsigned 8-bit mono PCM without WAV headers. The birds are imaginary. No field recordings are included.

[samples.asm](samples.asm) embeds the two clips and calculates their byte counts. Together they occupy 27,999 bytes. We start the program at `$6000` to make room. This leaves `$4000–$5FFF` free to map the Layer 2 scenery while the program and samples stay in place. The NEX needs no separate audio files.

## Check it in JNEXT

`make record` runs the [keyboard script](tests/birds.jds) and writes `build/birds.wav`, `build/dac.csv` and screenshots. Listen to the three manual calls followed by two exchanges. The raw emulator recording can be quiet.

`make test` also builds a [native C checker](tests/check_dac.c) with `cc`. It compares each DMA write with the sample file, checks which DAC received it and measures the clock spacing. The centre port must write both DACs in the same cycle. The screenshots check the perches, the fly-by and the return to idle.
